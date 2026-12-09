#!/usr/bin/env python3
"""Hoenn & Seek: overworld sprites for the three friend trainers, drawn from
the Fiverr artist's trainer pics (Dec 9 2026).

Aidan commissioned new trainer pics for ATHLETE BROCK, HYPE BEAST BRIDGETTE
and SKYDIVER AIDAN. This tool draws matching overworld sheets (HnS's 10
frames of 16x32: down, up, left, walk down x2, walk up x2, walk left x2, and
the arms-up frame) so the game's two sprites of each friend agree.

Like 2.1-01's mockups, each sheet is a repaint of an HnS overworld sprite
that already has the right build and walk cycle, so the style, the outline
and the animation match the rest of the game:

  Brock      HnS's COOLTRAINER (M): spiky hair. Black hair, a blue jacket
             with long sleeves open over a dark grey shirt, charcoal
             trousers, black shoes (his pic).
  Bridgette  HnS's LASS: long hair. A mustard beanie over long brown hair,
             a green hoodie with grey sleeves, grey trousers, light grey
             sneakers (her pic).
  Aidan      HnS's ENGINEER: the round hard hat becomes a black skydiving
             helmet with clear goggles; a pale-blue wing suit with black
             sleeves and a wing membrane under each arm, grey-blue legs
             (his pic).

A repaint is three kinds of change, all listed per friend below:
  - palette: every index the base uses gets the friend's colour (the
    colours are picked from the artist's pic, so both sprites match);
  - swaps: inside a box, index a -> b (to split one palette entry the base
    shares between two parts, e.g. hair outline vs trousers);
  - pixels: a few drawn pixels (goggles, wings, the jacket's open front).
Boxes and pixels are written for the standing-down frame's rows; on every
other frame they move by how much that frame's sprite starts lower or
higher (walk frames bob one row down, the arms-up frame one row up), so one
rule covers the whole walk cycle. A rule can be limited to some frames.

Usage:
  tools/hoenn/draw_friend_overworlds.py OUT_DIR [--mock]
Writes <name>_overworld.png (indexed, 16 colours, 160x32) for each friend;
--mock also writes friends_overworld_mockup.png, a before/after sheet with
the trainer pics. Install them with tools/hoenn/install_friend_sprites.py
after copying them into hoenn-docs/2.1-mockups/friends/.
"""
import os
import sys

from PIL import Image, ImageDraw

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
OW = os.path.join(ROOT, "graphics/object_events/pics/people")
FRIENDS_DIR = os.path.join(ROOT, "hoenn-docs/2.1-mockups/friends")

FRAMES = 10
DOWN, UP, LEFT = (0, 3, 4, 9), (1, 5, 6), (2, 7, 8)
ALL = tuple(range(FRAMES))
# Letters used in a friend's "rows" (Bridgette's beanie).
ROW_KEY = {"D": 13, "M": 5, "S": 11, "_": 0}

