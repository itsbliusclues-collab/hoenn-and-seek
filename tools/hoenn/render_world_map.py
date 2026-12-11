#!/usr/bin/env python3
"""Hoenn & Seek: stitch every overworld map of the HnS build into world pictures.

    render_world_map.py OUT_DIR [--no-labels]

Lays maps out the way the game does, from the `connections` in each map.json
(a map joined "up" sits above, shifted by `offset` metatiles, and so on), and
draws them from their real tilesets with render_layout.py's tile, palette and
metatile readers. Only maps in the HnS build are used: `hns` maps plus the
Emerald maps kept in data/hoenn/maps.json (FRLG maps and test maps are skipped).

Pangea's biomes are joined by edge triggers, not connections (they mix tileset
families), so they are placed on the ring from draw_pangea_overview.py instead.

Writes to OUT_DIR:
  johto-kanto.png, hoenn.png, pangea.png, extras.png   1 px per game pixel
  *-labeled.png                                        same, with map names
  overview.png                                         Johto & Kanto, Hoenn and Pangea, scaled to fit
Only the two metatile layers are drawn: no people, no animations, no day/night.
"""
import argparse, json, os, struct, sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import render_layout as rl  # noqa: E402
from draw_pangea_overview import BIOMES  # noqa: E402

P = rl.P
BG = (24, 26, 32)
OFFSETS = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}


def load_font(size, bold=True):
    name = "DejaVuSans-Bold.ttf" if bold else "DejaVuSans.ttf"
    try:
        return ImageFont.truetype("/usr/share/fonts/truetype/dejavu/" + name, size)
    except OSError:
        return ImageFont.load_default()


# ---------------------------------------------------------------- map data

def load_world():
    """Every map in the HnS build, as {map id: map.json + its layout}."""
    kept_emerald = set(json.load(open(P("data/hoenn/maps.json")))["items"])
    layouts = {l["id"]: l for l in json.load(open(P("data/layouts/layouts.json")))["layouts"] if "id" in l}
    world = {}
    for folder in sorted(os.listdir(P("data/maps"))):
        path = P("data/maps", folder, "map.json")
        if not os.path.exists(path):
            continue
        m = json.load(open(path))
        ver = m.get("game_version")
        if not (ver == "hns" or (ver == "emerald" and m["name"] in kept_emerald)):
            continue
        if "Test" in m["name"] or "Prototype" in m["name"] or m["layout"] not in layouts:
            continue
        # Filler maps (MAP_TYPE_NONE, e.g. Trees_hns) and alternate copies of a
        # map that the game swaps in (Lake of Rage at low tide) would only cover
        # the real map.
        if m.get("map_type") == "MAP_TYPE_NONE" or "LowTide" in m["name"]:
            continue
        m["lay"] = layouts[m["layout"]]
        world[m["id"]] = m
    return world


def components(world):
    """Groups of maps joined by connections (a one-way connection still joins)."""
    adj = {k: [] for k in world}
    for k, m in world.items():
        for c in m.get("connections") or []:
            if c["map"] in world and c["direction"] in OFFSETS:
                adj[k].append((c["map"], c["direction"], c["offset"]))
                back = {"up": "down", "down": "up", "left": "right", "right": "left"}[c["direction"]]
                adj[c["map"]].append((k, back, -c["offset"]))
    return adj


def rel_pos(world, a, pa, b, d, off):
    """Where map b goes when map a (at pa) is joined to it in direction d."""
    ax, ay = pa
    aw, ah = world[a]["lay"]["width"], world[a]["lay"]["height"]
    bw, bh = world[b]["lay"]["width"], world[b]["lay"]["height"]
    return {"up": (ax + off, ay - bh), "down": (ax + off, ay + ah),
            "left": (ax - bw, ay + off), "right": (ax + aw, ay + off)}[d]


