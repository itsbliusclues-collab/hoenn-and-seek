#!/usr/bin/env python3
"""Hoenn & Seek H76: the sea temple's tileset and the crown (Dec 24).

The temple is built from WALLACE's gym: same marble walls, stairs and waterfalls, with
the violet trim turned sea green. This copies that tileset and adds what a gym doesn't
have: a pool you can dive in, streams that push you along the floor, columns, carvings,
an archway and a mat.

  data/tilesets/secondary/sea_temple_hoenn/   tiles.png, metatiles.bin,
                                              metatile_attributes.bin, palettes/
  graphics/hoenn/sea_temple/crown.png         32x32, four frames, top to bottom: closed, opening, open, empty
                            light.png         32x32, two frames, top to bottom: the glow over the door

The waterfalls keep the gym's tile numbers, so its animation runs here too. A stream's
picture depends on its neighbors (a rim wherever the water ends sideways), so there is
one metatile per direction and rim. `NAMES` maps names to metatile IDs; new ones go at
the end, because the maps are stored with these numbers.

Usage: draw_sea_temple.py
"""
import shutil
import struct
from pathlib import Path

from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
GYM = ROOT / "data/tilesets/secondary/sootopolis_gym"
OUT = ROOT / "data/tilesets/secondary/sea_temple_hoenn"
ART = ROOT / "graphics/hoenn/sea_temple"
FIRST = 512  # an Emerald secondary tileset's first tile and metatile
OLD_METATILES = 122
FREE_TILES = [t for t in range(192, 464)]  # blank in the gym's tiles.png, and unused

# Palette 7's violet trim becomes sea green.
TRIM = {8: (106, 205, 197), 9: (74, 156, 164), 10: (57, 115, 131), 14: (180, 238, 230)}
WATER = 10  # the palette of everything new
COLORS = {
    ".": (123, 180, 189), "d": (24, 88, 144), "w": (57, 148, 197), "l": (98, 184, 216), "p": (164, 222, 238),
    "f": (238, 248, 248), "s": (24, 65, 106), "D": (16, 40, 82), "M": (222, 230, 238), "m": (180, 197, 213),
    "g": (238, 205, 106), "G": (172, 131, 65), "t": (82, 189, 180), "k": (8, 16, 41), "n": (24, 41, 74),
    "F": (205, 238, 238),
}
KEYS = list(COLORS)
SIDES = {"n": 1, "s": 2, "e": 4, "w": 8}

MB_NORMAL, MB_POOL, MB_DIVE, MB_DOOR, MB_SOUTH_ARROW = "MB_NORMAL", "MB_POND_WATER", "MB_INTERIOR_DEEP_WATER", "MB_NON_ANIMATED_DOOR", "MB_SOUTH_ARROW_WARP"
STREAMS = {">": "MB_WALK_EAST", "<": "MB_WALK_WEST", "^": "MB_WALK_NORTH", "v": "MB_WALK_SOUTH"}


def behaviors():
    ids, n = {}, 0
    for line in (ROOT / "include/constants/metatile_behaviors.h").read_text().split("enum", 1)[1].split("\n"):
        word = line.split("//")[0].strip().rstrip(",")
        if word.startswith("MB_"):
            ids[word] = n
            n += 1
    return ids


def blank(c="w"):
    return [[c] * 16 for _ in range(16)]


def put(g, x, y, c):
    if 0 <= x < 16 and 0 <= y < 16:
        g[y][x] = c


