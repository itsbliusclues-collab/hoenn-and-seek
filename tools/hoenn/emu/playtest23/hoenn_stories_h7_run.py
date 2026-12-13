"""2.3 stories, Hoenn line 7: the NUMEL caravan (H44).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h7_run.py
No NUMEL in ROUTE 111's desert by day -> in the morning it waits at (27,66); walk off
and it plods back (the scatter) -> follow it a tile at a time to the dead end below the
cliffs, where it opens the crevice (34,102) and goes through -> walk in: the oasis, the
CAMERUPT's SOFT SAND + HEAT ROCK, the NUMEL drinking -> walk out the bottom: back on
ROUTE 111 at (33,102) -> next morning the NUMEL is gone and the crevice stays open.
Trainers and event calls are switched off for the walk (FLAG_DISABLE_TRAINERS,
FLAG_HAS_MATCH_CALL). Screenshots + log in ~/emu/h7/."""
import os, re, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, ROOT
from hoenn_items import item_ids

OUT = "h7"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_HIDE_CARAVAN_NUMEL", "FLAG_HOENN_OASIS_FOUND", "FLAG_HOENN_OASIS_GIFT",
            "VAR_REPEL_STEP_COUNT", "FLAG_DISABLE_TRAINERS")
C.update(item_ids("ITEM_SOFT_SAND", "ITEM_HEAT_ROCK", "ITEM_GO_GOGGLES"))
R111 = "Route111"
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def at(state, mapname, x, y, name):
    g, n = map_of(mapname)
    return E.go(state, g, n, x, y, f"{OUT}/{name}.ss")


def light_path(name):
    h = open(os.path.join(ROOT, "src/data/hoenn_light_paths.h")).read()
    route = re.search(r"sLightRoute_%s\[\] = \{(.*?)\};" % name, h, re.S).group(1)
    letters = "".join({"NORTH": "U", "SOUTH": "D", "EAST": "R", "WEST": "L"}[d] for d in re.findall(r"DIR_(\w+)", route))
    stops = re.search(r"sLightStops_%s\[\] = \{(.*?)\};" % name, h, re.S).group(1)
    return letters, [int(a) for a, _, _ in re.findall(r"\{(\d+), (\d+), (\d+)\}", stops)]


LETTERS, STOPS = light_path("NUMEL_CARAVAN")
D = {"U": (0, -1), "D": (0, 1), "L": (-1, 0), "R": (1, 0)}
TILES = [(27, 66)]
for c in LETTERS:
    TILES.append((TILES[-1][0] + D[c][0], TILES[-1][1] + D[c][1]))
BACK = {"U": "D", "D": "U", "L": "R", "R": "L"}[LETTERS[0]]


def step_to(s, want, tag):
    last = None
    for _ in range(8):
        _, x, y, _ = E.where(s)
        if (x, y) == want:
            return s
        if (x, y) == last:  # a follower-talk box can stop the walk: close it
            s = E.talk(s, f"{OUT}/{tag}_b.ss", keys=["B"] * 2, wait=30)
        last = (x, y)
        c = "U" if want[1] < y else "D" if want[1] > y else "L" if want[0] < x else "R"
        s = E.walk(s, f"{OUT}/{tag}_w.ss", c)
        E.run([f"loadstate {s}", "wait 4", f"savestate {OUT}/{tag}_v.ss"]); s = f"{OUT}/{tag}_v.ss"
    return s


def start_point(state, tag):
    dx, dy = D[BACK]
    return at(state, R111, 27 + 2 * dx, 66 + 2 * dy, tag)


s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_DISABLE_TRAINERS"]], flags_off=[0x1F3],  # 0x1F3 = FLAG_HAS_MATCH_CALL: no event calls mid-walk
           vars_={C["VAR_REPEL_STEP_COUNT"]: 250})
s = E.give_item(s, f"{OUT}/_3.ss", C["ITEM_GO_GOGGLES"], 1) if not E.has_item(s, C["ITEM_GO_GOGGLES"]) else s

# By day: no NUMEL
day = E.set_hour(s, f"{OUT}/d0.ss", 13)
g = start_point(day, "d1")
E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/day_no_numel.png"])
check("no NUMEL by day", E.getflag(g, C["FLAG_HOENN_HIDE_CARAVAN_NUMEL"]))

# Morning: it waits
morn = E.set_hour(s, f"{OUT}/m0.ss", 8)
g = start_point(morn, "m1")
E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/morning_numel.png"])
check("the NUMEL waits in the morning", not E.getflag(g, C["FLAG_HOENN_HIDE_CARAVAN_NUMEL"]))

# Scatter: follow to its first stop, then walk away north
sc = g
for i in range(0, STOPS[1] - 1):
    sc = step_to(sc, TILES[i], "sc")
