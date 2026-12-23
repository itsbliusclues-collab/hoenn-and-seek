"""What a guidebook map needs to know, read from the game's files: where its exits are, who and
what stands on it, how to walk across it, and which items need an HM first.

A place on a map is written "x,y" or as the name of a neighboring map ("Route33"), which means
the edge or the warps that lead there. route() joins places into the line drawn on the map.
"""
import ast, functools, hashlib, heapq, os, re, tempfile

import art
import gates
import ice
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
    files += [P("data", "scripts", f) for f in sorted(os.listdir(P("data", "scripts"))) if f.endswith(".inc") and "frlg" not in f]
    files.sort(key=lambda f: "_hns" in f)  # some labels exist twice: ours, read last, wins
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


FACING_BACK = {"NORTH": "SOUTH", "SOUTH": "NORTH", "EAST": "WEST", "WEST": "EAST"}


def deep(beh):
    return any(w in beh for w in ("WATER", "SEAWEED", "CURRENT", "WHIRLPOOL")) and not any(w in beh for w in ("SHALLOW", "PUDDLE", "BRIDGE"))


def shut(beh, way):
    """Whether this tile's edge (a ledge drawn on the floor, say) can't be crossed on that side."""
    return "IMPASSABLE" in beh and way in beh


STAIRS_UP, STAIRS_DOWN = {"LEFT": "EAST", "RIGHT": "WEST"}, {"LEFT": "WEST", "RIGHT": "EAST"}


def on_stairs(here, beh, way):
    """Stairs that climb to the side: a step east or west also takes you a row up (-1) or down (1).
    Returns that, or None where the game stops you. The rules are GetSidewaysStairsCollision's
    and the checks just above its call (src/event_object_movement.c)."""
    side = {b: next((s for s in STAIRS_UP if f"STAIRS_{s}_SIDE" in b), None) for b in (here, beh)}
    if beh.endswith("SIDE_TOP") and (way == STAIRS_UP[side[beh]] or way == "SOUTH" and not here.endswith("SIDE_TOP")):
        return None
    if beh.endswith("SIDE_BOTTOM") and (way in (STAIRS_DOWN[side[beh]], "SOUTH") or way == "NORTH" and not here.endswith("SIDE_BOTTOM")):
        return None
    if here.endswith("SIDE_TOP") and way == "NORTH":
        return None
    if way in ("NORTH", "SOUTH"):
        return 0
    if side[beh] and not beh.endswith("SIDE_TOP"):
        return -1 if way == STAIRS_UP[side[beh]] else 1 if here == beh else 0
    return 1 if side[here] and way == STAIRS_DOWN[side[here]] and beh != here else 0


