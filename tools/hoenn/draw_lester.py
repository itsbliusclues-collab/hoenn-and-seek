#!/usr/bin/env python3
"""Draw LESTER, the LOTTERY forger of LILYCOVE's DEPT. STORE (H61).

He's Emerald's GENTLEMAN made some thirty years younger: the white beard is
gone, there's brown hair under the hat, both eyes show, the belly is trimmed
off, and he wears his own colours. Only the pixels below are new; the hat,
the raised arm, the suit's folds and the cane are the GENTLEMAN's.

  battle pic   graphics/trainers/front_pics/gentleman.png        (64x64)
  overworld    graphics/object_events/pics/people/gentleman.png  (9 frames)

Aidan picked the green suit, clean-shaven (Dec 22 2026), so that's the default;
the other suits and the moustache are kept for the record.

Usage: draw_lester.py [--moustache] [--suit NAME] [--out DIR] [--mock FILE]
  writes DIR/lester_front_pic.png and DIR/lester_overworld.png (the frames
  stacked in one column, as the plain .png -> .4bpp rule needs), default
  DIR graphics/hoenn/people. --mock only draws the review sheet, with the
  GENTLEMAN next to every suit.
"""
import argparse
import os

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FRONT = os.path.join(ROOT, "graphics/trainers/front_pics/gentleman.png")
OVERWORLD = os.path.join(ROOT, "graphics/object_events/pics/people/gentleman.png")
DIGITS = "0123456789abcdef"

# Each suit: four cloth shades from light to dark, then the tie's (and the
# cane's) light and dark shade.
SUITS = {
    "green": [(98, 156, 123), (65, 123, 98), (49, 90, 74), (24, 49, 41), (238, 189, 74), (172, 115, 32)],
    "violet": [(148, 123, 189), (115, 90, 156), (82, 65, 123), (41, 32, 65), (238, 189, 74), (172, 115, 32)],
    "charcoal": [(139, 139, 156), (106, 106, 123), (74, 74, 90), (41, 41, 49), (222, 82, 74), (148, 41, 49)],
}
HAIR_LIGHT, HAIR_DARK = (172, 106, 57), (98, 57, 41)

# ---- battle pic. Palette slots: 1-3 skin, 4 brown (hair and the darkest skin
# line), 5-8 suit, 9 hair highlight (the GENTLEMAN never uses 9), a b e shirt,
# c d tie and cane, f black.
FACE_X, FACE_Y = 29, 15  # where the rows below start
FACE = [
    "49443334349424",
    "44f3333f339434",
    "41fe111fe24434",
    ".411111122344.",
    ".431311423ff..",
    "..4144432ff...",
    "..f422223f....",
]
# A pencil moustache: a thin line under the nose, over a plain mouth.
MOUSTACHE = {4: ".431444123ff..", 5: "..4113312ff..."}
# Trimming the legs cuts through his shoes, so they're drawn again: (x, y, row).
SHOES = [(34, 58, "f888f"), (33, 59, "f6668f"), (33, 60, "f8888f"), (33, 61, ".ffff."),
         (27, 59, "8668f."), (27, 60, "fffff.")]


def draw_front(moustache):
    src = Image.open(FRONT)
    im = src.copy()
    px = im.load()
    # The jacket's darkest folds borrow the skin line's brown (4), which would
    # clash with a coloured suit: from the collar down they become the suit's.
    for y in range(14, 64):
        for x in range(64):
            if px[x, y] == 4 and not (27 <= x < 29 and y < 17) and not (x >= 40 and 37 <= y <= 42):
                px[x, y] = 8
    for dy, row in enumerate(FACE):
        row = MOUSTACHE.get(dy, row) if moustache else row
        for dx, ch in enumerate(row):
            px[FACE_X + dx, FACE_Y + dy] = 0 if ch == "." else DIGITS.index(ch)
    # Slimmer: take columns out of the middle of each half and close the gap.
    # Rows 23+ lose three on the right, rows 28+ two on the left.
    out = im.copy()
    o = out.load()
    for y in range(23, 64):
        row = [px[x, y] for x in range(64)]
        row = row[:37] + row[40:] + [0, 0, 0]
        if y >= 28:
            row = [0, 0] + row[:28] + row[30:]
        for x in range(64):
            o[x, y] = row[x]
    for x, y, row in SHOES:
        for dx, ch in enumerate(row):
            o[x + dx, y] = 0 if ch == "." else DIGITS.index(ch)
    return out


def front_palette(suit):
    pal = Image.open(FRONT).getpalette()[:48]
    for slot, colour in zip((5, 6, 7, 8, 12, 13), SUITS[suit]):
        pal[slot * 3:slot * 3 + 3] = colour
    pal[4 * 3:4 * 3 + 3] = HAIR_DARK
    pal[9 * 3:9 * 3 + 3] = HAIR_LIGHT
    return pal


