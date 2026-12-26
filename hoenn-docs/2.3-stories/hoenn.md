# Hoenn stories, in depth (v4)

Part of the v4 set (`v4-overview.md`, `v4-kanto.md`, this file). Ideas, with a **Built** line under each story once it's in the game (line Hoenn 1, Dec 12: H24, H25, H26, H28, H29; line Hoenn 2: H27, H30, H31, H32; line Hoenn 3: H33, H34, H36; line Hoenn 4: H35, H37, H38; line Hoenn 5a: H39, H40). Entries use the same layout as the Kanto file. Small ones are shorter on purpose.

**Hoenn maps already over the screen baseline** (from `screen_baseline.json`): SLATEPORT, its OCEANIC MUSEUM 1F, MT. CHIMNEY, ROUTES 116, 117 and 123, LILYCOVE's CONTEST rooms. Stories there use indoor maps, existing objects or the next map over, and say so.

**Characters used** are all Emerald's own: GABBY and TY, SCOTT, the BERRY MASTER and his wife, the PRETTY PETAL sisters, the FOSSIL MANIAC and his brother, MR. BRINEY, CAPT. STERN, WALLY and his family (WANDA is his cousin), the WINSTRATES, RYDEL, the MAUVILLE bard, COZMO, LANETTE, the egg lady, FLANNERY's grandfather (mentioned in Emerald), the SHOAL CAVE old man, the DIVING TREASURE HUNTER, the gym leaders and ELITE FOUR.

---

## Story lines that run across Hoenn

### H1–H3. Breaking news (GABBY and TY) ⭐
Emerald's roaming TV crew is on ROUTES 111, 118 and 120 already, and Emerald's TV engine (`src/tv.c`) still runs.

**H1. The first scoop (S–M)**
- **Starts:** talk to them on ROUTE 111. GABBY: "Our producer says interviews are old news. He wants a real story, something nobody's ever filmed!" Needs any 2.0 Hoenn event found (the journal knows).
- **Story:** pick a lead from a list of events you've found (the ABSOL ridge, the WAILORD atoll, the ALTARIA chorus, the desert song). Meet them there at the right time; TY films (a camera flash, a short scene). That week every POKéMON CENTER TV shows the story.
- **Journal:** "GABBY and TY want a scoop. Take them to something you've seen." → "Meet them at the ALTARIA chorus on SATURDAY morning."
- **Reward:** POWER LENS.

**H2. A scoop a week (S each)**
- Every week they want a theme ("something that sings", "something that only happens at night", "something huge"), and any found event that fits counts. That sends players back to the 2.0 events.
- **Reward:** a table by week: a STAR PIECE, a battle held item or a rare berry.

**H3. The interview (S)**
- After five aired scoops, they interview you. Three questions; your answers come back as lines NPCs say around Hoenn ("I saw you on TV! You said your favourite place was LILYCOVE!").
- **Reward:** 2 STAR PIECES.

