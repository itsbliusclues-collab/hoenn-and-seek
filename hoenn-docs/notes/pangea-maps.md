# Pangea: the twelve biome maps and their vignettes (2.2)

Read this before you change a Pangea map, move a gap between two maps, or add or move Pokémon there. How the Pokémon move and react is in `pangea-systems.md`.

| Biome | Map number (group 106) | Size | Layout, tilesets | Arrival warp | Weather | Music |
|---|---|---|---|---|---|---|
| THE EDGE | 16 | 96x74 | HnS: Johto_NorthEast + Mahogany | (45,66) | clear | ROUTE 42 |
| OLD FOREST | 17 | 96x74 | HnS: Johto_South + IlexForest | (50,70) | shade; light rain one day in four | UNION CAVE |
| HIGHLANDS | 18 | 96x74 | Emerald: General + Fallarbor | (44,69) | sunny; fog one day in four | ROUTE 110 |
| DUNE SEA | 19 | 64x60 | Emerald: General + Mauville | (25,55) | sandstorm | desert |
| EMBER PEAKS | 20 | 96x74 | Emerald: General + Lavaridge | (51,66) | volcanic ash | MT. CHIMNEY |
| FROSTREACH | 21 | 64x56 | HnS: MtSilver_Exp + MtSilver_Ancient | (33,52) | snow | SINJOH RUINS |
| RIVERLANDS | 22 | 96x74 | Emerald: General + Fortree | (24,58) | clear; rain one day in four | ROUTE 119 |
| THE SHORE | 23 | 64x56 | Emerald: General + Dewford | (10,25) | clear | ROUTE 104 |
| THE DEEP | 24 | 64x56 | Emerald: General + Underwater | (36,43) | underwater | underwater |
| CAVERNS | 25 | 64x56 | HnS: Johto_General + Cave_Default | (30,49) | dark (needs FLASH) | UNION CAVE |
| SUNKEN RUINS | 26 | 64x56 | HnS: Johto_NorthEast + RuinsOfAlph_Outside | (32,52) | clear | RUINS OF ALPH |
| THE HEART | 27 | 56x42 | Emerald: General + Fortree | (18,23) | clear | NATIONAL PARK |

28 and 29 are the two test maps, which have to stay.

## Biome mockups (2.2-05)

`tools/hoenn/gen_pangea_mockups.py [BIOME...] [--explain BIOME X Y]` (its docstring explains it) paints each `data/hoenn/pangea/mockups/<biome>.json` sketch (one character per block, or per 2x2 with `coarse` 2) into `hoenn-docs/2.2-mockups/<biome>.png` and a `.bin` the map parts can start from. Every source block gets a class (`marks` by metatile first, then behaviour, then collision); each sketch cell takes the most-voted source block of its class whose 3x3 class neighbourhood matches best (orthogonal 2, diagonal 1). Patterned classes (trees, grass) match by phase: a map-wide grid (`periods`, `anchors`) or `phase_tiles` (phase from the nearest listed metatile, for trees stacked on any row, Route 50).

