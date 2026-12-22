# Errands, trades and GREEN

Read this before you add or change an errand (the small jobs people in towns give), an in-game trade, or GREEN's chain. The plan and Aidan's and Brock's decisions are in `hoenn-docs/region-content-plan.md`.

## Errands (Dec 19)

One data-driven engine for the small jobs the talk-only buildings give (108: 40 in Kanto, 40 in Hoenn, 28 in Johto). `data/hoenn/errands.json` (its `_comment` documents every key) → `tools/hoenn/gen_hoenn_errands.py` (in `regen_all.sh` after the buildings) → `include/constants/hoenn_errands.h`, `src/data/hoenn_errands.h` (read by `src/hoenn_errands.c`, whose header explains the states) and `data/scripts/hoenn_errands.inc`.

**Adding one:**

1. An entry in `errands.json`: giver, region, repeat (once, daily or weekly), what it needs, the reward, the texts. The generator hands out its flags and locks them in `data/hoenn/errand_flags.json`; never edit or reuse one.
2. The giver's own script `call`s `HoennSeek_EventScript_Giver_<GIVER>` right after `faceplayer` (a generated building's NPC names it as `first_call` in `buildings.json`). It tries that giver's errands in order and returns when none has anything to say, so their own talk follows.
3. **Two voices:** at least two other people or texts must point to every errand, or the build stops (next section).

**Rules:**

- Rewards give STAR PIECES, never BOTTLE CAPS (Brock).
- The `thanks` text comes before the "Obtained…" box, because it usually offers ("Here, take this!"). Set `give_first` on an errand whose text reacts to a gift already in your hands.
- Conditions (`gate`, `needs`) are the hint engine's: the table is in `text-and-hints.md`.
- `specialvar VAR_RESULT, HoennErrandState` (`VAR_0x8004` = `ERRAND_<KEY>`) answers SILENT, DONE, TODAY, ASK, WAIT or READY. With no wait text, waiting is silent.
- `service`: a hand-written script in `data/scripts/hoenn_errand_services.inc` (`VAR_RESULT` TRUE = done, FALSE = backed out, and the day or week isn't used). `service_each_step` runs it on every step, not only the last.
- `show`: the giver is an object whose flag is `FLAG_HOENN_ERRAND_<KEY>_HIDE`, set or cleared on every map load (`HoennUpdateErrands`, from `HoennUpdateStories`). `leave`: they fade out after the thanks (`removeobject VAR_LAST_TALKED`, so their own flag keeps them gone).
- `sign`: a bg event, not a person (`lockall`, no `faceplayer`). The generated script `end`s when it speaks, so a rock's own line only shows otherwise.
- **A finished errand's `after` text ends the talk**, so the generator refuses one on an errand that a later errand of the same giver is gated on (the doll collector's 10 → 25).
- **Errand texts can't hold a double quote** (it ends the `.string`): use single quotes.
- A building NPC's `first_call` goes into their hint wrapper too, so a giver who is also a hint NPC speaks on every talk, not only on the toggle's turn.
- `HoennFirstPartyEgg` and the party checks loop over all `PARTY_SIZE` slots by species, because **`gPlayerPartyCount` can read 0 on a debug save**.

**Errands with code or a catch of their own:**

