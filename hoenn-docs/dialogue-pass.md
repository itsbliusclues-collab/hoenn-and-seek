# Dialogue pass (2.2-33), Dec 7 2026

Aidan asked for a full pass over all new dialogue (2.0 to 2.3, PANGEA, OFFICER JENNY, the friends, the Pokémon voice lines): clarity, consistency, story facts that are tracked right, and wording. This file is the change log. Every line below was edited in its **source** (a `data/scripts/hoenn_*.inc`, a generator JSON, `mon_voice_lines.txt` or a generator's text pool) and the generated files were rebuilt with `tools/hoenn/regen_all.sh`.

## Left alone on purpose

- **RYAN's lines** (Aidan edits them himself). The journal's RYAN entry got only the `…` change.
- **CLAUDE's message at THE HEART** (a surprise; not quoted here or anywhere else). The scene's other lines got only the `…`/okay changes.
- **BRIDGETTE's, AIDAN's and BROCK's own lines** (written by Bryan and Brock).
- **Heart & Soul's own text**, including its Pokémon cries, which stay single boxes.

## Rules this pass settled

- **Ellipsis** is the one-character `…`, never `...` (it's narrower, so lines fit better).
- **Weekdays are in capitals** (MONDAY, SATURDAYS), as the game's own weekday names and menus are.
- **okay**, never OK (Okay at the start of a sentence).
- **CHAMPION**, **GYM**, **BERRIES**, **DAY-CARE**, **MOVE REMINDER**, **MT. SILVER** and **WEEKDAY FAMILY** are written the way the game writes them.
- **American spelling** (traveler, humor).
- **A Pokémon's line is a sound box with no "NAME: " label, then a description box that names the species** (2.2-42's rule). Four scene texts still had a label (the cruise MEOWTH, the GOLDENROD standoff's ARCANINE and KOFFING, SOOTOPOLIS's VIGOROTH mover); each is now a `…Sound` text and a description.
- **Every voice-line description names the species** in capitals (256 descriptions said "it" or "its"). Regional forms use their in-game names (ARCANINE-H).
- **Evening-only content says 6 PM** (the ECRUTEAK dance, the NUGGET BRIDGE hint).
- **Story facts:** BRENDAN's dad is PROF. BIRCH, MAY's is NORMAN; both are in KANTO until WALLACE is beaten and have already lost to RED; BILL's house is in GOLDENROD; the BUG-CATCHING CONTEST runs on TUESDAYS, THURSDAYS and SATURDAYS; RED waits at MT. SILVER only after BRENDAN & MAY, so the hopeful trainers say you beat LANCE, not RED.
- **PANGEA vignette lines describe their own group.** About 200 of the 206 lines were a few repeated templates ("Wherever X goes, the little ones go too." 27 times); 202 were rewritten to name the Pokémon and what they're doing.

## Wording and story fixes (89 texts)

Hand edits, old → new. `/` marks a new box.

| File | Text | Before | After |
|---|---|---|---|
| hoenn_2_1_lane_b.inc | `HoennSeek_Text_CallWeekends` | {PLAYER}! It's MAY! Guess what? / DAD got a memo from the LEAGUE. LEADERS can take weekends off once you've earned their BADGE! / So the LEADERS you've beaten are out and about on weekends! DAD says to ask their GYM GUIDES. / I wonder where DAD would go on a weekend off. Fishing, I bet! | {PLAYER}! It's MAY! Guess what? / Dad got a memo from the LEAGUE. LEADERS can take weekends off once you've earned their BADGE! / So the LEADERS you've beaten are out and about on weekends! Dad says to ask their GYM GUIDES. / I wonder where Dad would go on a weekend off. Fishing, I bet! |
| hoenn_2_1_lane_b.inc | `HoennSeek_Text_ChainBrockMtMoon3` | The DAY CARE lady on ROUTE 34 has raised every kind of POKéMON there is. She'll know about this. / Meet me at her DAY CARE next weekend, all right? | The DAY-CARE lady on ROUTE 34 has raised every kind of POKéMON there is. She'll know about this. / Meet me at her DAY-CARE next weekend, all right? |
| hoenn_2_1_lane_b.inc | `HoennSeek_Text_ChainBrockWaitDayCare` | Next weekend, the DAY CARE on ROUTE 34. I'll bring the shells! | Next weekend, the DAY-CARE on ROUTE 34. I'll bring the shells! |
| hoenn_chains_23.inc | `HoennSeek_Text_CallJuanChain` | {PLAYER}! It's MAY. / I was at the LILYCOVE CONTEST last night. Guess who performed? / JUAN! The SOOTOPOLIS GYM LEADER! His LUVDISC did this leap, and WALLACE stood up in the front row. / Everybody stood up. I cried a little. Okay, a lot. / Afterwards JUAN said a young trainer helped him get ready. I knew it was you! | {PLAYER}! It's MAY. / I watched the LILYCOVE CONTEST on TV last night. Guess who performed? / JUAN! The SOOTOPOLIS GYM LEADER! His LUVDISC did this leap, and WALLACE stood up in the front row. / Everybody stood up. Even I did, in KANTO. I cried a little. Okay, a lot. / Afterwards JUAN told the camera a young TRAINER helped him get ready. I knew it was you! |
| hoenn_cipher.inc | `HoennSeek_Text_AlphResearcherInscription` | WE WERE BORN AT SINJOH, PAST THE SNOWS… / The SINJOH RUINS! The UNOWN came from there? Up the snowy road north of NEW SINJOH! / And three sleepers behind sealed doors. The oldest of the deep, the greatest of the sea… / I'll phone PROF. BIRCH. Those sound like Hoenn POKéMON to me! | WE WERE BORN AT SINJOH, PAST THE SNOWS… / The SINJOH RUINS! The UNOWN came from there? Up the snowy road north of NEW SINJOH! / And three sleepers behind sealed doors. The oldest of the deep, the greatest of the sea… / I'll phone PROF. BIRCH. Those sound like HOENN POKéMON to me! |
| hoenn_cruise.inc | `HoennSeek_Text_CruiseMeowth` | MEOWTH: Meowth, meowth! / It's been nibbling the cargo. A stowaway from OLIVINE, maybe? | MEOWTH has been nibbling the cargo. A stowaway from OLIVINE, maybe? |
| hoenn_cruise.inc | `HoennSeek_Text_CruiseMeowthSound` | (new) | Meowth, meowth! |
| hoenn_ferry.inc | `HoennSeek_Text_OakTicket` | OAK: Wow! That's excellent! / You collected the BADGES of GYMS in KANTO. Well done! / I was right in my assessment of you. / MT.SILVER is off limits to all but the very strongest trainers. / Before I make an exception, I'd like you to see more of the world. / My friend PROF. BIRCH studies POKéMON far to the south, in HOENN. / Here, take this with you. | OAK: Wow! That's excellent! / You collected the BADGES of GYMS in KANTO. Well done! / I was right in my assessment of you. / MT. SILVER is off limits to all but the very strongest trainers. / Before I make an exception, I'd like you to see more of the world. / My friend PROF. BIRCH studies POKéMON far to the south, in HOENN. / Here, take this with you. |
| hoenn_ferry.inc | `HoennSeek_Text_OakTicketExplain` | OAK: The S.S. TIDAL sails from VERMILION CITY to SLATEPORT CITY. / One of BIRCH's aides will meet you at the harbor. BIRCH has something for you, too. / HOENN has a LEAGUE of its own, and its CHAMPION is a man named WALLACE. / Prove yourself in HOENN, and I'll see that MT.SILVER is opened for you. | OAK: The S.S. TIDAL sails from VERMILION CITY to SLATEPORT CITY. / One of BIRCH's aides will meet you at the harbor. BIRCH has something for you, too. / HOENN has a LEAGUE of its own, and its CHAMPION is a man named WALLACE. / Prove yourself in HOENN, and I'll see that MT. SILVER is opened for you. |
| hoenn_ferry.inc | `HoennSeek_Text_OakGoToHoenn` | OAK: Show your TIDAL TICKET at the VERMILION CITY port, and the S.S. TIDAL will take you to HOENN. / Prove yourself in HOENN, and MT.SILVER will be open. / BIRCH and I talk every week, so I'll hear how you're doing! | OAK: Show your TIDAL TICKET at the VERMILION CITY port, and the S.S. TIDAL will take you to HOENN. / Prove yourself in HOENN, and MT. SILVER will be open. / BIRCH and I talk every week, so I'll hear how you're doing! |
| hoenn_ferry.inc | `HoennSeek_Text_OakSilverOpen` | OAK: You beat BRENDAN and MAY, the pair who took on RED himself! / As promised, MT.SILVER is open to you. Go up to INDIGO PLATEAU, and you can reach it from there. | OAK: You beat BRENDAN and MAY, the pair who took on RED himself! / As promised, MT. SILVER is open to you. Go up to INDIGO PLATEAU, and you can reach it from there. |
| hoenn_ferry.inc | `HoennSeek_Text_SilverGuardClosed` | This way leads to MT.SILVER, but it's off limits. / PROF. OAK says only a trainer who has beaten HOENN's strongest pair may go through. | This way leads to MT. SILVER, but it's off limits. / PROF. OAK says only a trainer who has beaten HOENN's strongest pair may go through. |
| hoenn_festivals.inc | `HoennSeek_Text_FestivalDancer` | Welcome! On FRIDAY evenings we dance out here under the lanterns. / Every POKéMON that watches feels a little closer to its trainer. | Welcome! On FRIDAYS, from 6 PM, we dance out here under the lanterns. / Every POKéMON that watches feels a little closer to its trainer. |
| hoenn_festivals.inc | `HoennSeek_Text_FestivalDancerDone` | The dance is over for tonight. We'll be back next FRIDAY evening. | The dance is over for tonight. We'll be back next FRIDAY at 6 PM. |
| hoenn_festivals.inc | `HoennSeek_Text_CallFestivals` | {PLAYER}? It's BRENDAN! You made it to SLATEPORT, right? Then listen! / The fish market there opens TUESDAYS, THURSDAYS and SATURDAYS at dawn. / And on MONDAY nights, the whole of MT. PYRE fills with lanterns. / PROF. BIRCH took me up every year. MAY came last year and cried. Twice! | {PLAYER}? It's BRENDAN! You made it to SLATEPORT, right? Then listen! / The fish market there opens TUESDAYS, THURSDAYS and SATURDAYS at dawn. / And on MONDAY nights, the whole of MT. PYRE fills with lanterns. / Dad took me up every year. MAY came last year and cried. Twice! |
| hoenn_hidden.inc | `HoennSeek_Text_OrchardTreeLater` | The fruit is still up in the branches. It falls in the morning, / when the first sun warms it. | The fruit is still up in the branches. It falls in the morning, when the first sun warms it. |
| hoenn_hidden.inc | `HoennSeek_Text_ChimeTowerGone` | The sand hums back faintly, but nothing rises from the dunes any more. | The sand hums back faintly, but nothing rises from the dunes now. |
| hoenn_hidden.inc | `HoennSeek_Text_CallTrenchDoor` | {PLAYER}! It's MAY! / That diver from MOSSDEEP came by the lab again. He talks to PROF. BIRCH about everything he sees! / He says the big POKéMON in the ROUTE 124 trench are all gone, and the seabed shook last night. / You caught all three, didn't you? Brendan owes me a lunch. Bye! | {PLAYER}! It's MAY! / That diver from MOSSDEEP came by PROF. BIRCH's lab again. He tells the PROF everything he sees! / He says the big POKéMON in the ROUTE 124 trench are all gone, and the seabed shook last night. / You caught all three, didn't you? BRENDAN owes me a lunch. Bye! |
| hoenn_hidden.inc | `HoennSeek_Text_CallFrostFeather` | Hi, {PLAYER}! It's MAY. / The SHELL BELL man from SHOAL CAVE was at the lab again. / He says you went down to the ice at night and came back with a blue feather that won't melt! / The PROF thinks it's ARTICUNO's. It flew over our sea years ago. / BILL in CERULEAN collects stories about the legendary birds. He'd love to hear about this! / Keep it safe, okay? Bye! | Hi, {PLAYER}! It's MAY. / The SHELL BELL man from SHOAL CAVE was at PROF. BIRCH's lab again. / He says you went down to the ice at night and came back with a blue feather that won't melt! / PROF. BIRCH thinks it's ARTICUNO's. It flew over our sea years ago. / BILL in GOLDENROD collects stories about the legendary birds. He'd love to hear about this! / Keep it safe, okay? Bye! |
| hoenn_jenny.inc | `HoennSeek_Text_StandoffArcanine` | ARCANINE: Grrrr! / It doesn't take its eyes off the KOFFING for a second. | ARCANINE doesn't take its eyes off the KOFFING for a second. |
| hoenn_jenny.inc | `HoennSeek_Text_StandoffKoffing` | KOFFING: Kof... koffing... / It's hiding behind its own smoke. | KOFFING hides behind its own smoke. |
| hoenn_jenny.inc | `HoennSeek_Text_StandoffArcanineSound` | (new) | Grrrr! |
| hoenn_jenny.inc | `HoennSeek_Text_StandoffKoffingSound` | (new) | Kof… koffing… |
| hoenn_johto_legends.inc | `HoennSeek_Text_CallRainbow` | Hi, {PLAYER}! It's BRENDAN. / The sages in ECRUTEAK reported to the LEAGUE this morning, and Dad read it to us. / A rainbow over TIN TOWER at dawn, and a bird of every color flying into it! / They said a trainer from out of town saw it too. That was you, right? / Go climb that tower at dawn! | Hi, {PLAYER}! It's BRENDAN. / The sages in ECRUTEAK reported to the LEAGUE this morning, and MAY's dad read it to us. / A rainbow over TIN TOWER at dawn, and a bird of every color flying into it! / They said a trainer from out of town saw it too. That was you, right? / Go climb that tower at dawn! |
| hoenn_kanto_starters.inc | `HoennSeek_Text_SquadBackAtPond` | Squirt! It's back to playing by the pond. It salutes you! | SQUIRTLE is back to playing by the pond. It salutes you! |
| hoenn_lane_a.inc | `HoennSeek_Text_CallCipherFragment` | Hi, {PLAYER}! It's MAY. / The PROF just got off the phone with the RUINS OF ALPH lab. / They said you brought them a piece of a stone tablet with an UNOWN letter carved on it! / UNOWN dancing in a ring at night… I'd give anything to see that. / Seven words, seven places, seven pieces, right? Go find the rest! | Hi, {PLAYER}! It's MAY. / PROF. BIRCH just got off the phone with the RUINS OF ALPH lab. / They said you brought them a piece of a stone tablet with an UNOWN letter carved on it! / UNOWN dancing in a ring at night… I'd give anything to see that. / Seven words, seven places, seven pieces, right? Go find the rest! |
| hoenn_lane_a.inc | `HoennSeek_Text_CallCipherSanctum` | Hey, {PLAYER}! BRENDAN here. / The RUINS OF ALPH lab just phoned my dad again. You found a room under a boulder? / And an UNOWN carving about three of something sleeping at SINJOH? / Dad says the oldest of the deep could be RELICANTH. It hasn't changed in a hundred million years. / And the greatest of the sea… that has to be WAILORD! / Sounds like a Hoenn job to me. Good luck! | Hey, {PLAYER}! BRENDAN here. / The RUINS OF ALPH lab just phoned my dad again. You found a room under a boulder? / And an UNOWN carving about three of something sleeping at SINJOH? / Dad says the oldest of the deep could be RELICANTH. It hasn't changed in a hundred million years. / And the greatest of the sea… that has to be WAILORD! / Sounds like a HOENN job to me. Good luck! |
| hoenn_lane_b.inc | `HoennSeek_Text_CallBirds` | Hi, {PLAYER}! It's MAY! / BILL from GOLDENROD just phoned Professor BIRCH, all excited. / His PC network picked up a report of a legendary bird coming down right where you were standing! / The Professor wants to hear everything. So do I! / Did its feather really bring it to you? I want the whole story! | Hi, {PLAYER}! It's MAY! / BILL from GOLDENROD just phoned PROF. BIRCH, all excited. / His PC network picked up a report of a legendary bird coming down right where you were standing! / The PROF wants to hear everything. So do I! / Did its feather really bring it to you? I want the whole story! |
| hoenn_lane_b.inc | `HoennSeek_Text_CallStampede` | Hey, {PLAYER}! It's BRENDAN. / PROF. BIRCH's aide at the FUCHSIA SAFARI ZONE says the wardens saw you catch the TAUROS herd's leader! / A bull from PALDEA, way out in KANTO! May's going to be so jealous when I tell her. | Hey, {PLAYER}! It's BRENDAN. / PROF. BIRCH's aide at the FUCHSIA SAFARI ZONE says the wardens saw you catch the TAUROS herd's leader! / A bull from PALDEA, way out in KANTO! MAY's going to be so jealous when I tell her. |
| hoenn_lane_b.inc | `HoennSeek_Text_CallMew` | {PLAYER}! It's MAY! / One of PROF. BIRCH's aides logged pink blurs in the grass at dawn. On ROUTE 1, ROUTE 22 and 101! / She says each one left a scrap of an old sea chart, and you got them all! / If that map takes you somewhere, tell me everything, OK? | {PLAYER}! It's MAY! / One of PROF. BIRCH's aides logged pink blurs in the grass at dawn. On ROUTE 1, ROUTE 22 and ROUTE 101! / She says each one left a scrap of an old sea chart, and you got them all! / If that map takes you somewhere, tell me everything, okay? |
| hoenn_move_tutor.inc | `HoennSeek_Text_CallMavis` | You're in HOENN now, right? PROF. OAK has a tip for you. / He trades letters with the MOVE RELEARNER in FALLARBOR TOWN. / His sister MAVIS lives there too. She teaches moves a POKéMON could never learn the usual way! / An EGG MOVE costs a BIG PEARL. A move only a special event ever gave costs three STAR PIECES. / And she only takes them if it learns the move. Go see her! | You're in HOENN now, right? PROF. OAK has a tip for you. / He trades letters with the MOVE REMINDER in FALLARBOR TOWN. / The REMINDER's sister MAVIS lives there too. She teaches moves a POKéMON could never learn the usual way! / An EGG MOVE costs a BIG PEARL. A move only a special event ever gave costs three STAR PIECES. / And she only takes them if it learns the move. Go see her! |
| hoenn_neighbor_towns.inc | `HoennSeek_Text_NeighborTownCerulean` | {PLAYER}! I was hoping I'd run into you in CERULEAN! / I saw something sad up past NUGGET BRIDGE one evening. / A CHARMANDER, sitting all alone in the rain. / It looked like it was waiting for someone. Maybe you can help it? / I've got to take these notes to BILL. See you! | {PLAYER}! I was hoping I'd run into you in CERULEAN! / I saw something sad past NUGGET BRIDGE one evening, around six. / A CHARMANDER, sitting all alone in the rain. / It looked like it was waiting for someone. Maybe you can help it? / I've got to take these notes to BILL. See you! |
| hoenn_pangea_claude.inc | `HoennSeek_Text_PangeaNeighborFinds` | {PLAYER}! There you are! / I was at PROF. ELM's lab when KURT called. He said the shrine was glowing, so I ran all the way here. / And you were just lying here, smiling in your sleep! / ...CELEBI took you somewhere? To a time when it was all one land? / OK, you're telling me everything on the way back. Every single bit! | {PLAYER}! There you are! / I was at PROF. ELM's lab when KURT called. He said the shrine was glowing, so I ran all the way here. / And you were just lying here, smiling in your sleep! / …CELEBI took you somewhere? To a time when it was all one land? / Okay, you're telling me everything on the way back. Every single bit! |
| hoenn_phone.inc | `HoennSeek_Text_MayPhone0` | MAY: Hi, it's MAY! We're in KANTO, near MT. SILVER. / RED is up there somewhere. BRENDAN says we need more training. I say we need more snacks! | MAY: Hi, it's MAY! We're in KANTO, near MT. SILVER. / RED beat us both. BRENDAN says we need more training. I say we need more snacks! |
| hoenn_phone.inc | `HoennSeek_Text_BrendanPhone3` | BRENDAN: Eight. The ELITE FOUR are tough. WALLACE is tougher. / Dad's doing fieldwork at the SAFARI ZONE off ROUTE 121. He says the north side has POKéMON from JOHTO. Bring BLOCKS. / We'll be home soon. | BRENDAN: Eight. The ELITE FOUR are tough. WALLACE is tougher. / Dad's doing fieldwork at the SAFARI ZONE off ROUTE 121. He says the north side has POKéMON from JOHTO. Bring POKéBLOCKS. / We'll be home soon. |
| hoenn_post_emerald.inc | `HoennSeek_Text_SootopolisWorkerM` | When the two giants fought, the rain came down so hard it cracked the stone. / We're fixing the walls one block at a time. Sootopolis stone, cut from the crater itself. / It took a thousand years to build this city. It can take us a few to fix it. | When the two giants fought, the rain came down so hard it cracked the stone. / We're fixing the walls one block at a time. SOOTOPOLIS stone, cut from the crater itself. / It took a thousand years to build this city. It can take us a few to fix it. |
| hoenn_post_emerald.inc | `HoennSeek_Text_SootopolisMover` | VIGOROTH: Vigo! Vigo! / It's carrying a block of white stone twice its size, and grinning. | VIGOROTH grins as it carries a block of white stone twice its size. |
| hoenn_post_emerald.inc | `HoennSeek_Text_SootopolisMoverSound` | (new) | Vigo! Vigo! |
| hoenn_species.inc | `HoennSeek_Text_CallGengar` | {PLAYER}! It's BRENDAN! / May and I stopped by the SOUL HOUSE in LAVENDER, and MR. FUJI told us the strangest story. / A TRAINER's shadow laughed all night, then a GENGAR jumped out of it at the RADIO TOWER! / That was you, right? Watch your BAG. GENGAR love pranks! | {PLAYER}! It's BRENDAN! / MAY and I stopped by the SOUL HOUSE in LAVENDER, and MR. FUJI told us the strangest story. / A TRAINER's shadow laughed all night, then a GENGAR jumped out of it at the RADIO TOWER! / That was you, right? Watch your BAG. GENGAR love pranks! |
| fan_chains.json | `/chains/1/pool/13/text` | You beat JUAN in SOOTOPOLIS? I hear his gym floor is made of ice. Mine's a pool. Mine's better. | You beat JUAN in SOOTOPOLIS? I hear his GYM floor is made of ice. Mine's a pool. Mine's better. |
| jenny_cases.json | `/cases/1/texts/brief/1` | But one grunt got away. Travellers say a man in black on ROUTE 33 is still selling SLOWPOKETAILS. | But one grunt got away. Travelers say a man in black on ROUTE 33 is still selling SLOWPOKETAILS. |
| jenny_cases.json | `/cases/4/mentions/0/text/1` | Claws, not boots. A dragon TAMER learns to read tracks long before she learns to battle. | Claws, not boots. A dragon tamer learns to read tracks long before she learns to battle. |
| jenny_cases.json | `/cases/8/texts/report/0` | A GENGAR. Not ROCKET, a GENGAR with a sense of humour. MR. FUJI laughed for a full minute. | A GENGAR. Not ROCKET, a GENGAR with a sense of humor. MR. FUJI laughed for a full minute. |
| jenny_cases.json | `/cases/14/texts/call` | OFFICER JENNY, in PACIFIDLOG! The rafts rock all night, and there's a low rumble from the west. Like... snoring? | OFFICER JENNY, in PACIFIDLOG! The rafts rock all night, and there's a low rumble from the west. Is that… snoring? |
| journal.json | `/entries/13/found_text` | A second AMPHAROS, stranded on a sea rock off ROUTE 40. Three berries won it over, and it rode home with you. | A second AMPHAROS, stranded on a sea rock off ROUTE 40. Three BERRIES won it over, and it rode home with you. |
| journal.json | `/entries/17/found_text` | Berries grown in ILEX FOREST, VIRIDIAN FOREST and PETALBURG WOODS, set before the shrine. | BERRIES grown in ILEX FOREST, VIRIDIAN FOREST and PETALBURG WOODS, set before the shrine. |
| journal.json | `/entries/23/rumor` | Once you've beaten them, FALKNER spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, FALKNER spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/24/rumor` | Once you've beaten them, BUGSY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, BUGSY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/25/rumor` | Once you've beaten them, WHITNEY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, WHITNEY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/26/rumor` | Once you've beaten them, MORTY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, MORTY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/27/rumor` | Once you've beaten them, CHUCK spends SATURDAYS and SUNDAYS away from the GYM. Nobody at the GYM says where. | After losing to you, CHUCK spends SATURDAYS and SUNDAYS away from the GYM. Nobody at the GYM says where. |
| journal.json | `/entries/28/rumor` | Once you've beaten them, JASMINE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, JASMINE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/29/rumor` | Once you've beaten them, PRYCE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, PRYCE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/30/rumor` | Once you've beaten them, CLAIR spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, CLAIR spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/31/rumor` | On SATURDAYS and SUNDAYS a travelling merchant sets up a stall outside GOLDENROD's DEPT. STORE, from morning until 6 PM. | On SATURDAYS and SUNDAYS a traveling merchant sets up a stall outside GOLDENROD's DEPT. STORE, from morning until 6 PM. |
| journal.json | `/entries/33/progress/2/text` | 3 of 4 weekends with WHITNEY done. One left: she will be back at ROUTE 39 on a weekend. | 3 of 4 weekends with WHITNEY done. One left: she will be back at MOOMOO FARM on a weekend. |
| journal.json | `/entries/43/found_text` | A GENGAR with a sense of humour. MR. FUJI laughed for a full minute. | A GENGAR with a sense of humor. MR. FUJI laughed for a full minute. |
| journal.json | `/entries/45/rumor` | BILL's grandpa says BULBASAUR meet in a garden behind his house. In the morning, slip through the trees above the cape. | BILL's grandpa says BULBASAUR meet in a garden behind his house. In the morning, slip through the trees above the cape's overlook. |
| journal.json | `/entries/60/title` | Celebi's memory | CELEBI's memory |
| journal.json | `/entries/62/found_text` | BROCK's breeder dream: MT. MOON, the DAY CARE, and an ONIX DOLL from his family. | BROCK's breeder dream: MT. MOON, the DAY-CARE, and an ONIX DOLL from his family. |
| journal.json | `/entries/63/rumor` | MISTY swims to the SEAFOAM ISLANDS every weekend. She's planning something new for her gym's water show, and she could use some help. | MISTY swims to the SEAFOAM ISLANDS every weekend. She's planning something new for her GYM's water show, and she could use some help. |
| journal.json | `/entries/63/found_text` | MISTY's new finale: the SEAFOAM current, a rehearsal in her gym, and a STARMIE DOLL from her sisters. | MISTY's new finale: the SEAFOAM current, a rehearsal in her GYM, and a STARMIE DOLL from her sisters. |
| journal.json | `/entries/67/rumor` | Once you've beaten them, BROCK spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, BROCK spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/68/rumor` | Once you've beaten them, MISTY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, MISTY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/69/rumor` | Once you've beaten them, LT. SURGE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, LT. SURGE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/70/rumor` | Once you've beaten them, ERIKA spends SATURDAYS and SUNDAYS away from the GYM. Nobody at the GYM says where. | After losing to you, ERIKA spends SATURDAYS and SUNDAYS away from the GYM. Nobody at the GYM says where. |
| journal.json | `/entries/71/rumor` | Once you've beaten them, JANINE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, JANINE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/72/rumor` | Once you've beaten them, SABRINA spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, SABRINA spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/73/rumor` | Once you've beaten them, BLAINE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, BLAINE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/74/rumor` | Once you've beaten them, BLUE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, BLUE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/109/rumor` | Someone in a wing suit keeps landing on ROUTE 119's high ledge, above the WEATHER INSTITUTE. He's a trainer, and a strong one. | Someone in a wingsuit keeps landing on ROUTE 119's high ledge, above the WEATHER INSTITUTE. He's a trainer, and a strong one. |
| journal.json | `/entries/111/rumor` | Once you've beaten them, ROXANNE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, ROXANNE spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/112/rumor` | Once you've beaten them, BRAWLY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, BRAWLY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/113/rumor` | Once you've beaten them, WATTSON spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, WATTSON spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/114/rumor` | Once you've beaten them, FLANNERY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, FLANNERY spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/115/rumor` | Once you've beaten them, NORMAN spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, NORMAN spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/116/rumor` | Once you've beaten them, WINONA spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, WINONA spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/117/rumor` | Once you've beaten them, TATE and LIZA spend SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, TATE and LIZA spend SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| journal.json | `/entries/118/rumor` | Once you've beaten them, JUAN spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. | After losing to you, JUAN spends SATURDAYS and SUNDAYS away from the GYM. The GYM GUIDE knows where. |
| leader_weekends.json | `/leaders/8/guide_chain_lines/FLAG_HOENN_CHAIN_BROCK_DAYCARE/0` | BROCK went all the way to the DAY CARE on ROUTE 34 this weekend. In JOHTO! | BROCK went all the way to the DAY-CARE on ROUTE 34 this weekend. In JOHTO! |
| npc_hints.json | `/lines/TIP_BUG_CONTEST/text/0` | The BUG-CATCHING CONTEST in JOHTO's NATIONAL PARK runs every day. | The BUG-CATCHING CONTEST in JOHTO's NATIONAL PARK runs on TUESDAYS, THURSDAYS and SATURDAYS. |
| npc_hints.json | `/lines/STORY_BILL_GARDEN/text/1` | In the morning, slip through the trees above the overlook! | In the morning, slip through the trees above the cape's overlook! |
| npc_hints.json | `/lines/STORY_BAGON/text/1` | It's been doing it since sunrise for weeks. It never gives up! | It's been at it every morning for weeks. It never gives up! |
| npc_hints.json | `/lines/STORY_FESTIVAL_MARKET/text` | On weekends a travelling merchant sets up outside the DEPT. STORE. Lenses, bells, snacks from KALOS... I always spend too much! | On weekends a traveling merchant sets up outside the DEPT. STORE. Lenses, bells, snacks from KALOS… I always spend too much! |
| npc_hints.json | `/rumors/CHORUS/before/0` | They say a flock sings on a hidden cliff above METEOR FALLS, but only on SATURDAYS. | They say a flock sings on a hidden cliff above METEOR FALLS, but only on SATURDAY mornings. |
| npc_hints.json | `/rumors/TAUROS_STAMPEDE/after` | Somebody caught the TAUROS herd's lead bull! Funny thing is, there's a new one leading them every few weeks. | Somebody caught the TAUROS herd's lead bull! Funny thing is, there's a new one leading them every week. |
| npc_hints.json | `/rumors/CELEBI_MEMORY/before/0` | You caught the forest's time traveller? Take it down ROUTE 22 with it following you, healthy and happy. | You caught the forest's time traveler? Take it down ROUTE 22 with it following you, healthy and happy. |
| phone_texts.json | `/TRAINER_ROSE_1/general/0/2` | Hoenn's flowers agree with it. | HOENN's flowers agree with it. |
| phone_texts.json | `/TRAINER_ROBERT_1/general/0/0` | ROBERT here! My {STR_VAR_3} flew all the way to Fortree and back! | ROBERT here! My {STR_VAR_3} flew all the way to FORTREE and back! |

## Mechanical sweep (103 texts)

Only the rules above (`…`, weekday capitals, okay, CHAMPION, WEEKDAY FAMILY) changed in these. Listed by text, not quoted.

- **LakeOfRage_hns** (1): `LakeOfRage_Text_MeetWesley`
- **Route37_hns** (1): `Route37_Text_Sunny_Meet`
- **buildings.json** (8): `/buildings/1/signs/6/text`, `/buildings/1/signs/7/text`, `/buildings/3/texts/RateIntro/1`, `/buildings/4/objects/1/text/0`, `/buildings/7/objects/1/text/0`, `/buildings/11/objects/0/text/0`, `/buildings/35/objects/0/text`, `/buildings/37/objects/0/text/1`
- **dan_episodes.json** (3): `/episodes/0/parts/1/0`, `/episodes/0/parts/2/3`, `/lines/Continue/0`
- **fan_chains.json** (8): `/chains/2/pool/0/text`, `/chains/2/pool/3/text/1`, `/chains/2/pool/10/text`, `/chains/2/pool/15/text`, `/chains/4/pool/4/text`, `/chains/4/pool/11/text`, `/chains/5/pool/8/text`, `/chains/5/pool/16/text`
- **hoenn_2_1_lane_a.inc** (4): `HoennSeek_Text_SilverIntro3`, `HoennSeek_Text_LeagueSilverMeet`, `HoennSeek_Text_EthanPhone11`, `HoennSeek_Text_LyraPhone11`
- **hoenn_chains_23.inc** (10): `HoennSeek_Text_ChainWhitneyQuizRollout`, `HoennSeek_Text_ChainWhitneyRadio1`, `HoennSeek_Text_ChainMortyStep1`, `HoennSeek_Text_ChainMortyTower1`, `HoennSeek_Text_ChainMortyDance1`, `HoennSeek_Text_CallMortyChain`, `HoennSeek_Text_ChainSabrinaStep4`, `HoennSeek_Text_CallSabrinaChain`, `HoennSeek_Text_ChainJuanIsland1`, `HoennSeek_Text_ChainJuanStep4`
- **hoenn_ev_editor.inc** (1): `HoennSeek_Text_CallMediums`
- **hoenn_gyms.inc** (1): `HoennSeek_Text_LeaderRematchGo`
- **hoenn_hidden.inc** (2): `HoennSeek_Text_FeudAfter`, `HoennSeek_Text_CallFeud`
- **hoenn_jenny.inc** (2): `HoennSeek_Text_StandoffGrunt`, `HoennSeek_Text_JennyFireStoneAfter`
- **hoenn_jenny_kanto.inc** (6): `HoennSeek_Text_GauntletGruntLose`, `HoennSeek_Text_GauntletJennyAfter3`, `HoennSeek_Text_GauntletArcherLose`, `HoennSeek_Text_GauntletArianaAfter`, `HoennSeek_Text_GauntletArcherLetter`, `HoennSeek_Text_GauntletArcherLast`
- **hoenn_lane_a.inc** (3): `HoennSeek_Text_WhiteRockListening`, `HoennSeek_Text_WhiteRockWaiting`, `HoennSeek_Text_OlivineFanSignal`
- **hoenn_organizer.inc** (1): `HoennSeek_Text_OrganizerYoungster`
- **hoenn_pangea_claude.inc** (1): `HoennSeek_Text_PangeaClaudeGreeting`
- **hoenn_post_emerald.inc** (1): `HoennSeek_Text_SootopolisWorkerF`
- **hoenn_story.inc** (2): `HoennSeek_Text_TVNewsAutograph`, `HoennSeek_Text_TVNewsSong`
- **hoenn_teams.inc** (1): `HoennSeek_Text_RivalsIntro`
- **jenny_cases.json** (28): `/cases/0/texts/brief/2`, `/cases/0/texts/move/0/text/0`, `/cases/0/texts/move/0/text/1`, `/cases/0/texts/move/1/text/0`, `/cases/1/texts/lead/1`, `/cases/2/texts/lead/1`, `/cases/2/texts/lead_after`, `/cases/2/texts/move/1/text/0`, `/cases/3/texts/lead/0`, `/cases/4/texts/already/1`, `/cases/5/texts/brief/0`, `/cases/5/texts/report/0`, `/cases/5/texts/move/1/text/0`, `/cases/6/texts/lead/0`, `/cases/6/texts/lead_after/0`, `/cases/6/texts/lead_after/1`, `/cases/7/mentions/0/text/0`, `/cases/7/texts/lead/0`, `/cases/7/texts/lead/1`, `/cases/7/texts/lead_won`, `/cases/7/texts/report/1`, `/cases/8/texts/already/1`, `/cases/9/texts/report/2`, `/cases/9/texts/already`, `/cases/10/texts/brief/1`, `/cases/12/texts/brief/0`, `/cases/12/texts/lead`, `/cases/14/texts/brief/0`
- **journal.json** (7): `/entries/3/rumor`, `/entries/32/hint`, `/entries/55/rumor`, `/entries/82/hint`, `/entries/82/rumor`, `/entries/86/rumor`, `/entries/99/found_text`
- **npc_hints.json** (11): `/lines/STORY_FEUD/text/0`, `/lines/STORY_WAILORD/text/1`, `/lines/STORY_CHORUS/text/0`, `/lines/STORY_WISH_MONDAY/text/1`, `/lines/STORY_P10_AQUA_KYOGRE/text/1`, `/rumors/LAPRAS/before`, `/rumors/LAPRAS/after`, `/rumors/FEUD/before/0`, `/rumors/FEUD/after`, `/rumors/FEUD/notes`, `/rumors/WAILORD/notes`
- **phone_texts.json** (1): `/TRAINER_BROOKE_1/general/1/0`

## PANGEA vignette lines (202)

| Vignette | Map | Before | After |
|---|---|---|---|
| `BELDUM_BONSLY_METANG` | caverns | METAGROSS keeps looking back to check nobody's been left behind. | METANG floats ahead with a BELDUM in tow. METAGROSS hums nearby. |
| `BELDUM_BONSLY_SUDOWOODO` | caverns | A family out for a walk, with SUDOWOODO in front. | The SUDOWOODO walk the cave with their BONSLY, pretending to be trees. |
| `DIGLETT_GEODUDE_DIGLETT` | caverns | Something keeps popping up out of the ground. | DIGLETT and DUGTRIO keep popping up out of the floor, then ducking back down. |
| `DIGLETT_GEODUDE_GRAVELER` | caverns | A family out for a walk, with GOLEM in front. | GRAVELER rolls in front, the GEODUDE clatter behind, and GOLEM brings up the rear. |
| `DUNSPARCE_SABLEYE_MAWILE_DUNSPARCE` | caverns | DUNSPARCE is nibbling at the grass, quite at ease. | The DUNSPARCE chew at the soft rock, their little wings buzzing. |
| `DUNSPARCE_SABLEYE_MAWILE_MAWILE` | caverns | MAWILE is in no hurry to be anywhere. | The MAWILE stroll about, their big jaws swinging behind them. |
| `DUNSPARCE_SABLEYE_MAWILE_SABLEYE` | caverns | SABLEYE sniffs the air, then goes back to exploring. | The SABLEYE poke around for gems. Their eyes glint in the dark. |
| `MEWTWO` | caverns | MEWTWO pads about, curious about everything. | MEWTWO wanders the caverns alone. It knows you're here. |
| `ONIX_ARON_LAIRON` | caverns | Wherever AGGRON goes, the little ones go too. | LAIRON lead the ARON to a vein of iron. AGGRON keeps watch. |
| `ONIX_ARON_STEELIX` | caverns | STEELIX leads the way. The little ones do their best to keep up. | STEELIX grinds through the dark with a young ONIX close behind. |
| `PARAS_NINCADA_NINCADA` | caverns | NINJASK watches from up high, ready to take off. | NINJASK zip overhead. Below, NINCADA digs and SHEDINJA just floats. |
| `PARAS_NINCADA_PARASECT` | caverns | PARASECT keeps looking back to check nobody's been left behind. | PARASECT nibbles at the cave moss while little PARAS copies it. |
| `WHISMUR_WYNAUT_LOUDRED` | caverns | EXPLOUD leads the way. The little ones do their best to keep up. | LOUDRED and EXPLOUD are trying to whisper for WHISMUR's sake. It isn't working. |
| `WHISMUR_WYNAUT_WOBBUFFET` | caverns | Wherever WOBBUFFET goes, the little ones go too. | The WYNAUT bounce after WOBBUFFET, saluting everything they pass. |
| `ZUBAT_NOSEPASS_PROBOPASS` | caverns | Wherever PROBOPASS goes, the little ones go too. | The NOSEPASS march behind PROBOPASS, every nose pointing the same way. |
| `ZUBAT_NOSEPASS_ZUBAT` | caverns | They hop from perch to perch, keeping an eye on you. | ZUBAT, GOLBAT and CROBAT flit from ledge to ledge, ears turned toward you. |
| `FOSSIL_POOL_RELICANTH_KABUTO` | deep | KABUTOPS pads about, curious about everything. | The KABUTO scuttle across the seabed. The KABUTOPS stay close. |
| `FOSSIL_POOL_RELICANTH_OMANYTE` | deep | OMASTAR is in no hurry to be anywhere. | OMANYTE and OMASTAR crawl along the sand, as they did long ago. |
| `FOSSIL_POOL_RELICANTH_RELICANTH` | deep | RELICANTH sniffs the air, then goes back to exploring. | RELICANTH drifts over the old seabed, unchanged for a hundred million years. |
| `HORSEA_CHINCHOU_CHINCHOU` | deep | LANTURN sniffs the air, then goes back to exploring. | The CHINCHOU and LANTURN light up the seabed like a string of lamps. |
| `HORSEA_CHINCHOU_HORSEA` | deep | KINGDRA pads about, curious about everything. | HORSEA, SEADRA and KINGDRA drift through the kelp in the dark. |
| `KYOGRE` | deep | KYOGRE sniffs the air, then goes back to exploring. | KYOGRE drifts in the deepest water. The whole sea seems to breathe with it. |
| `LUGIA` | deep | LUGIA pads about, curious about everything. | LUGIA glides through the deep, slow and silent. |
| `REEF_CLAMPERL_CLAMPERL` | deep | HUNTAIL sniffs the air, then goes back to exploring. | HUNTAIL and GOREBYSS circle the CLAMPERL, keeping an eye on their pearls. |
| `REEF_CLAMPERL_CORSOLA` | deep | CORSOLA is in no hurry to be anywhere. | CORSOLA rests by the reef, its branches swaying in the current. |
| `REEF_CLAMPERL_LUVDISC` | deep | LUVDISC pads about, curious about everything. | The LUVDISC dart about in pairs, never far apart. |
| `REMORAID` | deep | OCTILLERY is in no hurry to be anywhere. | The REMORAID shoot about the dark water. OCTILLERY lurk in the rocks. |
| `CUBONE_GLIGAR_GLIGAR` | dunes | They hop from perch to perch, keeping an eye on you. | GLIGAR and GLISCOR glide from rock to rock on the hot wind. |
| `CUBONE_GLIGAR_MAROWAK` | dunes | MAROWAK leads the way. The little ones do their best to keep up. | The MAROWAK walk with a CUBONE between them, bones held high. |
| `EKANS_RHYHORN_ARBOK` | dunes | Wherever ARBOK goes, the little ones go too. | ARBOK slides across the sand. A small EKANS follows its track. |
| `EKANS_RHYHORN_RHYDON` | dunes | RHYPERIOR keeps looking back to check nobody's been left behind. | The RHYHORN trot behind RHYDON. RHYPERIOR stomps along nearby. |
| `LUNATONE_AND_SOLROCK_BALTOY_CLAYDOL` | dunes | A family out for a walk, with CLAYDOL in front. | The BALTOY spin along behind CLAYDOL in a wobbly line. |
| `LUNATONE_AND_SOLROCK_BALTOY_LUNATONE` | dunes | LUNATONE pads about, curious about everything. | LUNATONE drifts over the dunes, glowing faintly. |
| `LUNATONE_AND_SOLROCK_BALTOY_SOLROCK` | dunes | SOLROCK sniffs the air, then goes back to exploring. | SOLROCK spins slowly over the sand. The air around it shimmers. |
| `PHANPY_CACNEA_CACTURNE` | dunes | CACTURNE keeps looking back to check nobody's been left behind. | The CACNEA shuffle after CACTURNE, looking for shade. |
| `PHANPY_CACNEA_DONPHAN` | dunes | Wherever DONPHAN goes, the little ones go too. | DONPHAN rolls ahead and the little PHANPY tries to keep up. |
| `SANDSHREW_TRAPINCH_SANDSLASH` | dunes | A family out for a walk, with SANDSLASH in front. | SANDSLASH digs for water, and SANDSHREW digs right where it does. |
| `SANDSHREW_TRAPINCH_TRAPINCH` | dunes | Something keeps popping up out of the ground. | TRAPINCH pop up out of the sand. VIBRAVA and FLYGON hum overhead. |
| `DITTO_SENTRET_MUNCHLAX_DITTO` | edge | DITTO is fast asleep. Best not to wake it. | DITTO is fast asleep, a little puddle in the grass. Best not to wake it. |
| `DITTO_SENTRET_MUNCHLAX_FURRET` | edge | Wherever FURRET goes, the little ones go too. | The SENTRET stand up tall behind FURRET, keeping watch. |
| `DITTO_SENTRET_MUNCHLAX_MUNCHLAX` | edge | SNORLAX is snoring softly. | SNORLAX is snoring softly. MUNCHLAX is asleep on its belly. |
| `DODUO_EEVEE_DODUO` | edge | DODRIO pads about, curious about everything. | DODUO and DODRIO run about, every head looking a different way. |
| `DODUO_EEVEE_ESPEON` | edge | A family out for a walk, with ESPEON in front. | An EEVEE trots after ESPEON. The UMBREON glow softly in the dark. |
| `ELECTRIKE_PLUSLE_AND_MINUN_KECLEON_KECLEON` | edge | KECLEON doesn't seem to mind you at all. | KECLEON is grazing in plain sight. Or it thinks it's invisible. |
| `ELECTRIKE_PLUSLE_AND_MINUN_KECLEON_MANECTRIC` | edge | MANECTRIC keeps looking back to check nobody's been left behind. | The ELECTRIKE run after MANECTRIC, sparks crackling in their fur. |
| `ELECTRIKE_PLUSLE_AND_MINUN_KECLEON_PLUSLE` | edge | These two never stop playing. | PLUSLE and MINUN never stop playing. |
| `GIRAFARIG_SNUBBULL_ZIGZAGOON_GIRAFARIG` | edge | GIRAFARIG is nibbling at the grass, quite at ease. | GIRAFARIG nibbles at the grass. Its tail keeps an eye on you. |
| `GIRAFARIG_SNUBBULL_ZIGZAGOON_GRANBULL` | edge | A family out for a walk, with GRANBULL in front. | GRANBULL stomps about with a SNUBBULL at its heels. Neither looks friendly. |
| `GIRAFARIG_SNUBBULL_ZIGZAGOON_LINOONE` | edge | LINOONE leads the way. The little ones do their best to keep up. | LINOONE dashes in a straight line. The ZIGZAGOON zigzag after it. |
| `HOOTHOOT_AIPOM_AMBIPOM` | edge | AMBIPOM keeps looking back to check nobody's been left behind. | The AIPOM swing along behind AMBIPOM, tails first. |
| `HOOTHOOT_AIPOM_HOOTHOOT` | edge | The flock never stays in one place for long. | HOOTHOOT and NOCTOWL glide between the branches, hooting in time. |
| `KANGASKHAN_TAILLOW_SKITTY_DELCATTY` | edge | DELCATTY leads the way. The little ones do their best to keep up. | The SKITTY chase their tails behind DELCATTY, who pretends not to notice. |
| `KANGASKHAN_TAILLOW_SKITTY_TAILLOW` | edge | SWELLOW watches from up high, ready to take off. | TAILLOW and SWELLOW swoop from perch to perch, never still for long. |
| `LICKITUNG_IGGLYBUFF_JIGGLYPUFF` | edge | WIGGLYTUFF leads the way. The little ones do their best to keep up. | The IGGLYBUFF bounce after JIGGLYPUFF. WIGGLYTUFF hums them a song. |
| `LICKITUNG_IGGLYBUFF_LICKILICKY` | edge | A family out for a walk, with LICKILICKY in front. | LICKILICKY grazes with LICKITUNG, licking every leaf first. |
| `MEOWTH_MAREEP_FLAAFFY` | edge | AMPHAROS keeps looking back to check nobody's been left behind. | FLAAFFY herd the MAREEP along while AMPHAROS lights the way. |
| `MEOWTH_MAREEP_PERSIAN` | edge | Wherever PERSIAN goes, the little ones go too. | PERSIAN lounges in the grass. A MEOWTH copies its every stretch. |
| `NIDORAN_F_RANCH_MILTANK` | edge | MILTANK doesn't seem to mind you at all. | The MILTANK graze calmly. They don't seem to mind you at all. |
| `NIDORAN_F_RANCH_NIDORINA` | edge | NIDOQUEEN leads the way. The little ones do their best to keep up. | NIDORINA leads a little NIDORAN♀ around while NIDOQUEEN watches. |
| `NIDORAN_F_RANCH_TAUROS` | edge | TAUROS is nibbling at the grass, quite at ease. | The TAUROS graze in the dark, tails swishing. |
| `NIDORAN_M_MIME_JR_MR_MIME` | edge | MR. MIME keeps looking back to check nobody's been left behind. | The MIME JR. copy every move MR. MIME makes, a step behind. |
| `NIDORAN_M_MIME_JR_NIDORINO` | edge | Wherever NIDOKING goes, the little ones go too. | NIDORINO shows a NIDORAN♂ the way. NIDOKING patrols nearby. |
| `PIDGEY_RATTATA_PIDGEY` | edge | They hop from perch to perch, keeping an eye on you. | PIDGEY, PIDGEOTTO and PIDGEOT flit from perch to perch, keeping an eye on you. |
| `PIDGEY_RATTATA_RATICATE` | edge | Wherever RATICATE goes, the little ones go too. | The RATTATA follow RATICATE, gnawing at anything they can find. |
| `RALTS` | edge | Wherever GARDEVOIR goes, the little ones go too. | The RALTS follow KIRLIA. GARDEVOIR and GALLADE keep the family safe. |
| `VOLBEAT_AND_ILLUMISE_ILLUMISE` | edge | ILLUMISE is in no hurry to be anywhere. | The ILLUMISE drift about, following a sweet scent. |
| `VOLBEAT_AND_ILLUMISE_VOLBEAT` | edge | VOLBEAT sniffs the air, then goes back to exploring. | The VOLBEAT draw shapes in the night air with their tails. |
| `VOLTORB_PICHU_ELECTRODE` | edge | ELECTRODE keeps looking back to check nobody's been left behind. | ELECTRODE rolls along with a VOLTORB behind it. Careful where you step. |
| `VOLTORB_PICHU_PIKACHU` | edge | A family out for a walk, with RAICHU in front. | PICHU scamper after PIKACHU. RAICHU is keeping an eye on everyone. |
| `CHARMANDER_PONYTA_CHARMELEON` | ember | Wherever CHARIZARD goes, the little ones go too. | CHARMANDER follows CHARMELEON over the rocks. CHARIZARD circles above. |
| `CHARMANDER_PONYTA_PONYTA` | ember | RAPIDASH pads about, curious about everything. | PONYTA and RAPIDASH trot over the hot rocks, manes blazing. |
| `ENTEI` | ember | ENTEI pads about, curious about everything. | ENTEI roams the peaks. The ground grows warm where it walks. |
| `GROUDON` | ember | GROUDON is snoring softly. | GROUDON sleeps by the lava. The ground rumbles with every breath. |
| `GROWLITHE_CYNDAQUIL_ARCANINE` | ember | ARCANINE leads the way. The little ones do their best to keep up. | ARCANINE leads the way, and GROWLITHE does its best to keep up. |
| `GROWLITHE_CYNDAQUIL_QUILAVA` | ember | Wherever TYPHLOSION goes, the little ones go too. | The CYNDAQUIL follow QUILAVA, flames flaring. TYPHLOSION keeps watch. |
| `HOUNDOUR_MAGBY_HOUNDOOM` | ember | HOUNDOOM leads the way. The little ones do their best to keep up. | HOUNDOOM prowls the dark with a HOUNDOUR at its side. |
| `HOUNDOUR_MAGBY_MAGMAR` | ember | Wherever MAGMORTAR goes, the little ones go too. | The MAGBY toddle after MAGMAR. MAGMORTAR stands guard. |
| `KOFFING_SLUGMA_MAGCARGO` | ember | A family out for a walk, with MAGCARGO in front. | The SLUGMA ooze along behind MAGCARGO, leaving warm trails. |
| `KOFFING_SLUGMA_WEEZING` | ember | WEEZING keeps looking back to check nobody's been left behind. | WEEZING floats along with a KOFFING behind it. The air smells awful. |
| `MOLTRES` | ember | They hop from perch to perch, keeping an eye on you. | MOLTRES flies from peak to peak. The sky glows wherever it lands. |
| `NUMEL_TORKOAL_SPINDA_FLAREON_CAMERUPT` | ember | CAMERUPT keeps looking back to check nobody's been left behind. | CAMERUPT plods along with a NUMEL close behind it. |
| `NUMEL_TORKOAL_SPINDA_FLAREON_FLAREON` | ember | FLAREON is in no hurry to be anywhere. | The FLAREON fluff up their fur against the night air. |
| `NUMEL_TORKOAL_SPINDA_FLAREON_SPINDA` | ember | SPINDA sniffs the air, then goes back to exploring. | The SPINDA totter around. Nobody can tell where they're going. |
| `NUMEL_TORKOAL_SPINDA_FLAREON_TORKOAL` | ember | TORKOAL is fast asleep. Best not to wake it. | TORKOAL is fast asleep, puffing smoke. Best not to wake it. |
| `VULPIX_TORCHIC_COMBUSKEN` | ember | A family out for a walk, with BLAZIKEN in front. | The TORCHIC hop after COMBUSKEN. BLAZIKEN watches over them. |
| `VULPIX_TORCHIC_NINETALES` | ember | NINETALES keeps looking back to check nobody's been left behind. | NINETALES walks slowly so the little VULPIX can keep up. |
| `BELLSPROUT_SPINARAK_ARIADOS` | forest | A family out for a walk, with ARIADOS in front. | The SPINARAK creep after ARIADOS, trailing silk. |
| `BELLSPROUT_SPINARAK_WEEPINBELL` | forest | VICTREEBEL keeps looking back to check nobody's been left behind. | BELLSPROUT sways after WEEPINBELL. VICTREEBEL waits nearby. |
| `BULBASAUR_HERACROSS_AND_PINSIR_HERACROSS` | forest | These two aren't about to back down. | HERACROSS and PINSIR aren't about to back down. |
| `BULBASAUR_HERACROSS_AND_PINSIR_IVYSAUR` | forest | Wherever VENUSAUR goes, the little ones go too. | The BULBASAUR follow IVYSAUR. VENUSAUR soaks up the sun nearby. |
| `CATERPIE_LEDYBA_LEDYBA` | forest | They hop from perch to perch, keeping an eye on you. | LEDYBA and LEDIAN flutter from branch to branch. |
| `CATERPIE_LEDYBA_METAPOD` | forest | BUTTERFREE keeps looking back to check nobody's been left behind. | CATERPIE follows METAPOD very slowly. BUTTERFREE flutters above. |
| `CHIKORITA_CASCOON_BAYLEEF` | forest | A family out for a walk, with MEGANIUM in front. | CHIKORITA trots after BAYLEEF. MEGANIUM's scent fills the air. |
| `CHIKORITA_CASCOON_CASCOON` | forest | DUSTOX pads about, curious about everything. | The CASCOON shuffle about. DUSTOX flutters close by. |
| `HOPPIP_SUNKERN_HOPPIP` | forest | The flock never stays in one place for long. | HOPPIP, SKIPLOOM and JUMPLUFF ride the breeze from tree to tree. |
| `HOPPIP_SUNKERN_SUNFLORA` | forest | SUNFLORA leads the way. The little ones do their best to keep up. | The SUNKERN follow SUNFLORA from one sunny spot to the next. |
| `ODDISH_LEAFEON_GLOOM` | forest | Wherever VILEPLUME goes, the little ones go too. | ODDISH and GLOOM wander through the leaves. VILEPLUME and BELLOSSOM rest nearby. |
| `ODDISH_LEAFEON_LEAFEON` | forest | LEAFEON is nibbling at the grass, quite at ease. | The LEAFEON nibble at the grass, quite at ease. |
| `PINECO_SEEDOT_FORRETRESS` | forest | Wherever FORRETRESS goes, the little ones go too. | FORRETRESS rolls along with a PINECO close behind. |
| `PINECO_SEEDOT_NUZLEAF` | forest | SHIFTRY keeps looking back to check nobody's been left behind. | The SEEDOT follow NUZLEAF. SHIFTRY watches from the trees. |
| `POOCHYENA_SLAKOTH_MIGHTYENA` | forest | MIGHTYENA keeps looking back to check nobody's been left behind. | MIGHTYENA prowls the forest with a POOCHYENA at its heels. |
| `POOCHYENA_SLAKOTH_SLAKOTH` | forest | SLAKING is fast asleep. Best not to wake it. | SLAKING and the SLAKOTH are fast asleep. VIGOROTH can't sit still. |
| `SCYTHER_WURMPLE_SCYTHER` | forest | SCIZOR watches from up high, ready to take off. | SCYTHER darts between the trees. SCIZOR prowls below. |
| `SCYTHER_WURMPLE_SILCOON` | forest | BEAUTIFLY keeps looking back to check nobody's been left behind. | The WURMPLE crawl after SILCOON. BEAUTIFLY flutters above. |
| `STANTLER_GULPIN_STANTLER` | forest | STANTLER doesn't seem to mind you at all. | The STANTLER graze. They don't seem to mind you at all. |
| `STANTLER_GULPIN_SWALOT` | forest | Wherever SWALOT goes, the little ones go too. | The GULPIN waddle after SWALOT, swallowing anything they find. |
| `TANGELA_TREECKO_GROVYLE` | forest | Wherever SCEPTILE goes, the little ones go too. | The TREECKO follow GROVYLE through the leaves. SCEPTILE keeps watch. |
| `TANGELA_TREECKO_TANGROWTH` | forest | TANGROWTH leads the way. The little ones do their best to keep up. | TANGROWTH lumbers along. A TANGELA follows in its tangle. |
| `TEDDIURSA_SHROOMISH_BRELOOM` | forest | BRELOOM leads the way. The little ones do their best to keep up. | The SHROOMISH hop after BRELOOM, puffing spores. |
| `TEDDIURSA_SHROOMISH_URSARING` | forest | A family out for a walk, with URSARING in front. | A TEDDIURSA follows URSARING, sniffing for honey. |
| `TROPIUS_BUDEW_ROSELIA` | forest | A family out for a walk, with ROSERADE in front. | The BUDEW follow ROSELIA. ROSERADE fills the air with perfume. |
| `TROPIUS_BUDEW_TROPIUS` | forest | They hop from perch to perch, keeping an eye on you. | The TROPIUS flap slowly from tree to tree. |
| `WEEDLE_VENONAT_KAKUNA` | forest | A family out for a walk, with BEEDRILL in front. | WEEDLE inches after KAKUNA. BEEDRILL buzzes nearby. |
| `WEEDLE_VENONAT_VENOMOTH` | forest | VENOMOTH leads the way. The little ones do their best to keep up. | The VENONAT follow VENOMOTH, eyes shining in the dark. |
| `ARTICUNO` | frost | They hop from perch to perch, keeping an eye on you. | ARTICUNO glides from peak to peak. Snow falls wherever it goes. |
| `SEEL_SPHEAL_SEEL` | frost | DEWGONG pads about, curious about everything. | SEEL and DEWGONG lounge on the ice, not bothered by the cold. |
| `SEEL_SPHEAL_SPHEAL` | frost | WALREIN sniffs the air, then goes back to exploring. | The SPHEAL roll across the ice. SEALEO and WALREIN keep an eye on them. |
| `SMOOCHUM_SNORUNT_GLALIE` | frost | GLALIE keeps looking back to check nobody's been left behind. | A SNORUNT follows GLALIE. The FROSLASS drift close behind. |
| `SMOOCHUM_SNORUNT_JYNX` | frost | Wherever JYNX goes, the little ones go too. | JYNX glides over the snow. A SMOOCHUM copies her walk. |
| `SNEASEL` | frost | A family out for a walk, with WEAVILE in front. | The SNEASEL follow WEAVILE through the night, claws flashing. |
| `SWINUB_DELIBIRD_GLACEON_DELIBIRD` | frost | DELIBIRD watches from up high, ready to take off. | The DELIBIRD hop from rock to rock with their sacks. |
| `SWINUB_DELIBIRD_GLACEON_GLACEON` | frost | GLACEON is in no hurry to be anywhere. | The GLACEON stroll over the snow. It sparkles where they step. |
| `SWINUB_DELIBIRD_GLACEON_PILOSWINE` | frost | MAMOSWINE leads the way. The little ones do their best to keep up. | SWINUB follows PILOSWINE, snout to the snow. MAMOSWINE stomps nearby. |
| `CLEFFA` | heart | Wherever CLEFABLE goes, the little ones go too. | The CLEFFA follow CLEFAIRY under the stars. CLEFABLE watches the sky. |
| `DEOXYS_ATTACK` | heart | DEOXYS is in no hurry to be anywhere. | DEOXYS drifts across the garden, looking at everything. |
| `HAPPINY` | heart | BLISSEY keeps looking back to check nobody's been left behind. | The HAPPINY follow CHANSEY. BLISSEY makes sure no one gets lost. |
| `MEW` | heart | MEW sniffs the air, then goes back to exploring. | MEW drifts about the garden, playing with anything it finds. |
| `PORYGON` | heart | PORYGON-Z floats about, curious about everything. | PORYGON, PORYGON2 and PORYGON-Z float about, curious about everything. |
| `TOGEPI` | heart | They hop from perch to perch, keeping an eye on you. | The TOGEPI toddle about. TOGETIC and TOGEKISS fly above them. |
| `ABSOL` | highlands | ABSOL is in no hurry to be anywhere. | ABSOL walks the highlands alone, watching the sky. |
| `AERODACTYL_SHUCKLE_SKARMORY_CASTFORM_NORMAL_AERODACTYL` | highlands | AERODACTYL watches from up high, ready to take off. | The AERODACTYL swoop between the peaks, screeching. |
| `AERODACTYL_SHUCKLE_SKARMORY_CASTFORM_NORMAL_CASTFORM_NORMAL` | highlands | They hop from perch to perch, keeping an eye on you. | CASTFORM floats from perch to perch, waiting for the weather to change. |
| `AERODACTYL_SHUCKLE_SKARMORY_CASTFORM_NORMAL_SHUCKLE` | highlands | SHUCKLE is fast asleep. Best not to wake it. | The SHUCKLE are fast asleep in their shells. Best not to wake them. |
| `AERODACTYL_SHUCKLE_SKARMORY_CASTFORM_NORMAL_SKARMORY` | highlands | The flock never stays in one place for long. | The SKARMORY flap from cliff to cliff, steel wings clanging. |
| `ELEKID_MEDITITE_ELECTABUZZ` | highlands | ELECTIVIRE keeps looking back to check nobody's been left behind. | ELEKID follows ELECTABUZZ around. ELECTIVIRE crackles nearby. |
| `ELEKID_MEDITITE_MEDICHAM` | highlands | A family out for a walk, with MEDICHAM in front. | The MEDITITE follow MEDICHAM, practicing their breathing. |
| `HO_OH` | highlands | The flock never stays in one place for long. | HO-OH flies from peak to peak. Rainbow light follows it. |
| `LARVITAR_MAKUHITA_HARIYAMA` | highlands | Wherever HARIYAMA goes, the little ones go too. | The MAKUHITA follow HARIYAMA, slapping at anything in reach. |
| `LARVITAR_MAKUHITA_PUPITAR` | highlands | TYRANITAR leads the way. The little ones do their best to keep up. | LARVITAR follows PUPITAR. TYRANITAR shakes the ground nearby. |
| `MAGNEMITE_SPOINK_MAGNETON` | highlands | MAGNEZONE leads the way. The little ones do their best to keep up. | MAGNEMITE follows MAGNETON. MAGNEZONE hums along beside them. |
| `MAGNEMITE_SPOINK_SPOINK` | highlands | GRUMPIG just can't keep still. | The SPOINK and GRUMPIG bounce in place. They just can't keep still. |
| `MANKEY_MACHOP_MACHOKE` | highlands | A family out for a walk, with MACHAMP in front. | The MACHOP march after MACHOKE. MACHAMP leads the training. |
| `MANKEY_MACHOP_PRIMEAPE` | highlands | PRIMEAPE keeps looking back to check nobody's been left behind. | PRIMEAPE stomps about. MANKEY copies its every stomp. |
| `RAIKOU` | highlands | RAIKOU sniffs the air, then goes back to exploring. | RAIKOU roams the highlands. Thunder rolls wherever it walks. |
| `RAYQUAZA` | highlands | RAYQUAZA watches from up high, ready to take off. | RAYQUAZA flies from peak to peak, high above the clouds. |
| `SPEAROW_BAGON_SHELGON` | highlands | Wherever SALAMENCE goes, the little ones go too. | The BAGON follow SHELGON. SALAMENCE circles the cliffs above. |
| `SPEAROW_BAGON_SPEAROW` | highlands | They hop from perch to perch, keeping an eye on you. | SPEAROW and FEAROW flap from perch to perch, squawking at you. |
| `SWABLU_ZANGOOSE_AND_SEVIPER_SWABLU` | highlands | They hop from perch to perch, keeping an eye on you. | SWABLU and ALTARIA flutter from perch to perch, humming. |
| `SWABLU_ZANGOOSE_AND_SEVIPER_ZANGOOSE` | highlands | These two aren't about to back down. | ZANGOOSE and SEVIPER aren't about to back down. |
| `TYROGUE_JOLTEON_HITMONLEE` | highlands | Wherever HITMONLEE goes, the little ones go too. | TYROGUE follows HITMONLEE. HITMONCHAN and HITMONTOP spar nearby. |
| `TYROGUE_JOLTEON_JOLTEON` | highlands | JOLTEON pads about, curious about everything. | The JOLTEON dart about, sparks crackling in their fur. |
| `ZAPDOS` | highlands | ZAPDOS watches from up high, ready to take off. | ZAPDOS flies from peak to peak. Thunder follows it. |
| `BARBOACH` | riverlands | Splash! Splash! WHISCASH is having a great time. | BARBOACH swims laps. Splash! WHISCASH is having a great time. |
| `CORPHISH_FEEBAS_CORPHISH` | riverlands | CRAWDAUNT swims round and round without a care. | CORPHISH and CRAWDAUNT swim round and round, claws snapping. |
| `CORPHISH_FEEBAS_FEEBAS` | riverlands | Splash! Splash! MILOTIC is having a great time. | Splash! Splash! FEEBAS and MILOTIC play in the water. |
| `DRATINI_YANMA_DRAGONAIR` | riverlands | Wherever DRAGONITE goes, the little ones go too. | DRATINI follows DRAGONAIR along the river. DRAGONITE flies above. |
| `DRATINI_YANMA_YANMA` | riverlands | YANMEGA watches from up high, ready to take off. | YANMA and YANMEGA zip from perch to perch over the water. |
| `FARFETCHD_TOTODILE_FARFETCHD` | riverlands | They hop from perch to perch, keeping an eye on you. | The FARFETCH'D flap from perch to perch, leeks held tight. |
| `FARFETCHD_TOTODILE_TOTODILE` | riverlands | FERALIGATR swims round and round without a care. | TOTODILE and CROCONAW swim laps. FERALIGATR watches from the bank. |
| `GOLDEEN_MUDKIP_GOLDEEN` | riverlands | SEAKING glides through the water in lazy circles. | GOLDEEN and SEAKING glide through the water in lazy circles. |
| `GOLDEEN_MUDKIP_MUDKIP` | riverlands | SWAMPERT swims round and round without a care. | MUDKIP swims laps. MARSHTOMP and SWAMPERT wait on the bank. |
| `LAPRAS_FERRY_LAPRAS` | riverlands | LAPRAS gives the little ones a ride. | LAPRAS gives a little LOTAD a ride. |
| `LAPRAS_FERRY_LOMBRE` | riverlands | LUDICOLO is nibbling at the grass, quite at ease. | LOMBRE and LUDICOLO nibble at the reeds, humming. |
| `MAGIKARP_AZURILL_AZURILL` | riverlands | AZUMARILL glides through the water in lazy circles. | AZURILL bounces on the bank. MARILL and AZUMARILL swim in lazy circles. |
| `MAGIKARP_AZURILL_MAGIKARP` | riverlands | Splash! Splash! GYARADOS is having a great time. | Splash! Splash! The MAGIKARP flop about while GYARADOS circles above. |
| `POLIWAG_VAPOREON_POLIWAG` | riverlands | POLIWRATH glides through the water in lazy circles. | POLIWAG and POLIWHIRL swim in lazy circles. POLIWRATH and POLITOED watch. |
| `POLIWAG_VAPOREON_VAPOREON` | riverlands | VAPOREON pads about, curious about everything. | The VAPOREON wander along the bank, slipping in and out of the water. |
| `PSYDUCK_SLOWPOKE_PSYDUCK` | riverlands | GOLDUCK swims round and round without a care. | PSYDUCK and GOLDUCK swim round and round without a care. |
| `PSYDUCK_SLOWPOKE_SLOWPOKE` | riverlands | SLOWBRO is fast asleep. Best not to wake it. | SLOWPOKE and SLOWBRO are fast asleep. SLOWKING swims laps nearby. |
| `SUICUNE` | riverlands | SUICUNE is in no hurry to be anywhere. | SUICUNE walks by the river. The water runs clearer where it goes. |
| `WOOPER_SURSKIT_SURSKIT` | riverlands | The flock never stays in one place for long. | The SURSKIT skate about. The MASQUERAIN flutter overhead. |
| `WOOPER_SURSKIT_WOOPER` | riverlands | QUAGSIRE sniffs the air, then goes back to exploring. | WOOPER and QUAGSIRE wander along the bank, smiling at nothing. |
| `ABRA` | ruins | Wherever ALAKAZAM goes, the little ones go too. | The ABRA follow KADABRA, teleporting to keep up. ALAKAZAM watches. |
| `DROWZEE_DUSKULL_DUSCLOPS` | ruins | Wherever DUSKNOIR goes, the little ones go too. | The DUSKULL drift after DUSCLOPS. DUSKNOIR watches from the dark. |
| `DROWZEE_DUSKULL_HYPNO` | ruins | HYPNO leads the way. The little ones do their best to keep up. | DROWZEE follows HYPNO. Don't look at the coin. |
| `GRIMER_GASTLY_HAUNTER` | ruins | A family out for a walk, with GENGAR in front. | The GASTLY float after HAUNTER. GENGAR grins from the shadows. |
| `GRIMER_GASTLY_MUK` | ruins | MUK keeps looking back to check nobody's been left behind. | GRIMER oozes after MUK. The smell is something else. |
| `MISDREAVUS_SHUPPET_BANETTE` | ruins | A family out for a walk, with BANETTE in front. | The SHUPPET float after BANETTE, looking for a grudge to nibble. |
| `MISDREAVUS_SHUPPET_MISMAGIUS` | ruins | MISMAGIUS keeps looking back to check nobody's been left behind. | MISDREAVUS follows MISMAGIUS, whispering. |
| `NATU_MURKROW_MURKROW` | ruins | HONCHKROW watches from up high, ready to take off. | The MURKROW flap from ledge to ledge. The HONCHKROW watch over them. |
| `NATU_MURKROW_NATU` | ruins | They hop from perch to perch, keeping an eye on you. | NATU and the XATU hop from perch to perch, staring at nothing. |
| `REGIGIGAS` | ruins | REGIGIGAS is snoring softly. | REGIGIGAS is asleep. Even so, the ground hums under it. |
| `REGI_TRIO_REGICE` | ruins | REGICE is snoring softly. | REGICE sleeps, still as ice. The air around it is freezing. |
| `REGI_TRIO_REGISTEEL` | ruins | REGISTEEL is fast asleep. Best not to wake it. | REGISTEEL is fast asleep. Its body is cold to the touch. |
| `UNOWN_SMEARGLE_CHINGLING_CHIMECHO` | ruins | CHIMECHO leads the way. The little ones do their best to keep up. | The CHINGLING jingle along behind CHIMECHO. |
| `UNOWN_SMEARGLE_CHINGLING_SMEARGLE` | ruins | SMEARGLE is nibbling at the grass, quite at ease. | SMEARGLE is painting the ruins, one stroke at a time. |
| `UNOWN_SMEARGLE_CHINGLING_UNOWN` | ruins | UNOWN pads about, curious about everything. | The UNOWN drift past the old walls, as if they're reading them. |
| `ANCIENT_SEABED_ARMALDO` | shore | A family out for a walk, with ARMALDO in front. | The ANORITH follow ARMALDO along the shore, claws raised. |
| `ANCIENT_SEABED_CRADILY` | shore | CRADILY keeps looking back to check nobody's been left behind. | LILEEP sways after CRADILY, as if they're still at the bottom of the sea. |
| `EXEGGCUTE_WINGULL_EXEGGUTOR` | shore | Wherever EXEGGUTOR goes, the little ones go too. | EXEGGCUTE rolls along after EXEGGUTOR, under the palms. |
| `EXEGGCUTE_WINGULL_WINGULL` | shore | They hop from perch to perch, keeping an eye on you. | WINGULL and PELIPPER hop from perch to perch, crying at the sea. |
| `LATIAS` | shore | LATIAS sniffs the air, then goes back to exploring. | LATIAS wanders the shore. It seems curious about you. |
| `LATIOS` | shore | LATIOS is in no hurry to be anywhere. | LATIOS wanders the shore alone, watching the sea. |
| `QWILFISH_CARVANHA_WAILMER_CARVANHA` | shore | Splash! Splash! SHARPEDO is having a great time. | CARVANHA and SHARPEDO cut through the water. Splash! |
| `QWILFISH_CARVANHA_WAILMER_QWILFISH` | shore | QWILFISH glides through the water in lazy circles. | QWILFISH glides through the water in lazy circles, spikes out. |
| `QWILFISH_CARVANHA_WAILMER_WAILMER` | shore | Splash! Splash! WAILORD is having a great time. | Splash! Splash! WAILMER and WAILORD are having a great time. |
| `SHELLDER_KRABBY_KRABBY` | shore | KINGLER pads about, curious about everything. | KRABBY and KINGLER scuttle sideways across the sand. |
| `SHELLDER_KRABBY_SHELLDER` | shore | CLOYSTER glides through the water in lazy circles. | SHELLDER and the CLOYSTER glide through the water in lazy circles. |
| `SQUIRTLE_TENTACOOL_SQUIRTLE` | shore | BLASTOISE swims round and round without a care. | SQUIRTLE, WARTORTLE and BLASTOISE swim round and round without a care. |
| `SQUIRTLE_TENTACOOL_TENTACOOL` | shore | Splash! Splash! TENTACRUEL is having a great time. | Splash! Splash! The TENTACOOL and TENTACRUEL bob in the waves. |
| `STARYU_MANTYKE_MANTYKE` | shore | MANTINE watches from up high, ready to take off. | MANTYKE and MANTINE glide over the waves. |
| `STARYU_MANTYKE_STARYU` | shore | STARMIE swims round and round without a care. | STARYU and the STARMIE swim in circles, their cores glowing. |

## Voice-line descriptions (256)

`data/hoenn/mon_voice_lines.txt`, sound `|` description.

| Before | After |
|---|---|
| rain: …Sol. \| The rain doesn't bother it. It's waiting for something. | rain: …Sol. \| The rain doesn't bother ABSOL. It's waiting for something. |
| GRRROOOH! \| The ground shakes a little. | GRRROOOH! \| AGGRON stomps. The ground shakes a little. |
| Kazam! \| One spoon bends, then bends back. | Kazam! \| One of ALAKAZAM's spoons bends, then bends back. |
| Altaaa… {NOTE} \| The song drifts up and away. | Altaaa… {NOTE} \| ALTARIA's song drifts up and away. |
| Ampha! \| The orb on its tail lights up the way. | Ampha! \| The orb on AMPHAROS's tail lights up the way. |
| snow: …… \| The snow on its head doesn't help its mood. | snow: …… \| The snow on ANNIHILAPE's head doesn't help its mood. |
| Grrooaarh! \| Embers fall from its mane. | Grrooaarh! \| Embers fall from ARCANINE-H's mane. |
| snow: Arca… \| The snow melts before it touches its mane. | snow: Arca… \| The snow melts before it touches ARCANINE-H's mane. |
| …………. \| You feel very small. | …………. \| ARCEUS looks down at you. You feel very small. |
| …Ar. \| The air hums like a struck bell. | …Ar. \| The air around ARCEUS hums like a struck bell. |
| rain: Kiii… \| Raindrops sparkle on its web. | rain: Kiii… \| Raindrops sparkle on ARIADOS's web. |
| Ar-ti-cuuuu… \| The air around it turns cold. | Ar-ti-cuuuu… \| The air around ARTICUNO turns cold. |
| Articuno! \| Snowflakes drift from its wings. | Articuno! \| Snowflakes drift from ARTICUNO's wings. |
| Cuuu… \| Your breath fogs up. | Cuuu… \| ARTICUNO breathes out. Your breath fogs up. |
| snow: Cuuu… \| The snow swirls around it like it's dancing. | snow: Cuuu… \| The snow swirls around ARTICUNO like it's dancing. |
| Bay-leef! \| The leaves on its neck smell spicy. | Bay-leef! \| The leaves on BAYLEEF's neck smell spicy. |
| rain: Bay! \| The leaves around its neck are dripping. It looks happy. | rain: Bay! \| The leaves around BAYLEEF's neck are dripping. It looks happy. |
| BZZZ! \| Something rustled. It's on guard. | BZZZ! \| Something rustled. BEEDRILL is on guard. |
| snow: Toise… \| Snow is piling up on its shell. It doesn't mind. | snow: Toise… \| Snow is piling up on BLASTOISE's shell. It doesn't mind. |
| Breloom! \| Spores puff from its cap. | Breloom! \| Spores puff from BRELOOM's cap. |
| Bulba! \| The bulb on its back puffs a sweet smell. | Bulba! \| The bulb on BULBASAUR's back puffs a sweet smell. |
| Butterfree… \| Fine dust sparkles from its wings. | Butterfree… \| Fine dust sparkles from BUTTERFREE's wings. |
| Camerupt! \| The ground under it is warm. | Camerupt! \| The ground under CAMERUPT is warm. |
| Grooah! \| A little lava bubbles out. It doesn't care. | Grooah! \| A little lava bubbles out. CAMERUPT doesn't care. |
| ash: Rupt… \| Ash settles on its humps. It looks at home. | ash: Rupt… \| Ash settles on CAMERUPT's humps. It looks at home. |
| Form! \| Ice crystals swirl around it. | Form! \| Ice crystals swirl around CASTFORM. |
| GROOOAR! \| A flame spurts from its mouth. | GROOOAR! \| A flame spurts from CHARIZARD's mouth. |
| snow: Char… \| The snow hisses into steam around its tail. | snow: Char… \| The snow hisses into steam around CHARIZARD's tail. |
| Chikorita! \| A sweet scent drifts from its leaf. | Chikorita! \| A sweet scent drifts from CHIKORITA's leaf. |
| Clamperl… \| The pearl inside glimmers. | Clamperl… \| The pearl inside CLAMPERL glimmers. |
| sand: Clay… dol… \| The sandstorm doesn't touch it at all. | sand: Clay… dol… \| The sandstorm doesn't touch CLAYDOL at all. |
| Bzz-bee! \| The three faces argue among themselves. | Bzz-bee! \| COMBEE's three faces argue among themselves. |
| Combee! Bee? Bee! \| They finally agree to say hi. | Combee! Bee? Bee! \| COMBEE's three faces finally agree to say hi. |
| Bee-bee-bee! \| All three faces buzz at once. | Bee-bee-bee! \| All three of COMBEE's faces buzz at once. |
| Combee… \| The bottom one looks tired. | Combee… \| COMBEE's bottom face looks tired. |
| Cynda! \| The flames on its back puff up. | Cynda! \| The flames on CYNDAQUIL's back puff up. |
| ash: Cynda! \| The flames on its back puff out the ash. | ash: Cynda! \| The flames on CYNDAQUIL's back puff out the ash. |
| Diglett! \| Just its head. Always just its head. | Diglett! \| Just DIGLETT's head. Always just its head. |
| Do! Dri! O! \| All three heads talk at once. | Do! Dri! O! \| All three of DODRIO's heads talk at once. |
| Dri… \| One head is asleep. The other two are arguing. | Dri… \| One of DODRIO's heads is asleep. The other two are arguing. |
| Rio! \| The left head pecks the middle one. | Rio! \| DODRIO's left head pecks the middle one. |
| rain: Do! Dri! O! \| All three heads shake the rain off. | rain: Do! Dri! O! \| All three of DODRIO's heads shake the rain off. |
| snow: Dodrio… \| Three heads, three runny beaks. | snow: Dodrio… \| DODRIO: three heads, three runny beaks. |
| Do-do! \| Both heads chirp at once. | Do-do! \| Both of DODUO's heads chirp at once. |
| Duo! \| One head looks at you, the other looks away. | Duo! \| One of DODUO's heads looks at you, the other looks away. |
| Do? Duo? \| They can't decide who talks first. | Do? Duo? \| DODUO's heads can't decide who talks first. |
| Doduo… \| They take turns napping. | Doduo… \| DODUO's two heads take turns napping. |
| snow: Do-do! \| Both heads are tucked into its feathers. | snow: Do-do! \| Both heads are tucked into DODUO's feathers. |
| Dragonair! \| The air around it feels clean and calm. | Dragonair! \| The air around DRAGONAIR feels clean and calm. |
| rain: Nairrr… \| The orbs on its tail glow softly in the rain. | rain: Nairrr… \| The orbs on DRAGONAIR's tail glow softly in the rain. |
| Dudun! Dudunsparce! \| All three segments wiggle. | Dudun! Dudunsparce! \| All three of DUDUNSPARCE's segments wiggle. |
| Trio-trio-trio! \| Three heads pop up and down. | Trio-trio-trio! \| DUGTRIO's three heads pop up and down. |
| Dug! Dug! Dug! \| They take turns saying it. | Dug! Dug! Dug! \| DUGTRIO's heads take turns saying it. |
| Dugtrio! \| They pop up in a row. | Dugtrio! \| DUGTRIO pops up in a row. |
| Trio… \| Two are asleep. One is keeping watch. | Trio… \| Two of DUGTRIO's heads are asleep. One is keeping watch. |
| Dug-trio! \| They dig a ring around themselves. | Dug-trio! \| DUGTRIO digs a ring around itself. |
| rain: …Clops. \| The rain falls right through its hands. | rain: …Clops. \| The rain falls right through DUSCLOPS's hands. |
| ………. \| The mouth on its belly smiles. | ………. \| The mouth on DUSKNOIR's belly smiles. |
| snow: Kull… \| The snow falls right through it. | snow: Kull… \| The snow falls right through DUSKULL. |
| Buzz! Buzz! \| Sparks jump between its antennae. | Buzz! Buzz! \| Sparks jump between ELECTABUZZ's antennae. |
| Rike! \| Little sparks crackle in its fur. | Rike! \| Little sparks crackle in ELECTRIKE's fur. |
| Zzzt… \| The grass on its head stands up. | Zzzt… \| The grass on ELECTRODE-H's head stands up. |
| Hmm… \| Is it a Poké Ball? An old one, maybe. | Hmm… \| Is ELECTRODE-H a POKé BALL? An old one, maybe. |
| GRAAAOOH! \| The air turns hot. | GRAAAOOH! \| ENTEI roars. The air turns hot. |
| ash: ……. \| The falling ash glows as it drifts past its mane. | ash: ……. \| The falling ash glows as it drifts past ENTEI's mane. |
| Pe-on… \| The jewel on its forehead glows. | Pe-on… \| The jewel on ESPEON's forehead glows. |
| Egg! Egg! Egg! \| They all talk at once. | Egg! Egg! Egg! \| Every EXEGGCUTE talks at once. |
| Exeggcute! \| They roll around in a heap. | Exeggcute! \| EXEGGCUTE rolls around in a heap. |
| Cute… \| One of them has a crack. It's fine. | Cute… \| One of EXEGGCUTE's eggs has a crack. It's fine. |
| Egg? Eggcute? \| They're arguing about something. | Egg? Eggcute? \| EXEGGCUTE's eggs are arguing about something. |
| Exegg! \| They line up for you. Six of them. | Exegg! \| EXEGGCUTE lines up for you. All six of them. |
| EXPLOOOUD!! \| Your ears ring. | EXPLOOOUD!! \| EXPLOUD lets loose. Your ears ring. |
| Exploud! \| The tubes on its body whistle. | Exploud! \| The tubes on EXPLOUD's body whistle. |
| Fari-giraf! \| Both heads nod at you. | Fari-giraf! \| Both of FARIGIRAF's heads nod at you. |
| Giraf… \| The tail head is chewing something. | Giraf… \| FARIGIRAF's tail head is chewing something. |
| Rafff… \| Both heads yawn at once. | Rafff… \| Both of FARIGIRAF's heads yawn at once. |
| sand: Flyyy… \| The sandstorm is its home. It's happy here. | sand: Flyyy… \| The sandstorm is FLYGON's home. It's happy here. |
| Tress! \| Something clanks inside. | Tress! \| Something clanks inside FORRETRESS. |
| snow: …Tress. \| Frost has formed on its shell. | snow: …Tress. \| Frost has formed on FORRETRESS's shell. |
| rain: …Tress. \| The rain drums on its shell. Tink, tink. | rain: …Tress. \| The rain drums on FORRETRESS's shell. Tink, tink. |
| Fro… slass… \| A cold breath brushes your neck. | Fro… slass… \| FROSLASS drifts by. A cold breath brushes your neck. |
| snow: Gas… \| The snow blows right through it. | snow: Gas… \| The snow blows right through GASTLY. |
| Riga… \| The tail head is watching you too. | Riga… \| GIRAFARIG's tail head is watching you too. |
| rain: Gira… \| Both heads are trying to stay dry. | rain: Gira… \| Both of GIRAFARIG's heads are trying to stay dry. |
| storm: Rig! \| The tail head bites at the lightning. | storm: Rig! \| GIRAFARIG's tail head bites at the lightning. |
| Glooo… \| A very strong smell. Oof. | Glooo… \| A very strong smell comes off GLOOM. Oof. |
| rain: Glooom… \| The rain made its smell even stronger. | rain: Glooom… \| The rain made GLOOM's smell even stronger. |
| rain: Goldeen! \| The rain makes the water dance. It loves it. | rain: Goldeen! \| The rain makes the water dance. GOLDEEN loves it. |
| Golduck… \| The gem on its head shines. | Golduck… \| The gem on GOLDUCK's head shines. |
| snow: Golem… \| Snow is piling up on its shell. | snow: Golem… \| Snow is piling up on GOLEM's shell. |
| Grim… \| A smell rises. Oof. | Grim… \| A smell rises off GRIMER. Oof. |
| rain: Grim… \| The rain is washing it away a bit. It doesn't like that. | rain: Grim… \| The rain is washing GRIMER away a bit. It doesn't like that. |
| GROOOOOOH! \| The ground under it is warm. | GROOOOOOH! \| The ground under GROUDON is warm. |
| fog: Grooh… \| Steam rolls off its body into the fog. | fog: Grooh… \| Steam rolls off GROUDON's body into the fog. |
| ash: GROOH. \| The ash melts into its back like snow on a stove. | ash: GROOH. \| The ash melts into GROUDON's back like snow on a stove. |
| Growlithe! \| A hard little rock helmet. A big bark. | Growlithe! \| GROWLITHE-H: a hard little rock helmet. A big bark. |
| ash: Grum… \| Ash keeps landing on its pearls. It keeps wiping them. | ash: Grum… \| Ash keeps landing on GRUMPIG's pearls. It keeps wiping them. |
| fog: Grum… \| The pearls on its head glow through the fog. | fog: Grum… \| The pearls on GRUMPIG's head glow through the fog. |
| Pip! \| A gust almost carries it away. | Pip! \| A gust almost carries HOPPIP away. |
| Grrr… \| Embers glow in its mouth. | Grrr… \| Embers glow in HOUNDOOM's mouth. |
| ash: Grrr… \| The ash falls around it. It doesn't care. | ash: Grrr… \| The ash falls around HOUNDOOM. It doesn't care. |
| Houndour! \| A little smoke puffs from its nose. | Houndour! \| A little smoke puffs from HOUNDOUR's nose. |
| Hooo-oooh! \| Rainbow light ripples through its feathers. | Hooo-oooh! \| Rainbow light ripples through HO-OH's feathers. |
| Ho-Oh! \| A warm wind sweeps past you. | Ho-Oh! \| HO-OH beats its wings. A warm wind sweeps past you. |
| Hypno! \| Don't look at the coin. Don't look at it. | Hypno! \| Don't look at the coin. Don't look at HYPNO. |
| Ivysaur! \| The bud on its back is getting heavy. | Ivysaur! \| The bud on IVYSAUR's back is getting heavy. |
| Kakuna. \| Something inside it is changing. | Kakuna. \| Something inside KAKUNA is changing. |
| rain: …Kuna. \| The rain plinks off its shell. | rain: …Kuna. \| The rain plinks off KAKUNA's shell. |
| Kangaskhan! \| The little one peeks out of the pouch. | Kangaskhan! \| The little one peeks out of KANGASKHAN's pouch. |
| Kanga! \| The baby waves at you. | Kanga! \| The baby in KANGASKHAN's pouch waves at you. |
| …Kecleon? \| You almost walked past it. | …Kecleon? \| You almost walked past KECLEON. |
| storm: Leon! \| Every flash of lightning makes it show up. | storm: Leon! \| Every flash of lightning makes KECLEON show up. |
| Krrr-ler… \| Bubbles foam at its mouth. | Krrr-ler… \| Bubbles foam at KINGLER's mouth. |
| Koffing! \| A puff of gas. Cough! | Koffing! \| KOFFING lets out a puff of gas. Cough! |
| rain: Koff… \| The rain is thinning its gas. It's sad about it. | rain: Koff… \| The rain is thinning KOFFING's gas. It's sad about it. |
| ………. \| The sea is quiet around it. | ………. \| The sea is quiet around KYOGRE. |
| Kyooo… \| A rumble deep as the sea. | Kyooo… \| KYOGRE rumbles, deep as the sea. |
| rain: Lo-taaad! \| The rain fills its leaf like a little pond. | rain: Lo-taaad! \| The rain fills LOTAD's leaf like a little pond. |
| LOUDRED! \| You cover your ears. | LOUDRED! \| LOUDRED shouts. You cover your ears. |
| sand: …… \| The sand blows past it. It doesn't move an inch. | sand: …… \| The sand blows past LUNATONE. It doesn't move an inch. |
| MACHAMP! \| Four arms flex at once. | MACHAMP! \| MACHAMP flexes all four arms at once. |
| fog: Champ! \| All four arms flex in the fog. Very dramatic. | fog: Champ! \| MACHAMP flexes all four arms in the fog. Very dramatic. |
| Magby! \| A little puff of smoke. | Magby! \| MAGBY lets out a little puff of smoke. |
| Go… \| The ground under it hardens. | Go… \| The ground under MAGCARGO hardens. |
| Magmar! \| Flames ripple over its body. | Magmar! \| Flames ripple over MAGMAR's body. |
| Mag… \| The air around it shimmers. | Mag… \| The air around MAGMAR shimmers. |
| ash: Maaag… \| Flames lick up through the falling ash. | ash: Maaag… \| MAGMAR's flames lick up through the falling ash. |
| Magneton! \| Three of them buzz together. | Magneton! \| MAGNETON's three units buzz together. |
| Ton… \| The air hums with static. | Ton… \| The air around MAGNETON hums with static. |
| Bzzt-bzzt! \| They spin in a triangle. | Bzzt-bzzt! \| MAGNETON spins in a triangle. |
| Magneton! \| Your bag starts to float. | Magneton! \| MAGNETON hums. Your bag starts to float. |
| Ton? \| Six eyes blink at you. | Ton? \| MAGNETON's six eyes blink at you. |
| fog: Bzzt-zzt! \| All three of it are looking different ways. | fog: Bzzt-zzt! \| MAGNETON's three units are all looking different ways. |
| MOOOO-swine! \| The ground shakes. | MOOOO-swine! \| MAMOSWINE stamps. The ground shakes. |
| snow: Mamoswine! \| This is its weather. It's thrilled. | snow: Mamoswine! \| This is MAMOSWINE's weather. It's thrilled. |
| Man! \| A Remoraid clings to it. | Man! \| A REMORAID clings to MANTINE. |
| Ma-ree! \| Static jumps when you get close. | Ma-ree! \| Static jumps off MAREEP's wool when you get close. |
| Mega… \| You feel relaxed. | Mega… \| MEGANIUM's scent drifts over. You feel relaxed. |
| Metapod. \| Still not moving. | Metapod. \| METAPOD is still not moving. |
| rain: …… \| Raindrops roll off its hard shell. | rain: …… \| Raindrops roll off METAPOD's hard shell. |
| snow: Dreavus… \| The cold makes its whispers sound even creepier. | snow: Dreavus… \| The cold makes MISDREAVUS's whispers sound even creepier. |
| Mismagius! \| The jewels on its neck shine. | Mismagius! \| The jewels on MISMAGIUS's neck shine. |
| Tres! \| The air is hot. | Tres! \| The air around MOLTRES is hot. |
| ash: Moltres… \| Ash swirls around it like a crown. | ash: Moltres… \| Ash swirls around MOLTRES like a crown. |
| rain: Natu… \| The rain is falling on it. It doesn't move. | rain: Natu… \| The rain is falling on NATU. It doesn't move. |
| …Tales. \| They say it lives for a thousand years. | …Tales. \| They say NINETALES lives for a thousand years. |
| Jask! \| Now it's behind you. | Jask! \| Now NINJASK is behind you. |
| Jask? \| You blink. It's already gone. | Jask? \| You blink. NINJASK is already gone. |
| Nu! \| The hump on its back is warm as a stove. | Nu! \| The hump on NUMEL's back is warm as a stove. |
| snow: Onix… \| Snow is piling up on its boulders. | snow: Onix… \| Snow is piling up on ONIX's boulders. |
| snow: Qwil… \| Frost has formed on every spike. | snow: Qwil… \| Frost has formed on every one of OVERQWIL's spikes. |
| Paras! \| The mushrooms on its back wiggle. | Paras! \| The mushrooms on PARAS's back wiggle. |
| Paras… \| The mushrooms look happier than it does. | Paras… \| The mushrooms look happier than PARAS does. |
| Parasect… \| The mushroom is in charge now. | Parasect… \| The mushroom on PARASECT is in charge now. |
| Para… \| A puff of spores drifts up. Achoo! | Para… \| A puff of spores drifts up from PARASECT. Achoo! |
| Per… \| The jewel on its forehead glints. | Per… \| The jewel on PERSIAN's forehead glints. |
| Pichu! \| Little sparks pop from its cheeks. | Pichu! \| Little sparks pop from PICHU's cheeks. |
| Pineco! \| Bits of bark stick to it. | Pineco! \| Bits of bark stick to PINECO. |
| Poliwag! \| The swirl on its belly spins. | Poliwag! \| The swirl on POLIWAG's belly spins. |
| Poliwhirl! \| Don't stare at its swirl. Too late. | Poliwhirl! \| Don't stare at POLIWHIRL's swirl. Too late. |
| rain: Nyta… \| The rain hisses into steam on its mane. | rain: Nyta… \| The rain hisses into steam on PONYTA's mane. |
| snow: Ponyta! \| The snowflakes melt before they reach it. | snow: Ponyta! \| The snowflakes melt before they reach PONYTA. |
| rain: Psy… \| The cool rain soothes its headache a little. | rain: Psy… \| The cool rain soothes PSYDUCK's headache a little. |
| GRAAAOOW! \| Thunder rolls in the distance. | GRAAAOOW! \| RAIKOU roars. Thunder rolls in the distance. |
| fog: …Kou. \| Lightning flickers somewhere in the fog. | fog: …Kou. \| Lightning flickers around RAIKOU in the fog. |
| rain: Dash… \| Steam rises off its mane in the rain. | rain: Dash… \| Steam rises off RAPIDASH's mane in the rain. |
| GRAAAAA! \| The sky rumbles. | GRAAAAA! \| RAYQUAZA roars. The sky rumbles. |
| Ice… \| Ice… Its dots blink in a pattern. | Ice… \| Ice… REGICE's dots blink in a pattern. |
| Re-gi-ce! \| The air around it freezes. | Re-gi-ce! \| The air around REGICE freezes. |
| Regidrago… \| Dragon energy hums inside it. | Regidrago… \| Dragon energy hums inside REGIDRAGO. |
| ……. \| You feel very small. | ……. \| REGIGIGAS towers over you. You feel very small. |
| sand: Don! \| The sand bounces off its armor. | sand: Don! \| The sand bounces off RHYDON's armor. |
| Roselia! \| The roses on its hands bloom. | Roselia! \| The roses on ROSELIA's hands bloom. |
| Lia… \| A sweet perfume drifts over. | Lia… \| A sweet perfume drifts over from ROSELIA. |
| Sala! \| A burst of flame rolls up into the sky. | Sala! \| SALAMENCE breathes a burst of flame up into the sky. |
| sand: Sandslash! \| The sandstorm is its favorite weather. | sand: Sandslash! \| The sandstorm is SANDSLASH's favorite weather. |
| Sci? \| The eyes on its pincers stare at you. | Sci? \| The eyes on SCIZOR's pincers stare at you. |
| snow: Mory… \| Snow is collecting on its steel wings. | snow: Mory… \| Snow is collecting on SKARMORY's steel wings. |
| storm: SKARMORY! \| The wind howls through its wings. | storm: SKARMORY! \| The wind howls through SKARMORY's wings. |
| Slowbro… \| The Shellder on its tail is biting harder. | Slowbro… \| The Shellder on SLOWBRO's tail is biting harder. |
| rain: …Bro. \| The Shellder on its tail is enjoying the rain. | rain: …Bro. \| The Shellder on SLOWBRO's tail is enjoying the rain. |
| Gma… \| If it cools down, it hardens. It's keeping busy. | Gma… \| If SLUGMA cools down, it hardens. It's keeping busy. |
| ash: Slug… \| The ash sizzles where it lands on its back. | ash: Slug… \| The ash sizzles where it lands on SLUGMA's back. |
| sand: …Sol. \| The sand whirls around it in a slow circle. | sand: …Sol. \| The sand whirls around SOLROCK in a slow circle. |
| Spinarak? \| The face on its back stares at you too. | Spinarak? \| The face on SPINARAK's back stares at you too. |
| rain: Spina… \| Raindrops sparkle on its tiny web. | rain: Spina… \| Raindrops sparkle on SPINARAK's tiny web. |
| Stant… \| You feel a little dizzy looking at its antlers. | Stant… \| You feel a little dizzy looking at STANTLER's antlers. |
| rain: Stant… \| The rain drips off its antlers. | rain: Stant… \| The rain drips off STANTLER's antlers. |
| Cune… \| The air around it is fresh and clean. | Cune… \| The air around SUICUNE is fresh and clean. |
| rain: Cune… \| The rain seems clearer where it stands. | rain: Cune… \| The rain seems clearer where SUICUNE stands. |
| storm: …Suicune. \| The storm doesn't move it at all. | storm: …Suicune. \| The storm doesn't move SUICUNE at all. |
| Gela… \| Nobody has ever seen what's under there. | Gela… \| Nobody has ever seen what's under TANGELA's vines. |
| Tan! \| A vine reaches out and pats your hand. | Tan! \| One of TANGELA's vines reaches out and pats your hand. |
| Tangela? \| Two eyes peek out of the tangle. | Tangela? \| Two eyes peek out of TANGELA's tangle. |
| snow: Tangela… \| Snow has settled on its vines. It shivers. | snow: Tangela… \| Snow has settled on TANGELA's vines. It shivers. |
| Ursa… \| The moon on its forehead shines. | Ursa… \| The moon on TEDDIURSA's forehead shines. |
| storm: Tenta! \| The waves toss it around. It doesn't mind. | storm: Tenta! \| The waves toss TENTACOOL around. It doesn't mind. |
| rain: Tentacruel… \| The rain doesn't bother it at all. | rain: Tentacruel… \| The rain doesn't bother TENTACRUEL at all. |
| Torkoal! \| Black smoke puffs from its nose. | Torkoal! \| Black smoke puffs from TORKOAL's nose. |
| ash: Torkoal! \| The ash makes it feel right at home. | ash: Torkoal! \| The ash makes TORKOAL feel right at home. |
| Tropius! \| The fruit around its neck smells sweet. | Tropius! \| The fruit around TROPIUS's neck smells sweet. |
| TYPHLOSION! \| Flames burst from its neck. | TYPHLOSION! \| Flames burst from TYPHLOSION's neck. |
| Sion… \| The flames flicker low. It trusts you. | Sion… \| The flames flicker low. TYPHLOSION trusts you. |
| Typhlosion… \| Purple flames dance around its neck. | Typhlosion… \| Purple flames dance around TYPHLOSION-H's neck. |
| ……. \| You get the feeling it's trying to tell you a word. | ……. \| You get the feeling UNOWN is trying to tell you a word. |
| Ursa… \| The mark on its forehead glows like a full moon. | Ursa… \| The mark on URSALUNA's forehead glows like a full moon. |
| Ring… \| The ring on its chest glows faintly. | Ring… \| The ring on URSARING's chest glows faintly. |
| Venomoth! \| Powder sparkles from its wings. | Venomoth! \| Powder sparkles from VENOMOTH's wings. |
| Venusaur… \| The flower on its back gives off a soothing scent. | Venusaur… \| The flower on VENUSAUR's back gives off a soothing scent. |
| rain: Saur! \| The flower on its back opens in the rain. | rain: Saur! \| The flower on VENUSAUR's back opens in the rain. |
| Vibra! \| The air hums around it. | Vibra! \| The air hums around VIBRAVA. |
| Bzzt! \| Sparks crackle across its shell. | Bzzt! \| Sparks crackle across VOLTORB's shell. |
| Bzzt! \| The little fuse on top fizzles. | Bzzt! \| The little fuse on top of VOLTORB-H fizzles. |
| Wai… \| A spray from its blowhole rains down on you. | Wai… \| A spray from WAILORD's blowhole rains down on you. |
| Weedle! \| The stinger on its head wiggles. | Weedle! \| The stinger on WEEDLE's head wiggles. |
| Weezing! \| Both heads puff out smoke. | Weezing! \| Both of WEEZING's heads puff out smoke. |
| Zing… \| The two heads are arguing. | Zing… \| WEEZING's two heads are arguing. |
| Wee! \| The little head sneezes. | Wee! \| WEEZING's little head sneezes. |
| Weezing? \| Both heads turn to look at you. | Weezing? \| Both of WEEZING's heads turn to look at you. |
| Whis! \| If it gets startled, it'll scream. Gently. | Whis! \| If WHISMUR gets startled, it'll scream. Gently. |
| GYAAAH! \| Lightning crackles across its feathers. | GYAAAH! \| Lightning crackles across ZAPDOS's feathers. |
| Dos! \| The air hums with electricity. | Dos! \| The air around ZAPDOS hums with electricity. |
| fog: Zap… \| Flashes of light flicker through the fog. | fog: Zap… \| Flashes of light flicker through the fog around ZAPDOS. |
| ash: Arca! \| The ash sizzles away before it reaches its mane. | ash: Arca! \| The ash sizzles away before it reaches ARCANINE's mane. |
| BLAAZE! \| Flames burst from its wrists. | BLAAZE! \| Flames burst from BLAZIKEN's wrists. |
| Turne… \| The wind whistles through its needles. | Turne… \| The wind whistles through CACTURNE's needles. |
| Cas… \| Something inside its cocoon shifts. | Cas… \| Something inside CASCOON's cocoon shifts. |
| rain: …… \| The rain beads up on its silk and rolls off. | rain: …… \| The rain beads up on CASCOON's silk and rolls off. |
| rain: Craw! \| The rain puts it in an even worse mood. | rain: Craw! \| The rain puts CRAWDAUNT in an even worse mood. |
| ………. \| The crystal in its chest glows. | ………. \| The crystal in DEOXYS's chest glows. |
| …Xys. \| The air around it feels charged. | …Xys. \| The air around DEOXYS feels charged. |
| Dus… \| Toxic dust drifts from its wings. | Dus… \| Toxic dust drifts from DUSTOX's wings. |
| rain: …Tox. \| The rain is washing the dust off its wings. | rain: …Tox. \| The rain is washing the dust off DUSTOX's wings. |
| fog: Vire! \| Sparks flicker through the fog around it. | fog: Vire! \| Sparks flicker through the fog around ELECTIVIRE. |
| Exeggutor! \| All three heads say it at once. | Exeggutor! \| EXEGGUTOR's three heads say its name at once. |
| Eggu… \| One of its heads is asleep. | Eggu… \| One of EXEGGUTOR's heads is asleep. |
| rain: Fee! \| The rain makes ripples all around it. | rain: Fee! \| The rain makes ripples all around FEEBAS. |
| Glace! \| The air around it is icy. | Glace! \| The air around GLACEON is icy. |
| rain: …Vyle. \| The rain runs off its leaves. | rain: …Vyle. \| The rain runs off GROVYLE's leaves. |
| …Teon. \| Sparks crackle between its spikes. | …Teon. \| Sparks crackle between JOLTEON's spikes. |
| fog: Jolt! \| Little sparks light up the fog. | fog: Jolt! \| Little sparks off JOLTEON light up the fog. |
| rain: Ludi! Colo! {NOTE} \| The rain is the best music. It's dancing harder than ever. | rain: Ludi! Colo! {NOTE} \| The rain is the best music. LUDICOLO is dancing harder than ever. |
| Magmor! \| Flames shoot from its arm cannons. | Magmor! \| Flames shoot from MAGMORTAR's arm cannons. |
| Quila! \| Flames flare from its neck. | Quila! \| Flames flare from QUILAVA's neck. |
| Roserade! \| A sweet smell fills the air. | Roserade! \| A sweet smell drifts from ROSERADE's bouquets. |
| rain: …Tile. \| The rain doesn't bother it. It stays cool. | rain: …Tile. \| The rain doesn't bother SCEPTILE. It stays cool. |
| …… \| There's nothing inside. You're sure of it. | …… \| There's nothing inside SHEDINJA. You're sure of it. |
| Shroo! \| Spores puff from its cap. | Shroo! \| Spores puff from SHROOMISH's cap. |
| rain: …… \| Raindrops bead up on its silk. | rain: …… \| Raindrops bead up on SILCOON's silk. |
| rain: Sur! \| The raindrops make ripples it has to skate around. | rain: Sur! \| The raindrops make ripples SURSKIT has to skate around. |
| Togekiss! {NOTE} \| You feel lucky. | Togekiss! {NOTE} \| TOGEKISS smiles at you. You feel lucky. |
| GRRAAAH! \| The ground shakes. | GRRAAAH! \| TYRANITAR roars. The ground shakes. |
| rain: Vigo! \| The rain isn't slowing it down. | rain: Vigo! \| The rain isn't slowing VIGOROTH down. |
| Vile… \| The smell is very strong. | Vile… \| The smell around VILEPLUME is very strong. |
| Vileplume! \| Pollen puffs out. | Vileplume! \| Pollen puffs out of VILEPLUME's petals. |
| rain: Whis! \| The rain makes ripples in its pond. | rain: Whis! \| The rain makes ripples in WHISCASH's pond. |

## Trainer intro pool

`tools/hoenn/gen_hoenn_trainers.py`, the hopeful trainers' line:

- Before: `"They say you beat RED himself.\\nI don't care! Battle me anyway!",`
- After: `"They say you beat LANCE himself.\\nI don't care! Battle me anyway!",`

## Follow-ups (Dec 7, Aidan)

### CIANWOOD's bell lady (`data/maps/CianwoodHouse1_hns/scripts.inc`, HnS's hermit)

- She reacts to whichever bell you carry, CLEAR BELL first, on either story path. Before, the LUGIA path only ever checked the TIDAL BELL, though the TIN TOWER sage hands out the CLEAR BELL on that path too (part 35b).
- Her lines were reworded:
  - item names are in capitals (CLEAR BELL, TIDAL BELL);
  - `…` replaces `...`;
  - the intro says what she was after (both sets of bells) instead of "I tried to reach the tower and dive into the ocean";
  - "on this beach" became "up here", since her house is on the hilltop;
  - the bell stories no longer repeat "just like the ones at the waterfall basin".

### Times of day

- The hour has been taken out of every event line:
  - 8 hint and rumor lines;
  - the ECRUTEAK dance and SLATEPORT fish market texts, their two radio lines, and ETHAN/LYRA's CERULEAN line.
- These lines now say "in the evening", "in the morning", "until evening" or "from evening until dawn".
- The journal keeps the hours (Aidan, Dec 11): its when-lines and rumors still say "6 to 7 PM", "from 6 PM until dawn", "6 to 10 AM" and so on.
- A new tip, `TIP_TIMES`, gives the starting hours ("Morning starts at 6 AM and the day at 10 AM. Evening starts at 6 PM, but it's short: night falls at 7 PM."). Ten POKéMON CENTER hint NPCs across the three regions say it.

## Re-merged after the Dec 11 merge (#283)

Ten PRs landed on `hoenn` before this pass. Where both changed the same text:

- **Squirtle Squad, CERULEAN rework, BULBASAUR's runt:** the merged PRs rewrote these scenes, so their text was kept and the pass's rules applied on top (`…Good`, SATURDAYS).
- **BULBASAUR's garden:** the journal and BILL's grandpa both say "above the cape's overlook" (they had drifted to "the cape" and "the overlook").
- **CHARMANDER's hint line** stays hour-free ("one evening, at dusk").
- Every other change of the pass auto-merged unchanged; a line-by-line check found nothing of it reverted.
- **#284 and #285 (LYRA's KANTO calls, JENNY's contact, Bryan's Dec 9 fixes)** landed after that. Only one line overlapped: the mediums' call keeps #284's "was coming" with the pass's CHAMPION.