- **Mark metatiles as an unused class (`x`) to keep the painter off them** (buildings, fences, bridges, signs); `blocked_as` gives a marked block with collision another class. All sources of one biome must share a tileset pair. Map size rule: `(w+15)*(h+14) <= 10240`. `draw_pangea_overview.py` draws the 12 on one sheet. Known limits (README): cliffs read flat, ponds are blocky; the map parts hand-finish these.
- **The source layouts are pinned:** later changes to Ilex, Route 42/43 or Lake of Rage would re-vote cells of THE EDGE and OLD FOREST, so the tool reads `data/hoenn/pangea/mockups/sources/<LAYOUT_ID>.bin` (23 snapshots) when present; **delete a snapshot only to re-vote that biome on purpose.**
- **`"pairs"`** in a sketch: two-wide pieces put on their own column parity after painting (left on even x), with the collision and elevation the source layouts give that metatile most (Route 50's pine edges otherwise came out as rows of the same half-trunk).

## How a Pangea map is built (2.2-12)

Each biome is a composed map (`composed_maps.json`) whose **`"base"`** is its mockup's `.bin`, so the mockup sketch stays the source: change the sketch, re-run `regen_all.sh` (the mockups come before the composed maps), and the map follows; `ops` only hand-finish what the painter can't. Maps are `Pangea_<Name>_hoenn`, `game_version` hns, no wild tables (Pangea's Pokémon don't battle), with one plain-tile warp as the arrival point.

- **Two map-level fixes:** `"elevations": [{"from": 4, "to": 3}]` moves every block at one elevation to another, and `"clear_collision": [[x, y], ...]` clears collision after the ops. The painter copies the most-voted source block's elevation, so a Route 119 mockup picks up elevation-4 grass (its bridge level) in places, and a 4 next to a 3 is a step the player can't take. RIVERLANDS and THE HEART need it.
- **Check a new map's reachability from its gaps first** (a BFS over collision and elevation).
- **Borders:** `{"blocks": [TL, TR, BL, BR]}` (hex block values) or `"source"`. OLD FOREST's is Ilex's tree middles side by side (`0x691`/`0x699`), an unbroken canopy, because Ilex's own border is rock.
- **`gen_hoenn_ow_mons.py` skips `LAYOUT_PANGEA_*`** when it learns ground metatiles.
- **Growing one:** `tools/hoenn/grow_pangea_map.py BIOME W H` resamples its mockup sketch (nearest neighbour), sets the layout size, moves warps, fixed objects and signs, and lists the composed ops and script coordinates to redo by hand; then `regen_all.sh`. The engine allows `(w + 15) * (h + 14) <= 10240` (96x74). THE DEEP sits under THE SHORE at the same coordinates, so those two only grow together.

## Joins between biomes (2.2-13)

`data/hoenn/pangea/joins.json` → `tools/hoenn/gen_pangea_joins.py` (its header explains it; in `regen_all.sh` after the composed maps). A join names two map edges (`N`/`S`/`E`/`W`); the tool finds each edge's gap (the passable tiles on the outermost row or column **that you can walk to from the map's warp 0**), pairs the two gaps tile for tile (stretched when their widths differ) and writes one coord trigger per gap tile (`VAR_TEMP_0` 0, script `PangeaJoin_<Map>_<x>_<y>`, replaced on re-runs) plus `data/scripts/hoenn_pangea_joins.inc`, where each script `warp`s to its partner one step inside the other map. It stops if the tile inside a gap is blocked. They're triggers because the neighbours use different tilesets, and an HnS and an Emerald map can't share a map connection.

| From | To |
|---|---|
| THE EDGE N (38–43, 0) | OLD FOREST S (45–56, 73) |
| THE EDGE E (95, 34–42) | RIVERLANDS W (0, 32–40) |
| RIVERLANDS E (95, 32–40), reached by SURF | THE SHORE W (0, 24–27) |
| OLD FOREST E (95, 28–31) | CAVERNS W (0, 22–25) |
| HIGHLANDS E (95, 30–35) | DUNE SEA W (0, 26–31) |
| HIGHLANDS W (0, 30–35) | EMBER PEAKS E (95, 40–43) |
| HIGHLANDS N (42–47, 0) | FROSTREACH S (29–39, 55) |
| HIGHLANDS S (38–47, 73) | CAVERNS N (28–33, 0) |
| CAVERNS E (63, 24–29) | SUNKEN RUINS W (0, 26–29) |
| SUNKEN RUINS S (26–33, 55) | THE SHORE N (26–33, 0) |
| SUNKEN RUINS E (63, 26–31), behind the heart's gate | THE HEART W (0, 22–26) |
| THE SHORE's two deep patches (DIVE) | THE DEEP, same x, y |

A map shows its border past a gap (rock, canopy or pines), so a join looks like walking into a wall for the last step.

## HIGHLANDS (2.2-14)

From Routes 114/115. Every gap sits on the meadow's elevation 3; the terrace tops are unreachable.

## DUNE SEA (2.2-15)

From Route 111's desert, with its rock border. `MUS_DESERT` is Route 111's sandstorm music (Route 111 itself only gets it through `GetCurrLocationDefaultMusic`). SAND battles with the desert background.

## EMBER PEAKS (2.2-16)

From Mt. Chimney, with its rock border. MOUNTAIN battles with the ash background. The crater's lava meets the floor flat along its south side, as Mt. Chimney's does.

## FROSTREACH (2.2-17)

From Route 50, whose border is a pine. The frozen lake is walkable, as Route 50's is. ROCK_SNOW battles, as on Route 50.

## RIVERLANDS (2.2-18)

