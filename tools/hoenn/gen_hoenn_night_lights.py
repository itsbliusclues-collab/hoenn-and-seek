#!/usr/bin/env python3
"""HS2 (Dec 23): Hoenn's windows and street lamps glow at night, as Johto's and Kanto's do.

    gen_hoenn_night_lights.py          write the tilesets' files
    gen_hoenn_night_lights.py --list   also say what each step touched

How a light works in this engine (HnS's own Johto and Kanto lights, src/palette.c
TimeMixPalettes): a colour whose number is in a palette's .pla file gets its high
bit set, and at night that colour is mixed half and half with a warm yellow
(248, 224, 120) instead of being tinted dark blue. By day it's an ordinary colour.
Johto marks its window glass this way, two or three blues per building. A lamp
post also has a halo, an OBJ_EVENT_GFX_SMALL_LIGHT_HNS object in map.json.

So a window can glow only if nothing else is drawn in the same colour of the same
palette. In Emerald's tilesets that's often not so: POKéMON CENTER doors shared
theirs with lakes, Rustboro's windows with its paving. data/hoenn/night_lights.json
says, per tileset, how to pull them apart. No step may change how anything looks
by day, and the tool stops if one would. In the order they run:

  palettes   {"12": {"copy": 11, "set": {"15": [r,g,b]}, "night": {"8": [r,g,b]}}}
             "copy" fills an unused palette with another one's colours
             ("general:1" is the primary tileset's), "set" fills unused colours.
             "night" is for windows that are dark by day: at night the palette
             fades to a second one with these colours, and the glow goes on top.
             The engine keeps the second one 9 slots further on, (n + 9) % 16,
             and needs the palette's bit in the tileset's .swapPalettes
             (src/data/tilesets/headers.h, by hand: Hoenn layouts count from 6).
  recolor    redraws colour a of these tiles as colour b (the same colour by day).
             "boxes" [x0,y0,x1,y1] limits it to parts of the tile.
  repaint    draws these tiles with another palette (the same colours by day), in
             every block of the tileset, or of every tileset that uses gTileset_General
             ("everywhere"). "except" names blocks that keep the old one: DEVON's
             window tile is also a bit of the fence behind the GYM.
  overlay    for blocks whose palette has no room: moves the block's picture to its
             bottom layer and draws only the glass on top, as a new tile
             ("new_tile": a blank one, or "blank" for the first one free).
  lights     the glowing colours: writes the .pla files.

Apart from the tilesets, "lamps" lists the lamp posts that get a halo:

  {"map": "RustboroCity", "blocks": [530, 531], "type": "LIGHT_TYPE_HOENN_LAMP"}
             puts a light object on every one of these blocks (a post's head) in the
             map's layout, after the map's other objects, so nobody's number changes.

Every step does nothing when it's already done, so a re-run gives the same files.
"""
import glob, json, os, re, struct, sys
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
P = lambda *a: os.path.join(ROOT, *a)
VERBOSE = "--list" in sys.argv
NUM_PRIMARY = 512  # tiles and blocks in gTileset_General, as Emerald's layouts count


