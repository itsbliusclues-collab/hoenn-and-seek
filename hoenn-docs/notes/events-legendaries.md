# Legendary chains (2.0 parts 34a–37)

Read this before you touch a legendary or mythical Pokémon. PANGEA's legendaries are in `pangea-maps.md`, the armored MEWTWO and MEWTWO's trust in `stories-kanto.md`.

**How it works overall:** HnS brings its legendaries back after every Hall of Fame. Hoenn & Seek keeps its own caught and met flags, gives each one a chain with clues, and brings a knocked-out one back the next day (`src/hoenn_respawn.c`, or the event's own daily flag). None may have another source (`data/hoenn/distribution.json`).

## The three birds (2.0 part 34a)

Part 34a section of `hoenn_lane_b.inc`, specials in `src/hoenn_lane_b.c`, flags in lane B's `FLAGS_F` (+0x00–0x0F) and daily +2..+4, call `HOENN_CALL_BIRDS` (71). Key items `ITEM_THUNDER_FEATHER` (907), `ITEM_FLAME_FEATHER` (908).

- **HnS's `FLAG_HIDE_ZAPDOS/ARTICUNO/MOLTRES` are 0**, so the bird objects take `FLAG_HOENN_HIDE_<BIRD>` and run `HoennSeek_EventScript_<Bird>Roost`. Every roost uses one pattern: OnTransition sets `VAR_0x8009` = `HOENN_BIRD_*` (not 0x8004–0x8006: `seteventmon` uses those) and calls `specialvar HoennBirdRoostState` (EMPTY / CALL = arm `VAR_TEMP_6` triggers / WAITING = landed, shown); the trigger script `setobjectxyperm`s the bird to its start tile, `addobject`s it, walks it down (`BirdLand`/`BirdLandFromLeft`) and calls `HoennBirdLand`; after the battle `specialvar HoennBirdBattleEnded` sets caught or gone-today and the script removes it. Triggers: Route 10 (3–8, 51–52), Seafoam B1F (28–34, 31–33 minus two), Moltres room (16–18, 15; roost moved to (17,18)). Bill (`HoennSeek_EventScript_BillBirds`) and the manager (`…PowerPlantManager`) fall back to HnS's scripts without `FLAG_GOT_EEVEE` / before `VAR_KANTO_ROCKET_STORY_STATE` 7. Route 113: `LOCALID_HOENN_ROUTE113_MOLTRES` (65,9) and `LOCALID_HOENN_FLAME_FEATHER` (57,4), triggers at x 56, rows 2–12 (`VAR_TEMP_6`).
- **Testing:** a full party sends a catch through the naming screen and a "send to PC" prompt; Bill's report needs ~14 A presses.

## Lugia (2.0 part 34b)

Part 34b section of `hoenn_lane_a.inc`, flags `HOENN_LANE_A_FLAGS_F` + 0x0E–0x10, call `HOENN_CALL_LUGIA` = 46.

- **Shrine:** part 32's lagoon stone (`HoennSeek_EventScript_LagoonShrine`) counts the FROST, THUNDER and FLAME FEATHERS and the SILVER WING with `checkitem` (the feathers stay in the bag: the roosts call the birds through `CheckBagHasItem`); with all four it sets `FLAG_HOENN_LUGIA_SHRINE_OPEN` and `FLAG_HIDE_WHIRL_ISLANDS_TENTACRUEL` (Route 41's south-west), and if `VAR_COMPLETED_LUGIA` is 3 and Lugia isn't caught, sets it to 4 (HnS's post-story encounter, Lv 70).
- **Chamber gate:** one `goto_if_unset` line at the top of `WhirlIslands_LugiaChamber_MapScript_LugiaPostStoryEncounter` (HnS's script) jumps to `HoennSeek_EventScript_LugiaChamberAsleep` (hides Lugia and the Kimono Girls) until the shrine is open. HnS's story battle (var 2) is untouched.
- **Cameo:** Route 41 is at 64 object templates, so the night cameo borrows the Lanturn light's template: `special HoennLugiaCameoPrepare` rewrites that template's graphicsId (Lugia) and movement in the RAM copy (`gSaveBlock1Ptr->objectEventTemplates`) before `addobject`; the next map load restores it. Triggers: row 56, x 52–63, `VAR_TEMP_4` 1 (armed by Route 41's night OnTransition once the lagoon is found and the prophecy known).
- Hint: the Olivine Pokémon Center fisher (`OlivinePCFisher`, rumor `LUGIA_SONG`).
- **Testing:** the base save needs `VAR_COMPLETED_LUGIA` (0x405F) = 3; item IDs FROST 906, THUNDER 907, FLAME 908, SILVER_WING 889; the cameo triggers are two steps north of the lagoon warp-out tile (57,58).

## Mewtwo and Mew (2.0 part 35a)

Part 35a section of `hoenn_lane_b.inc`, code in `src/hoenn_lane_b.c`, flags lane B `FLAGS_F` +0x22–0x34 and daily +0x0D, calls `HOENN_CALL_MEWTWO` (77), `HOENN_CALL_MEW` (78).

- **The MANSION's journal pages** are sign bg events (`HoennSeek_EventScript_JournalPage<Spot>`, flags `FLAG_HOENN_JOURNAL_PAGE_1..6`, `specialvar HoennJournalPageCount`); page 6 is MR. FUJI's (object script swap, falls back to HnS's at 0 pages).
- **Cameo:** `specialvar HoennMewtwoCameoDue` always sets the cameo object's hide flag (so it's never visible outside the scene) and answers whether it's due (the lab's MEWTWO freed, `FLAG_HOENN_ARMOR_BROKEN`; not yet seen, not caught); Cinnabar's OnTransition arms `VAR_TEMP_5` for its ON_FRAME table, and the page-1 script runs the scene directly; the scene clears the flag and `addobject`s with `Movement_TeleportIn`.
- **Cerulean B2F:** ON_TRANSITION → `specialvar HoennMewtwoState` (freed, not caught, not gone today; the pages don't count any more); `HoennMewtwoBattleEnded` like `HoennLegendBattleEnded`.
- **Mew blurs:** each route's OnTransition sets `VAR_0x8009` = `HOENN_MEW_ROUTE*` and calls `specialvar HoennMewBlurState` (hours `HOENN_MEW_DAWN_BEGIN`–`_END`, piece not found, `FLAG_CAUGHT_MEW` clear; HnS's Hall of Fame clears that flag), which hides the blur on every arrival. **Only MEWTWO brings it out** (2.3, `src/hoenn_mew_sense.c`, `data/scripts/hoenn_mew_sense.inc`): with MEWTWO walking behind you, `HoennMewSenseOnStep` runs on every step until the blur's tile is on screen; MEWTWO stops, the blur appears and `VAR_TEMP_6` is armed. With the FOLLOWER option off, a MEWTWO leading the party shakes its ball instead. Pieces found before this still count. `FLAG_HOENN_MEWTWO_SENSED_MEW` picks the shorter line next time and MAY's version of the call. MR. FUJI hints at it once MEWTWO trusts you, and a rumor does too. The ring triggers are every walkable tile at Chebyshev distance 3 from the Mew, **at that tile's elevation** (coord events match elevation, or 0). The third piece gives `ITEM_OLD_SEA_MAP` (HnS's Vermilion sailor takes it to Faraway Island); Vermilion's own OLD SEA MAP ball runs `HoennSeek_EventScript_VermilionBigPearl`.
- **Since 2.3 (Bryan: one MEWTWO)** it's the one from ROCKET's lab under CINNABAR: `stories-kanto.md`, K5.
- **Testing:** the ferry test needs `FLAG_RETURNED_MACHINE_PART` and `VAR_SSAQUA_STATE` 7, and the sailor's menu is up after the first A (DOWN×3 = FARAWAY ISLAND).

