# IDs, flags, vars, trainers and the save

Read this before you add a flag, var, trainer, map number, key item or save field, or when a test pokes memory.

Main files: `include/constants/hoenn_layout.h` (its header maps the whole range), `hoenn_custom.h`, `hoenn_events.h`, `hoenn_events_2_1.h`, `_2_2.h`, `_2_3.h`, `_sinnoh.h` (each header lists its blocks and rules), `src/hoenn_flags.c` (storage, resets, build-time checks), `src/save.c` (migrations), `tools/hoenn/gen_hoenn_ids.py`.

"Lane A" and "lane B" in block and file names are left over from two Claudes building at once (2.0 to 2.2). They only say which block an ID came from.

## The rules in short

- **Saves made on v2.1 or later must keep loading.** Never move, renumber or reuse a flag, var, trainer ID, map number, journal number, decoration ID or list index that has been merged. New ones go at the end of their block or list.
- **Take new IDs from your block in the header**, next free number first, a part's IDs together, with a comment that says what each is for. The build stops if blocks overlap (`src/hoenn_flags.c`).
- **Names start with `FLAG_HOENN_` / `VAR_HOENN_`**, so `gen_hoenn_ids.py` leaves them alone.
- **Two open PRs often take the same free number.** Look at the open PRs first; the one that merges second moves its IDs, which is safe because no save has them yet.
- **A night event's daily flag** also goes in `sNightlyFlags` (`src/hoenn_flags.c`; see `time-and-weather.md`).
- **A new field in a save block** needs a `SAVE_VERSION` bump and a migration that clears it on older saves (table below).
- **A flag named only in a map.json** is part of the generated remap. If you replace that object, name the old flag in a comment in a `data/scripts/hoenn_*.inc` file, or every later generated Hoenn flag ID shifts by one. The other way round, don't mention a literal `FLAG_HIDE_…` name in those comments for no reason: the generator scans them and adds it to the remap.

## Where everything is stored

All of it is in SaveBlock3, reached through `GetFlagPointer`/`GetVarPointer` (`src/event_data.c`), which hand any Hoenn ID to `HoennGetFlagPointer`/`HoennGetVarPointer`.

| Flags | What | Array (SaveBlock3 offset) |
|---|---|---|
| 0x1800–0x1BBF | 1.0, generated: Hoenn's story, item and hidden-item flags | `hoennFlags` (+0x32) |
| 0x1BC0–0x1BFF | 1.0, by hand (`hoenn_custom.h`): the stamps, 1.x events | 〃 |
| 0x1C00–0x1EFF | Hoenn trainers' defeated flags (`TRAINER_FLAG_ID(id)`, not `TRAINER_FLAGS_START + id`) | 〃 |
| 0x1F00–0x1FFF | fake fights done | 〃 |
| 0x2000–0x203F | hidden items of 2.0 and later (must stay below 0x20E9) | `hoennEventFlags` (+0x232) |
| 0x2040–0x22FF | 2.0, a block per phase and lane, then `HOENN_FLAGS_SPARE` (0x2290) | 〃 |
| 0x2300–0x233F / 0x2340–0x237F | 2.0 daily / weekly | 〃 |
| 0x2380–0x23FF | journal heard flags, third block (generated) | 〃 |
| 0x2400–0x25BF | 2.1 shared, lane A, 2.2 lane A, 2.1 lane B, 2.2 lane B | `hoenn21Flags` (+0x3B2) |
| 0x25C0–0x263F | journal heard flags, first block (generated) | 〃 |
| 0x2640–0x267F | 2.2 shared | 〃 |
| 0x2680–0x26BF / 0x26C0–0x26FF | 2.1 and 2.2 daily / weekly | 〃 |
| 0x2700–0x27FF | 2.3 Kanto: stories, errands, trades | `hoenn23Flags` (+0x4E4) |
| 0x2800–0x297F | 2.3 Hoenn: stories, errands | 〃 |
| 0x2980–0x29FF | 2.3 spare: shared, then Kanto and Johto errands | 〃 |
| 0x2A00–0x2A7F | journal heard flags, second block (generated) | 〃 |
| 0x2A80–0x2ABF / 0x2AC0–0x2AFF | 2.3 daily / weekly (Kanto 24, Hoenn 40 each) | 〃 |
| 0x2B00–0x2B5F, 0x2B60 / 0x2B70 | SINNOH visitors, then their daily / weekly (16 each) | `hoennSinnohFlags` (+0x62C) |

