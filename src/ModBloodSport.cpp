/*
 * Blood Sport: longer fights, shorter crowd control and better rewards in battlegrounds and arenas.
 * Released under the GNU AGPL v3 license (see LICENSE). Was part of Nerf Herder until 2026-12-29.
 */

#include "ModBloodSport.h"
#include "Battleground.h"
#include "Chat.h"
#include "Config.h"
#include "Group.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "StringFormat.h"
#include <algorithm>
#include <string>

// NpcBots helpers that also compile on a core WITHOUT NpcBots (there nobody is a bot).
template <typename U> static auto IsBotUnit(U const* u, int) -> decltype(u->IsNPCBotOrPet()) { return u->IsNPCBotOrPet(); }
template <typename U> [[maybe_unused]] static bool IsBotUnit(U const*, long) { return false; }
template <typename C> static auto BotOwner(C const* c, int) -> decltype(c->GetBotOwner()) { return c->GetBotOwner(); }
template <typename C> [[maybe_unused]] static Player* BotOwner(C const*, long) { return nullptr; }

struct Rewards
{
    uint32 kills = 0;       // honorable kills
    uint32 reputation = 0;
    uint32 honor = 0;
    uint32 arena = 0;       // arena points
    uint32 gold = 0;        // copper per character level
    uint32 experience = 0;  // percent of the current level
};

struct Settings
{
    bool enable = false;
    float damage = 1.0f;
    float healing = 1.0f;
    float ccArena = 1.0f;
    float ccBattleground = 1.0f;
    int32 ccMinMs = 1000;
    Rewards win, lose, perKill;
    uint32 arenaMinDuration = 30;   // seconds
    uint32 arenaWin = 0;            // unrated games only, all of these are arena points
    uint32 arenaLose = 0;
    uint32 arenaLoseCost = 0;
    uint32 arenaLeaveCost = 0;
};

static Settings S;

class BloodSportWorld : public WorldScript
{
public:
    BloodSportWorld() : WorldScript("BloodSportWorld", { WORLDHOOK_ON_AFTER_CONFIG_LOAD }) {}

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        auto rate = [](char const* name, float def) { return std::max(0.0f, sConfigMgr->GetOption<float>(name, def)); };
        auto rewards = [](std::string const& name, Rewards const& def)
        {
            Rewards r;
            r.kills = sConfigMgr->GetOption<uint32>("BloodSport.Battleground." + name + ".HKReward", def.kills);
            r.reputation = sConfigMgr->GetOption<uint32>("BloodSport.Battleground." + name + ".RepReward", def.reputation);
            r.honor = sConfigMgr->GetOption<uint32>("BloodSport.Battleground." + name + ".HonorReward", def.honor);
            r.arena = sConfigMgr->GetOption<uint32>("BloodSport.Battleground." + name + ".APReward", def.arena);
            r.gold = sConfigMgr->GetOption<uint32>("BloodSport.Battleground." + name + ".GoldReward", def.gold);
            if (name != "PerKill")
                r.experience = sConfigMgr->GetOption<uint32>("BloodSport.Battleground." + name + ".XPReward", def.experience);
            return r;
        };

        S.enable = sConfigMgr->GetOption<bool>("BloodSport.Enable", true);
        S.damage = rate("BloodSport.DamageRate", 0.7f);
        S.healing = rate("BloodSport.HealingRate", 0.7f);
        S.ccArena = rate("BloodSport.CC.Arena.DurationRate", 0.5f);
        S.ccBattleground = rate("BloodSport.CC.Battleground.DurationRate", 0.5f);
        S.ccMinMs = sConfigMgr->GetOption<int32>("BloodSport.CC.MinDurationMs", 1000);

        S.win = rewards("Win", { 0, 500, 500, 0, 5000, 20 });
        S.lose = rewards("Lose", { 0, 250, 250, 0, 2500, 10 });
        S.perKill = rewards("PerKill", { 0, 20, 0, 1, 0, 0 });

        S.arenaMinDuration = sConfigMgr->GetOption<uint32>("BloodSport.Arena.Unrated.MinDuration", 30);
        S.arenaWin = sConfigMgr->GetOption<uint32>("BloodSport.Arena.Unrated.Win.APReward", 100);
        S.arenaLose = sConfigMgr->GetOption<uint32>("BloodSport.Arena.Unrated.Lose.APReward", 0);
        S.arenaLoseCost = sConfigMgr->GetOption<uint32>("BloodSport.Arena.Unrated.Lose.APCost", 100);
        S.arenaLeaveCost = sConfigMgr->GetOption<uint32>("BloodSport.Arena.Unrated.Leave.APCost", 100);
    }
};

