# Pangea: streaming, behaviours, reactions, unlock and finale (2.2)

Read this before you change how PANGEA works: the unlock, the shrine, how its Pokémon stream in, move and react, CELEBI, the heart's gate, the finale. The maps themselves are in `pangea-maps.md`. The design is `hoenn-docs/2.2-plan.md`.

**CLAUDE's message is written only in `data/scripts/hoenn_pangea_claude.inc`.** Never quote it in a doc, PR, commit or screenshot.

| Part | Code |
|---|---|
| Biome list, map-load hook, visited flags | `data/hoenn/pangea/biomes.json`, `src/hoenn_pangea.c` |
| Streaming the Pokémon | `src/hoenn_pangea_stream.c`, `tools/hoenn/gen_hoenn_pangea.py` |
| Behaviours | `src/hoenn_pangea_behaviour.c`, `src/hoenn_pangea_behaviour_b.c` |
| Follower reactions | `src/hoenn_pangea_reactions.c` |
| Unlock, shrine, your CELEBI, credits | `src/hoenn_pangea_lane_a.c`, `data/scripts/hoenn_pangea_lane_a.inc` |
| CELEBI's day and night | `data/scripts/hoenn_pangea_lane_b.inc` |

## Biomes, map sections and the map-load hook (2.2-01)

`data/hoenn/pangea/biomes.json` (key, map section, location-popup name; **append only**) is the one list. `HOENN_PANGEA_<KEY>` (0–11) is a biome's index in `hoenn_events_2_2.h`; its map section is `HOENN_PANGEA_MAPSEC_FIRST + index` and its visited flag `FLAG_HOENN_PANGEA_VISITED_FIRST + index` (shared +0x00–0x0B).

