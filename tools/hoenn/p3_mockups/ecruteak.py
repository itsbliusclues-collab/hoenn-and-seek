import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from styles import *; from sheet import *
OUTNAME = 'p3-ecruteak-cianwood.png'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'hoenn-docs', '2.3-mockups', 'p3', OUTNAME)
def P(r, x, y, *ids, k='TH'): [r.add(x+i, y, (k, m, 't')) for i, m in enumerate(ids) if m is not None]
def T(r, x, y, *ids): [r.set(x+i, y, ('TH', m, 'f')) for i, m in enumerate(ids) if m is not None]
def npc(r, x, y, t, c=(220,60,60)): r.mark(x, y, t, c)
PET = (90,170,90); ITEM = (150,110,40); STAIR = (60,140,220)
LOWTABLE = [[804, 805], [802, 803]]
def up(r, x, k='TH'): r.stamp(x, 0, k, [[235,236],[243,244],[251,252]]); r.mark(x, 3, "to 2F", STAIR)
def dn(r, x): r.stamp(x, 1, 'PH', [[218,219,220],[226,227,228]], 'f'); r.mark(x+1, 3, "to 1F", STAIR)

# A dance teacher (2.0 part 9; this room replaced its plain house on Dec 23) ----------
# The hideout's frame like B-D. Bare boards to dance on at the left, paper screens behind, a
# tatami corner with cushions for whoever is waiting. MORTY (his weekend chain) stands between the
# two students, FANTINA (TUESDAY and THURSDAY evenings) by the back wall: data/hoenn/buildings.json.
a = th_room2(10, 10, door=5, wall='screens')
tatami2(a, 5, 4, 4, 3, cushions=[(1, 1), (2, 1)])
a.stamp(1, 6, 'TH', LOWTABLE, 't'); T(a, 1, 3, 778); T(a, 8, 3, 778)
npc(a, 2, 4, "student"); npc(a, 4, 4, "student"); npc(a, 3, 6, "teacher")
npc(a, 7, 7, "Eevee", PET); npc(a, 8, 5, "Umbreon", PET)
A = building('EcruteakCity_hns', (56, 22, 4, 4), "A  Kimono dance teacher's house (rebuild)", "A dance room: bare wood floor to dance on, a tatami corner for students waiting, bonsai, Eevee pets.",
             [("1F practice room", a)])

# P4 cleanup (Dec 6): B-D use th_room2 (HnS's Kimono hideout frame: pillars, bases, a whole door
# mat) and HnS's own staircases (room.py). Low tables sit in the middle of their tatami with a
# cushion on each side, so nothing overlaps.
def tea_mat(r, x, y):
    """A 6 x 4 tatami with a low table in the middle and two cushions each side."""
    tatami2(r, x, y, 6, 4, cushions=[(1, 1), (1, 2), (4, 1), (4, 2)])
    r.stamp(x + 2, y + 1, 'TH', LOWTABLE, 't')

# B big house, two-tier roof -> tea house with family upstairs -------------
a = th_room2(15, 10, door=7)
tea_mat(a, 1, 4); tea_mat(a, 8, 4); up_stairs(a, 12)
T(a, 1, 3, 778)                                            # bonsai by the left wall
# Dec 15 (Aidan): the guests kneel on cushions at the tables (cushions are walkable, as in HnS's
# theater).
npc(a, 7, 4, "tea master"); npc(a, 2, 5, "guest"); npc(a, 12, 6, "hint")
b = th_room2(15, 8, door=7); b.void(6, 7); b.void(7, 7); b.void(8, 7)  # 2F: no door
for x in (6, 7, 8): b.set(x, 7, ('TH', 0, 'f')); b.set(x, 6, ('TH', 729, 'f'))
down_stairs(b, 11)
tatami2(b, 2, 3, 6, 3, cushions=[(1, 1), (4, 1)]); b.stamp(4, 3, 'TH', LOWTABLE, 't')
# Dec 15: HnS's whole bookcase (NewBarkTown_PlayersHouse_2F's, three rows on the wall) replaces
# the bottom row of another one that stood alone on the floor; grandma kneels at the table.
npc(b, 6, 4, "grandma"); T(b, 8, 3, 778)
for y, row in enumerate(((221, 222), (229, 230), (237, 238))): P(b, 9, y, *row)
B = building('EcruteakCity_hns', (18, 29, 6, 5), "B  Tea house (new door)", "Biggest house, two-tier roof = 2 floors. 1F two tatami tea rooms with low tables; 2F the owner's family room (a low table and cushions; the bed was the lighthouse's tile and was dropped when the room was built).",
             [("1F tea room", a), ("2F family room", b)])

