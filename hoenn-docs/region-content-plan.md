# Region content plan: buildings with a purpose + GREEN (Dec 17 2026)

Status: **part 1, Kanto parts A–C, Hoenn parts A–B, Johto parts A–C and the trades built (Dec 19–20, this file's "Built" section): the errand engine, the VIRIDIAN herbalist, every Kanto errand from PALLET to ROUTE 16, every Hoenn errand from OLDALE to SOOTOPOLIS and ROUTE 119, and every Johto errand from NEW BARK to BLACKTHORN.** The four new trades (part 5) and GREEN's first three beats (part 6 A) are built too; GREEN part B (the ROCKET tag battle, the walk home, her mother, the weekly rumor and rematch, the DITTO trade) is built too, and so is part C (her ties to other characters). Part 7, the pass, is built too (Dec 20): every part of the plan is in. Written up for the repo on Dec 19 so every Claude account sees the same version. The original Claude Doc (Dec 17) is https://claude.ai/artifact/TKK4CCwzQNhrqHZjArP9ic; this file now carries everything in it plus Aidan's decisions, and **this file wins** if the two differ.

Kanto comes first and is the most detailed, because it is the first region to be built and GREEN lives there.

## The idea in short

128 of the 188 houses, shops and rooms in Kanto, Johto and Hoenn give you nothing but talk, and about 90 of those aren't part of any story yet. The plan gives **61** of them a small reason to go in (a chore with a gift, a trade, a service, a cameo or an urban legend), themed to the town, carried by one data-driven **errand engine**. It also adds **GREEN** (Pokémon Adventures' name and look only) as a Kanto post-game character who is always "one step ahead" of you.

Survey (scan of every building's script on `hoenn` after the Dec 16 merge, 76bb9d3d):

| Region | Buildings | Give an item, Pokémon or trade | Talk only | Talk only, not already in a 2.3 story | Planned |
|---|---|---|---|---|---|
| Kanto | 57 | 12 | 45 | about 30 | **24 buildings + 1 coast** |
| Johto | 57 | 21 | 36 | about 30 | 18 (light) |
| Hoenn | 74 | 27 | 47 | about 30 | 19 + 1 optional outdoor rumor |

"Talk only" includes hint NPCs and pets. The 2.3 stories (K1–K34, H24–H68) already reach into some rooms (COPYCAT, the NAME RATER, WANDA, LANETTE, the Silph annex), so the plan skips those.

## Aidan's decisions (Dec 17)

| # | Decision | When |
|---|---|---|
| 1 | **Reward pool approved:** mid-tier items, berries, held items, evolution items, MINTS, TMs not sold anywhere, decorations, ~~BOTTLE CAPS~~ STAR PIECES (Brock, Dec 19: his Dec 11 rule stands, IVs come from the MOSSDEEP mind reader), EXP. CANDY. Never replaces a story reward. | Dec 17, 10:05 AM CT |
| 2 | **Johto stays light** (18 buildings) for now. | Dec 17, 10:05 AM CT |
| 3 | **Don't lean on the manga.** No Ho-Oh kidnapping, no legendary birds, no masked man, no SILVER "sister" tie. GREEN keeps only her name, look, DITTO tricks and team. | Dec 17, 10:05 AM CT |
| 4 | **GREEN = "one step ahead"** (section below). | Dec 17, 10:09 AM CT |
| 5 | GREEN's **ties to other characters** as listed below. | Dec 17, 10:11 AM CT |
| 6 | **"Woven in, not bolted on"**: every new building thing and GREEN must fit the existing game text and be referenced by others (rules below). | Dec 17, 10:13 AM CT |

### Still open (ask Aidan, or decide and record per the README's "don't pause" rule)

- **GREEN's tag-battle foes.** Suggested: two ROCKET leftovers (ties into Kanto's existing ROCKET story). Not confirmed.
- **Building swaps.** Any building on these lists Aidan wants to swap for a favourite episode or legend of his. Not answered yet.

## Design rules

