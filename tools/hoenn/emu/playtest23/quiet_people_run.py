#!/usr/bin/env python3
"""HS2 (Dec 23): the people in data/scripts/hoenn_quiet_people.inc have something to say,
and nobody stands in the dark beside the Battle Frontier's lounge 9 any more.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/playtest23/quiet_people_run.py [OUT_DIR]

Needs pt.gba, pt.elf and pt/base.ss (setup.sh).
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import ROOT, Emu, map_of, objects, talk_to

OUT = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else "quiet")
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
fails = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        fails.append(what)


base = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_menu.ss"), f"{OUT}/_clock.ss")
base = E.set_hour(base, f"{OUT}/_noon.ss", 12)
source = open(os.path.join(ROOT, "data/scripts/hoenn_quiet_people.inc")).read()
for script in re.findall(r"^(\w+_EventScript_\w+)::", source, re.M):
    map_name = script.split("_EventScript_")[0] + "_hns"
    obj = next(o for o in objects(map_name) if o[4] == script)
    if map_name.startswith("Gate_"):  # behind the counter: talk across it
        s = E.go(base, *map_of(map_name), obj[2], obj[3] + 2, f"{OUT}/_gate.ss")
        texts = E.talk(s, f"{OUT}/_t.ss", face="UP", presses=6, shots=f"{OUT}/{script}")
    else:
        texts = talk_to(E, base, map_name, script, f"{OUT}/_t.ss", presses=6, shots=f"{OUT}/{script}")
    print(f"== {script}")
    for t in texts:
        print("     " + t.replace("\n", " | "))
    first = re.search(script.replace("_EventScript_", "_Text_") + r':\n\t\.string "([^"\\]+)', source).group(1)
    check("says their own line", any(t.replace("’", "'").startswith(first) for t in texts))
    check("the player is free after", not E.where(E.go(f"{OUT}/_t.ss", *map_of(map_name), obj[2], obj[3] + 2, f"{OUT}/_f.ss"))[3])

check("nobody is out of the lounge", all(o[2] < 9 for o in objects("BattleFrontier_Lounge9_hns")))
s = E.go(base, *map_of("BattleFrontier_Lounge9_hns"), 7, 4, f"{OUT}/_lounge.ss")
E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/lounge.png"])
print("FAILURES:", fails or "none")
sys.exit(bool(fails))
