# Text, hint NPCs, reactions, radio and name cards

Read this before you write any player-facing text, add a hint line, rumor, TV or radio line, or change name boxes. What Pokémon say is in `overworld-pokemon.md`; phone calls are in `phone-and-vs-seeker.md`.

`tools/hoenn/text_audit.py` checks line widths and one-word last lines, and `tools/hoenn/dialogue_audit.py` finds lines that still assume Emerald's story.

## Style (dialogue pass, Dec 7)

The full list is in `hoenn-docs/dialogue-pass.md`.

- `…` (one character), never `...`. Weekdays in capitals (MONDAY, SATURDAYS). "okay", never "OK". American spelling.
- CHAMPION, GYM, BERRIES, DAY-CARE, MOVE REMINDER, MT. SILVER, WEEKDAY FAMILY.
- You're a visitor from JOHTO in HOENN, never BRENDAN, MAY or a new CHAMPION's child. BRENDAN's dad is PROF. BIRCH, MAY's is NORMAN.
- Times of day by name, not by the hour (next section).
- No one-word last line in a box.
- Say how a speaker knows something, above all on the phone.
- RYAN's lines, the three friends' lines and CLAUDE's PANGEA message are other people's words: no pass edits them.

## Text audit (2.0 part 38)

- **`tools/hoenn/text_audit.py`** measures every line of every Hoenn & Seek text (`data/scripts/hoenn_*.inc`, `data/maps/*_hoenn/scripts.inc`) with FONT_NORMAL's glyph widths against the 216 px message box, and finds one-word last lines (a line that's only a placeholder is allowed). `regen_all.sh` runs it and stops on a finding. Placeholders count as 7 capitals ({PLAYER}) or 10 ({STR_VAR_n}); a placeholder that holds a number goes in its `NUMBERS` set.
- **No one-word last lines:** `gen_hoenn_trainers.py`'s `wrap_boxes` pulls a word down; hand-written texts were fixed once. Keep it that way in new texts.

## Times of day are explained once (Dec 7)

*Dec 7, Aidan; replaces the Dec 4 rule; the journal's when-lines keep the hours, Dec 11*

Morning is 6–10 AM, day 10 AM–6 PM, evening 6–7 PM, night 7 PM–6 AM (`include/constants/rtc.h`). The hint line `TIP_TIMES` says when each starts and is on ten POKéMON CENTER hint NPCs (Cherrygrove, Violet, Ecruteak, Pewter, Cerulean, Vermilion, Celadon, Oldale, Petalburg, Verdanturf), so event lines, festival texts and radio lines just say "in the evening", "in the morning", "until evening" or "from evening until dawn".

- **New content does the same; to add more places that explain the times, give an NPC `TIP_TIMES`.**

## Hint NPCs, rumors and forecasts (2.0 part 7)

`data/hoenn/npc_hints.json` (its `_comment` documents the format) → `tools/hoenn/gen_hoenn_hints.py` → `src/data/hoenn_hints.h` (tables), `data/scripts/hoenn_hints.inc` (wrappers and texts, word-wrapped at 34 columns) and the map.json script swaps. Code: `src/hoenn_hints.c` (its header explains the design). 163 NPCs (133 in the file, 30 in generated buildings), 353 lines, 49 rumors, 45 reactions on Dec 20.

- **How a talk goes:** each hint NPC's object runs a wrapper that flips `VAR_HOENN_HINT_TOGGLE` (one var for all of them): one talk is the NPC's own script, the next an extra line. The var's upper bits count extra lines shown and pick among the lines whose conditions hold, in turn. `"always": true` skips the toggle (the Weather Institute's forecaster).
- **`"first"`** names a script the wrapper calls before anything else, on every talk: it ends the talk itself (a gift, an errand) or returns.
- **The wrapper:** `callnative HoennSeek_NpcHint` + `.2byte N` puts the text pointer in `ctx->data[0]`, then `goto_if_eq VAR_RESULT, FALSE, <own script>`, else `callstd MSGBOX_NPC`.
- **Adding an NPC:** put it at the END of the list with a `"key"` (letters, digits, `_`); its wrapper is `HoennSeek_EventScript_Hint_<key>`. The first 55 have no key and are found by position (`HintNpcN`), so nothing may be inserted before them. Building NPCs are keyed `<Building>_Npc<k>` by the generator.
- **Order of the generators:** hints run after the trainers, overworld Pokémon, followers and buildings (`regen_all.sh` does it).
- **Rumors** switch an NPC's line from `before` to `after` once `found` holds. Birch's lab aide (`HoennSeek_EventScript_FieldNotes`) reads the first unheard journal entry.
- **Forecasts** apply when a map's special weather day is today or tomorrow, their conditions hold and the player is in that region (Hoenn, or Johto/Kanto). Shown by forecast lines and by every TV (`HoennSeek_EventScript_TVNews` → `…TVForecast`, then the normal show), only from regions you've reached. Only forecast weather something rare depends on; 11 entries today, in every region.
- **Every new event adds its hint line here** and its journal entry (`journal.md`); a line feeds one journal entry only.
- **Testing:** `pt.talk_to(e, state, map, "HintNpcN", out, presses=6)` alternates lines on every A after a box closes; TV: warp below it, `e.talk(s, out, face="UP")`.

