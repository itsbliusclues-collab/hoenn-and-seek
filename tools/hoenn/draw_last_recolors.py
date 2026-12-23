#!/usr/bin/env python3
"""Hoenn & Seek: the last named characters who still looked like the crowd (Dec 23, Aidan).

  KENJI, SHIN   TOMMY's middle brothers (K17): CAMPERs in the colors
                of the JOLTEON and the FLAREON they battle with
  HOLLIS        CHERRYGROVE's guide gent, once a hotshot in KANTO: gold jacket
  PERCY         the POKeFAN you coach in GOLDENROD: a plum PIKACHU shirt and jeans
  KOJI, AYA, HANZO, SHIZUKA, RYUJI
                JANINE's hidden students (K6): each gi has the color of the disguise
                (statue, fisherman, cardboard box, tree, boulder). Battle pictures
                only: on the map they are the disguise, and vanish after the battle.
                AYA and SHIZUKA are girls, with their own hair and faces
  ANAMARIA      the organizer: a new walking sprite, pieced together and partly
                drawn (see draw_anamaria). She never battles

Everything starts from the game's own sprites, which stay as they are for everybody
else. The originals use one color for several things (the POKeFAN's hair and shirt),
so pixels are first moved to other palette numbers by body part, and only then do
the palettes change.

Writes graphics/hoenn/people/<name>_front_pic.png (64x64) and <name>_overworld.png
(nine 16x32 frames in one column: down, up, left standing, then two steps of each).

Usage: draw_last_recolors.py [--mock FILE]     (--mock: only a before/after picture)
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

from draw_blaise_sprites import front_part, JACKET

ROOT = Path(__file__).resolve().parents[2]
PICS = ROOT / "graphics/trainers/front_pics"
WALKERS = ROOT / "graphics/object_events/pics/people"
OUT = ROOT / "graphics/hoenn/people"
FRAMES = 9
DOWN, UP, LEFT = (0, 3, 4), (1, 5, 6), (2, 7, 8)


# ---------------------------------------------------------------- helpers
def front(name):
    return Image.open(PICS / f"{name}.png").copy()


def walker(name):
    """A people sheet (frames side by side) as one column of nine frames."""
    sheet = Image.open(WALKERS / f"{name}.png")
    column = Image.new("P", (16, 32 * FRAMES))
    column.putpalette(sheet.getpalette()[:48])
    for f in range(FRAMES):
        column.paste(sheet.crop((16 * f, 0, 16 * f + 16, 32)), (0, 32 * f))
    return column


def move(im, part):
    """Renumber pixels: part(x, y) gives the {old: new} numbers that apply there."""
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            px[x, y] = part(x, y).get(px[x, y], px[x, y])
    return im


def paint(im, colors):
    pal = im.getpalette()[:48]
    for i, rgb in colors.items():
        pal[3 * i:3 * i + 3] = rgb
    im.putpalette(pal)
    return im


def stamp(im, frame, top, rows):
    """Lay rows of hex palette numbers over a frame. "." keeps, "_" clears."""
    for y, row in enumerate(rows.split()):
        for x, c in enumerate(row):
            if c != ".":
                im.putpixel((x, 32 * frame + top + y), 0 if c == "_" else int(c, 16))


def stamp_all(im, top, pictures):
    """One picture per direction, on all nine frames (the steps sit a pixel lower)."""
    for frames, rows in pictures.items():
        for f in frames:
            stamp(im, f, top + (f >= 3), rows)


# ---------------------------------------------------------------- KENJI and SHIN
# The CAMPER's scarf and cap badge share their reds with the POKe BALL and his mouth.
def camper_front(scarf):
    return move(front("camper"), lambda x, y: scarf if x >= 26 and (y <= 22 or 33 <= y <= 42) else {})


# On the map the brothers share one palette: with EEVEE, TOMMY and the neighbors, their
# floor of the MANSION already shows as many as the hardware has. The CAMPER leaves
# 5, 11 and 12 unused, and that's just enough for SHIN's clothes.
BROTHERS = {
    8: (255, 230, 90), 9: (222, 164, 32), 10: (106, 74, 24),      # KENJI's
    5: (255, 148, 74), 11: (213, 82, 32), 12: (115, 32, 16),      # SHIN's
    6: (139, 98, 65), 7: (74, 49, 41),                            # brown hair for both
}


def kenji():
    # JOLTEON: yellow, with its white ruff for a scarf
    return (paint(camper_front({12: 14, 13: 7}), {
                5: (255, 230, 106), 6: (230, 180, 49), 8: (131, 90, 32)}),
            paint(walker("camper_hns"), BROTHERS))


def shin():
    # FLAREON: orange, with its cream ruff
    return (paint(camper_front({12: 7, 13: 3}), {
                5: (255, 148, 82), 6: (222, 90, 41), 8: (123, 41, 24), 7: (255, 238, 189),
                9: (74, 41, 32), 11: (131, 82, 57), 10: (189, 131, 90)}),     # socks
            paint(move(walker("camper_hns"), lambda x, y: {8: 5, 9: 11, 10: 12}), BROTHERS))


# ---------------------------------------------------------------- HOLLIS
# On the map he's HnS's OLD MAN, who is bald. EXPERT M isn't, so he gets hair, as Aidan
# had us do for BLAISE: white (e, shaded b), swept back to the collar.
HAIR_TOP = 12
HOLLIS_HAIR = {DOWN: """
......dddd......
....ddeeeedd....
...deebeebeed...
..deeeeeeeeeed..
..debe1111ebed..
..deb211112bed..
..dbb211112bbd..
.4db........bd4.
.4cb........bc4.
..d..........d..
""", UP: """
......dddd......
....ddeeeedd....
...deebeebeed...
..deeeeeeeeeed..
..deeebeebeeed..
..deebeeeebeed..
..deeebeebeeed..
.4dbeebeebeebd4.
.4dbbebeebebbd4.
..ddbbebbebbdd..
...ddbbbbbbdd...
""", LEFT: """
.....dddd.......
...ddeeeedd.....
..deeebeeeeed...
.deeeeeebeeeed..
.411beeeebeeed..
.31321beebeeed..
......2beebeed..
......22bebebd..
.......4bbebbd..
.......3dbbbd...
........dddd....
"""}
GOLD, GOLD_DARK = (255, 222, 106), (213, 156, 49)
HAKAMA = (131, 98, 74), (98, 66, 49), (57, 41, 41)


def hollis():
    # In battle he's EXPERT M. BLAISE's tool already knows which whites are jacket and
    # which are hair; the hair stays white here.
    to_gold = {14: 12, 9: 11, 5: 7, 10: 8}

    def part(x, y):
        if front_part(x, y) is JACKET:
            return to_gold
        return {12: 13}      # the POKe BALL and his mouth make do with one red
    pic = paint(move(front("expert_m"), part), {
        12: GOLD, 11: GOLD_DARK, 6: HAKAMA[0], 7: HAKAMA[1], 8: HAKAMA[2]})
    ow = walker("old_man_hns")
    stamp_all(ow, HAIR_TOP, HOLLIS_HAIR)
    return pic, paint(ow, {8: GOLD, 9: GOLD_DARK, 10: HAKAMA[2]})


# ---------------------------------------------------------------- PERCY
PLUM_LIGHT, PLUM, PLUM_DARK = (205, 123, 180), (172, 90, 148), (98, 41, 90)
PIKACHU_FACE = """
......8..8......
......8888......
.......88.......
"""
PERCY_HAIR = (106, 82, 65)


def percy():
    def part(x, y):
        if y <= 28 or y >= 51:      # hair and PIKACHU's ears; shoes and seams
            return {12: 14, 13: 12, 5: 15}
        return {12: 14}             # the rest of 13 and 5 is his shirt
    pic = paint(move(front("pokefan_m"), part), {12: PERCY_HAIR, 13: PLUM, 5: PLUM_DARK})
    # HnS's FAT MAN wears a white apron: it becomes the shirt, and his trousers jeans
    ow = move(walker("fat_man_hns"), lambda x, y: {
        14: 11, 11: 12, 12: 13, **({9: 12} if y % 32 <= 23 else {})})
    stamp_all(ow, 25, {DOWN: PIKACHU_FACE})
    return pic, paint(ow, {
        11: PLUM_LIGHT, 12: PLUM, 13: PLUM_DARK, 8: (255, 222, 74),
        9: (82, 123, 172), 10: (41, 57, 98),
        5: (148, 123, 98), 6: PERCY_HAIR, 7: (57, 41, 32)})


# ---------------------------------------------------------------- JANINE's students
# name: (gi, scarf and leggings, hair), each light to dark (hair: two shades)
NINJAS = {
    "ninja_koji": (((180, 180, 172), (131, 131, 123), (74, 74, 74)),       # a stone statue
                   ((131, 172, 98), (82, 123, 65), (41, 74, 41)),          # with moss on it
                   ((139, 139, 148), (98, 98, 106))),
    "ninja_aya": (((123, 172, 222), (74, 115, 180), (32, 57, 106)),        # a fisherman's pond
                  ((255, 106, 90), (213, 57, 57), (123, 24, 41)),          # and float
                  ((74, 82, 123), (49, 57, 90))),
    "ninja_hanzo": (((222, 180, 131), (180, 131, 82), (106, 74, 49)),      # cardboard
                    ((255, 246, 213), (222, 205, 156), (139, 115, 82)),    # and packing tape
                    ((123, 82, 57), (82, 49, 41))),
    "ninja_shizuka": (((123, 189, 90), (65, 139, 65), (24, 74, 49)),       # leaves
                      ((255, 172, 197), (222, 115, 156), (139, 49, 90)),   # and blossom
                      ((156, 106, 65), (115, 74, 49))),
    "ninja_ryuji": (((139, 123, 156), (98, 82, 115), (57, 49, 74)),        # a dark boulder
                    ((255, 172, 65), (222, 123, 32), (131, 65, 24)),
                    ((213, 205, 197), (164, 156, 156))),
}


# AYA and SHIZUKA are girls (Dec 23, Aidan), so their hair and faces are drawn over the
# NINJA BOY's: (row, column of the first letter, palette numbers), "." keeps what's there.
# 5 and e are the hair, 8 the eyes (the gi's dark color), c d the scarf's colors.
# Eyes as on the game's own girls (LASS, POKeMON BREEDER, TWINS): two rows tall, white on
# the outside, black over the eye's color on the inside, no lashes (a black bar there
# looks like another game's). Brows in skin shades touch the eyes and dip toward the nose:
# higher or flat ones look surprised. The mouth is KAREN's: a dark corner and an open smile.
AYA_HEAD = [            # a high ponytail, tied with a piece of her scarf's cloth
    (12, 43, "ffff"),
    (13, 40, "ff5555ff"),
    (14, 38, "ff55555555ff"),
    (15, 37, "f555555e55555f"),
    (16, 36, "f5555eeffe55555f"),
    (17, 35, "fcd55ef..fee5555f"),
    (18, 35, "dcdeef.....fe555f"),
    (19, 34, "eedcff......fe55ef"),
    (20, 47, "fe5ef"),
    (21, 48, "fe5f"),
    (22, 25, "f555555e5555eef"), (22, 49, "fef"),
    (23, 25, "f55e5551555e5eef"), (23, 50, "f"),
    (24, 25, "f5e151115515eef"),
    (25, 25, "f5e111111515eef"),
    (26, 25, "f53111111135eff"),
    (27, 26, "51341114325ef"),
    (28, 26, "519f111f925ef"),
    (29, 26, "f1981118925ef"),
    (30, 27, "f111111225ef"),
    (31, 28, "214dd1225ef"),
    (32, 28, "322d3225e"),
]
SHIZUKA_HEAD = [        # a chin-length bob with a blossom in it
    (18, 29, "ffffffff"),
    (19, 27, "ff55555555ff"),
    (20, 26, "f555555555555f"),
    (21, 25, "f5553333555c5eef"),
    (22, 24, "f5533555335cbcef"),
    (23, 24, "f55e55555e555ceef"),
    (24, 24, "f5ee5ee5ee55ee5ef"),
    (25, 24, "f5e1511e111155eef"),
    (26, 24, "f5e3111111135e5ef"),
    (27, 24, "f5e1341114325e5ef"),
    (28, 24, "f5e19f111f9255eef"),
    (29, 24, "f5e19811189255eef"),
    (30, 24, "f5e11111112255eef"),
    (31, 24, "f5e211add12255eef"),
    (32, 24, "fee.322d322255eef"),
    (33, 24, ".ff.........e5eef"),
    (34, 36, "ffff"),
]
HEADS = {"ninja_aya": AYA_HEAD, "ninja_shizuka": SHIZUKA_HEAD}


def ninja(name):
    # The NINJA BOY's hair and scarf share their reds. The second gray and white are
    # hardly used, so they're folded into the light gray and free two numbers for hair.
    def part(x, y):
        fold = {5: 9, 14: 9}
        if y <= 27 and 25 <= x <= 39:
            return {**fold, 12: 5, 13: 14, 10: 15}       # his hair
        if 26 <= y <= 29 and x <= 27:
            return {**fold, 6: 15, 8: 15}                # the blade: steel with a black edge
        if 24 <= y <= 30 and x >= 41:
            return {**fold, 6: 9, 7: 4, 8: 15}           # its hilt
        if 32 <= y <= 34 and 32 <= x <= 35:              # a closed mouth and a chin, or
            return {10: 4 if y == 32 else 3, 12: 2, 13: 3}   # the scarf's color is all over them
        if (x, y) == (30, 30):
            return {7: 4}                                # one eye
        return fold
    gi, scarf, hair = NINJAS[name]
    im = move(front("ninja_boy"), part)
    for y, left, row in HEADS.get(name, []):
        for x, c in enumerate(row, left):
            if c != ".":
                im.putpixel((x, y), int(c, 16))
    return paint(im, {
        6: gi[0], 7: gi[1], 8: gi[2], 12: scarf[0], 13: scarf[1], 10: scarf[2],
        5: hair[0], 14: hair[1],
        9: (255, 255, 255) if name in HEADS else (230, 230, 238)})    # the eyes need pure white


# ---------------------------------------------------------------- ANAMARIA
# A professional organizer: hair pinned up out of the way with a pencil stuck through
# it, a teal dress, and a clean white apron with one of her own labels on it.
# Head: HnS's BATTLE GIRL (hair up); body: its WOMAN 3 (dress, apron, bow at the back).
# The pencil and the label are drawn here. (Glasses were tried: there are only two rows
# of face under her fringe, and every pair hid her eyes or made her look angry.)
NECK = 22                       # the first row of the body in a standing frame
PENCIL_TOP = 10                 # c gold, d its eraser
PENCIL = {DOWN: """
............d...
..........cc....
........cc......
""", UP: """
...d............
....cc..........
......cc........
""", LEFT: """
...............d
..............c.
.............c..
............c...
"""}
LABEL = {DOWN: "........cc......"}
LABEL_TOP = 24


def anamaria():
    head, ow = walker("battle_girl_hns"), walker("woman_3_hns")
    move(ow, lambda x, y: {12: 11, 13: 15})      # frees 12 and 13 for the pencil
    for f in range(FRAMES):
        neck = 32 * f + NECK + (f >= 3)
        ow.paste(head.crop((0, 32 * f, 16, neck)), (0, 32 * f))
    stamp_all(ow, PENCIL_TOP, PENCIL)
    stamp_all(ow, LABEL_TOP, LABEL)
    return ow


ANAMARIA_COLORS = {
    5: (189, 123, 82), 6: (131, 74, 57), 7: (74, 41, 41),        # chestnut hair
    8: (106, 197, 189), 9: (49, 139, 148), 10: (24, 74, 90),     # dress and hair tie
    12: (255, 205, 65), 13: (222, 98, 123),                      # pencil and label; eraser
}


def sprites():
    """{name: (stock pic, new pic, stock walker, new walker)}; None where there is none."""
    out = {}
    for name, make, pic, ow in (("kenji", kenji, "camper", "camper_hns"),
                                ("shin", shin, "camper", "camper_hns"),
                                ("hollis", hollis, "expert_m", "old_man_hns"),
                                ("percy", percy, "pokefan_m", "fat_man_hns")):
        new_pic, new_ow = make()
        out[name] = (front(pic), new_pic, walker(ow), new_ow)
    for name in NINJAS:
        out[name] = (front("ninja_boy"), ninja(name), None, None)
    out["anamaria"] = (None, None, walker("woman_2_hns"), paint(anamaria(), ANAMARIA_COLORS))
    return out


def install():
    for name, (_, pic, _, ow) in sprites().items():
        if pic:
            pic.save(OUT / f"{name}_front_pic.png", bits=4)
        if ow:
            ow.save(OUT / f"{name}_overworld.png", bits=4)
        print(name)


def see_through(im, scale):
    rgba = im.convert("RGBA")
    rgba.putalpha(Image.frombytes("L", im.size, bytes(255 if b else 0 for b in im.tobytes())))
    return rgba.resize((im.width * scale, im.height * scale), Image.NEAREST)


def mock(path):
    """One row each: the stock sprites, then the new ones (all nine walking frames)."""
    font, rows = ImageFont.load_default(24), sprites()
    img = Image.new("RGB", (1500, 270 * len(rows)), (214, 224, 208))
    d = ImageDraw.Draw(img)
    for r, (name, (pic, new_pic, ow, new_ow)) in enumerate(rows.items()):
        d.text((8, 270 * r + 4), name.upper().replace("NINJA_", ""), font=font, fill=(20, 24, 32))
        for im, x in ((pic, 0), (new_pic, 260)):
            if im:
                p = see_through(im, 4)
                img.paste(p, (x, 270 * r + 14), p)
        for im, y in ((ow, 0), (new_ow, 130)):
            for f in range(FRAMES if im else 0):
                p = see_through(im.crop((0, 32 * f + 6, 16, 32 * f + 32)), 5)
                img.paste(p, (540 + 100 * f, 270 * r + 5 + y), p)
    img.save(path)


if __name__ == "__main__":
    if len(sys.argv) == 3 and sys.argv[1] == "--mock":
        mock(sys.argv[2])
    else:
        install()