# ---------------------------------------------------------------------------
# The three friends. Colours are RGB; every index the result uses must be
# listed in "palette" (index 0 is transparent).
# ---------------------------------------------------------------------------
FRIENDS = {
    "brock": {
        "base": "cooltrainer_m_hns.png",
        "palette": {
            1: (248, 216, 200), 2: (232, 176, 144), 3: (192, 136, 104),
            4: (104, 72, 72),                                  # skin
            8: (94, 94, 100), 9: (56, 56, 60), 10: (24, 24, 28),  # hair
            11: (64, 101, 172), 12: (47, 73, 130), 13: (21, 38, 77),  # jacket
            5: (94, 94, 94), 6: (56, 56, 56), 7: (34, 34, 36),  # shirt/trousers
            14: (255, 255, 255), 15: (0, 0, 0),
        },
        "swaps": [
            # Long blue sleeves: the base's bare upper arms (rows 22-24, the
            # outer four columns) take the jacket's colours; hands stay.
            (ALL, (0, 22, 4, 25), {1: 11, 2: 11, 3: 12, 4: 13}),
            (ALL, (12, 22, 16, 25), {1: 11, 2: 11, 3: 12, 4: 13}),
            # The open jacket shows a dark grey shirt down the middle.
            (DOWN, (7, 23, 9, 26), {10: 7, 11: 6, 12: 7}),
            # The base outlines its cheeks with the shirt's dark brown,
            # which is the jacket's navy here: make it hair (sideburns).
            (ALL, (0, 0, 16, 22), {13: 10}),
            # Charcoal trousers and black shoes (the base shares its hair
            # outline with the trousers, so the legs get their own greys).
            (ALL, (0, 26, 16, 32), {10: 6, 11: 5, 12: 6, 13: 7, 9: 10, 8: 9}),
        ],
        "pixels": [],
    },
    "bridgette": {
        "base": "lass_hns.png",
        "palette": {
            1: (248, 216, 200), 2: (232, 176, 144), 3: (192, 136, 104),
            4: (104, 72, 72),
            5: (214, 168, 78), 11: (158, 116, 48),               # beanie
            6: (128, 96, 70), 7: (92, 66, 48), 13: (50, 34, 26),  # hair
            8: (88, 140, 98), 9: (60, 100, 72), 10: (30, 56, 40),  # hoodie
            14: (176, 176, 180), 12: (110, 110, 116),            # greys
            15: (0, 0, 0),
        },
        "swaps": [
            # The LASS's red hair ribbon (seen from behind and the side)
            # is just hair here.
            (ALL, (0, 0, 16, 24), {11: 7, 12: 13}),
            # The hoodie's hood and shoulders show under the hair's ends.
            (DOWN + UP, (2, 23, 4, 24), {7: 8, 13: 10}),
            (DOWN + UP, (12, 23, 14, 24), {7: 8, 13: 10}),
            # Grey hoodie sleeves on the upper arms (hands stay skin).
            (ALL, (0, 24, 6, 25), {1: 14, 2: 14, 3: 12, 4: 12}),
            (ALL, (10, 24, 16, 25), {1: 14, 2: 14, 3: 12, 4: 12}),
            # The LASS's white waist bow becomes the hoodie's pocket.
            (ALL, (0, 24, 16, 27), {14: 9}),
            # Below the hoodie: grey trousers (the dress's hem rows) ...
            (ALL, (0, 27, 16, 29), {8: 14, 9: 12, 10: 12}),
            # ... and light grey sneakers.
            (ALL, (0, 29, 16, 32), {12: 14, 9: 12, 10: 12}),
        ],
        "pixels": [],
        # The beanie, drawn whole (Aidan, Dec 9: it has to read as a knit
        # beanie, not as hair or a helmet): a ribbed cuff snug on the head
        # and a soft crown that slouches toward the back, shaded on that side.
        "rows": [
            (DOWN + UP, 10, [
                "........DDD.....",
                "......DDMMMD....",
                "....DDMMMMMSD...",
                "...DMMMMMMMMSD..",
                "...DMMMMMMMMSD..",
                "..DSMSMSMSMSSD..",
                "..DSMSMSMSMSSD..",
            ]),
            (LEFT, 10, [
                ".........DDD....",
                "......DDDMMSD...",
                "....DDMMMMMMSD..",
                "...DMMMMMMMMSD..",
                "..DMMMMMMMMMSD..",
                ".DSMSMSMSMSMSD..",
                ".DSMSMSMSMSMSD..",
            ]),
        ],
    },
    "aidan": {
        "base": "engineer_hns.png",
        "palette": {
            1: (248, 216, 200), 2: (232, 176, 144), 3: (192, 136, 104),
            4: (104, 72, 72),
            5: (228, 239, 243), 6: (126, 192, 218), 7: (81, 132, 163),
            13: (47, 87, 112),                                   # wing suit
            8: (80, 85, 90), 9: (40, 42, 44), 10: (16, 16, 18),  # black parts
            11: (152, 162, 164), 12: (90, 106, 110),             # legs
            14: (255, 255, 255), 15: (0, 0, 0),
        },
        "swaps": [
            # The hard hat (and the hair under it) becomes a black helmet.
            (ALL, (0, 0, 16, 23), {5: 8, 6: 9, 7: 10, 13: 10}),
            # Black sleeves stay the base's purple-arm indices (8, 9, 10,
            # recoloured); the overalls become the wing suit (5, 6, 7, 13,
            # recoloured), its belt row stays the darkest blue.
            # Grey-blue legs below the belt, black shoes.
            (ALL, (0, 28, 16, 32), {5: 11, 6: 11, 7: 12, 13: 12}),
        ],
        "pixels": [
            # Clear goggles over the eyes, black rims, facing down ...
            (DOWN, [(4, 21, 10), (5, 21, 14), (6, 21, 14), (7, 21, 10),
                    (8, 21, 10), (9, 21, 14), (10, 21, 14), (11, 21, 10)]),
            # ... and from the side.
            (LEFT, [(2, 21, 10), (3, 21, 14), (4, 21, 14), (5, 21, 10)]),
            # The wing suit's membranes hang from each arm to the knee.
            ((0, 1, 3, 4, 5, 6), [(1, 26, 15), (2, 26, 7), (1, 27, 15),
                                  (2, 27, 6), (2, 28, 15),
                                  (14, 26, 15), (13, 26, 7), (14, 27, 15),
                                  (13, 27, 6), (13, 28, 15)]),
        ],
    },
}


