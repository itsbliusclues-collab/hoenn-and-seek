# 2.3 stories: KANTO (K1–K34)

Read this before you change a Kanto story, or anything a story hooks into (FUJI, BLAINE, KOGA, SILVER on ROUTE 22, CINNABAR, CELADON's garden). The designs, Brock's answers and his standing rules are in `hoenn-docs/2.3-stories/` (`kanto.md`, `overview.md`, `README.md`).

**How a story is built:**

- **Code:** `src/hoenn_stories.c` (its header explains it). `HoennUpdateStories()` runs on every map load (from `HoennUpdateLeaderWeekends`) and sets each story's hide flags.
- **Scripts:** `data/scripts/hoenn_stories_kanto.inc`, one section per story. An NPC who already exists gets one `call` in their own script, which returns when the story has nothing for them.
- **State:** `VAR_HOENN_STORY_<NAME>` or flags in `HOENN_23_KANTO_FLAGS` (`ids-and-saves.md` says what's left).
- **Trainers:** unused Emerald rematch slots, appended to `LATE_TRAINERS`; `HoennIsStoryTrainer` puts them on the progress ladder, never below their own level (`trainers-and-levels.md`).
- **Journal:** an entry with `progress` steps. "You still need X" is a `..._TOLD_NEED` flag set by whoever tells you.
- **Tests:** `tools/hoenn/emu/playtest23/kanto_stories_line<N>_run.py [story|all]`; the names in brackets below are its arguments.

## Line 1: CELADON and SAFFRON (K17, K19, K20, K22)

*Dec 12, Brock*

K17 the EEVEE brothers' partner double, K19 COPYCAT's DITTO, K20 HYPNO's naptime (people out only at night), K22 two schools (the street after `FLAG_DEFEATED_SAFFRON_GYM`, the meeting once the four students are beaten). Flags `HOENN_23_KANTO_FLAGS` + 0x00–0x17, var `VAR_HOENN_STORY_EEVEE` (Kanto var + 0).

- **Trainers:** `TRAINER_ANDRES_2/3`, `BENJAMIN_2/3`, `BERNIE_2/3`, `BROOKE_2`.
- **Partner double:** `PARTNER_EEVEE_BROTHER` (7, Wally's back pic) and `HoennScalePartnerMonLevel` (hook on the partner's `CreateMon` in `src/battle_partner.c`: progress ace − 2). TOMMY leads with EEVEE and brings a CUBONE behind it (Aidan, Dec 22: EEVEE alone was too little). The script copies HnS's LANCE double (`SavePlayerParty`, `ChooseHalfPartyForBattle`, `multi_2_vs_2`); the pick-three menu opens with the cursor on CANCEL.
- **K19:** `specialvar HoennDittoShowFace` marks the first unstudied face in your party (`FLAG_HOENN_DITTO_SAW_FIRST` + 0..4: MR. MIME, SNORLAX, GENGAR, MACHAMP, WIGGLYTUFF; base species, so forms count). SAFFRON's night street was 11 palettes with three kid sprites, so the three sleepwalkers share the YOUNGSTER.
- **Emulator:** `tools/hoenn/emu/playtest23/kanto_stories_line1_run.py [ditto|hypno|schools|eevee|all]`.

## Line 2: LAVENDER (K8, K9, K10)

*Dec 12, Brock*

K8 FUJI's SUNDAY families, K9 FUJI's MAROWAK, K10 the waiting maiden. Flags `HOENN_23_KANTO_FLAGS` + 0x18–0x36, weekly + 0, vars + 1..3.

- **K8:** FUJI's granddaughter (`LavenderTown_House1_hns`'s girl) tells you; on SUNDAY (`GetDayOfWeek`, so the clock-settings weekday counts, but the weekly flag means one family per real week) the next family stands in the house; a `dynmultichoice` of three species, `special HoennFamilyAdopt` records the pick (2 bits per family in `VAR_HOENN_FAMILY_PICKS`). Each family's CELADON home (House2, Apartments 3F/2F, the roof house) has the owner plus all three picks as `StoryMon` objects round them; `UpdateFamilies()` shows only the one taken (and keeps the people's-pet generator from giving them another, since a Pokémon is already beside them).
- **K9:** `VAR_HOENN_STORY_MAROWAK` 0–6 (states in the header); FUJI's SOUL HOUSE script `call`s `HoennSeek_EventScript_FujiMarowak` first, which takes over only when the story has a step for him; the caretaker is the SOUL HOUSE's ENGINEER, the burial book is the RADIO TOWER's reference shelf. MAROWAK waits at (4,14) by FUJI's house, not by his door: LAVENDER's night screen had no object to spare nearer. Gift level `HoennStoryGiftLevel` (progress ace − 5, at least 30).
- **K10:** the maiden (KIMONO sprite; no faded palette yet) is on ROUTE 12's pier end at (23,23) all night; the SOUL HOUSE caretaker, then VERMILION port's woman (her script `VermilionPortIndoor_EventScript_Teacher`); a scaled wild GASTLY afterwards.
- **Emulator:** `tools/hoenn/emu/playtest23/kanto_stories_line2_run.py [families|marowak|maiden|all]` (LAVENDER at night shows flavor lines on arrival; the test presses B first).

