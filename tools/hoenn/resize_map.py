#!/usr/bin/env python3
"""Grow or shrink an outdoor map by whole rows or columns (2.3 map fit).

Johto's and Kanto's map connections didn't add up around their loops (HnS
copied HGSS, whose world never fit together), so `render_world_map.py` had to
overlap maps. Making the loops close means making some routes longer or
shorter. This tool does one such cut:

    resize_map.py find MAP [--axis x|y] [--by K]
        lists every column (x) or row (y) where MAP can take K more (or, with
        K < 0, fewer) lines cleanly, with what the cut would move.
    resize_map.py apply MAP --axis x|y --at N --by K
        does it: K > 0 inserts K lines before line N, K < 0 deletes lines
        N .. N-K-1.

**What "cleanly" means.** The new lines are made from the lines next to the
cut: each row (for a column cut) repeats the two blocks left of the cut, the
one block left of it, the two blocks right of it or the one block right of it,
and the choice is made row by row so that every pair of side-by-side blocks
and every pair of stacked blocks in and around the new lines already occurs
somewhere in the map. Trees, cliffs, fences, water and paths then simply run
on. A deletion is clean when every row's two blocks that end up side by side
already occur side by side somewhere. K must be even unless a period-1 fill
works on every line (most of HnS's scenery repeats every two blocks).

**What moves with the map's contents.** Every event (objects, warps, coord
and bg events) past the cut, in every map that uses the layout; this map's
connections on the two sides the cut runs through, and their partners'
offsets; the base spots in `data/hoenn/base_spots.json` and their records in
`data/hoenn/base_spot_slots.json`; and the `x`/`y` of entries in the other
data files listed in `DATA_FILES` that name this map. A cut through an event,
a base spot or a connection's shared edge is refused.

**What it can't move:** coordinates written in scripts (`setmetatile`,
`setobjectxyperm`, `warp … x, y`, comparisons after `getplayerxy`) and in
other generators' inputs. `apply` lists every line in `data/scripts/hoenn_*.inc`
and the map's own `scripts.inc` that names the map or uses a coordinate
command, so they can be checked by hand. Then run `tools/hoenn/regen_all.sh`.
"""
import argparse
import glob
import json
import os
import re
import struct
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))


def P(*a):
    return os.path.join(ROOT, *a)


OPPOSITE = {"up": "down", "down": "up", "left": "right", "right": "left"}

# Data files whose entries give a map name and an x, y on it. Each entry is
# found by walking the JSON: any dict with "map" (or "map_name") equal to the
# map's folder name or MAP_ constant and integer "x" and "y" is shifted.
DATA_FILES = [
    "data/hoenn/leader_weekends.json",
    "data/hoenn/trainer_followers.json",
    "data/hoenn/jenny_cases.json",
    "data/hoenn/strait.json",
]


# ---------------------------------------------------------------- loading

def layouts_json():
    return json.load(open(P("data/layouts/layouts.json")))


def map_folders():
    out = {}
    for folder in os.listdir(P("data/maps")):
        f = P("data/maps", folder, "map.json")
        if os.path.exists(f):
            out[folder] = f
    return out


def read_map(folder):
    return json.load(open(P("data/maps", folder, "map.json")))


# ---- JSON edits that keep a file's own formatting (several data files are
# hand-formatted): only the scalars that changed are rewritten in the text.

_ws = re.compile(r"[ \t\n\r]*")
def spans(text):
    """{path tuple: (start, end)} for every scalar in a JSON text."""
    dec = json.JSONDecoder(); out = {}
    def val(i, path):
        i = _ws.match(text, i).end()
        c = text[i]
        if c == '{':
            i += 1
            i = _ws.match(text, i).end()
            if text[i] == '}': return i + 1
            while True:
                i = _ws.match(text, i).end()
                k, i = dec.raw_decode(text, i)
                i = _ws.match(text, i).end(); assert text[i] == ':'; i += 1
                i = val(i, path + (k,))
                i = _ws.match(text, i).end()
                if text[i] == ',': i += 1; continue
                assert text[i] == '}'; return i + 1
        if c == '[':
            i += 1; n = 0
            i = _ws.match(text, i).end()
            if text[i] == ']': return i + 1
            while True:
                i = val(i, path + (n,)); n += 1
                i = _ws.match(text, i).end()
                if text[i] == ',': i += 1; continue
                assert text[i] == ']'; return i + 1
        _, j = dec.raw_decode(text, i)
        out[path] = (i, j)
        return j
    val(0, ())
    return out
