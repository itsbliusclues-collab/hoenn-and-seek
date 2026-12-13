#!/usr/bin/env python3
"""Draw the armored MEWTWO's overworld sheet (Bryan, Dec 12) over MEWTWO's own.

The first armored overworld was cleaned up from a JPEG preview of othienka's art
and came out noisy, with frames of different sizes. This one is drawn over
graphics/pokemon/mewtwo/overworld.png, frame by frame, so it has MEWTWO's size,
outline and animation, and takes othienka's design (front pic in
graphics/pokemon/mewtwo/armored/front.png) as the model: a grey helmet with two
horns swept up and back and a ridge down the middle, a dark visor with blue
eyes, a chest plate and shoulder plates, gauntlets and greaves, pale thighs,
and MEWTWO's purple belly and tail left uncovered.

How: each frame is MEWTWO's pixels recoloured by body part (helmet, armor,
skin, purple; the parts are row ranges per view, plus a few hand-placed
pixels), then hand-drawn pixels on top (horns, ridge, visor, plate lines).
Frames 0-1 face down, 2-3 up, 4-5 left (the engine flips them for right).

Writes graphics/pokemon/mewtwo/armored/overworld.png and overworld_normal.pal
(and a shiny palette with the armor in dark blue-grey).
    python3 tools/hoenn/draw_armored_mewtwo_ow.py [--mock OUT.png]
"""
import os
import sys

from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
SRC = os.path.join(ROOT, "graphics/pokemon/mewtwo/overworld.png")
OUT_DIR = os.path.join(ROOT, "graphics/pokemon/mewtwo/armored")

# New palette (index: colour)
T, OL, A0, A1, A2, A3, A4, S0, S1, S2, P0, P1, P2, EYE, EYEL, P3 = range(16)
PAL = [
    (152, 208, 160),  # T  transparent
    (24, 24, 32),     # OL outline
    (48, 48, 60),     # A0 armor, darkest
    (80, 80, 94),     # A1 armor, dark
    (116, 116, 130),  # A2 armor, mid
    (156, 156, 170),  # A3 armor, light
    (208, 208, 220),  # A4 armor, highlight
    (236, 228, 244),  # S0 skin, light
    (204, 188, 220),  # S1 skin
    (164, 144, 184),  # S2 skin, shadow
    (88, 40, 108),    # P0 purple, dark
    (148, 68, 180),   # P1 purple
    (192, 104, 228),  # P2 purple, bright
    (56, 144, 248),   # EYE
    (176, 224, 255),  # EYEL
    (110, 84, 128),   # P3 purple-grey
]
# shiny: armor in dark blue-grey (the expansion's shiny MEWTWO is green-tailed;
# othienka's sheet has no shiny overworld, so the armor changes and the purple
# turns green like the shiny's tail)
SHINY = list(PAL)
SHINY[A0:A4 + 1] = [(36, 44, 64), (60, 72, 100), (88, 104, 136), (128, 144, 176), (184, 196, 224)]
SHINY[P0:P2 + 1] = [(40, 88, 48), (72, 152, 80), (120, 208, 120)]
SHINY[P3] = (80, 110, 90)

# MEWTWO's indices: 1 dark grey, 2 black, 3 white, 4 dark grey, 5 lavender,
# 6 lavender shadow, 7 purple dark, 8 grey-purple, 9 dark purple, 10 purple.
HELMET = {1: OL, 2: OL, 3: A3, 4: A0, 5: A2, 6: A1, 7: A1, 8: A1, 9: A0, 10: A2}
ARMOR = {1: OL, 2: OL, 3: A4, 4: A0, 5: A3, 6: A2, 7: P0, 8: A1, 9: P0, 10: P1}
SKIN = {1: OL, 2: OL, 3: S0, 4: A0, 5: S1, 6: S2, 7: P0, 8: S2, 9: P0, 10: P2}
TAIL = {1: OL, 2: OL, 3: S0, 4: P3, 5: S1, 6: S2, 7: P1, 8: P3, 9: P0, 10: P2}

# Body parts by row for each view: (first row, last row, map)
PARTS = {
    "down": [(0, 14, HELMET), (15, 21, ARMOR), (22, 25, SKIN), (26, 31, ARMOR)],
    "up":   [(0, 15, HELMET), (16, 21, ARMOR), (22, 25, TAIL), (26, 31, ARMOR)],
    "left": [(0, 16, HELMET), (17, 21, ARMOR), (22, 25, SKIN), (26, 31, ARMOR)],
}
VIEW = ["down", "down", "up", "up", "left", "left"]

# Hand-drawn pixels, as (x, y, index) lists per view; a frame-1/3/5 list adds
# to its view's where the walking frame moves a part.
C = {".": None, "o": OL, "0": A0, "1": A1, "2": A2, "3": A3, "4": A4,
     "e": EYE, "E": EYEL, "s": S0, "p": P1, "P": P2, "q": P0}