| Region | Errand |
|---|---|
| Kanto | VIRIDIAN's herbalist (`HERBALIST_MINT`): a weekly MINT of any of the 21 natures (`dynmultichoice`, B backs out). |
| Kanto | CERULEAN's burglar GUS (`TRAINER_CORY_2`, story-trainer role); VERMILION's truck DITTO (`HoennSeek_EventScript_ErrandTruckService`); LAVENDER's music box (its daily flag is in `sNightlyFlags`). |
| Kanto | CINNABAR's glitch PORYGON: a sign at (58,22), `HoennSeek_EventScript_ErrandGlitchService`; `special HoennErrandGlitchName` renames the last wild mon. `DECOR_PORYGON_DOLL` (139) is the doll collector's prize. |
| Kanto | The GAME CORNER's MEOWTH only shows at night, so HnS's juggler by the slots has `FLAG_DAY_POKEMON` and the two are an `EXCLUSIVE` pair in `check_screens.py`. |
| Hoenn | The traveler's three sea rocks and PACIFIDLOG's four logs (`HoennSeek_EventScript_Log131East`…, ROUTES 131 and 132) are `sign` errands on rock tiles, read from the water. |
| Hoenn | The magician's KIRLIA is a `show` object on LILYCOVE's HARBOR (14,11) that leaves once you tell it to go home. SOOTOPOLIS's dance is `HoennSeek_EventScript_ErrandSootopolisDance` (+20 friendship for the lead, gated on JUAN's BADGE). |
| Johto | ELM's lunch is two errands: his wife's `ELM_LUNCH_PACK` sets a daily flag that gates ELM's `ELM_LUNCH` (`Giver_ELM` is the first line of `HoennSeek_EventScript_ElmJournal`). The letter works the same way: CIANWOOD's granny's weekly `LETTER_PACK`, then the LIGHTHOUSE sailor's `LETTER_GRANDSON`. |
| Johto | HOLLIS (`TRAINER_CORY_3`, progress ladder) and PERCY (`TRAINER_CORY_4`, not in `sStoryTrainers`: his own low levels) are services. |
| Johto | The woodsman's four branches are `sign` errands that need `WOODSMAN_ASKED` and a party Pokémon that knows CUT. MELODY stands in `OlivineCity_House2_hns` (9,3) (`HoennSeek_EventScript_Melody`). |

**Tests** (`tools/hoenn/emu/playtest23/`; numbers in brackets pick a case):

- `errands_herbalist_run.py`: the menu is up after 6 A presses from the first talk; B on the "Which nature's MINT?" box only closes the box.
- `errands_kanto_a_run.py`: rewrites party species with `set_species`; the FRESH WATER goes in bag pocket 1 (MEDICINE).
- `errands_kanto_b_run.py`: `set_battle_style` so no switch prompt; it zeroes LAPRAS's HP before the truck's DITTO, which would copy LAPRAS and stall on WATER ABSORB.
- `errands_kanto_c_run.py [1–10]`: dolls are poked into SaveBlock1 + 9720 (40 u8 slots).
- `errands_hoenn_a_run.py [1–6]`: an EGG is made by setting BoxPokemon byte 19 bit 2, the IV word's bit 30 and the hatch cycles in substruct 0 byte 9.
- `errands_hoenn_b_run.py [1–10]`: LILYCOVE House 4's sea man wanders: `talk_wander`.
- `errands_johto_a_run.py [1–6]`: zeroes LAPRAS's HP before HOLLIS (Surf only heals his POLIWRATH).
- `errands_johto_b_run.py [1–5]`: `fill_boxes` writes PC box slots at `gPokemonStoragePtr` + 4 + 80·slot, from party slot 0 re-made as each UNOWN form.
- `errands_johto_c_run.py`: `edit_mon` sets a party slot's species and met level.

## Every errand needs two voices (Dec 20)

`tools/hoenn/check_errand_refs.py` (its header explains it; `regen_all.sh` runs it and stops on a failure) groups errands into jobs (a chain of one giver counts once) and needs two voices per job: a hint line whose `if` names one of the job's flags, a journal entry, another giver, or an entry in the errand's `"refs"` list (a text the checker can't parse, e.g. a call or a hand-written script). Report: `hoenn-docs/errand-refs.md`. The pointing lines are `ERRAND2_<KEY>` in `npc_hints.json`, with an `ERRAND2_<KEY>_AFTER` twin once the errand's done flag is set. Test: `playtest23/errands_pass_run.py`.

## GREEN, part A (Dec 20)

`src/hoenn_green.c` (its header explains it) and `data/scripts/hoenn_green.inc`, flags `HOENN_23_FLAGS_SPARE` + 0x09–0x1F (`FLAG_HOENN_GREEN_*`), Kanto weekly + 0x16 (rematch) and + 0x17 (rumor). After `FLAG_IS_KANTO_CHAMPION`, three sign notes (MT. MOON's square (15,18), the SAFARI BEACH (33,41), ROUTE 25's cape (101,16)) count in `specialvar HoennGreenNoteCount`; with all three, `HoennUpdateGreen` (after `HoennUpdateErrands` in `HoennUpdateStories`) shows CELADON's stranger at (51,13), whose tip sends you to the alley sign (52,9); back at her, she flashes white (`HoennFlashObjectWhite`) and a DITTO on the same tile hops off (a `stack_exceptions.json` pair). GREEN then waits on ROUTE 25's cape (91,22) at night, **only while K30's weekend tag party is hidden** (`FLAG_HOENN_HIDE_TAG_CAPE`, decided first; an `EXCLUSIVE` pair in `check_screens.py`: the cape had no palette for both). Her battle is `TRAINER_CORY_5` (end of `LATE_TRAINERS`, `GYM_ROLE_SILVER`, so SILVER's top-90 ladder) and `HoennIsFriendBattle` counts her, so RUN forfeits and the script goes on: win or forfeit, she says who she is (`FLAG_HOENN_GREEN_MET`); a whiteout leaves `FLAG_HOENN_GREEN_FOUGHT` and she offers another go. Journal `GREEN_G`; hints `STORY_GREEN_NOTES`, `STORY_GREEN_GRAMPS`.

