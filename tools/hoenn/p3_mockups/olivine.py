import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from styles import *; from sheet import *
OUTNAME = 'p3-olivine-harbor.png'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'hoenn-docs', '2.3-mockups', 'p3', OUTNAME)
# Built Dec 23 (2.3 P3 step 2) from the mockups Bryan and Aidan approved on Dec 4: same purposes,
# sizes and furniture, with what P4's cleanup taught (hoenn-docs/2.3-doorless-buildings.md): whole
# pieces only, tall furniture against the wall, stairs against the right wall, a whole door mat.
# The coordinates of people and signs are in data/hoenn/buildings.json; move both together.
PET = (90, 170, 90); ITEM = (150, 110, 40)
def P(r, x, y, *rows):
    """Johto_Building furniture (whole pieces, row by row), on whatever the room has there."""
    r.stamp(x, y, 'PH', rows)
def B(r, x, y, *rows):
    """Lighthouse equipment in a harbor room (harbor.py's copies)."""
    r.stamp(x, y, 'HB', [[lh(m) for m in row] for row in rows])
def npc(r, x, y, t, c=(220, 60, 60)): r.mark(x, y, t, c)
RACK = [[760, 761, 762], [768, 769, 770]]
RADIO = [[797, 798, 799], [805, 806, 807]]           # gauges, radar, telephone
BOARD = [[885, 886, 887]]
COUNTER = [[619, 620, 621]]
PLANT = [[87], [95]]
TABLE = [[16, 17], [24, 25]]
KITCHEN = [[48, 49, 50], [56, 57, 58]]
BOOKS = [[43, 44], [51, 52], [59, 60]]
PICTURE = [[240, 241], [248, 249]]
def crates(r, x, y, w, h):
    for j in range(h): P(r, x, y + j, [153 + (i + j) % 2 for i in range(w)])

# 1 Harbor office -------------------------------------------------
a = port_room2(10, 12, windows=(5,), door=5); up_stairs(a, 7, 2)
B(a, 1, 1, *BOARD)
P(a, 1, 5, [619, 620, 620, 621])
for x, y in ((1, 7), (2, 7), (1, 9), (2, 9)): a.add(x, y, ('HB', port(646), 't'))
crates(a, 8, 6, 1, 2); P(a, 8, 9, *PLANT)
npc(a, 3, 4, "clerk"); npc(a, 7, 7, "sailor"); npc(a, 3, 8, "gentleman")
b = port_room2(10, 10, windows=(4, 5)); down_stairs(b, 6, 3)
B(b, 1, 2, *RADIO); B(b, 1, 6, *RACK); P(b, 5, 6, *TABLE); B(b, 8, 8, [796])
npc(b, 2, 4, "radio op"); npc(b, 7, 7, "hint")
B1 = building('OlivineCity_hns', (1, 10, 4, 6), "1  Harbor office", "Industrial (port building's concrete + red wall). 1F counter, schedule board, waiting stools. 2F radio room with the lighthouse's radio and radar sets.",
              [("1F", a), ("2F radio room", b)])

# 2 Sailor's family home ------------------------------------------
a = lh_room2(10, 12, windows=(4,), door=4, stairs='up')
P(a, 1, 2, *KITCHEN); P(a, 3, 1, [96]); a.stamp(2, 6, 'LH', LH_RUG_TABLE, 'f'); P(a, 8, 8, *PLANT)
npc(a, 2, 4, "mom"); npc(a, 7, 5, "kid")
b = lh_room2(10, 10, windows=(1, 4), stairs='down')
b.stamp(1, 3, 'LH', LH_BED, 'f'); b.stamp(4, 3, 'LH', LH_BED, 'f'); P(b, 1, 7, *PLANT)
P(b, 4, 7, *TABLE)
npc(b, 3, 6, "kid"); npc(b, 7, 7, "Wingull", PET)
B2 = building('OlivineCity_hns', (5, 10, 4, 6), "2  Sailor's family home", "Home (lighthouse's brick floor, purple walls, arched windows). 1F kitchen + family table. 2F kids' beds, Wingull pet.",
              [("1F", a), ("2F bedroom", b)])

