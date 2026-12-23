"""2.3 stories, Kanto line 4h: K25 JYNX's way home.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line4h_run.py
On ROUTE 20's fog day a JYNX waits in SEAFOAM 1F -> YES: she follows you -> the sailor at
FUCHSIA's south end, reached on foot from ROUTE 19's beach: RAZOR CLAW + TM117, the sailor leaves with her.
Screenshots + log in ~/emu/k4h/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k4h"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_JYNX_FOLLOWING", "FLAG_HOENN_HIDE_JYNX_SEAFOAM", "FLAG_HOENN_HIDE_JYNX_SAILOR",
            "FLAG_HOENN_JYNX_DONE")
ITEM_RAZOR_CLAW, ITEM_TM117 = 492, 930
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
g, m = map_of("SeafoamIslands_1F_hns")
other = E.set_weather_stage(s, f"{OUT}/w0.ss", 0)
check("no JYNX on another day", E.getflag(E.go(other, g, m, 56, 41, f"{OUT}/w0g.ss"), C["FLAG_HOENN_HIDE_JYNX_SEAFOAM"]))
fog = E.set_weather_stage(s, f"{OUT}/w1.ss", 3)
check("JYNX on the fog day", not E.getflag(E.go(fog, g, m, 56, 41, f"{OUT}/w1g.ss"), C["FLAG_HOENN_HIDE_JYNX_SEAFOAM"]))
gg, gm = map_of("FuchsiaCity_hns")
check("no sailor yet", E.getflag(E.go(fog, gg, gm, 24, 36, f"{OUT}/w2g.ss"), C["FLAG_HOENN_HIDE_JYNX_SAILOR"]))
t = talk_to(E, fog, "SeafoamIslands_1F_hns", "JynxSeafoam", f"{OUT}/j1.ss", presses=6, shots=f"{OUT}/jynx")
show("JYNX", t)
check("she follows", E.getflag(f"{OUT}/j1.ss", C["FLAG_HOENN_JYNX_FOLLOWING"]))
check("gone from the cave", E.getflag(E.go(f"{OUT}/j1.ss", g, m, 56, 41, f"{OUT}/j2.ss"), C["FLAG_HOENN_HIDE_JYNX_SEAFOAM"]))
rg, rm = map_of("Route19_hns")
E.walk(E.go(f"{OUT}/j1.ss", rg, rm, 15, 9, f"{OUT}/r1.ss"), f"{OUT}/r2.ss", "U" * 13 + "L" * 4)
where = E.where(f"{OUT}/r2.ss")
check(f"up from ROUTE 19 on foot, next to the sailor: {where}", where[:3] == ("FuchsiaCity_hns", 23, 37))
t = E.talk(f"{OUT}/r2.ss", f"{OUT}/j3.ss", face="LEFT", presses=14, shots=f"{OUT}/sailor")
show("the sailor", t)
check("home", E.getflag(f"{OUT}/j3.ss", C["FLAG_HOENN_JYNX_DONE"]) and not E.getflag(f"{OUT}/j3.ss", C["FLAG_HOENN_JYNX_FOLLOWING"]))
check("RAZOR CLAW + TM117", E.has_item(f"{OUT}/j3.ss", ITEM_RAZOR_CLAW) and E.has_item(f"{OUT}/j3.ss", ITEM_TM117))
check("sailor gone afterwards", E.getflag(E.go(f"{OUT}/j3.ss", gg, gm, 24, 36, f"{OUT}/j4.ss"), C["FLAG_HOENN_HIDE_JYNX_SAILOR"]))
check("no JYNX on the next fog day", E.getflag(E.go(f"{OUT}/j3.ss", g, m, 56, 41, f"{OUT}/j5.ss"), C["FLAG_HOENN_HIDE_JYNX_SEAFOAM"]))
print("FAILURES:", FAIL or "none")
