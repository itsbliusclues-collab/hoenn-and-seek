#!/usr/bin/env python3
"""Builds the Hoenn & Seek guidebook: a web page made for a phone.

    book.py OUT_DIR --shots DIR [--worlds DIR] [--only 2,3]

Each chapter's words are in chapters/NN.guide, a plain text file (below). Everything else is
read from the game when this runs: maps, routes, items and which HM they need, wild tables,
teams and what beats them, evolutions. So the book follows the game, and a chapter file is
mostly the order to do things in. --shots holds shots.py's emulator screenshots.

Professor Oak's Challenge: a Pokémon is NEW at the first stop where the player can catch it
with the rods and HMs they have by then ("have" lines). A stop that brings a new rod or HM also
gets a "Worth a trip back" panel with what it opens up on the maps already visited.

A .guide file, one thing a line ("|" separates parts, "#" starts a comment):
    title / places / region / cap / intro   what the chapter opens with
    == Route 32                             a new stop
    - text                                  a numbered step
    tip text, note text                     a gold and an orange box
    oak text                                what Oak says over this stop's new Pokémon
    map Route32 VioletCity > UnionCave_1F ; also 5,6 > 7,8 ; then 5,6 > 7,8 ; crop x,y,w,h ; label North ; night
                                            a map; places are "x,y" or a neighboring map. "then" goes on
                                            with the route (after a cave, say), "also" is a side trip
        rooms 1F, 2F                        a map made of separate rooms, one picture each, in walking order
        push 14,13 > 11,16                  push that boulder there first (into a hole, say)
        rock x,y / set Label,Label / gone x,y   the map after a boulder fell in, after those map scripts
                                            changed its tiles (doors, bridges), without those objects
        called What to do                   the answer box's own title, if "Puzzle answer" doesn't fit
    pin x,y Name | note                     a numbered place on the map above
    do x,y Name | note                      a puzzle's next step: what to press or talk to, in order
                                            ("do x,y 4. Name" sets the number, to count on over several maps)
    stones KABUTO,HO_OH                     RUINS OF ALPH picture puzzles: how each starts and how it ends
    npc OBJ_EVENT_GFX_X x,y DOWN            someone the map's own data leaves out
    herds day                               PANGEA's Pokémon, where they are by day (or night)
    wild Route 32                           a wild table, for a stop without that map
    nowild [Route 111]                      leave the stop's wild tables out (or just that one)
    catch SPECIES | how                     a gift, trade, egg or one-time Pokémon
    have Old Rod                            a rod, HM, evolution stone, Day Care or friendship
    spot SPECIES | why                      a card about one Pokémon
    shot name Map x,y hour ... | caption    a screenshot (shots.py takes it); "hero" for the opener
    quest KEY | text                        a side story from the SEEKER'S JOURNAL
    boss TRAINER[,TRAINER...] | Name | where    a big fight, with indented lines under it:
        text / tip / ace N / fight NAME (test results) / badge N Name | next cap
        use SPECIES | where | moves         someone to bring
        prize ITEM | note
"""
import argparse, html, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import art, faces, items, mapinfo  # noqa: E402
import gamedata as G  # noqa: E402
from sheets import Sheet  # noqa: E402
from PIL import Image  # noqa: E402

Image.MAX_IMAGE_PIXELS = None
CAPS = {"Cut": "cut", "Rock Smash": "smash", "Surf": "surf", "Strength": "strength", "Whirlpool": "whirlpool", "Waterfall": "waterfall"}
WATER = ("Surf", "Old Rod", "Good Rod", "Super Rod", "Rock Smash", "Headbutt")
METHOD = {"Headbutt": "Headbutt a tree", "Rock Smash": "Rock Smash a rock"}
OAK = ["Oh! {} here!", "Ah, look at this! {}!", "My word, {} for you!", "Wonderful! {} at this stop!", "Aha! {} to find!"]
esc = html.escape


# ---------------------------------------------------------------- words
def caps(text):
    """The game writes names in capitals; the book sets them in bold instead (plain for everyday words)."""
    keep = {"HP", "TM", "HM", "PC", "EXP", "PP", "AI", "TV", "DJ", "OK", "SS", "VS", "KO", "PM", "AM", "EV", "IV", "GS"}
    plain = {"Pokémon", "Badge", "Badges", "Gym", "Gyms", "Egg", "Eggs", "Bag"}

    def one(m):
        words = [w if w in keep or re.fullmatch(r"B?\dF", w) else re.sub(r"[A-Zé][A-Zé]+", lambda k: k.group(0).capitalize(), w)
                 for w in re.split(r"([ -])", m.group(0))]
        words = [re.sub(r"(['’])S$", r"\1s", w) for w in words]
        nice = re.sub(r"(?<= )(Of|The|And)(?= )", lambda k: k.group(0).lower(), "".join(words))
        return nice if nice in plain or nice in keep else f"<b>{nice}</b>"
    text = esc(text.replace("FARFETCH'D", "FARFETCHD").replace("KING'S ROCK", "KINGS ROCK"), quote=False).replace("'", "’")
    return re.sub(r"(?:PROF|EXP|MR|LT|MT|VS|S\.S)\. (?:[A-Zé]{2,}|[A-Z]\w*)(?: [A-Zé]{2,})?|\b[A-Zé]*[A-Z]{2,}[A-Zé]*(?:[ -][A-Zé]*[A-Z]{2,}[A-Zé]*)*(?: \d+\b)?", one, text).replace("Farfetchd", "Farfetch’d").replace("Kings Rock", "King’s Rock").replace("</b>’S ", "</b>’s ")


def slug(s):
    return re.sub(r"[^a-z0-9]+", "-", s.lower()).strip("-")


def parse(path):
    """A .guide file as {title, ..., stops: [{name, id, items: [(kind, value)]}]}."""
    ch = {"stops": [], "n": int(re.match(r"\d+", os.path.basename(path)).group(0))}
    stop = boss = None
    for i, raw in enumerate(open(path, encoding="utf-8"), 1):
        line = raw.rstrip()
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        if line.startswith("== "):
            stop = {"name": line[3:], "id": f"c{ch['n']:02d}-{slug(line[3:])}", "items": []}
            ch["stops"].append(stop)
            continue
        word, _, rest = line.strip().partition(" ")
        rest = rest.strip()
        if line[0] == " ":
            if boss is None:
                raise ValueError(f"{path}:{i}: nothing to belong to")
            boss.setdefault(word, []).append(rest)
            continue
        boss = None
        if stop is None:
            ch[word] = rest
            continue
        if word == "boss":
            boss = {"head": rest}
            stop["items"].append(("boss", boss))
        else:
            if word not in ("-", "tip", "note", "oak", "map", "pin", "do", "stones", "npc", "herds", "wild", "nowild", "catch", "have", "spot", "shot", "quest"):
                raise ValueError(f"{path}:{i}: what is '{word}'?")
            stop["items"].append((word, rest))
    return ch


def bits(s, n):
    """"a | b" as exactly n parts."""
    p = [x.strip() for x in s.split("|")]
    return p + [""] * (n - len(p))


# ---------------------------------------------------------------- pictures
def trim(im):
    """Cut the black border the GBA draws round a small room."""
    box = im.point(lambda v: 255 if v > 8 else 0).getbbox()
    return im.crop(box) if box else im


def snug(im):
    return im.crop(im.getbbox())