def patch(text, changes):
    """changes: {path: new scalar}"""
    sp = spans(text)
    for path, new in sorted(changes.items(), key=lambda kv: -sp[kv[0]][0]):
        a, b = sp[path]
        text = text[:a] + json.dumps(new, ensure_ascii=False) + text[b:]
    return text


def _scalars(x, path=()):
    if isinstance(x, dict):
        for k, v in x.items():
            yield from _scalars(v, path + (k,))
    elif isinstance(x, list):
        for i, v in enumerate(x):
            yield from _scalars(v, path + (i,))
    else:
        yield path, x


def write_json(path, data):
    """Write data back to path, which holds the same structure with older values."""
    text = open(path).read()
    old = dict(_scalars(json.loads(text)))
    changes = {p: v for p, v in _scalars(data) if old.get(p) != v}
    if changes:
        open(path, "w").write(patch(text, changes))


class Layout:
    def __init__(self, lid):
        self.all = layouts_json()
        self.entry = next(l for l in self.all["layouts"] if l.get("id") == lid)
        self.w, self.h = self.entry["width"], self.entry["height"]
        d = open(P(self.entry["blockdata_filepath"]), "rb").read()
        self.rows = [list(struct.unpack_from("<%dH" % self.w, d, y * self.w * 2)) for y in range(self.h)]

    def save(self):
        self.entry["width"], self.entry["height"] = self.w, self.h
        data = b"".join(struct.pack("<%dH" % self.w, *r) for r in self.rows)
        open(P(self.entry["blockdata_filepath"]), "wb").write(data)
        # layouts.json is written the way the repo keeps it (2-space indent).
        write_json(P("data/layouts/layouts.json"), self.all)


def transpose(rows):
    return [list(c) for c in zip(*rows)]


# ---------------------------------------------------------------- the cut

def pair_sets(lines):
    """Pairs of neighbouring blocks along a line, and across lines."""
    along, across = set(), set()
    for ln in lines:
        along.update(zip(ln, ln[1:]))
    for a, b in zip(lines, lines[1:]):
        across.update(zip(a, b))
    return along, across


def fills(ln, at, k, periods=12):
    """Ways to make k new blocks for one line at position `at`: the p blocks
    left of the cut repeated, or the p blocks right of it repeated (ending in
    phase with them), for p = 1 .. periods."""
    opts = []
    for p in range(1, periods + 1):
        if at >= p:
            opts.append([ln[at - p + (i % p)] for i in range(k)])
        if at + p <= len(ln):
            opts.append([ln[at + ((i - k) % p)] for i in range(k)])
    seen, out = set(), []
    for o in opts:
        if tuple(o) not in seen:
            seen.add(tuple(o))
            out.append(o)
    return out


def _candidates(ln, p, k, along):
    """Ways to cut one line at position p: (p, new line)."""
    out = []
    if k > 0:
        for f in fills(ln, p, k):
            new = ln[:p] + f + ln[p:]
            seg = new[max(0, p - 1):p + k + 1]
            if all(q in along for q in zip(seg, seg[1:])):
                out.append(new)
    else:
        new = ln[:p] + ln[p - k:]
        if not (0 < p < len(new)) or (new[p - 1], new[p]) in along:
            out.append(new)
    return out


def plan_lines(lines, at, k, wiggle):
    """Cut every line, each at its own position within `wiggle` of `at`.

    Returns (new lines, cut position per line) or None. Neighbouring lines
    cut at most 2 apart, and every pair of blocks that ends up next to each
    other across lines must already occur in the map: so a seam can bend
    around a rock or a sandbar instead of cutting it in half (a seam carve).
    The straightest seam closest to `at` wins."""
    along, across = pair_sets(lines)
    n, size = len(lines), len(lines[0])
    hi_limit = size - (-k if k < 0 else 0)
    cands = []
    for ln in lines:
        c = []
        for p in range(max(1, at - wiggle), min(hi_limit, at + wiggle + 1)):
            for new in _candidates(ln, p, k, along):
                c.append((p, new))
        if not c:
            return None
        cands.append(c)
    span = abs(k)

    def fits(a, b):
        (pa, na), (pb, nb) = a, b
        if abs(pa - pb) > 2:
            return False
        lo = max(0, min(pa, pb) - 1)
        hi = max(pa, pb) + (span if k > 0 else 0) + 1
        return all(q in across for q in zip(na[lo:hi], nb[lo:hi]))

    INF = float("inf")
    cost = [[abs(p - at) for p, _ in cands[0]]]
    back = [[None] * len(cands[0])]
    for i in range(1, n):
        ci, bi = [], []
        for cand in cands[i]:
            best, arg = INF, None
            for j, prev in enumerate(cands[i - 1]):
                if cost[i - 1][j] == INF or not fits(prev, cand):
                    continue
                c = cost[i - 1][j] + abs(cand[0] - at) + (0.5 if cand[0] != prev[0] else 0)
                if c < best:
                    best, arg = c, j
            ci.append(best)
            bi.append(arg)
        if all(c == INF for c in ci):
            return None
        cost.append(ci)
        back.append(bi)
    j = min(range(len(cost[-1])), key=lambda t: cost[-1][t])
    out, pos = [None] * n, [None] * n
    for i in range(n - 1, -1, -1):
        pos[i], out[i] = cands[i][j]
        j = back[i][j]
    return out, pos