def overlap(world, pos, b, p):
    """Metatiles map b at p would share with maps already placed."""
    bw, bh = world[b]["lay"]["width"], world[b]["lay"]["height"]
    total = 0
    for k, (x, y) in pos.items():
        ox = min(x + world[k]["lay"]["width"], p[0] + bw) - max(x, p[0])
        oy = min(y + world[k]["lay"]["height"], p[1] + bh) - max(y, p[1])
        if ox > 0 and oy > 0:
            total += ox * oy
    return total


def place(world, adj, start):
    """Positions (in metatiles) of every map reachable from start, start at (0, 0).

    Johto and Kanto's connections don't add up around every loop (HnS's Kanto
    bends like HGSS's), so there is no one exact layout. Maps are placed one at
    a time: each step takes, among every (placed map, unplaced neighbour) pair,
    the spot that overlaps placed maps the least, nearest the start on a tie.
    Clashes lists the connections the result doesn't honour exactly.
    """
    pos = {start: (0, 0)}
    order = {start: 0}
    while True:
        best = None
        for a in sorted(pos, key=order.get):
            for b, d, off in adj[a]:
                if b in pos:
                    continue
                p = rel_pos(world, a, pos[a], b, d, off)
                score = (overlap(world, pos, b, p), order[a])
                if best is None or score < best[0]:
                    best = (score, b, p)
        if best is None:
            break
        _, b, p = best
        pos[b] = p
        order[b] = len(order)
    clashes = []
    for a in pos:
        for b, d, off in adj[a]:
            if b in pos and a < b and rel_pos(world, a, pos[a], b, d, off) != pos[b]:
                clashes.append((world[a]["name"], world[b]["name"]))
    return pos, clashes


# ---------------------------------------------------------------- drawing

