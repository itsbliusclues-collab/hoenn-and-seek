#!/usr/bin/env python3
"""One picture of every map in the HnS build, taken where the most people stand.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/playtest_sweep/map_tour.py HOUR OUT TYPES [WORKERS]
    e.g. map_tour.py 21 tour_night TOWN,CITY,ROUTE         map_tour.py 14 tour_in INDOOR,UNDERGROUND

Needs pt.gba, pt.elf and pt/base.ss (setup.sh). Look through OUT/*.png yourself: this
finds broken tiles, people in walls or in the dark outside a room, and wrong palettes.
It prints NOT BUILT for maps the HnS build leaves out (the warp is refused; that's fine).
About 220 maps a minute with 3 workers. First used for hoenn-docs/final-playthrough.md.
"""
import glob
import json
import os
import sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, ".."), os.path.join(HERE, "..", "playtest_full")]
import fp
from pt import ROOT, Emu, grid, map_of, resolve

HOUR, OUT, TYPES = int(sys.argv[1]), sys.argv[2], sys.argv[3].split(",")
WORKERS = int(sys.argv[4]) if len(sys.argv) > 4 else 2
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")


def busiest_tile(m):
    """The free tile that sees the most objects, away from the map's edges."""
    rows = grid(m["name"])
    objects = [(o["x"], o["y"]) for o in m.get("object_events") or [] if "x" in o]
    best = None
    for y, row in enumerate(rows):
        for x, tile in enumerate(row):
            if tile not in ".~":
                continue
            seen = sum(abs(ox - x) <= 6 and abs(oy - y) <= 4 for ox, oy in objects)
            edge = (x < 7 or x > len(row) - 8) + (y < 5 or y > len(rows) - 6)
            score = 3 * seen + 2 * (tile == ".") - 4 * edge
            if best is None or score > best[0]:
                best = (score, x, y)
    return best and best[1:]


def start_state():
    """The debug save on a Saturday at HOUR, with a lit cave and no phone calls."""
    s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_a.ss"), f"{OUT}/_b.ss")
    s = E.set_hour(E.set_weekday(s, f"{OUT}/_c.ss", "SAT"), f"{OUT}/_d.ss", HOUR)
    f = resolve("FLAG_HAS_MATCH_CALL", "FLAG_SYS_USE_FLASH", "FLAG_SYS_POKEMON_GET")
    return E.poke(s, f"{OUT}/_e.ss", flags_on=[f["FLAG_SYS_USE_FLASH"], f["FLAG_SYS_POKEMON_GET"]],
                  flags_off=[f["FLAG_HAS_MATCH_CALL"]])


def visit(batch):
    cmds = []
    for name, group, num, x, y in batch:
        cmds += [f"loadstate {START}"] + fp.warp_cmds(group, num, x, y, None, 340)
        cmds += [f"shot {OUT}/{name}.png", f"r32 {E.s('gMapHeader') + 8:x}"]
    for (name, *_), line in zip(batch, E.run(cmds)):
        here = E.addr2sym.get(int(line.split(": ")[1], 16), "?").replace("_MapScripts", "")
        if here != name:
            os.remove(f"{OUT}/{name}.png")
            print("NOT BUILT", name, flush=True)


START = start_state()
jobs = []
for path in sorted(glob.glob(ROOT + "/data/maps/*/map.json")):
    m = json.load(open(path))
    if m.get("game_version") == "frlg" or m["map_type"].replace("MAP_TYPE_", "") not in TYPES:
        continue
    spot = busiest_tile(m)
    if spot:
        jobs.append((m["name"], *map_of(m["name"]), *spot))
print(len(jobs), "maps")
with ThreadPoolExecutor(WORKERS) as pool:
    list(pool.map(visit, [jobs[k:k + 6] for k in range(0, len(jobs), 6)]))
