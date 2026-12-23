#!/usr/bin/env python3
"""HS2 (Dec 23): THE END? after the champions and RED, THE END after PANGEA.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/playtest23/the_end_run.py OUT_DIR

Needs pt.gba, pt.elf and pt/base.ss (setup.sh). Starts the credits from the field
twice, once as the hall of fame does and once as THE HEART does, lets them roll to
the end, and reads the letters off the screen: the "?" is there only the first time.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from PIL import Image
from pt import Emu

OUT = os.path.abspath(sys.argv[1])
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
CALLBACK2 = E.s("gMain") + 4
STEP = 300


def columns_with_ink(path):
    """The 8-pixel columns that THE END's five rows (y 56 to 95) have anything in."""
    im = Image.open(path).convert("RGB")
    ground = im.getpixel((0, 0))
    return [c for c in range(30) if any(im.getpixel((x, y)) != ground for x in range(c * 8, c * 8 + 8) for y in range(56, 96))]


def roll(name, from_heart, steps):
    cmds = ["loadstate pt/base.ss", "press B 4", "wait 40", f"w8 {E.s('sRollingFromHeart'):x} {from_heart}",
            f"w32 {CALLBACK2:x} {E.s('CB2_StartCreditsSequence') | 1}"]
    shots = [f"{OUT}/{name}_{k:03d}.png" for k in range(steps)]
    for s in shots:
        cmds += [f"wait {STEP}", f"shot {s}"]
    E.run(cmds)
    return shots


# column of the first and last tile of each word: T at 1 and "?" up to 28, or T at 3 and D up to 26
WANT = {"question": [c for c in range(1, 29) if c not in (4, 8, 12, 13, 17, 21, 25)],
        "plain": [c for c in range(3, 27) if c not in (6, 10, 14, 15, 19, 23)]}
fail = 0
for name, heart in (("question", 0), ("plain", 1)):
    hit = [s for s in roll(name, heart, 75) if columns_with_ink(s) == WANT[name]]
    print(("  OK   " if hit else "  FAIL ") + name, hit[:1])
    if hit:
        os.replace(hit[0], f"{OUT}/{name}.png")
    fail |= not hit
sys.exit(fail)