E.run([f"loadstate {sc}", "wait 150", f"savestate {OUT}/sc1.ss"])
sc = f"{OUT}/sc1.ss"
_, x, y, _ = E.where(sc)
texts = E.walk_read(sc, f"{OUT}/sc_end.ss", "U" * 12, shots=f"{OUT}/scatter", after=4)
show("walked away", texts)
check("falling behind shows the scatter line", any("lost sight" in t for t in texts))

# Follow it all the way
s2 = g
n = 0
for k, r in enumerate(STOPS[1:], 1):
    for i in range(max(0, n), r - 1):
        s2 = step_to(s2, TILES[i], "f")
        n = i + 1
    E.run([f"loadstate {s2}", "wait 150", f"shot {OUT}/follow_{k}.png", f"savestate {OUT}/f_s{k}.ss"])
    s2 = f"{OUT}/f_s{k}.ss"
# the end scene's box is already up after the last wait: read it before pressing on
vals = [int(l.split(": ")[1], 16) for l in E.run([f"loadstate {s2}"] + E.text_cmds())]
texts = [E.parse_text(vals)[0]]
texts += E.talk(s2, f"{OUT}/f_end.ss", keys=["B"] * 8, wait=90, shots=f"{OUT}/crevice")
show("the end of the trail", texts)
s2 = f"{OUT}/f_end.ss"
check("the NUMEL opens the crevice", any("crack in the rock" in t or "room for" in t for t in texts))  # the first box is up before the read
check("FLAG_HOENN_OASIS_FOUND set", E.getflag(s2, C["FLAG_HOENN_OASIS_FOUND"]))

# Walk in
s3 = step_to(s2, (33, 102), "in")
E.run([f"loadstate {s3}", "wait 20", f"shot {OUT}/crevice_open.png"])
s3 = E.walk(s3, f"{OUT}/in1.ss", "R")
E.run([f"loadstate {s3}", "wait 200", f"shot {OUT}/oasis.png", f"savestate {OUT}/in2.ss"])
s3 = f"{OUT}/in2.ss"
mp, x, y, _ = E.where(s3)
print("   in:", mp, x, y)
check("the crevice leads into the oasis", "Oasis" in str(mp))

# CAMERUPT at (8,14): talk from (9,14) facing left
c = at(s3, "Route111_Oasis_hoenn", 9, 14, "c0")
texts = E.talk(c, f"{OUT}/c1.ss", face="LEFT", presses=10, shots=f"{OUT}/camerupt")
show("CAMERUPT", texts)
check("SOFT SAND given", E.has_item(f"{OUT}/c1.ss", C["ITEM_SOFT_SAND"]))
check("HEAT ROCK given", E.has_item(f"{OUT}/c1.ss", C["ITEM_HEAT_ROCK"]))
check("gift flag set", E.getflag(f"{OUT}/c1.ss", C["FLAG_HOENN_OASIS_GIFT"]))
texts = E.talk(f"{OUT}/c1.ss", f"{OUT}/c2.ss", face="LEFT", presses=6)
show("CAMERUPT again", texts)
check("CAMERUPT rests the second time", any("resting" in t for t in texts))

# NUMEL at (13,14): talk from (13,15) facing up
nm = at(f"{OUT}/c2.ss", "Route111_Oasis_hoenn", 13, 15, "n0")
texts = E.talk(nm, f"{OUT}/n1.ss", face="UP", presses=6)
show("oasis NUMEL", texts)
check("oasis NUMEL talks (cry, then description)", any("Nuuu" in t for t in texts) and any("lapping" in t for t in texts))

# Out the bottom
o = at(f"{OUT}/n1.ss", "Route111_Oasis_hoenn", 13, 20, "o0")
o = E.walk(o, f"{OUT}/o1.ss", "D")
E.run([f"loadstate {o}", "wait 250", f"shot {OUT}/back_out.png", f"savestate {OUT}/o2.ss"])
mp, x, y, _ = E.where(f"{OUT}/o2.ss")
print("   out:", mp, x, y)
check("back on ROUTE 111 at (33,102)", mp == R111 and (x, y) == (33, 102))

# Next morning: no NUMEL, crevice still open
nx = E.next_week(f"{OUT}/o2.ss", f"{OUT}/x0.ss")
nx = at(nx, R111, 26, 30, "x0g")  # set_hour straight after next_week doesn't apply: a map load first
nx = E.set_hour(nx, f"{OUT}/x1.ss", 8)
g = start_point(nx, "x2")
check("no NUMEL once the oasis is found", E.getflag(g, C["FLAG_HOENN_HIDE_CARAVAN_NUMEL"]))
cv = at(g, R111, 33, 102, "x3")
E.run([f"loadstate {cv}", "wait 30", f"shot {OUT}/crevice_later.png"])
cv = E.walk(cv, f"{OUT}/x4.ss", "R")
E.run([f"loadstate {cv}", "wait 200", f"savestate {OUT}/x5.ss"])
mp, _, _, _ = E.where(f"{OUT}/x5.ss")
check("the crevice still leads in", "Oasis" in str(mp))

print("FAILURES:", FAIL or "none")
