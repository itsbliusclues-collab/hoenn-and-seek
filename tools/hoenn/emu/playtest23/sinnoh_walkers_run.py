"""The SINNOH visitors' walking sprites (Dec 23). Run from ~/emu after
tools/hoenn/emu/setup.sh (needs only pt/base.ss):
    python3 .../playtest23/sinnoh_walkers_run.py
Every map object that wears an OBJ_EVENT_GFX_SINNOH_* look: warps next to it,
brings it out whatever the day (clearflag + addobject, run by pointing the
script engine at a few bytes of our own), and checks that the frame it stands
in and its palette are the PNG's. Then it walks in place all four ways for the
pictures. When they show up, and what they say, is sinnoh_*_run.py's job.
Shots in ~/emu/sinnoh_walkers/. About a minute."""
import glob, json, os, re, struct, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import ROOT, Emu, map_of, resolve, spots_next_to

OUT = "sinnoh_walkers"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
# (map, object number, object, others on its tile: a SAILOR steps out for ZOEY, and MAXIE is gone before CHARON comes)
WALKERS = []
for path in sorted(glob.glob(os.path.join(ROOT, "data/maps/*/map.json"))):
    m = json.load(open(path))
    for i, o in enumerate(m.get("object_events") or []):
        if o["graphics_id"].startswith("OBJ_EVENT_GFX_SINNOH_"):
            others = [j + 1 for j, p in enumerate(m["object_events"]) if p is not o and (p["x"], p["y"]) == (o["x"], o["y"])]
            WALKERS.append((m["name"], i + 1, o, others))
FLAGS = resolve(*sorted({o["flag"] for _, _, o, _ in WALKERS}))
MOVES = dict(re.findall(r"#define (MOVEMENT_ACTION_\w+)\s+(0x\w+)",
                        open(os.path.join(ROOT, "include/constants/event_object_movement.h")).read()))
MOVES = {k: int(v, 16) for k, v in MOVES.items()}


def rom(symbol, n):
    with open("pt.gba", "rb") as f:
        f.seek(E.s(symbol) - 0x08000000)
        return f.read(n)


def look(job):
    mapname, local, o, others = job
    who = o["graphics_id"].replace("OBJ_EVENT_GFX_SINNOH_", "")
    name = f"{who}_{mapname}_{local}"
    x, y, _ = spots_next_to(mapname, o["x"], o["y"])[0]
    st = E.warp(E.menu(START, f"{OUT}/{name}_menu.ss"), *map_of(mapname), x, y, f"{OUT}/{name}_go.ss")
    ctx, buf = E.s("sGlobalScriptContext"), E.s("gStringVar4")
    walk = b"".join(bytes([MOVES[f"MOVEMENT_ACTION_WALK_IN_PLACE_NORMAL_{d}"]]) * 4
                    for d in ("DOWN", "UP", "LEFT", "RIGHT")) + bytes([MOVES["MOVEMENT_ACTION_STEP_END"]])
    # The opcodes are data/script_cmd_table.inc's.
    u16 = lambda n: struct.pack("<H", n)
    code = b"\x69"                                                            # lockall
    code += b"".join(b"\x53" + u16(n) for n in others)                        # removeobject
    code += b"\x2a" + u16(FLAGS[o["flag"]]) + b"\x55" + u16(local)            # clearflag, addobject
    code += b"\x4f" + u16(local) + struct.pack("<I", buf + 64) + b"\x51" + u16(0)   # applymovement, waitmovement
    code = (code + b"\x02").ljust(64, b"\x02") + walk                         # end
    cmds = [f"loadstate {st}"] + [f"w8 {buf + i:x} {b}" for i, b in enumerate(code)]
    cmds += [f"w8 {ctx:x} 0", f"w8 {ctx + 1:x} 1", f"w32 {ctx + 8:x} {buf}", f"w8 {E.s('sGlobalScriptContextStatus'):x} 0"]
    for k in range(8):
        cmds += ["wait 32" if k else "wait 24", f"shot {OUT}/{name}_{k}.png"]
    E.run(cmds + ["wait 60", f"savestate {OUT}/{name}.ss"])
    camel = "Sinnoh" + "".join(w.title() for w in who.split("_"))
    vram, pal = (b"".join(struct.pack("<I", w) for w in E.read_words(f"{OUT}/{name}.ss", at, n // 4))
                 for at, n in ((0x06010000, 0x8000), (E.s("gPlttBufferUnfaded") + 0x200, 0x200)))
    size = E.sizes[camel]
    sheet = rom(f"gObjectEventPic_{camel}", 9 * size)
    return name, any(sheet[i:i + size] in vram for i in range(0, 9 * size, size)), rom(f"gObjectEventPal_{camel}", 32)[2:] in pal


info = open(os.path.join(ROOT, "src/data/object_events/hoenn_people_graphics_info.h")).read()
E.sizes = {line.split("gObjectEventGraphicsInfo_")[1].split(" ")[0]: int(line.split(", ")[3])
           for line in info.split("\n") if line.startswith("const struct ObjectEventGraphicsInfo")}
START = E.set_hour(E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss"), f"{OUT}/_2.ss", 12)
FAIL = []
with ThreadPoolExecutor(4) as pool:
    for name, picture, palette in pool.map(look, WALKERS):
        ok = picture and palette
        print(("  OK   " if ok else "  FAIL ") + f"{name} (picture {picture}, palette {palette})")
        FAIL += [] if ok else [name]
print(len(WALKERS), "objects. FAILURES:", FAIL or "none")
