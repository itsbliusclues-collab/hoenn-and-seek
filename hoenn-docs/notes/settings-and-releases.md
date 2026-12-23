# Challenge settings, SPEED UP and playtest switches

Read this before you touch HnS's challenge settings, SPEED UP or anything timed in real frames, or before a release ("Releases", at the end).

## Playtest switches (2.1.2)

`include/config/hoenn_playtest.h` holds switches for playtest builds; **every one goes `FALSE` before a stable public release**, and `build_patch.sh` warns while any is `TRUE`. `HOENN_PLAYTEST_UNLOCK_SETTINGS`: `GetLockPolicy` (`src/challenge_menu.c`) returns `LOCK_FREE` mid-game too, so the PC's CHALLENGES viewer changes every setting both ways (HnS only lets most be loosened, and the Nuzlocke RARE CANDY not at all). What that means mid-game: the randomizer is seeded by the trainer ID, so turning it on randomizes from then on (Pokémon you have stay); a Nuzlocke turned on starts counting from then (and can't start after Red at Mt. Silver: `FLAG_END_NUZLOCKE`); the RARE CANDY option only gives its item on a new game.

- **A party limit below your current party is refused** (an `#if IS_HNS` check in `ProcessLeftRight`, kept with the switch off): day care, gifts and field-move checks only look at the first `GetMaxPartySize()` slots, so the day care would overwrite a Pokémon.
- **Testing:** Violet Pokémon Center's PC is (11,1), stand at (11,2) facing up; CHALLENGES is the third item before `FLAG_SYS_GAME_CLEAR`; R changes tab, R on the last tab is SAVE.

## NUZLOCKE areas (Dec 23)

*`src/nuzlocke.c`*

- **One area per map section**, in every region: a route, a town, a cave, each UNDERWATER section and each of PANGEA's twelve biomes. A wild battle or a hatched egg uses it up.
- HnS's table (`sNuzlockeLUT`) covers the sections up to WHIRL ISLANDS, in `nuzlockeEncounterFlags`. HOENN's and PANGEA's 96 come after it and use event flags, one each in section order (`HOENN_NUZLOCKE_AREAS_1`, 0x2580, 64; `_2`, 0x2900, 32). SaveBlock3 had no room for them, and spare flags are 0 in older saves, so there was no save version to bump.
- **A new map section** has to go after THE HEART, and stops the build until it gets a flag.
- Before Dec 23, HOENN read past the table: many routes shared ROUTE 1's area, and others wrote into the settings and flags after the array. A NUZLOCKE begun before then keeps whatever that marked in JOHTO and KANTO, and starts HOENN fresh.
- A NUZLOCKE and PLAYER EVs: NO end when RED is beaten.
- **Test:** `nuzlocke_areas_run.py`.

## TRAINER STATS: NORMAL or HARD (Dec 23, Brock)

- **One setting, two choices.** HnS had TRAINER IVs and TRAINER EVs with four levels each. Our important trainers have builds of their own (`trainers-and-levels.md`), so the levels overlapped, and EXTREM gave more EVs than a Pokémon can have.
- **NORMAL** is the balance the game was built and tested at. **HARD** gives every trainer Pokémon 31 IVs and 510 EVs, at most 252 a stat: first the stats its build uses, then its higher attack, then Speed (base 70 or more) or HP. Nothing is lowered. A set with a 0 IV on purpose (its HP IV is 31 already) keeps it. `HoennApplyHardTrainerStats` in `src/hoenn_scaling.c`; `AreTrainerStatsHard()` asks.
- **Saves:** it's stored in the old EVs field, where any of SCALE, HARD and EXTREM counts as HARD. The IVs field isn't read any more, but stays so nothing after it moves.

## Settings that clashed with our content (Dec 23)

