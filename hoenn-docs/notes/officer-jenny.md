# OFFICER JENNY's cases

Read this before you touch OFFICER JENNY, ROCKET's return in CERULEAN and at the POWER PLANT, or a character who has to walk out of view.

There are three sisters, one per region, with five cases each. The design, case tables and texts are in `hoenn-docs/2.3-jenny.md`.

## The case engine (2.3 P11a)

*Aidan, Dec 4: three regional sisters, tied to the main story*

Every case is a row in `data/hoenn/jenny_cases.json` (its `_comment` documents every key) → `tools/hoenn/gen_hoenn_jenny.py` (in `regen_all.sh` before `gen_hoenn_ow_mons.py`) → `src/data/hoenn_jenny.h`, `data/scripts/hoenn_jenny_cases.inc` (texts and lead scripts) and her and the leads' objects in map.json (`LOCALID_HOENN_JENNY_<CASE>`, `…_LEAD_<CASE>`). Code: `src/hoenn_jenny.c` (its header explains it); her talk script, finale and call: `data/scripts/hoenn_jenny.inc`.

- **The generator deletes every map object whose local ID starts with `LOCALID_HOENN_JENNY` and isn't one of her cases.** A JENNY in another scene needs another name (`LOCALID_HOENN_HIDEOUT_JENNY`, LOOKER's arrest).
- **The tracker:** one var per region, `VAR_HOENN_JENNY_<REGION>` = cases solved × 4 + step (0 new, 1 briefed, 2 lead done). `VAR_HOENN_JENNY_CALLS` = calls rung, 4 bits a region. **Never reorder a region's cases**: the tracker counts them.
- **Where she is:** `HoennUpdateJenny()` (from `HoennUpdateLeaderWeekends`) sets every hide and lead flag on each map load. A case's `gate`, `waits` and `appears` are hint-engine conditions; `appears` keeps her out of its city until it holds (SENTRET: `VAR_NEWBARKTOWN_LABSTATE` ≥ 5).
- **Leads:** `talk`, `trainer` (lost = stays), `wild` (ran = stays) or `event` (an existing flag; if it was done before she asked, she says the `already` text, then takes the report). A lead's own `appears` gates its object too (PETREL only at night).
- **Texts:** `callnative HoennSeek_JennyText` + `.byte HOENN_JENNY_TEXT_*`, then `callstd`. Any text can have story variants (`[{"if": [...], "text": ...}, ..., {"text": fallback}]`): her move line, call and wait line know when AZALEA's WELL, GOLDENROD's RADIO TOWER or CERULEAN's part thief is already done.
- **Her call** (`HOENN_CALL_JENNY`) only rings near her new city (the city or a connected map; `call_near` lists them for a city indoors). One that's still waiting when she briefs you there is marked rung silently.
- **Rewards:** the first region finished gives the GROWLITHE DOLL (`DECOR_GROWLITHE_DOLL` 137; Aidan: a plush, not a Pokémon), the second a FIRE STONE, the third 3 RARE CANDY. No room = `HoennJennyFinaleOwed`, she keeps it.
- **Story NPCs mention a solved case** (`mentions`, one told flag each): a generated `HoennSeek_EventScript_JennyMention_<CASE>_<n>`, hooked by one `call` after the NPC's `faceplayer`; their own talk follows. JOHTO: ELM, KURT, the CIANWOOD pharmacist, the RADIO TOWER DIRECTOR, CLAIR. KANTO: LT. SURGE, the POWER PLANT manager, MISTY, ERIKA, MR. FUJI, BLUE.
- **A new case** is a row here and a journal row (found = tracker ≥ (n+1)×4, heard = n×4+1). A later case's journal row is heard as soon as the case before is solved, with a first step that says where she went.

## How she behaves

- **She's the officer in ELM's lab who asks SILVER's name** (Aidan, Dec 4).
- **Waiting lines are in-world (Bryan, Dec 13):** a wait or early call gives her own reason (tracking, asking around, watching), never "come back with N BADGES" or "beat the GYM first", though the gates still count them. In AZALEA she stands below the grunt blocking the GYM until the WELL is cleared.
- **Intros aren't meta (Bryan, Dec 5):** no sister explains the family; a later one introduces herself and says you probably met one of her sisters.
- **After a report she walks off until she's off screen**, and her GROWLITHE (the people's pet with her hide flag, at most 2 tiles away) follows a step behind: `special HoennJennyLeave`. `"leave"` in the JSON gives the direction to try first; with no open way both fade out.
- **ROCKET's takeover:** while `VAR_GOLDENROD_CITY_STATE` is 6–9 she's in GOLDENROD's street with an ARCANINE, facing HnS's grunt at (24,22) and a KOFFING (`LOCALID_HOENN_STANDOFF_*`, `FLAG_HOENN_JENNY_HIDE_STANDOFF`), not in her case city. `FLAG_HIDE_GOLDENROD_ROCKETS` alone can't tell the takeover (it's clear until your first GOLDENROD visit). `check_screens.py`'s `EXCLUSIVE` groups keep GOLDENROD's townspeople and the takeover apart.
- **An object on water can't be talked to from land**: pick her tiles on the land's elevation.

