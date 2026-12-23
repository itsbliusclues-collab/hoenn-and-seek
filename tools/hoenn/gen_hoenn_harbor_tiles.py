#!/usr/bin/env python3
"""Hoenn & Seek 2.3 P3: OlivineHarbor_Hoenn, the tileset of OLIVINE's harbor rooms.

The harbor office, the tackle shop and the shipwright's workshop are the port building's red
wall and concrete floor, fitted out with the lighthouse's radio sets and racks. A map has one
secondary tileset, so this copies the pieces listed in tools/hoenn/p3_mockups/harbor.py out of
PortIndoor_Hns and Lighthouse_Hns into one new secondary on the Johto_Building_Hns primary
(which has the rest of the furniture: counters, crates, plants, stairs):

  - tiles the lighthouse borrows from Johto_Building stay the primary's; every other tile is
    copied, once;
  - the port was drawn on Johto_General, whose palettes aren't here, so each palette a piece
    uses gets a secondary slot (PALETTES);
  - where a wall piece's two layers can be one, they are: a staircase stacked on it by
    gen_hoenn_interiors.py takes the top layer, and would leave a hole otherwise;
  - lighthouse pieces stand on the port's floor;
  - every metatile is drawn under people (layer type COVERED): someone standing right below the
    wall keeps their head. The mat keeps its exit behaviour, everything else has none.

BLANKS empty metatiles follow: gen_hoenn_interiors.py builds its stacked cells in them, so run
it after this one (regen_all.sh does). Writes data/tilesets/secondary/olivine_harbor_hoenn/ and
src/data/tilesets/hoenn_harbor.h (included by src/tilesets.c).
"""
import os, struct, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools", "hoenn", "p3_mockups"))
from PIL import Image  # noqa: E402
import harbor  # noqa: E402
from room import pair  # noqa: E402  (changes to ROOT)

SYM = "OlivineHarbor_Hoenn"
DIR = "data/tilesets/secondary/olivine_harbor_hoenn"
HEADER = "src/data/tilesets/hoenn_harbor.h"
PRIMARY_TILES = 640
BLANKS = 128
# (source pair, its palette) -> our palette. 0-6 are the primary's.
PALETTES = {('LH', 7): 7, ('PORT', 8): 8, ('PORT', 9): 9, ('PORT', 3): 10, ('PORT', 11): 11}
COVERED = 1 << 12
MB_SOUTH_ARROW_WARP = 0x65
MAT = ('LH', 841)
EMPTY = tuple((0,) * 8 for _ in range(8))


class Tiles:
    """Our tiles, each kept once. Tile 0 is empty, as in every tileset."""
    def __init__(self):
        self.list, self.index = [EMPTY], {EMPTY: 0}

    def add(self, pixels):
        if pixels not in self.index:
            self.index[pixels] = len(self.list)
            self.list.append(pixels)
        return self.index[pixels]


def pixels_of(p, entry):
    """A tilemap entry's 8x8 pixels, flips applied."""
    t = p.tiles[entry & 0x3FF]
    if entry & 0x800:
        t = t[::-1]
    return tuple(tuple(r[::-1] if entry & 0x400 else r) for r in t)


def convert(tiles, key, entry):
    """An entry of a source tileset as an entry of ours."""
    tile, pal = entry & 0x3FF, entry >> 12
    if key == 'LH' and tile < PRIMARY_TILES:
        return entry                                # Johto_Building's own: same primary here
    px = pixels_of(pair(key), entry)
    if px == EMPTY:
        return 0
    if (key, pal) not in PALETTES:
        sys.exit("harbor tiles: a piece uses %s's palette %d; give it a slot in PALETTES" % (key, pal))
    return (PRIMARY_TILES + tiles.add(px)) | PALETTES[key, pal] << 12