From Route 119. The river splits the map, so the east side is reached by SURF. The falls (44–49, 8–9) lead up to a closed spring pool (44–49, 2–7). Rain only one day in four, because its 48 sprite tiles are needed for the vignettes.

- **Testing WATERFALL:** a waterfall tile pushes you back south when you surf into it, so you end up facing south; tap UP for 1 frame to turn, then A.

## THE SHORE (2.2-19)

From Routes 105–107, with Dewford's trees as the border.

- **Shore pieces** (sand meeting water): `123` left edge, `125` right edge, `11b`/`11c`/`11d` top, `12b`/`12c`/`12d` bottom, `13d`/`13e` top inner corners, `145`/`146` bottom inner corners (the `13d` and `145` ops borrow from Route 105 with `"src"`).
- **A Dewford tree:** `239` crown over sand (walkable, elevation 3), `243` body, `23a` trunk. Where rock meets trees, plain rock (`071` with collision) reads right, not Route 106's step corners (`074`).
- Hoenn's tiles have no whirlpool, so THE DEEP's DIVE is the sea's gated way.

## THE DEEP (2.2-20)

It sits under THE SHORE through a `dive`/`emerge` connection pair (offset 0), and both keep your x, y, so the seabed is drawn at THE SHORE's coordinates. You Dive from two deep-water patches on THE SHORE (Route 124's 14e edge and 14f inner pieces, `grid` ops): one over the middle seaweed bed (34–39, 41–44), one over the east trench (59–60, 13–15), which no other path on the seabed reaches.

- **Composed maps take `"surface"`** (`layout` above, `no_surfacing` map of metatile → twin): after the ops, the generator turns each listed floor block whose tile above isn't open surf water into its no-surfacing twin (216 → 2a9, 201 seaweed → 281), so B only surfaces under open sea and the floor under land is Emerald's darker shadow floor; then it checks every deep-water tile above lies over a free block you can surface on, or stops. Surf water is `TILE_FLAG_SURFABLE` behaviours minus waterfalls, read from `src/metatile_behavior.c`.
- **Testing:** a debug warp onto THE SHORE's water starts you surfing; A on a patch asks to Dive (3 A presses), B underwater asks to surface.

## CAVERNS (2.2-21)

Dark Cave's border, `MAP_TYPE_UNDERGROUND`, `requires_flash`.

- **Cave_Default inside corners:** the painter draws a straight wall where a north rim meets a west wall around floor to the north-west, or overhangs a south rim past an east wall around floor to the south-east; the right pieces are `2a4` (floor NW) and `29b` (floor SE), next to `2a3` (NE) and `29c` (SW), which it gets right. A rock cell with no floor beside it and one floor diagonal must be one of those four (the composed entry lists the 38 it fixed).
- **Testing:** `FLAG_SYS_USE_FLASH` poked before a warp lights it.

## SUNKEN RUINS (2.2-22)

The Ruins of Alph's pine border.

