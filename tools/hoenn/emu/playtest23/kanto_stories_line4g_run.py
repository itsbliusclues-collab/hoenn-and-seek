"""2.3 stories, Kanto line 4g: K23 the voice from the sea, K33 the ROUTE 3 rockslide.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line4g_run.py [sea|rockslide|all]
K23: BILL's GRANDPA at night -> the cape's tip: night 1 (a cry), the same night again (wait),
night 2 (a shape), night 3 (the DRAGONITE surfaces) -> GRANDPA: RED CARD; the DRAGONITE is
off the cape at night only.
K33: after PEWTER's GYM the boulders block ROUTE 3 -> FORREST: GEODUDE breaks one, ROCK SMASH
(or BROCK's ONIX) the other -> HARD STONE + WEAKNESS POLICY; gone afterwards.
Screenshots + log in ~/emu/k4g/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k4g"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_DRAGONITE", "FLAG_HOENN_DAILY_DRAGONITE", "FLAG_HOENN_HIDE_SEA_DRAGONITE",
            "FLAG_HOENN_HIDE_ROCKSLIDE", "FLAG_HOENN_ROCKSLIDE_DONE", "FLAG_DEFEATED_PEWTER_GYM")
V = C["VAR_HOENN_STORY_DRAGONITE"]
ITEM_RED_CARD, ITEM_HARD_STONE, ITEM_WEAKNESS_POLICY = 498, 437, 502
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def base():
    s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    return E.set_hour(s, f"{OUT}/_2.ss", 12)


def cape(state, out, presses=6, shots=None):
    g, m = map_of("Route25_hns")
    s = E.go(state, g, m, 102, 23, f"{OUT}/_cape.ss")
    return E.talk(s, out, face="RIGHT", presses=presses, shots=shots)


def sea():
    s = base()
    t = talk_to(E, s, "Route25_BillsHouse_hns", "HintNpc29", f"{OUT}/s0.ss", presses=4)
    check("GRANDPA by day: his own lines", E.getvar(f"{OUT}/s0.ss", V) == 0)
    night = E.set_hour(s, f"{OUT}/n.ss", 22)
    t = talk_to(E, night, "Route25_BillsHouse_hns", "HintNpc29", f"{OUT}/s1.ss", presses=10, shots=f"{OUT}/gramps")
    show("GRANDPA at night", t)
    check("told", E.getvar(f"{OUT}/s1.ss", V) == 1)
    t = cape(f"{OUT}/s1.ss", f"{OUT}/s2.ss", shots=f"{OUT}/night1")
    show("night 1", t)
    check("night 1", E.getvar(f"{OUT}/s2.ss", V) == 2)
    t = cape(f"{OUT}/s2.ss", f"{OUT}/s2b.ss", presses=2)
    check("one step a night", any("tomorrow night" in x for x in t) and E.getvar(f"{OUT}/s2b.ss", V) == 2)
    st = E.poke(f"{OUT}/s2.ss", f"{OUT}/s3p.ss", flags_off=[C["FLAG_HOENN_DAILY_DRAGONITE"]])
    t = cape(st, f"{OUT}/s3.ss")
    show("night 2", t)
    check("night 2", E.getvar(f"{OUT}/s3.ss", V) == 3)
    st = E.poke(f"{OUT}/s3.ss", f"{OUT}/s4p.ss", flags_off=[C["FLAG_HOENN_DAILY_DRAGONITE"]])
    t = cape(st, f"{OUT}/s4.ss", presses=8, shots=f"{OUT}/night3")
    show("night 3", t)
    check("surfaced", E.getvar(f"{OUT}/s4.ss", V) == 4 and any("DRAGONITE surfaced" in x for x in t))
    t = talk_to(E, f"{OUT}/s4.ss", "Route25_BillsHouse_hns", "HintNpc29", f"{OUT}/s5.ss", presses=8, shots=f"{OUT}/gramps_card")
    show("GRANDPA, after", t)
    check("RED CARD", E.has_item(f"{OUT}/s5.ss", ITEM_RED_CARD) and E.getvar(f"{OUT}/s5.ss", V) == 5)
    g, m = map_of("Route25_hns")
    check("DRAGONITE at night", not E.getflag(E.go(f"{OUT}/s5.ss", g, m, 102, 23, f"{OUT}/s6.ss"), C["FLAG_HOENN_HIDE_SEA_DRAGONITE"]))
    check("not by day", E.getflag(E.go(E.set_hour(f"{OUT}/s5.ss", f"{OUT}/s7.ss", 12), g, m, 102, 23, f"{OUT}/s8.ss"), C["FLAG_HOENN_HIDE_SEA_DRAGONITE"]))


def rockslide():
    s = base()
    g, m = map_of("Route3_hns")
    pre = E.poke(s, f"{OUT}/r0.ss", flags_off=[C["FLAG_DEFEATED_PEWTER_GYM"]])
    check("no rockslide before PEWTER's GYM", E.getflag(E.go(pre, g, m, 71, 11, f"{OUT}/r0g.ss"), C["FLAG_HOENN_HIDE_ROCKSLIDE"]))
    s = E.poke(s, f"{OUT}/r1.ss", flags_on=[C["FLAG_DEFEATED_PEWTER_GYM"]])
    check("rockslide", not E.getflag(E.go(s, g, m, 71, 11, f"{OUT}/r1g.ss"), C["FLAG_HOENN_HIDE_ROCKSLIDE"]))
    t = talk_to(E, s, "Route3_hns", "HoennSeek_EventScript_Rockslide", f"{OUT}/r2.ss", presses=12, shots=f"{OUT}/rockslide")
    show("the brothers", t)
    check("cleared", E.getflag(f"{OUT}/r2.ss", C["FLAG_HOENN_ROCKSLIDE_DONE"]))
    check("HARD STONE + WEAKNESS POLICY", E.has_item(f"{OUT}/r2.ss", ITEM_HARD_STONE) and E.has_item(f"{OUT}/r2.ss", ITEM_WEAKNESS_POLICY))
    check("gone afterwards", E.getflag(E.go(f"{OUT}/r2.ss", g, m, 71, 11, f"{OUT}/r3.ss"), C["FLAG_HOENN_HIDE_ROCKSLIDE"]))
    s4 = E.go(f"{OUT}/r2.ss", g, m, 71, 9, f"{OUT}/r4.ss")
    s5 = E.walk(s4, f"{OUT}/r5.ss", "UU")
    check("the road's open", E.where(s5)[1:3] == (71, 7))


which = sys.argv[1] if len(sys.argv) > 1 else "all"
for name, fn in (("sea", sea), ("rockslide", rockslide)):
    if which in (name, "all"):
        fn()
print("FAILURES:", FAIL or "none")