## Line 3: ROCKET's leftovers (K1)

*Dec 12, Brock*

- **K1** (flags Kanto + 0x37–0x3B): JENNY in VIRIDIAN, once `VAR_HOENN_JENNY_KANTO` is done (`HOENN_JENNY_DONE`) and you have `FLAG_BADGE16_GET`, asks you to open GIOVANNI's safe (`HoennSeek_EventScript_JennyViridian` jumps to `HoennSeek_EventScript_JennySafe` on DONE; without the badge she says her usual done line). Numbers: the GYM statues (their script `call`s `HoennSeek_EventScript_SafeStatue` first), SILPH CO.'s receptionist, a bg event on the GAME CORNER's prize-counter glass (17,3); the safe is a bg event at the GYM's back wall (3,1). Opening it sets `FLAG_HOENN_SAFE_OPEN`, which K2 (GIOVANNI's letter) and K5 (under the MANSION) start from.
- **Emulator:** `tools/hoenn/emu/playtest23/kanto_stories_line3_run.py`.

## Line 4a: K14, K13, K15

*Dec 12, Brock*

Routes, first batch (flags Kanto + 0x3C–0x49).

- **K14:** a mother in `PewterCity_House1_hns`; the girl and a DUGTRIO in `DiglettsCave_Tunnel_hns` (47,43)/(49,43) once told; a scaled wild DUGTRIO; then the girl waits in VERMILION's POKéMON CENTER (12,4) and is home afterwards (three hide flags from `HoennUpdateStories`).
- **K13:** SAFFRON station's engineer (the SUPER NERD, after the train runs) starts it; bg events on the right-hand ticket gate of each station (SAFFRON (138,20), GOLDENROD (17,20)); the third look starts a scaled wild PORYGON holding an UP-GRADE (`HoennTuneWildMon`). The train already rides on the PASS, so "free rides" is a line, as Brock said (symbolic).
- **K15:** ROUTE 11's ENGINEER is the foreman; the tunnel DIGLETT at (30,31) got a script; PEWTER MUSEUM's receptionist lends the map.
- **Emulator:** `tools/hoenn/emu/playtest23/kanto_stories_line4_run.py [lost|rails|diglett|route12|all]`.

## Line 4b: K24, K12

*Dec 12, Brock*

Routes, second batch (flags Kanto + 0x4A–0x4D, weekly + 1, var + 4).

- **K24:** a CLEFAIRY at (13,22) in `MtMoon_Outside_hns`'s sand (shown with the dancers, `FLAG_HOENN_HIDE_CLEFAIRY_DANCE`) and the pile bg at (14,23).
- **K12:** `VAR_HOENN_STORY_GORDON` (`HOENN_GORDON_*`); GORDON + TAUROS at (19,23)/(20,23) on `Route23_hns` (by the side cave), INDIGO's COOLTRAINER hooked (`IndigoPlateau_EventScript_CooltrainerPlain`), ROUTE 2's house gets GORDON, his TAUROS, NELL and her TAUROS. Trainers `TRAINER_BROOKE_3/4`, `CALVIN_2/3` (progress ladder) and `CALVIN_4` (NELL, fixed levels).
- **GORDON's and NELL's sprites (Dec 22, Aidan):** the GENTLEMAN and the LASS recolored, battle picture and overworld: `OBJ_EVENT_GFX_GORDON/NELL`, `Pic: Gordon` / `Pic: Nell`, own palettes, and a name card each (`hoenn_speaker.c`). Colors are the tables at the top of `tools/hoenn/draw_gordon_nell.py`: change them there and rerun it. Other GENTLEMEN and LASSES keep HnS's colors. Shots: `emu/gordon_nell/shots.py`.
- **The pet generator gives a room one pet only:** adding Pokémon objects to ROUTE 2's house made it drop the son-in-law's SWINUB, so the SWINUB is a fixed object (`StoryMon`).
- **Test:** `kanto_stories_line4_run.py [ship|gordon]` (GORDON's steps start from poked states: the auto-battler can stall on a team of six).

## Line 4c: the NUGGET BRIDGE reunion (K31)

*Dec 12, Brock*

**K31:** five trainers (`TRAINER_ROSE_2/3`, `DUSTY_2/3`, `LOLA_2`, progress ladder) and a FAN CLUB recruiter on ROUTE 24's bridge, shown on SATURDAY mornings and days (`FLAG_HOENN_HIDE_NUGGET_FIVE`); the first map load of a SATURDAY clears their trainer flags (`FLAG_HOENN_WEEKLY_NUGGET_RESET`), the NUGGET is weekly (`FLAG_HOENN_WEEKLY_NUGGET_PRIZE`). HnS's own NPC sprites each bring a palette, so busy maps take Emerald sprites on the shared NPC palettes (all six here use `OBJ_EVENT_PAL_TAG_NPC_1`: BUG_CATCHER, WOMAN_1, YOUNGSTER, WOMAN_4, HIKER, FAT_MAN); `check_screens.py`'s EXCLUSIVE has the five vs ROUTE 24's evening CHARMANDER.

- **Test:** `kanto_stories_line4_run.py nugget`.

## Line 4d: ROBIN (K11)

*Dec 12, Brock*

**K11:** ROBIN has one androgynous look whoever you play as (Dec 22, Aidan), is always "they", and battles as a PKMN TRAINER. The sprites are RichardPT and Remer's (credit required: `CREDITS.md`, `data/hoenn/credits.json`), converted by `tools/hoenn/install_robin_sprites.py`: `OBJ_EVENT_GFX_ROBIN` with a palette of its own, `TRAINER_PIC_FRONT_ROBIN`, `TRAINER_PIC_BACK_ROBIN` (five frames, LEAF's throw). The battles still pick `TRAINER_RICKY_2..4` for a boy player and `TRAINER_LOLA_3`, `LOLA_4`, `ROSE_4` for a girl, from when ROBIN was the other gender from you: only the NIDORINA or NIDORINO differs, and saves hold the flags. Low fixed levels, not the progress ladder. `VAR_HOENN_STORY_ROBIN` is `HOENN_ROBIN_*`. ROBIN's call waits a day (`FLAG_HOENN_DAILY_ROBIN`) and rings away from CERULEAN. The PIDGEOT ending is on ROUTE 1, not PALLET (PALLET's screen has no palette left).

