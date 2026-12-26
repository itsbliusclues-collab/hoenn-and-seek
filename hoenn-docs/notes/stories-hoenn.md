# 2.3 stories: HOENN (H18–H68)

Read this before you change a Hoenn story, or the towns' NPCs it hooks into. The designs, Brock's answers and his standing rules are in `hoenn-docs/2.3-stories/` (`hoenn.md`, `hoenn-teams.md`, `README.md`). H24–H68 are built; H10–H17 are in `stories-sea.md`.
Read this before you change a Hoenn story, or the towns' NPCs it hooks into. The designs, Brock's answers and his standing rules are in `hoenn-docs/2.3-stories/` (`hoenn.md`, `hoenn-teams.md`, `README.md`). H18–H68 are built; H1–H17 and AQUA and MAGMA's H69–H76 have their own threads (`hoenn-docs/last-content-plan.md`).
# 2.3 stories: HOENN (H24–H68, H70–H75)

Read this before you change a Hoenn story, or the towns' NPCs it hooks into. The designs, Brock's answers and his standing rules are in `hoenn-docs/2.3-stories/` (`hoenn.md`, `hoenn-teams.md`, `README.md`). H24–H68 and AQUA and MAGMA's H70–H75 are built.
# 2.3 stories: HOENN

Read this before you change a Hoenn story, or the towns' NPCs it hooks into. The designs, Brock's answers and his standing rules are in `hoenn-docs/2.3-stories/` (`hoenn.md`, `hoenn-teams.md`, `README.md`). All of them are built. H10–H17 have their own file, `stories-sea.md`, and H69 and H76 are in `orbs-story.md`.

**How a story is built:** like Kanto's (`stories-kanto.md`, top), with `src/hoenn_stories_hoenn.c` (`HoennUpdateStoriesHoenn()` runs first in `HoennUpdateStories`), `data/scripts/hoenn_stories_hoenn.inc` and `HOENN_23_HOENN_FLAGS`. Trainers are `LATE_TRAINERS` slots named M–Z. Tests: `tools/hoenn/emu/playtest23/hoenn_stories_h<N>_run.py [story|all]`.

## Line 1: H24, H25, H26, H28, H29

*Dec 12, Brock*

LITTLEROOT to PETALBURG WOODS. Flags `HOENN_23_HOENN_FLAGS` + 0x00–0x13, daily + 0/1.

- **H24:** BIRCH's script `call`s `HoennSeek_EventScript_BirchPages` after his journal call; six bg pages on ROUTES 101–103 (`HoennSeek_EventScript_Page1..6`, no-ops until he asks), `specialvar HoennPagesFound`.
- **H25:** MIA and PIA (`LOCALID_HOENN_TWIN_MIA/PIA` + two WINGULL `StoryMon`s) at ROUTE 103 (12–13,8–9), mornings; the race's winner is `specialvar HoennTwinsRaceWinner`; the third morning is `TRAINER_MADELINE_2` (a two-Pelipper double, progress ladder).
- **H26:** `HoennSeek_EventScript_MaysMom` `call`s `…MaysMomRecipe`; `special HoennGiveRecipePokeblocks` adds five blocks (`AddPokeblock`).
- **H28:** NPC followers are off in this save layout, so the researcher only "follows" by `FLAG_HOENN_RESEARCHER_FOLLOWING` (cleared on any other map) and reappears at the north exit's coord triggers (14–15,6).
- **H29:** three SHROOMISH (`LOCALID_HOENN_SHROOMISH_N/E/W`, consecutive local IDs) round (43,10) on ROUTE 104's special weather day; the trigger checks `specialvar HoennShroomishFacingIn` (two of three facing in).
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h1_run.py`.

## Line 2: PETALBURG, RUSTBORO, RUSTURF (H27, H30, H31, H32)

*Dec 12, Brock*

Flags `HOENN_23_HOENN_FLAGS` + 0x14–0x26; journal 169–172.

- **H27:** RANDALL (PETALBURG GYM 1F, `LOCALID_HOENN_GYM_RANDALL`) `call`s `HoennSeek_EventScript_RandallBreeder` after his `trainerbattle_single` (needs `FLAG_HOENN_STAMP_GYM_5`); NORMAN `call`s `…NormanBreeder` after his gate: `GetLeadMonFriendshipScore` == `FRIENDSHIP_MAX` blesses and ends the talk, otherwise `FLAG_HOENN_BREEDER_NORMAN_NEED`. His shop is a second RANDALL object in `PetalburgCity_House1` (the six POWER items, `pokemart`).
- **H30:** the courier on ROUTE 116 (44,11) and his box in the west grass (8,14) with a ZIGZAGOON guarding it (9,14) (Dec 25, Aidan: it was an unmarked search spot, and players looked for the ZIGZAGOON he blames). Both share `FLAG_HOENN_HIDE_COURIER_BOX`: his script clears it, the update works it out on each load. A save made on ROUTE 116 before the change gets them after leaving the route once. Test: `courier_zigzagoon_run.py`.
- **H31:** ROXANNE and her student in `RustboroCity_PokemonSchool` on TUESDAY mornings with her BADGE; the update sets `FLAG_HOENN_WEEKEND_GYM_ROXANNE` while the class is on (it runs after the weekend update), so she's never in two places. `specialvar HoennLeadWeakToStudent` (lead weak to ROCK or GROUND, `GetOverworldTypeEffectiveness`); the student is `TRAINER_NICOLAS_2` (LATE_TRAINERS). Both scripts check `FLAG_HOENN_CLASS_DONE` first, or a second talk restarts the battle.
- **H32:** WANDA's boyfriend's script is a map.json swap; three `BREAKABLE_ROCK`s and a WHISMUR in RUSTURF's east end (hidden until he asks and once done). `HoennSeek_EventScript_RingRock` copies the field ROCK SMASH (using `field_move_scripts.inc`'s local labels) without the wild encounter; the third refuses while the WHISMUR is out.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h2_run.py [breeder|courier|school|ring|all]`.

