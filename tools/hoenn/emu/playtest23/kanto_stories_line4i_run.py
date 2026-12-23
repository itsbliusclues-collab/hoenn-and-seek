"""2.3 stories, Kanto line 4i: K6 the hidden students.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line4i_run.py
JANINE (ROUTE 15, weekends, after FUCHSIA's GYM) dares you -> five disguised students
(FUCHSIA's garden statue and fisherman, ROUTE 15's sign, tree and boulder): talk, battle,
puff of smoke -> JANINE: TM107. A new week brings them back; finding all five again gives
a SMOKE BALL or a POISON BARB.
Screenshots + log in ~/emu/k4i/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k4i"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["FLAG_HOENN_NINJA_TOLD", "FLAG_HOENN_NINJA_DONE", "FLAG_HOENN_WEEKLY_NINJA_RESET",
         "FLAG_HOENN_WEEKLY_NINJA_PRIZE", "VAR_HOENN_STORY_NINJA", "FLAG_DEFEATED_FUCHSIA_GYM"] + \
        [f"FLAG_HOENN_HIDE_NINJA_{i}" for i in range(1, 6)]
C = resolve(*NAMES)
V = C["VAR_HOENN_STORY_NINJA"]
ITEM_TM107, ITEM_SMOKE_BALL, ITEM_POISON_BARB = 920, 468, 432
SPOTS = [("FuchsiaCity_hns", "Ninja1"), ("FuchsiaCity_hns", "Ninja2"), ("Route15_hns", "Ninja3"),
         ("Route15_hns", "Ninja4"), ("Route15_hns", "Ninja5")]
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
    for k in range(16):
        if k:  # back out of a menu the mashing opened (a party screen or a summary)
            E.run([f"loadstate {cur}"] + ["press B 4", "wait 30"] * 4 + [f"savestate {cur}"])
        bt, still = E.fight(cur, f"{out}.{k}", rounds=rounds, hp=1, guard=True)
        texts += bt
        cur = f"{out}.{k}"
        if not still:
            break
    E.run([f"loadstate {cur}", f"savestate {out}"])
    return texts, still


def hidden(state, n):
    m, _ = SPOTS[n - 1]
    g, num = map_of(m)
    return E.getflag(E.go(state, g, num, 30 if m == "Route15_hns" else 20, 12 if m == "Route15_hns" else 11, f"{OUT}/_h{n}.ss"), C[f"FLAG_HOENN_HIDE_NINJA_{n}"])


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(E.set_battle_style(s, f"{OUT}/_s.ss"), f"{OUT}/_2.ss", 12)
s = E.set_weekday(s, f"{OUT}/_3.ss", "SAT")
s = E.heal(E.poke(s, f"{OUT}/_4.ss", flags_on=[C["FLAG_DEFEATED_FUCHSIA_GYM"]]), f"{OUT}/_5.ss")
check("no students before the dare", hidden(s, 1) and hidden(s, 3))
t = talk_to(E, s, "Route15_hns", "Weekend_JANINE", f"{OUT}/j1.ss", presses=6, shots=f"{OUT}/dare")
show("JANINE's dare", t)
check("told", E.getflag(f"{OUT}/j1.ss", C["FLAG_HOENN_NINJA_TOLD"]))
check("students hiding", not hidden(f"{OUT}/j1.ss", 1) and not hidden(f"{OUT}/j1.ss", 5))
cur = f"{OUT}/j1.ss"
for n, (m, match) in enumerate(SPOTS, 1):
    t = talk_to(E, cur, m, match, f"{OUT}/n{n}a.ss", presses=3, shots=f"{OUT}/ninja{n}")
    show(f"student {n}", t)
    bt, still = win(f"{OUT}/n{n}a.ss", f"{OUT}/n{n}b.ss")
    check(f"beat student {n}", not still)
    t = E.talk(f"{OUT}/n{n}b.ss", f"{OUT}/n{n}c.ss", presses=4, shots=f"{OUT}/found{n}")
    show(f"found {n}", t)
    check(f"found {n} of 5", E.getvar(f"{OUT}/n{n}c.ss", V) == n)
    cur = E.heal(f"{OUT}/n{n}c.ss", f"{OUT}/n{n}h.ss")
check("found ones stay gone", hidden(cur, 1) and hidden(cur, 4))
t = talk_to(E, cur, "Route15_hns", "Weekend_JANINE", f"{OUT}/j2.ss", presses=8, shots=f"{OUT}/tm")
show("JANINE, all five", t)
check("TM107", E.has_item(f"{OUT}/j2.ss", ITEM_TM107) and E.getflag(f"{OUT}/j2.ss", C["FLAG_HOENN_NINJA_DONE"]))
t = talk_to(E, f"{OUT}/j2.ss", "Route15_hns", "Weekend_JANINE", f"{OUT}/j3.ss", presses=3)
# Since K7 she points to her father's study next (KOGA's study, line 5e).
check("then her father's study", any("study" in x for x in t))
# A new week: everyone back in hiding.
wk = E.poke(f"{OUT}/j3.ss", f"{OUT}/w0.ss", flags_off=[C["FLAG_HOENN_WEEKLY_NINJA_RESET"], C["FLAG_HOENN_WEEKLY_NINJA_PRIZE"]])
check("back next week", not hidden(wk, 1) and not hidden(wk, 4))
check("count reset", E.getvar(f"{OUT}/_h4.ss", V) == 0)
# All five again (poked): the weekly prize.
_had = E.has_item(f"{OUT}/_h4.ss", ITEM_SMOKE_BALL), E.has_item(f"{OUT}/_h4.ss", ITEM_POISON_BARB)
again = E.poke(f"{OUT}/_h4.ss", f"{OUT}/w1.ss", vars_={V: 5})
t = talk_to(E, again, "Route15_hns", "Weekend_JANINE", f"{OUT}/w2.ss", presses=6, shots=f"{OUT}/weekly")
show("JANINE, again", t)
check("SMOKE BALL or POISON BARB", E.getflag(f"{OUT}/w2.ss", C["FLAG_HOENN_WEEKLY_NINJA_PRIZE"])
      and any(x in " ".join(t) for x in ("SMOKE BALL", "POISON BARB")))
print("FAILURES:", FAIL or "none")