# 3 Retired captain ------------------------------------------------
a = lh_room2(10, 12, windows=(4,), door=4, stairs='up')
P(a, 1, 1, *BOOKS); a.stamp(2, 6, 'LH', LH_RUG_TABLE, 'f'); P(a, 8, 8, *PLANT); P(a, 1, 8, *PLANT)
npc(a, 4, 5, "captain"); npc(a, 8, 7, "wife")
b = lh_room2(10, 10, windows=(1,), stairs='down')
b.stamp(1, 3, 'LH', LH_BED, 'f'); P(b, 3, 1, *PICTURE)
b.stamp(5, 2, 'LH', [[797], [805]]); P(b, 1, 7, *PLANT); P(b, 4, 7, *TABLE)
npc(b, 5, 4, "ship's gauges", ITEM)
B3 = building('OlivineCity_hns', (9, 10, 4, 6), "3  Retired captain", "Home. 1F study: bookshelves, chart table, the captain rates your Pokemon. 2F bedroom with his old ship's gauges.",
              [("1F", a), ("2F bedroom", b)])

# 4 Fishing tackle shop --------------------------------------------
a = port_room2(10, 12, windows=(3, 5), door=5); up_stairs(a, 7, 2)
crates(a, 1, 3, 2, 1); P(a, 1, 5, [619, 620, 620, 621])
B(a, 1, 7, *RACK); B(a, 6, 7, *RACK); P(a, 8, 9, *PLANT)
npc(a, 3, 4, "clerk"); npc(a, 4, 9, "fisherman"); npc(a, 8, 5, "Magikarp", PET)
b = port_room2(10, 10, windows=(2, 4)); down_stairs(b, 6, 3)
crates(b, 1, 3, 4, 2); B(b, 1, 7, *RACK); B(b, 5, 7, *RACK)
npc(b, 4, 6, "stock boy")
B4 = building('OlivineCity_hns', (26, 10, 4, 6), "4  Fishing tackle shop", "Industrial. 1F shop counter (small mart: Net/Dive/Lure Balls) and metal racks. 2F stock room with crates.",
              [("1F", a), ("2F stock room", b)])

# 5 Shipwright's workshop ------------------------------------------
a = port_room2(10, 12, windows=(4, 5), door=5); up_stairs(a, 7, 2)
B(a, 1, 2, *RACK); crates(a, 2, 6, 4, 2); B(a, 1, 10, [796]); crates(a, 8, 9, 1, 2)
npc(a, 3, 8, "shipwright"); npc(a, 7, 8, "worker"); npc(a, 6, 6, "engineer")
b = port_room2(10, 10, windows=(4,)); down_stairs(b, 6, 3)
B(b, 1, 1, *BOARD); P(b, 2, 5, *TABLE); B(b, 1, 8, [796]); P(b, 8, 7, *PLANT)
npc(b, 4, 6, "foreman")
B5 = building('OlivineCity_hns', (30, 10, 4, 6), "5  Shipwright's workshop", "Industrial. 1F open floor: tool rack, crates of fittings, workers talk lighthouse + Amphy. 2F drafting office.",
              [("1F", a), ("2F office", b)])

# 6 Lighthouse keeper's family -------------------------------------
a = lh_room2(10, 12, windows=(4,), door=4, stairs='up')
P(a, 1, 2, *KITCHEN); a.stamp(2, 6, 'LH', LH_RUG_TABLE, 'f'); a.stamp(1, 9, 'LH', [[788]]); P(a, 8, 8, *PLANT)
npc(a, 5, 5, "keeper"); npc(a, 2, 4, "wife: daily item", ITEM); npc(a, 8, 6, "Mareep", PET)
b = lh_room2(10, 10, windows=(1, 4), stairs='down')
b.stamp(1, 3, 'LH', LH_BED, 'f'); b.stamp(4, 3, 'LH', LH_BED, 'f'); P(b, 1, 7, *PLANT); P(b, 4, 7, *TABLE)
npc(b, 3, 6, "daughter")
B6 = building('OlivineCity_hns', (34, 10, 4, 6), "6  Lighthouse keeper's family", "Home. 1F family room with a lighthouse statue; Jasmine/Amphy lines + daily item. 2F bedroom.",
              [("1F", a), ("2F bedroom", b)])

sheet = column([B1, B2, B3, B4, B5, B6], header=("Olivine City: six harbor buildings (2.3 P3, batch 1)",
    "Outside 4 x 6 tiles each (3-row roof + window band = tall) -> 1F 10 x 12 + 2F 10 x 10. Size rule: ~2.5 interior tiles per outside tile.\nTall buildings (6+ rows) get stairs and a 2F. Red tags = NPCs, blue = stairs. Tiles are the game's own (port, lighthouse, house furniture)."))
sheet.save(OUT); print(sheet.size)