## Line 3: DEWFORD and ROUTES 108–109 (H33, H34, H36)

*Dec 12, Brock*

Flags `HOENN_23_HOENN_FLAGS` + 0x27–0x31; journal 173–175.

- **H33:** the tour kid (`LOCALID_HOENN_TOUR_KID`, DEWFORD (8,2); lower tiles had you talk from under the GYM roof or the bushes, which drew over the player) and the tourist (`LOCALID_HOENN_TOURIST`, GRANITE CAVE B1F (14,22), shown once he's asked); her script checks `FLAG_SYS_USE_FLASH`.
- **H34:** BRAWLY's weekend entry in `leader_weekends.json` takes `"chain": "HoennSeek_EventScript_SurfSchool"` (a `return` script that sets `VAR_RESULT`, TRUE when it spoke); the student (`LOCALID_HOENN_SURF_STUDENT`, ROUTE 108 (47,9), elevation 1, talked to from the water) is shown only while BRAWLY is at his spot (`FLAG_HOENN_WEEKEND_SPOT_BRAWLY` clear).
- **H36:** one `call HoennSeek_EventScript_SeashoreDrink` in Emerald's `Route109_SeashoreHouse_EventScript_Owner`, after `faceplayer`; the house's own regulars were curated to NPCs, so the owner runs three back-to-back `trainerbattle_no_intro`s (`TRAINER_NICOLAS_3`/`MADELINE_3`/`NICOLAS_4` = DWAYNE/JOHANNA/SIMON, LATE_TRAINERS, `cleartrainerflag` first), then gives TM116, sets `FLAG_DEFEATED_SEASHORE_HOUSE` and `goto`s Emerald's 6 SODA POP.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h3_run.py [cave|surf|drink|all]`.

## Line 4: DEWFORD's trend, SLATEPORT (H35, H37, H38)

*Dec 12, Brock*

Flags `HOENN_23_HOENN_FLAGS` + 0x32–0x3B, weekly + 0, vars + 0..2; journal 176–178.

- **H35:** `HoennTrendUpdate()` (end of `HoennUpdateStoriesHoenn`, and one `#if IS_HNS` hook after `SortTrends` in `UpdateDewfordTrendPerDay`, `src/dewford_trend.c`, since the daily sort could move it) rolls a phrase once per week (`VAR_HOENN_TREND_WEEK` = `VAR_HOENN_WEEK_SEEN`; words in `VAR_HOENN_TREND_WORD_1/2`, a CONDITIONS word + a LIFESTYLE or HOBBIES word) and keeps it in trend slot 0, so Emerald's own DEWFORD people say it. The trend boy outside (`HoennSeek_EventScript_TrendBoy`, DEWFORD (1,6)) opens the EASY CHAT trend screen (`EASY_CHAT_TYPE_TRENDY_PHRASE`); one `#if IS_HNS` hook in `SetSpecialEasyChatResult` (`src/easy_chat.c`) passes the words to `HoennTrendSubmitted` (`VAR_0x8005/6`), then `special HoennTrendStart` sets them for the week (`FLAG_HOENN_WEEKLY_TREND_SET`). Five town NPCs (map.json swaps `HoennSeek_EventScript_Trend<Town>`) say it when `specialvar HoennTrendTurn` (an EWRAM toggle) is TRUE, their own script otherwise.
- **H37:** the NAME RATER, the SLATEPORT POKéMON CENTER sailor and the shipyard house's POKéFAN are map.json swaps that fall back to their own scripts before and after; the pick is a `dynmultichoice` (WINGULL right).
- **H38:** the market's generated ZIGZAGOON pet became `LOCALID_HOENN_MARKET_SKITTY` (graphics SKITTY, flag `FLAG_HOENN_HIDE_MARKET_SKITTY`, which the update clears on every load); after it bolts (`FLAG_HOENN_SKITTY_RAN`) the update moves its template to the beach (29,58) with `SetObjEventTemplateCoords` (object templates are loaded before the story update runs, so it takes effect on that map load) until the crate (sign bg event (31,58)) is searched. The people's-pet generator re-dealt SLATEPORT's pets after the ZIGZAGOON left its list.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h4_run.py [trend|names|skitty|all]` (EASY CHAT: the trend screen opens prefilled with the week's phrase; A on word 1, A on a group, A on its first word, DOWN, RIGHT ×2 to OK, A, YES).

## Line 5a: MAUVILLE's lights (H39, H40)

*Dec 13, Brock*

Flags `HOENN_23_HOENN_FLAGS` + 0x3C–0x45 (+ 0x46 `FLAG_HOENN_HIDE_APPRENTICE`); journal 179–180.

