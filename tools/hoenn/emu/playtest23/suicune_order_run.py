"""SUICUNE's last meetings, in either order (Dec 23 2026). It can only be caught at the end of
ROUTE 25, once you've seen it on ROUTE 14 and MISTY is back from the cape
(VAR_CERULEAN_CITY_STATE 3). Two scripts lead there: MISTY's, when ROUTE 14 came first, and
ROUTE 14's own, when MISTY did. Reading only the first looks like a bug; this plays both.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/suicune_order_run.py
Screenshots in ./suicune/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve

OUT = "suicune"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf", cwd=os.getcwd())
C = resolve("VAR_SUICUNE_ENCOUNTERS", "VAR_CERULEAN_CITY_STATE", "FLAG_HIDE_ROUTE14_SUICUNE", "FLAG_HIDE_ROUTE14_EUSINE",
            "FLAG_HIDE_ROUTE25_SUICUNE", "FLAG_HIDE_ROUTE25_EUSINE", "FLAG_HIDE_ROUTE25_MISTY", "FLAG_HIDE_CERULEAN_GYM_TRAINERS",
            "FLAG_DEFEATED_CERULEAN_GYM", "FLAG_BADGE10_GET", "FLAG_HAS_MATCH_CALL", "FLAG_DISABLE_TRAINERS")
SEEN, TOWN = C["VAR_SUICUNE_ENCOUNTERS"], C["VAR_CERULEAN_CITY_STATE"]
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def scene(state, name, map_name, x, y, step):
    """Lands beside a trigger, steps onto it and reads the scene to its end."""
    at = E.go(state, *map_of(map_name), x, y, f"{OUT}/_{name}_0.ss")
    at = E.steps(at, f"{OUT}/_{name}_1.ss", [step, ("wait", 10)]) or f"{OUT}/_{name}_1.ss"
    texts = E.talk(at, f"{OUT}/_{name}.ss", face=None, keys=["A"] * 24, wait=120, shots=f"{OUT}/{name}")
    E.steps(f"{OUT}/_{name}.ss", f"{OUT}/_{name}.ss", [("wait", 400)])  # EUSINE walks off before the script saves how far you are
    print("==", name, E.where(f"{OUT}/_{name}.ss"))
    for t in texts:
        print("    ", t.replace("\n", " | ")[:140])
    return f"{OUT}/_{name}.ss", " ".join(texts)


def cape(state, name):
    """The end of ROUTE 25: SUICUNE is there, waits, and battles when you talk to it."""
    check(f"{name}: SUICUNE's shown on ROUTE 25", E.getvar(state, SEEN) == 6 and not E.getflag(state, C["FLAG_HIDE_ROUTE25_SUICUNE"]))
    s, said = scene(state, f"{name}_cape", "Route25_hns", 98, 17, "UP")
    check(f"{name}: the cape scene plays", "worthy trainer" in said and E.getvar(s, SEEN) == 7)
    E.steps(s, f"{OUT}/_{name}_battle.ss", ["UP", ("A", 4), ("wait", 900), ("shot", f"{OUT}/{name}_battle.png")])
    check(f"{name}: SUICUNE battles", E.where(s)[0] == "Route25_hns" and E.where(f"{OUT}/_{name}_battle.ss")[3])


base = E.set_hour(E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss"), f"{OUT}/_2.ss", 12)
base = E.poke(base, f"{OUT}/_base.ss", vars_={SEEN: 4},
              flags_on=[C[f] for f in ("FLAG_HIDE_ROUTE14_EUSINE", "FLAG_HIDE_ROUTE25_SUICUNE", "FLAG_HIDE_ROUTE25_EUSINE", "FLAG_HIDE_ROUTE25_MISTY", "FLAG_DISABLE_TRAINERS")],
              flags_off=[C["FLAG_HIDE_ROUTE14_SUICUNE"], C["FLAG_HAS_MATCH_CALL"]])

# MISTY first: she's beaten before you ever walk down ROUTE 14.
misty = E.poke(base, f"{OUT}/_misty.ss", vars_={TOWN: 3}, flags_off=[C["FLAG_HIDE_CERULEAN_GYM_TRAINERS"]],
               flags_on=[C["FLAG_DEFEATED_CERULEAN_GYM"], C["FLAG_BADGE10_GET"]])
s, _ = scene(misty, "misty_first", "Route14_hns", 17, 43, "DOWN")
cape(s, "misty_first")

# ROUTE 14 first, while MISTY is still away: nothing on the cape until she's been beaten.
s, _ = scene(E.poke(base, f"{OUT}/_away.ss", vars_={TOWN: 0}, flags_on=[C["FLAG_HIDE_CERULEAN_GYM_TRAINERS"]]), "route14_first", "Route14_hns", 17, 43, "DOWN")
check("route14_first: SUICUNE waits for MISTY", E.getvar(s, SEEN) == 5 and E.getflag(s, C["FLAG_HIDE_ROUTE25_SUICUNE"]))
s = E.poke(s, f"{OUT}/_back.ss", vars_={TOWN: 3}, flags_off=[C["FLAG_HIDE_CERULEAN_GYM_TRAINERS"], C["FLAG_DEFEATED_CERULEAN_GYM"], C["FLAG_BADGE10_GET"]])
cur = f"{OUT}/_beaten.ss"
E.talk(E.go(E.set_weekday(E.heal(s, f"{OUT}/_healed.ss"), f"{OUT}/_tue.ss", "TUE"), *map_of("CeruleanCity_Gym_hns"), 7, 7, cur), cur, face="UP", keys=["A"] * 16)
for _ in range(20):  # her talk, until the battle has begun
    if E.where(cur)[3]:
        break
    E.talk(cur, cur, keys=["A"] * 2)
E.talk(cur, cur, keys=["B"] * 6)
for _ in range(15):  # her whole team, one HP each. SWIFT for the lead's WATER moves, which VAPOREON would drink
    E.run([f"loadstate {cur}"] + [f"w16 {E.s('gBattleMons') + 12 + 2 * m:x} 129" for m in range(4)] + [f"savestate {cur}"])
    _, fighting = E.fight(cur, cur, rounds=30, hp=1, guard=True)
    if not fighting:
        break
    E.talk(cur, cur, keys=["B"] * 6)  # no to "Will you switch your Pokémon?", which A would get stuck in
E.talk(cur, cur, keys=["B"] * 30)
won = not fighting
check("route14_first: MISTY's beaten in her GYM", won and E.getflag(f"{OUT}/_beaten.ss", C["FLAG_DEFEATED_CERULEAN_GYM"]))
cape(f"{OUT}/_beaten.ss", "route14_first")
print("FAILURES:", FAIL or "none")
sys.exit(bool(FAIL))
