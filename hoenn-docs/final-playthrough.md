# Final playthrough (Dec 23)

Brock called the game more or less finished, and asked for a last review, a spot check of sprites, animations and events, and a lot of pictures. This is what was looked at, on `hoenn` at d8e42cfc (HS2 v1.0) and just before it. The tools are in `tools/hoenn/emu/playtest_sweep/`.

## What was checked

| What | How | Result |
|---|---|---|
| A new game | Played from the title screen to LYRA's tips after the first partner | Works |
| Maps | A picture at the busiest spot: outdoors by day (226) and night (196), inside and in caves (725) | No broken tiles or palettes. Two finds, fixed below |
| Big battles | 80 gyms, Leagues, rematches and tag battles, one fight each | All start and end properly |
| Pokémon | 650 species and forms: front, back and walking sprites | Clean |
| Moves | All 847, each played in battle | No freeze, no garbled frame |
| Events | The tests in `playtest23/`, with the watcher on | 97 run. No bug in the game; the failures are explained below |
| Merged work | #384 to #400 read again | Nothing to change |

About 24 rooms can't be entered by a warp (BATTLE PYRAMID floors, contest halls by type, some BATTLE TENT and TOWER corridors), so they have no picture. `SafariZone1`, `SafariZone2`, the test maps, `Trees` and `Saffron_Temp` are leftovers nobody can reach.

## Fixed

- **BATTLE FRONTIER Lounge 9** had six people standing in the black space beside the room. They're gone.
- **Seven people did nothing when talked to**, because Heart & Soul left them without a script. Each has a line now, in `data/scripts/hoenn_quiet_people.inc`: CELADON's gentleman, the officers at both ends of CYCLING ROAD, a woman in OLIVINE and three guests in Lounge 9.
- **JYNX's way home (K25) couldn't be finished** (PR #400, Aidan, merged with this): the sailor stood in a gate map no door leads to. He's in FUCHSIA CITY now. A search for others found nobody a story needs in a map without a way in, only two rooms with a pet and the unused night copy of MT. SILVER's summit.
- **`where-to-find.md`** said ARCEUS couldn't be found. Its battle uses the boss command, which the scan didn't know.

## Tests that fail, and why

These are out of date or the robot's own doing, not bugs in the game:

- `jenny_kanto_run` stops at stage 2, because CERULEAN's chapter changed that case. `jenny_early_run` and `cerulean_rocket_run` cover it.
- `hoenn_stories_h6_run` "weekly match won": the robot uses SURF on AZUMARILL until it's out of turns.
- `kanto_stories_line2_run` "battle over": GASTLY is beaten and the story ends. Then the robot surfs off the pier and meets wild Pokémon.
- `kanto_stories_line4i_run` "usual line": out of date, known since Dec 22.

These were fixed in the tests: `errands_johto_c_run`, `hoenn_stories_h8_run` (the person had wandered off), `kanto_stories_line6d_run` (the foe's LAPRAS has WATER ABSORB) and `mewtwo_run` (MEWTWO napped through the turn it should run).

## Left

- `HOENN_PLAYTEST_UNLOCK_SETTINGS` is still on. It has to be off before a stable release.
- The git tag `1.0` is the first Hoenn build's, so the release needs another name.
- Nobody has played one team from FALKNER to the credits.
- **Ideas:** windows and lamps that glow at night in Hoenn, as in Johto and Kanto (Emerald's tilesets have no light palettes). PARTY LIMIT 1 says itself that it has visual bugs in double battles: fix or hide it.