- **H39:** one `call HoennSeek_EventScript_WattsonLights` in `MauvilleCity_Gym`'s WATTSON script, after his THUNDERBOLT check (it returns unless it spoke). The pack (`LOCALID_HOENN_PACK_MANECTRIC` (34,5) + three ELECTRIKE) is in `NewMauville_Inside`'s generator room, shown from `FLAG_HOENN_LIGHTS_TOLD` until `FLAG_HOENN_LIGHTS_BEAT`; the leader is a scaled wild battle with `FLAG_NO_WILD_CATCHING`, and a win `warp`s you to ROUTE 118 (52,12), where the pack sits in the grass (`FLAG_HOENN_HIDE_PACK_118`). WATTSON then gives TM119 and sets `FLAG_HOENN_LIGHTS_DONE`, **K28's hand-off flag** (SURGE's side checks it).
- **H40:** the apprentice (`LOCALID_HOENN_APPRENTICE`, `NewMauville_Entrance` (6,4)) after the pack is gone; three sign panels (2,9), (21,14), (28,33) only take while Emerald's switch has the right circuit live (`VAR_TEMP_1`/`VAR_TEMP_2`, the map's own colour switch vars), `specialvar HoennPowerPanelsDone` counts them.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h5_run.py [lights|wiring|all]` (`E.where` returns a map **name**; `fight()` without `hp=`, looped until the battle ends: re-poking HP 1 kept MANECTRIC alive).

## Hoenn ends of K26, K27, K29 (Dec 13)

These stories run across both regions; their Kanto ends are lines 6b and 6c of `stories-kanto.md`. Every hand-off flag is in `hoenn_events_2_3.h` (Hoenn flags + 0x4A–0x52, vars + 4..6; "set by Kanto" marks the flags the Kanto scripts set).

- **K26:** one `call HoennSeek_EventScript_LanetteLink` in LANETTE's script (after `FLAG_HOENN_LINK_DISK`: the test, `FLAG_HOENN_LINK_TESTED`; after `FLAG_HOENN_LINK_DONE`: the DUBIOUS DISC); her PC's two bg events run `HoennSeek_EventScript_LanettePC` (a scaled wild DITTO once `FLAG_HOENN_LINK_BILL_HALF`; caught or knocked out = done; her own PC text otherwise). LANETTE is only home after Emerald's FALLARBOR POKéMON CENTER scene.
- **K27:** `VAR_HOENN_FEUD` = `HOENN_FEUD_*`, shared by both ends (Kanto moves 0→1, 2→3, 4→5→6; Hoenn 1→2, 3→4); one `call HoennSeek_EventScript_ChairmanFeud` in SLATEPORT's chairman script before his contest check; `special HoennFeudRecordLead` stores the lead's personality (`VAR_HOENN_FEUD_MON_LO/HI`, lead at `FRIENDSHIP_MAX`) and `specialvar HoennFeudSameMon` is the Kanto end's check; at DONE the five scarf flags clear and `VAR_SLATEPORT_FAN_CLUB_STATE` goes back to 1.
- **K29:** one `call HoennSeek_EventScript_CozmoMoonRock` in `HoennSeek_EventScript_CozmoThanks` (after the meteorite); `FLAG_HOENN_COZMO_TRIP` hides him (`FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO`, set by `HoennUpdateStoriesHoenn` until `FLAG_HOENN_COZMO_HOME`); his wife's hint entry has a `first` script; the display is two sign bg events on the cabinet (0–1,1).
- `HOENN_K29_KANTO_BUILT` (`hoenn_events_2_3.h`) gates his departure with a `#if`; it's `1` since K29's Kanto end was built.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_kends_run.py [link|feud|cozmo|all]` (COZMO and his wife wander: `talk_to`, and his hint line takes every other talk).

## Line 5b: RYDEL and the bard (H41, H42)

*Dec 13, Brock*

Flags `HOENN_23_HOENN_FLAGS` + 0x47–0x49 (bard) and + 0x53–0x58, weekly + 1, vars + 3, + 7, + 8; journal 181–182; `DECOR_PONYTA_DOLL` 138.