- **PARTY LIMIT 1 and double battles:** a script that needs two Pokémon for a Trainer battle asks `special HasEnoughMonsForTrainerDouble`, which lets one through when the limit is 1. Before, TATE & LIZA refused, and HOENN's story stopped there. The link battles keep `HasEnoughMonsForDoubleBattle`. A pair of Trainers still doesn't walk up to a player with one Pokémon, as in Emerald: talk to them.
- **EVO LIMIT and LUCAS:** with either limit on he says so, and takes a Pokémon that would have evolved into one he wants (`WouldEvolveInto`, `src/hoenn_rowan.c`).
- **RANDOMIZER, MIRROR MODE and MIRROR THIEF** say that story events may not match. That's a warning, not a to-do: the scenes name their Pokémon.
- **LEVEL CAP: NORMAL** says it's recommended, because the gyms are balanced around it. The default is still OFF.
- **Test:** `challenge_settings_run.py` (parts `stats`, `twins`, `rivals`, `duo`, `lucas`).

## POKéMON CENTER: NO (Dec 23)

- **It closes every place that heals you whenever you ask:** nurses, home, beds, the healing machine in ELM's lab, ROUTE 26's and ROUTE 111's rest houses, NATIONAL PARK's teacher, ALOLA's benches. The cruise's bed still passes the time, but heals nobody. A new one starts with `specialvar VAR_RESULT, IsPokecenterChallengeActivated` and `goto_if_eq VAR_RESULT, TRUE, SSAquaRooms_EventScript_Bed_PokecenterChallenge`.
- **One-time heals inside a story scene stay:** MR. POKéMON, LANCE in the ROCKET HIDEOUT, STEVEN at the SINJOH RUINS, JENNY between the gauntlet's fights. So does the heal after a friendly SECRET BASE battle.
- **Test:** `no_center_run.py` uses each place with the setting on and off.

## Runs that limit catching (Dec 23, Brock)

NUZLOCKE, ONE TYPE and either EVO LIMIT can't fill the POKéDEX, so nothing that needs a full one waits on those runs. `src/hoenn_catch_limits.c` (its header says why these settings and not EASY NUZLOCKE, the party limit or the randomizer) has `HoennCatchLimitedRun()`; scripts use `specialvar VAR_RESULT, HoennCatchLimited`.

- **What it opens:** PANGEA's POKéDEX condition, journal entries whose POKéMON the run rules out (`journal.md`, `needs_species`), the ILEX shrine without a CELEBI of your own (`pangea-systems.md`), and SAMSON OAK's survey of the Alolan variants, which gates the Totem battles (`data/scripts/hoenn_catch_limits.inc`).
- **It follows the settings as they are now.** ONE TYPE can be switched at any PC, so switching it on late opens these too; switching it off closes them again, except PANGEA once you've been.
- **Left alone, because nothing waits behind them:** the FORTREE boy's prizes for 100 to 400 catches, the trainer card's star, ELM's and OAK's ratings.
- **Anything new that asks for a full POKéDEX, or for a list of catches, calls it too.**
- **Testing:** `tools/hoenn/emu/playtest23/catch_limited_run.py`.

## SPEED UP (Dec 13)

*Dec 13, Bryan*

`src/hoenn_speedup.c` (its header explains it). OPTIONS (main tab, after TEXT SPEED): OFF / x2 / x3, saved in SaveBlock2's spare option bits (`optionsGameSpeed`, `optionsGameSpeedPaused`; older saves read OFF), and L in the field switches a set speed off and on (`HoennSpeedUpFieldInput`, one hook in `DoCB1_Overworld`; not in L=A mode). `AgbMainLoop` (`src/main.c`) runs the callbacks again after the first pass while another pass still fits before line 160 (estimate: a running average plus a quarter) (`HoennSpeedUpFrameStart`/`HoennSpeedUpExtraPasses`); extra passes see no new presses, and `gHoennSpeedUpPass` makes `RequestSpriteFrameImageCopy` and `RequestDma3Copy` replace or skip a copy already queued. Music, cries and play time keep real time. Off while linked, in the Bug-Catching Contest, a TRAINER HILL challenge, the CYCLING ROAD trial (`FLAG_HOENN_CYCLE_RUNNING`), the credits (`HoennCreditsRolling`) and, since the save (with the setting) loads at boot, the intro and title screen (`HoennIntroRunning` in `src/intro_hns.c`, `HoennTitleScreenRunning` in `src/title_screen.c`; at x3 the intro ended about 2 s early). Measured (walking 90 frames): x2 1.8×, x3 2.7× on Route 29; GOLDENROD x2 1.8×, x3 2.3×; a wild battle's intro 2.8× at x3.

