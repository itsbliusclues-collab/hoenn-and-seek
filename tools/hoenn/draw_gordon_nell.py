#!/usr/bin/env python3
"""Hoenn & Seek 2.3 K12: GORDON's and NELL's sprites, recolored from HnS's own.

Aidan (Dec 22): GORDON is the GENTLEMAN with a recolor, NELL the LASS with a
recolor. He's an old LEAGUE challenger and she's his granddaughter, so they
share a color: he gets a navy suit and hat with a burgundy tie, band and cane,
she gets auburn hair and a blue skirt (the same blue as his suit).

Reads HnS's sprites (left as they are, so every other GENTLEMAN and LASS keeps
their colors) and writes graphics/hoenn/people/:
  <name>_front_pic.png   64x64 battle picture
  <name>_overworld.png   9 frames of 16x32 stacked vertically (2 tiles wide, so
                         the plain png -> 4bpp rule keeps each frame together)
Both keep their own 16-color palette; the build makes the .gbapal from the PNG.

Usage: tools/hoenn/draw_gordon_nell.py            write the game's files
       tools/hoenn/draw_gordon_nell.py --mock F   draw a before/after picture F
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
PICS = os.path.join(ROOT, "graphics/trainers/front_pics")
PEOPLE = os.path.join(ROOT, "graphics/object_events/pics/people")
OUT = os.path.join(ROOT, "graphics/hoenn/people")
FRAMES = 9  # the sheets have a tenth that sAnimTable_Standard never shows

# New colors by palette index; every index not listed keeps its color.
GORDON_PIC = {
    # suit and hat, light to dark
    5: (106, 123, 172), 6: (74, 90, 139), 7: (57, 65, 106), 8: (32, 32, 57),
    # tie and cane
    12: (189, 65, 74), 13: (123, 32, 49),
}
GORDON_OW = {
    5: (106, 123, 180), 6: (65, 82, 131), 7: (32, 32, 65),   # suit and hat
    8: (197, 65, 74), 9: (131, 32, 49), 10: (74, 16, 32),    # hat band, tie, shoes
}
NELL_PIC = {
    10: (213, 98, 57), 11: (131, 49, 41),   # hair (HnS leaves these two unused)
    12: (98, 131, 222), 13: (65, 82, 164),  # skirt and shoes
}
NELL_OW = {
    5: (255, 164, 106), 6: (222, 115, 65), 7: (172, 65, 41),  # hair
    8: (131, 164, 246), 9: (74, 98, 189), 10: (41, 49, 98),  # dress
    11: (98, 131, 222), 12: (65, 82, 164),                   # ribbon and shoes
}


def recolor(im, colors):
    pal = im.getpalette()[:48]
    for i, c in colors.items():
        pal[i * 3:i * 3 + 3] = c
    out = Image.frombytes("P", im.size, im.tobytes())
    out.putpalette(pal)
    return out


def split_gordon_seams(im):
    """The GENTLEMAN's brown outline is both his skin's and his suit's. Move the
    suit's part (the raised sleeve, then all of it below his face except around
    the hand on the cane) onto the suit's darker colors, so no brown seams show
    on the navy. One dot of suit color shades his raised hand: that turns brown."""
    out = im.copy()
    px = out.load()
    px[28, 14] = 4
    for y in range(15, 64):
        for x in range(64 if y >= 22 else 24):
            if px[x, y] == 4 and not (x >= 39 and 37 <= y <= 42):
                px[x, y] = 8 if y >= 57 else 7
    return out


def split_nell_hair(im):
    """The LASS's hair shares its blues with her blouse's outline and her socks,
    and her POKé BALL its red with her skirt. Move just the hair onto the two
    unused colors (its shine onto a skin tone), and the ball and her lips onto
    the hair's red, which reads as a POKé BALL's. Her eyes stay blue."""
    eyes = {(35, 18), (39, 19)}
    out = im.copy()
    px = out.load()
    for y in range(64):
        for x in range(64):
            hair = (y <= 21 or (y <= 24 and x >= 41)) and (x, y) not in eyes  # the head, then the ponytail
            if hair:
                px[x, y] = {5: 3, 6: 10, 7: 11, 8: 11}.get(px[x, y], px[x, y])
            if y <= 35:
                px[x, y] = {12: 10, 13: 10}.get(px[x, y], px[x, y])
    return out


def sprites():
    """{name: (old pic, new pic, old overworld sheet, new overworld sheet)}"""
    def load(folder, name):
        im = Image.open(os.path.join(folder, name))
        assert im.mode == "P" and max(im.tobytes()) < 16, name
        return im
    g, n = load(PICS, "gentleman.png"), load(PICS, "lass.png")
    gow, now = load(PEOPLE, "gentleman_hns.png"), load(PEOPLE, "lass_hns.png")
    return {
        "gordon": (g, recolor(split_gordon_seams(g), GORDON_PIC), gow, recolor(gow, GORDON_OW)),
        "nell": (n, recolor(split_nell_hair(n), NELL_PIC), now, recolor(now, NELL_OW)),
    }


def install():
    os.makedirs(OUT, exist_ok=True)
    for name, (_, pic, _, sheet) in sprites().items():
        pic.save(os.path.join(OUT, f"{name}_front_pic.png"), bits=4)
        tall = Image.new("P", (16, 32 * FRAMES), 0)
        tall.putpalette(sheet.getpalette()[:48])
        for f in range(FRAMES):
            tall.paste(sheet.crop((16 * f, 0, 16 * f + 16, 32)), (0, 32 * f))
        tall.save(os.path.join(OUT, f"{name}_overworld.png"), bits=4)
        print(f"{name}: front pic + {FRAMES} overworld frames")


def mock(path):
    font = ImageFont.load_default(28)
    img = Image.new("RGB", (1360, 960), (236, 239, 244))
    draw = ImageDraw.Draw(img)

    def paste(im, box, scale, at):
        im = im.crop(box)
        mask = Image.frombytes("L", im.size, bytes(255 if b else 0 for b in im.tobytes()))
        size = (im.width * scale, im.height * scale)
        img.paste(im.convert("RGB").resize(size, Image.NEAREST), at, mask.resize(size, Image.NEAREST))

    bases = {"gordon": "GENTLEMAN", "nell": "LASS"}
    for row, (name, (pic, new_pic, ow, new_ow)) in enumerate(sprites().items()):
        y = row * 480
        for col, (label, p, o) in enumerate(((f"Regular {bases[name]}", pic, ow), (name.upper(), new_pic, new_ow))):
            x = col * 680
            draw.text((x + 30, y + 16), label, fill=(20, 24, 32), font=font)
            paste(p, (0, 0, 64, 64), 6, (x + 10, y + 60))
            for i, f in enumerate((0, 1, 2, 3)):
                paste(o, (16 * f, 0, 16 * f + 16, 32), 6, (x + 420 + (i % 2) * 110, y + 40 + (i // 2) * 210))
    img.save(path)


if __name__ == "__main__":
    if len(sys.argv) == 3 and sys.argv[1] == "--mock":
        mock(sys.argv[2])
    else:
        install()
