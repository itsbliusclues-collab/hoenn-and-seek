#!/usr/bin/env python3
"""The green light of the forest of the past (data/scripts/hoenn_past_forest.inc).

Writes graphics/hoenn/people/past_light.png: a 16x16 orb with a dithered glow.
The game builds from that file; run this again only to change its look.
"""
import os
from PIL import Image

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "graphics", "hoenn", "people", "past_light.png")
BACK, CORE, MID, RIM = (96, 152, 104), (248, 255, 224), (192, 248, 136), (112, 216, 88)


def color(x, y):
    """The palette slot at (x, y): rings around the middle, the last one a checkerboard."""
    d = ((x - 7.5) ** 2 + (y - 7.5) ** 2) ** .5
    if d < 2.4:
        return 1
    if d < 4:
        return 2
    return 3 if d < 5.4 or (d < 7.2 and (x + y) % 2) else 0


im = Image.new("P", (16, 16))
im.putpalette([c for rgb in (BACK, CORE, MID, RIM) for c in rgb] + [0] * (12 * 3))
im.putdata([color(x, y) for y in range(16) for x in range(16)])
im.save(OUT, bits=4)
