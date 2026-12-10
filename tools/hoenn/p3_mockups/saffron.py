import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from styles import *; from sheet import *
OUTNAME = 'p3-kanto-saffron.png'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'hoenn-docs', '2.3-mockups', 'p3', OUTNAME)
def P(r, x, y, *ids): [r.add(x+i, y, ('PH', m, 't')) for i, m in enumerate(ids) if m is not None]
def S(r, x, y, key, rows, mode='f'): r.stamp(x, y, key, rows, mode)
def npc(r, x, y, t, c=(220,60,60)): r.mark(x, y, t, c)
PET = (90,170,90); ITEM = (150,110,40); STAIR = (60,140,220)
DESK = [[866, 867, 855], [874, 875, 822], [829, 827, 828]]
PLANT = [[845], [853]]
def up(r, x): up_stairs(r, x)
def dn(r, x): down_stairs(r, x)
def pics(r, *xs): [S(r, x, 0, 'SILPH', [[861], [869]]) for x in xs]

# P4 cleanup (Dec 6): silph_room2 (the Silph Co. lobby's own frame and furniture, whole), HnS's
# staircases (room.py), and hl_room (HnS's house pieces) with a different look per hut.
# Kanto review (Dec 10, Aidan: "the feng shui is off"): the yellow blocks are refurnished from
# HnS's two real Silph Co. rooms (the SILPH CO. lobby and the POWER PLANT's office, same
# tileset): computers are the office's wall terminals (they stand against the back wall, not on
# the floor), lab desks are its 4x3 / 3x3 desks with blueprints and papers, the reception is the
# lobby's own counter corner with its stools and PC. Every 1F staircase stands against the right
# wall, as in HnS's own houses, and every 2F staircase too (its mat against the wall).
TERMINAL = [[891, 892], [899, 900]]                      # wall terminal, on the wall face + base rows
LAB_DESK4 = [[888, 889, 889, 890], [919, 697, 806, 807], [896, 897, 897, 898]]   # clipboard, notes, blueprint
LAB_DESK3 = [[888, 889, 889, 890], [814, 815, 904, 905], [896, 897, 897, 898]]   # blueprint + notes desk
GREY_TABLE = [[877, 878, 879], [803, 804, 805], [885, 886, 887]]   # the office's meeting table (3 rows)
STOOL = 842                                             # its yellow stools
ROUND_STOOL = 786                                       # the lobby's round orange stool
ORANGE_SOFA = [[1020, 1021, 1022], [808, 809, 810]]   # its back on the wall face, the seat on the base row
RECEPTION = [                                           # the lobby's reception corner (top left), x 0-7
    [None, None, None, None, None, None, 876],
    [None, None, None, None, None, 786, 876],
    [None, None, None, None, None, 786, 884],
    [872, 873, 873, 873, 873, 873, 883],
    [880, 881, 881, 881, 881, 881, 882],
    [None, 827, 827, 827, 827, 827, 827, 828]]
def terminals(r, *xs): [S(r, x, 1, 'SILPH', TERMINAL) for x in xs]

# Yellow blocks: 3 window rows, 6 rows tall -> 2 floors, Silph Co. look
a = silph_room2(10, 12, door=5, wall_items=[(6, 'picture')]); up(a, 8)
terminals(a, 1, 3)
S(a, 1, 5, "SILPH", LAB_DESK4); S(a, 6, 5, "SILPH", LAB_DESK3)
S(a, 0, 8, 'SILPH', [[846], [854]])
npc(a, 2, 8, "scientist"); npc(a, 7, 8, "scientist"); npc(a, 2, 3, "hint")
b = silph_room2(10, 10, wall_items=[(5, 'picture')]); dn(b, 7)
terminals(b, 1, 3); S(b, 2, 5, 'SILPH', SILPH_GLASS)
npc(b, 3, 4, "Porygon", PET); npc(b, 2, 7, "engineer")
Y1 = building('SaffronCity_hns', (12, 25, 4, 6), "Saffron 1  Silph Co. R&D annex (yellow block, left)", "Three window rows, 6 rows tall -> 2 floors. Silph Co. tiles. 1F lab desks and wall terminals; 2F the Porygon test room. Talks about the Silph Scope and the Master Ball.", [("1F", a), ("2F lab", b)])

a = silph_room2(12, 12, door=6, wall_items=[(2, 'picture'), (4, 'bigpicture'), (7, 'picture')]); up(a, 10)
for x in (2, 6):
    S(a, x, 5, 'SILPH', GREY_TABLE); S(a, x, 8, 'SILPH', [[STOOL, None, STOOL]])
npc(a, 5, 3, "teacher"); npc(a, 3, 8, "pupil"); npc(a, 7, 8, "pupil")
b = silph_room2(12, 10, wall_items=[(2, 'plant'), (4, 'bigpicture'), (7, 'plant')]); dn(b, 9)
for x, y in ((3, 4), (7, 4), (3, 7), (7, 7), (5, 3)): S(b, x, y, 'SILPH', [[ROUND_STOOL]])
npc(b, 5, 4, "medium"); npc(b, 5, 6, "Abra", PET); npc(b, 2, 7, "hint")
Y2 = building('SaffronCity_hns', (16, 25, 5, 6), "Saffron 2  Psychic school (yellow block, middle)", "Sabrina's junior class. 1F classroom: the office's tables with stools; 2F a meditation room, cushions round an Abra that teleports between visits.", [("1F", a), ("2F", b)])

