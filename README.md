# Blood Sport for AzerothCore

An AzerothCore module for battlegrounds and arenas: fights last longer, crowd control is shorter, and playing pays.

## Features

- **Longer fights:** everybody does less damage and healing (70% of normal).
- **Shorter crowd control:** stuns, fears, polymorph, roots, silences and the like last half as long.
- **Battleground rewards:** gold, honor, reputation, experience, arena points and honorable kills, for winning, for losing and for every kill.
- **Arena points without a rating:** win an unrated game and you earn points; lose it or leave early and you pay.

Every number can be changed or switched off. Rated arena games get no extra rewards and no costs.

## Install

Put the folder in `modules/`, re-run CMake and rebuild. There is no SQL to import and no client patch.

## Settings

Copy `conf/BloodSport.conf.dist` to `BloodSport.conf` and edit it. Every option is explained there.

| Option | Default | |
|---|---|---|
| `BloodSport.Enable` | `1` | `0` switches the module off. |
| `BloodSport.DamageRate`, `.HealingRate` | `0.7` | What is left of damage and healing. `1` is no change. |
| `BloodSport.CC.Arena.DurationRate`, `.CC.Battleground.DurationRate` | `0.5` | How long crowd control lasts. `1` is no change. |
| `BloodSport.Battleground.Win.*`, `.Lose.*`, `.PerKill.*` | | The rewards. `0` switches one off. |
| `BloodSport.Arena.Unrated.*` | | Arena points for unrated games, won and lost. |

## Good to know

- Eye of the Storm, Strand of the Ancients and Isle of Conquest have no reputation of their own, so they give none.
- Works with [NpcBots](https://github.com/trickerer/AzerothCore-wotlk-with-NPCBots): the kills of your bots count as yours. NpcBots are not required.

## Coming from Nerf Herder?

This was part of [Nerf Herder](https://github.com/whipowill/wow-acore-mod-nerf-herder). Copy your numbers over and rename the options: `NerfHerder.Battleground.Win.XPReward` is now `BloodSport.Battleground.Win.XPReward`, and so on. Four are different:

- `NerfHerder.Battleground.DamageRate` and `.HealingRate` are `BloodSport.DamageRate` and `.HealingRate`.
- `NerfHerder.CC.DurationRate` is gone: set the arena and the battleground rate.
- The switches `NerfHerder.Battleground.Enabled`, `.Arena.Unrated.Enabled` and `.CC.Enabled` are gone: use a rate of `1` or a reward of `0`.
- `NerfHerder.Battleground.PerKill.XPReward` is gone; it never did anything.

## License

[GNU Affero General Public License v3.0](LICENSE)

## External Links

- [AzerothCore](https://github.com/azerothcore/azerothcore-wotlk)
- [AzerothCore module guide](https://www.azerothcore.org/wiki/create-a-module)
- [Nerf Herder](https://github.com/whipowill/wow-acore-mod-nerf-herder)