| Vars | What | Array |
|---|---|---|
| 0x7000–0x706F | 1.0, generated | `hoennVars` (+0x132) |
| 0x7070–0x707F | 1.0, by hand | 〃 |
| 0x7080–0x70FF | 2.0 | `hoennEventVars` (+0x2B2) |
| 0x7100–0x713F | 2.1 and 2.2 | `hoenn21Vars` (+0x412) |
| 0x7140–0x717F | 2.3: Kanto 16, Hoenn 24, spare 24 | `hoenn23Vars` (+0x564) |
| 0x7180–0x7187 | SINNOH visitors | `hoennSinnohVars` (+0x63C) |

- **All ranges sit end to end**, so `IS_HOENN_FLAG`/`IS_HOENN_VAR` are single range checks (asserted). The offsets are asserted too, because `tools/hoenn/emu/pt.py` uses them.
- **After the arrays:** the 20 extra key-item slots (+0x494) and 6 traded-Pokémon names (+1508), and after those the SINNOH arrays. **SaveBlock3 is 1,612 of 1,624 bytes** (Dec 21), so there is no room for new save fields. SaveBlock1's own tail holds the newer trade names.
- **Resets:** `NewGameInitData` calls `HoennClearAllFlagsAndVars()`; `ClearDailyFlags` calls `HoennClearDailyFlags()` (every daily block; the nightly list waits for noon); `HoennUpdatePerWeek()` calls `HoennClearWeeklyFlags()` when a new week starts.
- **Hidden-item flags** must stay below 0x20E9 (a 13-bit offset from `FLAG_HIDDEN_ITEMS_START`), so 2.1 and later take theirs from the 2.0 lanes' hidden-item ranges, from the top down.

## Room left (Dec 21)

Check the header before you rely on this; flags indexed by a weekday or a slot take a run of numbers under one name.