def flood(name, starts, caps=frozenset(), goals=None, avoid_grass=True, boulders=None):
    """Dijkstra over (x, y, elevation). starts/goals: sets of tiles. Returns (best, prev, goal state).
    One step onto ice slides on until something stops it. boulders: where they are now, if they moved."""
    grid, _, _ = art.tiles(name)
    walls = {(o["x"], o["y"]) for o in art.objects(name) if solid(o, caps) and not (boulders is not None and "BOULDER" in o["graphics_id"])}
    walls |= set(boulders or ())
    ice = {t for t, v in grid.items() if v[1] == "MB_ICE" and not v[0]}
    lake = any(deep(v[1]) for v in grid.values())  # a dry GYM uses elevation 1 for plain floor
    doors = {(v["x"], v["y"]) for v in map_json(name)["warp_events"]}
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
        ways = art.STEP.items()
        if here.endswith("_CURRENT"):  # it carries you along until something is in the way
            drift = next(v for v in ways if here.startswith(f"MB_{v[1]}WARD"))
            on = (x + drift[0][0], y + drift[0][1])
            if on in grid and not grid[on][0] and on not in walls:
                ways = [drift]
        for (dx, dy), way in ways:
            n = (x + dx, y + dy)
            if n not in grid:
                continue
            blocked, beh, el = grid[n]
            if "SIDEWAYS" in here + beh:
                slope = on_stairs(here, beh, way)
                if slope is None:
                    continue
                n = (n[0], n[1] + slope)
                if n not in grid or slope and grid[n][0]:
                    continue
                beh, el = grid[n][1], z if slope else el
            if shut(here, way) or shut(beh, FACING_BACK[way]):
                continue
            if beh == "MB_JUMP_" + way:
                n = (n[0] + dx, n[1] + dy)
                if n not in grid or grid[n][0]:
                    continue
                el = grid[n][2]
                nz = el
            else:
                if boulders and n in boulders or ("HOLE" in beh or "LAVARIDGE" in beh) and n in doors and n not in goals:  # a hole with no way down is safe to cross; LAVARIDGE's are geysers
                    continue
                if n not in goals and n not in own_warps(name):
                    if blocked or n in walls or "JUMP" in beh:
                        continue
                wet = deep(beh) or lake and el == 1  # foam under a waterfall is plain floor at the height of the water
                if not blocked:
                    if wet and "surf" not in caps:
                        continue
                    if "WATERFALL" in beh and "waterfall" not in caps:
                        continue
                    if "WHIRLPOOL" in beh and "whirlpool" not in caps:
                        continue
                was_wet = deep(here) or lake and (z if grid[x, y][2] == 15 else grid[x, y][2]) == 1
                if el == 15 and lake and was_wet and "BRIDGE" in beh:  # swimming under a bridge
                    wet = True
                if wet != was_wet and n not in goals and (el if was_wet else z or 3) != 3:  # you get on and off the water only from level ground
                    continue
                if el not in (0, 15) and z not in (0, 15) and el != z and not (wet or was_wet) and n not in goals and n not in own_warps(name):
                    continue
                nz = z if el == 15 else el
                while n in ice and n not in doors:
                    on = (n[0] + dx, n[1] + dy)
                    if on not in grid or grid[on][0] or on in walls:
                        break
                    n = on
                beh = grid[n][1]
            cost = d + 1 + (3 if avoid_grass and ("GRASS" in beh or deep(beh)) else 0)  # a bridge is nicer than a swim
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


WAYS = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}


def boulders_of(name):
    return {(o["x"], o["y"]) for o in art.objects(name) if "BOULDER" in o["graphics_id"]}


