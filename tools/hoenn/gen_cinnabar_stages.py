#!/usr/bin/env python3
"""Hoenn & Seek 2.3 (K4, bricks for CINNABAR): the island's four rebuild stages.

    gen_cinnabar_stages.py [--png OUT_DIR]

Writes src/data/hoenn_cinnabar_stages.h: for each stage, the blocks that change on
CINNABAR (x, y, full block value: metatile, collision and elevation), copied from
tiles HnS already has (Brock approved the mockup, Dec 12):
  1 the crew's camp: the beach boulders cleared
  2 the pier: VERMILION port's dock tiles, south of the beach (the boat lands here)
  3 a house: ROUTE 2's blue-roof house on the north plateau (door at 33,21)
  4 the MART: VIRIDIAN's MART in the south grass, next to the POKéMON CENTER (door at 41,30)
Stages add up (stage 3 shows 1-3). HoennCinnabarStages (src/hoenn_stories.c) applies
them on map load. Every stage is walked (check_reach.py's rules, from the POKéMON CENTER's
door): nothing you could reach before a stage may be cut off by it, and each new door
must be reachable (Brock, Dec 12: you must be able to walk into every building); the
tool exits 1 if not. --png also renders each stage (render_layout.py) to check by eye.
Run by tools/hoenn/regen_all.sh.
"""
import json, os, struct, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
P = lambda *a: os.path.join(ROOT, *a)
LAYOUTS = {l["id"]: l for l in json.load(open(P("data/layouts/layouts.json")))["layouts"] if "id" in l}
OUT = "src/data/hoenn_cinnabar_stages.h"
LAY = "LAYOUT_CINNABAR_ISLAND_HNS"


