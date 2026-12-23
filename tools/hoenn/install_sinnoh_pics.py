#!/usr/bin/env python3
"""Hoenn & Seek: the SINNOH visitors' battle pictures, fitted to 64x64.

Gen 4 draws trainers on 80x80; ours are 64x64 with 15 colours. Shrinking smears
the lines and the face, so this drops whole rows (and a few columns) of the
body instead and closes the gap: the rows that differ least from a neighbour,
spread evenly between the chin and the shoes. Every pixel that stays is the
original's, faces are never touched, and the colours already fit.

Sources, as Aidan sent them: hoenn-docs/2.3-mockups/sinnoh-gen4/
  <name>.png             POKeMON DIAMOND/PEARL and PLATINUM's own pictures
                         (Bulbagarden Archives)
  ranger-f.png           Diamond/Pearl's RANGER, which ZOEY is drawn over
  paul-sheet-epaulm.png  PAUL, by EPaulM (DeviantArt; CREDITS.md and the
                         credits pages list them)

By hand:
  CHARON  his picture is bigger (128x128) and drawn from behind; the back
          sleeve's edge and the coat's pocket are redrawn, because dropping
          that many rows broke them into dots
  ZOEY    the RANGER's cap becomes short red hair with sunglasses, the rope
          goes, and she gets the anime's orange vest, dark red sleeves and
          socks, light blue shorts and brown boots
  PAUL    his four rarest colours join their nearest

Writes graphics/hoenn/sinnoh/<name>_front_pic.png (index 0 = transparent).
Usage: tools/hoenn/install_sinnoh_pics.py   (no arguments)
"""
import os

from PIL import Image, ImageDraw

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC = os.path.join(ROOT, "hoenn-docs/2.3-mockups/sinnoh-gen4")
OUT = os.path.join(ROOT, "graphics/hoenn/sinnoh")
SIZE = 64
BACKDROP = (152, 208, 160)
# How strongly the dropped rows are pulled towards an even spread.
PULL = 25


def span(*ends):
    """span(a, b, c, d) = a..b-1 and c..d-1"""
    return [i for a, b in zip(ends[::2], ends[1::2]) for i in range(a, b)]


# name -> (rows that may go, (how many columns, columns that may go) or None),
# in the source picture's coordinates. None = it already fits.
PICS = {
    "roark": (span(25, 73), None),
    "gardenia": (span(26, 75), None),
    "maylene": None,
    "crasher-wake": (span(22, 74), (9, span(16, 33, 50, 62))),
    "fantina": (span(28, 36, 45, 75), (5, span(13, 26, 58, 68))),  # 36-44: the star on her dress
    "byron": (span(21, 39, 50, 66), None),  # 39-49: the shovel's handle
    "candice": (span(6, 10, 30, 73), None),  # 6-9: her raised arm
    "volkner": (span(22, 75), None),
    "aaron": (span(28, 73), (4, span(20, 31, 52, 62))),
    "bertha": None,
    "flint": (span(24, 74), None),
    "lucian": (span(28, 74), None),
    "cynthia": (span(23, 79), (2, span(21, 33))),
    "barry": (span(35, 77), None),
    "lucas": (span(36, 74), None),
    "dawn": (span(40, 74), None),
    "palmer": (span(27, 74), (2, span(56, 69))),
    "riley": (span(20, 74), (2, span(21, 30))),
}


def difference(a, b):
    if a == b:
        return 0
    if a is None or b is None:
        return 260  # the outline moves
    return sum(abs(i - j) for i, j in zip(a, b)) / 3 + 40


def drop(rows, count, candidates, gap=2, pull=PULL):
    """rows without the `count` candidates that are missed least, at least `gap` apart."""
    cost = {y: min(sum(difference(a, b) for a, b in zip(rows[y], rows[z]))
                   for z in (y - 1, y + 1) if 0 <= z < len(rows)) for y in candidates}
    step = len(candidates) / count
    best = {}  # last row dropped -> (total cost, rows dropped)
    for k in range(count):
        new = {}
        for i, y in enumerate(candidates):
            before = [best[z] for z in candidates if z <= y - gap and z in best] if k else [(0, [])]
            if before:
                total, chosen = min(before, key=lambda t: t[0])
                new[y] = (total + cost[y] + (i - step * (k + .5)) ** 2 * pull, chosen + [y])
        best = new
    gone = set(min(best.values(), key=lambda t: t[0])[1])
    return [row for y, row in enumerate(rows) if y not in gone]


