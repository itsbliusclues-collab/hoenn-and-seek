"""H30's ZIGZAGOON (Dec 25, Aidan): it guards the DEVON courier's box in ROUTE 116's west grass.
Run from ~/emu after tools/hoenn/emu/setup.sh:
    python3 .../playtest23/courier_zigzagoon_run.py [OLD.sav]
Nothing is there before the courier asks; then you walk all the way from him (no map load) and
both are out. The scene is played from the box and from the ZIGZAGOON's two free sides, and its path
is checked tile by tile: never through the player, gone off screen at the end. Then a save and
reload halfway, night, and (with OLD.sav) a save made before the change. Screenshots in ~/emu/zig/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve

OUT = "zig"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_COURIER_TOLD", "FLAG_HOENN_COURIER_PACKAGE", "FLAG_HOENN_HIDE_COURIER_BOX")
TOLD, PACKAGE, HIDE = C["FLAG_HOENN_COURIER_TOLD"], C["FLAG_HOENN_COURIER_PACKAGE"], C["FLAG_HOENN_HIDE_COURIER_BOX"]
NO_WILD, NO_TRAINERS, HAS_PHONE = 2405, 2406, 0x1F3  # a call would stop the long walk
R116 = map_of("Route116")
BOX, ZIG = (8, 14), (9, 14)
OBJECTS, OBJECT_SIZE = 16, 0x24
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def tiles(state):
    """Where every active object but the player stands."""
    a = E.s("gObjectEvents")
    out = E.run([f"loadstate {state}"] + [l for i in range(1, OBJECTS)
                                          for l in (f"r8 {a + i * OBJECT_SIZE:x}", f"r32 {a + i * OBJECT_SIZE + 16:x}")])
    v = [int(l.split(": ")[1], 16) for l in out]
    return {((xy & 0xFFFF) - 7, (xy >> 16) - 7) for on, xy in zip(v[::2], v[1::2]) if on & 1}


def ready(state, tag, told=True, package=False):
    on, off = [NO_WILD, NO_TRAINERS], [HAS_PHONE]
    for f, want in ((TOLD, told), (PACKAGE, package)):
        (on if want else off).append(f)
    return E.poke(state, f"{OUT}/{tag}.ss", flags_on=on, flags_off=off)


def scene(state, tag, x, y, face):
    """Stand at (x, y), press A, and follow the ZIGZAGOON until the box is yours."""
    s = E.go(state, *R116, x, y, f"{OUT}/{tag}0.ss")
    check(f"{tag}: box and ZIGZAGOON are out", {BOX, ZIG} <= tiles(s))
    texts = E.talk(s, f"{OUT}/{tag}1.ss", face=face, presses=3, shots=f"{OUT}/{tag}")
    check(f"{tag}: it cries, then the box is described", any("Zig" in t for t in texts) and any("DEVON logo" in t for t in texts))
    # The run: sample its tile every 4 frames, from the last A press on.
    s, a = f"{OUT}/{tag}1.ss", E.s("gObjectEvents")
    slot = next(i for i in range(1, OBJECTS) if tiles_of(s, i) == ZIG)
    lines = [f"loadstate {s}", "press A 4"]
    for k in range(60):
        lines += ["wait 4", f"r8 {a + slot * OBJECT_SIZE:x}", f"r32 {a + slot * OBJECT_SIZE + 16:x}"]
        if k in (8, 14, 20): lines.append(f"shot {OUT}/{tag}_run{k}.png")
    v = [int(l.split(": ")[1], 16) for l in E.run(lines + [f"savestate {OUT}/{tag}2.ss"])]
    path = [((xy & 0xFFFF) - 7, (xy >> 16) - 7) for on, xy in zip(v[::2], v[1::2]) if on & 1]
    steps = [p for i, p in enumerate(path) if i == 0 or p != path[i - 1]]
    print("     path", steps)
    check(f"{tag}: never through the player or the box", not {(x, y), BOX} & set(steps))
    check(f"{tag}: gone, and off screen when it went", len(path) < 60 and steps[-1][0] - x >= 8)
    E.talk(f"{OUT}/{tag}2.ss", f"{OUT}/{tag}3.ss", keys=["B"] * 5)
    s = f"{OUT}/{tag}3.ss"
    check(f"{tag}: box taken, both gone", E.getflag(s, PACKAGE) and E.getflag(s, HIDE) and not {BOX, ZIG} & tiles(s))
    moved = E.steps(s, f"{OUT}/{tag}4.ss", ["DOWN", ("wait", 30), "DOWN", ("wait", 30)])
    check(f"{tag}: the player can walk on", E.where(moved)[1:3] != (x, y))
    back = E.go(s, *R116, 7, 15, f"{OUT}/{tag}5.ss")
    check(f"{tag}: still gone after a map load", not {BOX, ZIG} & tiles(back))


def tiles_of(state, i):
    a = E.s("gObjectEvents") + i * OBJECT_SIZE
    v = [int(l.split(": ")[1], 16) for l in E.run([f"loadstate {state}", f"r8 {a:x}", f"r32 {a + 16:x}"])]
    return ((v[1] & 0xFFFF) - 7, (v[1] >> 16) - 7) if v[0] & 1 else None


base = E.set_hour(E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss"), f"{OUT}/_2.ss", 12)

print("== before he asks, then the walk from him")
s = E.go(ready(base, "a0", told=False), *R116, 7, 14, f"{OUT}/a1.ss")
check("nothing there before he asks", not {BOX, ZIG} & tiles(s))
E.run([f"loadstate {s}", f"shot {OUT}/before.png"])
s = E.go(s, *R116, 44, 12, f"{OUT}/a2.ss")
E.talk(s, f"{OUT}/a3.ss", face="UP", keys=["A"] * 6 + ["B"] * 3)
check("he asked", E.getflag(f"{OUT}/a3.ss", TOLD) and not E.getflag(f"{OUT}/a3.ss", HIDE))
s = E.steps(f"{OUT}/a3.ss", f"{OUT}/a4.ss", [k for c in "L" * 7 + "D" * 3 + "L" * 20 + "D" + "L" * 6
                                              for k in ({"L": "LEFT", "D": "DOWN"}[c], ("wait", 6))])
print("     walked to", E.where(s))
check("both are there when you walk up, with no map load", E.where(s)[1:3] == (11, 16) and {BOX, ZIG} <= tiles(s))
E.run([f"loadstate {s}", f"shot {OUT}/walked.png"])

print("== the scene from every side")
told = ready(base, "told")
scene(told, "box", 7, 14, "RIGHT")
scene(told, "below", 9, 15, "UP")
scene(told, "east", 10, 14, "LEFT")

print("== night")
s = E.go(E.set_hour(told, f"{OUT}/n0.ss", 22), *R116, 7, 14, f"{OUT}/n1.ss")
E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/night.png"])
check("both are out at night too", {BOX, ZIG} <= tiles(s))

print("== save and reload halfway")
s = E.go(told, *R116, 7, 14, f"{OUT}/s0.ss")
sav = f"{OUT}/half.sav"
if os.path.exists(sav): os.remove(sav)
LOAD = ["wait 300", "mash START 6 40", "mash A 3 60", "wait 400", "press B 4", "wait 60"]
E.run([f"load {sav}", f"loadstate {s}", "press B 4", "wait 30", "press START 4", "wait 40"] + ["press DOWN 4", "wait 10"] * 3
      + ["press A 4", "wait 60", "mash A 10 40", "wait 300"])
E.run([f"load {sav}"] + LOAD + [f"shot {OUT}/reloaded.png", f"savestate {OUT}/s1.ss"])
check("still out after the reload", E.where(f"{OUT}/s1.ss")[:3] == ("Route116", 7, 14) and {BOX, ZIG} <= tiles(f"{OUT}/s1.ss"))
scene(f"{OUT}/s1.ss", "reload", 7, 14, "RIGHT")

if len(sys.argv) > 1:
    print("== a save made before the change")
    E.run([f"load {sys.argv[1]}"] + LOAD + [f"savestate {OUT}/o0.ss"])
    print("     loaded in", E.where(f"{OUT}/o0.ss")[0])
    s = E.go(ready(f"{OUT}/o0.ss", "o1", told=False), *R116, 7, 14, f"{OUT}/o2.ss")
    check("old save: nothing before he asks", not {BOX, ZIG} & tiles(s))
    scene(ready(f"{OUT}/o0.ss", "o3"), "old", 7, 14, "RIGHT")
    s = E.go(ready(f"{OUT}/o0.ss", "o4", package=True), *R116, 7, 14, f"{OUT}/o5.ss")
    check("old save with the box already found: nothing there", not {BOX, ZIG} & tiles(s))
print("FAILURES:", FAIL or "none")