static void Say(Player* player, std::string_view color, std::string const& text)
{
    ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("|cff{}{}|r", color, text));
}

// the faction whose reputation this battleground gives, 0 if none
static uint32 BattlegroundFaction(Player const* player)
{
    bool const alliance = player->GetTeamId() == TEAM_ALLIANCE;
    switch (player->GetMapId())
    {
        case MAP_WARSONG_GULCH:     // Silverwing Sentinels / Warsong Outriders
            return alliance ? 890 : 889;
        case MAP_ARATHI_BASIN:      // The League of Arathor / The Defilers
            return alliance ? 509 : 510;
        case MAP_ALTERAC_VALLEY:    // Stormpike Guard / Frostwolf Clan
            return alliance ? 730 : 729;
        default:
            return 0;
    }
}

static void GiveArenaPoints(Player* player, uint32 amount, bool announce)
{
    if (!amount)
        return;
    if (announce)
        Say(player, "2196f3", Acore::StringFormat("You have been awarded {} arena points.", amount));
    player->ModifyArenaPoints(int32(amount));
}

// a player never goes below 0 points, so at most what they have is taken
static void TakeArenaPoints(Player* player, uint32 amount)
{
    if (!amount)
        return;
    uint32 const taken = std::min<uint32>(amount, player->GetArenaPoints());
    Say(player, "e53935", Acore::StringFormat("You lost {} arena points.", taken));
    if (taken)
        player->ModifyArenaPoints(-int32(taken));
}

static void Give(Player* player, Rewards const& r, bool announce)
{
    if (r.gold)
    {
        uint32 const copper = player->GetLevel() * r.gold;
        if (announce)
            Say(player, "ffc107", Acore::StringFormat("You have been awarded {} gold.", copper / GOLD));
        player->ModifyMoney(int32(copper));
    }

    if (r.kills)
    {
        if (announce)
            Say(player, "2196f3", Acore::StringFormat("You have been awarded {} honorable kills.", r.kills));
        player->ApplyModUInt32Value(PLAYER_FIELD_KILLS, r.kills, true);
        player->ApplyModUInt32Value(PLAYER_FIELD_LIFETIME_HONORABLE_KILLS, r.kills, true);
        player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_EARN_HONORABLE_KILL);
        player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_HONORABLE_KILL_AT_AREA, player->GetAreaId());
    }

    if (r.honor)
    {
        if (announce)
            Say(player, "2196f3", Acore::StringFormat("You have been awarded {} honor.", r.honor));
        player->ModifyHonorPoints(int32(r.honor));
        player->ApplyModUInt32Value(PLAYER_FIELD_TODAY_CONTRIBUTION, r.honor, true);
    }

    GiveArenaPoints(player, r.arena, announce);

    if (r.reputation)
        if (uint32 const faction = BattlegroundFaction(player))     // the game tells the player about it
            player->SetReputation(faction, player->GetReputation(faction) + r.reputation);

    if (r.experience)
    {
        if (announce)
            Say(player, "7e57c2", Acore::StringFormat("You have been awarded {} percent experience.", r.experience));
        player->GiveXP(uint32(float(sObjectMgr->GetXPForLevel(player->GetLevel())) * float(r.experience) / 100.0f), nullptr);
    }
}

static bool InBattle(Unit const* unit)
{
    return unit && unit->FindMap() && unit->FindMap()->IsBattlegroundOrArena();
}

class BloodSportUnit : public UnitScript
{
public:
    BloodSportUnit() : UnitScript("BloodSportUnit", true,
    {
        UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK, UNITHOOK_MODIFY_MELEE_DAMAGE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN, UNITHOOK_MODIFY_HEAL_RECEIVED,
        UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_UNIT_DEATH
    }) {}

    void ModifyPeriodicDamageAurasTick(Unit* victim, Unit* attacker, uint32& damage, SpellInfo const* /*spell*/) override
    {
        if (S.enable && attacker && InBattle(victim))
            damage = uint32(float(damage) * S.damage);
    }

    void ModifyMeleeDamage(Unit* victim, Unit* attacker, uint32& damage) override
    {
        if (S.enable && attacker && InBattle(victim))
            damage = uint32(float(damage) * S.damage);
    }

    void ModifySpellDamageTaken(Unit* victim, Unit* attacker, int32& damage, SpellInfo const* /*spell*/) override
    {
        if (S.enable && attacker && InBattle(victim))
            damage = int32(float(damage) * S.damage);
    }

    void ModifyHealReceived(Unit* patient, Unit* /*healer*/, uint32& heal, SpellInfo const* /*spell*/) override
    {
        if (S.enable && InBattle(patient))
            heal = uint32(float(heal) * S.healing);
    }

