"""What a guidebook map needs to know, read from the game's files: where its exits are, who and
what stands on it, how to walk across it, and which items need an HM first.

A place on a map is written "x,y" or as the name of a neighboring map ("Route33"), which means
the edge or the warps that lead there. route() joins places into the line drawn on the map.
"""
import functools, heapq, os, re

import art
from art import P, map_json, text

NEED = [("cut", "Cut"), ("smash", "Rock Smash"), ("surf", "Surf"), ("strength", "Strength"), ("whirlpool", "Whirlpool"), ("waterfall", "Waterfall")]
EDGE = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}


@functools.lru_cache(None)
def map_dirs():
    return {d for d in os.listdir(P("data", "maps")) if os.path.exists(P("data", "maps", d, "map.json"))}


@functools.lru_cache(None)
def full(name):
    """Route32 -> Route32_hns; Hoenn's own maps and the _hoenn ones are found as they are."""
    for n in (name + "_hns", name, name + "_hoenn"):
        if n in map_dirs():
            return n
    raise KeyError("no map called " + name)


@functools.lru_cache(None)
def by_id():
    return {map_json(d)["id"]: d for d in map_dirs()}


@functools.lru_cache(None)
def scripts():
    """All event scripts, label -> body (up to the next global label)."""
    out = {}
    files = [P("data", "maps", d, "scripts.inc") for d in map_dirs()]
    files += [P("data", "scripts", f) for f in sorted(os.listdir(P("data", "scripts"))) if f.endswith(".inc")]
    for f in files:
        if os.path.exists(f):
            parts = re.split(r"^(\w+)::?.*$", open(f, encoding="utf-8").read(), flags=re.M)
            out.update(zip(parts[1::2], parts[2::2]))
    return out


# ---------------------------------------------------------------- walking
def solid(o, caps):
    g = o["graphics_id"]
    if "BALL" in g or "Whirlpool" in o["script"] and "whirlpool" in caps:
        return False
    for word, cap in (("CUT", "cut"), ("WHIRLPOOL", "whirlpool"), ("BREAKABLE", "smash"), ("ROCK_SMASH", "smash"), ("BOULDER", "strength")):
        if word in g and cap in caps:
            return False
    return True


@functools.lru_cache(None)
def own_warps(name):
    """Stairs and pads that lead somewhere else on the same map: {tile: tile}."""
    warps = map_json(name)["warp_events"]
    out = {}
    for v in warps:
        if v["dest_map"] == map_json(name)["id"] and str(v["dest_warp_id"]).isdigit() and int(v["dest_warp_id"]) < len(warps):
            to = warps[int(v["dest_warp_id"])]
            out[v["x"], v["y"]] = (to["x"], to["y"])
    return out


def flood(name, starts, caps=frozenset(), goals=None, avoid_grass=True):
    """Dijkstra over (x, y, elevation). starts/goals: sets of tiles. Returns (best, prev, goal state)."""
    grid, _, _ = art.tiles(name)
    walls = {(o["x"], o["y"]) for o in art.objects(name) if solid(o, caps)}
    goals = goals or set()
    best, prev, heap = {}, {}, []
    for s in starts:
        if s in grid:
            z = grid[s][2]
            best[s + (z,)] = 0
            heapq.heappush(heap, (0, s + (z,)))
    while heap:
        d, c = heapq.heappop(heap)
        x, y, z = c
        if (x, y) in goals:
            return best, prev, c
        if d > best[c]:
            continue
        here = grid[x, y][1]
        jump = own_warps(name).get((x, y))
        came = prev.get(c)
        if jump and jump in grid and not (came and own_warps(name).get(came[:2]) == (x, y)):
            k = jump + (0,)
            if d + 2 < best.get(k, 1e9):
                best[k], prev[k] = d + 2, c
                heapq.heappush(heap, (d + 2, k))
            continue
        for (dx, dy), way in art.STEP.items():
            n = (x + dx, y + dy)
            if n not in grid:
                continue
            blocked, beh, el = grid[n]
            if beh == "MB_JUMP_" + way:
                n = (n[0] + dx, n[1] + dy)
                if n not in grid or grid[n][0]:
                    continue
                el = grid[n][2]
                nz = el
            else:
                if n not in goals and n not in own_warps(name):
                    if blocked or n in walls or "JUMP" in beh:
                        continue
                wet = any(w in beh for w in ("WATER", "SEAWEED", "CURRENT", "WHIRLPOOL")) and "SHALLOW" not in beh and "PUDDLE" not in beh and "BRIDGE" not in beh
                if not blocked:
                    if wet and "surf" not in caps:
                        continue
                    if "WATERFALL" in beh and "waterfall" not in caps:
                        continue
                    if "WHIRLPOOL" in beh and "whirlpool" not in caps:
                        continue
                was_wet = "WATER" in here
                if el not in (0, 15) and z not in (0, 15) and el != z and not (wet or was_wet) and n not in goals and n not in own_warps(name):
                    continue
                nz = z if el == 15 else el
            cost = d + 1 + (3 if avoid_grass and "GRASS" in beh else 0)
            p = prev.get(c)
            if p and (x - p[0], y - p[1]) != (dx, dy):
                cost += 0.05
            k = n + (nz,)
            if cost < best.get(k, 1e9):
                best[k], prev[k] = cost, c
                heapq.heappush(heap, (cost, k))
    return best, prev, None