- **Dec 15 fix (Aidan: "inconsistent"):** the estimate used to be the longest recent pass, which is the object-spawning one (~115 lines in GOLDENROD), so towns stalled at ~1.4×. When a sped-up frame's passes run past VBlank, `AgbMainLoop` skips `WaitForVBlank` (`HoennSpeedUpVBlankAlreadyPassed`) instead of throwing the rest of the frame away. The L switch shows SPEED UP OFF / x2 / x3 in the map-name pop-up (`gHoennPopUpText`, `src/map_name_popup.c`; a stray L had looked like the option breaking).
- **New code that times something in real frames (a timer the player races) should turn SPEED UP off the same way.**
- **Test:** `tools/hoenn/emu/playtest23/speed_up_run.py` (pokes SaveBlock2 +0x14 bits 12–14, re-reading `gSaveBlock2Ptr` after a warp since the block moves; counts frames shown twice as `gMain.vblankCounter1` minus play-time frames).

## The name and the title screen (Dec 23, Brock)

- **HS2** ("HS squared") is the game's name: patches are `hs2-*.ups`, the ROM header says `POKEMON HS2`, the first credits page and the guides use it, and the next release notes should. The ROM files are still `pokehns*.gba`, because the tests and scripts look for them. Older release notes keep the name they went out with.
- **The title screen** keeps HnS's HEART & SOUL and adds + HOENN & SEEK below. `tools/hoenn/draw_hs2_titles.py` draws both lines into HnS's two banner sprites (its docstring explains how); `VERSION_BANNER_Y_GOAL` in `src/title_screen.c` goes with it.
- **The version** blinking under PRESS START is ours: **v1.0**, HS2's first (HnS's v2.0.6 before). It's a drawing: a new version needs a new `VERSION` in `draw_hs2_titles.py`. The git tag `1.0` is already taken by Hoenn & Seek 1.0 (Nov), so HS2's needs another name, such as `hs2-1.0`.
- **THE END?** closes the credits after the Johto and Kanto champions and RED, because there's more to come. The credits from PANGEA's HEART, the real ending, still say THE END (`DrawTheEnd` in `src/credits_hns.c`).
- **Tests:** `title_screen_run.py ROM OUT` and `the_end_run.py ROM OUT`, both in `tools/hoenn/emu/playtest23/`.

## Releases

- **Where things stand:** the last build that went out is the playtest build v2.2.1 (Dec 6, `hoenn` at `dd939810`, notes in `hoenn-docs/2.2.1-release-notes.md`). The only GitHub release is 1.0 (tag `1.0`, commit `c0c62f19`); 2.1 and 2.2 were prepared but never tagged.
- **Sessions can't push tags or create GitHub releases** (403), so Bryan publishes by hand from the patches a session sends him.
- **Before a stable release:** every switch in `include/config/hoenn_playtest.h` goes to `FALSE`; the playtest list (`hoenn-docs/playtest-checklist.md`) is worked through; release notes go in `hoenn-docs/`.
- **The patches:** `tools/hoenn/build_patch.sh baserom/emerald.gba` and the same with `--debug` write `dist/*.ups` (git-ignored). The script checks the base ROM's sha1 and round-trips the patch. Never commit a ROM or a patch.
- The build isn't byte-identical to the official HnS 2.0.6 patch (the compiler differs); that patch matches a non-release build's size.
