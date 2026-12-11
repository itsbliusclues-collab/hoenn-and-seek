#!/usr/bin/env python3
"""Draw the Squirtle Squad leader's overworld sprite: SQUIRTLE with sunglasses.

The leader is HnS's own SQUIRTLE overworld sheet (graphics/pokemon/squirtle/
overworld.png, six 32x32 frames: down, down, up, up, left, left) with a pair
of black sunglasses painted over the eyes. The pixels below are the only
changes; everything else, palette included, is SQUIRTLE's, so the leader
looks like the rest of the squad apart from its shades.

Usage: draw_squad_leader.py [OUT.png] [--mock MOCK.png]
  OUT.png      default graphics/hoenn/squad/leader_overworld.png: the six frames
               stacked in one 32-pixel-wide column (so the plain .png -> .4bpp
               rule gives the frame order), in SQUIRTLE's normal overworld
               palette (graphics/pokemon/squirtle/overworld_normal.pal), which
               its .gbapal is made from
  --mock FILE  a review sheet: normal and leader frames side by side, x4
"""
import argparse
import os
import sys

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = os.path.join(ROOT, "graphics/pokemon/squirtle/overworld.png")
PAL = os.path.join(ROOT, "graphics/pokemon/squirtle/overworld_normal.pal")
OUT = os.path.join(ROOT, "graphics/hoenn/squad/leader_overworld.png")

BLACK = 5   # palette index 5 is 0 0 0
SHINE = 7   # 184 184 184, a glint on the lens

# (frame, x, y, palette index), x/y inside the 32x32 frame
FACING_DOWN = [
    # a bar across both eyes with a glint on each lens
    (10, 21, BLACK), (11, 21, BLACK), (12, 21, SHINE), (13, 21, BLACK),
    (14, 21, BLACK), (15, 21, BLACK), (16, 21, BLACK), (17, 21, BLACK),
    (18, 21, SHINE), (19, 21, BLACK), (20, 21, BLACK),
    (11, 22, BLACK), (12, 22, BLACK), (13, 22, BLACK),
    (17, 22, BLACK), (18, 22, BLACK), (19, 22, BLACK),
]
FACING_UP = [
    # only the arms show behind the head
    (10, 21, BLACK), (20, 21, BLACK),
]
FACING_LEFT = [
    # the near lens and an arm back to the ear
    (11, 20, BLACK), (12, 20, SHINE), (13, 20, BLACK), (14, 20, BLACK),
    (15, 20, BLACK), (16, 20, BLACK),
    (11, 21, BLACK), (12, 21, BLACK), (13, 21, BLACK),
]
EDITS = {0: FACING_DOWN, 1: FACING_DOWN, 2: FACING_UP, 3: FACING_UP,
         4: FACING_LEFT, 5: FACING_LEFT}


def draw():
    src = Image.open(SRC)
    out = src.copy()
    for frame, pixels in EDITS.items():
        for x, y, c in pixels:
            out.putpixel((frame * 32 + x, y), c)
    return src, out


def column(sheet):
    """The six frames stacked top to bottom, in SQUIRTLE's normal palette."""
    col = Image.new("P", (32, 32 * 6))
    for f in range(6):
        col.paste(sheet.crop((f * 32, 0, f * 32 + 32, 32)), (0, f * 32))
    rgb = []
    for line in open(PAL).read().split("\n")[3:19]:
        rgb += [int(v) for v in line.split()]
    col.putpalette(rgb)
    return col


def mock(src, out, path, scale=4):
    pal = src.getpalette()
    w, h = src.size
    sheet = Image.new("RGB", (w * scale + 16, h * scale * 2 + 24), (255, 255, 255))
    for i, im in enumerate((src, out)):
        rgb = im.convert("RGBA")
        bg = Image.new("RGBA", rgb.size, (152, 208, 160, 255))
        # index 0 is transparent in game: show it as grass
        px = im.load()
        rp = rgb.load()
        for y in range(h):
            for x in range(w):
                if px[x, y] == 0:
                    rp[x, y] = (0, 0, 0, 0)
        bg.alpha_composite(rgb)
        sheet.paste(bg.convert("RGB").resize((w * scale, h * scale), Image.NEAREST),
                    (8, 8 + i * (h * scale + 8)))
    sheet.save(path)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out", nargs="?", default=OUT)
    ap.add_argument("--mock")
    a = ap.parse_args()
    src, out = draw()
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    column(out).save(a.out)
    if a.mock:
        mock(src, out, a.mock)


if __name__ == "__main__":
    sys.exit(main())
