# Sinnoh visitors: rough cameo plan

Status: **everyone is built (Dec 21, PR #374) and has their own battle picture and walking sprite (Dec 23).** How it works is in `notes/sinnoh-visitors.md`. This was the plan (Dec 20 2026, Aidan: "follow the games and the anime in terms of characterization. Come up with a rough plan for each character you think deserves a cameo"). Each entry below is a starting point for Aidan to cut, swap or approve. Nothing here changes existing scenes until it's approved. Aidan answered the open questions the same day (see "Decisions" at the end): the cast stands, BRIDGETTE stays separate, characters share a scene only if they meet in the games, anime or Pokémon Masters, and only the fan favorites get weekend spots.

## Built so far

**S1, Dec 21 (Aidan: "Can you start making these?"): the visitor engine + JOHTO's five.** Code `src/hoenn_visitors.c`, scripts and texts `data/scripts/hoenn_visitors.inc`, IDs `include/constants/hoenn_events_sinnoh.h`, test `tools/hoenn/emu/playtest23/sinnoh_s1_run.py` (38 checks, all pass).

| Visitor | Where | Days, times | Pokémon beside them | First win gives |
|---|---|---|---|---|
| MAYLENE | CIANWOOD beach by CHUCK's GYM (16,33) | MON/WED/FRI, morning + day | LUCARIO | FOCUS SASH |
| CRASHER WAKE | LAKE OF RAGE's south shore (49,32) | TUE/SAT, day + evening | FLOATZEL | CHOICE BAND |
| FANTINA | ECRUTEAK's dance teacher's house (9,6) | TUE/THU, evening + night | MISMAGIUS | DUSK STONE |
| CANDICE | MAHOGANY, by the north houses (19,13) | WED/SAT/SUN, morning to evening | FROSLASS | ICY ROCK |
| AARON | NATIONAL PARK, the Bug-Catching Contest days (28,26) | TUE/THU/SAT, morning + day | DRAPION | BRIGHT POWDER |

- **How a visit works:** before the JOHTO title they only talk (a first-meeting line, then a second line). After it they ask for a battle (YES/NO), once a week. The first win gives the gift; later wins a rematch line. Teams are 6 Pokémon on the story-trainer progress ladder.
- **Changed from the plan:** FANTINA is in the dance teacher's house, not the DANCE THEATER (the theater's screen had no palette left), and she's out on evenings, not weekends. WAKE's trainer name is WAKE (trainer names hold 10 characters), his lines still say CRASHER WAKE.
- **Not yet (at S1):** the local leaders' mention lines, journal rows and rematches through the Vs. Seeker (S2), the Kanto and Hoenn visitors, and the tier 1 arcs. All but the arcs came in S2–S4 below. Sprites are placeholders (BATTLE GIRL, BLACK BELT, BEAUTY, SKIER, COOLTRAINER for the overworld; HnS pics with their names).
- **IDs (reserved for every Sinnoh part, so other threads stay clear):** a save block of its own in SaveBlock3, flags 0x2B00–0x2B7F (hide +0x00, met +0x20, beaten +0x40, daily 0x2B60, weekly 0x2B70; one slot per visitor, visitor numbers append only) and vars 0x7180–0x7187; save version 12 (older saves load with the block cleared). Trainers append to `LATE_TRAINERS` (978–982 now).

**S2–S4, Dec 21 (Aidan: "Go ahead and do these for me"): mentions, journal, Vs. Seeker, KANTO's three and HOENN's two.** Same files; test `tools/hoenn/emu/playtest23/sinnoh_s2_run.py`.

