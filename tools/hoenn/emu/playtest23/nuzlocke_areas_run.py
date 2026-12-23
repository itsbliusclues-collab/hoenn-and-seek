#!/usr/bin/env python3
"""NUZLOCKE areas (src/nuzlocke.c): every named place counts as an area of its own, in HOENN and
PANGEA as in JOHTO and KANTO.

Fights real wild battles with the NUZLOCKE on, runs, and checks that
  - the area is used up: a second battle there blocks catching;
  - no other area is: the next route, and KANTO's ROUTE 1, still allow a catch;
  - marking an area changes nothing else in SaveBlock3 (settings, other flags).

Before the fix HOENN had no entries in the area table: many routes shared ROUTE 1's bit, and
others wrote past the table's 16 bytes, into the settings after it.

Run from the harness directory (~/emu) after setup.sh:
    python3 .../playtest23/nuzlocke_areas_run.py
"""
import json, os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, ".."), os.path.join(HERE, "..", "..")]
from pt import Emu, map_id, ROOT
from resolve_consts import resolve

e = Emu("pt.gba", "pt.elf")
D = "nuzlocke_areas"; os.makedirs(D, exist_ok=True)
F = resolve(["FLAG_START_NUZLOCKE", "FLAG_END_NUZLOCKE", "FLAG_SYS_POKEMON_GET", "FLAG_HAS_MATCH_CALL", "FLAG_DISABLE_TRAINERS"])
SETTINGS = 0x10          # SaveBlock3.challengeSettings
NUZLOCKE_BYTE, NUZLOCKE_BIT = SETTINGS + 6, 4  # tx_Challenges_Nuzlocke
AREAS = SETTINGS + 12    # nuzlockeEncounterFlags[16]
SB3_SIZE = 1612
KEY_ITEMS = range(0x494, 0x4E4)  # re-encrypted by every warp and battle
HOENN_AREAS = {e._flag_addr(f, 0, 0)[0] for a, n in ((0x2580, 64), (0x2900, 32)) for f in range(a, a + n)}
fails = []


def check(cond, msg):
    print(("OK   " if cond else "FAIL ") + msg, flush=True)
    if not cond:
        fails.append(msg)


def grass(name):
    """Two grass tiles side by side: (x, y) of the left one, from the map's own data."""
    beh = open(os.path.join(ROOT, "include/constants/metatile_behaviors.h")).read()
    names = re.findall(r"^\s+(MB_\w+)", beh[beh.index("{"):beh.index("}")], re.M)
    want = {names.index("MB_TALL_GRASS")}
    md = json.load(open(f"{ROOT}/data/maps/{name}/map.json"))
    lay = next(l for l in json.load(open(f"{ROOT}/data/layouts/layouts.json"))["layouts"] if l.get("id") == md["layout"])
    prim = 640 if lay.get("layout_version") == "hns" else 512
    meta = open(f"{ROOT}/src/data/tilesets/metatiles.h").read()
    attrs = []
    for k in ("primary_tileset", "secondary_tileset"):
        m = re.search(r"gMetatileAttributes_" + lay[k].replace("gTileset_", "") + r"\[\] = INCBIN_U(16|32)\(\"([^\"]+)\"\)", meta)
        d = open(f"{ROOT}/{m.group(2)}", "rb").read(); n = int(m.group(1)) // 8
        attrs.append(struct.unpack(f"<{len(d) // n}{'H' if n == 2 else 'I'}", d))
    w, h = lay["width"], lay["height"]
    blk = struct.unpack(f"<{w * h}H", open(f"{ROOT}/{lay['blockdata_filepath']}", "rb").read()[:2 * w * h])
    busy = {(o["x"], o["y"]) for o in md.get("object_events", [])}

    def ok(x, y):
        b = blk[y * w + x]; mid = b & 0x3FF
        a = attrs[0][mid] if mid < prim else attrs[1][mid - prim]
        return not (b >> 10) & 3 and (a & 0xFF) in want and (x, y) not in busy
    return next((x, y) for y in range(2, h - 2) for x in range(2, w - 3) if ok(x, y) and ok(x + 1, y))


