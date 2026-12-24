#!/usr/bin/env python3
"""The player watering a BERRY patch: gold/ and kris/watering_hns.png (Dec 24).

HnS never showed these two sheets, so nobody noticed that they're still Emerald's:
BRENDAN and MAY, drawn with colors that GOLD's and KRIS's palettes don't have (pink
eyes). Now that the WAILMER PAIL waters in HnS, they'd be on screen.

This keeps Emerald's pail and its drops and puts them in the hands of the player's own
standing sprite, in the player's own palette. Nothing else is drawn by hand.
Run it once; the .png files are what the build reads:
    python3 tools/hoenn/draw_watering.py
"""
import os
from PIL import Image

PEOPLE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../graphics/object_events/pics/people")
# Where the pail is on Emerald's six frames, per row: first and last x. Two frames each
# facing down, up and left; the second of each pair has the water falling.
DOWN = {24: (14, 18), 25: (13, 19), 26: (13, 19), 27: (13, 18), 28: (14, 20), 29: (15, 20), 30: (17, 20)}
UP = {22: (20, 22), 23: (20, 23), 24: (20, 23), 25: (20, 23), 26: (20, 22)}
LEFT = {21: (6, 8), 22: (5, 10), 23: (4, 11), 24: (4, 11), 25: (3, 10), 26: (2, 10), 27: (2, 7), 28: (3, 5)}
PAIL = [DOWN, DOWN, UP, UP, LEFT, LEFT]
STANDING = [0, 0, 1, 1, 2, 2]  # the frame of walking_hns.png underneath
WATER = 0xE
# BRENDAN's palette -> the player's: skin, the pail's two reds, water, outlines. GOLD's and
# KRIS's palettes have all of these in the same places.
COLORS = {0x1: 0x2, 0x2: 0x2, 0x3: 0x3, 0x4: 0x4, 0x8: 0xF, 0xA: 0xB, 0xB: 0xC, 0xC: 0xB, 0xD: 0xC, WATER: 0x9, 0xF: 0xF}


def draw(who):
    pail = Image.open(f"{PEOPLE}/brendan/watering.png")
    body = Image.open(f"{PEOPLE}/{who}/walking_hns.png")
    out = Image.new("P", (6 * 32, 32), 0)
    out.putpalette(body.getpalette())
    for f in range(6):
        out.paste(body.crop((STANDING[f] * 16, 0, STANDING[f] * 16 + 16, 32)), (f * 32 + 8, 0))
        for y in range(20, 32):
            first, last = PAIL[f].get(y, (1, 0))
            for x in range(32):
                c = pail.getpixel((f * 32 + x, y))
                drop = c == WATER and not out.getpixel((f * 32 + x, y))
                if c and (first <= x <= last or drop):
                    out.putpixel((f * 32 + x, y), COLORS[c])
    out.save(f"{PEOPLE}/{who}/watering_hns.png", bits=4)


for who in ("gold", "kris"):
    draw(who)
