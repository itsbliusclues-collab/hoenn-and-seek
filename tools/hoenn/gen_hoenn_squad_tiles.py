#!/usr/bin/env python3
"""Hoenn & Seek (2.3, Aidan Dec 10): the Squirtle Squad's Route 6 blocks.

The squad's pitfall used to be invisible: a coord trigger on the path. Now the
pit is something you can see, and after the squad makes up with VERMILION it
becomes a flower garden. Route 6's own blocks never change (map.bin stays
grass); Route 6's ON_LOAD draws one of these over the grass by the squad's
state (data/scripts/hoenn_kanto_starters.inc):

  LEAVES       a suspicious pile of leaves over the pit (before your first fall)
  HOLE         the open pit (MB_MT_PYRE_HOLE: step on it and you fall, like
               DUNSPARCE's burrow holes; a warp event shares the tile)
  BED_*        the garden's flower bed, a row of soil with a left end, middles
               and a right end, in SPROUT (the day it's planted), RED and WHITE

Every block is a new metatile appended to Vermilion's secondary tileset
(gTileset_Vermilion_Hns, which Route 6 uses): the bottom layer is Route 6's
grass (primary metatile 0x001), the top layer is drawn here, so the grass shows
through wherever the art is '.'. The top layer is "covered" (under the player
and objects). Each block's art is 16 rows of 16 characters in one of the
primary's palettes (`PAL`), whose colours suit it: palette 0 has the route's
greens and browns (the leaves), 1 the dark and earth browns (the pit),
2 the reds, whites and soil (the beds).

New 8x8 tiles go into blank tiles of Vermilion's tiles.png that no metatile
uses, from the low end (gen_hoenn_base_entrances.py takes its own from the high
end). data/hoenn/squad_tile_slots.json records the metatile count before and
the tiles used, so a re-run first takes them back out. Run it after
gen_hoenn_base_entrances.py (which appends to the same tileset first).

Writes include/constants/hoenn_squad_tiles.h (METATILE_HOENN_SQUAD_<NAME>).

  --mock DIR   also draw Route 6 around the squad's strip in each state, with
               the squad's sprites, for review (needs the tileset written first,
               so it runs after the generator).
"""
import argparse
import json
import os
import struct
import sys

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "hoenn"))

SEC = os.path.join(ROOT, "data/tilesets/secondary/vermilion_hns")
SLOTS = os.path.join(ROOT, "data/hoenn/squad_tile_slots.json")
HEADER = os.path.join(ROOT, "include/constants/hoenn_squad_tiles.h")
PRIM_MT = os.path.join(ROOT, "data/tilesets/primary/kanto_general_hns/metatiles.bin")
NUM_PRIMARY = 640          # HnS primary tiles and metatiles
GRASS = 0x001              # Route 6's plain grass, the bottom layer of every block
LAYER_COVERED = 1 << 12
MB_NORMAL, MB_MT_PYRE_HOLE = 0, 15

# ---- the art -----------------------------------------------------------------

# Pit, palette 1: b 189 148 139 lip, c 148 106 106, d 123 74 74, e 90 57 65, f 32 49 57.
HOLE_LEFT = [
    "........",
    "........",
    "....bbbb",
    "..bbcccc",
    ".bccdddd",
    ".bcdeeee",
    "bcdeffff",
    "bcdfffff",
    "bcdfffff",
    "bcdfffff",
    ".bcdffff",
    ".bccdfff",
    "..bccddd",
    "...bbccc",
    ".....bbb",
    "........",
]
HOLE = [r + r[::-1] for r in HOLE_LEFT]

# Leaves, palette 0: 1 189 255 139, 2 131 213 98, 3 57 148 49, 6 112 96 64, 7 88 80 64.
LEAVES = [
    "................",
    "................",
    "......1.........",
    "....2226.2......",
    "...2366632.6....",
    "..23663666322...",
    "..366673663362..",
    ".2667366636632..",
    ".3663667366763..",
    ".36776636673662.",
    "..7666366366637.",
    "..77766376667...",
    "...7777777777...",
    ".....777777.....",
    "................",
    "................",
]