- **Every biome map's `region_map_section` must be its biome's `MAPSEC_PANGEA_<KEY>`**.
- **Map sections:** `gen_hoenn_mapsecs.py` keeps Pangea's twelve after every Hoenn section (it takes them out, appends any new Hoenn ones, then puts Pangea's back), so `HOENN_MAPSEC_FIRST..LAST` stays Hoenn-only.
  - **`IsPangeaMapSec(id)`** (`include/hoenn.h`) is the runtime check (`IsHoennMapSec` is FALSE in Pangea; `GetRegionForSectionId` says HOENN, like HnS's own late sections). Pangea's sections have no region-map square (x, y 0).
- **`HoennPangeaOnMapLoad()`** (`src/hoenn_pangea.c`): one hook line in each of `src/overworld.c`'s two map loaders, after the weekend update and before OnTransition and objects. It sets the biome's visited flag and starts the streaming. `HoennInPangea()` is the current-map check; `specialvar VAR_RESULT, HoennPangeaVisitedCount` counts visited biomes.

## Scene streaming (2.2-07)

`src/hoenn_pangea_stream.c` (its header explains the runtime), `tools/hoenn/gen_hoenn_pangea.py` (its header explains the data, placement and checks; in `regen_all.sh` last of the generators). A biome's Pokémon are **vignettes** in `data/hoenn/pangea/vignettes/<map>.json` (zones covering every tile once, then vignettes: zone, time `always`/`day`/`night`, anchor, area, members with species, count, behaviour, `water`); the generator places each member on a free land (or surf) tile of its area nearest the anchor, 2 tiles from the others, and writes `src/data/hoenn_pangea_vignettes.h` and the map's **pool**: its fixed objects first, then slots running `HoennSeek_EventScript_PangeaSlot` with `FLAG_HOENN_PANGEA_POOL_EMPTY` (lane A +0x00, set on every load), up to 64 templates.

- **Don't hand-edit a streamed map's objects after the fixed ones**: re-run the generator. At runtime the slots' RAM templates hold the members of your zone and its neighbours (zones within the spawn window + 3 tiles); which member a slot holds is the template's spare `filler` u16 (member + 1), so it's saved with the game. `HoennPangeaStreamUpdate` (one hook line in `OverworldBasic`, `src/overworld.c`) restreams when the camera's tile changes zone: it empties slots that aren't wanted (removing their objects with `RemoveObjectEvent`, **not `RemoveObjectEventByLocalIdAndMap`, which sets the template flag**, FLAG_DAY/NIGHT_POKEMON for a day/night member) and fills empty slots; the engine spawns them as they come into view. Day-only members take `FLAG_DAY_POKEMON`, night-only `FLAG_NIGHT_POKEMON` (HnS's own day/night objects' scheme); both hold slots. The generator stops if a zone and its neighbours need more slots than the pool, or a screen goes over budget (`check_screens.count_map` on all members at once; `check_screens.py` skips slot objects).
- **Test maps** (debug warp only): `Pangea_Test_hoenn` (Route 119's layout, 50 Pokémon in 5 zones, `"pool": 36` so it must stream) and `Pangea_TestB_hoenn` (Route 120's layout, one group per behaviour B). They have to stay: removing them would shift the number of every later map in the group.
- **Testing:** `tools/hoenn/emu/pangea_stream_test/` (README); `objectEventTemplates` is SaveBlock1 +5004, `pos` +4. Tile memory, not objects or palettes, is the tightest budget: 640 tiles is five 112-tile species sheets per screen.

## Behaviours A (2.2-08)

`src/hoenn_pangea_behaviour.c` (its header explains each behaviour), types in `include/hoenn_pangea.h` (shared by the stream and the behaviours). A member's `behaviour` in the vignettes file: the engine runs `idle`, `sleep`, `wander`, `swim`; the rest (`graze`, `follow`, `patrol`, `swim_laps`, `fly`, `chase`) get `MOVEMENT_TYPE_NONE` and are driven by `HoennPangeaBehaviourUpdate`, called right after the stream in the same frame hook: **one pass over the pool slots**, not a task per vignette (the game has 16 tasks), with per-slot `sWait`/`sStep` timers reset whenever the stream fills or empties a slot (`HoennPangeaBehaviourReset`). Steps are held movements given only once the last one has finished; nothing runs while `ArePlayerFieldControlsLocked()` or an object is frozen, so a script's `applymovement` on a member is never fought over.

- **A driven member's template follows its object**, so one that walks out of view is put away there and waits (members only move while out) instead of the engine respawning it at home; the stream puts it home when it refills the slot. Generator rules (its header lists them): `follow` needs a `"role": "leader"` and followers form a single file (each trails the one before; a follower in the leader's way steps aside); `chase` takes `"role": "target"`; `patrol`/`swim_laps` take a `path` whose points are in line and free (swim laps without one get a 2×2–4×3 ring of water), each walker starts on its own point and the path is rotated so all go the same way round, and **two walkers on a two-point path are refused** (they'd meet head on); `fly` needs two or more vignette `perches`. Data: `sPangeaVignettes_<map>` (areas), `sPangeaWaypoints_<map>` (paths and perches, shared copies merged).
- **Cost, measured** with a test-only profile build (`REG_VCOUNT` before and after the hook): 4–6 scanlines a frame on average and 24 at most of 228 on the test map's busiest screens; `FindObjects` builds a slot → object table once a frame, because looking objects up by local ID was most of the cost.
- **Long grass (Route 119's) hides a small Pokémon's whole sprite**, so biome maps keep walking vignettes off it.
- **Testing:** `tools/hoenn/emu/pangea_stream_test/behaviour_test.py` (each group watched 45 s; checks moves, areas, paths, single file, chase contact, perches); the start clock and `set_hour` 12 / 22 pick day or night.

## Behaviours B (2.2-09)

`src/hoenn_pangea_behaviour_b.c` (its header explains each one), dispatched from the `default:` of the switch in `HoennPangeaBehaviourUpdate` (`HoennPangeaBehaviourB`, same per-slot `wait`/`step`); the shared helpers are `HoennPangeaTryStep`/`StepToward`/`ObjectOfMember`/`Distance`/`DirectionToward` (`include/hoenn_pangea.h`).

- **pop** (Diglett): hides (`invisible`) and comes up again with dust, now and then on a next tile (`MoveObjectEventToMapCoords`). While it's under, you walk through it (`HoennPangeaPassesThrough`, one `#if IS_HNS` line in `GetObjectObjectCollidesWith`), and it stays under while anything stands on its tile; **splash** (water by default): jumps in place with a splash, a slow step within its range; **doze**: never moves, and talking to it gives no cry and doesn't turn it; **bounce**: jumps in place, every fourth a one-tile jump; **faceoff** and **play** take exactly two members, each the other's `partner` (Manhattan 2–3 apart and facing, circling now and then / chasing, hopping when next to it, dashing off); **ride**: a `"role": "carrier"` member (swim laps or patrol, listed before) carries it: `HoennPangeaRide` copies the carrier's tile, facing, template place and sprite position every frame (`y + 16` and a matching `y2` so it draws in front, lifted 7 px).
- **Tiles are claimed per frame** (`HoennPangeaClaimTile`, used by `TryStep` and bounce's jump): a step only moves `currentCoords` when the objects update later in the frame, so two members could otherwise walk onto one tile.
- **Lines:** a vignette's `"line"` in its JSON becomes `HoennSeek_Text_Pangea_<Map>_<KEY>` in the generated `data/scripts/hoenn_pangea_lines.inc` (wrapped like the hint texts) and the vignette row's last field; `HoennSeek_EventScript_PangeaSlot` runs `callnative HoennSeek_PangeaTalk` (turns the member to you, un-hides a popped one; `VAR_0x8004` FALSE = no cry; `VAR_RESULT` TRUE = a line in `data[0]`).
- **Testing:** `tools/hoenn/emu/pangea_stream_test/behaviour_b_test.py` (`invisible` is byte 1 bit 5 of an `ObjectEvent`); a rider can lag its carrier by a frame in a sample.

## Follower reactions (2.2-10, reworked in the 2.2 review)

`src/hoenn_pangea_reactions.c`; its header lists the eleven kinds, first match wins (Brock: every group interacts, with something special when your Pokémon belongs to the group or is a legend meeting itself): **SELF** (a legend and its own species) > **GROUP** (your follower's family is in the group) > **PAIR** (`sPairs`, 39 rows: rivals, partners, legends; base species, so forms count) > **LEGEND** > **ASLEEP** > **JOIN IN** > **WARY** > **BOLD** > **TYPE** > **WATCH** > **GENERIC**.

- **When:** `HoennPangeaReactionsUpdate` runs after the behaviours, every 8 frames while you stand still, for the nearest visible member within `REACT_DISTANCE` (3 tiles, Manhattan) of a vignette that hasn't reacted on this visit (a bit per vignette, `MAX_VIGNETTES` 64, cleared on every map load). GROUP looks at the whole species group in sight (`group` in each vignette row) and marks all of it.
- **"Standing still" is `gPlayerAvatar.tileTransitionState == T_NOT_MOVING`**: the player's held movement stays active while standing, so it's no test of moving.
- **It doesn't lock you**, except SELF, which plays as a short scene (`tLocked`). Any other reaction ends early once you move or a script locks controls; the behaviours pause while one runs (`HoennPangeaReactionBusy`).
- **While you surf or dive the follower is hidden (`IsFollowerVisible`)**, so the species comes from `GetFollowerInfo` and the emote shows over you (THE DEEP's groups react too).
- The emote is `FLDEFF_EMOTE`. `ObjectEventGetLocalIdAndMap` writes single bytes, so pass it u8 locals, never `&gFieldEffectArguments[n]`.
- **Testing:** `tools/hoenn/emu/pangea_stream_test/reaction_test.py` (PIKACHU for a pair, RAICHU at THE EDGE for the group, CELEBI at THE HEART for SELF, surfing on THE SHORE). `gHoennPangeaLastReaction` (vignette << 8 | kind) is for the test; a warp onto water reacts as you land, so reset it before the warp. A destroyed task keeps its `func`, so check `isActive` (+4) when scanning `gTasks`.

## Species groups (2.2-04)

`tools/hoenn/gen_hoenn_pangea_groups.py` (its header explains it) puts every species of `hoenn-docs/living-dex.md`'s scope (416) into exactly one group in one of 12 biomes and writes `data/hoenn/pangea/groups.json` (what the vignette parts read) and the review doc `hoenn-docs/2.2-groups.md`. Hand rules come first, in `data/hoenn/pangea/groups_rules.json` (splits, e.g. Eevee's evolutions to their biomes; joins, e.g. Zangoose + Seviper; biome and time overrides; legendary homes); every other family is placed by a vote of its wild tables (`WILD_WEIGHT`, as shares per table) and its types.

- **Groups mix families (Bryan's review):** whole families of the same biome and time are packed together (largest first, best type/habitat match, water-only never with land-only, day never with night), up to 5 species, 10 Pokémon and 576 sprite tiles (2.2-03's budget is 640); one family is at most 4 species; counts per stage are 3/2/1, trimmed to fit.
- **Legendaries and mythicals** (the species data's `isRestrictedLegendary`/`isSubLegendary`/`isMythical`) are always one Pokémon on their own (the Regis as their trio), as are 64x64 species and the rules' `solo` loners. A group is night only if every member is night-only. `--explain SPECIES` prints the vote.
- **To change a group, add a rule line, never edit `groups.json`**; group keys are stable once a vignette uses them. `regen_all.sh` runs it after `living_dex.py` (exit 1 if a species is missing or doubled).

## Unlock, entry and leaving (2.2-11)

`src/hoenn_pangea_lane_a.c` (its header explains it), scenes and texts in the 2.2-11 section of `hoenn_pangea_lane_a.inc`, flags lane A +0x02–0x05, call `HOENN_CALL_PANGEA_ELM` (160).

- **`specialvar VAR_RESULT, HoennPangeaUnlockState`** counts the five `HOENN_PANGEA_COND_*` (5 = open; `HoennPangeaUnlockMask` has a bit each): champion (`FLAG_SYS_GAME_CLEAR`, `FLAG_IS_KANTO_CHAMPION`, `FLAG_HOENN_STAMP_WALLACE`), the dex (every species in `sHoennDexScope`, the 416 national numbers **`living_dex.py --scope-header src/data/hoenn_pangea_dex_scope.h`** writes in `regen_all.sh`, caught), the three journal region pages complete, `TRAINER_RED_POSTOBC_HNS` fought, the three `FLAG_HOENN_HARD_BEAT_*`. `FLAG_HOENN_PANGEA_DEBUG_UNLOCK` (debug menu → Utilities → "H&S Pangea unlock") makes all five count.
- **Runs that limit catching (Dec 23)** skip the dex condition (`settings-and-releases.md`), and with no CELEBI in the party the shrine's own comes out and takes you (`VAR_0x8009` = 1 in the scene), but not before the GS BALL's trip to the past (`VAR_AZALEA_TOWN_STATE` 9). ELM and KURT have their own texts for it. On a ONE TYPE run that can't catch CELEBI, ILEX's OnTransition hides the GS BALL one, which would stand in front of the shrine for good. Once you've been to PANGEA, the dex and the journal never close it again.
- **No `journal.json` entry for Pangea:** "every entry found" is a condition, so one findable only inside would lock it out; instead the POKéGEAR journal has a fifth tab, PANGEA, once the final Red is beaten (`src/hoenn_journal_page.c`: rows from `HOENN_PANGEA_ROW_COND` 0x8000, the five conditions, then from `HOENN_PANGEA_ROW_BIOME` 0x8008 the twelve biomes after THE EDGE is visited; names, ticks and lines from `HoennPangeaJournal*`).
- **The way in:** `HoennSeek_EventScript_IlexShrine` calls `HoennSeek_EventScript_PangeaShrineCheck` first; with all five **and a CELEBI in your party** (`checkspecies`, any slot; without one the shrine says it's waiting for a CELEBI, unless the GS BALL is still to use, state 9: then the trip to the past comes first, `events-legendaries.md`) it steps you back, places HnS's own `LOCALID_ILEX_FOREST_CELEBI` on (32,37) (`setobjectxyperm` + `addobject` + `setobjectxy`; its flag's old state is kept in `VAR_0x8008` and put back, because debug saves have it clear and KURT shares it), circles you and `warpwhitefade`s to THE EDGE (41,62) with `FLAG_HOENN_PANGEA_ARRIVING`, which THE EDGE's OnTransition turns into an ON_FRAME landing (a warp lands you facing south, so it turns you to CELEBI). The first time is the long scene (`FLAG_HOENN_PANGEA_ENTERED`); later the shrine asks.
- **Leaving:** `LOCALID_PANGEA_EDGE_CELEBI` (42,62) on THE EDGE warps you back to the shrine (32,37). Fly (party menu and both region maps' R), Teleport, Dig and Escape Rope add `!IsPangeaMapSec(gMapHeader.regionMapSectionId)` at their own checks (`src/party_menu.c`, `src/fldeff_teleport.c`, `src/item_use.c`, `src/field_region_map.c`, `src/pokenav_region_map.c`), not in `Overworld_MapTypeAllowsTeleportAndFly`, which the phone uses. KURT's object (`AzaleaTown_KurtsHouse_hns`) runs `HoennSeek_EventScript_PangeaKurt` (a line at 4 or 5 of 5, then his own script). ELM's call waits until you haven't been yet and aren't in Pangea.
- **Testing:** the debug flag, then talk to the shrine from (32,37) facing up; the landing scene needs ~14 A presses; the PANGEA tab is L from TODAY.

## Your own CELEBI (2.2-40)

*Aidan, Dec 4, option A.* The shrine scene shows your own CELEBI coming out of its POKé BALL (`hidefollower` first; it borrows HnS's `LOCALID_ILEX_FOREST_CELEBI`).

- **In PANGEA a CELEBI in the party is your follower whatever leads** (`HoennPangeaCelebiFollowerOverride`, end of `src/hoenn_pangea_lane_a.c`, called from `HoennLaneAFollowerOverride` when the AMPHAROS isn't riding), so reactions and THE HEART's SELF reaction see CELEBI. Talking to it runs `HoennSeek_EventScript_PangeaFollowerCelebi` (go home?) through `HoennPangeaCelebiFollowerScript`, checked first in `HoennFollowerScript`.
- THE EDGE's CELEBI (`LOCALID_PANGEA_EDGE_CELEBI`) is only a fallback: THE EDGE's OnTransition hides it (`FLAG_HOENN_PANGEA_HIDE_EDGE_CELEBI`) when `specialvar HoennPangeaCelebiFollows` is TRUE (a CELEBI in the party and followers on: `B_FLAG_FOLLOWERS_DISABLED` and the challenge setting).
- **Testing:** rewrite a party slot's species to CELEBI (`prepass_run.py`'s `party_species`); the follower comes out after the first step.

## CLAUDE, the finale and the credits (2.2-30)

The scene and every line in `data/scripts/hoenn_pangea_claude.inc` (its own file), C at the end of `src/hoenn_pangea_lane_a.c`, flags lane A +0x06–0x09.

- **Sprite:** `tools/hoenn/install_claude_sprite.py` turns 2.2-06's `claude_c.png` into `graphics/hoenn/claude/claude_overworld.png`; `OBJ_EVENT_GFX_CLAUDE` (551) in `src/data/object_events/hoenn_claude*.h`. `MOVEMENT_TYPE_WALK_IN_PLACE_DOWN` plays frames 3/0/4/0, the bob and pulse.
- **A palette tag with `BLEND_IMMUNE_FLAG` (bit 15, `include/palette.h`) skips the night tint** (`UpdatePalettesWithTime`): `OBJ_EVENT_PAL_TAG_CLAUDE` is `0x11A0 | (1 << 15)`, so the light still glows at night. CLAUDE (`LOCALID_PANGEA_HEART_CLAUDE`) hovers at (28,23), in the middle of the double flower ring inside the standing stones; the replay wakes you at (27,23), beside it.
- **Credits:** `data/hoenn/credits.json` (its comment documents the format; `pairs` pages put two names to a line) → `tools/hoenn/gen_hoenn_credits.py` (in `regen_all.sh` after the Pangea generator; measures every line against the screen) → `src/data/hoenn_credits.h`. `src/credits_hns.c` reads pages through `CreditsPageCount()`/`CreditsLine()` (two small hooks; `PAGE_INTERVAL` follows the total, so the bike and Pokémon scenes stay spread out), which put `HoennCreditsPageCount()` pages first: all of Hoenn & Seek's while `sRollingFromHeart` is set, 0 otherwise, so HnS's own ending and the debug menu's credits are unchanged.
- **`special HoennPangeaRollCredits`** (`VAR_0x8004` = `HOENN_PANGEA_WAKE_SHRINE` or `_HEART`) sets the continue warp (`SetContinueGameWarp`, which has no header declaration, + `SetContinueGameWarpStatus`, as `GameClear` does), sets `FLAG_HOENN_PANGEA_CREDITS_SEEN` (and `FLAG_HOENN_PANGEA_WAKING` for the shrine), saves with `TrySavingData(SAVE_NORMAL)` and starts `CB2_StartCreditsSequence`; the script `waitstate`s forever. The credits end in a soft reset (which clears the EWRAM switch); Continue warps to the shrine (32,37), where one `call` in Ilex Forest's OnTransition and one ON_FRAME table line play the wake-up line.
- **Testing:** a full run takes ~35,000 frames; attach a flash file (`load X.sav` first), press A ~60 times from the greeting (don't screenshot the message boxes), then `load X.sav`, `wait 300`, `mash START 6 40`, `mash A 2 60` to Continue; event calls need a tile you can walk off (New Bark (12,12), not Route 29 (40,8)).

## ETHAN or LYRA at the shrine (2.2-39)

*2.2-39, Aidan, Dec 4*

After the credits you wake at the ILEX shrine, and the childhood friend finds you there. `HoennSeek_EventScript_PangeaWakeArm` (Ilex OnTransition) sets `FLAG_HOENN_HIDE_PANGEA_NEIGHBOR` (lane A +0x0A) and calls `HoennSeek_EventScript_NeighborSetGfx` (`OBJ_EVENT_GFX_VAR_E`: LYRA for a boy, ETHAN for a girl); after the wake line `HoennSeek_EventScript_PangeaNeighborFinds` shows `LOCALID_HOENN_ILEX_NEIGHBOR` (25,38), runs it east along row 38 (the only open way: the south path's cut tree is at (32,40)) to (31,37), plays the lines with `NeighborSpeaker`'s name box and walks it back off. MAY's old call about it is retired: `HOENN_CALL_PANGEA_MAY` (161) and `FLAG_HOENN_CALL_PANGEA_MAY` stay defined but unused; don't reuse them.

## Extras: wallpaper, daily shiny, the stare, TODAY rows (2.2-37)

*2.2-37, Bryan's Dec 1 "All sounds good!"*

**PANGEA box wallpaper:** the fifth in the HOENN set (`wallpapers.json`, append only), unlocked by `FLAG_HOENN_PANGEA_GATE_OPENED`; the heart's gate's one-time line calls `HoennSeek_EventScript_WallpaperNews`, which announces it.

- **Shiny of the day:** `gen_hoenn_pangea.py` lists each map's `sPangeaShinies_<map>` (members whose species nothing else on the same area shows at the same hours, so a shiny's own sheet replaces the normal one); `ShinyMemberToday` (`src/hoenn_pangea_stream.c`) hashes the day count and the map: one day in `SHINY_DAYS` (8) a biome has one, and `FillSlot` adds `OBJ_EVENT_MON_SHINY` to its template. Visual only (Pangea Pokémon don't battle).
- **The stare:** `HoennPangeaReactionsUpdate` keeps the follower facing (`ObjectEventTurn`) the nearest legendary or mythical member within `STARE_DISTANCE` (7) while you stand still and no new reaction is due.
- **TODAY rows:** `HoennPangeaJournalTodayRows` adds `HOENN_PANGEA_ROW_NIGHT` (0x8014, once THE EDGE is visited) and `HOENN_PANGEA_ROW_SHINY` (0x8015, `HoennPangeaShinyBiomeToday`: a visited biome with a shiny today) after TODAY's own entries; no tick.
- **Testing:** `tools/hoenn/emu/pangea_extras_test/` (`shiny_test.py` lists the shiny days and checks four, `stare_test.py`, `journal_wallpaper_test.py DAY`); an `ObjectEventTemplate`'s graphicsId is at +1 (packed), an `ObjectEvent`'s at +4, facing in the low nibble of +0x18.

## CELEBI's day and night (2.2-38)

*2.2-38, Brock's idea, Dec 1*

THE HEART's CELEBI (the vignette `CELEBI` in `heart.json`, out day and night, idle by the spring at (21,18), talk from (21,19)) asks to turn PANGEA's day into night or bring the day back. `HoennSeek_PangeaTalk` sets `VAR_0x8005` TRUE for it (`HoennPangeaIsTimeCelebi`), and the slot script jumps to `HoennSeek_EventScript_PangeaTimeCelebi` (`hoenn_pangea_lane_b.inc`). YES runs `special HoennPangeaFlipTime` and `warpsilent`s to your own tile behind a white fade, so the tint and the day/night groups change at once.

- **The flip is a Pangea-only hour, not a clock change:** `VAR_HOENN_PANGEA_TIME` (lane B var +0: `HOENN_PANGEA_TIME_REAL`/`DAY`/`NIGHT`) and `HoennPangeaForcedHour()` (13 or 22, only while `HoennInPangea()`), read by one `#if IS_HNS` hook in `UpdateTimeOfDay` (`src/overworld.c`, after the debug `sHoursOverride`), so the night tint, `FLAG_DAY_POKEMON`/`FLAG_NIGHT_POKEMON`, `gettimeofday` and the TODAY page all follow it, no daily or weekly reset runs, and it survives a save and Continue inside PANGEA. Flipping back to what the clock says clears the var; `HoennPangeaTimeOnMapLoad` (from `HoennPangeaOnMapLoad`) clears it on the first map outside PANGEA and works out the time of day again.
- **Testing:** `tools/hoenn/emu/pangea_extras_test/celebi_time_test.py` (1 PM and 10 PM, flip and back, then leaving for ILEX).

## Keeping Pokémon off the joins

`gen_hoenn_pangea.py` keeps every Pangea Pokémon off join triggers, the tiles a join lands you on and the tiles around them (`join_keep_clear`: areas cut back, wanderers' ranges shrunk, a perch there stops the run), so **a new join or a moved gap needs the generator re-run** (`regen_all.sh` does it after the joins).

- **Every join trigger needs `VAR_TEMP_0` at 0**, so no other script on a Pangea map may use it. The heart's gate triggers (SUNKEN RUINS (61,28–29)) use `VAR_TEMP_2`; the ruins' ON_TRANSITION and the opening set it to 1 once `FLAG_HOENN_PANGEA_GATE_OPENED`.
- **Testing:** `tools/hoenn/emu/pangea_stream_test/join_test.py` steps onto every `PangeaJoin_*` trigger from inside its map and checks the landing map and tile; `fixes_test.py EMU_DIR OUT` checks the pop, the reactions that don't lock and the gate.

## Coverage check and the full run (2.2-31, 32)

**`tools/hoenn/check_pangea_coverage.py`** (in `regen_all.sh` after the species groups) stops the run unless every in-scope species is in a PANGEA vignette, in its group's biome and at its group's time, every vignette has a line and a tile you can walk or surf up to (reached from the map's warps and join triggers).

- **`tools/hoenn/emu/pangea_stream_test/prepass_run.py OUT`** plays the whole of 2.2 without the debug unlock: each condition left out in turn, KURT's line, ELM's call, the shrine, every join walked (a BFS walker over the map's collision, elevation and Surf, re-planning when an object blocks), the gate shut and open, CLAUDE's scene pressed through unread, the credits to the title screen, Continue at the ILEX shrine, and ETHAN or LYRA finding you. The log is in `hoenn-docs/2.2-prepass.md`.
