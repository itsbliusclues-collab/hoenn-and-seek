# 2.3 stories: the sea (H10–H17)

Read this before you change MR. BRINEY, CAPT. STERN, the rafts off PACIFIDLOG, DEWFORD's fisherman, the ABANDONED SHIP's DUSKULL, or anything in the water on ROUTES 105–134. Built Dec 23 (Aidan) from Brock's designs in `hoenn-docs/2.3-stories/hoenn.md`.

**Where it is:** `src/hoenn_stories_sea.c` (its header lists the eight stories; `HoennUpdateStoriesSea()` places everyone on each map load), `data/scripts/hoenn_stories_sea.inc`, flags under "H10-H17" in `include/constants/hoenn_events_2_3.h`. Test: `tools/hoenn/emu/playtest23/hoenn_stories_sea_run.py [salvage|peeko|sail|rafts|bottles|crates|derby|passenger|calls|odd|all]`. The stories don't share state, so they can run side by side in copies of `~/emu`.

**How they hang together:** H16's rudder is part of H14's boat; H14's storm sets off H15; H10's castaway goes home with BRINEY if he sails (AQUA's rescue crew if not) and joins H12's derby; H16's log names the ship in H17. Nothing else waits.

## Hide flags are temporary ones

*Dec 23*

Most of these people are only out for a short while, so their hide flags are `FLAG_TEMP_*` (`FLAG_HOENN_SEA_HIDE_*`), worked out again on every load by the C update. **Two objects on one map can't share a number, and maps reuse them:** check the list in the header before adding one to a map that already has some.

## H13 and H14: BRINEY's boat

*Dec 23*

- **Emerald's BRINEY scripts are dead code now.** All four of his objects (cottage, DEWFORD, ROUTE 109, PACIFIDLOG) run `HoennSeek_EventScript_Briney`. Emerald's talked about a LETTER and DEVON's GOODS that nobody hands you here. `VAR_BRINEY_LOCATION` (1–4, `HOENN_BRINEY_AT_*`) is where he is.
- Before the voyage he runs between ROUTE 104 and DEWFORD only. After it he's at whichever stop you turn up at.
- **A trip is the S.S. TIDAL's voyage engine** (`src/hoenn_cruise.c`, `include/hoenn_cruise.h`) with his boat's graphic; `sBrineyLegs` holds the shots. The storm shot (`HOENN_CRUISE_SHOT_STORM`) is sailed in two halves with a scene between.
- PEEKO's two beaches are light trails (`PEEKO_104`, `PEEKO_106` in `data/hoenn/light_paths.json`). The nest is on DEWFORD's cliff at (13,4–5): those tiles are elevation 0, which is what lets someone surfing talk to it.

## H15: the rafts

*Dec 23*

`HoennSeaMapOnLoad` (MAP_SCRIPT_ON_LOAD on ROUTES 131 and 132) paints PACIFIDLOG's own deck onto the water while a raft is adrift, so no layout changed. The deck is solid and elevation 0: you talk from the water and never stand on it. After a raft is solved the same special puts the sea back, behind a fade.

## H10, H11, H12, H16, H17

*Dec 23*

- **H10:** the five bottles use their note flags as hide flags. The castaway's rock is ROUTE 131 (22,17), reached from the water below it.
- **H11:** the map comes from ROUTE 124's treasure hunter (¥5,000), a `call` after his greeting. Every crate was checked against the dive spots above it.
- **H12:** the derby replaces the OLD ROD fisherman's "How's your fishing?" once you have his rod. The week picks the species and route from `sDerbyWeeks` and the prize from `sDerbyPrizes`. Sizes are Emerald's SEEDOT/LOTAD measure, compared in tenths of a meter, as shown. About a third of wild ones are big enough. The first win gives the POWER BELT and the week's prize together, so he waits until there's room for both.
- **H16:** the sub stays outside the SEAFLOOR CAVERN until STERN has it back (`FLAG_HOENN_SALVAGE_DONE`; Emerald took it away when KYOGRE escaped).
- **H17:** the list is on the MUSEUM's records computer (2F, after H16). DUSKULL is on the deck at night only. The design's sealed cabin became TOBY's locked chest in a 1F cabin, as every cabin is already open.

`check_reach.py` lists crates 1 and 2 and the MUSEUM's computer as unreachable. They aren't: it doesn't know dive spots or that floor's stairs (both checked).