- **Test:** `playtest23/green_a_run.py` (the win knocks her other five out in `gEnemyParty` and keeps the lead at 1 HP: the auto-battler drifts into RUN against her switching AI; the forfeit presses B, not A, through the battle intro).

## GREEN, part B (Dec 20)

After she says who she is, the cape talk (`HoennSeek_EventScript_GreenCapeMet`) walks in two ROCKET leftovers (`TRAINER_EDWIN_2/3`, end of `LATE_TRAINERS`, story-trainer role; objects on `FLAG_HOENN_HIDE_GREEN_ROCKETS`, always set by `HoennUpdateGreen`, a `SCENE_ONLY` entry in `check_screens.py`) and asks for a tag battle: `ChooseHalfPartyForBattle` + `multi_2_vs_2` with `PARTNER_GREEN` (12); NO or a loss sends them off and she asks again next time. Afterwards she asks you to walk her home: YES sets `FLAG_HOENN_GREEN_HOME` and warps into `PalletTown_House3_hns` (4,7), whose ON_TRANSITION arms `VAR_TEMP_1` for the homecoming (her mother walks over, hearts).

- **Her house** (PALLET House 3) is a copy of the town's houses over the old flower garden (door (6,14), a `composed_maps.json` patch; Brock approved the mockup), so the town sign is at the crossroads (11,9) and ERIKA's weekend spot at (4,17) by three flowers. At home GREEN gives, each talk in turn, a weekly rumor (`HoennSeek_FieldNotesHint`), a weekly battle (`TRAINER_CORY_5`, RUN still forfeits), her DITTO 'DITTY JR.' for a CLEFAIRY once (`INGAME_TRADE_DITTO`, traded-Pokémon home slot 19: the CLEFAIRY lives in House 3) and an idle line; her mother and the room's photos have lines of their own.
- **Test:** `playtest23/green_b_run.py` (the in-game trade: count the pages up to the question, talk with pages + 1 A presses, then the party keys with a 30-frame gap).

## GREEN, part C (Dec 20)

BRENDAN calls once she's home (`HOENN_CALL_GREEN_HOME`, 232, `HoennGreenDueCall()`; needs `FLAG_HOENN_BM_PHONE`). One `call` each: PROF. OAK's journal script (`HoennSeek_EventScript_OakGreen`, once she's met), ETHAN or LYRA in OAK's lab (`…NeighborGreen`, her old note), JENNY's done talk in VIRIDIAN (`…JennyGreenFile`, the DITTO file until she's home). Hint lines `STORY_GREEN_GRAMPS_MET` (BILL's GRANDPA), `STORY_SILVER_GREEN` (INDIGO's SILVER) and DAISY's two (`GREEN_Daisy`, `PalletTown_House2_hns`).

- **BLUE's visit:** BLUE (`LOCALID_HOENN_GREEN_BLUE`, House 3 (4,5)) is shown once she's home until the scene has played (`HoennUpdateGreen`); the house's ON_FRAME (`VAR_TEMP_1` 2) plays it, one message box per speaker.
- **Test:** `playtest23/green_c_run.py` (the call walk starts at NEW BARK (12,12): ROUTE 1 (10,20) boxes you in).

## Traded Pokémon at home (Dec 16)

*Dec 16, Aidan: "every pokemon you trade away should be visible in that person's house… and should recognize you"*

