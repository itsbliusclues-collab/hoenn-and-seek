# Items, HMs, TMs, money and Pokémon services

Read this before you add an item, TM or HM, change what someone gives or sells, or touch a service (Mom's savings, PC boxes' menus, IV/EV/ability/move changers).

**Rewards:** STAR PIECES, never BOTTLE CAPS (Brock). No Mega Rings or Mega Stones (Bryan). A TM the player already has becomes a PP UP by itself (INFINITE TMs on).

**New item IDs** go in the next slot after the last one in `include/constants/items.h`, with a `STATIC_ASSERT` in `src/data/items.h`. Today: DIVE 901, TIDAL TICKET 902, GLASS FLUTE 903, SINGING SAND 904, SAND CHIME 905, FROST/THUNDER/FLAME FEATHER 906–908, JADE ORB 909, ENIGMA STONE 910, SEEKER'S JOURNAL 911 (unused), HM10 912, CRUISE TICKET 913, TM101–TM123 914–936.

## HM09 DIVE (1.0 part 7)

- `ITEM_HM09` = 901, the slot after the HnS items (`ITEM_HM09_SLOT`, checked by a `STATIC_ASSERT` in `src/data/items.h`). `F(DIVE)` is appended to the HnS `FOREACH_HM`, which makes Dive teachable (151 species), unforgettable (`IsMoveHM`) and an HM in the bag.
- `include/constants/tms_hms.h` now includes `constants/global.h`: `battle_anim_scripts.s` used to expand the HM list with `IS_HNS` undefined, which clashed at link time once both lists had `ITEM_HM_DIVE`.
- Steven's house (`MossdeepCity_StevensHouse`): Steven is away, his letter is always on the table, and reading it gives HM09 (`FLAG_RECEIVED_HM_DIVE`, now a real Hoenn flag; `gen_hoenn_ids.py` remaps `FLAG_RECEIVED_HM_*` names that are 0 in HnS).
- Dive still unlocks with `FLAG_BADGE07_GET` (Glacier Badge), which every player reaching Hoenn has. Surface with **B**.
- Dive spots: Routes 124, 126, 127, 128 (deep water) and 134 (map script into Underwater Route 134; its hole leads to the Sealed Chamber: stand on it and press Down). Route 125 has no dive spots; `Underwater_Route125` only led to the Marine Cave and is unreachable.

## HM10 TELEPORT (2.3 P13)

*2.3 P13, Bryan's tentative idea; Brock's go Dec 2*

Built like HM09 DIVE: `ITEM_HM10` = 912 in `include/constants/items.h` (inside `#if IS_HNS`), matched by `ITEM_HM10_SLOT` after `ITEM_SEEKERS_JOURNAL` and a `STATIC_ASSERT` in `src/data/items.h`, and `F(TELEPORT)` appended to HnS's `FOREACH_HM` (`include/constants/tms_hms.h`), so `ITEM_HM_TELEPORT` is HM10. `make_teachables.py` gives it to every species that learns TELEPORT in any game: 50 entries today (the Abra, Slowpoke, Drowzee, Staryu, Natu, Ralts and Exeggcute lines, Clefairy, Jigglypuff, Mr. Mime, Jynx, Chansey, Porygon, Mew, Mewtwo, Deoxys...). HMs can be forgotten here (`P_CAN_FORGET_HIDDEN_MOVE`).

- **SABRINA** gives it (`data/scripts/hoenn_hm10.inc`; two `call` lines in `SaffronCity_Gym_hns/scripts.inc`): right after SKILL SWAP on her win, and at the top of her after-battle talk if you don't have it yet (`checkitem`), so a save that beat her before 2.3 gets it too. No flag: an HM can't be tossed or sold.
- **The bag printed one digit for HM numbers**, so HM10 showed as "HM?"; an `#if IS_HNS` block in `GetItemNameFromPocket` (`src/item_menu.c`) prints two digits from HM10 on.
- **A later HM** (HM11...) is the same three steps: an `ITEM_HMnn` slot at the end of the H&S items, its item data, an `F(MOVE)` line.

## TMs (2.3 P14, 2.3 stories)

