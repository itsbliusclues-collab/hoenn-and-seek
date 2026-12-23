#!/usr/bin/env python3
"""Hoenn & Seek 2.3: sprites for our own characters from a Gen 4-5 trainer pack.

Aidan sent the pack ("Gen 4-5 Trainers Gen3 OW", Dec 22 2026). Free to use with
credit (data/hoenn/credits.json):
  Mashirosakura   everything, except
  Young-Dante     the CAMPER and PICNICKER walking sprites

Its battle pictures are 80x80 doubled to 160x160, taller than the GBA's 64x64,
and its walking sheets are RPG Maker ones (rows down, left, right, up; 16x24
frames, doubled). For each character in CAST this writes graphics/hoenn/people/:
  <name>_front_pic.png   64x64. A picture that's too tall loses whole rows (and
                         some columns, to keep its proportions), never scaled, so
                         every pixel that's left is the artist's. FACE rows are
                         never touched.
  <name>_overworld.png   9 frames of 16x32 stacked vertically, sAnimTable_Standard's
                         order. The game mirrors "left" for "right".
Four of them looked too much like the game's own SAILOR, CAMPER, PICNICKER and
BLACK BELT, so RECOLOR gives them other clothes (Aidan asked, Dec 22): only the
colors change, no pixel moves.
Both keep 15 colors + transparent (import_friend_pics.py's merge if there are more).

Usage: tools/hoenn/import_trainer_pack.py PACK_DIR            write the game's files
       tools/hoenn/import_trainer_pack.py PACK_DIR --mock F   draw before/after picture F
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from import_friend_pics import TRANSPARENT, lab

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT = os.path.join(ROOT, "graphics/hoenn/people")
PICS = os.path.join(ROOT, "graphics/trainers/front_pics")
PEOPLE = os.path.join(ROOT, "graphics/object_events/pics/people")

# name: (pack battle picture, pack walking sheet, rows of the picture's bounding
#        box that hold the face, pic and overworld it replaces (for the mock))
# No battle picture: nobody ever battles him.
CAST = {
    "hiroshi": ("HGSS Gentleman", "HGSS Gentleman (Overworld)", (0, 22), "gentleman", "gentleman_hns"),
    "gus": ("HGSS Burglar", "HGSS Burglar (Overworld)", (0, 20), "burglar_hns", "burglar_hns"),
    "vance": ("DP Ruinmaniac", "DP Ruinmaniac (Overworld)", (0, 20), "fisherman", "fisherman"),
    "hamish": ("DP Sailor", "DP Sailor (Overworld)", (0, 20), "sailor", "sailor_hns"),
    "drew": ("DP Camper", "DP Camper (Overworld)", (0, 22), "camper", "camper"),
    "elle": ("DP Picnicker", "DP Picnicker (Overworld)", (0, 22), "picnicker", "picnicker"),
    "reid": ("HGSS AcetrainerM", "HGSS ACetrainerM (Overworld)", (0, 24), "cooltrainer_m", "cooltrainer_m_hns"),
    "tessa": ("HGSS AcetrainerF", "HGSS AcetrainerF (Overworld)", (0, 28), "cooltrainer_f", "cooltrainer_f_hns"),
    "koji": ("BW Blackbelt", "BW Blackbelt (Overworld)", (0, 22), "black_belt", "black_belt_hns"),
    "mika": ("BW Battle Girl", "BW Battle Girl (Overworld)", (0, 24), "battle_girl", "battle_girl_hns"),
    "mia_pia": ("BW Twins", "BW Twins (Overworld)", (0, 22), "twins", "twin"),
    "painter": (None, "DP Painter (Overworld)", None, None, "artist"),
}
# Partners who stand side by side share one walking palette: the GBA shows 16
# sprite palettes at once, and ROUTE 22 and the DOJO are at check_screens.py's limit.
SHARED = [("drew", "elle"), ("reid", "tessa"), ("koji", "mika")]
# New clothes: {old color: new color} for the picture and the walking sheet, after
# gba() rounding. KEEP: boxes (left, top, right, bottom) of the 64x64 picture that
# share a color with the clothes and stay as drawn (eyes, a mouth, a POKé BALL).
RUST = {"50a090": "d87030", "60b098": "e88848", "409080": "d87030", "587878": "a04820", "486868": "a04820",
        "404850": "582818", "283038": "502018"}
RECOLOR = {
    # a boss's navy uniform, cream stripes
    "hamish": ({"f8f8f8": "405890", "c0c0e0": "304070", "787898": "202848", "6878a8": "e8e0c8", "485880": "c0b090"},
               {"f8f8f8": "405890", "c0c0e0": "304070", "c0c8d8": "385080", "787898": "202848", "6878a8": "e8e0c8",
                "485880": "6880b8"}),
    "drew": (RUST | {"d85840": "f0d068"}, RUST | {"c84830": "f0d068"}),
    "elle": (RUST | {"d85840": "f0d068"}, RUST | {"c84830": "f0d068"}),
    # a black gi
    "koji": ({"f8f8f8": "686880", "d0d0b8": "484858", "a8a088": "303040", "384048": "202030"},) * 2,
}
KEEP = {
    "hamish": [(27, 8, 40, 15), (18, 18, 33, 26)],
    "drew": [(28, 17, 38, 23), (48, 12, 60, 23)],
    "elle": [(19, 21, 29, 28)],
    "koji": [(23, 9, 37, 20)],
}
SIZE = 64
MAX_COLORS = 15
# sAnimTable_Standard's nine frames as (row, column) of the walking sheet:
# facing down, up, left; then two steps each for down, up, left
FRAMES = [(0, 0), (3, 0), (1, 0), (0, 1), (0, 3), (3, 1), (3, 3), (1, 1), (1, 3)]


def halve(im):
    """Undo the pack's pixel doubling. Its grid starts at (0,0) or (1,1). A few
    sheets have a stray half-pixel or two: the block's most common color wins."""
    im = im.convert("RGBA")
    best = None
    for off in (0, 1):
        small = Image.new("RGBA", (im.width // 2, im.height // 2))
        dirty = 0
        for y in range(off, im.height - 1, 2):
            for x in range(off, im.width - 1, 2):
                px = [im.getpixel((x + i, y + j)) for j in (0, 1) for i in (0, 1)]
                dirty += len(set(px)) > 1
                small.putpixel((x // 2, y // 2), max(px, key=px.count))
        if best is None or dirty < best[0]:
            best = (dirty, small)
    if best[0] > 40:
        sys.exit(f"not a 2x picture ({best[0]} mixed blocks)")
    return best[1]


def drop_rows(im, count, keep):
    """Remove `count` rows, each the one most like the row below it. Dropped rows
    stay 2 apart, spread over the body, and out of the `keep` range."""
    rows = [[im.getpixel((x, y)) for x in range(im.width)] for y in range(im.height)]

    def dist(a, b):
        if (a[3] < 128) != (b[3] < 128):
            return 60
        return 0 if a[3] < 128 else sum((p - q) ** 2 for p, q in zip(lab(a[:3]), lab(b[:3]))) ** 0.5

    free = [y for y in range(1, im.height - 2) if not keep[0] <= y < keep[1]]
    cost = {y: sum(dist(a, b) for a, b in zip(rows[y], rows[y + 1])) for y in free}
    # split the free rows into `count` even bands and take each band's cheapest
    gone = set()
    for i in range(count):
        band = free[i * len(free) // count:(i + 1) * len(free) // count]
        gone.add(min((y for y in band if y - 1 not in gone), key=cost.get, default=band[-1]))
    out = Image.new("RGBA", (im.width, im.height - len(gone)))
    for i, y in enumerate(y for y in range(im.height) if y not in gone):
        for x in range(im.width):
            out.putpixel((x, i), rows[y][x])
    return out


def fit(im, face):
    im = im.crop(im.getchannel("A").getbbox())
    over = im.height - SIZE
    if over > 0:
        im = drop_rows(im, over, face)
    assert im.width <= SIZE and im.height <= SIZE, im.size
    out = Image.new("RGBA", (SIZE, SIZE))
    out.paste(im, ((SIZE - im.width) // 2, SIZE - im.height))
    return out


def gba(c):
    return tuple(v >> 3 << 3 for v in c[:3])


def recolor(im, colors, keep=()):
    out = im.copy()
    for y in range(im.height):
        for x in range(im.width):
            p = im.getpixel((x, y))
            new = colors.get("%02x%02x%02x" % gba(p))
            if p[3] >= 128 and new and not any(l <= x < r and t <= y < b for l, t, r, b in keep):
                out.putpixel((x, y), tuple(bytes.fromhex(new)) + (255,))
    return out


def indexed(im):
    """RGBA -> 16-color image. Colors the GBA can't tell apart become one, then the
    cheapest pair (how different, times how many pixels change) until 15 are left."""
    count = {}
    for p in im.get_flattened_data() if hasattr(im, "get_flattened_data") else im.getdata():
        if p[3] >= 128:
            count[gba(p)] = count.get(gba(p), 0) + 1
    to = {c: c for c in count}
    before = len(count)
    while len(count) > MAX_COLORS:
        a, b = min(((a, b) for a in count for b in count if a != b and count[a] <= count[b]),
                   key=lambda ab: count[ab[0]] * sum((p - q) ** 2 for p, q in zip(lab(ab[0]), lab(ab[1]))) ** 0.5)
        count[b] += count.pop(a)
        to = {c: b if t == a else t for c, t in to.items()}
    pal = sorted(count, key=sum, reverse=True)
    out = Image.new("P", im.size, 0)
    out.putpalette([v for c in [TRANSPARENT] + pal for v in c] + [0] * (45 - 3 * len(pal)))
    for y in range(im.height):
        for x in range(im.width):
            p = im.getpixel((x, y))
            if p[3] >= 128:
                out.putpixel((x, y), 1 + pal.index(to[gba(p)]))
    return out, before


def sprites(pack):
    """{name: (front pic or None, overworld sheet)}, both indexed."""
    fronts, walks = {}, {}
    for name, (pic, walk, face, _, _) in CAST.items():
        new_front, new_walk = RECOLOR.get(name, ({}, {}))
        front = pic and fit(halve(Image.open(os.path.join(pack, pic + ".png"))), face)
        fronts[name] = front and indexed(recolor(front, new_front, KEEP.get(name, ())))[0]
        sheet = halve(Image.open(os.path.join(pack, walk + ".png")))
        walks[name] = Image.new("RGBA", (16, 32 * len(FRAMES)))
        for i, (r, c) in enumerate(FRAMES):
            walks[name].paste(sheet.crop((16 * c, 24 * r, 16 * c + 16, 24 * r + 24)), (0, 32 * i + 8))
        walks[name] = recolor(walks[name], new_walk)
    paired = {n for group in SHARED for n in group}
    out = {}
    for group in SHARED + [(n,) for n in CAST if n not in paired]:
        both = Image.new("RGBA", (16 * len(group), 32 * len(FRAMES)))
        for i, n in enumerate(group):
            both.paste(walks[n], (16 * i, 0))
        both, before = indexed(both)
        print(f"{' + '.join(group)}: {before} walking colors, {min(before, MAX_COLORS)} kept")
        for i, n in enumerate(group):
            out[n] = (fronts[n], both.crop((16 * i, 0, 16 * i + 16, both.height)))
    return {n: out[n] for n in CAST}


def install(pack):
    os.makedirs(OUT, exist_ok=True)
    for name, (front, walk) in sprites(pack).items():
        if front:
            front.save(os.path.join(OUT, f"{name}_front_pic.png"), bits=4)
        walk.save(os.path.join(OUT, f"{name}_overworld.png"), bits=4)


def mock(pack, path):
    font, big = ImageFont.load_default(20), ImageFont.load_default(26)
    cols, w, h = 3, 560, 330
    rows = (len(CAST) + cols - 1) // cols
    img = Image.new("RGB", (cols * w, rows * h), (236, 239, 244))
    draw = ImageDraw.Draw(img)

    def paste(im, box, scale, at):
        im = im.crop(box)
        mask = im.point(lambda v: 255 if v else 0, "L")
        size = (im.width * scale, im.height * scale)
        img.paste(im.convert("RGB").resize(size, Image.NEAREST), at, mask.resize(size, Image.NEAREST))

    for i, (name, (front, walk)) in enumerate(sprites(pack).items()):
        x, y = i % cols * w, i // cols * h
        draw.rectangle((x + 4, y + 4, x + w - 5, y + h - 5), outline=(190, 196, 208))
        draw.text((x + 16, y + 10), name.upper().replace("_", " & "), fill=(20, 24, 32), font=big)
        old_pic, old_walk = CAST[name][3:]
        for j, (label, p) in enumerate((("before", old_pic and Image.open(os.path.join(PICS, old_pic + ".png"))),
                                        ("after", front))):
            px = x + 12 + j * 200
            if p:
                draw.text((px + 60, y + 48), label, fill=(90, 98, 112), font=font)
                paste(p, (0, 0, 64, 64), 3, (px, y + 96))
        old = Image.open(os.path.join(PEOPLE, old_walk + ".png"))
        paste(old, (0, 0, 16, 32), 4, (x + 410, y + 40))
        for k, f in enumerate((0, 2)):
            paste(walk, (0, 32 * f, 16, 32 * f + 32), 4, (x + 410 + k * 68, y + 180))
    img.save(path)


if __name__ == "__main__":
    if len(sys.argv) == 4 and sys.argv[2] == "--mock":
        mock(sys.argv[1], sys.argv[3])
    elif len(sys.argv) == 2:
        install(sys.argv[1])
    else:
        sys.exit(__doc__)
