# The SEEKER'S JOURNAL

Read this before you add an event: every new event, quest, person or place gets a journal entry in the same PR.

The journal is a POKéGEAR page. Main files: `data/hoenn/journal.json` (the entries; its `_comment` documents the format), `src/hoenn_journal.c` (states, TODAY, progress), `src/hoenn_journal_page.c` (the page), `tools/hoenn/gen_hoenn_journal.py`.

## Adding an entry

1. Add it to `data/hoenn/journal.json`, on its region's page (235 entries on Dec 23: 106 Hoenn, 77 Kanto, 52 Johto), in the place it should appear.
2. **Give it a way to be heard:** a hint line, a rumor, an event call or a radio segment (each feeds one entry only; the generator checks), a scene that runs `setflag FLAG_HOENN_HEARD_<KEY>`, or a `heard.if` condition.
3. **`found`** is a list of hint conditions (`text-and-hints.md`).
4. **`when`** if it depends on a weekday, time, tide or weather, so it shows on TODAY. The when-line does say the hours.
5. **`progress`** if it has more than one step (below).
6. **`needs_species`** if it can't be found without having a certain POKéMON (caught, shown to someone, in the party): all of them, and a list inside the list means any one. `caught` conditions count by themselves; `needs_evolving` if one only comes from evolving twice. A ONE TYPE or EVO LIMIT run that can't have them doesn't count the entry (`IsOutOfReach`), so its page, doll and PANGEA stay possible. Forget it and those runs can never finish the page.
7. Run the generator. It takes the next heard-flag number and writes it to `data/hoenn/journal_flags.json`. **Commit that file and never edit or reuse a number in it**, removed entries included.
8. If no hint line feeds it, give it `places` or a `gate` in `data/hoenn/seeker_news.json` so phone trainers can mention it (`phone-and-vs-seeker.md`).

Two open PRs that both add entries take the same numbers. The one that merges second re-runs the generator after merging `hoenn`.

## Entries, states and heard flags (2.1-05)

`gen_hoenn_journal.py` (in `regen_all.sh` right after the hints) writes `include/constants/hoenn_journal.h` (`FLAG_HOENN_HEARD_<KEY>`), `src/data/hoenn_journal.h`, `src/data/hoenn_journal_hints.h` and `data/scripts/hoenn_journal_texts.inc` (wrapped like the hint texts). A list of names filled in at run time can still come out wider than the page, so `RewrapIfTooWide` (`src/hoenn_journal_page.c`) wraps such a text again when it is drawn.

- An entry is **???**, **heard** (its flag, any `heard.if` condition, a holding progress step, or found) or **found**.
- **What sets the heard flag:** `HoennSeek_NpcHint` for the line it actually shows (its tables are sized against the hint tables at build time, so regenerate both together), `HoennTryEventCall` through `HoennJournalHeardCall`, a radio segment's `"heard"`, or a scene's own `setflag`.
- **Getting the journal:** Elm's aide adds it to the POKéGEAR after `FLAG_BADGE01_GET` (`FLAG_HOENN_GOT_SEEKERS_JOURNAL`). He walks up to you in the lab (`HoennSeek_EventScript_ElmAideJournalArm`/`…WalkUp`, `VAR_TEMP_5`; 2.2.1). `ITEM_SEEKERS_JOURNAL` (911) stays in the item table, but nothing gives it.

## TODAY page, field notes and rewards (2.1-06)

- **TODAY** (`HOENN_JOURNAL_PAGE_TODAY`) shows the entries whose `when` fits today. `IsToday` (`src/hoenn_journal.c`) filters by weekday (night-only entries by `HoennNightWeekday()`) and by special weather on any listed map. Times and tide only go into the "when" line, shown before the text.
- **Field notes:** Birch's lab aide counts found entries (`HoennJournalCountFound`) and reads out the first unheard one, Hoenn's page first (`HoennJournalFieldNote()`, which marks it heard).
- **Rewards:** `Hoenn21LaneADueCall` rings calls 100–102 once a region's page is complete (`HoennJournalPageComplete(page)`), and `specialvar VAR_RESULT, HoennJournalPageDone` (page in `VAR_0x8004`) gates the gifts: ELM's CELEBI DOLL for Johto, OAK's MEW DOLL for Kanto, BIRCH's JIRACHI DOLL for Hoenn (`DECOR_*_DOLL` 127–129). So every new entry also makes a doll, and Pangea's "journal complete" condition, need more.

