"""The statues of MOSSDEEP's GYM and one TRICK HOUSE room: where they stand after some switches.

They stand on colored arrows. Stepping on a floor switch moves every statue on that color's arrows
one tile the way its arrow points, and turns it a quarter to the left (src/rotating_tile_puzzle.c).
A map line in a chapter says "pressed Purple, Green, Green" to show the room after those switches.
"""
import struct

import art

FIRST = {"MossdeepCity_Gym": 0x250, "Route110_TrickHousePuzzle7": 0x298}  # the first color's arrow pointing right
COLORS = {"MossdeepCity_Gym": ["Yellow", "Blue", "Green", "Purple", "Red"], "Route110_TrickHousePuzzle7": ["Yellow", "Blue", "Green", "Purple", "Red"]}
ARROWS = [(1, 0), (0, 1), (-1, 0), (0, -1)]
LEFT = {"RIGHT": "UP", "DOWN": "RIGHT", "LEFT": "DOWN", "UP": "LEFT"}


def press(name, data, color):
    """Moves the statues in a map's data, as stepping on that color's switch does."""
    lay = art.layout(data["layout"])
    w = lay["width"]
    raw = open(art.P(lay["blockdata_filepath"]), "rb").read()
    row = FIRST[name] + COLORS[name].index(color) * 8
    for o in data["object_events"]:
        arrow = (struct.unpack_from("<H", raw, (o["y"] * w + o["x"]) * 2)[0] & 0x3FF) - row
        if 0 <= arrow < 4:
            o["x"] += ARROWS[arrow][0]
            o["y"] += ARROWS[arrow][1]
            way = o["movement_type"].rsplit("_", 1)[-1]
            o["movement_type"] = "MOVEMENT_TYPE_FACE_" + LEFT.get(way, way)
