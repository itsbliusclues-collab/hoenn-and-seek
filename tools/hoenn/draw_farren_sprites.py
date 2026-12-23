#!/usr/bin/env python3
"""FARREN's sprites: the WEATHER INSTITUTE scientist who gives you CASTFORM (H57).

He used to share the SCIENTIST class picture (blue hair) with every other
scientist, while on the map he had brown hair. This makes him one person: both
sprites get the same brown hair and a sky-blue shirt and tie, and his battle
picture's flask now brews a small rain cloud instead of bubbles.

Everything is made from the stock art, so nobody else's sprite changes:
  - graphics/trainers/front_pics/scientist_frlg.png            the battle picture
  - graphics/object_events/pics/people/scientist_1.png         the overworld

Writes graphics/hoenn/people/farren_{front_pic,overworld}.png. The game builds
from those; run this again only to change his look.
With --mock FILE it also writes a before/after sheet.

Usage: python3 tools/hoenn/draw_farren_sprites.py [--mock FILE]
"""
import argparse
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
FRONT = ROOT / "graphics/trainers/front_pics/scientist_frlg.png"
OVERWORLD = ROOT / "graphics/object_events/pics/people/scientist_1.png"
OUT = ROOT / "graphics/hoenn/people"

HAIR_LIGHT, HAIR_MID, HAIR_DARK = (180, 123, 74), (131, 82, 49), (74, 41, 32)
SKY_LIGHT, SKY_MID, SKY_DARK = (156, 222, 255), (74, 156, 222), (41, 82, 148)

# Palette slot -> new colour. In the battle picture the hair and trousers share
# slots 6, 7 and 10, so his trousers turn brown with his hair; 8 and 9 are the
# shirt, the tie and what's in the flask.
FRONT_COLOURS = {6: HAIR_LIGHT, 7: HAIR_MID, 10: HAIR_DARK, 8: SKY_LIGHT, 9: SKY_MID}
# In the overworld 8-10 are the tie and 11-13 the hair, one shade lighter than
# the battle picture's: most of it is slot 13, which would look black this small.
OVERWORLD_COLOURS = {8: SKY_LIGHT, 9: SKY_MID, 10: SKY_DARK,
                     11: HAIR_LIGHT, 12: HAIR_LIGHT, 13: HAIR_MID}

# The cloud over the flask, one hex digit per pixel (a palette slot; "." leaves
# the background), with its top left corner at CLOUD_AT. The INSTITUTE's battle
# background has a white and blue machine right behind it, so the cloud has the
# picture's black outline and the rain is the palest blue.
CLOUD_AT = (44, 5)
CLOUD = """
.....FFF.....
...FFEEEF....
..FEEEEEEFF..
.FEEEEEEEEEF.
FEEEDEEEEDEEF
FDDDDDDDDDDDF
.FFFFFFFFFFF.
.............
...8..8..8...
..8..8..8....
""".split()


def draw_front():
    image = Image.open(FRONT)
    # The stock picture's three bubbles, at the right of his head.
    image.paste(0, (46, 9, 56, 16))
    # The coat's hem is outlined in the trouser colours: grey keeps it white.
    for y in range(38, 48):
        for x in range(8, 27):
            if image.getpixel((x, y)) == 7:
                image.putpixel((x, y), 11)
    for dy, row in enumerate(CLOUD):
        for dx, digit in enumerate(row):
            if digit != ".":
                image.putpixel((CLOUD_AT[0] + dx, CLOUD_AT[1] + dy), int(digit, 16))
    return recolour(image, FRONT_COLOURS)


def recolour(image, colours):
    palette = image.getpalette()[:48]
    for slot, colour in colours.items():
        palette[slot * 3:slot * 3 + 3] = colour
    image.putpalette(palette)
    return image


def stack(image):
    """The nine 16x32 frames in one column, so the build needs no tile rule."""
    column = Image.new("P", (16, 288))
    column.putpalette(image.getpalette()[:48])
    for frame in range(9):
        column.paste(image.crop((frame * 16, 0, frame * 16 + 16, 32)), (0, frame * 32))
    return column


def mock(path, front, overworld):
    """Before (left) and after (right), 5x."""
    sheet = Image.new("RGB", (720, 520), (115, 197, 164))
    for i, (pic, walk) in enumerate(((Image.open(FRONT), Image.open(OVERWORLD)), (front, overworld))):
        sheet.paste(pic.convert("RGB").resize((320, 320), Image.NEAREST), (20 + 360 * i, 10))
        for frame in range(3):   # facing down, up, left
            still = walk.convert("RGB").crop((frame * 16, 0, frame * 16 + 16, 32))
            sheet.paste(still.resize((80, 160), Image.NEAREST), (60 + 360 * i + frame * 90, 340))
    sheet.save(path)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--mock", metavar="FILE")
    args = parser.parse_args()
    front = draw_front()
    overworld = recolour(Image.open(OVERWORLD), OVERWORLD_COLOURS)
    front.save(OUT / "farren_front_pic.png", bits=4)
    stack(overworld).save(OUT / "farren_overworld.png", bits=4)
    if args.mock:
        mock(args.mock, front, overworld)


if __name__ == "__main__":
    main()
