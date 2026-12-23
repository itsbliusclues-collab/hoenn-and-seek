#!/usr/bin/env python3
"""Hoenn & Seek: DUKE, the CYCLING ROAD gang's leader (K21).

DUKE used the ordinary BIKER's two sprites, so nothing said "leader". Aidan
picked "The Duke" from three themes (Dec 22 2026; the other two, a hot rod and
a toxic look, are in this file's first version in git): a blond pompadour and
shades, a purple jacket with a white fur collar, and a royal purple bike with
a gold crown on the tank.

It edits the HnS BIKER's battle picture (64x64) and overworld sheet (10 frames
of 32x32), so the pose, bike and wheel animation match the bikers around him.
Both get a palette of their own; the regular BIKERS don't change.

Hair is drawn as text rows: L, M and D are the hair's light, middle and dark
colours, a hex digit is that palette index, "_" clears, "." keeps what's there.

Usage: tools/hoenn/draw_duke.py [--sheet OUT.png]
Writes graphics/hoenn/duke/duke_front_pic.png and duke_overworld.png (frames
stacked in one column, 4 tiles wide, so the plain png -> 4bpp rule keeps each
frame's tiles together). --sheet also draws a before/after picture.
"""
import argparse
import os

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
FRONT = os.path.join(ROOT, "graphics/trainers/front_pics/biker_hns.png")
OVERWORLD = os.path.join(ROOT, "graphics/object_events/pics/people/biker_hns.png")
OUT = os.path.join(ROOT, "graphics/hoenn/duke")
FONT = "/usr/share/fonts/opentype/inter/Inter-SemiBold.otf"
FRAMES = 10

# Overworld frames by direction. Walking frames sit one row lower than the
# standing one, and the arms-up frame (9) one row higher.
DIRECTION = {0: "down", 3: "down", 4: "down", 9: "down",
             1: "up", 5: "up", 6: "up", 2: "left", 7: "left", 8: "left"}
SHIFT = {3: 1, 4: 1, 5: 1, 6: 1, 7: 1, 8: 1, 9: -1}

# Index 5 is free in the BIKER's battle palette: it holds the hair's light gold.
FRONT_PALETTE = {5: (255, 230, 115), 10: (213, 164, 57), 11: (65, 41, 98),
                 12: (156, 98, 213), 13: (106, 65, 164)}
FRONT_COLOURS = {"L": 5, "M": 10, "D": 4}
FRONT_HAIR = """
...ffffffffff............
.ffLLLLLLLLLMff..........
fLLLLLLLLMMMMMMf.........
fLLLLLLMMMMMMMMDf........
fLLLMMMMMMMMMDMMDf.......
fMMMMMMMMMDDDMMMDf.......
fDMMMMMDDDfMMMMMMDf......
.fDDDDDfff2fDDMMMDf......
..ffffff1122fffDMMf......
..4111111222224DMMf......
..42111111242424DMf......
...2413131432424DDf......"""

# Index 8 is free in the overworld's: it holds the bike's and jacket's purple.
OVERWORLD_PALETTE = {5: (255, 230, 115), 6: (213, 164, 57), 7: (139, 90, 49),
                     8: (131, 82, 189)}
OVERWORLD_COLOURS = {"L": 5, "M": 6, "D": 7}
# Direction -> (first row, hair)
OVERWORLD_HAIR = {
    "down": (6, """
.......DDDDDDDD.......
.....DDLLLLLLLLDD.....
....DLLLLLLMMMMMMD....
....DLLLLMMMMMMMMD....
....DLLMMMMMMMMMMD....
....DMMMMMMMMMMMDD....
.....DMMMDDDDMMMD.....
.....DDDDDDDDDDDD.....
......D31111113D......
........111111........
........111111........
........131131........"""),
    "up": (7, """
.......DDDDDDDD.......
.....DDLLLLLLMMDD.....
....DLLLLLMMMMMMMD....
....DLLLMMMMMMMMMD....
....DLMMMMMMMMMMMD....
.....DMMMMMMMMMMD.....
.....DMMMMDDMMMMD.....
.....DMMMDMMDMMMD.....
.....DMMDMMMMDMMD.....
....fDMMMMDDMMMMDf....
....f2DMMDMMDMMD2f....
.....fDDMMMMMMDDf....."""),
    "left": (6, """
....DDDDDDDD..........
..DDLLLLLLLLDDD.......
.DLLLLLLLMMMMMMD......
.DLLLLMMMMMMMMMMD.....
.DLMMMMMMMMMMMMMMD....
.DMMMMMMMMMMMMMMMMD...
..DDMMMDDDDMMMMMMMD...
...DDDD1111DDMMMMMD...
.....4111112DDMMMMD...
.....411111122DMMMf...
.....41131117DMMMf...."""),
}


def stamp(img, rows, left, top, colours):
    """Draw text rows (see the file's header) with their corner at left, top."""
    for dy, row in enumerate(rows.strip("\n").split("\n")):
        for dx, ch in enumerate(row):
            if ch == ".":
                continue
            value = 0 if ch == "_" else colours.get(ch)
            if value is None:
                value = int(ch, 16)
            if 0 <= left + dx < img.width and 0 <= top + dy < img.height:
                img.putpixel((left + dx, top + dy), value)


def recolour(img, colours):
    palette = img.getpalette()[:48]
    for index, rgb in colours.items():
        palette[index * 3:index * 3 + 3] = rgb
    img.putpalette(palette)


