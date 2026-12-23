#!/usr/bin/env python3
"""Hoenn & Seek: themed looks for DUKE, the CYCLING ROAD gang's leader (K21).

DUKE has used the ordinary BIKER's two sprites, so nothing says "leader". This
tool draws three themes for Aidan to pick from. Each one edits the HnS BIKER's
battle picture (64x64) and overworld sheet (10 frames of 32x32), so the pose,
bike and wheel animation still match the bikers around him:

  hotrod  a flaming mohawk and black leather, flames painted on a black bike
          (his ARCANINE and HOUNDOOM)
  toxic   purple liberty spikes, a fanged bandana, an acid-green bike with a
          skull on the tank (his WEEZING and MUK)
  duke    a blond pompadour and shades, a purple jacket with a white fur
          collar, a royal purple bike with a gold crown (his name)

Hair is drawn as text rows: L, M and D are the hair's light, middle and dark
colours, a hex digit is that palette index, "_" clears, "." keeps what's there.

Usage: tools/hoenn/draw_duke_mockups.py OUT_DIR
Writes <theme>_front.png and <theme>_overworld.png (indexed, 16 colours) and
duke_mockups.png, the sheet that compares them with the regular BIKER.
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
FRONT = os.path.join(ROOT, "graphics/trainers/front_pics/biker_hns.png")
OVERWORLD = os.path.join(ROOT, "graphics/object_events/pics/people/biker_hns.png")
FONT = "/usr/share/fonts/opentype/inter/Inter-%s.otf"

# Overworld frames by direction, and how many rows each frame sits lower than
# its direction's standing frame.
DIRECTION = {0: "down", 3: "down", 4: "down", 9: "down",
             1: "up", 5: "up", 6: "up", 2: "left", 7: "left", 8: "left"}
BOB = {3: 1, 4: 1, 5: 1, 6: 1, 7: 1, 8: 1}

THEMES = {
    "hotrod": {
        "title": "1. Hot rod",
        "front_palette": {5: (255, 222, 90), 10: (66, 62, 74), 11: (41, 38, 49),
                          12: (246, 139, 41), 13: (205, 57, 41)},
        "front_hair_colours": {"L": 5, "M": 12, "D": 13},
        "front_hair": """
......ff..ff....ff.......
.....fLf.fLf..ffLf.......
..ff.fLMffLMffLMf...fff..
..fLffLMMfLMMLMMf.ffLf...
..fLMfLMMMLMMMMMffLMf....
...fMMMMMMMMMMMMMMMf.ff..
...fDMMDDMMMDMMMMMMffLf..
...2ffDDffDDDDDMMMMMMf...
..3111ff22ffffDDDMMMf....
..4111111222224ffDDMMff..
..42111111242424fffDDMf..
...2413131432424f..ffff..""",
        "ow_palette": {5: (255, 222, 90), 6: (246, 139, 41), 7: (205, 57, 41),
                       8: (246, 139, 41)},
        "ow_jacket": 13,
        "down": (6, """
.........DLD..........
........DLLMD.........
........DLLMD.........
.......DMLLMMD........
.......DMLLMMD........"""),
        "up": (6, """
.........DLD..........
........DLLMD.........
........DLLMD.........
.......DMLLMMD........
.......DMLLMMD........"""),
        "left": (6, """
........D...D...D.....
.......DL..DL..DL.....
......DLMDDLMDDLMD....
......DLMDLMMDLMMD....
......LLMMLMMMLMMMD..D
......LMMMMMMMMMMMMDLD
......DMMMMMMMMMMMMMD.
................MMD...
................MD...."""),
    },
    "toxic": {
        "title": "2. Toxic",
        "front_palette": {5: (222, 156, 255), 10: (148, 82, 197), 11: (57, 41, 74),
                          12: (156, 222, 65), 13: (82, 148, 57)},
        "front_hair_colours": {"L": 5, "M": 10, "D": 11},
        "front_hair": """
...ff...ff...ff..........
..fLf..fLMf.fLMf..fff....
..fLMf.fLMf.fLMf.fLMf....
...fLMffLMffLMffLMMf.....
...fLMMfLMfLMMfLMMf.ff...
....fMMMLMMLMMMMMfffLMf..
...2fDMMDMMDMMMMMMMMMf...
...21ffDDffDDDMMMMDff....
..3111ff2222ffDDMMMMf....
..4111111222224ffDDMMMf..
..42111111242424fffDDff..
...2413131432424f..ff....""",
        "ow_palette": {5: (222, 156, 255), 6: (148, 82, 197), 7: (90, 49, 131),
                       8: (131, 205, 57)},
        "ow_jacket": 13,
        "down": (5, """
..........DD..........
......D...LM...D......
......LD..LM..DL......
......DLD.LM.DLD......
.......DLDLMDLD.......
........DLLMLD........
.......DDLLMMDD......."""),
        "up": (5, """
..........DD..........
......D...LM...D......
......LD..LM..DL......
......DLD.LM.DLD......
.......DLDLMDLD.......
........DLLMLD........
.......DDLLMMDD......."""),
        "left": (6, """