- **Test:** `kanto_stories_line4d_run.py` (pokes `FLAG_HAS_MATCH_CALL` and every other call's done flag; the base save owes ELM's call). The sprites, on every map and in both kinds of battle: `robin_sprites_run.py`.

## ROBIN's training and schedule (Dec 12)

*Dec 12, Bryan: "the kid should be weak... double battles with him to help train him"*

After CERULEAN (`HOENN_ROBIN_CERULEAN`), ROBIN, CAMPER DREW and PICNICKER ELLE stand in the fenced yard in front of ROUTE 22's LEAGUE gate ((10,14), (16,14), (16,15), clear of the walk from the fence gap to the ledge gap at (14–15,13); `FLAG_HOENN_HIDE_ROBIN_ROUTE22`, set by `UpdateRobin` until the third session). Once a day (`FLAG_HOENN_DAILY_ROBIN_TRAIN`) you and ROBIN take on DREW and ELLE in a tag battle, the EEVEE brothers' setup (`ChooseHalfPartyForBattle`, `multi_2_vs_2`) with `PARTNER_ROBIN_BOY`/`_GIRL` (8/9).

- **ROBIN grows with training, not with you:** `VAR_HOENN_ROBIN_TRAINED` (Kanto var + 6) counts sessions won; `HoennScalePartnerMonLevel` adds 3 levels a session (38, 41, 44, never past 45) and `HoennPartnerMonSpecies` (hook on the partner's `CreateMon`, `src/battle_partner.c`) makes the PIDGEOTTO a PIDGEOT from the third; DREW and ELLE (`TRAINER_JESSICA_2`/`WINSTON_2`, `LATE_TRAINERS`) are story trainers whose ace is ROBIN's level (`HoennRobinSparAce`, checked before the JENNY role's progress ladder in `src/hoenn_scaling.c`). Rewards: 2 PP UP, the SHARP BEAK (the evolution scene), the MACHO BRACE. The INDIGO call needs all three sessions and comes the day after the third, away from ROUTE 22. Journal steps count the sessions.
- **Test:** `tools/hoenn/emu/playtest23/robin_training_run.py`.
- **Afterwards, a schedule (Dec 12, Bryan):** `RobinPlace()` (`src/hoenn_stories.c`) puts ROBIN on ROUTE 1 at any hour until the RARE CANDY (`HOENN_ROBIN_CALLED`), then (`HOENN_ROBIN_DONE`) on ROUTE 1 with PIDGEOT in the morning, in OAK's lab (`LOCALID_HOENN_ROBIN_LAB` (11,17), at the bookshelf, `FLAG_HOENN_HIDE_ROBIN_LAB`, Kanto + 0x5C) on MONDAY, WEDNESDAY and FRIDAY days and on ROUTE 1 the other days, at their old PALLET spot (13,14) in the evening (without PIDGEOT: PALLET's palettes) and nowhere at night. Each place has its own line.
- **Test:** `robin_schedule_run.py`.

## Line 4e: GIOVANNI's letter (K2)

*Dec 12, Brock*

**K2:** SILVER (`OBJ_EVENT_GFX_SILVER_HNS`) on ROUTE 22 at night once K1's safe is open (`FLAG_HOENN_HIDE_SILVER_LETTER`); GIOVANNI's letter is Brock's approved text, one line per box. YES sets `FLAG_HOENN_LETTER_GIVEN`; either way `HoennSeek_EventScript_SilverBattle` (his INDIGO battle, so the 2.1-08 ladder and milestone teams apply), then `FLAG_HOENN_LETTER_DONE` and 2 STAR PIECES. Afterwards he's outside VIRIDIAN's GYM on MON/WED/FRI nights (`HoennNightWeekday`).

- **Test:** `kanto_stories_line4e_run.py` (both choices).

## Line 4f: the SAFARI (K32, K18)

*Dec 12, Brock*

**K32/K18:** one `call HoennSeek_EventScript_WardenStories` in the SAFARI WARDEN's script (`hoenn_safari_classic.inc`) and one `call HoennSeek_EventScript_TeethKanga` in the KANGASKHAN mother's (`hoenn_lane_b.inc`); each ends the talk when it speaks. K18's stake-out is a `warp` to the BEACH (no SAFARI mode, so the poacher `TRAINER_RICKY_5` is an ordinary battle, progress ladder). The scene runs from the BEACH's ON_FRAME table (`VAR_HOENN_STORY_DRATINI` == STAKEOUT), then warps you back to the gate. The poacher and WARDEN objects show only while that state holds; the DRATINI and DRAGONAIR show at night once DONE.

- **Test:** `kanto_stories_line4f_run.py`.

## Line 4g: K23, K33

*Dec 12, Brock*

**K23:** BILL's GRANDPA's hint entry gets a `first` script (`HoennSeek_EventScript_GrampsDragonite`, `npc_hints.json`). It speaks at night before the story starts, and for the reward. The cape's tip is a bg event on ROUTE 25 (103,23), one step a night (`FLAG_HOENN_DAILY_DRAGONITE`). `VAR_HOENN_STORY_DRAGONITE` is `HOENN_DRAGONITE_*`.

- **K33:** two `BREAKABLE_ROCK` objects plug ROUTE 3's two-tile gap north, plus FORREST, TOMMY and their GEODUDE, shown after `FLAG_DEFEATED_PEWTER_GYM` until `FLAG_HOENN_ROCKSLIDE_DONE`. The second rock uses `checkfieldmove FIELD_MOVE_ROCK_SMASH` (with a fallback, so it never blocks).
- **Test:** `kanto_stories_line4g_run.py`.

## Line 4h: JYNX's way home (K25)

*Dec 12, Brock*

**K25:** the JYNX (SEAFOAM 1F (57,41)) shows only on ROUTE 20's special weather day (`HoennIsSpecialWeatherDay`, in `HoennUpdateStories`). While `FLAG_HOENN_JYNX_FOLLOWING` is set, `HoennStoriesFollowerOverride`/`HoennStoriesFollowerScript` (chained from `HoennFollowerOverride`/`HoennFollowerScript` in `hoenn_lane_b.c`) make the follower a JYNX, and the sailor at `FuchsiaCity_hns`'s south end (22,37) shows. Don't use `FuchsiaCity_Route19_Gate_hns`: no door leads to it (he stood there until Dec 23).

- **Test:** `kanto_stories_line4h_run.py` (`set_weather_stage(..., 3)` = ROUTE 20's fog day).

## Line 4i: the hidden students (K6)

*Dec 12, Brock*

**K6:** JANINE's weekend spot runs `HoennSeek_EventScript_JanineNinjas` first (`"chain"` in `leader_weekends.json`; it ends the talk or returns with `VAR_RESULT` FALSE). The five disguises are talk-to `trainerbattle_single` objects (ABIGAIL_2–5, CAMERON_2); `UpdateNinjas` hides beaten ones and, on the first load of each week, clears their trainer flags and `VAR_HOENN_STORY_NINJA`.

- The box is `OBJ_EVENT_GFX_MOVING_BOX`: `OBJ_EVENT_GFX_SIGN` never spawns in HnS.
- **Test:** `kanto_stories_line4i_run.py` (its `win` presses B between fight chunks: mashing can open a party summary).

## Line 4j: the CYCLING ROAD gang (K21)

*Dec 12, Brock*

**K21:** both CYCLING ROAD gates run HnS's one trigger script (`Gate_CeladonCity_Route16_TriggerScript`); its Enter/Exit branches `call HoennSeek_EventScript_CycleEnter`/`CycleExit`, which ask `specialvar HoennCyclingGate` which gate it is. The clock is the play time (`HoennCyclingStart`/`HoennCyclingFinish` in `src/hoenn_stories.c`: seconds mod 32768 + the frame in two vars, times in tenths, best in `VAR_HOENN_CYCLE_BEST`).

- **DUKE's look (Dec 22, Aidan):** an edit of HnS's BIKER, battle pic and overworld: blond pompadour, shades, purple jacket with a white fur collar, purple bike with a gold crown. `tools/hoenn/draw_duke.py` draws both into `graphics/hoenn/duke/` (`TRAINER_PIC_FRONT_DUKE`, `OBJ_EVENT_GFX_DUKE`, a palette of his own on screen). His starter in ROUTE 16's gate and the road's bikers keep the ordinary sprites.
- **Test:** `kanto_stories_line4j_run.py` (rides one step onto a gate's trigger column with `gPlayerAvatar.flags` poked to the bike, and warps instead of riding the road). `duke_sprite_run.py` shows his sprites from every side and in battle.

## Line 4k: the song of JIGGLYPUFF (K16)

*Dec 12, Brock*

**K16:** seven JIGGLYPUFF objects (one per town, `FLAG_HOENN_HIDE_PUFF_VIRIDIAN` + weekday, set in `HoennUpdateStories`), placed where `check_screens.py` passes (the towns' POKéMON CENTER screens are full: CERULEAN's is at (25,18)). `specialvar VAR_RESULT, HoennLeadStaysAwake` (`src/hoenn_specials.c`). Falling asleep reloads the map in place with `special HoennDebugReloadMap` (it works in release builds too) so it's gone at once.

- **Test:** `kanto_stories_line4k_run.py` (sets the lead's held item through `mon.py`).

## Line 5a: BLAINE's lost quiz (K3)

*Dec 12, Brock*

**K3:** BLAINE's weekend talk has `"chain": "HoennSeek_EventScript_BlaineQuiz"` in `leader_weekends.json`. Scrolls are bg sign events sharing one pattern (`VAR_0x8004` = the scroll's step: lower = silent, equal = advance, higher = repeat the riddle). A bg event on a water tile from a ledge didn't fire in the emulator, so SEAFOAM's scroll is on the wall above the old GYM door (61,37). CINNABAR's NURSE runs `HoennSeek_EventScript_CinnabarNurse` (book step, else the normal nurse).

- **Test:** `kanto_stories_line5a_run.py`.

## Line 5b: bricks for CINNABAR (K4)

*Dec 12, Brock*

**K4:** CINNABAR's map states are tile swaps in its ON_LOAD (`special HoennCinnabarStages`, table `src/data/hoenn_cinnabar_stages.h` from `tools/hoenn/gen_cinnabar_stages.py`, run by `regen_all.sh`; `--png DIR` renders the stages). Blocks are written whole with `MapGridSetMetatileEntryAt` (collision and elevation from the source map). The house's metatiles have grass under them, so the tool copies them into `lavaridge_hns`'s secondary tileset (after its own 100 metatiles, rewritten each run) with CINNABAR's rock underneath. The tool also walks every stage (`check_reach.py`'s rules) and exits 1 if a door can't be reached or a stage cuts anything off (Brock: every building must be walkable into). Objects on the pier's last row (elevation 1) don't collide with the player (elevation 3): the boatman stands one tile up. The house and MART are `buildings.json` rooms (template `mart_viridian` for the MART); their door warps exist from the start but only work once the door tiles are there.

- **Test:** `kanto_stories_line5b_run.py`.

## Line 5c: under the MANSION (K5)

*Dec 12, Brock*

**K5:** `SPECIES_MEWTWO_ARMORED` is appended after the last species (no save struct is sized by `NUM_SPECIES` while `USE_DEXNAV_SEARCH_LEVELS` stays FALSE). It's a MEWTWO form (in `sMewtwoFormSpeciesIdTable`, `randomizerMode` INVALID) with othienka's sprites in `graphics/pokemon/mewtwo/armored/` (front from his clean PNG, seam-carved 80->64; back and overworld cleaned from the preview JPEG; icon from the overworld's front frame on icon palette 2; shiny palette index-matched from the sheet). Battle hooks, only for that species in a wild battle: `Cmd_handleballthrow` turns every ball away (a MASTER BALL goes back into the bag, others are lost), and `HoennArmoredMewtwoBreaks` (called from `Cmd_tryfaintmon` and `battle_move_resolution.c`'s FAINT_BLOCK_FAINT_TARGET, the move path) swaps the faint for `BattleScript_ArmoredMewtwoTeleports` (outcome `B_OUTCOME_MON_TELEPORTED`). `special HoennSetupArmoredMewtwo` makes it (ladder level, at least 70, PSYSTRIKE/AURA SPHERE/IRON DEFENSE/RECOVER). The lab is `CinnabarIsland_Lab_hoenn` (composed from ROCKET HIDEOUT B3F); its stairs are stage 4's cave mouth at CINNABAR (40,20) (Kanto_General 0xA9). FUJI's first page is on the lab's terminal, and CERULEAN CAVE's MEWTWO also needs `FLAG_HOENN_ARMOR_BROKEN`.

- **Test:** `kanto_stories_line5c_run.py`.

## Armored MEWTWO's overworld sprite (Dec 12)

The game uses othienka's own sheet, cleaned: `tools/hoenn/clean_armored_mewtwo_ow.py` (its header explains it) reads his sheet as first imported (`git show 55c176354:…/overworld.png`, from a JPEG preview) and writes `overworld.png` and both palettes. His frame sizes stay as he drew them (Bryan). `tools/hoenn/draw_armored_mewtwo_ow.py` (`--mock OUT.png`) is the other option Bryan saw, a redraw over MEWTWO's own frames; running it overwrites the same files.

- **A new form's overworld sheet needs a rule in `spritesheet_rules.mk`** (`$(GFX) $< $@ -mwidth 4 -mheight 4`, like its base species), or the sprite shows scrambled in game. After adding a rule, delete the old `.4bpp`/`.4bpp.smol`: `make` doesn't rebuild them on a rule change.

## One MEWTWO, PROJECT: M, MEWTWO's choice (Dec 12)

*Dec 12, Bryan*

The lab's MEWTWO is the only one: ROCKET took it the night the MANSION burned. BLAINE needs `FLAG_IS_KANTO_CHAMPION` and `FLAG_HOENN_SAFE_OPEN` (K1's PROJECT: M page; the safe also sets the `ARMOR_LAB` journal heard flag). The boss of the lab is KESSLER, ROCKET's chief scientist (`TRAINER_DALTON_5`, `LOCALID_LAB_CHIEF` at (12,2), sight 1, so he never walks off; his sprites are OgJazz's Dr. Zager, `OBJ_EVENT_GFX_KESSLER` and `Pic: Kessler`, made by `tools/hoenn/install_kessler_sprites.py`, with right-facing frames of his own because of the monocle); ARIANA was arrested in JENNY's VIRIDIAN gauntlet.

- **No pod (Bryan, Dec 12):** the armored MEWTWO (`LOCALID_LAB_MEWTWO`) stands beside him at (13,2); beating him, he orders it to attack (`HoennSeek_EventScript_LabMewtwoAttacks`; after a run, talking to either starts it again). When the armor breaks, `special HoennFlashObjectWhite` (`src/hoenn_stories.c`; local ID in `VAR_0x8004`, flashes in `VAR_0x8005`, then `waitstate`) blends the armored object's own palette slot to white three times and holds it white (it waits out any palette fade first), the script swaps it for `LOCALID_LAB_MEWTWO_FREE` (plain MEWTWO), KESSLER begs it to protect him and it teleports at once; JENNY (`LOCALID_LAB_JENNY`, (12,4)) appears behind a fade for the arrest; both only exist during the scene (`HoennUpdateStories` sets their flags). The CINNABAR cameo (`HoennMewtwoCameoDue`) needs `FLAG_HOENN_ARMOR_BROKEN` and has its own flag, `FLAG_HOENN_MEWTWO_FREED_SEEN` (2.0 saves already have `FLAG_HOENN_MEWTWO_CAMEO`); `HoennMewtwoState` doesn't count pages.
- **Disobedience:** `HoennMewtwoDisobeys(battler)` (`src/hoenn_stories.c`) is TRUE for your own (OT) MEWTWO on the player side while `FLAG_HOENN_CAUGHT_MEWTWO` && `FLAG_HOENN_ARMOR_BROKEN` && !`FLAG_HOENN_MEWTWO_TRUSTS`, not in link, recorded or FRONTIER battles; `GetAttackerObedienceForAction` (`src/battle_util.c`, `#if IS_HNS` block and a `disobeys:` label) lets it act one turn in four and otherwise runs the Gen 3 disobedience with level 100 against obedience 20. `HoennMewtwoNoteBattle` (first line of `BattleMainCB2`) notes if it was on the field at any frame, and `HoennMewtwoAfterBattleUpdate` (`OverworldBasic`) starts `HoennSeek_EventScript_MewtwoWontListen` once no script runs, controls are free and no fade is active. FUJI's journal script `call`s `HoennSeek_EventScript_FujiMewtwo` (`FLAG_HOENN_MEWTWO_FUJI`; `specialvar HoennMewtwoInParty`); Cinnabar's OnTransition arms `VAR_TEMP_5` 2 at night for `HoennSeek_EventScript_MewtwoChooses` (sets `FLAG_HOENN_MEWTWO_TRUSTS`). A MEWTWO caught before 2.3 (caught, armor never broken) gets `FLAG_HOENN_MEWTWO_TRUSTS` on the next map load.
- **Tests:** `kanto_stories_line5c_run.py` (the lab, old saves), `kessler_sprites_run.py` (his sprites, the credits page), `mewtwo_run.py all` (pages, cave, the trust quest).

## Line 5d: ERIKA's garden (K34)

*Dec 12, Brock*

**K34:** ERIKA stands in the lot east of CELADON (54,30) once JENNY's third KANTO case is solved (`VAR_HOENN_JENNY_KANTO` >= 12); she hides the fountain ERIKA while she's there. Ten NPCs sign (7 CELADON, 3 SAFFRON: one `setvar VAR_0x8004, N` + `call HoennSeek_EventScript_GardenSign` line at the top of their own scripts, which only speaks while the petition is open and that name is unsigned) and three seed hooks (the florist through `buildings.json` daily_gift's `first_call`, CERULEAN's granny, the SAFARI WARDEN's story hook). Planting runs `special HoennCeladonGarden` (also the map's ON_LOAD: flowers on x 54/56, y 22-29, kept off the big tree at (53-54,25-26) and a grass row each side, per Brock; soil under the trees) and shows 4 berry trees on the IDs HnS plants but never places (KELPSY_3, QUALOT_3, HONDEW_3, GREPA_3; LUM_2 and TAMATO_3 are still free). Don't warp (`HoennDebugReloadMap`) mid-script to redraw: the warp ends the script; set metatiles + `addobject` + `DrawWholeMapView` behind a fade instead.

- **Test:** `kanto_stories_line5d_run.py`.

## Line 5e: KOGA's study (K7)

*Dec 13, Brock*

**K7:** `VAR_HOENN_STORY_STUDY` (`HOENN_23_VARS_SPARE` + 1), flags Kanto + 0x9B–0xA2. Slides are drawn by `special HoennKogaSlide` (`VAR_0x8004` piece, `VAR_0x8005` step; `sKogaSlides` in `hoenn_stories.c` holds each piece's tiles and what's behind it) with `DrawWholeMapView` between steps; `HoennKogaStudyOnLoad` redraws the open state on both floors. The study map is `FuchsiaCity_House1_2F_hoenn`. Trail: 3 light paths (`KOFFING_BEACH/MOUNTAIN/CAVE`, VAR_TEMP_7/8/9); `HoennKogaTrailPausesSafari()` in `SafariZoneTakeStep` stops SAFARI steps on the map whose KOFFING is out. While the BEACH KOFFING is out its two EXEGGCUTE hide (`FLAG_HOENN_KOFFING_SCARE_BEACH`, an EXCLUSIVE pair in `check_screens.py`: the screen at (17,24) had no room for both). The ledge battle uses `HoennStartScriptedSafariBattle` inside a SAFARI game, `dowildbattle` outside.

- **Test:** `kanto_stories_line5e_run.py` (its `follow()` walks a light path a tile at a time and re-checks the position: input pauses while the light drifts).

## Line 6a: the blackout bet (K28)

**K28:** `VAR_HOENN_STORY_BET` = `HOENN_23_VARS_SPARE+2`, `FLAG_HOENN_BET_DONE` = Kanto + 0xA3 (the planned H23 reads it). SURGE's part is `HoennSeek_EventScript_SurgeBet`, the `chain` of his weekend spot (`leader_weekends.json`); WATTSON's is one `call HoennSeek_EventScript_WattsonBet` (after the bet he says his MOSSDEEP line once, `HOENN_BET_WATTSON_SAID` 10, then his own talk and rematch come back) right after H39's `WattsonLights` call (which returns silently once H39 is done). Leaders leave their GYMs on weekends: the test sets SATURDAY for SURGE and WEDNESDAY for WATTSON.

- **Test:** `kanto_stories_line6a_run.py`.

## Line 6b: BILL & LANETTE, the fan club feud (K26, K27)

**K26:** one `call HoennSeek_EventScript_BillLink` in `HoennSeek_EventScript_BillBirds` (GOLDENROD; HnS's BILL doesn't live on ROUTE 25), BILL's PC bg event (0,1), `FLAG_HOENN_LINK_THANKS` (Kanto +0xA4) unlocks wallpaper 16 `LINKED` (`wallpapers.json`, JOHTO_KANTO set; `HoennWallpaperUnlocked`).

- **K27:** one `call HoennSeek_EventScript_VermilionFeud` in VERMILION's chairman script; the port meeting's objects use `FLAG_HOENN_HIDE_FEUD_PORT`, the club chairman `FLAG_HOENN_HIDE_FEUD_CLUB` (Kanto +0xA5/0xA6, set from `VAR_HOENN_FEUD` in the stories' map-load update).
- **Test:** `kanto_stories_line6b_run.py` (it talks to LANETTE and SLATEPORT's chairman too).

## Line 6c: COZMO in MT. MOON (K29)

**K29:** flags Kanto +0xA7..0xAA (FOUND, HIDE_COZMO_CAVE, HIDE_COZMO_SQUARE, LEADING), set from `FLAG_HOENN_COZMO_TRIP/HOME` in the stories' map-load update. `FLAG_HOENN_HIDE_CLEFAIRY_DANCE` is only decided when you arrive at MT. MOON's square (`HoennSeek_MtMoon_Outside_OnTransition`), so the cave asks the clock itself (`gettimeofday` + `HoennIsItNightWeekday`).

- The lead into the square is a `warp` (the script ends there; COZMO's square object shows while `FLAG_HOENN_COZMO_LEADING`).
- **Test:** `kanto_stories_line6c_run.py` (talks to FALLARBOR's COZMO too; the base save needs `VAR_PEWTER_CITY_STATE` 2 or SILVER battles you in MT. MOON).

## Line 6d: BRENDAN & MAY in KANTO (K30)

**K30:** flags Kanto +0xAB..0xB1 (MET_MAY, MAY_WON, BRENDAN_WON, HIDE_TAG_CAPE, HIDE_TAG_DOJO, KNOT, MET_BRENDAN), hide flags set in the stories' map-load update (weekend + `FLAG_HOENN_BM_PHONE`, cape until the KNOT, DOJO until BRENDAN's win). Partners `PARTNER_BRENDAN_KANTO` 10 / `PARTNER_MAY_KANTO` 11, scaled in `HoennScalePartnerMonLevel` (ace 52 in the file → your progress ace). Story trainers `TRAINER_CRISTIN_2/3` (REID, TESSA) and `TRAINER_DYLAN_2/3` (KOJI, MIKA). MAY leads with BLASTOISE, not BLAZIKEN, which fell to GYARADOS and STARMIE on the first turn (Dec 22).

- **Test:** `playtest23/kanto_stories_line6d_run.py` (17 checks).
- **Never in two places:** after MAY's call (`FLAG_HOENN_BM_BACK_CALLED`) the same update also decides LITTLEROOT's objects: `FLAG_HOENN_HIDE_BM_OUTSIDE`/`_HOME` are set on the weekends a KANTO tag battle is still to do, otherwise outside until `FLAG_HOENN_BEAT_BM`, at home after (test `playtest23/bm_littleroot_weekend_run.py`).