def plan(rows, axis, at, by, wiggle=0):
    """(new rows, cut position per line) or None. Lines are rows for an x cut
    (each row is cut at its own column) and columns for a y cut."""
    lines = rows if axis == "x" else transpose(rows)
    res = plan_lines(lines, at, by, wiggle)
    if res is None:
        return None
    new, pos = res
    return (new if axis == "x" else transpose(new)), pos


# ---------------------------------------------------------------- what moves

def maps_using(lid):
    out = []
    for folder, f in map_folders().items():
        m = json.load(open(f))
        if m.get("layout") == lid:
            out.append(folder)
    return sorted(out)


EVENT_KEYS = ("object_events", "warp_events", "coord_events", "bg_events")

_FOLDERS = {}


def folder_of(const):
    if not _FOLDERS:
        for folder, f in map_folders().items():
            try:
                _FOLDERS[json.load(open(f))["id"]] = folder
            except Exception:
                pass
    return _FOLDERS[const]


class Cut:
    """One planned cut: axis, size, and the cut position of every line."""

    def __init__(self, axis, by, pos):
        self.axis, self.by, self.pos = axis, by, pos

    def at(self, x, y):
        """The cut position on the line through (x, y)."""
        i = y if self.axis == "x" else x
        return self.pos[max(0, min(len(self.pos) - 1, i))]

    def inside(self, x, y):
        v = x if self.axis == "x" else y
        at = self.at(x, y)
        return self.by < 0 and at <= v < at - self.by

    def moves(self, x, y):
        v = x if self.axis == "x" else y
        return v >= self.at(x, y)

    def shift(self, x, y):
        """(x, y) after the cut. With --clamp, a point inside a deleted run
        lands on the first line after it."""
        v = x if self.axis == "x" else y
        at = self.at(x, y)
        if self.inside(x, y):
            v = at
        elif v >= at:
            v += self.by
        return (v, y) if self.axis == "x" else (x, v)

    def edge_at(self, direction):
        """Cut position on the line along a map edge (for its connections)."""
        return self.pos[0] if direction in ("up", "left") else self.pos[-1]


CLAMP = False


def walkable_edge(folder, direction):
    """Positions along `direction`'s edge of a map where the player can cross."""
    lay = Layout(read_map(folder)["layout"])
    rows = lay.rows
    line = {"up": rows[0], "down": rows[-1], "left": [r[0] for r in rows],
            "right": [r[-1] for r in rows]}[direction]
    return [i for i, v in enumerate(line) if (v >> 10) & 3 == 0]


def edge_rule(folder, c, cut, w, h):
    """How a cut treats connection c: "keep", "shift", or a refusal string.

    A connection on a side the cut runs through keeps its offset if the
    player crosses it before the cut, shifts with the cut if they cross it
    after; a cut through the crossing itself is refused. With no crossing
    (a gate building, scenery) most of the shared edge decides."""
    axis, by = cut.axis, cut.by
    side = ("up", "down") if axis == "x" else ("left", "right")
    if c["direction"] not in side:
        return "keep"
    at = cut.edge_at(c["direction"])
    olay = Layout(read_map(folder_of(c["map"]))["layout"])
    olen = olay.w if axis == "x" else olay.h
    length = w if axis == "x" else h
    s0, s1 = max(0, c["offset"]), min(length, c["offset"] + olen)
    if s1 <= s0:
        return "shift" if c["offset"] >= at else "keep"
    end = at + (-by if by < 0 else 0)
    theirs = set(i + c["offset"] for i in walkable_edge(folder_of(c["map"]), OPPOSITE[c["direction"]]))
    cross = [i for i in walkable_edge(folder, c["direction"]) if s0 <= i < s1 and i in theirs]
    if by < 0 and any(at <= i < end for i in cross):
        return "cut through the %s crossing to %s" % (c["direction"], c["map"])
    before = [i for i in cross if i < at]
    after = [i for i in cross if i >= end]
    if before and after:
        return "%s edge to %s is crossed on both sides of the cut" % (c["direction"], c["map"])
    if after:
        return "shift"
    if before:
        return "keep"
    return "shift" if at <= (s0 + s1) // 2 else "keep"