- **Build:** a TV show type for our scoops (Emerald's TV has show slots; one new show kind with text from a table); a "themes" table in JSON mapping journal entries to themes; GABBY and TY objects follow you to the spot (or wait there, flag). Flags ~8, a var for the weekly theme.
- **Decide:** **one scoop a week** (default) or one a day; **do the TV shows replace any Emerald show?** (Default: they're added, not replaced.)
- **Needs from you:** nothing.

**Built (Dec 23):** H1–H3: eight leads (ALTARIA chorus, night chimes, lanterns, WAILORD lagoon, the H7 skeleton, MUDKIP pond, BAGON, hidden orchard), five themes that take turns, one scoop a week. They wait at the spot whenever the sight is there. ABSOL and the desert song aren't leads (they have their own quests). No POWER LENS: SCOPE LENS, WIDE LENS and ZOOM LENS come first, then STAR PIECES and rare BERRIES. The show is ours, on every HOENN TV; Emerald's shows stay.

### H4–H6. The berry growers ⭐
**H4. The PRETTY PETAL's seeds (M)**
- **Where / who:** `Route104_PrettyPetalFlowerShop` (the sisters).
- **Story:** the shop wants six rare seeds from across Hoenn for a "Hoenn in bloom" display: one on ROUTE 119 after rain, one buried in ROUTE 113's ash (a sparkle in the ash after a MOLTRES flyover), one on MT. PYRE's slope at night, one from the BERRY MASTER (H5), one from FORTREE's treetops, one from the SAFARI. Each is a hidden item that only appears under its condition.
- **Journal:** "The PRETTY PETAL wants six rare seeds: 4 of 6. Next: ROUTE 119, after rain."
- **Reward:** SHINY STONE; **the shop then sells EV-reducing berries** (POMEG, KELPSY, QUALOT, HONDEW, GREPA, TAMATO).
**H5. The BERRY MASTER's garden (S–M)**
- **Where / who:** `Route123_BerryMastersHouse`, his wife, the berry patches outside (ROUTE 123 is over the screen baseline, so no new objects outside: the patches are already soil tiles).
- **Story:** he hurt his back. Three days of looking after his patches: water (the WAILMER PAIL), pick, replant. His wife has a line each day about him being a bad patient.
- **Reward:** 6 EV-reducing berry seeds of your own; afterwards one rare berry a day from him.
**H6. A treehouse for two (S)**
- **Where / who:** FORTREE; a newlywed couple; a new treehouse building (a P4 interior).
- **Story:** FORTREE builds a treehouse for the couple. Bring the PRETTY PETAL's flowers and TROPIUS's fruit for the housewarming.
- **Reward:** SHELL BELL; the treehouse opens to visit.
- **Build (line):** hidden items with conditions (weather, time: the hint engine's conditions), a 3-day daily-flag chain, one P4 room in FORTREE. Flags ~12.
- **Decide:** **which six seeds and where** (Claude picks); **does the BERRY MASTER's garden need the WAILMER PAIL** (yes, HnS has the SQUIRTBOTTLE / pail).
- **Needs from you:** a yes on the FORTREE treehouse room mockup.

**Built (Dec 23):** H4: sprouts on the ground, ROUTE 119's on its rain day, the BERRY MASTER's after H5. H5: four wet patches on three days. H6: LEIF and WILLA, a treehouse on FORTREE's long bridge (Aidan liked the mockup).

### H7–H8. Hoenn's lost history
**H7. The FOSSIL MANIAC's brother (M)**
- **Where / who:** `Route114_FossilManiacsHouse`, `Route114_FossilManiacsTunnel`, `DesertUnderpass`.
- **Story:** the brother has dug in the DESERT UNDERPASS for years. Now he's hit something huge. Three rooms of ROCK SMASH rubble; in the last, the outline of a big skeleton in the wall, and a dark stone beside it.
- **Reward:** BLACK AUGURITE; a ROOT or CLAW FOSSIL (your pick, the other later). This doesn't break the Dec 11 fossil plan (Hoenn keeps ROOT and CLAW): it adds a second way to get them.
- **Decide:** **second fossil source: OK?** (Default yes.)
**H8. A new exhibit (M)**
- **Where / who:** `SlateportCity_OceanicMuseum_2F` (2F, since 1F is over budget), ROUTE 124's trench.
- **Story:** the museum wants the skeleton and a match from the sea: a RELICANTH-age fossil from the trench floor (dive at night, past the trench guardians' spot).
- **Reward:** 2 STAR PIECES and the exhibit (a display bg event on 2F).
- **Build:** rubble objects, a museum bg event that changes, a dive spot item.
- **Needs from you:** nothing.

**Built (Dec 23):** H7: three rockfalls shut the skeleton in, in the DESERT UNDERPASS's lower path. The other FOSSIL comes after H8. H8: a sea lily slab on ROUTE 124's trench floor, at night.

### H9. SCOTT's scouting ⭐ (M)
- **Where / who:** SCOTT (`BattleFrontier_ReceptionGate_hns` has him); he travels to five Hoenn places.
- **Starts:** after WALLACE. SCOTT: "I've watched a lot of trainers. I want to see how you think, not just how hard you hit."
- **Story:** five tests, each a battle with a rule, in five places (one per week or all at once):
  1. **One Pokémon only** (RUSTBORO's gym door): a 1-vs-3.
  2. **Under Lv 50** (FALLARBOR): levels capped for the battle (the FRONTIER's level-50 mode exists).
  3. **Caught in Hoenn only** (LILYCOVE): a party check before.
  4. **No items** (MOSSDEEP): bag locked for the battle.
  5. **A double with a stranger** (EVER GRANDE): a partner double with a random trainer.
- **Reward:** 3 STAR PIECES; SCOTT's FRONTIER lines change ("You're the one I told everyone about").
- **Build:** each rule reuses something the FRONTIER code already does (level cap, item ban). Five trainer slots.
- **Decide:** **one test a week** or any order any time (default: any order).
- **Needs from you:** nothing.

**Built (Dec 23):** SCOTT asks from his house at the BATTLE FRONTIER; any order, losing costs nothing. RUSTBORO is one against two; MOSSDEEP's rule is that nobody faints (no items couldn't be checked reliably).

### H10–H12. Under the sea
**H10. The bottle notes ⭐ (M)**
- **Where / who:** bottles (item-ball objects with a bottle look, or bg events) on beaches of ROUTES 105, 109, 128, 132, 134; a stranded fisherman on a sea-route islet.
- **Story:** each note describes what he can see from his islet: "a rock like a WAILORD to the east", "the PACIFIDLOG rafts, tiny, to the south", "a tall white tower when the fog lifts" (SKY PILLAR). Read all five, and you can work out where he is (ROUTE 131's west islet). He's been fishing and fine, but his boat sank.
- **Ending:** BRINEY's boat (if *One more sail* is done) or the AQUA rescue crew picks him up.
- **Reward:** TM113 TAILWIND; he moves to DEWFORD and joins the fishing derby (H12).
- **Decide:** **the five notes in order** or any order (default: any order; the fifth one you read says where).
**Built (sea, Dec 23):** any order. Each note is written on a piece of his torn sea chart, so a boat needs all five to get in.
**H11. The diver's map (M)**
- **Where / who:** the DIVING TREASURE HUNTER (`Route124_DivingTreasureHuntersHouse`, Emerald's shard trader).
- **Story:** he sells you a map of sunken things on ROUTES 124, 126 and 127: five dive spots marked. Each has a hidden item.
- **Reward:** BIG PEARLS, a PEARL STRING, a FOCUS SASH.
**Built (sea, Dec 23):** as designed; the map costs ¥5,000 and there's a STAR PIECE too.
**H12. The fishing derby ⭐ (M)**
- **Where / who:** DEWFORD's fisherman (the OLD ROD man).
- **Story:** every week, the biggest of one species on one sea route ("the biggest TENTACRUEL on ROUTE 107"). Bring it in; he measures it. Emerald's SEEDOT/LOTAD size record code (`src/pokemon_size_record.c`) measures any species.
- **Reward:** weekly table: BIG PEARL, a STAR PIECE, a weather rock; the first win gives the POWER BELT.
- **Build:** a week → species/route table; the size code generalised to a var species.
- **Decide:** **one species a week** (default).
- **Needs from you:** nothing for all three.
**Built (sea, Dec 23):** nine species and routes in turn. A Pokémon wins at the size only a third of them reach, not by beating the last one you showed.

### H13–H15. The old sailor ⭐
**H13. PEEKO's flight (M)**
- **Where / who:** MR. BRINEY (`Route104_MrBrineysHouse`), PEEKO (WINGULL object), ROUTES 104–106 beaches, DEWFORD's cliff.
- **Story:** PEEKO flew off in a storm. Follow its feathers: the follow-the-lights engine with a WINGULL that lands at each stop. The trail ends on DEWFORD's cliffs: PEEKO has a mate and a nest.
- **Reward:** TM101 AQUA TAIL, MYSTIC WATER; two WINGULL at BRINEY's house afterwards.
**Built (sea, Dec 23):** two beaches, then the nest from the water. BRINEY also gives a free lift between ROUTE 104 and DEWFORD from the start.
**H14. One more sail (M–L)**
- **Story:** BRINEY wants one last voyage. Timber from PETALBURG WOODS (a CUT tree that drops wood), sailcloth from SLATEPORT's market, a rudder from STERN's shipyard (needs H16 started). Then you sail with him (the S.S. TIDAL's "watch the voyage" shot engine, with BRINEY's boat). A storm hits near PACIFIDLOG.
- **Reward:** **BRINEY's boat route**: ROUTE 104, DEWFORD, SLATEPORT, PACIFIDLOG, any time.
**Built (sea, Dec 23):** as designed; four shots at sea, the last in the storm.
**H15. PACIFIDLOG adrift (M)**
- **Story:** after the storm, three rafts drifted out on ROUTES 131/132's currents with families aboard. SURF out to each and tie it on. Each family has a small problem (a scared AZURILL won't jump across; a fishing rod lost in the current; a kid who wants to stay adrift).
- **Reward:** a WAILORD doll; OFFICER JENNY (PACIFIDLOG) and the raft girl react.
- **Build:** a raft object that moves (or three raft spots as metatile groups), current tiles already exist, BRINEY's ferry menu.
- **Decide:** **BRINEY's boat route stops** (default the four above).
- **Needs from you:** nothing.
**Built (sea, Dec 23):** the rafts are painted on the water, two tiles wide, and you help from your Pokémon's back. The game has no WAILORD doll, so it's a WAILMER DOLL. JENNY doesn't mention it.

### H16–H17. STERN's deep
**H16. Salvage rights (M)**
- **Where / who:** CAPT. STERN (`SlateportCity_SternsShipyard_1F`), an AQUA rescue crew (P10), ROUTE 128's dive spot, the SEAFLOOR CAVERN's flooded entrance.
- **Needs:** ARCHIE's quest done, DIVE. Too early: "My sub's at the bottom of the sea, and AQUA's the only one who knows where. You'd need to be on their good side, and able to DIVE."
- **Story:** recover the hull plate, the engine and the log from three dive spots. The log isn't ARCHIE's: it's from STERN's grandfather's expedition fifty years ago, and names the ship it launched from.
- **Reward:** DEEPSEATOOTH or DEEPSEASCALE (your choice), a rudder for H14.
**Built (sea, Dec 23):** as designed; the ship is the S.S. CACTUS, today's ABANDONED SHIP. STERN stands in his shipyard for it.
**H17. The last passenger (S–M)**
- **Where / who:** the ABANDONED SHIP at night, a DUSKULL with a bell, the museum's passenger list (2F).
- **Story:** one name on the list was never crossed off: a boy who stayed aboard with his DUSKULL. Read the name out to the DUSKULL on the deck at night. It rings the bell once and fades.
- **Reward:** REAPER CLOTH; the sealed cabin opens: TM103 POWER GEM inside.
- **Decide / needs:** nothing.
**Built (sea, Dec 23):** the list is on the MUSEUM's records computer. Every cabin is already open, so the sealed cabin became the boy's locked sea chest on 1F.

### H18–H20. WALLY's way
**H18. The long way home (M)**
- **Where / who:** WALLY (BIRCH's lab), his cousin WANDA and uncle (`VerdanturfTown_WandasHouse`), RUSTURF TUNNEL, his parents (`PetalburgCity_WallysHouse`).
- **Story:** WALLY wants to visit his parents. Walk him through RUSTURF at his pace (he stops to rest every 20 steps; a WHISMUR scares him). Battle him outside PETALBURG. His parents aren't sure he should be a trainer; he tells them himself.
- **Reward:** SOOTHE BELL.
**H19. The air at LAVARIDGE (S–M)**
- **Story:** WALLY's mother asks for something for his breathing. LAVARIDGE's herbalist (`LavaridgeTown_HerbShop`) knows a remedy: a REVIVAL HERB from ROUTE 119 after rain, and hot-spring steam, but a CAMERUPT won't leave the spring. A film crew shooting there says it's their star and it won't come out until it's "happy with the light" (from the anime's *Lights, CAMERUPT, Action!*): find it a SUNNY DAY or an evening.
- **Reward:** the herb shop sells REVIVAL HERB and ENERGY ROOT from then on.
**H20. VICTORY ROAD (M)**
- **Story:** WALLY calls: he's going into VICTORY ROAD alone. Find him halfway, then battle him at the far end. His GARDEVOIR won't give up (the manga's WALLY and his RALTS).
- **Reward:** DAWN STONE ("for when you need it"); WALLY moves to EVER GRANDE's PC and offers a weekly rematch.
- **Build:** follow code (WALLY walks behind you), his existing trainer at new levels.
- **Decide:** **WALLY's team at the end** (Claude scales his Emerald team on the ladder).
- *Built (Dec 23): as designed. The HERB SHOP already sold the planned reward, so it adds BIG ROOT, MENTAL HERB, WHITE HERB and POWER HERB. His last team is Lv 86–89.*
- **Needs from you:** nothing.

### H21–H23. MOSSDEEP launch
**H21. Gulls on the pad (S)**
- **Where / who:** `MossdeepCity_SpaceCenter_1F`, WINGULL on the pad outside.
- **Story:** WINGULL nested on the launch pad. Coax each pair off differently: a POKéBLOCK, casting a rod near them, a WAILMER splash (your WAILMER follower or a borrowed one).
- **Reward:** STAR PIECE.
**H22. Moon over MOSSDEEP (S–M)**
- From the anime's *Crazy as a Lunatone*: a LUNATONE floats into the SPACE CENTER at night and stares at the telescope. Lead it back to METEOR FALLS (follow code, night only).
- **Reward:** TM120 SIGNAL BEAM, MOON STONE.
**H23. Countdown ⭐ (M–L)**
- **Needs:** H21, H22, and K28 (WATTSON's battery). A guidance chip from DEVON (RUSTBORO) too.
- **Story:** launch day is the first SUNDAY after you bring both parts. The island gathers outside: a countdown, screen shake, smoke, cheering. The LUNATONE watches from the roof.
- **Twist:** that night DEOXYS's signal is twice as strong (its journal entry gets a line).
- **Reward:** COMET SHARD; a launch every fourth SUNDAY afterwards (a smaller scene).
- **Build:** the launch itself has no rocket sprite in the game. Options: off-screen (smoke rising from behind the SPACE CENTER, shake, a light streak), or a new rocket sprite.
- **Decide:** **off-screen launch** (default) or a rocket sprite.
- *Built (Dec 23): H21–H23, with the off-screen launch. Nothing in H18–H23 needs H1–H17.*
- **Needs from you:** a rocket sprite only if you want it seen.

---

## LITTLEROOT, OLDALE and ROUTES 101–103

### H24. BIRCH's lost pages (S)
BIRCH was chased up a tree again by a ZIGZAGOON, and his notebook blew all over ROUTES 101–103. Six pages (hidden items that are notes). Each page is a short note about a Pokémon there, which goes into the journal's found text. **Reward:** MACHO BRACE.
**Built (Hoenn 1):** the pages are search spots (press A), two on each route; BIRCH counts them. The notes' text isn't in the journal (the entry tracks how many).

### H25. The twins' race (S)
The twins on ROUTE 103 race their WINGULL along the beach every morning and argue about who won. Be the judge three mornings; they never agree, and on the third they decide to race you instead (a double). **Reward:** SOFT SAND.
**Built (Hoenn 1):** MIA and PIA on the open grass at ROUTE 103 (12–13,8–9), by the route sign (the beach east of the bridge was over the screen budget); WINGULL races are a short movement, the judge's pick never counts.

### H26. May's mother's recipe (S)
May's mother (NORMAN's house in LITTLEROOT) is making POKéBLOCKS for MAY's return and needs three berries LITTLEROOT doesn't grow. **Reward:** a stack of POKéBLOCKS; MAY mentions it on the phone.
**Built (Hoenn 1):** PECHA, CHERI, LEPPA; five POKéBLOCKS (2 pink, 2 red, 1 gold) and MAY's old case if you have none. MAY's phone line is left for a later call line.

---

## PETALBURG and PETALBURG WOODS

### H27. The GYM trainer who wanted to breed ⭐ (S–M)
- **Where / who:** one of NORMAN's GYM trainers; NORMAN; a new PETALBURG breeder's room (a P4 interior, or an existing PETALBURG house).
- **Story:** he wants to quit and become a breeder and is scared to tell NORMAN. Help him prove he knows how: show NORMAN a Pokémon of yours with max friendship. NORMAN lets him go: "A good trainer knows when he's found something better to do."
- **Reward:** he opens shop and **sells all six POWER items**.
- **Decide:** **sell the POWER items** (default) or give them away one a week.
- **Needs from you:** a yes on the shop room if it's a new one.

**Built (Hoenn 2):** RANDALL, the GYM's 1F trainer, once you have NORMAN's BADGE; NORMAN checks your lead's friendship (max). His shop is PETALBURG's house 1 (an existing room, so no new interior); he sells all six POWER items.

### H28. The DEVON researcher, lost again (S)
The researcher from Emerald's opening is back in PETALBURG WOODS studying SLAKOTH, and lost. Walk him out (follow code). **Reward:** QUICK CLAW; he goes back to DEVON and mentions you there.
**Built (Hoenn 1):** NPC followers are off in this save layout, so he follows unseen and catches up at the north exit; another exit loses him. The DEVON mention is left for RUSTBORO's line.

### H29. The SHROOMISH ring (S)
After rain, SHROOMISH stand in a ring in a clearing. Step into the middle at the right moment (when they're facing in) and they bounce away, leaving a BIG MUSHROOM (sometimes a BALM MUSHROOM). Repeats on rain days.
**Built (Hoenn 1):** three SHROOMISH (open to the south) on ROUTE 104's special weather day; two of the three must face in. BALM one time in four; once a rain day.

---

## RUSTBORO and RUSTURF TUNNEL

### H30. The lost DEVON courier (S)
An homage to Emerald's opening: a DEVON courier dropped a package on ROUTE 116. Inside: a prototype TM case. **Reward:** 2 STAR PIECES and a DEVON prototype: a SCOPE LENS.
**Built (Hoenn 2):** the courier waits on ROUTE 116 by the TUNNELER's house; the package is a box in the west grass, guarded by the ZIGZAGOON that scared him (since Dec 25; it was an unmarked search spot). The case isn't a key item: the reward is given on the spot.

### H31. The class that wouldn't listen (S–M)
From the anime's *Gonna Rule the School!*: ROXANNE teaches at the TRAINER'S SCHOOL (`RustboroCity_PokemonSchool`) on a weekday. A show-off student thinks battles are type charts. She asks you to battle him with a Pokémon his type chart says should lose; win anyway. **Reward:** an EXPERT BELT.
**Built (Hoenn 2):** TUESDAY mornings after ROXANNE's BADGE (her GYM stands empty then). "Should lose" = your lead is weak to ROCK or GROUND; the student (NICOLAS) has a GOLEM and a RHYDON.

### H32. WANDA's tunnel ⭐ (S–M)
- **Where / who:** WANDA and her boyfriend (`VerdanturfTown_WandasHouse` and RUSTURF TUNNEL); WALLY is WANDA's cousin.
- **Story:** her boyfriend dug RUSTURF by hand to reach her. Now he wants to propose and dropped the ring in the tunnel's rubble. ROCK SMASH the right rocks (three rocks; WHISMUR in the way).
- **Reward:** a slice of wedding cake (a RARE CANDY); WALLY's at the wedding if H18 is done.

**Built (Hoenn 2):** the three rocks show in RUSTURF's east end once he's asked; the WHISMUR naps against the third (talk to it first). He proposes on the spot. WALLY's line came with H18.

---

## DEWFORD and GRANITE CAVE

### H33. The cave tour (S)
A DEWFORD kid runs tours of GRANITE CAVE now that STEVEN doesn't come. A tourist got lost in the dark: use FLASH and find them. **Reward:** EVERSTONE.

**Built (Hoenn 3):** the tour kid stands on DEWFORD's north path; the tourist is on GRANITE CAVE B1F (14,22) once he's asked, and only answers with FLASH on (no light = she can't see you). Leading her out is a fade, not a follower.

### H34. BRAWLY's surf school (S)
BRAWLY teaches surfing on ROUTE 109 at weekends. A student got pulled out by ROUTE 108's currents; SURF out and bring them back. **Reward:** MUSCLE BAND.

**Built (Hoenn 3):** BRAWLY asks at his weekend spot on ROUTE 109 (his spot script calls the story first, through `leader_weekends.json`'s `chain`). The student floats on ROUTE 108 (47,9) on weekends only, while BRAWLY teaches; talk to him from the water and he's towed back.

### H35. DEWFORD's trendy phrase (S, ongoing)
Emerald's trend engine (`src/dewford_trend.c`) still runs. Once a week a new phrase, and NPCs in five towns say it in a line. You can set it once at DEWFORD HALL. **Reward:** none: a town that talks.

**Built (Hoenn 4):** the trend boy is DEWFORD's own TRENDY PHRASE boy outside (Emerald's HALL keeps its own trend board). Each week (on the first map load of a new week) a phrase is rolled from Emerald's word lists and put first in the trend table, so DEWFORD's own people say it too. He shows it, then asks if you have something better: YES opens the EASY CHAT trend screen; your phrase holds for the rest of the week, then a new one rolls. The five towns are SLATEPORT, MAUVILLE, RUSTBORO, FORTREE and LILYCOVE: one person in each says the phrase on every other talk, their own line in between.

---

## SLATEPORT

### H36. The SEASHORE HOUSE recipe (S)
The SEASHORE HOUSE (`Route109_SeashoreHouse`) wants a summer drink. Bring berries from ROUTE 109's beach; three tasters battle you about it. **Reward:** TM116 GUNK SHOT ("the first batch went wrong"), SODA POP.

**Built (Hoenn 3):** the berries are an ORAN, a PECHA and a SITRUS. The tasters are the house's own regulars (DWAYNE, JOHANNA, SIMON), but the curation had made them non-battlers, so the owner runs three new story battles back to back (story trainer slots NICOLAS_3, MADELINE_3, NICOLAS_4) and gives Emerald's 6 SODA POP with the TM; before this the SODA POP could never be won. Lose one and you start over from DWAYNE.

### H37. The name rater's mix-up (S)
`SlateportCity_NameRatersHouse`: he swapped two Pokémon's records and both owners are on their way. Fix the files before they meet (talk to each in the right order). **Reward:** RARE CANDY.

**Built (Hoenn 4):** no timer: the owners don't meet. The sailor in the POKéMON CENTER (WINGULL) and the gentleman in the shipyard house (ZIGZAGOON) each give a clue about their Pokémon's name, then the NAME RATER asks which one is BREEZE (WINGULL, from the sea wind); the other is SCRUFFY. A wrong pick costs nothing, he asks again. Afterwards everyone goes back to their own lines.

### H38. A SKITTY in the market (S)
A SKITTY steals yarn from the market stalls. Follow it (follower sprite, a short chase) to a box on the beach. **Reward:** SILK SCARF. SLATEPORT is over budget: the SKITTY replaces a stall NPC's pet object, no new object.

**Built (Hoenn 4):** the doll clerk asks; the SKITTY by the stalls (the pet that was a ZIGZAGOON) has the yarn and bolts south when you look at it. It then waits on the beach by the steps (29,58) until you search the crate next to it (31,58): SILK SCARF. Back at the clerk, the SKITTY goes home. Not a follower: followers are off for NPCs in this save layout. The people's-pet generator re-dealt SLATEPORT's other pets and gave the effort-ribbon woman a SWABLU; the screen budget still passes.

---

## MAUVILLE, ROUTE 110 and NEW MAUVILLE

### H39. The lights go out in MAUVILLE (M)
- From the anime's *Watt's with Wattson?*: MAUVILLE loses power every night; WATTSON laughs. In NEW MAUVILLE (`NewMauville_Inside`), an ELECTRIKE pack moved into the generator room and eats the power.
- **Story:** find the pack, battle the leader (scaled wild), and move them to ROUTE 118's grass (the ELECTRIKE follow you out).
- **Reward:** TM119 THUNDER FANG. **Unlocks** K28 (the bet).

**Built (Hoenn 5a):** WATTSON asks after his THUNDERBOLT talk; MANECTRIC and three ELECTRIKE sit in the generator room behind NEW MAUVILLE's switch doors; beating MANECTRIC (it can't be caught) takes you and the pack to ROUTE 118's grass east of the river. `FLAG_HOENN_LIGHTS_DONE` is K28's hand-off.

### H40. WATTSON's apprentice (M)
A young engineer wants to run NEW MAUVILLE one day. The switch puzzle is miswired after the ELECTRIKE chewed it. Re-route the power room by room (Emerald's switch tiles). **Reward:** AIR BALLOON, CELL BATTERY.

**Built (Hoenn 5a):** the apprentice waits in NEW MAUVILLE's entrance once the pack is gone. Three chewed panels (the west office, the middle lab, by the entrance) only take while the switch has their circuit live (BLUE, GREEN, BLUE); a dead circuit sparks.

### H41. RYDEL's record (S)
RYDEL (`MauvilleCity_BikeShop`) keeps a time-trial board for ROUTE 110's CYCLING ROAD. Same timer as K21. **Reward:** weekly item; a bike decoration for beating both records.

**Built (Hoenn 5b):** RYDEL tells you about the board once you have three Hoenn BADGES. The timer is Emerald's own ROUTE 110 challenge (the north gate starts it on a bike in R gear, the man at the south end times it), not K21's play-time clock: the gates already ran it. A finished run goes on RYDEL's board (`HoennRydelRunDone`, a hook in `FinishCyclingRoadChallenge`) until you show him. The weekly target turns over four (time, bumps, prize: 20.0 s/10 CARBOS, 16.0 s/5 PP UP, 25.0 s/0 CARBOS, 14.0 s/20 STAR PIECE). His records, 11.0 s flat out and 14.0 s with no bumps, are guesses for the playtest. The "bike decoration" is a PONYTA DOLL (dolls are the decoration a story can give).

### H42. The bard's new song (S–M)
MAUVILLE's old bard (Emerald's `mauville_old_man.c`) writes a song about you from a word you pick in each of six towns (a list menu of words tied to each town). He sings it next time; it plays once on the radio. **Reward:** TM111 ENCORE.

**Built (Hoenn 5b):** the words come from the welcome signs of RUSTBORO, DEWFORD, SLATEPORT, LAVARIDGE, FORTREE and LILYCOVE (three words a town, a menu at the sign). Emerald's old man is the bard for only one player in five (his job comes from the trainer ID), so anyone else meets a visiting bard in MAUVILLE's POKéMON CENTER; there's never two. The song is two verses with the SING sound; HOENN SOUND plays it once on the POKéGEAR radio (segment `BARD_SONG`).

---

## VERDANTURF, ROUTES 116–117

### H43. The VOLBEAT light show ⭐ (S)
FRIDAY nights, VOLBEAT and ILLUMISE dance over ROUTE 117's pond. One VOLBEAT can't light up. Find it a flower dusted with SILVERPOWDER (from the PRETTY PETAL). **Reward:** TM114 BUG BUZZ; the show is on every week. *Screen budget:* ROUTE 117 is over, so the show uses the route's existing night objects (Emerald's twins and day-care area are gone; checked at build).

**Built (Hoenn 6):** ROUTE 117 was over its object budget, so the show takes no new objects: on FRIDAY nights (dusk to dawn) the four Pokémon in the day-care yard are redrawn and moved for the night (`HoennVolbeatShowPrepare` rewrites the map's RAM templates before they spawn). A VOLBEAT and two ILLUMISE dance over the north pond; the fourth, a VOLBEAT, sits on the bank at (21,3). Talking to it sends you to the PRETTY PETAL, whose owner dusts a flower (no item: a flag). Held out on a FRIDAY night, its tail lights; the owner then gives TM114 BUG BUZZ. Other nights the yard Pokémon are themselves.

(WANDA's tunnel is H32; WALLY's story starts here too.)

---

## ROUTE 111 (the desert) and ROUTE 112

### H44. The NUMEL caravan ⭐ (M–L)
- **Story:** at dawn, a line of NUMEL crosses the desert from ROUTE 111 toward LAVARIDGE. Walk behind them (GO-GOGGLES) and they lead you to a hidden oasis.
- **The oasis:** a small new map (a pool, a palm, a few rare wild Pokémon: a NUMEL family, CACNEA at night, a rare TRAPINCH), composed from ROUTE 111's tiles.
- **Reward:** the oasis; SOFT SAND, HEAT ROCK.
- **Build:** the follow-the-lights engine with NUMEL objects; a new composed map (`gen_hoenn_composed_maps.py`); a wild table.
- **Decide:** **the oasis's wild Pokémon** (Claude picks, keeping the 2.0 distribution rules).
- **Needs from you:** a yes on the oasis map mockup.

**Built (Hoenn 7):** the oasis is built as the mockup shows (Brock's default). One NUMEL waits by the old lady's rest stop on mornings until the oasis is found, and walks the follow-the-lights engine south through the sandstorm (44 steps, 8 stops). Fall more than 11 tiles behind and it plods back to its start. At the end it scrapes open a crack in the cliff at (34,102), which stays open; the crack warps into `Route111_Oasis_hoenn` (28x22, composed from ROUTE 111's tiles). Inside: CAMERUPT gives SOFT SAND and a HEAT ROCK once, three NUMEL drink at the pool. Wild Pokémon Lv 42–48: NUMEL, CACNEA, SANDSHREW, CAMERUPT, TRAPINCH (rare), CACTURNE at night; BARBOACH/WHISCASH in the pool. Hint: the rest stop's old lady.

### H45. The WINSTRATES' anniversary (S)
The WINSTRATES (`Route111_WinstrateFamilysHouse`) are celebrating. Their daughter VICTORIA has been training in Kanto; bring her letter from VERMILION's port. **Reward:** a weekly four-battle family rematch; a WIDE LENS.

**Built (Hoenn 6):** VICTORIA is the mother in Emerald, and VICTOR says his son took the LEAGUE challenge, so the letter is from their son. VICTOR asks once you've beaten the four on ROUTE 111; VERMILION port's woman has the letter; VICTOR gives a WIDE LENS. The weekly match is four back-to-back battles (story trainers, the progress ladder) once a week.

### H46. The cable car's day off (S)
On ROUTE 112's rain day the cable car (`Route112_CableCarStation`) stops, and a family is stuck at the top. Walk them down JAGGED PASS. **Reward:** LAVA COOKIES.

**Built (Hoenn 6):** ROUTE 112 got a weather cycle for this (rain, offset 2, `weather_cycles.json`), so it also has its rain wild tables. On that day both attendants say the cable car is closed; ROUTE 112's lets you ride the staff car up while the family (a mother and daughter) is still stuck. Say YES and they follow you (a flag: NPC followers are off); they wait in ROUTE 112's station and give 6 LAVA COOKIES. Leave the way down (MT. CHIMNEY, its station, JAGGED PASS, ROUTE 112 and its station) and they go back up.

---

## FALLARBOR, ROUTES 113–115

### H47. The glassblower's orders (S, weekly)
The glassblower (`Route113_GlassWorkshop`) takes orders from people around Hoenn. Each week one needs delivering (a WHITE FLUTE to a girl in LILYCOVE). **Reward:** ash discounts; a glass decoration after five.

### H48. The meteorite thief (M)
From *Fight for the Meteorite*: COZMO's new meteorite goes missing; people blame MAGMA (they didn't do it). Tracks lead to METEOR FALLS: a SOLROCK took it back. Return it to COZMO, or leave it with the SOLROCK. **Reward:** TM121 SPIKES; COMET SHARD either way.

### H49. ROXANNE's field trip (S)
On her ROUTE 114 weekend, ROXANNE takes students to METEOR FALLS. Help them find three kinds of rock (three bg events). **Reward:** HARD STONE, SMOOTH ROCK.

**Built (Hoenn 8):** H47: with the SOOT SACK, the glassblower has one order a week; the five customers take turns (LILYCOVE's woman by the DEPT. STORE, WHITE FLUTE; FALLARBOR's girl, BLUE; VERDANTURF's twin, YELLOW; FORTREE's man, RED; MOSSDEEP's woman by the SPACE CENTER rock, BLACK). The flute isn't an item: the order is a var. Each delivery pays 100 ash into the SOOT SACK; the fifth also gives a GLASS ORNAMENT. Hint: the workshop's boy. H48: starts on your first talk with COZMO after the meteorite reached the SPACE CENTER. FALLARBOR's expert blames MAGMA; MAGMA's camp scientist on MT. CHIMNEY saw a SOLROCK float toward METEOR FALLS. The SOLROCK sits by the crater in METEOR FALLS 1F (14,21). Take the meteorite (the SOLROCK floats off) or leave it (it stays there for good); COZMO gives TM121 and a COMET SHARD either way. H49: ROXANNE asks at her ROUTE 114 weekend spot; her student waits by the crater on her weekends; the three rocks are signs on the crater (12,21), a boulder by the falls (3,22) and a pillar (9,24). Reward HARD STONE and SMOOTH ROCK. Hint: RUSTBORO school's lass.

(COZMO's moon rock is K29; LANETTE's link is K26.)

---

## LAVARIDGE, JAGGED PASS and MT. CHIMNEY

### H50. FLANNERY's grandfather ⭐ (M)
- **Who:** FLANNERY's grandfather, LAVARIDGE's leader before her (Emerald mentions him). An OLD MAN or EXPERT sprite.
- **Story:** he comes home from his travels to see if she's ready. FLANNERY asks you to spar with her for a week (three battles on three days). Then he battles her and you watch (a scripted exchange, no battle screen), then he battles you.
- **Reward:** TM118 FIRE FANG, CHARCOAL; FLANNERY's weekend lines change.
- **Decide:** **a generic sprite** (default) or a sprite of his own.
- **Needs from you:** his sprite only if you want one.

### H51. The egg lady's second egg (S)
The old woman who gave a WYNAUT egg has another, from a CHANSEY she cared for. **Reward:** the egg (HAPPINY), OVAL STONE, DESTINY KNOT.

### H52. The pearl and the SPOINK (S)
A SPOINK on JAGGED PASS lost its pearl and is fading (it must keep bouncing). A GRUMPIG in LAVARIDGE's hot spring has it and wants a battle for it. **Reward:** the SPOINK stays in LAVARIDGE as a town pet; SHELL BELL.

### H53. The LAVA COOKIE stand (S)
The cookie seller is out of flour. Bring some from FALLARBOR. **Reward:** a box of LAVA COOKIES each week. *Screen budget:* MT. CHIMNEY is over, so the seller is the existing one.

**Built (Hoenn 9):** H50: once you have FLANNERY's BADGE, her grandfather BLAISE (EXPERT M recolored: red robes, gray hair and beard) stands in LAVARIDGE GYM 1F (17,16). Talking to FLANNERY then asks for a spar: three wins on three days (one a day, a daily flag). After the third, BLAISE watches her battle (told in a few boxes, no battle screen), then battles you (6 FIRE Pokémon, progress ladder). Reward TM118 and CHARCOAL; FLANNERY's weekend spot line mentions him afterwards. Hint: LAVARIDGE's twin. H51: after the WYNAUT egg, the egg lady tells you about a CHANSEY's egg; the next day (a daily flag) she gives a HAPPINY egg, an OVAL STONE and a DESTINY KNOT. H52: the SPOINK on JAGGED PASS (19,20) is fading; the GRUMPIG in LAVARIDGE's hot spring (3,3) holds its pearl and gives it back after a battle (uncatchable, scaled; ran = try again). Bring it back: the SPOINK bounces off the pass, gives a SHELL BELL and moves into the hot spring in the GRUMPIG's place. Hints for H51 and H52: LAVARIDGE's woman by the spring. H53: MT. CHIMNEY's cookie lady is out of flour; FALLARBOR MART's woman sells you some (story only, no item); the lady then gives 5 LAVA COOKIES once a week. Hint: MAGMA's camp scientist.

---

## ROUTES 118–121, FORTREE and the WEATHER INSTITUTE

### H54. The KECLEON's shop ⭐ (M)
- **Story:** with the DEVON SCOPE, an invisible KECLEON shopkeeper shows up in FORTREE (from the *Mystery Dungeon* KECLEON shops). A pack of SABLEYE stole its stock. Get it back from three hiding spots (ROUTE 120's grass, a FORTREE treehouse roof, ROUTE 119's waterfall cave).
- **Reward:** TM110 SUCKER PUNCH; **the shop sells battle held items** afterwards (ROCKY HELMET, EVIOLITE, WEAKNESS POLICY, RED CARD, AIR BALLOON, ASSAULT VEST, FOCUS SASH, EXPERT BELT, LIGHT CLAY).
- **Build:** a KECLEON object with a mart script; the DEVON SCOPE check (it already reveals KECLEON).
- **Decide:** **prices** (Claude: FRONTIER-like, about 10,000 each); **does it sell the weather rocks too.**
- **Needs from you:** nothing.

### H55. WINONA's lost SWABLU (S–M)
A SWABLU from WINONA's GYM flew off to join the ALTARIA chorus. Follow it to METEOR FALLS on a SATURDAY. Let it stay or bring it home. **Reward:** TM102 AIR SLASH; **wings** (HEALTH, MUSCLE, RESIST, GENIUS, CLEVER, SWIFT) appear on FORTREE's rope bridges each day afterwards.

**Built (Hoenn 10a):** H54: Emerald's invisible FORTREE KECLEON object now stands by the MART (8,13). Without the DEVON SCOPE it's "something unseeable"; with it, it shows itself and asks for its stock back. Three SABLEYE (uncatchable scaled wild battles; ran = stays) hold a bundle each: ROUTE 120's tall grass (31,12), a FORTREE treehouse deck (33,4) and the strip by ROUTE 119's waterfall (16,30) (the plan's waterfall cave and roof are spots the player can't reach on those maps). All three back: TM110 and its shop of the nine battle items. Prices (Claude's default, Brock didn't object): their own prices, capped at 10,000 (`HoennItemPrice`), so RED CARD stays 3,000; no weather rocks. H55: after her BADGE and AERIAL ACE, WINONA asks; the SWABLU waits on METEOR FALLS' clifftop (9,5) on SATURDAYS once the morning chorus is over (all day if you've heard it this week). YES sends it home, NO lets it stay; either way WINONA gives TM102, and from then on one of FORTREE's two rope bridge tiles (14,4)/(22,14) gives a random wing once a day. Hints: FORTREE's old man (H54), the FORTREE POKéMON CENTER man (H55).

### H56. The bog readings (M)
The WEATHER INSTITUTE (`Route119_WeatherInstitute_*`) wants readings from instruments on ROUTES 119, 120 and 121 on their weather days (rain, fog, storm). **Reward:** PEAT BLOCK (from ROUTE 120's bog), DAMP/SMOOTH/ICY ROCK, LIGHT CLAY.

### H57. The CASTFORM test (S)
Show the INSTITUTE your CASTFORM in rain, sun and snow. **Reward:** a weather rock you don't have.

### H58. The PELIPPER post (S)
The mail PELIPPER is sick. Deliver five letters between FORTREE and LILYCOVE before dark. Each letter is two lines of gossip about something happening in the game (a JENNY case, the cruise, a weekend leader). **Reward:** 3 RETRO MAIL, a weekly item if you do it again.

**Built (Hoenn 10b):** H56: the WEATHER INSTITUTE 1F field worker (Emerald's second worker) asks for three gauge readings; the gauges are crates of instruments (HnS can't show Emerald's sign object) on ROUTE 119 (3,33) by the INSTITUTE, ROUTE 120 (38,64) east of the bridge and ROUTE 121 (17,4), out once he's asked. A gauge records only on its route's weather day (119's thunderstorm, 120's storm, 121's rain); on other days the needle is still. He pays a DAMP, SMOOTH, then ICY ROCK, one per reading, and with all three a PEAT BLOCK and LIGHT CLAY; a PEAT BLOCK once a week after that. H57: once he's given you CASTFORM, the 2F scientist wants to see it change; with CASTFORM leading, SCIENTIST FARREN battles with a PELIPPER (rain), TORKOAL (sun) and SNOVER (snow), fixed Lv 30 (a gentle show, Claude's default), and gives the first of HEAT, ICY, DAMP, SMOOTH ROCK you don't have. H58: the woman in FORTREE's house with the sick PELIPPER (in a blanket at (7,3)) gives five letters in the morning or afternoon, once a day: two in FORTREE (the far west house, the house by the east stairs), three in LILYCOVE (the big man north of the POKéMON CENTER, the POKéBLOCK lady, the man who talks about the deep sea). Each recipient reads a line of gossip (the S.S. TIDAL, OFFICER JENNY, WINONA's weekends, the hidden KECLEON, the ALTARIA chorus). Still carrying letters at 6 PM, they're late and she takes them back. First round: 3 RETRO MAIL; then a PP UP once a week. Hints: ROUTE 119's boy (H56), MAUVILLE POKéMON CENTER's woman (H57), FORTREE's GAME BOY kid (H58).

---

## LILYCOVE and MT. PYRE

### H59. The painter's two dragons (S–M)
An old painter in the LILYCOVE MUSEUM (2F) has spent years on a painting of two dragons he saw once at dusk, flying toward SOUTHERN ISLAND. He can't remember their colours. Find the red and blue sparkles on SOUTHERN ISLAND (the ENIGMA STONE event) and tell him. The painting goes up finished. It's how you first hear of LATIAS and LATIOS. **Reward:** 2 STAR PIECES.

### H60. A portrait of your partner (M)
The MUSEUM's painter paints your follower with Emerald's contest painting engine (`src/contest_painting.c`, a sprite with an art filter). It hangs on 2F for a week, then you get a decoration copy. **Decide:** **one portrait at a time** (default). **Needs from you:** nothing.

### H61. The lottery forgery (S)
Someone is printing fake LOTTERY tickets in the DEPT. STORE (`src/lottery_corner.c`). Watch the corner on 1F for a day (three visits). **Reward:** a free weekly ticket, PP MAX.

### H62. The visitor from LAVENDER (S)
An old woman from LAVENDER looks for her Pokémon's grave on MT. PYRE. Its name is in LAVENDER's SOUL HOUSE records (ties K9). **Reward:** CLEANSE TAG, SPELL TAG.

**Built (Hoenn 11):** H59: the painter (an ARTIST at (3,3) in the MUSEUM's 2F studio) asks for the two dragons' colors and points to SOUTHERN ISLAND; the canvas on the left wall is gray until then. All three ENIGMA shards (or the ENIGMA STONE) let you tell him: red for LATIAS, blue for LATIOS, 2 STAR PIECES, and the canvas reads finished. H60: from then on he paints your lead POKéMON (the lead, not the follower: big followers don't show indoors), in a contest style you pick; the portrait uses Emerald's contest painting screen (the artist frame, the style's filter) and is saved in the save's unused contest-winner slot, so it survives a save. It hangs on the right wall's frame (read it to see it) for the rest of the week; from the next week he gives a poster in the style's color (COOL BLUE, BEAUTY SEA, CUTE, SMART GREEN, TOUGH RED POSTER) and the frame is free for another. One portrait at a time (the default). H61: the LOTTERY clerk tells you about the fake tickets and counts your watches: morning, afternoon, evening or night, one per time of day, three in a day. On the third, LESTER (a GENTLEMAN with SMEARGLE, a Protean KECLEON and MR. MIME; story-trainer scaling) walks in with a ticket whose ink is still wet; beat him for a PP MAX. After that, once a week she lets you draw again if you already drew today. Lose, and talking to her again the same day brings him back. H62: an old woman from KANTO (LAVENDER, in the story) on MT. PYRE 1F (15,12) is looking for her GROWLITHE RUSTY's grave; LAVENDER's SOUL HOUSE caretaker reads the old ledger (one call in his script); the stone with a bone carved on it is on MT. PYRE 2F (7,3); she gives a CLEANSE TAG and a SPELL TAG and goes to sit with him. Hints: the MUSEUM 1F woman (H59, H60), the DEPT. STORE greeter (H61), MT. PYRE 1F's POKéFAN (H62).

---

## MOSSDEEP and SHOAL CAVE

### H63. The ARON in STEVEN's house ⭐ (S)
Something is eating the metal in STEVEN's empty house (`MossdeepCity_StevensHouse`): an ARON that wandered in from GRANITE CAVE. Take it home (it follows you there). **Reward:** METAL COAT; STEVEN's letter gains a P.S.

### H64. The bell for SOOTOPOLIS (S)
SHOAL CAVE's old man wants to make a new SHELL BELL for SOOTOPOLIS's rebuilding. Bring SHOAL SALT and SHELLS at both tides. **Reward:** SHELL BELL; the bell hangs in SOOTOPOLIS afterwards.

---

## SOOTOPOLIS

### H65. The diving dare (S)
SOOTOPOLIS's kids dare each other to DIVE in the crater lake. One didn't come back up. He's fine, sitting in an air pocket in a side cave. **Reward:** KING'S ROCK, HEART SCALE. **Build:** needs a dive spot in the crater (SOOTOPOLIS has none today: one new underwater room).

### H66. The door guard retires (S)
The man who guards CAVE OF ORIGIN's door wants to retire, once someone JUAN trusts takes over (after JUAN's chain). **Reward:** none; his lines change and he moves to the beach.

**Built (Hoenn 12):** H63: the ARON gnaws a display case in STEVEN's house (9,4). YES: it walks behind you in place of your follower (like K25's JYNX) and its mother LAIRON appears in GRANITE CAVE 1F (31,10); she gives a METAL COAT and keeps watch there from then on, and STEVEN's letter on his table ends with a P.S. H64: SHOAL CAVE's old man asks once for 8 SHOAL SALT and 8 SHOAL SHELLS (two days of both tides); while he waits his usual 4 + 4 trade is off. You get a SHELL BELL, and a hook on the tree by SOOTOPOLIS's west lakeshore (14,45) holds the big bell (it chimes when read). H65: TAD on the west shore (13,44) dared WES to DIVE. The existing cave under the crater lake (`Underwater_SootopolisCity`) gets a patch of bubbles at its west end (6,6); pressing B there surfaces in a new air pocket (`SootopolisCity_AirPocket_hoenn`, from SEAFLOOR CAVERN's entrance, the mockup Aidan saw), anywhere else in the lake surfaces in SOOTOPOLIS as before. WES gives a KING'S ROCK and swims home; TAD a HEART SCALE. DIVE from the pocket's water goes back to the bubbles; ESCAPE ROPE leads to SOOTOPOLIS. H66: once JUAN's weekend chain is done, the CAVE OF ORIGIN's guard hands the door to you and retires to the west lakeshore (14,41), so the cave is open (he used to stand on its only path). Hints: a MOSSDEEP woman (H63), a SOOTOPOLIS woman (H64, H65), a SOOTOPOLIS boy (H66).

---

## PACIFIDLOG and the sea routes

### H67. The CORSOLA reef (S)
PACIFIDLOG's people are regrowing the coral under the rafts. Show them a CORSOLA three times (once a day). **Reward:** BIG PEARL; CORSOLA under the rafts afterwards.

(The old sailor H13–H15, the bottle notes H10, the diver's map H11 and the derby H12 are the sea's main stories.)

---

## EVER GRANDE

### H68. The ELITE FOUR's open house (S)
SUNDAYS, the ELITE FOUR sit in EVER GRANDE's POKéMON CENTER out of uniform, one line each (SIDNEY lost at cards to DRAKE). After WALLACE is beaten. **Reward:** none.

(WALLY's last stop, H20, is here too.)

**Built (Hoenn 13):** H67: the reef keeper stands on PACIFIDLOG's east raft (19,21). A CORSOLA anywhere in your party counts (`checkspecies`), one visit a day (`FLAG_HOENN_DAILY_REEF`); each visit's line says what the coral did (buds, branches, the whole underside). After the third she gives a BIG PEARL (kept for you if the BAG is full) and two wild CORSOLA come to live in the water under the rafts (16,24) and (19,24). H68: on SUNDAYS once WALLACE is beaten, SIDNEY, PHOEBE, GLACIA and DRAKE sit round the table in EVER GRANDE's POKéMON CENTER (the EXPERT who usually sits there, and his MEDITITE, are out), one line each. **The LEAGUE is closed those SUNDAYS** (the door guards say so and send you to the POKéMON CENTER), so the four are never in their rooms and at the table at once; any other day it runs as before. Hints: a PACIFIDLOG POKéMON CENTER woman (H67), EVER GRANDE's POKéMON CENTER woman (H68).
