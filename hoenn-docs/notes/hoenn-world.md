# HOENN after EMERALD: story state, sites, travel

Read this before you change HOENN's story state, its teams, BRENDAN & MAY, STEVEN, how you travel to and around HOENN, or the contests.

**The idea:** you arrive from JOHTO after EMERALD's story is over. AQUA and MAGMA have reformed, BRENDAN and MAY are away training in KANTO, WALLACE is CHAMPION. Emerald's scripts stay in place; flags and vars are set to "after the story" at new game.

## Post-Emerald state: how it works (1.0 parts 8, 10)

Hoenn starts in its post-Emerald state instead of having story scripts deleted.

- `data/hoenn/newgame_overrides.json` sets each story var to its after-the-story value (so its coord/frame triggers never fire) and shows/hides story objects. Emerald's scripts stay as they are.
- `tools/hoenn/story_audit.py PREFIX...` lists, per map, the triggers (with the var value that fires them), flag-hidden objects and every value each var is set to. Use it to pick final values for the next area; `@ State descriptions` comments in Emerald scripts document some vars.
- The generator only accepts Hoenn-owned names (remapped, or HnS-reserved `*_UNSAFE` slots).
- **West and south (part 10):** Littleroot–Rustboro, Dewford, Slateport, Mauville, Routes 101–110 and 116–118. Birch is home, both Littleroot houses belong to the rival families, and Petalburg Gym is open from the start (the other gyms no longer advance `VAR_PETALBURG_GYM_STATE`).
- **Hoenn new-game state (part 8):** `tools/hoenn/gen_hoenn_newgame.py` writes `data/scripts/hoenn_new_game.inc` (`EventScript_ResetAllMapFlagsHoenn`): the flags Emerald sets at new game that are Hoenn-owned (146), then `data/hoenn/newgame_overrides.json` (post-Emerald state: what to show or hide). `NewGameInitData` runs it right after clearing the Hoenn flags.
- **A guard or wall that waits for an Emerald scene never moves by itself** (Dec 25, a playtester was stuck): the scene that sets its flag doesn't play here. Look for `call_if_unset` in a map's OnTransition or OnLoad that moves an object or sets metatiles (`story_audit.py` doesn't list them). Two were closed for good and are now skipped with `#if IS_HNS` in their map scripts, which also frees old saves: DEVON CORP 1F's stair guard (MR. STONE, the DEVON SCOPE and ROUTE 120's bridge were behind him) and AQUA's WAILMER in LILYCOVE (the sea to ROUTE 124). Don't set the flags instead: other lines and Match Calls read them. Test by walking in, since a debug warp skips the wall: `tools/hoenn/emu/playtest23/story_walls_run.py`.
- **Put post-Emerald object visibility in the overrides file**, not in map OnTransition scripts. Re-run after `gen_hoenn_ids.py`.

## North and east (1.0 part 11)

Overrides cover Mauville→Fortree→Lilycove, Lavaridge/Mt. Chimney/Jagged Pass, Meteor Falls, Mt. Pyre, the Weather Institute and both hideouts (empty, Groudon gone). Story gifts that the deleted events used to hand out moved to `data/scripts/hoenn_story.inc`:

- Flannery gives the Go-Goggles after her battle; Wattson gives the Basement Key after his (Thunderbolt TM once New Mauville is done).
- Mr. Stone (Devon 3F) gives a Lucky Egg instead of the Exp. Share H&S already hands out.
- Route 120: Steven is replaced by a Devon field tester (Devon employee sprite) who gives the Devon Scope after the Kecleon; he fades out instead of flying.

## The sea (1.0 part 12)

Overrides cover Mossdeep and the Space Center (after Magma's raid), Sootopolis (state 6: gym open, the Cave of Origin expert guards the door until he retires in H66, `stories-hoenn.md`), Route 128, Pacifidlog and the Abandoned Ship (Scanner hidden; Captain Stern's quest is cut).

- Steven's house: the old Beldum ball is Steven's stone case (`HoennSeek_EventScript_StevensStone`, part 13). The player picks one stone: EVOLUTION (10 stones + Oval Stone) or OTHER (Everstone, Hard/Float Stone, Odd Keystone).
  - **No Megas in Hoenn & Seek:** nothing gives a Mega Ring or Mega Stone, and NPC teams use non-Mega forms. Lists live in `src/hoenn_specials.c`.
- The Weather Institute scientist moves to (2,2) once `FLAG_SYS_GAME_CLEAR` is set (every Hoenn visitor has it), so look for him there.

## World friction (1.0 part 14)

Route 120's tester has no scope until you fetch it from Mr. Stone (`FLAG_HOENN_SCOPE_BROKEN`); the bridge clears on `FLAG_HIDE_ROUTE_120_STEVEN`, not on owning the scope. Rusturf Tunnel starts sealed (state 3, rocks and the couple shown); Emerald's Rock Smash → `TryUpdateRusturfTunnelState` scene runs, giving a Star Piece instead of HM Strength. Wally waits at the Victory Road exit (VR state 3) until you've battled him, then he's at Birch's lab for rematches.

## Legendary sites (sealed in 1.0, reopened in 2.0 part 12)

The sites were cut in 1.0 and are all open now; their legendaries came back in 2.0 parts 36 and 37 (`events-legendaries.md`).

- **In the build again:** Sky Pillar, the Sealed Chamber (and its underwater room), Desert Ruins, Island Cave, Ancient Tomb, Cave of Origin or Seafloor Cavern (28 maps, 34 layouts).
  - **Still excluded:** Terra/Marine Cave (abnormal weather stays off) and Hoenn's Southern/Faraway/Navel/Birth islands (they need event tickets, and HnS has its own copies). Mirage Island and the Sootopolis legends layout stay cut, and the Weather Institute scientist still never starts abnormal weather.
- **Emerald's own legendary scenes stay off, puzzles kept:** `newgame_overrides.json` marks Rayquaza, the Regis and Kyogre's scene done and hides them, Wallace (Sky Pillar, Cave of Origin) and the Seafloor Cavern grunts/Maxie/Archie/stolen sub (`VAR_SEAFLOOR_CAVERN_STATE` 1, `VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE` 1). The Regi doors still open with Emerald's Sealed Chamber puzzle (`FLAG_REGI_DOORS_OPENED`, a Hoenn flag) and each chamber's braille puzzle (`FLAG_SYS_BRAILLE_DIG`, `FLAG_SYS_REGIROCK_/REGISTEEL_PUZZLE_COMPLETED`, `FLAG_SYS_BRAILLE_REGICE_COMPLETED`: 0 in HnS, so `gen_hoenn_ids.py`'s `REMAP_ZERO_SYS_FLAGS` remaps them; `src/braille_puzzles.c` uses them). The Seafloor Cavern grunts are dropped in `trainer_curation.json` by name; Shelly stays (part 16a uses `TRAINER_SHELLY_SEAFLOOR_CAVERN` for Archie's half of the double).
- `gen_hoenn_trainers.py` adds newly kept maps to `trainer_objects.json` itself.
- May's event call `HOENN_CALL_SITES` rings once your base is at one of these spots (one of Birch's aides charting the sites told her; it also marks Brendan's first-base call done) and the Fallarbor and Lilycove Pokémon Center hint NPCs have `TIP_SITES` until then.
- The Sealed Chamber hole on Underwater Route 134 is a south arrow warp: stand on it and press Down.

## Dialogue pass (1.0 part 13)

You're a visitor from Johto, not Brendan or May. `tools/hoenn/dialogue_audit.py [--all] [PREFIX...]` lists reachable texts that still assume the Emerald story (Mom, Norman as dad, `{RIVAL}`, Brendan/May, Magma/Aqua, "moved here", champion); it follows branches on story vars too, so check each hit's script.

- New and replacement NPC scripts are in `data/scripts/hoenn_dialogue.inc` (map.json script swaps); rewritten Emerald lines stay in their map's `scripts.inc`.
- Specials (`src/hoenn_specials.c`): `specialvar VAR_RESULT, HoennGetStampCount`; `specialvar VAR_RESULT, HoennBufferFollower` (TRUE if a Pokémon follows you; nickname in STR_VAR_1, species in STR_VAR_2); `HoennPushStoneList` / `HoennStoneFromIndex` for Steven's case.
- Gym guides call `HoennSeek_EventScript_GymGuideGreeting` first: the greeting changes at 0, 1–3 and 4–7 stamps.
- Littleroot: May's house is Norman's family (May's mom), Brendan's house is Birch's. The twin outside mistakes you for Brendan or May (by player gender). `FLAG_RESCUED_BIRCH` is set at new game so she stands in her normal spot.
- Reformed teams: Aqua runs sea rescues from the Lilycove hideout, Magma does research. Lilycove, Mossdeep, the Weather Institute, Cozmo, Capt. Stern, the museum grunt and the Route 110 sign say so.
- Follower lines: May's mom, the Slateport shopper, the Fortree boy and the Lavaridge bather.
- **Gym leader scripts had Emerald story side effects that undid the post-Emerald state** (removed): Roxanne set `VAR_RUSTBORO_CITY_STATE` to 1 (Devon Goods theft replayed), Brawly armed Roxanne's PokéNav call, Winona armed Scott's, Tate & Liza restarted the Space Center raid, Norman hid Mr. Briney and moved Wattson out of his gym, then ran the Wally's-dad/HM Surf scene. Leaders no longer register in the PokéNav. Check any other scripts brought in later for `setvar`/`setflag` lines like these.

## Playtest fixes (1.0 part 20a)

- Norman stays in his room (Emerald's `CheckNormanForRematch` ran on `FLAG_SYS_GAME_CLEAR`), Steven's letter, Littleroot house signs, stale Emerald lines (Scott, PokéNav mentions, Oak's Indigo line, Cutter, Petalburg House 2). `dialogue_audit.py` also flags `pokenav`, `badge_name` and `new_leader`.

## Teams and rivals (1.0 part 16a)

Scripts in `data/scripts/hoenn_teams.inc`, flags `FLAG_HOENN_AQUA_QUEST` … `FLAG_HOENN_BM_EGGS` (custom 0x18–0x24). The design is in Bryan's claude.ai Project "Pokemon" (`claude/hns-hoenn-aqua-magma-quests.md`), which only his account can open.

- **Aqua:** Matt (Slateport harbor) clears `FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_2_SCANNER`, so the Scanner ball appears in the ship's hidden floor rooms. Archie waits in **Aqua Hideout B1F** (30,3): 1F is all water. Handing over the Scanner starts his battle, then Damp Rock + 5 Dive Balls. Shelly (Weather Institute 1F) points to Matt.
- **Magma:** Tabitha (Magma Hideout 1F) → the station's Torkoal on the Fiery Path past the boulders (9,4; its object flag is `FLAG_HOENN_TORKOAL_FOUND`), a scaled wild battle with `FLAG_NO_WILD_CATCHING` → back to Tabitha (`FLAG_HOENN_MAGMA_REPORT`) → Maxie at Mt. Chimney's summit: battle, Heat Rock + 3 Lava Cookies.
- Finishing both clears `FLAG_HOENN_HIDE_SUMMIT_LEADERS`: Maxie + Archie at the Mt. Pyre summit, a `trainerbattle_two_trainers` double (Drought Torkoal vs Drizzle Pelipper; Archie's half is `TRAINER_SHELLY_SEAFLOOR_CAVERN` renamed in `trainer_parties.party`). Afterwards they say the titans rest under the SEAFOAM waters and send you to the old man, whose ORBS have just been stolen (H69, `orbs-story.md`). Every team battle is repeatable: the scripts clear the trainer flag first.
- **May's call:** `HoennSeek_EventScript_HallOfFameDone` calls `HoennSeek_EventScript_BMBackCall` once (`FLAG_HOENN_BM_BACK_CALLED`; HnS's `setspeaker` + `pokenavcall` phone window). It shows Brendan & May outside in Littleroot (`FLAG_HOENN_HIDE_BM_OUTSIDE`).
- **Brendan & May:** a two-trainer double (3 each, Lv 82–84). Before that they're in Kanto; on the weekends a KANTO tag battle is still to do (K30, `stories-kanto.md`) they're away from LITTLEROOT. The first win sets `FLAG_HOENN_BEAT_BM`, gives the Treecko and Torchic eggs (needs 2 free slots; otherwise they offer them again at home) and moves them home (`FLAG_HOENN_HIDE_BM_HOME`), where either one offers a double rematch.
- **Mt. Silver opens on `FLAG_HOENN_BEAT_BM`** (`hoenn_ferry.inc`; Oak's and the guard's text say "prove yourself in Hoenn").

## Arrival gifts (1.0 part 16b)

Scripts in `data/scripts/hoenn_arrival.inc`.

- **Slateport harbor:** Birch's aide stands at (9,11), next to the ferry arrival tile. A harbor `ON_FRAME` entry (`VAR_HOENN_AIDE_STATE` == 0) makes him greet you once with directions; his object flag is `FLAG_HOENN_RECEIVED_MUDKIP`, so he's gone once you have Mudkip.
- **Birch's lab:** Birch's object script is `HoennSeek_EventScript_Birch`: Mudkip Lv 5 (`FLAG_HOENN_RECEIVED_MUDKIP`), then lines that follow Brendan & May's state. `VAR_DEX_UPGRADE_JOHTO_STARTER_STATE` is 6, so the table layout stays but the Johto starter balls never appear. Wally stands at (9,5) until you talk to him (`FLAG_HOENN_HIDE_LAB_WALLY`), and again after Victory Road.
- **Silph Co. (`SaffronCity_SilphCo_hns`):** Steven's object script is `HoennSeek_EventScript_SilphSteven` (same scene and exit as HnS's): a shiny Beldum egg from `specialvar VAR_RESULT, HoennGiveShinyEgg` (species in `VAR_0x8004`; hatching keeps `MON_DATA_IS_SHINY`). It still sets `FLAG_GOT_HOENN_STARTER`.
- Oak's ticket text mentions the aide and Birch's gift.
- **17r small fixes:** the Slateport aide's greeting is skipped (and marked done) once you have Mudkip; crossing the Tidal Strait before Birch gives you May's number marks her strait call done.

## Ferry and gating (1.0 part 8)

Scripts in `data/scripts/hoenn_ferry.inc`:

- Oak (16 badges) gives `ITEM_TIDAL_TICKET` (key item after `ITEM_HM09_SLOT`) instead of opening Mt. Silver.
- Vermilion's sailor menu gets SLATEPORT CITY. It's a scrolling `dynmultichoice` because seven entries don't fit HnS's fixed multichoice.
- Slateport and Lilycove harbor attendants (map.json script swapped) sail to Vermilion, the other harbor, or HnS's Battle Frontier. The weekend cruise is below. Arrivals: Hoenn harbors (8,11), Vermilion port (8,9).
- Mt. Silver: `ReceptionGate_hns` OnTransition hides the Silver guard and sets `VAR_ROUTE28_SCIENTIST` = 1 once `FLAG_HOENN_BEAT_BM` is set. Oak's later dialogue reflects it.

## Tidal Strait (2.0 part 14)

`data/hoenn/strait.json` → `tools/hoenn/gen_hoenn_strait.py` writes the two halves' `map.bin`/`border.bin` (ASCII rows, 2×2 stamps copied from Route 41 / Route 105) and opens Route 41's rocks at (46–47, 84–85). Maps `TidalStrait_West_hoenn` (hns layout, Johto_NorthEast + CianwoodCity tiles, connects up to Route 41 at offset −32) and `TidalStrait_East_hoenn` (**emerald** layout version on General + Dewford, game_version hns, connects right to Route 105 at offset 20), both appended to `gMapGroup_SpecialArea_Hns`, scripts included after the buildings in `data/event_scripts.s`.

- **A map connection between HnS-tileset and Emerald-tileset maps draws the neighbour with the wrong tiles**, so the halves meet through coord triggers (`getplayerxy` + `warp … VAR_0x8004, y`: `warp` takes vars, and a surfable destination keeps you surfing). Gate objects hide on `FLAG_HOENN_STRAIT_OPEN` (Oak sets it with the ticket; the west OnTransition sets it if the ticket is in the bag). TV news item 3, May's call `HOENN_CALL_STRAIT` on `FLAG_HOENN_CROSSED_STRAIT` (east OnTransition). Wild tables are in HnS's `src/data/wild_encounters.json`.

## The S.S. TIDAL's weekend cruise (2.3 P17)

*2.3 P17, Bryan Dec 4: Johto only, weekends, no stops, no trainers aboard*

`src/hoenn_cruise.c` (its header explains it), scripts and texts in `data/scripts/hoenn_cruise.inc`, flags `HOENN_23_CRUISE_FLAGS` (2.1 lane B flags +0x60–0x6F, 10 used), vars lane B +12 (`VAR_HOENN_CRUISE_SCENE`) and +13 (`VAR_HOENN_CRUISE_TRIP`), call `HOENN_CALL_CRUISE` (141, May, after `FLAG_VISITED_LILYCOVE_CITY`), journal `SS_TIDAL_CRUISE` (Hoenn page, heard flag 110). LILYCOVE's attendant menu gains OLIVINE CRUISE (`hoenn_ferry.inc`); OLIVINE's port pier gets a steward (`LOCALID_HOENN_OLIVINE_CRUISE_STEWARD`, (23,5)) and the docked ship (`LOCALID_HOENN_OLIVINE_SS_TIDAL`, (22,9)), both on `FLAG_HOENN_CRUISE_HIDE_DOCKED`, which `HoennUpdateCruise()` (end of `HoennUpdateLeaderWeekends`) sets on weekdays.

- **WATCH THE VOYAGE is a chain of shots:** `sToOlivine`/`sToLilycove` list map, anchor (where you stand hidden: the camera), ship start, direction and tiles. A shot warps you to its anchor; `HoennCruiseUpdate()` (one hook line in `OverworldBasic`, after Silver's starter) hides you, the surf blob and the follower every frame and starts `HoennSeek_EventScript_CruiseShot` once the map is ready, which spawns the ship (template-less, local ID 246 `LOCALID_HOENN_CRUISE_SHIP_SPAWN`; **`SpawnSpecialObjectEventParameterized` takes coordinates with `MAP_OFFSET` added**), sails it with a held-movement task and warps on. The camera centre is about 4 rows above the screen's bottom edge, so the ship row is anchor + 3.
- **HnS's surf mount is a separate sprite** (`UpdateSurfMonOverlay`, `src/surfable.c`): it copies the player sprite's `invisible` (one hook line), so `hideplayer` while surfing hides it too.
- **RELAX ON BOARD** warps into Emerald's corridor (`HoennCruiseBoard`); its ON_FRAME table is ours now (`HoennSeek_SSTidalCorridor_OnFrame`, the welcome chime once per trip), the bed (`HoennSeek_EventScript_CruiseBed`) heals and docks the ship (`HoennCruiseNap`), the exit sailor puts you ashore (`HoennCruiseDisembark`). Leaving the ship any other way (a whiteout) clears the trip on the next map load.
- **The friend aboard** is one of BRIDGETTE/AIDAN/BROCK you've met, picked by `VAR_HOENN_WEEK_SEEN % met`; their route objects take `FLAG_HOENN_CRUISE_AWAY_*` (BRIDGETTE's is the one outside LILYCOVE's DEPT. STORE) and the corridor objects (Emerald's MR. BRINEY, PEEKO and SCOTT slots; BROCK keeps `LOCALID_SS_TIDAL_SCOTT`) `FLAG_HOENN_CRUISE_HIDE_*`. The S.S. TIDAL's rooms and lower deck were `drop` in the trainer curation; their objects are passengers and crew now (`TRAINER_TYPE_NONE`).
- **CRUISE TICKET (Bryan, Dec 5):** `ITEM_CRUISE_TICKET` (913, the slot after `ITEM_HM10_SLOT`; the EON TICKET's icon). Both LILYCOVE's attendant and OLIVINE's steward `call HoennSeek_EventScript_CruiseNeedsTicket`, which ends the talk without it. JUAN gives it after his BADGE and Rare Candies (`HoennSeek_EventScript_JuanCruiseTicket`) and, at the top of his after-battle talk to anyone who beat him before (`…JuanCruiseTicketLate`, `checkitem`; no flag). The text has him an old friend of the captain, not aboard: his weekends are at the CONTEST LOBBY.
- **Testing:** `pt.set_weekday SAT`, warp to `LilycoveCity_Harbor` (8,11), talk facing UP: A, DOWN ×3, A, then A (WATCH) or DOWN, A (RELAX), then A; a watched voyage takes about 2,000 frames. Without the ticket, poke JUAN's trainer flag (`HOENN_TRAINER_FLAGS_START` + `TRAINER_JUAN_1` − `HOENN_TRAINERS_START`) and stamp 8 and talk to him on a weekday from (8,3).

## Contests (1.0 part 17)

HnS already has a full contest lobby and halls (`LilycoveCity_ContestLobby_hns` / `_ContestHall_hns`, Emerald's art, Berry Blenders, the Pokéblock Case at reception), entered from **Viridian City**. Lilycove gets its own copies, `LilycoveCity_ContestLobby_hoenn` and `LilycoveCity_ContestHall_hoenn` (game_version `hns`, appended to `gMapGroup_SpecialArea_Hns`): same layouts and the HnS lobby's scripts (receptionist flow, blenders, OnFrame artist scene), Lilycove map section, static exits to `LilycoveCity` warp 4.

- The contest stages (`ContestHall*_hns`) stay shared. The Lilycove lobby's OnTransition sets `FLAG_HOENN_LILYCOVE_CONTEST`, HnS's lobby OnTransition clears it, and `ContestHall_EventScript_SetExitWarp_hns` jumps to `HoennSeek_EventScript_ContestSetExitWarp` when it's set, so you come back to the lobby you entered from.
- **The ambient NPCs are the Viridian NPCs' twins** (same sprites, a few nudged spots, new lines in the two `_hoenn` maps' `scripts.inc`). The receptionist explains her twin and the shared ledger once (`FLAG_HOENN_MET_CONTEST_TWIN`), then runs HnS's receptionist script. Emerald's own lobby/hall maps stay excluded. Contest paintings go to the Lilycove Museum.
- **Phone:** May's event call after your first contest win (`GAME_STAT_WON_CONTEST` > 0; she watches the broadcasts), May's 4th-badge contact line points to the contest hall, Brendan's 8th-badge line to Birch's fieldwork at the Safari Zone, and May's mom mentions the contest shows.

## Post-Emerald HOENN on display (2.3 P10)

Scripts and lines in `data/scripts/hoenn_post_emerald.inc`, no flags. TEAM AQUA rescue crews on ROUTE 109's south islet (20,52), ROUTE 124's east island (60,38) and ROUTE 132's island (27,24); TEAM MAGMA's camp on MT. CHIMNEY (scientist (17,15), grunt (28,18), one of BIRCH's aides (15,20)); SOOTOPOLIS rebuilding (workers (44,40), (10,36), a VIGOROTH mover (46,42)).

- **MT. CHIMNEY's camp reuses three of Emerald's hidden story objects** (`BusyMagmaGrunt2/4`, `BusyAquaGrunt3`: moved, script and graphics swapped, flag 0): the screen checker counts hidden objects as visible, so three new objects put the summit over its baseline. Three of them are hint NPCs (`AquaRescue132`, `MagmaCampScientist`, `SootopolisWorkerM`) with lines on ARCHIE's and MAXIE's quests, KYOGRE, GROUDON, RAYQUAZA and JUAN's BADGE.
- **Testing:** talk from below each NPC; the MT. CHIMNEY grunt from (27,18) facing right.

## STEVEN and the SAFARI (Dec 20)

The SAFARI's text no longer tells the DEVON-lease backstory (the WARDEN welcomes you to BAOBA's old SAFARI ZONE, BAOBA's call just asks for the four areas); STEVEN's VERMILION scene (HnS's roamer LATI question) has him as HOENN's former CHAMPION on DEVON business, not catching "invading" HOENN POKéMON, and he points you to his MOSSDEEP house (his letter, HM09 and the EON TICKET); at SILPH he remembers you from VERMILION (`VAR_VERMILION_CITY_STEVEN`). His SINJOH scenes are HnS's own and unchanged.

## Emerald specials that behave differently in HnS

These have `IS_HNS` branches inside, so check them before a Hoenn script relies on them: `GameClear` (never call it in Hoenn: it's HnS's ending), `HasAllRegionalMons`, `SetUnlockedPokedexFlags`, `DoPCTurnOnEffect`, `ShowScrollableMultichoice`, `UpdateShoalTideFlag`, `BufferFanClubTrainerName`. `EnterSafariMode`/`ExitSafariMode` work for Hoenn as they are. Hoenn's League uses its own `VAR_HOENN_E4_STATE`, not HnS's `VAR_ELITE_4_STATE`.