def frame_tops(im):
    """First non-transparent row of each frame."""
    px = im.load()
    tops = []
    for f in range(FRAMES):
        tops.append(next(y for y in range(32)
                         if any(px[16 * f + x, y] for x in range(16))))
    return tops


def draw(name):
    spec = FRIENDS[name]
    im = Image.open(os.path.join(OW, spec["base"]))
    assert im.mode == "P" and im.size == (16 * FRAMES, 32), spec["base"]
    im = im.copy()
    px = im.load()
    tops = frame_tops(im)
    shift = [t - tops[0] for t in tops]

    for frames, box, mapping in spec["swaps"]:
        x0, y0, x1, y1 = box
        for f in frames:
            for y in range(y0 + shift[f], y1 + shift[f]):
                for x in range(x0, x1):
                    if 0 <= y < 32 and px[16 * f + x, y] in mapping:
                        px[16 * f + x, y] = mapping[px[16 * f + x, y]]
    for frames, y0, rows in spec.get("rows", []):
        # Whole rows drawn as text ('.' leaves a pixel as it is).
        for f in frames:
            for dy, row in enumerate(rows):
                for x, ch in enumerate(row):
                    if ch != ".":
                        px[16 * f + x, y0 + dy + shift[f]] = ROW_KEY[ch]
    for frames, points in spec["pixels"]:
        for f in frames:
            for x, y, idx in points:
                px[16 * f + x, y + shift[f]] = idx

    used = set(im.tobytes()) - {0}
    missing = used - set(spec["palette"])
    assert not missing, f"{name}: indices without a colour: {sorted(missing)}"
    pal = [0] * 48
    pal[0:3] = [115, 197, 164]
    for i, c in spec["palette"].items():
        pal[3 * i:3 * i + 3] = list(c)
    im.putpalette(pal + [0] * (768 - 48))
    return im


def rgba(im):
    """Indexed sprite -> RGBA with index 0 transparent."""
    mask = Image.frombytes("L", im.size, bytes(255 if v else 0 for v in im.tobytes()))
    out = im.convert("RGBA")
    out.putalpha(mask)
    return out


def mock(sheets, out):
    """Before/after sheet: artist's pic, the placeholder overworld (before)
    and the new one (after), all four facings big, on grass."""
    scale_ow, scale_pic = 4, 2
    names = list(sheets)
    row_h = 64 * scale_pic + 24
    W, H = 1120, 30 + row_h * len(names) + 20
    sheet = Image.new("RGB", (W, H), (248, 248, 248))
    d = ImageDraw.Draw(sheet)
    d.text((10, 8), "Friend overworld sprites: BEFORE (2.1 placeholder) / AFTER (from the Fiverr pics)", fill="black")
    labels = {"brock": "ATHLETE BROCK", "bridgette": "HYPE BEAST BRIDGETTE", "aidan": "SKYDIVER AIDAN"}
    for r, n in enumerate(names):
        y = 30 + r * row_h
        d.text((10, y), labels[n], fill="black")
        pic = rgba(Image.open(os.path.join(FRIENDS_DIR, f"{n}_front_pic.png")))
        sheet.paste((168, 208, 160), (10, y + 14, 10 + 64 * scale_pic, y + 14 + 64 * scale_pic))
        sheet.paste(pic.resize((64 * scale_pic,) * 2, Image.NEAREST), (10, y + 14),
                    pic.resize((64 * scale_pic,) * 2, Image.NEAREST))
        for k, (label, ow) in enumerate((("before", Image.open(os.path.join(FRIENDS_DIR, f"{n}_overworld.png"))),
                                         ("after", sheets[n]))):
            x0 = 160 + k * 480
            d.text((x0, y), label, fill="black")
            ow = rgba(ow)
            strip = Image.new("RGBA", (16 * 6 + 5 * 2, 24), (168, 208, 160, 255))
            for j, f in enumerate((0, 1, 2, 3, 7, 9)):
                fr = ow.crop((16 * f, 8, 16 * f + 16, 32))
                strip.alpha_composite(fr, (j * 18, 0))
            big = strip.resize((strip.width * scale_ow, strip.height * scale_ow), Image.NEAREST)
            sheet.paste(big, (x0, y + 14))
    d.text((10, H - 16), "overworld frames: down, up, left, walk down, walk left, arms up (4x); pics 2x", fill="black")
    sheet.save(out)


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    sheets = {}
    for n in FRIENDS:
        sheets[n] = draw(n)
        sheets[n].save(os.path.join(out, f"{n}_overworld.png"), bits=4)
    if "--mock" in sys.argv:
        mock(sheets, os.path.join(out, "friends_overworld_mockup.png"))


if __name__ == "__main__":
    main()
