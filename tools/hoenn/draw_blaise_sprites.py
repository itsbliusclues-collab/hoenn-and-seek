#!/usr/bin/env python3
"""Draws BLAISE, FLANNERY's grandfather (line H50): EXPERT M in red robes, with
hair and beard that are more gray than white.

  graphics/trainers/front_pics/expert_m.png        -> graphics/hoenn/blaise/front_pic.png
  graphics/object_events/pics/people/expert_m.png  -> graphics/hoenn/blaise/overworld.png

Why not only a new palette: in both pictures the hair shares its whites and grays
with something that must not change with it (the battle picture's jacket, eyes and
POKé BALL; the overworld's shine on his bald head). So pixels move to other
palette indices by body part first, and then the palette changes. The battle picture's
outline is EXPERT M's; the overworld sprite also gets hair drawn on (HAIR_*).

Usage: draw_blaise_sprites.py [--mock out.png]   (--mock: before/after picture only)
"""
import sys
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
FRONT = ROOT / "graphics/trainers/front_pics/expert_m.png"
WALK = ROOT / "graphics/object_events/pics/people/expert_m.png"
OUT = ROOT / "graphics/hoenn/blaise"

# ---------------------------------------------------------------- battle picture
# Skin (1-4), white (14) and black (15) stay EXPERT M's.
FRONT_COLORS = {
    5: (156, 156, 164), 9: (197, 197, 205), 10: (106, 106, 115),       # grays: hair, beard, socks
    12: (238, 90, 74), 13: (205, 49, 49), 11: (156, 32, 41),           # jacket, light to dark
    6: (131, 32, 49), 7: (98, 24, 41), 8: (57, 24, 32),                # hakama, and its folds
}
HAIR = {14: 9, 9: 5, 5: 10}                # one step darker
JACKET = {14: 12, 9: 13, 5: 11, 10: 7}     # whites and grays to reds


def front_part(x, y):
    """Which part of the battle picture a white or gray pixel belongs to."""
    if y >= 58 or (35 <= y <= 39 and 28 <= x <= 33):
        return None                        # socks; the end of his white belt
    if 33 <= y <= 38 and 37 <= x <= 43:
        return None                        # the POKé BALL
    if (x, y) in ((32, 14), (37, 14)):
        return None                        # the whites of his eyes
    if y <= 20 or (y == 21 and x >= 32) or (y == 22 and 33 <= x <= 35):
        return HAIR                        # hair, eyebrows, mustache, beard
    return JACKET


def shine(x, y):
    """The few white hairs left: a streak on top, where the light falls."""
    return y == 7 and 33 <= x <= 37


# ---------------------------------------------------------------- overworld sprite
WALK_COLORS = {
    5: (222, 74, 65), 6: (172, 41, 49), 7: (74, 16, 32), 13: (106, 24, 41),  # robe, outline, hem
    11: (180, 180, 189), 12: (131, 131, 139), 10: (82, 82, 90),              # beard and belt grays
}
BEARD = {14: 11, 11: 12, 12: 10}
BELT = {8: 11, 9: 12}                      # the pink belt turns gray, like the battle picture's


def walk_part(y):
    # above row 16 white is the shine on his head; below it, all white is beard
    return {**BELT, **(BEARD if y >= 16 else {})}


def redraw(path, index_of, colors):
    old = Image.open(path)
    new = old.copy()
    for y in range(old.height):
        for x in range(old.width):
            i = old.getpixel((x, y))
            new.putpixel((x, y), index_of(x, y, i))
    pal = old.getpalette()[:48]
    for i, rgb in colors.items():
        pal[i * 3:i * 3 + 3] = rgb
    new.putpalette(pal)
    return new


def draw_front():
    def index_of(x, y, i):
        part = front_part(x, y)
        if part is None or (part is HAIR and i == 14 and shine(x, y)):
            return i
        return part.get(i, i)
    return redraw(FRONT, index_of, FRONT_COLORS)