| Visitor | Where | Days, times | Pokémon beside them | Battles after | First win gives |
|---|---|---|---|---|---|
| ROARK | PEWTER MUSEUM 1F, by the fossils (4,5) | SAT/SUN, morning + day | RAMPARDOS | KANTO title | WEAKNESS POLICY |
| GARDENIA | CELADON, west street (5,31) | MON/WED/FRI, morning + day | ROSERADE | KANTO title | BIG ROOT |
| LUCIAN | SAFFRON, south street (54,33) | TUE/THU/SUN, evening + night | BRONZONG | KANTO title | WISE GLASSES |
| BYRON | RUSTBORO, by the DEVON building (13,17) | MON/TUE/THU, morning + day | BASTIODON | WALLACE beaten | ASSAULT VEST |
| BERTHA | LAVARIDGE, by the hot springs (8,9) | WED/FRI/SAT, day + evening | HIPPOWDON | WALLACE beaten | LEFTOVERS |

- **Mention lines (S2):** one line from the local character, once, as a hint before you've met the visitor: CHUCK (MAYLENE), MORTY (FANTINA), PRYCE (CANDICE), BUGSY (AARON), BROCK (ROARK; they met in the DP anime, so he talks about her as a friend), ERIKA (GARDENIA), SABRINA (LUCIAN), ROXANNE (BYRON, her friend's father), FLANNERY (BERTHA). WAKE has none (no local leader at LAKE OF RAGE; CLAIR's GYM is a town away). Each is a `call HoennSeek_EventScript_VisitorMention<Name>` after the leader's after-battle line; flags 0x2B10 + visitor.
- **Journal (S2):** ten rows `VISITOR_<NAME>` (JOHTO 5, KANTO 3, HOENN 2), heard from a Pokémon Center hint line (`STORY_VISITOR_<NAME>`), found on meeting them, with a `when` so they show on TODAY.
- **Vs. Seeker (S2):** a visitor already beaten this week battles once more a day if you hold the VS. SEEKER (daily flag 0x2B60 + visitor). Without it, the weekly rule stands.
- **Changed from the plan:** GARDENIA stands on CELADON's west street, not by the GYM, and LUCIAN on SAFFRON's south street, not by SABRINA's GYM: both GYM screens had no sprite palette left. BYRON and BERTHA wait for WALLACE (HOENN's league), since HOENN has no earlier title.
- **Trainers:** THALIA_3–5 (ROARK, GARDENIA, LUCIAN), KATELYN_2–3 (BYRON, BERTHA), appended to `LATE_TRAINERS` (983–987).
- **Still to do (at S4):** the tier 1 arcs, tier 3 one-offs, the two weekend spots, real sprites. VOLKNER + FLINT, CYNTHIA and the weekend spots came in S5–S6 below.

**S5–S6, Dec 21 (Aidan: "Go ahead! You are doing great!"): VOLKNER + FLINT, the weekend spots, CYNTHIA.** Same files; tests `tools/hoenn/emu/playtest23/sinnoh_s5_run.py` (27 checks) and `sinnoh_s6_run.py` (18), all pass.

| Visitor | Where | Days, times | Pokémon | Battles after | First win gives |
|---|---|---|---|---|---|
| FLINT | MAUVILLE, by the GAME CORNER (7,15) | MON–FRI, evening + night | INFERNAPE | WALLACE beaten | LIFE ORB |
| VOLKNER | NEW MAUVILLE's generator room (32,6) | MON–FRI, evening + night | LUXRAY | WALLACE beaten and FLINT beaten | CHOICE SPECS |
| VOLKNER + FLINT | NEW MAUVILLE, side by side | same | both | both beaten once | ELECTIRIZER + MAGMARIZER (tag battle) |
| CYNTHIA | RUINS OF ALPH lab (9,6) | MON–FRI, morning + day | none (talk only) | never there | |
| CYNTHIA | SKY PILLAR's door (18,7) | SAT/SUN, morning + day, after WALLACE | GARCHOMP | all three titles | SHINY STONE |