# Beds, palette 2: S 197 172 139 soil lip, s 156 123 98 soil, k 65 74 106 shadow,
# g 115 205 164 leaf, y 255 205 139 centre, r/R 222 106 98 / 205 82 74 petals,
# w/W 246 246 255 / 205 222 238 petals.
BED_LEFT_END = [
    "................",
    "....SSSSSSSSSSSS",
    "..SSssssssssssss",
    ".Sssssssssssssss",
    ".sssssssssssssss",
    "Ssssssssssssssss",
    "ssssssssssssssss",
    "ssssssssssssssss",
    "ssssssssssssssss",
    "ssssssssssssssss",
    "ssssssssssssssss",
    ".sssssssssssssss",
    ".ksssssssssssss",
    "..kkssssssssssss",
    "....kkkkkkkkkkkk",
    "................",
]
BED_MIDDLE = ["................", "SSSSSSSSSSSSSSSS"] + ["ssssssssssssssss"] * 12 + [
    "kkkkkkkkkkkkkkkk", "................"]


def pad16(rows):
    return [(r + "s" * 16)[:16] if r.startswith(("S", "s", ".", "k")) and len(r) < 16 else r for r in rows]


def mirror(rows):
    return [r[::-1] for r in rows]


def stamp(rows, x, y, pattern):
    """Draws a small pattern (rows of chars, ' ' = leave) with its top-left at x,y."""
    rows = [list(r) for r in rows]
    for dy, line in enumerate(pattern):
        for dx, ch in enumerate(line):
            if ch != " " and 0 <= y + dy < 16 and 0 <= x + dx < 16:
                rows[y + dy][x + dx] = ch
    return ["".join(r) for r in rows]


FLOWER = {
    "R": [" r r ", "rrYrr", " rRr ", " g g ", "  g  "],
    "W": [" w w ", "wwYww", " wWw ", " g g ", "  g  "],
}
SPROUT = ["     ", "     ", " g g ", "  g  ", "  g  "]

# Flower spots inside a bed block (top-left of the 5x5 pattern), two a block,
# staggered, so neighbouring blocks line up into one long bed.
MIDDLE_SPOTS = [(1, 2), (9, 7)]
LEFT_SPOTS = [(9, 2), (5, 7)]


def bed(base, spots, pattern):
    rows = pad16(base)
    for x, y in spots:
        rows = stamp(rows, x, y, pattern)
    return rows


LEFT = pad16(BED_LEFT_END)
RIGHT = mirror(LEFT)
RIGHT_SPOTS = [(16 - 3 - x, y) for x, y in LEFT_SPOTS]

PAL0 = {"1": 1, "2": 2, "3": 3, "6": 6, "7": 7}
PAL1 = {"b": 11, "c": 12, "d": 13, "e": 14, "f": 5}
PAL2 = {"S": 9, "s": 8, "k": 7, "g": 15, "Y": 10, "r": 12, "R": 13, "w": 1, "W": 2}

# name, palette, legend, art, behavior. Append only: the IDs are used by scripts.
BLOCKS = [
    ("LEAVES", 0, PAL0, LEAVES, MB_NORMAL),
    ("HOLE", 1, PAL1, HOLE, MB_MT_PYRE_HOLE),
    ("BED_SPROUT_LEFT", 2, PAL2, bed(LEFT, LEFT_SPOTS, SPROUT), MB_NORMAL),
    ("BED_SPROUT_MIDDLE", 2, PAL2, bed(BED_MIDDLE, MIDDLE_SPOTS, SPROUT), MB_NORMAL),
    ("BED_SPROUT_RIGHT", 2, PAL2, bed(RIGHT, RIGHT_SPOTS, SPROUT), MB_NORMAL),
    ("BED_RED_LEFT", 2, PAL2, bed(LEFT, LEFT_SPOTS, FLOWER["R"]), MB_NORMAL),
    ("BED_RED_MIDDLE", 2, PAL2, bed(BED_MIDDLE, MIDDLE_SPOTS, FLOWER["R"]), MB_NORMAL),
    ("BED_WHITE_MIDDLE", 2, PAL2, bed(BED_MIDDLE, MIDDLE_SPOTS, FLOWER["W"]), MB_NORMAL),
    ("BED_RED_RIGHT", 2, PAL2, bed(RIGHT, RIGHT_SPOTS, FLOWER["R"]), MB_NORMAL),
]

