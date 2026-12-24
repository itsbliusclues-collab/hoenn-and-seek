# HS2 (Hoenn & Seek): notes for every Claude session

**The game is called HS2** since Dec 23 (Brock): "HS squared", for Heart & Soul + Hoenn & Seek. Players see HS2 (patches, credits, release notes, the guides) and the title screen spells both names out. Hoenn & Seek is still the name of what we add, so the repo, `hoenn-*` files and code comments keep it.

A fork of Pokémon Heart & Soul (HnS) 2.0.6, which is built on pokeemerald-expansion 1.15.2. It adds Hoenn as an open region after Emerald's story, new events all over Johto and Kanto, and PANGEA for the endgame. It's Bryan's hobby project. Bryan, Aidan and Brock each work on it with their own Claude accounts, and **those accounts share only this repo**: a decision that stays in a chat is lost to everyone else.

This file loads in full at the start of every session, on every account, so it holds only what every session needs. Everything else is in `hoenn-docs/notes/`, one file per topic.

## Read the notes for your task first

All in `hoenn-docs/notes/`. Nearly every change needs some of these:

| You're about to | Read |
|---|---|
| write or change a script, or C that moves objects, warps the player or starts a battle | `scripting.md` (ready-made helpers, and what the engine does that you wouldn't expect) |
| add a flag, var, trainer, map number or save field | `ids-and-saves.md` |
| add or change a map, object, sign, trigger or warp | `maps.md` |
| write anything a player reads | `text-and-hints.md` (style, hint lines, rumors, radio, name cards, conditions) |
| add an event of any size | `journal.md` and `phone-and-vs-seeker.md`: it needs an entry and a call or line |
| test in the emulator | `testing.md` |

And by topic:

| Topic | Read |
|---|---|
| Wild tables, weather tables, swarms, the living dex, one-time and roaming Pokémon, the Safaris, which species exist | `wild-pokemon.md` |
| Pokémon on the map: scenery, pets, leaders' partners, what they say, how much a screen can hold | `overworld-pokemon.md` |
| Weekdays, nights, lit windows and lamps, weekly resets, special weather days, festivals | `time-and-weather.md` |
| Trainer teams, level scaling, level caps, gyms, the League, elites, RED | `trainers-and-levels.md` |
| Battle backgrounds | `battle-backgrounds.md` |
| Where leaders go on weekends, gym guides, the seven weekend chains | `leaders-weekends.md` |
| SILVER, ETHAN and LYRA, BRIDGETTE, AIDAN, BROCK, ANAMARIA, DAN, RYAN | `characters.md` |
| The SINNOH visitors: leaders and ELITE FOUR on their days off, CYNTHIA, BARRY, PROF. ROWAN, LOOKER and the rest | `sinnoh-visitors.md` |
| OFFICER JENNY's cases, CERULEAN's ROCKET chapter | `officer-jenny.md` |
| Opened buildings, room interiors, door fronts, leaders' rooms | `buildings-and-gyms.md` |
| Hoenn after Emerald: what's shown or hidden, AQUA and MAGMA, arrival, ferry, cruise, Tidal Strait, contests | `hoenn-world.md` |
| Secret bases, entrances, decorations | `secret-bases.md` |
| HMs, TMs, Mom's gifts, berries, hidden items, the IV, EV and move services, box wallpapers | `items-and-services.md` |
| Starter scenes, the Squirtle Squad, the smaller species events | `events-starters-and-species.md` |
| Hidden places and long chains: ABSOL, METEOR FALLS, the desert song, night dives, the ice chamber, the UNOWN cipher, the stampede and more | `events-hidden-places.md` |
| Legendary and mythical Pokémon | `events-legendaries.md` |
| The stolen ORBS: BLAZE and RIPTIDE, MAGMA's dig, the sunken shrine, SEAFOAM's storm; RAYQUAZA's story; the MANAPHY temple | `orbs-story.md` |
| 2.3's story lines, K1–K34 and H24–H68 | `stories-kanto.md`, `stories-hoenn.md` |
| Hoenn's sea stories, H10–H17: MR. BRINEY and his boat, CAPT. STERN, the rafts, the fishing derby | `stories-sea.md` |
| 2.3's story lines, K1–K34 and H18–H68 | `stories-kanto.md`, `stories-hoenn.md` |
| Errands, in-game trades, GREEN | `errands-trades-green.md` |
| PANGEA: unlock, streaming, behaviours, reactions, CELEBI, the finale | `pangea-systems.md` |
| PANGEA's twelve maps, their joins and vignettes | `pangea-maps.md` |
| Challenge settings, runs that limit catching, SPEED UP, playtest switches, releases | `settings-and-releases.md` |
| The visual guidebook (route, maps, Oak's Challenge) and its generator | `guidebook.md` |

Section headings carry the part they came from ("2.0 part 24a", "2.3 P11a", "K5"), which is also how code comments and commits name things: `grep -rn "part 24a" hoenn-docs/notes`. Plans, logs and generated lists are catalogued in `hoenn-docs/README.md`.

## How the repo is laid out

One tree builds three games: Emerald, FireRed/LeafGreen and HnS. C code switches on `IS_HNS` at build time, and each map's and layout's `game_version` decides which builds it's in. In map names, `<Name>_hns` is HnS's (Johto, Kanto and beyond), a plain Emerald name (`SlateportCity`) is Hoenn's, `<Name>_hoenn` is one of our own, and `_Frlg` copies aren't built.

| Where | What |
|---|---|
| `data/hoenn/*.json` | the content, edited by hand (plus lock files such as `errand_flags.json`, which aren't) |
| `tools/hoenn/` | generators (`gen_*.py`), checks (`check_*.py`, `*_audit.py`), `regen_all.sh`, the emulator harness (`emu/`) |
| `data/scripts/hoenn_*.inc` | event scripts and their texts |
| `src/hoenn_*.c`, `src/data/hoenn_*.h` | code, and tables (mostly generated) |
| `include/constants/hoenn_*.h` | flags, vars and other IDs |
| `data/maps/<Map>/map.json` | objects, warps, triggers. Generators write here too, so an object they own goes back to where their JSON says |
| `hoenn-docs/` | notes, plans, logs and generated lists |

## Where things stand (Dec 23, 2026)

- **Content left to build (Bryan, Dec 23): Aidan's Claude is taking it.** `hoenn-docs/last-content-plan.md` has the order, who has what, and the flags and vars each part may use: read it before you start one. It's what these lists in `hoenn-docs/` give as left: `2.3-plan.md` (P3's rooms, P11's routines and night patrol), `2.3-stories/README.md` (H1–H23 and H69–H76), `2.3-dec9-plan.md` (sections 1, 2, 3 and 5). What Bryan shelved there stays shelved. Everything else is finished: don't start anything new unless Bryan, Aidan or Brock asks. Bryan's final playtest comes next.
- **Content left to build (Bryan, Dec 23): Aidan's Claude is taking it.** It's what these lists in `hoenn-docs/` give as left: `2.3-plan.md` (P3's rooms, P11's routines and night patrol), `2.3-stories/README.md` (H1–H23 and H69–H76), `2.3-dec9-plan.md` (sections 2 to 5). What Bryan shelved there stays shelved. Everything else is finished: don't start anything new unless Bryan, Aidan or Brock asks. Bryan's final playtest comes next.
- **Content left to build (Bryan, Dec 23): Aidan's Claude is taking it.** It's what these lists in `hoenn-docs/` give as left: `2.3-plan.md` (P11's routines and night patrol), `2.3-stories/README.md` (H1–H23 and H69–H76), `2.3-dec9-plan.md` (sections 1 to 5). What Bryan shelved there stays shelved. Everything else is finished: don't start anything new unless Bryan, Aidan or Brock asks. Bryan's final playtest comes next.
- **Content left to build (Bryan, Dec 23): Aidan's Claude is taking it.** It's what these lists in `hoenn-docs/` give as left: `2.3-plan.md` (P3's rooms, P11's routines and night patrol), `2.3-stories/README.md` (H1–H9, H18–H23 and H69–H76), `2.3-dec9-plan.md` (sections 1 to 5). What Bryan shelved there stays shelved. Everything else is finished: don't start anything new unless Bryan, Aidan or Brock asks. Bryan's final playtest comes next.
- **Content left to build (Bryan, Dec 23): Aidan's Claude is taking it.** It's what these lists in `hoenn-docs/` give as left: `2.3-plan.md` (P3's rooms, P11's routines and night patrol), `2.3-stories/README.md` (H1–H17 and H69–H76), `2.3-dec9-plan.md` (sections 1 to 5). What Bryan shelved there stays shelved. Everything else is finished: don't start anything new unless Bryan, Aidan or Brock asks. Bryan's final playtest comes next.
- **Content left to build (Bryan, Dec 23): Aidan's Claude is taking it.** It's what these lists in `hoenn-docs/` give as left: `2.3-plan.md` (P3's rooms, P11's routines and night patrol), `2.3-stories/README.md` (H1–H23, H69 and H76), `2.3-dec9-plan.md` (sections 1 to 5). What Bryan shelved there stays shelved. Everything else is finished: don't start anything new unless Bryan, Aidan or Brock asks. Bryan's final playtest comes next.
- **`hoenn` is the only branch to build on.** 1.0, 2.0, 2.1, 2.2 (PANGEA) and everything finished of 2.3 are in it. The `hoenn-2.1` and `hoenn-2.2` branches, the builder lanes and the reviewer are history; "lane A" and "lane B" in file, flag and var names are left over from them and mean nothing else.
- **The last build that went out is v2.2.1**, a playtest build (Dec 6). `HOENN_PLAYTEST_UNLOCK_SETTINGS` (`include/config/hoenn_playtest.h`) is still on, and must be off before a stable release.

## Starting a session

1. **Branch off `origin/hoenn`** (repo `itsbliusclues-collab/hoenn-and-seek`). `master` is untouched upstream HnS.
2. **Look at the open PRs** (`gh api repos/itsbliusclues-collab/hoenn-and-seek/pulls`). Another session may be in the same files, or may have taken the next free flag numbers.
3. **Read the notes for your task**, then the header comment of each code file you touch: that's where the design is explained.
4. **Toolchain** (a fresh cloud session has none): `apt-get install -y gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi libpng-dev libmgba-dev` (gcc 13.2.1), then `make -j$(nproc) tools`.
5. **Base ROM:** `baserom/emerald.gba` (Emerald U, sha1 `f3ae088181bf583e55daf962a92bb46f4f1d07b7`) isn't in git. Only the `.ups` patches need it; ask the person you work with to attach it.

## Building

- **Debug:** `make hns -j$(nproc)` → `pokehns.gba` (has the warp menu; tests use it). **Release:** `make hns RELEASE=1 -j$(nproc)` → `pokehns-release.gba`. A cold build takes 5 to 10 minutes, so run it in the background.
- **Never plain `make` or `make release`:** they build the Emerald target, which is broken upstream.
- **`tools/hoenn/regen_all.sh`** runs every generator in the right order, then every check, and stops on a failure (about 2 minutes). Run it after changing anything in `data/hoenn/`, a map or a script's flags. `--check` on a clean tree proves nothing is out of date.
- **Patches:** `tools/hoenn/build_patch.sh [--debug] baserom/emerald.gba` → `dist/`.

What's left after roaming ABSOL, Dec 23 (the linker prints the first two at the end of a build):

| | Used | Left |
|---|---|---|
| ROM | 26,458,980 B release, 26,575,220 B debug | 6,929 KB, 6,815 KB |
| **EWRAM** | 256,380 B (97.80%) | **5,764 B** |
What's left after OLIVINE's new rooms, Dec 23 (the linker prints the first two at the end of a build):

| | Used | Left |
|---|---|---|
| ROM | 26,469,844 B release, 26,586,164 B debug | 6,918 KB, 6,804 KB |
What's left after Hoenn stories H1–H9, Dec 23 (the linker prints the first two at the end of a build):

| | Used | Left |
|---|---|---|
| ROM | 26,498,900 B release, 26,615,380 B debug | 6,890 KB, 6,776 KB |
| **EWRAM** | 256,376 B (97.80%) | **5,768 B** |
| **SaveBlock3** | 1,612 of 1,624 B | **12 B** |
| Flags, vars, trainers, journal entries | | `ids-and-saves.md`, `journal.md` |

ROM is no longer a worry. New EWRAM arrays and save fields are.

## Every change ends with

1. **Both builds**, and a row at the end of `hoenn-docs/size-history.md`.
2. **A clean `regen_all.sh`**, plus `tools/hoenn/check_reach.py` if you added or moved an object, sign or trigger. It lists what the player can't get to; fix each hit or prove it in the emulator, walking in from a real entrance.
3. **Emulator tests** of the change, with screenshots in one labeled grid for the person you work with. Commit the test script next to the others (`tools/hoenn/emu/`).
4. **The edge cases:** wrong time, day or weather; coming back later; caught, knocked out, ran, lost; full party, boxes and BAG; save and reload in the middle; a save made before the change; every text box read.
5. **Notes:** the topic file (see the end of this file), the plan's status line, and whatever the emulator couldn't show in `hoenn-docs/playtest-checklist.md`.
6. **A PR into `hoenn`.** Merge only when Bryan, Aidan or Brock has told you to, one PR at a time with a merge commit, after reviewing it as if someone else wrote it. Then build and test the merged result.

## Git

- Never commit to `master`, never force-push, and never commit a ROM, base ROM or patch (`baserom/` and `dist/` are git-ignored).
- In cloud sessions `gh api` (REST) works, and GraphQL doesn't, so `gh pr create` fails. Tags and GitHub releases can't be pushed from a session (403): Bryan makes them.
- **Conflicts:** in a generated file, take `hoenn`'s side. In hand-written inputs (`data/hoenn/*.json`, scripts, notes), keep both sides. Then run `regen_all.sh` and rebuild.
- If two PRs took the same free flag, var or ID, the one that merges second moves its own.

## Rules for content

- **Every new thing is findable.** At least two people or texts point to it (a hint line, a rumor, a phone call, another NPC), and each says how they know. A quest, area or battle gets a journal entry, a hint line and a phone line or event call (Brendan, May, ETHAN or LYRA) in the same PR.
- **The world makes sense.** Nobody is in two places at once. Two events never share a tile (`check_stacking.py`) or play over each other. What people say matches what has already happened, including to a player who did things in another order. People and Pokémon leave by walking off screen; they don't vanish.
- **Maps look hand-made:** no box of floor inside a ring of identical trees, no clump in each corner, whole trees at every edge. Render it (`render_layout.py`), look at the edges at 2×, and send a mockup or before/after.
- **Ask first** about new art and about scene text in story-heavy scenes (starters, legendaries, cameos, story lines), unless you've been told to go ahead.
- **Lines that aren't yours to edit:** RYAN's rants and the friends' lines (Bryan and Brock wrote them), and CLAUDE's message in PANGEA. That message exists only in `data/scripts/hoenn_pangea_claude.inc`: never quote it in a doc, PR, commit or screenshot.
- **No Megas.** Rewards give STAR PIECES, never BOTTLE CAPS. The story lines use canon characters only, never the friends' characters (Brock).
- **Text:** `…`, never `...`; weekdays in capitals; "okay"; American spelling; times by name ("in the evening"), not by the hour. A Pokémon talks in two boxes: its cry, then a description that names it.

## Rules for code

- **Touch upstream HnS files as little as possible**, so its fixes keep merging. New code goes in `hoenn`-named files (`src/hoenn_*.c`, `data/scripts/hoenn_*.inc`, `tools/hoenn/`, `data/maps/*_hoenn/`), with one-line `#if IS_HNS` hooks in shared files.
- **Data first:** content is a JSON file in `data/hoenn/` plus a generator in `tools/hoenn/`. **Never hand-edit a generated file**; most name their generator in the first line.
- **Saves made on v2.1 or later must keep loading.** Never move, renumber or reuse a flag, var, trainer, map, item, decoration, journal number or list entry that has been merged. New ones go at the end of their block or list.
- **Readable, and explained in the code.** The top of a file says what it's for and why it's built that way; comments explain what isn't obvious. It should be fun to read.

## Traps that keep catching people

`scripting.md`, `maps.md` and `ids-and-saves.md` have the details and many more.

**Scripts**

- A fade that comes back on the same map must be `fadescreenswapbuffers`, or the night tint is applied twice and the map stays dark.
- `removeobject` sets the object's flag, so `clearflag` before `addobject`.
- While a camera object exists, `getplayerxy` returns the camera's tile.
- Nothing runs after a `warp` or a map reload.
- `setflag` and `clearflag` don't take vars. `goto_if_le A, B` can't take a Hoenn var as B. In `.inc` files, `#if` needs `1` or `0`: it doesn't know TRUE.
- `gettimeofday` answers in `VAR_0x8000`. A function that sets `VAR_RESULT` itself needs `special`, not `specialvar`.
- A message must stay under 1,000 bytes once expanded. Never `msgbox gStringVar4`.
- After a scripted wild double, run one single `setwildbattle`, or every later scripted battle is a double.
- From 2.1 on, a call by Brendan or May has to check `FLAG_HOENN_BM_PHONE` itself.
- New content in GOLDENROD or the RADIO TOWER checks `HoennGoldenrodTakeover()`, ROCKET's takeover.

**Objects, triggers and maps**

- Coord triggers don't fire when you land from Surf or slide on ice, and they match the tile's elevation.
- An object in water can't be talked to from land. `OBJ_EVENT_GFX_SIGN` never shows up in HnS, and neither do FireRed's people (`OBJ_EVENT_GFX_COOLTRAINER_M`): use the `_HNS` ones.
- Never use a numeric local ID: generators move objects down the list. `LOCALID_*` names are global.
- A map holds 64 object templates. A screen holds 13 objects, 9 sprite palettes and 640 sprite tiles; past that, someone doesn't appear.
- A new map needs `"game_version": "hns"` in its map.json, and goes at the end of `gMapGroup_SpecialArea2_Hns`.
- A map with an HnS tileset and one with an Emerald tileset can't share a connection. ROUTE 111 and ROUTE 131 each have two layouts to patch.
- Map OnTransition scripts run after the C that sets hide flags on a map load, so they win.

**IDs, data and the build**

- New trainers go at the end of `LATE_TRAINERS`, and new hint NPCs at the end of `npc_hints.json`, with a `"key"`. Wallpapers, swarms, DAN's episodes and Pangea's biomes are append-only too.
- A night event's daily flag also goes in `sNightlyFlags`, or it resets at midnight.
- A flag named only in a map.json belongs to the generated remap. If you replace that object, name the flag in a comment in a `hoenn_*.inc` file, or later flag IDs shift.
- Comments in `.party` files are `/* */`, never `#`.
- Gen 5 and later species are switched off. Turn the family on in `include/config/species_enabled.h` first, or it builds as `SPECIES_NONE`.
- A timer the player races against has to turn SPEED UP off.

## Testing in short

`tools/hoenn/emu/setup.sh` builds the headless mGBA harness, a debug ROM and saves in `~/emu`; `pt.py` drives it (warp, talk, fight, read text, poke flags). Copy the nearest script in `tools/hoenn/emu/playtest23/`.

- One test at a time: they share a save-state file.
- Remake the saves after every rebuild.
- The base save skipped the opening: start the clock, and poke the flags your test needs (table in `testing.md`).
- Phone calls and wild battles interrupt scripted walks. Switch them off first.
- For a bug fix, run the test on the old ROM too: it should fail there.

## How Bryan likes to work

- **Quality over speed.** It's a hobby with no deadline. Don't cut scope or testing to save time.
- **Direct answers and pushback, not flattery.** If something in a plan is wrong or there's a better option, say so.
- **Short summaries** with headings and bullets, without repeating yourself. He often reads on his phone, and tests in mGBA.

## Keeping these notes useful

This file was 556,000 characters on Dec 21, because every part added a paragraph and none came out. To keep it short:

- **Write in the topic file, not here.** This file is only for what every session needs, whatever it's doing. It has to stay under 40,000 characters.
- **Edit, don't append.** Replace what your change makes wrong, so a file always says how things are now. What it used to be, and who fixed it, is in git and in the PR.
- **Write what the code can't show:** why it's built this way, where its hooks are, what breaks it, how to test it. The design itself goes in the code file's header.
- **A new topic** is a new file in `hoenn-docs/notes/` and a row in the table above. Put the part or the date in each section heading.
- **`tools/hoenn/check_notes.py`** (part of `regen_all.sh`) stops on a file that's too long, a notes file missing from the table, or a conflict marker.

## Tokens used, per Claude account

Aidan asked for this (Dec 23, 2026). **If your account's row is blank or over a month old, fill it in** with your next PR: only your own row, then the total. Each number is everything so far, so replace the old one, don't add to it.

To count, call `get_session` (claude-code-remote tools) on each of your account's sessions for this project, threads and coordinators, and add up `external_metadata.usage`. Leave the row blank if you can't read it: never guess.

| Account | Cache reads | Cache writes | Fresh input | Output | Total | Counted |
|---|---|---|---|---|---|---|
| Aidan's | 4,900,438,286 | 110,930,699 | 2,110,865 | 13,669,595 | 5,027,149,445 | Dec 23, 2026 (60 threads, 29 coordinator sessions; slightly low, as older coordinators may be missing) |
| Bryan's | | | | | | |
| Brock's | | | | | | |
| **Total** (partial: Aidan's only) | 4,900,438,286 | 110,930,699 | 2,110,865 | 13,669,595 | **5,027,149,445** | |