## Ho-Oh, Raikou/Entei, Celebi (2.0 part 35b)

Code in `src/hoenn_johto_legends.c` (its header explains the design), scripts in `data/scripts/hoenn_johto_legends.inc`, flags `HOENN_LANE_A_FLAGS_F` + 0x00–0x0D, daily `HOENN_LANE_A_DAILY` + 2–4, call `HOENN_CALL_RAINBOW` = 41.

- **HnS's legendaries come back after every Hall of Fame** (`VAR_COMPLETED_HO_OH` 4, roamers re-inited, the second Celebi), and HnS never sets `FLAG_CAUGHT_RAIKOU`/`ENTEI`: Hoenn & Seek's own `FLAG_HOENN_MET_*`/`CAUGHT_*` are set by `HoennJohtoBeastBattleEnded` (one line in `HoennRoamerBattleEnded`, `src/hoenn_roamer.c`). `InitRoamer` marks all three beasts as seen in the dex, so "seen" can't be read from the Pokédex.
- **Ho-Oh:** the state-4 branch of `TinTower_RoofDay`'s OnTransition calls `HoennSeek_EventScript_HoOhDawnGate` (`specialvar HoennHoOhClue`: CLEAR BELL, the Ruins' Ho-Oh panel `FLAG_COMPLETED_HOOH_PUZZLE`, both beasts met + `VAR_SUICUNE_ENCOUNTERS` ≥ 8, `TIME_MORNING`); the night roof is its own map (`TinTower_RoofNight_hns`, with an ON_TRANSITION that hides the state-4 Ho-Oh). The CLEAR BELL only comes from the Theater on Ho-Oh's story path, so the Tin Tower 1F middle sage (`HoennSeek_EventScript_TinTowerSage`) gives it to anyone holding the Rainbow Wing (the Pewter grandpa's gift on Lugia's path).
- **Rainbow cameo:** Ecruteak's ON_FRAME table (`VAR_TEMP_1` 1, armed by OnTransition) flies `LOCALID_HOENN_ECRUTEAK_HOOH` across two tiles above you; its template sits at (−8,0) with no flag, so it never spawns until `setobjectxyperm` + `addobject` (a negative coordinate has to go through a var: a literal is read as a var ID above 0x4000). Elevation 13 draws it above roofs.
- **Radio:** `HoennRadioEusineReport` adds up to three lines to the intro of OAK's POKéMON TALK (radio segment `EUSINE_NOTES`). It reports `GetRoamerLocation` of the uncaught beast once EUSINE (Celadon Pokémon Center, object script swap) has your catch.
- **Celebi:** the Ilex shrine's bg script is `HoennSeek_EventScript_IlexShrine`, which only lets the GS BALL scene run once the three offerings are in (since Dec 23 that scene is the trip to the past, below); soil spots are bg events at Ilex (30,35) (the clearing floor left of the shrine), Viridian Forest (39–40,59) and Petalburg Woods (36–37,27). `special Bag_ChooseBerry` (as in `berry_tree.inc`) picks the berry; a daily flag marks "planted today", so the berry has grown once the day turns.
- **Testing:** the radio needs `FLAG_SYS_POKENAV_GET` (0x892), `FLAG_ADDED_MATCH_CALL_TO_POKENAV` (0x246) and `FLAG_ENABLE_RADIO` (0x25E); RADIO is the 4th POKéGEAR item, hold RIGHT ~41 frames to reach 13. A roamer can be put on your map by writing a `struct Roamer` (SaveBlock1 +12348 since 2.1-36d, 28 bytes each) and `sRoamerLocation` (EWRAM symbol, 2 bytes per slot), then walking in grass (1 in 4 wild encounters is the roamer). Items: CLEAR BELL 881, RAINBOW WING 886, GS BALL 875, ORAN BERRY 520.

