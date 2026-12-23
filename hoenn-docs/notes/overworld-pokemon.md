# Overworld Pokémon: scenery, followers, pets and screen budgets

Read this before you add a Pokémon or a person to a map, change what a Pokémon says, or when `check_screens.py` or `check_blockers.py` stops a run.

There are four kinds of Pokémon objects we place: **scenery** (roofs, cliffs, water you can't reach), **trainer followers** (next to leaders), **people's Pokémon** (pets beside a person) and **event Pokémon** (placed by hand for a scene). The first three are generated from JSON; re-run `regen_all.sh` after adding objects or changing a layout, because they move out of the way.

## Scenery Pokémon (1.0 part 20a)

- **Overworld Pokémon:** `data/hoenn/ow_mons.json` → `tools/hoenn/gen_hoenn_ow_mons.py` writes `OBJ_EVENT_GFX_MON_BASE+SPECIES_*` objects into map.json (script `HoennSeek_EventScript_OWMon` marks them; re-runs replace them; deterministic). Routes/caves draw from `wild_encounters_hoenn.json` (land table, surf table), with `FLAG_DAY_POKEMON`/`FLAG_NIGHT_POKEMON` sharing a tile where a `_Night` table differs; towns use hand-picked lists.
  - **They sit in scenery the player can't reach** (Bryan's call, like HnS): roofs, cliff tops, fenced patches, rocks, water behind rocks. A flood fill from warps, edges and objects marks reachable tiles; a mon's tile is out of reach, not next to a reachable tile, has no top-layer graphics (treetops and roof edges would hide it; blocked tiles have elevation 0, so sprites sit under BG1) and has no reachable tile two below (wall faces). They animate in place (walk in place, look around, turn; roam a step in enclosed open patches). Sea birds from surf tables perch on rocks when no water is out of reach. ≤ 9 objects per screen (11 in towns). Re-run after changing wild tables or a map's objects.
- **`gen_hoenn_ow_mons.py` needs a GROUND metatile under a scenery Pokémon and ground or open water on the tile above** (its sprite is two tiles tall; Crobat on cave walls, Pokémon on cliff faces).

## Trainer followers (2.0 part 4b)

`data/hoenn/trainer_followers.json` → `tools/hoenn/gen_hoenn_followers.py` appends a Pokémon object next to each listed trainer (gym leaders in their gyms and at their weekend spots, both Elite Fours, Red: 54 today). The tile rules and the skipped trainers are in the generator's header and the JSON's comment.

- The objects run `HoennSeek_EventScript_TrainerFollower` (`data/scripts/hoenn_followers.inc`, plays the cry); that script name is how re-runs find them, so the generator is idempotent.
  - **Run it after `gen_hoenn_trainers.py` and `gen_hoenn_ow_mons.py`**: those rewrite Hoenn map.json objects by index or by their own script name, and appended followers come after the indexed ones.
- **Tile choice (17r):** straight behind the trainer first (skipped for a trainer facing up, i.e. Red), then the sides.
- A follower takes its trainer's flag (hides with them) and isn't hidden on defeat (rematches). Red's Pikachu has `LOCALID_MTSILVER_RED_PIKACHU` (2 on both summit maps) and one hook line in `MtSilver_SummitDay_EventScript_RedOnDefeat` removes it.
- **Indoor player followers:** HnS only lets Pokémon up to 32×32 follow you indoors, so the debug Lapras doesn't; to test palettes with your own follower in a gym, set the lead's HP (`gPlayerParty + 86`) to 0 so Machamp follows. Followers only appear after a step, not straight after a debug warp.
- **Testing palettes in memory:** for each active `gObjectEvents` entry (0x24 bytes; graphicsId +4, spriteId +0x23), `gSprites[spriteId]` (0x44 bytes) has its palette slot in the high nibble of byte 5, and `sSpritePaletteTags[slot]` must be the object's tag (`species + OBJ_EVENT_MON` for Pokémon, 0xFFFF = empty slot). Set `FLAG_DISABLE_TRAINERS` (2406) so walking around a gym doesn't start battles.

## People's Pokémon (2.1-28, 29)

`data/hoenn/peoples_pokemon.json` (its comment documents the keys) → `tools/hoenn/gen_hoenn_peoples_pokemon.py` (its header explains the rules; in `regen_all.sh` after the buildings, before the hints). Pets run `HoennSeek_EventScript_PeoplesPet` (cry; the script name is how re-runs find them) and take their owner's flag. It reuses the followers' grid and floor rules, adds HnS house floors and rugs (`MB_HOLDS_*_DECORATION`, which HnS uses as floor; chairs are `MB_IMPASSABLE_*`), and checks that nothing reachable or talkable (across `MB_COUNTER` too) is lost, then the screen budget with the pet added (`check_screens.count_map`, baseline respected). Owners must stand still and never be moved by a script (local ID or `VAR_LAST_TALKED` in an `applymovement`/`removeobject`/`setobjectxy` line, following `goto`/`call` four levels).

