# Combat playthrough at the level cap (Dec 22)

Aidan asked for every gym, Elite Four and difficult tag battle to be fought at the level cap with a reasonable team. This is what happened, and what to do about the fights that are too hard. The scripts are in `tools/hoenn/emu/playtest_cap/` (README there). Built on `hoenn` at e683b1d9.

## How it was played

- **2,381 battles**, all in the emulator with the game's own AI on both sides, switching included. None got stuck.
- **Three teams**, one per Johto starter, at the NORMAL level cap for that point. Each has only what a player could have by then: evolutions, level-up moves, TMs already in reach, one plain held item, average IVs.
- **Our side never uses the BAG**, and the opponents do use their FULL RESTOREs. A person with potions does a bit better than these numbers.
- **Each fight starts at full health.** The Elite Fours weren't fought as one run.
- "Knowing their team" plays like a second try; "first try" doesn't know what's coming.

## What stands out

1. **JENNY's VIRIDIAN gauntlet couldn't be won without items** (0 of 18, never past the second battle). Eased, below.
2. **REID and TESSA (with MAY): 4 of 34.** MAY led with BLAZIKEN into GYARADOS and STARMIE, and it usually fell on the first turn. Eased, below.
3. **The EEVEE brothers (with TOMMY): 10 of 36.** TOMMY brought one unevolved EEVEE against four full-strength Pokémon. Eased, below.
4. **BRENDAN and MAY: 12 of 36** right after WALLACE (Lv 84), 9 of 18 at Lv 90. Hard, but it's the last fight of the story, and the player can level past them.
5. **LANCE: 11 of 21, his rematch 5 of 21.** The hardest single opponent after the friends, more so than RED (16 of 30).
6. **The friends** play full competitive teams at your own level. On arrival in Hoenn: BRIDGETTE 3 of 33, AIDAN 5 of 34, BROCK 4 of 30. After WALLACE: BRIDGETTE 4 of 30, AIDAN 5 of 30, BROCK 9 of 30. After RED: BRIDGETTE 0 of 18, AIDAN 0 of 16, BROCK 5 of 30. HARD, everyone at Lv 100: BRIDGETTE 1 of 25, AIDAN 4 of 25, BROCK 4 of 30. They're the hardest single trainers in the game for an everyday team. They're optional, and a player can bring items or a planned team.

Everything else is won at least two times in three, and every gym at least four in five. The Nov 29 run (`full-playtest.md`) lost to BLAINE, BRUNO, LANCE, RED, and BRENDAN and MAY; BLAINE and BRUNO are fine now.

Aidan picked 1 to 3 to be eased (Dec 22); 4 and 5 stay as they are. In 6, BRIDGETTE and AIDAN are as built, and Aidan asked for BROCK to be brought in line with them (below).

## Eased (Dec 22)

| Fight | Before | After | What changed |
|---|---|---|---|
| JENNY's gauntlet | 0 of 18 | 16 of 30 | JENNY heals your party after each of the first three fights; the grunts lose their EVs, and the one with six also its held items; PROTON, PETREL and ARCHER have fewer EVs, weaker items and one FULL RESTORE each; ARCHER has five Pokémon (no TAUROS) |
| REID and TESSA (with MAY) | 4 of 34 | 19 of 36 | MAY leads with BLASTOISE; TESSA leads with CLEFABLE; fewer EVs, no LIFE ORBs |
| EEVEE brothers (with TOMMY) | 10 of 36 | 28 of 36 | TOMMY has a CUBONE behind EEVEE |

## Made harder: BROCK (Dec 22)

You won 48 of 117 battles against him before (41%), and 22 of 120 now (18%). BRIDGETTE and AIDAN are at 8 and 13%. He has the same six Pokémon at the same levels.

