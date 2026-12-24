#!/usr/bin/env python3
"""Guidebook art: maps with the people, items and Pokémon that stand on them,
walking routes over those maps, and Pokémon, trainer and item pictures, all drawn
from the game's own graphics (no emulator and no build needed).

Used by build.py. The tiles come from tools/hoenn/render_layout.py; this module adds
the objects, which render_layout leaves out.
"""
import functools, glob, heapq, json, os, re, struct, sys, tempfile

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
    """A map's data. "Name+set:Label1,Label2+gone:x,y" is that map after those scripts have changed
    its tiles (doors opened, bridges built) and without the objects on those tiles, "+rock:x,y" with
    a boulder that fell in from the floor above, "+pressed:Blue,Blue" after those floor switches."""
    name, *changes = name.split("+")
    d = json.load(open(P("data", "maps", name, "map.json")))
    for c in changes:
        if c.startswith("gone:"):
            n = [int(v) for v in c[5:].split(",")]
            d["object_events"] = [o for o in d["object_events"] if (o.get("x"), o.get("y")) not in list(zip(n[::2], n[1::2]))]
        if c.startswith("rock:"):
            x, y = map(int, c[5:].split(","))
            d["object_events"].append(dict(x=x, y=y, graphics_id="OBJ_EVENT_GFX_PUSHABLE_BOULDER_HNS", script="0", flag="0", trainer_type="TRAINER_TYPE_NONE", trainer_sight_or_berry_tree_id="0"))
        if c.startswith("pressed:"):
            import statues  # needs this module itself
            for color in c[8:].split(","):
                statues.press(name, d, color)
    return d


def metatile(word):
    """A metatile's number, from a number or a METATILE_ name."""
    if word.startswith("METATILE_"):
        word = re.search(r"#define %s\s+(\w+)" % word, text("include/constants/metatile_labels.h")).group(1)
    return int(word, 0)


@functools.lru_cache(None)
def changed_tiles(name):
    """{(x, y): (metatile, blocked)} from the "+set:" scripts of a map name, calls included."""
    name, *changes = name.split("+")
    out = {}

    def run(label):
        # The map's own scripts first, then the shared event scripts (hoenn_*.inc)
        files = [P("data", "maps", name, "scripts.inc")] + sorted(glob.glob(P("data", "scripts", "*.inc")))
        hits = (re.search(r"^%s::?.*?\n(.*?)(?=^\w+:|\Z)" % label, text(f), re.M | re.S) for f in files)
        body = next(h for h in hits if h).group(1)
        for line in body.split("\n"):
            w = line.split("@")[0].replace(",", " ").split()
            if w[:1] == ["call"]:
                run(w[1])
            elif w[:1] == ["setmetatile"]:
                out[int(w[1]), int(w[2])] = (metatile(w[3]), w[4] in ("TRUE", "1"))

    for c in changes:
        for label in c[4:].split(",") if c.startswith("set:") else []:
            run(label)
    return out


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
    """graphics/pokemon/<this>. A form's folder is inside its species': SNEASEL_HISUI is sneasel/hisui."""
    name = species.replace("SPECIES_", "").lower()
    base, *form = name.split("_")
    for f in ("/".join([base] + form), base + "/" + "_".join(form)) if form else ():
        if not os.path.isdir(P("graphics/pokemon/" + name)) and os.path.isdir(P("graphics/pokemon/" + f)):
            return f
    return name if os.path.isdir(P("graphics/pokemon/" + name)) else base


def mon_front(species):
    """First frame of the battle picture the game shows (the GBA style set, see
    P_GBA_STYLE_SPECIES_GFX), cropped to the Pokémon."""
    d = f"graphics/pokemon/{folder(species)}"
    for pic, pal in (("anim_front_gba", "normal_gba"), ("anim_front", "normal"), ("front", "normal")):
        if os.path.exists(P(f"{d}/{pic}.png")):
            im = paletted(f"{d}/{pic}.png", f"{d}/{pal}.pal").crop((0, 0, 64, 64))
            return im.crop(im.getbbox())
    if "/" in folder(species):  # a form that only differs in its icon or its walking picture
        return mon_front("SPECIES_" + folder(species).split("/")[0].upper())
    raise FileNotFoundError(d)


