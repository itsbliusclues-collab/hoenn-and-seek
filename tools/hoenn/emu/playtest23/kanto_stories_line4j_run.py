"""2.3 stories, Kanto line 4j: K21 the CYCLING ROAD gang.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line4j_run.py
Weekends: the gang's starter in ROUTE 16's gate arms the clock -> riding out onto the road
starts it -> riding into ROUTE 18's gate stops it. Under a minute: DUKE's battle, POWER
WEIGHT. Then a weekly target and prize. The ride itself is skipped: the test warps to the
finish gate (and pokes the start time back for a slow run).
Screenshots + log in ~/emu/k4j/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k4j"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_HIDE_CYCLE_GANG", "FLAG_HOENN_CYCLE_ARMED", "FLAG_HOENN_CYCLE_RUNNING",
            "FLAG_HOENN_CYCLE_DONE", "FLAG_HOENN_WEEKLY_CYCLE_PRIZE", "VAR_HOENN_CYCLE_START",
            "VAR_HOENN_CYCLE_BEST", "FLAG_SYS_CYCLING_ROAD")
ITEM_POWER_WEIGHT = 419
START, FINISH = "Gate_CeladonCity_Route16_hns", "Gate_FuchsiaCity_Route18_hns"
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
        if k:
            E.run([f"loadstate {cur}"] + ["press B 4", "wait 30"] * 4 + [f"savestate {cur}"])
        bt, still = E.fight(cur, f"{out}.{k}", rounds=rounds, hp=1, guard=True)
        texts += bt
        cur = f"{out}.{k}"
        if not still:
            break
    E.run([f"loadstate {cur}", f"savestate {out}"])
    return texts, still


PA = E.s("gPlayerAvatar")


def cross(state, gate, x, key, out, presses=0, shots=None, flags_on=(), flags_off=()):
    """Stand at (x, 5) in a gate on a bike and ride one step onto the trigger column."""
    g, m = map_of(gate)
    s = E.go(state, g, m, x, 5, f"{out}_w.ss")
    s = E.poke(s, f"{out}_p.ss", flags_on=flags_on, flags_off=flags_off)
    E.run([f"loadstate {s}", f"w8 {PA:x} 2", "wait 4", f"savestate {out}_b.ss"])
    E.run([f"loadstate {out}_b.ss", f"press {key} 24", "wait 60", f"savestate {out}_m.ss"])
    return E.talk(f"{out}_m.ss", out, presses=presses, shots=shots) if presses else \
        E.run([f"loadstate {out}_m.ss", "wait 30", f"savestate {out}"])


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(E.set_battle_style(s, f"{OUT}/_s.ss"), f"{OUT}/_2.ss", 12)
wed = E.set_weekday(s, f"{OUT}/_wed.ss", "WED")
g, m = map_of(START)
check("no gang midweek", E.getflag(E.go(wed, g, m, 8, 5, f"{OUT}/_wedg.ss"), C["FLAG_HOENN_HIDE_CYCLE_GANG"]))
s = E.heal(E.set_weekday(s, f"{OUT}/_3.ss", "SAT"), f"{OUT}/_4.ss")
check("gang on SATURDAY", not E.getflag(E.go(s, g, m, 8, 5, f"{OUT}/_satg.ss"), C["FLAG_HOENN_HIDE_CYCLE_GANG"]))
t = talk_to(E, s, FINISH, "CycleDuke", f"{OUT}/d0.ss", presses=4)
check("DUKE won't battle yet", any("beat our time" in x for x in t))
t = talk_to(E, s, START, "CycleStarter", f"{OUT}/a1.ss", presses=5, shots=f"{OUT}/starter")
show("the starter", t)
check("armed", E.getflag(f"{OUT}/a1.ss", C["FLAG_HOENN_CYCLE_ARMED"]))
t = cross(f"{OUT}/a1.ss", START, 7, "LEFT", f"{OUT}/a2.ss", presses=2, shots=f"{OUT}/go")
show("onto the road", t)
check("clock running", E.getflag(f"{OUT}/a2.ss", C["FLAG_HOENN_CYCLE_RUNNING"]) and not E.getflag(f"{OUT}/a2.ss", C["FLAG_HOENN_CYCLE_ARMED"]))
t = cross(f"{OUT}/a2.ss", FINISH, 5, "RIGHT", f"{OUT}/a3.ss", presses=6, shots=f"{OUT}/finish",
          flags_on=[C["FLAG_SYS_CYCLING_ROAD"]])
show("the finish", t)
check("under the time: DUKE", any("DUKE" in x for x in t))
bt, still = win(f"{OUT}/a3.ss", f"{OUT}/a4.ss")
check("beat DUKE", not still)
t = E.talk(f"{OUT}/a4.ss", f"{OUT}/a5.ss", presses=6, shots=f"{OUT}/duke")
show("DUKE, after", t)
check("POWER WEIGHT", E.has_item(f"{OUT}/a5.ss", ITEM_POWER_WEIGHT) and E.getflag(f"{OUT}/a5.ss", C["FLAG_HOENN_CYCLE_DONE"]))
check("a best time", 0 < E.getvar(f"{OUT}/a5.ss", C["VAR_HOENN_CYCLE_BEST"]) <= 600)
# A slow run (start poked 100 s back), then a fast one in a new week for the prize.
nw = E.poke(f"{OUT}/a5.ss", f"{OUT}/b0.ss", flags_off=[C["FLAG_HOENN_WEEKLY_CYCLE_PRIZE"]])
t = talk_to(E, nw, START, "CycleStarter", f"{OUT}/b1.ss", presses=3)
show("the board", t)
check("the board's time", any("This week" in x for x in t) and E.getflag(f"{OUT}/b1.ss", C["FLAG_HOENN_CYCLE_ARMED"]))
cross(f"{OUT}/b1.ss", START, 7, "LEFT", f"{OUT}/b2.ss", presses=2)
st = E.getvar(f"{OUT}/b2.ss", C["VAR_HOENN_CYCLE_START"])
slow = E.poke(f"{OUT}/b2.ss", f"{OUT}/b3.ss", vars_={C["VAR_HOENN_CYCLE_START"]: (st - 100) % 32768})
t = cross(slow, FINISH, 5, "RIGHT", f"{OUT}/b4.ss", presses=4, shots=f"{OUT}/slow", flags_on=[C["FLAG_SYS_CYCLING_ROAD"]])
show("a slow run", t)
# (the "Too slow!" box is already up when the talk starts reading: see slow_1.png)
check("too slow, no prize", not E.getflag(f"{OUT}/b4.ss", C["FLAG_HOENN_WEEKLY_CYCLE_PRIZE"])
      and not E.getflag(f"{OUT}/b4.ss", C["FLAG_HOENN_CYCLE_RUNNING"])
      and E.getvar(f"{OUT}/b4.ss", C["VAR_HOENN_CYCLE_BEST"]) == E.getvar(f"{OUT}/a5.ss", C["VAR_HOENN_CYCLE_BEST"]))
talk_to(E, f"{OUT}/b4.ss", START, "CycleStarter", f"{OUT}/c1.ss", presses=3)
cross(f"{OUT}/c1.ss", START, 7, "LEFT", f"{OUT}/c2.ss", presses=2)
t = cross(f"{OUT}/c2.ss", FINISH, 5, "RIGHT", f"{OUT}/c3.ss", presses=6, shots=f"{OUT}/prize", flags_on=[C["FLAG_SYS_CYCLING_ROAD"]])
show("a fast run", t)
check("weekly prize", E.getflag(f"{OUT}/c3.ss", C["FLAG_HOENN_WEEKLY_CYCLE_PRIZE"]))
print("FAILURES:", FAIL or "none")