class Tileset:
    """A tileset's tiles, blocks and palettes, loaded from and saved to data/tilesets/."""

    def __init__(self, name):
        self.name = name
        self.primary = name == "general"
        self.base = 0 if self.primary else NUM_PRIMARY
        self.dir = P("data/tilesets", "primary" if self.primary else "secondary", name)
        self.img = Image.open(os.path.join(self.dir, "tiles.png"))
        self.px = self.img.load()
        self.count = self.img.width * self.img.height // 64
        d = open(os.path.join(self.dir, "metatiles.bin"), "rb").read()
        self.blocks = list(struct.unpack("<%dH" % (len(d) // 2), d))
        self.old = (self.img.tobytes(), list(self.blocks))
        self.pals = {}

    def pal_path(self, n, ext="pal"):
        return os.path.join(self.dir, "palettes", "%02d.%s" % (n, ext))

    def pal(self, n):
        if n not in self.pals:
            lines = open(self.pal_path(n)).read().split("\n")[3:19]
            self.pals[n] = [tuple(int(v) for v in l.split()[:3]) for l in lines]
        return self.pals[n]

    def spot(self, tile):
        t = tile - self.base
        assert 0 <= t < self.count, (self.name, tile, "not one of this tileset's tiles")
        w = self.img.width // 8
        return t % w * 8, t // w * 8

    def tile(self, tile):
        x0, y0 = self.spot(tile)
        return [[self.px[x0 + x, y0 + y] for x in range(8)] for y in range(8)]

    def put(self, tile, rows):
        x0, y0 = self.spot(tile)
        for y in range(8):
            for x in range(8):
                self.px[x0 + x, y0 + y] = rows[y][x]

    def save(self):
        if self.img.tobytes() != self.old[0]:
            self.img.save(os.path.join(self.dir, "tiles.png"), bits=4)
        if self.blocks != self.old[1]:
            open(os.path.join(self.dir, "metatiles.bin"), "wb").write(struct.pack("<%dH" % len(self.blocks), *self.blocks))


def write_if_new(path, text):
    """Palettes are checked out with CRLF or LF, depending on the machine: compare the content only."""
    if os.path.exists(path) and open(path).read() == text:
        return
    open(path, "w", newline="\r\n" if path.endswith(".pal") else "\n").write(text)


def gba(c):
    return tuple(v >> 3 for v in c)


class Job:
    def __init__(self, spec):
        self.sets = {n: Tileset(n) for n in spec}
        self.general = self.sets["general"]

    def pal(self, ts, n):
        """Palette n as a Hoenn map with this tileset shows it: 0-5 are the primary's."""
        return (self.general if n < 6 else ts).pal(n)

    def tile(self, ts, tile):
        return (self.general if tile < NUM_PRIMARY else ts).tile(tile)

    def same_by_day(self, ts, what, pal_a, a, pal_b, b):
        ca, cb = self.pal(ts, pal_a)[a], self.pal(ts, pal_b)[b]
        assert gba(ca) == gba(cb), f"{ts.name}: {what}: colour {a} of palette {pal_a} {ca} isn't colour {b} of palette {pal_b} {cb}"

    def palettes(self, ts, spec):
        for n, p in spec.items():
            n = int(n)
            cols = list(ts.pal(n))
            if "copy" in p:
                src = str(p["copy"])
                own, k = (self.general, int(src.split(":")[1])) if ":" in src else (ts, int(src))
                cols = list(own.pal(k))
            for i, c in p.get("set", {}).items():
                cols[int(i)] = tuple(c)
            self.save_pal(ts, n, cols)
            if "night" in p:
                night = list(cols)
                for i, c in p["night"].items():
                    night[int(i)] = tuple(c)
                self.save_pal(ts, (n + 9) % 16, night)
                self.check_swap_bit(ts, n)

    @staticmethod
    def save_pal(ts, n, cols):
        ts.pals[n] = cols
        write_if_new(ts.pal_path(n), "JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in cols))

    @staticmethod
    def check_swap_bit(ts, n):
        """The night palette shows only with its bit in headers.h, which is written by hand."""
        name = "gTileset_" + "".join(w.capitalize() for w in ts.name.split("_"))
        text = open(P("src/data/tilesets/headers.h")).read()
        body = re.search(r"const struct Tileset %s =\s*\{(.*?)\n\};" % name, text, re.S).group(1)
        m = re.search(r"\.swapPalettes = ([^,]+),", body)
        assert m and eval(m.group(1)) >> (n - 6) & 1, f"{name} in src/data/tilesets/headers.h needs 1 << {n - 6} in .swapPalettes"

    def recolor(self, ts, r):
        for t in r["tiles"]:
            rows = ts.tile(t)
            boxes = r.get("boxes", [[0, 0, 7, 7]])
            hits = 0
            for a, b in r["colors"].items():
                a = int(a)
                for y in range(8):
                    for x in range(8):
                        if rows[y][x] == a and any(x0 <= x <= x1 and y0 <= y <= y1 for x0, y0, x1, y1 in boxes):
                            rows[y][x] = b
                            hits += 1
            if hits:
                for a, b in r["colors"].items():
                    # "pal" is the tile's palette now; a later repaint may move it to one with the same colours.
                    pals = {e >> 12 for e in ts.blocks if e & 0x3FF == t}
                    assert pals == {r["pal"]}, (ts.name, r["what"], t, "is drawn with palettes", pals)
                    self.same_by_day(ts, r["what"], r["pal"], int(a), r["final_pal"], b)
                ts.put(t, rows)
            if VERBOSE:
                print(f"  {ts.name}: {r['what']}: tile {t}, {hits} pixels")

    def repaint(self, ts, r):
        for u in (self.sets.values() if r.get("everywhere") else [ts]):
            n = 0
            for i, e in enumerate(u.blocks):
                if e >> 12 != r["from"] or e & 0x3FF not in r["tiles"] or u.base + i // 8 in r.get("except", ()):
                    continue
                for c in {c for row in self.tile(u, e & 0x3FF) for c in row} - {0}:
                    if c not in r["skip"].get(e & 0x3FF, ()):
                        self.same_by_day(u, r["what"], r["from"], c, r["to"], c)
                u.blocks[i] = e & 0x0FFF | r["to"] << 12
                n += 1
            if VERBOSE:
                print(f"  {u.name}: {r['what']}: {n} blocks' tiles from palette {r['from']} to {r['to']}")

    def overlay(self, ts, o):
        glass = [[o["colors"].get(str(c), 0) for c in row] for row in self.tile(ts, o["tile"])]
        for a, b in o["colors"].items():
            self.same_by_day(ts, o["what"], o["pal"], int(a), o["new_pal"], b)
        new = o["new_tile"]
        if new == "blank":
            used = {e & 0x3FF for e in ts.blocks}
            made = [t for t in range(ts.base, ts.base + ts.count) if ts.tile(t) == glass]
            free = [t for t in range(ts.base, ts.base + ts.count) if t not in used and not any(map(any, ts.tile(t)))]
            new = (made + free)[0]
        assert ts.tile(new) in (glass, [[0] * 8] * 8), (ts.name, new, "isn't blank")
        ts.put(new, glass)
        for owner, blocks in o["metatiles"].items():
            u = self.sets[owner]
            for m in blocks:
                e = (m - u.base) * 8
                for i in range(4):
                    low, top = u.blocks[e + i], u.blocks[e + 4 + i]
                    if top & 0x3FF == o["tile"] and top >> 12 == o["pal"]:
                        low = top  # the picture hides the layer below it entirely, so it can take its place
                        assert all(map(all, self.tile(u, o["tile"]))), (owner, m, "the picture has holes")
                    if low & 0x3FF == o["tile"] and low >> 12 == o["pal"]:
                        assert low == top or top & 0x3FF == new or not any(map(any, self.tile(u, top & 0x3FF))), (owner, m, "has something on its top layer")
                        u.blocks[e + i], u.blocks[e + 4 + i] = low, low & 0x0C00 | o["new_pal"] << 12 | new
            if VERBOSE:
                print(f"  {owner}: {o['what']}: blocks {blocks}, glass in tile {new}")

    @staticmethod
    def lights(ts, spec):
        for path in glob.glob(os.path.join(ts.dir, "palettes", "*.pla")):
            if str(int(os.path.basename(path)[:2])) not in spec:
                os.remove(path)
        for n, cols in spec.items():
            write_if_new(ts.pal_path(int(n), "pla"), "# Color indices to set high bit (data/hoenn/night_lights.json)\n" + "".join("%d\n" % c for c in sorted(cols)))


LAMP_GFX = "OBJ_EVENT_GFX_SMALL_LIGHT_HNS"


def place_lamps(lamp):
    """One light object per lamp head in the layout. Returns how many the map has."""
    path = P("data/maps", lamp["map"], "map.json")
    m = json.load(open(path))
    layout = next(l for l in json.load(open(P("data/layouts/layouts.json")))["layouts"] if l.get("id") == m["layout"])
    d = open(P(layout["blockdata_filepath"]), "rb").read()
    blocks = struct.unpack("<%dH" % (len(d) // 2), d)
    spots = [(i % layout["width"], i // layout["width"]) for i, b in enumerate(blocks) if b & 0x3FF in lamp["blocks"]]
    assert spots, f"{lamp['map']}: no lamp heads {lamp['blocks']} in its layout"
    # The number, not the name, as in every other map: mapjson writes it into a u16 field.
    kind = re.search(r"#define %s\s+(\d+)" % lamp["type"], open(P("include/constants/event_objects.h")).read()).group(1)
    objects = m["object_events"]
    have = [(o["x"], o["y"], o["trainer_sight_or_berry_tree_id"]) for o in objects if o["graphics_id"] == LAMP_GFX]
    if have != [(x, y, kind) for x, y in spots]:
        m["object_events"] = [o for o in objects if o["graphics_id"] != LAMP_GFX] + [{
            "graphics_id": LAMP_GFX, "x": x, "y": y, "elevation": 0,
            "movement_type": "MOVEMENT_TYPE_NONE", "movement_range_x": 0, "movement_range_y": 0,
            "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": kind,
            "script": "NULL", "flag": "0"} for x, y in spots]
        with open(path, "w") as f:
            json.dump(m, f, indent=2, ensure_ascii=False)
            f.write("\n")
    return len(spots)


def main():
    data = json.load(open(P("data/hoenn/night_lights.json")))
    spec = data["tilesets"]
    job = Job(spec)
    for name, s in spec.items():
        job.palettes(job.sets[name], s.get("palettes", {}))
    for name, s in spec.items():
        ts = job.sets[name]
        moved = {(t, r["from"]): r["to"] for r in s.get("repaint", []) for t in r["tiles"]}
        redrawn = {}
        for r in s.get("recolor", []):
            for t in r["tiles"]:
                r["final_pal"] = moved.get((t, r["pal"]), r["pal"])
                redrawn.setdefault(t, set()).update(r["colors"].values())
            job.recolor(ts, r)
        for r in s.get("repaint", []):
            r["skip"] = redrawn  # colours recolor made, checked there against the new palette
            job.repaint(ts, r)
        for o in s.get("overlay", []):
            job.overlay(ts, o)
        job.lights(ts, s.get("lights", {}))
    for ts in job.sets.values():
        ts.save()
    lamps = sum(place_lamps(l) for l in data["lamps"])
    print(f"night lights: {len(spec)} tilesets, {sum(len(c) for s in spec.values() for c in s.get('lights', {}).values())} glowing colours, {lamps} lamp posts")


if __name__ == "__main__":
    main()