    // CROWD CONTROL: a stun, fear, disorient (polymorph, sap ...), root, silence, disarm, pacify or charm that has JUST been applied lasts only a part of its normal time. Same
    // technique as mod-autobalance; diminishing returns have already been applied to the duration by then.
    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!S.enable || !aura || !InBattle(unit))
            return;

        float const rate = unit->GetMap()->IsBattleArena() ? S.ccArena : S.ccBattleground;
        if (rate >= 1.0f)
            return;

        // only a fresh application with a real duration (refreshes and permanent auras are left alone)
        int32 const before = aura->GetMaxDuration();
        if (before <= 0 || aura->GetDuration() != before)
            return;

        // put on by somebody else
        Unit const* caster = aura->GetCaster();
        if (!caster || caster == unit)
            return;

        static constexpr AuraType CC[] = { SPELL_AURA_MOD_STUN, SPELL_AURA_MOD_FEAR, SPELL_AURA_MOD_CONFUSE, SPELL_AURA_MOD_ROOT, SPELL_AURA_MOD_SILENCE,
            SPELL_AURA_MOD_DISARM, SPELL_AURA_MOD_PACIFY, SPELL_AURA_MOD_CHARM, SPELL_AURA_MOD_POSSESS };
        if (std::none_of(std::begin(CC), std::end(CC), [aura](AuraType type) { return aura->HasEffectType(type); }))
            return;

        int32 const after = std::max(int32(float(before) * rate), S.ccMinMs);
        if (after >= before)
            return;
        aura->SetMaxDuration(after);
        aura->SetDuration(after);
    }

    // Rewards per kill, in battlegrounds only: arenas are winner-take-all. They go to the killer and their group.
    void OnUnitDeath(Unit* unit, Unit* killer) override
    {
        if (!S.enable || !killer || !InBattle(unit) || unit->GetMap()->IsBattleArena())
            return;

        // the player, or the player whose pet or bot it was
        Player* player = killer->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (!player && IsBotUnit(killer, 0))
            if (Creature* bot = killer->ToCreature())
                player = BotOwner(bot, 0);
        // a bot that belongs to nobody gives ITSELF as its owner, cast to Player: only a real player counts
        if (!player || player->GetTypeId() != TYPEID_PLAYER)
            return;

        TeamId const victimTeam = unit->IsPlayer() ? unit->ToPlayer()->GetTeamId() : TEAM_NEUTRAL;
        auto reward = [unit, victimTeam](Player* who)
        {
            if (who->IsAlive() && who->IsAtGroupRewardDistance(unit) && who->GetTeamId() != victimTeam && InBattle(who) && !who->GetMap()->IsBattleArena())
                Give(who, S.perKill, false);
        };

        if (Group* group = player->GetGroup())
        {
            for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
                if (Player* member = itr->GetSource())
                    reward(member);
        }
        else
            reward(player);
    }
};

class BloodSportBattleground : public AllBattlegroundScript
{
public:
    BloodSportBattleground() : AllBattlegroundScript("BloodSportBattleground",
        { ALLBATTLEGROUNDHOOK_ON_BATTLEGROUND_END_REWARD, ALLBATTLEGROUNDHOOK_ON_BATTLEGROUND_REMOVE_PLAYER_AT_LEAVE }) {}

    // Leaving (or logging out of) an unrated arena game that is being played costs arena points, like losing. Before the gates open and after the end it costs nothing.
    void OnBattlegroundRemovePlayerAtLeave(Battleground* bg, Player* player) override
    {
        if (S.enable && bg->isArena() && !bg->isRated() && bg->GetStatus() == STATUS_IN_PROGRESS)
            TakeArenaPoints(player, S.arenaLeaveCost);
    }

    void OnBattlegroundEndReward(Battleground* bg, Player* player, TeamId winner) override
    {
        if (!S.enable)
            return;

        if (!bg->isArena())
        {
            if (InBattle(player))
                Give(player, player->GetTeamId() == winner ? S.win : S.lose, true);
            return;
        }

        // Arenas: unrated games only, and none that ended almost at once (the other side never showed up).
        if (bg->isRated() || winner == TEAM_NEUTRAL || bg->GetStartTime() < uint32(bg->GetStartDelayTime()) + S.arenaMinDuration * IN_MILLISECONDS)
            return;

        // teams are made per game and can differ from the player's faction
        if (player->GetBgTeamId() == winner)
            GiveArenaPoints(player, S.arenaWin, true);
        else
        {
            GiveArenaPoints(player, S.arenaLose, true);
            TakeArenaPoints(player, S.arenaLoseCost);
        }
    }
};

void AddBloodSportScripts()
{
    new BloodSportWorld();
    new BloodSportUnit();
    new BloodSportBattleground();
}
