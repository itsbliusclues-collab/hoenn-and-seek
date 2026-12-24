"""Sinnoh visitors, part S1 (Dec 20; hoenn-docs/sinnoh-cameos-plan.md).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Checks, for each of the five JOHTO visitors: out on one of their days and hours,
gone on a day off; the first talk (MET set) and a second talk before the JOHTO
title (no battle); then, with the title, the challenge, a win, the gift, and the
"battled this week" line. MAYLENE also checks NO and a second week's rematch.
Screenshots + log in ~/emu/sinnoh_s1/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
from pt import Emu, map_of, resolve, spots_next_to
from hoenn_items import item_ids

OUT = "sinnoh_s1"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
# name, map, (x, y) of the visitor, a day + hour they're out, a day they're not, gift
V = [
    ("MAYLENE", "CianwoodCity_hns", (16, 33), ("MON", 9), "SUN", "ITEM_FOCUS_SASH"),
    ("WAKE", "LakeOfRage_hns", (49, 32), ("SAT", 12), "MON", "ITEM_CHOICE_BAND"),
    ("FANTINA", "EcruteakCity_DanceTeacher_hoenn", (6, 3), ("THU", 22), "MON", "ITEM_DUSK_STONE"),
    ("CANDICE", "Mahoganytown_hns", (19, 13), ("SUN", 12), "MON", "ITEM_ICY_ROCK"),
    ("AARON", "NationalPark_Normal_hns", (28, 26), ("TUE", 9), "MON", "ITEM_BRIGHT_POWDER"),
]
NAMES = ["FLAG_SYS_GAME_CLEAR", "FLAG_HAS_MATCH_CALL", "HOENN_VISITOR_WEEKLY_FLAGS"]
for v in V:
    NAMES += [f"FLAG_HOENN_{k}_VISITOR_{v[0]}" for k in ("HIDE", "MET", "BEAT")]
C = resolve(*NAMES)
ITEMS = item_ids(*[v[5] for v in V])
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print("== " + step)
    for t in texts:
        print("     " + t.replace("\n", " | ")[:220])


def settle(state, name):
    out = f"{OUT}/{name}_settled.ss"
    E.run([f"loadstate {state}"] + ["press B 4", "wait 40"] * 10 + [f"savestate {out}"])
    return out


def visit(state, v, name):
    g, n = map_of(v[1])
    sx, sy, face = [s for s in spots_next_to(v[1], *v[2]) if s[2] != "LEFT" or v[0] != "MAYLENE"][0]
    st = E.go(state, g, n, sx, sy, f"{OUT}/{name}_go.ss")
    return st, face


def talk(st, face, name, presses=8, keys=None):
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, wait=100, shots=f"{OUT}/{name}", keys=keys)
    show(name, t)
    return settle(out, name), t


def win(state, name):
    bm, ep = E.s("gBattleMons"), E.s("gEnemyParty")
    cmds = [f"loadstate {state}", "wait 700"] + [f"w16 {ep + 100 * i + 86:x} 0" for i in range(1, 6)]
    cmds += [f"w16 {bm + 136 + 42:x} 1"]  # once: a foe knocked out and set back to 1 HP hangs the battle
    for _ in range(120):
        cmds += [f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    cmds += [f"savestate {OUT}/{name}.ss", f"shot {OUT}/{name}.png"]
    E.run(cmds)
    return f"{OUT}/{name}.ss"


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/_2.ss", flags_off=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_SYS_GAME_CLEAR"]])
s = E.set_battle_style(s, f"{OUT}/_3.ss")
base = s

for i, v in enumerate(V):
    nm = v[0].lower()
    off = E.set_weekday(base, f"{OUT}/{nm}_off_day.ss", v[4])
    off = E.set_hour(off, f"{OUT}/{nm}_off_h.ss", v[3][1])
    o, _ = visit(off, v, f"{nm}_off")
    check(f"{v[0]} isn't out on {v[4]}", E.getflag(o, C[f"FLAG_HOENN_HIDE_VISITOR_{v[0]}"]))

    on = E.set_weekday(base, f"{OUT}/{nm}_on_day.ss", v[3][0])
    on = E.set_hour(on, f"{OUT}/{nm}_on_h.ss", v[3][1])
    st, face = visit(on, v, f"{nm}_on")
    check(f"{v[0]} is out on {v[3][0]} at {v[3][1]}", not E.getflag(st, C[f"FLAG_HOENN_HIDE_VISITOR_{v[0]}"]))
    E.run([f"loadstate {st}", f"shot {OUT}/{nm}_scene.png"])
    a, t = talk(st, face, f"{nm}_first")
    check(f"{v[0]}: first talk sets MET", E.getflag(a, C[f"FLAG_HOENN_MET_VISITOR_{v[0]}"]))
    a, t = talk(a, face, f"{nm}_again", presses=4)
    check(f"{v[0]}: no battle before the JOHTO title", not E.getflag(a, C[f"FLAG_HOENN_BEAT_VISITOR_{v[0]}"]))

    champ = E.poke(a, f"{OUT}/{nm}_champ.ss", flags_on=[C["FLAG_SYS_GAME_CLEAR"]])
    if v[0] == "MAYLENE":
        t = E.talk(champ, f"{OUT}/{nm}_no.ss", face=face, presses=1, wait=100,
                   keys=["A", "A", "DOWN", "A", "A", "A"], shots=f"{OUT}/{nm}_no")
        show(f"{nm}_no", t)
        no = settle(f"{OUT}/{nm}_no.ss", f"{nm}_no")
        check("MAYLENE: NO leaves the week open", not E.getflag(no, C["HOENN_VISITOR_WEEKLY_FLAGS"] + i))
    t = E.talk(champ, f"{OUT}/{nm}_yes.ss", face=face, presses=6, wait=100, shots=f"{OUT}/{nm}_yes")
    show(f"{nm}_yes", t)
    w = win(f"{OUT}/{nm}_yes.ss", f"{nm}_won")
    t = E.talk(w, f"{OUT}/{nm}_after.ss", presses=18, wait=100, shots=f"{OUT}/{nm}_after")
    show(f"{nm}_after", t)
    w = settle(f"{OUT}/{nm}_after.ss", f"{nm}_after")
    check(f"{v[0]}: beaten (BEAT + this week's flag)", E.getflag(w, C[f"FLAG_HOENN_BEAT_VISITOR_{v[0]}"])
          and E.getflag(w, C["HOENN_VISITOR_WEEKLY_FLAGS"] + i))
    check(f"{v[0]}: gift {v[5]} in the BAG", E.has_item(w, ITEMS[v[5]]))
    d, t = talk(w, face, f"{nm}_done", presses=4)
    check(f"{v[0]}: battled-this-week line, no battle", not E.getflag(d, C["FLAG_HOENN_HIDE_VISITOR_" + v[0]]))

    if v[0] == "MAYLENE":  # next week: a rematch, no second gift
        nw = E.next_week(d, f"{OUT}/{nm}_nw.ss")
        # each clock poke takes effect on the next map load, so warp between them
        nw, _ = visit(nw, v, f"{nm}_nw_go")
        nw = E.set_weekday(nw, f"{OUT}/{nm}_nw_d.ss", v[3][0])
        st2, face = visit(nw, v, f"{nm}_nw_on")
        st2 = E.set_hour(st2, f"{OUT}/{nm}_nw_h.ss", v[3][1])
        st2, face = visit(st2, v, f"{nm}_nw_on2")
        check("MAYLENE: next week's flag cleared", not E.getflag(st2, C["HOENN_VISITOR_WEEKLY_FLAGS"] + i))
        t = E.talk(st2, f"{OUT}/{nm}_re.ss", face=face, presses=4, wait=100, shots=f"{OUT}/{nm}_re")
        show(f"{nm}_re", t)
        w2 = win(f"{OUT}/{nm}_re.ss", f"{nm}_re_won")
        t = E.talk(w2, f"{OUT}/{nm}_re_after.ss", presses=18, wait=100, shots=f"{OUT}/{nm}_re_after")
        show(f"{nm}_re_after", t)
        w2 = settle(f"{OUT}/{nm}_re_after.ss", f"{nm}_re_after")
        check("MAYLENE: rematch won sets this week's flag again", E.getflag(w2, C["HOENN_VISITOR_WEEKLY_FLAGS"] + i))

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