- **VOLKNER + FLINT:** FLINT came to drag his bored friend out of his slump (games and anime); VOLKNER rewires WATTSON's old generator. WATTSON mentions VOLKNER as a hint before you meet him. Once you've beaten both, FLINT stands beside VOLKNER and they ask for a tag battle (you need two Pokémon); it counts as both of their battles that week.
- **Weekend spots** (once met): VOLKNER at KANTO's POWER PLANT back room, FANTINA at VIRIDIAN's CONTEST LOBBY (its BLACK BELT steps out: the room had no palette for both). Each has weekend lines of their own. Weekend talk only; their battles stay on their weekdays.
- **CYNTHIA:** weekdays she studies the UNOWN at the RUINS lab (talk only: legends, the ruins, a nudge toward SKY PILLAR). Weekends after WALLACE she's at SKY PILLAR's door; she battles only once you hold the JOHTO, KANTO and HOENN titles (Lv 86–90: SPIRITOMB, ROSERADE, TOGEKISS, LUCARIO, MILOTIC, GARCHOMP). In SINJOH's lab for the last plate she stands beside STEVEN and says one line (they meet in Masters; STEVEN still leads), only if you've met her.
- **Changed from the plan:** CYNTHIA's SINJOH line is one line after STEVEN's, not a share of his scene. VOLKNER's weekend spot is the POWER PLANT, not his MAUVILLE spot (so he's never in two places).
- **Trainers:** KATELYN_4–5 (FLINT, VOLKNER), LYDIA_2–3 (the duo), LYDIA_4 (CYNTHIA), 988–992. Journal 219–221.
- **Still to do:** see after BARRY below.

**BARRY + PALMER, Dec 21.** Code `src/hoenn_barry.c`, scripts `data/scripts/hoenn_barry.inc`, test `tools/hoenn/emu/playtest23/sinnoh_barry_run.py` (all checks pass).

| Where | When | Win gives |
|---|---|---|
| ROUTE 38 (JOHTO) | 4 JOHTO BADGES, until beaten | QUICK CLAW |
| ROUTE 7 (KANTO) | 4 KANTO BADGES, until beaten | 2 PP UP |
| ROUTE 102 (HOENN) | 4 HOENN BADGES, until beaten | 2 STAR PIECES |
| BATTLE TOWER lobby | all three beaten, weekly | CHOICE BAND |
| PALMER, BATTLE TOWER lobby | BARRY beaten there, weekly | LEFTOVERS |