- **`tools/hoenn/gen_pangea_metatiles.py`** (in `regen_all.sh` before the mockups) appends metatiles a Pangea map needs to a tileset at fixed, consecutive slots (`data/hoenn/pangea/metatiles.json`: a piece's top layer over another metatile's bottom layer, the piece's attributes): the Ruins of Alph chambers are built into rock, so their roof and wall rows show rock behind them; `0x33a`–`0x342` are the same rows over sand (legend `"metatile"` in the composed entry). The chambers' doors are solid (`0x32f` drawn over a blocked block) with a sign at each.
- **The heart's gate:** statues at (61,26–27) and (61,30–31), triggers on the doorway (61,28–29): `specialvar HoennPangeaHeartGate` (`src/hoenn_pangea_lane_a.c`) is TRUE once the eleven biomes other than THE HEART are visited and puts the count in STR_VAR_1; shut, you're shown the count and stepped back west; open, a one-time line (`FLAG_HOENN_PANGEA_GATE_OPENED`, lane A +0x01). THE HEART's join sits on column 63 beyond it.
- **Testing:** poke `FLAG_HOENN_PANGEA_VISITED_FIRST` + 0–10.

## THE HEART (2.2-23, redrawn in 2.2-30)

From Faraway Island's inside and Route 119, with Faraway's border. Its only gap is past the heart's gate, so the map itself checks nothing. CLAUDE hovers in the island's flower ring (28,23).

- **A composed op can borrow blocks from its own layout** (`"src"` = the map's own layout) when the `from` cell is one no op changes: the flower bed uses that.
- **Redrawn in 2.2-30 (Aidan, Nov 30: grander, smoother water, a winding path):** the sketch is full resolution (`coarse` 1): the moat is an oval ring drawn tile by tile (one-tile steps, slightly off-centre), its west arms run beside a winding sand path (an S-curve rasterized from a sine, no sand one tile thick, Emerald's 9-slice sand pieces from Route 119 picked by which neighbours are sand; Emerald's bends need no inside-corner pieces) with one strip of grass between sand and bank, and one `grid` op over the whole map stamps the path, seven standing stones (Route 120's 2x2 rock), a double flower ring, lone jungle trees (`00f`/`0c7`/`017`), tall-grass tufts and walkable puddle pools (Route 120's `0c8`-`0da`, `MB_PUDDLE`). No water may be one tile thick (no banks for it).

## Vignettes: THE EDGE and OLD FOREST, and how to lay them out (2.2-24)

**A screen holds about one group** (640 sprite tiles), so groups sit on **spots** no screen sees two of (check_screens' window around a box of `AREA` (3) tiles each side), one day group and one night group per spot; **every group is out every day** (Bryan, Dec 1: bigger maps, not groups taking turns).

- **`tools/hoenn/gen_pangea_vignette_layout.py BIOME`** drafts `data/hoenn/pangea/vignettes/<biome>.json` from `groups.json` (its docstring explains it): spots packed by trying many orders, wet spots first for water groups, fixed Pokémon (THE EDGE's CELEBI) kept out of view of every group, "any" groups dealt to day and night, one vignette per family plus pairs and ferries, zones a 20x15 grid, lines taken in turn from `LINES`. It stops with "the map needs to grow" when a side has more groups than spots.
- The shrine lands you on THE EDGE at (41,62), beside CELEBI (42,62).
- `gen_hoenn_pangea.py` checks each member's real roam box (its range, path or area) and lets day-only and night-only members share tiles.
- **Testing:** `tools/hoenn/emu/pangea_stream_test/vignette_test.py OUT BIOME...` visits every spot by day and night (all members out, objects and sprite tiles in budget).

## Vignettes: what sits where (2.2-25 to 28)

| Biome | Groups and spots |
|---|---|
| HIGHLANDS | 13 groups on 7 spots; ZAPDOS/RAIKOU, RAYQUAZA, HO-OH and ABSOL each hold a spot alone |
| DUNE SEA | 5 groups on 6 spots, all out day and night |
| EMBER PEAKS | 9 groups on 8 spots; MOLTRES by day and ENTEI at night share one, GROUDON has its own |
| FROSTREACH | 5 groups on 5 spots; ARTICUNO all day, SNEASEL at night |
| RIVERLANDS | 11 groups |
| CAVERNS, SUNKEN RUINS, THE HEART | 8 groups each |
| THE SHORE | 8 groups on 4 spots; the fossil pool (OMANYTE, KABUTO) is in THE DEEP with RELICANTH, by a `groups_rules.json` line |

- **Several flocks on one spot get perches of their own:** `gen_hoenn_pangea.py` counts a vignette's perches as taken by its flyers, so two `fly` vignettes sharing perches failed.
- **The layout tool reaches across water** (`reachable(..., surf=True)`, also in `vignette_test.py`): RIVERLANDS' east bank is only reached by SURF. Maps with water groups also take spots on a bank (half land, a third water), and the group needing the most water gets the wettest free spot.
- **`SWIMMERS`** (fish and the like) never go on land and make their group want water; a group puts at most three swimmers on its ring and about one swimmer per four water tiles: extra copies of a fish are left out, other extras walk the bank, and every species keeps one. CAVERNS' second SHEDINJA was dropped by hand.
- **THE DEEP's seabed is ground** for its Pokémon: `gen_hoenn_pangea.py`'s `LAND` takes `MB_NO_SURFACING` (`SEABED`), and the layout tool walks through seaweed (`SEAWEED`) but never stands a Pokémon on it.
- **Zones are a grid shifted per map** (`gen_pangea_vignette_layout.py`): the offset that clips the spots' areas least (an area may reach only 2 tiles past its zone), within 32 zones. Maps drafted before 2.2-28 keep their committed zones.