TMs are the `FOREACH_TM` list in `include/constants/tms_hms.h`. `make_teachables.py` gives each to every species that learns the move in any game, so no learnset is edited. TMs are reusable, so a shop shows SOLD OUT once it's bought.

- **TM93–TM99** (Claude's picks; items 674–680): EARTH POWER, ZEN HEADBUTT, IRON HEAD, SEED BOMB, KNOCK OFF, SUPERPOWER, HEAT WAVE. Sold at Goldenrod 5F (SEED BOMB, ZEN HEADBUTT), Celadon 3F (IRON HEAD, KNOCK OFF, HEAT WAVE) and Lilycove 4F's left clerk (EARTH POWER, SUPERPOWER).
- **TM100–TM123** (OUTRAGE … MAGIC COAT, table in `hoenn-docs/2.3-stories/overview.md`) are rewards of the 2.3 stories. TM100 is the expansion's slot 681; TM101–TM123 are items 914–936.
- **A further TM** needs an item slot at the end and an `F(MOVE)` line. The bag prints TM01–TM99 with two digits and TM100 on with three (`src/item_menu.c`). HM numbers are `NUM_TECHNICAL_MACHINES + n` internally; the bag subtracts it.
- **The randomizer** only draws TM01–TM99 for TM balls (`RANDOMIZER_MAX_TM`). DOUBLE-EDGE (TM122) is also a tutor move.

## Mom's savings and gifts (2.1.4, Dec 14)

*Brock (15 times less often, 15 at a time), then Bryan (mixed gifts)*

`src/mom_savings.c` (when she buys), `src/hoenn_rewards.c` (what; its header explains it). Two kinds of purchase:

- **Ten one-time gifts**, each at a savings threshold: HnS's thresholds × `MOM_BULK_FACTOR` (15): 13,500, 60,000, 105,000, 150,000 (the starter doll), 225,000, 285,000, 450,000, 600,000; and the last two from `sMomLateThresholds`, because × 15 put them out of reach: 300,000 for the SNORLAX DOLL, 500,000 for 3 MASTER BALLS. `sMomGifts_Sequential`'s order must not change: `normalGiftFlags` is saved by index.
- **Berries:** 75 mixed ones for 1,500, once per 34,500 saved **from battles** (`VAR_HOENN_MOM_BERRY_SAVED` counts battle deposits, at most one run ahead; nothing counts while her savings are full). HnS compared balance tiers, so paying for berries made the next deposit buy again.

How it works:

- **Each gift is a recipe** (`sRecipes`): fixed lines plus rolls from a weighted pool (`maxEach` caps one item, `perRoll` is 5 for berries), and a cost of its own. The two dolls have no recipe. **At most 8 lines a recipe** (`HOENN_MOM_MAX_LINES`), and its pool can't be longer than the type-item pool (asserted).
- **`Mom_BuyRecipe`** rolls with a 15-bit seed, checks that every line fits (PC first, otherwise the BAG), and only then pays and delivers. A gift that doesn't fit waits for the next deposit, and so do the gifts after it.
- **The call** lists what she bought: `VAR_MOM_GIFT_ITEM` = `HOENN_MOM_GIFT_MARK` | recipe and `VAR_MOM_GIFT_QUANTITY` = seed (+ `HOENN_MOM_GIFT_IN_BAG`), so `special Mom_BufferGiftList` rolls the seed again and writes the list into STR_VAR_1. The old call scripts stay for calls a save made before.
- **Test:** `tools/hoenn/emu/playtest23/mom_tm_run.py [mom|tm]` (Mom's savings are SB1 +13068, the PC items +1180; CELADON's SLEEP TALK man only tells his tale at night).

## A TM you already have (Dec 14)

`callnative HoennSeek_SwapOwnedTm` + two `.2byte` var ids (item, quantity) in `Std_ObtainItem`, `Std_FindItem` and `EventScript_HiddenItemScript` (`data/scripts/obtain_item.inc`, after the randomizer): with `tx_Mode_InfiniteTMs` on, a TM (not an HM) already in the BAG or PC becomes 1 PP UP, after "You already have TM23, so you got a PP UP instead!". Shops and the GAME CORNER prize rooms aren't touched (they check `checkitem` themselves).

## Bag limit and PC TAKE ITEM (Dec 11)

*Dec 11, Aidan*

**A bag stack holds 999** (`MAX_BAG_ITEM_CAPACITY` and `MAX_PC_ITEM_CAPACITY` are 999 in `include/constants/items.h`, the expansion's value; shops, item balls and the toss/deposit counters all read it), so there was nothing to change.

- **TAKE ITEM:** the PC's Pokémon menu (MOVE POKéMON, DEPOSIT, WITHDRAW) gains TAKE ITEM after SUMMARY when the Pokémon under the cursor holds a non-MAIL item and isn't an Egg or being carried (`CanTakeHeldItemFromMenu`, `Task_TakeHeldItemToBag`, `MENU_TAKE_HELD_ITEM` at the end of the menu enum, all `#if IS_HNS` in `src/pokemon_storage_system.c`). It does what MOVE ITEMS' BAG option does, without the item-icon animation (those icons only exist in MOVE ITEMS mode): `AddBagItem`, clear the held item, `SetMonFormPSS_ItemHold` (held-item forms change back), then upstream's "Placed item in the BAG." or "The BAG is full." (the item stays on the Pokémon). A line naming the item didn't fit the bottom window. Upstream's MOVE ITEMS mode is unchanged.
- **The menu holds 7 rows** (`menuItems[7]`) and MOVE POKéMON's menu is now exactly 7, so another entry there needs a bigger array (the window is 2 tiles a row, top at 15 − 2n).
- **Testing:** rewrite substruct 0's held item (bytes 2–3, low 10 bits) and the checksum with `tools/hoenn/emu/mon.py`'s `read_mon` (`ITEM_LEFTOVERS` 472); a box Pokémon is the same 80 bytes at `gPokemonStoragePtr + 4 + 80·slot`; debug menu PC/Bag → Access PC → SOMEONE'S PC → MOVE POKéMON (A ×7 from the main debug menu after DOWN); in the box, UP twice reaches PARTY POKéMON.

## Berry trees

HnS reused three Emerald IDs for its own trees (Route 30 ↔ Route 102's Oran, Route 26/Fuchsia ↔ Route 118's first Sitrus, Route 1 ↔ its second). Hoenn's three now use `BERRY_TREE_HOENN_*` (`include/constants/berry.h`): 57 (`BERRY_TREE_UNUSED`), 109 and 112 (HnS sets those but places no tree); `EventScript_ResetAllBerries` plants them last. HnS's own shared pairs (Route 26 + Fuchsia, Route 4 + Route 8) are upstream's and left alone. Only 57 was completely unused; IDs HnS sets but never places (107, 115, 118, 121, 124, 127) are the spares.

- **Berries:** `GetStageDurationByBerryType`'s HnS branch (`src/berry.c`) is 60 minutes a stage, 240 for SITRUS and LUM (HnS had 6 and 24; picking replants at SPROUTED, so a tree is full again in 3 or 12 hours).

## Duplicate key-item gifts (1.0 part 19)

- **Duplicate gifts:** Hoenn NPCs giving a key item HnS already gives check `checkitem` first (`data/scripts/hoenn_gifts.inc`): Old Rod → 5 Net Balls, Good Rod → 5 Lure Balls, Super Rod → 5 Dive Balls, Coin Case → 300 coins. HM gifts with Hoenn-owned flags (Fly on Route 119, Waterfall in Sootopolis) and the Exp. Share are unreachable in the post-Emerald state; the rest use flags shared with HnS.

## Hidden items (Dec 20)

`data/hoenn/hidden_items.json` → `tools/hoenn/gen_hidden_items.py` (in `regen_all.sh` after `gen_hoenn_wild`) upgrades cheap hidden items on KANTO (`_hns` maps in KANTO's map sections) and kept HOENN maps: potions → FULL RESTORE, revives → MAX REVIVE, status heals → MAX REVIVE / FULL RESTORE, balls and repels → STAR PIECE / BIG PEARL / PP UP / RARE CANDY, ethers → PP UP / MAX ELIXIR, PEARL → BIG PEARL, STARDUST → STAR PIECE, mushrooms → BALM MUSHROOM, cheap BERRIES → SITRUS / LUM (64 spots). A pool picks by a hash of map and tile; no target may be a source. JOHTO keeps HnS's items.

## Rewards for the item evolutions (2.2.1)

`data/scripts/hoenn_221.inc`, flags `HOENN_FLAGS_SPARE` + 0x20–0x22: the GOLDENROD GAME CORNER's PORYGON prize comes with an UP-GRADE (`HoennSeek_EventScript_PrizeUpgrade`, keeps `VAR_RESULT`), the RADIO TOWER DIRECTOR gives a DUBIOUS DISC once the tower is freed (`VAR_GOLDENROD_CITY_STATE` ≥ 10), and the ROUTE 34 DAY-CARE lady gives a HAPPINY egg and an OVAL STONE once you've hatched an egg (`specialvar HoennHatchedEggCount`, `GAME_STAT_HATCHED_EGGS`).

## Mossdeep's mind reader: IVs and abilities (1.0 part 14a)

Emerald's unused link-games building (`MossdeepCity_GameCorner_1F`) is the guru's parlor; scripts in `data/scripts/hoenn_mind_reader.inc`, specials in `src/hoenn_specials.c`.

- Locked until Tate & Liza are beaten (`FLAG_HOENN_STAMP_GYM_7`); `FLAG_HOENN_MET_MIND_READER` (0x1BD2) skips his intro after the first visit.
- POTENTIAL: one IV to 31 for 1 Star Piece (the list shows current IVs). ABILITY: the species' other regular ability for 1, its hidden ability for 3. Star Pieces: a handful on Hoenn/Johto routes, and wild Staryu/Starmie can hold them.
- **Dynamic menus free every entry's name when they close**, so anything pushed with `MultichoiceDynamic_PushElement` must be an `Alloc`ed copy, never a pointer into ROM (that hung the ability list).

## MAVIS: egg and event moves (Nov 29)

*Nov 29, Aidan's "overpowered" tutor*

`src/hoenn_move_tutor.c` (its header explains it), scripts in `data/scripts/hoenn_move_tutor.inc`. She sits on the right-hand chair in `FallarborTown_MoveRelearnersHouse` (7,4), across the table from Emerald's relearner. EGG MOVE: any egg move of the first stage for 1 BIG PEARL; EVENT MOVE: a move from `sEventMoves` (Pokémon Box eggs, surfing/flying Pikachu, the 2010 beasts, the 2015 Rayquaza, Jirachi, Celebi, Victini) for 3 STAR PIECES; she charges only once a move is learned.

- **Both use the expansion's own move relearner screen**, so nothing is saved: the script sets `FLAG_HOENN_TUTOR_EGG` (opens the egg list, which HnS gates on `P_FLAG_EGG_MOVES` = 0; hook `HOENN_TUTOR_EGG_ON()` in `GetRelearnerEggMoves`/`HasRelearnerEggMoves`) or `FLAG_HOENN_TUTOR_EVENT` (two `#if IS_HNS` lines in `src/move_relearner.c` hand the tutor-move list to `HoennEventTutorMoves`), and `special HoennTutorClear` clears both on every way out. The relearner leaves `VAR_0x8004` TRUE when a move was learned, FALSE on giving up. Event moves the species can learn another way (level, egg, TM, tutor) are dropped at run time, so the table can list freely (Zigzagoon's EXTREME SPEED and Pikachu's SURF drop out in this build). Flags shared 2.1 +0x04–0x07.
- **Aidan's additions:** Mew TELEPORT/HYPNOSIS/SYNTHESIS, WISH (Blissey, Salamence, Hypno, Kangaskhan, Lickitung), SELF-DESTRUCT (Wailord, Mewtwo), BATON PASS (the three birds, Lunatone, Hypno), FOLLOW ME (Magmar, Electabuzz), LEECH SEED (Vileplume); Snorlax's SELF-DESTRUCT, Clefable's SOFT-BOILED and Zigzagoon's BELLY DRUM were left out because they are already learnable. A table row covers the species' evolutions too (Magmortar, Electivire, Lickilicky). Before adding a row, check the move against the level-up, egg and teachable lists of both move modes (the challenge menu's classic moves use `gLevelUpLearnsets_Gen3`/`gEggMoves_Gen3`); the run-time filter drops it anyway. ETHAN or LYRA's call `HOENN_CALL_MAVIS` (114) rings once `FLAG_VISITED_SLATEPORT_CITY` is set (PROF. OAK trades letters with her brother).
- **Testing:** `chooseboxmon` opens the PC view; UP, UP, A opens the party.

## SERA and SOLA: EVs (Nov 29)

**SERA** (`SaffronCity_House1_hns` (10,5), MR. PSYCHIC's house) and her twin **SOLA** (`MossdeepCity_GameCorner_1F` (10,4), the mind reader's parlor) run `HoennSeek_EventScript_MediumSera/Sola` (`data/scripts/hoenn_ev_editor.inc`, C in `src/hoenn_ev_editor.c`): MOVE moves HALF (rounded up) or ALL of one stat's EVs into another, only at 510 total, capped at 252 (the rest stays, "couldn't take in much more"); CLEAR zeroes one stat after a warning and two YES/NO. No numbers anywhere. Flags shared +0x01–0x03; ETHAN or LYRA's call `HOENN_CALL_MEDIUMS` (113) after `FLAG_BADGE09_GET`.

- **Testing:** the test ROM's Script_7 now also takes nature (`VAR_0x8007`), ability (`VAR_0x8000`) and EVs (`VAR_TEMP_0..5`) (`tools/hoenn/emu/playtest_full/comp.py`); EVs are bytes 0–5 of substruct 2.

## Box wallpapers (2.1-33)

`data/hoenn/wallpapers.json` (its comment documents the format; **append only**, a wallpaper's ID is 17 + its place and is saved in every box) → `tools/hoenn/gen_hoenn_wallpapers.py` (its header explains it; in `regen_all.sh` after the DAN generator; `--mock FILE` draws a sheet) → `graphics/pokemon_storage/wallpapers/hoenn/<key>/`, `include/constants/hoenn_wallpapers.h` and `src/data/hoenn_wallpapers.h`. Each picture is an Emerald wallpaper recoloured (`tint`: hue, sat, val, `colorize` for grey ones), a crop of a map in the title strip (`render_layout.render_image`) and box icons stamped on the box, re-quantized to 15 colours per palette and re-tiled (≤ 256 tiles; the largest uses 104). Hooks: `src/data/wallpapers.h` (enum, `sWallpapers` now sized `WALLPAPER_COUNT`, title colours) and `src/pokemon_storage_system.c` (set and menu ids inside `#if IS_HNS`; a wallpaper's menu id must stay `MENU_FOREST + id`, so the menu enum is inserted right after `MENU_SIMPLE`; `AddWallpaperSetsMenu`, `AddWallpapersMenu`'s `default:` and `sMenuTexts`). Code in `src/hoenn_wallpapers.c`: `HoennWallpaperUnlocked` (chain var at `HOENN_CHAIN_DONE`, or the friend's `VAR_HOENN_FRIEND_LV_*` / `FLAG_HOENN_HARD_BEAT_*`), `HoennWallpaperSetList` (a set's wallpapers shown now), `HoennWallpaperSetShown`.

- **The set menu holds 7 rows** (`menuItems[7]`), so WALDA's FRIENDS lives in AWARDS. `HoennSeek_EventScript_WallpaperNews` (`data/scripts/hoenn_wallpapers.inc`; `specialvar HoennWallpaperTakeNews`, a bit per wallpaper in `VAR_HOENN_WALLPAPER_NEWS`, lane A var +0x09) is called after each chain's last step and after a friend win.
- **Testing:** debug menu PC/Bag → Access PC → SOMEONE'S PC → MOVE POKéMON, UP to the box title, A, DOWN, A; `VAR_HOENN_CHAIN_BROCK` is 0x7124, `VAR_HOENN_FRIEND_LV_BRIDGETTE` 0x7109.
- **`HoennSeek_EventScript_WallpaperNews` loops** until every new wallpaper is named.
- **17 wallpapers today** (5 JOHTO-KANTO, 6 HOENN, 6 AWARDS). `VAR_HOENN_WALLPAPER_NEWS` has a bit per wallpaper and is full: the 17th (TWO TEAMS) is named by the scene that gives it. An 18th has to do the same, or needs a second var.
