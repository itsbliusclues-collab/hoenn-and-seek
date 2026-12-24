# Testing in the emulator

Read this before you test anything in the emulator or write a test script.

The harness is in `tools/hoenn/emu/`: `harness.c` (libmgba: scripted input, screenshots, memory), `pt.py` (the Python driver every test uses), `mkbase.sh` (a new-game save), `mon.py` (party Pokémon), `mapinfo.py` (ASCII maps). `README.md` there has the field-move recipes.

## The harness

- **Set-up:** `tools/hoenn/emu/setup.sh` builds the harness, a debug ROM and a Hoenn save in `~/emu`. Run tests from there: `python3 <repo>/tools/hoenn/emu/playtest23/<test>.py`.
- **Existing tests:** `playtest23/` has a script per 2.3 story, errand, call or fix (each note names its own), `playtest21/` 2.1's, `playtest_full/` the full playthrough, `playtest/` the 1.0 gyms, League and town sweep, `pangea_*_test/`, `pc_boxes_test/` and `organizer_test/` their systems. Copy the nearest one.
- **Debug menu:** hold R + Start. Party → Hatch an Egg hatches a party egg on the spot. Scripts are main item 6, then Script N; a test-only ROM can put any script in `Debug_EventScript_Script_7/8` (restore `debug.inc` afterwards). Warp is Utilities → 2nd item; numbers use ↑/↓ for the value and → for the next digit.
- Flags & Vars → items 14–16 turn off collision, encounters and trainer sight.
- `tools/hoenn/emu/mkbase.sh ROM OUT.ss` (run from the harness directory) makes a new game with the debug party, the 8 Johto badges, HnS's HM-received and Headbutt flags, and the debug menu open. The debug party (`src/data/debug_trainers.party`, debug builds only) is Lapras (lead), Machamp, Pidgeot, Blissey, Miltank and Wobbuffet; between them they know every move with an overworld use: the 9 HMs, Headbutt, Secret Power, Dig, Teleport, Sweet Scent, Milk Drink and Soft-Boiled.
- **Memory:** flags and vars go through `e.poke`/`e.getflag`/`e.getvar`, which know every range. If you read an array yourself, read bytes: the SaveBlock3 offsets aren't word-aligned.
  - SaveBlock1: `pos` +4, trainer rematches +4326/+4328, `registeredItem` +1178, PC items +1180, object templates +5004, berry trees +7612, `flags` +0x198C, `vars` +0x1ABC, `secretBases` +0x21BC, decorations +9720, roamers +12348 (28 bytes each), dex seen +12544, dex caught +12680, Mom's savings +13068. `saveVersion` is the first u16.
  - SaveBlock2: play options +0x14, battle style bit 1 of byte +21, `localTimeOffset` +0x30, encryption key +0x44.
  - Battles: `gBattleMons` has 136 bytes per battler, the foe is the second: species +0, HP +42, level +44. The in-battle bit is `gMain + 0x439` & 2.
  - Objects: `gObjectEvents` has 0x24 bytes each (graphicsId +4, current coords +0x10, minus 7, spriteId +0x23).
  - Boxes: `gPokemonStoragePtr + 4 + 80·slot`. Party substructs are encrypted: use `mon.py`.
- **`pt.py` finds the save-block pointers by symbol** (never hard-code an IWRAM address: they move as soon as a build adds an IWRAM variable).
- **Time and weather (2.0 part 2):** `e.start_clock(state_with_debug_menu, out)` first on a `mkbase.sh` save; then `e.set_weekday(s, out, "FRI")`, `e.set_hour(s, out, 22)`, `e.next_week(s, out)`, `e.set_weather_stage(s, out, 2)`, and `e.clock(s)` to read the game's view (weekday, hour, week, `week_seen`, stage). They poke memory (weekday offset var, SaveBlock2 `localTimeOffset` +0x30 since 2.1-36d, SaveBlock1 `weatherCycleStage` +0x33; offsets asserted in `src/hoenn_time.c`) and take effect on the next time check, so warp (`e.go`) afterwards. The harness clock is the host's real time.
- **Testing a save upgrade:** `load X.sav` before anything else attaches a flash file. Load a state, poke memory, save from a debug script (`special SaveGame`, mash A), then start a new harness run with `load X.sav`, `wait 300`, `mash START 6 40`, `mash A 2 60` to Continue.