def trail(prev, end, name):
    """The tiles from the start to `end`, every tile of a slide or a hop included."""
    pts, c = [], end
    while c is not None:
        pts.append(c[:2])
        c = prev.get(c)
    pts.reverse()
    out = pts[:1]
    for a, b in zip(pts, pts[1:]):
        if own_warps(name).get(a) != b and (a[0] == b[0] or a[1] == b[1]):
            n = max(abs(a[0] - b[0]), abs(a[1] - b[1]))
            out += [(a[0] + (b[0] - a[0]) * i // n, a[1] + (b[1] - a[1]) * i // n) for i in range(1, n)]
        out.append(b)
    return out


def push(name, start, goals, caps, only=None):
    """search_push, remembered between builds: the big boulder rooms take half a minute each."""
    asked = repr((sorted(art.tiles(name)[0].items()), [(o["x"], o["y"], o["graphics_id"]) for o in art.objects(name)], sorted(start), sorted(goals or ()), sorted(caps), only))
    file = os.path.join(tempfile.gettempdir(), "hoenn-guidebook-pushes", hashlib.sha1(asked.encode()).hexdigest())
    if os.path.exists(file):
        found = ast.literal_eval(open(file).read())
        return found and (found[0], frozenset(found[1]))
    found = search_push(name, start, goals, caps, only)
    os.makedirs(os.path.dirname(file), exist_ok=True)
    with open(file, "w") as f:
        f.write(repr(found and (found[0], sorted(found[1]))))
    return found


def search_push(name, start, goals, caps, only=None, most=60000):
    """The fewest boulder pushes that open the way: ([(from, way, to)], where they end up), or None.
    A push moves the boulder one tile and leaves the player where they stand. only=(from, to): get
    that one boulder to that tile instead (into a hole, say)."""
    grid, _, _ = art.tiles(name)
    walls = {(o["x"], o["y"]) for o in art.objects(name) if solid(o, caps)}
    caps = frozenset(caps) - {"strength"}
    first = frozenset(boulders_of(name))
    if only:
        first -= {only[0]}
        walls |= first
        first = frozenset({only[0]})
    todo, seen = [(first, frozenset(start), ())], set()
    for rocks, at, done in todo:  # grows while it runs: breadth first, so the first hit is the shortest
        if only and done and done[-1][2] == only[1]:
            return list(done), rocks | frozenset(boulders_of(name)) - {only[0]}
        best, _, end = flood(name, at, caps, None if only else set(goals), False, rocks | (walls & boulders_of(name)))
        if end is not None:
            return list(done), rocks
        area = {c[:2] for c in best}
        key = (rocks, min(area) if area else None)
        if key in seen or len(todo) > most:
            continue
        seen.add(key)
        for r in rocks:
            for way, (dx, dy) in WAYS.items():
                to, me = (r[0] + dx, r[1] + dy), (r[0] - dx, r[1] - dy)
                if me not in area or to not in grid or grid[to][0] or to in rocks or to in walls or "JUMP" in grid[to][1]:
                    continue
                if any(z not in (0, 15, grid[to][2]) for z in (grid[r][2],)) and grid[to][2] not in (0, 15):
                    continue
                left = rocks - {r} if "HOLE" in grid[to][1] else rocks - {r} | {to}
                todo.append((left, frozenset({me}), done + ((r, way, to),)))
    return None


def route(name, places, caps=frozenset(), pushes=None, first=()):
    """Tiles from place to place. If boulders are in the way, `pushes` gets the moves that clear it.
    first: [(from, to)] boulders to push somewhere before anything else."""
    path, at = [], place(name, places[0])
    rocks = None
    for only in first:
        found = push(name, at, None, caps, only)
        if not found:
            raise ValueError(f"{name}: can't push {only}")
        pushes is not None and pushes.extend(found[0])
        rocks = found[1]
    for nxt in places[1:]:
        goal = place(name, nxt)
        if gates.config(name):
            walk = gates.route(name, at, goal, {(o["x"], o["y"]) for o in art.objects(name) if solid(o, caps)})
            if not walk:
                raise ValueError(f"{name}: no way through the gates to {nxt}")
            path += walk
            at = {walk[-1]}
            continue
        sheet = next((f for f in ice.floors(name) if at <= f and goal <= f), None)
        if sheet:
            walk = ice.cross(sheet, min(at), goal)
            if not walk:
                raise ValueError(f"{name}: no way over all the ice to {nxt}")
            path += walk
            at = {walk[-1]}
            continue
        _, prev, end = flood(name, at, frozenset(caps) - {"strength"}, goal, boulders=rocks)
        if end is None and "strength" in caps and boulders_of(name):
            found = push(name, at, goal, caps)
            if found:
                pushes is not None and pushes.extend(found[0])
                rocks = found[1]
                _, prev, end = flood(name, at, frozenset(caps) - {"strength"}, goal, boulders=rocks)
                if end is None:  # a push shut the way behind you: draw it from the last push
                    r, way, _ = found[0][-1]
                    _, prev, end = flood(name, {(r[0] - WAYS[way][0], r[1] - WAYS[way][1])}, frozenset(caps) - {"strength"}, goal, boulders=rocks)
        if end is None:
            raise ValueError(f"{name}: no way from {places} ... to {nxt}")
        path += trail(prev, end, name)
        at = {end[:2]}
    return path


def slides(name, path):
    """Which way to press at each stop on the ice: [(x, y, way)], in order."""
    grid, _, _ = art.tiles(name)
    out, last = [], None
    for a, b in zip(path, path[1:]):
        way = next((w for w, d in WAYS.items() if d == (b[0] - a[0], b[1] - a[1])), None)
        icy = grid[b][1] == "MB_ICE" or grid[a][1] == "MB_ICE"
        if icy and way and way != last and grid[b][1] == "MB_ICE":
            out.append((*a, way))
        last = way if icy else None
    return out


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
