# POKéGEAR calls, phone rematches and the VS. SEEKER

Read this before you add a phone call, change who can call, or touch trainer rematches or the VS. SEEKER.

- **Event calls** ring once when something happens (`src/hoenn_phone.c` and the chain below).
- **Contact lines** are what BRENDAN, MAY, ETHAN/LYRA or JENNY say when you call them (`src/pokenav_match_call_data.c`).
- **Phone trainers** are the 76 ordinary trainers with rematches; with the VS. SEEKER in the bag, their calls carry news from their area.

**Every new quest, area or battle gets a contact line or an event call, and the line says who told the caller.**

## Event calls and contacts (1.0 part 16d on)

`src/hoenn_phone.c`, scripts and texts in `data/scripts/hoenn_phone.inc`, call IDs in `include/constants/hoenn_phone.h` (one comment per call says who rings and why).

- **How a call rings:** `HoennTryEventCall()` runs from the overworld step hook (`src/field_control_avatar.c`) every 16 steps, outdoors or in caves, never indoors. Test a call on an outdoor route. It needs `FLAG_HAS_MATCH_CALL`. It starts `HoennSeek_EventScript_PhoneEvent` with the call's ID in `VAR_0x8004`; the script plays the call and sets its done flag. After a call the next one waits 16 checks (`EVENT_CALL_GAP`, 256 steps).
- **Brendan & May** are Hoenn & Seek's friends, not Emerald's rivals. Birch gives both numbers with Mudkip (`FLAG_HOENN_BM_PHONE`); they're in Kanto training to battle Red until you beat Wallace. Their contacts are HnS's `MC_HEADER_BRENDAN`/`MAY`, turned into `MC_TYPE_NPC` entries in the HnS branch of `src/pokenav_match_call_data.c`. When you call them you get the highest line whose flag is set, so the call flags double as stages.
- **Badge calls:** May at the 1st Hoenn badge, Brendan at the 4th, May at the 8th. Only the highest reached rings; lower ones are marked done.
- **ELM's escapee call** (`HOENN_CALL_ELM`; one of his lab starters got loose) needs `FLAG_BADGE01_GET`, and then either `FLAG_BADGE02_GET`, or his EGG (`FLAG_RECEIVED_TOGEPI_EGG`) and not being in VIOLET (Bryan, Dec 13: it rang straight after VIOLET's own EGG call). `HOENN_CALL_STARTER_FOUND` rings once it's with you and you've left the event's map (`HoennOnStarterEventMap`).
- **WALLY** registers after his Victory Road battle (`HoennSeek_EventScript_VRWally`, kept through `gen_hoenn_trainers.py` by the curation file's `script_swaps`). He's the only special trainer in the random-call pool (`HoennIsCallableSpecialSlot`; he answers one pick in three). His calls are only news since the VS. SEEKER (`HoennPhoneCallText` never arms a rematch): you battle him by talking to him in PROF. BIRCH's lab, and in EVER GRANDE's POKéMON CENTER after H20 (`stories-hoenn.md`). Team `TRAINER_WALLY_VR_5`, fixed Lv 83–87.
- **Every phone line says how the caller knows** (Norman hears every gym result through the League; Birch is Norman's neighbor; Oak calls both dads and talks to Birch weekly; Maxie works with Birch; Brendan & May see Kanto firsthand). In person, the same relationships come up: Norman's gym gate, May's and Brendan's moms, Birch, Maxie's rematch line, Oak.
- **Testing:** random calls are rare; to force one, zero `sMatchCallState.minutes` before every step.

## The event-call chain

`GetDueEventCall` (`src/hoenn_phone.c`) asks each module in turn, and each one ends by asking the next:

phone → `HoennSpeciesDueCall` → `HoennHiddenDueCall` → `HoennLaneADueCall` → `HoennLaneBDueCall` → `Hoenn21LaneADueCall` → `Hoenn21LaneBDueCall` → `Hoenn22LaneADueCall` → `Hoenn22LaneBDueCall` → `HoennStoriesDueCall` → `HoennVsSeekerDueCall` → `HoennGreenDueCall` → `HoennSinnohDueCall` → `HoennOrbsDueCall` → `HOENN_CALL_NONE`

The scripts have the same chain: each module's `HoennSeek_EventScript_PhoneEvent…` is a `switch VAR_0x8004` that ends with a `goto` to the next one. The last is `…PhoneEventVsSeeker` (`hoenn_vs_seeker.inc`).

- **To add a call:** take the next ID from your range in `hoenn_phone.h`, a done flag from your block, a check in your module's `…DueCall()`, a `case` in its script switch, and a journal `heard` if the call tells you about an event. A new module goes after `HoennSinnohDueCall()`.
- **From 2.1 on, a call by Brendan or May must check `FLAG_HOENN_BM_PHONE` itself**: without that flag the chain skips straight to 2.1's calls.
- **IDs:** 0–36 base, 37–69 and 70–99 the 2.0 lanes, 100–129 and 130–159 the 2.1 lanes, 160–179 and 180–199 the 2.2 lanes, 200–229 the 2.3 stories, 230–239 shared (230–233 used). 115 and 161 are retired: don't reuse them.

## Phone rematches (1.0 part 16c)

`gen_hoenn_trainers.py` picks every Emerald rematch trainer (`#else` branch of `gRematchTable` in `src/battle_setup.c`) whose role is battle/hopeful/strong: 36, exactly the 36 normal rematch slots HnS leaves free (`REMATCH_JERRY` … `REMATCH_KIRA_AND_DAN`; HnS reuses the earlier names for Johto trainers). The registered-trainer flags are fixed at `TRAINER_REGISTERED_FLAGS_START + slot` and the next flags follow straight after, so **the enum can't grow**: more Hoenn phone trainers need another flag scheme.

- Their generated scripts (`hoenn_trainers.inc`) register after the first win (Emerald's register text, POKéNAV → POKéGEAR copies as `HoennSeek_Text_Gear_*`) and run Emerald's rematch texts.
- Rematch team = the trainer's last Emerald tier (`_5`, Amy & Liv `_6`), fully evolved by `gen_hoenn_ids.py` (IV 28; `trainer_roles.json` → `rematch`), scaled in-game to the gym-ace level with no gap (`sHoennRematchTrainers`, `GYM_ROLE_REMATCH`): 68–78 by badges, 85 after Wallace.
- Generated: `src/data/hoenn_rematches.h` (included at the end of HnS's `gRematchTable`), `src/data/hoenn_match_call.h` + `_decls.h` (included in `sHnsMatchCallTrainers`, `src/match_call.c`), `data/text/match_call_hoenn.inc` from `data/hoenn/phone_texts.json` (2 general lines + a battle request per trainer; boxes are word-wrapped at 26 columns and two-speaker lines split per speaker).
- Calls come from HnS's engine: the 255-step route counter (same map) or the timed random call. Both need `FLAG_HAS_MATCH_CALL` (0x1F3), which `mkbase.sh` doesn't set: write bit 3 of SaveBlock1 flags byte 0x3E to test.
- Decided: gym leaders and the E4 never call (they rematch when you talk to them). Of the special trainers only Wally does. The other 13 special slots stay free for later.

## Vs. Seeker, part 1: the engine (Dec 18)

*Dec 18; `hoenn-docs/vs-seeker-feasibility.md`*

The expansion's `src/vs_seeker.c` is switched on: `I_VS_SEEKER_CHARGING` (`include/config/item.h`) is 0x2984 = `FLAG_HOENN_VS_SEEKER_CHARGING` (written as a number because the config is read before the flag headers; `src/hoenn_flags.c` asserts they match).

**Everything here only applies while `ITEM_VS_SEEKER` (714) is in the bag.** Without it, phone rematches, the step counter and trainers' facing work as in HnS. The `#if IS_HNS` hooks:

- **Who can be rematched:** `GetRematchTrainerIdVSSeeker` uses HnS's badge-gated picker (`GetRematchTrainerIdFromTable`) for ordinary rematch trainers and returns 0 for leaders, WALLY and the Elite Four.
- **The "wants a rematch" mark:** `trainerRematches[]` is u8 and Hoenn's trainer IDs are 653+, so it stores 1 (`VSSEEKER_REMATCH_MARK`), not the ID, and every check reads it as "nonzero". It is cleared by table slot, and clearing skips the special slots.
- **Answers:** a fought trainer with rematch teams answers 31% of the time at first (`!!`, else `X` for "not today"), one without shows nothing, an unfought one `!`. It works in caves (`src/item_use.c`).
- **Calls:** HnS's route call (`HnsUpdateRouteStepCounter`) and the call text (`SelectMatchCallMessage`) don't arm or ask for a rematch while you hold it.
- **Walking up:** an armed trainer walks up to you only while you hold it (`HNS_VS_SEEKER_APPROACH_OK`, `src/trainer_see.c`). Movement resets only touch rematch trainers (`IsHnsRematchObject`).
- **Test:** `tools/hoenn/emu/playtest23/vs_seeker_run.py [joey|rose|nicolas|phone|calls|charge|all]` (SB1 `trainerRematchStepCounter` +4326, low byte = charge, high byte = recharge steps; `trainerRematches` +4328; `registeredItem` +1178; JOEY is slot 0 (`REMATCH_ROSE`), ROSE 56, NICOLAS 53; JOEY needs `FLAG_HIDE_ROUTE_30_NPCS` clear and `FLAG_MOM_VISITED` set; `TRAINER_REGISTERED_FLAGS_START` is 0x310 in this build, not the header's number; the route counter needs three steps on the map before it counts).

## Vs. Seeker, part 2: getting it, your reputation (Dec 19)

*Dec 19; study notes in `hoenn-docs/vs-seeker-feasibility.md`*

`src/hoenn_vs_seeker.c` (its header explains it), scripts and texts in `data/scripts/hoenn_vs_seeker.inc`.

- **The walk-up:** `LOCALID_HOENN_GOLDENROD_SEEKER_NEIGHBOR` at GOLDENROD (43,15), right of the GYM sign (`OBJ_EVENT_GFX_VAR_E`, trainer type NORMAL, sight 4, the neighbor-town pattern with a flag of its own, `FLAG_HOENN_HIDE_SEEKER_NEIGHBOR`); `HoennUpdateVsSeeker()` (end of `HoennUpdateLeaderWeekends`, every map load) shows it with 3+ JOHTO BADGES, ETHAN or LYRA's number and no Seeker, never during `HoennGoldenrodTakeover()`, and sets `VAR_OBJ_GFX_ID_E` on GOLDENROD only. `check_screens.py`'s GOLDENROD `EXCLUSIVE` group counts it with the townspeople (GOLDENROD's worst screen is the takeover's). `setspeaker SP_NAME_NONE` before a `giveitem` drops a script-set name box on the "Obtained" line (a script-set speaker survives narration).
- **Reputation:** `HoennVsSeekerRematchWon` (one hook in `CB2_EndRematchBattle`'s win branch, so only an armed rematch, once) adds to `VAR_HOENN_VS_SEEKER_WINS` (`HOENN_23_VARS_SPARE` + 7) and sets the slot's bit in `VAR_HOENN_VS_SEEKER_BEATEN_0..4` (the last five Hoenn-stories spare vars, `HOENN_23_HOENN_VARS_SPARE` + 0x0B..0x0F; that thread stops at +0x0A); WALLY's special slot doesn't count. `VSSEEKER_RECHARGE_STEPS` is `HoennVsSeekerRechargeSteps()` in HnS (100, 75 from 10 wins, 50 from 25; the charge checks are `>=` so a shorter recharge works mid-charge, and the old phone-counter guard keeps `VSSEEKER_RECHARGE_STEPS_MAX` 100); `HoennVsSeekerAnswerPercent` (31, 50 from 25, 100 when every regular rematch slot on that trainer's map is beaten again); `HoennVsSeekerSightBonus` (+2 tiles in `GetTrainerApproachDistance` for an armed trainer whose script starts with its `trainerbattle`, from 50 wins, with the Seeker). Journal `VS_SEEKER` (JOHTO page, found = `FLAG_HOENN_SEEKER_GIVEN`, heard from the GOLDENROD granny's `STORY_VS_SEEKER_RUMOR`): its found text uses {STR_VAR_1}/{STR_VAR_2}, which `HoennJournalEntryText` fills for every found entry (`HoennVsSeekerBufferJournal`). Calls `HOENN_CALL_SEEKER_NAME` (230, ETHAN or LYRA at 10 wins, `special HoennVsSeekerBufferRoute` names the map with the most trainers beaten again) and `HOENN_CALL_SEEKER_HOENN` (231, BRENDAN once you carry it in HOENN). Hint lines `STORY_VS_SEEKER_SIGNAL`/`_FAME` (CELADON, SLATEPORT PCs; FAME from 25 wins) and `STORY_SILVER_SEEKER` (INDIGO).
- **WALLY:** once `TRAINER_WALLY_VR_2` is fought, `HoennUpdateVsSeeker` sets `FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY`, clears `FLAG_HOENN_HIDE_LAB_WALLY` and zeroes his rematch byte; `HoennSeek_EventScript_LabWally` goes to `…LabWallyRematch` (YES/NO, `cleartrainerflag` + `trainerbattle_no_intro TRAINER_WALLY_VR_5`); his VICTORY ROAD register line says he'll be at the lab and he fades out; his contact's location is LITTLEROOT TOWN (EVER GRANDE CITY after H20). While H18 or H20 has him elsewhere, `HoennUpdateStoriesWally` hides him at the lab.
- **Test:** `tools/hoenn/emu/playtest23/vs_seeker_part2_run.py [walkup|hidden|wins|owned|sight|wally|calls|all]` (**changing maps with the Seeker clears every rematch byte**, so arm a trainer after the last warp; the walk-up talk is from (42,15) facing right; `pt/birch1.ss` is the Hoenn save for WALLY and BRENDAN's call; JOEY's sight case stands at (27,28), 7 tiles from him).

## Vs. Seeker, part 3: trainer text (Dec 19)

*Dec 19; study notes in `hoenn-docs/vs-seeker-feasibility.md`*

`data/hoenn/seeker_talk.json` (its `_comment` documents it) → `tools/hoenn/gen_hoenn_seeker_talk.py` (in `regen_all.sh` after DAN's) → `src/data/hoenn_seeker_talk.h` + `data/scripts/hoenn_seeker_talk_texts.inc`. One entry per phone trainer (the 40 HnS ones in `sHnsMatchCallTrainers`, `src/match_call.c`, and the 36 of `src/data/hoenn_match_call.h`), keyed by first-battle trainer ID; the generator stops if one is missing or extra.

- **Number line:** one `#if IS_HNS` `call HoennSeek_EventScript_SeekerNumberLine` at the end of `Std_RegisteredInMatchCall` (`data/scripts/trainer_script.inc`, trainer in `VAR_0x8000`), so no trainer script changed: with the VS. SEEKER held (`IsVsSeekerEnabled`) they add their line. No "here's my number" line was rewritten: none promised a rematch call.
- **Small talk:** every phone trainer's talk script has `call HoennSeek_EventScript_RematchTalk` right after its `ShouldTryRematchBattle` goto (the 40 HnS map scripts edited once, Hoenn's through `gen_hoenn_trainers.py`; the seeker-talk generator checks all 76). Once any later tier of their rematch row is fought (`BeatenARematchTeam`), `HoennSeek_RematchTalk` (trainer = `TRAINER_BATTLE_PARAM.opponentA`, which `trainerbattle` loaded even for a beaten trainer) puts the next line in `data[0]` and the talk ends; lines are their old phone small talk with the openings cut, then a re-wrapped copy of their after-rematch line (map texts are local labels, so it's copied; found in the map scripts or `data/text/trainers.inc`). `{STR_VAR_3}` is a Pokémon from the team you last beat, as in calls, so **don't write a line that only fits one species** (ROSE's petals, JOSE's stick were reworded). The turn counter is EWRAM, not saved.
- **Gifts:** `HnsVsSeekerGiftAnswer` (`src/match_call.c`) runs when a trainer answers (`GetVsSeekerResponseInArea`, `src/vs_seeker.c`): a gift trainer finds something 1 time in `HOENN_VS_SEEKER_GIFT_ODDS` (4) and shows `MOVEMENT_ACTION_EMOTE_HEART` instead of !! while a gift is waiting; their own talk script hands it over first (`FLAG_*_HAS_ITEM_HNS`), so the next talk is the armed rematch. With the Seeker held, the route call no longer sets gifts. `gRematchTable` rows are 16 bytes in the ROM (padding after `mapNum`).
- **Test:** `tools/hoenn/emu/playtest23/vs_seeker_part3_run.py [number|talk|gift|hoenn|all]` (`E.fight` mashes A through the overworld scene after a battle, so the number test fights in 4-round chunks and reads the scene with `E.talk`; `talk_to` warps, which clears the Seeker's rematch bytes, so the gift test re-arms WADE before the rematch talk; `E.talk` drops a text seen in the last three, so a rotation is checked over three lines).

## Vs. Seeker, part 4: training days (Dec 19)

Each `seeker_talk.json` entry has `"train": "SAT morning"` (`morning`, `day`, `night`), which the generator turns into the row's `day` (SUNDAY 0) and `time` (`TIME_MORNING/DAY/NIGHT`) and a talk line ("Every SATURDAY morning I'm out here training…", "we" for pairs) before the after-rematch line. `TrainingNow` (`src/hoenn_vs_seeker.c`) makes `HoennVsSeekerAnswerPercent` 100: `TIME_DAY` also covers `TIME_EVENING`, a night counts `HoennNightWeekday()`.

- **TODAY rows** `HOENN_SEEKER_ROW_MORNING/DAY/NIGHT` (0x8016–0x8018, `include/hoenn.h`; `IS_SEEKER_ROW` in `src/hoenn_journal_page.c`, excluded from `IS_PANGEA_ROW`): shown while you hold the Seeker when someone fought, with a team for your badges (`GetRematchTrainerIdVSSeeker`), trains then today; the row opens to its hours and up to 6 "NAME, MAP SECTION" lines. The spread (at most 4 per day and time, one map's trainers on different days, kids never at night) was made by a one-off balancer, not a generator: **edit `train` by hand**.
- **Test:** `tools/hoenn/emu/playtest23/vs_seeker_part4_run.py [answer|evening|night|journal|all]` (answers counted over several Seeker uses with the charge reset and varied waits; the journal shots on SATURDAY with JOEY, GINA and TULLY fought).

## Vs. Seeker, part 5: area-news calls (Dec 19)

`src/hoenn_seeker_news.c` (its header explains it), data in `data/hoenn/seeker_news.json` (its `_comment` documents it) → `tools/hoenn/gen_hoenn_seeker_news.py` (in `regen_all.sh` after the seeker talk) → `src/data/hoenn_seeker_news.h` and the review list `hoenn-docs/seeker-news.md`. While you hold the Seeker, `SelectMatchCallMessage` (`src/match_call.c`, one `else if` before the general texts) asks `HoennAreaNewsText(rematchIdx)`: news from the caller's patch (home map section, sections two connections away, and the sections one warp from those), so the route call and you calling them both carry it; NULL falls back to the old small talk. Topics in order: an unheard journal entry whose rumor names a place there (`places` by hand), in a region you've reached, that a hint line would tell you now (`HoennJournalFlagCanBeHeard`, `src/hoenn_hints.c`) or whose `gates` hold (entries no hint line feeds; not listed = never news); today's swarm (`HoennSwarmToday`); a festival today (`HoennFestivalIsToday`); special weather today then tomorrow (`HoennWeatherCycleAt`, Pangea skipped); a beaten leader's weekend spot (marks `FLAG_HOENN_HEARD_LEADER_*`); an OFFICER JENNY case city (`HoennJennyNewsCity`: briefing or lead out, not during the takeover). Events and leaders mark the journal heard; swarm, festival, weather and JENNY news is told once a day (`sTold`, EWRAM, keyed on `VAR_DAYS`). `HoennMapSecRegionReached` (`src/hoenn_swarm.c`) is `HoennMapRegionReached` by section. The body is the entry's own journal rumor (not a new line per entry, so news and the journal never disagree), between an opener that names the caller's home and a closer, in a voice by trainer class (kid, outdoor, polite, plain; a name with & is `pair`), word-wrapped at run time (`Wrap`, 184 px, two lines a box, a part never ends on a one-word line).

- **A new journal entry becomes news on its own** if its rumor names a place and a hint line feeds it; otherwise give it `places` or a `gate` in `seeker_news.json`, or list it in `skip`.
- **Test:** `tools/hoenn/emu/playtest23/vs_seeker_part5_run.py [event|leader|swarm|jenny|weather|festival|plain|all]` (rings the route call by poking `VAR_ROUTE_STEP_COUNTER_HNS` 254; every event call marked done and `FLAG_DISABLE_TRAINERS` set first; swarm row 3 (ROUTE 42) keeps the swarm out of the way, since an out-of-range row re-rolls).
