#!/usr/bin/env python3
"""Hoenn & Seek (2.3, CELEBI's forest of the past): ILEX FOREST, long ago.

    gen_hoenn_past_forest.py [--mock OUT.png [--plain]]

Paints IlexForest_Past_hoenn's layout and its tilesets from
data/hoenn/past_forest.json. The forest is ILEX's own blocks with the trees
rearranged, so it still reads as ILEX, plus three things ILEX doesn't have:

- **Old colors.** The tilesets share ILEX's tiles and metatiles; only their
  palettes differ (`shade` below): deeper, mossier greens, and light where the
  sun reaches the ground.
- **Great old trees.** Six blocks wide, with a trunk three blocks high
  and roots that spread over the ground (`great_tree`), drawn here from ILEX's
  own canopy and its trunk colors.
- **The carpenter's timber:** a log, a stump and a stack of cut wood.

The new pieces go into tiles ILEX's tileset never uses, and their metatiles
after its last one.

The sketch ("rows") has one character per 3x2 blocks, the size of one ILEX tree:
  #  a tree      .  open ground
The painter joins trees the way ILEX does: a run of trees ends in a trunk and
shadow at the bottom, and its crown takes one more row above it. "details" then
places single blocks and pieces on top, in block coordinates.

Writes data/layouts/IlexForest_Past_hoenn/{map,border}.bin,
data/tilesets/primary/johto_south_past_hoenn/palettes/*.pal and
data/tilesets/secondary/ilex_forest_past_hoenn/. With --mock it only draws a
picture (--plain: in ILEX's own colors).
"""
import argparse, json, math, os, random, struct, sys
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import render_layout as rl

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)
ILEX = P("data/tilesets/secondary/ilex_forest_hns")
JOHTO = P("data/tilesets/primary/johto_south_hns")
PAST = P("data/tilesets/secondary/ilex_forest_past_hoenn")
PAST_PRIMARY = P("data/tilesets/primary/johto_south_past_hoenn")
LAYOUT = P("data/layouts/IlexForest_Past_hoenn")

FLOOR, WALL = 0x3000, 0x0400           # elevation 3 and open; blocked
SECONDARY = 640                        # first metatile (and tile) of a secondary tileset
TW, TH = 3, 2                          # one tree, in blocks

GROUND = [[0x28E, 0x28F], [0x286, 0x287]]   # ILEX's floor, by (y & 1, x & 1)
TIP = 0x284                                  # the tile of a crown's tip, drawn on the block above it
LEAF_PAL, WOOD_PAL, SUN_PAL = 8, 11, 12      # palette 8 is ILEX's leaves; 11 and 12 are free: wood and sunlight

# Single blocks a detail can place: (metatile, blocked).
BLOCKS = {"bush": (0x005, True), "tuft": (0x00F, False), "red": (0x004, False), "white": (0x282, False)}
# The old colors, in the palettes' own order: (from ILEX, long ago). Every palette is searched
# for the left color, so the ground matches wherever a tile draws it.
SHADES = {
    # the ground, then its specks
    (112, 192, 160): (100, 156, 100), (115, 205, 164): (100, 156, 100), (106, 205, 164): (100, 156, 100),
    (64, 176, 128): (76, 132, 76), (65, 180, 139): (76, 132, 76), (24, 160, 104): (52, 108, 60), (24, 164, 106): (52, 108, 60),
    (57, 172, 131): (76, 132, 76),   # the grass under the white flowers
    # sun on the ground: its rim and its middle
    (136, 216, 184): (152, 184, 104), (160, 224, 192): (200, 216, 136), (164, 230, 197): (200, 216, 136),
    # leaves, light to dark
    (176, 248, 128): (160, 208, 96), (189, 255, 139): (160, 208, 96), (128, 192, 96): (104, 160, 72), (131, 213, 98): (104, 160, 72),
    (56, 144, 48): (48, 104, 48), (57, 148, 49): (48, 104, 48), (57, 115, 24): (40, 80, 32), (56, 80, 0): (32, 56, 24), (57, 82, 0): (32, 56, 24),
}
WOOD = [(255, 0, 255), (48, 32, 32), (80, 56, 48), (112, 80, 56), (144, 104, 72), (176, 136, 96), (216, 184, 136), (240, 216, 168),
        (72, 104, 40), (112, 144, 64), (100, 156, 100), (76, 132, 76), (52, 108, 60), (56, 96, 64), (40, 72, 48), (0, 0, 0)]
