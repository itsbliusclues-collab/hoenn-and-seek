"""Dec 13 (check_stacking.py): the two triggers taken out from under objects that never
move leave their scenes working. ROUTE 46's meadow: the first-sight line still fires on
the row (from (5,12) and (6,12) up; (3,11) is under a tree). ROUTE 6: the leaf pile still drops you into the hideout from
(40,27) and (41,26). Run from ~/emu with TZ set."""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from pt import Emu, resolve, map_of
E = Emu("pt.gba", "pt.elf"); os.makedirs("stk", exist_ok=True)
C = resolve("FLAG_HOENN_CHIKORITA_SCENE", "VAR_HOENN_SQUIRTLE_STATE", "FLAG_HOENN_SQUIRTLE_DONE",
            "FLAG_HAS_MATCH_CALL")
s = E.start_clock(E.menu("pt/base.ss", "stk/_0.ss"), "stk/_1.ss"); s = E.set_hour(s, "stk/_2.ss", 8)
s = E.poke(s, "stk/b.ss", flags_on=[2406],  # FLAG_DISABLE_TRAINERS: ROUTE 6's ALLAN would stop the walk
           flags_off=[C["FLAG_HOENN_CHIKORITA_SCENE"], C["FLAG_HOENN_SQUIRTLE_DONE"], C["FLAG_HAS_MATCH_CALL"]],
           vars_={C["VAR_HOENN_SQUIRTLE_STATE"]: 0})
fails = 0
def check(ok, what):
    global fails; print(("PASS " if ok else "FAIL ") + what); fails += 0 if ok else 1

g, n = map_of("Route46_Meadow_hoenn")
for x in (5, 6):
    w = E.go(s, g, n, x, 12, f"stk/m{x}.ss")
    t = E.walk_read(w, f"stk/mt{x}.ss", "U", after=60)
    check(E.getflag(f"stk/mt{x}.ss", C["FLAG_HOENN_CHIKORITA_SCENE"]), f"meadow: first sight fires from ({x},11)")

g, n = map_of("Route6_hns")
hg, hn = map_of("Route6_Hideout_hoenn")
for (x, y, d) in ((40, 28, "U"), (42, 26, "L")):
    w = E.go(s, g, n, x, y, f"stk/r{x}{y}.ss")
    E.walk_read(w, f"stk/rt{x}{y}.ss", d, after=10)
    E.steps(f"stk/rt{x}{y}.ss", f"stk/rd{x}{y}.ss", [("A", 4), ("wait", 60)] * 12 + [("wait", 400)])
    where = E.where(f"stk/rd{x}{y}.ss")
    check("Hideout" in str(where), f"ROUTE 6: the pile drops you from ({x},{y}) {d} -> {where}")
print("FAILURES", fails)
