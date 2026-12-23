#!/usr/bin/env python3
"""Guidebook art: maps with the people, items and Pokémon that stand on them,
walking routes over those maps, and Pokémon, trainer and item pictures, all drawn
from the game's own graphics (no emulator and no build needed).

Used by build.py. The tiles come from tools/hoenn/render_layout.py; this module adds
the objects, which render_layout leaves out.
"""
import functools, heapq, json, os, re, struct, sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import render_layout as rl  # noqa: E402

P = rl.P
rl.tileset_sources = functools.lru_cache(None)(rl.tileset_sources)


@functools.lru_cache(None)
def text(*path):
    return open(P(*path), encoding="utf-8").read()


@functools.lru_cache(None)
def map_json(name):
    return json.load(open(P("data", "maps", name, "map.json")))


@functools.lru_cache(None)
def layout(layout_id):
    return next(l for l in json.load(open(P("data", "layouts", "layouts.json")))["layouts"] if l.get("id") == layout_id)


# ---------------------------------------------------------------- pictures
def paletted(png, pal=None):
    """An indexed PNG as RGBA: color 0 is see-through, colors from `pal` if there is one."""
    im = Image.open(P(png))
    colors = rl.read_pal(pal) if pal and os.path.exists(P(pal)) else None
    if colors is None:
        flat = im.getpalette()
        colors = [tuple(flat[i:i + 3]) for i in range(0, min(len(flat), 768), 3)]
    out = Image.new("RGBA", im.size)
    out.putdata([(0, 0, 0, 0) if v % 16 == 0 or v % 16 >= len(colors) else colors[v % 16] + (255,) for v in im.getdata()])
    return out


def folder(species):
    return species.replace("SPECIES_", "").lower()


def mon_front(species):
    """First frame of the battle picture the game shows (the GBA style set, see
    P_GBA_STYLE_SPECIES_GFX), cropped to the Pokémon."""
    d = f"graphics/pokemon/{folder(species)}"
    for pic, pal in (("anim_front_gba", "normal_gba"), ("anim_front", "normal"), ("front", "normal")):
        if os.path.exists(P(f"{d}/{pic}.png")):
            im = paletted(f"{d}/{pic}.png", f"{d}/{pal}.pal").crop((0, 0, 64, 64))
            return im.crop(im.getbbox())
    raise FileNotFoundError(d)


def mon_walk(species):
    d = f"graphics/pokemon/{folder(species)}"
    im = paletted(f"{d}/overworld.png", f"{d}/overworld_normal.pal")
    return im.crop((0, 0, im.height, im.height))


def trainer(name):
    im = paletted(f"graphics/trainers/front_pics/{name}.png")
    return im.crop(im.getbbox())


@functools.lru_cache(None)
def item_token(token):
    """Some items have two names in the source (ITEM_X_DEFEND is ITEM_X_DEFENSE)."""
    m = re.search(r"\b%s\s*(?:=\s*)?(ITEM_\w+)" % token, text("include/constants/items.h"))
    return m.group(1) if m else token


def item(token):
    """ITEM_POTION's bag icon. TMs and HMs share one picture each."""
    if token.startswith(("ITEM_TM_", "ITEM_HM_")):
        im = paletted("graphics/items/icons/%s.png" % token[5:7].lower())
        return im.crop(im.getbbox())
    token = item_token(token)
    m = re.search(r"\[%s\]\s*=\s*\{(.*?)\n    \}," % token, text("src/data/items.h"), re.S)
    if not m:
        raise ValueError("no item called " + token)
    pic, pal = (re.search(r"\.%s\s*=\s*(\w+)" % k, m.group(1)).group(1) for k in ("iconPic", "iconPalette"))
    src = "".join(text("src/data/graphics", f) for f in os.listdir(P("src/data/graphics")) if "item" in f)
    path = lambda sym: re.search(r"%s\[\]\s*=\s*INCBIN_\w+\(\"([^\"]+)\"" % sym, src).group(1)
    im = paletted(re.sub(r"\.4bpp.*", ".png", path(pic)), re.sub(r"\.gbapal.*", ".pal", path(pal)))
    return im.crop(im.getbbox())


