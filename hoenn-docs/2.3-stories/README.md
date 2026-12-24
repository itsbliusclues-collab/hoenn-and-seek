# 2.3 stories: Kanto and Hoenn (Dec 11, Brock)

Brock: "Kanto and Hoenn feel empty and lifeless." These are small story lines in the spirit of OSRS quests (some connect to each other, some draw on the anime, manga and movies), told through the SEEKER'S JOURNAL. Nothing in the game calls them quests and there are no points.

- `overview.md`: how a story works in the journal, the three reward pools (MAHOGANY's shop items, TM100–TM123, items for raising Pokémon), every decision with its default, and what Brock provides.
- `kanto.md`: K1–K34, with Brock's answers at the top (Dec 11, 7:51 PM CT).
- `hoenn.md`: H1–H68.
- `hoenn-teams.md`: the AQUA/MAGMA stories H69–H76. **H69 is built** (Dec 23, `notes/orbs-story.md`). Brock picked option C (8:27 PM CT): H69 is the KYOGRE/GROUDON story, the MANAPHY sea temple is a smaller AQUA story after it (H76, **built** Dec 24), no HEATRAN for now. RAYQUAZA's story (Aidan, Dec 23) is built on top of it.

## Standing rules (Brock)

- **Never put his own characters in these stories:** ATHLETE BROCK, ANAMARIA, BRIDGETTE, AIDAN, DAN, RYAN. Canon Pokémon characters are fine.
- **Defaults stand unless he says otherwise**, and "if I don't say anything, just keep going forward".
- Show him before building: GIOVANNI's letter (K2), the CUBONE scene (K9) and the map mockups listed in `overview.md`.
- Armored MEWTWO (K5): all othienka's art, credited.

## Build order and status

Each story line is its own `v2.3-story-<slug>` branch and PR into `hoenn`.

| Step | What | Status |
|---|---|---|
| Groundwork | 2.3 save range (flags 0x2700–0x2AFF, vars 0x7140–0x717F, save version 10), the journal's second heard-flag block, TM100–TM123 | PR #286 |
| Kanto 1 | CELADON/SAFFRON: K17, K19, K20, K22 | built (PR after #286) |
| Kanto 2 | LAVENDER: K8, K9, K10 | built (PR after Kanto 1) |
| Kanto 3 | ROCKET's leftovers: K1, K2 (K7 moved to Kanto 4: it needs K6 first) | K1 built; K2 built in line 4e (Brock approved the letter Dec 12) |
| Kanto 4a | Routes, first batch: K13, K14, K15, ROUTE 12 fix | built |
| Kanto 4b | Routes, second batch: K24, K12 | built |
| Kanto 4c | Routes, third batch: K31 | built |
| Kanto 4d | Routes, fourth batch: K11 | built |
| Kanto 4e | K2 (ROCKET's leftovers, built after the letter's yes; stacked on 4d) | built |
| Kanto 4f | The SAFARI: K32, K18 | built |
| Kanto 4g | Routes: K23, K33 | built |
| Kanto 4h | Routes: K25 | built |
| Kanto 4i | Routes: K6 | built |
| Kanto 4j | Routes: K21 | built |
| Kanto 4k | Routes: K16 | built |
| Kanto 5a | CINNABAR: K3 | built |
| Kanto 5b | CINNABAR: K4 | built |
| Kanto 5c | CINNABAR: K5 | built |
| Kanto 5d | CELADON: K34 | built |
| Kanto 5e | FUCHSIA: K7 | built |
| Kanto 6a | Cross-region: K28 (with the Hoenn thread's H39) | built |
| Kanto 6b | Cross-region: K26, K27 (Hoenn ends from #316) | built |
| Kanto 6c | Cross-region: K29 (Hoenn end from #316) | built |
| Kanto 6d | Cross-region: K30 (no Hoenn end) | built |
| Hoenn 1 | LITTLEROOT to PETALBURG WOODS: H24, H25, H26, H28, H29 (H27 goes with PETALBURG's line) | built (Hoenn thread, branch `v2.3-stories-hoenn-1`) |
| Hoenn 2 | PETALBURG, RUSTBORO and RUSTURF: H27, H30, H31, H32 | built (Hoenn thread, branch `v2.3-stories-hoenn-2`, stacked on Hoenn 1) |
| Hoenn 3 | DEWFORD, GRANITE CAVE and ROUTES 108–109: H33, H34, H36 (H35 goes with line 4) | built (Hoenn thread, branch `v2.3-stories-hoenn-3`, stacked on Hoenn 2) |
| Hoenn 4 | DEWFORD's trend and SLATEPORT: H35, H37, H38 | built (Hoenn thread, branch `v2.3-stories-hoenn-4`, stacked on Hoenn 3) |
| Hoenn 5a | MAUVILLE and NEW MAUVILLE: H39, H40 (H41, H42 in 5b) | built (Hoenn thread, branch `v2.3-stories-hoenn-5`, Dec 13; H39 unlocks K28) |
| Hoenn ends of K26, K27, K29 | LANETTE's link, SLATEPORT's chairman, COZMO's trip (the Kanto thread builds the Kanto ends and K28 whole) | built (Hoenn thread, branch `v2.3-stories-hoenn-k-ends`, stacked on Hoenn 5a; hand-off flags in `hoenn_events_2_3.h`) |
| Hoenn 5b | MAUVILLE: H41, H42 | built (Hoenn thread, branch `v2.3-stories-hoenn-5b`, stacked on the K ends) |
| Hoenn 6 | VERDANTURF, ROUTES 111, 112, 117: H43, H45, H46 (H44, the oasis, comes next) | built (Hoenn thread, branch `v2.3-stories-hoenn-6`, stacked on 5b) |
| Hoenn 7 | ROUTE 111's desert: H44, the NUMEL caravan and the hidden oasis | built (Hoenn thread, branch `v2.3-stories-hoenn-7`, stacked on 6) |
| Hoenn 8 | FALLARBOR and ROUTES 113–114: H47 the glassblower's orders, H48 the meteorite thief, H49 ROXANNE's field trip | built (Hoenn thread, branch `v2.3-stories-hoenn-8`, stacked on 7) |
| Hoenn 9 | LAVARIDGE, JAGGED PASS and MT. CHIMNEY: H50 FLANNERY's grandfather, H51 the egg lady's second egg, H52 the pearl and the SPOINK, H53 the LAVA COOKIE stand | built (Hoenn thread, branch `v2.3-stories-hoenn-9`, off `hoenn`) |
| Hoenn 10a | FORTREE, ROUTES 119–120, METEOR FALLS: H54 the KECLEON's shop, H55 WINONA's SWABLU | built (Hoenn thread, branch `v2.3-stories-hoenn-10`, stacked on 9). |
| Hoenn 10b | WEATHER INSTITUTE, ROUTES 119–121, FORTREE, LILYCOVE: H56 the bog readings, H57 the CASTFORM test, H58 the PELIPPER post | built (branch `claude/project-thread-69m77y`, stacked on 10a). |
| Hoenn 11 | LILYCOVE and MT. PYRE: H59 the painter's dragons, H60 a partner's portrait, H61 the LOTTERY forgery, H62 the visitor at MT. PYRE | built (branch `claude/project-thread-69m77y`, stacked on 10b). |
| Hoenn 12 | MOSSDEEP, SHOAL CAVE and SOOTOPOLIS: H63 the ARON in STEVEN's house, H64 the bell for SOOTOPOLIS, H65 the diving dare, H66 the door guard retires | built (branch `claude/project-thread-69m77y`, stacked on 11). |
| Hoenn 13 | PACIFIDLOG and EVER GRANDE: H67 the CORSOLA reef, H68 the ELITE FOUR's open house (the LEAGUE closes on those SUNDAYS) | built (branch `claude/project-thread-69m77y`, stacked on 12). H24–H68 are all built; **next: the bigger ⭐ stories H1–H23.** |
| Hoenn, the sea | H10–H17: the bottle notes, the diver's map, the fishing derby, PEEKO, BRINEY's last voyage, the drifting rafts, STERN's submarine, the last passenger | built (Dec 23, `notes/stories-sea.md`) |
| Hoenn 13 | PACIFIDLOG and EVER GRANDE: H67 the CORSOLA reef, H68 the ELITE FOUR's open house (the LEAGUE closes on those SUNDAYS) | built (branch `claude/project-thread-69m77y`, stacked on 12). H24–H68 are all built. |
| Hoenn H18–H23 | WALLY goes home, his remedy, VICTORY ROAD alone; the WINGULL, the LUNATONE and the MOSSDEEP launch | built (branch `claude/project-thread-hj3qok`). |
| Hoenn teams | TEAM AQUA and TEAM MAGMA: H70 rescues, H71 core samples, H72 the apology tour, H73 the beach match, H74 the ex-grunts' jobs, H75 ARCHIE's SHARPEDO | built (branch `claude/project-thread-6rh3qp`) |
| Hoenn H1–H9 | GABBY & TY, the BERRY growers, the lost history, SCOTT's scouts | built (branch `claude/project-thread-mg0mx7`, Dec 23) |

**Kanto and Hoenn are built by two threads at once (Dec 12).** The split: Hoenn takes only the `HOENN_23_HOENN_*` flag, daily, weekly and var slices; spare flags 0x2980–0x29BF are Kanto's and 0x29C0–0x29FF Hoenn's, spare vars 0x7168–0x716F Kanto's and 0x7170–0x717F Hoenn's; journal heard numbers up to 163 are Kanto's, 164 on Hoenn's (pin them in `journal_flags.json`: the generator would hand out the lowest free one); `LATE_TRAINERS` names A–L are Kanto's, M–Z Hoenn's (no leader, WALLY or TATE slots); event calls 200–214 Kanto, 215–229 Hoenn. Hoenn's code is in `src/hoenn_stories_hoenn.c` and `data/scripts/hoenn_stories_hoenn.inc`. Where both touch a shared file (specials, `hoenn.h`, the notes, the checklist), a merge keeps both sides.

## How a story is built (groundwork)

- **Flags and vars:** `include/constants/hoenn_events_2_3.h` (its header has the layout and rules). Kanto stories take `HOENN_23_KANTO_FLAGS + n`, Hoenn stories `HOENN_23_HOENN_FLAGS + n`, in build order; daily and weekly flags have their own Kanto and Hoenn slices.
- **Journal:** each story is an entry in `data/hoenn/journal.json` with `progress` steps (2.3 P18). Keys numbered 128 and up get their heard flag from the second block automatically, 256 and up from the third (0x2380, Dec 19); the journal holds 384 entries in all.
- **"You still need X":** the person who tells you sets a `..._TOLD_NEED` flag, and a progress step on that flag shows the requirement. So the journal only names a requirement once you've heard it.
- **TMs:** TM100–TM123 are in the TM list (`include/constants/tms_hms.h`) and the bag, but nothing gives them until their story is built. The randomizer's TM balls only draw TM01–TM99.
