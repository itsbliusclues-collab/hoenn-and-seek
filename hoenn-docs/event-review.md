# Event review (Dec 22, 2026)

Aidan asked for every event to be played, pictured and checked: does the dialogue sound natural (and not cringe), and do the animations look right? This is the log. Every event's pictures and lines: the [gallery](https://claude.ai/artifact/83Ra9uZoBZJsZNe5ouiW5L) (Aidan's account).

How it was checked: every script of ours was read, then played in the emulator, branch by branch (1,070 branches of 541 events, plus the scenes a map starts by itself and PANGEA's vignettes), with a watcher in the harness that reports anyone who vanishes, pops in, stands on someone else or speaks under the wrong name card (`notes/testing.md`). The Sinnoh visitors, the newest, were in it like everything else.

## Fixed: what you see

| What was wrong | Fix |
|---|---|
| About twenty people and Pokémon took a step or two and blinked out in front of you: SLAKING, TROPIUS, both VIBRAVA, SABLEYE, SPOINK and GRUMPIG, SWABLU, SOLROCK, RANDALL, the SHROOMISH ring, NATIONAL PARK's SCYTHERs and SCIZOR, ETHAN and LYRA in the towns, and more | They walk, run, fly or float until they're off screen (`data/scripts/hoenn_leave.inc`; `HoennLeaveOffScreen` finds the way). Walled in, they fade |
| ZANGOOSE and SEVIPER, and the researcher in PETALBURG WOODS, blinked in or out | Under a fade |
| ROUTE 45: URSARING "climbed" the cliff by vanishing at its foot | At night it climbs until it's off screen |
| GREEN's cape: ROCKET's two grunts appeared and disappeared at the top of the stairs | They come along the shore and up the stairs, and leave the same way |
| Narration under a speaker's name card: GIOVANNI's letter under SILVER's, the KOFFING trail, KIYO's match, TOTODILE's line, the LIGHTHOUSE, MEWTWO, the nickname question and about thirty more | `{NARRATION}` marks a page nobody is speaking (`notes/text-and-hints.md`) |

## Fixed: what people say

| What was wrong | Fix |
|---|---|
| "Obtained the EVERSTONE!", then "Here, for your trouble": errands gave the gift before the person offered it. 76 errands | The thanks comes first. `give_first` keeps the old order where the offer is already in the line before. Also the CELADON families, the DIGLETT foreman and BROCK at the DAY-CARE |
| BRENDAN, MAY, ETHAN and LYRA ended a dozen calls with "That was you, right?" | Each call ends its own way: they know it was you, or the person told them |
| Two people in one text box (MIA and PIA, TATE and LIZA) under one name | A page each, so each gets a name card |
| LYRA's and others' catchphrases twice in a row, `...` for `…`, "Pokémon" for POKéMON, a British spelling, one-word last lines | Text |
| PROF. ELM's lunch told in the third person ("My wife always packs too many, he says") | ELM says it |
| ROUTE 113's VIBRAVA flew "over the roof", but it leaves whichever way is open | "past the GLASS WORKSHOP" |

## Checked, left as it is

- **RYAN's lines**: nothing changed. Bryan's and Brock's lines for the friends, too.
- **Both contest lobbies** have two old men on one tile. It's HnS's own map, and one hides the other, so you only ever see one man.
- **HO-OH's rainbow** misses the bird if you stand at one spot in ECRUTEAK the test reached by warp. All 20 real entrances show it.
- **Item plurals are in small letters** ("Obtained 3 Rare Candies!") while single items are in capitals. That is the item table HnS ships with.
- **ROUTE 34's DITTO and EEVEE** start on one tile, then chase each other: HnS's.
- "OLD MAN:", "CARETAKER:" and "GRUNT:" stay in the text: they're roles, not names. SILVER's card reads `???` until the police scene names him.

## Not seen in the emulator

Phone calls were read, not all played. So were most "NO", "come back later" and lost-battle answers. The battles themselves are in the level-cap playthrough's log.