- **H41:** Emerald's ROUTE 110 challenge already works in HnS (the north gate's bike check passes on HnS's bike in R gear); one `#if IS_HNS` line in `FinishCyclingRoadChallenge` (`src/field_specials.c`) passes the frames and bumps to `HoennRydelRunDone`, which keeps the run (tenths in `VAR_HOENN_RYDEL_TIME`) once RYDEL has told you. RYDEL's script `call`s `HoennSeek_EventScript_RydelBoard` after `faceplayer`; `specialvar HoennRydelJudge` sets `VAR_0x8005` (target met, prize not taken), `0x8006`/`0x8007` (new time/clean record) and clears the run.
- **H42:** `GetCurrentMauvilleOldMan()` (trainer-ID based) decides the bard: `HoennUpdateStoriesHoenn` sets `FLAG_HOENN_HIDE_STORY_BARD` when he is one, else the visiting bard stands in MAUVILLE's POKéMON CENTER (4,4); both `call HoennSeek_EventScript_BardStory`. Each town sign's script starts with `call HoennSeek_EventScript_BardSign<Town>`; words are 2 bits a town in `VAR_HOENN_BARD_WORDS` (`HoennBardSetWord`, `HoennBardWordCount`, `HoennBardBufferVerse`); `HoennRadioBardSong` is a `radio_segments.json` native.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h5b_run.py [rydel|bard|all]` (the ride pokes `VAR_CYCLING_CHALLENGE_STATE` 2 after the warp, the map load clears it; `sBikeCyclingTimer` and `gBikeCollisions` then step onto (28,92); the old man's job is SB1 + 11400).

## Line 6: H43, H45, H46

*Dec 13, Brock*

Flags `HOENN_23_HOENN_FLAGS` + 0x59–0x63, weekly + 2; journal 183–185; story trainers `TRAINER_PABLO_2..5` (VICTOR, VICTORIA, VIVI, VICKY, `LATE_TRAINERS`).

- **H43:** ROUTE 117 is over its object budget, so on FRIDAY nights (`HoennNightWeekday`) `special HoennVolbeatShowPrepare` (first line of its OnTransition) rewrites the RAM templates of the day-care yard's four Pokémon (`LOCALID_HOENN_YARD_MON_1..4`, script `HoennSeek_EventScript_Route117YardMon`) into the dancers before they spawn; the next map load copies the header's back. `specialvar HoennVolbeatShowRole` (NONE = their usual `OWMon` talk, DANCER, DIM; species in STR_VAR_1) checks the live template's graphics, so a show that began after you arrived doesn't count. The PRETTY PETAL owner `call`s `HoennSeek_EventScript_PetalVolbeatFlower` (FLOWER, then TM114 once DONE).
- **H45:** VICTOR's script `call`s `HoennSeek_EventScript_WinstrateVictor` after setting `VAR_0x8008` (re-set after the battles: `FaceOriginalDirection` reads it); VERMILION port's woman `call`s `…PortWinstrateLetter` before K10's letter script.
- **H46:** ROUTE 112 is in `weather_cycles.json` (rain, offset 2: stage 0 is its rain day); `specialvar HoennIsCableCarClosed`. Each station's attendant `call`s `…CableCarClosedBottom`/`Top`; the family is two objects in each station (`FLAG_HOENN_HIDE_CABLE_TOP`/`BOTTOM`, set by `HoennUpdateStoriesHoenn` from `FLAG_HOENN_CABLE_LEADING`, which it clears off the five maps of the way down).
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h6_run.py [volbeat|winstrate|cable|all]` (the flower owner stands at (4,6) until you've met her and have three BADGES; the station attendants are talked to from (6,7)).

## Line 7: the NUMEL caravan (H44)

*Dec 13, Brock*

The oasis is `Route111_Oasis_hoenn`. Flags `HOENN_23_HOENN_FLAGS` + 0x64–0x66; journal 186.

- **H44:** the caravan is a follow-the-lights path (`NUMEL_CARAVAN` in `light_paths.json`, `LOCALID_HOENN_CARAVAN_NUMEL`, `VAR_TEMP_7`); **a path may name a `scatter_script`** (`gen_hoenn_lights.py`, `HoennLightPath.scatterScript`), run instead of `HoennSeek_EventScript_LightsScatter` when you lose it. ROUTE 111's OnTransition shows it in the morning until `FLAG_HOENN_OASIS_FOUND`; its OnLoad draws the crack (`HOENN_METATILE_OASIS_CREVICE`, a door tile at (34,102), warp 5) once found.
- **Arriving on a door tile always faces south and walks a step south** (`GetAdjustedInitialDirection`, `Task_ExitNonAnimDoor`), so a door set in a cliff face can't be the way back out: the oasis's exit triggers `warp MAP_ROUTE111, 33, 102` (a plain tile beside it) instead of using the warp.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h7_run.py` (pokes `FLAG_HAS_MATCH_CALL` off: an event call stopped the walk mid-trail; `next_week`, a warp, then `set_hour`, or the hour doesn't apply).

## Line 8: FALLARBOR and METEOR FALLS (H47, H48, H49)

*Dec 13, Brock*

Flags `HOENN_23_HOENN_FLAGS` + 0x67–0x6E, weekly + 3, vars + 9..+0x0B; journal 187–189.

- **H47:** one `call HoennSeek_EventScript_GlassOrders` at the top of `HoennSeek_EventScript_GlassWorker` (workshop state 2–9); each customer's script starts with `setvar VAR_0x8004, n` + `call HoennSeek_EventScript_GlassDelivery` (returns unless `VAR_HOENN_GLASS_ORDER` is n; `HOENN_GLASS_DELIVERED` 0x10 = waiting to be paid); the next customer is `VAR_HOENN_GLASS_DONE` % 5.
- **H48:** one `call HoennSeek_EventScript_CozmoMeteor` at the top of `HoennSeek_EventScript_CozmoThanks` (before K29's call); `VAR_HOENN_STORY_METEOR` = `HOENN_METEOR_*`.
- **K29's trip waits for H48:** COZMO's talk plays H48 until its reward, and only then offers MT. MOON; a test of K29 pokes `VAR_HOENN_STORY_METEOR` to `HOENN_METEOR_DONE_TAKEN` (4) first.
- **H49:** ROXANNE's weekend `chain` is `HoennSeek_EventScript_RoxanneFieldTrip`; the student shows while `FLAG_HOENN_WEEKEND_SPOT_ROXANNE` is clear.
- **METEOR FALLS 1F's SOLROCK and student are Emerald's two hidden MAGMA grunt objects** (screen budget unchanged); their old flag `FLAG_HIDE_METEOR_FALLS_TEAM_MAGMA` was only named in that map.json and `newgame_overrides.json` (which `gen_hoenn_ids.py` doesn't scan), so it is named in a comment in `hoenn_stories_hoenn.inc`, or the remap drops it.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h8_run.py [glass|meteor|trip|all]` (the crater is walkable: a sign there is read facing it from beside, since a tap in the direction you already face walks).

## Line 9: LAVARIDGE and MT. CHIMNEY (H50–H53)

*Dec 13, Brock*

Flags `HOENN_23_HOENN_FLAGS` + 0x6F–0x7A, daily + 2/+3, weekly + 4, var + 0x0C; journal 190–193; story trainer `TRAINER_MIGUEL_2` (BLAISE, `LATE_TRAINERS`).

- **H50:** one `call HoennSeek_EventScript_FlannerySpar` in FLANNERY's GYM script (after her BADGE; it clears `TRAINER_FLANNERY_1`'s flag and runs `trainerbattle_no_intro`, one a day, `VAR_HOENN_STORY_GRANDPA` ASKED 1 → READY 4 → WATCHED 5 → DONE 6). BLAISE stands at GYM 1F (17,16): **the gym-rug generator moves LAVARIDGE GYM 1F's objects right**, so an object written at x 16 lands at 17; check the tile after `regen_all.sh`. FLANNERY's weekend entry takes `"chain": "HoennSeek_EventScript_FlanneryWeekendGrandpa"`. BLAISE has sprites of his own (Dec 22, Aidan): EXPERT M with red robes and gray hair (drawn on for the overworld sprite, where EXPERT M is bald), `OBJ_EVENT_GFX_BLAISE` and `TRAINER_PIC_FRONT_BLAISE`, both drawn by `tools/hoenn/draw_blaise_sprites.py` (change the colors there, not in the PNGs). Test: `blaise_sprite_run.py`.
- **H51:** one `call HoennSeek_EventScript_EggWomanSecond` in the egg lady's received-egg branch; `giveegg SPECIES_HAPPINY` (HAPPINY is one-of-a-kind, so `distribution.json` lists this file as a CHANSEY-family source).
- **H52:** LAVARIDGE's hot spring GRUMPIG (3,3) and the SPOINK that takes its tile (a `stack_exceptions.json` entry: never out together), the pass SPOINK at JAGGED PASS (19,20).
- **H53:** one `call HoennSeek_EventScript_CookieStand` in MT. CHIMNEY's cookie lady's script and `HoennSeek_EventScript_MartFlour` in FALLARBOR MART's woman; the lady is shown again (`FLAG_HIDE_MT_CHIMNEY_LAVA_COOKIE_LADY` cleared by `HoennUpdateStoriesHoenn`).
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h9_run.py [grandpa|egg|spoink|cookie|all]` (talk to BLAISE from (16,16) facing right; a talk that ends in a battle needs A pressed through the last box before `fight`).

## Line 10a: FORTREE (H54, H55)

*Dec 13, Brock*

Flags `HOENN_23_HOENN_FLAGS` + 0x7B–0x88, daily + 4; journal 194–195.

- **H54:** FORTREE's KECLEON object is Emerald's invisible one (`LOCALID_HOENN_KECLEON_SHOP`, moved to (8,13), flag 0; its old flag `FLAG_HIDE_FORTREE_CITY_KECLEON` is still named in `hoenn_new_game.inc`).
- **`MOVEMENT_TYPE_INVISIBLE`'s Step0 hides an object again whenever its movement restarts**, so after `Movement_KecleonAppears` the script runs `special HoennKecleonShopReveal` (live object and template to `MOVEMENT_TYPE_FACE_DOWN`), and `HoennUpdateStoriesHoenn` sets the template on later loads. The three SABLEYE take one hide flag each (map.json flags can't be `FLAG + n`).
- **Item prices:** `GetItemPrice` (`src/item.c`, `#if IS_HNS`) asks `HoennItemPrice`, which caps the shop's nine items at 10,000 everywhere, so no MART buys one back for more than the KECLEON sells it.
- **H55:** one `call HoennSeek_EventScript_WinonaSwablu` in WINONA's GYM script after the AERIAL ACE check; the clifftop SWABLU is hidden while the SATURDAY chorus is out (it would scatter the chorus scene). The bridge wings are two sign bg events on walkable bridge tiles, `random 6` + `ITEM_HEALTH_FEATHER` (the six wings are consecutive IDs).
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h10a_run.py [kecleon|swablu|all]` (KECLEON talked to from (8,14) facing up; the DEVON SCOPE is given into bag pocket 5).

## Line 10b: the WEATHER INSTITUTE and the post (H56, H57, H58)

*Dec 13, Aidan*

Flags `HOENN_23_HOENN_FLAGS` + 0x89–0x93, daily + 5, weekly + 5/+6, vars + 0x0D/+0x0E; journal 196–198; story trainer `TRAINER_MIGUEL_3` (SCIENTIST FARREN, `LATE_TRAINERS`, fixed Lv 30, not on the progress ladder).

- **H56:** the 1F worker's script `goto`s `HoennSeek_EventScript_BogReadings`; the gauges (`LOCALID_HOENN_GAUGE_119/120/121`, all on `FLAG_HOENN_HIDE_GAUGES`, which `HoennUpdateStoriesHoenn` clears once he's asked) are `OBJ_EVENT_GFX_MOVING_BOX` (`OBJ_EVENT_GFX_SIGN` never spawns in HnS). ROUTE 120's sits at (38,64), off the bridge: the bridge rows (67–68) draw over an object at elevation 3. `specialvar HoennBogReadings` returns readings **not yet paid for** (`VAR_HOENN_BOG_PAID`), because `goto_if_le VAR_A, VAR_B` can't take a Hoenn var as its value (`scripting.md`). Gauges read `HoennIsSpecialWeatherHere`.
- **H57:** one `call HoennSeek_EventScript_CastformTest` in the 2F scientist's script (after `FLAG_RECEIVED_CASTFORM`); `HoennLeadIsSpecies` with `SPECIES_CASTFORM_NORMAL`; `specialvar HoennCastformRock`. FARREN has his own look (Dec 22, Aidan): `tools/hoenn/draw_farren_sprites.py` recolours the stock SCIENTIST battle picture and Emerald's scientist on the map (brown hair in both, sky-blue tie, a rain cloud over the flask) into `graphics/hoenn/people/farren_*.png`: `TRAINER_PIC_FRONT_FARREN`, `OBJ_EVENT_GFX_FARREN`.
- **H58:** FORTREE House 4's woman `goto`s `HoennSeek_EventScript_PelipperPost`; `VAR_HOENN_POST` = a bit per delivered letter + `HOENN_POST_CARRYING` (0x20) / `HOENN_POST_LATE` (0x40); each recipient's script starts `setvar VAR_0x8004, n` + `call HoennSeek_EventScript_PostLetter` (returns unless carrying); `HoennPostCheckLate` (also run on every map load) makes letters still out in the evening late.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h10b_run.py [bog|castform|post|all]` (the woman wanders: `talk_to` her script; set_weekday doesn't clear daily flags, so the "next day" step pokes `FLAG_HOENN_DAILY_POST`; after `next_week`, a warp before `set_hour`).

## Line 11: LILYCOVE and MT. PYRE (H59–H62)

*Dec 14, Aidan*

Flags `HOENN_23_HOENN_FLAGS` + 0x94–0x9E, daily + 6..+9 (`FLAG_HOENN_DAILY_WATCH_MORNING/DAY/EVENING/NIGHT`), weekly + 7, var + 0x0F; journal 199–202; story trainer `TRAINER_MIGUEL_4` (LESTER, `LATE_TRAINERS`, progress ladder).

- **H59:** the painter (`LOCALID_HOENN_MUSEUM_PAINTER`, MUSEUM 2F (3,3)) and two canvas signs at (1–2,2).
- **H60:** `special HoennPortraitPaint` stores your lead's portrait in `contestWinners[CONTEST_WINNER_HALL_UNUSED_1 - 1]` (a slot nothing else uses); `HoennPortraitShow` + `fadescreen FADE_TO_BLACK` + `showcontestpainting CONTEST_WINNER_ARTIST` shows it on the wall signs (19–20,2), and the script continues afterwards. `VAR_HOENN_PORTRAIT_WEEK` = `HOENN_PORTRAIT_FREE/WAITING/READY`; `HoennPortraitPoster` gives the style's poster (COOL BLUE, BEAUTY SEA, CUTE CUTE, SMART GREEN, TOUGH RED).
- **H61:** one `call HoennSeek_EventScript_LotteryForgery` after `dotimebasedevents` in the LOTTERY clerk's script; each time of day is one watch a day, and `specialvar HoennForgeryWatch` lets a time already watched count again once three are done (so a player who stays at one hour isn't stuck); the third watch walks LESTER (`LOCALID_HOENN_FORGER`, DEPT. STORE 1F (9,6), `FLAG_HOENN_HIDE_FORGER` set on every load) up for the battle. LESTER has his own look (Dec 22, Aidan's pick): the GENTLEMAN made younger, clean-shaven and slimmer in a green suit, `OBJ_EVENT_GFX_LESTER` and `Pic: Lester`, both drawn from the GENTLEMAN's sheets by `tools/hoenn/draw_lester.py` (its `SUITS` table has the colors; `--mock FILE` draws every version side by side).
- **H62:** the visitor (`LOCALID_HOENN_PYRE_VISITOR`, MT. PYRE 1F (15,12)); one `call HoennSeek_EventScript_CaretakerVisitor` after the MAROWAK goto in the SOUL HOUSE caretaker's script; the grave is a sign at MT. PYRE 2F (7,3). Hint NPCs keyed `H59_MuseumWoman`, `H61_StoreGreeter`, `H62_PyrePokefan`.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h11_run.py [dragons|forgery|visitor|all]` (the MUSEUM 2F curator's first-visit scene plays on arrival: settle it before talking).

