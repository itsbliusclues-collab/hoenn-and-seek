# Battle backgrounds

Read this before you change what a battle looks like on a map or import battle art. Everything is set in `data/hoenn/battle_environments.json`: which background a map uses, our own backgrounds (`art`) and imported pictures.

## Which background a map uses (1.0 part 20a)

- **Battle backgrounds:** `data/hoenn/battle_environments.json` → `tools/hoenn/gen_hoenn_battle_bgs.py` → `src/data/hoenn_battle_environments.h`, included at the end of HnS's `sMapDefaultEnvironments` (`src/battle_setup.c`). Keys ending in `_` are prefixes. HnS's own art, as set in 1.0 (later rules in the same file replace some): MOUNTAIN (111, 112, 114, Jagged Pass, Mt. Pyre outside, Safari North), VOLCANO_CAVE (Fiery Path, Mt. Chimney, Magma Hideout, Lavaridge Gym), GRAY_CAVE (Meteor Falls, Shoal Cave, Victory Road), SNOW_CAVE (Shoal ice room), BLUE_BUILDING (Aqua Hideout, New Mauville, Space Center, Weather Institute, Mauville/Mossdeep/Sootopolis gyms). The generator also sets the Hoenn gyms and Aqua Hideout to `MAP_BATTLE_SCENE_NORMAL` (Emerald's gym/Aqua stadium has no modern palette). Hoenn E4 rooms keep their scenes; with new backgrounds on (the default) they use HnS's E4 stadium with `hoenn_{sidney,phoebe,glacia,drake}.pal` platforms.

## Backgrounds of our own (2.0 part 13b)

- **Battle backgrounds of their own (2.0 part 13b):** the `art` section of `data/hoenn/battle_environments.json` → `tools/hoenn/gen_hoenn_battle_art.py` builds new backgrounds from HnS's modern ones (palette overrides, tile-block `copies`, `ridges` skylines, ASCII `stamps`; re-tiled with mirror sharing, ≤ 512 tiles) into `graphics/battle_environment/hoenn_*/` and writes `src/data/graphics/hoenn_battle_environment.h` + `src/data/hoenn_battle_art.h`. `--mock DIR` draws every style. `src/hoenn_battle_bg.c` swaps only the graphics when map + environment match (hooks at the end of the modern branch of `LoadBattleEnvironmentGfx`/`LoadBattleEnvironmentEntryGfx` in `src/battle_bg.c`), so classic backgrounds and every override keep theirs. `HoennMapEnvironment` (hook in `BattleSetup_GetEnvironmentId`) gives sand tiles on `sand_maps` (Route 111) the SAND environment despite the map default. Desert (Route 111 sand), ash (Route 113, now MOUNTAIN), graves (Mt. Pyre outside/summit).
  - **Don't use HnS's BURIAL_GROUND/SKY_PILLAR environments**: they have no art or intro slide.
- `gen_hoenn_battle_art.py` writes `.pal` files with CRLF (`.gitattributes` checks them out that way).

## Imported pictures (2.3 P7)

`gen_hoenn_battle_art.py` also takes a finished picture (`"import"`: a 256x512 sheet as the packs ship them, top half = left screen block), packs its colours into the scene's two palettes (merging the closest colours when a tile won't fit) and gives it evening/night palettes (`"evening"`/`"night"` sheets, or `"tint": "outdoor"`), a `"recolor"` (`ash`, `fog`) and `"overlays"` (MT. PYRE's gravestones); a style can take `"pal_from"` (RavePossum's room palettes). The sources as received are in `graphics/hoenn/battle_bg_src/` (README: who made what; CREDITS.md). Map rules reach HnS's `_hns` maps and Hoenn & Seek's `_hoenn` maps, take a list of maps or environments, and `"background": "none"` keeps later rules off a map (ABANDONED SHIP's deck).

- **Check the environment a place really battles in** before writing a rule: TIN TOWER's roof is RAYQUAZA (HnS's sky), Underwater maps battle as POND (their tiles count as surfable), leaders are LEADER and WALLACE is CHAMPION whatever the room, and the Hoenn E4 rooms use their map battle scene. RavePossum's E4 palettes replaced `stadium_modern/hoenn_*.pal`.
- **Testing:** a test ROM whose `Script_7` starts a wild battle and `Script_8` a ROXANNE (VAR_0x8004 0) or WALLACE (1) battle, then read `gBattleEnvironment` and take a shot ~330 frames later; WALLACE's room plays its walk-in first, so mash A.
