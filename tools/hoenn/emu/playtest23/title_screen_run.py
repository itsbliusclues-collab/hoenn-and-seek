#!/usr/bin/env python3
"""HS2 (Dec 23): the title screen with + HOENN & SEEK below HEART & SOUL.

    python3 title_screen_run.py ROM.gba OUT_DIR        (needs ~/emu/harness; no save)

Finds the title screen by gMain.callback2, then takes pictures both ways in:
left alone (the banner fades in while it falls into place) and skipped with a
button (it jumps there). Checks that both end on the same banner, that the ROM
header says POKEMON HS2, and that START still leads to the main menu.
Works on debug and release ROMs; reads the .elf next to the ROM.
"""
import os
import subprocess
import sys

from PIL import Image

ROM, OUT = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
HARNESS = os.path.expanduser("~/emu/harness")
os.makedirs(OUT, exist_ok=True)

syms = {}
for line in subprocess.run(["arm-none-eabi-nm", ROM[:-4] + ".elf"], capture_output=True, text=True, check=True).stdout.splitlines():
    addr, _, name = line.split(None, 2)
    syms.setdefault(name, int(addr, 16))
CALLBACK2 = syms["gMain"] + 4


def run(cmds):
    out = subprocess.run([HARNESS, ROM], input="\n".join(cmds) + "\n", capture_output=True, text=True, timeout=120, cwd=OUT).stdout
    return [int(l.split(": ")[1], 16) for l in out.splitlines() if ": " in l]


def shot(name):
    return Image.open(f"{OUT}/{name}.png").convert("RGB")


def main():
    header = open(ROM, "rb").read()[0xA0:0xAC].decode()
    assert header == "POKEMON HS2\0", header

    # START skips the intro. Press it until the title screen's own setup runs.
    init = syms["CB2_InitTitleScreen"] | 1
    cmds = []
    for _ in range(400):
        cmds += ["press START 2", f"r32 {CALLBACK2:x}"]
    start = run(cmds).index(init)
    boot = ["press START 2"] * (start + 1)

    # Left alone: the logo shines (about 280 frames), then the banner falls for 63.
    names, cmds = [], boot[:]
    for f in range(0, 640, 20):
        names.append(f"fall_{f:03d}")
        cmds += ["wait 20", f"shot {names[-1]}.png"]
    run(cmds + ["savestate title.ss"])

    # Skipped with SELECT, then START into the main menu.
    run(boot + ["wait 60", "press SELECT 4", "wait 30", "press SELECT 4", "wait 60", "shot skipped.png",
                       "press START 4", "wait 120", "shot menu.png"])
    # Its plain blue, since the release build has no symbol for the menu's callback.
    assert shot("menu").getpixel((120, 150)) == (140, 148, 255), "START didn't open the main menu"

    area = (60, 45, 180, 82)  # both lines of the banner
    assert shot(names[-1]).crop(area).tobytes() == shot("skipped").crop(area).tobytes(), "the two ways in differ"
    print("title screen ok:", header.strip("\0"))


main()
