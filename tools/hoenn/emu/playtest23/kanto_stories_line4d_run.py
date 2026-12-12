"""2.3 stories, Kanto line 4d: K11 a kid from PALLET.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line4d_run.py
ROBIN by OAK's lab -> YES -> ROUTE 1: the PIDGEY catch -> VIRIDIAN battle (1) -> PEWTER's
GYM door (2) -> CERULEAN (3): POWER ANKLET -> no call in CERULEAN; the next day, the
INDIGO PLATEAU call on ROUTE 4 -> ROUTE 1 with the PIDGEOT: RARE CANDY.
Each battle starts from a poked state (the story var), so one auto-battle can't decide
the rest. Screenshots + log in ~/emu/k4d/."""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import pt
from pt import Emu, map_of, resolve, talk_to, grid

OUT = "k4d"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_ROBIN", "FLAG_HOENN_DAILY_ROBIN", "FLAG_HOENN_HIDE_ROBIN_PALLET",
            "FLAG_HOENN_HIDE_ROBIN_ROUTE1", "FLAG_HOENN_HIDE_ROBIN_VIRIDIAN", "FLAG_HOENN_HIDE_ROBIN_PEWTER",
            "FLAG_HOENN_HIDE_ROBIN_CERULEAN", "FLAG_HOENN_HIDE_ROBIN_PIDGEOT", "FLAG_HAS_MATCH_CALL")
V = C["VAR_HOENN_STORY_ROBIN"]
ITEM_RARE_CANDY, ITEM_POWER_ANKLET = 102, 424  # include/constants/items.h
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


def battle(s, map_name, script, n, tag):
    """ROBIN's battle `n` (state n+1 after it) from a poked state."""
    st = E.heal(E.poke(s, f"{OUT}/{tag}p.ss", vars_={V: n}), f"{OUT}/{tag}h.ss")
    t = talk_to(E, st, map_name, script, f"{OUT}/{tag}a.ss", presses=6, shots=f"{OUT}/{tag}")
    show(f"{tag}: ROBIN", t)
    bt, still = win(f"{OUT}/{tag}a.ss", f"{OUT}/{tag}b.ss")
    check(f"{tag}: battled ROBIN", any("ROBIN" in x for x in bt) and not still)
    t = E.talk(f"{OUT}/{tag}b.ss", f"{OUT}/{tag}c.ss", presses=8, shots=f"{OUT}/{tag}_after")
    show(f"{tag}: after", t)
    check(f"{tag}: story moves on", E.getvar(f"{OUT}/{tag}c.ss", V) == n + 1)
    return f"{OUT}/{tag}c.ss", t


def free_pair(m, x, y):
    g = grid(m)
    best = None
    for py, row in enumerate(g):
        for px in range(len(row) - 1):
            if row[px] == "." and row[px + 1] == ".":
                d = abs(px - x) + abs(py - y)
                if best is None or d < best[0]:
                    best = (d, px, py)
    return best[1], best[2]


def pace(s, m, name, near, rounds=4):
    """Pace on map m (about 80 steps a round) until ROBIN calls."""
    x, y = free_pair(m, *near)
    g, n = map_of(m)
    w = E.go(s, g, n, x, y, f"{OUT}/_p.ss")
    out = f"{OUT}/{name}.ss"
    t = []
    for _ in range(rounds):
        t += E.walk_read(w, out, "RL" * 40, shots=f"{OUT}/{name}", after=10)
        E.steps(out, out, [("A", 4), ("wait", 40)] * 8 + [("B", 4), ("wait", 40)] * 3)
        if any("ROBIN" in x_ for x_ in t):
            break
        w = out
    show(name, t)
    return out, t


def story():
    s = E.set_battle_style(base(), f"{OUT}/s0.ss")
    g, m = map_of("PalletTown_hns")
    check("ROBIN by the lab", not E.getflag(E.go(s, g, m, 13, 16, f"{OUT}/s0g.ss"), C["FLAG_HOENN_HIDE_ROBIN_PALLET"]))
    t = talk_to(E, s, "PalletTown_hns", "RobinPallet", f"{OUT}/s1.ss", presses=8, shots=f"{OUT}/pallet")
    show("PALLET", t)
    check("met", E.getvar(f"{OUT}/s1.ss", V) == 1)
    check("asks you to watch on ROUTE 1", any("ROUTE 1" in x for x in t))
    t = talk_to(E, f"{OUT}/s1.ss", "Route1_hns", "RobinRoute1", f"{OUT}/s2.ss", presses=14, shots=f"{OUT}/route1")
    show("ROUTE 1", t)
    check("caught the PIDGEY", any("PIDGEY was caught" in x for x in t))
    check("caught", E.getvar(f"{OUT}/s2.ss", V) == 2)
    s3, t = battle(f"{OUT}/s2.ss", "ViridianCity_hns", "RobinViridian", 2, "viridian")
    s4, t = battle(s3, "PewterCity_hns", "RobinPewter", 3, "pewter")
    s5, t = battle(s4, "CeruleanCity_hns", "RobinCerulean", 4, "cerulean")
    check("POWER ANKLET", E.has_item(s5, ITEM_POWER_ANKLET))
    check("waits a day", E.getflag(s5, C["FLAG_HOENN_DAILY_ROBIN"]))
    return s5


# "call" reuses the last run's CERULEAN state (k4d/ceruleanc.ss).
s5 = f"{OUT}/ceruleanc.ss" if len(sys.argv) > 1 and sys.argv[1] == "call" else story()
# The next day (the daily flag cleared), away from CERULEAN: the call.
# (the base save has no POKéGEAR phone yet: FLAG_HAS_MATCH_CALL is poked on)
# Every other event call's done flag is poked on too, so the calls the base save
# still owes (ELM's, the badge calls...) don't ring first. The call waits for the three
# training sessions on ROUTE 22 (robin_training_run.py plays those): poked done here.
import re, glob
OTHER_CALLS = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                      for m in re.findall(r"define (FLAG_HOENN_CALL_\w+)", open(f).read())})
OC = resolve(*OTHER_CALLS)
s6 = E.poke(s5, f"{OUT}/s6.ss", flags_on=[C["FLAG_HAS_MATCH_CALL"]] + [OC[k] for k in OTHER_CALLS],
            flags_off=[C["FLAG_HOENN_DAILY_ROBIN"]], vars_={resolve("VAR_HOENN_ROBIN_TRAINED")["VAR_HOENN_ROBIN_TRAINED"]: 3})
s7, t = pace(s6, "Route4_hns", "call", (20, 10))
check("ROBIN calls from INDIGO", any("INDIGO PLATEAU" in x for x in t))
check("called", E.getvar(s7, V) == 6)

g, m = map_of("Route1_hns")
s8 = E.go(s7, g, m, 16, 32, f"{OUT}/s8.ss")
check("back on ROUTE 1 with the PIDGEOT", not E.getflag(s8, C["FLAG_HOENN_HIDE_ROBIN_PIDGEOT"]))
t = talk_to(E, s7, "Route1_hns", "RobinHome", f"{OUT}/s9.ss", presses=10, shots=f"{OUT}/home")
show("ROUTE 1, the end", t)
check("RARE CANDY", E.has_item(f"{OUT}/s9.ss", ITEM_RARE_CANDY) and E.getvar(f"{OUT}/s9.ss", V) == 7)
print("FAILURES:", FAIL or "none")
