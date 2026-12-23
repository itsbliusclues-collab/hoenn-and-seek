#!/usr/bin/env python3
"""Hoenn & Seek: the SINNOH visitors' walking sprites (Dec 23, Aidan).

    python3 tools/hoenn/install_sinnoh_walkers.py    -> graphics/hoenn/sinnoh/<name>_overworld.png

Nineteen come from Pokemon Platinum's own sheets, ripped by spaceemotion (credit asked for) and redblueyellow
(LUCAS and DAWN); PAUL from EPaulM's sheet, whose battle picture we use too. LOOKER, CHARON, ZOEY and REGGIE
aren't on any of them, so each is drawn over a Platinum person of the same build. The sheets are in
hoenn-docs/2.3-mockups/ (sinnoh-walking, and sinnoh-gen4 for PAUL).

Platinum's people are up to 25 pixels wide and three pixels taller than ours. Shrinking them would smear faces a few
pixels big, so whole rows come out of the hair and whole columns out of the width: every pixel left is the original's.
trim() takes the ones that differ least from a neighbour, in mirrored pairs from the front and back; FORCE has the
few chosen by hand. Most end up 16 wide like everyone else. The ones in WIDE keep more, in a 32x32 frame, because
their shape is the point (WAKE's bulk, BYRON's cape, CANDICE's braids).

Each sheet is nine frames, stacked, in the order sAnimTable_Standard wants: down, up, left, then two steps of each."""
import os
from itertools import combinations
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../..")
DOCS = os.path.join(ROOT, "hoenn-docs/2.3-mockups")
OUT = os.path.join(ROOT, "graphics/hoenn/sinnoh")
TRANSPARENT = (115, 197, 164)

# Where each one is: the leaders' sheet has a column each ("-" is the gap), the NPCs' "Other" row the rest.
LEADERS = ("roark gardenia maylene crasher_wake fantina byron candice volkner - aaron bertha flint lucian cynthia").split()
OTHERS = {"barry": 6, "rowan": 7, "palmer": 9, "riley": 10}
NPC_ROWS = (97, 385, 673, 961, 1249, 1561)   # the top of each block of people on the NPCs' sheet
VIEWS = ((0, 3, 4), (1, 5, 6), (2, 7, 8))    # frames that share a direction: standing first, then the steps

WIDE = {"crasher_wake": 19, "byron": 20, "candice": 21, "riley": 20, "palmer": 18}
# (view, what) -> the columns or rows to lose, where the cheapest loss isn't the best looking
FORCE = {"cynthia": {(0, "cols"): (6, 9, 15, 21, 24)},   # her visible eye stays blue
         "volkner": {(1, "rows"): (9, 11, 13)},
         "barry": {(0, "cols"): (11, 15, 19), (0, "rows"): (10, 12, 14), (1, "rows"): (10, 12, 14)},
         "zoey": {(0, "rows"): (8, 12, 14)}}             # keeps the sunglasses

_sheets = {}


def sheet(name):
    if name not in _sheets:
        _sheets[name] = Image.open(os.path.join(DOCS, name + ".png")).convert("RGBA")
    return _sheets[name]


def pixels(im):
    p = im.load()
    return [p[x, y] for y in range(im.height) for x in range(im.width)]


def cell(im, x, y):
    """One 32x32 cell with its backdrop colour made transparent."""
    c = im.crop((x, y, x + 32, y + 32))
    backdrop = c.getpixel((0, 0))
    c.putdata([(0, 0, 0, 0) if p == backdrop else p for p in pixels(c)])
    return c


def column(im, x, y, rows=(0, 1, 2, 5, 6, 3, 4, 7, 8)):   # the sheets have the steps up before the steps down
    return [cell(im, x, y + 32 * r) for r in rows]


def npc(block, col):
    return column(sheet("sinnoh-walking/platinum-npcs"), 17 + 32 * col, NPC_ROWS[block])


def sheet_cells(who):
    if who in ("lucas", "dawn"):   # rows down, up, left, right; columns stand, step, stand, step
        im = sheet("sinnoh-walking/platinum-" + who)
        return [cell(im, 2 + 34 * c, 2 + 34 * r)
                for r, c in ((0, 0), (1, 0), (2, 0), (0, 1), (0, 3), (1, 1), (1, 3), (2, 1), (2, 3))]
    if who in LEADERS:
        return column(sheet("sinnoh-walking/platinum-leaders"), 65 + 32 * LEADERS.index(who), 113)
    im, x = sheet("sinnoh-walking/platinum-npcs"), 17 + 32 * OTHERS[who]
    if who == "riley":   # he has right-facing frames of his own, so his rows come in another order (ours mirror the left)
        return column(im, x, NPC_ROWS[5], (0, 1, 2, 6, 7, 4, 5, 8, 9))
    return column(im, x, NPC_ROWS[5])


