"""2.3 stories, Kanto line 3 (ROCKET's leftovers): K1 the unopened safe.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line3_run.py
JENNY's KANTO cases done (tracker 20) + EARTH BADGE: JENNY in VIRIDIAN asks; the safe
is locked; the statue, SILPH's receptionist and the GAME CORNER counter each give a
number; the safe opens: AMULET COIN + TM115. Without the badge JENNY says her usual
line. Screenshots + log in ~/emu/k3/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k3"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_SAFE_TOLD", "FLAG_HOENN_SAFE_NUM_1", "FLAG_HOENN_SAFE_NUM_2", "FLAG_HOENN_SAFE_NUM_3",
            "FLAG_HOENN_SAFE_OPEN", "VAR_HOENN_JENNY_KANTO", "FLAG_BADGE16_GET")
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def at(map_name, x, y, state, out, face, presses, shots=None):
    g, n = map_of(map_name)
    s = E.go(state, g, n, x, y, f"{OUT}/_at.ss")
    return E.talk(s, out, face=face, presses=presses, shots=shots)


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s0 = E.poke(s, f"{OUT}/s0.ss", flags_off=[C["FLAG_BADGE16_GET"]], vars_={C["VAR_HOENN_JENNY_KANTO"]: 20})
t = talk_to(E, s0, "ViridianCity_hns", "JennyViridian", f"{OUT}/s0b.ss", presses=6)
show("JENNY, no EARTH BADGE", t)
check("not told without the badge", not E.getflag(f"{OUT}/s0b.ss", C["FLAG_HOENN_SAFE_TOLD"]))
s = E.poke(s0, f"{OUT}/s1.ss", flags_on=[C["FLAG_BADGE16_GET"]])
t = talk_to(E, s, "ViridianCity_hns", "JennyViridian", f"{OUT}/s2.ss", presses=10, shots=f"{OUT}/jenny")
show("JENNY asks", t)
check("told", E.getflag(f"{OUT}/s2.ss", C["FLAG_HOENN_SAFE_TOLD"]))
t = at("ViridianCity_Gym_hns", 3, 2, f"{OUT}/s2.ss", f"{OUT}/s3.ss", "UP", 4, f"{OUT}/locked")
show("safe, locked", t)
check("still shut", not E.getflag(f"{OUT}/s3.ss", C["FLAG_HOENN_SAFE_OPEN"]))
t = at("ViridianCity_Gym_hns", 3, 17, f"{OUT}/s3.ss", f"{OUT}/s4.ss", "UP", 4, f"{OUT}/statue")
show("statue", t)
check("number 1", E.getflag(f"{OUT}/s4.ss", C["FLAG_HOENN_SAFE_NUM_1"]))
t = talk_to(E, f"{OUT}/s4.ss", "SaffronCity_SilphCo_hns", "Receptionist", f"{OUT}/s5.ss", presses=6, shots=f"{OUT}/silph")
show("SILPH", t)
check("number 2", E.getflag(f"{OUT}/s5.ss", C["FLAG_HOENN_SAFE_NUM_2"]))
t = at("CeladonCity_GameCorner_hns", 17, 4, f"{OUT}/s5.ss", f"{OUT}/s6.ss", "UP", 4, f"{OUT}/counter")
show("GAME CORNER counter", t)
check("number 3", E.getflag(f"{OUT}/s6.ss", C["FLAG_HOENN_SAFE_NUM_3"]))
t = at("ViridianCity_Gym_hns", 3, 2, f"{OUT}/s6.ss", f"{OUT}/s7.ss", "UP", 12, f"{OUT}/open")
show("safe opens", t)
check("open", E.getflag(f"{OUT}/s7.ss", C["FLAG_HOENN_SAFE_OPEN"]))
check("AMULET COIN", any("AMULET COIN" in x for x in t))
check("TM115", any("NASTY PLOT" in x or "TM115" in x for x in t))
t = talk_to(E, f"{OUT}/s7.ss", "ViridianCity_hns", "JennyViridian", f"{OUT}/s8.ss", presses=4)
show("JENNY after", t)
check("JENNY after line", any("PROJECT: M" in x for x in t) and any("BLAINE" in x for x in t))
print("FAILURES:", FAIL or "none")