- **Adding objects near a pet:** re-run `regen_all.sh`; the pets move if their tile is now needed.
- **Nobody gets a second Pokémon (Dec 11, Aidan):** an owner with any other Pokémon object on the 8 tiles around them (HnS's own pairs, whatever its flag) is skipped (`has_pokemon`), after the shuffle and the species pick, so the random picks for the map's other owners don't move. A map a later part takes over gets a `skip` entry (or keeps its pet, if it fits).
- **Movement:** the pet generator turns a standing pet into walk/jog in place or looking around (`animated()`, a hash of map + tile, so the random picks and placements didn't move); 60 of Heart & Soul's own NULL-script Pokémon that only faced one way now walk or jog in place (scene objects, legendaries and off-map ones left alone). `check_screens.py` no longer counts a walk-in-place object's movement range.
- **A pet whose owner is shown or hidden by `addobject`/`removeobject` in the map's own scripts gets flag 0** (`pet_flag`): Mr. POKéMON's Growlithe popped in when the scene swapped him for his copy.
- **Giving a townsperson a new sprite can move the whole town's pets**: owners are found by sprite, and one more or fewer shifts every random pick after them. Add the new sprite to `"stand_ins"` with the old one's name (the SINNOH visitors, Dec 23), then check that the map.json diff is only the sprite.
- **`peoples_pokemon.json` takes `"map_never"`** (folder → species never placed there; AZALEA has no SLOWPOKE before the well).
- **By temperament (Dec 15, Aidan):** `peoples_pokemon.json`'s `temperament` lists active and sleepy species (any other is calm). Indoors, `Placer.temper` gives an active pet `MOVEMENT_TYPE_WANDER_AROUND` in the largest box of `WANDER_RANGES` (5×5 down to 3×3; a range is never 0, which means no limit) whose every walkable tile, other objects' tiles left out, passes `floor_ok` against the room without the pet (off warps, signs, PCs/shelves, the tile in front of a person) and `cuts_nothing`; an active pet first tries the tiles beside its owner where such a box fits (`wander_beside`, no random numbers, so other maps' picks stay), else it jogs in place. Calm pets walk in place or look around, sleepy ones face one way. Town pets keep 2.1.1's movement; house pets in `buildings.json` are set by hand.
  - **Test:** a scratch watcher that samples the pet's tile for 40 s (`gObjectEvents` +0x0C initial, +0x10 current, minus 7) found every tile inside its box in 8 rooms.
- **Hoenn (2.1-29):** the JSON's `hoenn` section replaces `owners`, `local_ok`, `room_species` and `fallback` on Hoenn maps (`region_cfg`; `pairs` are merged), so Johto/Kanto's placements don't move when Hoenn's lists change. Hoenn owners are keyed by Emerald's graphics (`OBJ_EVENT_GFX_SAILOR`, no `_HNS`).
  - **Emerald's own Pokémon sprites count as a Pokémon** (`EMERALD_MON_GFX`: Zigzagoon, Wingull, Skitty, Azurill, Azumarill, Kecleon, Pikachu, Poochyena, Kirlia, Dusclops, the Vigoroth movers), so rooms that have one get no pet.
- **230 pets today** in all three regions: 171 in rooms, 59 in 30 towns.

## What a Pokémon says

**Every Pokémon talk is two boxes** (2.2-41): a sound box, the cry alone with no "NAME:" label ("Gey! Gey!"), then a description box that names the species in capitals. Pokémon that really speak (SLOWKING's riddles, MURKROW) keep their name.

- **The script:** `HoennSeek_EventScript_OWMon`, `…TrainerFollower`, `…PeoplesPet` and `…HousePet` play the cry, then `callnative HoennSeek_MonTalkText` + `callstd MSGBOX_DEFAULT`, then `call HoennSeek_EventScript_MonTalkNarration` (`hoenn_ow_mons.inc`: a second box if there is one). **Every Pokémon talk script ends with that call.**
- **Objects with no script** (about 1,300 of HnS's own) get the same talk through `HoennMonTalkScript` (one hook at the end of `GetInteractedObjectEventScript`, `src/field_control_avatar.c`).
- **The lines** are in `data/hoenn/mon_voice_lines.txt` (its header explains the format; each line is `sound | narration`) → `tools/hoenn/gen_hoenn_mon_lines.py` → `src/data/hoenn_mon_lines.h`. 440 sets cover every species placed as an object or in PANGEA; `forms:` lines map Unown, Paldean Tauros and Dudunsparce forms onto one set. Each set has 5 lines plus one per weather the species is placed in (worked out from the map header, `weather_cycles.json`, weather zones and `setweather` in scripts); the generator warns about gaps, `--strict` fails on them.
- **Rotation:** `sMonTalkTurn` (EWRAM, not saved) goes up every talk, and the line is `(seed + turn) % 5`, so talking again gives the next one. When the weather that's out has a line, odd turns show it (a storm falls back to a rain line).
- **Species without lines** (anything placed later) get lines built from the name in `src/hoenn_specials.c` ("Gey! Gey!", "Pidgey, pidgey!", "Piiidgey!"…), with question, happy, sleepy (night) and weather versions. **Placing a new species? Add its lines.**
- **PANGEA:** `HoennSeek_PangeaTalk` calls `HoennPangeaMonVoiceLine(species, vignetteLine, &sound)`: the same turn counter, odd turns a voice line, even turns the vignette's own line in the second box. Dozers (no cry) and THE HEART's CELEBI keep their own.
- **Hand-written scenes** follow the same rule: a `…Sound` text, then the description.
- **Limits:** a sound is at most 176 bytes (`sMonTalkText`), lines are pre-wrapped (≤ 3 rows, 216 px, no one-word last row).
- **Testing:** poke a Pokémon object's `graphicsId` (`gObjectEvents` + 0x24·i + 4, `OBJ_EVENT_MON` 0x4000 + species, decimal in `w16`) to try another species' lines in place.

## Screen budgets: objects and palettes (2.1-03)

`tools/hoenn/check_screens.py` (its header explains the counting) slides the engine's object window (x −9..+10, y −7..+9 around the player, widened by a wanderer's range) over every standable tile of every HnS map and counts map objects and their sprite palettes.

- **Budgets: 13 objects** (16 − player, follower, one scripted object) **and 9 palettes** (16 − 7 measured at Violet City at night: weather, player, reflection/surf blob, follower, town light, two field-effect tags). Day/night mon pairs count once; objects sharing a tile count once, their palette only where no variant's is already in view; every other flag is assumed visible. Pokémon objects bring a palette each (forms of Unown share one), NPCs share `OBJ_EVENT_PAL_TAG_NPC_*`. The 72 maps over budget today (secret bases with their decoration slots, contest hall, Littleroot 2Fs, Vermilion, Violet, ...) are in `data/hoenn/screen_baseline.json`; a map fails if it goes over and isn't there, or gets worse than its entry.
- **It runs at the end of `gen_hoenn_ow_mons.py`, `gen_hoenn_followers.py`, `gen_hoenn_buildings.py` and `gen_hoenn_hints.py` (exit 1 on a failure) and in `regen_all.sh`** (writes `hoenn-docs/screens.md`). `--update-baseline` only on purpose (it needs a full run). What the budget means in the game (emulator, a test ROM with ten extra Pokémon on Route 102): with 14 palettes needed, three Pokémon and the follower never loaded; objects that can't get a palette slot just don't appear. Not counted: water reflections (each needs its object's palette + 0x2000), objects scripts add from templates of another map, and neighbouring maps' objects.
- **Testing:** `sSpritePaletteTags` (16 u16, 0xFFFF free) lists the loaded palettes.
- **`check_screens.py` takes `SCENE_ONLY`** (flag → map, tile): objects only shown during a scene count only in the window around that tile (Route 6's townsfolk at (38,25)).

## Screen budgets: sprite tiles (2.2-03)

`tools/hoenn/check_screens.py` has a third budget, **sprite tiles: 640 per screen** (1,024 OBJ VRAM tiles − 352 reserved − 32 margin).

- **`tools/hoenn/ow_sheets.py`** (its header explains it) reads each object's cost from the source and writes `data/hoenn/ow_sheet_tiles.json` (run by `regen_all.sh`): a Pokémon object loads its species' **whole compressed sheet plus one frame** once per graphicsId (`LoadSheetGraphicsInfo`, tag `COMP_OW_TILE_TAG_BASE + graphicsId`), shared by every object of that graphicsId: 112 tiles for most 32x32 species, 144 for 8-frame ones, 448 for 64x64 legendaries; **shiny and FEMALE objects load their own copy**; an NPC allocates one frame per object. The reserve and the per-scene numbers were measured in the emulator (`hoenn-docs/screens.md`, "Tile memory"): ash weather is the worst (128 tiles of weather sprites), sandstorm 80, rain 48. Past the budget the last sheet to load fails (Poni Island's busy corner loses your follower). The baseline (`data/hoenn/screen_baseline.json`) now holds `[objects, palettes, tiles]`; 15 maps are over on tiles only (Whirl Islands, Poni Island, the Bug-Catching Contest...), recorded so only new crowding fails. `gen_hoenn_ow_mons.py`'s trim also respects the tile budget.
- **Testing:** `sSpriteTileAllocBitmap` (128 bytes, one bit per tile), `sSpriteTileRangeTags`/`sSpriteTileRanges` (u16 tag, u16 start + u16 count per sheet) are in the ELF.

## check_blockers.py (2.1.1)

- **`tools/hoenn/check_blockers.py`** (in `regen_all.sh`): no Pokémon object we placed (pets, house pets, trainer followers, Hoenn scenery) may make a person, sign or metatile you use (`INTERACT_MB`: every behavior `GetInteractedMetatileScript` reacts to: PCs, region maps, TVs, shelves, trash cans...) unusable. The pet and follower generators keep the four sides of those metatiles clear (`check_blockers.keep_clear`); 26 pets moved (Violet's Pikachu was on the PC's tile, and 18 more stood in front of shop shelves, bookshelves, a TV or a region map).
