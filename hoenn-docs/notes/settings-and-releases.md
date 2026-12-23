# Challenge settings, SPEED UP and playtest switches

Read this before you touch HnS's challenge settings, SPEED UP or anything timed in real frames, or before a release ("Releases", at the end).

## Playtest switches (2.1.2)

`include/config/hoenn_playtest.h` holds switches for playtest builds; **every one goes `FALSE` before a stable public release**, and `build_patch.sh` warns while any is `TRUE`. `HOENN_PLAYTEST_UNLOCK_SETTINGS`: `GetLockPolicy` (`src/challenge_menu.c`) returns `LOCK_FREE` mid-game too, so the PC's CHALLENGES viewer changes every setting both ways (HnS only lets most be loosened, and the Nuzlocke RARE CANDY not at all). What that means mid-game: the randomizer is seeded by the trainer ID, so turning it on randomizes from then on (Pokémon you have stay); a Nuzlocke turned on starts counting from then (and can't start after Red at Mt. Silver: `FLAG_END_NUZLOCKE`); the RARE CANDY option only gives its item on a new game.

- **A party limit below your current party is refused** (an `#if IS_HNS` check in `ProcessLeftRight`, kept with the switch off): day care, gifts and field-move checks only look at the first `GetMaxPartySize()` slots, so the day care would overwrite a Pokémon.
- **Testing:** Violet Pokémon Center's PC is (11,1), stand at (11,2) facing up; CHALLENGES is the third item before `FLAG_SYS_GAME_CLEAR`; R changes tab, R on the last tab is SAVE.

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