def blocks(lid):
    l = LAYOUTS[lid]
    d = open(P(l["blockdata_filepath"]), "rb").read()
    return list(struct.unpack("<%dH" % (len(d) // 2), d)), l["width"], l["height"]


def raw(lid, x0, y0, w, h):
    b, W, _ = blocks(lid)
    return [[b[(y0 + y) * W + x0 + x] for x in range(w)] for y in range(h)]


BOULDERS = {0x2B7, 0x298, 0x29A, 0x2A8, 0x2AA}  # the beach's rocks (the sign 0x272 stays)
SAND = 0xD9 | (3 << 12)


def stage1(b, W):
    for y in (33, 34):
        for x in range(33, 49):
            if b[y * W + x] & 0x3FF in BOULDERS:
                b[y * W + x] = SAND


def put(b, W, x0, y0, rows):
    for dy, row in enumerate(rows):
        for dx, v in enumerate(row):
            b[(y0 + dy) * W + x0 + dx] = v


def stage2(b, W):
    port = raw("LAYOUT_VERMILION_CITY_PORT_OUTSIDE_HNS", 10, 5, 2, 3)  # dock top / floor / edge
    put(b, W, 40, 35, [port[1], port[1], port[2]])


def stage3(b, W):
    put(b, W, 30, 19, on_rock(raw("LAYOUT_ROUTE2_HNS", 14, 20, 5, 3)))


# The house's metatiles draw grass under the building (their bottom layer), so
# stage 3 uses copies in CINNABAR's secondary tileset with CINNABAR's ground
# (metatile 0x28C's top layer, the rock) underneath. The tileset keeps its own first
# ORIG_SECONDARY metatiles; the copies are rewritten after them on every run.
SEC_DIR = "data/tilesets/secondary/lavaridge_hns"
PRIM_DIR = "data/tilesets/primary/kanto_general_hns"
ORIG_SECONDARY = 100
GROUND = 0x28C
GRASS = {(0x026C, 0x026D, 0x027C, 0x027D), (0x026C, 0x026D, 0x0001, 0x027D)}  # the grass under the house's roof corners and walls
NUM_PRIMARY = 640


def u16s(path):
    d = open(P(path), "rb").read()
    return list(struct.unpack("<%dH" % (len(d) // 2), d))


def on_rock(rows):
    """A building's blocks, on copies of its metatiles with rock ground under them
    (where they have grass); writes the copies into the secondary tileset."""
    pm, pa = u16s(PRIM_DIR + "/metatiles.bin"), u16s(PRIM_DIR + "/metatile_attributes.bin")
    sm, sa = u16s(SEC_DIR + "/metatiles.bin")[:ORIG_SECONDARY * 8], u16s(SEC_DIR + "/metatile_attributes.bin")[:ORIG_SECONDARY]
    g = GROUND - NUM_PRIMARY
    under = sm[g * 8 + 4:g * 8 + 8]  # its rock texture (its bottom layer is the sea showing through)
    new = {}
    for row in rows:
        for v in row:
            mid = v & 0x3FF
            if mid in new or tuple(pm[mid * 8:mid * 8 + 4]) not in GRASS:
                continue  # done already, or the building is drawn in both layers: kept as it is
            new[mid] = NUM_PRIMARY + ORIG_SECONDARY + len(new)
            sm += under + pm[mid * 8 + 4:mid * 8 + 8]
            sa.append(pa[mid])
    for path, data in ((SEC_DIR + "/metatiles.bin", sm), (SEC_DIR + "/metatile_attributes.bin", sa)):
        blob = struct.pack("<%dH" % len(data), *data)
        if open(P(path), "rb").read() != blob:
            open(P(path), "wb").write(blob)
            print("wrote", path)
    return [[(v & ~0x3FF) | new.get(v & 0x3FF, v & 0x3FF) for v in row] for row in rows]


CAVE_MOUTH = 0xA9 | 3 << 12  # Kanto_General's cave mouth (SEAFOAM's on ROUTE 20), a non-animated door


def stage4(b, W):
    put(b, W, 39, 27, raw("LAYOUT_VIRIDIAN_CITY_HNS", 38, 24, 4, 4))
    # K5: the crew's dig opened the crater's pond into stairs down to ROCKET's lab.
    # The pond's edge pieces beside it become plain rock face (no water at the sides).
    b[20 * W + 40] = CAVE_MOUTH
    b[20 * W + 39] = 0x0697
    b[20 * W + 41] = 0x0696


STAGES = [stage1, stage2, stage3, stage4]
DOORS = {3: [(33, 21)], 4: [(41, 30), (40, 20)]}  # stage -> its doors (buildings.json; K5's lab stairs)


def check_walks(stage_blocks):
    """Walk each stage from the POKéMON CENTER's door: nothing reachable before a stage
    may be cut off by it (except under its own new blocks), and its door must be reachable."""
    import tempfile
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import check_reach as C
    m = json.load(open(P("data/maps/CinnabarIsland_hns/map.json")))
    m = dict(m, connections=[], object_events=[],
             warp_events=[w for w in m["warp_events"] if "POKEMON_CENTER" in w["dest_map"]])
    lay = C.F.LAYOUTS[LAY]
    orig = lay["blockdata_filepath"]
    tmp = os.path.join(tempfile.gettempdir(), "cinnabar_stage.bin")
    bad, prev = [], None
    try:
        for k, b in enumerate(stage_blocks):
            open(tmp, "wb").write(struct.pack("<%dH" % len(b), *b))
            lay["blockdata_filepath"] = tmp
            seen = C.reachable(C.F.grid(LAY), m)
            if prev is not None:
                pb, ps = prev
                lost = sorted(p for p in ps if p not in seen and b[p[1] * 72 + p[0]] == pb[p[1] * 72 + p[0]])
                if lost:
                    bad.append("stage %d cuts off %d tiles (first %s)" % (k, len(lost), lost[0]))
            for x, y in DOORS.get(k, []):
                if (x, y + 1) not in seen:
                    bad.append("stage %d: the door at %d,%d can't be reached" % (k, x, y))
            prev = (b, seen)
    finally:
        lay["blockdata_filepath"] = orig
    return bad


def main():
    base, W, H = blocks(LAY)
    cur = list(base)
    lines = ["// Generated by tools/hoenn/gen_cinnabar_stages.py. Do not edit.",
             "// K4: CINNABAR's rebuild stages, the blocks each stage changes {x, y, block}.", ""]
    names = []
    imgs = []
    for k, f in enumerate(STAGES, 1):
        before = list(cur)
        f(cur, W)
        diff = [(i % W, i // W, cur[i]) for i in range(W * H) if cur[i] != before[i]]
        name = "sCinnabarStage%d" % k
        names.append((name, len(diff)))
        lines.append("static const struct HoennStageBlock %s[] = {" % name)
        for x, y, v in diff:
            lines.append("    {%d, %d, 0x%04X}," % (x, y, v))
        lines += ["};", ""]
        imgs.append(list(cur))
    bad = check_walks([list(base)] + imgs)
    if bad:
        sys.exit("gen_cinnabar_stages: " + "; ".join(bad))
    lines.append("static const struct HoennStage sCinnabarStages[] = {")
    for name, n in names:
        lines.append("    {%s, %d}," % (name, n))
    lines += ["};", ""]
    text = "\n".join(lines)
    old = open(P(OUT)).read() if os.path.exists(P(OUT)) else None
    if old != text:
        open(P(OUT), "w").write(text)
        print("wrote", OUT)
    if "--png" in sys.argv:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import render_layout
        out = sys.argv[sys.argv.index("--png") + 1]
        os.makedirs(out, exist_ok=True)
        for k, b in enumerate(imgs, 1):
            tmp = os.path.join(out, "stage%d.bin" % k)
            open(tmp, "wb").write(struct.pack("<%dH" % len(b), *b))
            render_layout.render(LAY, os.path.join(out, "stage%d.png" % k), bin_path=tmp, scale=1)


if __name__ == "__main__":
    main()
