"""2.3 stories, K11: ROBIN's training on ROUTE 22 (Dec 12).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/robin_training_run.py
From a poked CERULEAN state (VAR_HOENN_STORY_ROBIN 5): ROBIN, DREW and ELLE in front of
the LEAGUE gate; no INDIGO call before the training; three tag battles on three days
(you pick three, ROBIN brings three). Each battle checks ROBIN's lead (PIDGEOTTO 38,
41, then PIDGEOT 44) and that DREW's lead is at ROBIN's level, not yours. Rewards:
2 PP UP, the SHARP BEAK (after the PIDGEOTTO evolves), the MACHO BRACE; once a day;
after the third, the yard is empty and the call comes the next day.
Screenshots + log in ~/emu/robin/."""
import os, sys, re, glob
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import pt
import mon
from pt import Emu, map_of, resolve, grid

OUT = "robin"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_ROBIN", "VAR_HOENN_ROBIN_TRAINED", "FLAG_HOENN_DAILY_ROBIN",
            "FLAG_HOENN_DAILY_ROBIN_TRAIN", "FLAG_HOENN_HIDE_ROBIN_ROUTE22", "FLAG_HAS_MATCH_CALL")
V, T = C["VAR_HOENN_STORY_ROBIN"], C["VAR_HOENN_ROBIN_TRAINED"]
ITEM_PP_UP, ITEM_MACHO_BRACE, ITEM_SHARP_BEAK = 71, 418, 434  # include/constants/items.h
SPECIES_PIDGEOTTO, SPECIES_PIDGEOT = 17, 18
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def free_pair(m, x, y):
    """The two-tile stretch of open ground nearest (x, y), to pace on."""
    g = grid(m)
    best = None
    for py, row in enumerate(g):
        for px in range(len(row) - 1):
            if row[px] == "." and row[px + 1] == ".":
                d = abs(px - x) + abs(py - y)
                if best is None or d < best[0]:
                    best = (d, px, py)
    return best[1], best[2]


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def level(state, slot):
    base = mon.read_mon(E, state, slot)[0]
    w = E.read_words(state, (base + 84) & ~3, 1)[0]
    return (w >> (((base + 84) & 3) * 8)) & 0xFF


def foe(state):
    """DREW's lead (battler 1's species) and his ace's level (the enemy party's third
    Pokemon; a party Pokemon's level at +84 isn't encrypted)."""
    w = E.read_words(state, E.s("gBattleMons") + 136, 1)[0]
    a = E.s("gEnemyParty") + 2 * 100 + 84
    lw = E.read_words(state, a & ~3, 1)[0]
    return w & 0xFFFF, (lw >> ((a & 3) * 8)) & 0xFF


def session(s, n, intro_boxes, lead_species, lead_level):
    """Session n (1-3), starting from state s with the daily flag clear."""
    g, m = map_of("Route22_hns")
    st = E.heal(E.go(s, g, m, 10, 15, f"{OUT}/{n}g.ss"), f"{OUT}/{n}h.ss")
    t = E.talk(st, f"{OUT}/{n}a.ss", face="UP", keys=["A"] * (intro_boxes + 3), wait=100, shots=f"{OUT}/talk{n}")
    show(f"session {n}: ROBIN", t)
    # the half-party menu opens on CANCEL: UP, UP, LEFT to the first Pokemon, then
    # ENTRY on three of them, then CONFIRM (the cursor moves there after the third)
    # (the menu remembers its cursor: from the second session it opens on the first Pokemon)
    pick = (["UP", "UP", "LEFT"] if n == 1 else []) + ["A", "A", "RIGHT", "A", "A", "DOWN", "A", "A", "A"]
    E.talk(f"{OUT}/{n}a.ss", f"{OUT}/{n}b.ss", keys=pick, wait=50)
    E.steps(f"{OUT}/{n}b.ss", f"{OUT}/{n}c.ss", [("A", 4), ("wait", 900), ("shot", f"{OUT}/battle{n}.png")])
    sp, lv = mon.info(E, f"{OUT}/{n}c.ss", 3)["species"], level(f"{OUT}/{n}c.ss", 3)
    fsp, flv = foe(f"{OUT}/{n}c.ss")
    print(f"    ROBIN's lead: species {sp} Lv {lv}; DREW's lead: species {fsp} Lv {flv}")
    check(f"session {n}: ROBIN's lead {lead_species} Lv {lead_level}", sp == lead_species and lv == lead_level)
    check(f"session {n}: DREW's ace at ROBIN's level", flv == lead_level)
    # A few rounds at a time: fight() keeps pressing A after the battle ends, and a
    # long run of it skips ROBIN's boxes (the PIDGEOTTO evolving) before they're read.
    E.fight(f"{OUT}/{n}c.ss", f"{OUT}/{n}d.ss", rounds=16, shots=f"{OUT}/fight{n}", every=4)
    cur, k, still = f"{OUT}/{n}d.ss", 0, True
    while still and k < 60:
        E.unstick_party(cur)
        _, still = E.fight(cur, cur, rounds=2)
        k += 1
    check(f"session {n}: won", not still)
    t = E.talk(cur, f"{OUT}/{n}e.ss", keys=["A"] * 10, wait=90, shots=f"{OUT}/won{n}")
    show(f"session {n}: after", t)
    s = f"{OUT}/{n}e.ss"
    check(f"session {n}: counted", E.getvar(s, T) == n)
    check(f"session {n}: once a day", E.getflag(s, C["FLAG_HOENN_DAILY_ROBIN_TRAIN"]))
    species = [mon.info(E, s, i)["species"] for i in range(6)]
    check(f"session {n}: party back to six", 0 not in species)
    return s, t


base = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
base = E.set_hour(base, f"{OUT}/_2.ss", 12)
OTHER_CALLS = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                      for m in re.findall(r"define (FLAG_HOENN_CALL_\w+)", open(f).read())})
OC = resolve(*OTHER_CALLS)
s = E.poke(base, f"{OUT}/s0.ss", vars_={V: 5, T: 0},
           flags_on=[C["FLAG_HAS_MATCH_CALL"]] + [OC[k] for k in OTHER_CALLS],
           flags_off=[C["FLAG_HOENN_DAILY_ROBIN"], C["FLAG_HOENN_DAILY_ROBIN_TRAIN"]])

# No call before the training: pace on ROUTE 4 first.
g4, m4 = map_of("Route4_hns")
x4, y4 = free_pair("Route4_hns", 20, 10)
w = E.go(s, g4, m4, x4, y4, f"{OUT}/nc0.ss")
t = E.walk_read(w, f"{OUT}/nc1.ss", "RL" * 80, after=10)
check("no INDIGO call before training", not any("INDIGO" in x for x in t) and E.getvar(f"{OUT}/nc1.ss", V) == 5)

g, m = map_of("Route22_hns")
y = E.go(s, g, m, 10, 15, f"{OUT}/y.ss")
check("ROBIN in the yard", not E.getflag(y, C["FLAG_HOENN_HIDE_ROBIN_ROUTE22"]))
E.steps(y, f"{OUT}/y_shot.ss", [("wait", 30), ("shot", f"{OUT}/yard.png")])

s1, t = session(s, 1, 3, SPECIES_PIDGEOTTO, 38)
check("2 PP UP", E.has_item(s1, ITEM_PP_UP))
t = E.talk(E.go(s1, g, m, 10, 15, f"{OUT}/tg.ss"), f"{OUT}/tired.ss", face="UP", keys=["A"] * 3, wait=100)
show("same day", t)
check("tired today", any("worn out" in x for x in t) and E.getvar(f"{OUT}/tired.ss", T) == 1)

s = E.poke(s1, f"{OUT}/d2.ss", flags_off=[C["FLAG_HOENN_DAILY_ROBIN_TRAIN"]])
s2, t = session(s, 2, 1, SPECIES_PIDGEOTTO, 41)
check("PIDGEOTTO evolved", any("evolved" in x for x in t))
check("SHARP BEAK", E.has_item(s2, ITEM_SHARP_BEAK))

s = E.poke(s2, f"{OUT}/d3.ss", flags_off=[C["FLAG_HOENN_DAILY_ROBIN_TRAIN"]])
s3, t = session(s, 3, 1, SPECIES_PIDGEOT, 44)
check("MACHO BRACE", E.has_item(s3, ITEM_MACHO_BRACE))
check("the call waits a day", E.getflag(s3, C["FLAG_HOENN_DAILY_ROBIN"]))
y = E.go(s3, g4, m4, x4, y4, f"{OUT}/y3.ss")
y = E.go(y, g, m, 10, 15, f"{OUT}/y4.ss")
check("the yard is empty after the third", E.getflag(y, C["FLAG_HOENN_HIDE_ROBIN_ROUTE22"]))

# The next day, away from ROUTE 22: the call.
s = E.poke(s3, f"{OUT}/next.ss", flags_off=[C["FLAG_HOENN_DAILY_ROBIN"]])
w = E.go(s, g4, m4, x4, y4, f"{OUT}/c0.ss")
t = []
for _ in range(4):
    t += E.walk_read(w, f"{OUT}/c1.ss", "RL" * 40, shots=f"{OUT}/call", after=10)
    E.steps(f"{OUT}/c1.ss", f"{OUT}/c1.ss", [("A", 4), ("wait", 40)] * 8 + [("B", 4), ("wait", 40)] * 3)
    if any("ROBIN" in x for x in t):
        break
    w = f"{OUT}/c1.ss"
show("the call", t)
check("ROBIN calls from INDIGO", any("INDIGO PLATEAU" in x for x in t))
check("called", E.getvar(f"{OUT}/c1.ss", V) == 6)
print("FAILURES:", FAIL or "none")