## Line 12: MOSSDEEP and SOOTOPOLIS (H63–H66)

*Dec 14, Aidan*

Flags `HOENN_23_HOENN_FLAGS` + 0x9F–0xA8; journal 203–206.

- **H63:** the ARON (`LOCALID_HOENN_STEVENS_ARON`, STEVEN's house (9,4)) follows you through `HoennStoriesFollowerOverride`/`HoennStoriesFollowerScript` (`FLAG_HOENN_ARON_FOLLOWING`, checked before K25's JYNX); its mother (`LOCALID_HOENN_GRANITE_LAIRON`, GRANITE CAVE 1F (31,10)) is shown from then on; one `call HoennSeek_EventScript_StevensLetterAron` before the `releaseall` of `HoennSeek_EventScript_StevensLetterEnd` (`hoenn_safari_classic.inc`) adds the P.S.
- **H64:** SHOAL CAVE's old man's hint entry has a `first` script (`HoennSeek_EventScript_ShoalBell`) that ends every talk while he waits for 8 + 8, then returns for good; the bell is a sign on the tree at SOOTOPOLIS (14,45).
- **H65:** a `composed_maps.json` patch puts the bubbles block (0x224) at `Underwater_SootopolisCity` (6,6), and its ON_DIVE_WARP (`HoennSeek_EventScript_UnderSootopolisDive`) `setdivewarp`s to `SootopolisCity_AirPocket_hoenn` (10,17) from that tile, SOOTOPOLIS (29,53) from any other (the map has no `emerge` connection, so `sFixedDiveWarp` decides). The pocket (composed from SEAFLOOR CAVERN's entrance, end of the last map group) has no warps: its ON_RESUME sets the dive warp back to the bubbles and the escape warp to SOOTOPOLIS (12,43), so `check_reach.py` lists WES as unreachable (expected).
- **H66:** one `call HoennSeek_EventScript_DoorGuard` after `faceplayer` in the CAVE OF ORIGIN expert's script and one `call HoennSeek_EventScript_DoorGuardPlace` at the end of `SootopolisCity_EventScript_SetExpertBlockCaveEntrance` (map OnTransition runs after the story update, so the retired spot (14,41) is set there, not in C). Retiring needs `VAR_HOENN_CHAIN_JUAN` == `HOENN_CHAIN_DONE`; he stood on the cave's only path, so the CAVE OF ORIGIN opens with it.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h12_run.py [aron|bell|dare|guard|all]` (a debug warp onto `Underwater_SootopolisCity` starts you diving; the old man is talked to from (19,15), (17,15) is water).

## Line 13: PACIFIDLOG and EVER GRANDE (H67, H68)

*Dec 14, Aidan*

Flags `HOENN_23_HOENN_FLAGS` + 0xA9–0xAC, daily + 0x0A, var + 0x10; journal 207–208.

- **H67:** the reef keeper (`LOCALID_HOENN_REEF_KEEPER`, PACIFIDLOG (19,21), talk from (19,22)); `VAR_HOENN_STORY_REEF` = `HOENN_REEF_*` counts CORSOLA visits (`checkspecies SPECIES_CORSOLA`, one a day, `FLAG_HOENN_DAILY_REEF`); `HOENN_REEF_SHOWN_THREE` is the BIG PEARL owed to a full BAG. The two CORSOLA in the water (`LOCALID_HOENN_REEF_CORSOLA_1/2`, (19,24), (16,24), elevation 1) take `FLAG_HOENN_HIDE_REEF_CORSOLA`, which `HoennUpdateStoriesHoenn` sets until DONE.
- **H68:** `HoennE4OpenHouseToday()` (WALLACE beaten and `GetDayOfWeek()` SUNDAY; `specialvar HoennE4OpenHouse`) decides `FLAG_HOENN_HIDE_E4_OPEN_HOUSE` (SIDNEY (10,6), PHOEBE (10,7), GLACIA (13,6), DRAKE (11,8) in `EverGrandeCity_PokemonCenter_1F`) and `FLAG_HOENN_E4_OPEN_HOUSE_AWAY`, which the table's EXPERT takes (so his generated MEDITITE does too; PHOEBE sits on his chair, a `stack_exceptions.json` entry).
- **The LEAGUE is closed on those days:** the LEAGUE 1F OnTransition `call`s `HoennSeek_EventScript_LeagueSundayArm` before the guards are placed (it clears `FLAG_ENTERED_ELITE_FOUR`, so they block the door again) and the door guard script `call`s `HoennSeek_EventScript_LeagueSundayClosed` after `lockall`.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_h13_run.py [reef|house|all]` (the base save has no Hoenn BADGES: the test pokes 0x1BC0–0x1BC7 before the MONDAY guard check).

## WALLY's way and the MOSSDEEP launch (H18–H23)

*Dec 23, Aidan*

In their own files: `src/hoenn_stories_wally.c`, `data/scripts/hoenn_stories_wally.inc`, `include/constants/hoenn_events_wally.h` (every step, flag and var, with what it means). Flags 0x264C–0x266A (all used), vars 0x7166–0x7167, daily 0x2AAC–0x2AAE, weekly 0x2AEA–0x2AEC, journal 250–255, event calls 209 (WALLY) and 210 (MAY), trainers `TRAINER_ERNEST_2` and `_3`.

- **Who's where:** `HoennUpdateStoriesWally()` runs after `HoennUpdateVsSeeker()`, which would otherwise put WALLY back in the lab on every map load. H18 starts at the lab once he's beaten at VICTORY ROAD.
- **WALLY behind you (H18):** the follower object only knows a species, so he's "species none" and `HoennIsWallyFollowGfx` draws him. Any `applymovement` on someone else puts a follower in a POKé BALL, WALLY too: set `FLAG_SAFE_FOLLOWER_MOVEMENT` first in a scene he's in. Leaving RUSTURF TUNNEL puts him back at its entrance.
- **No coord triggers:** his rests, the WHISMUR, the tunnel's west end and METEOR FALLS for the LUNATONE all come from `HoennWallyOnStep()` (`field_control_avatar.c`).
- **The herb (H19):** out on ROUTE 119's special weather day and the day after. HnS's berry sprouts are blank pictures, so `OBJ_EVENT_GFX_BERRY_TREE_EARLY_STAGES` on a normal object now shows Emerald's sprout (`src/data/hoenn_remedy_herb.h`); berry trees bring their own pictures and don't change.
- **The film (H19)** stays away while BERTHA soaks (WEDNESDAY, FRIDAY, SATURDAY by day and evening): the screen can't hold both, and the herbalist says so. Any other evening, or SUNNY DAY at any time, gets the steam.
- **The HERB SHOP** already sold REVIVAL HERB and ENERGY ROOT, the planned reward, so it adds BIG ROOT, MENTAL HERB, WHITE HERB and POWER HERB.
- **WALLY after H20** lives in EVER GRANDE's POKéMON CENTER: a battle whenever you ask, a prize for the first win each week (`HoennWallyWeeklyPrize`).
- **The LUNATONE (H22)** follows at night only; the first map load after dawn sends it back to the window.
- **The launch (H23):** the first SUNDAY after the day you hand in the parts, not at night, then every fourth SUNDAY (`VAR_HOENN_LAUNCH_WEEK`). The rocket is never shown: a camera object looks up three tiles so the smoke (`HoennLaunchSmoke`) is on screen. The LUNATONE on the building has elevation 13, or the building covers it. That night `HoennDeoxysSignalNight` counts for two.
- **`check_reach.py`** lists four of these: two are scenery, the LUNATONE's way is only blocked by MAGMA's grunts (Emerald's story), and the CAMERUPT can be talked to only while no GRUMPIG is in the spring (the director always can).
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_wally_run.py [home|remedy|road|center|all]` and `hoenn_stories_launch_run.py [gulls|lunatone|launch|calls|all]`. WATTSON is away from his GYM on weekends, so his battery is a weekday test.
## AQUA and MAGMA's small stories (H70–H75)

*Dec 23, Aidan*

In files of their own: `src/hoenn_stories_teams.c` (its header explains the shared hide flags), `data/scripts/hoenn_stories_teams.inc`, `include/constants/hoenn_events_teams.h` (flags 0x24CC–0x24E2, vars 0x7170–0x7171, weekly `HOENN_23_HOENN_WEEKLY` + 0x15). Journal 260–265, call 213, trainers `TRAINER_JACKI_2`–`4`. No new maps and no new save fields.

- **H70 rescues:** the desk is in `AquaHideout_1F` (12,9), after ARCHIE's quest. `VAR_HOENN_RESCUE` holds the call that's out (low 7 bits), solved (bit 7) and how many are paid (high byte). The eight calls go out in order, one a week; the weekly flag is set when you're paid, so an unsolved call waits for you. To add a call, add it at the end of `sRescueMaps`, with a line for the desk and an object on `FLAG_HOENN_HIDE_RESCUE`: old saves then only see the order change.
- **H71 core samples:** `HoennSeek_EventScript_CoreSamples` is the `"first"` script of the MT. CHIMNEY scientist's hint entry. ROUTE 113's digger is only out while his sample is missing.
- **H72 the tour:** offered at the top of the summit's rematch talk. While `VAR_HOENN_TOUR` is 1–4, MAXIE and ARCHIE are hidden at the summit, the camp and the hideout. It isn't offered while H69's var (0x7172) is 1–5, and H69 waits for the tour in turn.
- **H73 the match** is at the top of ROUTE 109, y = 1: further down, the beach's own trainers and BRAWLY's weekend already fill the screen.
- **H74 the jobs:** the two hide flags are always opposite. PETALBURG GYM's pair stands at x = 2 because `gen_hoenn_gym_rugs.py` moves anything right of column 4 one tile on every run.
- **H75 the SHARPEDO** is the light path `SHARPEDO` (`light_paths.json`) on ROUTE 124. ARCHIE's rematch stays available while it's out.
- **The first rescue gives a SEA POSTER**, not the AQUA flag the design names: that decoration would need new art.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_stories_teams_run.py [rescue|cores|tour|match|jobs|sharpedo|call|lost|full|saved|all]`; each part can run at the same time in its own copy of `~/emu` (`HS_EMU`).
## H1–H9: GABBY & TY, the BERRY growers, the lost history, SCOTT

*Dec 23, Aidan*

Own files: `src/hoenn_stories_h1_h9.c` (its header explains the design), `data/scripts/hoenn_stories_h1_h9.inc`, `tools/hoenn/gen_fortree_treehouse.py`. Flags `HOENN_23_HOENN_FLAGS` + 0xAD–0xCC (0xB4 spare), daily + 0x0B–0x0C, weekly + 8, vars + 0x11 (`VAR_HOENN_SCOOP`) and + 0x12 (`VAR_HOENN_GROWERS`), both split into bits because there were no save bytes left; journal 228–235; calls 201 (BRENDAN: SCOTT) and 202 (MAY: GABBY & TY).

- **H1, H2 (scoops):** all twelve of Emerald's GABBY & TY battle scripts `call HoennSeek_EventScript_ScoopTalk` first; it returns until you've beaten them once (`GabbyAndTyGetBattleNum`). Themes and leads are the two tables in the C file: to add a lead, add its row, a theme bit, its texts, its journal step and a crew pair on its map (three bits hold the lead: eight is full). While they're away on a scoop both roadside pairs stay hidden (`ScoopRoads`, from `UpdateLocation`), so they're never in two places. HOENN's TVs say where they are, then show the scoop all week.
- **GABBY & TY's teams:** their six trainer names had no Hoenn IDs, because `gen_hoenn_ids.py` doesn't read `gabby_and_ty.inc`, so they fought with the teams of JOHTO's trainers 51–56. They're in `LATE_TRAINERS` now, and named in a comment in our `.inc` so the scan finds them.
- **H3:** the answers are nine bits of `VAR_HOENN_SCOOP`, read by nine `TV_*` reactions with the `bits` condition (`text-and-hints.md`).
- **H4:** a seed is Emerald's sprout sprite; one flag (`FLAG_HOENN_HIDE_SEEDS`) serves all five maps, set for the map you're loading. The owner's script `call`s `PetalSeeds` after H43's.
- **H5:** counts patches watered in the stage they're in now (`BerryTree.watered`), four of ROUTE 123's twelve. Nothing new stands outside: ROUTE 123 is over the screen budget.
  The WAILMER PAIL works by talking to a patch or by SELECT (`HoennSeek_EventScript_BerryWater`, `hoenn_2_1_lane_a.inc`); HnS had it water without a word, and its watering sprites were BRENDAN's and MAY's in the wrong colors (`tools/hoenn/draw_watering.py` makes the right ones).
- **H6:** the house is a metatile patch on FORTREE's long bridge (OnLoad `HoennSeek_EventScript_DrawTreehouse`, generated) with a warp that's always there and only a door once it's built. The fruit comes from the hidden orchard's tree, any time once TROPIUS has met you.
- **H7:** the skeleton (DESERT UNDERPASS (75,20)) is shut in by three rockfalls, one from the west and two from the east; `check_reach.py` can't see through them. The FOSSIL MANIAC stands at (6,5) after the credits (his OnTransition).
- **H8:** the exhibit is an object (`FLAG_TEMP_11`), the sea lily shows at night once the curator has asked.
- **H9:** one POKéMON and Lv 50 change your party: `SavePlayerParty` before, put back after, and what a POKéMON learned at its own level is kept. The battles are `trainerbattle_earlyrival` (no white-out), so losing costs nothing, on a NUZLOCKE too (`HoennFaintedAreHealedAfter`; test `aidan_fixes_run.py lose`). The plan's "no items" test became "nobody faints": a trainer battle doesn't count items used in a way we can trust.
- **Not leads:** ABSOL and the desert song have quests a film crew would walk into.
- **Test:** `hoenn_stories_h1_h9_run.py [tv|interview|crew|chorus|growers|house|fossil|scouts|local|unhurt|lost|pair|walkin|tvset|calls|reward|all]`. Each part starts from the base save, so copies of `~/emu` can run them side by side.