# ---------------------------------------------------------------- map objects
@functools.lru_cache(None)
def gfx_sources():
    d = P("src/data/object_events")
    return "\n".join(open(os.path.join(d, f), encoding="utf-8").read() for f in sorted(os.listdir(d)) if f.endswith(".h"))


@functools.lru_cache(None)
def person(gfx, facing="DOWN"):
    """Standing frame of an OBJ_EVENT_GFX_* object, or None if it has no plain sheet."""
    src = gfx_sources()
    if gfx == "OBJ_EVENT_GFX_BERRY_TREE":  # its sheet depends on the berry: show a grown ORAN tree
        table, frame, size = "sPicTable_OranBerryTree", 7, (16, 32)
    else:
        m = re.search(r"\[%s\]\s*=\s*&(\w+)" % gfx, src)
        m = m and re.search(r"%s\s*=\s*\{(.*?)\};" % m.group(1), src, re.S)
        if not m:
            return None
        table = re.search(r"sPicTable_\w+", m.group(1)).group(0)
        nums = re.findall(r"(?<![\w.])\d+(?![\w.])", m.group(1).replace("0x", "x"))
        dims = re.search(r"\.width\s*=\s*(\d+).*?\.height\s*=\s*(\d+)", m.group(1), re.S)
        size = tuple(map(int, dims.groups())) if dims else (int(nums[1]), int(nums[2]))
        frame = {"DOWN": 0, "UP": 1, "LEFT": 2, "RIGHT": 2}[facing]
    body = re.search(r"%s\[\]\s*=\s*\{(.*?)\};" % table, src, re.S).group(1)
    frames = re.findall(r"\((gObjectEventPic_\w+)((?:,\s*\d+)*)\)", body)
    if len(frames) <= frame:
        frame = 0
    sym, args = frames[frame]
    path = re.search(r"%s\[\]\s*=\s*INCBIN_\w+\(\"([^\"]+)\"" % sym, src + text("src/data/graphics/pokemon.h"))
    if not path:
        return None
    im = paletted(re.sub(r"\.4bpp.*", ".png", path.group(1)))
    n = int(re.findall(r"\d+", args)[-1]) if args else 0
    w, h = size
    per_row = max(1, im.width // w)
    x, y = (n % per_row) * w, (n // per_row) * h
    im = im.crop((x, y, x + w, y + h))
    return im.transpose(Image.FLIP_LEFT_RIGHT) if facing == "RIGHT" and len(frames) > 2 else im


def facing(movement):
    m = re.search(r"FACE_(DOWN|UP|LEFT|RIGHT)", movement or "")
    return m.group(1) if m else "DOWN"


def objects(name, time="day", hide=()):
    """The objects a player meets on a first visit: no story cameos (anyone behind a
    hide flag), nothing that only comes out at the other time of day."""
    keep = re.compile(r"^(0|FLAG_ITEM_\w+|FLAG_TEMP_\w+|FLAG_%s_POKEMON)$" % time.upper())
    out = []
    for o in map_json(name)["object_events"]:
        gfx = o["graphics_id"]
        if gfx in hide or "SMALL_LIGHT" in gfx or not keep.match(str(o.get("flag", "0"))):
            continue
        out.append(o)
    return out


@functools.lru_cache(None)
def map_image(name, time="day", extra=()):
    """The whole map at 1 pixel per game pixel, objects included. extra: (gfx, x, y, facing)."""
    img = rl.render_image(map_json(name)["layout"]).convert("RGBA")
    draw = [(o["y"], o["x"], o["graphics_id"], facing(o.get("movement_type"))) for o in objects(name, time)]
    draw += [(y, x, gfx, f) for gfx, x, y, f in extra]
    for y, x, gfx, face in sorted(draw):
        m = re.search(r"SPECIES_\w+", gfx)
        pic = mon_walk(m.group(0)) if m else person(gfx, face)
        if pic is None:
            print("no picture for", gfx, "on", name)
            continue
        img.alpha_composite(pic, (max(0, x * 16 + 8 - pic.width // 2), max(0, y * 16 + 16 - pic.height)))
    return img.convert("RGB")


# ---------------------------------------------------------------- walking routes
@functools.lru_cache(None)
def behaviors():
    body = text("include/constants/metatile_behaviors.h")
    body = body[body.index("{") + 1:body.index("}")]
    names, v = {}, 0
    for m in re.finditer(r"^\s*(MB_\w+)(?:\s*=\s*(\w+))?", body, re.M):
        v = int(m.group(2), 0) if m.group(2) else v
        names[v] = m.group(1)
        v += 1
    return names


@functools.lru_cache(None)
def tiles(name):
    """{(x, y): (blocked, behavior name, elevation)} and the map's size."""
    lay = layout(map_json(name)["layout"])
    w, h = lay["width"], lay["height"]
    nprim = 512 if lay.get("layout_version", "emerald") == "emerald" else 640
    blocks = struct.unpack("<%dH" % (w * h), open(P(lay["blockdata_filepath"]), "rb").read()[:w * h * 2])
    attrs = []
    src = "".join(open(P("src/data/tilesets", f)).read() for f in os.listdir(P("src/data/tilesets")) if "metatiles" in f or f.startswith("hoenn_"))
    for which in ("primary_tileset", "secondary_tileset"):
        sym = lay[which].replace("gTileset_", "")
        m = re.search(r"gMetatileAttributes_%s\[\]\s*=\s*INCBIN_U(16|32)\(\"([^\"]+)\"" % sym, src)
        raw = open(P(m.group(2)), "rb").read()
        size = int(m.group(1)) // 8
        attrs.append(struct.unpack("<%d%s" % (len(raw) // size, "H" if size == 2 else "I"), raw))
    out = {}
    for i, b in enumerate(blocks):
        mid = b & 0x3FF
        table, k = (attrs[0], mid) if mid < nprim else (attrs[1], mid - nprim)
        out[i % w, i // w] = ((b >> 10) & 3, behaviors().get(table[k] & 0xFF, "?") if k < len(table) else "?", b >> 12)
    return out, w, h


STEP = {(0, 1): "SOUTH", (0, -1): "NORTH", (-1, 0): "WEST", (1, 0): "EAST"}


def walk(name, points):
    """Tiles from each point to the next: the shortest walk that prefers paths to tall
    grass. Ledges can be hopped the way they face. People and cut trees block."""
    grid, _, _ = tiles(name)
    solid = {(o["x"], o["y"]) for o in objects(name) if "POKE_BALL" not in o["graphics_id"]}
    full = [tuple(points[0])]
    for a, b in zip(points, points[1:]):
        a, b = tuple(a), tuple(b)
        best, prev, heap = {a: 0}, {}, [(0, a)]
        while heap:
            d, c = heapq.heappop(heap)
            if c == b:
                break
            if d > best[c]:
                continue
            for (dx, dy), way in STEP.items():
                n = (c[0] + dx, c[1] + dy)
                if n not in grid:
                    continue
                blocked, beh, _ = grid[n]
                if beh == "MB_JUMP_" + way:
                    n = (n[0] + dx, n[1] + dy)
                elif n != b and (blocked or n in solid or "WATER" in beh or "JUMP" in beh):
                    continue
                cost = d + 1 + (3 if "TALL_GRASS" in beh else 0) + (0.01 if (c, prev.get(c)) and prev.get(c) and (c[0] - prev[c][0], c[1] - prev[c][1]) != (dx, dy) else 0)
                if cost < best.get(n, 1e9):
                    best[n], prev[n] = cost, c
                    heapq.heappush(heap, (cost, n))
        if b not in best:
            raise ValueError(f"{name}: no walk from {a} to {b}")
        leg, c = [], b
        while c != a:
            leg.append(c)
            c = prev[c]
        full += reversed(leg)
    return full
