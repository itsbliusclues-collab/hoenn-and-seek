"""The rotating gates of FORTREE's GYM and one TRICK HOUSE room: where they stand, and a way through.

The game keeps them in src/rotating_gate.c, not on the map. Each gate has two or three arms around
a corner between four tiles. Walking into an arm turns the gate a quarter, unless a wall stops
one of its arms. route() tries every step and every position of the gates at once, so the red line
in the book is the answer: walk it, and each gate turns out of the way.
"""
import collections, functools, re

from PIL import Image

import art

TABLE = {"FortreeCity_Gym": "sRotatingGate_FortreePuzzleConfig", "Route110_TrickHousePuzzle6": "sRotatingGate_TrickHousePuzzleConfig"}
SHAPES = ["L1", "L2", "L3", "L4", "T1", "T2", "T3", "T4"]
ARMS = [[1, 0, 1, 0, 0, 0, 0, 0], [1, 1, 1, 0, 0, 0, 0, 0], [1, 0, 1, 1, 0, 0, 0, 0], [1, 1, 1, 1, 0, 0, 0, 0],  # north, east, south, west: short, long
        [1, 0, 1, 0, 1, 0, 0, 0], [1, 1, 1, 0, 1, 0, 0, 0], [1, 0, 1, 1, 1, 0, 0, 0], [1, 0, 1, 0, 1, 1, 0, 0]]
CW, ACW = 1, -1
# the tiles an arm sweeps through when its gate turns
SWEEP = {CW: [(0, -1), (1, -2), (0, 0), (1, 0), (-1, 0), (-1, 1), (-1, -1), (-2, -1)],
         ACW: [(-1, -1), (-1, -2), (0, -1), (1, -1), (0, 0), (0, 1), (-1, 0), (-2, 0)]}
N, E, S, W = range(4)
# (tile next to the gate's corner, walking which way) -> which arm is hit, and how it turns
HIT = {"NORTH": {(-2, -1): (CW, W, 1), (-1, -1): (CW, W, 0), (0, -1): (ACW, E, 0), (1, -1): (ACW, E, 1)},
       "SOUTH": {(-2, 0): (ACW, W, 1), (-1, 0): (ACW, W, 0), (0, 0): (CW, E, 0), (1, 0): (CW, E, 1)},
       "WEST": {(-1, -2): (ACW, N, 1), (-1, -1): (ACW, N, 0), (-1, 0): (CW, S, 0), (-1, 1): (CW, S, 1)},
       "EAST": {(0, -2): (CW, N, 1), (0, -1): (CW, N, 0), (0, 0): (ACW, S, 0), (0, 1): (ACW, S, 1)}}


@functools.lru_cache(None)
def config(name):
    """[(x, y, shape, quarter turns)] for a map, [] where there are no gates."""
    if name not in TABLE:
        return []
    body = re.search(TABLE[name] + r"\[\] =\s*\{(.*?)\n\};", art.text("src/rotating_gate.c"), re.S).group(1)
    return [(int(x), int(y), SHAPES.index(s), int(o) // 90) for x, y, s, o in re.findall(r"\{\s*(\d+),\s*(\d+), GATE_SHAPE_(\w+), GATE_ORIENTATION_(\d+)\}", body)]


def draw(img, name):
    """Puts the gates on a map picture, the way they stand when you walk in."""
    for x, y, shape, turn in config(name):
        pic = art.paletted(f"graphics/rotating_gates/{SHAPES[shape].lower()}.png", "graphics/object_events/palettes/npc_1.pal").rotate(-90 * turn)
        img.alpha_composite(pic, (x * 16 - pic.width // 2, y * 16 - pic.height // 2))


def route(name, start, goals, walls):
    """The shortest walk from start (a set of tiles) to goals, turning gates on the way: a list of tiles or None."""
    grid, _, _ = art.tiles(name)
    gates = config(name)

    def bump(turns, x, y, way):
        """The gates after stepping to x,y, or None if one of them is stuck."""
        for i, (gx, gy, shape, _) in enumerate(gates):
            hit = HIT[way].get((x - gx, y - gy))
            if not hit or not ARMS[shape][(hit[1] - turns[i]) % 4 * 2 + hit[2]]:
                continue
            for arm in range(4):
                for j in range(2):
                    dx, dy = SWEEP[hit[0]][2 * ((turns[i] + arm) % 4) + j]
                    if ARMS[shape][2 * arm + j] and grid.get((gx + dx, gy + dy), (1,))[0]:
                        return None
            return turns[:i] + ((turns[i] + hit[0]) % 4,) + turns[i + 1:]
        return turns

    first = tuple(g[3] for g in gates)
    todo = collections.deque((s, grid[s][2], first) for s in start)
    prev = {t: None for t in todo}
    while todo:
        c = todo.popleft()
        (x, y), z, turns = c
        if (x, y) in goals:
            out = []
            while c:
                out.append(c[0])
                c = prev[c]
            return out[::-1]
        for (dx, dy), way in art.STEP.items():
            n = (x + dx, y + dy)
            if n not in grid:
                continue
            if grid[n][1] == "MB_JUMP_" + way:
                n = (n[0] + dx, n[1] + dy)
            elif (grid[n][0] or "JUMP" in grid[n][1] or n in walls) and n not in goals:
                continue
            el = grid[n][2]
            if el not in (0, 15) and z not in (0, 15) and el != z:
                continue
            after = bump(turns, *n, way)
            k = (n, z if el == 15 else el, after)
            if after is not None and k not in prev:
                prev[k] = c
                todo.append(k)
    return None