# Sunlight on the ground: the floor's own three colors, then the light's rim, its middle and their specks.
SUNLIGHT = [(255, 0, 255), (100, 156, 100), (76, 132, 76), (52, 108, 60), (132, 180, 104), (108, 156, 80), (176, 208, 124), (148, 184, 96),
            (208, 228, 152), (180, 208, 120)] + [(0, 0, 0)] * 6
DARK, BARK3, BARK2, BARK1, BARK0, CUT, CUT0, MOSS1, MOSS0, SOIL, SPECK, SPECK1, SHADE, SHADE1 = range(1, 15)


def read_u16(path):
    d = open(path, "rb").read()
    return list(struct.unpack("<%dH" % (len(d) // 2), d))


def write_u16(path, vals):
    open(path, "wb").write(struct.pack("<%dH" % len(vals), *vals))


def write_pal(path, colors):
    open(path, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in colors))


# ------------------------------------------------------------------ the new pieces, pixel by pixel

class Canvas:
    """A little picture in WOOD's colors, starting as ILEX's floor (its specks included)."""

    def __init__(self, bw, bh, floor):
        self.w, self.h = bw * 16, bh * 16
        ground = {13: SOIL, 14: SPECK, 15: SPECK1}
        self.px = [[ground.get(floor[y % 32][x % 32], SOIL) for x in range(self.w)] for y in range(self.h)]

    def put(self, x, y, c):
        x, y = int(round(x)), int(round(y))
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def ellipse(self, cx, cy, rx, ry, c):
        for y in range(self.h):
            for x in range(self.w):
                if ((x + .5 - cx) / rx) ** 2 + ((y + .5 - cy) / ry) ** 2 <= 1:
                    self.px[y][x] = c


def bark(t, x, y, rng):
    """Bark color at t (-1 left edge, 1 right edge): lit from the upper left, in long ridges."""
    ridge = ((x * 7 + (y // 5) * 3) % 5)
    lit = 0.45 - t * 0.9 + (0.35 if ridge == 0 else -0.45 if ridge == 3 else 0)
    if abs(t) > .93:
        return DARK
    return BARK0 if lit > .95 else BARK1 if lit > .4 else BARK2 if lit > -.25 else BARK3


def great_tree(floor):
    """The trunk of a great old tree, 6x3 blocks: it comes out under the leaves of the row above."""
    c, rng = Canvas(6, 3, floor), random.Random(4)
    c.ellipse(48, 27, 46, 19, SHADE)
    c.ellipse(48, 26, 40, 15, SHADE1)
    # roots: from the trunk's foot to where each one goes into the ground
    for x1, y1, r in [(12, 33, 5), (28, 42, 6), (47, 45, 7), (67, 42, 6), (84, 32, 5)]:
        x0, y0 = 48 + (x1 - 48) * .28, 22
        for i in range(81):
            f = i / 80
            cx, cy, rad = x0 + (x1 - x0) * f, y0 + (y1 - y0) * f ** 1.5, r * (1 - f) + 1.6
            for dx in range(-8, 9):
                if abs(dx) <= rad:
                    t = dx / rad
                    for dy in (0, 1):
                        c.put(cx + dx, cy + dy, bark(t, int(cx + dx - x1 * f), 0, rng) if dy == 0 else DARK if f > .9 or abs(t) > .7 else BARK3)
    for y in range(0, 33):
        half = 17 + max(0, y - 16) ** 1.7 * .09
        for x in range(int(48 - half), int(48 + half) + 1):
            t = (x - 48) / half
            if y > 24 and (x * 5 + 3) % 11 < (y - 24) // 2:
                continue                                     # the gaps between the roots
            c.put(x, y, bark(t, x, y, rng))
    # a hollow, and moss on the lit side
    c.ellipse(51, 17, 4.6, 6.5, BARK3)
    c.ellipse(51.6, 17.6, 3.4, 5.4, DARK)
    for _ in range(150):
        x, y = rng.randint(31, 44), rng.randint(8, 34)
        if c.px[y][x] in (BARK0, BARK1, BARK2) and rng.random() < .75 - (x - 31) * .05:
            c.put(x, y, MOSS0 if rng.random() < .55 else MOSS1)
            c.put(x + 1, y, MOSS1)
    # the leaves above hang over the trunk in scallops, instead of ending on a block's edge
    for x in range(4, 92):
        drop = 16 + int(4 * abs(math.sin((x + 2) * math.pi / 15)))
        for y in range(16, drop + 1):
            c.put(x, y, SHADE1 if y >= drop - 1 else MOSS0 if (x + y) % 5 == 0 and y < drop - 2 else MOSS1)
    return c


def cut_end(c, cx, cy, r):
    """The sawn end of a log, with its rings."""
    for rad, col in [(r, DARK), (r - 1, BARK1), (r - 1.9, CUT0), (r - 3.4, CUT), (r - 4.4, CUT0)]:
        if rad > 0:
            c.ellipse(cx, cy, rad, rad, col)


def log(floor):
    """A felled trunk lying across three blocks: the carpenter's seat."""
    c, rng = Canvas(3, 1, floor), random.Random(2)
    c.ellipse(24, 13, 23, 3, SHADE)
    for x in range(3, 42):
        for y in range(2, 14):
            t = (y - 7.5) / 6.2
            if abs(t) <= 1:
                col = DARK if abs(t) > .9 else BARK0 if t < -.55 else BARK1 if t < -.1 else BARK2 if t < .5 else BARK3
                if (x // 6 * 5 + y * 3) % 7 == 0 and x % 6 not in (0, 5) and abs(t) < .8:
                    col = min(col, BARK3) if t > 0 else BARK2
                c.put(x, y, col)
    for x in range(8, 30):
        if rng.random() < .8:
            c.put(x, 2 + (x % 5 == 0), MOSS0)
            if rng.random() < .5:
                c.put(x, 3 + (x % 3 == 0), MOSS1)
    cut_end(c, 41, 8, 6.4)
    return c


def stump(floor):
    c = Canvas(1, 1, floor)
    c.ellipse(8, 12, 7.8, 3.6, SHADE)
    for y in range(6, 14):
        for x in range(2, 14):
            c.put(x, y, bark((x - 7.5) / 6.2, x, y, None))
    c.put(1, 13, BARK3), c.put(14, 13, DARK), c.put(1, 12, BARK2)
    for rx, ry, col in [(6.4, 4.4, DARK), (5.6, 3.6, CUT0), (3.6, 2.2, CUT), (2.2, 1.2, CUT0)]:
        c.ellipse(8, 6, rx, ry, col)
    return c


def timber(floor):
    """A stack of cut wood, two blocks square, ends toward you."""
    c = Canvas(2, 2, floor)
    c.ellipse(16, 27, 15.8, 4.5, SHADE)
    for row, xs in enumerate([(16,), (11, 21), (6, 16, 26)]):
        for x in xs:
            cy = 9 + row * 8.4
            for i in range(5):                               # the log's length, going away from you
                c.ellipse(x, cy - 5 + i, 5.2, 5.2, DARK if i == 0 else BARK2 if i < 3 else BARK1)
            cut_end(c, x, cy, 5.6)
    return c


def sunlight(w, h, seed):
    """Light coming down between the leaves: an uneven patch, w x h blocks, in three steps with
    a broken edge. Uses SUNLIGHT's colors, so it has a canvas of its own kind."""
    def draw_patch(floor):
        c, rng = Canvas(w, h, floor), random.Random(seed)
        step = {SOIL: 0, SPECK: 1, SPECK1: 2}
        waves = [(rng.uniform(.04, .09), k, rng.uniform(0, 6.28)) for k in (2, 3, 5, 7)]
        for y in range(c.h):
            for x in range(c.w):
                u, v = (x + .5) / c.w * 2 - 1, (y + .5) / c.h * 2 - 1
                a = math.atan2(v, u)
                d = (abs(u) ** 2.6 + abs(v) ** 2.6) ** (1 / 2.6) + sum(m * math.sin(k * a + p) for m, k, p in waves) + .12
                d += (((x >> 1) * 5 + (y >> 1) * 3) % 4 - 1.5) * .018      # the leaves' ragged edge
                s = step[c.px[y][x]]
                light = 0 if d > 1 else 1 if d > .88 else 2 if d > .74 else 3
                c.px[y][x] = 1 + s if light == 0 else (2 + 2 * light) + (1 if s else 0)
        return c
    return draw_patch


PIECES = {"great_tree": great_tree, "log": log, "stump": stump, "timber": timber}


# ------------------------------------------------------------------ tileset and map

class Forest:
    def __init__(self, spec):
        self.spec = spec
        self.meta = read_u16(os.path.join(ILEX, "metatiles.bin"))
        self.attr = read_u16(os.path.join(ILEX, "metatile_attributes.bin"))
        self.prim = read_u16(os.path.join(JOHTO, "metatiles.bin"))
        self.prim_attr = read_u16(os.path.join(JOHTO, "metatile_attributes.bin"))
        self.img = Image.open(os.path.join(ILEX, "tiles.png"))
        self.img.load()
        used = {e & 0x3FF for e in self.meta}
        self.free = [t for t in range(SECONDARY, SECONDARY + self.img.width * self.img.height // 64) if t not in used]
        self.made, self.tiles = {}, {}
        self.w, self.h = len(spec["rows"][0]) * TW, len(spec["rows"]) * TH
        self.map = [[None] * self.w for _ in range(self.h)]
        self.tree = lambda c, r: not (0 <= c < self.w // TW and 0 <= r < self.h // TH) or spec["rows"][r][c] == "#"

    def entries(self, mt):
        src, i = (self.meta, mt - SECONDARY) if mt >= SECONDARY else (self.prim, mt)
        return src[i * 8:i * 8 + 8]

    def new_metatile(self, entries, blocked):
        key = tuple(entries)
        if key not in self.made:
            self.made[key] = SECONDARY + len(self.meta) // 8
            self.meta += entries
            # a tree's attribute under blocked pieces, plain ground's under the rest
            self.attr.append(self.attr[0x290 - SECONDARY] if blocked else self.attr[0x28E - SECONDARY])
        return self.made[key]

    def new_tile(self, px):
        key = tuple(map(tuple, px))
        if key not in self.tiles:
            t = self.tiles[key] = self.free.pop(0)
            tx, ty = (t - SECONDARY) % (self.img.width // 8) * 8, (t - SECONDARY) // (self.img.width // 8) * 8
            for y in range(8):
                for x in range(8):
                    self.img.putpixel((tx + x, ty + y), px[y][x])
        return self.tiles[key]

    def floor_pixels(self):
        """ILEX's 2x2-block floor as color indexes, so the pieces' ground continues it."""
        tiles = rl.read_tiles(os.path.join(JOHTO, "tiles.png"))
        out = [[13] * 32 for _ in range(32)]
        for by in range(2):
            for bx in range(2):
                for i, e in enumerate(self.entries(GROUND[by][bx])[:4]):
                    for y in range(8):
                        for x in range(8):
                            c = tiles[e & 0x3FF][7 - y if e & 0x800 else y][7 - x if e & 0x400 else x]
                            out[by * 16 + i // 2 * 8 + y][bx * 16 + i % 2 * 8 + x] = c
        return out

    def set(self, x, y, mt, blocked):
        self.map[y][x] = mt | (WALL if blocked else FLOOR)

    def ground(self, x, y):
        return GROUND[y & 1][x & 1]

    def paint_trees(self):
        for r in range(self.h // TH):
            for c in range(self.w // TW):
                x, y = c * TW, r * TH
                if not self.tree(c, r):
                    for dy in range(TH):
                        for dx in range(TW):
                            if self.map[y + dy][x + dx] is None:
                                self.set(x + dx, y + dy, self.ground(x + dx, y + dy), False)
                    if self.tree(c, r + 1) and r + 1 < self.h // TH:   # the crown of the tree below
                        for dx in range(TW):
                            self.set(x + dx, y + 1, 0x288 + dx, True)
                    continue
                if self.tree(c, r + 1):
                    top, bottom = 0x290, 0x298
                else:
                    top, bottom = 0x2A0, 0x2A8
                for dx in range(TW):
                    self.set(x + dx, y, top + dx, True)
                    self.set(x + dx, y + 1, bottom + dx, True)
                if bottom == 0x2A8 and self.tree(c - 1, r + 1):   # its shadow meets the next column's trees
                    self.set(x, y + 1, 0x2B0, True)
                if bottom == 0x2A8 and self.tree(c + 1, r + 1):
                    self.set(x + 2, y + 1, 0x2B2, True)

    def paint_tips(self):
        for y in range(self.h - 1):
            for x in range(self.w):
                if self.map[y + 1][x] & 0x3FF == 0x289:
                    b = self.map[y][x]
                    e = self.entries(b & 0x3FF)
                    if not any(t & 0x3FF for t in e[6:8]):
                        tip = self.entries(0x281)[6:8]
                        mt = self.new_metatile(e[:6] + [(t & 0x0FFF) | LEAF_PAL << 12 for t in tip], bool(b & 0xC00))
                        self.map[y][x] = b & ~0x3FF | mt

    def paint_details(self):
        floor = self.floor_pixels()
        for d in self.spec["details"]:
            if "sun" in d:                                  # a patch of sunlight: [x, y, w, h] in blocks
                x, y, w, h = d["sun"]
                self.piece(sunlight(w, h, d.get("seed", 1)), x, y, floor, SUN_PAL, False)
            elif "piece" in d:
                self.piece(PIECES[d["piece"]], *d["at"], floor)
            else:
                mt, blocked = BLOCKS[d["block"]]
                for x, y in d["cells"]:
                    assert not self.map[y][x] & 0xC00, ("detail on a blocked block", d["block"], x, y)
                    self.set(x, y, mt, blocked)

    def piece(self, draw_piece, x0, y0, floor, pal=WOOD_PAL, blocked=True):
        c = draw_piece([row[(x0 & 1) * 16:] + row[:(x0 & 1) * 16] for row in floor[(y0 & 1) * 16:] + floor[:(y0 & 1) * 16]])
        for by in range(c.h // 16):
            for bx in range(c.w // 16):
                if not blocked and self.map[y0 + by][x0 + bx] & 0xC00:
                    continue                                # light falls on open ground only
                e = []
                for i in range(4):
                    ty, tx = by * 16 + i // 2 * 8, bx * 16 + i % 2 * 8
                    e.append(self.new_tile([r[tx:tx + 8] for r in c.px[ty:ty + 8]]) | pal << 12)
                # A great tree's first row keeps the leaves of the trees it stands under.
                over = self.entries(self.map[y0][x0 + bx] & 0x3FF)[4:8] if draw_piece is great_tree and by == 0 else [0] * 4
                self.set(x0 + bx, y0 + by, self.new_metatile(e + over, blocked), blocked)

    def paint(self):
        self.paint_trees()
        self.paint_details()
        self.paint_tips()

    def blocks(self):
        return [b for row in self.map for b in row]


def shaded(colors):
    return [SHADES.get(c, c) for c in colors]


def write(out_sec, out_prim, out_lay, forest):
    for d in (out_sec + "/palettes", out_prim + "/palettes", out_lay):
        os.makedirs(d, exist_ok=True)
    forest.img.save(out_sec + "/tiles.png")
    write_u16(out_sec + "/metatiles.bin", forest.meta)
    write_u16(out_sec + "/metatile_attributes.bin", forest.attr)
    for n in range(16):
        write_pal(f"{out_sec}/palettes/{n:02d}.pal", WOOD if n == WOOD_PAL else SUNLIGHT if n == SUN_PAL else shaded(rl.read_pal(f"{ILEX}/palettes/{n:02d}.pal")))
        write_pal(f"{out_prim}/palettes/{n:02d}.pal", shaded(rl.read_pal(f"{JOHTO}/palettes/{n:02d}.pal")))
    write_u16(out_lay + "/map.bin", forest.blocks())
    write_u16(out_lay + "/border.bin", [0x691, 0x692, 0x699, 0x69A])


def draw(forest, plain=False):
    """The map as a picture, at 1 pixel per pixel."""
    tiles = rl.read_tiles(os.path.join(JOHTO, "tiles.png"))[:SECONDARY]
    tiles += [[[0] * 8] * 8] * (SECONDARY - len(tiles))
    im = forest.img.load()
    for ty in range(forest.img.height // 8):
        for tx in range(forest.img.width // 8):
            tiles.append([[im[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)] for y in range(8)])
    pals = [rl.read_pal(f"{JOHTO if n < 7 else ILEX}/palettes/{n:02d}.pal") for n in range(13)]
    pals = pals if plain else [shaded(p) for p in pals]
    pals[WOOD_PAL], pals[SUN_PAL] = WOOD, SUNLIGHT
    if plain:                                               # the wood's ground in ILEX's colors
        pals[WOOD_PAL] = WOOD[:10] + [(112, 192, 160), (64, 176, 128), (24, 160, 104), (57, 115, 24), (57, 82, 0), (0, 0, 0)]
        pals[SUN_PAL] = [(0, 0, 0), (112, 192, 160), (64, 176, 128), (24, 160, 104), (136, 216, 160), (96, 192, 128), (168, 232, 176), (128, 208, 144), (200, 244, 192), (160, 224, 160)]
    img = Image.new("RGB", (forest.w * 16, forest.h * 16))
    px = img.load()
    for y, row in enumerate(forest.map):
        for x, b in enumerate(row):
            for i, e in enumerate(forest.entries(b & 0x3FF)):
                t, pal = tiles[e & 0x3FF], pals[e >> 12]
                for v in range(8):
                    for u in range(8):
                        c = t[7 - v if e & 0x800 else v][7 - u if e & 0x400 else u]
                        if c or i < 4:
                            px[x * 16 + i % 2 * 8 + u, y * 16 + i % 4 // 2 * 8 + v] = pal[c]
    return img


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--mock")
    ap.add_argument("--plain", action="store_true")
    a = ap.parse_args()
    forest = Forest(json.load(open(P("data/hoenn/past_forest.json"))))
    forest.paint()
    if a.mock:
        draw(forest, a.plain).save(a.mock)
        return
    write(PAST, PAST_PRIMARY, LAYOUT, forest)
    print(f"past forest: {forest.w}x{forest.h}, {len(forest.tiles)} new tiles, {len(forest.made)} new metatiles")


if __name__ == "__main__":
    main()
