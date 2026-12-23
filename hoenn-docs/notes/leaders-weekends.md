# Gym leaders' weekends and fan-favorite chains

Read this before you touch a gym leader outside their battle: where they are on weekends, their chains of weekend scenes, or anything else that uses a leader as an object.

**A leader is never in two places.** `HoennUpdateLeaderWeekends()` decides every leader's flags on each map load. If you place one somewhere new, make it part of that, give them a line that says where they'll be (`where` in `leader_weekends.json`), and check their story uses in `stories-*.md`.

## Leaders' weekends (2.1-18 to 20)

`data/hoenn/leader_weekends.json` (its `_comment` documents the keys) → `tools/hoenn/gen_hoenn_weekends.py` (its header explains it; runs before `gen_hoenn_followers.py`). On Saturdays and Sundays a beaten leader leaves the gym for a spot of their own.

| Johto | Kanto | Hoenn |
|---|---|---|
| FALKNER: CHERRYGROVE's beach | BROCK: PEWTER MUSEUM 1F ★ | ROXANNE: ROUTE 114 (field trip, H49) |
| BUGSY: NATIONAL PARK | MISTY: ROUTE 20's SEAFOAM beach ★ | BRAWLY: ROUTE 109 (surf school, H34) |
| WHITNEY: ROUTE 39, MOOMOO FARM ★ | LT. SURGE: VERMILION port (the bet, K28) | WATTSON: ROUTE 110, by the CYCLING ROAD gate |
| MORTY: ECRUTEAK's DANCE THEATER ★ | ERIKA: PALLET TOWN | FLANNERY: MT. CHIMNEY (her grandfather, H50) |
| CHUCK: MT. MORTAR 1F South (40,44) | JANINE: ROUTE 15 (hidden students, K6) | NORMAN: ROUTE 104 |
| JASMINE: ROUTE 40's beach | SABRINA: LAVENDER's SOUL HOUSE ★ | WINONA: ROUTE 120 |
| PRYCE: ROUTE 44's pond | BLAINE: CINNABAR's POKéMON CENTER (quiz, K3) | TATE & LIZA: MOSSDEEP SPACE CENTER 1F |
| CLAIR: LAKE OF RAGE | BLUE: ROUTE 22 ★ | JUAN: LILYCOVE's CONTEST LOBBY ★ |

★ = a four-weekend chain (below). A spot script can `call` another story first through `"chain"`.

