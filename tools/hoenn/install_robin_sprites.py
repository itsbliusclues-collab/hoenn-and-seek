#!/usr/bin/env python3
"""Hoenn & Seek 2.3 K11: ROBIN's sprites, from the artists' sheet.

Credits (free to use with credit; CREDITS.md and the credits pages list them
too): RichardPT and Remer, "Pokemon Sun Boy Protagonist in Gen. 3 Style."
(DeviantArt). Aidan picked it for ROBIN on Dec 22: one androgynous look, the
same whoever you play as.

Source, committed as it was downloaded: hoenn-docs/2.3-mockups/robin/
  robin_richardpt_remer.png   one sheet, everything we use drawn at 2x: the
                              trainer pic, five back pics in a row (the order
                              FireRed's RED and LEAF use) and the walking
                              frames (16x24 each: rows down, left, right, up;
                              columns stand, step, stand, step). The sheet also
                              has running, surfing, biking and fishing frames,
                              which an NPC never needs.

Writes graphics/hoenn/robin/ (each its own 16-colour palette, index 0 clear):
  robin_front_pic.png   64x64. The artists' 15 colours, untouched.
  robin_back_pic.png    5 frames of 64x64 stacked vertically (13 colours,
                        untouched), for the tag battles on ROUTE 22. The game
                        plays them with sBackAnims_Kanto, like LEAF's.
  robin_overworld.png   9 frames of 16x32 stacked vertically, in the order
                        HnS's 16x32 NPCs use (sAnimTable_Standard): face down,
                        up, left, walk down x2, up x2, left x2 (right is left
                        mirrored). The 19 colours become 15 with the friends'
                        reducer (import_friend_pics.py's rule: the pair whose
                        merge changes the least goes first).

Usage: tools/hoenn/install_robin_sprites.py   (no arguments)
"""
import os
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from import_friend_pics import TRANSPARENT, lab  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC = os.path.join(ROOT, "hoenn-docs/2.3-mockups/robin/robin_richardpt_remer.png")
OUT = os.path.join(ROOT, "graphics/hoenn/robin")

# Where things are on the sheet, in its own (2x) pixels.
FRONT = (132, 0)                  # 33x64 once halved; centred on 64x64
FRONT_WIDTH = 33
BACKS = [(228, 0), (356, 0), (484, 0), (612, 0), (740, 0)]
WALK_TOP, WALK_W, WALK_H = 132, 32, 48
# HnS frame -> (row, column) of the walking frames.
FRAMES = [(0, 0), (3, 0), (1, 0), (0, 1), (0, 3), (3, 1), (3, 3), (1, 1), (1, 3)]
DROP = 10  # a 24-high frame's place in the 32-high one: feet on row 30, like HnS's people


def halve(sheet, x, y, w, h):
    """The w x h picture drawn at 2x at (x, y). The fourth back pic sits one
    pixel lower on the sheet than its neighbours, so find the row where every
    2x2 block is one colour instead of assuming it."""
    for dy in (0, 1):
        box = sheet.crop((x, y + dy, x + 2 * w, y + dy + 2 * h))
        small = box.resize((w, h), Image.NEAREST)
        if dy:  # the last row reads past the pic's own bottom edge: repeat the one above
            small.paste(small.crop((0, h - 2, w, h - 1)), (0, h - 1))
            whole = h - 1
        else:
            whole = h
        if small.crop((0, 0, w, whole)).resize((2 * w, 2 * whole), Image.NEAREST).tobytes() \
                == box.crop((0, 0, 2 * w, 2 * whole)).tobytes():
            return small
    raise SystemExit(f"({x},{y}): not drawn at 2x")


def save16(im, path):
    """An RGBA picture as an indexed PNG with at most 15 colours + index 0."""
    px = [im.getpixel((x, y)) for y in range(im.height) for x in range(im.width)]
    count = {}
    for p in px:
        if p[3]:
            count[p[:3]] = count.get(p[:3], 0) + 1
    before = len(count)
    groups = {c: (n, [c]) for c, n in count.items()}  # kept colour -> (pixels, members)
    while len(groups) > 15:
        keys = sorted(groups)
        _, a, b = min((sum((p - q) ** 2 for p, q in zip(lab(a), lab(b)))
                       * min(groups[a][0], groups[b][0]), a, b)
                      for i, a in enumerate(keys) for b in keys[i + 1:])
        (na, ma), (nb, mb) = groups.pop(a), groups.pop(b)
        groups[a if na >= nb else b] = (na + nb, ma + mb)
    order = sorted(groups, key=lambda c: (-groups[c][0], c))
    index = {m: i + 1 for i, c in enumerate(order) for m in groups[c][1]}
    out = Image.frombytes("P", im.size, bytes(index[p[:3]] if p[3] else 0 for p in px))
    pal = list(TRANSPARENT) + [v for c in order for v in c]
    out.putpalette(pal + [0] * (48 - len(pal)))
    out.save(path, bits=4)
    print(f"{os.path.basename(path)}: {before} colours -> {len(order)}")


def main():
    os.makedirs(OUT, exist_ok=True)
    sheet = Image.open(SRC).convert("RGBA")

    front = Image.new("RGBA", (64, 64))
    front.paste(halve(sheet, *FRONT, FRONT_WIDTH, 64), ((64 - FRONT_WIDTH) // 2, 0))
    save16(front, os.path.join(OUT, "robin_front_pic.png"))

    back = Image.new("RGBA", (64, 64 * len(BACKS)))
    for f, (x, y) in enumerate(BACKS):
        back.paste(halve(sheet, x, y, 64, 64), (0, 64 * f))
    save16(back, os.path.join(OUT, "robin_back_pic.png"))

    walk = Image.new("RGBA", (16, 32 * len(FRAMES)))
    for f, (r, c) in enumerate(FRAMES):
        frame = halve(sheet, WALK_W * c, WALK_TOP + WALK_H * r, 16, 24)
        # the 24 rows end in two empty ones, which would fall outside the 32
        walk.paste(frame.crop((0, 0, 16, 32 - DROP)), (0, 32 * f + DROP))
    save16(walk, os.path.join(OUT, "robin_overworld.png"))


if __name__ == "__main__":
    main()