- **BARRY:** runs into you, threatens a 10-million fine, counts down from ten, talks about his dad nonstop (games and anime). He walks up to you on sight; a loss leaves him there, a win sends him running to the next region. He goes from JOHTO to KANTO to HOENN, one at a time (Dec 22: his lines and the hint lines only fit that order). Hint lines in OLIVINE, CELADON and OLDALE's POKéMON CENTERS.
- **PALMER:** cheerful, proud dad, SINNOH's TOWER TYCOON (his Platinum three: RHYPERIOR, MILOTIC, DRAGONITE). He comes to watch once you've beaten BARRY in the lobby.
- **Changed from the plan:** BARRY's finale is in the BATTLE TOWER lobby, not a FRONTIER room of his own. He waits for four BADGES in each region instead of following you.
- **Trainers:** ISABEL_2–5 (BARRY), LYDIA_5 (PALMER), 995–999. Journal 222.
- **LUCAS + DAWN + PROF. ROWAN (Dec 21):** ROWAN tours ELM's lab (JOHTO CHAMPION), OAK's (KANTO CHAMPION) and BIRCH's (after WALLACE) with LUCAS and DAWN. In each, LUCAS battles you for ROWAN's test, then asks to see an evolution of the lab's kind (friendship, trading, the newer Sinnoh ones) and gives an item for it. After the third, ROWAN gives an EVERSTONE and a DAWN STONE and DAWN stays in LILYCOVE's CONTEST LOBBY as a weekly visitor. Decided: LUCAS is the one who battles in the labs (DAWN cheers, "No need to worry!"), and DAWN's Hoenn battle is a regular visitor battle, not a contest (contests can't be scripted against a set trainer).
- **LOOKER + CHARON (Dec 21):** LOOKER isn't a visitor (the 16 slots are full); `src/hoenn_looker.c` shows him once each region's five JENNY cases are done, in that region's last JENNY city: BLACKTHORN as a hiker, VIRIDIAN as a sailor, PACIFIDLOG as a fisherman (bad disguises, notebook, "Ah, you see through my disguise!", as in the games and anime). He's chasing CHARON, TEAM GALACTIC's escaped scientist. After the third sighting CHARON hides in the MAGMA HIDEOUT 4F, rebuilding a machine; beat him (ROTOM-W, BRONZONG, MAGNEZONE, PORYGON-Z) and LOOKER and JENNY walk in for the arrest, JENNY proud of her first big arrest, CHARON sulking about a child and a rookie. LOOKER gives 2 PP MAX and an ABILITY CAPSULE. Code `src/hoenn_looker.c`, scripts `data/scripts/hoenn_looker.inc`, test `tools/hoenn/emu/playtest23/sinnoh_looker_run.py` (all checks pass). Trainer CYNDY_3 (1004), journal 224, hint lines on the three cities' POKéMON CENTERS. **Changed from the plan:** LOOKER doesn't join a JENNY case; he comes after each region's cases are done, so no case's text changed.
- **The one-offs: PAUL + REGGIE, ZOEY, RILEY (Dec 21):** their own code, `src/hoenn_sinnoh_extras.c` (the visitor slots are full). **REGGIE** (ROUTE 34 DAY-CARE, after the JOHTO title) is PAUL's gentle older brother, a breeder now: he worries PAUL pushes his POKéMON too hard, and once you've beaten PAUL gives a DESTINY KNOT. Talk only (he retired from battling in the anime). **PAUL** (BATTLE FRONTIER dock, after the KANTO title) is cold and blunt, after strength only, ace ELECTIVIRE; a battle a week, no gift. **ZOEY** (LILYCOVE CONTEST HALL, once you've met DAWN) is DAWN's friend and contest rival from SNOWPOINT, cool and fair; she battles after WALLACE, the first win gives a ZOOM LENS. The hall was at its sprite budget, so its SAILOR steps out while she's in. **RILEY** (MT. SILVER with his LUCARIO) is calm and reads your lead's aura (its strongest IV); a battle a week, the first win gives a RIOLU EGG, as in PLATINUM. PAUL and REGGIE are brothers in the anime, so they talk about each other; no other shared scene. PALMER and CHARON were already built with BARRY and LOOKER. Trainers STEVE_2 (PAUL), STEVE_3 (RILEY), CYNDY_4 (ZOEY), journal 225–227, hint lines on the OLIVINE, LILYCOVE and VIRIDIAN POKéMON CENTERS. Test `tools/hoenn/emu/playtest23/sinnoh_extras_run.py`. **Changed from the plan:** RILEY is only at MT. SILVER (not CIANWOOD with MAYLENE: they never meet in the games or anime).
- **The call:** ETHAN or LYRA ring once you're JOHTO CHAMPION: PROF. ROWAN is at ELM's lab, and SINNOH's leaders are here on their days off (`HOENN_CALL_SINNOH`).
- **Still to do:** real walking sprites. The 21 who battle got their own battle pictures on Dec 22 (`notes/sinnoh-visitors.md`, "Sprites").

## Ground rules

- **Characterization comes from both sources.** Each entry lists the traits to keep from the games (DPPt/HGSS/BDSP) and the anime (Diamond & Pearl). Where they differ, the line says which wins.
- **Visitors, not a new story.** Every cameo plugs into systems the game already has: the journal and rumor rows, NPC hints, the weekday/morning/evening schedule (evening starts at 6 PM), leaders' weekend spots (`leader_weekends.json`), OFFICER JENNY's cases, the friend trainers, and the Vs. Seeker for rematches.
- **Never in two places.** A visitor uses days that no leader weekend spot, JENNY case or the Hoenn E4 open house (Sundays) already uses at that spot. A Sinnoh leader stays put on the days they're shown.
- **Gated by progress.** Before a region's league they only talk (lore, hints, a small gift). After it they battle, with teams balanced to that region's level cap. Rematches go through the Vs. Seeker.
- **Woven in (Dec 17 rule).** Each visitor is named by at least two other texts (a local NPC, a hint, a phone call, a journal rumor), read the town's text first, and old lines get variants instead of contradictions.
- **Sprites were placeholders first** (all 24 have their own since Dec 23)**.** The build has no Sinnoh trainer pics or overworlds yet. Each visitor gets a placeholder (Nov 28 rule), with mockups before any real art goes in.
- **Species are fine.** Every signature Pokémon below is in the build's species data (Garchomp, Luxray, Infernape, Empoleon, Bastiodon, Rampardos, Floatzel, Mismagius, Drifblim, Froslass, Abomasnow, Drapion, Hippowdon, Bronzong, Spiritomb, Lucario and others). Gastrodon and Cherrim need their form names checked.

## Who gets a cameo

| Tier | Characters | Why |
|---|---|---|
| 1, a full little arc | CYNTHIA, VOLKNER + FLINT, BARRY, LUCAS + DAWN, LOOKER, PROF. ROWAN | Main characters, or ones that fit a system already in the game |
| 2, one visit + battle | ROARK, GARDENIA, MAYLENE, CRASHER WAKE, FANTINA, BYRON, CANDICE, AARON, BERTHA, LUCIAN | The rest of the Gen 4 leaders and Elite Four |
| 3, small one-offs | PAUL + REGGIE, ZOEY, PALMER, RILEY, CHARON | Anime favorites and side characters with a natural spot |
| Left out | CYRUS, MARS/JUPITER/SATURN, the Platinum partners (CHERYL, MIRA, MARLEY, BUCK) | See the end |

---

## Tier 1

### CYNTHIA (Champion)
- **Keep:** calm, kind, curious; a mythology scholar first and a Champion second. Games: Garchomp and Spiritomb, her grandmother in Celestic Town, notes on Sinnoh's legends. Anime: the cool mentor who gives honest advice without lecturing, and a soft spot for sweets.
- **Where and when:** a three-region research trip about how legends link the regions.
  - JOHTO: RUINS OF ALPH lab, weekday afternoons. She compares the UNOWN here with the ones at Sinnoh's Solaceon Ruins.
  - HOENN: outside SKY PILLAR, then in SOOTOPOLIS, after the Rayquaza story. She talks about Groudon/Kyogre the way she talks about Dialga/Palkia.
  - SINJOH RUINS: in this game STEVEN took her HGSS scene. The two of them do meet in media (Pokémon Masters), so she joins his scene with a line or two (Aidan, Dec 20). STEVEN still leads it.
- **Battle:** none until the last league is done, then one battle at the SKY PILLAR entrance (Garchomp ace, the toughest visitor team). Vs. Seeker rematch once a week.
- **Ties:** STEVEN (Champion to Champion), PROF. ROWAN, the Alph scientists, journal rumor "a blonde woman sketching the ruins".

### VOLKNER and FLINT (Gym Leader + Elite Four)
- **Keep:** VOLKNER is bored because nobody challenges him (games and anime both), so he fiddles with machines. FLINT is his loud, warm best friend with the flame hair who keeps dragging him out to find a good fight.
- **Where and when:** HOENN, MAUVILLE. Volkner is "on vacation" studying WATTSON's city, because he redid Sunyshore's solar walkways himself. Flint stands outside the Game Corner trying to get him to leave the generator room. Weekday evenings.
- **Battle:** after the Hoenn league. First beat FLINT (Infernape ace), then VOLKNER (Luxray ace). Once both are beaten, a double battle against both of them in NEW MAUVILLE (two trainers on the other side, not a partner for you, per Aidan's Dec 5 JENNY rule).
- **Payoff:** Volkner admits it was the most fun he's had since... someone. Flint says "See? Told you!" Journal row closes.
- **Ties:** WATTSON, the Mauville bike shop, a Kanto POWER PLANT worker who heard "some electric guy from Sinnoh" asked about the generators.

### BARRY (rival)
- **Keep:** hyper, always running, crashes into you, threatens to "fine you 10 million!" (games and anime). Proud of his dad PALMER, the Tower Tycoon. Empoleon ace (he picks the starter weak to the player's, but here he just uses Empoleon).
- **Where and when:** he's racing to see every region in a hurry. He shows up in a different town each week, crashes into you, and is gone (a moving journal row like GREEN's "one step ahead" plan, but he's *behind* you and mad about it).
- **Battle:** one per region after its 4th badge, then a final one at the BATTLE FRONTIER with PALMER watching.
- **Ties:** PALMER (tier 3), LUCAS/DAWN. Not BRIDGETTE: she stays separate from real characters (Aidan, Dec 20).

### LUCAS and DAWN (main characters)
- **Keep:** in Platinum the one you don't play as is ROWAN's assistant filling in his Pokédex. Since the player here is ETHAN/LYRA, both come along as his assistants. LUCAS is the careful dex-filler with the red beret. DAWN keeps her anime side: Piplup always out, contests, and "No need to worry!" (in the anime it's always right before something goes wrong).
- **Where and when:** with ROWAN at each professor's lab, then out on routes on set days asking to *see* a Pokémon. Show them a Pokémon they ask for and they give a reward (ties into the living dex).
- **Battle:** LUCAS once per region, at the cap. DAWN at the LILYCOVE CONTEST HALL instead, in contest style, plus one battle after Hoenn's league.
- **Ties:** ROWAN, ZOEY (Dawn's anime rival), BARRY.

### LOOKER (International Police)
- **Keep:** a serious agent who is bad at being secret: introduces himself by his codename, terrible disguises, takes himself very seriously (games). In the anime he works with OFFICER JENNY, which is perfect here.
- **Where and when:** he joins JENNY's cases as an extra visitor, with no new case engine. One sighting per region in a JENNY city after her cases there are done, wearing a different bad disguise each time.
- **Arc:** he's tracking CHARON, a Team Galactic scientist who escaped (Platinum post-game). The trail goes JOHTO → KANTO → HOENN, where Charon is digging through Team Magma's old Groudon notes in the MAGMA HIDEOUT. Last scene: you beat Charon, Looker arrests him, JENNY gets the credit and Looker doesn't mind.
- **Ties:** all three JENNY sisters, ARCHER's torn letter about "stronger ROCKET elsewhere" (Looker says it's not his case, nicely), news on the Vs. Seeker calls.

### PROF. ROWAN
- **Keep:** stern, gruff, older than OAK, studies evolution, tests people before trusting them, cares a lot underneath (games). Same in the anime.
- **Where and when:** "the professors' tour": OAK in PALLET, ELM in NEW BARK, BIRCH in LITTLEROOT, one region at a time. Talk only. Each visit gives a short line about evolution that fits that professor's field.
- **Reward:** after all three visits he gives an EVERSTONE or an evolution item.
- **Ties:** each lab's aide, LUCAS/DAWN, OAK's PC.

---

## Tier 2 (one visit + battle each)

Each one: a spot that fits a local leader or place, talk-only before that region's league, one battle after, Vs. Seeker rematch. A pairing with a local leader is a shared scene only where the two have met in the games, anime or Masters (ROARK and BROCK did in the DP anime); otherwise the visitor just stands at a place that fits and the local character gets one line mentioning them. Each pairing is checked before it's built.

| Who | Keep (games + anime) | Where | Fits because | Ace |
|---|---|---|---|---|
| ROARK | Miner in a hard hat, fossil nerd, friendly; a rivalry with dad BYRON (games). | KANTO, PEWTER MUSEUM, with BROCK | Rock leader meets rock leader, the fossil machine | Rampardos |
| BYRON | Loud, big laugh, proud of his steel and of out-digging his son | HOENN, GRANITE CAVE / RUSTBORO, with STEVEN | Both love stones and steel; DEVON restores fossils | Bastiodon |
| GARDENIA | Cheerful grass lover, very scared of ghosts (games: the Old Chateau; anime too) | KANTO, CELADON, with ERIKA; a gag line if you mention LAVENDER | Grass leaders, perfume shop | Roserade |
| MAYLENE | Barefoot fighter who doubts herself. Anime: lost her confidence after losing to PAUL | JOHTO, CIANWOOD, training with CHUCK | You help her get her nerve back; PAUL can be named | Lucario |
| CRASHER WAKE | Masked wrestler, very loud, big-hearted (games and anime) | JOHTO, LAKE OF RAGE | He uses Gyarados and comes to see the red one | Floatzel |
| FANTINA | Graceful, loves contests and dance, mixes French into her speech | JOHTO, ECRUTEAK DANCE THEATER, with the KIMONO GIRLS and MORTY | Dance + ghosts | Mismagius |
| CANDICE | Peppy, "focus!" on everything (her catchphrase), inspired ZOEY in the anime | JOHTO, MAHOGANY / ICE PATH, with PRYCE | Ice leaders, icy cave | Froslass |
| AARON | Bug-type E4, proud; anime version was cocky and learned humility | JOHTO, NATIONAL PARK on Bug Contest days, with BUGSY | He judges or enters the contest | Drapion |
| BERTHA | Warm grandma, Hippowdon, likes to fuss over young trainers | HOENN, LAVARIDGE hot springs with the old ladies | Grandma + hot springs | Hippowdon |
| LUCIAN | Calm bookworm, always reading, polite | KANTO, SAFFRON, near SABRINA's gym; reading in the PC | Psychic + Psychic | Bronzong |

---

## Tier 3 (small one-offs)

- **PAUL + REGGIE (anime):** PAUL is cold and harsh to weak Pokémon, Electivire ace; his brother REGGIE is a kind breeder. REGGIE stays at the ROUTE 34 DAY CARE. PAUL is at the BATTLE FRONTIER, and a short scene with SILVER mirrors Silver's own old attitude. One battle post-game.
- **ZOEY (anime):** Dawn's contest rival, cool and fair. At the LILYCOVE CONTEST HALL, talks about CANDICE and DAWN.
- **PALMER (games):** Tower Tycoon, cheerful, proud dad. Watches BARRY's last battle at the BATTLE FRONTIER and then battles you once.
- **RILEY (games, Platinum):** calm aura-reader with a Lucario. At CIANWOOD with MAYLENE, or MT. SILVER. Gives a RIOLU egg once (Platinum gives one too).
- **CHARON (games):** only in LOOKER's arc (see above).

## Left out on purpose

- **CYRUS:** he's gone into another world at the end of his story; a cameo would undercut it, and there's no fit with the existing villains.
- **MARS/JUPITER/SATURN:** too much overlap with ROCKET's executives. CHARON alone covers the Galactic leftovers.
- **CHERYL, MIRA, MARLEY, BUCK:** fine characters, but they're about Platinum's Battleground and add little here. Easy to add later as tier 3.

## Gates and costs (rough)

- **Gates:** Johto visitors talk before the Johto league; Kanto ones before Kanto's; Hoenn ones before Hoenn's. CYNTHIA, PAUL and PALMER are post-game only.
- **Count:** about 22 characters, about 26 battles (with rematches through the Vs. Seeker).
- **IDs:** a new visitor flag block, about 22 journal rows (the journal has room since #361), and trainer IDs per region.
- **Art:** about 22 front pics + overworlds, all placeholders first, mockups before real art.
- **Build order (suggested):** a small shared "visitor" table (who, where, days, gate, lines) like `leader_weekends.json`, then Johto's visitors, Kanto's, Hoenn's, then the tier 1 arcs.

## Decisions (Aidan, Dec 20)

1. **Cast:** approved as listed.
2. **BRIDGETTE** stays separate from real characters: her late friends are not BARRY, LUCAS or DAWN.
3. **Shared scenes need a link in media.** Characters share a scene only if they meet in the games, the anime or Pokémon Masters. So CYNTHIA joins STEVEN's SINJOH scene (they meet in Masters); place-based pairings get one mention line, no joint scene.
4. **Weekend spots only for the fan favorites.** Claude's pick, open to change: VOLKNER and FANTINA. Everyone else stays a one-visit cameo.