# ---- overworld. Palette slots: 1-4 skin, 5 shirt, 6 7 hair (the GENTLEMAN's
# greys), 8-a hatband and tie, b-d suit, f black. The head is the same in every
# frame of a direction, one pixel lower in the walking frames.
# (first row in the standing frame, the rows)
HEAD_DOWN = (18, [".42722f22f22724.",
                  "..472222222274..",
                  "...4322222234..."])
CHIN_DOWN = "433334"  # row 21, columns 5-10: between the shoulders
HEAD_LEFT = (17, ["..433dddddd667..",
                  "..423f32766677..",
                  "..422222713667..",
                  "...3222272377...",
                  "....43333377...."])
HAIR_UP = {5: 6, 6: 7, 7: 7}  # the back of the head: grey to brown
DOWN, UP, LEFT = (0, 3, 4), (1, 5, 6), (2, 7, 8)


def draw_overworld(moustache):
    src = Image.open(OVERWORLD)
    col = Image.new("P", (16, 32 * 9))
    for f in range(9):
        col.paste(src.crop((f * 16, 0, f * 16 + 16, 32)), (0, f * 32))
    px = col.load()

    def put(frame, y, row, x0=0):
        for dx, ch in enumerate(row):
            if ch != ".":
                px[x0 + dx, frame * 32 + y] = DIGITS.index(ch)

    for f in range(9):
        step = 1 if f >= 3 else 0
        if f in DOWN:
            for i, row in enumerate(HEAD_DOWN[1]):
                put(f, HEAD_DOWN[0] + step + i, row)
            put(f, 21 + step, CHIN_DOWN, 5)
            if moustache:
                put(f, 20 + step, "4444", 6)
        elif f in LEFT:
            for i, row in enumerate(HEAD_LEFT[1]):
                put(f, HEAD_LEFT[0] + step + i, row)
            if moustache:
                put(f, 20 + step, "44", 4)
        else:
            for y in range(18 + step, 23 + step):
                for x in range(16):
                    px[x, f * 32 + y] = HAIR_UP.get(px[x, f * 32 + y], px[x, f * 32 + y])
    return col


def overworld_palette(suit):
    pal = Image.open(OVERWORLD).getpalette()[:48]
    light, mid, dark, darkest, tie, tie_dark = SUITS[suit]
    for slot, colour in ((6, HAIR_LIGHT), (7, HAIR_DARK), (8, tie), (9, tie_dark),
                         (10, tuple(c // 2 for c in tie_dark)), (11, light), (12, dark), (13, darkest)):
        pal[slot * 3:slot * 3 + 3] = colour
    return pal


def coloured(im, pal):
    im = im.copy()
    im.putpalette(list(pal) + [0] * (768 - len(pal)))
    return im


def mock(path):
    """GENTLEMAN, then each suit clean-shaven (top) and with a moustache."""
    s = 4
    bg = (232, 232, 224)
    sheet = Image.new("RGB", (4 * 64 * s, 2 * 104 * s), bg)

    def paste(im, x, y):
        rgba = im.convert("RGBA")
        mask = im.point([0] + [255] * 255, "L")
        size = (im.width * s, im.height * s)
        sheet.paste(rgba.convert("RGB").resize(size, 0), (x * s, y * s), mask.resize(size, 0))

    def figure(front, col, x, y):
        paste(front, x, y)
        for i, f in enumerate((0, 2, 1, 3)):
            paste(col.crop((0, f * 32, 16, f * 32 + 32)), x + i * 16, y + 66)

    old = Image.open(OVERWORLD)
    col = Image.new("P", (16, 32 * 9))
    col.putpalette(old.getpalette())
    for f in range(9):
        col.paste(old.crop((f * 16, 0, f * 16 + 16, 32)), (0, f * 32))
    figure(Image.open(FRONT), col, 0, 0)
    for i, suit in enumerate(SUITS):
        for m in (0, 1):
            figure(coloured(draw_front(m), front_palette(suit)),
                   coloured(draw_overworld(m), overworld_palette(suit)), (i + 1) * 64, m * 104)
    sheet.save(path)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--moustache", action="store_true")
    ap.add_argument("--suit", choices=SUITS, default="green")
    ap.add_argument("--out", default=os.path.join(ROOT, "graphics/hoenn/people"))
    ap.add_argument("--mock")
    a = ap.parse_args()
    if a.mock:
        return mock(a.mock)
    coloured(draw_front(a.moustache), front_palette(a.suit)).save(
        os.path.join(a.out, "lester_front_pic.png"), bits=4)
    coloured(draw_overworld(a.moustache), overworld_palette(a.suit)).save(
        os.path.join(a.out, "lester_overworld.png"), bits=4)


if __name__ == "__main__":
    main()
