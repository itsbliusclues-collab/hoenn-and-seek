#!/usr/bin/env python3
"""Hoenn & Seek: KESSLER's sprites (ROCKET's chief scientist, K5), from OgJazz's art.

Credit: both sprites are OgJazz's (DeviantArt), drawn as Team Rocket's DR. ZAGER.
CREDITS.md and the credits pages (data/hoenn/credits.json) name them.

Sources, committed as Aidan sent them (Dec 22): hoenn-docs/2.3-mockups/kessler/
  kessler_trainer_ogjazz.png    the battle sprite: 64x64 drawn at 2x, 23 colours
  kessler_overworld_ogjazz.png  the "base sprite": 16 frames of 16x24 drawn at 2x,
                                rows down, left, right, up; columns stand, step,
                                stand, step; 15 colours

Writes graphics/hoenn/kessler/:
  kessler_front_pic.png   64x64, 15 colours + transparent (index 0). Near-identical
                          shades are merged by hand (GROUPS below).
  kessler_overworld.png   12 frames of 16x32 stacked vertically. The first nine are
                          in the order every 16x32 person uses (sAnimTable_Standard:
                          face down, up, left, walk down x2, up x2, left x2). The
                          last three are face right and walk right x2: he wears a
                          monocle on one eye only, so his right side isn't his left
                          side mirrored, and sAnimTable_Kessler shows these instead.

Usage: tools/hoenn/install_kessler_sprites.py   (no arguments)
"""
import os

from PIL import Image

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC = os.path.join(ROOT, "hoenn-docs/2.3-mockups/kessler")
OUT = os.path.join(ROOT, "graphics/hoenn/kessler")

BACKDROP = (115, 197, 164)  # HnS's usual index-0 green, never drawn
# (palette colour, original colours it stands for); index = place + 1.
GROUPS = [
    ((0, 0, 0), [(35, 35, 26)]),                                     # outline
    ((79, 70, 62), []),                                              # trousers
    ((121, 104, 96), []),                                            # trousers, light
    ((96, 62, 53), [(104, 70, 70), (73, 44, 37), (86, 55, 46)]),     # shoes, skin outline
    ((135, 129, 108), [(126, 122, 108)]),                            # hair, dark
    ((165, 157, 127), []),                                           # hair
    ((189, 180, 149), []),                                           # hair, light
    ((185, 137, 104), [(201, 104, 62)]),                             # skin, dark
    ((225, 178, 145), [(233, 178, 145)]),                            # skin
    ((248, 217, 201), []),                                           # skin, light
    ((114, 17, 137), [(93, 3, 114), (119, 28, 141)]),                # cravat
    ((164, 173, 189), [(145, 145, 137), (121, 121, 145), (70, 70, 96)]),  # coat, folds and hem
    ((193, 201, 217), [(185, 193, 201)]),                            # coat
    ((209, 209, 201), []),                                           # coat, warm grey
    ((255, 255, 255), [(248, 248, 248)]),                            # coat, light
]
# Overworld frame -> (row, column) of the source sheet.
FRAMES = [(0, 0), (3, 0), (1, 0), (0, 1), (0, 3), (3, 1), (3, 3), (1, 1), (1, 3),
          (2, 0), (2, 1), (2, 3)]
DROP = 8  # a 16x24 frame sits at the bottom of its 16x32 one, like JENNY's


def half_size(name, size):
    """The source at the size it was drawn (each of its pixels is a 2x2 block)."""
    src = Image.open(os.path.join(SRC, name)).convert("RGBA")
    assert src.size == (size[0] * 2, size[1] * 2), f"{name}: {src.size}"
    return src.resize(size, Image.NEAREST)


def indexed(im, index):
    """RGBA -> 16-colour indexed; index maps a colour to its palette place."""
    out = Image.new("P", im.size, 0)
    px = out.load()
    for y in range(im.height):
        for x in range(im.width):
            r, g, b, a = im.getpixel((x, y))
            if a:
                px[x, y] = index[(r, g, b)]
    return out


def save16(im, colours, path):
    pal = [v for c in [BACKDROP] + colours for v in c]
    assert len(pal) == 48, f"{path}: {len(pal) // 3} colours"
    im.putpalette(pal)
    im.save(path, bits=4)


def front_pic():
    index = {c: i + 1 for i, (colour, others) in enumerate(GROUPS) for c in [colour] + others}
    pic = indexed(half_size("kessler_trainer_ogjazz.png", (64, 64)), index)
    save16(pic, [colour for colour, _ in GROUPS], os.path.join(OUT, "kessler_front_pic.png"))


def overworld():
    sheet = half_size("kessler_overworld_ogjazz.png", (64, 96))
    colours = sorted({p[:3] for _, p in sheet.getcolors() if p[3]})
    small = indexed(sheet, {c: i + 1 for i, c in enumerate(colours)})
    tall = Image.new("P", (16, 32 * len(FRAMES)), 0)
    for f, (r, c) in enumerate(FRAMES):
        tall.paste(small.crop((16 * c, 24 * r, 16 * c + 16, 24 * r + 24)), (0, 32 * f + DROP))
    save16(tall, colours, os.path.join(OUT, "kessler_overworld.png"))


def main():
    os.makedirs(OUT, exist_ok=True)
    front_pic()
    overworld()
    print(f"kessler: front pic (15 colours) + {len(FRAMES)} overworld frames")


if __name__ == "__main__":
    main()
