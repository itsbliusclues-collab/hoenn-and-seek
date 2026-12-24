#!/usr/bin/env python3
"""Hoenn & Seek H69: the stolen ORBS' art (Dec 23).

  BLAZE, RIPTIDE   TEAM MAGMA's and TEAM AQUA's die-hards: the admins' battle pictures
                   and the members' walking sprites in darker colors (Aidan and Brock
                   approved "the admins' pictures in darker colors")
  drill            the huge drill at the end of the hideout's old dig, 64x64, seen from
                   behind: it points up at the glowing wall
  orb_red, orb_blue  an ORB on its stand, 16x16
  buoy             the marker AQUA leaves over ROUTE 129's dive spot, 16x16, two frames
  tiles            stands, steam vents and the glowing crack: 8x8 tiles that go in blank
                   places of the Lavaridge and Pacifidlog tilesets, with their metatiles

Writes graphics/hoenn/orbs/*.png and patches the two tilesets (tiles.png, metatiles.bin,
metatile_attributes.bin). Running it again gives the same files.

Usage: draw_orbs_art.py
"""
import struct
from pathlib import Path

from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "graphics/hoenn/orbs"
CLEAR = (115, 197, 164)

# Darker clothes, palette number -> color. Skin, outlines and the BALL stay.
BLAZE_FRONT = {12: (148, 40, 48), 13: (106, 20, 34), 10: (66, 10, 24), 11: (238, 148, 49),
               5: (82, 78, 86), 6: (57, 53, 62), 8: (33, 29, 37)}
BLAZE_WALK = {8: (156, 41, 49), 9: (106, 16, 33), 10: (57, 8, 24), 5: (238, 148, 49), 6: (197, 98, 24)}
RIPTIDE_FRONT = {5: (74, 123, 139), 6: (33, 74, 98), 7: (16, 41, 66), 8: (24, 24, 41)}
RIPTIDE_WALK = {5: (74, 123, 139), 6: (24, 53, 82), 7: (8, 16, 33), 11: (156, 172, 180), 12: (82, 98, 115)}


def save16(im, path):
    """A 16-color PNG, so its .gbapal is one palette and not sixteen."""
    im.putpalette(im.getpalette()[:48])
    im.save(path, bits=4)


def recolor(src, dst, swaps):
    im = Image.open(ROOT / src)
    pal = im.getpalette()[:48]
    for k, rgb in swaps.items():
        pal[k * 3:k * 3 + 3] = rgb
    im.putpalette(pal + [0] * (768 - len(pal)))
    save16(im, OUT / dst)


def column(name):
    """The game reads our people as frames in one column (as graphics/hoenn/people does)."""
    im = Image.open(OUT / name)
    n = im.width // 16
    out = Image.new("P", (16, 32 * n))
    out.putpalette(im.getpalette())
    for i in range(n):
        out.paste(im.crop((i * 16, 0, i * 16 + 16, 32)), (0, i * 32))
    save16(out, OUT / name)


class Pic:
    """A small indexed picture drawn by palette number."""
    def __init__(self, w, h, pal):
        self.im = Image.new("P", (w, h), 0)
        flat = [c for rgb in pal for c in rgb]
        self.im.putpalette(flat + [0] * (768 - len(flat)))
        self.d = ImageDraw.Draw(self.im)

    def rect(self, x0, y0, x1, y1, c): self.d.rectangle((x0, y0, x1, y1), fill=c)
    def dot(self, x, y, c): self.im.putpixel((x, y), c)
    def rows(self, x, y, rows, key):
        for j, r in enumerate(rows):
            for i, ch in enumerate(r):
                if ch in key: self.im.putpixel((x + i, y + j), key[ch])