## What the base save is missing

A `mkbase.sh` save has the 8 Johto badge flags, the HMs and the debug party, but it skipped the opening. Poke what your test needs:

| Needs | Set |
|---|---|
| Any time or weekday test | `e.start_clock` first (the clock isn't running, so no daily or weekly reset happens) |
| A wall clock | `FLAG_SET_WALL_CLOCK` (615) |
| The POKéMON entry in the start menu | `FLAG_SYS_POKEMON_GET` (2192) |
| Running | `FLAG_SYS_B_DASH` (2197) |
| Phone calls | `FLAG_HAS_MATCH_CALL` (0x1F3), and `FLAG_HOENN_BM_PHONE` for Brendan & May |
| The POKéGEAR | `FLAG_SYS_POKENAV_GET` (2194), `FLAG_ADDED_MATCH_CALL_TO_POKENAV` (582), `FLAG_ENABLE_RADIO` (606), `FLAG_HOENN_GOT_SEEKERS_JOURNAL` (9280) for the journal |
| Leaders' weekends | `FLAG_DEFEATED_*_GYM` (0x227–0x236) |
| Hoenn badges | `FLAG_HOENN_STAMP_GYM_1..8` (0x1BC0–0x1BC7), WALLACE 0x1BC8 |
| Kanto and the endgame | `FLAG_SYS_GAME_CLEAR`, `FLAG_IS_KANTO_CHAMPION`, the Kanto badge flags |
| Light in caves | `FLAG_SYS_USE_FLASH` before the warp |

`pt/birch1.ss` (from `setup.sh`) is a save that has reached Hoenn: ticket, ferry, MUDKIP.

## Harness gotchas

- **One test at a time.** `E.go` writes a shared `_menu.ss` in `~/emu`, so two tests at once load each other's states.
- **Remake the saves after every rebuild** (`setup.sh`, or `mkbase.sh`). Save states only work with the exact ROM that made them; an old one loads into the new-game intro.
- **Time:** the harness clock is the host's real time, and a saved state keeps its hour while host time moves on, so set the hour after loading. `set_hour` can be called more than once: it moves `gLocalTime` too, which `clock()` reads. After `next_week`, warp once before `set_hour`, or it doesn't apply. Some tests need a daytime host clock (`TZ=UTC-3`).
- **Event calls stop scripted walks.** Turn `FLAG_HAS_MATCH_CALL` off, or mark every other `FLAG_HOENN_CALL_*` done. To test a call, stand where you can walk (New Bark (12,12), not Route 1 (10,20)) and zero `sEventCallGap`.
- **Wild battles stop them too:** `VAR_REPEL_STEP_COUNT` (0x4021) = 250. Trainers: `FLAG_DISABLE_TRAINERS` (2406). Flag 2405 turns encounters off altogether, roamers included.
- **Talking:** too few presses leave the script open and the next step starts inside it; press B until `sGlobalScriptContextStatus` is idle. `E.talk` drops a text it saw in its last three. `talk_to` warps next to the object, which reloads the map and re-runs hide flags; walk when a scene must stay. Wandering people need it, or a retry.
- **`where()`** returns a map name, and the camera's tile while a camera pan is on.
- **Battles:** `E.fight` mashes A on through the scene after the battle, so fight in short chunks when the scene matters. A fainted Pokémon is never given HP again (`w16nz`): it would attack without a sprite and hang the game. Against a team of six, loop `fight(guard=True)`. Call `set_battle_style` so no switch question appears.
- **Catching:** free a party slot first (`mon.free_last_slot`), or the naming screen and the PC question come up. The battle bag opens on the pocket used last (RIGHT twice from ITEMS to the balls); or write `gLastThrownBall`/`gBallToDisplay` at the action menu and press R.
- **Items:** `e.give_item`; item IDs are enums, which `resolve()` can't read: use `playtest23/hoenn_items.py`. `resolve()` returns a dict keyed by name.
- **`Random()` repeats** from the same state, so wait a different number of frames before each retry.
- **Movement:** a 16-frame press walks a tile, a 6-frame one only turns you. Surfing is 8 frames a tile. A debug warp onto water starts you surfing; onto a seabed, diving.
- **A test-only ROM** can call anything from `Debug_EventScript_Script_7/8` (`data/scripts/debug.inc`; put it back afterwards).
- **A build can go wrong silently:** a parallel build once linked an almost empty object file (`region_map.o`, 592 B). If something you didn't touch breaks, delete the odd `.o` and build again with `-j4`.
- **Test the new code on a ROM without it too** when you fix a bug: the test should fail there.

## Battles that play themselves (Dec 22)

`tools/hoenn/emu/playtest_cap/` fights any battle many times and gives a win rate: a test ROM lets the game's own AI play the player's side, switching included. Use it after changing a team, a level or a partner. Its README says how; `hoenn-docs/combat-playthrough.md` has the results to compare with.

- **The AI-vs-AI flag needs `testrom.patch`.** Without it a switch by the player's side hangs the battle (the text uses a partner that isn't there), and in single battles the player's side silently gets the opponent's AI flags.
- **A tag battle started from its battle label has no party:** the label comes after the choose-three screen, so save the party and fill `gSelectedOrderFromParty` first (`combat.py` does).
- **Warp to a League room's door**, not its middle: the walk-in is scripted and goes straight through the leader.

