# Kanto & Hoenn stories (v4): overview, decisions and resources

Ideas only (Dec 11). Nothing is built. The v4 set is three files:
- **this one:** how stories work, the reward plan, every decision, and everything needed from Brock;
- `v4-kanto.md`: 34 Kanto stories (K1–K34), in depth;
- `v4-hoenn.md`: 68 Hoenn stories (H1–H68), in depth.

It replaces v1–v3 (those files stay for history). Brock's rules so far: no OC characters, no "quests" or quest points, rewards from three pools, and Hoenn needs much more.

---

## 1. How a story works in the game

- **It's a journal entry.** It goes on the page of the region where it starts. A story that spans both regions goes on the page where it starts.
- **You hear of it** from someone's line, a sign or a phone call. The entry appears as heard, as rumors do today.
- **If you're not ready,** the person says why in their own words ("You'd need to be able to DIVE"). The entry then shows that as its current step: *"STERN needs someone who can DIVE."*
- **Every step rewrites the entry** with exactly what to do next ("PEEKO's feathers: 3 of 5. Next: DEWFORD's beach"). This is the journal's progress-step system from 2.3 P18; it already does this for 48 entries.
- **When it's done,** the entry shows one line about what happened.
- **Nothing says "quest", and there are no points.** The capstone (the professors' lecture) asks for the people you've helped by name.

**Engine work before the first story (one time):**
- A new heard-flag block: the journal uses about 120 of its 128 heard flags today, and these stories add about 100 entries.
- A "needs" step type: a step that shows only after you've been told what's missing, so the journal doesn't spoil requirements you haven't heard yet.
- A flag block per story line (each line takes 4–12 flags; there's plenty of room).

---

## 2. Rewards

### MAHOGANY's shop, taken apart
- **Stays on the shelf:** RAGE CANDY BAR, ICE STONE, NEVERMELTICE.
- **Becomes a story reward (17 items):** each item's story gives the first one, and afterwards the giver sells it (or gives one a week), so a second copy is never impossible.

| Item | Story | Other sources today |
|---|---|---|
| KING'S ROCK | H65 The diving dare | none |
| METAL COAT | H63 The ARON in STEVEN's house | the ONIX bore |
| DRAGON SCALE | K18 The legend of DRATINI | JUAN's chain |
| UP-GRADE | K13 Off the rails | SILPH, the GAME CORNER |
| DUBIOUS DISC | K26 BILL & LANETTE's link | RADIO TOWER, ROUTE 42 |
| REAPER CLOTH | H17 The last passenger | lantern night, MORTY |
| PROTECTOR | K4 Bricks for CINNABAR | none |
| ELECTIRIZER | K28 The blackout bet | none |
| MAGMARIZER | K3 BLAINE's lost quiz | none |
| OVAL STONE | H51 The egg lady's second egg | none |
| RAZOR FANG | K7 The stolen scroll | none |
| RAZOR CLAW | K25 JYNX's long way home | none |
| DUSK STONE | K10 The waiting maiden | lantern night |
| DAWN STONE | H20 VICTORY ROAD (WALLY) | none |
| SHINY STONE | H4 The PRETTY PETAL's seeds | none |
| BLACK AUGURITE | H7 The FOSSIL MANIAC's brother | none |
| PEAT BLOCK | H56 The bog readings | none |

### 24 new TMs (TM100–TM123)
TM100 needs one line of the bag looked at (it prints 3 digits from 100 TMs on), and TM101 on need new item IDs. None of these moves is a TM or a tutor move today (checked against `tms_hms.h` and the tutor scripts; recheck at build).

| TM | Move | Story | TM | Move | Story |
|---|---|---|---|---|---|
| 100 | OUTRAGE | K18 | 112 | PAIN SPLIT | K10 |
| 101 | AQUA TAIL | H13 | 113 | TAILWIND | H10 |
| 102 | AIR SLASH | H55 | 114 | BUG BUZZ | H43 |
| 103 | POWER GEM | H17 | 115 | NASTY PLOT | K1 |
| 104 | HEAL BELL | K9 | 116 | GUNK SHOT | H36 |
| 105 | TRICK | K20 | 117 | ICE FANG | K25 |
| 106 | SUPER FANG | K14 | 118 | FIRE FANG | H50 |
| 107 | BATON PASS | K6 | 119 | THUNDER FANG | H39 |
| 108 | HYPER VOICE | K16 | 120 | SIGNAL BEAM | H22 |
| 109 | VACUUM WAVE | K22 | 121 | SPIKES | H48 |
| 110 | SUCKER PUNCH | H54 | 122 | DOUBLE-EDGE | K12 |
| 111 | ENCORE | H42 | 123 | MAGIC COAT | K19 |

### Items for raising Pokémon well
- **IVs and abilities:** MOSSDEEP's MIND READER already raises an IV to 31 for a STAR PIECE and changes abilities for 1–3. **STAR PIECES are the reward** from the harder stories (K2, H3, H8, H9, H21, H30, H59, the capstone, and H1–H2's weekly table): about 20 from stories, plus the weekly ones.
- **EVs:**
  - the six POWER items: K8 BAND, K11 ANKLET, K21 WEIGHT, K32 BRACER, H1 LENS, H12 BELT; then sold by H27's breeder;
  - EV-reducing berries: H4 (the PRETTY PETAL sells them) and H5 (your own trees);
  - wings on FORTREE's bridges each day after H55.
- **Breeding:** DESTINY KNOT from K30 (MAY) and H51 (the egg lady). MACHO BRACE from H24.
- **Battle held items:** ROCKY HELMET (K15), EVIOLITE (K17), RED CARD (K23), WEAKNESS POLICY (K33), AIR BALLOON (H40), FOCUS SASH (H11), EXPERT BELT (H31), LIGHT CLAY (H56), WIDE LENS (H45), then sold by H54's KECLEON shop.
- **Not added:** BOTTLE CAPS and an IV trainer (the MIND READER does it), more ABILITY CAPSULES/PATCHES (they stay JENNY's and the FRONTIER's), NATURE MINTS (already sold in GOLDENROD).

---

## 3. Decisions for Brock

My default is in **bold**. Answer only the ones you disagree with; silence means the default.

### For the whole plan
1. **MAHOGANY keeps 3 items** (RAGE CANDY BAR, ICE STONE, NEVERMELTICE); the other 17 move to stories, and **givers sell them afterwards**.
2. **TM100–TM123** as listed. Swap any move you don't like.
3. **Stories don't count toward a region page being "complete"** (ELM/OAK/BIRCH's dolls and PANGEA's condition), the same answer suggested for HnS's own events on Dec 11.
4. **Weekly repeats are fine** for the hide-and-seek, the cycling road boards, the NUGGET BRIDGE, GABBY's scoops, the derby and the glassblower.
5. **The capstone (the professors' lecture) is in**, as the last story.
6. **Build order:** the engine work, then the reward plumbing (TMs, the MAHOGANY change), then story lines one at a time, alternating Kanto and Hoenn. The MAHOGANY change ships with the stories that replace it, never before.

### Per story
| Story | Question | Default |
|---|---|---|
| K1/K2 | GIOVANNI's letter: does it get read aloud? | **Yes, to SILVER on ROUTE 22** |
| K2 | SILVER's choice: give or tear | **Both, each with its own ending** |
| K4 | CINNABAR's four stages: metatile swaps or whole layouts | **Metatile swaps** |
| K4 | The new house: yours to decorate? | **No, the foreman's family lives there** |
| K6 | Hiders per week; battles when found | **5; yes** |
| K7 | Does the KOFFING trail count SAFARI steps? | **No** |
| K8 | One family a week; which 12 Pokémon | **Yes; Claude picks gentle common ones** |
| K9 | The MAROWAK beat: gentle only, or a ghost moment | **Gentle, no ghost battle** |
| K10 | The maiden appears | **Evenings only (6–7 PM)** |
| K11 | The PALLET kid's gender | **Opposite of the player** |
| K12 | Does the challenger win the LEAGUE? | **No, he reaches AGATHA** |
| K13 | Reward | **Free MAGNET TRAIN rides** |
| K16 | How many NPCs fall asleep per town | **3–4 near the POKéMON CENTER** |
| K17 | Partner double or singles | **Partner double** |
| K18 | Can you catch a DRATINI from the family? | **No** |
| K21/H41 | Bike only, target times | **Bike only; times tuned in testing** |
| K23 | Catch the DRAGONITE? | **No** |
| K25 | No month in the game's clock | **SEAFOAM's snow day instead of December** |
| K30 | Tag battles or singles | **Tag battles** |
| H2 | Scoop frequency | **One a week** |
| H7 | A second ROOT/CLAW source | **Yes** |
| H9 | SCOTT's tests | **Any order** |
| H10 | Bottle notes | **Any order; the last one read reveals the islet** |
| H14 | BRINEY's boat stops | **ROUTE 104, DEWFORD, SLATEPORT, PACIFIDLOG** |
| H23 | The rocket launch | **Off screen (smoke, shake, a light streak)** |
| H27 | POWER items | **Sold, not given weekly** |
| H44 | Oasis wild Pokémon | **Claude picks within the distribution rules** |
| H50 | FLANNERY's grandfather's sprite | **A generic OLD MAN/EXPERT sprite** |
| H54 | KECLEON shop prices | **About 10,000 each; weather rocks too** |

---

## 4. What Brock needs to provide

**Nothing is required to start.** Every story can be built with sprites already in the game (any Pokémon can stand in the overworld with its follower sprite, and Emerald's GABBY, TY, SCOTT and the rest are in the tree).

**Things to look at before they're built (approval, not art):**
- K2: GIOVANNI's letter (Claude drafts).
- K9: the CUBONE/MAROWAK scene's text.
- Map mockups, drawn from existing tiles: K4 CINNABAR's four stages, K7 KOGA's study, K34 ERIKA's garden, H6 FORTREE's treehouse, H27 the breeder's shop, H44 the desert oasis, H65 SOOTOPOLIS's underwater cave.

**Optional art, only if you want it:**
- H23: a rocket sprite, if the launch should be seen on screen.
- H50: a sprite for FLANNERY's grandfather.
- (Already on the list from Dec 9: the armored MEWTWO sprites for K5.)

**Text:** none needed. Claude drafts every line; you skim them after, as with JENNY.

---

## 5. Rough size

- **Kanto:** 34 stories, about 6 L, 17 M, 11 S.
- **Hoenn:** 68 stories, about 4 L, 26 M, 38 S.
- **One-time engine work:** M.
- That's a lot. It works best as story lines, one PR each (a line is 2–4 stories in one area), with the small Hoenn ones batched by area (e.g. "LAVARIDGE's four" in one PR).
