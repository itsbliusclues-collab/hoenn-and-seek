# Kanto stories, in depth (v4)

Part of the v4 set: `v4-overview.md` (how stories work, rewards, every decision and resource in one list), this file, and `v4-hoenn.md`. Ideas only; nothing is built.

**How to read an entry**
- **Where / who** names real maps from the repo.
- **Starts** says how you hear of it, and what the person says if you aren't ready yet (the journal then records that).
- **Journal** lists the entry's steps as the journal would show them. Each line replaces the one before.
- **Build** names the engine it reuses, new objects and maps, and any risk (screen budget, flags).
- **Decide** has the questions for Brock, each with my default in bold. **Needs from you** lists art or text only Brock can give. "Nothing" means Claude can build it alone.
- Sizes: S ≈ a day, M ≈ a few scenes over several maps, L = a new map, art or engine.


## Brock's answers (Dec 11, 7:51 PM CT)
- **K1:** the letter is read only if you choose to (a YES/NO when SILVER asks).
- **K2:** Claude shows the letter's text to Brock before it's built (draft below in this file).
- **K4:** the house isn't ours; the foreman's family lives there. Nothing needed from Brock except a look at the map mockups before building.
- **K5:** armored MEWTWO sprites by othienka on DeviantArt: overworld <https://www.deviantart.com/othienka/art/Armored-Mewtwo-Overworld-Sprite-462810380>, battle <https://www.deviantart.com/othienka/art/Armored-Mewtwo-v3-Battlesprite-Action-Pose-596885410>. Credit othienka in CREDITS.md. DeviantArt is blocked from cloud sessions, so the PNGs have to be attached when K5 is built. **Brock sent the sheet (7:59 PM):** a JPEG preview with front, back, shiny palette and a 4×4-frame overworld, normal and shiny. Claude's check: style fits HnS; needs the original PNG (the JPEG blurs colours), the front is a little over 64 px tall and the back is bigger than 64×64 (both get fitted by Claude, shown to Brock), the overworld frames map onto MEWTWO's 6-frame strip, and the menu icon is made from the overworld's front frame. Palette (15 colours + transparent, front/back shared, shiny index-matched) checked once the PNG is in.
- **K5 art, decided (Brock, 8:08 PM):** all from **othienka** (front from the clean PNG Brock sent, back and overworld cleaned from the preview sheet; files in `armored-mewtwo/`), credited in CREDITS.md. zoltron19's overworld is kept in the folder but not used.
- **Every other decision:** Claude's default stands unless Brock says otherwise (Brock, 8:08 PM).
- **K6:** 5 hiders a week. **K7:** the KOFFING trail doesn't count SAFARI steps.
- **K8:** Claude picks the 12 Pokémon. A week is the game's own: weekly events reset every SUNDAY at midnight by the game clock (`src/hoenn_time.c`), and changing the weekday in the clock settings doesn't count as a new week. So one family per SUNDAY; if you miss a SUNDAY, that family is still waiting the next one.
- **K9:** no ghost battle. **The player chooses** (Brock, 7:59 PM): CUBONE comes with you or stays with FUJI, both fine.
- **K10:** the maiden is there all night (not only evenings).
- **Built (line 2, Dec 12):** K8's 12 picks: the OLD MAN (SLOWPOKE, CHANSEY, PSYDUCK), a MOTHER for her daughter (CLEFAIRY, JIGGLYPUFF, PIKACHU), a RUNNER (GROWLITHE, PONYTA, DODUO), a BOY with no POKéMON yet (ODDISH, POLIWAG, ABRA); hosted by FUJI's granddaughter, since FUJI is at the SOUL HOUSE in HnS. K9 follows FUJI's MAROWAK (in HnS the CUBONE has grown up), text as in the scene draft Brock got. K10's maiden uses the KIMONO sprite with its own palette (no faded recolour yet).
- **Built (line 4b, Dec 12):** K24's CLEFAIRY and pile are in the sand south of MT. MOON's square (the dancers' map), not the cave. K12's GORDON camps by the side cave east of VICTORY ROAD's entrance; his granddaughter is NELL (LASS), his daughter is mentioned but not shown; the son-in-law keeps his SWINUB.
- **Built (line 4c, Dec 12):** HnS's ROUTE 24 has no bridge trainers (HGSS dropped them), so K31's five are new: CALE, ALI, TIMMY, RELI, SHANE, grown up now; they're out on SATURDAY mornings and days.
- **K11:** ~~opposite gender to the player~~ (Aidan, Dec 22: one androgynous look for everyone, with RichardPT and Remer's sprites). **Afterwards they're in the overworld with a PIDGEOT** (their PIDGEY grown up), in PALLET by OAK's lab.
- **K12:** he doesn't win the LEAGUE. After reaching AGATHA he battles you one last time, then retires: Claude decides his home and family (below).
- **K13:** free MAGNET TRAIN rides ("more symbolic").
- **K16:** 3–4 sleepers per town. **K17:** partner double. **K18:** no catching from the DRATINI family. **K25:** SEAFOAM's snow day. **K30:** tag battles.

### K2 draft: GIOVANNI's letter (for Brock to read)
Written the night he lost to RED for the third time, before he left. Each line is one text box.

> To my son,
>
> A child beat me today. The third time. I think he'll be the last.
>
> I told you that strength was the only thing that mattered. I built everything I have on that, and I made you watch me do it.
>
> It isn't true. Today I watched that child's Pokémon get up again and again for him, and I couldn't name one of mine that would do the same for me.
>
> I'm leaving. I won't ask you to forgive me. I won't ask you to follow me.
>
> Don't become what I was. Become something I couldn't.
>
> Your father

### K12: the challenger's retirement (Claude's pick)
- **Who:** an old VETERAN called **GORDON**. His signature Pokémon is a **TAUROS** ("never learned to wait, same as me"), which is why his TM is DOUBLE-EDGE.
- **The last battle:** the SATURDAY after INDIGO's guard tells you he reached AGATHA, he's back at his camp by VICTORY ROAD, packing up. One last full battle, his best team.
- **Where he retires:** the house on ROUTE 2 (`Route2_House_hns`, near VIRIDIAN, in sight of the road to the LEAGUE). The man who lives there today is his son-in-law.
- **Family:** his daughter, who kept the house while he chased the LEAGUE, and his granddaughter, who wants to be a trainer. She battles you once with the young TAUROS he gave her.
- **In the house afterwards:** GORDON sits by the window with his TAUROS beside him. Lines change with your progress (he follows your LEAGUE results; he's proud you got further than he did).


---

## ROCKET's leftovers (VIRIDIAN, after OFFICER JENNY's Kanto finale)

### K1. The unopened safe ⭐ (M)
- **Where / who:** `ViridianCity_Gym_hns` (BLUE), `SaffronCity_SilphCo_hns` (lobby), `CeladonCity_GameCorner_hns`, OFFICER JENNY (she stays in VIRIDIAN after her finale).
- **Starts:** BLUE's GYM guide mentions builders found "a safe in the old boss's wall". Needs JENNY's gauntlet won and 8 Kanto BADGES. Too early, BLUE says: "Some safe turned up in the wall. JENNY wants it left alone until her case is closed." Journal: *"BLUE found a safe in the GYM's wall. OFFICER JENNY wants her VIRIDIAN case closed first."*
- **Story:** BLUE wants it gone, not opened: "Whatever's in there is his, not mine." JENNY wants it opened as evidence. You do the legwork. The code is in three places only GIOVANNI's people would know.
- **Journal:**
  1. "The safe in BLUE's GYM takes a three-number code. JENNY thinks ROCKET's old haunts hold the numbers."
  2. "First number: scratched under the GYM's statue. (1 of 3)"
  3. "Second number: an old visitor's pass in SILPH CO.'s lobby, in the lost-and-found. (2 of 3)"
  4. "Third number: the GAME CORNER's back counter in CELADON. JENNY has the key. (3 of 3)"
  5. "Open the safe in VIRIDIAN."
- **Ending:** inside are an AMULET COIN (PERSIAN's), a sealed letter addressed to "my son", and a lab page headed *PROJECT: ARMOR, CINNABAR*. JENNY keeps the page as evidence; BLUE hands you the letter and walks out.
- **Reward:** AMULET COIN, TM115 NASTY PLOT (the safe's lining: "a TM case, never opened"). **Unlocks** K2 and the rumor for *Under the MANSION* (K5).
- **Build:** a `trainer`-less chain on the chain engine (three talk spots). New objects: the statue's bg event, a lost-and-found clerk line in SILPH (existing receptionist with a `call`), a counter bg event inside the GAME CORNER (that map is over the screen baseline, so no new object there). A flag block of about 8.
- **Decide:** should the letter's text be readable at all? **Yes, in K2, read aloud to SILVER.**
- **Needs from you:** nothing.

### K2. A letter never sent (S–M)
- **Where / who:** `Route22_hns` at night, SILVER (rival sprite and his ladder teams from 2.1-08).
- **Starts:** right after K1. BLUE: "There's a red-haired kid who trains on ROUTE 22 at night. Looks like he's waiting for someone who never comes."
- **Story:** SILVER won't touch the letter. "Read it if you want. I don't care." You read it out: GIOVANNI wrote it after he lost to RED, before he left. It says he's sorry he wasn't the father his son deserved, and that strength isn't the same as being right. SILVER says nothing for a long box, then: "...Doesn't change anything."
- **Choice (YES/NO):** give it to him, or tear it up as he asks.
  - **Give it:** he takes it without a word, battles you, and after: "I'm keeping it. Not because of him."
  - **Tear it:** he battles you, and after: "Good. ...Thanks."
- **Journal:** 1 "Find SILVER on ROUTE 22 at night." 2 "SILVER took the letter." / "You tore up the letter for SILVER."
- **Reward:** 2 STAR PIECES. **After:** some nights SILVER stands outside VIRIDIAN's GYM; he has one line either way. In the capstone he comes (letter given) or sends nothing (letter torn).
- **Build:** one SILVER object on ROUTE 22 (night, flag), one at VIRIDIAN (night, after), his existing ladder battle. Small.
- **Decide:** GIOVANNI's letter text. **Claude drafts it; you read it before it's built** (it's a story-heavy scene).
- **Needs from you:** a yes on the letter's wording.
- **Built (line 4e, Dec 12; Brock approved the letter as drafted):** the letter is read one line per box. SILVER waits by ROUTE 22's pond at night once the safe is open (the safe's text points there). YES gives it to him, NO tears it up. The battle is his INDIGO battle (the 2.1-08 ladder). Afterwards he's outside VIRIDIAN's GYM on MONDAY, WEDNESDAY and FRIDAY nights. The capstone line waits for the capstone story.

---

## CINNABAR reborn (CINNABAR, ROUTES 20–21, SEAFOAM, VERMILION, CELADON)

### K3. BLAINE's lost quiz (S–M)
- **Where / who:** BLAINE at his weekend spot (`CinnabarIsland_PokemonCenter_hns`, (5,5)), CINNABAR's ruins, `Route20_hns`, `SeafoamIslands_1F_hns`, `Route21_hns`, the CINNABAR NURSE.
- **Starts:** BLAINE's weekend talk, after you've beaten him. Needs SURF. "Ever since the eruption, I miss my quiz! I wrote all my riddles in one book, and it's somewhere on these islands."
- **Story:** five riddles in BLAINE's voice, each one pointing to the next scroll. The fifth answer: "It was never lost." He gave the book to the NURSE years ago "for safekeeping" and forgot.
- **Journal:** "BLAINE's first riddle: 'I stood where my GYM stood. What's left of me is warm.' (1 of 5)" … "The fifth riddle has no place in it. Ask someone who's always been here."
- **Reward:** MAGMARIZER (after: BLAINE sells MAGMARIZERS at his weekend spot). **Unlocks** K4.
- **Build:** 5 bg-event scrolls (no objects), BLAINE's existing weekend script gets a `call`. Riddle answers are places, not typed words: you just find the next scroll.
- **Decide:** **Claude writes the riddles; you skim them.**
- **Needs from you:** nothing.
- *Built (line 5a): BLAINE's weekend talk chains into `HoennSeek_EventScript_BlaineQuiz` (`"chain"` in `leader_weekends.json`). Four scrolls (bg events): CINNABAR by the crater (38,20), ROUTE 20's islet (14,6), SEAFOAM 1F above the old GYM door (61,37; moved from (20,46), a walled-in pocket, in the Dec 12 merge), ROUTE 21's sea grass (19,50); the fifth riddle points to CINNABAR's NURSE, who hands over the book. Scrolls only work in order; an old one shows its riddle again. `VAR_HOENN_STORY_QUIZ` (Kanto var +12). MAGMARIZER, then BLAINE sells MAGMARIZERS at his weekend spot.*

### K4. Bricks for CINNABAR ⭐ (L)
- **Where / who:** a foreman (WORKER sprite) in CINNABAR's ruins; VERMILION's `VermilionCity_Bunkhouse_hoenn` (dockers live there already); `CeladonCity_DepartmentStore_*_hns`; a WEEZING in the ash.
- **Starts:** after K3, BLAINE introduces the foreman. Needs 8 Kanto BADGES.
- **Story:** the foreman wants CINNABAR back on the map. Four jobs, and the island changes after each:
  1. **The crew:** the VERMILION dockers' boss won't send his MACHOKE crew to "a dead island" until you beat him. → **tents** go up.
  2. **Timber:** CELADON DEPT. STORE's stockroom has an order waiting; carry it to VERMILION's dock. → a **dock** is built (the boat route starts).
  3. **Stone:** 5 HARD STONES (ROCK TUNNEL, VICTORY ROAD, the rockslide K33). → **a house** frame.
  4. **The squatter:** a WEEZING has made a nest in the ash where the MART goes; move it on (battle, or lure it with a SMOKE BALL). → **a MART**.
- **Twist:** digging the MART's foundation, the crew breaks into a stairwell. BLAINE comes over, looks down, and goes quiet. "...I know what's down there." (From the *Pokémon Adventures* manga: BLAINE helped make MEWTWO.)
- **Journal:** one line per job, then "The crew found stairs under CINNABAR. BLAINE knows where they go."
- **Reward:** PROTECTOR; **a boat** from VERMILION's port to CINNABAR (the sailor's ferry menu gets one more entry); the MART sells fire items. **Unlocks** K5.
- **Build:** the island needs four **map states** (tiles swapped by `setmetatile` on load, or four layouts). This is the big cost: CINNABAR's ruins get new blocks for tents, dock, house and MART door, from HnS's own tiles. The MART interior reuses an HnS mart. A flag block of about 10.
- **Decide:**
  - map states as **metatile swaps on load (cheaper)** or whole layouts;
  - **does the house become yours to decorate?** (Default: no; the foreman's family lives there.)
- **Needs from you:** a look at the four map-state mockups before they're built (new art from existing tiles).
- *Built (line 5b; Brock approved the mockup Dec 12, `hoenn-2.3/kanto-hoenn-story-beats/k4-cinnabar-stages.png`): the FOREMAN stands on CINNABAR's beach once K3 is done and talks once you have all 8 KANTO BADGES. Job 1: HAMISH, the dockers' boss (`TRAINER_DALTON_2`, MACHOKE crew), in VERMILION's bunkhouse. Job 2: CELADON DEPT. STORE 1F's front desk gives the order slip; the boss ships the timber. Job 3: 5 HARD STONES. Job 4: the WEEZING in the grass by the POKéMON CENTER (a SMOKE BALL lures it, or battle it, Lv. 50). `VAR_HOENN_STORY_BRICKS` (Kanto var +13), flags Kanto +0x7B..0x7F. Map states are tile swaps on load (`tools/hoenn/gen_cinnabar_stages.py` -> `HoennCinnabarStages`): the beach cleared (camp), VERMILION port's dock tiles (pier), ROUTE 2's house on the north plateau (copied into CINNABAR's secondary tileset with rock under it), VIRIDIAN's MART in the south grass next to the POKéMON CENTER. Brock (Dec 12): every building must be walkable into; in the mockup the house blocked the only path up from the beach and the MART closed off the west ledge, so both moved, and the tool now walks every stage and fails if a door or any part of the island is cut off. The house and MART interiors come from `buildings.json`. The boat is two boatmen (VERMILION harbor (45,35), CINNABAR's pier), not the HOENN ferry's menu. The MART sells BURN HEAL, FULL HEAL, FIRE STONE, CHARCOAL, HEAT ROCK, FLAME ORB. No tents: no tent tiles exist, so the crew camps on the cleared beach.*

### K5. Under the MANSION (L, the Dec 9 plan)
- Already designed in `2.3-dec9-plan.md` (armored MEWTWO). K1 gives the rumor and K4 gives the door. The only change: the cracked stairwell bg event becomes K4's dug-out stairs, and BLAINE says one line at the top before you go down.
- **Needs from you (already on the list):** the armored MEWTWO sprites.
- *Built (line 5c, Dec 12): the crew's stairs are a cave mouth in CINNABAR's old crater (40,20), not under the MART (the MART moved next to the POKéMON CENTER). BLAINE stands at the top once K4 is done and steps aside for the KANTO champion (`FLAG_IS_KANTO_CHAMPION`); HnS's own BLAINE goes to the FIGHTING DOJO then, so there's only one. The lab (`CinnabarIsland_Lab_hoenn`) is ROCKET HIDEOUT B3F's stair room, corridor and computer room. Scientists GIDEON and CHARLES (`TRAINER_DALTON_3/4`) and ARIANA (`TRAINER_DALTON_5`, she runs and leaves 3 STAR PIECES). The terminal gives FUJI's first page, then the PROJECT: ARMOR log (a save that caught MEWTWO reads that the project closed, and the pod is empty). The armored MEWTWO is `SPECIES_MEWTWO_ARMORED`: MEWTWO's stats with DEFENSE 130, SP. DEF 120, SPEED 100, still pure PSYCHIC; PSYSTRIKE, AURA SPHERE, IRON DEFENSE, RECOVER; ladder level (at least 70). No ball holds it; knocked out, its armor breaks and it teleports away (lose or run and it's back in its pod). CERULEAN CAVE's MEWTWO now needs the armor broken too. `VAR_HOENN_STORY_LAB` (Kanto var +14), flags Kanto +0x80..0x84. No ARMOR SHARD item: the pieces are flavour text.*
- *Rewritten Dec 12 (Bryan: one MEWTWO, PROJECT: M):* FUJI and BLAINE made MEWTWO from MEW's DNA (an eyelash, page 1). The night the MANSION burned ROCKET caught it in the smoke and has kept it in armor under the crater ever since (page 5: "men in black came through the smoke"); there is no second MEWTWO. GIOVANNI's safe (K1) holds the PROJECT: M page, and BLAINE lets you down only with it (JENNY's line points to him; his line without it points to JENNY). ARIANA is gone from the lab (JENNY arrests her in the VIRIDIAN gauntlet): ROCKET's chief scientist **KESSLER** (`TRAINER_DALTON_5`, SCIENTIST, HYPNO, MR. MIME, EXEGGUTOR, STARMIE, ALAKAZAM, PORYGON-Z) stands by the pod and wakes MEWTWO against you once beaten. Its armor breaks, it stares him down and teleports away, and JENNY (called by BLAINE) arrests him: "That was the last ROCKET file I had open in KANTO." The cameo over the crater plays right after the lab (it was at four pages), and CERULEAN CAVE needs only the armor broken (the pages are the story). A save that caught MEWTWO before 2.3 finds the pod empty, fights KESSLER and reads that MEWTWO got away years ago; its MEWTWO trusts you.
- *No pod (Bryan, Dec 12):* the armored MEWTWO stands beside KESSLER at the back of the lab; the armor makes it obey him. Beat KESSLER and he orders it to attack (run, and talking to either of them starts it again). Knocked out, the armored sprite flashes white three times and becomes MEWTWO's own; KESSLER: "No… no, no, no! MEWTWO! Protect me!" and it teleports away at once. A save that caught MEWTWO before 2.3 finds KESSLER alone.
- *Follow-up (Bryan, Dec 12): MEWTWO's choice.* The MEWTWO you catch obeys one turn in four whatever your BADGES (stronger than the game's disobedience), and after every battle it was in, even one it didn't finish, you say what to do: see MR. FUJI. FUJI meets it (it must be in the party; from a box he asks you to bring it), apologizes, and says to take it home: CINNABAR at night, where the MANSION stood. There it chooses you (a telepathic line), and from then on it obeys. Journal entry `MEWTWO_TRUST`; flags Kanto +0x96..0x9A.

---

## Shadows of FUCHSIA (FUCHSIA, ROUTE 15, the SAFARI)

### K6. The hidden students ⭐ (S–M)
- **Where / who:** JANINE at her ROUTE 15 weekend spot (`Route15_hns` (36,14)); five ninja students (NINJA BOY / KUNOICHI trainer sprites, as in HGSS's FUCHSIA GYM where trainers dress as JANINE).
- **Starts:** JANINE's weekend talk once beaten. "My students say no outsider could ever find them. Want to prove them wrong? They're somewhere between here and FUCHSIA."
- **Story:** five students hide in disguise: a statue in FUCHSIA's square that wasn't there yesterday, a tree on the wrong tile, a sign with feet, a boulder that blinks, a fake fisherman. Talking to each reveals them (a puff of smoke, the sprite changes from object to ninja) and starts a battle.
- **Repeats:** a new layout each week (5 sets of 5 spots, chosen by the week number). The first full find is the story; after that it's a weekly reward.
- **Journal:** "JANINE's students are hiding around FUCHSIA and ROUTE 15. Found: 2 of 5."
- **Reward:** first time, TM107 BATON PASS; weekly, a SMOKE BALL or a POISON BARB. **Unlocks** K7.
- **Build:** each disguise is an object with a scenery sprite (statue, tree, sign, rock: HnS has these as objects, e.g. CUT trees and the people's-pet statues) that turns into the ninja when found (two objects: the disguise is removed and the ninja added in its place). Screen budget: FUCHSIA is under baseline; check each spot with `check_screens.py`.
- **Decide:** **5 hiders a week** (could be 3 if you want it shorter); **battles on** (could be "found" with no fight).
- **Needs from you:** nothing.
- *Built (line 4i): one layout, not five: a statue in FUCHSIA's garden, a fisherman at its pond, a cardboard box with feet, a tree on the wrong tile and a boulder that blinks (the box replaced the sign: the SIGN object doesn't draw in HnS). Each is a talk-to battle (KOJI, AYA, HANZO, SHIZUKA, RYUJI, Ninja Boys with three Poison/Ghost/Bug Pokémon each) and vanishes in smoke once beaten; every new week they're all back. The disguise stays a disguise until it's beaten (no swap to a ninja sprite).*


### K7. The stolen scroll (M)
- **Where / who:** KOGA's old study: there's no KOGA house in HnS, so a new upstairs room on `FuchsiaCity_House1_hns` (the house with the BATTLE GIRL), reached by a secret door after K6. The SAFARI's four areas.
- **Starts:** JANINE, after K6: "Father kept a study upstairs. ...Someone's been in it."
- **Story:** KOGA's scroll case is empty, the room smells of poison ink. A KOFFING drawn to the ink took it into the SAFARI. Follow its purple smoke trail (the follow-the-lights engine with a KOFFING object) through the areas; it drops a scroll piece in each. In the last area it fights you (scaled wild battle, no catching).
- **Anime touch:** the study is a short trick room (from *The Ninja Poké-Showdown*): a false wall, a trapdoor back to the stairs, a hidden switch behind a painting.
- **Journal:** "A KOFFING took KOGA's scroll into the SAFARI. Pieces found: 3 of 4."
- **Twist:** the scroll is KOGA's map of a secret path through the SAFARI's back fence.
- **Reward:** RAZOR FANG; **a shortcut gate** from the SAFARI's far area back to FUCHSIA.
- **Build:** a new small room (P4 interiors generator), trick tiles (holes = warps, the false wall = a bg event that removes a block), a light path, a gate object. SAFARI step limits: the light path should not count against your safari steps, or stay short.
- **Decide:** **does the KOFFING trail count SAFARI steps?** (Default: no; you walk it after you leave, from the new gate side.)
- **Needs from you:** a yes on the study room mockup.
- *Built (line 5e; Brock approved the study Dec 12, "if you can make the transition good"): JANINE's weekend talk tells you once K6 is done. The secret door is the cabinet in the house's NE corner (`FuchsiaCity_House1_hns`, 8-10,1): a latch under the lamp, YES, and the cabinet scrapes left one column at a time (3 steps, one STRENGTH sound) over the window and uncovers stairs; the rug moved one column left so the stairs don't cut it. The study (`FuchsiaCity_House1_2F_hoenn`, composed from RED's 2F) has a crooked painting, the empty scroll case on the table (smudges lead to the painting), and the painting's switch slides the bookshelf off an open window (2 steps): a purple haze drifts toward the SAFARI. The loose board at (3,6) drops you to 1F. The trail is three light paths (BEACH (20,33) to its NW corner, MOUNTAIN to the ROCK SMASH cave, CAVE to the ledge); each end gives a piece. **SAFARI steps don't count while you follow the trail** (default). Last piece: a wild KOFFING (Lv. 30+, scaled) on the CAVE ledge (14,5); in a SAFARI game it's a normal SAFARI encounter, so catching it is allowed. The shortcut is KOGA's tunnel on the ledge: it ends your SAFARI game and drops you into the study, where JANINE gives the RAZOR FANG. `VAR_HOENN_STORY_STUDY` (spare var 0x7169), flags Kanto +0x96..0x9D. Pictures: `hoenn-2.3/k7-study/k7-study.png`.*

---

## FUJI's house (LAVENDER, CELADON)

### K8. A home for everyone ⭐ (M)
- **Where / who:** MR. FUJI in `LavenderTown_House1_hns` (his house in HnS); four CELADON families who come on SUNDAYS; `CeladonCity_Apartments_*_hns` and HnS houses for the follow-up visits.
- **Starts:** a LAVENDER townsperson: "FUJI's house is full again. People come from CELADON on SUNDAYS to adopt."
- **Story:** each SUNDAY, one family sits with FUJI and can't choose. You ask three questions from a list (Where do you live? Who's home all day? What do you like doing?) and pick one of three Pokémon he has that week. Every pick works; each answer pair gives different lines ("A SLOWPOKE for a busy household? ...It'll slow them down. Maybe that's good.").
- **Weeks later:** the family is in CELADON with that Pokémon as a people's-pet object. One talk line each.
- **Journal:** "FUJI's SUNDAY families: 2 of 4 have taken a Pokémon home." "Visit the MARSH family in CELADON."
- **Reward:** a FRIEND BALL each week; after the fourth family, a POWER BAND and a SLOWPOKE doll (FUJI's favourite). **Unlocks** K9.
- **Build:** a quiz scene like WHITNEY's (2.3 P9a); the people's-pet generator places each adopted Pokémon by flag. 4 families × 3 choices = 12 possible pets: each is a follower-sprite object, so no art.
- **Decide:** **which 12 Pokémon** (Claude picks gentle, common ones: SLOWPOKE, CHANSEY, GROWLITHE, PSYDUCK...); **one family a week** (or all four at once).
- **Needs from you:** nothing.

### K9. The CUBONE who waited (S–M)
- **Where / who:** the CUBONE at FUJI's (follower-sprite object), `LavenderTown_SoulHouse_hns` (its keeper), `LavenderTown_RadioStation_hns` (the archive), MR. FUJI.
- **Starts:** after K8. FUJI: "There's one nobody takes. A CUBONE. It slips out every night."
- **Story:** follow it at night to the SOUL HOUSE, where LAVENDER's graves were moved when the RADIO TOWER replaced the old tower. It sits by a stone with no name. The keeper says names were lost in the move; the old tower's burial records went to the RADIO TOWER's archive. Find the page; the stone was its mother's, a MAROWAK, killed by ROCKET in the old tower.
- **Twist:** FUJI buried her himself, years ago, and never told CUBONE because he didn't know how.
- **Choice:** CUBONE comes with you (with a THICK CLUB) or stays with FUJI.
- **Journal:** "Follow the CUBONE at night." → "Find the old tower's records." → "Tell FUJI what you found."
- **Reward:** TM104 HEAL BELL. **After:** the stone has a name. FUJI comes to the capstone.
- **Build:** a night-only object chain; a bg event that gains text (the name) after. Small.
- **Decide:** this touches the original MAROWAK story, the saddest beat in Kanto. **Keep it gentle and short, with no ghost battle** (Claude's default), or add a ghost moment?
- **Needs from you:** a read of the scene's text before it's built.

### K10. The ghost of the waiting maiden (M)
- **Where / who:** `Route12_hns`'s pier at dusk; the SOUL HOUSE keeper (same as K9); `VermilionCity_PortInside_hns` (the port office's old lost-mail box); a GASTLY.
- **Starts:** a ROUTE 12 fisherman: "A woman waits at the end of the pier when the sun goes down. Every guy who sees her stops talking for a week."
- **Story (from the anime's *The Ghost of Maiden's Peak*):** a woman (a LASS-type sprite, faded palette) stands at the pier's end at dusk. She asks if you've seen a sailor's ship. The SOUL HOUSE keeper knows the real story: a woman waited there fifty years ago for a sailor who drowned; she died old and never stopped waiting. The "woman" now is a GASTLY that took her shape out of loneliness. The sailor's last letter never got delivered: it's still in VERMILION's port office lost-mail box. Bring it to the pier at dusk and read it out.
- **Ending:** the figure fades into a GASTLY, which stays. Scaled wild battle; you can catch it.
- **Reward:** DUSK STONE, TM112 PAIN SPLIT, and the GASTLY.
- **Journal:** "A woman waits on ROUTE 12's pier at dusk." → "The SOUL HOUSE keeper remembers her." → "Find the sailor's letter in VERMILION's port." → "Bring the letter to the pier at dusk."
- **Build:** a dusk-only object (time check exists), a palette-faded LASS (needs a faded palette: a recolour, no new art), a scaled wild battle.
- **Decide:** **evening only (6–7 PM, like the desert song)**, or all night.
- **Needs from you:** nothing.

---

## Kanto stories on their own

### K11. A kid from PALLET (M)
- **Where / who:** a YOUNGSTER/LASS-type kid in `PalletTown_hns`, PROF. OAK in `PalletTown_Lab_hns`; later stops at `ViridianCity_hns`, `PewterCity_hns` (outside the GYM), `CeruleanCity_hns`.
- **Starts:** the kid outside OAK's lab: "PROF. OAK gave his last POKéMON away. To kids like you. I'll just catch my own!"
- **Story:** walk them into ROUTE 1's grass; they throw a ball at the first PIDGEY and it works on the third try (a scripted wild scene where you watch). They run off. Every later Kanto visit, they're a step further: VIRIDIAN (a battle, 1 Pokémon), PEWTER's GYM door (2, nervous, about to go in), CERULEAN (3, has a BADGE). Their last line is a POKéGEAR call (they got your number): they made it to INDIGO PLATEAU.
- **Journal:** "The kid from PALLET is on their way. Last seen: PEWTER's GYM."
- **Reward:** POWER ANKLET at CERULEAN ("my mom said to give you this for helping"), a RARE CANDY on the call.
- **Build:** 4 objects on flags, 3 trainer slots (new, appended to `LATE_TRAINERS`), one event call. Teams scaled low on purpose (they're beginners; it's a soft battle).
- **Decide:** **the kid's gender: follows the player's opposite**, or fixed; **their partner: PIDGEY**.
- **Needs from you:** nothing.
- **Built (line 4d, Dec 12):** the kid is **ROBIN** (a name for either gender). ROUTE 1's catch is a watched scene (three throws, the third works). Teams: PIDGEY 30; PIDGEOTTO 34 + RATTATA 32; PIDGEOTTO 38, RATICATE 36 and a NIDORINO/NIDORINA 36. The call comes the day after CERULEAN; the PIDGEOT ending (and the RARE CANDY) is on ROUTE 1, "where it all began", since PALLET's screen has no palette for it.

- **Training (Dec 12, Bryan: "the kid should be weak... double battles with him to help train him"):** after CERULEAN, ROBIN trains in the yard by ROUTE 22's LEAGUE gate. Once a day, you and ROBIN take on two LEAGUE hopefuls (CAMPER DREW, PICNICKER ELLE) in a tag battle; they're at ROBIN's level, not yours. Each win adds 3 levels to ROBIN's team (38 → 41 → 44); their PIDGEOTTO evolves after the second. Rewards: 2 PP UP, SHARP BEAK, MACHO BRACE. After the third, ROBIN heads for VICTORY ROAD and the INDIGO call comes the next day.
- **Schedule (Dec 12, Bryan: "ya having a schedule would be good"):** once you've had the RARE CANDY, ROBIN trains on ROUTE 1 with PIDGEOT in the morning, helps at OAK's lab on MONDAY, WEDNESDAY and FRIDAY days (ROUTE 1 the other days), stops in PALLET in the evening on the way home and is asleep at night. Before the RARE CANDY they wait on ROUTE 1 at any hour.

### K12. The perennial challenger (M)
- **Where / who:** a VETERAN-type trainer camping by `Route23_hns` (VICTORY ROAD's gate side); `IndigoPlateau_PokemonCenter_hns`'s guard.
- **Starts:** he's there once you have 8 Kanto BADGES. "Eleven times I've walked into that LEAGUE. Eleven times I've walked out."
- **Story:** three SATURDAYS: he asks you to battle him under a rule each time ("this time, don't let me switch"; "hit my weakness, I need to learn it"; "go all out"). The fourth week he's gone. INDIGO's PC guard: "He got to AGATHA this time. Said to tell you."
- **Journal:** "The challenger by VICTORY ROAD trains on SATURDAYS: 2 of 3."
- **Reward:** TM122 DOUBLE-EDGE (his signature move).
- **Build:** one object, one trainer with three teams (each stronger), weekly flags.
- **Decide:** **does he ever win the LEAGUE?** (Default: no; reaching AGATHA is the happy ending.)
- **Needs from you:** nothing.

### K13. Off the rails ⭐ (M)
- **Where / who:** `SaffronCity_TrainStation_hns`, `GoldenrodCity_TrainStation_hns`, `SaffronCity_SilphAnnex_*_hoenn` (SILPH's annex, a P4 building), a PORYGON.
- **Starts:** the station master: "The MAGNET TRAIN keeps stopping between stations. SILPH says it's a 'software issue'." Needs the POWER PLANT fixed (the train runs).
- **Story:** SILPH's annex engineer admits a test PORYGON got into the train's control PC. You chase it: talk to the SAFFRON station's PC, it jumps to GOLDENROD's; ride over, it jumps back. On the third try, an engineer cuts the line and it's stuck: battle it (scaled wild, catchable).
- **Journal:** "SILPH's PORYGON is loose in the MAGNET TRAIN's PCs. Last seen: GOLDENROD's station."
- **Reward:** the PORYGON (with an UP-GRADE held), and **the station master's thanks: the MAGNET TRAIN is free from then on.** The engineer mentions "a woman in Hoenn called LANETTE who'd love this mess" (hook for K26).
- **Build:** two PC bg events, the train ride you already have, a scaled wild battle in an office (battle background: the lab). Flags ~4.
- **Decide:** **free MAGNET TRAIN as the reward**, or a discount.
- **Needs from you:** nothing.

### K14. Lost in DIGLETT'S CAVE (S)
- **Where / who:** a mother in `PewterCity_House1_hns`; her kid in `DiglettsCave_Tunnel_hns`; a DUGTRIO object.
- **Story:** the kid walked through the cave to see the ships. You find them halfway; a DUGTRIO keeps popping up in the tunnel ahead. Battle it (wild, can catch), walk the kid out the VERMILION end, and they phone their mother from VERMILION's POKéMON CENTER.
- **Reward:** TM106 SUPER FANG (the mother's old TM).
- **Build:** 2 objects, a follow-you walk (the 2.0 KANGASKHAN baby follows you; same code).
- **Decide / needs:** nothing.

### K15. DIGLETT's last stand (M)
- **Where / who:** a construction crew on `Route11_hns`, its foreman (WORKER sprite; the same foreman returns in K4 if done first); the cave's B1 (DIGLETT objects).
- **Starts:** ROUTE 11's crew: "We're blasting a road to PEWTER. Through the cave. Should save everyone an hour."
- **Story (from *Dig Those Diglett!*):** their machines break every night, and holes open around the site. In the cave, DIGLETT are digging under the machines, because the blast would bring down the forest above their tunnels. **No battle ending:** you show the foreman the cave map (from the PEWTER museum) and the forest above it, and he reroutes.
- **Reward:** a ROCKY HELMET (the crew's), a SOFT SAND from the DIGLETT.
- **Journal:** "ROUTE 11's crew keeps finding their machines broken." → "Find out who's digging." → "Show the foreman the cave map from PEWTER's MUSEUM."
- **Build:** 3–4 objects, one hole tile set (the 2.0 ONIX bore holes), a museum bg event.
- **Decide / needs:** nothing.

### K16. The song of JIGGLYPUFF ⭐ (S–M)
- **Where / who:** a JIGGLYPUFF (follower-sprite object) that visits one Kanto town a day (VIRIDIAN, PEWTER, CERULEAN, VERMILION, LAVENDER, CELADON, FUCHSIA: day of the week).
- **Starts:** the first time you enter that day's town, everyone is asleep (their lines become "Zzz..." and, after a talk, "Did someone draw on my face?").
- **Story (from the anime):** the JIGGLYPUFF sings, everyone falls asleep, and it draws on their faces in a huff. Find it in the town (it moves every few minutes). Talking to it starts a battle where it only uses SING; if you stay awake to the end (any Pokémon with INSOMNIA/VITAL SPIRIT, or a CHESTO berry, or SLEEP TALK), it's happy and joins you, marker and all.
- **Journal:** "JIGGLYPUFF was in CELADON today. Everyone woke up with drawings on their faces."
- **Reward:** the JIGGLYPUFF (holds a "MARKER": flavour, an ordinary item like a SOOTHE BELL), TM108 HYPER VOICE.
- **Build:** the town's townspeople get a sleeping state by flag (their script `call`s a check first). That touches many NPC scripts: about 7 towns × 4 NPCs. A one-move trainer AI (always SING).
- **Decide:** **how many NPCs per town go to sleep** (default 3–4 near the PC); **does it keep coming back after you have it?** (Default: no.)
- **Needs from you:** nothing.
- *Built (line 4k): JIGGLYPUFF is in one town a day by day of the week (SUNDAY VIRIDIAN, MONDAY PEWTER, TUESDAY CERULEAN, WEDNESDAY VERMILION, THURSDAY LAVENDER, FRIDAY CELADON, SATURDAY FUCHSIA), by day, near the POKéMON CENTER where the screen has room (CERULEAN's is north of town). The song is the test, not a battle: a lead with INSOMNIA, VITAL SPIRIT or SWEET VEIL, a CHESTO or LUM BERRY, or SLEEP TALK hears it all and the JIGGLYPUFF joins (SOOTHE BELL) with TM108; otherwise you fall asleep, wake up with a drawing on your face, and it's gone until tomorrow. The sleeping townspeople were cut: no town had sprite room for them by its POKéMON CENTER. It never comes back once it has joined.*


### K17. The EEVEE who won't evolve ⭐ (M)
- **Where / who:** `CeladonCity_Apartments_*_hns` (CELADON MANSION); three brothers with VAPOREON, JOLTEON, FLAREON, the youngest with EEVEE.
- **Story (from *The Battling Eevee Brothers*):** the brothers keep pushing a stone at the youngest. He wants EEVEE to stay as it is. Train with him (walk ROUTE 7 together; his EEVEE is the follower in a scene), then a partner double: you and him against two brothers.
- **Twist:** after the win, the eldest says they only wanted it to be strong enough to protect him.
- **Reward:** an EVERSTONE, an EVIOLITE (the brothers' "never evolve" gift).
- **Build:** a partner double (`multi_2_vs_2`, with a partner entry like JENNY's original plan), 4 objects, one partner, two trainers.
- **Decide:** **partner double** or a plain single against each brother.
- **Needs from you:** nothing.

### K18. The legend of DRATINI (M)
- **Where / who:** the WARDEN (`SafariZoneGate_hns`), a deep pool in one SAFARI area, a poacher (a ROCKET-free FISHERMAN-type villain).
- **Starts:** after the SAFARI's WARDEN keepsake quest. "Someone's been fishing in the deep pool at night. With a net."
- **Story:** stake out the pool at night (wait 3 in-game minutes by a bg event, or a `delay` scene). The poacher comes; battle him; he drops his net. Then the WARDEN shows you why: a DRATINI family (a DRATINI and a DRAGONAIR object) surfacing in the moonlight.
- **Reward:** DRAGON SCALE, TM100 OUTRAGE. **After:** the pool has a DRAGONAIR you can see some nights (not catchable).
- **Build:** night objects, one trainer, a short scene. SAFARI rules: the stake-out happens after closing (WARDEN lets you in).
- **Decide:** **can you catch a DRATINI from the family?** (Default: no; it's about protecting them. DRATINI stays in the fishing tables as now.)
- **Needs from you:** nothing.
- **Built (line 4f, Dec 12):** after K32, the WARDEN at FUCHSIA's SAFARI gate tells you about the net. At night he takes you in after closing: a warp to the BEACH's cove, with no SAFARI game. The poacher is VANCE, a FISHERMAN, scaled to your progress. The DRATINI and DRAGONAIR then surface there every night (they can't be caught).

### K19. Copycat's DITTO (S)
- **Where / who:** `SaffronCity_CopyCatsHouse_2F_hns`, the COPYCAT's DITTO.
- **Story (from *Ditto's Mysterious Mansion*):** her DITTO transforms into anything but keeps its own dot eyes and is embarrassed. Show it five Pokémon with "big faces" (from a list: MR. MIME, SNORLAX, GENGAR, MACHAMP, WIGGLYTUFF; any one of the list each time). After the fifth, it gets the face right.
- **Reward:** TM123 MAGIC COAT, a METAL POWDER.
- **Build:** a party check per step. Small. (No new art: the "face" is told in text.)
- **Decide / needs:** nothing.

### K20. The night the town fell asleep (S–M)
- **Where / who:** SAFFRON at night; a man with a HYPNO; `SaffronCity_PsychicSchool_*_hoenn` (a P4 building).
- **Story (from *Hypno's Naptime*):** SAFFRON's children won't wake up. A tired father has been using his HYPNO to help them sleep, and it worked too well. Find him, battle HYPNO to break the trance, then wake each child (three talks).
- **Reward:** TM105 TRICK. SABRINA's GYM guide: "SABRINA felt that one from across town."
- **Build:** 3 sleeping-kid objects (night), one trainer.
- **Decide / needs:** nothing.

### K21. The CYCLING ROAD gang (M)
- **Where / who:** `Route16_hns`–`Route17_hns`–`Route18_hns`; the gates `Gate_CeladonCity_Route16_hns` and `Gate_FuchsiaCity_Route18_hns`; a BIKER gang (HnS has bikers on ROUTE 17).
- **Story (from *The Bridge Bike Gang*):** weekends, the gang blocks the road. Their leader only lets through people who beat their time: a gatekeeper starts a timer at ROUTE 16's gate, you ride down ROUTE 17, and it stops at ROUTE 18's gate. Beat 60 seconds (tuned on the emulator), then beat the leader.
- **After:** the gang runs a **weekly time-trial board**; a new target time every week.
- **Reward:** POWER WEIGHT the first time; weekly, an item from a small table.
- **Build:** a timer from frame counts (the step hook), checked at the far gate. **Hoenn's ROUTE 110 (H41) uses the same code.**
- **Decide:** **target time** (to be tuned); **does running count** (no bike)? (Default: bike only.)
- **Needs from you:** nothing.
- *Built (line 4j): the gang is in both CYCLING ROAD gates on weekends. Their starter (ROUTE 16's gate) arms the clock; it starts when you ride out onto the road and stops when you ride into ROUTE 18's gate, where DUKE waits. The gates already make you ride, so the bike rule comes free. The clock is the play time, so battles on the way count. First target 60 s; after DUKE, a weekly target of 45, 50, 55 or 60 s and a prize (CARBOS, PP UP or STAR PIECE) once a week. **The 60 s was estimated from the road's length (about 220 tiles), not timed on a real ride: tune it after a playtest.***


### K22. Two schools, one street (S–M)
- **Where / who:** `SaffronCity_FightingDojo_hns` (the KARATE KING), `SaffronCity_Gym_hns` students, `SaffronCity_DojoMaster_hoenn`.
- **Story (from *Showdown at Dark City*):** DOJO and GYM students have been fighting in the street. Each side recruits you. Beat both sides' best two, then get the KARATE KING and SABRINA into the DOJO MASTER's house. They agree to a joint class.
- **Reward:** TM109 VACUUM WAVE, a BLACK BELT.
- **Build:** 4 trainers (new slots), 2 scenes. SAFFRON is under the screen baseline.
- **Decide / needs:** nothing.

### K23. The voice from the sea (M)
- **Where / who:** BILL at `Route25_BillsHouse_hns`; CERULEAN CAPE (ROUTE 25's end); a DRAGONITE (follower-sprite object, surfacing).
- **Story (from the anime's lighthouse DRAGONITE):** BILL has been playing a recorded call out to sea at night. Something huge answers. Three nights: fix the speaker (a CELL BATTERY / MAGNET from VERMILION), wait on the cape at night, and on the third night a DRAGONITE surfaces: the last of its group, hoping for others.
- **Ending:** no battle and no catch. It comes back to BILL's some nights; BILL plays it music.
- **Reward:** a RED CARD (BILL: "found it in a box"), and the sight.
- **Build:** a night object on the water, a 3-night chain (daily flags).
- **Decide:** **no catch** (default) or a catchable DRAGONITE at the end.
- **Needs from you:** nothing.
- **Built (line 4g, Dec 12):** HnS's ROUTE 25 house has BILL's GRANDPA, not BILL, so GRANDPA plays BILL's old recording. There's no speaker to fix: you get three nights of listening at the cape's tip (a bg event, one step a night), then a RED CARD from GRANDPA. The DRAGONITE stays off the cape at night afterwards.

### K24. The CLEFAIRY's ship (S)
- **Where / who:** `MtMoon_Cave_hns`'s square, after the Monday dance; CLEFAIRY objects.
- **Story (from *Clefairy Tales*):** a CLEFAIRY tugs at you and leads you to a pile of rocks and scrap they've stacked for years: their "ship". Bring a MOON STONE and two pieces of scrap metal (sold at MT. MOON's shop).
- **Reward:** STARDUST, a CLEFAIRY doll.
- **Build:** a bg event pile that grows (metatile swap), 1 object.
- **Decide / needs:** nothing.

### K25. JYNX's long way home ⭐ (S–M)
- **Where / who:** a JYNX in `SeafoamIslands_B1F_hns`; `Route20_hns`, `Route19_hns`, `FuchsiaCity_Route19_Gate_hns`; a VERMILION sailor.
- **Starts:** on SEAFOAM's snow day (from the weather cycle), a JYNX is stranded, pointing north.
- **Story (from *Holiday Hi-Jynx*):** she follows you from SEAFOAM, across ROUTE 20 and up ROUTE 19, to FUCHSIA's ROUTE 19 gate, where a VERMILION sailor's boat picks her up to take her north.
- **Rule:** she melts if you stop for long: a step counter where standing still too long sends her back to SEAFOAM (rest spots: the gate, any PC).
- **Reward:** RAZOR CLAW, TM117 ICE FANG; a JYNX doll the following snow day.
- **Build:** follow code (KANGASKHAN baby), a timer, a sailor object.
- **Decide:** the game has no month, so it can't be "December". **Use SEAFOAM's snow day** (default), or add a real-month check (more work).
- **Needs from you:** nothing.
- *Built (line 4h): she waits in SEAFOAM 1F (the B1F screens had no room) on ROUTE 20's fog day, the seafoam waters' special day. She takes your follower's place until the sailor at FUCHSIA's south end takes her home (the ROUTE 19 gate is a map no door leads to). The melting timer and the doll were left out: walking her across ROUTE 20 is the journey.*

### K26. BILL & LANETTE's link (M; ROUTE 25 + ROUTE 114)
- **Where / who:** BILL, LANETTE in `Route114_LanettesHouse`.
- **Needs:** K13 (the hook) and Hoenn access.
- **Story:** BILL wants Kanto's PC joined to LANETTE's. Carry the link disk by ferry. The test goes wrong: something gets stuck halfway. A DITTO crawled into the machine and got half-transferred. Catch it in BILL's PC, then LANETTE's.
- **Reward:** DUBIOUS DISC; a box wallpaper ("LINKED").
**Hoenn end built (Dec 13, Hoenn thread):** LANETTE runs the test once `FLAG_HOENN_LINK_DISK` is set (BILL's disk), the DITTO is stuck (`FLAG_HOENN_LINK_TESTED`); once BILL's half is out (`FLAG_HOENN_LINK_BILL_HALF`), her PC holds the other half (a scaled wild DITTO), then `FLAG_HOENN_LINK_DONE` and she gives the DUBIOUS DISC. The wallpaper is the Kanto end's.
- **Decide / needs:** nothing.
- *Built (line 6b, Dec 13): HnS's BILL lives in GOLDENROD, so the Kanto end is his house there (LANETTE's line now says GOLDENROD). After K13 (`FLAG_HOENN_RAILS_DONE`) BILL gives the disk (no item, a flag). His PC is the computer in the top-left corner (a new bg event); its half of the DITTO is a scaled wild battle like LANETTE's. Once both halves are out, BILL makes the LINKED box wallpaper (DITTO, PORYGON, PORYGON2 on a city pattern; in the JOHTO-KANTO list once `FLAG_HOENN_LINK_THANKS` is set).*

### K27. The fan club feud ⭐ (M; VERMILION + SLATEPORT)
- **Where / who:** `VermilionCity_FanClub_hns` chairman, `SlateportCity_PokemonFanClub` chairman.
- **Story:** old pen pals, now each sure his club is the real one. Carry letters both ways (each one pettier). Each asks to see your best-groomed follower (high friendship, a ribbon if it has one). Bring the same Pokémon to both: both are speechless.
- **Ending:** they meet halfway, on the ferry (a scene on the VERMILION port), and swap portraits.
- **Reward:** SOOTHE BELL; SLATEPORT's scarves (Emerald's contest scarves) are given out again.
**Hoenn end built (Dec 13, Hoenn thread):** `VAR_HOENN_FEUD` (`HOENN_FEUD_*`); SLATEPORT reads letter 1 (1→2) and letter 2, then wants your lead at max friendship and records it (3→4; `specialvar HoennFeudSameMon` checks it in VERMILION); at 6 the scarves are on offer again.
- *Built (line 6b, Dec 13): VERMILION's chairman starts it after his own RAPIDASH talk, once you've been to SLATEPORT. At 4 he looks at your lead: another POKéMON gets "bring me the very same one", the same one leaves him speechless, and he leaves for the port. On the port's pier (19,5)/(20,5) the two chairmen swap portraits and VERMILION gives the SOOTHE BELL; then both go home.*
- **Build:** letters are key-item-free (flags only). VERMILION is over its screen budget: everything happens indoors and on the port map.
- **Decide / needs:** nothing.

### K28. The blackout bet ⭐ (M–L; VERMILION + MAUVILLE)
- **Where / who:** LT. SURGE (weekend at `VermilionCity_PortOutside_hns`), WATTSON (`MauvilleCity_Gym`), the POWER PLANT, `NewMauville_Inside`.
- **Needs:** H39 (*The lights go out in MAUVILLE*), which explains why WATTSON's lights are out.
- **Story:** SURGE and WATTSON bet whose city keeps its lights on longer. Each asks you to spy on the other's generator. Then each, privately, asks you to fix the other's ("I don't want to win like THAT").
- **Twist:** they both lose on purpose, so neither has to admit anything.
- **Reward:** ELECTIRIZER; WATTSON's battery (needed for H23).
- **Decide / needs:** nothing.
- *Built (line 6a, Dec 13): starts once WATTSON's lights are back (`FLAG_HOENN_LIGHTS_DONE`, the Hoenn thread's H39). SURGE talks at his weekend spot (VERMILION's docks, a `chain`), WATTSON in his GYM on weekdays (one call after H39's). The spying shows a cracked coil in NEW MAUVILLE's generator (the pack chewed it) and a worn belt on the POWER PLANT's (back room, read from below). SURGE quietly sends a spare coil to MAUVILLE, WATTSON a belt to the POWER PLANT, each "not like THAT". The ending is told by SURGE: both cities went dark for one hour on the same night and each says he lost first. ELECTIRIZER from SURGE; WATTSON's battery is a line (it goes to MOSSDEEP's SPACE CENTER), and Hoenn's H23 reads `FLAG_HOENN_BET_DONE`. `VAR_HOENN_STORY_BET` (spare var 0x716A).*

### K29. COZMO's moon rock (M; FALLARBOR + MT. MOON)
- **Where / who:** PROF. COZMO (`FallarborTown_CozmosHouse`), `MtMoon_Cave_hns`.
- **Story:** COZMO goes to compare MT. MOON's rocks with METEOR FALLS'. He gets lost; find him and walk him to the CLEFAIRY square on a Monday night. Back in FALLARBOR, he's built a little display.
- **Reward:** COMET SHARD, MOON STONE.
**Hoenn end built (Dec 13, Hoenn thread):** after the meteorite, COZMO leaves (`FLAG_HOENN_COZMO_TRIP`; hidden, his wife says he's at MT. MOON); once `FLAG_HOENN_COZMO_HOME` is set he's back with the display and gives the COMET SHARD and MOON STONE (`FLAG_HOENN_COZMO_DONE`).
- *Built (line 6c, Dec 13): COZMO is lost in the east pocket of MT. MOON's cave (46,28). On any other day he asks you to come back on a MONDAY night. On a MONDAY night he follows you out: a fade, and you're both by the CLEFAIRY's ring (he waits at (13,17) if you leave). Talking to him there during the dance: he watches, then heads home. HnS has no follower code for people, so "walking him" is the fade, not a follow. `HOENN_K29_KANTO_BUILT` is 1 now (the Hoenn end checked it to keep him home).*
- **Decide / needs:** nothing.

### K30. BRENDAN & MAY in Kanto ⭐ (M)
- **Where / who:** BRENDAN and MAY (their HnS sprites), CERULEAN CAPE and `SaffronCity_FightingDojo_hns`.
- **When:** after you've met them in Hoenn and before WALLACE is beaten (they're training in Kanto then).
- **Story:** MAY is at CERULEAN CAPE, BRENDAN at the DOJO. Each has a tag battle with you against two locals. MAY's line is about RED ("everyone says he's on MT. SILVER, but nobody's seen him come down"), BRENDAN's about NORMAN ("Dad calls every week to ask if I've eaten").
- **Reward:** DESTINY KNOT from MAY.
- **Build:** partner doubles with BRENDAN/MAY as partners: needs their **back sprites**, which HnS has (Emerald's BRENDAN and MAY back sprites are in the tree).
- **Decide:** **partner doubles** (default) or singles against them.
- **Needs from you:** nothing.
- *Built (line 6d, Dec 13): partner doubles (default). Both are in KANTO on weekends once BIRCH has given you their numbers (`FLAG_HOENN_BM_PHONE`), with no WALLACE limit: the plan's "before WALLACE" would let the story be missed, so it's dropped. MAY stands at the cape's north end (97,13) with REID and TESSA (COOLTRAINERS), BRENDAN on the DOJO mat (12,11) with KOJI (BLACK BELT) and MIKA (BATTLE GIRL). You pick three POKéMON (the EEVEE brothers' menu). New partners `PARTNER_BRENDAN_KANTO`/`PARTNER_MAY_KANTO` carry their LILYCOVE teams (SCEPTILE/MANECTRIC/ABSOL, BLAZIKEN/GLACEON/BLASTOISE), scaled with your progress like the opponents. MAY gives the DESTINY KNOT; each leaves after their battle, and each goodbye knows whether you've helped the other. BRENDAN's line: his dad calls every week to ask if he's eaten, then NORMAN gets on to ask about his training (in HnS his dad is NORMAN's neighbour, not NORMAN himself). After WALLACE they're back in LITTLEROOT, so on the weekends a tag battle is still to do they're away from LITTLEROOT (merge review): never in two places.*

### K31–K34. Small ones (S each)
- **K31 The NUGGET BRIDGE reunion:** every SATURDAY the five bridge trainers (`Route24_hns`) line up again, back to back. The man at the end recruits for the FAN CLUB now. Weekly NUGGET. *Decide:* **SATURDAY.**
- **K32 The WARDEN's teeth:** an homage. The WARDEN lost his teeth; the KANGASKHAN mother (from 2.0's baby) has them in her pouch. POWER BRACER. *Built (line 4f): the WARDEN is the SAFARI gate's (the old STEVEN object); he mumbles until you bring the teeth back from the BRUSH area.*
- **K33 The ROUTE 3 rockslide:** on ROUTE 3's rain day, a rockslide blocks MT. MOON's mouth. GYM LEADER BROCK's little brothers (his siblings, canon) clear it with GEODUDE; ROCK SMASH the last boulder. A HARD STONE and a WEAKNESS POLICY. *Note:* checks that this doesn't block the only way through on a day you need it (MT. MOON stays reachable from the other side). *Built (line 4g): ROUTE 3 has no weather cycle, so the rockslide appears once after PEWTER's GYM and stays until it's cleared. It blocks ROUTE 3's two-tile gap north; ROUTE 4 can still be reached from CERULEAN. The brothers are FORREST and TOMMY. Without ROCK SMASH, FORREST uses BROCK's spare ONIX.*
- **K34 ERIKA's garden:** after JENNY's CELADON case, ERIKA wants the lot behind the GAME CORNER as a community garden. Ten signatures (CELADON and SAFFRON NPCs), three seeds (the CELADON florist, the SAFARI, CERULEAN's berry farmer). The lot becomes a garden with 4 berry trees. *Needs from you:* a yes on the garden's mockup (map change). *Built (line 5d): Brock approved the mockup (keep the flowers off the big tree). ERIKA waits in the lot east of CELADON after JENNY's third KANTO case; the signers are 7 CELADON and 3 SAFFRON NPCs (each signs once, on their first talk while the petition is open); the seeds come from the florist, CERULEAN's granny and the SAFARI WARDEN. Planted: soil, flowers on both outer rows (not next to the tree), ORAN/PECHA/CHERI/SITRUS trees, 2 STAR PIECES.*