- **One clear reason per building**, fitting who lives there and the town around it.
- **Small.** One to three steps, a few lines each. Anything bigger becomes a story (the K/H format) instead.
- **Thematic.** A port town's houses are about the sea, LAVENDER's about ghosts, SAFFRON's about psychics and SILPH.
- **Worth the walk, not game-breaking.** Rewards from the approved pool only.
- **Repeatable where it makes sense.** About a third are daily or weekly.
- **The journal knows.** Errands with more than one step get a journal row, as the stories do. One-line gifts don't.
- **No OC main characters** (the stories' rule). Cameos come from the anime, movies and manga; townsfolk stay townsfolk.
- **Cameos are nods, not retellings.** The episode is told in two or three lines; no new trainer art unless it's a placeholder repaint (Nov 28 rule: placeholder sprites for now).

### Woven in, not bolted on (Aidan, Dec 17)

Every errand, trade, cameo and GREEN's story must fit the game's existing text, and other characters must mention it.

1. **Read before writing.** Before writing a building's lines, read everything the game already says in that town and room: HnS's own text, the 2.3 stories, JENNY's cases, hint lines and phone calls. Nothing new may contradict it. If an old line no longer fits (e.g. "nothing ever happens here"), it gets a variant once the new thing exists, the way JENNY's lines know when ROCKET is beaten.
2. **Two references each.** Every errand is pointed at by **at least two** existing voices: a neighbour or townsperson, a POKéMON CENTER hint line, a journal row, or a phone line (BRENDAN, MAY, ETHAN or LYRA, OAK, ELM or BIRCH), always saying how they know. (With the Vs. Seeker plan, trainer calls become news about the caller's area, which is a natural place for these pointers. See `vs-seeker-feasibility.md`.)
3. **Before and after.** The people who mention it say something different once you've done it ("Did you really help the old man with his ROD?").
4. **Links between buildings.** Where it fits, one building's errand hands you to another's, so a town reads as people who know each other.
5. **Same names everywhere**, and the style rules in `notes/text-and-hints.md` apply.
6. **A build check.** The final pass runs `dialogue_audit.py` plus a new check: every errand id must be named by at least two other texts, or the build stops (like `check_stacking.py`).

### Purpose types

| Type | What happens | Example |
|---|---|---|
| Chore → gift | They ask for a small thing: show a species, bring an item, visit someone, cut a tree. Gift when done. | FUCHSIA's old warden lost his GOLD TEETH |
| Trade offer | In-game trade with a nickname from the shows, often with a held item | A MAGIKARP bought on the S.S. ANNE |
| Service | Something useful on demand, daily or weekly | Weekly nature MINT |
| Collector | Interest in what you own, pays out at milestones | HOENN Pokédex aide at 50/100/150/200 |
| Cameo | A character from the anime, a movie or the manga, with a small favor | BUTLER and DIANE in LILYCOVE |
| Urban legend | A rumor you can chase for a small, odd payoff | Mew under the truck |
| Delivery | Carry something between buildings, sometimes across regions | MOSSDEEP ↔ FORTREE letters |

## Kanto (build first)

25 spots (24 buildings and one coast). Kanto leans on Gen 1 urban legends and the original anime. Built in two halves: **PALLET to LAVENDER**, then **CELADON to ROUTE 16**. GREEN comes after the first half (she needs PALLET House 3).

### Kanto, first half: PALLET to LAVENDER

| Town | Building (today) | Idea | Type | Reward | Source |
|---|---|---|---|---|---|
| PALLET | House 3 (only a PIDGEY pet) | GREEN's parents' house: a photo of a daughter who ran off years ago chasing rumors; her room kept as she left it | Cameo | See GREEN section | Name/look from Pokémon Adventures |
| PALLET | RED's house 1F (his mom) | MR. MIME ("MIMEY") does the chores; help it sweep once a day. Show her a PIKACHU once | Chore, daily | A daily snack berry; LIGHT BALL once | Anime (Delia's Mr. Mime) |
| VIRIDIAN | House 2 (empty) | The old man from Gen 1's catching tutorial wants coffee. Bring a drink and he tells you about "the coast past CINNABAR" | Urban legend, 2 steps | Starts the MISSINGNO. rumor (CINNABAR row) | Gen 1 old man glitch |
| VIRIDIAN | House 1 (naming tips) | YELLOW's uncle WILTON, a fisherman. Show him a Pokémon from VIRIDIAN FOREST and he tells of the girl with the straw hat who heals Pokémon | Chore, weekly | A healing item each week (SITRUS, MAX REVIVE) | Pokémon Adventures, Yellow arc (a nod only) |
| VIRIDIAN | Herbalist (P4 room) | Nature swap: once a week she brews a MINT for one Pokémon | Service, weekly | One MINT of your choice | Game mechanic. **Engine test building** |
| PEWTER | House 2 (radio snoozer) | BROCK's little brothers and sisters are hiding all over PEWTER. Find all four (museum, gym, mart, ROUTE 3) | Chore, hide-and-seek | A gift per kid, HARD STONE from the last | Anime (Brock's siblings) |
| CERULEAN | Bike shop (no lines) | A wrecked red bike hangs on the wall, its seat scorched by a PIKACHU. Bring a PIKACHU to "apologize" | Cameo | PIKACHU cushion decoration | Anime (Misty's bike) |
| CERULEAN | House 1 (badge talk) | A badge fan pays out at 2, 4, 6 and 8 KANTO badges | Collector | TMs not sold anywhere | Game mechanic |
| CERULEAN | House 2 ("shady character") | The house ROCKET dug into in Gen 1 still has the hole. Watch it at night and the burglar comes back | Chore, one battle | A TM (DIG if not given elsewhere) | Gen 1 (stolen TM28) |
| CERULEAN | Swim coach (P4 room) | The SENSATIONAL SISTERS' water ballet needs a performer. Show a SEEL, DEWGONG or LAPRAS | Cameo | MYSTIC WATER | Anime (Misty's sisters) |
| VERMILION | House 1 (FISHING DUDE) | Trade: a MAGIKARP he bought from a salesman on the S.S. ANNE, for a GOLDEEN | Trade | MAGIKARP "SALESMAN" with good IVs | Anime (James's Magikarp) |
| VERMILION | House 2 (train talk) | A kid swears MEW is under the truck by the harbor. Push it with STRENGTH three days running | Urban legend | A MEW doll and a laugh (no Mew) | Gen 1 Mew-under-the-truck |
| VERMILION | House 3 (tunnel talk) | A kid who knows of a boy who refused to evolve his PIKACHU. Show an unevolved PIKACHU | Cameo | THUNDER STONE (the joke is the point) | Anime (Pikachu vs. Raichu) |
| LAVENDER | House 2 (quiet town) | A HAUNTER wants to make someone laugh. Take a HAUNTER or GENGAR to SAFFRON's PSYCHIC SCHOOL, where the kids crack up | Delivery, 2 buildings | SPELL TAG | Anime (Haunter and Sabrina) |
| LAVENDER | House 3 (empty) | A music box that plays a strange tune at night. Listen on three nights | Urban legend | CLEANSE TAG and a line from the POKé FLUTE channel | Lavender Town Syndrome (kept gentle) |

### Kanto, second half: CELADON to ROUTE 16

| Town | Building (today) | Idea | Type | Reward | Source |
|---|---|---|---|---|---|
| CELADON | Apartments 1F (lonely lady) | Her MEOWTH sneaks into the GAME CORNER every night. Bring it home | Chore | AMULET COIN | Giovanni's Celadon / Meowth |
| CELADON | House 1 (eatathon) | The eatathon runs weekly. Bring a SNORLAX or MUNCHLAX, or five berries | Chore, weekly | LEFTOVERS once, then a berry | Anime (Snorlax) |
| CELADON | Perfumer (P4 room) | She wants a GLOOM's smell "for science". Show a GLOOM | Cameo | SMOKE BALL | Anime (Pokémon Scent-sation!) |
| CELADON | Stock house (P4 room) | Carry a crate up to the rooftop vending machines, once a day | Chore, daily | A drink (FRESH WATER, SODA POP, LEMONADE) | Gen 1 tea and drinks |
| SAFFRON | Doll house (P4 room) | The doll collector pays out at 10, 25 and every doll you own | Collector | Dolls you can't buy | Game mechanic |
| SAFFRON | Reporter house (P4 room) | Pays for scoops: every five journal entries you finish | Collector | STAR PIECES | Game mechanic |
| FUCHSIA | House 2 (warden's grandson) | The old WARDEN lost his GOLD TEETH in the SAFARI ZONE. Find them | Chore | A held item and MAX REVIVE | Gen 1 (Gold Teeth) |
| CINNABAR | East coast (no building) | After the VIRIDIAN old man's tip, surfing the east coast meets one "glitched" Pokémon with a scrambled name | Urban legend | One STAR PIECE each week | Gen 1 MISSINGNO. |
| ROUTE 16 | House ("a celebrity lived here") | The FLY girl's house from Gen 1. Show her a Pokémon that knows FLY | Chore | SHARP BEAK | Gen 1 HM02 house |
| ROUTE 6 | Bug club (2.0 room) | SAMURAI is a member. Show a BUG type the club hasn't seen, once a week | Collector, weekly | SILVER POWDER, SHED SHELL, NET BALLS | Anime (Samurai) |

**Left as they are in Kanto:** rooms already in a story (PEWTER house 1, LAVENDER house 1, FUCHSIA's KOGA study, the BUNKHOUSE, COPYCAT), the SILPH annex, and about 10 rooms that work fine as plain homes.

### Kanto links between buildings (already in the rows)

- **VIRIDIAN House 2 → CINNABAR east coast**: the old man's coffee tip starts the MISSINGNO. rumor.
- **LAVENDER House 2 → SAFFRON PSYCHIC SCHOOL**: the HAUNTER delivery.
- **ECRUTEAK tea house (Johto) → SAFFRON gate guard**: the cross-region TEA delivery (Johto table).
- **GREEN's notes** sit at several Kanto journal events (below), tying the region together post-game.

### Kanto build notes

- **Check the room's current text first** (rule 1). Several of these rooms were rebuilt in P4 (herbalist, swim coach, perfumer, stock house, doll house, reporter house); the Silph annex and P4 room fixes are in `notes/buildings-and-gyms.md` and PR #275's notes. CERULEAN was reworked around ARCHER's ROCKET and the POWER PLANT (PR #280), so CERULEAN House 2's burglar must fit that story.
- **FUCHSIA**: the SAFARI ZONE was reworked to classic Kanto (PR #276, no stages, HM pockets). The GOLD TEETH spot must not stack with the pocket items (MOON STONE on the Beach, KING'S ROCK in the Cave) or the warden there.
- **Two references each**: for every row, name the two voices (neighbour, PC hint line, journal row, phone/area-news call) in the part's PR, and add them in the same part.
- **Every row needs** its flag(s), repeat rule, reward, and (if multi-step) a journal row in `errands.json`.

## GREEN: one step ahead (Kanto, post-game)

Aidan picked this version on Dec 17. From the manga it keeps **only** her name, her look, her DITTO tricks and her team. The kidnapping, the birds, the masked man and SILVER's "sister" are all gone. Size: about K30 (BRENDAN & MAY in KANTO), M–L.

**Who she is.** GREEN grew up in PALLET TOWN and left a few years ago to chase rumors: legends, rare Pokémon, hidden places, the same kind your SEEKER'S JOURNAL collects. Quick, cheerful, a bit of a con artist: she bluffs, leaves fake leads and lets her DITTO "DITTY" pose as people. She never wrote home; her parents keep her room as she left it. Her joke is that she's always one step ahead of you, until you finally catch up.

### What the build already has

- FRLG LEAF pics and overworld: `TRAINER_PIC_FRONT_LEAF`, `TRAINER_PIC_BACK_LEAF`, `OBJ_EVENT_GFX_LEAF`. Placeholders under the Nov 28 rule; the back pic makes her a tag-battle partner. Real art (long brown hair, black dress) can be commissioned later, like the Fiverr friend sprites.
- Her team is all Gen 1–2: BLASTOISE "BLASTY", CLEFABLE "CLEFY", WIGGLYTUFF "JIGGLY", NIDOQUEEN "NIDO", DITTO "DITTY", GRANBULL. Trainer parties take nicknames.
- The name is free: VIRIDIAN's leader is BLUE in HnS.
- The scaled ladder (SILVER and the friends), LATE_TRAINERS slots, the partner table (12 used), `HoennFlashObjectWhite` (DITTO turning back), journal rows and hint lines all exist.

### The five beats

1. **Too slow!** Once you're KANTO's CHAMPION, a few KANTO journal events (e.g. MT. MOON's CLEFAIRY dance, the SAFARI's DRATINI legend, BILL's GRANDPA's cape) gain a note at the spot: "Too slow! —G". The event itself still works as before. **She never takes a reward**, so nothing is lost. A new journal row, "Someone signing G", counts the notes.
2. **The fake lead.** In CELADON a helpful stranger gives you a tip that leads nowhere. When you go back, the stranger flashes white, turns into DITTO and hops off. Her note there: "Had to slow you down somehow."
3. **Caught up.** The notes point to one last rumor she hasn't solved either (a new spot, e.g. the top of ROUTE 25's cape at night). You arrive together and she challenges you: a single battle on the top-90 ladder. Win or lose, she tells you who she is and that she hasn't been home in years.
4. **Partners.** Two ROCKET leftovers turn up wanting what you found. **Tag battle**, GREEN as your partner. Ties her into Kanto's existing ROCKET story. *(Foes still open, see above.)*
5. **Home.** If you ask, she lets you walk her back to PALLET **House 3**, which becomes her parents' home. She lives there afterwards and gives a **weekly rematch**, a **weekly rumor hint** (a hint line that feeds the journal) and **one DITTO trade** (useful for breeding).

### Who knows her (approved Dec 17)

The rule: PALLET people knew her as a kid; people who deal in rumors know her as "G"; everyone else has never heard of her. Before beat 5 they speak in the past tense ("she ran off years ago"); after beat 5 the lines say she's back.

| Character | Kind | What |
|---|---|---|
| BLUE | Scene | Grew up next door, still sore she always beat him to things. On a weekend chain step at OAK's lab or DAISY's house he recognises her handwriting on your notes. After beat 5, a short PALLET scene: they argue like old times; he admits he's glad she's back. |
| DAISY | Lines | Babysat GREEN, kept her old postcards ("none ever had a return address"). |
| PROF. OAK | Lines | She used to sneak into his lab to read his notes on legends. He points out her rumors and your journal are the same list. After beat 5 he adds a line to his journal call. |
| ETHAN or LYRA | Scene | As OAK's field aide (after they stay in KANTO), they find a note from her first and ask you about it. After beat 5 she trades rumors with them in the lab now and then. |
| OFFICER JENNY (KANTO) | Lines | Running joke: a file on "a girl with a DITTO" (fake MOON STONES, nothing serious), dropped once GREEN goes home. |
| BILL and his GRANDPA | Lines | GREEN bought rumors from them. GRANDPA's cape note is the one she left there. |
| RED | No scene | Two PALLET kids who left home. After beat 5 her mother wishes RED would come home too. RED stays silent on MT. SILVER. |
| SILVER | No link | Manga tie dropped. At most one line at INDIGO if you've met her ("that girl with the DITTO tried to sell me a rock"). |
| BRENDAN & MAY | Phone line | Training in KANTO; one calls once she's home ("G was you?"), saying where they met her. |

Total: two new scenes (BLUE in PALLET, ETHAN/LYRA's note) and about ten lines on existing scripts, each one call hook like the 2.3 stories.

### Things to watch

- Her notes must never stack with an event's own objects or triggers. `check_stacking.py` covers it; notes are sign events placed beside each event.
- **PALLET's outdoor screen has no palette left** (found in K11). Her PALLET scenes stay indoors, or another object makes room.
- The SEVII ISLANDS (her FRLG arc) are unreachable leftover maps. Out of scope.
- Cost: one trainer slot, one partner slot, about 15 flags, two journal rows, an optional phone call, about seven scenes, almost no ROM besides text.

## Review findings (Dec 19, before building)

Checked against the build; each row is changed when its part is built:

- **BOTTLE CAPS → STAR PIECES** (Brock's card, Dec 19). Nothing gives BOTTLE CAPS.
- **FUCHSIA House 2's GOLD TEETH is story K32** (the WARDEN's teeth, built and merged). That house gets a different errand.
- **VERMILION's truck** is there (58–60, 45–46; a Dec 19 review note said it wasn't, wrongly). The rumor's "MEW" turns out to be a DITTO.
- **ROUTE 16's house** is a SUPER NERD with a MAGNEMITE in HnS, not Gen 1's FLY girl: the errand is written around him.
- **YELLOW's uncle WILTON:** WILTON is already a Hoenn COOLTRAINER's name, so the fisherman gets another name.
- **Journal space:** 49 heard numbers are free (162, 163, 209–255) and entry ids are u8 (about 206 used), so only errands with real steps get a row (Brock, Dec 19: "use your discretion").
- **Part 1's three test buildings:** only the VIRIDIAN herbalist is in part 1. FORTREE's aide goes with the Hoenn part and NEW BARK's lunch run with Johto's (Johto has no 2.3 flag block yet: that part needs a range, see Engine and budget).

## Built

- **Part 1, the errand engine (Dec 19):** `data/hoenn/errands.json` → `tools/hoenn/gen_hoenn_errands.py` (in `regen_all.sh` after the buildings) → `include/constants/hoenn_errands.h`, `src/data/hoenn_errands.h`, `data/scripts/hoenn_errands.inc`. Flags are locked in `data/hoenn/errand_flags.json` (Kanto errands from `HOENN_23_KANTO_FLAGS` + 0xB2, daily + 0x04, weekly + 0x07). Each errand has a giver, a `region`, `repeat` (once, daily, weekly), `needs` (hint-engine conditions plus the new `item`, `party_type`, `kanto_badges_min`, `weekday`), its texts and either a reward list or a `service` script. A giver's own script `call`s `HoennSeek_EventScript_Giver_<GIVER>`, which returns silently when no errand of theirs has anything to say, so their own talk follows. **VIRIDIAN herbalist:** weekly MINT of your choice (all 21 natures, B backs out without using the week); a VIRIDIAN POKéMON CENTER hint line and the herbalist's granddaughter point at it. Test `tools/hoenn/emu/playtest23/errands_herbalist_run.py`.
- **Kanto part A, PALLET to CERULEAN (Dec 19):** 15 errands, all in `errands.json`. PALLET: RED's MOM wants to see a PIKACHU (LIGHT BALL, once); a MR. MIME now sweeps the house next door (it took the FURRET's spot) and finds a BERRY a day. VIRIDIAN: the old man outside who wants his coffee (any of FRESH WATER, SODA POP, LEMONADE, MOOMOO MILK; 3 ULTRA BALLS) and House 1's fisher, who hears VIRIDIAN FOREST in your party (a forest bug, PIKACHU, ODDISH or PARAS; a SITRUS BERRY or MAX REVIVE once a week). PEWTER: House 2's grandpa lost four grandkids at hide-and-seek (MUSEUM, GYM, MART, ROUTE 3); each one found gives a small thing and goes home, all four give HARD STONE. CERULEAN: the bike shop's PIKACHU fan (a PIKA CUSHION), House 1's BADGE fan (a held item at 2, 4, 6 and 8 Kanto BADGES), the swim coach's ballet (a SEEL, DEWGONG or LAPRAS; MYSTIC WATER). New engine keys: `leave` (the giver walks off after the thanks; the PEWTER kids), and plain building NPCs take `first_call` in `buildings.json`. Every errand has a hint line on a town NPC with a reaction pool. **Changed from the tables:** the BADGE fan gives held items, not TMs (every TM01–99 is already given or sold); the coffee errand is the old man outside, not House 2; the VIRIDIAN fisher has no name (WILTON is a Hoenn COOLTRAINER); the bike sits in the back room, not on the wall; no journal rows (Brock: journal only where it helps). Test `tools/hoenn/emu/playtest23/errands_kanto_a_run.py`.
- **Kanto part B, CERULEAN to LAVENDER (Dec 19):** 8 errands. CERULEAN: House 2's guru lost his wife's NUGGET and his STAR PIECE to a night thief; the BURGLAR (`TRAINER_CORY_2`, GUS: PERSIAN, WEAVILE, HONCHKROW, progress ladder) is in the house only at night (`show`), battles and flees, and the guru gives both back. VERMILION: House 2's kid swears a MEW hides under the old truck by the harbor (58–60, 45–46); the truck is a `sign` errand, three STRENGTH pushes on three days (`service_each_step`), and the third shakes loose a DITTO (a wild battle); the kid then gives a QUICK POWDER. House 3's gentleman wants to see a PIKACHU walking with you (THUNDER STONE). LAVENDER: House 2's channeler sends you to her old classmate at the SAFFRON PSYCHIC SCHOOL, who laughs at a HAUNTER or GENGAR (SPELL TAG back in LAVENDER); House 3's music box plays a little more each night, three nights (its daily flag is in `sNightlyFlags`; CLEANSE TAG). New engine keys: `show` (an object hidden by `FLAG_HOENN_ERRAND_<KEY>_HIDE`, decided on each map load by `HoennUpdateErrands`), `sign` (a bg event, no faceplayer), `service_each_step`; an errand with no wait text says nothing while it waits. 5 hint lines; no journal rows. Test `tools/hoenn/emu/playtest23/errands_kanto_b_run.py`.
- **Kanto part C, CELADON to ROUTE 16 (Dec 19):** 16 errands. CELADON: the apartment manager's MEOWTH sneaks into the GAME CORNER at night (`show`, by the slots; HnS's juggler there goes home at night to make room) and trots home when you find it (LUCK INCENSE: the AMULET COIN is K1's safe). House 1's eat-a-thon wants a SNORLAX or MUNCHLAX each week (LEFTOVERS once, then 3 SITRUS, LUM or LEPPA BERRIES; "five berries" was dropped, a Pokémon is the point). The perfumer smells a GLOOM (SMOKE BALL). The stock clerk hands you a crate for the DEPT. STORE ROOF's worker once a day and pays in 2 drinks. SAFFRON: the doll collector pays at 10 dolls (SEEDOT DOLL) and 25 (the new PORYGON DOLL, a SILPH CO. prototype); "every doll you own" was dropped (one prize per milestone). The reporter buys stories at 40, 80 and 120 journal finds (1, 1, 2 STAR PIECES), not every five (that would be ~40 payouts). FUCHSIA House 2 (the GOLD TEETH are K32): the WARDEN's granddaughter wants to see a Pokémon caught in a SAFARI BALL (LUCKY PUNCH + MAX REVIVE). CINNABAR: once the VIRIDIAN old man has told his tale, a weekly sign on the east coast (58,22) where the water flickers: a scrambled PORYGON (`{PK}{PK}♀▶9×`, a floor-40 progress battle) that vanishes and leaves a STAR PIECE; a sign, not a Surf encounter, so it can't stack with the route's wild battles. ROUTE 16: the SUPER NERD wants to see a Pokémon that knows FLY (SHARP BEAK). ROUTE 6's BUG CLUB: show three different BUG species to join (SILVER POWDER), then any BUG at the weekly meeting (SHED SHELL or NET BALL); SAMURAI isn't involved. New hint conditions `party_type_kinds`, `party_ball`, `knows_move`, `dolls_min`; 10 hint lines; no journal rows. Test `tools/hoenn/emu/playtest23/errands_kanto_c_run.py`.
- **Hoenn part A, OLDALE to VERDANTURF (Dec 19):** 17 errands, `region` `hoenn` (flags `HOENN_23_HOENN_FLAGS` + 0x120 up, daily and weekly + 0x18 up). OLDALE: House 2's kid's ZIGZAGOON digs up one present a day (a PICKUP-style pool) once OFFICER JENNY's ZIGZAGOON case is solved. PETALBURG: House 2's kid wants a POKéMON of the day's type (SUN FIRE, MON WATER, TUE GRASS, WED ELECTRIC, THU ICE, FRI FIGHTING, SAT POISON; 3 of the type's resist BERRY each), all seven give a COVERT CLOAK; House 1's traveler marked three sea rocks on ROUTES 105, 108 and 109 (signs read from the water: BIG PEARL, 2 HEART SCALES, a STAR PIECE), all three give 2 STAR PIECES. DEWFORD: House 1's man wants to hear the sealed doors opened (a STAR PIECE), then the three guardians' rooms (the REGIROCK DOLL). LAVARIDGE: the old man's wife warms an EGG in the hot springs once a day (its hatch counter to 0, `special HoennErrandWarmEgg`). VERDANTURF: the woman's son wants to see a GARDEVOIR or GALLADE (2 STAR PIECES). New engine bits: the `party_egg` condition and var conditions (`[VAR, value]` or `[VAR, op, value]`). **Changed from the tables:** the CORPHISH and LUVDISC trades wait for part 5 (trades); MAX's unseen-Pokémon idea became the type of the day, since a dex count can't change while you're talking. Test `tools/hoenn/emu/playtest23/errands_hoenn_a_run.py` (31 checks).
- **Hoenn part B, FORTREE to SOOTOPOLIS and ROUTE 119 (Dec 19):** 23 errands. FORTREE: House 3's boy wants POKéDEXES with 100, 200, 300 and 400 caught (5 TIMER BALLS, 2 STAR PIECES, an ABILITY CAPSULE, an ABILITY PATCH); House 5's boy answers the letter MOSSDEEP House 2's girl's sister sends every week (you carry both ways; a HEART SCALE a week). MOSSDEEP House 4's boy judges your SECRET BASE at 4, 8 and 12 decorations (RED TENT, SILVER SHIELD, GOLD SHIELD). LILYCOVE: House 1's retired magician's KIRLIA never reappeared after their last trick; it watches the ships on the HARBOR until you send it home (2 STAR PIECES). House 3's seamstress gives the week's contest scarf for a POKéMON with a contest RIBBON; House 4's deep-sea man gives a weekly find for a deep-sea POKéMON. PACIFIDLOG: House 1's rafter lost four logs to a storm, caught on rocks of ROUTES 131 and 132 (signs read from the water; a BIG PEARL and MYSTIC WATER); House 4's girl wants to see a dragon (2 STAR PIECES). SOOTOPOLIS House 3: after JUAN's BADGE his fan teaches his water dance once a week (+20 friendship for your lead). ROUTE 119's WINGULL woman wants a PELIPPER (DAMP ROCK), then shares a WINGULL find each week. New engine bits: the `dex_caught_min`, `base_decor_min` and `party_ribbon` conditions. Test `tools/hoenn/emu/playtest23/errands_hoenn_b_run.py` (10 cases).
- **Johto part A, NEW BARK to GOLDENROD (Dec 20):** 7 errands, `region` `johto` (flags `HOENN_23_FLAGS_SPARE` + 0x40 up, the 2.3 Hoenn stories' spare block, which nothing used; daily and weekly `HOENN_23_HOENN_DAILY/WEEKLY` + 0x20 up; no save-version bump). NEW BARK: ELM's wife packs his lunch once a day after your first BADGE and ELM eats it in the lab (an EVERSTONE the first time, then one BERRY a day); House 1's girl wants to see a PICHU (a PICHU DOLL). CHERRYGROVE: House 1's angler wants to see a WATER POKéMON (5 LURE BALLS; the plan's TOTODILE-or-pond-catch became any WATER type, so it doesn't depend on the starter); House 2's guide gent is the old hotshot HOLLIS (`TRAINER_CORY_3`, 4 Pokémon on the progress ladder), a battle a day once you're the JOHTO CHAMPION, 2 EXP. CANDY M a win. GOLDENROD: House 3's PERCY (`TRAINER_CORY_4`, a weak team at fixed levels) wants three days of training battles after your second BADGE (LUCKY EGG); House 2's man shares a MOOMOO MILK a day after WHITNEY's BADGE. CHERRYGROVE House 3 is ANAMARIA's (no errand: Brock's characters stay out of events). 5 hint lines (ELM's aide, the NEW BARK lass, CHERRYGROVE's and GOLDENROD's POKéMON CENTERS, a GOLDENROD youngster).

- **Johto part B, ECRUTEAK (Dec 20):** 14 errands. House 1's old man tells of the three beasts and wants to see each one you've caught (RAIKOU: MAGNET, ENTEI: CHARCOAL, SUICUNE: MYSTIC WATER, each with a STAR PIECE). Sage office 1's BELL sage asks you once a week, after your fourth BADGE, to polish TIN TOWER's bells for him (a SACRED ASH the first time, then 3 BERRIES). The TEA HOUSE granny, once you're JOHTO CHAMPION, packs a TEA for the thirsty guard at SAFFRON's ROUTE 5 gate, who gives LEFTOVERS (FRLG's TEA, from the other side). The calligraphy sage wants to draw UNOWN shapes: 5, 14 and 26 different letters in your party and boxes (1, 2, 3 STAR PIECES and an UNOWN DOLL). The woodsman lost four fallen branches on ROUTES 36, 37 and 38 (two); with a Pokémon that knows CUT you clear each one, and all four give a MIRACLE SEED and a HEAVY DESK. New condition `unown_letters_min`; hint line indices are u16 now (the 256th line); 5 hint lines (ECRUTEAK's, VIOLET's and SAFFRON's POKéMON CENTERS). **Changed from the tables:** you show each beast from your party (no CLEAR BELL nod: the bell is HnS's story item); the TEA guard gives LEFTOVERS, not a TM (every TM01–99 is already given or sold) Test `tools/hoenn/emu/playtest23/errands_johto_b_run.py` (5 sections).
- **Johto part C, OLIVINE, CIANWOOD, BLACKTHORN, ROUTE 34 (Dec 20):** 7 errands. MELODY (from the second movie, visiting OLIVINE House 2) wants to see one of the three birds in your party (a STAR PIECE), then plays the whole song once you've caught all three (PP MAX and 2 STAR PIECES). The captain's wife wants to see a LAPRAS (LAPRAS DOLL). CIANWOOD House 1's granny, after your fifth BADGE, asks you each week to carry a letter to her grandson, the LIGHTHOUSE's ground-floor sailor, who gives a BERRY JUICE. BLACKTHORN House 1's granny wants a DRAGON type you hatched yourself (DRAGON FANG); the ROUTE 34 breeder any POKéMON you hatched (DESTINY KNOT). New condition `party_hatched`; 6 hint lines. **Changed from the table:** MELODY gives STAR PIECES and a PP MAX, not MYSTIC WATER and a LUGIA doll (ECRUTEAK's old man already gives MYSTIC WATER, and there's no LUGIA doll); the breeder doesn't check egg moves (MAVIS teaches them in FALLARBOR). Test `tools/hoenn/emu/playtest23/errands_johto_c_run.py`.
- **Trades (Dec 20, part 5):** four in-game trades (`INGAME_TRADE_MAGIKARP/CORPHISH/LUVDISC/HOOTHOOT`, after SEEL): VERMILION House 1's FISHING DUDE gives SALESMAN the MAGIKARP (OT CHIP, Adamant, four 31 IVs) for a GOLDEEN; RUSTBORO House 3's nickname man CORPHY the CORPHISH (OT ELMER, knows CRABHAMMER) for a LOTAD; SOOTOPOLIS House 4's diver's wife SWEETIE the LUVDISC (OT MARIN, holds a HEART SCALE) for a WAILMER; VIOLET House 2's girl NOCTY, a shiny HOOTHOOT (OT SUSIE), for a SPEAROW. Each is once only; the Pokémon you give lives in that house afterwards (the traded-Pokémon homes, slots 15–18) and the trader has an after line. 4 hint lines (VERMILION and VIOLET POKéMON CENTERS, a RUSTBORO and a SOOTOPOLIS townsperson) until each trade is done. **Changed from the table:** the DITTO trade is GREEN's, in part 6. Test `tools/hoenn/emu/playtest23/errands_trades_run.py` (wrong species, NO, the trade, the received Pokémon's nickname, move, item and shininess, the home Pokémon after a reload).
- **GREEN part A (Dec 20, part 6, beats 1–3):** once you're KANTO CHAMPION, three notes signed 'Too slow! -G' at MT. MOON's CLEFAIRY square, the SAFARI BEACH and BILL's GRANDPA's cape (ROUTE 25); a journal row ('Someone signing G') counts them. With all three, a stranger in CELADON sends you to an empty alley; when you go back she flashes white, she was GREEN's DITTO, and its note sends you to the cape at night. There GREEN battles you (top-90 ladder, like SILVER; RUN forfeits without a whiteout) and, win or forfeit, says who she is. **Changed from the beats:** the third note is at BILL's GRANDPA's cape rather than the DRATINI legend (which has no fixed spot), and she isn't on the cape on the weekends MAY's KANTO tag party is there (screen budget). Test `tools/hoenn/emu/playtest23/green_a_run.py`.
- **GREEN part B (Dec 20, part 6, beats 4–6):** after she says who she is, two ROCKET leftovers walk onto the cape and want what you found: a tag battle with GREEN as your partner. Then she asks you to walk her home, to a new third house in PALLET (where the flower garden was; the town sign moved to the crossroads and ERIKA's weekend spot to the pond's west bank, Brock approved the mockup). Her mother welcomes her back. From then on GREEN trades rumors once a week, battles once a week, and trades her DITTO 'DITTY JR.' for a CLEFAIRY once (the CLEFAIRY then lives in the house). **Changed from the beats:** the ROCKET pair are the tag-battle foes (the open question above). Test `tools/hoenn/emu/playtest23/green_b_run.py`.
- **GREEN part C (Dec 20, part 6, her ties):** PROF. OAK talks about her once you've met her (she read his notes on legends as a girl; her rumors and your journal are the same list); ETHAN or LYRA, as OAK's aide, find one of her old 'Too slow! -G' notes in his files; OFFICER JENNY mentions her file on 'a girl with a DITTO' selling fake MOON STONES until GREEN is home; DAISY babysat her and gets her postcards (and has her over for tea once she's home); BILL's GRANDPA and SILVER at INDIGO each get a line; BRENDAN calls once she's home. Once she's home, BLUE visits her once: they bicker, he admits the notes gave her away, and leaves. **Changed from the table:** BLUE's scene is in her house, not on a weekend chain step, and the after-beat-5 OAK and ETHAN/LYRA lines are folded into these one-time lines. Test `tools/hoenn/emu/playtest23/green_c_run.py`.
- **Part 7, the pass (Dec 20):** 81 hint lines (`ERRAND2_<KEY>`, each with an `_AFTER` line once the errand is done, plus `ERRAND3_CHERRYGROVE_FISHING`) on 36 hint NPCs point at errands nobody named yet. `tools/hoenn/check_errand_refs.py` (in `regen_all.sh`) groups errands into jobs and stops the build unless each job has at least two voices (hint lines whose `if` names one of its flags, journal entries, other givers, or an errand's new `refs` list for references the checker can't see); 55 jobs, all pass, report in `hoenn-docs/errand-refs.md`. No new journal rows (Brock: at Claude's discretion). Test `tools/hoenn/emu/playtest23/errands_pass_run.py`.

## Engine and budget

One data-driven errand engine carries most of this, so each building is a JSON entry and a few lines of text instead of hand-written script.

- `data/hoenn/errands.json` → a generator (like `jenny_cases.json` and `buildings.json`): giver, ask, reward, repeat rule, journal row. Asks reuse the hint engine's conditions plus a few new ones: show a species / type / evolved form, have an item, visited a map, talked to another giver, weekday or time.
- **Trades** append to `InGameTradeID` (25 today) with nickname, held item and OT name. About 12 new ones.
- **Services** (MINT swap, weekly item swap, rater-style checks) are small specials. MINTS are already in the build (GOLDENROD's flower shop).
- **Collectors** read counts the game already keeps (Pokédex caught by region, decorations owned, ribbons, journal entries done).
- **Daily/weekly** errands use the existing daily/weekly flag resets.
- **Budget:** about 60 buildings × 1–2 flags = 80–120 event flags, plus about 25 daily/weekly flags and a few vars. The 2.3 range has room in Kanto (about 75 free) and Hoenn (about 180 free, minus what H1–H23 still need), plus 128 spare. Johto has no 2.3 block, so its errands take the spare block or a new range, which means a **save-version bump**. ROM cost is mostly text, about 40–60 KB. `check_screens.py` matters only where a new object is added indoors; most rooms already have the NPC.
- Flag counts above are from Dec 17; **re-check free ranges in `notes/ids-and-saves.md` before claiming any**, since later parts (e.g. Vs. Seeker) may have used some.

## Hoenn (19 buildings + 1 optional)

Draws on the Advanced Generation anime, the Hoenn movies and the Ruby & Sapphire manga arc.

| Town | Building (today) | Idea | Type | Reward | Source |
|---|---|---|---|---|---|
| OLDALE | House 2 (level-up tips) | A kid whose ZIGZAGOON brings things home. Visit once a day | Service, daily | A random Pickup item | Game mechanic |
| PETALBURG | House 2 (NORMAN talk) | MAX wants to see Pokémon. Show one he hasn't seen, once a day | Collector, daily | Small item; bigger at 30 shown | Anime (Max) |
| PETALBURG | House 1 (old traveler) | His old sea map marks three spots on the sea routes | Chore, 3 finds | A hidden item at each | Treasure-map trope |
| RUSTBORO | House 3 (nicknames) | Trade: CORPHISH with CRABHAMMER, for a LOTAD | Trade | CORPHISH "CORPHY" | Anime (Ash's Corphish) |
| DEWFORD | House 1 (island life) | A man who reads GRANITE CAVE's dots teaches HOENN braille | Urban legend | BRAILLE chart; a hint toward the REGIS | Emerald braille |
| LAVARIDGE | House (egg in the hot spring) | Leave an EGG overnight in the springs | Service, daily | EGG comes back about to hatch | Lavaridge springs |
| FORTREE | House 3 (Pokédex talk) | HOENN Pokédex aide | Collector | At 50/100/150/200 caught | HGSS aides. **Engine test building** |
| FORTREE | House 5 (tree houses) | Boyfriend of the MOSSDEEP girl; carry letters both ways | Delivery, weekly | HEART SCALE per round trip | Emerald MAIL talk |
| MOSSDEEP | House 2 (sister's MAIL) | The girl who writes to FORTREE | Delivery, weekly | See above | Emerald MAIL talk |
| MOSSDEEP | House 4 (base hunter's brother) | Rates your secret base: 10/20/30 decorations | Collector | Rare decorations | Game mechanic |
| LILYCOVE | House 1 ("partners, not tools") | BUTLER and DIANE rehearse; find the hidden KIRLIA | Cameo | STAR PIECE + MILLENNIUM COMET line | Movie 6 |
| LILYCOVE | House 3 ("traveling alone?") | Seamstress for "PETALBURG's leader's boy"; show a contest-ribbon Pokémon weekly | Cameo, weekly | POKéBLOCKS or a contest scarf | Manga (Ruby), nod |
| LILYCOVE | House 4 (sea mysteries) | SEA TEMPLE researcher; show a Pokémon met while diving | Cameo, weekly | DEEPSEA items, MYSTIC WATER | Movie 9 |
| PACIFIDLOG | House 1 (legends lore) | Four drifted logs on ROUTES 131–132 | Chore, 4 finds | Held item + BIG PEARL | Floating town |
| PACIFIDLOG | House 4 ("something flying high") | Sky watcher: today's rare flier route | Service, daily | A pointer | RAYQUAZA rumors |
| SOOTOPOLIS | House 3 (JUAN fans) | JUAN's weekly dance class | Service, weekly | Friendship +20 | Juan |
| SOOTOPOLIS | House 4 ("something good") | Trade: LUVDISC with HEART SCALE, for a WAILMER | Trade | LUVDISC "SWEETIE" | Sootopolis pools |
| VERDANTURF | House (League talk) | Boy here for clean air, like WALLY; show GARDEVOIR or GALLADE | Chore | A TM (CALM MIND or similar) | WALLY's story |
| ROUTE 119 | House (CAVE OF ORIGIN talk) | Storm chaser; be on ROUTE 119 in rain on three days | Chore | DAMP ROCK, then a weather rock weekly | Weather Institute |
| ROUTE 111 | Desert edge (optional) | RAYQUAZA wristwatch rumor or DESERT RUINS braille | Urban legend | Small | Emerald rumors |

Left as they are: houses already in a story (STEVEN's, WALLY's, BRINEY's, LANETTE's, the NAME RATER, WANDA, the SEASHORE HOUSE, the GLASS WORKSHOP and others), the services (MOVE TUTOR, MOVE DELETER, FRIENDSHIP RATER), the players' homes, and SOOTOPOLIS lore houses 2, 5, 6, 7.

## Johto (18 buildings, light touch, approved)

Draws on the Johto anime, Movie 2 and the Gold & Silver arc (nods only, rule 3). Johto has no 2.3 stories, so these are its first new reasons to go indoors.

| Town | Building (today) | Idea | Type | Reward | Source |
|---|---|---|---|---|---|
| NEW BARK | House 2 (ELM's wife) | Take ELM his lunch, once a day | Delivery, daily | Berry; EVERSTONE first time | HGSS. **Engine test building** |
| NEW BARK | House 1 (PIKACHU talk) | PICHU fan; show a PICHU | Cameo | PICHU doll | Pichu Bros. |
| CHERRYGROVE | House 1 ("how good are you?") | Fishing contest lost to a TOTODILE; show TOTODILE or a ROUTE 30 pond catch | Cameo | LURE BALLS | Anime |
| CHERRYGROVE | House 2 (old hotshot) | Battles once a day on the scaled ladder | Service, daily | EXP. CANDY | HGSS |
| CHERRYGROVE | House 3 (evolution talk) | Tells how each party Pokémon evolves | Service | Info; EVERSTONE once | Game mechanic |
| VIOLET | House 2 (food nicknames) | Trade: shiny HOOTHOOT for a SPEAROW | Trade | HOOTHOOT "NOCTY" (shiny) | Anime (shiny Noctowl) |
| GOLDENROD | House 3 ("I keep losing") | Coach him over three days | Chore, 3 battles | LUCKY EGG (or EXP. SHARE) | Rival trope |
| GOLDENROD | House 2 (STRUGGLE tip) | Lost to WHITNEY's MILTANK; calms after her badge | Cameo, daily | MOOMOO MILK daily | Whitney |
| ECRUTEAK | House 1 (the night the sky went black) | Drew the three beasts; show RAIKOU/ENTEI/SUICUNE | Collector | Item per beast; CLEAR BELL nod | Burned Tower |
| ECRUTEAK | Sage office 1 (bell talk) | Polish TIN TOWER's bells weekly | Chore, weekly | SACRED ASH once, then a berry | Tin Tower |
| ECRUTEAK | Tea house 2F (P3 room) | Take TEA to a thirsty SAFFRON gate guard | Delivery, cross-region | A TM | FRLG TEA |
| ECRUTEAK | Calligraphy school (P4 room) | Pays at 5/14/26 UNOWN letters | Collector | Items, UNOWN decoration | Ruins of Alph |
| ECRUTEAK | Woodsman's hut (P4 room) | CUT four fallen trees on ROUTES 36–38 | Chore, 4 finds | Wooden decoration | Burned Tower woodsman |
| OLIVINE | House 2 (four islands talk) | MELODY visiting; show one of the three birds | Cameo | MYSTIC WATER; LUGIA doll after all three | Movie 2 |
| OLIVINE | Captain's house (P2 room) | LAPRAS led his ship through fog; show a LAPRAS | Cameo | LAPRAS doll | Anime |
| CIANWOOD | House 1 (lonely granny) | Letter to her grandson at OLIVINE LIGHTHOUSE, weekly | Delivery, weekly | BERRY JUICE | Cianwood |
| BLACKTHORN | House 1 (dragon clan talk) | Show a DRAGON type you hatched | Collector | DRAGON FANG | Dragon clan |
| ROUTE 34 | Breeder's house (2.0 room) | Show a hatched Pokémon; she checks its egg moves | Service | DESTINY KNOT once | Day-Care |

Note: OLIVINE House 2 asks to *see* a bird you own; it is a movie nod, not the manga bird arc (decision 3). Left as they are: KURT, BILL, the MOVE DELETER, the LAKE OF RAGE MAGIKARP record house, the shiny-colors house, Olivine harbor rooms, and the gift houses that already give something.

## Build order

Seven parts, each its own branch and PR into `hoenn`, in this order:

| # | Part | Size |
|---|---|---|
| 1 | Errand engine + three test buildings (VIRIDIAN herbalist, FORTREE Pokédex aide, NEW BARK lunch run): `errands.json`, the generator, new ask types, the flag range, emulator tests | S–M |
| 2 | Kanto buildings, first half (PALLET to LAVENDER), then second half (CELADON to ROUTE 16) | M each |
| 3 | Hoenn buildings | M |
| 4 | Johto buildings | M |
| 5 | New trades (MAGIKARP, CORPHISH, LUVDISC, shiny HOOTHOOT, DITTO) | S |
| 6 | GREEN, after the first Kanto half so PALLET House 3 is free | M–L |
| 7 | Pass: hint lines pointing at the errands, journal rows, the two-references build check, playtest sheet | S |

Each part ends the usual way (README → "Every part ends with"): release + debug builds, ROM size row, emulator screenshots, debug .ups, docs.