## CELEBI's forest of the past (Dec 23)

With KURT's GS BALL (`VAR_AZALEA_TOWN_STATE` 9), the ILEX shrine at dawn takes you to ILEX FOREST before the shrine was built. A carpenter, KURT's grandfather, is looking for the right spot; you follow a light to it and CELEBI battles you there. The design is in the header of `data/scripts/hoenn_past_forest.inc`. Approved by Aidan (text and map look).

- **Files:** `data/scripts/hoenn_past_forest.inc`, `src/hoenn_past_forest.c` (text on the white screen, the call), `data/maps/IlexForest_Past_hoenn/`. The map and both tilesets are painted by `tools/hoenn/gen_hoenn_past_forest.py` from `data/hoenn/past_forest.json`; edit that, not the layout.
- **HnS's own GS BALL battle no longer runs** (`IlexForest_EventScript_Celebi_Event` is still in the file, unused). State 9 stays until you catch CELEBI; the trip can be made once a day (`FLAG_HOENN_DAILY_PAST_FOREST`), always to the same morning. Caught: KURT, then state 10. A ONE TYPE run that can't own CELEBI gets state 10 after the battle however it ends.
- **The light** is the path `PAST_FOREST` in `light_paths.json` (`events-hidden-places.md`). Its stop is kept in `VAR_HOENN_PAST_LIGHT`, a saved var, so a save in the forest works. Moving a tree near its route can block it: re-run `gen_hoenn_lights.py`.
- **Wrong turns** are coord triggers that fade you back to the last clearing. They need `VAR_TEMP_5` 0.
- **The map is `MAP_TYPE_INDOOR`,** so that no night tint, cave flash or Fly applies. Its battle therefore asks for the BUILDING background, which `battle_environments.json` points at the woods.
- **No warps:** `check_reach.py` calls everything on this map unreachable. `past_forest_run.py` walks it instead.
- **`FLAG_HOENN_PAST_INSIDE`** says you're there (the journal's step). A whiteout clears it in `EventScript_WhiteOut`.
- **PANGEA:** `pangea-systems.md`, "The way in".
- **Testing:** `tools/hoenn/emu/playtest23/past_forest_run.py` (trip, follow, caught, ko, ran, lost, limited, turns, before, journal, pangea).

## Weather legendaries (2.0 part 36)

Part 36 section of `hoenn_lane_b.inc`, code in `src/hoenn_lane_b.c`, flags lane B `FLAGS_F` +0x10–0x21 and daily +9..+0xC, RAYQUAZA's story around it is in `orbs-story.md`. Calls `HOENN_CALL_TITANS` (75), `HOENN_CALL_RAYQUAZA` (76), key items `ITEM_JADE_ORB` (909, upstream's unused jade_orb art, declared in `include/graphics.h`) and `ITEM_ENIGMA_STONE` (910).

