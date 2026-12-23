"""The pieces of OLIVINE's harbor rooms (2.3 P3), and their numbers in OlivineHarbor_Hoenn.

The approved mockups put the lighthouse's radio sets, racks and bins in a room made of the port
building's red wall and concrete. Those pieces live in two secondary tilesets (and the port's
sits on another primary), and a map can only have one, so tools/hoenn/gen_hoenn_harbor_tiles.py
copies the ones listed here into a tileset of our own. A piece's number there is its place in
PIECES, so add new ones at the end.
"""
FIRST = 640                         # a secondary tileset's first metatile
PIECES = (
    [('PORT', m) for m in (641, 642, 646, 707, 708, 709, 710, 711, 715, 716, 717, 718, 725, 726, 727)]
    + [('LH', m) for m in (760, 761, 762, 768, 769, 770,        # rack: top row, bottom row
                           797, 798, 799, 805, 806, 807,        # radio and radar sets, two rows
                           796, 885, 886, 887,                  # bin; board with papers
                           840, 841, 842)]                      # door mat
)
NUMBER = {piece: FIRST + i for i, piece in enumerate(PIECES)}


def port(m):
    return NUMBER['PORT', m]


def lh(m):
    return None if m is None else NUMBER['LH', m]