def turned(rows):
    return [list(r) for r in zip(*rows)]


def load(name, box=None):
    """The picture's rows of (r, g, b) or None, cropped, and the crop's corner."""
    im = Image.open(os.path.join(SRC, name + ".png")).convert("RGBA")
    if box:
        im = im.crop(box)
    x0, y0, x1, y1 = im.getchannel("A").getbbox()
    rows = [[im.getpixel((x, y))[:3] if im.getpixel((x, y))[3] else None for x in range(x0, x1)]
            for y in range(y0, y1)]
    return rows, x0, y0


def fit(name):
    rows, x0, y0 = load(name)
    if PICS[name]:
        body, sides = PICS[name]
        rows = drop(rows, len(rows) - SIZE, [y - y0 for y in body])
        if sides:
            rows = turned(drop(turned(rows), sides[0], [x - x0 for x in sides[1]]))
    return rows


def charon():
    rows, _, _ = load("charon")
    rows = drop(rows, 3, span(1, 9), pull=3)  # hair
    rows = drop(rows, 30, span(22, 91), pull=8)  # body
    rows = turned(drop(turned(rows), 12, span(4, 15, 33, 62), pull=6))
    x0 = (SIZE - len(rows[0])) // 2
    im = Image.new("RGB", (len(rows[0]) + 2 * x0, SIZE))
    grey = rows[38][35 - x0]
    lines = [((43, 23), (45, 26), (0, 0, 0)), ((45, 26), (47, 28), (0, 0, 0)), ((47, 28), (49, 31), (0, 0, 0))]
    pocket = [(35, 40), (35, 37), (41, 35), (44, 35), (47, 39), (47, 41), (43, 44), (38, 44), (35, 40)]
    lines += [(a, b, grey) for a, b in zip(pocket, pocket[1:])]
    for a, b, colour in lines:
        mask = Image.new("1", im.size)
        ImageDraw.Draw(mask).line((a, b), fill=1)
        for y in range(SIZE):
            for x in range(len(rows[0])):
                if mask.getpixel((x + x0, y)):
                    rows[y][x] = colour
    return rows


ZOEY = {
    "A": (0, 0, 0), "e": (255, 213, 189), "f": (222, 164, 123), "h": (173, 107, 90),  # skin
    "b": (222, 82, 57), "d": (140, 44, 40),  # hair
    "o": (247, 148, 66), "v": (189, 115, 57),  # vest (o: also the hair's shine; v: also the boots)
    "r": (148, 41, 74), "q": (90, 28, 52),  # sleeves and socks
    "s": (156, 172, 197), "t": (99, 115, 148),  # shorts
    "w": (115, 74, 49), "N": (255, 255, 255), "M": (180, 180, 197),
}
RANGER = {(0, 0, 0): "A", (222, 90, 57): "B", (49, 49, 49): "C", (139, 65, 57): "D", (255, 213, 189): "E",
          (222, 164, 123): "F", (123, 74, 90): "G", (189, 123, 98): "H", (74, 74, 90): "I", (74, 57, 98): "J",
          (222, 172, 82): "K", (115, 90, 139): "L", (180, 180, 197): "M", (255, 255, 255): "N"}