# ---- the four drawn ones ----

BLACK, SKIN, SHADE = (0, 0, 0), (248, 208, 184), (216, 160, 120)
_letters = {}


def letters(**colours):
    """What put()'s letters stand for from here on."""
    _letters.clear()
    _letters.update(colours)


def recolour(f, colours, rows=(0, 32)):
    p = f.load()
    for y in range(*rows):
        for x in range(32):
            if p[x, y][3] and p[x, y][:3] in colours:
                p[x, y] = colours[p[x, y][:3]] + (255,)


def put(frames, view, rows):
    """Draw over one direction. rows: {y: (first x, letters)} as in its standing frame; "." leaves a pixel, "-" clears it."""
    ids = VIEWS[view]
    tops = [frames[i].getbbox()[1] for i in ids]   # heads move by a pixel in the steps
    for i, top in zip(ids, tops):
        p = frames[i].load()
        for y, (x0, letters) in rows.items():
            for k, ch in enumerate(letters):
                if ch != ".":
                    p[x0 + k, y + top - tops[0]] = (0, 0, 0, 0) if ch == "-" else _letters[ch] + (255,)


def looker():
    """The scientist without his glasses, his coat turned brown."""
    frames = npc(2, 9)
    for f in frames:
        recolour(f, {(48, 48, 56): (40, 32, 40), (72, 80, 88): (64, 52, 56), (104, 112, 136): (104, 84, 84)})   # hair
        recolour(f, {(232, 232, 248): (200, 160, 104), (184, 184, 216): (160, 120, 72),    # coat
                     (152, 152, 160): (136, 96, 64), (128, 128, 144): (112, 80, 56),
                     (64, 104, 64): (40, 32, 40), (64, 144, 80): (64, 52, 56)}, (18, 32))  # shoes
    letters(e=SKIN, f=SHADE, g=(120, 64, 64), b=(40, 32, 40), w=(232, 232, 248), p=(224, 104, 128), v=(112, 80, 56))
    put(frames, 0, {16: (10, "ebbeeeeebbe"),    # heavy brows
                    17: (9, "geewbeeebweeg"),
                    18: (10, "eeebeeebeee"),
                    19: (11, "eeefffeee"),
                    22: (14, "wppw"),           # pink tie, white shirt, brown vest
                    23: (14, "wppw"),
                    24: (14, "vppv"),
                    25: (14, "vvvv")})
    put(frames, 2, {16: (10, "geebbe"),
                    17: (10, "geewbe"),
                    18: (10, "geeebe"),
                    23: (13, "wp")})
    return frames


def charon():
    """PROF. OAK, bald on top with a purple tuft at each side, in round red glasses."""
    frames = npc(5, 8)
    for f in frames:
        recolour(f, {(176, 176, 168): (216, 168, 216), (112, 112, 104): (144, 96, 152), (144, 144, 128): (176, 128, 184)})
        recolour(f, {(144, 96, 136): (112, 112, 128), (184, 136, 184): (144, 144, 160),    # shirt
                     (128, 88, 64): (56, 56, 72)}, (19, 32))                               # trousers
        recolour(f, {(88, 88, 120): (112, 112, 128), (160, 120, 80): SHADE})
    letters(e=SKIN, f=SHADE, r=(208, 48, 72), h=(248, 168, 176), a=BLACK,
            b=(216, 168, 216), c=(144, 96, 152), d=(176, 128, 184))
    put(frames, 0, {5: (10, "----"),
                    6: (7, "-aa---------aa-"),
                    7: (7, "abba-------abba-"),
                    8: (7, "abbbaaaaaaabbba"),
                    9: (7, "abbdeeeeeeedbbba"),
                    10: (7, "adbeeeeeeeeebbda"),
                    11: (8, "adbeeeeeeeeebda"),
                    12: (8, "adceeeeeeeeecda"),
                    15: (11, "rrreeerrr"),
                    16: (11, "rhrrrrrhr"),
                    17: (11, "rrreeerrr")})
    put(frames, 1, {5: (17, "----"),
                    6: (8, "-aa---------aa-"),
                    7: (7, "abba-------abba-"),
                    8: (7, "abbbaaaaaaabbbba"),
                    9: (7, "abbbbeeeeebbbbba"),
                    10: (8, "abbbbeeebbbbbda")})
    put(frames, 2, {5: (11, "----"),
                    6: (10, "-----aaa"),
                    7: (9, "----aabbba"),
                    8: (8, "--aaaebbbbba"),
                    9: (8, "-aeeeedbbbbb"),
                    10: (8, "-aeeeeedbbbb"),
                    11: (9, "-feeeeddbbb"),
                    12: (9, "-feeeeedbb"),
                    15: (11, "rrre"),
                    16: (11, "rhrrr"),
                    17: (11, "rrre")})
    return frames


