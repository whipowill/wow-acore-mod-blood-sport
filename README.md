# Blood Sport for AzerothCore

An AzerothCore module for PvP: in battlegrounds and arenas fights last longer, crowd control is shorter and playing pays. Out in the world, enemy towns are worth raiding.

## Features

- **Longer fights:** everybody does less damage and healing (70% of normal). Less damage in PvP is also how [ChromieCraft](https://www.chromiecraft.com/?p=4441) has done it: 20% less in battlegrounds and arenas.
- **Shorter crowd control:** stuns, fears, polymorph, roots, silences and the like last half as long. Battlegrounds are a crowd control fest otherwise: you spend more time watching your character than playing it.
- **Rewards:** gold, honor, reputation, experience, arena points and honorable kills, for winning, for losing and for every kill. Battlegrounds and unrated arena games have the same settings, each with their own values.
- **Arena points without a rating:** win an unrated arena game and you earn points; lose it or leave early and you pay. Battlegrounds can work like this too (off by default).
- **Enemy towns:** everybody who lives in a town of the Alliance or the Horde is flagged for PvP. Killing them gives honor and a little gold.
- **World buffs:** now and then such a kill gives your whole side on that continent a strong buff, such as Rallying Cry of the Dragonslayer. A line in the chat tells everybody who earned it, and where.

Every number can be changed or switched off. Rated arena games get no extra rewards and no costs.

## Install

Put the folder in `modules/`, re-run CMake and rebuild. There is no SQL to import and no client patch.

## Settings

Copy `conf/BloodSport.conf.dist` to `BloodSport.conf` and edit it. Every option is explained there.

| Option | Default | |
|---|---|---|
| `BloodSport.Enable` | `1` | `0` switches the module off. |
| `BloodSport.Battleground.DamageRate`, `.HealingRate`<br>`BloodSport.Arena.DamageRate`, `.HealingRate` | `0.7` | What is left of damage and healing. `1` is no change. |
| `BloodSport.CC.Arena.DurationRate`, `.CC.Battleground.DurationRate` | `0.5` | How long crowd control lasts. `1` is no change. |
| `BloodSport.Battleground.Win.*`, `.Lose.*`, `.PerKill.*`, `.Leave.*`<br>`BloodSport.Arena.Unrated.*` (the same) | | The rewards, and the arena points taken for losing or leaving. `0` switches one off. |
| `.MinDuration` | `0`, arenas `30` | A game that ends sooner than this many seconds after the gates open gives and costs nothing at its end. |
| `BloodSport.World.*` | | PvP in enemy towns: the flag, honor, gold and buffs. |

## Good to know

- Eye of the Storm, Strand of the Ancients and Isle of Conquest have no reputation of their own, so they give none.
- Works with [NpcBots](https://github.com/trickerer/AzerothCore-wotlk-with-NPCBots): the kills of your bots count as yours. NpcBots are not required.

## Credits

The honor for creatures started from [mod-gain-honor-guard](https://github.com/azerothcore/mod-gain-honor-guard).

## License

[GNU Affero General Public License v3.0](LICENSE)

## External Links

- [AzerothCore](https://github.com/azerothcore/azerothcore-wotlk)
- [AzerothCore module guide](https://www.azerothcore.org/wiki/create-a-module)
