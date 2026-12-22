# Combat playthrough at the level cap (Dec 22)

Aidan asked for every gym, Elite Four and difficult tag battle to be fought at the level cap with a reasonable team. This is what happened, and what to do about the fights that are too hard. The scripts are in `tools/hoenn/emu/playtest_cap/` (README there). Built on `hoenn` at e683b1d9.

## How it was played

- **1,459 battles**, all in the emulator with the game's own AI on both sides, switching included. None got stuck.
- **Three teams**, one per Johto starter, at the NORMAL level cap for that point. Each has only what a player could have by then: evolutions, level-up moves, TMs already in reach, one plain held item, average IVs.
- **Our side never uses the BAG**, and the opponents do use their FULL RESTOREs. A person with potions does a bit better than these numbers.
- **Each fight starts at full health.** The Elite Fours weren't fought as one run.
- "Knowing their team" plays like a second try; "first try" doesn't know what's coming.

## What stands out

1. **JENNY's VIRIDIAN gauntlet can't be won without items.** 24 Pokémon in four battles with no healing: 0 of 18 runs got past the second battle. With a full heal between battles (tried in a test copy), 1 of 18 won it all. Even fresh, a Lv 70 team loses to the single grunt with six half the time (8 of 15).
2. **REID and TESSA (with MAY): 4 of 34.** MAY leads with BLAZIKEN into GYARADOS and STARMIE, and it usually falls on the first turn. With BLASTOISE first (test copy, nothing else changed): 7 of 24.
3. **The EEVEE brothers (with TOMMY): 10 of 36.** TOMMY brings one unevolved EEVEE against four full-strength Pokémon.
4. **BRENDAN and MAY: 12 of 36** right after WALLACE (Lv 84), 9 of 18 at Lv 90. Hard, but it's the last fight of the story, and the player can level past them.
5. **LANCE: 11 of 21, his rematch 5 of 21.** The hardest single opponent in the game, more so than RED (16 of 30).

Everything else is won at least two times in three (PROTON and PETREL, 17 of 30, are part of the gauntlet), and every gym at least four in five. The Nov 29 run (`full-playtest.md`) lost to BLAINE, BRUNO, LANCE, RED, and BRENDAN and MAY; BLAINE and BRUNO are fine now.

Nothing in 1 to 5 is changed yet: difficulty is Aidan's call.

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
| EEVEE brothers (with TOMMY) | 64 | 62–64 | 7/30 | 3/6 | 1.5 of 4 |
| DREW + ELLE (with ROBIN) | 64 | 36–38 | 15/15 |  | 5.5 of 6 |
| REID + TESSA (with MAY) | 70 | 69–70 | 3/28 | 1/6 | 1.2 of 6 |
| KOJI + MIKA (with BRENDAN) | 70 | 69–70 | 18/27 | 5/6 | 2.5 of 6 |
| ROCKET ambush (with GREEN) | 70 | 69–70 | 20/24 | 4/6 | 3.6 of 6 |
| JENNY's gauntlet: grunt pair | 70 | 69–70 | 22/24 | 6/6 | 2.8 of 6 |
| JENNY's gauntlet: PROTON + PETREL | 70 | 69–70 | 13/24 | 4/6 | 1.9 of 6 |
| VOLKNER + FLINT | 85 | 84–85 | 19/24 | 6/6 | 2.5 of 6 |
| MAXIE + ARCHIE | 85 | 85–86 | 24/24 | 6/6 | 3.6 of 6 |
| BRENDAN + MAY | 84 | 82–84 | 10/30 | 2/6 | 1.5 of 6 |

With a partner, their Pokémon count in the last column, and our three were a different pick of the six in every trial.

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

## Not covered

- Gym leaders' rematches after WALLACE and the friends' battles.
- CHUCK, JASMINE and PRYCE in another order: their teams change with it, and only CHUCK, JASMINE, PRYCE was fought.
- The tag battles were started from their scripts on ROUTE 29, so their own maps and backgrounds aren't in the pictures.