def base_spot_cells(s):
    """The 2x2 of a base tree (its x, y is the bottom-left block), or the one block."""
    if s.get("entrance", "").endswith("_TREE") or "grounds" in s:
        return [(s["x"], s["y"] - 1), (s["x"] + 1, s["y"] - 1), (s["x"], s["y"]), (s["x"] + 1, s["y"])]
    return [(s["x"], s["y"])]


def check(folder, cut, w, h):
    """Why a cut can't be made (events or base spots inside a deletion, a
    base tree split, a connection crossing cut), and how many things it moves."""
    why, moved = [], 0
    for u in maps_using(read_map(folder)["layout"]):
        m = read_map(u)
        for key in EVENT_KEYS:
            for e in m.get(key) or []:
                if not isinstance(e.get("x"), int) or not isinstance(e.get("y"), int):
                    continue
                if cut.inside(e["x"], e["y"]) and not CLAMP:
                    why.append("%s at (%s,%s)" % (key[:-7], e["x"], e["y"]))
                if cut.moves(e["x"], e["y"]):
                    moved += 1
        for c in m.get("connections") or []:
            res = edge_rule(u, c, cut, w, h)
            if res not in ("keep", "shift"):
                why.append(res)
    d = json.load(open(P("data/hoenn/base_spots.json")))
    for s in d.get("johto_kanto_spots", []):
        if s["map"] != folder:
            continue
        cells = base_spot_cells(s)
        if any(cut.inside(x, y) for x, y in cells):
            why.append("base spot %s inside the cut" % s["name"])
        elif len({cut.moves(x, y) for x, y in cells}) > 1:
            why.append("cut splits base spot %s" % s["name"])
    return why, moved


# ---------------------------------------------------------------- apply

def apply(folder, axis, at, by, wiggle=0, dry=False):
    m = read_map(folder)
    lay = Layout(m["layout"])
    res = plan(lay.rows, axis, at, by, wiggle)
    if res is None:
        sys.exit("no clean %s cut of %d at %d" % (axis, by, at))
    new, pos = res
    cut = Cut(axis, by, pos)
    problems, _ = check(folder, cut, lay.w, lay.h)
    if problems:
        sys.exit("refused: " + "; ".join(problems))
    if dry:
        print("ok, cut at %d..%d" % (min(pos), max(pos)))
        return
    users = maps_using(m["layout"])
    rules = {u: [edge_rule(u, c, cut, lay.w, lay.h) for c in read_map(u).get("connections") or []]
             for u in users}
    lay.rows = new
    lay.h, lay.w = len(new), len(new[0])
    lay.save()
    for u in users:
        mm = read_map(u)
        for key in EVENT_KEYS:
            for e in mm.get(key) or []:
                if isinstance(e.get("x"), int) and isinstance(e.get("y"), int):
                    e["x"], e["y"] = cut.shift(e["x"], e["y"])
        for c, rule in zip(mm.get("connections") or [], rules[u]):
            if rule == "shift":
                c["offset"] += by
                other_f = folder_of(c["map"])
                om = read_map(other_f)
                for oc in om.get("connections") or []:
                    if oc["map"] == mm["id"] and oc["direction"] == OPPOSITE[c["direction"]]:
                        oc["offset"] -= by
                write_json(P("data/maps", other_f, "map.json"), om)
        write_json(P("data/maps", u, "map.json"), mm)
    # base spots and their records
    bs = json.load(open(P("data/hoenn/base_spots.json")))
    moved = {}
    for s in bs.get("johto_kanto_spots", []):
        if s["map"] in users and cut.moves(s["x"], s["y"]):
            moved[s["name"]] = True
            s["x"], s["y"] = cut.shift(s["x"], s["y"])
    write_json(P("data/hoenn/base_spots.json"), bs)
    if moved:
        slots = json.load(open(P("data/hoenn/base_spot_slots.json")))
        for n in moved:
            r = slots["spots"].get(n)
            if not r:
                continue
            ox, oy = r.get("x"), r.get("y")
            if isinstance(ox, int) and isinstance(oy, int):
                r["x"], r["y"] = cut.shift(ox, oy)
            for key in ("cells", "behind"):
                for cell in r.get(key) or []:
                    if isinstance(cell, list) and len(cell) >= 2:
                        cell[0], cell[1] = cut.shift(cell[0], cell[1])
                    elif isinstance(cell, dict) and "x" in cell:
                        cell["x"], cell["y"] = cut.shift(cell["x"], cell["y"])
        write_json(P("data/hoenn/base_spot_slots.json"), slots)
    # other data files
    consts = {read_map(u)["id"] for u in users} | set(users)

    def walk(x):
        n = 0
        if isinstance(x, dict):
            mp = x.get("map", x.get("map_name"))
            if mp in consts and isinstance(x.get("x"), int) and isinstance(x.get("y"), int):
                x["x"], x["y"] = cut.shift(x["x"], x["y"])
                n += 1
            for v in x.values():
                n += walk(v)
        elif isinstance(x, list):
            for v in x:
                n += walk(v)
        return n
    for f in DATA_FILES:
        if not os.path.exists(P(f)):
            continue
        d = json.load(open(P(f)))
        n = walk(d)
        if n:
            write_json(P(f), d)
            print("  %s: %d entr%s checked" % (f, n, "y" if n == 1 else "ies"))
    print("%s: %s %+d at %d..%d (layout now %dx%d); base spots moved: %s"
          % (folder, axis, by, min(pos), max(pos), lay.w, lay.h, ", ".join(moved) or "none"))
    report_scripts(users, consts)


