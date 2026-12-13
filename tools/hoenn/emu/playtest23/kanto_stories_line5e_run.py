"""2.3 stories, Kanto line 5e: K7 KOGA's study (the stolen scroll).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line5e_run.py
After K6, JANINE (ROUTE 15, weekends) tells you about her father's study. In the
house by FUCHSIA's pond a latch slides the cabinet aside (screenshots of each step),
the stairs lead to the study: the empty scroll case, the painting's switch slides the
false wall off a window, a loose board drops you downstairs. The KOFFING trail is
followed on foot through the SAFARI's BEACH, MOUNTAIN and CAVE (a piece at each end),
the KOFFING on the ledge is fought for the last piece, KOGA's tunnel takes you back to
the study and JANINE gives the RAZOR FANG. Screenshots + log in ~/emu/k5e/."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to, ROOT

OUT = "k5e"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_STUDY", "FLAG_HOENN_STUDY_CASE_SEEN", "FLAG_HOENN_STUDY_WALL_OPEN",
            "FLAG_DEFEATED_FUCHSIA_GYM", "FLAG_HOENN_NINJA_TOLD", "FLAG_HOENN_NINJA_DONE",
            "FLAG_HOENN_WEEKLY_NINJA_PRIZE", "FLAG_HOENN_WEEKLY_NINJA_RESET", "VAR_HOENN_STORY_NINJA",
            "VAR_REPEL_STEP_COUNT")
V = C["VAR_HOENN_STORY_STUDY"]
ITEM_RAZOR_FANG = 493
H1, H2 = "FuchsiaCity_House1_hns", "FuchsiaCity_House1_2F_hoenn"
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
    """(route letters, [stop route indexes]) from the generated header."""
    h = open(os.path.join(ROOT, "src/data/hoenn_light_paths.h")).read()
    route = re.search(r"sLightRoute_%s\[\] = \{(.*?)\};" % name, h, re.S).group(1)
    letters = "".join({"NORTH": "U", "SOUTH": "D", "EAST": "R", "WEST": "L"}[d] for d in re.findall(r"DIR_(\w+)", route))
    stops = re.search(r"sLightStops_%s\[\] = \{(.*?)\};" % name, h, re.S).group(1)
    return letters, [int(a) for a, _, _ in re.findall(r"\{(\d+), (\d+), (\d+)\}", stops)]


def follow(state, mapname, name, out):
    """Walk up behind the light (one step toward its start), then walk its route a
    tile at a time (checking the player really moved: input pauses while the light
    drifts), stopping two tiles short of each stop and waiting while it drifts on."""
    letters, stops = light_path(name)
    back = {"U": "D", "D": "U", "L": "R", "R": "L"}[letters[0]]
    D = {"U": (0, -1), "D": (0, 1), "L": (-1, 0), "R": (1, 0)}
    dx, dy = D[back]
    m = [o for o in __import__("json").load(open(os.path.join(ROOT, f"data/maps/{mapname}/map.json")))["object_events"]
         if o.get("local_id", "").endswith(name.split("_")[-1])][0]
    tiles = [(m["x"], m["y"])]  # route position i -> tile
    for c in letters:
        tiles.append((tiles[-1][0] + D[c][0], tiles[-1][1] + D[c][1]))
    s = at(state, mapname, m["x"] + 2 * dx, m["y"] + 2 * dy, out + "_0")
    n = 0
    for k, r in enumerate(stops[1:], 1):
        for i in range(max(0, n), r - 1):  # walk onto route positions up to r-2
            want = tiles[i]
            for _ in range(4):
                _, x, y, _ = E.where(s)
                if (x, y) == want:
                    break
                c = "U" if want[1] < y else "D" if want[1] > y else "L" if want[0] < x else "R"
                s = E.walk(s, f"{OUT}/{out}_w.ss", c)
                E.run([f"loadstate {s}", "wait 4", f"savestate {OUT}/{out}_v.ss"]); s = f"{OUT}/{out}_v.ss"
            n = i + 1
        E.run([f"loadstate {s}", "wait 150", f"shot {OUT}/{out}_{k}.png", f"savestate {OUT}/{out}_s{k}.ss"])
        s = f"{OUT}/{out}_s{k}.ss"
    texts = E.talk(s, f"{OUT}/{out}.ss", keys=["B"] * 8, wait=90, shots=f"{OUT}/{out}_end")
    return f"{OUT}/{out}.ss", texts


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.set_weekday(s, f"{OUT}/_3.ss", "SAT")
s = E.poke(s, f"{OUT}/_4.ss", flags_on=[C["FLAG_DEFEATED_FUCHSIA_GYM"], C["FLAG_HOENN_NINJA_TOLD"], C["FLAG_HOENN_NINJA_DONE"],
                                         C["FLAG_HOENN_WEEKLY_NINJA_PRIZE"], C["FLAG_HOENN_WEEKLY_NINJA_RESET"]],
           vars_={C["VAR_HOENN_STORY_NINJA"]: 5, C["VAR_REPEL_STEP_COUNT"]: 250})

# JANINE, after K6
t = talk_to(E, s, "Route15_hns", "Weekend_JANINE", f"{OUT}/j1.ss", presses=8, shots=f"{OUT}/janine")
show("JANINE", t)
check("JANINE tells you about the study", E.getvar(f"{OUT}/j1.ss", V) == 1)

# 1F: the cabinet slides (a shot every 6 frames)
s = at(f"{OUT}/j1.ss", H1, 9, 2, "c0")
E.run([f"loadstate {s}", "press UP 2", "wait 20", "wait 30", f"shot {OUT}/slide_0.png"])
cmds = [f"loadstate {s}", "press UP 2", "wait 20"] + ["press A 4", "wait 110"] * 2 + ["press A 4"]
for i in range(1, 16):
    cmds += ["wait 6", f"shot {OUT}/slide_{i}.png"]
E.run(cmds + ["wait 60", f"savestate {OUT}/c1.ss"])
t = E.talk(f"{OUT}/c1.ss", f"{OUT}/c2.ss", keys=["A", "A", "B"], wait=90)
show("the cabinet", t)
check("the stairs are open", E.getvar(f"{OUT}/c2.ss", V) == 2)
check("the player stepped back off the stairs", E.where(f"{OUT}/c2.ss")[1:3] == (9, 3))
s = at(f"{OUT}/c2.ss", H1, 10, 2, "c3")
E.run([f"loadstate {s}", "wait 20", f"shot {OUT}/stairs.png"])
s = E.steps(s, f"{OUT}/c4.ss", [("LEFT", 16), ("wait", 120)])
check("the mat goes up to the study", E.where(s)[0] == H2)
E.run([f"loadstate {s}", "wait 20", f"shot {OUT}/study.png"])

# 2F: the painting before the case, the case, the painting's switch
s = at(s, H2, 10, 2, "p0")
t = E.talk(s, f"{OUT}/p1.ss", face="UP", presses=3)
show("the painting, first", t)
check("just a crooked painting first", not E.getflag(f"{OUT}/p1.ss", C["FLAG_HOENN_STUDY_WALL_OPEN"]))
s = at(f"{OUT}/p1.ss", H2, 7, 7, "k0")
t = E.talk(s, f"{OUT}/k1.ss", face="UP", presses=4)
show("the scroll case", t)
check("the case is empty", E.getflag(f"{OUT}/k1.ss", C["FLAG_HOENN_STUDY_CASE_SEEN"]))
s = at(f"{OUT}/k1.ss", H2, 10, 2, "p2")
cmds = [f"loadstate {s}", "press UP 2", "wait 20"] + ["press A 4", "wait 110"] * 2 + ["press A 4"]
for i in range(1, 12):
    cmds += ["wait 6", f"shot {OUT}/wall_{i}.png"]
E.run(cmds + ["wait 60", f"savestate {OUT}/p3.ss"])
t = E.talk(f"{OUT}/p3.ss", f"{OUT}/p4.ss", keys=["A"] * 4 + ["B"], wait=90)
show("the false wall", t)
check("the wall is open", E.getflag(f"{OUT}/p4.ss", C["FLAG_HOENN_STUDY_WALL_OPEN"]))
check("the trail starts", E.getvar(f"{OUT}/p4.ss", V) == 3)
s = at(f"{OUT}/p4.ss", H2, 5, 3, "p5")
E.run([f"loadstate {s}", "wait 20", f"shot {OUT}/window.png"])

# the loose board
s = at(f"{OUT}/p4.ss", H2, 3, 5, "t0")
s = E.steps(s, f"{OUT}/t1.ss", [("DOWN", 16), ("wait", 60), ("A", 4), ("wait", 200)])
check("the trapdoor drops you to 1F", E.where(s)[0] == H1)
E.run([f"loadstate {s}", "wait 20", f"shot {OUT}/fell.png"])

# the trail
s, t = follow(f"{OUT}/p4.ss", "FuchsiaCity_SafariZoneBeach_hns", "KOFFING_BEACH", "beach")
show("the BEACH", t)
check("piece 1 (BEACH)", E.getvar(s, V) == 4)
s, t = follow(s, "FuchsiaCity_SafariZoneMountain_hns", "KOFFING_MOUNTAIN", "mountain")
show("the MOUNTAIN", t)
check("piece 2 (MOUNTAIN)", E.getvar(s, V) == 5)
s, t = follow(s, "FuchsiaCity_SafariZoneCave_hns", "KOFFING_CAVE", "cave")
show("the CAVE", t)
check("piece 3 (CAVE)", E.getvar(s, V) == 6)

# the ledge: a wild battle outside SAFARI mode, then the last piece
s = at(s, "FuchsiaCity_SafariZoneCave_hns", 14, 6, "l0")
E.run([f"loadstate {s}", "wait 20", f"shot {OUT}/ledge.png"])
t = E.talk(s, f"{OUT}/l1.ss", face="UP", keys=["A"] * 3 + ["B"] * 6, wait=90)
show("the KOFFING on the ledge", t)
bt, still = E.fight(f"{OUT}/l1.ss", f"{OUT}/l2.ss", rounds=30, hp=1)
check("the KOFFING beaten", not still)
t = E.talk(f"{OUT}/l2.ss", f"{OUT}/l3.ss", keys=["B"] * 8, wait=100, shots=f"{OUT}/lastpiece")
show("the last piece", t)
check("the whole scroll", E.getvar(f"{OUT}/l3.ss", V) == 7)

# KOGA's tunnel, then JANINE
s = at(f"{OUT}/l3.ss", "FuchsiaCity_SafariZoneCave_hns", 14, 5, "u0")
t = E.talk(s, f"{OUT}/u1.ss", face="UP", keys=["A", "A", "A"], wait=90)
E.run([f"loadstate {OUT}/u1.ss", "wait 200", f"savestate {OUT}/u2.ss"])
show("KOGA's tunnel", t)
check("the tunnel leads to the study", E.where(f"{OUT}/u2.ss")[0] == H2)
E.run([f"loadstate {OUT}/u2.ss", "wait 20", f"shot {OUT}/janine_study.png"])
t = talk_to(E, f"{OUT}/u2.ss", H2, "StudyJanine", f"{OUT}/u3.ss", presses=10, shots=f"{OUT}/fang")
show("JANINE in the study", t)
check("RAZOR FANG", E.has_item(f"{OUT}/u3.ss", ITEM_RAZOR_FANG) and E.getvar(f"{OUT}/u3.ss", V) == 8)
t = talk_to(E, f"{OUT}/u3.ss", "Route15_hns", "Weekend_JANINE", f"{OUT}/u4.ss", presses=3)
show("JANINE on ROUTE 15 after", t)
print("FAILURES:", FAIL or "none")
