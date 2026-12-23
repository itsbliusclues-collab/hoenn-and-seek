"""SKY PILLAR's mural can be reached (Dec 23 2026). It was at (21,14), shut in by boulders on
both sides, so the JADE ORB, RAYQUAZA and PANGEA's full POKéDEX were out of reach.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/sky_pillar_mural_run.py
Walks in from the summit's door, reads the mural before KYOGRE and GROUDON are caught, with
only one caught, with both (the ORB), and again afterwards. Fails on a ROM from before the
move. Screenshots in ./mural/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

OUT = "mural"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf", cwd=os.getcwd())
C = resolve("FLAG_HOENN_CAUGHT_KYOGRE", "FLAG_HOENN_CAUGHT_GROUDON", "FLAG_HOENN_GOT_JADE_ORB")
JADE_ORB = item_ids("ITEM_JADE_ORB")["ITEM_JADE_ORB"]
DOOR = (16, 15)
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def read(state, name):
    """Walks two steps left from the door and reads the wall. Returns (the state after, all texts)."""
    at = E.steps(state, f"{OUT}/_{name}_walk.ss", ["LEFT", "LEFT"]) or f"{OUT}/_{name}_walk.ss"
    texts = E.talk(at, f"{OUT}/_{name}.ss", face="UP", presses=10, shots=f"{OUT}/{name}")
    print("==", name, E.where(at))
    for t in texts:
        print("    ", t.replace("\n", " | ")[:200])
    return f"{OUT}/_{name}.ss", " ".join(texts)


def summit(state, name, flags):
    g, m = map_of("SkyPillar_Top")
    return E.go(E.poke(state, f"{OUT}/_{name}_0.ss", flags_on=[C[f] for f in flags]), g, m, *DOOR, f"{OUT}/_{name}_1.ss")


base = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_base.ss")
s, said = read(summit(base, "before", []), "before")
check("the mural can be read from the door's side", "old carving" in said)
check("dull before the titans are caught", "dull green" in said and not E.has_item(s, JADE_ORB))
s, said = read(summit(base, "kyogre", ["FLAG_HOENN_CAUGHT_KYOGRE"]), "kyogre")
check("dull with only KYOGRE caught", "dull green" in said and not E.has_item(s, JADE_ORB))
both = summit(base, "both", ["FLAG_HOENN_CAUGHT_KYOGRE", "FLAG_HOENN_CAUGHT_GROUDON"])
s, said = read(both, "both")
check("both caught: the JADE ORB", E.has_item(s, JADE_ORB) and E.getflag(s, C["FLAG_HOENN_GOT_JADE_ORB"]))
texts = " ".join(E.talk(s, f"{OUT}/_again.ss", face="UP", presses=10, shots=f"{OUT}/again"))
check("the eye is empty afterwards", "empty" in texts)
print("FAILURES:", FAIL or "none")
sys.exit(bool(FAIL))