def mon_walk(species):
    d = f"graphics/pokemon/{folder(species)}"
    if not os.path.exists(P(d + "/overworld.png")):  # a form that looks the same on the map
        d = d.rsplit("/", 1)[0]
    im = paletted(f"{d}/overworld.png", f"{d}/overworld_normal.pal")
    return im.crop((0, 0, im.height, im.height))


@functools.lru_cache(None)
def trainer_file(name):
    """A battle picture by name, ours first (graphics/hoenn has one folder per artist)."""
    ours = glob.glob(P("graphics/hoenn/*", name + "_front_pic.png")) + glob.glob(P("graphics/hoenn", name, "front_pic.png"))
    f = ours[0] if ours else P(f"graphics/trainers/front_pics/{name}.png")
    return f if os.path.exists(f) else None


def trainer(name):
    im = paletted(trainer_file(name))
    return im.crop(im.getbbox())


@functools.lru_cache(None)
def item_token(token):
    """Some items have two names in the source (ITEM_X_DEFEND is ITEM_X_DEFENSE)."""
    if token.startswith(("ITEM_TM_", "ITEM_HM_")):
        return token
    m = re.search(r"\b%s\s*(?:=\s*)?(ITEM_\w+)" % token, text("include/constants/items.h"))
    return m.group(1) if m else token


def item(token):
    """ITEM_POTION's bag icon. TMs and HMs share one picture each."""
    if re.match(r"ITEM_[TH]M[_\d]", token):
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