## The POKéGEAR page (2.1-06b)

The page is `src/hoenn_journal_page.c` (its header explains it); the data and rules stay in `src/hoenn_journal.c`, which exports plain C (`HoennJournalPageEntries`, `HoennJournalEntryState`/`Name`/`Text`/`When`, `HoennJournalPageCounts`, `HoennJournalPageName`; `include/hoenn.h`).

- **The HnS main menu is built from flags** (`BuildHoennMainMenu`, `src/pokenav_menu_handler.c`, menu type `POKENAV_MENU_TYPE_HOENN_MAIN`): MAP, CONDITION (HnS's rule kept: its flag, or CALL plus RADIO or RIBBONS), CALL, RADIO, JOURNAL (`FLAG_HOENN_GOT_SEEKERS_JOURNAL`), RIBBONS, SWITCH OFF. Every lookup of `sMenuItems`/`sLastCursorPositions` goes through `MenuItemAt`/`LastCursorPos`, and the labels come from `sHoennMainMenuLabels`, so **a new button is one line in the builder and one label**, not another menu type. Spacing (`sHoennMainMenuSpacing`, `src/pokenav_menu_handler_gfx.c`) is HnS's by button count, with 7 buttons at y 38, step 14. `MAX_POKENAV_MENUITEMS` is 7 in HnS. The gold square is a sixth options palette row (`PALTAG_OPTIONS_GOLD` 9, row 5 of `graphics/pokenav/hns/options/options.pal`); the left header is `graphics/pokenav/hns/left_headers/journal.png` on palette row 5 of that sheet. New menu ids `POKENAV_JOURNAL` and `POKENAV_MAIN_MENU_CURSOR_ON_JOURNAL` sit at the end of the id list (`POKENAV_MENU_IDS_END` sizes `src/pokenav.c`'s callback array).
- **The page** reuses Match Call's frame, list window and text box (`LoadMatchCallWindowGfx`/`DrawMatchCallTextBoxBorder`): the left column shows the tab, the weekday on TODAY and its count, or "Found X of Y", and the list (`CreatePokenavList`, FONT_NARROW, 8 rows) holds entry ids; a check icon (`graphics/pokenav/hns/journal/check.png`, BG palette 5) is drawn beside found rows by the list's `iconDrawFunc`. L/R switch tabs (the list is rebuilt), A reads into the text box (TODAY puts the when line first, in green), A or B closes it, B leaves to `POKENAV_MAIN_MENU_CURSOR_ON_JOURNAL`. An empty TODAY has one "Nothing on today." row.
- **Testing:** poke `FLAG_SYS_POKENAV_GET` (2194), `FLAG_ADDED_MATCH_CALL_TO_POKENAV` (582), `FLAG_ENABLE_RADIO` (606), `FLAG_ENABLE_CONDITION` (771), `FLAG_SYS_RIBBON_GET` (2204), `FLAG_HOENN_GOT_SEEKERS_JOURNAL` (9280) and `FLAG_HIDE_GOLDENROD_ROCKETS`; close the debug menu (B ×3), START, DOWN, A opens the POKéGEAR (~150 frames), DOWN ×4 reaches JOURNAL with all 7 buttons.
- **A POKéGEAR list (`CreatePokenavList`) reuses 16 text rows and doesn't clear a row before printing**, so a `bufferItemFunc` must pad its text with `GetStringClearToWidth` (Match Call and the journal do).

## Progress steps (2.3 P18)

*2.3 P18, Bryan Dec 6*

A `journal.json` entry may have `"progress"`, steps in story order (its `_comment` documents them). While the entry is heard and not found, reading it shows the **last step that holds** instead of the rumor (`CurrentStep`, `src/hoenn_journal.c`); a holding step also makes the entry heard, so a scene you stumbled on shows up without its hint. A step has `if` conditions (all must hold) and/or a `list` of named checks (`{if, name}`, names ≤ 12 characters) with `list_min` (default 1); its text may use {STR_VAR_1} (how many are done), {STR_VAR_2} (their names) and {STR_VAR_3} (the missing ones), joined "A, B and C" (`JoinNames`). `gen_hoenn_journal.py` wraps each text with the longest names it could hold and stops if it's over 5 lines (the entry window has 8: title, when-line, text). 48 entries have steps: OFFICER JENNY's 15 cases ("you found it, tell her": tracker ≥ 4n+2, or the event lead's flag + ≥ 4n+1), the 7 weekend chains (steps 1–3), DUNSPARCE's burrow (MORNING/DAY/EVENING/NIGHT), the UNOWN words and rings and SLOWKING's riddles (a check per weekday), CELEBI's offerings, the MANSION pages, JIRACHI's wishes, the REGI doors, the beasts, the feathers, the ENIGMA shards, the trench guardians, the AMPHAROS rescue, the honey trail and more.

- **A new multi-step event adds its steps here.**
- **Testing:** poke the vars and flags on a `mkbase.sh` save (plus the POKéGEAR flags above), then START, DOWN, A, DOWN ×4, A, and R for JOHTO; the emulator checked DUNSPARCE (2 of 4), MORTY (2 of 4) and SENTRET (found, not reported).

## A row per gym leader, and the friends (2.3 P1, 2.1-35)

- **`LEADER_<KEY>` × 24** (8 on each region page). A row is ??? until heard: the leader's gym guide sets `FLAG_HOENN_HEARD_LEADER_<KEY>` with their weekend line (`gen_hoenn_weekends.py` writes it; CHUCK and ERIKA have no guide, so beating them counts), and May's `HOENN_CALL_WEEKENDS` feeds NORMAN's. Found = `FLAG_HOENN_WEEKEND_MET_<KEY>` (`HOENN_WEEKEND_MET_FLAGS`, by slot), set at the top of the leader's spot script. TODAY lists, on Saturdays and Sundays, the leaders you've heard of and not yet met.
- **Meeting a chain leader at one of the chain's own places doesn't count**; the chain starts and ends at the spot.
- **`FRIEND_BRIDGETTE/AIDAN/BROCK`** (Hoenn page, every day): found = the friend's met flag, so they stay ??? until met.
- **Retired:** heard flag 69 (`LEADER_WEEKENDS`, 2.1-35) and `FLAG_HOENN_MET_WEEKEND_LEADER`. Don't reuse them.

## Room for entries (Dec 19)

- **The journal holds 384 entries**, one heard flag each, numbers never reused: 259 entries on Dec 24. 0–227 are all used, 228–299 were shared out for the last content (`hoenn-docs/last-content-plan.md`), so there are gaps. `gen_hoenn_journal.py` fills three flag blocks in order (0x25C0, 0x2A00, 0x2380) and stops at the 385th key.
- **Row ids on the POKéGEAR page are u16.** Special rows start at 0x8000 (`include/hoenn.h`): PANGEA's five conditions 0x8000, its biomes 0x8008, its night row 0x8014 and shiny row 0x8015, the VS. SEEKER's training rows 0x8016–0x8018. New special rows go after them; `src/hoenn_journal.c` asserts entry ids stay below.
- **There are more than 255 entries since Dec 24**, so an entry number needs a u16 everywhere (the VS. SEEKER news table had a u8).
- Tested with 383 entries. More room later would need the last spare flags or a new SaveBlock3 block, which is nearly full.
- **"You still need X" steps** are a `…_TOLD_NEED` flag set by whoever tells you.
