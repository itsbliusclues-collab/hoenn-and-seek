# The last content: order, owners and reserved numbers

**All of it is built (Dec 24).** The reserved numbers below still say which part owns which flags.

Bryan handed the remaining planned content to Aidan's Claude on Dec 23, 2026, and Aidan asked for it to be built the same day. This page says what's left, in what order, who has it, and which flags and vars each part may take. The designs stay in their own files (linked below); update the status here when a part's PR opens and merges.

## Order

Aidan (Dec 23) wants as much built at once as possible, so every part that waits for nothing has its own builder.

| Part | Design | Waits for | Status |
|---|---|---|---|
| **Rooms:** OLIVINE's six buildings, ECRUTEAK's dance teacher | `2.3-p3-interiors.md`, batch 1 and room A | nothing (mockups approved Dec 4) | built (Dec 24) |
| **ABSOL** roams ROUTES 119 to 121 | `2.3-dec9-plan.md`, section 1 | nothing | built (Dec 24) |
| **H1–H9:** TV crew, berry growers, lost history, SCOTT | `2.3-stories/hoenn.md` | nothing (Aidan gave H6's treehouse mockup a thumbs-up Dec 23) | built (Dec 24) |
| **H10–H17:** the sea. Order: H16, H13, H14, H15, H10, H11, H12, H17 (H14 needs H16's rudder, H15 follows H14's storm, H10's ending can use H14's boat) | same | nothing | built (Dec 24) |
| **H18–H23:** WALLY, the MOSSDEEP launch | same | nothing (the launch is off screen unless someone draws a rocket) | built (Dec 24) |
| **H70–H75:** the small AQUA and MAGMA stories | `2.3-stories/hoenn-teams.md` | nothing | built (Dec 24) |
| **Starters and MEW** | `2.3-dec9-plan.md`, sections 2 and 3; text in `2.3-scene-drafts.md` | nothing (Aidan approved the text Dec 23) | built (Dec 24) |
| **CELEBI's** forest of the past | section 5; text in `2.3-scene-drafts.md` | a yes on the map mockup (text approved Dec 23) | built (Dec 24) |
| **H69:** the KYOGRE/GROUDON story, then **H76:** the MANAPHY temple | `2.3-stories/hoenn-teams.md` | H69: a yes on the map mockups (Aidan approved the text in `2.3-scene-drafts.md` Dec 23). H76: a yes on its scene text and its mockup | built (Dec 24) |
| **JENNY's night patrol** (people with routines: dropped, Aidan, Dec 23) | `2.3-plan.md`, P11 | the parts above | built (Dec 24) |

**Dropped (Aidan, Dec 23):** the new LUGIA and HO-OH quests (`2.3-dec9-plan.md`, section 4). They're fine how they are, so leave both events, their journal entries and their calls alone.

**Stays shelved (Bryan):** the ROUTE 19 SNORLAX hint, HnS's own events in the journal, and limiting how much of the POKéDEX you can catch.

**Where two parts meet:**
- H69's undersea half can give whichever of the DEEPSEATOOTH and DEEPSEASCALE you didn't pick in H16, so it needs H16's choice. The H10–H17 builder names it `FLAG_HOENN_SALVAGE_TOOK_TOOTH` (set = TOOTH, clear with H16 done = SCALE).
- H70 (rescues) and H10's ending both use the AQUA rescue crews' objects. Show or hide them with your own flag; don't change P10's.
- H72 moves MAXIE and ARCHIE around, and H69 will too. H72 must leave them at their usual places when it ends.

## Save space

- **Don't add save fields.** SaveBlock3 has 12 bytes left (1,612 of 1,624).
- **The reserved flags and vars are enough.** The blocks below hold 235 flags that no name used on Dec 23; my estimate for everything above is about 185.

## Reserved numbers

Take numbers only from your part's row, lowest first, so open PRs can't collide. If you run out, say so here instead of borrowing.

| Part | Flags | Vars | Daily flags | Weekly flags |
|---|---|---|---|---|
| ABSOL | 0x22BF–0x22C2 | none | none | none |
| Starters and MEW | 0x22C3–0x22D2 (16) | 0x7174 | 0x26A0–0x26A1 | none |
| CELEBI | 0x22D3–0x22EF (29) | 0x7175–0x7176 | 0x26A2–0x26A3 | none |
| H1–H9 | 0x28AD–0x28CC (32) | 0x7161–0x7162 | 0x2AA3–0x2AA7 | 0x2AE0–0x2AE4 |
| H10–H17 | 0x28CD–0x28FF (51) | 0x7163–0x7165 | 0x2AA8–0x2AAB | 0x2AE5–0x2AE9 |
| H18–H23 | 0x264C–0x266A (31) | 0x7166–0x7167 | 0x2AAC–0x2AAF | 0x2AEA–0x2AEC |
| H70–H75 | 0x24CC–0x24E3 (24) | 0x7170–0x7171 | 0x26A4–0x26A7 | 0x2AED–0x2AEF |
| H69, H76 | 0x24E4–0x24FF (28) | 0x7172–0x7173 | 0x26A8–0x26AB | 0x26E0–0x26E3 |
| Rooms, routines, JENNY's patrol | 0x266B–0x267E (20) | 0x7177–0x717A | 0x26B8–0x26BF | 0x26F8–0x26FF |

| Part | Journal heard numbers (pin them in `journal_flags.json`) | Event calls | `LATE_TRAINERS`: unused Emerald names starting with |
|---|---|---|---|
| H1–H9 | 228–237 | 201–204 | A, B |
| H10–H17 | 238–249 | 205–208 | C, D |
| H18–H23 | 250–259 | 209–212 | E, F, H, I (WALLY keeps his own slots) |
| H70–H75 | 260–269 | 213–216 | J, K |
| H69, H76 | 270–279 | 217–222 | G (the grunts), M |
| ABSOL | 280–281 | 223 | none |
| Starters and MEW | 282–284 | 224 | none |
| CELEBI | 285–289 | 225–226 | none |
| Rooms, routines, JENNY's patrol | 290–299 | 227–229 | S, T, V, W |

- **In the headers,** write a number as its block's base plus an offset, as the lines around it do. The blocks: 0x2290 `HOENN_FLAGS_SPARE`, 0x24C0 `HOENN_22_LANE_A_FLAGS`, 0x2640 2.2 shared, 0x2800 `HOENN_23_HOENN_FLAGS`; daily and weekly 0x26A0/0x26E0 are 2.2's, 0x2A98/0x2AD8 `HOENN_23_HOENN_DAILY`/`_WEEKLY`.
- **Still shared, so expect a merge conflict:** the end of `LATE_TRAINERS`, map numbers at the end of `gMapGroup_SpecialArea2_Hns`, hint NPCs at the end of `npc_hints.json`, hidden-item flags. Keep both sides, the PR merged second goes after the first, then run `regen_all.sh` and rebuild.
- **New code goes in your own files** (`src/hoenn_stories_<part>.c`, `data/scripts/hoenn_stories_<part>.inc`), not at the end of the shared story files. That's where parallel PRs would fight most.
