"""The cracking ice in SOOTOPOLIS's GYM: the walk that steps on every tile once.

A thin tile cracks under the first step and breaks under the second. The stairs of a floor open once
every tile on it is cracked, so the answer is one line over all of them that ends below the stairs.
"""
import sys

import art

THIN = "MB_THIN_ICE"


def floors(name):
    """The sheets of thin ice from the door up: [{tiles}]."""
    left = {t for t, v in art.tiles(name)[0].items() if v[1] == THIN}
    out = []
    while left:
        low = max(y for _, y in left)
        todo = [next(t for t in left if t[1] == low)]
        sheet = set(todo)
        while todo:
            x, y = todo.pop()
            for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if n in left and n not in sheet:
                    sheet.add(n)
                    todo.append(n)
        left -= sheet
        out.append(sheet)
    return out


def cross(sheet, start, ends):
    """A path from start over every tile of a sheet to one of `ends`, with few turns, or None."""
    sys.setrecursionlimit(5000)
    near = lambda t: [(t[0] + dx, t[1] + dy) for dx, dy in ((0, -1), (-1, 0), (1, 0), (0, 1))]
    dead = set()

    def go(at, left, way):
        if not left:
            return [at] if at in ends else None
        key = (at, frozenset(left))
        if key in dead:
            return None
        # what's left must hang together, and only the last tile may have a single way in
        seen, todo = {at}, [at]
        while todo:
            for n in near(todo.pop()):
                if n in left and n not in seen:
                    seen.add(n)
                    todo.append(n)
        if len(seen) == len(left) + 1:
            ahead = (at[0] + way[0], at[1] + way[1])
            exits = lambda t: sum(n in left for n in near(t))
            for n in sorted((n for n in near(at) if n in left), key=lambda n: (exits(n), n != ahead)):
                rest = go(n, left - {n}, (n[0] - at[0], n[1] - at[1]))
                if rest:
                    return [at] + rest
        dead.add(key)
        return None

    return go(start, set(sheet) - {start}, (0, -1))


def route(name):
    """The whole way: [walk over each floor, from the tile below it to the stairs above]."""
    out = []
    for sheet in floors(name):
        low, high = max(y for _, y in sheet), min(y for _, y in sheet)
        starts = [t for t in sorted(sheet) if t[1] == low and t[0] in (8, 9)]
        ends = {t for t in sheet if t[1] == high and t[0] in (8, 9)}
        out.append(next(p for s in starts for p in [cross(sheet, s, ends)] if p))
    return out