# From row 8 and column 19 of the RANGER's picture.
ZOEY_HEAD = """
.............ddddd
..........dddbbbbbdd
........ddbbbooobbbbdA
.......dbbbooobbbbbbbdA
......dbbbobbbbbbbbbbbdA
......dbbAAAAbbAAAAbbbdA
.....dbbAMAAAAAMAAAbbbbdA
.....dbbbAAAbbbAAAbbbbbdA
.....dbbbbbbbbbbbbbbdbbdA
....dbbbdbbbbdbbbbdbbdbbdA
....dbbdbbbdbbbbdbbbdbbddA
....dbbdbbdfdbbdfdbbdbbdA
...dbbbdbdhfdhhAMhddbbdA
...dbdbdAMAffffANfhdbbddA
...dbdbdheAffeeeeeddbbdA
...dbdbbAffeeeeeeeAdbdA
....ddbbdhffeeeeefAAdA
.....AddoAfffhhffAvAAA
""".strip("\n").split("\n")
# The RANGER's rope is left of these columns (rows 39-50).
ZOEY_ROPE = {39: 14, 40: 14, 41: 14, 42: 13, 43: 13, 44: 13, 45: 12, 46: 12, 47: 12, 48: 12, 49: 12, 50: 8}


def zoey():
    im = Image.open(os.path.join(SRC, "ranger-f.png")).convert("RGBA")
    skin = {"E": "e", "F": "f", "G": "h", "H": "h"}
    rows = [list(line.ljust(43, ".")) for line in ZOEY_HEAD]
    for y in range(26, 79):
        row = []
        for x in range(43):
            p = im.getpixel((x + 19, y))
            c = RANGER[p[:3]] if p[3] else "."
            if c not in ".AMN":
                if x < ZOEY_ROPE.get(y, 0):
                    c = "."
                elif y < 39:  # vest, sleeves, hands, and the BALL she holds
                    m = {**skin, "B": "o", "D": "v", "C": "q", "I": "r", "J": "q", "L": "r", "K": "f"}
                    if x >= 32 and y <= 32:
                        m.update(B="b", D="d")
                    if (x <= 14 and 30 <= y <= 35) or (21 <= x <= 30 and y >= 34):
                        m.update(E="r", F="r", G="q", H="q")
                    if x >= 30 and y >= 32:
                        m["K"] = "r"
                    c = m[c]
                elif y < 50:  # shorts
                    c = {**skin, "B": "s", "D": "t", "C": "t" if y < 45 else "q", "I": "r"}[c]
                else:  # socks and boots
                    c = {**skin, "B": "v", "D": "w", "C": "q", "I": "r"}[c]
            row.append(c)
        rows.append(row)
    rows = turned([c for c in turned(rows) if any(k != "." for k in c)])
    rows = [[ZOEY.get(c) for c in row] for row in rows]
    return drop(rows, len(rows) - SIZE, span(21, 61))


def paul():
    merge = {(255, 214, 189): (236, 179, 141), (222, 165, 123): (236, 179, 141),
             (189, 123, 99): (194, 141, 118), (168, 111, 89): (194, 141, 118)}
    rows, _, _ = load("paul-sheet-epaulm", (190, 24, 218, 100))  # arms crossed, looking at you
    rows = [[merge.get(p, p) for p in row] for row in rows]
    return drop(rows, len(rows) - SIZE, span(24, 64))


def save(name, rows):
    """Centred, feet on the bottom row, as a 16-colour PNG."""
    colours = sorted({p for row in rows for p in row if p}, key=sum)
    assert len(colours) <= 15 and len(rows) <= SIZE and len(rows[0]) <= SIZE, name
    im = Image.new("P", (SIZE, SIZE))
    x0, y0 = (SIZE - len(rows[0])) // 2, SIZE - len(rows)
    for y, row in enumerate(rows):
        for x, p in enumerate(row):
            if p:
                im.putpixel((x + x0, y + y0), colours.index(p) + 1)
    palette = [v for c in [BACKDROP] + colours for v in c]
    im.putpalette(palette + [0] * (48 - len(palette)))
    im.save(os.path.join(OUT, name.replace("-", "_") + "_front_pic.png"), bits=4)
    return len(colours)


def main():
    os.makedirs(OUT, exist_ok=True)
    pics = {name: fit(name) for name in PICS}
    pics.update(charon=charon(), zoey=zoey(), paul=paul())
    for name, rows in pics.items():
        print(f"{name}: {save(name, rows)} colours")


if __name__ == "__main__":
    main()
