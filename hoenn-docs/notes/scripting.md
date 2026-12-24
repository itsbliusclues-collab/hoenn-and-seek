# Event scripts: engine facts and helpers

Read this before you write or change an event script, or C code that moves objects, warps the player or starts a battle.

The first part lists helpers that already exist. The second lists engine behaviour that has cost us time. Each fact was found in the emulator, and the part it came from is in brackets.

Hoenn & Seek's scripts are `data/scripts/hoenn_*.inc`, its specials are at the end of `data/specials.inc`, and their code is in `src/hoenn_*.c`.

## Helpers you can reuse

| You need | Use |
|---|---|
| A wild battle in HOENN | `setvar VAR_0x8004, SPECIES_X`, `special HoennSetupScaledWildBattle` (gym-ace level − 8, so 60–70), then `dowildbattle` |
| A wild battle in JOHTO or KANTO | `special HoennSetupProgressWildBattle` (species `VAR_0x8004`, lowest level `VAR_0x8005`): your progress level − 5 [29] |
| A special move, IVs, a held item | after either of those: `special HoennTuneWildMon` with `VAR_0x8005` a move (first empty slot, else slot 4), `VAR_0x8006` TRUE for 31 IVs or `HOENN_TUNE_IV_HP`, `VAR_0x8007` an item [20, 22b] |
| Female, hidden ability, shiny, another slot | `special HoennTuneWildMonSlot`: the same, plus slot `VAR_0x8008` and bits `VAR_0x8009` = `HOENN_TUNE_FEMALE` / `_HIDDEN_ABILITY` / `_SHINY` [21, 23] |
| A wild double | see "Battles" below; `special HoennSetupScaledWildDouble` (`VAR_0x8004`/`0x8005`) [21] |
| A battle inside a SAFARI game | `special HoennStartScriptedSafariBattle` + `waitstate` (no battles with your own Pokémon there, Bryan) [30b] |
| A one-time encounter that comes back after a knockout | `setvar VAR_0x8004, FLAG_HOENN_RESPAWN_<NAME>` + `special HoennRespawnBattleEnded` right after the battle (`wild-pokemon.md`) [2.3 P16] |
| Today's weekday, a night's weekday, special weather | `HoennIsItWeekday`, `HoennIsItNightWeekday`, `HoennIsSpecialWeatherHere` (`time-and-weather.md`) |
| Is it night? | `specialvar VAR_RESULT, HoennStoryIsNight`, or `gettimeofday` (answers in `VAR_0x8000`) |
| Is species X in the party? | `checkspecies SPECIES_X` (any slot, eggs don't count); `HoennFindPartySpecies` gives the slot, or `PARTY_SIZE` |
| Is species X leading? | `setvar VAR_0x8004, SPECIES_X` + `specialvar VAR_RESULT, HoennLeadIsSpecies`: the first non-egg Pokémon with HP left. Forms are their own species |
| The lead's friendship | `specialvar VAR_RESULT, GetLeadMonFriendshipScore`; `FRIENDSHIP_MAX` (6) means 255 |
| Max friendship on a gift | `special HoennMaxFriendshipOfGift` right after `givemon` (party or PC) [16] |
| A gift with its hidden ability | `givemon SPECIES_RALTS, 5, abilityNum=2` (keyword arguments skip item, ball and nature) [18] |
| A shiny egg | `specialvar VAR_RESULT, HoennGiveShinyEgg` (species `VAR_0x8004`) [16b] |
| The follower's name | `specialvar VAR_RESULT, HoennBufferFollower`: TRUE if one follows; nickname in STR_VAR_1, species in STR_VAR_2 [13] |
| Is the player running or biking? | `specialvar VAR_RESULT, HoennPlayerIsRushing`, **before `lockall`**: locking stops the player and clears the dash flag [18] |
| A camera pan and back | `HoennSeek_EventScript_StarterPanTo` (target `VAR_0x8008`/`0x8009`) and `…StarterPanBack` (`hoenn_starters.inc`; they keep your tile in `VAR_0x800A`/`0x800B`) [17r] |
| Someone leaves | `VAR_0x8004` = who, `VAR_0x8005` = `HOENN_LEAVE_WALK`, `_RUN`, `_FLY` (over the trees) or `_FLOAT`, `closemessage`, then `call HoennSeek_EventScript_LeaveOffScreen` (`hoenn_leave.inc`): it finds the way off screen, waits and removes them, or fades them if they're walled in. `special HoennJennyLeave` for JENNY and her GROWLITHE [Dec 22 event review] |
| Follow a light or a Pokémon through a map | a path in `data/hoenn/light_paths.json` (`events-hidden-places.md`, night dive A) [25a, 32, H44] |
| An object flashes white and becomes another | `special HoennFlashObjectWhite` (local ID `VAR_0x8004`, flashes `VAR_0x8005`) + `waitstate` [K5] |
| Redraw the map in place | behind a fade: set metatiles, `addobject`, `special DrawWholeMapView`. `special HoennDebugReloadMap` reloads the map but ends the script (it works in release builds) [K16, K34] |
| Step an opponent's level with progress | `HoennScaledAce(ladder)` (`trainers-and-levels.md`) |
| A tag battle with a partner | `SavePlayerParty`, `ChooseHalfPartyForBattle` (its cursor starts on CANCEL the first time, on your first Pokémon after that), `multi_2_vs_2` with a `PARTNER_*`; copy the EEVEE brothers' script [K17] |
| Does ROCKET hold GOLDENROD? | `specialvar VAR_RESULT, HoennGoldenrodTakeoverForScript` (below) |
| A name box, or none | `setspeaker`, `callnative HoennSeek_NoAutoSpeaker` (`text-and-hints.md`) |

## Commands and vars

- **Flag commands don't take vars.** `setflag VAR_0x8001` sets a special flag, not the flag whose number is in the var. Shared scripts need a tail per flag [25b].
- **`goto_if_le VAR_A, VAR_B` can't take a Hoenn var as the second value**: the compare macro only treats IDs in HnS's var range as vars, so a 0x71xx var is read as a number. Copy it into a `VAR_0x800x` first, or compare in C [H56].
- **`#if` switches in `.inc` files must be `1` or `0`.** The assembler's preprocessor doesn't know TRUE, so `#if !TRUE` is true [K29].
- **`specialvar` stores the function's return value**, so on a function that sets `VAR_RESULT` itself (`HasEnoughMonsForDoubleBattle`) use plain `special` [H25].
- **`gettimeofday` answers in `VAR_0x8000`**, not `VAR_RESULT` [28].
- **`dynmultichoice` returns `MULTI_B_PRESSED` on B** [19]. **Dynamic menus free every entry's name when they close**, so anything pushed with `MultichoiceDynamic_PushElement` must be an `Alloc`ed copy, never a pointer into ROM (that hung the game) [14a].
- **A negative coordinate goes through a var**: a literal above 0x4000 is read as a var ID [35b].
- **`seteventmon` uses `VAR_0x8004`–`0x8006`**, so keep your own state elsewhere (the bird roosts use `0x8009`) [34a]. `FaceOriginalDirection` reads `VAR_0x8008` [H45].
- **`LOCALID_*` names are global**: the same name on two maps is a redefinition [27b]. Never use a numeric local ID: generators move objects down the list.
- **`trainerbattle` takes a constant**, so one script for several trainers needs a stub each. Clear the trainer flag first to make a battle repeatable.
- **`Special_ViewWallClock` ends the script** (it returns with `CB2_ReturnToField`); so do `warp` and a map reload. Nothing after them runs.
- **Silent failures:** `giveitem` with a full pocket and `givedecoration` with no room print nothing. Check `VAR_RESULT` and say it in the script.
- **Two rewards at once:** a `checkitemspace` for each counts the pocket's last free slot twice, so the second item is lost. Use `HoennSeek_EventScript_TeamsRoomForTwo` (`hoenn_stories_teams.inc`), and test with exactly one free slot.
- **A menu that leaves the map undoes `lock`:** after `ChoosePartyMon` people walk again, so `lock` and `faceplayer` before you go on talking (the DEWFORD derby, Dec 24).
- **`trainerbattle_earlyrival` with `RIVAL_BATTLE_HEAL_AFTER`** is the way to a trainer battle you can lose without a white-out. `RIVAL_BATTLE_TUTORIAL` is two bits and `HEAL_AFTER` is one of them: test for both (`src/battle_setup.c`), or the battle becomes the lab tutorial (weak AI, the opponent flees at your 20% HP). NUZLOCKE leaves the fainted alone after it (`HoennFaintedAreHealedAfter`), so the script has to heal them (Dec 24).
- **`waitfieldeffect` hangs** on `FLDEFF_SAND_HOLE` (it loops forever; use `FLDEFF_DUST`) [24a] and on Emerald's Hall of Fame record effect (HnS removes `FLDEFF_HALL_OF_FAME_RECORD_FRLG`) [13b].

## Messages

- **A message must stay under 1,000 bytes after expansion** (`gStringVar4`; toned vowels are 2 bytes). Longer ones overflow into STR_VAR_1–3 or show a blank box. Split them into parts, as RYAN's rants do [2.1-30].
- **Never `msgbox gStringVar4`**: `message` expands into it. A native that builds a text leaves its pointer in `ctx->data[0]`, then the script runs `callstd MSGBOX_…` [7].
- **Dynamic text in a Pokémon talk** is two boxes, a cry and a description (`overworld-pokemon.md`).
- **Braille:** `braillemessage` with `brailleformat 0, 0, 0, 0, 0, 0` + `.braille "…$"`, then `waitbuttonpress` + `closebraillemessage` [27a].

## Fades, warps and map loads

- **A fade that comes back on the same map must be `fadescreenswapbuffers`.** A plain `fadescreen FADE_TO_*` copies the tinted palettes back as the map's own, so the fade in applies the night tint twice and the map stays too dark until you leave. Plain `fadescreen` is fine before a warp. To check a change, search `data/scripts/hoenn_*.inc` and the maps' `scripts.inc` for fade pairs on outdoor maps [2.1 playtest, Dec 13].
- **To re-run a map's OnTransition where you stand**, `warpsilent` to your own tile (vars) behind a white fade [24b].
- **Order on a map load:** object templates are loaded, then the `HoennUpdate…` functions set their flags (`HoennUpdateLeaderWeekends` calls them all), then the map's own OnTransition runs, then objects spawn. So C can still move a template (`SetObjEventTemplateCoords`), but an OnTransition that sets the same flag wins [2.1-20, H38, H66].
- **Continuing a save restores its objects as saved** (`CB2_ContinueSavedGame` runs none of that), so after a day passes, people stand where they were until the next map load, like HnS's own day and night objects [2.1-36].
- **Connected maps keep `FLAG_TEMP_n`** until a real warp [Safari rework].
- **Warps take s16 coordinates** since Dec 9, so x or y above 127 works.
- **A warp tile drawn by ON_LOAD only works while it's drawn**, because the metatile's behaviour is what warps (the Onix's holes, the sanctum's ladder) [28, 29].
- **Door warps:** a non-animated door (behaviour 0x60) must be walkable, an animated one blocked. The Regi doors and the Sealed Chamber's hole are arrow warps: step on, then press the arrow's direction [P4, 37].

## Objects

- **`removeobject` sets the object's own flag.** Use `clearflag` before `addobject`, or it won't respawn once the camera pans away and back [26b].
- **While a camera object exists, `getplayerxy` returns the camera's tile** (it reads `gSaveBlock1Ptr->pos`). Save the player's tile before `SpawnCameraObject`, and walk the camera back before `RemoveCameraObject`, or the view keeps the offset and the map draws in the wrong places. The pan helpers do both [17r].
- **Objects walk through the player during scripted movement.** Check every tile the player can stand on against the path, or step the player aside first [24a].
- **An object in water has the water's elevation**, so it can't be talked to from land. Put it on the shore, or talk from the water [15b]. On an elevation-0 rock, give the template elevation 4 so it draws above the rock; you can still talk to it from the water [32].
- **`OBJ_EVENT_GFX_SIGN` never spawns in HnS.** Use `OBJ_EVENT_GFX_MOVING_BOX`, or a sign bg event [K6, H56].
- **`MOVEMENT_TYPE_INVISIBLE` hides the object again** whenever its movement restarts; change the movement type when it's revealed [H54].
- **A full map can borrow a template:** rewrite another object's graphics in the RAM copy (`gSaveBlock1Ptr->objectEventTemplates`) before it spawns; the next map load restores it (LUGIA's cameo, the VOLBEAT show) [34b, H43].
- **Objects without a template** (local IDs from 0xF0) need their talk script from the hook in `GetObjectEventScriptPointerByLocalIdAndMap`, or a talk reads a NULL template. `SpawnSpecialObjectEventParameterized` takes coordinates with `MAP_OFFSET` added [2.1-09, 2.3 P17].
- **HnS's NPC sprites each bring a palette.** On a busy map use Emerald sprites on the shared NPC palettes [K31]. A palette tag with `BLEND_IMMUNE_FLAG` skips the night tint [2.2-30].
- **map.json flags can't be `FLAG + n`**; each needs its own name [H54].
- **In C:** the player's held movement stays active while standing, so test `gPlayerAvatar.tileTransitionState == T_NOT_MOVING`. A destroyed task keeps its `func`, so check `isActive`. `ObjectEventGetLocalIdAndMap` writes single bytes: pass u8 locals [2.2-10].

