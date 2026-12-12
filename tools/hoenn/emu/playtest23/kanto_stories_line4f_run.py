"""2.3 stories, Kanto line 4f: the SAFARI. K32 the WARDEN's teeth, K18 the legend of DRATINI.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line4f_run.py
K32: the WARDEN (FUCHSIA's SAFARI gate) mumbles -> the BRUSH area's KANGASKHAN mother has
the teeth -> the WARDEN: POWER BRACER.
K18: the WARDEN tells of the net -> by day, not yet -> at night, YES: the BEACH's cove
(the scene starts on arrival) -> the poacher's battle -> the DRATINI and DRAGONAIR ->
DRAGON SCALE + TM100 -> back at the gate; the family is in the cove at night only.
Screenshots + log in ~/emu/k4f/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k4f"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_TEETH_TOLD", "FLAG_HOENN_TEETH_FOUND", "FLAG_HOENN_TEETH_DONE", "VAR_HOENN_STORY_DRATINI",
            "FLAG_HOENN_HIDE_DRATINI_FAMILY", "FLAG_HOENN_HIDE_DRATINI_POACHER")
V = C["VAR_HOENN_STORY_DRATINI"]
ITEM_POWER_BRACER, ITEM_DRAGON_SCALE, ITEM_TM100 = 420, 227, 681
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def win(state, out, rounds=40):
    texts, cur = [], state
    for k in range(12):
        bt, still = E.fight(cur, f"{out}.{k}", rounds=rounds, hp=1, guard=True)
        texts += bt
        cur = f"{out}.{k}"
        if not still:
            break
    E.run([f"loadstate {cur}", f"savestate {out}"])
    return texts, still


GATE = "FuchsiaCity_SafariZoneEntrance_hns"
s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(E.set_battle_style(s, f"{OUT}/_s.ss"), f"{OUT}/day.ss", 12)
talk_to(E, s, GATE, "SafariWarden", f"{OUT}/c0.ss", presses=6)  # the POKéBLOCK CASE first, if the save hasn't got it
t = talk_to(E, f"{OUT}/c0.ss", GATE, "SafariWarden", f"{OUT}/t1.ss", presses=6, shots=f"{OUT}/teeth_lost")
show("WARDEN, no teeth", t)
check("teeth told", E.getflag(f"{OUT}/t1.ss", C["FLAG_HOENN_TEETH_TOLD"]))
t = talk_to(E, f"{OUT}/t1.ss", "FuchsiaCity_SafariZoneBrush_hns", "KangaMother", f"{OUT}/t2.ss", presses=6, shots=f"{OUT}/teeth_kanga")
show("KANGASKHAN mother", t)
check("teeth found", E.getflag(f"{OUT}/t2.ss", C["FLAG_HOENN_TEETH_FOUND"]))
t = talk_to(E, f"{OUT}/t2.ss", GATE, "SafariWarden", f"{OUT}/t3.ss", presses=8, shots=f"{OUT}/teeth_back")
show("WARDEN, teeth back", t)
check("POWER BRACER", E.has_item(f"{OUT}/t3.ss", ITEM_POWER_BRACER) and E.getflag(f"{OUT}/t3.ss", C["FLAG_HOENN_TEETH_DONE"]))

t = talk_to(E, f"{OUT}/t3.ss", GATE, "SafariWarden", f"{OUT}/d1.ss", presses=6, shots=f"{OUT}/dratini_tell")
show("WARDEN, the net", t)
check("told", E.getvar(f"{OUT}/d1.ss", V) == 1)
t = talk_to(E, f"{OUT}/d1.ss", GATE, "SafariWarden", f"{OUT}/d2.ss", presses=3)
check("not by day", any("after dark" in x for x in t) and E.getvar(f"{OUT}/d2.ss", V) == 1)
night = E.heal(E.set_hour(f"{OUT}/d1.ss", f"{OUT}/n0.ss", 22), f"{OUT}/n0h.ss")
t = talk_to(E, night, GATE, "SafariWarden", f"{OUT}/n1.ss", presses=12, shots=f"{OUT}/cove")
show("WARDEN at night, the cove", t)
check("at the cove", E.where(f"{OUT}/n1.ss")[0] == "FuchsiaCity_SafariZoneBeach_hns")
check("the poacher", any("Collectors pay" in x for x in t))
bt, still = win(f"{OUT}/n1.ss", f"{OUT}/n2.ss")
check("beat the poacher", not still)
t = E.talk(f"{OUT}/n2.ss", f"{OUT}/n3.ss", presses=16, shots=f"{OUT}/family")
show("the family", t)
check("DRAGON SCALE + TM100", E.has_item(f"{OUT}/n3.ss", ITEM_DRAGON_SCALE) and E.has_item(f"{OUT}/n3.ss", ITEM_TM100))
check("done", E.getvar(f"{OUT}/n3.ss", V) == 3)
check("back at the gate", E.where(f"{OUT}/n3.ss")[0] == GATE)
g, m = map_of("FuchsiaCity_SafariZoneBeach_hns")
check("family at night", not E.getflag(E.go(f"{OUT}/n3.ss", g, m, 33, 40, f"{OUT}/n4.ss"), C["FLAG_HOENN_HIDE_DRATINI_FAMILY"]))
check("no poacher", E.getflag(f"{OUT}/n4.ss", C["FLAG_HOENN_HIDE_DRATINI_POACHER"]))
check("family gone by day", E.getflag(E.go(E.set_hour(f"{OUT}/n3.ss", f"{OUT}/n5.ss", 12), g, m, 33, 40, f"{OUT}/n6.ss"), C["FLAG_HOENN_HIDE_DRATINI_FAMILY"]))
print("FAILURES:", FAIL or "none")