- **HnS's `FLAG_HIDE_KYOGRE/GROUDON/RAYQUAZA/LATIAS/LATIOS` are real flags, but HnS's Hall of Fame and S.S. Aqua scripts clear them**, so the objects take `FLAG_HOENN_HIDE_<LEGEND>` and lane B scripts. One pattern for all four: the map's OnTransition sets `VAR_0x8009` = `HOENN_LEGEND_*` and calls `specialvar HoennLegendState` (shows/hides; for the Lati it picks the non-roaming one by `VAR_ROAMER_POKEMON_HNS`, 0 = Latios waits); after the battle `specialvar HoennLegendBattleEnded` (caught for good / knocked out today / ran = stays). Kyogre and Groudon need their ORB in the bag on the Seafoam waters' special day (Routes 19/20 share it, offset 3; `SPECIAL_DAY` on the route, not the cave); Rayquaza the JADE ORB at hour `HOENN_RAYQUAZA_HOUR` (12) unless Route 47's rain day; the Lati the ENIGMA STONE.
- **`HoennOrbWeather`** (one-line hook at the end of `HoennCycleMapWeather`) needs `FLAG_HOENN_GOT_ORBS`, the end of the stolen ORBS story (`orbs-story.md`). It turns that fog day into `WEATHER_DOWNPOUR` on Route 19 / `WEATHER_DROUGHT` on Route 20 while the ORB is in the bag and the titan isn't caught. Sky Pillar's mural is a sign bg event at (14,14), between the stairs and the door (until Dec 23 it was at (21,14), shut in by boulders, so nobody could get the JADE ORB); the shards are sign bg events (`HoennEnigmaShardCount`); the old man (Mt. Pyre; since H69 he starts the ORB story instead of giving the ORBS) and the Pewter fossil woman are object script swaps that fall back to their own scripts.
- **Testing:** the island Lati walks a loop over the pond, so wait at (13,8) facing down until it's at (13,9).

## Jirachi, Deoxys, Regis, Arceus (2.0 part 37)

Flags lane A F +0x20–0x2D, vars F +0/+1, calls 43–45.

- **Wishes:** `HoennSeek_EventScript_WishMeteorFalls` (clifftop boulder bg events 13–14,5–6), `…WishSpaceCenter` (2F window bg events x 3–11, row 1, facing north), `…WishMoonHollow` (lane B's pool script `goto`s it at night); `specialvar HoennWishCount`. The white rock (`HoennSeek_EventScript_WhiteRock`, map.json swap) needs 3 wishes and `FLAG_HOENN_HIDE_CLEFAIRY_DANCE` clear, then `goto`s HnS's `MtMoon_Outside_EventScript_WhiteRockSpawnJirachi`; Jirachi's object runs `HoennSeek_EventScript_MtMoonJirachi` (knocked out clears `FLAG_SUMMONED_MTMOON_JIRACHI`). Jirachi lands in the pond: surf to (13,10) to battle it.
- **Deoxys:** `specialvar HoennDeoxysSignalNight` (0 day, 1 tonight already logged, 2 new night; `VAR_HOENN_DEOXYS_NIGHT` = night's day number + 2, so day 0's small hours can't underflow); the 2F scientist **wanders**, so tests use `talk_to`.
- **Regi boulders** (`LOCALID_HOENN_REGI_SEAL_ROCK/ICE/STEEL`, `OBJ_EVENT_GFX_PUSHABLE_BOULDER_HNS`) stand on HnS's door tiles (9,44), (7,48), (8,54); their flags `FLAG_HOENN_REGI_HIDE_*` are decided by `HoennSeek_EventScript_RegiSealsArm` from `VAR_PLATECOUNTER` (3/6/9) and `FLAG_HOENN_REGI_OPEN_*`; `removeobject VAR_LAST_TALKED` hides the one you talked to.
- **The Regi doors are west arrow warps** (behavior 0x63): step on, then press LEFT.
- **Arceus:** one line at `SinjohRuins_ArceusRoom_EventScript_ArceusPhase2`.
- **Testing:** `VAR_SINJOH_STORYLINE` 12 + clear `FLAG_HIDE_SINJOHRUINS_ARCEUSROOM_ARCEUS` (932) puts Arceus at (18,18); talk from (18,19). Party species for Relicanth/Wailord: rewrite substruct 0's species and the checksum (the scratch `set_species` follows `mon.py`'s `set_friendship`).
- **`FLAG_HOENN_DAILY_JIRACHI_GONE`** (lane A daily + 6, in `sNightlyFlags`): a knockout sets it, and the white rock says "waiting" for the rest of that night.
