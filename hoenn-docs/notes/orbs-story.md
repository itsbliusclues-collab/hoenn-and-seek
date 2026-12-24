# The stolen ORBS (H69) and what follows it

Read this before you touch the ORBS, KYOGRE's and GROUDON's fog days, the MT. PYRE summit, BLAZE and RIPTIDE, MAGMA's dig or the sunken shrine. The scenes' text was approved by Aidan (Dec 23).

## The stolen ORBS (2.3 H69, Dec 23)

The code file's header (`src/hoenn_stories_orbs.c`) has the story and its states. `VAR_HOENN_ORBS_STATE` (0x7172): HUNT, SEAFOAM, STORM, DONE. Scenes are in `data/scripts/hoenn_stories_orbs.inc`, flags in `include/constants/hoenn_events_orbs.h`.

- **It starts at the old man on MT. PYRE** once MAXIE and ARCHIE's double is won. While `FLAG_HOENN_HIDE_SUMMIT_LEADERS` is set (the festival or H70's tour has them away) he says so, and it waits.
- **The old man no longer hands out the ORBS.** They come from MAGMA's dig and the sunken shrine, in either order. `FLAG_HOENN_GOT_ORBS` is set at the very end, and both the titans' state (`HoennLegendState`) and their weather (`HoennOrbWeather`) check it, so nothing stirs in the middle of the story.
- **Saves that had the ORBS already** (`FLAG_HOENN_ORBS_LEGACY`, set when the story starts): the thieves took the copies on the stands. The player finds copies instead of items, and `FLAG_HOENN_GOT_ORBS` stays set, so their titans keep working. If a titan is already caught, the last scene says so and gives the REPLICA ORB decoration.
- **MAGMA HIDEOUT 3F's door** is two blocks swapped on load (`MagmaHideout_3F_1R` ON_LOAD) once TABITHA has told you.
- **The dig's steam** is a task (`Task_DigVents`): it swaps each row between the vent and two steps of a cloud, and starts a script that pushes you south. Battles and menus kill the task, so the map's ON_RESUME starts it again.
- **The sunken shrine** is behind ROUTE 129's first sea-floor door (26,3). The second one, (32,21), is kept for H76.
- **SEAFOAM's storm** is weather, not a map: `HoennOrbsStormWeather` runs first in `HoennCycleMapWeather`. While it's on, MISTY's weekend spot on ROUTE 20 is held back, because the thieves stand there.
- **A full BAG** at SEAFOAM: MAXIE keeps the STAR PIECES and hands them over on MT. PYRE (`HoennSeek_EventScript_OrbsRewardDue`).
- **The TWO TEAMS wallpaper** is the 17th, and the news var is full at 16, so the scene names it itself and `HoennWallpaperTakeNews` leaves it out.
- **Art:** `tools/hoenn/draw_orbs_art.py` draws the sprites, and adds metatiles at the end of LAVARIDGE's and PACIFIDLOG's tilesets. To change those, restore the two tilesets from before H69 first, then run it: it only appends.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_orbs_run.py [section…]`. Sections can run side by side in copies of `~/emu`.

## RAYQUAZA, the sky's answer (2.3, Dec 24)

It follows the ORB story, once both titans are caught. The header of `src/hoenn_stories_sky.c` has the states (`VAR_HOENN_SKY_STATE`, 0x7173) and why each one moves on; the scenes are in `data/scripts/hoenn_stories_sky.inc`. The tower's rules (noon, one day away after a knockout, level) are still part 36's.

- **SKY PILLAR's carving needs KYOGRE and GROUDON in the party** to give the JADE ORB. A save that already has the ORB or RAYQUAZA skips what it has done. A save whose ORB story isn't over has to finish it first; if it never started one, the carving works the old way.
- **MAXIE and ARCHIE stand outside SKY PILLAR** while the state is RESTLESS or SHOWN, and `FLAG_HOENN_HIDE_SUMMIT_LEADERS` is set for that time. The story waits to start while another one has them away, so a new story that borrows them must set that flag too.
- **The first noon at the tower is a scene** (`SkyTowerArm` hides RAYQUAZA on arrival and arms the triggers). After that it simply waits there, as before.
- **`HoennSkyLight`** lays its color over the shaded palettes itself. A normal palette fade ends on the bare ones, and the cave stays bright after it.
- **The three on the roof** share the screen with your follower, so the scenes put the follower away.
- **Test:** `tools/hoenn/emu/playtest23/hoenn_sky_run.py [section…]`.