def drill():
    pal = [CLEAR, (33, 29, 37), (74, 74, 90), (115, 115, 131), (164, 164, 180), (213, 213, 222),
           (90, 12, 26), (148, 28, 41), (205, 57, 57), (57, 49, 49), (98, 86, 82), (238, 123, 41),
           (255, 213, 90), (222, 172, 41), (246, 246, 246), (0, 0, 0)]
    p = Pic(64, 64, pal)
    K, S1, S2, S3, S4, R1, R2, R3, T1, T2, OR, GL, YE, WH = 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14
    # the cone: narrows to a glowing tip at the wall, with a spiral cut round it
    for y in range(0, 27):
        half = 1 + (y * 14) // 26
        for x in range(32 - half, 32 + half):
            t = (x - (32 - half)) / (2 * half)
            c = S4 if .18 < t < .38 else S3 if t < .55 else S2 if t < .8 else S1
            groove = (y * 2 + (x - 32)) % 12
            if y > 3 and groove in (0, 1): c = S1 if t < .7 else K
            if y > 3 and groove == 2: c = WH if .15 < t < .45 else c
            if y < 4: c = GL if t < .6 else OR
            p.dot(x, y, c)
        p.dot(32 - half - 1, y, K); p.dot(32 + half, y, K)
    # collar
    p.rect(15, 26, 48, 31, K); p.rect(16, 27, 47, 30, S2); p.rect(16, 27, 47, 27, S4); p.rect(16, 30, 47, 30, S1)
    for x in range(18, 47, 5): p.rect(x, 28, x + 1, 29, K)
    # treads
    for x0 in (5, 48):
        p.rect(x0, 30, x0 + 10, 61, K); p.rect(x0 + 1, 31, x0 + 9, 60, T1)
        for y in range(31, 61, 4): p.rect(x0 + 1, y, x0 + 9, y + 1, T2)
        p.rect(x0 + 4, 31, x0 + 5, 60, T1)
    # hull
    p.rect(14, 32, 49, 60, K); p.rect(15, 33, 48, 59, R2)
    p.rect(15, 33, 48, 35, R3); p.rect(15, 33, 17, 59, R3); p.rect(46, 36, 48, 59, R1); p.rect(15, 57, 48, 59, R1)
    # hazard stripe
    p.rect(18, 37, 45, 41, K)
    for x in range(18, 46):
        for y in range(38, 41):
            p.dot(x, y, YE if ((x + y) // 3) % 2 else K)
    # hatch with MAGMA's mark
    p.rect(22, 43, 41, 56, K); p.rect(23, 44, 40, 55, S2); p.rect(23, 44, 40, 44, S4); p.rect(23, 55, 40, 55, S1)
    p.rows(26, 46, ["....KKKK....", "..KKKKKKKK..", ".KKK....KKK.", ".KK.KKKK.KK.", "KKK.K..K.KKK", "KK..K..K..KK", "KK.KK..KK.KK", "KK.K....K.KK"],
           {"K": R1})
    # exhausts and lamps
    for x in (18, 43):
        p.rect(x - 1, 44, x + 2, 55, K); p.rect(x, 45, x + 1, 54, S3); p.rect(x, 45, x + 1, 46, OR)
    save16(p.im, OUT / "drill.png")


def orb(name, dark, mid, light, glow):
    p = Pic(16, 16, [CLEAR, (24, 24, 33), dark, mid, light, (255, 255, 255), glow] + [(0, 0, 0)] * 9)
    p.rows(3, 0, [
        "...KKKK...",
        ".KKmmmmKK.",
        ".KmllmmmK.",
        "KmlwwlmmmK",
        "KmlwwlmmdK",
        "KmmllmmgdK",
        "KmmmmmggdK",
        ".KmmmggdK.",
        ".KKdddddK.",
        "...KKKK..."], {"K": 1, "d": 2, "m": 3, "l": 4, "w": 5, "g": 6})
    save16(p.im, OUT / name)


def buoy():
    p = Pic(16, 32, [CLEAR, (24, 32, 49), (156, 33, 41), (222, 66, 57), (255, 131, 106), (197, 205, 213),
                     (255, 255, 255), (255, 222, 90), (164, 205, 246)] + [(0, 0, 0)] * 7)
    art = ["......KK........", ".....KYYK.......", ".....KYYK.......", "......KK........", ".....KRRK.......", ".....KRRK.......",
           "....KRRRDK......", "....KWWWGK......", "...KRRRRDDK.....", "...KLRRRRDK.....", "..KLRRRRRDDK....", "..KKKKKKKKKK....",
           ".bbKRRRRDKbbb...", "b..bbKKKKbb..b..", "..bb......bb....", "................"]
    key = dict(K=1, D=2, R=3, L=4, G=5, W=6, Y=7, b=8)
    p.rows(1, 0, [r[:15] for r in art], key)
    p.rows(1, 17, [r[:15] for r in art[:15]], key)      # it bobs one pixel lower
    save16(p.im, OUT / "buoy.png")


# ---- tiles -------------------------------------------------------------------
# name: (rows of 16 characters, 16 or 32 high, {character: palette number}, palette slot)
VENT = ["................", "................", "................", "....aabbbbaa....", "..aabccccccbaa..", ".aabcddddddcbaa.",
        ".abcddeeeeddcba.", ".abcdeeeeeedcba.", ".abcdeeeeeedcba.", ".abcddeeeeddcba.", ".aabcddddddcbaa.", "..aabccccccbaa..",
        "....aabbbbaa....", "................", "................", "................"]


def cloud(puffs):
    """16 rows of steam: round puffs (x, y, radius), lit from the top left. The outermost
    ones run over the tile's sides, so a row of vents reads as one wall of steam."""
    grid = [["."] * 16 for _ in range(16)]
    for px, py, r in puffs:
        for y in range(16):
            for x in range(16):
                dx, dy = x + .5 - px, y + .5 - py
                if dx * dx + dy * dy <= r * r:
                    lit = (dx + 1.4 * dy) / r  # -1.7 on the lit side, 1.7 in the shade
                    grid[y][x] = "w" if lit < .35 else "l" if lit < .95 else "m"
    return ["".join(row) for row in grid]


STEAM = [cloud([(8, 12, 4), (2, 8, 4.5), (14, 9, 4.5), (8, 7.5, 5), (5, 4, 3.2), (11.5, 4.5, 2.8)]),
         cloud([(8, 12.5, 3.6), (1.5, 9.5, 4), (14.5, 7.5, 4.5), (8, 8.5, 5), (10.5, 3.6, 3.2), (4.5, 5.5, 3)])]
CRACK_L = ["................", "..........o.....", "...........o....", "...........oy...", "............oyo.", "......o......oyy",
           ".......oo.....oy", ".........oyo..oy", "...........oyyyw", ".............oyw", "...........ooyyw", ".........oyo.oyy",
           ".......oo.....oy", "............o.oy", "...........o...o", "................"]
CRACK_M = ["....o......o....", "....oy....yo....", ".o...oy..yo...o.", "..oy..oyyo..yo..", "...oyyoywyoyyo..", "yoo..oywwyo.oooy",
           "yyyoooywwyoooyyy", "ywwyyyywwyyyywwy", "wwwwwwwwwwwwwwww", "ywwyyyywwyyyywwy", "yyyoooywwyoooyyy", "yoo..oywwyo..ooy",
           "...oyyoywyoyyo..", "..oy..oyyo..yo..", ".o...oy..yo...o.", "....o......o...."]
STAND = ["................", "................", "................", "................", "................", "................",
         "..KKKKKKKKKKKK..", ".KhhhhhhhhhhhhK.", ".KhllllllllllmK.", "..KKmmmmmmmmKK..", "....KlllmmdK....", "....KlllmmdK....",
         "...KKllmmmdKK...", "..KhllllmmmmdK..", "..KKKKKKKKKKKK..", "................"]


def add_metatiles(tileset, tiles, first, items):
    """items: (rows, key, palette, under): the picture goes in blank tiles, drawn over the
    metatile `under` (its bottom layer stays). The new metatiles go at number `first`, the tileset's end."""
    base = ROOT / "data/tilesets/secondary" / tileset
    im = Image.open(base / "tiles.png")
    meta = bytearray((base / "metatiles.bin").read_bytes()[:first * 16])
    attr = bytearray((base / "metatile_attributes.bin").read_bytes()[:first * 2])
    free = iter(tiles)
    for rows, key, pal, under, behavior in items:
        words = list(struct.unpack_from("<4H", meta, under * 16))
        for q in range(4):
            t = next(free)
            for y in range(8):
                for x in range(8):
                    ch = rows[(q // 2) * 8 + y][(q % 2) * 8 + x]
                    im.putpixel((t % 16 * 8 + x, t // 16 * 8 + y), key.get(ch, 0))
            words.append(pal << 12 | (512 + t))
        meta += struct.pack("<8H", *words)
        # the same behavior and layer type as the ground under it, drawn below people
        attr += struct.pack("<H", behavior if behavior is not None else struct.unpack_from("<H", attr, under * 2)[0])
    im.save(base / "tiles.png")
    (base / "metatiles.bin").write_bytes(meta)
    (base / "metatile_attributes.bin").write_bytes(attr)


COVERED = 1 << 12  # METATILE_LAYER_TYPE_COVERED: both layers under people


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    pics, walk = "graphics/trainers/front_pics/", "graphics/object_events/pics/people/"
    recolor(pics + "magma_admin.png", "blaze_front_pic.png", BLAZE_FRONT)
    recolor(pics + "aqua_admin_m.png", "riptide_front_pic.png", RIPTIDE_FRONT)
    recolor(walk + "team_magma/magma_member_m.png", "blaze_overworld.png", BLAZE_WALK)
    recolor(walk + "team_aqua/aqua_member_m.png", "riptide_overworld.png", RIPTIDE_WALK)
    column("blaze_overworld.png"); column("riptide_overworld.png")
    drill()
    orb("orb_red.png", (123, 16, 24), (205, 41, 41), (255, 131, 98), (255, 180, 66))
    orb("orb_blue.png", (16, 41, 131), (41, 98, 213), (115, 189, 255), (90, 238, 255))
    buoy()
    stand_gray = dict(K=8, h=4, l=5, m=6, d=7)
    crack_key = dict(o=6, y=12, w=15)
    mirror = [r[::-1] for r in CRACK_L]
    WALL, FLOOR = 0x274 - 0x200, 0x308 - 0x200
    # Lavaridge 0x3b9 vent, 0x3ba-0x3bc the crack, 0x3bd the drill's clamp
    add_metatiles("lavaridge", list(range(408, 416)) + list(range(424, 432)) + list(range(441, 445)), 441, [
        (VENT, dict(a=9, b=12, c=13, d=14, e=8), 11, FLOOR, COVERED | 8),
        (CRACK_L, crack_key, 6, WALL, None), (CRACK_M, crack_key, 6, WALL, None), (mirror, crack_key, 6, WALL, None),
        (STAND, stand_gray, 8, FLOOR, COVERED | 8)])
    # 0x3be, 0x3bf the vent blowing: two steps of a cloud, drawn over
    # people (src/hoenn_stories_orbs.c takes turns between them)
    steam_key = dict(w=1, l=2, m=4)
    add_metatiles("lavaridge", list(range(450, 456)) + [457, 458], 0x1be, [
        (rows, steam_key, 3, FLOOR, 8) for rows in STEAM])
    # Pacifidlog 0x2cb the shrine's stand
    add_metatiles("pacifidlog", list(range(384, 388)), 203, [
        (STAND, dict(K=8, h=2, l=3, m=4, d=5), 8, 0x279 - 0x200, COVERED | 8)])


if __name__ == "__main__":
    main()