def zoey():
    """GARDENIA, who has her round bob, in the colours of ZOEY's battle picture."""
    frames = sheet_cells("gardenia")
    hair, strand, outline = (224, 80, 56), (168, 48, 48), (104, 32, 40)
    for f in frames:
        recolour(f, {(168, 168, 216): (232, 232, 248)})
        recolour(f, {(216, 136, 48): hair, (152, 104, 48): strand, (88, 72, 48): outline, (56, 48, 48): outline}, (0, 22))
        recolour(f, {(80, 144, 48): (240, 144, 64), (64, 88, 48): (200, 96, 48), (56, 48, 48): (144, 40, 56)}, (20, 27))
        recolour(f, {(216, 136, 48): (144, 184, 232), (152, 104, 48): (96, 136, 192), (88, 72, 48): (96, 136, 192)}, (25, 32))
        recolour(f, {(80, 144, 48): (152, 96, 56), (64, 88, 48): (152, 96, 56), (56, 48, 48): (144, 40, 56)}, (27, 32))
    letters(k=(40, 40, 56), b=hair, s=(96, 136, 192))
    put(frames, 0, {10: (11, "kkkkkkkkk"),   # sunglasses pushed up on her hair
                    11: (11, "kskbbbksk")})
    put(frames, 2, {10: (10, "kkkk"),
                    11: (10, "kk")})
    return frames


def reggie():
    """The waiter with PAUL's hair colour. No source describes REGGIE's clothes: the green apron is a breeder's (our guess)."""
    frames = npc(1, 7)
    for f in frames:
        recolour(f, {(80, 48, 56): (104, 80, 120), (136, 88, 56): (160, 128, 176), (176, 128, 88): (192, 168, 208)}, (0, 21))
        recolour(f, {(80, 48, 56): (48, 96, 72), (48, 48, 48): (72, 136, 96), (80, 80, 96): (48, 96, 72),   # apron
                     (120, 120, 144): (168, 168, 216)}, (20, 32))
        recolour(f, {(136, 88, 56): (120, 80, 56), (176, 128, 88): (152, 104, 72)}, (24, 32))               # shoes
    return frames


DRAWN = {"looker": looker, "charon": charon, "zoey": zoey, "reggie": reggie}


# ---- trimming ----

def diff(a, b):
    if a[3] != b[3]:
        return 260
    return sum(abs(p - q) for p, q in zip(a, b)) if a[3] else 0


def cost(frames, k, cols):
    """How much is lost with column (or row) k: its distance from the closer neighbour. The face counts double."""
    total = 0
    for f in frames:
        for j in range(32):
            at = (lambda q: f.getpixel((q, j))) if cols else (lambda q: f.getpixel((j, q)))
            if at(k)[3]:
                total += min(diff(at(k), at(k - 1)), diff(at(k), at(k + 1))) * (2 if cols and 15 <= j <= 21 else 1)
    return total


def pick(costs, n):
    """The n cheapest, never two in a row."""
    return min((c for c in combinations(costs, n) if all(b - a > 1 for a, b in zip(c, c[1:]))),
               key=lambda c: sum(costs[k] for k in c))