def stamp(rows, x0, y0):
    out = []
    for dy, row in enumerate(rows):
        for dx, ch in enumerate(row):
            if C.get(ch) is not None:
                out.append((x0 + dx, y0 + dy, C[ch]))
    return out


def mirror(left):
    """A symmetric head from its left half (the last column is the middle)."""
    return [row + row[-2::-1] for row in left]


# Heads, drawn whole (columns 8-22, from row 0): MEWTWO's own head pixels in
# that box are cleared first, so its ears don't stay under the horns.
HEAD_X = 8
HEADS = {
    # facing down: two short horns swept up and out, a ridge down the dome,
    # a dark visor with two blue eyes, a grey jaw plate
    "down": mirror([
        "........",
        "........",
        "o.......",
        "3o......",
        "23o.....",
        "o23o.ooo",
        ".o23o134",
        ".oo12334",
        ".o122334",
        ".o122234",
        ".o112234",
        ".o011223",
        ".oo00000",
        ".o0Ee000",
        "..o12232",
    ]),
    # facing up: the same helmet from behind, the ridge running down the back
    "up": mirror([
        "........",
        "........",
        "o.......",
        "3o......",
        "23o.....",
        "o23o.ooo",
        ".o23o134",
        ".oo12334",
        ".o122334",
        ".o122234",
        ".o112234",
        ".o112223",
        ".o011123",
        ".o001112",
        "..o00112",
    ]),
    # facing left: one crest swept back over the head, the visor at the front
    # with the eye, the jaw plate under it
    "left": [
        "...............",
        "...............",
        ".............o.",
        "............o4o",
        "...........o43o",
        "..........o432o",
        ".........o4321o",
        "......ooo4321o.",
        "....oo1233321o.",
        "...o122333221o.",
        "..o12233442211o",
        "..o122333322110",
        ".o1122223322110",
        "o00000122221110",
        "o0eE0o11222110.",
        "o0110o1222110..",
    ],
}

# Small marks on the body: plate glints and the back of the neck tube
DRAW = {
    "down": stamp(["4"], 13, 16) + stamp(["4"], 17, 16),
    "up": stamp(["0", "1"], 15, 15),
    "left": [],
}


def eye_fixups(view, px):
    """MEWTWO's own eye/mouth pixels (index 7 in the face) would turn dark
    grey: the visor stamps above replace them."""
    return


def draw():
    src = Image.open(SRC)
    if src.mode != "P":
        sys.exit("expected an indexed overworld.png")
    w, h = src.size
    sp = src.load()
    out = Image.new("P", (w, h), 0)
    op = out.load()
    for f in range(w // 32):
        view = VIEW[f]
        for y in range(32):
            part = next(m for a, b, m in PARTS[view] if a <= y <= b)
            for x in range(32):
                v = sp[f * 32 + x, y]
                if v:
                    op[f * 32 + x, y] = part.get(v, A1)
        # the tail in the side views is purple all the way (it crosses the body rows)
        if view == "left":
            for y in range(15, 27):
                for x in range(21, 31):
                    v = sp[f * 32 + x, y]
                    if v:
                        op[f * 32 + x, y] = TAIL.get(v, P1)
        head = HEADS[view]
        for y in range(len(head)):
            for x in range(HEAD_X, HEAD_X + 15):
                op[f * 32 + x, y] = 0
            for dx, ch in enumerate(head[y]):
                if C.get(ch) is not None:
                    op[f * 32 + HEAD_X + dx, y] = C[ch]
        for x, y, c in DRAW[view]:
            if 0 <= x < 32 and 0 <= y < 32:
                op[f * 32 + x, y] = c
    flat = [c for rgb in PAL for c in rgb]
    out.putpalette(flat + [0] * (768 - len(flat)))
    return out


def write_pal(path, pal):
    with open(path, "w", newline="\r\n") as fh:
        fh.write("JASC-PAL\n0100\n16\n")
        for r, g, b in pal:
            fh.write(f"{r} {g} {b}\n")


def mock(img, path):
    rgb = img.convert("RGB")
    sheet = Image.new("RGB", (img.size[0] * 6 + 20, 32 * 6 * 2 + 30), (255, 255, 255))
    ref = Image.open(SRC)
    sheet.paste(rgb.resize((img.size[0] * 6, 32 * 6), Image.NEAREST), (10, 10))
    sheet.paste(ref.convert("RGB").resize((img.size[0] * 6, 32 * 6), Image.NEAREST), (10, 32 * 6 + 20))
    sheet.save(path)


if __name__ == "__main__":
    img = draw()
    if "--mock" in sys.argv:
        mock(img, sys.argv[sys.argv.index("--mock") + 1])
    else:
        img.save(os.path.join(OUT_DIR, "overworld.png"))
        write_pal(os.path.join(OUT_DIR, "overworld_normal.pal"), PAL)
        write_pal(os.path.join(OUT_DIR, "overworld_shiny.pal"), SHINY)
        print("wrote", OUT_DIR)
