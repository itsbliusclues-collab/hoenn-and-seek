# Hidden places and event chains (2.0 parts 22a–32)

Read this before you touch one of these chains, or to copy a mechanic from one:

- **a roamer with its own few routes:** ABSOL
- **a camera that follows someone:** the Trapinch (desert song A)
- **a key item that runs a script from the bag:** the SAND CHIME (desert song B)
- **"follow the lights":** night dive A, OLIVINE nights, the NUMEL caravan (`stories-hoenn.md`)
- **a sliding-ice puzzle, a chase on ice:** the ice chamber, the Sneasel thief
- **moving hazards you must dodge:** the Tauros stampede
- **a scripted follower:** the KANGASKHAN baby, the AMPHAROS

Most scripts are in `data/scripts/hoenn_hidden.inc`, `hoenn_lane_a.inc` and `hoenn_lane_b.inc`.

## Absol, a roamer on ROUTES 119, 120 and 121 (2.0 part 22a; three routes since 2.3, Dec 23)

`src/hoenn_roamer.c` (its header explains the design), scene in `data/scripts/hoenn_hidden.inc`, flags in part 22a's section of `hoenn_events.h`. Absol is an ordinary roamer struct marked by `locationTableId` = `HOENN_ROAMER_TABLE_ABSOL` (0xA5) + species, **never by slot**. Eight one-line hooks in `src/roamer.c` (`RoamerMove` hands it to `HoennAbsolWander`; `HoennIsAbsolRoamer` early returns in `RoamerMoveToOtherLocationSet`, `TryAttractRoamer`; `HoennAbsolIsAt` in `IsRoamerAt`; `HoennGetAbsolLocation` in `GetRoamerLocation` for the dex; `HoennTuneRoamerMon` at the end of `CreateRoamerMonInstance` for its moves and Razor Claw; `HoennRoamerBattleEnded` in `UpdateRoamerHPStatus` sets the caught flag; `HoennRoamerSlotReserved` in `GetFirstInactiveRoamerIndex`). A knocked-out Absol is inactive (battle_main.c) but its slot stays reserved until it's caught, so the Hall of Fame's `InitRoamer`/`InitKantoRoamers` can't overwrite it. It only "is at" its route on Route 120's storm day (`HoennIsSpecialWeatherDay`), evening or night, with HP left.

- **Where it is:** `sAbsolFromHome` (one EWRAM byte, -1/0/1 = Route 119/120/121, not saved: Route 120 after a load). Walking over a map edge moves it to a neighbouring route half the time (always would let you and it miss each other forever), getting away from a battle always does, doors and Fly never do. The ridge scene puts it back on Route 120.
- **The storm:** Route 121 has a thunderstorm on the same day (`weather_cycles.json`; it was rain, so its MASQUERAIN days and forecast line are gone). Route 119 keeps Emerald's own cycle: plain rain that day.