# ---- tileset I/O --------------------------------------------------------------


def read_u16(path):
    d = open(path, "rb").read()
    return list(struct.unpack("<%dH" % (len(d) // 2), d))


def write_u16(path, vals):
    open(path, "wb").write(struct.pack("<%dH" % len(vals), *vals))


def tile_at(img, n):
    w = img.size[0] // 8
    x0, y0 = (n % w) * 8, (n // w) * 8
    return tuple(tuple(img.getpixel((x0 + x, y0 + y)) for x in range(8)) for y in range(8))


def put_tile(img, n, tile):
    w = img.size[0] // 8
    x0, y0 = (n % w) * 8, (n // w) * 8
    for y in range(8):
        for x in range(8):
            img.putpixel((x0 + x, y0 + y), tile[y][x])


BLANK = tuple(tuple(0 for _ in range(8)) for _ in range(8))


def split(name, art, legend):
    """The block's four 8x8 tiles (TL, TR, BL, BR) as palette indices."""
    assert len(art) == 16 and all(len(r) == 16 for r in art), name
    out = []
    for qy in (0, 8):
        for qx in (0, 8):
            t = []
            for y in range(8):
                row = []
                for x in range(8):
                    ch = art[qy + y][qx + x]
                    row.append(0 if ch == "." else legend[ch])
                t.append(tuple(row))
            out.append(tuple(t))
    return out


def generate():
    png_path = os.path.join(SEC, "tiles.png")
    mt_path = os.path.join(SEC, "metatiles.bin")
    at_path = os.path.join(SEC, "metatile_attributes.bin")
    img = Image.open(png_path)
    img.load()
    mts, attrs = read_u16(mt_path), read_u16(at_path)
    slots = json.load(open(SLOTS)) if os.path.exists(SLOTS) else None
    if slots:  # take the last run back out
        before = slots["metatiles_before"]
        mts, attrs = mts[:before * 8], attrs[:before]
        for n in slots["tiles"]:
            put_tile(img, n, BLANK)
    before = len(attrs)
    used = {e & 0x3FF for e in mts}
    ntiles = (img.size[0] // 8) * (img.size[1] // 8)
    free = [n for n in range(1, ntiles)
            if NUM_PRIMARY + n not in used and tile_at(img, n) == BLANK]
    grass = read_u16(PRIM_MT)[GRASS * 8:GRASS * 8 + 4]

    written = {}          # tile content -> tile number
    taken = []
    ids = {}
    for name, pal, legend, art, behavior in BLOCKS:
        top = []
        for t in split(name, art, legend):
            if t == BLANK:
                top.append(0)
                continue
            if t not in written:
                if not free:
                    sys.exit("gen_hoenn_squad_tiles: Vermilion's tileset has no blank tile left")
                n = free.pop(0)
                put_tile(img, n, t)
                written[t] = n
                taken.append(n)
            top.append((pal << 12) | (NUM_PRIMARY + written[t]))
        ids[name] = NUM_PRIMARY + len(attrs)
        mts += grass + top
        attrs.append(LAYER_COVERED | behavior)
    if len(attrs) > 384:
        sys.exit("gen_hoenn_squad_tiles: Vermilion's tileset is out of metatile slots")

    img.save(png_path)
    write_u16(mt_path, mts)
    write_u16(at_path, attrs)
    with open(SLOTS, "w") as f:
        json.dump({"_comment": "Written by tools/hoenn/gen_hoenn_squad_tiles.py: what it added to "
                               "gTileset_Vermilion_Hns, so a re-run takes it back out first.",
                   "metatiles_before": before, "tiles": sorted(taken)}, f, indent=2)
        f.write("\n")
    with open(HEADER, "w") as f:
        f.write("// Generated by tools/hoenn/gen_hoenn_squad_tiles.py; do not edit.\n")
        f.write("// The Squirtle Squad's Route 6 blocks, appended to gTileset_Vermilion_Hns.\n")
        f.write("#ifndef GUARD_CONSTANTS_HOENN_SQUAD_TILES_H\n#define GUARD_CONSTANTS_HOENN_SQUAD_TILES_H\n\n")
        for name, *_ in BLOCKS:
            f.write("#define METATILE_HOENN_SQUAD_%-18s 0x%03X\n" % (name, ids[name]))
        f.write("\n#endif // GUARD_CONSTANTS_HOENN_SQUAD_TILES_H\n")
    return ids


# ---- review mockups ------------------------------------------------------------

def mockups(ids, out_dir):
    import render_layout as R
    os.makedirs(out_dir, exist_ok=True)
    lay = next(l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
               if l.get("id") == "LAYOUT_ROUTE6_HNS")
    W = lay["width"]
    base = read_u16(os.path.join(ROOT, lay["blockdata_filepath"]))
    import draw_squad_leader
    src, lead = draw_squad_leader.draw()

    def rgba(im):  # palette index 0 is transparent in game
        out = im.convert("RGBA")
        px, ip = out.load(), im.load()
        for y in range(im.size[1]):
            for x in range(im.size[0]):
                if ip[x, y] == 0:
                    px[x, y] = (0, 0, 0, 0)
        return out
    sq, lead = rgba(src), rgba(lead)

    def frame(sheet, f):
        return sheet.crop((f * 32, 0, f * 32 + 32, 32))

    G = ids
    garden_row = [G["BED_RED_LEFT"]] + [G["BED_RED_MIDDLE"], G["BED_WHITE_MIDDLE"]] * 3 + [G["BED_RED_RIGHT"]]
    sprout_row = [G["BED_SPROUT_LEFT"]] + [G["BED_SPROUT_MIDDLE"]] * 6 + [G["BED_SPROUT_RIGHT"]]
    # (title, {(x,y): metatile}, [(x, y, sheet, frame)])
    squad_before = [(31, 26, "lead", 0), (33, 25, "sq", 0), (35, 26, "sq", 0), (37, 25, "sq", 0)]
    squad_garden = [(30, 25, "lead", 0), (34, 25, "sq", 0), (37, 25, "sq", 4), (32, 25, "sq", 0)]
    states = [
        ("1_now", {}, [(31, 26, "sq", 0), (33, 25, "sq", 0), (35, 26, "sq", 0), (37, 25, "sq", 0)]),
        ("2_leaf_pile", {(39, 26): G["LEAVES"]}, squad_before),
        ("3_open_hole", {(39, 26): G["HOLE"]}, []),
        ("4_garden_planted", {(32 + i, 26): m for i, m in enumerate(sprout_row)}, squad_garden),
        ("5_garden_in_bloom", {(32 + i, 26): m for i, m in enumerate(garden_row)}, squad_garden),
    ]
    X0, Y0, X1, Y1 = 25, 20, 46, 31
    tmp = os.path.join(out_dir, "_route6.bin")
    shots = []
    for title, blocks, mons in states:
        b = list(base)
        for (x, y), m in blocks.items():
            b[y * W + x] = (b[y * W + x] & 0xFC00) | m
        write_u16(tmp, b)
        img = R.render_image("LAYOUT_ROUTE6_HNS", bin_path=tmp).convert("RGBA")
        for x, y, which, f in mons:
            spr = frame(lead if which == "lead" else sq, f)
            img.alpha_composite(spr, (x * 16 - 8, y * 16 + 16 - 32))
        crop = img.crop((X0 * 16, Y0 * 16, X1 * 16, Y1 * 16)).convert("RGB")
        crop = crop.resize((crop.width * 3, crop.height * 3), Image.NEAREST)
        crop.save(os.path.join(out_dir, title + ".png"))
        shots.append((title, crop))
    os.remove(tmp)
    # one sheet with every state, labelled
    from PIL import ImageDraw
    w, h = shots[0][1].size
    sheet = Image.new("RGB", (w * 2 + 30, (h + 40) * 3 + 10), "white")
    d = ImageDraw.Draw(sheet)
    for i, (title, im) in enumerate(shots):
        x, y = 10 + (i % 2) * (w + 10), 10 + (i // 2) * (h + 40)
        d.text((x, y), title.replace("_", " ", 1).replace("_", " "), fill="black")
        sheet.paste(im, (x, y + 16))
    sheet.save(os.path.join(out_dir, "route6_states.png"))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--mock")
    a = ap.parse_args()
    ids = generate()
    if a.mock:
        mockups(ids, a.mock)


if __name__ == "__main__":
    main()
