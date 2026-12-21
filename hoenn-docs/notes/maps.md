# Maps, layouts and tilesets

Read this before you add, resize, repaint or connect a map, move a warp, or place an object, sign or trigger.

Main files: `data/hoenn/composed_maps.json`, `buildings.json`, `exclude.json`; the generators and `check_*.py`, `render_layout.py`, `resize_map.py` in `tools/hoenn/`. Buildings and gym rooms have their own file (`buildings-and-gyms.md`), and so do Pangea's maps (`pangea-maps.md`).

## One tree, three games

One tree builds Emerald, FRLG and HnS. Each map/layout's `game_version` field (`emerald` / `frlg` / `hns`) decides whether `tools/mapjson` compiles it into a build. Hoenn's own maps stay tagged `emerald`; the inclusion lists below put them in the HnS build.

- C code switches on `IS_HNS` / `IS_FRLG` at build time (570 uses across 127 files). Hoenn needs some Emerald behavior at runtime, so convert those switches to region checks where needed. Don't flip them globally.
- Each layout's `layout_version` selects the primary tileset size at runtime: HnS 640 tiles/7 palettes, Emerald 512/6. Hoenn layouts must stay `emerald`.

## Which Hoenn maps are in the build

- `data/hoenn/exclude.json` holds the hand-edited cut rules: prefixes, exact names, and substrings.
- `tools/hoenn/gen_hoenn_lists.py` regenerates `data/hoenn/maps.json` and `data/hoenn/layouts.json` from it. Commit the generated files.
- `tools/mapjson` treats any `emerald` layout or map listed in `data/hoenn/layouts.json` / `maps.json` as part of the HnS build. Map constants exist for every map; excluded maps get a NULL header.
- Emerald maps that HnS already copied as `<Name>_hns` are skipped automatically.
- **Script-swapped layouts (part 10):** `gen_hoenn_lists.py` also keeps layouts that kept maps swap in with `setmaplayoutindex` (Birch's lab table, Shoal Cave tides, ...). Missing ones drew a black screen. Part 12 dropped the Mirage Island and Sootopolis legends ones.
- Emerald tilesets are compiled into HnS: `src/data/tilesets/headers.h` and `metatiles.h` use `#if !IS_FRLG`. In debug builds, 7 tilesets that no kept layout uses waste ~39 KB; release builds drop them through LTO/gc-sections.
- **All Emerald map scripts and text were already assembled into HnS** (`data/event_scripts.s` includes every map's `scripts.inc`). Script and text cost is already in the baseline, so cutting story text *saves* ROM.
- **Links to maps that aren't in the build (part 5):**
  - `tools/hoenn/check_links.py` lists the 21 targets, for reference.
  - **Doors:** `gen_hoenn_lists.py` writes `data/hoenn/blocked_maps.json`, and `tools/mapjson` emits warps into those maps inside `.if IS_HNS` with coordinates 0x7FFF, so the door stays shut (the warp keeps its index).
  - **Scripts:** `ApplyCurrentWarp` (`src/overworld.c`) refuses any warp whose map header is NULL and keeps the player in place.

## Map sections (1.0 part 5)

`tools/hoenn/gen_hoenn_mapsecs.py` appends the 84 Hoenn sections used by kept maps to `hns_map_sections` in `src/data/region_map/region_map_sections.json` (HnS values 1–124 unchanged; Hoenn 125–208; Pangea's twelve 209–220; `MAPSEC_NONE` = 221).

- Before this, every Hoenn section was `= 0` in HnS.
- Sections after `JOHTO_MAPSEC_END` make `GetRegionForSectionId()` return `REGION_HOENN`, but so do HnS's own Battle Frontier, Trainer Hill and Birth/Faraway/Southern Island sections.
  - **Use `IsHoennMapSec(id)` from `include/hoenn.h` for runtime Hoenn checks** (part 6). It reads `include/constants/hoenn_mapsecs.h`, which `gen_hoenn_mapsecs.py` writes.
- Four sections HnS already lists (ABANDONED_SHIP, LILYCOVE_CITY, SAFARI_ZONE, VICTORY_ROAD) sit before Pallet, outside every range, so they also count as Hoenn.

## Region map and Fly (1.0 part 6)

`src/region_map.c` shows Emerald's Hoenn map whenever the player is in a Hoenn section, so Fly only reaches Hoenn towns from Hoenn and Johto/Kanto towns from there. The Pokédex area page (`src/pokedex_area_screen.c`) only marks areas in the region whose map is shown. HnS's contest lobby and walk-in hall use `MAPSEC_VIRIDIAN_CITY`; Lilycove's copies (part 17) use `MAPSEC_LILYCOVE_CITY`.

## Doors

`src/field_door.c`'s `sDoorAnimGraphicsTable` includes Emerald's doors in HnS. The lookup matches metatile + tileset, so they don't clash with HnS doors.

## Adding a map

- **New maps need `"game_version": "hns"` in their map.json** (the layout's isn't enough): without it the map gets a NULL header and every warp into it is silently refused.
- **Append it at the END of `gMapGroup_SpecialArea2_Hns`** (group 106, 62 maps on Dec 20). Inserting a map in the middle of a group renumbers every later map in it and breaks saves made there (K5 did this once; line 5e undid it). `gen_hoenn_buildings.py` appends new buildings there by itself.
- **A group holds 128 maps** (numbers 0–127, `s8` in `struct WarpData`). `gMapGroup_SpecialArea_Hns` is full.
- **Leave the two Pangea test maps where they are** (`Pangea_Test_hoenn`, `Pangea_TestB_hoenn`, numbers 28 and 29): later maps come after them, so deleting them would shift those.
- **Arriving on a door tile always faces you south and walks you a step south** (`GetAdjustedInitialDirection`, `Task_ExitNonAnimDoor`). A door set in a cliff face can't be the way back out: use exit triggers that warp to a plain tile beside it.
- **A map connection between an HnS-tileset map and an Emerald-tileset map draws the neighbour with the wrong tiles.** Join them with edge triggers instead (`getplayerxy` + `warp`, as the Tidal Strait and Pangea do).
- **Underwater maps can only be left with B through an `emerge` connection.** Without one, use a trigger, or an ON_DIVE_WARP script with `setdivewarp`.
- **Some maps have two layouts, and a patch must go on both:** ROUTE 111 (`LAYOUT_ROUTE111`, `LAYOUT_ROUTE111_NO_MIRAGE_TOWER`) and ROUTE 131 (`LAYOUT_ROUTE131`, `LAYOUT_ROUTE131_SKY_PILLAR`, the one the game always shows).
- **At most 64 object templates per map** (`OBJECT_EVENT_TEMPLATES_COUNT`); a 65th loads as garbage. ROUTE 41 is full.

## Painting maps from blocks

- **New maps from blocks:** `data/hoenn/composed_maps.json` → `tools/hoenn/gen_hoenn_composed_maps.py` paints a new layout from rectangles of an existing one (copy or repeat a patch) and patches existing layouts (copy a block, clear collision). The tool's header explains the ops.
  - **Every option in one place:** rectangle copies (a fill needs `"tile": [1, 1]`, otherwise a same-size region is copied), `grid` (also in patches), `"src"` (borrow blocks from another layout, or from the map's own when no op changes that cell), `"border": "source"` or `{"blocks": [TL, TR, BL, BR]}`, a legend entry's `"metatile"` (another metatile under the source block's collision and elevation), and for whole maps `"base"` (a mockup's `.bin`), `"elevations"`, `"clear_collision"` and `"surface"` (seabed under a sea map). The last four are explained in `pangea-maps.md`.
  - **Patches read the layout as it is on disk**, so a patch's `from` must be a cell no patch changes, or a re-run copies the patched block.
  - **A `grid` op** (17r-e) paints by hand (one character per block, a legend of source blocks; patterned blocks like trees and grass are anchored at the map's (0,0)), and any op can take `"src"` to borrow blocks from another layout with the same primary tileset (checked: the blocks must be primary metatiles unless the secondary matches too). The meadow, garden and Squirtle den were redrawn this way from mockups Bryan approved; make the mockup first (render a draft spec to a PNG with `render_layout.py --bin`), then commit the spec.

## Hoenn's 2x2 trees (21r)

The grotto, the orchard and the Slaking clearing are hand-painted. `gen_hoenn_composed_maps.py` patches take a `grid` too (legend blocks from the layout itself, outside the patch, or `src`); the clearing patch now cuts along whole 2×2 trees.

- **Hoenn's ash/route trees (Route 113, Petalburg Woods) sit on a 2×2 grid** (left half on even x, top on even y). Each half is either its edge version (Route 113: top 204/205, bottom 20c/20d) or its joined version (26d/26e, 275/276), and a half joins its neighbour only when both trees continue the same way (a tree above both for tops, below both for bottoms); getting that wrong is what cuts trees in half. Hoenn jungle trees (Route 119) are 1 wide: `f` top over grass, `c6`/`c7` body, `17` foot over grass.

## Rock and shore outlines (22r-b)

`MeteorFalls_Clifftop_hoenn` is now a grass meadow ringed by Route 114's mountain rock (the terrain Meteor Falls sits in); `Route131_Atoll_hoenn` is a ring of sand around a lagoon, with the strait (12–15, 0–5) as the only way in. Both are `grid` specs whose every block was picked from real neighbour patterns: for each cell, its 3×3 rock/grass (or sand/water) neighbourhood was matched against the same neighbourhood in Route 114 (rock) or Routes 105–107 (shores; other `gTileset_General` maps only as a fallback), and on the shore **every sand cell that touches water must be a shore piece** (Route 105 has a few plain-sand cells next to rocks that otherwise win the vote). Lessons: one-tile diagonal staircases and inward steps of 2+ on a shore have no matching pieces (they come out as notches or flat edges), so outlines step one tile at a time with runs of at least two rows; Hoenn's north-facing shore (`11c`) is elevation 3, so you can't land on an island from its north side (as in Emerald).

## Drawing maps to look at them

- **`tools/hoenn/render_layout.py LAYOUT out.png [--secondary gTileset_X] [--pal N=file.pal]`** draws any layout (HnS or Emerald) to a PNG, with optional tileset/palette swaps: use it for art mockups.
  - **`tools/hoenn/render_world_map.py OUT_DIR`** stitches every outdoor map of the HnS build into region pictures (Johto & Kanto, Hoenn, Pangea, the rest) by their map connections, plain and labeled, plus an overview. Johto/Kanto's connections add up since the 2.3 map fit (below); if one stops adding up, it picks the least-overlapping layout and prints the connections it can't honour exactly.

## Map fit: Johto and Kanto add up (Dec 11)

*Dec 11, Brock: "clean like Hoenn"*

HnS's Johto and Kanto connections (copied from HGSS) didn't add up around 7 loops, so the world picture overlapped.

- **`tools/hoenn/check_map_loops.py`** (in `regen_all.sh`; its header explains it) places every map from New Bark (Johto) and Route 10 (Kanto) and fails on any loop that doesn't close or any two maps that overlap.
- **`tools/hoenn/resize_map.py`** (its header explains it) grows or shrinks a map by whole rows or columns: `find` lists clean cuts, `apply` makes one, moving every event, connection, base spot and data-file coordinate past it and listing the script lines to check by hand. Resized: Cherrygrove, Routes 5, 6, 8, 10, 11, 12, 17, 18, 19, 20, 21, 29, 33, 36, 42, 44 and Vermilion's port (sizes in `layouts.json`).
- **Rules learned:** HnS scenery repeats every two blocks, so cuts are even; an odd error is fixed by the offset of a connection nobody walks across (a gatehouse or cave between the maps: Blackthorn ↔ Route 44 through Ice Path and Route 32 ↔ the Ruins through its gate); a cut moves a connection only if it runs between that connection's crossing and the map's origin, so where you cut decides which loop it fixes; **look at every cut at 2×** (a cut through a building stretches it, a cut through Route 12's crossing piers repeats them), and keep cuts off scene coordinates (Route 29's demo triggers at x 19 and its grass at x 12–13 sit west of both cuts). The **Trainer Hill courtyard** no longer connects to Route 40 (it overlapped Route 40 and 41): the gate's north door leads to a new warp (13,44) and step triggers (11–15,45) back into the gate (`TrainerHill_Courtyard_EventScript_ToRoute40Gate`); Route 40's strip above the gate is unreachable.
- **A gatehouse drawn on both maps must line up** even when nobody walks across the connection (Brock): Route 36's Ruins gate is at x 59–61 over the Ruins' gate at x 19–21 (offset 40), so Route 36 lost 8 columns west of the gate and gained 8 east of it (the width, 90, and every loop stay). Route 21's Tangela vines (`hoenn_lane_b.inc`) moved with its rows.
- **A cut between a scene's trigger and its actor breaks the scene** (scripted walks are a fixed number of steps): Cherrygrove's cut at old column 58 put SILVER 11 tiles from his trigger, outside the spawn window, so only his text played until he went back to (65,10) (Dec 13). After a cut, `git diff` the map's objects and check every `applymovement` target against its trigger, and look for events left at negative coordinates (ROUTE 12 had four). `gen_pangea_mockups.py` reads its pinned source snapshots at their own size (`data/hoenn/pangea/mockups/sources/sizes.json`), since Route 42 changed width.
- **Testing:** `tools/hoenn/emu/map_fit/connection_walk.py` walks across every edge of the changed maps (127 crossings; its header lists the false hits).

## Warps and map seams (Dec 9)

*Bryan*

**Warps take s16 coordinates:** `SetWarpData`, `SetWarpDestination`, `SetDynamicWarpWithCoords` and the fixed dive/hole/escape/heal/continue warp setters (`src/overworld.c`, `include/overworld.h`) took `s8 x, y`, so any warp to x or y above 127 came out wrong (`WarpData` holds s16); ROUTE 27's base at x 156 put you out at the wrong tile.

- **Map seams:** a connected map's blocks are drawn with the current map's secondary tileset, so a block that only exists in one map's secondary (a base tree, Cianwood's on ROUTE 44) showed as black squares from MAHOGANY. `CameraUpdate` (`src/field_camera.c`, `#if IS_HNS`, both versions) now redraws the whole view when crossing a connection changes the secondary tileset, and **base spots stay at least 9 columns / 8 rows from a neighbour with another secondary** (ROUTE 44 moved to (9,15), ROUTE 27's stairs base to (147,22)).

## Night palettes for a secondary tileset (2.2.1)

`gTileset_CherrygroveCity_Hns` has `.swapPalettes = 1 << 5`, so palette 5 (the cherry blossoms) is a dimmed copy of 12 at night; bit k of a secondary's mask is palette 7 + k's partner.

## check_reach.py: can you get to it? (2.1-36)

**Run `tools/hoenn/check_reach.py [--since REF]` before a PR that adds or moves objects, signs or triggers** (it compares with `origin/hoenn`). It walks each changed map from its warps and connected edges, following collision, elevation (a step between two set elevations that differ is blocked, except onto or off water), one-way ledges and objects as stops, and lists every new or moved object, sign and trigger the player can't get next to.

- **Every hit is either fixed or confirmed in the emulator, walking in from a real entrance.** The tool doesn't know about script changes (bridges, barriers, cut trees) or dive spots. Known and expected: the Safari's gated balls, WES in SOOTOPOLIS's air pocket.
- **The generators' own checks look at collision only**, which is how CHUCK's weekend spot ended up on Mt. Mortar's unreachable lower floor and BROCK's Mt. Moon step inside the fenced fossil dig (both moved in 2.1-36).
- Since Dec 7 a map edge only counts as a way in where the connected map's tile across it is open (OFFICER JENNY's ROUTE 40 seller passed while standing in a strip whose only exit was TRAINER HILL's rock).
- **Water:** check that a water event can be reached from a shore, across map connections. Test new water and paths by surfing or walking in from the map's open part, never by warping next to the event.

## check_stacking.py: no two events on one tile (Dec 13)

*Dec 13, Bryan*

`tools/hoenn/check_stacking.py` (its header explains it; `regen_all.sh` runs it and stops on a hit) lists every tile where two objects, an object and a trigger or warp, two triggers that can both fire (the engine runs only the first), or two signs/hidden items (or one under an object) can be out at once, for pairs that involve Hoenn & Seek's events. An object's places include every fixed `setobjectxyperm` a script moves it to. Not a stack: triggers on one var with different values, day/night Pokémon, `check_screens.EXCLUSIVE` groups, hide flags the post-Emerald new game sets for good, and the entries of `data/hoenn/stack_exceptions.json`, each with the reason the story or the code keeps the pair apart (a stale entry fails too).

- **Fix a stack rather than adding an entry**: move the object, or make the code that shows it check the other one (K5's BLAINE checks BLUE's CINNABAR flag). `--all` also lists HnS's and Emerald's own (110, e.g. GABBY and TY's three copies on one tile).
