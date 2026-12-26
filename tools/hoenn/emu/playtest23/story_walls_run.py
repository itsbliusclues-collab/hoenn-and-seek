"""Emerald walls that only an Emerald scene took down (Dec 25, from a playtest).

Our Hoenn starts after Emerald's story, so a guard or wall that waits for one of its
scenes never moves unless we move it. Two did that: DEVON CORP's stair guard (no
MR. STONE, no DEVON SCOPE, no ROUTE 120 bridge) and AQUA's WAILMER in LILYCOVE (no
sea to ROUTE 124). Earlier tests warped past both, so this one walks:
  - from RUSTBORO's street through DEVON's front door, up two floors, to MR. STONE;
  - from LILYCOVE's sea, on every open row, east onto ROUTE 124.
Fails on a ROM from before Dec 25. Run from ~/emu.
  python3 story_walls_run.py STATE [ROM_NAME]     (STATE: a Hoenn savestate of that ROM)"""
import json, os, sys
from collections import deque
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, ".."), os.path.join(HERE, "..", "..")]
from pt import Emu, ROOT, map_of

start, rom = sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else "pt"
E = Emu(rom + ".gba", rom + ".elf"); os.makedirs("walls", exist_ok=True)
DIRS = {"UP": (0, -1), "DOWN": (0, 1), "LEFT": (-1, 0), "RIGHT": (1, 0)}
fails = 0


def check(ok, what):
    global fails; print(("PASS " if ok else "FAIL ") + what); fails += not ok


def grid(name):
    cwd = os.getcwd(); os.chdir(ROOT)
    import gen_hoenn_followers as F
    m = json.load(open(f"data/maps/{name}/map.json")); g = F.grid(m["layout"]); os.chdir(cwd)
    return m, g


def walk_to(state, name, goal, out):
    """One tile at a time to `goal`, round whoever is in the way. Stops when the map
    changes, or when somebody standing still leaves no way through."""
    m, cells = grid(name); bad = set()
    still = {(o["x"], o["y"]) for o in m["object_events"] if "WANDER" not in o["movement_type"]}
    for _ in range(80):
        here = E.where(state); pos = here[1:3]
        if here[0] != name or pos == goal: break
        back, todo = {pos: None}, deque([pos])
        while todo:
            p = todo.popleft()
            for key, (dx, dy) in DIRS.items():
                q = (p[0] + dx, p[1] + dy)
                if q in back or q not in cells or (q != goal and (cells[q][0] or q in still | bad)): continue
                back[q] = (p, key); todo.append(q)
        if goal not in back: break
        q = goal
        while back[q][0] != pos: q = back[q][0]
        for _try in range(2):  # the first press may only turn the player
            E.steps(state, out, [(back[q][1], 8), ("wait", 60)]); state = out
            if E.where(state)[:3] != (name, *pos): bad = set(); break
        else: bad = {q}
    return state


# Calls and wild battles off: they interrupt a scripted walk (2406 = 0x966).
base = E.poke(start, "walls/base.ss", vars_={0x4021: 250}, flags_off=[0x1F3], flags_on=[2406])

st = E.go(base, *map_of("RustboroCity"), 11, 17, "walls/d0.ss")
st = E.steps(st, "walls/d1.ss", [("UP", 16), ("wait", 120), ("UP", 16), ("wait", 120)])
check(E.where(st)[0] == "RustboroCity_DevonCorp_1F", "in through DEVON's front door")
floors = ["RustboroCity_DevonCorp_%dF" % n for n in (1, 2, 3)]
for i, goal in enumerate([(14, 1), (2, 1), (14, 5)]):
    if E.where(st)[0] != floors[i]: break
    st = walk_to(st, floors[i], goal, f"walls/f{i + 1}.ss")
    E.steps(st, st, [("wait", 90), ("shot", f"walls/devon_{i + 1}_{rom}.png")])
check(E.where(st)[:3] == (floors[2], 14, 5), f"walked up to MR. STONE (at {E.where(st)[:3]})")
if E.where(st)[0] == floors[2]:
    said = E.talk(st, "walls/stone.ss", face="RIGHT", presses=6)
    check(any("DEVON" in t for t in said), f"MR. STONE talks: {said[:1]}")

for y in range(12, 18):
    st = E.go(base, *map_of("LilycoveCity"), 74, y, "walls/l0.ss")
    E.steps(st, "walls/l1.ss", [("RIGHT", 16)] * 5 + [("wait", 60), ("shot", f"walls/lilycove_{y}_{rom}.png")] + [("RIGHT", 16)] * 4 + [("wait", 60)])
    check(E.where("walls/l1.ss")[0] == "Route124", f"LILYCOVE's sea, row {y}: at {E.where('walls/l1.ss')[:3]}")
print("ALL PASS" if not fails else f"{fails} FAILED"); sys.exit(bool(fails))