def sb3(state):
    a = e.ptrs(state)[1]
    return b"".join(struct.pack("<I", w) for w in e.read_words(state, a, SB3_SIZE // 4))


def wild(state, name, out):
    """Warp into `name`'s grass and pace until a wild battle starts."""
    md = json.load(open(f"{ROOT}/data/maps/{name}/map.json"))
    x, y = grass(name)
    s = e.go(state, *map_id(md["id"]), x, y, f"{D}/walk.ss")
    here = f"{D}/{name}.ss"
    os.replace(s, here)
    before = sb3(here)
    for k in range(60):
        e.run([f"loadstate {here}"] + ["press RIGHT 16", "wait 6", "press LEFT 16", "wait 6"] * 6 + ["wait 60", f"savestate {here}"])
        if e.where(here)[3]:
            break
    else:
        sys.exit(f"no wild battle on {name}")
    e.run([f"loadstate {here}", "wait 700", f"screenshot {D}/{name}_{out}.png", f"savestate {here}"])
    blocked = int(e.run([f"loadstate {here}", f"r8 {e.s('NuzlockeIsCaptureBlocked'):x}"])[0].split(": ")[1], 16)
    return here, before, blocked


def run_away(state, out, mapc=None):
    """Run from the battle; with mapc, as if it had been fought on that map."""
    if mapc:
        g, n = map_id(mapc); loc = e.ptrs(state)[0] + 8
        e.run([f"loadstate {state}", f"w8 {loc:x} {g}", f"w8 {loc + 1:x} {n}", f"savestate {state}"])
    for k in range(14):
        e.run([f"loadstate {state}", "press B 4", "wait 60", "press B 4", "wait 60", "press DOWN 4", "wait 10", "press RIGHT 4", "wait 10",
               "press A 4", "wait 240", f"savestate {state}"])
        if not e.where(state)[3]:
            break
    else:
        sys.exit(f"can't run from {state}")
    e.run([f"loadstate {state}", "press B 4", "wait 120", f"savestate {out}"])
    return out


s = e.poke("pt/base.ss", f"{D}/start.ss", flags_on=[F["FLAG_START_NUZLOCKE"], F["FLAG_SYS_POKEMON_GET"], F["FLAG_DISABLE_TRAINERS"]],
           flags_off=[F["FLAG_END_NUZLOCKE"], F["FLAG_HAS_MATCH_CALL"]])
a = e.ptrs(s)[1]
v = int(e.run([f"loadstate {s}", f"r8 {a + NUZLOCKE_BYTE:x}"])[0].split(": ")[1], 16)
e.run([f"loadstate {s}", f"w8 {a + NUZLOCKE_BYTE:x} {v | NUZLOCKE_BIT}"] + [f"w8 {a + AREAS + i:x} 0" for i in range(16)] + ["wait 2", f"savestate {s}"])

ROUTES = sys.argv[1:] or ["Route101", "Route102", "Route103", "PetalburgWoods", "Route117", "Route123", "JaggedPass", "Route1_hns", "Route29_hns"]
for name in ROUTES:
    st, before, blocked = wild(s, name, "first")
    check(not blocked, f"{name}: the first battle there allows a catch")
    s = run_away(st, f"{D}/after.ss")
    after = sb3(s)
    changed = [(i, before[i], after[i]) for i in range(len(before)) if before[i] != after[i] and i >= SETTINGS and i not in KEY_ITEMS]
    areas = [c for c in changed if AREAS <= c[0] < AREAS + 16 or c[0] in HOENN_AREAS]
    others = [c for c in changed if c not in areas and c[0] < 0x32 + 0x200]  # settings, held item, 1.0 flags and vars
    bits = sum(bin(x ^ y).count("1") for _, x, y in areas)
    print(f"     {name} changed SaveBlock3 at", ", ".join(f"+0x{i:X}: {x:02X} to {y:02X}" for i, x, y in changed) or "nothing")
    check(bits == 1 and not others, f"{name}: running uses up one area and touches no setting")
# PANGEA's last area is the last flag; it has no grass to pace in, so say the battle was there.
if not sys.argv[1:]:
    st, before, blocked = wild(s, "Route116", "pangea")
    # A state of its own: warping on from a map that was only poked in doesn't work.
    after = sb3(run_away(st, f"{D}/pangea.ss", "MAP_PANGEA_HEART_HOENN"))
    lit = [f for f in list(range(0x2580, 0x25C0)) + list(range(0x2900, 0x2920)) for b, m in [e._flag_addr(f, 0, 0)] if (after[b] & ~before[b]) & m]
    check(lit == [0x291F], "PANGEA's HEART marks the last area flag: " + ", ".join(hex(f) for f in lit))
st, _, blocked = wild(s, ROUTES[0], "second")
check(blocked, f"{ROUTES[0]}: a second battle there blocks the catch")

print("ALL OK" if not fails else f"{len(fails)} FAILED: " + "; ".join(fails))
sys.exit(bool(fails))