def jacket_pixels(base):
    """The jacket's pixels in the battle picture, by palette index. Index 4 is
    also the outline of his skin, so it only counts away from skin."""
    found = {4: [], 10: [], 11: []}
    for y in range(15, 37):
        for x in range(4, 31):
            index = base.getpixel((x, y))
            if index not in found:
                continue
            near = [base.getpixel((x + i, y + j)) for i in (-1, 0, 1) for j in (-1, 0, 1)]
            if index != 4 or not {1, 2, 3} & set(near):
                found[index].append((x, y))
    return found


def draw_front():
    base = Image.open(FRONT)
    img = base.copy()
    for y in range(9):               # the old hair
        for x in range(12, 37):
            img.putpixel((x, y), 0)
    stamp(img, FRONT_HAIR, 12, 0, FRONT_COLOURS)
    jacket = jacket_pixels(base)
    for index, colour in ((4, 13), (10, 13), (11, 11)):
        for xy in jacket[index]:
            img.putpixel(xy, colour)
    stamp(img, "fffffffffff\n.f6ff3f6ff.\n..ff.3.ff..", 14, 11, {})   # shades
    stamp(img, "L.L.L\nLLLLL\nMMMMM", 29, 32, FRONT_COLOURS)         # the tank's crown
    # Fur collar, then fur down the jacket's open edge.
    for x, y, colour in ((14, 16, 6), (15, 16, 14),
                         (13, 17, 6), (14, 17, 14), (15, 17, 14), (16, 17, 6),
                         (15, 18, 14), (16, 18, 14), (17, 18, 6),
                         (17, 19, 14), (18, 19, 6), (18, 20, 14),
                         (25, 16, 14), (26, 16, 6),
                         (24, 17, 14), (25, 17, 14), (26, 17, 6),
                         (24, 18, 14), (25, 18, 14), (26, 18, 6),
                         (24, 19, 14), (25, 19, 6), (24, 20, 6)):
        img.putpixel((x, y), colour)
    for y in range(22, 32):
        if base.getpixel((20, y)) == 11:
            img.putpixel((20, y), 14 if y % 3 else 6)
    recolour(img, FRONT_PALETTE)
    return img


def draw_overworld():
    """The sheet as HnS lays it out: 10 frames of 32x32 side by side."""
    img = Image.open(OVERWORLD).copy()
    for frame, facing in DIRECTION.items():
        left, shift = frame * 32, SHIFT.get(frame, 0)
        for y in range(32):
            for x in range(left, left + 32):
                index = img.getpixel((x, y))
                # The bike shares the old hair's reds, and the jacket's grey is
                # also the wheel's: both only turn purple in their own rows.
                if (y >= 25 and index in (6, 7)) or (19 <= y <= 25 and index == 12):
                    img.putpixel((x, y), 8)
        top, rows = OVERWORLD_HAIR[facing]
        stamp(img, rows, left + 5, top + shift, OVERWORLD_COLOURS)
        if facing == "down":                                         # shades
            stamp(img, "ffffffff\nfeffffef\n.ff..ff.", left + 12, 17 + shift, {})
        elif facing == "left":
            stamp(img, "ffffff\nfefff.", left + 10, 17 + shift, {})
    recolour(img, OVERWORLD_PALETTE)
    return img


def save16(img, path):
    """Save with exactly 16 palette entries, so the .gbapal is 32 bytes."""
    out = Image.frombytes("P", img.size, img.tobytes())
    out.putpalette(img.getpalette()[:48])
    out.save(path, bits=4)


def sheet(looks):
    """The comparison sheet: one column per look, battle picture over sprites."""
    column, height = 420, 660
    out = Image.new("RGB", (column * len(looks) + 20, height), (236, 239, 244))
    draw = ImageDraw.Draw(out)
    for i, (title, front, overworld) in enumerate(looks):
        x = 20 + i * column
        draw.text((x + 8, 16), title, (20, 24, 32), ImageFont.truetype(FONT, 28))
        big = front.convert("RGBA")
        big.putdata([(0, 0, 0, 0) if v == 0 else p
                     for v, p in zip(front.getdata(), big.getdata())])
        big = big.resize((384, 384), 0)
        out.paste(big, (x, 64), big)
        for j, frame in enumerate((0, 2, 1)):
            cell = overworld.crop((frame * 32, 0, frame * 32 + 32, 32))
            rgba = cell.convert("RGBA")
            rgba.putdata([(0, 0, 0, 0) if v == 0 else p
                          for v, p in zip(cell.getdata(), rgba.getdata())])
            rgba = rgba.resize((128, 128), 0)
            out.paste(rgba, (x + j * 128, 490), rgba)
    return out


def main():
    parser = argparse.ArgumentParser(description="Draw DUKE's sprites.")
    parser.add_argument("--sheet", metavar="OUT.png", help="also draw a before/after picture")
    args = parser.parse_args()
    front, overworld = draw_front(), draw_overworld()
    os.makedirs(OUT, exist_ok=True)
    save16(front, os.path.join(OUT, "duke_front_pic.png"))
    tall = Image.new("P", (32, 32 * FRAMES), 0)
    tall.putpalette(overworld.getpalette()[:48])
    for frame in range(FRAMES):
        tall.paste(overworld.crop((frame * 32, 0, frame * 32 + 32, 32)), (0, 32 * frame))
    save16(tall, os.path.join(OUT, "duke_overworld.png"))
    if args.sheet:
        sheet([("Before (regular BIKER)", Image.open(FRONT), Image.open(OVERWORLD)),
               ("After", front, overworld)]).save(args.sheet)


if __name__ == "__main__":
    main()