# EXPERT M is bald on the map but not in battle, so BLAISE's hair is drawn here
# (Dec 22, Aidan): swept back from the forehead and down to the collar, like the
# battle picture. One picture per direction, laid over the head: "." keeps what's
# there, "_" is see-through, anything else is a palette index in hex
# (a outline, c mid gray, b light gray, e shine, 1-4 skin).
HAIR_TOP = 11    # the row the first line lands on in a standing frame
HAIR_DOWN = """
.....aaaaaa.....
...aabbbbbbaa...
..acbbeebbbbca..
..acbb1111bbca..
..acb211112bca..
..acc211112cca..
..ac2......2ca..
..ac2......2ca..
.4cc........cc4.
.4ac........ca4.
..aa........aa..
"""
HAIR_UP = """
.....aaaaaa.....
...aabbbbbbaa...
..acbbeebbbbca..
..acbbbbbbbbca..
..acbbbbbbbbca..
..acbbbbbbbbca..
..acbbcbbcbbca..
..accbcbbcbcca..
._accbccccbcca_.
.__accbccbcca__.
....aaccccaa....
......aaaa......
"""
HAIR_LEFT = """
....aaaaaa......
..aabbbbbbaa....
.acbbeebbbbca...
.ab11bbbbbbbca..
.421111bbbbbca..
.42111112bbbca..
.......2cbbbca..
.........bbcba..
.........bcbca..
.........ccbca..
.........accba..
..........aaa...
"""
# which picture each of the nine frames wears; the walking frames sit 1 pixel lower
FRAME_HAIR = [HAIR_DOWN, HAIR_UP, HAIR_LEFT] + [HAIR_DOWN] * 2 + [HAIR_UP] * 2 + [HAIR_LEFT] * 2


def draw_walk():
    sheet = redraw(WALK, lambda x, y, i: walk_part(y).get(i, i), WALK_COLORS)
    for frame, hair in enumerate(FRAME_HAIR):
        top = HAIR_TOP + (1 if frame >= 3 else 0)
        for y, line in enumerate(hair.split()):
            assert len(line) == 16, (frame, y)
            for x, c in enumerate(line):
                if c != ".":
                    sheet.putpixel((frame * 16 + x, top + y), 0 if c == "_" else int(c, 16))
    return sheet


def stacked(sheet):
    """The nine 16x32 frames in one column, so the build needs no spritesheet rule."""
    column = Image.new("P", (16, 32 * 9))
    column.putpalette(sheet.getpalette()[:48])
    for n in range(9):
        column.paste(sheet.crop((n * 16, 0, n * 16 + 16, 32)), (0, n * 32))
    return column


def mock(out):
    """Before on the left, after on the right."""
    from PIL import ImageDraw, ImageFont
    sheet = Image.new("RGB", (1240, 900), (32, 34, 40))
    d = ImageDraw.Draw(sheet)
    font = ImageFont.load_default(26)
    for col, (label, front, walk) in enumerate((
            ("Before (EXPERT M)", Image.open(FRONT), Image.open(WALK)),
            ("After (BLAISE)", draw_front(), draw_walk()))):
        x = 20 + col * 610
        d.text((x, 14), label, font=font, fill="white")
        sheet.paste(front.convert("RGB").resize((576, 576), 0), (x, 56))
        for n, frame in enumerate((0, 1, 2)):       # facing down, up, left
            crop = walk.convert("RGB").crop((frame * 16, 0, frame * 16 + 16, 32))
            sheet.paste(crop.resize((128, 256), 0), (x + 32 + n * 192, 640))
    sheet.save(out)


if __name__ == "__main__":
    if "--mock" in sys.argv:
        mock(sys.argv[sys.argv.index("--mock") + 1])
    else:
        OUT.mkdir(parents=True, exist_ok=True)
        draw_front().save(OUT / "front_pic.png", bits=4)
        stacked(draw_walk()).save(OUT / "overworld.png", bits=4)