## Conditions any line, rumor, reaction, radio segment, errand or journal step can use

Written as `{"name": value}`; all of a line's conditions must hold. `COND_TYPES` in `gen_hoenn_hints.py` is the full list.

| About | Conditions |
|---|---|
| Story | `flag`, `not_flag`, `var` with `min` or `below`, or with `"bits": [shift, width], "is": n` for a var several things share (hints and journal, not errands) (errands also take `[VAR, op, value]`), `defeated` (TRAINER_X), `badges_min`/`badges_below` (HnS's 16), `kanto_badges_min`, `stamps_min`/`stamps_below` (Hoenn's 8), `level_cap`, `journal_min`, `in_hoenn` |
| Dex | `caught`, `not_caught`, `dex_caught_min` |
| Your follower | `follower` (species), `follower_type`, `follower_any`, `follower_shiny` |
| Your party | `party` (species, no eggs), `party_type`, `party_type_kinds` ([TYPE, n]), `party_ball`, `knows_move`, `party_egg`, `party_hatched` (TYPE or true), `party_ribbon`, `starter_in_party` (any stage of your own starter's line; its nickname is in STR_VAR_1) |
| Things you own | `item` (NAME or [NAME, qty]), `dolls_min`, `base_decor_min`, `unown_letters_min` |
| Now | `time` (morning/day/evening/night), `weekday`, `weather` (rain/snow/fog/sand/ash/sun) |

## People who react to you (2.3 P8)

*2.3 P8, Bryan: "LOVE"*

The hint engine (`src/hoenn_hints.c`, `gen_hoenn_hints.py`) has a **reaction pool**: `npc_hints.json`'s top-level `"reactions"` (`{KEY: {if, text}}`, in their own table `sHintReactions`). An NPC with `"react": true` counts the pool as one more holding line when any reaction holds; on that turn it says one of the holding reactions, taking turns (`(count / holding) % reactions`), with the follower's nickname in STR_VAR_1. An NPC may have `"lines": []`. 45 reactions (follower species and all 18 types, shiny, weather, time, badges, Hoenn badges and WALLACE, journal finds) on 27 plain town NPCs, keyed `React_<Town><Npc>` (9 Johto, 8 Kanto, 10 Hoenn); their own lines alternate with the reactions through the shared toggle.

- **To add a reaction:** a line in `"reactions"`, then `gen_hoenn_hints.py`; to make an NPC react, add `"react": true` to its entry (or a new keyed entry with `"lines": []`).
- **Testing:** Pewter's bug catcher (17,34) doesn't move: talk from (17,35) facing up; Cianwood's header weather is rain.

## Radio segments (2.1-02)

`data/hoenn/radio_segments.json` → `tools/hoenn/gen_hoenn_radio.py` → `src/data/hoenn_radio_segments.h`, played by `src/hoenn_radio.c` (its header explains the design): each `{key, station, if, text | native}` goes in front of the station's own lines (OAK's POKéMON TALK: in its intro, after MARY), in table order, and is skipped whole if it doesn't fit (15 lines, 8 text buffers; LUCKY CHANNEL already uses 13). Conditions are the hint engine's (`HoennHintConditionsHold`, `include/hoenn_hints.h`; the generator reuses `gen_hoenn_hints.py`'s `cond_c`). Fixed text is wrapped at 30 characters. Builders (`HoennRadioBuilder`, `include/hoenn_radio.h`) take `(lines, bufs)`: part 28's `HoennRadioUnownBroadcast` is entry `UNOWN_SIGNAL`, 35b's `HoennRadioEusineReport` is `EUSINE_NOTES`. A segment may take `"heard"`, a journal flag it sets when it plays. `src/pokenav_radio.c` has two `HOENN_RADIO_SEGMENTS` hook lines (end of `GenerateStationContent`, OAK's intro) and one `HOENN_RADIO_STATION_CHECKS` line (`include/hoenn_radio.h`'s station IDs match the file's enum).

