"""2.3 stories, Kanto line 6d: K30, BRENDAN & MAY in KANTO.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Weekdays: nobody at the cape or the DOJO. SATURDAY (BIRCH's numbers poked): MAY at the
CERULEAN CAPE (first talk, NO), then YES -> pick three -> tag battle with MAY -> DESTINY KNOT,
she leaves. BRENDAN at SAFFRON's DOJO: tag battle -> he leaves. Journal flags checked.
Screenshots + log in ~/emu/k6d/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

OUT = "k6d"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_BM_PHONE", "FLAG_HOENN_TAG_MET_MAY", "FLAG_HOENN_TAG_MET_BRENDAN", "FLAG_HOENN_TAG_MAY_WON", "FLAG_HOENN_TAG_BRENDAN_WON",
            "FLAG_HOENN_TAG_KNOT", "FLAG_HOENN_HIDE_TAG_CAPE", "FLAG_HOENN_HIDE_TAG_DOJO",
            "FLAG_HIDE_ROUTE25_SUICUNE")
C.update(item_ids("ITEM_DESTINY_KNOT"))
FAIL = []
# THUNDERBOLT, FLAMETHROWER, PSYCHIC, ICE BEAM: the COOLTRAINERS' own LAPRAS has WATER ABSORB.
MOVES = (85, 53, 94, 58)


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print("== " + step)
    for t in texts:
        print("     " + t.replace("\n", " | ")[:200])


def ask_yes(s, name, face):
    """Press A one box at a time (YES at the YES/NO box) until 'Pick three'
    shows, then once more: the half-party menu opens."""
    texts, st = [], s
    for i in range(14):
        out = f"{OUT}/{name}_ask{i}.ss"
        t = E.talk(st, out, face=face if i == 0 else None, presses=1, wait=100, shots=f"{OUT}/{name}_ask{i}")
        texts += t; st = out
        if any("Pick three" in x for x in t):
            E.talk(st, f"{OUT}/{name}_ask.ss", presses=1, wait=100)
            return f"{OUT}/{name}_ask.ss", texts
    return st, texts


def tag_battle(s, name, to_first=("UP", "UP", "LEFT"), then=()):
    """YES, then the half-party menu opens on CANCEL: UP, UP, LEFT to the first
    Pokemon, then ENTRY on three of them (the menu confirms by itself). The menu
    remembers its cursor: the second time it opens on the first Pokemon."""
    E.steps(s, f"{OUT}/{name}_m0.ss", [("wait", 200)])  # the fade into the menu
    E.talk(f"{OUT}/{name}_m0.ss", f"{OUT}/{name}_m.ss", keys=list(to_first) + ["A", "A", "RIGHT", "A", "A", "DOWN", "A", "A"] + list(then), wait=50,
           shots=f"{OUT}/{name}_menu")
    E.steps(f"{OUT}/{name}_m.ss", f"{OUT}/{name}_b.ss", [("wait", 400), ("shot", f"{OUT}/{name}_battle.png")])
    # No hp=: a double re-writes a fainted foe to 1 HP and its knockout animation then hangs.
    t, still = E.fight(f"{OUT}/{name}_b.ss", f"{OUT}/{name}_w.ss", rounds=30, shots=f"{OUT}/{name}_fight", every=6, guard=True, moves=MOVES)
    s, k = f"{OUT}/{name}_w.ss", 0
    while still and k < 10:
        E.unstick_party(s)
        t2, still = E.fight(s, s, rounds=12, guard=True, moves=MOVES)
        t += t2; k += 1
    show(f"{name}: the tag battle", t)
    return s, not still


CAPE = ("Route25_hns", 98, 13)   # MAY at (97,13), west
DOJO = ("SaffronCity_FightingDojo_hns", 13, 11)   # BRENDAN at (12,11), west

s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_weekday(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss", "WED")
g, n = map_of(CAPE[0])
st = E.go(s, g, n, *CAPE[1:], f"{OUT}/cape_wed.ss")
check("no BIRCH numbers, WEDNESDAY: nobody at the cape", E.getflag(st, C["FLAG_HOENN_HIDE_TAG_CAPE"]))
s = E.poke(s, f"{OUT}/_4.ss", flags_on=[C["FLAG_HOENN_BM_PHONE"], C["FLAG_HIDE_ROUTE25_SUICUNE"]])  # the SUICUNE chase is elsewhere
st = E.go(s, g, n, *CAPE[1:], f"{OUT}/cape_wed2.ss")
check("numbers, WEDNESDAY: still nobody", E.getflag(st, C["FLAG_HOENN_HIDE_TAG_CAPE"]))
s = E.set_weekday(s, f"{OUT}/_5.ss", "SAT")
s = E.go(s, g, n, *CAPE[1:], f"{OUT}/cape_sat.ss")
check("SATURDAY: MAY at the cape", not E.getflag(s, C["FLAG_HOENN_HIDE_TAG_CAPE"]))
E.steps(s, f"{OUT}/cape_shot.ss", [("wait", 30), ("shot", f"{OUT}/cape.png")])

# First talk: intro, then NO (B at the YES/NO box).
t = E.talk(s, f"{OUT}/may1.ss", face="LEFT", keys=["A"] * 7 + ["B", "A"], wait=90, shots=f"{OUT}/may1")
show("MAY, first talk", t)
check("MAY's RED line", any("MT. SILVER" in x for x in t))
check("met (journal heard)", E.getflag(f"{OUT}/may1.ss", C["FLAG_HOENN_TAG_MET_MAY"]))
s = f"{OUT}/may1.ss"

# Second talk: ask (YES), choose.
s, t = ask_yes(s, "may2", "LEFT")
show("MAY, second talk", t)
s, won = tag_battle(s, "may")
check("won the tag battle with MAY", won and E.getflag(s, C["FLAG_HOENN_TAG_MAY_WON"]))
t = E.talk(s, f"{OUT}/may3.ss", keys=["A"] * 10, wait=90, shots=f"{OUT}/may_after")
show("MAY, after", t)
t = [x.replace("\n", " ") for x in t]
s = f"{OUT}/may3.ss"
check("DESTINY KNOT", E.has_item(s, C["ITEM_DESTINY_KNOT"]) and E.getflag(s, C["FLAG_HOENN_TAG_KNOT"]))
# (the win lines scroll by in the battle's last presses: the goodbye branch is read from the flags)
check("MAY's goodbye: BRENDAN not done yet", not E.getflag(s, C["FLAG_HOENN_TAG_BRENDAN_WON"]))
check("MAY left the cape", E.getflag(s, C["FLAG_HOENN_HIDE_TAG_CAPE"]))

gd, nd = map_of(DOJO[0])
s = E.go(s, gd, nd, *DOJO[1:], f"{OUT}/dojo.ss")
check("SATURDAY: BRENDAN at the DOJO", not E.getflag(s, C["FLAG_HOENN_HIDE_TAG_DOJO"]))
E.steps(s, f"{OUT}/dojo_shot.ss", [("wait", 30), ("shot", f"{OUT}/dojo.png")])
s, t = ask_yes(s, "br1", "LEFT")
show("BRENDAN, first talk: intro, then YES", t)
check("BRENDAN's NORMAN line", any("NORMAN" in x for x in t))
s, won = tag_battle(s, "brendan", to_first=(), then=("A",))  # the third pick lands on CONFIRM here
check("won the tag battle with BRENDAN", won and E.getflag(s, C["FLAG_HOENN_TAG_BRENDAN_WON"]))
t = E.talk(s, f"{OUT}/br2.ss", keys=["A"] * 8, wait=90, shots=f"{OUT}/brendan_after")
show("BRENDAN, after", t)
t = [x.replace("\n", " ") for x in t]
s = f"{OUT}/br2.ss"
check("BRENDAN's goodbye: MAY's knot given", E.getflag(s, C["FLAG_HOENN_TAG_KNOT"]))
check("BRENDAN left the DOJO", E.getflag(s, C["FLAG_HOENN_HIDE_TAG_DOJO"]))
s = E.go(s, gd, nd, *DOJO[1:], f"{OUT}/dojo_after.ss")
E.steps(s, f"{OUT}/dojo_after_shot.ss", [("wait", 30), ("shot", f"{OUT}/dojo_after.png")])
check("still gone after reloading", E.getflag(s, C["FLAG_HOENN_HIDE_TAG_DOJO"]))

print("FAILURES:", FAIL or "none")