a = silph_room2(12, 12, door=6, wall_items=[(8, 'picture')]); up(a, 10)
S(a, 0, 2, 'SILPH', RECEPTION)
S(a, 1, 8, 'SILPH', SILPH_SOFA)
# Kanto review 2 (Aidan): the parcel crates behind the counter looked odd (a stray stack on the
# floor); the clerk's side has the office's wall terminals instead, as in the annex.
terminals(a, 1, 3)
npc(a, 5, 4, "station clerk"); npc(a, 9, 6, "commuter")
b = silph_room2(12, 10, wall_items=[(2, 'picture')]); dn(b, 9)
# Kanto review 2 (Aidan: "looks cut off"): the kitchen was only the middle row of HnS's kitchen.
# Now the whole piece as in Akala's house: the fridge (3 tall) and the counter's top and front.
P(b, 1, 1, 45); P(b, 1, 2, 53, 48, 49, 50); P(b, 1, 3, 61, 56, 57, 58)
S(b, 5, 1, 'SILPH', ORANGE_SOFA)
S(b, 2, 5, 'SILPH', GREY_TABLE); S(b, 2, 8, 'SILPH', [[STOOL, None, STOOL]])
npc(b, 5, 6, "engineer's wife")
Y3 = building('SaffronCity_hns', (22, 25, 5, 6), "Saffron 3  Magnet Train staff building (yellow block, right)", "1F parcel office for the Magnet Train: the lobby's reception counter, a bench, parcels; 2F a train engineer's flat (kitchen, table, sofa). Times for the train, a Pass hint.", [("1F", a), ("2F flat", b)])

# Green huts: Saffron's existing house look
# Kanto review (Dec 10): the doll shelf was only the middle row of Elm's lab bookcase, twice, standing
# in the middle of the floor. Now two whole bookcases (top, shelves, base) on the back wall.
a = hl_room(10, 12, door=4, wall_items=[(0, 'shelf'), (2, 'window'), (4, 'picture')], table=(2, 3))
S(a, 6, 0, 'HL', [[107, 108, 107, 108], [115, 116, 115, 116], [643, 644, 643, 644]], 't')
npc(a, 8, 7, "doll collector"); npc(a, 1, 1, "doll shelf", ITEM)
G1 = building('SaffronCity_hns', (12, 34, 4, 5), "Saffron 4  Doll collector (by the POKéMON CENTER)", "4 x 5 outside -> 10 x 12. Copycat's rival collector; wants a doll you can win elsewhere.", [("1F", a)])
a = hl_room(10, 10, door=4, style='wood', wall_items=[(0, 'cabinet'), (1, 'picture'), (4, 'window'), (7, 'shelf'), (9, 'desk')], table=(2, 3))
npc(a, 3, 7, "old karateka"); npc(a, 8, 6, "Machop", PET)
G2 = building('SaffronCity_hns', (21, 35, 4, 4), "Saffron 5  Retired dojo master (by the POKéMON CENTER)", "The dojo's old master, who lost to Sabrina's gym long ago. Fighting-type stories.", [("1F", a)])
a = hl_room(10, 10, door=4, wall_items=[(0, 'shelf'), (2, 'window'), (4, 'clock'), (5, 'picture'), (7, 'drawers')], table=(2, 3))
npc(a, 3, 7, "Silph worker"); npc(a, 7, 7, "kid")
G3 = building('SaffronCity_hns', (13, 41, 4, 4), "Saffron 6  Silph worker's family (south row, left)", "Remembers the Rocket takeover of Silph Co.; a hint NPC.", [("1F", a)])
a = hl_room(10, 10, door=4, style='wood', wall_items=[(0, 'shelf'), (2, 'cabinet'), (3, 'window'), (6, 'picture'), (8, 'fridge'), (9, 'desk')], table=(2, 3))
npc(a, 3, 7, "psychic girl"); npc(a, 8, 6, "Natu", PET)
G4 = building('SaffronCity_hns', (17, 41, 4, 4), "Saffron 7  Psychic girl's family (south row, middle)", "She 'guesses' what's in your party (reads your lead Pokémon).", [("1F", a)])
a = hl_room(10, 10, door=4, wall_items=[(0, 'shelf'), (2, 'fridge'), (3, 'picture'), (5, 'window'), (7, 'drawers')], table=(2, 3))
npc(a, 3, 7, "news reporter"); npc(a, 7, 7, "hint")
G5 = building('SaffronCity_hns', (21, 41, 4, 4), "Saffron 8  Reporter's house (south row, right)", "A Radio Tower reporter working in Kanto; talks about news from Johto and Hoenn.", [("1F", a)])

column([Y1, Y2, Y3, G1, G2, G3, G4, G5], header=("Saffron (2.3 P3 mockup, batch 3b)",
    "The survey's Saffron group is 8 buildings: 3 tall yellow blocks (Silph Co. look, 2 floors each) and 5 green huts (Saffron's own house look). Same size rule; purposes are my picks.")).save(OUT)
print(Image.open(OUT).size)