def ripples(g, dark="d", light="l"):
    """Short slanted waves that tile in both directions."""
    for x0, y0 in ((1, 2), (9, 6), (3, 10), (11, 14)):
        for i in range(5):
            put(g, (x0 + i) % 16, (y0 + (i + 1) // 3) % 16, light)
            put(g, (x0 + i + 1) % 16, (y0 + 1 + (i + 1) // 3) % 16, dark)
    return g


def rim(g, sides, inner="s"):
    """A marble edge on the given sides, and its shadow on the water."""
    for i in range(16):
        for s, at in (("n", lambda d: (i, d)), ("s", lambda d: (i, 15 - d)), ("e", lambda d: (15 - d, i)), ("w", lambda d: (d, i))):
            if s in sides:
                depth = 5 if s == "n" else 3
                for d in range(depth):
                    x, y = at(d)
                    g[y][x] = "M" if d == 0 else "m" if d == 1 else inner
    return g


def pool(sides):
    return rim(ripples(blank()), sides)


def deep():
    return ripples(blank("d"), "s", "w")


def stream(way, sides):
    """Shallow water over the floor, with three foam arrows pointing the way it runs."""
    g = blank("l")
    for y in range(16):
        for x in range(16):
            if (x + y * 3) % 11 == 0:
                g[y][x] = "p"
    for at in (2, 7, 12):
        for k in range(-5, 6):
            a, b = at + 2 - abs(k) // 2, 8 + k
            for w, c in ((0, "f"), (-1, "w")):
                x, y = {">": (a + w, b), "<": (15 - a - w, b), "^": (b, 15 - a - w), "v": (b, a + w)}[way]
                put(g, x % 16, y % 16, c)
    return rim(g, sides, "w") if sides else g


def arch():
    """32x32: the way on, a dark arch in the marble wall."""
    g = [["."] * 32 for _ in range(32)]
    for y in range(32):
        for x in range(32):
            dx = abs(x - 15.5)
            top = 6 + max(0, dx - 6) ** 2 / 5
            if dx < 11.5 and y >= top + 5:
                g[y][x] = "k" if y < 24 else "n" if (y + x) % 2 or y > 28 else "k"
            elif dx < 13.5 and y >= top + 2:
                g[y][x] = "t" if dx > 12 or y < top + 3.5 else "s"
            elif dx < 15 and y >= top:
                g[y][x] = "f"
    return g


def carving(kind):
    """A gold-edged plaque: a wave, or a crown over a small round thing."""
    g = blank("m")
    for y in range(1, 15):
        for x in range(1, 15):
            edge = x in (1, 14) or y in (1, 14)
            g[y][x] = "G" if edge else "n"
    pics = {"wave": ["..........", "...ff.....", "..f..f..f.", ".f..f..f.f", "f...ff...f", "..........", "tt..tt..tt", "..tt..tt..", ".........."],
            "crown": ["..........", ".g..g..g..", ".gg.g.gg..", ".ggggggg..", "..........", "...ppp....", "..pfppp...", "..ppppp...", "...ppp...."]}
    for y, r in enumerate(pics[kind]):
        for x, c in enumerate(r):
            if c != ".":
                g[y + 3][x + 3] = c
    return g


def column():
    """16x32, on the floor: head, shaft and foot."""
    g = [["."] * 16 for _ in range(32)]
    for y in range(32):
        for x in range(16):
            head, foot = y < 7, y > 25
            half = 7.5 if head and y > 1 or foot else 6.5 if head else 5.5
            dx = x - 7.5
            if abs(dx) > half:
                if y > 26 and x > 12:
                    g[y][x] = "m"
                continue
            if abs(dx) > half - 1:
                g[y][x] = "s"
            elif y in (0, 6, 26, 31):
                g[y][x] = "s"
            elif y in (3, 28):
                g[y][x] = "t"
            elif head or foot:
                g[y][x] = "f" if dx < 0 else "M"
            else:
                g[y][x] = "f" if dx < -3 else "m" if int(dx + 8) % 3 == 0 else "M" if dx < 2 else "m"
    return g


def mat():
    g = blank("F")
    for y in range(3, 13):
        for x in range(1, 15):
            g[y][x] = "G" if y in (3, 12) or x in (1, 14) else "t" if (x + y) % 4 else "p"
    return g


def quarter(g, ox, oy):
    return [r[ox:ox + 16] for r in g[oy:oy + 16]]


class Tiles:
    def __init__(self, img):
        self.img, self.px = img, img.load()
        self.free, self.seen = list(FREE_TILES), {}

    def add(self, cells):
        """One 8x8 tile, reused when it, or its mirror image, is already there."""
        for hf in (0, 1):
            for vf in (0, 1):
                c = [r[::-1] if hf else r for r in (cells[::-1] if vf else cells)]
                key = tuple(map(tuple, c))
                if key in self.seen:
                    return self.seen[key] | hf << 10 | vf << 11
        t = self.free.pop(0)
        for y, r in enumerate(cells):
            for x, c in enumerate(r):
                self.px[t % 16 * 8 + x, t // 16 * 8 + y] = KEYS.index(c)
        self.seen[tuple(map(tuple, cells))] = FIRST + t
        return FIRST + t

    def metatile(self, g, under):
        """`under`: the bottom layer's four tiles, for a picture with see-through parts."""
        new = [WATER << 12 | self.add([r[x:x + 8] for r in g[y:y + 8]]) for y in (0, 8) for x in (0, 8)]
        return under + new if under else new + [0] * 4


# These stand on the gym's own wall (0x24A the rim, 0x252 the face) or floor (0x23E).
UNDER = {"arch_tl": 0x24A, "arch_tr": 0x24A, "arch_bl": 0x252, "arch_br": 0x252,
         "column_top": 0x23E, "column_foot": 0x23E}


def parts():
    """name -> (picture, behavior), in ID order. Append only."""
    out = {"water": (pool(""), MB_POOL), "deep": (deep(), MB_DIVE)}
    for s in ("n", "s", "e", "w", "ne", "nw", "se", "sw"):
        out["pool_" + s] = (pool(s), MB_POOL)
    a, c = arch(), column()
    out["arch_tl"], out["arch_tr"] = (quarter(a, 0, 0), MB_NORMAL), (quarter(a, 16, 0), MB_NORMAL)
    out["arch_bl"], out["arch_br"] = (quarter(a, 0, 16), MB_DOOR), (quarter(a, 16, 16), MB_DOOR)
    out["carving_wave"], out["carving_crown"] = (carving("wave"), MB_NORMAL), (carving("crown"), MB_NORMAL)
    out["column_top"], out["column_foot"] = (quarter(c, 0, 0), MB_NORMAL), (quarter(c, 0, 16), MB_NORMAL)
    out["mat"] = (mat(), MB_SOUTH_ARROW)
    for way, mb in STREAMS.items():
        for mask in range(16):
            sides = "".join(s for s, b in SIDES.items() if mask & b)
            out[f"stream{way}{sides}"] = (stream(way, sides), mb)
    return out


NAMES = {n: FIRST + OLD_METATILES + i for i, n in enumerate(parts())}


def light():
    """The temple's light, seen from the surface: two 32x32 frames of rings."""
    pal = [(115, 197, 164), (131, 205, 238), (180, 230, 248), (238, 255, 255)] + [(0, 0, 0)] * 12
    img = Image.new("P", (64, 32))
    img.putpalette([c for p in pal for c in p] + [0] * (768 - 48))
    d = ImageDraw.Draw(img)
    for f, grow in enumerate((0, 2)):
        o = f * 32
        for rx, ry, c in ((13 + grow // 2, 8 + grow // 2, 1), (9 + grow, 5 + grow // 2, 2), (4 + grow, 2 + grow // 2, 3)):
            d.ellipse((o + 15 - rx, 17 - ry, o + 16 + rx, 18 + ry), fill=c)
        for y in range(32):  # see-through toward the edge
            for x in range(32):
                if img.getpixel((o + x, y)) == 1 and (x + y) % 2 or img.getpixel((o + x, y)) == 2 and x % 2 and y % 2:
                    img.putpixel((o + x, y), 0)
    return img


def stacked(strip):
    """A row of 32x32 frames, put one under the other: a sprite's tiles are read row by row, frame by frame."""
    out = Image.new("P", (32, strip.width))
    out.putpalette(strip.getpalette())
    for i in range(strip.width // 32):
        out.paste(strip.crop((32 * i, 0, 32 * i + 32, 32)), (0, 32 * i))
    return out


def crown():
    """Four 32x32 frames. Closed it looks like a crown; open it's a cradle with a light in it. The last is the cradle, empty."""
    # 1 outline, 2-4 gold, 5-7 shell blue, 8-10 the egg, 11 glow, 12-13 marble, 14 shadow
    pal = [(115, 197, 164), (41, 41, 82), (156, 106, 41), (222, 172, 74), (255, 230, 139), (41, 98, 156), (82, 156, 205),
           (164, 222, 238), (49, 115, 213), (98, 180, 246), (213, 246, 255), (255, 255, 213), (238, 238, 246),
           (172, 180, 205), (98, 106, 148), (222, 65, 82)]
    img = Image.new("P", (128, 32))
    img.putpalette([c for p in pal for c in p] + [0] * (768 - 48))
    d = ImageDraw.Draw(img)
    # Each point of the crown: (left, right) at the band, and its tip. They lean out as it opens.
    points = [[((7, 12), (6, 9)), ((11, 16), (10, 6)), ((13, 18), (15, 3)), ((15, 20), (21, 6)), ((19, 24), (25, 9))],
              [((7, 11), (3, 9)), ((9, 13), (7, 6)), ((18, 22), (24, 6)), ((20, 24), (28, 9))],
              [((7, 11), (2, 13)), ((8, 12), (4, 7)), ((19, 23), (27, 7)), ((20, 24), (29, 13))]]
    points.append(points[2])
    for f in range(4):
        o = f * 32
        d.rounded_rectangle((o + 6, 25, o + 25, 31), 1, fill=12, outline=14)  # the stand
        d.rectangle((o + 7, 28, o + 24, 30), fill=13)
        if f in (1, 2):
            d.ellipse((o + (8 if f == 1 else 6), 3, o + (23 if f == 1 else 25), 24), fill=11)
        for (a, b), (tx, ty) in points[f]:
            d.polygon([(o + a, 21), (o + b, 21), (o + tx, ty)], fill=3, outline=1)
            for y in range(ty, 21):  # light on the left of each point, shade on the right
                gold = [x for x in range(32) if img.getpixel((o + x, y)) == 3]
                if len(gold) > 1:
                    img.putpixel((o + gold[0], y), 4)
                    img.putpixel((o + gold[-1], y), 2)
        for _, (tx, ty) in points[f]:  # a bead on every tip
            d.rectangle((o + tx - 1, ty - 2, o + tx + 1, ty), fill=6, outline=5)
            img.putpixel((o + tx, ty - 2), 7)
        if f in (1, 2):
            d.ellipse((o + 10, 8, o + 21, 23), fill=9, outline=5)
            d.pieslice((o + 11, 9, o + 20, 22), 20, 110, fill=8)
            d.ellipse((o + 12, 11, o + 14, 14), fill=10)
            d.rectangle((o + 15, 15, o + 16, 17), fill=15)  # MANAPHY's red heart
        d.rectangle((o + 7, 20, o + 24, 24), fill=3, outline=1)  # the band
        d.line((o + 8, 21, o + 23, 21), fill=4)
        d.line((o + 8, 23, o + 23, 23), fill=2)
        for x in (9, 12, 19, 22):
            img.putpixel((o + x, 22), 6)
        d.rectangle((o + 14, 21, o + 17, 23), fill=6, outline=5)
        img.putpixel((o + 15, 21), 7)
    return img


def main():
    (OUT / "palettes").mkdir(parents=True, exist_ok=True)
    ART.mkdir(parents=True, exist_ok=True)
    mb = behaviors()
    tiles = Tiles(Image.open(GYM / "tiles.png"))
    metatiles = GYM.joinpath("metatiles.bin").read_bytes()
    attrs = GYM.joinpath("metatile_attributes.bin").read_bytes()
    assert len(attrs) == OLD_METATILES * 2
    for name, (g, behavior) in parts().items():
        under = list(struct.unpack_from("<4H", metatiles, (UNDER[name] - FIRST) * 16)) if name in UNDER else None
        metatiles += struct.pack("<8H", *tiles.metatile(g, under))
        attrs += struct.pack("<H", 0x1000 | mb[behavior])  # LAYER_TYPE_COVERED: all under the player
    tiles.img.save(OUT / "tiles.png")
    OUT.joinpath("metatiles.bin").write_bytes(metatiles)
    OUT.joinpath("metatile_attributes.bin").write_bytes(attrs)
    for i in range(16):
        src, dst = GYM / f"palettes/{i:02d}.pal", OUT / f"palettes/{i:02d}.pal"
        shutil.copyfile(src, dst)
        rows = src.read_text().split("\n")
        if i == 7:
            for k, c in TRIM.items():
                rows[3 + k] = "%d %d %d" % c + ("\r" if rows[3 + k].endswith("\r") else "")
        elif i == WATER:
            rows[3:19] = ["%d %d %d\r" % c for c in COLORS.values()]
        else:
            continue
        dst.write_bytes("\n".join(r.rstrip("\r") + "\r" if r.strip() else r.rstrip("\r") for r in rows).encode())
    stacked(crown()).save(ART / "crown.png", bits=4)
    stacked(light()).save(ART / "light.png", bits=4)
    print(f"sea temple: {len(FREE_TILES) - len(tiles.free)} new tiles, {len(NAMES)} new metatiles")


if __name__ == "__main__":
    main()