- **`sRoamerLocation` only ever holds map group 0** (Emerald's `ROAMER_MAP_GROUP`), so any other non-Johto/Kanto roamer needs the same `IsRoamerAt` treatment. Its battle uses the normal wild theme (one line in `BattleSetup_StartRoamerBattle`). The ridge object is `LOCALID_HOENN_ABSOL_CLIFF` (15,50); row 52's 32 walkable tiles are `VAR_TEMP_4` triggers.
- **Testing:** `SaveBlock1 + 12348` is the roamer array (28 bytes each: species +8, HP +0xA, level +0xC, active +0x13, table +0x16); **don't poke flag 0x965 (2405) in tests: it's `FLAG_DISABLE_ENCOUNTERS`**; Route 120's weather offset is 1, so stage 1 is its storm day. `playtest23/absol_roams_run.py` covers the scene, crossings, battles, knockout, catch, lines and the POKéDEX's AREA page.
- **Not while surfing (22r, Bryan):** `HoennAbsolIsAt` returns FALSE when the player surfs, since `TryStartRoamerEncounter` also runs for water encounters.

## Wailord and Chimecho (2.0 part 22b)

Same scripts file.

- **Wailord** sleeps at Route 131 (17,38) (`LOCALID_HOENN_WAILORD_STRAIT`, object flag `FLAG_HOENN_WAILORD_MOVED`); the nook became a strait through `composed_maps.json` patches on **both** `LAYOUT_ROUTE131` and `LAYOUT_ROUTE131_SKY_PILLAR` (Route 131's OnTransition always swaps in the Sky Pillar layout, so a patch to only the first one never shows). Its trigger (17,39) `warp`s into `Route131_Atoll_hoenn` (13,1) still surfing; the atoll's top gap (13,0) warps back.
- **`HoennTuneWildMon` takes `VAR_0x8006` = `HOENN_TUNE_IV_HP`** for a perfect HP IV only. After its first battle it sleeps in the lagoon (`LOCALID_HOENN_WAILORD_ATOLL`, hidden on arrival if caught or `FLAG_HOENN_WEEKLY_WAILORD`). Atoll hidden items use the 2.0 hidden-item flags (`FLAG_HOENN_HIDDEN_ATOLL_1..3` = 0x2000–0x2002, the first ones used); its wild table is in HnS's `src/data/wild_encounters.json`.
- **22r:** the pocket around the Wailord was closed off by rock (reachable only by warping); a patch removes the small rock at (18–19, 33–34), so a winding channel leads in from the open sea at (20,33).
- **Chimecho:** one `call` in Mt. Pyre summit's OnTransition arms `VAR_TEMP_4` at night; triggers at (17,11), (15,4)/(15,6), (11,5) are the rings (BFS distances 16/9/4 from (8,4), `LOCALID_HOENN_CHIMECHO`).
- **Testing:** a debug warp onto water starts you surfing; `fight()` in `pt.py` re-pokes the foe's HP every round, which can keep a 1-HP foe alive (poke it once, then attack).

## Meteor Falls (2.0 part 23)

Same scripts file.

- **Chorus:** 1F_1R's new cave mouth (27,3) (a copy of the (10,3) doorway, `composed_maps.json` patches, warp 6) leads to `MeteorFalls_Clifftop_hoenn` (composed map, warp 0 at (8,12) is an arrival point; the bottom path's (8–9,13) triggers warp back to 1F (27,4)). Saturday mornings, weekly: OnTransition sets `VAR_TEMP_1` 1, an ON_FRAME entry gives the intro (2), row 11 tiles behind the boulders watch, row 10 gaps scatter (3). The shiny Altaria object is `OBJ_EVENT_GFX_MON_BASE+SPECIES_ALTARIA+OBJ_EVENT_MON_SHINY`; **`HoennTuneWildMonSlot` takes `HOENN_TUNE_SHINY` (4)** in `VAR_0x8009` to force a shiny.
- **Bagon:** B1F_2R (6,4) (`LOCALID_HOENN_BAGON`), mornings, daily; row-7 water triggers play the leap (the ledge is off screen from the entrance, so the trigger is where it's in view: **check a scene's objects are on screen from its trigger tile**).
- **Metagross:** Steven's cave, nights, weekly; Metang at (10,9)/(12,9), triggers (15–16,12); `fadescreen FADE_TO_WHITE` hides the swap.
- The chorus gives a STAR PIECE (Bryan).
- **Testing:** `e.give_item` with `ITEM_GLASS_FLUTE` (903).

## Flygon desert song A (2.0 part 24a)

Scripts in `data/scripts/hoenn_hidden.inc` (Part 24a section), flags 0x33–0x37 of `HOENN_FLAGS_E_HOENN` + daily 0x0E, `ITEM_SINGING_SAND` (key item after `ITEM_GLASS_FLUTE`, Soft Sand's icon). Route 111's OnTransition `call` shows the Trapinch (`LOCALID_HOENN_DESERT_TRAPINCH`, (26,58)) on evenings and arms `VAR_TEMP_4` on a ring of 32 triggers four tiles out; the scene follows it with a camera object (`StarterPanTo`, then the camera walks the same path as the Trapinch) to the sand hollow (29–31, 35–36; bg events `DesertHollow`).

- **Route 111 has two layouts** (`LAYOUT_ROUTE111` and `LAYOUT_ROUTE111_NO_MIRAGE_TOWER`, swapped in by OnTransition while the tower is hidden): patch both, or the change only shows some days.
- **`FLDEFF_SAND_HOLE` loops forever** (DexNav's), so `waitfieldeffect` on it hangs; the burrow uses `FLDEFF_DUST`. Mon objects with `TRACKS_FOOT` (Trapinch) leave footprints on sand by themselves. Desert Underpass: OnTransition `call` shows the Vibrava (`LOCALID_HOENN_UNDERPASS_VIBRAVA`, (104,4)) once `FLAG_HOENN_DESERT_SONG_HEARD` is set and the sand isn't yours; row-7 triggers (101–102) play the hum; talking starts a scaled, uncatchable battle with Boomburst. Brendan's call `HOENN_CALL_SINGING_SAND` comes from `HoennHiddenDueCall`.
- **The Trapinch's path is column 26** and objects walk through the player during scripted movement, so the scene steps you left off the ring's north tile (26,54) first (24r); if the path or the ring changes, check every ring tile against it.
- **Testing:** the Underpass has wild encounters that break scripted walks (use the debug encounter toggle, not flag 0x965 directly); the debug save lacks `FLAG_HOENN_BM_PHONE`, so poke it to test the call.

## Flygon desert song B (2.0 part 24b)

Same scripts file (Part 24b section), flags 0x38–0x3F of `HOENN_FLAGS_E_HOENN` + daily 0x0F, `ITEM_SAND_CHIME` (key item after `ITEM_SINGING_SAND`, Soothe Bell's icon).

- **A key item that runs a script from the bag:** `ItemUseOutOfBattle_HoennSandChime` (`src/item_use.c`, next to the Poké Flute) sets `sItemUseOnFieldCB` to a task that calls `ScriptContext_SetupScript(HoennSeek_EventScript_RingSandChime)`; works from the bag and from SELECT.
- **Mirage Tower:** `SetMirageTowerVisibility` (`src/mirage_tower.c`, one `#if IS_HNS` line) takes `HoennMirageTowerRung()` (`src/hoenn_hidden.c`) instead of Emerald's coin flip; Route 111's OnTransition already swaps layouts from `FLAG_MIRAGE_TOWER_VISIBLE`. The chime script sets the daily flag and `warpsilent`s to the player's own tile (vars) behind a white fade, so OnTransition re-runs. `specialvar VAR_RESULT, HoennSandChimePlace` answers elsewhere / desert / on the tower's tiles. Once a fossil is taken (`VAR_MIRAGE_TOWER_STATE` ≠ 0) Emerald's check hides it for good. Mirage Tower 4F has an ON_TRANSITION entry for the Flygon (`LOCALID_HOENN_MIRAGE_FLYGON`); its fossils run `HoennSeek_EventScript_Mirage{Root,Claw}Fossil` (guarded until `FLAG_HOENN_CAUGHT_FLYGON`). The Route 113 Vibrava (`LOCALID_HOENN_ROUTE113_VIBRAVA`) wanders (range 2×1): tests find it through `gObjectEvents`.
- **Testing:** register an item by writing its ID to `gSaveBlock1Ptr->registeredItem` (+1178 in this build) and press SELECT; Poké Balls are bag pocket 2 (combined pockets), `ITEM_MASTER_BALL` 4; `VAR_REPEL_STEP_COUNT` (0x4021) = 250 stops wild battles without touching flag 0x965. The HnS bicycle's R gear sets `PLAYER_AVATAR_FLAG_MACH_BIKE`; cracked floors only hold at `PLAYER_SPEED_FASTEST` (the third tile of a run), and turning at speed keeps it.

## Night dive A and follow-the-lights (2.0 part 25a)

Scripts in `data/scripts/hoenn_hidden.inc` (Part 25a section), flags 0x40–0x43 of `HOENN_FLAGS_E_HOENN`.

- **Follow-the-lights** is reusable: add a path to `data/hoenn/light_paths.json` (map, light object `local_id` standing on `start`, `end`, `spacing`, `near`, `lost`, a `stage_var` VAR_TEMP the map doesn't use, `end_script`), run `tools/hoenn/gen_hoenn_lights.py` (writes `src/data/hoenn_light_paths.h`; **re-run it after moving the light object or changing the layout**). A path may also stop once for a scene (`wait_stop`, `wait_script`, `wait_flag`), and `HoennLightsRestore` puts the light back at its saved stop on a map load (CELEBI's forest of the past uses both). `src/hoenn_lights.c` (its header explains the design) runs from one hook in `TryStartStepCountScript` (`src/field_control_avatar.c`): the light drifts as a task (the player keeps control), the stage var and the object's template coords move first so off-screen despawns and battles mid-drift lose nothing, and a scatter runs `HoennSeek_EventScript_LightsScatter`. The light is "out" when its object flag is clear, so the map's OnTransition decides the hour. Underwater Route 124 (it had no map scripts) got ON_LOAD (redraws the crack, 44–45,39 = metatiles 0x22C/0x22D, shimmer 0x224 on 44,38) and ON_TRANSITION. The crack trigger (44,38, `VAR_TEMP_3` 1) checks `checkspecies` Chinchou/Lanturn and `warp`s into `Route124_Trench_hoenn` (13,18); the trench's (13,19) trigger warps back to (44,37).
- **Testing:** Underwater Route 124's seaweed has wild battles (`VAR_REPEL_STEP_COUNT` = 250 stops them); to put a Chinchou/Lanturn in the party, rewrite a party slot's species (substruct 0, low 11 bits; recompute the checksum like `mon.py`'s `set_friendship`).

## Night dive B (2.0 part 25b)

Same scripts file (Part 25b section), flags 0x44–0x4E of `HOENN_FLAGS_E_HOENN`, daily 0x10, weekly 0x06–0x08. The trench's OnTransition shows one of three guardian objects on the same tile (17,14) by `HoennNightWeekday`; ON_LOAD redraws the mound's door (metatiles 0x265–0x267 / 0x26D–0x26F, Underwater Route 128's Seafloor Cavern door) and the hollow's glimmer (0x2B8 at 14,3) once `FLAG_HOENN_TRENCH_DOOR_OPEN` is set; the third catch sets it, shakes the camera (`special ShakeCamera`) and redraws in place.

- **Flag commands don't take vars** (`setflag VAR_0x8001` sets a special flag, not the flag in the var), so shared scripts need a tail per flag.
- **Wild held items are rolled at battle start** (`SetWildMonHeldItem`) for any wild mon with no item, so a scripted wild battle that mustn't drop a species' item has to give it one (`VAR_0x8007` for `HoennTuneWildMonSlot`).
- **Testing:** from the overworld, A to talk, A to close the box, wait ~700 frames, A on "You encountered…", wait ~400, then the battle menu is up (BAG is RIGHT).

## Ice chamber A (2.0 part 26a)

Scripts in `data/scripts/hoenn_hidden.inc` (Part 26a section), flags 0x4F–0x53 of `HOENN_FLAGS_E_HOENN` + daily 0x11.

- **Shoal Cave's tide needed a fix:** HnS defines `FLAG_SYS_SHOAL_TIDE` and `FLAG_SYS_SHOAL_ITEM` as 0, so the cave was always at low tide and the Shoal Salt/Shells never came back; `hoenn_custom.h` now maps them to custom flags 0x35/0x36 (inside `#if IS_HNS && !HOENN_NO_REMAP`, after the generated remap). High tide = flag set, decided by `UpdateShoalTideFlag` only when you walk in from Route 125 (tide hours: high 9 AM–3 PM and 9 PM–3 AM). The ice room's ON_LOAD draws the hole at (16,21) (in the south-east ice strip; metatile 0x38B, the Cave tileset's unused ladder-in-ice, MB_LADDER) at low tide and an ice rock (0x37D, collision) at high tide; the layout itself keeps plain ice there. Warp 1 there leads to `ShoalCave_IceChamber_hoenn` (composed map, 18×24, a `grid` of the ice room's own blocks): a 14×11 sliding-ice hall, a 3-row ice wall with one gap (10,13–15), and the inner chamber with a frozen pool where the Glalie (`LOCALID_HOENN_ICE_GLALIE`, (7,19)) waits any time but night.
- **Ice puzzle pieces (Cave tileset, ice palette):** ice 0x38D, ice rocks 0x37D/0x37E (collision), stop patch 0x28F; raised-rock 9-slice 378/379/37A top, 380/381/382 sides, 388/389/37C bottom (37B, 383 concave corners); floor 0x385 with ice edges 38F (ice above), 387 (below), 38C (right), 38E (left); wall ladder 0x377 over 0x37F. The puzzle was designed with a small solver (every slide state can still reach the ladder or the goal; best solution LDRULDLDRURD, 12 slides) and replayed move for move in the emulator: **sliding onto a non-ice tile stops you there, and sliding onto a ladder warps.**
- **Testing:** `pt.walk`-style 16-frame presses are needed to start a slide (6-frame presses only turn you); a debug warp keeps the tide flag, so set it by walking in from Route 125 (22,20) at the right hour.

## Ice chamber B (2.0 part 26b)

Same scripts file (Part 26b section), flags 0x54–0x59 of `HOENN_FLAGS_E_HOENN`, daily 0x12, hidden-item flag 0x03, `ITEM_FROST_FEATHER` (key item after `ITEM_SAND_CHIME`, the EV feather icon in Genius Wing blue). At night the chamber's OnTransition shows the Froslass (`LOCALID_HOENN_ICE_FROSLASS`) on the first pillar and sets `VAR_TEMP_4` (stage 1–5, 6 = stepped out) and `VAR_TEMP_5` (an ON_FRAME intro). Every ice rock has a sign bg event (`HoennSeek_EventScript_IcePillar`): the object on the right pillar is found first, so any bg event that runs mid-chase is a wrong pillar (`warpwhitefade` to warp 0, the ladder). Moving her: `removeobject`, `setobjectxyperm`, then **`clearflag` before `addobject`**: `removeobject` sets the object's flag, so without it she isn't respawned once the camera pans away and back.

- **Coord triggers don't fire while sliding on ice** (forced movement never sets `tookStep`), so ice puzzles need talk-based or ON_FRAME checks.
- **Sliding onto the ladder warps you out**, so path checks must not treat the ladder as a stop (26a's solver did; 26b's pillar check doesn't).
- **Testing:** the camera pans take up to ~1,500 frames, and `where()` reports the camera's tile until the pan is back; the base save needs `FLAG_HAS_MATCH_CALL` (0x1F3) and `FLAG_HOENN_BM_PHONE` for May's call.

## Unown Cipher A (2.0 part 27a)

Code in `src/hoenn_cipher.c` (its header explains the design), scenes in `data/scripts/hoenn_cipher.inc`, flags in part 27a's section of `hoenn_events.h` (the first 11 of `HOENN_LANE_A_FLAGS_E`; call `HOENN_CALL_CIPHER`, 37). `specialvar VAR_RESULT, HoennCipherIsOpen` (all four panels + any Hoenn `FLAG_VISITED_*` or `FLAG_HOENN_CROSSED_STRAIT`). Each Words room's ON_LOAD runs `special HoennCipherDrawRoom` (VAR_0x8004 = room 1–4), which draws with `MapGridSetMetatileIdAt`: room 1's Rosetta (braille row 2, Unown row 3, x 2–18), rooms 2–4's night word (row 3, centred). The weekday word flag is `FLAG_HOENN_CIPHER_WORD_SUN + weekday` (`special HoennCipherNoteWord`, since flag commands can't take a computed flag); `HoennCipherWordCount` puts the count in STR_VAR_1 and the list in STR_VAR_2.

- **Tiles:** `tools/hoenn/gen_hoenn_unown_tiles.py` writes into fixed free slots of `ruins_of_alph_writing_hns` (tiles 958–1021, braille metatiles 0x360–0x379, glow 0x380–0x38D) and `src/data/hoenn_unown_tiles.h`; re-running rewrites the same slots. That secondary tileset is now full of tiles (2 left), so later Unown art needs another tileset. The floor's own Unown letters are metatiles 0x310 + (i/7)·8 + i%7 (A–Z ! ?). Braille in scripts: `braillemessage` with a `brailleformat 0, 0, 0, 0, 0, 0` + `.braille "…$"` text, then `waitbuttonpress` + `closebraillemessage`.
- **Testing:** the harness decodes braille text as garbage; the Ruins lab's hint scientist wanders, so `talk_to` may need a retry.
- **Cipher fixes (27r, review items 34–35):** the Words rooms' sign bg events are repeated on the rows above the floor lines (room 1 row 1, rooms 2–4 rows 1–2), so the line reads from the wall too.

## Unown Cipher B (2.0 part 27b)

C in `src/hoenn_lane_a.c` (its header explains the design), scenes in `hoenn_lane_a.inc`, the lab researcher's fragment lines in `hoenn_cipher.inc`, flags in part 27b's section of `hoenn_events.h` (lane A E +0x0B–0x15), call 38. Each weekday's word names a site (`sGlyphSites`): Bell Tower 2F (13,16), Mt. Moon Square (39,12), Ice Path 1F (33,28), Whirl Islands B2F (34,15), Mt. Mortar 1F south (30,15), Union Cave B1F (22,27), Seafoam 1F (15,13) (ring centres). The ring objects (no local IDs: `LOCALID_*` names are global, so the same name on seven maps is redefined) run `HoennSeek_EventScript_GlyphRing` and share `FLAG_HOENN_CIPHER_HIDE_RING`, which each site map's ON_TRANSITION decides (`call HoennSeek_EventScript_GlyphRingArm`; Whirl Islands B2F and Union Cave B1F got ON_TRANSITION entries; Bell Tower's floors share one OnTransition, so the call runs on every floor and answers FALSE off 2F). Shown at night once that weekday's word was seen (`FLAG_HOENN_CIPHER_WORD_SUN + day`) and until its fragment (`FLAG_HOENN_CIPHER_FRAGMENT_SUN + day`). `HoennGlyphRingPrepare` finds the letter's object by script + graphics ID; `HoennGlyphTakeFragment` removes every object running the ring script.

- **Plain `SPECIES_UNOWN` shows the letter its personality picks** (battle sprites call `GetUnownSpeciesId`), so FOAM's A is recreated with letter 1 (`HoennGlyphSetupBattle`); the other letters are form species.
- **Every Unown form loads its own copy of the same palette**, so `HoennObjectPaletteSpecies` (one hook in `LoadDynamicFollowerPalette`) gives forms plain Unown's tag: a ring takes one sprite palette.
- **Sprite memory (review item 36):** each Unown form loads its whole sheet (96 tiles), so `HoennSeek_EventScript_GlyphRingArm` sets `FLAG_TEMP_HIDE_FOLLOWER` while a ring is out; without it a ring of five plus a follower lost letters.
- **Testing:** the rings need `FLAG_HOENN_CIPHER_ROSETTA` + the word flags and night (`set_hour 22`); the lab researcher needs the four panel flags and a Hoenn visited flag.

## Unown Cipher C (2.0 part 28)

Flags lane A E +0x16–0x1A, daily +5, call 42. The boulder (Ruins Outside (23,27), sign `HoennSeek_EventScript_AlphBoulder`) opens at night once `FLAG_HOENN_CIPHER_TABLET` is set. Its seal Unown are `LOCALID_HOENN_ALPH_SEAL_1..3` (flag `FLAG_HOENN_CIPHER_HIDE_SEAL`, set on every arrival). The ladder is warp 10 on the same tile: the Ruins Outside ON_LOAD draws metatile 0xA9 (Union Cave's doorway, which warps on step) once `FLAG_HOENN_CIPHER_SANCTUM_OPEN` is set, so the warp works only then. `RuinsOfAlph_Sanctum_hoenn` is a composed map from `LAYOUT_RUINS_OF_ALPH_B1F_HNS` (`gMapGroup_SpecialArea2_Hns`).

- **`gettimeofday` writes `VAR_0x8000`**, not `VAR_RESULT`. The mural: `dynmultichoice` with 28 labels + CANCEL, then `special HoennSanctumLetter` (VAR_RESULT index → species in `VAR_0x8004`, letter in STR_VAR_1; index 0 is plain `SPECIES_UNOWN`, which `HoennGlyphSetupBattle` turns into an A). Both the Ruins Outside (on nights the boulder can still open) and the sanctum set `FLAG_TEMP_HIDE_FOLLOWER` on arrival, as the glyph rings do (review item 36). Radio: `HoennRadioUnownBroadcast` fills the UNOWN station's lines.
- **Testing the radio:** set `FLAG_SYS_POKEMON_GET` (2192), `FLAG_SYS_POKENAV_GET` (2194), `FLAG_ADDED_MATCH_CALL_TO_POKENAV` (582) and `FLAG_ENABLE_RADIO` (606), then START → POKéGEAR → RADIO and hold RIGHT ~123 frames to reach 41.

## Shifting tunnels (2.0 part 29)

The Onix's hole follows `HoennNightWeekday()` (review item 41), so it stays put after midnight. Part 29 section of `hoenn_lane_b.inc` (it `.include`s both new maps' `scripts.inc`), specials in `src/hoenn_lane_b.c`, flags lane B `FLAGS_E` +0x06–0x16, daily +5..+8, hidden +0/+1, call `HOENN_CALL_TUNNELS` (72).

- **Progress levels:** `special HoennSetupProgressWildBattle` (species `VAR_0x8004`, floor `VAR_0x8005`) starts a wild battle at your progress level (`HoennScaledAce(HOENN_LADDER_PROGRESS)`) − 5; use it for Johto/Kanto events instead of Hoenn's gym scaling.
- **Onix:** `sOnixHoles` (one per weekday, Rock Tunnel B1F); ON_LOAD draws tonight's hole (Cave_Gray 0x342, `MB_NON_ANIMATED_DOOR`), so warps 6–12 only work while it's drawn; OnTransition arms the once-a-night rumble (`VAR_TEMP_5`, ON_FRAME). `RockTunnel_OnixBore_hoenn` (20×22) is entered from any hole; its exit triggers (7–8,21) warp back below tonight's hole (`HoennOnixHoleExit` → `VAR_0x8008/9`; `warp` takes vars).
- **Dunsparce:** `sBurrowHoles` (one per time of day, Dark Cave South), drawn as Cave_Default 0x286 (`MB_MT_PYRE_HOLE`, a fall) on ON_LOAD; warps 3–6 drop into `DarkCave_Burrow_hoenn` (22×17), where `HoennDrawBurrowRubble` draws the remaining rubble rows (x 10–11, rows 7–10) and `HoennBurrowDig` clears one per `FLAG_HOENN_BURROW_DUG_<TIME>`. Its ladder (14,13; a Union Cave 1F block at elevation 3: the (10,30) one is elevation 4 and can't be entered) goes to Dark Cave warp 7 (20,19).
- **Tangela:** Route 21's islet; the four vine objects take `FLAG_HOENN_TANGELA_CAUGHT` as their flag and OnTransition moves them aside in the morning (`setobjectxyperm` + facing).
- **Raised rock in Cave_Gray/Cave_Default** (painting caves by hand): floor-relative N 289, NW 288, NE 28a, W 290, E 292, S 299, SW 298, SE 29a, inner corners 29b/29c/2a3/2a4, fill 291; Dark Cave adds 2ce above north faces; avoid 1-thick rock (no pieces).
- **Testing:** Dark Cave and Rock Tunnel need Flash for screenshots; Lavender's hint NPC shows the Gengar scene at night, so test it by day.

## Kangaskhan baby (2.0 part 30a)

Part 30a section of `hoenn_lane_b.inc`, specials in `src/hoenn_lane_b.c`, flags lane B `FLAGS_E` +0x17–0x1C, call `HOENN_CALL_KANGASKHAN` (73).

- **A scripted follower:** the baby is drawn as the player's follower Pokémon. `HoennFollowerOverride` (hook in `GetFollowerInfo`) reports species `SPECIES_NONE` while `FLAG_HOENN_KANGA_BABY_FOLLOWING` is set and you're in the Safari Zone; `SPECIES_NONE` then means the baby, only there (`HoennIsKangaBabyGfx` in `SpeciesToGraphicsInfo` → `sHoennKangaBabyGraphicsInfo`, `src/data/hoenn_kanga_baby.h`; `HoennFollowerPaletteSpecies` gives Kangaskhan's palette in both dynamic-palette loaders), and `HoennFollowerScript` swaps its talk script (hook in `GetObjectEventScriptPointerByLocalIdAndMap`). Run `updatefollowingmon` after changing the flag. The Beach's object uses the same graphics ID (`OBJ_EVENT_GFX_MON_BASE+SPECIES_NONE`). The Safari entrance's OnTransition clears the flag, so any exit sends the baby back. The sprite (`graphics/hoenn/kanga_baby/overworld.png`, 32×192, six frames stacked) is drawn by `tools/hoenn/draw_kanga_baby.py`. Brush nook: a `composed_maps.json` grid patch at (3,14). Reunion triggers (7,17)/(7,18), `VAR_TEMP_1` 1.
- **Testing:** on a harness save with the Safari flag poked, also poke `gNumSafariBalls` = 30, or ending a Safari battle hangs; evening is hour 18.

## Tauros stampede (2.0 part 30b)

Part 30b section of `hoenn_lane_b.inc` (it `.include`s the map's `scripts.inc`), code in `src/hoenn_lane_b.c`, flags lane B `FLAGS_E` +0x1D–0x26 and weekly +0, call `HOENN_CALL_STAMPEDE` (74).

- **`FuchsiaCity_SafariZoneHighland_hoenn`** (26×23, composed map) sits above the Safari MOUNTAIN through a **map connection** (Mountain `up`, offset 53; the highland's bottom four rows are the Mountain's top rows, columns 53–67, so the canyon runs on). Its rock was picked by matching each cell's 3×3 plateau/cliff/grass neighbourhood against the Mountain and the Brush (the scratch matcher is described in the composed-maps comment); use the same idea for any new Safari map.
- **A moving-object hazard:** `Task_HoennStampede` (started by the map's ON_RESUME, `special HoennStartStampede`, so it comes back after battles and menus) walks each lane's Tauros with held movements and paces off-screen ones by a countdown (`sHerd`), moving the object templates with them (`SetObjEventTemplateCoords`) so respawns land right; it idles while `ArePlayerFieldControlsLocked()`. A hit = a Tauros's `currentCoords` equal the player's (a step's coords change at its start), which runs `HoennSeek_EventScript_StampedeHit` (`warpsilent` back to (12,18)). OnTransition (`special HoennStampedeReset`) restarts the herd from the map.json places; a lane's direction comes from its object's `MOVEMENT_TYPE_FACE_*`. Lanes are `sStampedeLanes` (row, x range between the walls, speed); change them with the layout. Lead bull: three objects on (13,4), `specialvar HoennStampedeBreed` (`VAR_HOENN_WEEK_SEEN % 3`, skipping caught), `special HoennTuneLeadBull` (Atk/Spe IVs 31), `specialvar HoennLeadBullBattleEnded` (caught or fled = gone for the week); `FLAG_HOENN_WEEKLY_LEAD_BULL` also stops the herd (grazing).
- **A scripted Safari encounter (30b review, Bryan: no battles with your own Pokémon in the Safari):** `special HoennStartScriptedSafariBattle` + `waitstate` after creating the mon; a hook in `CB2_EndSafariBattle` (`HoennSafariScriptedBattleEnd`) returns with `CB2_ReturnToFieldContinueScriptPlayMapMusic`, so the script reads the outcome (out of balls mid-battle still ends the Safari the usual way); after a catch, `specialvar HoennSafariBallsLeft` = 0 means the script ends the Safari (`SafariZone_EventScript_OutOfBalls`).
- **Testing:** event calls (Elm's first) interrupt walks unless `FLAG_HAS_MATCH_CALL` is off; poke `gSafariZoneStepCounter` back to 1000 before long tests (the Safari ended mid-test at 30 steps); a full party sends a catch through the naming screen and the PC prompt (`mon.free_last_slot` first, then START on the naming screen); to cross the lanes, wait until each lane's Tauros is 6+ tiles away.

## Sneasel thief (2.0 part 31a)

`data/scripts/hoenn_lane_a.inc` (Part 31a section), flags `HOENN_LANE_A_FLAGS_E` + 0x20–0x26, daily `HOENN_LANE_A_DAILY` + 0, call `HOENN_CALL_SNEASEL` (39). One `call HoennSeek_EventScript_SneaselArm` in `IcePath_B2F_OnTransition` hides everything, then shows ball 1 (or the nook Sneasel once the stash is taken) at night when all four `FLAG_HIDE_ICEPATH_B2F_BOULDER1–4` are clear (the B1F boulders have dropped; B2F's ice is only solvable in that shape). Objects `LOCALID_HOENN_SNEASEL_BALL_1–3`, `LOCALID_HOENN_ICE_SNEASEL` (moved with `setobjectxyperm` behind each ball before `addobject`).

- **`removeobject` sets the object's own flag**, so the snatch needs no per-ball tails.
- **When an object that stopped your slide disappears, you slide on** (ice forced movement keeps trying the way you face), so a chase on ice must plan each leg from where that slide ends; the route was checked with a small solver (every state reachable can still reach a ladder).
- **Testing:** slides need ~160 frames of wait before the next press (a 16-tile slide is ~130 frames); set every other `FLAG_HOENN_CALL_*` first or an older event call rings mid-test; catch with a Master Ball poked into bag pocket 2.

## Teddiursa honey trail (2.0 part 31b)

Scripts in `data/scripts/hoenn_lane_b.inc` (Part 31b section; it `.include`s `data/maps/Route45_MoonHollow_hoenn/scripts.inc`), flags/vars in lane B's section of `hoenn_events.h`, call `HOENN_CALL_MOON_HOLLOW` (70).

- **Beekeeper house** `Route45_BeekeeperHouse_hoenn` (buildings generator, `house_a`; door at Route 45 (31,7), drawn by a `composed_maps.json` patch with Blackthorn's house blocks; the route sign moved to (34,7)): the old man's `daily_gift` is HONEY every day, his granddaughter is a hint NPC by stage, the boy names the Peat Block (Mahogany sells it), a Combee pet.
- **The pine:** bg events at Route 45 (21,83)/(21,84) facing west, in a nook a patch cleared (22,83)/(22,84). Spreading HONEY sets `FLAG_HOENN_HONEY_ON_TREE` + `FLAG_HOENN_DAILY_HONEY_SPREAD` (so visitors come on a later morning). Route 45 got an ON_TRANSITION (`HoennSeek_EventScript_Route45OnTransition`): mornings with honey on the tree show two Teddiursa (`LOCALID_HOENN_HONEY_TEDDI_1/2`), or the Ursaring (`LOCALID_HOENN_HONEY_URSARING`) once `VAR_HOENN_HONEY_MORNINGS` reaches 3 (stage CUBS → NIGHT); at night at stage NIGHT she waits at the pine. Watching counts a morning and eats the honey; shooing keeps the honey for tomorrow. Talking to her at night walks her and you to the claw marks (33,85, bg event) and `warp`s into **`Route45_MoonHollow_hoenn`** (composed map, 18×16, Johto_NorthEast + Blackthorn): its ON_FRAME (`VAR_TEMP_1` 1) plays the arrival and sets `FLAG_HOENN_MOON_HOLLOW_FOUND` (stage HOLLOW). From then on the claw marks climb straight up at any hour; the bears sit there only at night (`FLAG_HOENN_HIDE_HOLLOW_BEARS`).
- **JIRACHI's wish (part 37):** the pool's bg events (x 9–13, y 8) run `HoennSeek_EventScript_MoonHollowPool`, which is where Jirachi's wish goes; `FLAG_HOENN_MOON_HOLLOW_FOUND` is the spot's flag. The exit triggers (7–8,15) warp back to Route 45 (32,85).
- **Johto_NorthEast rock pieces** (painting a rock ring by hand): fill 071, north wall 079, west wall 072, east wall 070, south rim 069, inside corners 0b2/0b3/0bb/0ba, outside corners 07a/078/06a/068, terrace face 07c; grass is the 008/009 (even y) and 000/001 (odd y) checker at elevation 3; pond rows 1a5/1a6/1a7, 1a0/1a1/1a2, 268/1b0/269. Walkable cells need an elevation-3 source block, or the player walks under them.
- **Testing:** Route 45 is a weather-cycle map (fog on stage 0), so set the stage to 1 for screenshots; the next morning in the harness is `next_week`, then `go`, then `set_hour` (`set_hour` straight after `next_week` doesn't apply).

## Olivine nights (2.0 part 32)

Flags `HOENN_LANE_A_FLAGS_E` + 0x27–0x2D, daily +1, var `HOENN_LANE_A_VARS_E` + 0, call `HOENN_CALL_AMPHAROS` = 40.

- **Lanturn lights:** the second follow-the-lights path (`LANTURN_LIGHTS` in `light_paths.json`) runs on Route 41's surface at night from (41,16) to the east ridge (57,55); it uses the options `water_only` (route only over surf water, elevation 1) and `avoid_objects` (never through another object's tile). The end scene draws a sea cave at (57,53) (metatile 0x368, from Route 41's ON_LOAD once `FLAG_HOENN_LAGOON_FOUND` is set) and arms `VAR_TEMP_3` on (57,54), which warps into `Route41_Lagoon_hoenn` (composed map, 30×24, `gMapGroup_SpecialArea2_Hns`; every block picked from Route 41 by its 3×3 rock/sand/water neighbourhood). Once found, the cave works day and night and the light stops appearing. The lagoon's Lanturn, five Chinchou and the old stone (bg events (11–12,6), Lugia's shrine for 34b; an extra line once `FLAG_HOENN_SLOWKING_PROPHECY` is set).
- **`OBJECT_EVENT_TEMPLATES_COUNT` is 64:** Route 41 already had 63 objects, so a 65th loaded as garbage (graphicsId 0, a human sprite); that's why the stranded Ampharos is on Route 40's sea rock (32,32), talked to from the open water at (32,31).
- **Check a water event is reachable from a shore** (a BFS over surfable tiles across map connections): its first spot, (32,33), was only reachable through a channel sealed off by the diagonal rock line, about 180 tiles from any land. Count a map's objects before adding one.
- **Objects on rocks:** an object on an elevation-0 rock tile is drawn under the rock's top layer; giving the template elevation 4 draws it above (priority 1) while its current elevation becomes 0, so you can still talk to it from the water.
- **The Ampharos is a rescue, not a battle (Bryan, 32 review, round 2):** it sits on two boulders side by side (a `composed_maps.json` patch on Route 40 at (29–32, 32–33), Route 40's own brown sea boulders), and you earn its trust first: one BERRY a night (`special Bag_ChooseBerry` + `waitstate`, the choice in `VAR_ITEM_ID`; `FLAG_HOENN_DAILY_AMPHAROS_BERRY` is in `sNightlyFlags`), three in all (`VAR_HOENN_AMPHAROS_STATE` 0–2 berries, then `HOENN_AMPHAROS_TRUSTS`/`RIDING`/`ARRIVING`/`HOME`). Riding, it's **your follower**: `HoennLaneAFollowerOverride` (called first in lane B's `HoennFollowerOverride`) reports `SPECIES_AMPHAROS`, and scripts move it as `OBJ_EVENT_ID_FOLLOWER` (`updatefollowingmon` after changing the state). `HoennLaneAOnStep()` (one hook line after the lights hook in `TryStartStepCountScript`) runs `HoennSeek_EventScript_AmpharosAshore` on your first step on foot while it rides, on **any** map (landing from Surf isn't a step): it hops off, runs along open land (`specialvar HoennAmpharosRunDir`, away from you first, 3 open tiles), and the scene cuts to the lighthouse top, where it climbs the stairs to Jasmine and Amphy (ON_WARP_INTO_MAP hides you, ON_FRAME plays it; if Jasmine had already left, she's shown for the scene and hidden again, `FLAG_HOENN_AMPHAROS_JASMINE_AWAY`), then you're put back on your landing tile.
- **The way to the lighthouse and back:** `HoennAmpharosToLighthouse` and `HoennAmpharosReturn` fill the `WarpData` themselves (x 158; from before warps took s16 coordinates); the return tile is kept in EWRAM, not in `dynamicWarp`. The rescued AMPHAROS stands at (158,8), clear of JASMINE. Amphy at the lighthouse top (`HoennSeek_EventScript_LighthouseAmphy`, falls back to HnS's script by day or while sick) watches the second light at night until it's rescued. Hints: the Olivine Cafe sailor (`OlivineCafeSailor`) and the lighthouse 1F sailor (`LighthouseSailor`).
- **Testing:** surfing moves one tile per 8-frame press (12 frames to turn); saved states keep their hour while host time moves on, so set the hour after loading.

## Fossils: MT. MOON's dig (Dec 11)

*Dec 11, Bryan: "thematically relevant" over hard; old saves must work*

Scripts and texts in `data/scripts/hoenn_fossils.inc` (its header has the plan), flags `HOENN_FLAGS_SPARE` + 0x28–0x2E and daily `HOENN_DAILY_FLAGS_START` + 0x3D, journal `FOSSIL_DIG` (Kanto page, heard flag 122).

- **KANTO:** HnS's scenery at MT. MOON's fossil dig (a scientist, three GEODUDE, a fossil) is a quest now: each GEODUDE is a Lv 50 wild battle (`removeobject VAR_LAST_TALKED` sets its own flag on a win or a catch; ran = stays), then the scientist (`LOCALID_HOENN_DIG_SCIENTIST`) lets you pick HELIX or DOME and digs the other out by the next day; the PEWTER MUSEUM scientist (26,7) gives the OLD AMBER once the dig is saved.
- **The dig was unreachable in HnS** (its stairs (6-7,7) had collision and rocks around them): `composed_maps.json` patches clear the stairs and the rocks at (6-9,6), (6-7,8), (6,9).
- **HOENN:** MIRAGE TOWER and the DESERT UNDERPASS as before; the museum's ROOT/CLAW objects are a display now (same hide flags), and the fossil woman's line points to HOENN's desert.
- **JOHTO:** the RUINS OF ALPH B1F fossil balls give RARE BONES (same flags); its lab is the only reviver. The museum's and DEVON's scientists send you to it, but still run their old revive script while `VAR_FOSSIL_RESURRECTION_STATE` ≠ 0, so a revival a save started finishes. Wild OMANYTE/KABUTO (WHIRL ISLANDS Descent) became SEEL/GOLBAT and LILEEP/ANORITH (SINJOH temple) UNOWN L/K; AERODACTYL stays. Hint lines `STORY_FOSSIL_DIG` (PEWTER Pokémon Center teacher) and `STORY_ALPH_FOSSILS` (the lab scientist).
- **Testing:** poke `VAR_PEWTER_CITY_STATE` 2 (or MT. MOON's SILVER scene runs), walk in from (6,11) through the stairs.