.....D....D....D......
......LD..LD..DL......
......DLD.LMD.LMD.DD..
.......LMDLMDDLMDDLD..
......DLMMLMMLMMMLMD..
......LLMMLMMMMMMMD...
......LMMMMMMMMMMMD..."""),
    },
    "duke": {
        "title": "3. The Duke",
        "front_palette": {5: (255, 230, 115), 10: (213, 164, 57), 11: (65, 41, 98),
                          12: (156, 98, 213), 13: (106, 65, 164)},
        "front_hair_colours": {"L": 5, "M": 10, "D": 4},
        "front_hair": """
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
...2413131432424DDf......""",
        "ow_palette": {5: (255, 230, 115), 6: (213, 164, 57), 7: (139, 90, 49),
                       8: (131, 82, 189)},
        "ow_jacket": 8,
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
    },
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


def paint_flames(img, base, box, tips):
    """Repaint a red bike panel black, with flames licking back from its front
    (right) edge. tips gives the x each row's flame reaches."""
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        for x in range(x0, x1):
            index = base.getpixel((x, y))
            if index not in (1, 12, 13):
                continue
            depth = x - tips.get(y, 99)
            if depth >= 0:
                colour = 13 if depth == 0 else 12 if depth < 3 else 5
            else:
                colour = {1: 7, 12: 10, 13: 11}[index]
            img.putpixel((x, y), colour)


def draw_front(name):
    theme = THEMES[name]
    base = Image.open(FRONT)
    img = base.copy()
    for y in range(9):               # the old hair
        for x in range(12, 37):
            img.putpixel((x, y), 0)
    stamp(img, theme["front_hair"], 12, 0, theme["front_hair_colours"])

    jacket = jacket_pixels(base)
    # (sleeve highlight, front, shadow) for each theme's jacket
    shades = {"hotrod": (10, 10, 11), "toxic": (9, 9, 11), "duke": (13, 13, 11)}[name]
    for index, colour in zip((4, 10, 11), shades):
        for xy in jacket[index]:
            img.putpixel(xy, colour)

    if name == "hotrod":
        paint_flames(img, base, (26, 28, 38, 38),
                     {29: 31, 30: 32, 31: 29, 32: 32, 33: 28, 34: 31, 35: 28, 36: 30})
        paint_flames(img, base, (44, 35, 58, 41), {36: 51, 37: 48, 38: 50, 39: 46, 40: 45})
    elif name == "toxic":
        # A bandana over nose and mouth, with a grin of fangs.
        stamp(img, "LLMMMMMM\n.LLLMMMMD\n.LeMeMeMD\n..MeMeMD\n...DDDD", 15, 13,
              theme["front_hair_colours"] | {"e": 14})
        stamp(img, ".eee.\nefefe\neeeee\n.e6e.", 29, 31, {})
    else:
        stamp(img, "fffffffffff\n.f6ff3f6ff.\n..ff.3.ff..", 14, 11, {})   # shades
        stamp(img, "L.L.L\nLLLLL\nMMMMM", 29, 32, theme["front_hair_colours"])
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
    recolour(img, theme["front_palette"])
    return img


def draw_overworld(name):
    theme = THEMES[name]
    img = Image.open(OVERWORLD).copy()
    hair = {"L": 5, "M": 6, "D": 7}
    for frame, facing in DIRECTION.items():
        left, bob = frame * 32, BOB.get(frame, 0)
        for y in range(32):
            for x in range(left, left + 32):
                index = img.getpixel((x, y))
                if y >= 25 and index in (6, 7):      # the bike shares the hair's red
                    img.putpixel((x, y), 8)
                elif 19 <= y <= 25 and index == 12:
                    img.putpixel((x, y), theme["ow_jacket"])
        top, rows = theme[facing]
        # The arms-up frame has the same head, but its face sits a row higher.
        shift = -1 if frame == 9 and name != "hotrod" else bob
        stamp(img, rows, left + 5, top + shift, hair)
        if name == "toxic" and facing == "down":
            stamp(img, "MLLLLLLM\nDMMMMMMD", left + 12, 19 + shift, hair)
        elif name == "toxic" and facing == "left":
            stamp(img, "LLLLM\nMMMMD", left + 10, 19 + shift, hair)
        elif name == "duke" and facing == "down":
            stamp(img, "ffffffff\nfeffffef\n.ff..ff.", left + 12, 17 + shift, hair)
        elif name == "duke" and facing == "left":
            stamp(img, "ffffff\nfefff.", left + 10, 17 + shift, hair)
    recolour(img, theme["ow_palette"])
    return img


def sheet(looks):
    """The comparison sheet: one column per look, battle picture over sprites."""
    column, height = 420, 660
    out = Image.new("RGB", (column * len(looks) + 20, height), (236, 239, 244))
    draw = ImageDraw.Draw(out)
    for i, (title, front, overworld) in enumerate(looks):
        x = 20 + i * column
        draw.text((x + 8, 16), title, (20, 24, 32), ImageFont.truetype(FONT % "SemiBold", 28))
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
    out_dir = sys.argv[1]
    os.makedirs(out_dir, exist_ok=True)
    looks = [("Now (regular BIKER)", Image.open(FRONT), Image.open(OVERWORLD))]
    for name, theme in THEMES.items():
        front, overworld = draw_front(name), draw_overworld(name)
        front.save(os.path.join(out_dir, name + "_front.png"))
        overworld.save(os.path.join(out_dir, name + "_overworld.png"))
        looks.append((theme["title"], front, overworld))
    sheet(looks).save(os.path.join(out_dir, "duke_mockups.png"))


if __name__ == "__main__":
    main()