`src/hoenn_trade_memory.c` (its header explains it), scripts and texts in `data/scripts/hoenn_trade_memory.inc`. `sTradedMonHomes` lists 20 slots (slot, map, the in-game trade id or story kind, the trade's done flag, the owner's away flag): VIOLET (ONIX), GOLDENROD 6F (MACHOP), OLIVINE (VOLTORB), JASMINE's GYM (STEELIX: any species, `VAR_HOENN_TRADE_SPECIES_JASMINE`), BLACKTHORN (MR. MIME), the POWER PLANT (MAGNETON), PEWTER PC (HAUNTER), PEWTER GYM (BONSLY), MELEMELE's JESSICA (TAUROS: any species, `VAR_HOENN_TRADE_SPECIES_JESSICA`), RUSTBORO (SEEDOT), FORTREE (PLUSLE), PACIFIDLOG (HORSEA), both FRONTIER LOUNGE 6s (MEOWTH), KENYA on ROUTE 31 by the man who wanted the mail (SPEAROW, or FEAROW if it evolved: `FLAG_HOENN_KENYA_FEAROW`), SHUCKIE at KIRK's, and the five trades of Dec 20: VERMILION House 1 (GOLDEEN, for a MAGIKARP), RUSTBORO House 3 (LOTAD, for a CORPHISH), SOOTOPOLIS House 4 (WAILMER, for a LUVDISC), VIOLET House 2 (SPEAROW, for a shiny HOOTHOOT) and GREEN's PALLET House 3 (CLEFAIRY, for her DITTO).

- **Recording:** one hook at the end of the in-game trade (`src/trade.c`, `HoennTradeMemoryRecord`) keeps the nickname you gave away and a bond tier from its friendship (FAINT < 70, FOND < 170, CLOSE); `removenamedmon` (`src/scrcmd.c`) records KENYA and SHUCKIE. Names: 7 in SaveBlock1's spare roamer slots (+12460), 6 in SaveBlock3's tail (+1508); tiers 2 bits a slot in `VAR_HOENN_TRADE_BONDS_LO/HI`. Slots 15–19 (the Dec 20 trades, `HOENN_TRADE_EXTRA_FIRST`) keep their names and tiers in SaveBlock1's own tail, `hoennTradeNames2`/`hoennTradeBonds2` after `momSavings` (`IsExtraSlot`); their done flags are `FLAG_HOENN_TRADE_<SPECIES>_DONE` (`HOENN_23_KANTO_FLAGS` + 0xFC–0xFF) and `FLAG_HOENN_GREEN_TRADED`. `HoennTradeMemoryTuneReceived` (hook in `CreateInGameTradePokemonInternal`, `src/trade.c`) teaches CORPHY CRABHAMMER and makes NOCTY shiny. Scripts in `data/scripts/hoenn_trades_23.inc`; test `playtest23/errands_trades_run.py`.
- **Save version 11** clears them on older saves, so trades made before Dec 16 show no Pokémon (Emerald's HOENN trades can be repeated, so their room shows the last one traded).
- **Showing:** `HoennUpdateTradedMons` (from `HoennUpdateLeaderWeekends`) rewrites the home object's template graphicsId to the species and clears/sets `FLAG_HOENN_HIDE_TRADED_MON` (`HOENN_23_FLAGS_SPARE` + 2) per map; right after a trade the trader's script calls `HoennSeek_EventScript_TradedMonArrives`. Talking to it: a greeting sound, then a description naming it by nickname with the bond's line.
- **Follower:** with a Pokémon you got in a trade leading (OT check through `HoennIsInGameTradeMon`), its old trainer's talk starts with `HoennSeek_EventScript_TradeOwnerSeesFollower`, and talking to the follower in that room gives its "spots its old trainer" line (`HoennTradeMemoryFollowerScript`, in `HoennFollowerScript`'s chain). Shininess and gender aren't kept (the object uses the plain sprite).
- **A new in-game trade adds a row here** (and, if its room had a generated pet, the pet generator drops it).

## KIRK's SHUCKIE comes home (Dec 15)

HnS sets `VAR_SHUCKIE` 3 both when you return SHUCKIE and when KIRK lets you keep it; returning it sets `HOENN_SHUCKIE_HOME` (4) instead and shows `LOCALID_HOENN_KIRK_SHUCKIE` (7,6) at once (`HoennSeek_EventScript_KirkShuckieHome`, `data/scripts/hoenn_tweaks.inc`). It's one of the traded-Pokémon homes above, with your nickname. A save that returned it before Dec 15 stays at 3 (no SHUCKLE).