class Pictures:
    def __init__(self, shots):
        self.shots, self.missing = shots, set()
        self.sprites = Sheet("s", True)
        self.maps = {}

    def sprite(self, key, make, alt="", k=1, cls=""):
        i = self.sprites.add(key, make)
        style = f' style="--k:{k}"' if k != 1 else ""
        name = f' role="img" aria-label="{esc(alt)}"' if alt else ""
        return f'<i class="s {i}{" " + cls if cls else ""}"{style}{name}></i>'

    def mon(self, sp, alt="", k=1, cls=""):
        return self.sprite("mon " + sp, lambda: mon_picture(sp), alt, k, cls)

    def item(self, token, k=1):
        key = token[5:7] if re.match(r"ITEM_[TH]M[_\d]", token) else token
        return self.sprite("item " + key, lambda: art.item(token), "", k, "it")

    def person(self, name, alt="", k=1, cls=""):
        return self.sprite("person " + name, lambda: art.trainer(name), alt, k, cls)

    def badge(self, i, k=1):
        def make():
            if i > 16:  # HOENN's own row
                return art.paletted("graphics/trainer_card/badges.png").crop(((i - 17) * 16, 0, (i - 16) * 16, 16))
            im = art.paletted("graphics/trainer_card/hns/combined_badges.png").crop(((i - 1) % 8 * 16, (i - 1) // 8 * 16, (i - 1) % 8 * 16 + 16, (i - 1) // 8 * 16 + 16))
            return im.crop(im.getbbox())
        return self.sprite(f"badge {i}", make, "", k)

    def sheet(self, chapter):
        return self.maps.setdefault(chapter, Sheet(f"m{chapter:02d}x", False))

    def shot(self, chapter, name, alt=""):
        f = os.path.join(self.shots, name + ".png")
        if not os.path.exists(f):
            self.missing.add(name)
            return ""
        i = self.sheet(chapter).add("shot " + name, lambda: trim(Image.open(f).convert("RGB")))
        return f'<div class="m shot {i}" role="img" aria-label="{esc(re.sub("<[^>]+>", "", alt))}"></div>'


def mon_picture(sp):
    """The battle picture; a form without its own falls back on the base species."""
    while True:
        try:
            return art.mon_front(sp)
        except (FileNotFoundError, AttributeError):
            for a, b in (("SPECIES_SIRFETCH_D", "SPECIES_SIRFETCHD"), ("SPECIES_FARFETCH_D", "SPECIES_FARFETCHD")):
                if sp == a:
                    return art.mon_front(b)
            m = re.match(r"SPECIES_(\w+)_(ALOLA|GALAR|HISUI|PALDEA\w*|STARTER|WASH|BLOODMOON)$", sp)
            if not m:
                raise
            tail = m.group(2).lower()
            d = f"graphics/pokemon/{m.group(1).lower()}"
            for sub in (tail, tail.replace("_", "/"), "alolan" if tail == "alola" else tail):
                for pic, pal in (("anim_front_gba", "normal_gba"), ("anim_front", "normal"), ("front", "normal")):
                    if os.path.exists(art.P(f"{d}/{sub}/{pic}.png")):
                        im = art.paletted(f"{d}/{sub}/{pic}.png", f"{d}/{sub}/{pal}.pal").crop((0, 0, 64, 64))
                        return im.crop(im.getbbox())
            sp = "SPECIES_" + m.group(1)


def chip(t, extra=""):
    return f'<b class="ty {t.lower()}">{t.title()}{extra}</b>'


# ---------------------------------------------------------------- maps
SHORT = {"PokemonCenter": "Pokémon Center", "Mart": "Mart", "Gym": "Gym", "DeptStore": "Dept. Store", "GameCorner": "Game Corner", "DayCare": "Day Care"}
ARROW = {way: f'<svg class="arr {way}" viewBox="0 0 20 20" role="img" aria-label="{way}"><path d="M10 1 18 10H13V19H7V10H2Z"/></svg>' for way in ("up", "down", "left", "right")}
SERVICE = [("PokemonCenter", "PC"), ("PokeCenter", "PC"), ("Mart", "Mart"), ("DepartmentStore", "Store"), ("DeptStore", "Store"), ("_Gym", "Gym"), ("Shop", "Shop")]


def exit_label(here, other):
    """What to write on the way to another map, or None for an ordinary house."""
    if other == here.split("+")[0] or "_Gym" in here and "_Gym" in other or other.startswith("TerraCave") or "HiddenFloor" in other:
        return None
    j = art.map_json(other)
    name = G.location(other)
    floor = re.search(r"(B?\d+F)( |$)", name)
    if j["map_type"] == "MAP_TYPE_INDOOR":
        for word, label in SERVICE:
            if word in other:
                return label
        if not floor or here.split("_")[0] != other.split("_")[0] or art.map_json(here)["map_type"] != "MAP_TYPE_INDOOR":
            return "Gate" if other.startswith("Gate") else None
    if here.split("_")[0] == other.split("_")[0]:
        if floor:
            return floor.group(1)
        name = name[len(G.location(here.split("_")[0])):].strip() or name
    return re.sub(r"^Hoenn | Deck$", "", place_name(name))


def place_name(loc):
    """A location the way the book writes it."""
    for a, c in (("Mahoganytown", "Mahogany Town"), (" Normal", ""), ("Victory Road Kanto", "Victory Road"), ("Hoenn ", ""), (" Low Tide", ""), ("Enterance", "Entrance"), ("Fuchsia City Safari", "Safari")):
        loc = loc.replace(a, c)
    return loc


def legs(pts):
    """A route cut where it takes stairs to another part of the same map."""
    out = [[pts[0]]]
    for a, b in zip(pts, pts[1:]):
        if a == b:
            continue
        if abs(a[0] - b[0]) + abs(a[1] - b[1]) > 2:
            out.append([])
        out[-1].append(b)
    return out


def rooms(tiles):
    """The boxes around separate groups of tiles, joined where they overlap."""
    left, out = set(tiles), []
    while left:
        todo, group = [left.pop()], []
        while todo:
            x, y = todo.pop()
            group.append((x, y))
            for n in [(x + dx, y + dy) for dx in range(-2, 3) for dy in range(-2, 3)]:
                if n in left:
                    left.remove(n)
                    todo.append(n)
        xs, ys = [x for x, _ in group], [y for _, y in group]
        out.append([min(xs) - 1, min(ys) - 2, max(xs) + 2, max(ys) + 2])
    i = 0
    while i < len(out):
        a = out[i]
        hit = next((b for b in out if b is not a and a[0] < b[2] and b[0] < a[2] and a[1] < b[3] and b[1] < a[3]), None)
        if hit:
            out.remove(hit)
            out[out.index(a)] = [min(a[0], hit[0]), min(a[1], hit[1]), max(a[2], hit[2]), max(a[3], hit[3])]
            i = 0
        else:
            i += 1
    return out


def straight(pts):
    """Only the corners, so the line has round joins instead of a step a tile."""
    return [p for i, p in enumerate(pts) if i in (0, len(pts) - 1) or (pts[i + 1][0] - p[0], pts[i + 1][1] - p[1]) != (p[0] - pts[i - 1][0], p[1] - pts[i - 1][1])]


def tip(pts, bx, by):
    """An arrowhead on the last tile of a boulder's way."""
    (a, b), (x, y) = pts[-2:]
    dx, dy, x, y = x - a, y - b, (x - bx) * 16 + 8, (y - by) * 16 + 8
    return f"M{x + dx * 7} {y + dy * 7}L{x - dx * 4 - dy * 8} {y - dy * 4 - dx * 8}L{x - dx * 4 + dy * 8} {y - dy * 4 + dx * 8}Z"


def parse_map(spec):
    first, *opts = [s.strip() for s in spec.split(";")]
    name, _, path = first.partition(" ")
    m = {"map": mapinfo.full(name), "paths": [], "push": [], "pins": [], "do": [], "npcs": [], "time": "day"}
    if path:
        m["paths"].append(("route", [p.strip() for p in path.split(">")]))
    for o in opts:
        w, _, v = o.partition(" ")
        if w == "also":
            m["paths"].append(("route2", [p.strip() for p in v.split(">")]))
        elif w == "then":
            m["paths"].append(("route", [p.strip() for p in v.split(">")]))
        elif w == "crop":
            m["crop"] = tuple(int(x) for x in v.split(","))
        elif w == "push":
            m["push"].append(tuple(tuple(int(x) for x in p.split(",")) for p in v.split(">")))
        elif w in ("rock", "set", "gone", "pressed"):
            m["map"] += f"+{w}:{v.replace(' ', '')}"
        elif w == "called":
            m["called"] = v
        elif w == "label":
            m["label"] = v
        elif w == "night":
            m["time"] = "night"
        elif w == "rooms":
            m["rooms"] = [r.strip() for r in v.split(",") if r.strip()]
        elif w == "with":
            m["with"] = {CAPS[c.strip()] for c in v.split(",")}
        else:
            raise ValueError(f"map option? {o}")
    return m


class Book:
    def __init__(self, pic):
        self.pic = pic
        self.have = {"Grass/cave"}
        self.caught = {}      # dex number -> (chapter, stop, how), in order
        self.visited = []     # wild locations already on a page
        self.shown = {}       # location -> methods already listed
        self.items = {}       # (map, x, y) -> need, for "now open"
        self.at = {}          # map -> (chapter, stop id) of its first page
        self.oaks = 0
        self.warn = []

    def caps(self):
        return frozenset(v for k, v in CAPS.items() if k in self.have)

    # ------------------------------------------------------------ one map
    def map_figures(self, ch, m, first):
        name = m["map"]
        can = self.caps() | m.get("with", set())
        grid, W, H = art.tiles(name)
        lines, pushes = [], []
        for cls, places in m["paths"]:
            if len(places) < 2:
                continue
            try:
                lines.append((cls, mapinfo.route(name, places, can, pushes, m["push"] if not lines else ())))
            except ValueError as e:  # moving floors: the chapter explains those in words
                self.warn.append(f"ch {ch['n']}: {e}")
        starts = {pts[i] for _, pts in lines for i in (0, -1)} if lines else {t for e in mapinfo.exits(name) for t in e[3]}
        for p in m["pins"]:
            if not lines:
                starts.add((p["x"], p["y"]))
        best, _, _ = mapinfo.flood(name, starts, can, avoid_grass=False)
        reach = {c[:2]: d for c, d in sorted(best.items(), key=lambda e: -e[1])}
        stuff = mapinfo.contents(name, starts, can)
        trainers = [c for c in stuff if c["kind"] == "trainer" and c["need"] is None]
        keep = []
        for c in sorted((c for c in stuff if c["kind"] != "trainer"), key=lambda c: min([reach.get((c["x"] + dx, c["y"] + dy), 9999) for dx, dy in ((0, 0), (0, 1), (1, 0), (-1, 0), (0, -1))])):
            k = (name, c["x"], c["y"])
            before = self.items.get(k, "unseen")
            cx, cy, cw, chh = m.get("crop", (0, 0, W, H))
            if not (cx <= c["x"] < cx + cw and cy <= c["y"] < cy + chh):  # off this picture: another one may show it
                continue
            if c["need"] == "?" or before is None or (before != "unseen" and before == c["need"]):
                continue
            self.items[k] = c["need"]
            keep.append(c)
        if "crop" in m:
            x0, y0, w, h = m["crop"]
        else:
            town = art.map_json(name)["map_type"] in ("MAP_TYPE_TOWN", "MAP_TYPE_CITY")
            pts = {(p["x"], p["y"]) for p in m["pins"] + m["do"]} | {(c["x"], c["y"]) for c in keep} | {t for _, line in lines for t in line}
            if not lines or town:  # a town is shown whole, a cave only as far as the route and its items go
                pts |= set(reach)
            seen = pts | set(reach)

            def span(axis, size):
                near, far = [t[axis] for t in pts], [t[axis] for t in seen]
                return max(0, min(far) - 2, min(near) - 5), min(size, max(far) + 3, max(near) + 6)
            (x0, x1), (y0, y1) = span(0, W), span(1, H)
            w, h = x1 - x0, y1 - y0
        inside = lambda x, y, b: b[0] <= x < b[0] + b[2] and b[1] <= y < b[1] + b[3]
        # a wide map becomes a few columns, so it can be read on a phone
        n = 1 if w <= 46 else -(-w // 40)
        boxes = [(x0 + w * i // n, y0, w * (i + 1) // n - w * i // n, h) for i in range(n)]
        names = {1: [""], 2: ["West half", "East half"], 3: ["West", "Middle", "East"]}.get(n) or [f"Part {i + 1}, from the west" for i in range(n)]
        parts = list(zip(boxes, names))
        if n > 1 and lines and lines[0][1][0][0] > x0 + w / 2:
            parts.reverse()
        glide = [s for _, pts in lines for s in mapinfo.slides(name, pts)]
        shoves = []  # one boulder's moves after another: [[tiles it goes through], "right 1, down 3"]
        for r, way, to in pushes:
            if shoves and shoves[-1][0][-1] == r:
                shoves[-1][0].append(to)
                ways = shoves[-1][1]
                if ways[-1][0] == way:
                    ways[-1][1] += 1
                else:
                    ways.append([way, 1])
            else:
                shoves.append([[r, to], [[way, 1]]])
        lines = [(c, leg) for c, pts in lines for leg in legs(pts)]
        doors = {}  # a letter at both ends of every flight of stairs the route takes
        for (c, a), (c2, z) in zip(lines, lines[1:]):
            if mapinfo.own_warps(name).get(a[-1]) == z[0]:
                letter = doors.get(a[-1]) or doors.get(z[0]) or chr(65 + len(set(doors.values())) % 26)
                doors[a[-1]] = doors[z[0]] = letter
        if "rooms" in m:
            order = [t for _, pts in lines for t in pts]
            spots = order + [(c["x"], c["y"]) for c in keep] + [(p["x"], p["y"]) for p in m["pins"]]
            boxes = [b for b in rooms(reach) if any(b[0] <= x < b[2] and b[1] <= y < b[3] for x, y in spots)]
            first_step = lambda b: next((i for i, (x, y) in enumerate(spots) if b[0] <= x < b[2] and b[1] <= y < b[3]), 0)
            boxes = sorted(boxes, key=first_step)
            boxes = [(max(0, a), max(0, b), min(W, c) - max(0, a), min(H, d) - max(0, b)) for a, b, c, d in boxes]
            parts = [(b, m["rooms"][i] if i < len(m["rooms"]) else f"Room {i + 1}") for i, b in enumerate(boxes)]
        labels = []
        for kind, other, side, cells in mapinfo.exits(name):
            label = exit_label(name, other) if "LowTide" not in other and "Pangea" not in name else None  # PANGEA has no doors, only the way home
            cells = [c for c in cells if not reach or c in reach or any((c[0] + dx, c[1] + dy) in reach for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0)))]
            told = any(abs(p["x"] - c[0]) + abs(p["y"] - c[1]) < 4 for p in m["pins"] for c in cells)
            if label and cells and "Burrow" not in label and "Bore" not in label and "House" not in label and not (told and kind == "warp"):
                if kind == "edge":
                    cx = sorted(cells)[len(cells) // 2]
                    if not any(l == label and abs(cx[0] - q[0]) + abs(cx[1] - q[1]) < 9 for q, l, _ in labels):
                        labels.append((cx, label, side))
                else:
                    for c in sorted(cells):
                        if not any(l == label and abs(c[0] - q[0]) + abs(c[1] - q[1]) < 9 for q, l, _ in labels):
                            labels.append((c, label, "door"))
        out, num = "", first
        title = m.get("label") or place_name(G.location(name))
        extra = tuple(tuple(e) for e in m["npcs"])
        for i, (box, part) in enumerate(parts):
            bx, by, bw, bh = box
            key = f"{name} {bx} {by} {bw} {bh} {m['time']} {extra}"
            cls = self.pic.sheet(ch["n"]).add(key, lambda: art.map_image(name, m["time"], extra).crop((bx * 16, by * 16, (bx + bw) * 16, (by + bh) * 16)))
            svg = ""
            for c, pts in [(c, pts) for c, pts in lines if any(inside(x, y, box) for x, y in pts)]:
                xy = " ".join(f"{(x - bx) * 16 + 8},{(y - by) * 16 + 10}" for x, y in straight(pts))
                svg += f'<polyline class="case" points="{xy}"/><polyline class="{c}" points="{xy}"/>'
            for pts, _ in shoves:
                if inside(*pts[0], box):
                    xy = " ".join(f"{(x - bx) * 16 + 8},{(y - by) * 16 + 8}" for x, y in straight(pts))
                    svg += f'<polyline class="case" points="{xy}"/><polyline class="shove" points="{xy}"/><path class="tip" d="{tip(pts, bx, by)}"/>'
            at = lambda x, y, dy=4: f"left:{((x - bx) * 16 + 8) / (bw * 16) * 100:.2f}%;top:{((y - by) * 16 + dy) / (bh * 16) * 100:.2f}%"
            pins = keys = ""
            for p in [p for p in m["pins"] if inside(p["x"], p["y"], box)]:
                pins += f'<b class="pin place" style="{at(p["x"], p["y"])}">{num}</b>'
                keys += f'<li><b class="pin place">{num}</b><div><strong>{caps(p["name"])}</strong>' + (f'<small>{caps(p["note"])}</small>' if p["note"] else "") + "</div></li>"
                num += 1
            for c in [c for c in keep if inside(c["x"], c["y"], box)]:
                kind = "later" if c["need"] else c["kind"]
                bitsy = [{"hidden": "Hidden", "berry": "Berry tree"}.get(c["kind"], ""), "" if not c["need"] else "Needs several HMs" if c["need"] == "HMs" else "Needs " + c["need"]]
                note = ". ".join(b for b in bitsy if b)
                pins += f'<b class="pin {kind}" style="{at(c["x"], c["y"])}">{num}</b>'
                keys += f'<li><b class="pin {kind}">{num}</b>{self.pic.item(c["item"])}<div><strong>{esc(G.item_name(c["item"]))}</strong>' + (f"<small>{note}</small>" if note else "") + "</div></li>"
                num += 1
            answer = ""
            for i2, (pts, ways) in enumerate(shoves, 1):
                if inside(*pts[0], box):
                    pins += f'<b class="pin rock" style="{at(*pts[0], 12)}">{i2}</b>'
                    answer += f'<li><b class="pin rock">{i2}</b><div><strong>Push the boulder {", ".join(f"{w} {n}" for w, n in ways)}</strong></div></li>'
            for i2, d in enumerate(m["do"], 1):
                i2 = d["n"] or i2
                if inside(d["x"], d["y"], box):
                    pins += f'<b class="pin do" style="{at(d["x"], d["y"], 12)}">{i2}</b>'
                    answer += f'<li><b class="pin do">{i2}</b><div><strong>{caps(d["name"])}</strong>' + (f'<small>{caps(d["note"])}</small>' if d["note"] else "") + "</div></li>"
            here = [g for g in glide if inside(g[0], g[1], box)]
            pins += "".join(f'<b class="glide" style="{at(x, y, 10)}">{ARROW[w]}</b>' for x, y, w in here)
            if here:
                answer += f'<li class="ice"><span>{" ".join(ARROW[w] for _, _, w in here)}</span><small>One arrow is one slide, in order from the start of the red line.</small></li>'
            if answer:
                answer = f'<div class="answer"><h5>{m.get("called", "Puzzle answer")}</h5><ol>{answer}</ol></div>'
            for (x, y), letter in doors.items():
                if inside(x, y, box):
                    pins += f'<b class="stairs" style="{at(x, y)}">{letter}</b>'
            for (x, y), label, side in labels:
                if inside(x, y, box):
                    arrow = {"up": "↑ ", "down": "↓ ", "left": "← ", "right": ""}.get(side, "") if side != "door" else ""
                    tail = " →" if side == "right" else ""
                    pins += f'<em class="way {side} {"end" if x - bx > bw * .7 else "start" if x - bx < bw * .3 else ""} {slug(label) if label in ("PC", "Mart", "Gym", "Store", "Shop") else ""}" style="{at(x, y, 8)}">{arrow}{esc(label)}{tail}</em>'
            head = " · ".join(x for x in (title, part + (": start here" if len(parts) > 1 and i == 0 and lines and "start here" not in title else "") if part else "") if x)
            out += (f'<figure class="map" style="--mw:{bw * 16}px"><figcaption>{esc(head)}</figcaption><div class="canvas"><div class="m {cls}" role="img" aria-label="Map: {esc(head)}"></div>'
                    f'<svg viewBox="0 0 {bw * 16} {bh * 16}" aria-hidden="true">{svg}</svg>{pins}</div>{answer}' + (f'<ol class="key">{keys}</ol>' if keys else "") + "</figure>")
        return out, num, len(parts), trainers

    def stones(self, ch, name):
        """A RUINS OF ALPH puzzle as two boards: the pieces keep their numbers from the first to the second."""
        nice = {"HO_OH": "HO-OH"}.get(name, name)
        boards, moves = art.stone_puzzle(name)
        out = ""
        for i, (board, words) in enumerate(zip(boards, ("How it starts", "Where each piece goes"))):
            cls = self.pic.sheet(ch["n"]).add(f"stones {name} {i}", lambda: board)
            pins = "".join(f'<b class="pin do" style="left:{(at[i][0] + .5) / 6 * 100:.2f}%;top:{(at[i][1] + .5) / 4 * 100:.2f}%">{n}</b>' for n, *at, _ in moves)
            out += f'<div><h6>{words}</h6><div class="canvas"><div class="m {cls}" role="img" aria-label="{nice.title()} puzzle: {words.lower()}"></div>{pins}</div></div>'
        turns = {}
        for n, _, _, turn in moves:
            turns.setdefault(turn, []).append(str(n))
        said = {"R": "Press R once", "L": "Press L once", "R R": "Press R twice", "": "No turn needed"}
        keys = "".join(f'<li>{"".join(f"<b class=\"pin do\">{n}</b>" for n in turns[t])}<strong>{w}</strong></li>' for t, w in said.items() if t in turns)
        return (f'<figure class="map stones"><figcaption>{caps(nice)} puzzle</figcaption><div class="boards">{out}</div>'
                f'<div class="answer"><h5>Puzzle answer</h5><p>Pick a piece up with A, turn it while you hold it, then put it down where its number is on the second picture.</p><ol class="turns">{keys}</ol></div></figure>')

    def trainer_list(self, trainers, where):
        if not trainers:
            return ""
        rows, levels = "", []
        for c in {c["trainer"]: c for c in trainers}.values():
            p = G.party(c["trainer"])
            fixed = c["trainer"].endswith("_HNS")
            levels += [m["lv"] for m in p["team"]] if fixed else []
            mons = "".join(f'<span>{self.pic.mon(m["sp"], m["name"], .6)}' + (f'<small>{m["lv"]}</small>' if fixed else "") + "</span>" for m in p["team"])
            rows += f'<li>{self.pic.person(p["pic"], "", .8)}<div><strong>{esc(p["cls"])} {esc(p["name"])}</strong><div class="team">{mons}</div></div></li>'
        n = rows.count("<li>")
        lv = f", Lv {min(levels)} to {max(levels)}" if levels and min(levels) < max(levels) else f", Lv {levels[0]}" if levels else ""
        return f'<details class="trainers"><summary>{n} trainer{"s" if n > 1 else ""} here{lv}</summary><ul>{rows}</ul></details>'

    # ------------------------------------------------------------ wild Pokémon
    def note_new(self, sp, name, how, ch, stop, where=None):
        n = G.dex_number().get(re.sub(r"_(ALOLA|GALAR|HISUI)$", "", sp))
        if n is None:
            raise ValueError("no such species: " + sp)
        if n in self.caught:
            return False
        self.caught[n] = dict(sp=sp, name=name, how=how, ch=ch["n"], stop=stop["name"], id=stop["id"], where=where or how if stop["name"] == "Evolve" else where or stop["name"].replace("Side trip: ", ""))
        return True

    def odds(self, e, time):
        v = e[time]
        return f'<span class="{time}"><i style="width:{v}%"></i><em>{v}%</em></span>' if v else f'<span class="{time} none"><em>no</em></span>'

    def tables(self, places, ch, stop):
        """The wild tables for these locations, and what's new in them."""
        cards, new = [], []  # [what lives there, [places], html after the title]
        for loc in places:
            if loc not in G.wild_index():
                continue
            if loc not in self.visited:
                self.visited.append(loc)
            done = self.shown.setdefault(loc, set())
            todo = [m for m in G.WILD if m in self.have and m not in done and G.wild(loc, m)]
            if not todo:
                continue
            done.update(todo)
            body = ""
            for method in todo:
                mons, fresh = G.wild(loc, method), set()
                for e in mons:
                    if self.note_new(e["sp"], e["name"], (method + " on " if method in WATER else "") and method or how(e), ch, stop):
                        fresh.add(e["dex"])
                        new.append((e["sp"], e["name"], method if method in WATER else how(e)))
                if method == "Grass/cave":
                    for e in mons:
                        lv = f'{e["lo"]}' if e["lo"] == e["hi"] else f'{e["lo"]}–{e["hi"]}'
                        body += (f'<li class="{"new" if e["dex"] in fresh else ""}">{self.pic.mon(e["sp"])}<div><strong>{esc(e["name"])}</strong>'
                                 f'<small>Lv {lv}</small></div><div class="odds">{self.odds(e, "day")}{self.odds(e, "night")}</div></li>')
                    body = f"<ul>{body}</ul>"
                else:
                    body += f'<div class="wet {slug(method)}"><h5>{self.prop(method)}{METHOD.get(method, method)}</h5><ul>' + "".join(
                        f'<li class="{"new" if e["dex"] in fresh else ""}">{self.pic.mon(e["sp"], "", .75)}<strong>{esc(e["name"])}</strong><small>{max(e["day"], e["night"])}%{" at night" if not e["day"] else ""}</small></li>' for e in mons) + "</ul></div>"
            sky = ""
            for w in G.weathers(loc):
                usual = {e["name"] for m in G.WILD for e in G.wild(loc, m)}
                extra = [e for e in G.wild(loc, "Grass/cave", w) if e["name"] not in usual][:6]
                if extra:
                    sky += f'<p class="sky"><b>{ {"rain days": "Rainy", "storm days": "Stormy", "fog days": "Foggy", "snow days": "Snowy"}[w]} days</b> ' + "".join(f'<span>{self.pic.mon(e["sp"], "", .6)}{esc(e["name"])}</span>' for e in extra) + "</p>"
            land = "Grass/cave" in todo
            head = '<span class="day">Day</span><span class="night">Night</span>' if land else ""
            same = [[(e["name"], e["day"], e["night"]) for e in G.wild(loc, m)] for m in todo]
            twin = next((c for c in cards if c[0] == same), None)
            if twin:  # floors of one cave often share a table
                twin[1].append(place_name(loc))
            else:
                cards.append((same, [place_name(loc)], land, f"{head}</h4>{body}{sky}"))
        out = ""
        for _, names, land, rest in cards:
            first = names[0].rsplit(" ", 1)[0]
            title = names[0] + "".join(", " + (n[len(first):].strip() if n.startswith(first + " ") else n) for n in names[1:])
            out += f'<section class="wild{"" if land else " wetonly"}"><h4>{esc(title)}{rest}</section>'
        return out, new

    def prop(self, method):
        """The thing you hit, so nobody mixes up HEADBUTT's trees and ROCK SMASH's rocks."""
        if method == "Headbutt":
            return self.pic.sprite("prop tree", lambda: art.drawn("Route30_hns").crop((448, 592, 480, 640)).convert("RGBA"), "", .9, "tree")
        if method == "Rock Smash":
            return self.pic.sprite("prop rock", lambda: art.person("OBJ_EVENT_GFX_BREAKABLE_ROCK_HNS"), "", 1.5)
        return ""

    def trip_back(self, what, ch, stop):
        """What a new rod or HM opens up on maps already visited."""
        got = ""
        if what in G.WILD:
            fresh = {}
            for loc in self.visited:
                self.shown.setdefault(loc, set()).add(what)
                for e in G.wild(loc, what):
                    if e["dex"] not in self.caught:
                        best = fresh.get(e["dex"])
                        if best is None or max(e["day"], e["night"]) > best[2]:
                            fresh[e["dex"]] = (e, loc, max(e["day"], e["night"]))
            for e, loc, pct in fresh.values():
                self.note_new(e["sp"], e["name"], f"{what}, {loc}", ch, stop, loc)
                got += f'<li>{self.pic.mon(e["sp"])}<strong>{esc(e["name"])}</strong><small>{esc(loc)}, {pct}%</small></li>'
            got = f'<ul class="mons">{got}</ul>' if got else ""
        found = []
        if what in CAPS:
            for (name, x, y), need in list(self.items.items()):
                if need == what:
                    self.items[name, x, y] = None
                    tok = next((c["item"] for c in mapinfo.contents(name, frozenset({t for e in mapinfo.exits(name) for t in e[3]}), self.caps()) if (c["x"], c["y"]) == (x, y)), None)
                    if tok:
                        found.append((name, tok))
        if found:
            got += '<ul class="goods">' + "".join(f'<li>{self.pic.item(t)}<div><strong>{esc(G.item_name(t))}</strong><small>{esc(G.location(n))}</small></div></li>' for n, t in found) + "</ul>"
        if not got:
            return ""
        return f'<aside class="back"><h4>{self.prop(what)}Worth a trip back: {esc(what)}</h4><p>Places you’ve already been have more to give now.</p>{got}</aside>'

    def oak(self, new, line=""):
        if not new:  # nothing to catch, but he may still have something to say
            return f'<aside class="oak"><header>{self.pic.person("professor_oak_frlg", "Professor Oak", 1.25)}<p><b>Professor Oak’s Challenge</b><span>{caps(line)}</span></p></header></aside>' if line else ""
        self.oaks += 1
        n = len(new)
        what = "One new Pokémon" if n == 1 else f"{n} new Pokémon"
        pick = OAK[self.oaks % len(OAK)]
        say = f"<span>{caps(line)}</span>" if line else pick.format(what if "! {" in pick else what[0].lower() + what[1:])
        mons = "".join(f'<li>{self.pic.mon(sp)}<strong>{esc(nm)}</strong><small>{caps(h)}</small></li>' for sp, nm, h in new)
        return f'<aside class="oak"><header>{self.pic.person("professor_oak_frlg", "Professor Oak", 1.25)}<p><b>Professor Oak’s Challenge</b>{say}</p></header><ul>{mons}</ul></aside>'

    # ------------------------------------------------------------ cards
    def spot(self, spec):
        token, why = bits(spec, 2)
        sp = "SPECIES_" + token
        types, _ = G.species_info()[sp]
        line, at = [f'<span>{self.pic.mon(sp, "", .75)}</span>'], sp
        for _ in range(2):
            nxt = sorted(((t, h) for t, h in G.evolutions().get(at, []) if t in G.species_info()), key=lambda e: 0 if e[1].startswith("Lv") else 2 if e[1].startswith("trade") else 1)
            if not nxt:
                break
            line.append(f'<i>{esc(evolves(nxt[0][1]))}</i><span>{self.pic.mon(nxt[0][0], G.W.nice(nxt[0][0]), .75)}</span>')
            at = nxt[0][0]
        evo = f'<div class="evo">{"".join(line)}</div>' if len(line) > 1 else ""
        return (f'<article class="spot {types[0].lower()}"><div class="big">{self.pic.mon(sp, "", 2)}</div><div><h4>{esc(G.W.nice(sp))}</h4><p class="tys">{"".join(chip(t) for t in types)}</p>'
                f"<p>{caps(why)}</p>{evo}</div></article>")

    def foes(self, team, scaled=False):
        out = ""
        for m in team:
            base = m["sp"]
            while base not in G.species_info():  # PIKACHU_STARTER is just PIKACHU here, TAUROS_PALDEA_COMBAT is TAUROS_PALDEA
                base = base.rsplit("_", 1)[0]
            types, _ = G.species_info()[base]
            weak = G.weak_to(base, m["ability"])
            held = f'<p class="held">{self.pic.item("ITEM_" + re.sub(r"[^A-Z0-9]+", "_", m["item"].upper().replace(chr(39), "").replace("É", "E")), 1)} {esc(m["item"].replace("Kings Rock", "King’s Rock"))}</p>' if m["item"] else ""
            out += (f'<li>{self.pic.mon(m["sp"], m["name"], 1.5)}<div><h5>{esc(m["name"])}<span>Lv {m["lv"]}</span></h5><p class="tys">{"".join(chip(t) for t in types)}</p>'
                    f'<p class="weak">Hit it with {"".join(chip(t, " ×4" if k > 3 else "") for t, k in weak) or "anything, it has no weakness"}</p>{held}'
                    + (f'<p class="moves">{" ".join(f"<span>{esc(x)}</span>" for x in m["moves"])}</p>' if m["moves"] else "") + "</div></li>")
        return out

    def boss(self, b, ch, stop):
        tokens, name, where = bits(b["head"], 3)
        tokens = tokens.split(",")
        ace = int(b["ace"][0]) if "ace" in b else None
        teams = [G.party(t, ace) for t in tokens]
        first = teams[0]
        gym = "badge" in b
        if len(teams) > 1 and "both" not in b:
            same = [m for m in first["team"] if all(any(x["sp"] == m["sp"] for x in t["team"]) for t in teams)]
            other = [[m for m in t["team"] if m["sp"] not in {s["sp"] for s in same}] for t in teams]
            foes = f'<ul class="foes">{self.foes(same)}</ul>'
            picks = ["CHIKORITA", "CYNDAQUIL", "TOTODILE"]
            label = [next((p for p in picks if p in t), "") for t in tokens]
            yours = {"CHIKORITA": "TOTODILE", "CYNDAQUIL": "CHIKORITA", "TOTODILE": "CYNDAQUIL", "": ""}
            foes += f'<h5 class="or">{"One more depends" if same else "It depends"} on your starter</h5><ul class="match">' + "".join(
                f'<li>{self.pic.mon("SPECIES_" + yours[l], "", .75) if l else ""}<small>if you have {yours[l].title()}</small><i>vs</i>' + "".join(f'{self.pic.mon(m["sp"], m["name"], 1)}<small>{esc(m["name"])} Lv {m["lv"]}</small>' for m in o) + "</li>" for l, o in zip(label, other)) + "</ul>"
        else:
            foes = "".join((f'<h5 class="or">{esc(t["name"])}</h5>' if len(teams) > 1 else "") + f'<ul class="foes">{self.foes(t["team"])}</ul>' for t in teams)
        body = "".join(f"<p>{caps(t)}</p>" for t in b.get("text", [])) + "".join(f'<p class="tip"><b>Tip</b> {caps(t)}</p>' for t in b.get("tip", []))
        allies = ""
        for u in b.get("use", []):
            sp, w, mv = bits(u, 3)
            allies += f'<li>{self.pic.mon("SPECIES_" + sp, "", 1.1)}<div><strong>{esc(G.W.nice("SPECIES_" + sp))}</strong><small>{caps(w)}</small><small>{caps(mv)}</small></div></li>'
        allies = f'<h4>Bring one of these</h4><ul class="allies">{allies}</ul>' if allies else ""
        prizes = ""
        for p in b.get("prize", []):
            it, note = bits(p, 2)
            prizes += f'<li>{self.pic.item(it, 1.5)}<div><strong>{esc(G.item_name(it))}</strong><small>{caps(note)}</small></div></li>'
        badge = ""
        if gym:
            left, nxt = bits(b["badge"][0], 2)
            n, bname = left.split(" ", 1)
            badge = f'<div class="prize">{self.pic.badge(int(n), 3) if int(n) <= 24 else ""}<div><h4>{esc(bname)}</h4>' + (f"<p>Level cap goes up to {nxt}</p>" if nxt else "") + "</div></div>"
        prize = badge + (f'<ul class="allies">{prizes}</ul>' if prizes else "")
        test = ""
        if "fight" in b:
            won, of = G.tested()[b["fight"][0]]
            test = f'<p class="tested"><b>{won} of {of}</b> test battles won at the level cap with an everyday team and no items</p>'
        pics = "".join(self.pic.person(t["pic"], "", 5 if gym else 2.5, "hero") for t in (teams[:1] if "both" not in b or len(teams) > 3 else teams))
        types = [t for m in first["team"] for t in G.species_info().get(m["sp"], ((), 0))[0]]
        kind = b.get("type", [max(set(types), key=types.count)])[0].lower()
        if gym:
            return (f'<section class="gym {kind}"><header><div class="who"><p>{esc(where)}</p><h3>{esc(name)}</h3><p class="types">{chip(kind.upper())}<span>Highest level {max(m["lv"] for m in first["team"])}</span></p></div>{pics}</header>'
                    f'<div class="inside"><div><h4>The team</h4>{foes}</div><div><h4>How to win</h4>{body}{allies}{prize}{test}</div></div></section>')
        return (f'<section class="boss {kind}"><header>{pics}<div><h4>{esc(name)}</h4><p>{esc(where)}</p></div></header><div class="inside"><div>{foes}</div><div>{body}{allies}{prize}{test}</div></div></section>')

    def face(self, key):
        """Who a side story is about (faces.py)."""
        pics = []
        for t in faces.who(key):
            if t.startswith("gfx:"):
                pics.append(self.pic.sprite("walk " + t, lambda: snug(art.person("OBJ_EVENT_GFX_" + t[4:])), "", 2))
            elif t.isupper():
                pics.append(self.pic.mon("SPECIES_" + t, "", .8 if len(faces.who(key)) > 1 else 1))
            elif art.trainer_file(t):
                pics.append(self.pic.person(t))
        return f'<div class="face{" pair" if len(pics) > 1 else ""}" aria-hidden="true">{"".join(pics[:2])}</div>'

    def quest(self, spec):
        key, text = bits(spec, 2)
        e = G.journal()[key]
        when = "".join(f"<span>{caps(w)}</span>" for w in G.journal_when(e))
        return f'<li>{self.face(key)}<div><strong>{caps(e["title"])}</strong>{f"<p class=when>{when}</p>" if when else ""}<p>{caps(text or e["rumor"])}</p></div></li>'

    # ------------------------------------------------------------ a stop, a chapter
    def stop(self, ch, s):
        steps = shots = bosses = extras = maps = quests = spots = back = ""
        new, line, count, num, places, trainers, panels = [], "", 0, 1, [], [], []
        items, i = s["items"], 0
        nowild = [v for k, v in items if k == "nowild"]
        for k, v in items:
            if k == "map":
                panels.append(parse_map(v))
            elif k in ("pin", "do"):
                m = re.match(r"(-?\d+),(-?\d+) (.*)", v)
                name, note = bits(m.group(3), 2)
                own = re.match(r"(\d+)\. ", name)
                panels[-1][k + "s" if k == "pin" else k].append(dict(x=int(m.group(1)), y=int(m.group(2)), n=own and int(own.group(1)), name=name[own.end():] if own else name, note=note))
            elif k == "npc":
                gfx, xy, *face = v.split()
                panels[-1]["npcs"].append((gfx, *map(int, xy.split(",")), face[0] if face else "DOWN"))
            elif k == "herds":
                panels[-1]["npcs"] += art.herds(panels[-1]["map"], v)
        have = [v for k, v in items if k == "have"]
        for k, v in items:
            if k == "-":
                steps += f"<li>{caps(v)}</li>"
            elif k in ("tip", "note"):
                extras += f'<p class="{k}"><b>{"Tip" if k == "tip" else "Note"}</b> {caps(v)}</p>'
            elif k == "oak":
                line = v
            elif k == "shot":
                spec, cap = bits(v, 2)
                pic = self.pic.shot(ch["n"], spec.split()[0], cap)
                shots += f'<figure class="snap">{pic}<figcaption>{caps(cap)}</figcaption></figure>' if pic else ""
            elif k == "wild":
                places.append(v)
            elif k == "quest":
                quests += self.quest(v)
            elif k == "spot":
                spots += self.spot(v)
        first_map = next((i for i, (k, _) in enumerate(items) if k == "map"), 0)
        early = [v for i, (k, v) in enumerate(items) if k == "have" and i < first_map]
        self.have.update(early)
        for m in panels:
            self.at.setdefault(m["map"].split("+")[0], (ch["n"], s["id"]))
            f, num, n, t = self.map_figures(ch, m, num)
            maps += f
            count += n
            trainers += t
            places.append(G.location(m["map"]))
        for name in [n.strip() for k, v in items if k == "stones" for n in v.split(",")]:
            maps += self.stones(ch, name)
            count += 1
        for h in have:  # a "have" under the maps is something you get at the end of the stop
            self.have.add(h)
        tables, new = ("", []) if "" in nowild else self.tables(dict.fromkeys(p for p in places if p not in nowild), ch, s)
        for k, v in items:
            if k == "catch":
                sp, text = bits(v, 2)
                for one in sp.split(","):
                    token = "SPECIES_" + one.strip()
                    if self.note_new(token, G.W.nice(token, one.split("_")[0]), text, ch, s):
                        new.append((token, G.W.nice(token), text))
        for h in have:
            back += self.trip_back(h, ch, s)
        for k, v in items:
            if k == "boss":
                bosses += self.boss(v, ch, s)
        out = f'<section class="stop" id="{s["id"]}"><h3>{esc(s["name"])}</h3>'
        if steps or shots:
            out += f'<div class="lead{" two" if shots else ""}"><div>' + (f'<ol class="steps">{steps}</ol>' if steps else "") + f"{extras}</div>" + (f'<div class="snaps">{shots}</div>' if shots else "") + "</div>"
        else:
            out += extras
        if maps:
            out += f'<div class="maps n{min(count, 3)}">{maps}</div>' + self.trainer_list(trainers, s["name"])
        out += spots
        blurb = self.oak(new, line)
        if tables or blurb:
            many = tables.count("<section") > 1
            out += f'<div class="catch{" many" if many else ""}"><div class="tables">{tables}</div>{blurb}</div>' if tables else f'<div class="catch">{blurb}</div>'
        out += back + bosses
        if quests:
            out += f'<section class="stories"><h4>Side stories</h4><ul>{quests}</ul></section>'
        return out + "</section>"

    def evolve(self, ch):
        """What everything caught so far can evolve into (or hatch) by this chapter's level cap."""
        cap = int(ch["cap"]) if ch.get("cap") else 100
        end = {"name": "Evolve", "id": f"c{ch['n']:02d}-oak"}
        again = True
        while again:
            again = False
            for c in list(self.caught.values()):
                for target, text in G.evolutions().get(c["sp"], []):
                    m = re.match(r"Lv (\d+)", text)
                    ok = m and int(m.group(1)) <= cap or text.startswith("use ") and text[4:].split(" (")[0] in self.have or "friendship" in text and "friendship" in self.have or text in self.have
                    if ok and target in G.dex_number() and self.note_new(target, G.W.nice(target), f"{c['name']}, {evolves(text)}", ch, end):
                        again = True
        if "Day Care" in self.have:
            for r in G.rows():
                if r["method"] == "Breed":
                    parent = r["location"][6:].replace(" (Day-Care)", "")
                    if any(c["name"] == parent for c in self.caught.values()):
                        self.note_new(G.token_of(r), r["name"], f"Egg from {parent}", ch, end)

    def checklist(self, ch):
        mine = [(n, c) for n, c in self.caught.items() if c["ch"] == ch["n"]]
        if not mine:
            return ""
        first = ch["n"] == 1  # only one of the three starters can be picked this early
        cells = "".join(f'<li><label><input type="checkbox" data-n="{n}"{" data-one" if first and n in (152, 155, 158) else ""}><span>{self.pic.mon(c["sp"])}<strong>{esc(c["name"])}</strong><small>{caps(c["where"])}</small></span></label></li>' for n, c in mine)
        total = len(mine) - (2 if first else 0)
        return (f'<section class="challenge" id="c{ch["n"]:02d}-oak"><header>{self.pic.person("professor_oak_frlg", "Professor Oak", 2.2)}<div><h3>Professor Oak’s Challenge</h3><p>{caps(ch.get("challenge", "Can you fill this page before you turn it?"))}</p>'
                f'<p class="count"><b data-got>0</b> of {total} in this chapter</p></div></header><ul>{cells}</ul><p class="fine">Tap a Pokémon when you’ve caught it. '
                f'{"You get one starter now, so " + str(total) + " is a full page. " if first else ""}{len(self.caught)} can be in your Pokédex by the end of this chapter.</p></section>')

    def chapter(self, ch):
        body = "".join(self.stop(ch, s) for s in ch["stops"])
        self.evolve(ch)
        check = self.checklist(ch)
        n = ch["n"]
        nav = "".join(f'<a href="#{s["id"]}">{esc(s["name"])}</a>' for s in ch["stops"]) + f'<a href="#c{n:02d}-oak">Oak’s list</a>'
        mine = sum(c["ch"] == n for c in self.caught.values()) - (2 if n == 1 else 0)
        facts = (f'<li><b>{ch["cap"]}</b>level to reach</li>' if ch.get("cap") else "") + (f"<li><b>{mine}</b>new Pokémon</li>" if mine else "") + (f'<li><b>{ch["badges"]}</b>{"Badge" if ch["badges"] == "1" else "Badges"}</li>' if ch.get("badges", "0") != "0" else "")
        hero = self.pic.shot(n, ch["hero"].split()[0], ch["title"]) if ch.get("hero") else ""
        return (f'<main class="chapter {ch["region"].lower()}" id="c{n:02d}"><header class="opener">{hero}<div><p>Chapter {n}</p><h2>{esc(ch["title"].replace(chr(39), "’"))}</h2><p>{esc(ch["places"])}</p></div></header>'
                f'<ul class="facts">{facts}</ul><div class="tabs">{nav}</div><p class="intro">{caps(ch["intro"])}</p>{LEGEND}{body}{check}'
                f'<nav class="turn">{f"<a href=#c{n - 1:02d}>← Chapter {n - 1}</a>" if n > 1 else "<span></span>"}<a href="#contents">Contents</a>{f"<a href=#c{n + 1:02d}>Chapter {n + 1} →</a>" if n < self.last else "<a href=#pokedex>Pokédex →</a>"}</nav></main>')

    def pokedex(self):
        """Every Pokémon in the game with the best place to get it. Returns (html, ones no chapter mentions)."""
        best, missing, cells = {}, [], ""
        for r in G.rows():
            best.setdefault(r["dex"], []).append(r)
        for n in sorted(set(range(1, 494)) | set(self.caught)):  # the one past 493 is SYLVEON
            rows = [r for r in best.get(n, []) if r["method"] not in ("Unobtainable",)]
            rows = [r for r in rows if "No source" not in r["location"]]
            c = self.caught.get(n)
            if not rows and not c:
                continue
            if c:
                link, how_ = f'#{c["id"]}', f'Ch. {c["ch"]}: {c["where"]}'
            else:
                r = rows[0]
                link, how_ = "", f'{r["location"]} ({r["method"]})'
                missing.append(f'{r["name"]}: ' + " / ".join(sorted({f'{x["location"]} [{x["method"]} {x.get("cond") or ""} {x.get("time") or ""}]' for x in rows})[:3]))
            sp = G.species_tokens()[n]
            name = G.W.nice(sp)
            cells += f'<li><label><input type="checkbox" data-n="{n}"><span>{self.pic.mon(sp, "", .75)}<strong>{esc(name)}</strong><em>{n:03d}</em></span></label>' + (f'<a href="{link}">{caps(how_)}</a>' if link else f"<small>{caps(how_)}</small>") + "</li>"
        total = cells.count("<li>")
        return (f'<main class="chapter dex" id="pokedex"><header class="opener plain"><div><p>Reference</p><h2>The full Pokédex</h2><p>All {total} Pokémon in the game, and where each one is first caught</p></div></header>'
                f'<section class="challenge"><header>{self.pic.person("professor_oak_frlg", "", 2.2)}<div><h3>Professor Oak’s Challenge</h3><p class="count"><b data-got>0</b> of {total}</p></div></header><ul>{cells}</ul></section>'
                '<nav class="turn"><span></span><a href="#contents">Contents</a><a href="#items">Items →</a></nav></main>'), missing


    # ------------------------------------------------------------ the item dex
    def page_of(self, m):
        """(chapter, stop id) where the book is on this map, or in the town a building belongs to."""
        if m in self.at:
            return self.at[m]
        towns = {k.split("_")[0]: v for k, v in reversed(self.at.items())}
        return next((towns[w] for w in m.split("_") if w in towns), None)

    def places(self, maps, most=5):
        """Links to the first few of these maps, in the book's order."""
        spots = {}
        for m in maps:
            spots.setdefault(items.place(m), self.page_of(m))
        spots = sorted(spots.items(), key=lambda e: (e[1] or (99, ""))[0])
        keep = most if len(spots) > most + 1 else len(spots)
        out = ", ".join(f'<a href="#{at[1]}">{esc(name)}</a>' if at else esc(name) for name, at in spots[:keep])
        return out + (f" and {len(spots) - keep} more places" if len(spots) > keep else "")

    def itemdex(self):
        """Every item the player can get, by kind: what it does, what it costs and where it is."""
        groups = {}
        for token in items.sources():
            groups.setdefault(items.group(token), []).append(token)
        body, tabs = "", ""
        for name, key in items.GROUPS:
            rows = ""
            for token in sorted(groups[key], key=lambda t: (items.table()[t]["num"], "") if key == "TM_HM" else (0, items.title(t))):
                where, kinds = "", {}
                for kind, m, words in items.sources()[token]:
                    kinds.setdefault(kind, []).append((m, words))
                sold = "Mart" in kinds or "Shop" in kinds
                for kind, spots in kinds.items():
                    if kind == "Shop" and "Mart" in kinds:
                        continue
                    maps = [m for m, _ in spots if m]
                    said = [self.places(maps)] if maps else []
                    said += [caps(w) for m, w in spots if not m]
                    where += f"<li><b>{kind}</b> {', '.join(said)}</li>"
                cost = items.price(token)
                tag = f"<em>Costs {cost:,}</em>" if sold and cost else f"<em>Sells for {cost // items.SELL:,}</em>" if key == "SELL" and cost else ""
                rows += (f'<li id="i-{slug(token[5:])}"><div class="pic">{self.pic.item(token, 1.5)}</div><div><h5>{esc(items.title(token), quote=False)}{tag}</h5>'
                         f'<p>{caps(items.table()[token]["does"])}</p><ul class="from">{where}</ul></div></li>')
            body += f'<section class="shelf" id="items-{slug(name)}"><h3>{name}</h3><ul class="goodsdex">{rows}</ul></section>'
            tabs += f'<a href="#items-{slug(name)}">{name}</a>'
        n = body.count('id="i-')
        return (f'<main class="chapter itemdex" id="items"><header class="opener plain"><div><p>Reference</p><h2>The item dex</h2><p>All {n} items you can get, what they do and where they are</p></div></header>'
                f'<div class="tabs">{tabs}</div><label class="find">Find an item<input type="search" placeholder="Leftovers, TM24, Moon Stone" autocomplete="off"></label><p class="none" hidden>No item by that name.</p>{body}'
                '<nav class="turn"><a href="#pokedex">← Pokédex</a><a href="#contents">Contents</a><span></span></nav></main>')


def how(e):
    if e["day"] and not e["night"]:
        return f'By day, {e["day"]}%'
    if e["night"] and not e["day"]:
        return f'At night, {e["night"]}%'
    return f'{max(e["day"], e["night"])}%'


def evolves(text):
    """'level up (knowing Rollout)' the way a person says it."""
    for a, b in ((r"level up \(knowing (.+)\)", r"once it knows \1"), (r"level up \(high friendship, not night\)", "very happy, by day"), (r"level up \(high friendship, night\)", "very happy, at night"),
                 (r"level up \(high friendship\)", "very happy"), (r"level up \(in (?:map )*(.+)\)", r"level up in \1"), (r"level up \(with Remoraid in party\)", "with a Remoraid along"), (r"level up \(high Beauty\)", "high Beauty")):
        text = re.sub(a, b, text)
    return text


LEGEND = ('<p class="legend"><span><i class="r1"></i>Your route</span><span><i class="r2"></i>Side trip</span><span><b class="pin item"></b>Item</span><span><b class="pin hidden"></b>Hidden</span>'
          '<span><b class="pin berry"></b>Berries</span><span><b class="pin later"></b>For later</span><span><b class="pin place"></b>Place</span></p>')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("out")
    ap.add_argument("--shots", required=True)
    ap.add_argument("--worlds", help="folder with johto.png, kanto.png, hoenn.png (worlds.py)")
    ap.add_argument("--upto", type=int, default=99)
    a = ap.parse_args()
    os.makedirs(os.path.join(a.out, "img"), exist_ok=True)
    for f in os.listdir(os.path.join(a.out, "img")):
        os.remove(os.path.join(a.out, "img", f))
    pic = Pictures(a.shots)
    book = Book(pic)
    folder = os.path.join(HERE, "chapters")
    chapters = [parse(os.path.join(folder, f)) for f in sorted(os.listdir(folder)) if f.endswith(".guide")]
    chapters = [c for c in chapters if c["n"] <= a.upto]
    book.last = chapters[-1]["n"]
    pages = ""
    for ch in chapters:
        try:
            pages += book.chapter(ch)
        except Exception as e:
            raise RuntimeError(f"chapter {ch['n']}: {e}") from e
    dex, missing = book.pokedex()
    import front
    home, regions = front.page(pic, chapters, a.worlds)
    page = open(os.path.join(HERE, "page.html"), encoding="utf-8").read().replace("{{HOME}}", home).replace("{{PAGES}}", pages + dex + book.itemdex())
    page = re.sub(r"fetch(?:&#x27;|'|’)D\b", "fetch’d", page)
    css = open(os.path.join(HERE, "style.css"), encoding="utf-8").read() + "\n"
    for sheet in [pic.sprites] + list(pic.maps.values()) + regions:
        css += sheet.write(os.path.join(a.out, "img"))
    open(os.path.join(a.out, "index.html"), "w", encoding="utf-8").write(page)
    open(os.path.join(a.out, "style.css"), "w", encoding="utf-8").write(css)
    print(f"{len(chapters)} chapters, {len(book.caught)} Pokémon placed, {len(missing)} left for the Pokédex pages only")
    if missing:
        open(os.path.join(a.out, "..", "guide-missing.txt"), "w").write("\n".join(missing))
    print("\n".join(book.warn))
    if pic.missing:
        print("screenshots still to take:", " ".join(sorted(pic.missing)))


if __name__ == "__main__":
    main()