def trim(who, cells):
    force, goal, out = FORCE.get(who, {}), WIDE.get(who, 16), [None] * 9
    width = 16 if goal == 16 else 32
    for view, ids in enumerate(VIEWS):
        frames = [cells[i] for i in ids]
        x0, x1 = min(f.getbbox()[0] for f in frames), max(f.getbbox()[2] for f in frames)
        need = max(0, x1 - x0 - goal)
        if (view, "cols") in force:
            cols = force[view, "cols"]
        elif view == 1 and len(front) == need:   # the back has the front's outline, so it loses the same columns
            cols = [x + x0 - front_x0 for x in front]
        elif view < 2:
            middle = (x0 + x1 - 1) / 2
            offsets = [k + middle % 1 for k in range(1 if middle % 1 else 2, (x1 - x0) // 2)]
            pairs = {d: cost(frames, int(middle - d), 1) + cost(frames, int(middle + d), 1) for d in offsets}
            cols = [int(middle + s * d) for d in pick(pairs, need // 2) for s in (-1, 1)]
            cols += [int(middle)] * (need % 2)
        else:   # sideways: never the face
            cols = pick({x: cost(frames, x, 1) for x in range(x0 + 6, x1 - 1)}, need)
        if view == 0:
            front, front_x0 = list(cols), x0
        top = frames[0].getbbox()[1]
        rows = force.get((view, "rows")) or pick({y: cost(frames[:1], y, 0) for y in range(top + 2, 15)}, 3)
        for i, f in zip(ids, frames):
            lost = {r + f.getbbox()[1] - top for r in rows}
            xs = [x for x in range(x0, x1) if x not in cols]
            pad = (width - len(xs)) // 2
            out[i] = Image.new("RGBA", (width, 32))
            for j, y in enumerate(y for y in range(32) if y not in lost):
                for k, x in enumerate(xs):
                    out[i].putpixel((k + pad, j + 3), f.getpixel((x, y)))
    return out


def paul():
    """EPaulM's sheet has PAUL loose, not in cells: three columns (step, stand, step), a row for each direction."""
    im = sheet("sinnoh-gen4/paul-sheet-epaulm")
    xs, ys = ((48, 74), (75, 99), (100, 126)), ((107, 134), (140, 167), (76, 103))
    lose = (((4, 6, 8), (2, 9, 16)), ((4, 6, 8), (2, 9, 16)), ((3, 5, 7), (11, 13, 16)))   # rows, columns by view
    out = []
    for view, col in ((0, 1), (1, 1), (2, 1), (0, 0), (0, 2), (1, 0), (1, 2), (2, 0), (2, 2)):
        f = im.crop((xs[col][0], ys[view][0], xs[col][1], ys[view][1]))
        f = f.crop(f.getchannel("A").getbbox())
        kept = [y for y in range(f.height) if y not in lose[view][0]]
        o = Image.new("RGBA", (16, 32))
        for j, y in enumerate(kept):
            # sideways only his hair gets narrower, so face, body and stride stay whole
            cols = range(16) if view == 2 and y >= 16 else [x for x in range(f.width) if x not in lose[view][1]]
            for k, x in enumerate(cols):
                o.putpixel((k, 32 - len(kept) - (col == 1) + j - 1), f.getpixel((x, y)))
        out.append(o)
    return out


def indexed(frames):
    """The nine frames as one 16-colour sheet, a pixel lower than in their cells: that's where our people's feet are."""
    w = frames[0].width
    tall = Image.new("RGBA", (w, 32 * 9))
    for i, f in enumerate(frames):
        tall.paste(f.crop((0, 0, w, 31)), (0, 32 * i + 1))
    data = [p[:3] if p[3] else None for p in pixels(tall)]
    # the GBA keeps five bits a channel
    data = [c and tuple(v & 0xF8 for v in c) for c in data]
    colours = sorted({c for c in data if c})
    assert len(colours) <= 15, len(colours)
    out = Image.new("P", tall.size)
    out.putpalette([v for c in [TRANSPARENT] + colours for v in c] + [0] * (45 - 3 * len(colours)))
    out.putdata([colours.index(c) + 1 if c else 0 for c in data])
    return out


NAMES = [n for n in LEADERS if n != "-"] + ["barry", "lucas", "dawn", "palmer", "riley", "rowan", "paul"] + list(DRAWN)


def frames_of(who):
    if who == "paul":
        return paul()
    return trim(who, DRAWN[who]() if who in DRAWN else sheet_cells(who))


if __name__ == "__main__":
    for who in NAMES:
        indexed(frames_of(who)).save(os.path.join(OUT, who + "_overworld.png"), bits=4)
    print(f"{len(NAMES)} walking sprites -> graphics/hoenn/sinnoh/")
