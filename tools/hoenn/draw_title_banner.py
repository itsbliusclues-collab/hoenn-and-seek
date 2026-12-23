#!/usr/bin/env python3
"""HS2 (Dec 23): the title screen's banner, HnS's HEART & SOUL with + HOENN & SEEK below it.

    tools/hoenn/draw_title_banner.py        (no arguments; run it after changing the banner)

Reads HnS's banner (graphics/title_screen/hns/emerald_version.png, left as it is)
and writes hs2_version.png next to it, which src/graphics.c loads instead.

The banner is two 64x32 sprites side by side, stored one above the other in a
64x64 sheet. HnS's words use 19 of the 32 rows, so the second line fits in the
same two sprites, and costs no video memory and no extra code: HEART & SOUL
moves up to row 0, and VERSION_BANNER_Y_GOAL (src/title_screen.c) puts the
sprites the same 7 rows lower, so HEART & SOUL stays exactly where HnS has it.
"""
import os

from PIL import Image

DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "graphics/title_screen/hns")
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


def main():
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


if __name__ == "__main__":
    main()