class MetatileCache:
    """16x16 RGB metatile images, built once per tileset pair."""

    def __init__(self):
        self.sets = rl.tileset_sources()
        self.tiles = {}
        self.pairs = {}

    def _tiles(self, path):
        if path not in self.tiles:
            self.tiles[path] = np.array(rl.read_tiles(path), dtype=np.uint8).reshape(-1, 8, 8)
        return self.tiles[path]

    def pair(self, lay):
        key = (lay["primary_tileset"], lay["secondary_tileset"], lay.get("layout_version") != "emerald")
        if key in self.pairs:
            return self.pairs[key]
        prim, sec = self.sets[key[0]], self.sets[key[1]]
        n_tiles, n_pals, n_mt = (640, 7, 640) if key[2] else (512, 6, 512)
        pt = self._tiles(prim["tiles"])[:n_tiles]
        pt = np.concatenate([pt, np.zeros((n_tiles - len(pt), 8, 8), np.uint8)])
        tiles = np.concatenate([pt, self._tiles(sec["tiles"])])
        pals = [rl.read_pal(f) for f in prim["pals"][:n_pals]] + [rl.read_pal(f) for f in sec["pals"][n_pals:]]
        pals = [(p + [(0, 0, 0)] * 16)[:16] for p in pals] + [[(0, 0, 0)] * 16] * (16 - len(pals))
        pals = np.array(pals, dtype=np.uint8)

        def mts(path):
            d = open(P(path), "rb").read()
            return np.array(struct.unpack("<%dH" % (len(d) // 2), d), dtype=np.uint16).reshape(-1, 8)

        ents = {0: mts(prim["metatiles"])[:n_mt], n_mt: mts(sec["metatiles"])}
        self.pairs[key] = (tiles, pals, ents, n_mt, {})
        return self.pairs[key]

    def metatile(self, lay, mid):
        tiles, pals, ents, n_mt, cache = self.pair(lay)
        if mid in cache:
            return cache[mid]
        base = 0 if mid < n_mt else n_mt
        table = ents[base]
        out = np.zeros((16, 16, 3), np.uint8)
        if mid - base < len(table):
            e = table[mid - base]
            out[:, :] = pals[0][0]
            for layer in range(2):
                for i in range(4):
                    v = int(e[layer * 4 + i])
                    t, hf, vf, pal = v & 0x3FF, (v >> 10) & 1, (v >> 11) & 1, v >> 12
                    if t >= len(tiles):
                        continue
                    tile = tiles[t]
                    if hf:
                        tile = tile[:, ::-1]
                    if vf:
                        tile = tile[::-1, :]
                    oy, ox = (i // 2) * 8, (i % 2) * 8
                    region = out[oy:oy + 8, ox:ox + 8]
                    if layer == 0:
                        region[:] = pals[pal][tile]
                    else:
                        mask = tile != 0
                        region[mask] = pals[pal][tile][mask]
        cache[mid] = out
        return out


def draw_map(cache, m):
    lay = m["lay"]
    d = open(P(lay["blockdata_filepath"]), "rb").read()
    blocks = np.array(struct.unpack("<%dH" % (len(d) // 2), d), dtype=np.uint16) & 0x3FF
    W, H = lay["width"], lay["height"]
    arr = np.zeros((H * 16, W * 16, 3), np.uint8)
    for i, mid in enumerate(blocks[:W * H]):
        y, x = divmod(i, W)
        arr[y * 16:y * 16 + 16, x * 16:x * 16 + 16] = cache.metatile(lay, int(mid))
    return arr


def pretty(name):
    n = name.replace("_hns", "").replace("_hoenn", "").replace("_", " ")
    out = ""
    for i, ch in enumerate(n):
        if i and ch.isupper() and n[i - 1].islower():
            out += " "
        if i and ch.isdigit() and n[i - 1].isalpha():
            out += " "
        out += ch
    return out


def compose(world, cache, placed, title, labels=True, names=None):
    """placed: {map id: (x, y) in metatiles}. Returns (plain image, labeled image)."""
    xs = [x for x, _ in placed.values()]
    ys = [y for _, y in placed.values()]
    x0 = min(xs)
    y0 = min(ys)
    x1 = max(x + world[k]["lay"]["width"] for k, (x, y) in placed.items())
    y1 = max(y + world[k]["lay"]["height"] for k, (x, y) in placed.items())
    pad = 2
    W, H = (x1 - x0 + 2 * pad) * 16, (y1 - y0 + 2 * pad) * 16
    canvas = np.zeros((H, W, 3), np.uint8)
    canvas[:] = BG
    boxes = []
    # Where connections overlap (see place()), towns and cities are drawn on top,
    # and smaller maps over bigger ones, so the overlapped part is the least missed.
    towns = {"MAP_TYPE_TOWN", "MAP_TYPE_CITY"}
    for k in sorted(placed, key=lambda k: (world[k].get("map_type") in towns,
                                           -world[k]["lay"]["width"] * world[k]["lay"]["height"])):
        x, y = placed[k]
        arr = draw_map(cache, world[k])
        px, py = (x - x0 + pad) * 16, (y - y0 + pad) * 16
        canvas[py:py + arr.shape[0], px:px + arr.shape[1]] = arr
        boxes.append((k, px, py, arr.shape[1], arr.shape[0]))
    plain = Image.fromarray(canvas)
    lab = plain.copy()
    d = ImageDraw.Draw(lab, "RGBA")
    f = load_font(22)
    for k, px, py, w, h in boxes:
        d.rectangle([px, py, px + w - 1, py + h - 1], outline=(255, 255, 255, 110), width=2)
        text = (names or {}).get(k) or pretty(world[k]["name"])
        tw = d.textlength(text, font=f)
        d.rectangle([px + 4, py + 4, px + 14 + tw, py + 34], fill=(0, 0, 0, 170))
        d.text((px + 9, py + 7), text, fill=(255, 255, 255), font=f)
    return plain, lab


def super_layout(world, jk, hoenn, gap=24):
    """Johto & Kanto with Hoenn below them, Hoenn's half of the Tidal Strait right under
    Johto's half (the strait's two halves meet through a warp, so the regions can't touch:
    drawn as they are, Hoenn would sit on top of Johto). Returns {map id: (x, y)}."""
    west, east = "MAP_TIDAL_STRAIT_WEST_HOENN", "MAP_TIDAL_STRAIT_EAST_HOENN"
    bottom = max(y + world[k]["lay"]["height"] for k, (x, y) in jk.items())
    top = min(y for x, y in hoenn.values())
    dx = jk[west][0] - hoenn[east][0]
    dy = bottom + gap - top
    placed = dict(jk)
    placed.update({k: (x + dx, y + dy) for k, (x, y) in hoenn.items()})
    return placed


def draw_strait_link(world, placed, img, pad=2):
    """A dashed line on the super map from Johto's half of the strait down to Hoenn's."""
    west, east = "MAP_TIDAL_STRAIT_WEST_HOENN", "MAP_TIDAL_STRAIT_EAST_HOENN"
    x0 = min(x for x, _ in placed.values())
    y0 = min(y for _, y in placed.values())
    wx, wy = placed[west]
    ex, ey = placed[east]
    cx = (wx - x0 + pad + world[west]["lay"]["width"] / 2) * 16
    ya = (wy - y0 + pad + world[west]["lay"]["height"]) * 16
    yb = (ey - y0 + pad) * 16
    d = ImageDraw.Draw(img)
    for y in range(int(ya), int(yb), 48):
        d.line([cx, y, cx, min(y + 28, yb)], fill=(255, 220, 60), width=10)
    f = load_font(40)
    d.text((cx + 24, (ya + yb) / 2 - 24), "Tidal Strait (warp)", fill=(255, 220, 60), font=f)


# ---------------------------------------------------------------- regions

def total_overlap(world, pos):
    ks = list(pos)
    return sum(overlap(world, {k: pos[k] for k in ks[i + 1:]}, a, pos[a]) for i, a in enumerate(ks))


def connected_region(world, adj, start):
    """The least-overlapping layout of start's group, trying every map as the root."""
    group = place(world, adj, start)[0]
    best = min((total_overlap(world, place(world, adj, k)[0]), k) for k in group)
    pos, clashes = place(world, adj, best[1])
    for c in sorted(set(clashes)):
        print("  not exact: %s <-> %s" % c, file=sys.stderr)
    return pos


def pangea_layout(world):
    """The ring from draw_pangea_overview.py, every cell sized to the biggest biome."""
    ids = {}
    for key, name, c, r, col in BIOMES:
        mid = "MAP_PANGEA_%s_HOENN" % key.upper()
        if mid in world:
            ids[mid] = (c, r, name)
    cw = max(world[k]["lay"]["width"] for k in ids) + 8
    ch = max(world[k]["lay"]["height"] for k in ids) + 8
    placed, names = {}, {}
    for k, (c, r, name) in ids.items():
        w, h = world[k]["lay"]["width"], world[k]["lay"]["height"]
        placed[k] = (c * cw + (cw - w) // 2, r * ch + (ch - h) // 2)
        names[k] = name
    return placed, names


def shelf_pack(world, groups, max_w):
    """Puts each group (its own {map: pos}) side by side in rows, max_w metatiles wide."""
    placed = {}
    x = y = row_h = 0
    gap = 6
    for g in sorted(groups, key=lambda g: -max(world[k]["lay"]["height"] + p[1] for k, p in g.items())):
        gx0 = min(p[0] for p in g.values())
        gy0 = min(p[1] for p in g.values())
        gw = max(p[0] + world[k]["lay"]["width"] for k, p in g.items()) - gx0
        gh = max(p[1] + world[k]["lay"]["height"] for k, p in g.items()) - gy0
        if x and x + gw > max_w:
            x, y, row_h = 0, y + row_h + gap, 0
        for k, (px, py) in g.items():
            placed[k] = (x + px - gx0, y + py - gy0)
        x += gw + gap
        row_h = max(row_h, gh)
    return placed


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out_dir")
    a = ap.parse_args()
    os.makedirs(a.out_dir, exist_ok=True)
    world = load_world()
    adj = components(world)
    cache = MetatileCache()
    used = set()
    regions = []

    jk = connected_region(world, adj, "MAP_NEW_BARK_TOWN_HNS")
    regions.append(("johto-kanto", "Johto & Kanto", jk, None))
    hoenn = connected_region(world, adj, "MAP_LITTLEROOT_TOWN")
    regions.append(("hoenn", "Hoenn", hoenn, None))
    pg, pg_names = pangea_layout(world)
    regions.append(("pangea", "Pangea", pg, pg_names))
    for _, _, p, _ in regions:
        used |= set(p)

    # Everything else outdoors: other connected groups, plus lone outdoor maps.
    outdoor = {"MAP_TYPE_TOWN", "MAP_TYPE_CITY", "MAP_TYPE_ROUTE", "MAP_TYPE_OCEAN_ROUTE"}
    groups = []
    for k in sorted(world):
        if k in used:
            continue
        if adj[k] or world[k].get("map_type") in outdoor:
            g = connected_region(world, adj, k)
            used |= set(g)
            groups.append(g)
    regions.append(("extras", "Other outdoor areas", shelf_pack(world, groups, 360), None))

    thumbs = []
    for slug, title, placed, names in regions:
        plain, lab = compose(world, cache, placed, title, names=names)
        plain.save(os.path.join(a.out_dir, slug + ".png"), optimize=True)
        lab.save(os.path.join(a.out_dir, slug + "-labeled.png"), optimize=True)
        print("%s: %d maps, %dx%d px" % (title, len(placed), plain.width, plain.height))
        thumbs.append((title, lab, len(placed)))

    # Super map: Johto & Kanto and Hoenn on one canvas at full size, plus a smaller copy.
    sp = super_layout(world, jk, hoenn)
    plain, lab = compose(world, cache, sp, "Johto, Kanto and Hoenn")
    for img in (plain, lab):
        draw_strait_link(world, sp, img)
    plain.save(os.path.join(a.out_dir, "super-map.png"), optimize=True)
    lab.save(os.path.join(a.out_dir, "super-map-labeled.png"), optimize=True)
    small = lab.resize((lab.width // 3, lab.height // 3), Image.LANCZOS)
    small.save(os.path.join(a.out_dir, "super-map-small.png"), optimize=True)
    print("super map: %d maps, %dx%d px" % (len(sp), plain.width, plain.height))
    del plain, lab, small

    # Overview: Johto & Kanto across the top, Hoenn and Pangea side by side below.
    # The other outdoor areas stay in extras.png (too many small pieces to read here).
    W = 5000
    gap, head = 50, 90
    (t1, jk, n1), (t2, ho, n2), (t3, pg, n3) = thumbs[:3]
    jk = jk.resize((W, round(jk.height * W / jk.width)), Image.LANCZOS)
    # Hoenn and Pangea share one height and together fill the width.
    h2 = round((W - gap) / (ho.width / ho.height + pg.width / pg.height))
    ho = ho.resize((round(ho.width * h2 / ho.height), h2), Image.LANCZOS)
    pg = pg.resize((W - gap - ho.width, h2), Image.LANCZOS)
    H = head + jk.height + gap + head + h2 + 130
    ov = Image.new("RGB", (W + 2 * gap, H), (245, 245, 240))
    d = ImageDraw.Draw(ov)
    ft, fs = load_font(56), load_font(36, bold=False)
    d.text((gap, 18), "%s  (%d maps)" % (t1, n1), fill=(20, 20, 20), font=ft)
    ov.paste(jk, (gap, head))
    y = head + jk.height + gap
    d.text((gap, y + 18), "%s  (%d maps)" % (t2, n2), fill=(20, 20, 20), font=ft)
    d.text((gap + ho.width + gap, y + 18), "%s  (%d maps, joined by edge warps)" % (t3, n3), fill=(20, 20, 20), font=ft)
    ov.paste(ho, (gap, y + head))
    ov.paste(pg, (gap + ho.width + gap, y + head))
    d.text((gap, H - 90), "Johto reaches Hoenn through the Tidal Strait (Route 41 to Route 105, a warp between its two halves) "
           "and the ferries; Pangea is reached with CELEBI from the Ilex shrine. Other outdoor areas: extras.png.",
           fill=(60, 60, 60), font=fs)
    ov.save(os.path.join(a.out_dir, "overview.png"), optimize=True)
    print("overview: %dx%d" % ov.size)


if __name__ == "__main__":
    main()
