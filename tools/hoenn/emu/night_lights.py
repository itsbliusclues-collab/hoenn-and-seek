#!/usr/bin/env python3
"""Night lights (Dec 23): photos of Hoenn's lit windows and lamps, with Johto's and Kanto's to compare.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/night_lights.py HOUR OUT.png [SPOT ...]
    e.g. night_lights.py 22 night.png           night_lights.py 13 day.png RustboroCity:16,18

Without spots it tours SPOTS below. A spot is Map:x,y, and the player stands on the
nearest free tile. HOUR 22 is night, 13 day, 19 evening, 5 morning. ROM=old picks
old.gba and old.elf instead of pt.gba, to compare with a build from before a change.
Look for: glass that stays dark, anything lit that isn't a light (water, paving,
roofs, tents), and halos that aren't on their lamp. The rules are in
hoenn-docs/notes/time-and-weather.md, "Hoenn's night lights".

    night_lights.py walk OUT.png    at night: doors opening, back outside, the START menu,
                                    and walking across the edge into a town whose tileset loads then
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "playtest_full")]
import fp
from PIL import Image, ImageDraw
from pt import Emu, grid, map_of, resolve

SPOTS = """GoldenrodCity_hns:19,22 VioletCity_hns:20,20 OlivineCity_hns:18,15 VermilionCity_hns:18,14 CeladonCity_hns:24,14
LittlerootTown:10,9 OldaleTown:8,9 PetalburgCity:12,10 RustboroCity:15,16 RustboroCity:17,30 RustboroCity:27,20
DewfordTown:9,12 SlateportCity:10,14 SlateportCity:30,28 SlateportCity:28,14 MauvilleCity:9,15 MauvilleCity:22,16
MauvilleCity:35,17 VerdanturfTown:10,15 LavaridgeTown:12,8 FallarborTown:8,9 FortreeCity:22,13 LilycoveCity:12,10
LilycoveCity:28,10 LilycoveCity:15,34 LilycoveCity:58,32 MossdeepCity:64,20 MossdeepCity:38,27 SootopolisCity:25,6
SootopolisCity:32,33 PacifidlogTown:9,10 EverGrandeCity:18,8 Route104:6,20 Route104:17,24 Route110:11,68 Route111:32,113
Route112:28,29 Route113:33,7 Route117:51,7 Route119:7,34 Route121:37,8 Route124:70,50""".split()

WALK = sys.argv[1] == "walk"
HOUR, OUT = 22 if WALK else int(sys.argv[1]), sys.argv[2]
ROM = os.environ.get("ROM", "pt")
WORK = f"pt/nl_{ROM}_{HOUR}"
E = Emu(f"{ROM}.gba", f"{ROM}.elf")


def start_state(base):
    """The debug save at HOUR, with no phone calls."""
    s = E.start_clock(E.menu(base, f"{WORK}a.ss"), f"{WORK}b.ss")
    s = E.set_hour(s, f"{WORK}c.ss", HOUR)
    f = resolve("FLAG_HAS_MATCH_CALL", "FLAG_SYS_POKEMON_GET")
    return E.poke(s, f"{WORK}d.ss", flags_on=[f["FLAG_SYS_POKEMON_GET"]], flags_off=[f["FLAG_HAS_MATCH_CALL"]])


def nearest_free(name, x, y):
    rows = grid(name)
    free = [(abs(tx - x) + abs(ty - y), tx, ty) for ty, row in enumerate(rows) for tx, c in enumerate(row) if c in ".~"]
    return min(free)[1:]


# (where to start, what to do): U/D/L/R a step, "~" 10 frames, "=" 3 seconds, "S" START, "B" B, "!" a photo.
WALKS = [
    ("RustboroCity:16,40", "UU~!~!=!D=!S~~!B~~!"),       # POKéMON CENTER
    ("RustboroCity:27,21", "UU~!~!=!D=!"),               # GYM
    ("MossdeepCity:64,17", "UU~!~!=!D=!"),               # Space Center
    ("LilycoveCity:24,26", "UU~!~!=!D=!"),               # Contest Hall
    ("Route104:15,3", "UUUUU~!UUUUUUU~!"),               # into RUSTBORO
    ("Route110:18,97", "DDDDD~!DDDDDDDDDDDD~!"),         # into SLATEPORT
]


def walk_cmds(start, i, spot, path):
    """One of WALKS as harness commands, and its photos."""
    name, at = spot.split(":")
    cmds, shots = [f"loadstate {start}"] + fp.warp_cmds(*map_of(name), *map(int, at.split(",")), None, 340), []
    for c in path:
        if c == "!":
            shots.append((f"{WORK}_w{i}_{len(shots)}.png", f"{spot} photo {len(shots) + 1}"))
            cmds.append(f"shot {shots[-1][0]}")
        else:
            cmds += {"U": ["press UP 16", "wait 2"], "D": ["press DOWN 16", "wait 2"], "L": ["press LEFT 16", "wait 2"],
                     "R": ["press RIGHT 16", "wait 2"], "S": ["press START"], "B": ["press B"],
                     "~": ["wait 10"], "=": ["wait 180"]}[c]
    return cmds, shots


def main(spots):
    start = start_state(os.environ.get("BASE", "pt/base.ss"))
    cmds, shots = [], []
    for i, (spot, path) in enumerate(WALKS if WALK else []):
        more, photos = walk_cmds(start, i, spot, path)
        cmds, shots = cmds + more, shots + photos
    for i, spot in enumerate([] if WALK else spots):
        name, at = spot.split(":")
        x, y = nearest_free(name, *map(int, at.split(",")))
        shots.append((f"{WORK}_{i}.png", f"{name} {x},{y}"))
        cmds += [f"loadstate {start}"] + fp.warp_cmds(*map_of(name), x, y, None, 340) + [f"shot {shots[-1][0]}"]
    E.run(cmds)
    cols = min(6, len(shots))
    sheet = Image.new("RGB", (cols * 244, -(-len(shots) // cols) * 176), (24, 24, 32))
    draw = ImageDraw.Draw(sheet)
    for i, (path, label) in enumerate(shots):
        x, y = i % cols * 244 + 2, i // cols * 176
        draw.text((x, y + 1), label, fill=(255, 255, 255))
        sheet.paste(Image.open(path).convert("RGB"), (x, y + 14))
    sheet.save(OUT)
    print(len(shots), "photos in", OUT)


main(sys.argv[3:] or SPOTS)
