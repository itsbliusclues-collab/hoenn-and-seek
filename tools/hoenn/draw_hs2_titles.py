#!/usr/bin/env python3
"""HS2 (Dec 23): the lettering of the title screen and of THE END?.

    tools/hoenn/draw_hs2_titles.py        (no arguments; run it after changing a drawing)

Draws three pictures from HnS's own, which stay as they are:

graphics/title_screen/hns/hs2_version.png: HEART & SOUL with + HOENN & SEEK below.
  The banner is two 64x32 sprites side by side, stored one above the other in a
  64x64 sheet. HnS's words use 19 of the 32 rows, so the second line fits in the
  same two sprites, and costs no video memory and no extra code: HEART & SOUL
  moves up to row 0, and VERSION_BANNER_Y_GOAL (src/title_screen.c) puts the
  sprites the same 7 rows lower, so HEART & SOUL stays exactly where HnS has it.

graphics/title_screen/hns/hs2_press_start.png: PRESS START with our version
  number below it instead of HnS's v2.0.6. A new version needs a new VERSION here.

graphics/credits/hs2_question_mark.png: the "?" of THE END?, 3x5 tiles like the
  letters that src/credits_hns.c builds THE END from.
"""
import os

from PIL import Image, ImageDraw

GRAPHICS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "graphics")
DIR = os.path.join(GRAPHICS, "title_screen/hns")
OUTLINE, FILL, WHITE = 4, 7, 15  # HnS's palette
HNS_TOP, HNS_ROWS = 7, 19        # the rows HEART & SOUL uses in HnS's sheet
CENTER = 52                      # the middle of HnS's banner, of 128 pixels
TEXT = "+ HOENN & SEEK"

# HnS's lettering, made smaller: 7 rows, one pixel thick.
GLYPHS = {
    "+": (".....", "..#..", "..#..", "#####", "..#..", "..#..", "....."),
    "H": ("#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"),
    "O": (".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."),
    "E": ("####", "#...", "#...", "###.", "#...", "#...", "####"),
    "N": ("#...#", "##..#", "##..#", "#.#.#", "#..##", "#..##", "#...#"),
    "&": (".##..", "#..#.", "#..#.", ".##..", "#..##", "#..#.", ".##.#"),
    "S": (".###.", "#...#", "#....", ".###.", "....#", "#...#", ".###."),
    "K": ("#...#", "#..#.", "#.#..", "##...", "#.#..", "#..#.", "#...#"),
    " ": ("..",) * 7,
}

# "v1.0" in the style and size of HnS's v2.0.6. The characters are HnS's palette:
# outline, then white (W) to gray (b) from top to bottom, with a softening the corners.
VERSION = (
    "......####..#######.",
    ".....#WWW#.#aWWWWWa#",
    ".....##WW#.#WW###WW#",
    ".#.#..#cc#.#cc#.#cc#",
    "#c#c#.#bb###bb###bb#",
    ".#b#..#bb#b#abbbbba#",
    "..#...#############.",
)
VERSION_COLORS = ".#abcW"
VERSION_TOP, VERSION_RIGHT = 8, 124  # it ends where START ends


def draw_second_line(banner, top):
    """A rounded bar like HnS's, 13 rows high from `top`, with TEXT in it."""
    width = sum(len(GLYPHS[c][0]) + 1 for c in TEXT) - 1
    left = CENTER - width // 2
    x0, x1 = left - 6, left + width + 5
    # How far each row is cut in from the ends, for the round corners.
    cut = [4, 2, 1, 1, 0, 0, 0, 0, 0, 1, 1, 2, 4]
    for i, c in enumerate(cut):
        for x in range(x0 + c, x1 - c + 1):
            banner.putpixel((x, top + i), FILL)
    inside = {(x, top + i) for i, c in enumerate(cut) for x in range(x0 + c, x1 - c + 1)}
    for x, y in inside:
        if any(n not in inside for n in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1))):
            banner.putpixel((x, y), OUTLINE)
    x = left
    for ch in TEXT:
        for r, row in enumerate(GLYPHS[ch]):
            for dx, dot in enumerate(row):
                if dot == "#":
                    banner.putpixel((x + dx, top + 3 + r), WHITE)
        x += len(GLYPHS[ch][0]) + 1


def draw_banner():
    sheet = Image.open(os.path.join(DIR, "emerald_version.png"))
    banner = Image.new("P", (128, 32), 0)
    for half in (0, 1):
        rows = sheet.crop((0, 32 * half + HNS_TOP, 64, 32 * half + HNS_TOP + HNS_ROWS))
        banner.paste(rows, (64 * half, 0))
    # The two bars share one row of outline. HnS's banner has a notch in the middle
    # of its lower edge: close it, or a speck of tower shows between them.
    draw_second_line(banner, HNS_ROWS - 1)
    for x in range(CENTER - 8, CENTER + 8):
        if banner.getpixel((x, HNS_ROWS - 2)) == 0:
            banner.putpixel((x, HNS_ROWS - 2), OUTLINE)
    out = Image.new("P", (64, 64), 0)
    out.putpalette(sheet.getpalette()[:48])
    out.paste(banner.crop((0, 0, 64, 32)), (0, 0))
    out.paste(banner.crop((64, 0, 128, 32)), (0, 32))
    out.save(os.path.join(DIR, "hs2_version.png"))


def draw_version():
    sheet = Image.open(os.path.join(DIR, "press_start.png"))
    out = Image.new("P", sheet.size, 0)
    out.putpalette(sheet.getpalette()[:48])
    out.paste(sheet.crop((0, 0, sheet.width, VERSION_TOP)), (0, 0))
    for y, row in enumerate(VERSION):
        for x, c in enumerate(row):
            out.putpixel((VERSION_RIGHT + 1 - len(row) + x, VERSION_TOP + y), VERSION_COLORS.index(c))
    out.save(os.path.join(DIR, "hs2_press_start.png"))


def draw_question_mark():
    """Strokes as thick as THE END's: 8 pixels down, 6 across. Drawn 8 times too
    big and shrunk, since HnS's letters have two in-between shades on their curves."""
    big = 8
    im = Image.new("L", (24 * big, 40 * big), 0)
    d = ImageDraw.Draw(im)

    def box(x0, y0, x1, y1):
        return (x0 * big, y0 * big, x1 * big - 1, y1 * big - 1)

    d.ellipse(box(0, 0, 24, 24), fill=255)           # the bowl...
    d.ellipse(box(8, 6, 16, 18), fill=0)             # ...its hole...
    d.rectangle(box(0, 11, 12, 24), fill=0)          # ...open at the lower left
    d.rectangle(box(8, 18, 16, 28), fill=255)        # the stem
    d.rectangle(box(8, 32, 16, 40), fill=255)        # the dot
    im = im.resize((24, 40), Image.BOX)
    letters = Image.open(os.path.join(GRAPHICS, "credits/the_end_copyright.png"))
    out = Image.new("P", im.size, 1)                 # color 1 is the black behind the letters
    out.putpalette(letters.getpalette()[:48])
    for y in range(40):
        for x in range(24):
            out.putpixel((x, y), (1, 9, 13, 15)[round(im.getpixel((x, y)) / 255 * 3)])
    out.save(os.path.join(GRAPHICS, "credits/hs2_question_mark.png"), bits=4)


def main():
    draw_banner()
    draw_version()
    draw_question_mark()


if __name__ == "__main__":
    main()