## Triggers

- **Coord triggers don't fire when you land from Surf** (the next step does) **or while you slide on ice.** Put them on every tile next to the landing tiles; make ice puzzles talk-based or use ON_FRAME [21, 26b].
- **They match elevation** (or 0): give each trigger its tile's elevation [35a].
- **Only the first of two triggers on a tile runs.** `check_stacking.py` finds these.
- **Ice:** sliding onto a non-ice tile stops you, sliding onto a ladder warps you, and when an object that stopped you disappears you slide on [26a, 26b, 31a].
- **Keep people off the tile a ledge jump lands on** (BLACKTHORN's JENNY stood under the (20,40) ledge).
- **From the trigger tile, the scene's objects must be on screen** (about 9 tiles across, 7 down) and at the distance the scripted walk expects [23, Dec 13].
- **Trainer sight runs the object's script as a dry run.** A script that reaches anything but a `trainerbattle` makes the person walk up and run it: that's how walk-ups without a battle work (`TRAINER_TYPE_NORMAL`, a sight, a normal script). `goto_if_not_defeated` works in a dry run [14, 17r, 2.1-16].

## Followers

- **A scripted follower replaces your own.** `HoennFollowerOverride` (`src/hoenn_lane_b.c`, hooked into `GetFollowerInfo`) reports another species while a flag is set, and `HoennFollowerScript` swaps its talk script. The KANGASKHAN baby, the AMPHAROS, the JYNX, STEVEN's ARON and your CELEBI in PANGEA use it. Run `updatefollowingmon` after changing the flag [30a, 32, K25, H63, 2.2-40].
- **NPC followers are off in this save layout**, so people only "follow" by a flag and reappear at the next spot [H28].
- **`applymovement` on anyone else, the camera too, puts your follower back in its ball.** `setflag FLAG_SAFE_FOLLOWER_MOVEMENT` first if it should stay out; `end` clears it [starter families].
- `FLAG_TEMP_HIDE_FOLLOWER` hides the follower while a scene needs its sprite memory [27b]. HnS only lets Pokémon up to 32×32 follow you indoors.

## Battles

- **Wild doubles:** `setwildbattle A, 1, ITEM_NONE, B, 1, ITEM_NONE` (only that makes `dowildbattle` start a double), then `special HoennSetupScaledWildDouble`, and **a single `setwildbattle` afterwards**, or every later scripted wild battle is a double [21].
- **Wild held items are rolled at battle start** for any wild Pokémon without one. If a species' item mustn't drop, give it another [25b].
- **`trainerbattle_two_trainers` doubles are 3 a side**, the engine's limit [2.3 P11b].
- **An uncatchable Pokémon** needs `FLAG_NO_WILD_CATCHING`; clear it after the battle.
- **A new one-time Pokémon** also goes into the living dex and respawn lists (`wild-pokemon.md`).

## ROCKET's takeover of GOLDENROD

- **`HoennGoldenrodTakeover()`** (`src/hoenn_fan_chains.c`, `specialvar HoennGoldenrodTakeoverForScript`) is ROCKET's takeover (`VAR_GOLDENROD_CITY_STATE` 6–9): GOLDENROD's market is called off and WHITNEY's radio step waits in the BARN while it's on.
- **New content placed in GOLDENROD or the RADIO TOWER should check it.**