- **What the generator does:** each leader has a `slot` (0–23, never reused) giving three flags, `FLAG_HOENN_WEEKEND_GYM/SPOT/DOJO_<KEY>` (`include/constants/hoenn_weekends.h`). It swaps the gym leader object's flag (the follower copies it), the gym guide's script (`HoennSeek_EventScript_WeekendGuide_<KEY>` falls back to the guide's own), HnS's Dojo VIP objects' flags, and adds the spot object (`HoennSeek_EventScript_Weekend_<KEY>`: a line, then the rematch).
- **When:** `HoennUpdateLeaderWeekends()` (`src/hoenn_2_1_lane_b.c`, hooked before `RunOnTransitionMapScript` in both of `src/overworld.c`'s map loaders): away = Saturday or Sunday, beaten, and not hidden by the story. The gym flag keeps HnS's story flag (Falkner's `FLAG_HIDE_JOHTO_GYM_LEADERS`, Jasmine's lighthouse flag).
- **`cameo`:** HnS's one-time cameo flag (Diglett's Cave Brock, Route 10 Surge, Celadon Falkner…; clear while the cameo is out). While it's out the leader keeps their usual days. CHUCK and BLUE have none.
- **Spot maps:** the leader's graphics must be unique on the map, so HnS's cameo maps are out for that leader (the Olivine Cafe, Lake of Rage for Pryce, Bellchime Trail, Diglett's Cave, Route 25, Route 10, Celadon, the Route 22 gate, Olivine port, Cinnabar Island). `leader_script` picks the gym object where trainers share the leader's graphics. Every spot passes `check_screens.py` and `check_reach.py`.
- **Followers** at the spots are `trainer_followers.json` entries; MORTY has none (the room is at the sprite budget), SABRINA's ALAKAZAM is placed with `at`.
- **Hoenn:** `beaten` is `FLAG_HOENN_STAMP_GYM_n`, no Dojo or cameo. `rematch` `{if_set, script}` jumps to `HoennSeek_EventScript_Rematch<Leader>` after WALLACE; `partner` `{trainer, at}` moves LIZA with TATE. Winona's story flag is set by Fortree Gym's OnTransition, which runs after the weekend hook, so her Route 119 script clears it too.
- **A gym object's old flag must stay named somewhere `gen_hoenn_ids.py` scans**, or every later generated Hoenn flag ID shifts by one: the generator lists every `story_flag` in a comment in `hoenn_weekends.inc`. After changing story flags, run `regen_all.sh` twice.
- **May's call** `HOENN_CALL_WEEKENDS` rings the first time a leader is away. Cameo flags are set at new game. The generator ignores trainer followers when it checks a spot tile (they're re-placed after it).
- **Testing:** `mkbase.sh` saves don't have the beaten flags: Johto's `FLAG_DEFEATED_*_GYM` are 0x227–0x22E, Kanto's 0x22F–0x236, Hoenn's stamps 0x1BC0–0x1BC7, WALLACE 0x1BC8. `e.set_weekday` + a warp moves the leaders.

## Gym guides of chain leaders (2.1-35)

`leader_weekends.json` takes `guide_chain_lines` (chain place hide flag → lines). The guide checks the spot first, then each chain place's flag (clear = the leader is there, `src/hoenn_fan_chains.c`), and falls back to their own script. CIANWOOD and CELADON have no gym guide.

## Leaders say where they are (Dec 20)

- **Leaders say where they are (Bryan: "make sure that all things are at least referenced in dialogue"):** every leader's `leader_weekends.json` entry has `where` (`cameo`, `dojo`, `before` {unless, line}, `weekend`), and `gen_hoenn_weekends.py` writes `HoennSeek_EventScript_LeaderWhere_<KEY>`: while the one-time cameo is out (cameo flag clear, DOJO flag set) the cameo line; once the DOJO is open the DOJO line and the weekend spot; otherwise the weekend spot (BLAINE before BLUE: going home to CINNABAR). One `call` after each leader's after-battle line in their GYM (30 hooks: both trade-done branches, CHUCK's and BLUE's DOJO scenes before the DOJO flag clears, NORMAN's two lines). CHUCK has no `dojo` line (his GYM lines already name the DOJO).
  - **A new place a leader goes to needs a line here.**
  - **Test:** `tools/hoenn/emu/playtest23/leader_where_run.py`.

## Fan-favorite chains: the engine, BROCK, MISTY, BLUE (2.1-21 to 23)

*2.1-21, Brock; 22–23 add Misty and Blue*

`src/hoenn_fan_chains.c` (its header explains the weekend rule, where the leader stands and the pool), `data/hoenn/fan_chains.json` (its comment documents the format) → `tools/hoenn/gen_hoenn_chains.py` (in `regen_all.sh` after the weekends) → `src/data/hoenn_fan_chains.h` + `data/scripts/hoenn_fan_chains.inc` (pool texts, wrapped like hint lines). Scenes are hand-written in `hoenn_2_1_lane_b.inc` (2.1-21 section). A chain has 4 steps, one per weekend, only on its leader's weekends; `VAR_HOENN_CHAIN_<K>` counts steps (`HOENN_CHAIN_DONE` 4) and `VAR_HOENN_CHAIN_<K>_WEEKEND` holds `HoennChainWeekendId()` of the last step (day count of that week's Monday + 7, so changing the weekday at a wall clock makes a new weekend). `specialvar VAR_RESULT, HoennChainStepReady` / `special HoennChainStepDone` (chain in `VAR_0x8004`).

- **Places:** each step is the weekend spot (`spot`) or a chain object of its own, hidden by its own flag (`FLAG_HOENN_CHAIN_<K>_<PLACE>`, placed by hand in map.json); `HoennUpdateFanChains()` (end of `HoennUpdateLeaderWeekends`) shows the right one and sets the spot flag while the leader is elsewhere.
- **A leader's weekend entry takes `"chain"`** (`leader_weekends.json`): the spot script `call`s it first and skips its fixed line when it returns `VAR_RESULT` TRUE.
- **Pool:** `callnative HoennSeek_ChainPoolLine` + `.2byte chain`, then `callstd MSGBOX_DEFAULT` (TRUE) like the hint NPCs; lines take turns among those whose conditions hold (one turn var for every chain).
- **Brock (2.1-21):** museum → MT. MOON CAVE (10,8), the nook below the fossil dig, Onix follower → ROUTE 34 DAY CARE (5,6) → museum, `DECOR_ONIX_DOLL` (130), Brendan's call `HOENN_CALL_BROCK_CHAIN` (131). Flags: lane B 2.1 +0x49 on, four per chain; vars +3 (turn) and two per chain from +4.
- **Misty (2.1-22):** Route 20 beach → SEAFOAM 1F (10,14), in the hall inside Route 20's west entrance, Starmie follower; talk from (9,14) → CERULEAN GYM's pool (11,7), no follower → beach; `DECOR_STARMIE_DOLL` (131), May's call `HOENN_CALL_MISTY_CHAIN` (132). The gym now has two MISTY objects, so her weekend entry has `leader_script` and her gym follower entry a `script` (`trainer_followers.json` takes `script` to pick between objects that share graphics). `HoennChainCallDue(chain, callFlag)` gives each chain's call.
- **Blue (2.1-23):** Route 22 → DAISY's house `PalletTown_House2_hns` (8,5), on the chair across from her; talk from (9,5) → OAK's lab (11,11), next to OAK; talk from (11,12) → Route 22; no followers indoors; `DECOR_PIDGEOT_DOLL` (132), Brendan's call `HOENN_CALL_BLUE_CHAIN` (133). The three chains fill the reserved block (flags +0x49–0x54) and vars +3..+9.
- **Testing:** Mt. Moon's Silver scene fires until `VAR_PEWTER_CITY_STATE` is 2; a new weekend in the harness is `next_week`, a `go`, `set_hour`, a `go`, `set_weekday SAT`.

## WHITNEY's chain (2.3 P9a)

The fourth fan chain, on 2.1-21's engine (`fan_chains.json` → `gen_hoenn_chains.py`): Route 39 spot (radio invite) → MOOMOO FARM's barn (9,6), a quiz with three answers that all count, 3 MOOMOO MILK → RADIO TOWER 1F (17,6), SILK SCARF → spot, `DECOR_MILTANK_DOLL` (133), MAY's call `HOENN_CALL_WHITNEY_CHAIN` (135, checks `FLAG_HOENN_BM_PHONE`), 18 pool lines, journal `WHITNEY_WEEKENDS` (Johto page).

- **2.3 chains have their own block:** `HOENN_23_CHAIN_FLAGS` (2.1 shared flags +0x10–0x1F, four per chain: two places, spare, call) and `HOENN_23_CHAIN_VARS` (2.1 shared vars +0–7, two per chain) in `hoenn_events_2_1.h`; `HOENN_CHAIN_WHITNEY` is 3 (the JSON's order). Scenes and texts are in `data/scripts/hoenn_chains_23.inc` (P9's own file). The RADIO TOWER already has HnS's WHITNEY at (13,8) on `FLAG_ENABLE_RADIO`; the chain's copy stands apart at (17,6).
- **Testing:** `FLAG_DEFEATED_GOLDENROD_CITY_GYM` (0x229) and the playtest21 `chain_run.py` pattern (`next_week`, a warp, `set_weekday SAT`, `set_hour 12`, talk).

## MORTY's chain (2.3 P9b)

The fifth fan chain, in P9a's block (2.1 shared flags +0x14–0x17, vars +2/+3, `HOENN_CHAIN_MORTY` 4): DANCE THEATER spot → BURNED TOWER 1F (12,19), talk from (12,20), SPELL TAG → the dance teacher's house (3,4), REAPER CLOTH → spot, `DECOR_GENGAR_DOLL` (134), BRENDAN's call `HOENN_CALL_MORTY_CHAIN` (136), 18 pool lines, journal `MORTY_WEEKENDS` (heard flag 98).

- **`gen_hoenn_buildings.py` takes `"local_id"` and `"flag"` on a building NPC**, so a chain object in a generated building goes in `buildings.json` (the dance teacher's MORTY), not in its map.json, which the generator rewrites.
- **Testing:** `FLAG_DEFEATED_ECRUTEAK_CITY_GYM`, same pattern as P9a.

## SABRINA's chain (2.3 P9c)

The sixth fan chain (2.1 shared flags +0x18–0x1B, vars +4/+5, `HOENN_CHAIN_SABRINA` 5): SOUL HOUSE spot → LAVENDER's RADIO TOWER 1F (14,3), talk from (14,4), TWISTED SPOON → SAFFRON's MAGNET TRAIN station (142,22), talk from (142,23), ODD INCENSE → spot, `DECOR_ABRA_DOLL` (135), MAY's call `HOENN_CALL_SABRINA_CHAIN` (137), 17 pool lines, journal `SABRINA_WEEKENDS` (Kanto page, heard flag 99). GOLDENROD's station was the first choice for step 3, but its lobby went over the 9-palette screen budget with her in it. The harness's debug warp reaches the SAFFRON station's x 142 (it warps to a map warp, then moves you).

- **Testing:** `FLAG_DEFEATED_SAFFRON_GYM`.

## JUAN's chain (2.3 P9d)

The seventh fan chain and the last of the 2.3 block (2.1 shared flags +0x1C–0x1F, vars +6/+7, `HOENN_CHAIN_JUAN` 6): CONTEST LOBBY spot → LILYCOVE MUSEUM 2F (18,8), talk from (18,9), PRISM SCALE → SOOTOPOLIS's GYM island (29,36), talk from (29,35), DRAGON SCALE → spot, `DECOR_LUVDISC_DOLL` (136), MAY's call `HOENN_CALL_JUAN_CHAIN` (138), 16 pool lines, journal `JUAN_WEEKENDS` (Hoenn page, heard flag 100).

- **The 2.3 chain block is full**: another chain needs a new block.
- **Testing:** `FLAG_HOENN_STAMP_GYM_8`; the MUSEUM 2F curator's first-visit scene runs on arrival, so talk to JUAN after it; the harness offers water tiles next to the island, talk from the island.