def stone_puzzle(name):
    """A RUINS OF ALPH picture puzzle: the board as it starts, the board solved, and for each loose piece
    (number, column and row at the start, column and row solved, "L"/"R" presses that turn it upright)."""
    src = text("src/data/sliding_puzzles.h")
    key = {"ORIENTATION_0": 0, "ORIENTATION_90": 1, "ORIENTATION_180": 2, "ORIENTATION_270": 3, "IMMOVABLE_TILE": 4, "__": 0}

    def table(which, puzzle):
        body = src[src.index(which):]
        body = body[body.index("[SLIDING_PUZZLE_%s] =" % puzzle):]
        rows = re.findall(r"\{([^{}]+)\}", body[:body.index("},\n    [") if "},\n    [" in body[:4000] else 4000])[:4]
        return [[key[v] if v in key else int(v) for v in re.split(r"\s*,\s*", r.strip())] for r in rows]

    start, turned, solved = table("sPuzzleLayouts", name), table("sTileOrientations", name), table("sPuzzleLayouts", "SOLVED")
    sheet = Image.open(P("graphics/sliding_puzzle/puzzles", name.lower(), "tiles.png")).convert("RGB")
    sheet.putdata([(92, 78, 60) if p == (0, 255, 255) else p for p in sheet.getdata()])  # the see-through color
    piece = lambda n: sheet.crop(((n - 1) % 4 * 32, (n - 1) // 4 * 32, (n - 1) % 4 * 32 + 32, (n - 1) // 4 * 32 + 32))
    boards, moves, where = [], [], {solved[r][c]: (c, r) for r in range(4) for c in range(6)}
    for layout_, turns in ((start, turned), (solved, None)):
        im = Image.new("RGB", (192, 128), (92, 78, 60))
        for r in range(4):
            for c in range(6):
                n = layout_[r][c]
                if n:
                    t = turns[r][c] % 4 if turns else 0
                    im.paste(piece(n).rotate(-90 * t), (c * 32, r * 32))
                    if turns and turns[r][c] != 4:
                        moves.append((n, (c, r), where[n], ["", "L", "R R", "R"][t]))
        boards.append(im)
    return boards, [(i, *m[1:]) for i, m in enumerate(sorted(moves), 1)]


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
        table = re.search(r"sPicTable_\w+", m.group(1))
        if not table:
            return None
        table = table.group(0)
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
        rock = "BOULDER" in gfx and "Strength" in str(o.get("script"))  # its flag only says it fell down a hole
        home = "Gym" in name and gfx.replace("OBJ_EVENT_GFX_", "").replace("_HNS", "").replace("_", "") in str(o.get("script")).upper()  # the LEADER, who's away on weekends
        if gfx in hide or "SMALL_LIGHT" in gfx or not (rock or home or keep.match(str(o.get("flag", "0")))):
            continue
        out.append(o)
    return out


def herds(name, time="day"):
    """PANGEA streams its Pokémon in from a table instead of keeping them in map.json."""
    rows = text("src/data/hoenn_pangea_vignettes.h")
    out = []
    for sp, x, y, flag, where in re.findall(r"\{OBJ_EVENT_GFX_MON_BASE \+ (SPECIES_\w+), (\d+), (\d+),[^}]*?(0|FLAG_\w+), \d+, [^}]*\}, // (\w+): ", rows[rows.index("Members_" + name.replace("_hoenn", "") + "["):].split("\n};")[0]):
        if "NIGHT" in flag and time == "day" or "DAY" in flag and time == "night":
            continue
        out.append(("OBJ_EVENT_GFX_" + sp, int(x), int(y), "DOWN"))
    return out


def drawn(name):
    """The bare map, with any changed tiles in place."""
    new = changed_tiles(name)
    if not new:
        return rl.render_image(map_json(name)["layout"])
    lay = dict(layout(map_json(name)["layout"]))
    raw = bytearray(open(P(lay["blockdata_filepath"]), "rb").read())
    for (x, y), (mid, _) in new.items():
        at = (y * lay["width"] + x) * 2
        struct.pack_into("<H", raw, at, struct.unpack_from("<H", raw, at)[0] & 0xFC00 | mid)
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(raw)
        f.flush()
        return rl.render_image(lay["id"], bin_path=f.name)


@functools.lru_cache(None)
def map_image(name, time="day", extra=()):
    """The whole map at 1 pixel per game pixel, objects included. extra: (gfx, x, y, facing)."""
    img = drawn(name).convert("RGBA")
    draw = [(o["y"], o["x"], o["graphics_id"], facing(o.get("movement_type"))) for o in objects(name, time)]
    draw += [(y, x, gfx, f) for gfx, x, y, f in extra]
    for y, x, gfx, face in sorted(draw):
        m = re.search(r"SPECIES[_(](\w+)", gfx)
        pic = mon_walk("SPECIES_" + m.group(1)) if m else person(gfx, face)
        if pic is None:
            print("no picture for", gfx, "on", name)
            continue
        img.alpha_composite(pic, (max(0, x * 16 + 8 - pic.width // 2), max(0, y * 16 + 16 - pic.height)))
    import gates  # needs this module itself
    gates.draw(img, name)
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
        own = re.search(r"struct Tileset gTileset_%s\s*=\s*\{.*?\.metatileAttributes\s*=\s*(\w+)" % sym, src + text("src/data/tilesets/headers.h"), re.S)
        m = re.search(r"%s\[\]\s*=\s*INCBIN_U(16|32)\(\"([^\"]+)\"" % own.group(1), src)  # a recolor borrows another tileset's
        raw = open(P(m.group(2)), "rb").read()
        size = int(m.group(1)) // 8
        attrs.append(struct.unpack("<%d%s" % (len(raw) // size, "H" if size == 2 else "I"), raw))
    out, new = {}, changed_tiles(name)
    for i, b in enumerate(blocks):
        if (i % w, i // w) in new:
            mid, shut = new[i % w, i // w]
            b = b & 0xF000 | shut << 10 | mid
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