## Looking at everything (Dec 23)

`tools/hoenn/emu/playtest_sweep/` takes pictures of the whole game: `map_tour.py` stands at the busiest spot of every map, at any hour, and `move_sweep.py` plays every move's animation and checks that the battle goes on. Use them after a change to tilesets, palettes, sprites or the engine. `hoenn-docs/final-playthrough.md` has the results to compare with.

- **A person who wanders can walk away from the test.** `talk_to` tries again a few times, because the emulator does exactly the same thing on every run.

## The watcher: catches what a screenshot misses (Dec 22)

- `python3 tools/hoenn/emu/watch_syms.py ~/emu/pt.elf DIR`, then run any test with `HNS_WATCH=DIR`. The harness looks at every frame (`watch.h`) and writes `DIR/log.txt` with a picture for each hit: `TEXT` (every page drawn, with its card), and people or Pokémon that `VANISH`, `POPIN`, stand in a `WALL`, `OVERLAP` on one tile or talk with their back turned (`NOFACE`).
- Hits to ignore: `local=254` (the follower going into its BALL), a `VANISH` under a fade or after a catch, a teleport, `running=0` while the map scrolls. The two men on one tile in both contest lobbies are HnS's own: one covers the other, so it looks like one man.
- `waitmovement 0` waits only for the last person given a movement. If someone else has further to walk, wait for them by name, or the next text opens while they're still off screen (GREEN's two grunts).

## Logs of the big test runs

- `hoenn-docs/2.1-playtest.md` (scripts in `playtest21/`), `2.1-prepass.md`, `full-playtest.md` (Nov 29, level cap NORMAL, `playtest_full/`), `combat-playthrough.md` (Dec 22, `playtest_cap/`), `2.2-prepass.md`, `polish-playthrough.md`, `event-review.md` (Dec 22: every event, 1,070 branches).
- **`script_status`** (`sGlobalScriptContextStatus` 2 and `sLockFieldControls` 0) is the harness's test that a talk really ended. `spots_next_to` also offers water tiles, and talking to a land object from the water does nothing; an arrival scene (Silver in Mt. Moon) can move you a tile.
- `playtest23/dec20_fixes_run.py [heidi|doors|steven|safari|hidden|all]` (14 doors in and out, HEIDI's battle text, STEVEN at VERMILION and SILPH, the SAFARI welcome, a hidden STAR PIECE).

**A test that lands on ABILITY_NONE (-7, -7)** couldn't load its last save state: it was made on a bad frame in the middle of a warp, and the emulator started over. Before you look for a crash, save a few frames later (Dec 24, `past_forest_run.py turns`).