- **Full:** the 2.0 custom flags except +0x37–0x3F (kept for 1.x fixes), 2.1 lane B's chain block and the 2.3 chain block, JENNY's KANTO block, 2.2 lane B's flags and Hoenn stories +0x100–0x11F (NUZLOCKE areas, `settings-and-releases.md`), the SINNOH flags, the 2.3 Kanto vars, the 2.3 shared spare up to +0x1F, `HOENN_23_VARS_SPARE` +0x00–0x07 and `HOENN_23_HOENN_VARS_SPARE` +0x0B–0x0F (VS. SEEKER).
- **Flags with room:** `HOENN_FLAGS_SPARE` +0x2F–0x5F and +0x6F, less +0x33–0x35 (47; the starters' families and MEW; the SINNOH one-offs have +0x60–0x6E), 2.2 lane A and shared +0x0C up (52 each), Hoenn stories +0xAD–0xFF (83).
- **Flags with room:** `HOENN_FLAGS_SPARE` +0x2F–0x5F and +0x6F (50; the SINNOH one-offs have +0x60–0x6E), 2.2 lane A and shared +0x0C up (52 each), Hoenn stories +0xAD–0xFF: H10–H17 took +0xCD–0xF8 of it, and the rest is shared out between the last stories (PR #409).
- **Flags with room:** `HOENN_FLAGS_SPARE` +0x2F–0x5F and +0x6F (50; the SINNOH one-offs have +0x60–0x6E), 2.2 lane A +0x23 up (29) and shared +0x0C up (52), Hoenn stories +0xAD–0xFF (83).
- **Flags with room:** `HOENN_FLAGS_SPARE` +0x2F–0x5F and +0x6F (50; the SINNOH one-offs have +0x60–0x6E), 2.2 lane A and shared +0x0C up (52 each), Hoenn stories +0xAD–0xFF are reserved by the last-content plan, PR #409 (H1–H9 took 0xAD–0xCC; 0xB4 is free).
- **Errands** have ranges of their own in `gen_hoenn_errands.py` (`FLAG_RANGES`); the generator hands out the numbers.
- **Vars with room:** most of 2.0's blocks, Hoenn stories +0x11–0x17, the 2.3 spare +0x0A–0x12, SINNOH 0x7185–0x7187.
- **Kanto and Hoenn stories share by agreement:** spare flags 0x2980–0x29BF are Kanto's and 0x29C0 up Hoenn's (now Johto errands), journal heard numbers up to 163 are Kanto's and 164 up Hoenn's, `LATE_TRAINERS` names A–L are Kanto's and M–Z Hoenn's (`hoenn-docs/2.3-stories/README.md`).

## Save versions

`SAVE_VERSION` is in `include/save.h`, the migrations in `src/save.c`. Each step clears what an older save never wrote.

| Version | From | What loading an older save does |
|---|---|---|
| 6 | 2.0 part 1 | clears the 2.0 arrays |
| 7 | 2.1-02 | clears the 2.1 arrays (`Hoenn21ClearFlagsAndVars`) |
| 8 | 2.1-04 | clears the 20 extra key-item slots |
| 9 | 2.1-36d | new save layout and sector signature (0x48532025): **older saves read as empty** (Bryan's call) |
| 10 | 2.3 stories | clears the 2.3 arrays (`Hoenn23ClearFlagsAndVars`) |
| 11 | traded Pokémon | clears the traded Pokémon's nicknames |
| 12 | SINNOH visitors | clears the SINNOH arrays |

New games start at the current version. If upstream HnS ever ships its own version 6, renumber ours on the merge.

## Hoenn's own IDs and the remap (1.0 part 4)

`tools/hoenn/gen_hoenn_ids.py` regenerates `include/constants/hoenn_{flags,vars,trainers}.h`, `src/data/trainers_hoenn.party` and `data/hoenn/remap_report.json`. Re-run it whenever `data/hoenn/maps.json` or Hoenn scripts change.

- Those headers `#undef`/`#define` Emerald names so Hoenn gets its own IDs. They're included at the end of `flags.h`, `vars.h` and `opponents.h`.
- They include `constants/global.h` themselves (part 10 fix): `config/randomizer.h` pulls in `vars.h` before `IS_HNS` is defined in the `.s` files, so until part 10 **the var remap never applied to assembled scripts** and Emerald scripts wrote HnS's var slots.
- `-DHOENN_NO_REMAP` turns the remap off; the generator uses it when resolving.
- `tools/hoenn/resolve_consts.py` evaluates any constant with the real compiler.
- **Why the remap exists:** most Emerald flag and var names resolve to 0 in HnS. FlagGet(0) is FALSE, FlagSet(0) does nothing, and the same goes for vars, so an unmapped `map_script_2` frame trigger re-fires forever.
- `gen_hoenn_ids.py` ignores `FLAG_HOENN_*` / `VAR_HOENN_*` (hand-defined).
- `gen_hoenn_newgame.py` accepts `FLAG_HOENN_*` in the overrides. `gen_hoenn_ids.py` scans the kept maps' scripts and `data/scripts/hoenn_*.inc`; it does not scan `newgame_overrides.json`.
- HnS's own flags stay below the `ENGINE_FLAGS_START` pin (0x960).

## Remap rules

- Remapped:
  - Emerald names that resolved to 0.
  - All `FLAG_HIDDEN_ITEM_*` (HnS collapses them onto one ID).
  - Emerald vars aliased onto HnS slots (e.g. `VAR_ROUTE121_STATE` == `VAR_NEWBARKTOWN_LABSTATE`).
- Kept shared: `FLAG_SYS_*`, **`FLAG_BADGE0x_GET`** (same names as HnS badges; code does `FLAG_BADGE01_GET + n`), `FLAG_RECEIVED_HM_*`, vars HnS owns, and `*_UNSAFE`-aliased engine vars.
- **Never remap a name HnS uses with arithmetic.** The generator's input is checked for that; re-check when adding names.

## Trainer IDs

- Hoenn trainers get IDs from `HOENN_TRAINERS_START` (653) up: 367 of them with H1–H9, 653–1019. `gen_hoenn_ids.py` writes them and `MAX_TRAINERS_COUNT_HNS` (1024, rounded up to 8), which also moves `TRAINER_PARTNER()` IDs. The real limit is the defeated-flag block, 768.
- **Add a trainer by appending to `LATE_TRAINERS`** in `gen_hoenn_ids.py`: an unused Emerald slot, renamed in `data/hoenn/trainer_parties.party`. The sorted part of the list must never gain a name, or every trainer after it moves and old saves show the wrong people as beaten. Then re-run `gen_hoenn_gyms.py` and `gen_hoenn_newgame.py` (`regen_all.sh` does it).
- **A name in `trainer_roles.json`'s `exclude` list gets no Hoenn ID**, and a battle with it loads the Johto trainer who has that number. `gen_hoenn_ids.py` stops on it. GARRET, GWEN, GILBERT, GARRISON and GREG are such names.
- **Comments in a `.party` file are `/* */`.** A `#` line ends up inside the previous trainer's party, or stops the preprocessor.
- **Check that a new trainer got its ID** (a `#define` in `include/constants/hoenn_trainers.h`). A name that no scanned script mentions, or that `trainer_roles.json` excludes, silently keeps Emerald's number and fights with a JOHTO trainer's team (GABBY & TY did until Dec 23).
- **Special trainer IDs:** 2.1-36d's `BATTLE_TOWER_RECORD_COUNT` 2 moved `TRAINER_FRONTIER_BRAIN` from 330 to 327, which is HnS's HEIDI (Route 9), so her battle used a FRONTIER BRAIN's name and pic. `include/constants/trainers.h` now keeps the record-mixing slots 5 wide (`TRAINER_RECORD_MIXING_SLOTS`), so the special IDs have their old values (BRAIN 330, the slot HnS leaves free; `src/hoenn_flags.c` asserts it).
  - **Shrinking a save array that a trainer ID is computed from moves those IDs**: check `constants/trainers.h` after any such cut.
- **Battle partners** are `PARTNER_*` (`include/constants/battle_partner.h`, `PARTNER_COUNT` 13): the EEVEE brother 7, ROBIN 8/9, BRENDAN 10 and MAY 11 in KANTO, GREEN 12.

## Trainer pictures

`enum TrainerPicID` (`include/constants/trainers.h`): the front pictures come first, then the back pictures (the player's and the tag partners'), so a new front picture moves every back one. Nothing saves these IDs.

**There are more than 255 since Dec 22** (270 with the SINNOH visitors), and the packed enum is two bytes now. Keep an ID in `enum TrainerPicID` or a `u16`, never a `u8`: cut to one byte it becomes another trainer's picture, and the back ones go first. The upstream functions that used `u8` were widened (`GetTrainerBackPicFromId`, `CreateTrainerSprite`, the battle-start portraits in `battle_transition.c`, the FRONTIER's, TRAINER HILL's and TRAINER TOWER's `...FrontSpriteId`). After adding pictures, run `sinnoh_pics_run.py` and `partner_pics_run.py` (every tag partner's back picture).

## Key-item pocket (2.1-04)

`tools/hoenn/key_item_audit.py` (its header explains the scan) lists every key item a player can get and the ones the story always takes back; at most **57** could be held at once against a 60-slot pocket, so the pocket now has **80** (`HOENN_KEY_ITEMS_COUNT` in `include/hoenn_bag.h`). SaveBlock1's 60 slots stay where they are; the 20 more are `gSaveBlock3Ptr->hoennKeyItemsExtra` (SB3 +0x494, one u32 per slot because `struct ItemSlot` is defined after SaveBlock3; `HOENN_KEY_ITEMS_SB3` in `pt.py`).

- **Every slot access goes through `HoennBagSlot(pocket, pos)`**: `src/item.c`'s two generic slot accessors, the encryption-key loop, `SetBagItemsPointers` (capacity) and `ClearBag` (`HoennClearKeyItemsExtra`) are the hooks; nothing else indexes a pocket's slots, so any new code that does must use it too.
- **Link battles (review fix):** `LoadPlayerBag`/`SavePlayerBag` (`src/load_save.c`) copy SaveBlock1's bag around cable club and Union Room battles and re-key every pocket afterwards, so they also copy the 20 slots (`HoennCopyKeyItemsExtra`, one hook line each); without that, a link battle garbled their quantities and `removeitem` stopped working on them (shown on a test ROM: quantity 6180 after the re-key). `regen_all.sh` runs the audit (report `hoenn-docs/key-items.md`) and **fails once the bound is within 5 of the pocket size**: a part adding key items that trips it adds them to the audit's lists if the story takes them back, or grows `HOENN_KEY_ITEMS_EXTRA`. Hand-checked lists in the tool: `TAKEN_BACK` (the Mystery Egg, Secret Potion, Machine Part, Meteorite, and the Mach Bike as one of the two bikes) and `UNREACHABLE` (Emerald story scenes the post-Emerald state skips). `giveitem` with a full pocket adds nothing and prints nothing (`EventScript_NoRoomForItem` only sets `VAR_RESULT`).
- **Testing:** `gBagPockets` entries are 8 bytes (slot pointer, then capacity in the low 10 bits and the pocket id above); key items are entry 5, SB1's slots at +0x914; a slot is `item | (quantity ^ (encryptionKey & 0xFFFF)) << 16`; in the bag, hold DOWN (~1,500 frames) to reach the end of a long pocket.

## 18 PC boxes and the save stream (2.1-36d)

*2.1-36d, Bryan; design and cost in `hoenn-docs/pc-boxes.md`*

`src/hoenn_save_stream.c` (its header explains it). In HnS the slot is one byte stream, `SaveBlock2 | SaveBlock1 | currentBox | box names | wallpapers | packed Pokémon`, cut into 14 sectors (`sSaveSlotLayout` is `#if !IS_HNS`; `src/save.c`'s write paths call `HoennSaveStreamFillSector`, `CopySaveSlotData` calls `HoennSaveStreamLoadSector` then `HoennSaveStreamFinishLoad`). SaveBlock1 is padded to the end of sector 3 (`SEG_PAD`) and the PC starts on sector 4 (`SECTOR_ID_PKMN_STORAGE_START`, both asserted), as in Emerald, so link and Frontier saves (`SAVE_LINK`, record mixing's `WriteSaveBlock1Sector`: sectors 0–3 only) never touch the PC.

- **Boxed Pokémon are 73 bytes in flash** (581 of 640 bits): RAM keeps the normal 80-byte `BoxPokemon`; the packer drops the checksum (recomputed), tera type, hyper training, dynamax/gigantamax, shadow, the marine/land/sky ribbons and unused bits (`sKeepMask`), and a Pokémon whose checksum is wrong is saved as a bad egg. Load copies the packed bytes to the start of the box array and unpacks backwards in place.
- **Fusion storage isn't saved** (HnS has no fusion items) and is zeroed on load. Cuts: `FREE_UNION_ROOM_CHAT`, `FREE_POKEMON_JUMP`, `FREE_BATTLE_TOWER_E_READER`, `FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK2` (`include/config/save.h`), dex padding, `SECRET_BASES_COUNT` 6, `BATTLE_TOWER_RECORD_COUNT` 2, `HALL_RECORDS_COUNT` 2 (record mixing's partner arrays are sized by `MAX_LINK_PLAYERS − 1` now, not by the hall count), 10 trainer name records. 76 B of the slot are spare (343 before the pad).
- **Offsets that moved:** SB1 roamers +12348, dex seen +12544, dex caught +12680; SB2 `localTimeOffset` +0x30, factory streaks +2202, pyramid +2254, battle points +2408 (flags, vars, secret bases, berry trees and `registeredItem` didn't move). Harness tests: `tools/hoenn/emu/pc_boxes_test/` (README) fills all 540 slots, saves, reloads from flash and checks every bit, and `pc_save_paths_test.py` saves through each write path (normal, trade, `SAVE_LINK`, record mixing, Hall of Fame): full saves bring the new PC back, link saves the old one whole.
