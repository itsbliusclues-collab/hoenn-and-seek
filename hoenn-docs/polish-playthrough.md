# Polish playthrough (Dec 14, 2026)

Aidan asked for a playthrough that checks polish: sprites appear and behave as they should and walk off screen instead of vanishing; two events don't share a screen when that makes no sense (a ROCKET event during another event); what people say matches the state of the world (JENNY saying KURT went into the WELL while he's still at home); the journal has an entry as soon as an event is first mentioned; anything else unclear or inconsistent.

How it was checked: the debug ROM in the libmgba harness (`tools/hoenn/emu/`, scripted states for each scene), plus static scans of every Hoenn & Seek script (`removeobject` without a walk or a fade, objects of different systems within a screen of each other, hint lines and calls that mention an event no journal row hears about, doubled words). Before/after pictures are in `hoenn-docs/polish-playthrough/` (and the project files, `hoenn-2.3/polish-playthrough/`).

## Fixed

| # | What was wrong | Fix | Picture |
|---|---|---|---|
| 1 | Doubled words: CHERRYGROVE's guide ("only in in water"), the RUINS OF ALPH lab ("drawn on on the walls"), SAFFRON's DOJO ("of of"). | Text. | none |
| 2 | Talking to KURT from below (the usual way in) ran `PlayerMove`, which never set `VAR_AZALEA_TOWN_STATE` 2. KURT went into the WELL, but JENNY still said "KURT knows the WELL, ask him" and "another one is guarding the way in". | `setvar VAR_AZALEA_TOWN_STATE, 2` in that branch, like HnS's other branch. | `fix2_kurt_well.png` |
| 3 | TV news and forecasts on day one in NEW BARK: a swarm on ROUTE 17 and storms at KANTO's POWER PLANT, places you can't go yet. | The daily swarm only rolls rows in regions you've reached (`HoennMapRegionReached`: HOENN after SLATEPORT or the strait, KANTO after the Johto title), and rerolls a stored row that isn't reachable; forecasts skip regions you haven't reached. | `fix4_tv_news_region.png` |
| 4 | JENNY's case leads (the SENTRET, the ZIGZAGOON, BRAWLY's MAKUHITA, the grunts) faded to black and vanished on the spot. | They walk off screen (`HoennJennyLeadLeave`: a case's `"leave"` direction, then any open way found by a search); only wild leads and a lead with no way off still fade. | `fix5_jenny_leads.png` |
| 5 | The KOFFING trail's last KOFFING blinked out where it stopped; the lost researcher vanished in front of you. | The KOFFING float off (north, into the cave, up the ledge) before they go; the researcher leaves under a fade. | none (same scene, moving) |
| 6 | JENNY names her next city when you report a case ("I'm heading to AZALEA"), but the journal row for that case stayed `?????` until you spoke to her there. | The 12 later case rows are heard as soon as the case before them is solved, with a first step "OFFICER JENNY is heading to X… Find her there." | `fix7_journal_jenny_next.png` |
| 7 | ARCHIE's, MAXIE's and SHELLY's quests and the MAXIE + ARCHIE double had no journal rows, though people send you on them. | Three HOENN rows: AQUA_SCANNER, MAGMA_TORKOAL (with steps), TEAMS_SUMMIT; SHELLY, ARCHIE and MAXIE make them heard, and the summit double makes SEAFOAM_TITANS heard (they tell you about the ORBS). | none |
| 8 | GOLDENROD's SATURDAY market stood in the street while ROCKET held the RADIO TOWER. | The market is called off while `VAR_GOLDENROD_CITY_STATE` is 6–9 (TV, radio and TODAY follow it). | `fix8_market_takeover.png` |
| 9 | WHITNEY's chain could put her in the occupied RADIO TOWER 1F for BUENA's show. | Her radio step waits until ROCKET is gone; she stays in ROUTE 39's BARN with a line about the takeover. | `fix9_whitney_takeover.png` |
| 10 | The TIDAL STRAIT is talked about in CIANWOOD, OLIVINE, DEWFORD and on TV, but had no journal row. | A JOHTO row, heard from those lines and the TV news, found when you cross it. | none |

Note for #7 and #10: they add four rows, so the HOENN and JOHTO pages need them for BIRCH's and ELM's dolls and PANGEA's "journal complete" condition. All four can be done in normal play.

## Checked, no change

- **Every `removeobject` in Hoenn & Seek's scripts** (866): the rest happen under a fade, after a catch or a battle, or with a line that says where it went (GENGAR into your shadow). HnS's own short walk-offs (ROUTE 25, GIOVANNI on ROUTE 22, LANCE at the LAKE) are upstream's.
- **JENNY's KANTO and HOENN cases** against the world: every wait, brief, remind and mention line checked against the flags it reads. Nothing out of step.
- **Objects of different systems within a screen** (JENNY's cases against weekends, chains, festivals, stories): only real meetings are the ones in fixes 8–9. Also seen, left as they are:
  - CHERRYGROVE: JENNY's case spot (30,16) and FALKNER's weekend spot (27,13) can share a screen. Two calm NPCs, no clash.
  - ROUTE 24: PROTON, out of uniform in the grass (JENNY's CERULEAN case), and the SATURDAY NUGGET BRIDGE five + recruiter can be out together. ROCKET recruiting at the bridge is the original games' scene, so it reads as fitting. Say if they should take turns.
  - VIRIDIAN: SILVER outside the GYM (K2, MON/WED/FRI nights) and JENNY after her cases. Both calm.
- `check_stacking.py`, `check_screens.py`, `check_reach.py` and the text audit are clean.

## Small things to look at (not changed)

- NEW BARK has a PINECO object at (−2,23), off the map's edge (HnS's). It never shows.
- JENNY's AZALEA call rings the moment you walk into AZALEA ("be careful if you come this way" while you're already there). Fine, but it could wait a few steps.
- Calls with no journal row: May's contest call, Brendan's base calls, the legendary-site base call, the mediums', MAVIS's. These are services or come after the fact, so they don't need one.
- NEW BARK's west-exit LASS is moved next to the trigger by the map's OnTransition, so her "Leaving again?" isn't from off screen (checked: a debug warp skipped that).

## Emulator runs

`kanto_stories_line5e_run.py` (the KOFFING trail: all checks pass, the last frames show it leaving north), `hoenn_stories_h1_run.py` (the researcher), the JENNY JOHTO run through TAILS, and scratch runs for each picture above (GOLDENROD on a SATURDAY at noon with `VAR_GOLDENROD_CITY_STATE` 6; WHITNEY's chain at stage 2 in the BARN and the RADIO TOWER; MAXIE's talk sets the MAGMA row's heard flag).

## Round 2: KANTO, HOENN and JENNY ahead of time (Dec 14, Aidan)

Aidan asked why round 1 fixed nothing past JOHTO. The honest answer: round 1 played JOHTO's scenes in the emulator, but for KANTO and HOENN it only ran the static scans above (walk-offs, screen overlap, journal sources) and read the scripts. Those scans list candidates and I judged most of them fine on paper. Round 2 plays them: every KANTO and HOENN story run in `tools/hoenn/emu/playtest23/` on the round-1 build (all pass; their dialogue was read against the world state), and a new run, `jenny_early_run.py [johto|kanto|hoenn|all]`, that plays all 15 of JENNY's cases with the world already ahead of her (the lead done before she reaches the city). Pictures in `hoenn-docs/polish-playthrough/round2/` (and the project files).

| # | What was wrong | Fix | Picture |
|---|---|---|---|
| 11 | JENNY's SENTRET (CHERRYGROVE case) ran north, up ROUTE 30, after you found it, though it was going home to CHERRYGROVE. | The lead's `leave` is `south` and its line says "down the path toward CHERRYGROVE"; the search for a way off screen now keeps to the case's side first (`JennySearchWayOff(…, side)`), since the open way north was shorter. | `01_sentret_south.png` |
| 12 | JENNY's "you've done it already" lines skipped what she came about: FORTREE's ("Wait, you've seen it already?") and PACIFIDLOG's never said what "it" was; KANTO's first sister met you with the SQUIRTLE line and no introduction (her intro only played on a normal brief); ICE PATH and LAVENDER had her name the culprit before you'd told her. | Each `already` line now opens with what she came about (and the KANTO sister introduces herself), then asks. | `02_jenny_already_lines.png` |
| 13 | OLIVINE's SECRETPOTION brief said the LIGHTHOUSE AMPHAROS "is sick" and the report sent you for its medicine, even when you'd already healed it. | Story variants on `FLAG_AMPHAROS_HEALED`: it's "shining again", the seller sold while it was sick, and the report thanks you instead. | none (text) |
| 14 | CINNABAR's squatter WEEZING (K4, the FOREMAN's jobs) vanished on the spot when lured. | It drifts off west along the shore and out of view (stepping up first if you're beside it). | `03_weezing_drifts_off.png` |
| 15 | RUSTURF TUNNEL's napping WHISMUR (H32, WANDA's ring) hopped two steps right, through you, and blinked out in view. | It pads down and along the tunnel's south-west passage until it's off screen (left first if you stand below it). | `04_whismur_walks_off.png` |

**Checked, no change:** every other JENNY case played ahead of her reads right (the `already` lines, the report, her next city); the NUMEL caravan "plods back" only once you're 11 tiles away (off screen); a KANTO or HOENN `removeobject` in view otherwise always has a fade, a battle or a catch, a dive or a crack it goes into. The two story tests that had gone stale (h2's WHISMUR now takes longer to leave; h8's MOSSDEEP woman became H63's hint NPC) were updated.

**Notes (not changed):**
- SHOAL CAVE's old man finishes the SOOTOPOLIS bell and, in the same talk, gives his usual "bring me SHOAL SALT and SHELLS" line. It's his standing SHELL BELL trade, so it fits, but it reads a little abrupt.
- MT. PYRE's summit can show the MONDAY lantern keeper while MAXIE and ARCHIE wait for their double. Both are calm, so they share the screen.
- Both of SAFFRON's BLACK BELT students (K22) end their intro with the same line.

## Name cards (Dec 14, Aidan: "could every named character get that?")
Option 2, automatic: a named character's sprite gives a name box (like LYRA/ETHAN's), a leading "NAME: " label becomes the box and leaves the text, signs and narration get none. Pictures: `polish-playthrough/name-cards.png` (before/after: FALKNER, KURT, BROCK, PROF. BIRCH, the DOJO sign, the WHIRLPOOL), `name-cards-silver.png` (SILVER's pier scene), `name-cards-kessler.png` (JENNY and KESSLER switching per page). Design in `notes/text-and-hints.md`. Limit: a character on a generic sprite (KESSLER, GORDON) only gets a box where the line is labeled.