# C calligraphy school ------------------------------------------------------
SCROLLS = (2, 4, 7, 9)
a = th_room2(12, 10, door=6, wall='scrolls', scrolls=SCROLLS)
# Dec 15 (Aidan): pupils kneel on a cushion behind each desk, facing the sensei. Two cushions per
# desk; the back row has no middle desk, so the way in from the door stays open.
for x, y in ((2, 3), (5, 3), (8, 3), (2, 6), (8, 6)):
    a.stamp(x, y, 'TH', LOWTABLE, 't')
    for i in (0, 1): a.set(x + i, y + 2, ('TH', 959, 'f'))
npc(a, 3, 5, "pupil"); npc(a, 6, 5, "pupil"); npc(a, 8, 8, "pupil")
npc(a, 6, 2, "sensei"); T(a, 1, 2, 778); T(a, 10, 2, 778)
C = building('EcruteakCity_hns', (27, 29, 5, 4), "C  Calligraphy school (new door)", "Low writing desks in rows facing the sensei, scrolls on the wall. Pupils write Pokemon names; one hints at Unown in the Ruins of Alph.",
             [("1F", a)])

# D lantern maker -------------------------------------------------------------
a = th_room2(12, 10, door=6)
# Dec 15 (Aidan: "people are scattered randomly"): a work mat in the middle, the maker and his
# apprentice kneeling on either side of the work table; finished lanterns (whole, two tiles tall:
# they were only their top half) on display along the left wall, where the customer looks at them.
for x in (1, 3): T(a, x, 3, 759); T(a, x, 4, 760)
tatami2(a, 5, 3, 5, 4, cushions=[(0, 1), (4, 1)]); a.stamp(6, 3, 'TH', LOWTABLE, 't')
T(a, 10, 3, 778)
npc(a, 5, 4, "lantern maker"); npc(a, 9, 4, "apprentice"); npc(a, 2, 6, "hint")
D = building('EcruteakCity_hns', (46, 44, 5, 4), "D  Lantern maker (new door)", "Workshop for the lanterns of the evening dance festival (P6): lanterns on the back shelf, a work table, tatami corner for finished stock.",
             [("1F", a)])

# E thatched hut ------------------------------------------------------------
# P4 cleanup (Dec 6): barn_room2 (Azalea's barn house frame); the stove stands against the wall.
a = barn_room2(20, 8, door=16)
P(a, 11, 2, 48, 49, 50, k='PH'); P(a, 7, 4, 24, 25, k='PH'); P(a, 7, 5, 84, 85, k='PH')
npc(a, 9, 4, "old woodsman"); npc(a, 13, 5, "Hoothoot", PET); P(a, 18, 2, 87, k='PH')
E = building('EcruteakCity_hns', (2, 52, 8, 3), "E  Woodsman's hut (fake door -> real)", "The hut by the trees: an earth mound 8 x 3 outside, so one long, low room with no stairs. Hay, a stove, a table; he knows the Burned Tower from before the fire.",
             [("1F", a)])

# F Cianwood cliff house -------------------------------------------------------
# P4 cleanup (Dec 6): HnS's own house pieces, whole; 10 x 10 like Cianwood's other houses.
a = hl_room(10, 10, door=4, wall_items=[(0, 'shelf'), (2, 'fridge'), (3, 'picture'), (5, 'window'), (7, 'drawers')], table=(2, 3))
npc(a, 1, 6, "shell man"); npc(a, 8, 6, "Corsola", PET); npc(a, 0, 1, "shells", ITEM)
F = building('CianwoodCity_hns', (12, 49, 4, 3), "F  Cianwood cliff house (new door)", "Small blue-roof house by the cliff, same look as Cianwood's other houses. A shell collector who trades stories for the shells you've found.",
             [("1F", a)])

sheet = column([A, B, C, D, E, F], header=("Ecruteak + Cianwood (2.3 P3 mockup, batch 2)",
    "Ecruteak rooms use the theater/sage-office tiles: paper screens, wood floor, tatami, cushions, bonsai. Size rule as batch 1 (~2.5 inside per outside tile).\nOnly B is tall (two-tier roof) so it alone gets a 2F. B-F are P4's buildings with no door today: the purposes are my picks, change any."))
sheet.save(OUT); print(sheet.size)