def exits(name):
    """[(kind, other map, side or None, set of tiles)] for every edge and warp."""
    grid, w, h = art.tiles(name)
    out = []
    for c in map_json(name).get("connections") or []:
        other = by_id().get(c["map"])
        if c["direction"] not in EDGE or not other:
            continue
        og, ow, oh = art.tiles(other)
        off, side = int(c["offset"]), c["direction"]
        if side in ("up", "down"):
            y, oy = (0, oh - 1) if side == "up" else (h - 1, 0)
            cells = {(x, y) for x in range(w) if not grid[x, y][0] and (x - off, oy) in og and not og[x - off, oy][0]}
        else:
            x, ox = (0, ow - 1) if side == "left" else (w - 1, 0)
            cells = {(x, y) for y in range(h) if not grid[x, y][0] and (ox, y - off) in og and not og[ox, y - off][0]}
        if cells:
            out.append(("edge", other, side, cells))
    warps = {}
    for v in map_json(name)["warp_events"]:
        other = by_id().get(v["dest_map"])
        if other:
            warps.setdefault(other, set()).add((v["x"], v["y"]))
    out += [("warp", o, None, t) for o, t in warps.items()]
    return out


def place(name, where):
    """The tiles meant by "x,y" or by a neighboring map's name."""
    if re.match(r"-?\d+,-?\d+$", where):
        return {tuple(map(int, where.split(",")))}
    hit = [t for _, o, _, t in exits(name) if o == full(where)]
    if not hit:
        raise ValueError(f"{name} has no way to {where}: {[o for _, o, _, _ in exits(name)]}")
    return set().union(*hit)


def route(name, places, caps=frozenset()):
    """Tiles from place to place."""
    path, at = [], place(name, places[0])
    for nxt in places[1:]:
        goal = place(name, nxt)
        _, prev, end = flood(name, at, caps, goal)
        if end is None:
            raise ValueError(f"{name}: no way from {places} ... to {nxt}")
        leg, c = [], end
        while c is not None:
            leg.append(c[:2])
            c = prev.get(c)
        path += reversed(leg)
        at = {end[:2]}
    return path


# ---------------------------------------------------------------- what's on it
def item_of(o):
    if o["graphics_id"].startswith("OBJ_EVENT_GFX_ITEM_BALL") or "BALL" in o["graphics_id"]:
        t = str(o["trainer_sight_or_berry_tree_id"])
        if t.startswith("ITEM_") and t != "ITEM_NONE":
            return t
        m = re.search(r"finditem\s+(ITEM_\w+)", scripts().get(o["script"], ""))
        if m:
            return m.group(1)
        # a multi-item ball names its first item
        m = re.search(r"giveitem\s+(ITEM_\w+)", scripts().get(o["script"], ""))
        return m and m.group(1)


def trainer_of(o):
    if o["trainer_type"] == "TRAINER_TYPE_NONE":
        return None
    m = re.search(r"trainerbattle_\w+\s+(TRAINER_\w+)", scripts().get(o["script"], ""))
    return m and m.group(1)


BERRY = {}


def berry_of(o):
    """A berry tree's berry: BERRY_TREE_* -> ITEM_*_BERRY, from the new-game planting script."""
    if not BERRY:
        src = text("data/scripts/berry_tree.inc") + "".join(open(P("data/scripts", f)).read() for f in os.listdir(P("data/scripts")) if "berr" in f or "new_game" in f)
        for tree, item in re.findall(r"setberrytree\s+(\w+),\s*(?:ITEM_TO_BERRY\()?(\w+)\)?", src):
            BERRY[tree] = item
    if "BERRY_TREE" not in o["graphics_id"]:
        return None
    return BERRY.get(str(o["trainer_sight_or_berry_tree_id"]))


def contents(name, starts, caps):
    """Items, hidden items, berry trees and trainers, with the HM each item still needs.
    [{kind, x, y, item | trainer, need}]"""
    seen = {}

    def tiles_with(extra):
        key = frozenset(caps) | frozenset(extra)
        if key not in seen:
            seen[key] = {c[:2] for c in flood(name, starts, key, avoid_grass=False)[0]}
        return seen[key]

    def need(x, y):
        near = {(x, y), (x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)}
        if near & tiles_with(()):
            return None
        for cap, label in NEED:
            if cap not in caps and near & tiles_with((cap,)):
                return label
        every = [c for c, _ in NEED]
        for i, (cap, label) in enumerate(NEED):
            if near & tiles_with(every) and cap not in caps and not near & tiles_with([c for c in every if c != cap]):
                return label
        return "?" if not near & tiles_with(every) else "HMs"

    out = []
    for o in art.objects(name):
        x, y = o["x"], o["y"]
        it = item_of(o)
        if it:
            out.append(dict(kind="item", x=x, y=y, item=art.item_token(it), need=need(x, y)))
        elif berry_of(o):
            out.append(dict(kind="berry", x=x, y=y, item=berry_of(o), need=need(x, y)))
        elif trainer_of(o):
            out.append(dict(kind="trainer", x=x, y=y, trainer=trainer_of(o), need=need(x, y)))
    for b in map_json(name)["bg_events"]:
        if b["type"] == "hidden_item":
            out.append(dict(kind="hidden", x=b["x"], y=b["y"], item=art.item_token(b["item"]), need=need(b["x"], b["y"])))
    return out