- **He stops swapping.** His AI switched about three times a battle, and each swap gave you a free hit. Better items and moves alone only got him to 33%.
- BRELOOM leads now (FOCUS SASH, TECHNICIAN, BULLET SEED), so SPORE nearly always gets used. STARMIE led before.
- STARMIE has ANALYTIC and PSYCHIC instead of NATURAL CURE and RAPID SPIN; ALTARIA has a FOCUS SASH, OUTRAGE and BRAVE BIRD, and full Speed; RHYPERIOR has an ASSAULT VEST.
- ALTARIA is still his weak spot, and METAGROSS and MACHAMP haven't changed.

MAY's new lead alone (7 of 30) and the healing with weaker grunts alone (1 of 14) weren't enough, so the opponents were trimmed too.

## Fixed

- **LT. SURGE** was called "LTSURGE" in both his battles (HnS's own typo). Every other text says LT. SURGE.

## Results

### Johto

| Fight | Our level | Theirs | Won, knowing their team | Won, first try | Left standing after a win |
|---|---|---|---|---|---|
| FALKNER | 11 | 8–11 | 15/15 | 6/6 | 4.2 of 6 |
| BUGSY | 16 | 15–16 | 15/15 | 6/6 | 5.0 of 6 |
| WHITNEY | 21 | 20–21 | 14/15 | 5/6 | 4.7 of 6 |
| MORTY | 25 | 23–25 | 15/15 | 5/6 | 5.0 of 6 |
| CHUCK | 31 | 29–31 | 15/15 | 6/6 | 5.3 of 6 |
| JASMINE | 36 | 35–36 | 13/15 | 6/6 | 4.3 of 6 |
| PRYCE | 38 | 37–38 | 15/15 | 6/6 | 5.2 of 6 |
| CLAIR | 45 | 42–45 | 15/15 | 6/6 | 3.8 of 6 |
| WILL | 56 | 48–50 | 15/15 | 6/6 | 5.2 of 6 |
| KOGA | 56 | 50–52 | 15/15 | 6/6 | 4.9 of 6 |
| BRUNO | 56 | 52–54 | 15/15 | 6/6 | 5.0 of 6 |
| KAREN | 56 | 53–55 | 15/15 | 6/6 | 4.4 of 6 |
| LANCE | 56 | 54–56 | 9/15 | 2/6 | 3.2 of 6 |

### Kanto

| Fight | Our level | Theirs | Won, knowing their team | Won, first try | Left standing after a win |
|---|---|---|---|---|---|
| LT. SURGE | 60 | 57–60 | 14/15 | 6/6 | 3.9 of 6 |
| ERIKA | 62 | 60–62 | 15/15 | 6/6 | 5.3 of 6 |
| MISTY | 63 | 61–63 | 14/15 | 6/6 | 3.4 of 6 |
| JANINE | 64 | 61–64 | 12/15 | 6/6 | 3.4 of 6 |
| BROCK | 66 | 66–66 | 15/15 | 5/6 | 3.5 of 6 |
| SABRINA | 66 | 64–66 | 13/15 | 5/6 | 2.9 of 6 |
| BLAINE | 67 | 65–67 | 13/15 | 5/6 | 3.8 of 6 |
| BLUE | 69 | 67–69 | 14/15 | 6/6 | 3.0 of 6 |
| WILL (rematch) | 70 | 66–68 | 15/15 | 6/6 | 3.4 of 6 |
| KOGA (rematch) | 70 | 67–68 | 15/15 | 5/6 | 3.6 of 6 |
| BRUNO (rematch) | 70 | 67–68 | 15/15 | 6/6 | 3.8 of 6 |
| KAREN (rematch) | 70 | 67–69 | 15/15 | 6/6 | 4.0 of 6 |
| LANCE (rematch) | 70 | 68–70 | 5/15 | 0/6 | 1.4 of 6 |
| RED | 90 | 86–95 | 11/24 | 5/6 | 2.1 of 6 |

### Hoenn

| Fight | Our level | Theirs | Won, knowing their team | Won, first try | Left standing after a win |
|---|---|---|---|---|---|
| ROXANNE | 70 | 66–68 | 15/15 | 6/6 | 5.0 of 6 |
| BRAWLY | 71 | 67–69 | 15/15 | 6/6 | 4.5 of 6 |
| WATTSON | 72 | 69–71 | 15/15 | 6/6 | 4.7 of 6 |
| FLANNERY | 73 | 70–72 | 15/15 | 6/6 | 4.2 of 6 |
| NORMAN | 74 | 72–74 | 15/15 | 6/6 | 2.9 of 6 |
| WINONA | 75 | 73–75 | 15/15 | 6/6 | 4.2 of 6 |
| TATE & LIZA | 77 | 75–77 | 15/15 | 6/6 | 4.1 of 6 |
| JUAN | 78 | 76–78 | 15/15 | 6/6 | 4.0 of 6 |
| SIDNEY | 84 | 76–78 | 15/15 | 6/6 | 4.8 of 6 |
| PHOEBE | 84 | 77–79 | 15/15 | 6/6 | 3.7 of 6 |
| GLACIA | 84 | 78–80 | 14/15 | 5/6 | 3.1 of 6 |
| DRAKE | 84 | 79–81 | 14/15 | 4/6 | 3.7 of 6 |
| WALLACE | 84 | 80–84 | 14/15 | 6/6 | 3.8 of 6 |

### Tag and double battles

| Fight | Our level | Theirs | Won, knowing their team | Won, first try | Left standing after a win |
|---|---|---|---|---|---|
| ARIANA + GRUNT at 4 badges (with LANCE) | 31 | 25–31 | 15/15 |  | 5.7 of 6 |
| ARIANA + GRUNT (with LANCE) | 38 | 25–31 | 15/15 |  | 6.0 of 6 |
| EEVEE brothers (with TOMMY) | 64 | 62–64 | 23/30 | 5/6 | 2.5 of 5 |
| DREW + ELLE (with ROBIN) | 64 | 36–38 | 15/15 |  | 5.5 of 6 |
| REID + TESSA (with MAY) | 70 | 69–70 | 16/30 | 3/6 | 2.2 of 6 |
| KOJI + MIKA (with BRENDAN) | 70 | 69–70 | 18/27 | 5/6 | 2.5 of 6 |
| ROCKET ambush (with GREEN) | 70 | 69–70 | 20/24 | 4/6 | 3.6 of 6 |
| JENNY's gauntlet: grunt pair | 70 | 69–70 | 22/24 | 6/6 | 2.8 of 6 |
| JENNY's gauntlet: the single GRUNT | 70 | 70–70 | 12/12 |  | 4.5 of 6 |
| JENNY's gauntlet: PROTON + PETREL | 70 | 69–70 | 17/30 | 5/6 | 2.3 of 6 |
| JENNY's gauntlet: ARCHER | 70 | 69–71 | 16/30 |  | 2.7 of 6 |
| JENNY's whole gauntlet (23 POKéMON, healed between fights) | 70 | 65–71 | 16/30 |  | 2.2 of 6 |
| VOLKNER + FLINT | 85 | 84–85 | 19/24 | 6/6 | 2.5 of 6 |
| MAXIE + ARCHIE | 85 | 85–86 | 24/24 | 6/6 | 3.6 of 6 |
| BRENDAN + MAY | 84 | 82–84 | 10/30 | 2/6 | 1.5 of 6 |

With a partner, their Pokémon count in the last column, and our three were a different pick of the six in every trial.

### The friends

An empty cell wasn't fought.

| Fight | Our level | Theirs | Won, knowing their team | Won, first try | Left standing after a win |
|---|---|---|---|---|---|
| BRIDGETTE (on arrival) | 70 | 68–70 | 3/30 | 0/3 | 2.0 of 6 |
| AIDAN (on arrival) | 70 | 68–70 | 4/30 | 1/4 | 1.8 of 6 |
| BROCK (on arrival) | 70 | 68–70 | 4/30 |  | 1.5 of 6 |
| BRIDGETTE (after WALLACE) | 85 | 83–85 | 4/30 |  | 1.8 of 6 |
| AIDAN (after WALLACE) | 85 | 83–85 | 5/30 |  | 1.2 of 6 |
| BROCK (after WALLACE) | 85 | 83–85 | 9/30 |  | 1.2 of 6 |
| BRIDGETTE (after RED) | 90 | 88–90 | 0/18 |  |  |
| AIDAN (after RED) | 90 | 88–90 | 0/16 |  |  |
| BROCK (after RED) | 90 | 88–90 | 5/30 |  | 1.2 of 6 |
| BRIDGETTE (HARD) | 100 | 100–100 | 1/25 |  | 2.0 of 6 |
| AIDAN (HARD) | 100 | 100–100 | 4/25 |  | 1.2 of 6 |
| BROCK (HARD) | 100 | 100–100 | 4/30 |  | 1.5 of 6 |

### SINNOH visitors

| Fight | Our level | Theirs | Won, knowing their team | Won, first try | Left standing after a win |
|---|---|---|---|---|---|
| MAYLENE | 60 | 56–60 | 14/15 | 6/6 | 3.5 of 6 |
| WAKE | 60 | 56–60 | 12/15 | 5/6 | 3.1 of 6 |
| FANTINA | 60 | 56–60 | 13/15 | 6/6 | 3.0 of 6 |
| CANDICE | 60 | 56–60 | 13/15 | 5/6 | 2.9 of 6 |
| AARON | 60 | 56–60 | 15/15 | 5/6 | 4.0 of 6 |
| ROARK | 70 | 66–70 | 15/15 | 6/6 | 2.5 of 6 |
| GARDENIA | 70 | 66–70 | 15/15 | 6/6 | 5.2 of 6 |
| LUCIAN | 70 | 66–70 | 15/15 | 6/6 | 3.1 of 6 |
| BYRON | 85 | 81–85 | 15/15 | 6/6 | 4.4 of 6 |
| BERTHA | 85 | 81–85 | 15/15 | 6/6 | 4.4 of 6 |
| FLINT | 85 | 82–85 | 12/15 | 6/6 | 2.8 of 6 |
| VOLKNER | 85 | 82–85 | 13/15 | 6/6 | 3.3 of 6 |
| CYNTHIA | 90 | 86–90 | 15/15 | 5/6 | 2.5 of 6 |

## CYNTHIA (Dec 23)

Brock asked if she's hard enough. 30 battles each, knowing her team:

| Her team | Our level 85 | Our level 90 |
|---|---|---|
| As built: no EVs or natures | 19 of 30 | 28 of 30 |
| **EVs 252 / 128 and natures, like RED's** | 6 of 30 | **12 of 30** |
| EVs 252 / 252 and natures | 3 of 30 | 10 of 30 |

She can be met right after WALLACE (about Lv 85), where the first team is fair, but her levels never rise, so it was too easy by Lv 90. Now she keeps the first team until you've beaten RED, then uses the second row's. RED himself is at 16 of 30.

## TRAINER STATS: HARD (Dec 23)

15 battles each at the level cap, knowing their team. How many our side won:

| Opponent | Our level | NORMAL | HARD |
|---|---|---|---|
| WHITNEY | cap | 14 | 6 |
| CLAIR | cap | 15 | 13 |
| BROCK (PEWTER) | cap | 14 | 14 |
| WALLACE | 84 | 14 | 15 |
| CYNTHIA, first team | 90 | 14 | 2 |
| RED | 90 | 8 | 6 |

HARD matters most where a team has no EVs of its own (JOHTO, ordinary Trainers, CYNTHIA's first team). HOENN's leaders and champion have most of theirs already, so it changes little there. One Pokémon beside LANCE in the ROCKET HIDEOUT (PARTY LIMIT 1) also won, 3 of 3.

## Not covered

- Gym leaders' rematches after WALLACE.
- The grunt pair (`t7`) wasn't fought alone again after it lost its EVs, only as part of the whole gauntlet.
- CHUCK, JASMINE and PRYCE in another order: their teams change with it, and only CHUCK, JASMINE, PRYCE was fought.
- The tag battles were started from their scripts on ROUTE 29, so their own maps and backgrounds aren't in the pictures.