## Her sprites

*Dec 4, Bryan; artists' permission with credit, in `CREDITS.md`*

`OBJ_EVENT_GFX_OFFICER_JENNY` (554, palette tag 0x11A3, its own slot on screen; every region's `"gfx"`, the standoff and ELM's lab officer `LOCALID_COP`) and `TRAINER_PIC_FRONT_OFFICER_JENNY` (`Pic: Officer Jenny`; you battle her on her night patrol). `tools/hoenn/install_jenny_sprites.py` makes both from the artists' sheets in `hoenn-docs/2.3-mockups/jenny/` (its header says how). `peoples_pokemon.json` gives her a GROWLITHE like HnS's officer.

## KANTO's cases and the VIRIDIAN gauntlet (2.3 P11b)

Five cases in VERMILION, CERULEAN, CELADON, LAVENDER and VIRIDIAN.

- **A city can take `script` and `local_id`**: `local_id` turns an existing object into her (VERMILION's 2.0 officer) and `script` replaces her talk script. `HoennSeek_EventScript_JennyVermilion` keeps the SQUIRTLE hints while she waits; `…JennyViridian` asks YES/NO and runs the gauntlet (both in `data/scripts/hoenn_jenny_kanto.inc`).
- **Her trainers** are 8 slots in `LATE_TRAINERS` (PROTON, PETREL, then the gauntlet's grunt pair, single grunt, PROTON, PETREL and ARCHER). `HoennIsJennyTrainer` gives them the progress ladder, never below their own level.
- **No double battle with JENNY (Aidan, Dec 5):** ARCHER is a single while JENNY + ARCANINE and ARIANA + ARBOK fight as overworld objects. Singles have 5–6 Pokémon.
- **JENNY heals you between the gauntlet's fights** (Aidan, Dec 22; `HoennSeek_EventScript_GauntletHeal`), and the grunts, PROTON, PETREL and ARCHER are softer than their case teams. If you change those teams, fight them with `playtest_cap/` again (`t7`, `t8`, `t12`–`t14`).
- **The gauntlet's objects** come out of the GYM's side door at VIRIDIAN (43,14), hidden by `FLAG_HOENN_JENNY_HIDE_GAUNTLET_1..4` (set on every load). YES clears all six trainers' flags, so a loss restarts it.
- **Afterwards** she leads into K1 (GIOVANNI's safe, `stories-kanto.md`).

## Her POKéGEAR contact (Dec 11)

*Bryan: "so we can see where she is at and what to do"*

`MC_HEADER_JENNY` (`include/pokenav.h`), flag `FLAG_HOENN_JENNY_PHONE`, set once any case is solved. Two hooks in `src/pokenav_match_call_data.c` ask `src/hoenn_jenny.c`: `HoennJennyPhoneMapSec` (the contact list's location) and `HoennJennyPhoneMessage` (what she says).

- **Who answers:** the sister for the region you're in if she has cases left (unmet: "one of my sisters is posted in X"), else a met sister with a case open, else a finished one.
- **What she says** follows `HoennJennyState`: WAIT → the case's wait text, BRIEF → its call text, REMIND → "Any luck? I'm in X." + the remind text, REPORT → "come and tell me". Case texts fill a 216-pixel line, so they come after a "JENNY: Hello, {PLAYER}!" page.

## Testing her cases

- `tools/hoenn/emu/playtest23/`: `jenny_run.py` (Johto; sets every other call's flag so only hers rings), `jenny_kanto_run.py` (stages `all`, `3`, `5`), `jenny_hoenn_run.py`, `jenny_calls_run.py` (ROCKET already beaten), `jenny_early_run.py [johto|kanto|hoenn|all]` (every case with the world ahead of her), `jenny_azalea_run.py`, `jenny_phone_run.py` (8 states).
- Gates are var pokes (`VAR_AZALEA_TOWN_STATE` 5, `VAR_GOLDENROD_CITY_STATE` 6/10).

## Her night patrol (2.3 P11d)

*Bryan, Dec 4: at night she walks a beat and battles you once "to stay sharp"; Aidan, Dec 24: build this, drop the daily routines*

`src/hoenn_jenny_patrol.c` (its header explains the walking), scripts and texts in `data/scripts/hoenn_jenny_patrol.inc`. Each city's `beat` in `jenny_cases.json` is a loop of corners that starts at her post; the file's `_comment` has the keys.

- **At night** she walks the loop with her GROWLITHE on the tile behind her, and stops at the post when morning comes. Out of your view she keeps walking as a template and comes back in at the screen's edge.
- **She waits** for you, for a passer-by, and for a GROWLITHE cut off from her. A test that leaves the player (or the Pokémon following them) on the beat sees her stand still: that's right.
- **She stands at her post instead** while LOOKER is with her, while a grunt blocks AZALEA's GYM, while PETREL is out in CELADON and while VIRIDIAN's gauntlet is open (`beat_if`, `beat_quiet`). During ROCKET's takeover she's at the standoff.
- **Case talk comes first.** Her wait, remind and all-done talks end in the offer; a briefing or a report doesn't. A NO costs nothing. A win or a loss uses up the night, per sister (`FLAG_HOENN_DAILY_JENNY_SPAR`, in `sNightlyFlags`).
- **Teams:** VALERIE_2/3/4 (JOHTO: under 3 badges, under 8, all 8), SAWYER_2 (KANTO), SAWYER_3 (HOENN), on the ladder SILVER uses. No tag battles: she has no back sprite.
- **`callnative HoennSeek_JennyHalt` goes before `lock`** in any script on her or her GROWLITHE, or it freezes them between two tiles.
- **`gen_hoenn_jenny.py` checks a beat:** no walls, doors, triggers or other people's tiles, one elevation, and no turning straight back where a GROWLITHE is behind her. `check_screens.py` counts her at every tile of it, so a long beat in a full city fails there: shorten it.
- **Told by** three POKéMON CENTER people (CHERRYGROVE, VERMILION, OLDALE), her call after dark (`HOENN_CALL_JENNY_PATROL`), her phone page and the journal row JENNY_PATROL, found once all three sisters are beaten.
- **Test:** `playtest23/jenny_patrol_run.py [beats|post|talk|battle|lose|save|phone|hints|leave]`.

## HOENN's sister (2.3 P11c)

*Bryan, Dec 5: a different JENNY, low stakes*

The youngest sister on her first posting; every case is a POKéMON, never a villain. Gates count Hoenn BADGES (`stamps_min`).

| Case | City | Badges | Lead | Reward |
|---|---|---|---|---|
| ZIGZAGOON | OLDALE (7,11) | none | talk to a PICKUP ZIGZAGOON, ROUTE 101 (17,10) | NUGGET |
| SANDCASTLES | DEWFORD (5,12) | 2 | talk to BRAWLY's MAKUHITA, ROUTE 106's beach (57,12), off ELLIOT's sight line | SHELL BELL |
| SHOPLIFTER | MAUVILLE (25,15), by the MART | 3 | wild KECLEON Lv 48, ROUTE 118 (4,8) | 3 MAX POTION |
| BAD_LUCK | FORTREE (8,8) | 5 | event: ROUTE 120's ABSOL ridge (`FLAG_HOENN_ABSOL_WOKEN`) | SCOPE LENS |
| SNORING | PACIFIDLOG (10,17), the PC raft | 7 | event: the atoll WAILORD woken (`FLAG_HOENN_WAILORD_MOVED`) | the region finale |

- **Mentions:** PROF. BIRCH, BRAWLY, WATTSON, WINONA (one `call` at the top of each leader's script, before its `trainerbattle_single`) and PACIFIDLOG's south-raft girl.
- **Testing:** talk to her in PACIFIDLOG from the raft at (11,17). Poke `FLAG_HOENN_RECEIVED_MUDKIP` before testing BIRCH's line, or his MUDKIP gift runs.

## CERULEAN rework (Dec 11)

*Dec 11, Aidan; `2.3-jenny.md`, "CERULEAN rework"*

The POWER PLANT chapter now has a reason (ARCHER's remnants cut the MAGNET TRAIN so JOHTO's police can't follow; PROTON, out of uniform, lured MISTY to the cape so the grunt could hide the part in her empty GYM). Scripts and texts in `data/scripts/hoenn_cerulean_rocket.inc`; one-line hooks in HnS's CERULEAN, GYM, ROUTE 9 POKéMON CENTER, POWER PLANT entrance and ROUTE 25 scripts. The POWER PLANT entrance has an ON_TRANSITION that sets `FLAG_TEMP_1` (hides JENNY, `LOCALID_HOENN_POWERPLANT_JENNY`) or `FLAG_TEMP_2` (hides the officer) by `VAR_HOENN_JENNY_KANTO`; the trigger scene branches on `FLAG_TEMP_1`.

- The case's lead PROTON stands at ROUTE 24 (9,13), west of NUGGET BRIDGE (Aidan: the cape had too much on it).
- **Test:** `tools/hoenn/emu/playtest23/cerulean_rocket_run.py ROM ELF BASE.ss OUT [vermilion gym plant cape lookout engineers misty solo exec]`.

## Leads and Pokémon walk off screen (Dec 14)

*Dec 14, Aidan; `hoenn-docs/polish-playthrough.md`*

**JENNY's case leads walk off** (`HoennJennyLeadLeave`, `src/hoenn_jenny.c`): a lead may name `"leave"` in `jenny_cases.json`; otherwise a search finds any open way off screen; wild leads and a lead with no way still fade.

- **Round 2 (Aidan: KANTO and HOENN):** `JennySearchWayOff` keeps to the case's `leave` side first (the SENTRET goes south to CHERRYGROVE); every `already` line says what JENNY came about before asking; CINNABAR's squatter WEEZING and RUSTURF's WHISMUR walk off screen.
- **A Pokémon or person that leaves in view walks until it's off screen** (about 8 tiles across or 6 down), around the player's tile, before `removeobject`.