COORD_CMDS = re.compile(r"\b(setmetatile|setobjectxyperm|setobjectxy|warp\w*|getplayerxy|setwarp|setdynamicwarp|setescapewarp|setholewarp|setrespawn)\b")


def report_scripts(users, consts):
    files = sorted(glob.glob(P("data/scripts/hoenn_*.inc")))
    hits = []
    for u in users:
        own = P("data/maps", u, "scripts.inc")
        if os.path.exists(own):
            for i, ln in enumerate(open(own), 1):
                if COORD_CMDS.search(ln):
                    hits.append("%s:%d: %s" % (os.path.relpath(own, ROOT), i, ln.strip()))
    # The map's constant, and the local IDs of its objects: scripts in other
    # files move those objects by name (setobjectxyperm LOCALID_..., 6, 27).
    names = [c for c in consts if c.startswith("MAP_")]
    for u in users:
        names += [o["local_id"] for o in read_map(u).get("object_events") or [] if o.get("local_id")]
    pat = re.compile(r"\b(%s)\b" % "|".join(re.escape(c) for c in names))
    for f in files:
        for i, ln in enumerate(open(f), 1):
            if pat.search(ln) and re.search(r"\d", ln.split(";")[0].split("@")[0]):
                hits.append("%s:%d: %s" % (os.path.relpath(f, ROOT), i, ln.strip()))
    if hits:
        print("  check these script lines by hand:")
        for h in hits:
            print("    " + h)


# ---------------------------------------------------------------- find

def find(folder, axis, by, wiggle=0):
    m = read_map(folder)
    lay = Layout(m["layout"])
    n = lay.w if axis == "x" else lay.h
    for at in range(1, n - max(0, -by)):
        res = plan(lay.rows, axis, at, by, wiggle)
        if res is None:
            continue
        cut = Cut(axis, by, res[1])
        why, moved = check(folder, cut, lay.w, lay.h)
        bend = "" if min(res[1]) == max(res[1]) else " (bends %d..%d)" % (min(res[1]), max(res[1]))
        print("%4d%s  %s" % (at, bend, ("REFUSED: " + "; ".join(why)) if why else "moves %d events" % moved))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("mode", choices=["find", "apply"])
    ap.add_argument("map")
    ap.add_argument("--axis", choices=["x", "y"], default="x")
    ap.add_argument("--at", type=int)
    ap.add_argument("--by", type=int, default=2)
    ap.add_argument("--wiggle", type=int, default=0,
                    help="let the seam bend up to this many lines either way around objects")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--clamp", action="store_true", help="move events inside a deletion to just after it")
    a = ap.parse_args()
    global CLAMP
    CLAMP = a.clamp
    if a.mode == "find":
        find(a.map, a.axis, a.by, a.wiggle)
    else:
        apply(a.map, a.axis, a.at, a.by, a.wiggle, a.dry)


if __name__ == "__main__":
    main()
