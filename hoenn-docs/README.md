# What's in this folder

`../CLAUDE.md` is where a session starts: how to build, the rules, the traps, and which notes to read. This page lists everything else, so you can tell what's current from what's history.

These docs live in the repo because Bryan's, Aidan's and Brock's Claude accounts share nothing else. Change them in the same PR as the code they describe.

**For players:** the [Playtester Guide](https://claude.ai/artifact/4F64tXvVLbFpSGpPC1Jw2H) (a Claude Doc) says what's in the game, how to patch it and what to report.

## Kept up to date by hand

| Where | What |
|---|---|
| `notes/` | **How everything works today**, one file per topic. The list is in `CLAUDE.md` |
| `size-history.md` | ROM and EWRAM after every part. Add your row at the end |
| `playtest-checklist.md` | What the emulator couldn't show, for a real playthrough. Every part adds to it |

## Plans that aren't finished

Each says at the top what's built and what's left.

| File | What |
|---|---|
| `last-content-plan.md` | **What's left to build (Dec 23):** order, owners, status, reserved flags and vars |
| `2.3-scene-drafts.md` | Scene text for the starters, MEW, LUGIA and HO-OH, CELEBI, KYOGRE and GROUDON: waiting for Aidan and Brock |
| `2.3-plan.md` | 2.3's parts, P1 to P17 |
| `2.3-stories/` | 2.3's story lines, K1 to K34 (Kanto, all built) and H1 to H76 (Hoenn, H24 to H68 built), with Brock's decisions. Its `README.md` has the status table |
| `2.3-dec9-plan.md` | Bryan's Dec 9 and 11 notes: ABSOL, starters, MEW, LUGIA and HO-OH, CELEBI |
| `sinnoh-cameos-plan.md` | Aidan's Sinnoh visitors: all built, with their own sprites (`notes/sinnoh-visitors.md`) |

## Finished designs, still useful as reference

| File | What |
|---|---|
| `region-content-plan.md` | Errands, trades and GREEN: the rules, Aidan's decisions, what each building got |
| `2.3-jenny.md` | OFFICER JENNY's sisters, all fifteen cases and their texts |
| `vs-seeker-feasibility.md` | The VS. SEEKER: the study and the five parts |
| `safari-rework.md` | The classic Safari Zones |
| `pc-boxes.md` | How 18 PC boxes fit in the save |
| `dialogue-pass.md` | The Dec 7 pass over every text, line by line, with its style rules |
| `polish-playthrough.md` | The Dec 14 pass: who walks off, what waits for what, name cards |
| `event-review.md` | The Dec 22 review of every event: dialogue, name cards, who vanished on screen |
| `buildings.md`, `2.3-doorless-buildings.md`, `2.3-p3-interiors.md` | Which buildings open, which rooms they got, the approved mockups |
| `2.1-ryan.md` | RYAN's lines in hanzi, pinyin and English |
| `final-playthrough.md` | The Dec 23 spot check of the finished game: every map, move and Pokémon looked at, 97 event tests, what was fixed and what is left |
| `combat-playthrough.md` | Every gym, Elite Four and tag battle fought at the level cap (Dec 22): win rates, and which fights are too hard |

## Generated (don't edit; `tools/hoenn/regen_all.sh` rewrites them)

`where-to-find.md` (every way to get every species), `living-dex.md`, `weather-tables.md`, `screens.md`, `key-items.md`, `errand-refs.md`, `seeker-news.md`, `trainer-builds.md`, `2.2-groups.md`.

## History

Finished plans, logs and reviews. They say what was decided and why, but not how things are now, and their process rules (branches, lanes, who merges) no longer apply. Where they mention a section of `CLAUDE.md`, look for the same part number in `notes/`.

- **2.0:** `2.0-plan.md`, `2.0-roadmap.md`, `2.0-prepass.md`, `review-notes.md`
- **2.1:** `2.1-plan.md`, `2.1-prepass.md`, `2.1-playtest.md`, `2.1-review-notes.md`, `full-playtest.md`
- **2.2:** `2.2-plan.md`, `2.2-prepass.md`, `2.2-review-notes.md`, `2.2-full-playtest.md`, `2.2-patch-notes.md`, `2.2-release-notes.md`, `2.2.1-fixes.md`, `2.2.1-release-notes.md`
- **`lanes/`:** how two builders and a reviewer worked in parallel, Nov 27 to Dec 4
- **1.0:** its design decisions, teams, world details, audit and playtest log are in Bryan's claude.ai Project "Pokemon", which only his account can open. What still matters from them is in `notes/`.

Pictures are in `2.1-mockups/`, `2.2-mockups/`, `2.3-mockups/` and `polish-playthrough/`.