- **Add new radio lines as entries, never as new hooks.**
  - **Testing:** set `FLAG_HIDE_GOLDENROD_ROCKETS` or every Johto station is TEAM ROCKET; in the PokéGear wait ~60 frames after opening RADIO, then press RIGHT 3 frames + wait 6 per dial step (OAK 13, LUCKY 25, BUENA 32, UNOWN 41).
- **PLACES AND PEOPLE fills every free line itself**, so a segment only fits because `HoennRadioReservedLines(station)` stops its loop short; any other station that fills itself needs the same line (2.1-31).

## Name cards (Dec 14)

*Dec 14, Aidan: "could every named character get that?", option 2*

`src/hoenn_speaker.c` (its header explains it). A message gets a name box when (1) a script set one (`setspeaker`, always wins), (2) its text starts with a "NAME: " label (the label becomes the card and is cut from the text; `HoennLabelSpeaker` after expansion, and `HoennSpeakerNewPage` in `RENDER_STATE_CLEAR` switches the card on a page that starts with one, so a scene can go JENNY, KESSLER, JENNY in one message), or (3) the speaker's sprite is in `sNamedSprites` (graphicsId → name). The speaker is the object you talked to (`HoennSpeakerSetPending`/`TakePending` in `field_control_avatar.c`), the last object an `applymovement` moved (`HoennSpeakerNoteLocalId`, `scrcmd.c`) or an approaching trainer (`battle_setup.c`).

- **Two people in one message** ("TATE: …\pLIZA: …") each get their card (Dec 22). `gSpeakerName` points into one of the two `sLabelNames` buffers, so a new label must go into the other one, or it overwrites the name it's compared with and the old card stays on screen.
- **A heading that isn't a person** ("LILYCOVE: the big man…") needs a row in `sRoleLabels`, or it becomes a card and leaves the text.
- **Test:** `playthrough_fixes_run.py cards`. It compares the drawn card, because the name in memory was right even while the card was wrong. `rivals` does the same for BRENDAN and MAY in LITTLEROOT.
- **Phone calls from two trainers** (ANNA & MEG) have both names on one card and keep "ANNA:" and "MEG:" in the text (`playthrough_fixes_run.py pair`). BRENDAN and MAY never share a call.

- **`{NARRATION}` at the start of a page** (Dec 22) says nobody is speaking it: no card on that page, and the speaker's card comes back on the next one. Use it for narration that `IsSpeech` can't tell from speech ("The TOTODILE lets go of the line…", a letter someone reads out, "Give SILVER the letter?"), on every such page. It's a pause of no length (`charmap.txt`), so it draws nothing and costs three bytes. "…to the PC." and "Do you want to give a nickname…" are found by their wording.
- **No card on narration** (`IsSpeech`: a text starting with a placeholder + space, "(", Obtained/Received/Registered, a named character's name or an ALLCAPS word + 's, i.e. "KESSLER's desk…") **or signs** (bg events, `gMsgIsSignPost`). `sStandInScripts` lists global scripts whose objects borrow a named sprite (the WHIRLPOOL, elevator, Union Room attendants…): no card there. `callnative HoennSeek_NoAutoSpeaker` turns the automatic card off for the rest of a script. CLAUDE is deliberately not in the table.
- **Dec 15 (Aidan's playtest):** a character has one card whatever the script calls them (`sAliases`: ELM and PROF.ELM are PROF. ELM, OAK is PROF. OAK, OFFICER JENNY is JENNY...); SILVER's card reads `???` until `VAR_NEWBARKTOWN_LABSTATE` 5 (the police scene names him), then the rival's name; a label that names a role, not a person (`sRoleLabels`: ROCKET, GRUNT, KIMONO GIRL, NURSE, MC...), gets no card and stays in the text; a person's label sticks to that script's later boxes (`sLabelSpeaker`) until another object speaks; and `TrySpawnNamebox` (`src/field_name_box.c`) keeps `gSpeakerName` when it rebuilds the window, so a second msgbox without a `closemessage` between keeps its card (ELM's "Thanks" lost it). A new role label goes in `sRoleLabels`, a new alias in `sAliases`.
- **Coord triggers start in `ScriptContext_ContinueScript`, not `ScriptContext_SetupScript`**, so both call `HoennSpeakerOnScriptSetup` (which also drops a `gSpeakerName` left with no name box open); a new way to start a script needs the same call. Characters whose sprite isn't in `sNamedSprites` (KESSLER, DUKE…) only get a card where their text is labeled; add a sprite to `sNamedSprites` only if every object using it is that one character. Hooks are all `#if IS_HNS`: `field_message_box.c`, `field_control_avatar.c`, `script.c`, `scrcmd.c`, `battle_setup.c`, `text.c`.
