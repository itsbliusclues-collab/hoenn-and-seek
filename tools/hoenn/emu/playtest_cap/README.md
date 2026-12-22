# Battles that play themselves

Every gym, Elite Four, champion and tag battle at the level cap, fought by the game's own AI on both sides, as often as you like. Results and what they mean: `hoenn-docs/combat-playthrough.md`.

```
tools/hoenn/emu/playtest_cap/setup.sh          # about 10 minutes; makes ~/emu/cap
cd ~/emu/cap; P=<repo>/tools/hoenn/emu/playtest_cap
python3 $P/combat.py list                      # the ids: j1-j8, je1-je5, k…, ke…, h…, he…, t…, v…, red, f1-f12 (the friends)
python3 $P/combat.py prep j3 t4                # put the three teams in front of WHITNEY, and REID and TESSA
$P/run.sh 0 5 2 j3 t4                          # trials 0 to 4 at skill 2
python3 $P/summary.py
python3 $P/show.py t4 CHIKORITA 1 2            # one battle, line by line
```

- **Teams** (`teams.py`): three, by starter, with what a player could have by then: moves by level or a TM already in reach, evolved by level, 15 IVs, EVs spread evenly, a neutral nature, one plain held item.
- **Skill** is how our side plays: 2 = the game's smart AI, which knows the other team (a player on a second try); 1 = the same without that knowledge.
- **Our side never uses the BAG.** The opponent does, so real players have it a bit easier.
- **Tag battles** bring a different three of the six in every trial.
- **The ROM** is a patched copy of the working tree (`testrom.patch`). After changing the game, run `setup.sh` again: saves only fit the ROM that made them. If the patch no longer applies, fix it by hand; it's small.
- `sheet.py` puts the pictures of trial 0 side by side; `lines.py` lists every battle line that was shown, to read for odd text.