def flatten(p, bottom, top):
    """(bottom, top) with the two merged into the bottom one if one tile can hold both: the
    result is pixels and a palette, or None if it can't."""
    b, t = pixels_of(p, bottom), pixels_of(p, top)
    if t == EMPTY:
        return b, bottom >> 12
    if all(c for row in t for c in row):
        return t, top >> 12
    if bottom >> 12 == top >> 12:
        return tuple(tuple(tc or bc for bc, tc in zip(br, tr)) for br, tr in zip(b, t)), top >> 12
    return None


def main():
    tiles = Tiles()
    metatiles, attrs = [], []
    port = pair('PORT')
    entries = lambda key, m: list(pair(key).sm[(m - 640) * 8:(m - 640) * 8 + 8])
    floor = [convert(tiles, 'PORT', e) for e in entries('PORT', 641)[:4]]
    for key, m in harbor.PIECES:
        e = entries(key, m)
        if key == 'LH':
            out = floor + [convert(tiles, key, x) for x in e[4:]]
        else:
            out = [0] * 8
            for i in range(4):
                flat = flatten(port, e[i], e[4 + i])
                if flat:
                    px, pal = flat
                    out[i] = (PRIMARY_TILES + tiles.add(px)) | PALETTES[key, pal] << 12
                else:
                    out[i], out[4 + i] = convert(tiles, key, e[i]), convert(tiles, key, e[4 + i])
        metatiles += out
        attrs.append(COVERED | (MB_SOUTH_ARROW_WARP if (key, m) == MAT else 0))
    metatiles += [0] * 8 * BLANKS
    attrs += [0] * BLANKS

    os.makedirs(os.path.join(DIR, "palettes"), exist_ok=True)
    # The tiles, 16 to a row, as grey indices (the colours are the palettes').
    rows = (len(tiles.list) + 15) // 16
    im = Image.new("P", (128, rows * 8))
    im.putpalette([c for i in range(16) for c in (i * 17,) * 3])
    im.putdata([tiles.list[(y // 8) * 16 + x // 8][y % 8][x % 8] if (y // 8) * 16 + x // 8 < len(tiles.list) else 0
                for y in range(rows * 8) for x in range(128)])
    im.save(os.path.join(DIR, "tiles.png"), bits=4)
    for name, vals in (("metatiles.bin", metatiles), ("metatile_attributes.bin", attrs)):
        open(os.path.join(DIR, name), "wb").write(struct.pack("<%dH" % len(vals), *vals))
    ours = {slot: pair(key).pals[pal] for (key, pal), slot in PALETTES.items()}
    for i in range(16):
        colours = ours.get(i, [(0, 0, 0)] * 16)
        with open(os.path.join(DIR, "palettes", "%02d.pal" % i), "w", newline="") as fh:
            fh.write("\r\n".join(["JASC-PAL", "0100", "16"] + ["%d %d %d" % c for c in colours]) + "\r\n")

    pals = "\n".join('    INCBIN_U16("%s/palettes/%02d.gbapal"),' % (DIR, i) for i in range(16))
    open(HEADER, "w").write(f"""// Generated by tools/hoenn/gen_hoenn_harbor_tiles.py. Do not edit.
// OLIVINE's harbor rooms (2.3 P3): the port building's walls with the lighthouse's equipment.
#if IS_HNS
const u32 gTilesetTiles_{SYM}[] = INCBIN_U32("{DIR}/tiles.4bpp.fastSmol");
const u16 gTilesetPalettes_{SYM}[][16] =
{{
{pals}
}};
const u16 gMetatiles_{SYM}[] = INCBIN_U16("{DIR}/metatiles.bin");
const u16 gMetatileAttributes_{SYM}[] = INCBIN_U16("{DIR}/metatile_attributes.bin");
const struct Tileset gTileset_{SYM} =
{{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_{SYM},
    .palettes = gTilesetPalettes_{SYM},
    .metatiles = gMetatiles_{SYM},
    .metatileAttributes = gMetatileAttributes_{SYM},
    .callback = NULL,
}};
#endif // IS_HNS
""")
    print("%s: %d pieces, %d tiles, %d blank metatiles" % (SYM, len(harbor.PIECES), len(tiles.list), BLANKS))


if __name__ == "__main__":
    main()
