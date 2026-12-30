/*
 * Blood Sport: the areas that are Alliance or Horde towns. Everybody who lives there is flagged for PvP (BloodSport.World.ForcePvP).
 * Released under the GNU AGPL v3 license (see LICENSE).
 */

#ifndef BLOOD_SPORT_TOWNS_H_
#define BLOOD_SPORT_TOWNS_H_

#include "Define.h"
#include <unordered_set>

// area ids: https://wago.tools/db2/AreaTable?build=3.4.0.43659
static std::unordered_set<uint32> const Towns =
{
    // --- Kalimdor ---
    2897,  // Zoram'gar Outpost
    415,   // Astranaar
    431,   // Splintertree Post
    2358,  // Forest Song
    3576,  // Azure Watch
    3573,  // Odesyus' Landing
    3572,  // Stillpine Hold
    3557,  // The Exodar
    3584,  // Blood Watch
    3608,  // Vindicator's Rest
    442,   // Auberdine
    2408,  // Shadowprey Village
    608,   // Nijel's Point
    1637,  // Orgrimmar
    362,   // Razor Hill
    367,   // Sen'jin Village
    496,   // Brackenwall Village
    513,   // Theramore Isle
    1997,  // Bloodvenom Post
    2479,  // Emerald Sanctuary
    1998,  // Talonbranch Glade
    1116,  // Feathermoon Stronghold
    1099,  // Camp Mojache
    1638,  // Thunder Bluff
    1639,  // Thunder Bluff
    1640,  // Thunder Bluff
    1641,  // Thunder Bluff
    222,   // Bloodhoof Village
    2539,  // Malaka'jin
    460,   // Sun Rock Retreat
    467,   // Stonetalon Peak
    1657,  // Darnassus
    186,   // Dolanaar
    256,   // Aldrassil
    380,   // Crossroads
    378,   // Camp Taurajo
    484,   // Freewind Post
    489,   // Thalanaar
    // --- Eastern Kingdoms ---
    320,   // Refuge Pointe
    321,   // Hammerfall
    340,   // Kargath
    1438,  // Nethergarde Keep
    2418,  // Morgan's Vigil
    77,    // Anvilmar
    131,   // Kharanos
    1537,  // Ironforge
    189,   // Steelgrill's Depot
    42,    // Darkshire
    87,    // Goldshire
    1519,  // Stormwind
    4411,  // Stormwind Harbor
    24,    // Northshire Abbey
    3487,  // Silvermoon City
    3665,  // Falconwing Square
    3488,  // Tranquillien
    271,   // Southshore
    2369,  // Southshore
    272,   // Tauren Mill
    2368,  // Tauren Mill
    144,   // Thelsamar
    69,    // Lakeshire
    228,   // The Sepulcher
    117,   // Grom'gol Base Camp
    99,    // Rebel Camp
    75,    // Stonard
    348,   // Aerie Peak
    3317,  // Revantusk Village
    1497,  // Undercity
    159,   // Brill
    2118,  // Brill
    152,   // The Bulwark
    813,   // The Bulwark
    3197,  // Chillwind Camp
    108,   // Sentinel Hill
    150,   // Menethil Harbor
    269,   // Dun Algaz (tunnels?)
    // --- Outland ---
    3772,  // Sylvanaar
    3769,  // Thunderlord Stronghold
    3536,  // Thrallmar
    3538,  // Honor Hold
    3626,  // Telaar
    3613,  // Garadar
    3745,  // Wildhammer Stronghold
    3744,  // Shadowmoon Village
    3684,  // Allerian Stronghold
    3683,  // Stonebreaker Hold
    3644,  // Telredor
    3645,  // Zabra'jin
    3718,  // Swamprat Post
    // --- Northrend ---
    4122,  // Bor'gorok Outpost
    4129,  // Warsong Hold
    4037,  // Taunka'le Village
    4032,  // Valiance Keep
    4108,  // Fizzcrank Airstrip
    3981,  // Valgarde
    4379,  // Valgarde
    3998,  // Westguard Keep
    4000,  // Vengeance Landing
    4532,  // Vengeance Landing Inn
    3991,  // New Agamand
    4404,  // New Agamand Inn
    4177,  // Wintergarde Keep
    4165,  // Agmar's Hammer
    14339, // Agmar's Hammer (Wintergrasp)
    4204,  // Amberpine Lodge
    4159,  // Westfall Brigade Encampment
    4206,  // Conquest Hold
    4211,  // Camp Oneqwah
    4427,  // Argent Vanguard
    4501,  // The Argent Vanguard ??
    4580,  // Crusaders' Pinnacle
    4512,  // Orgrim's Hammer
    4477,  // The Shadow Vault
};

#endif
