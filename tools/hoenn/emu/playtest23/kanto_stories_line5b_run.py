"""2.3 stories, Kanto line 5b: K4 bricks for CINNABAR.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line5b_run.py
After K3 (and 8 KANTO BADGES), the FOREMAN on CINNABAR's beach: job 1 the dockers'
boss (VERMILION bunkhouse, battle) -> the camp; job 2 CELADON DEPT. STORE's front desk
-> the slip -> the boss -> the pier and the boat; job 3 five HARD STONES -> a house;
job 4 the WEEZING (SMOKE BALL) -> the stairs scene, PROTECTOR, the MART.
Screenshots + log in ~/emu/k5b/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k5b"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_BRICKS", "VAR_HOENN_STORY_QUIZ", "FLAG_BADGE16_GET")
V = C["VAR_HOENN_STORY_BRICKS"]
ITEM_HARD_STONE, ITEM_SMOKE_BALL, ITEM_PROTECTOR = 437, 468, 229

CIN = "CinnabarIsland_hns"
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def win(state, out, rounds=40):
    texts, cur, still = [], state, True
    for k in range(16):
        if k:
            E.run([f"loadstate {cur}"] + ["press B 4", "wait 30"] * 4 + [f"savestate {cur}"])
        bt, still = E.fight(cur, f"{out}.{k}", rounds=rounds, hp=1, guard=True)
        texts += bt
        cur = f"{out}.{k}"
        if not still:
            break
    E.run([f"loadstate {cur}", f"savestate {out}"])
    return texts, still


def shot_at(state, x, y, name):
    g, n = map_of(CIN)
    s = E.go(state, g, n, x, y, f"{OUT}/_shot.ss")
    E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/{name}.png"])


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.poke(s, f"{OUT}/_3.ss", flags_off=[C["FLAG_BADGE16_GET"]], vars_={C["VAR_HOENN_STORY_QUIZ"]: 7})
t = talk_to(E, s, CIN, "EventScript_Foreman", f"{OUT}/f0.ss", presses=5)
show("FOREMAN, no 8th badge", t)
check("waits for 8 KANTO BADGES", E.getvar(f"{OUT}/f0.ss", V) == 0 and any("BADGES" in x for x in t))
s = E.poke(s, f"{OUT}/_4.ss", flags_on=[C["FLAG_BADGE16_GET"]])
shot_at(s, 38, 31, "stage0")
t = talk_to(E, s, CIN, "EventScript_Foreman", f"{OUT}/f1.ss", presses=8, shots=f"{OUT}/foreman")
show("FOREMAN", t)
check("job 1: the crew", E.getvar(f"{OUT}/f1.ss", V) == 1)

t = talk_to(E, f"{OUT}/f1.ss", "VermilionCity_Bunkhouse_hoenn", "hoenn_EventScript_Npc3", f"{OUT}/d1.ss", presses=3, shots=f"{OUT}/boss")
show("the dockers' boss", t)
bt, still = win(f"{OUT}/d1.ss", f"{OUT}/d2.ss")
check("beat the dockers' boss", not still)
t = E.talk(f"{OUT}/d2.ss", f"{OUT}/d3.ss", presses=4)
show("after the battle", t)
check("job 2: the timber (crew sails)", E.getvar(f"{OUT}/d3.ss", V) == 2)
shot_at(f"{OUT}/d3.ss", 38, 31, "stage1")

t = talk_to(E, f"{OUT}/d3.ss", "CeladonCity_DepartmentStore_1F_hns", "Receptionsit", f"{OUT}/c1.ss", presses=3)
show("CELADON's front desk", t)
check("the order slip", E.getvar(f"{OUT}/c1.ss", V) == 3)
t = talk_to(E, f"{OUT}/c1.ss", "VermilionCity_Bunkhouse_hoenn", "hoenn_EventScript_Npc3", f"{OUT}/d4.ss", presses=5)
show("the slip to the boss", t)
check("job 3: the pier is built", E.getvar(f"{OUT}/d4.ss", V) == 4)
shot_at(f"{OUT}/d4.ss", 40, 34, "stage2")

# The boat, both ways.
g, n = map_of(CIN)
b = E.go(f"{OUT}/d4.ss", g, n, 40, 35, f"{OUT}/b0.ss")
E.talk(b, f"{OUT}/b1.ss", face="DOWN", presses=3)
E.run([f"loadstate {OUT}/b1.ss", "wait 200", f"savestate {OUT}/b1.ss"])
w = E.where(f"{OUT}/b1.ss")
check(f"boat to VERMILION ({w[0]} {w[1]},{w[2]})", w[0] == "VermilionCity_hns" and (w[1], w[2]) == (44, 35))
E.talk(f"{OUT}/b1.ss", f"{OUT}/b2.ss", face="RIGHT", presses=3)
E.run([f"loadstate {OUT}/b2.ss", "wait 200", f"savestate {OUT}/b2.ss"])
w = E.where(f"{OUT}/b2.ss")
check(f"boat to CINNABAR ({w[0]} {w[1]},{w[2]})", w[0] == "CinnabarIsland_hns" and (w[1], w[2]) == (40, 35))
E.run([f"loadstate {OUT}/b2.ss", f"shot {OUT}/pier.png"])

t = talk_to(E, f"{OUT}/d4.ss", CIN, "EventScript_Foreman", f"{OUT}/f2.ss", presses=4)
show("FOREMAN, no stones", t)
check("asks for 5 HARD STONES", E.getvar(f"{OUT}/f2.ss", V) == 4)
s = E.give_item(f"{OUT}/d4.ss", f"{OUT}/_5.ss", ITEM_HARD_STONE, 5)
t = talk_to(E, s, CIN, "EventScript_Foreman", f"{OUT}/f3.ss", presses=9, shots=f"{OUT}/house")
E.run([f"loadstate {OUT}/f3.ss", "wait 120", f"savestate {OUT}/f3.ss"])
show("FOREMAN, the stones", t)
check("job 4: the house is up, the WEEZING", E.getvar(f"{OUT}/f3.ss", V) == 5)
shot_at(f"{OUT}/f3.ss", 34, 27, "stage3")

s = E.give_item(f"{OUT}/f3.ss", f"{OUT}/_6.ss", ITEM_SMOKE_BALL, 1, pocket=0)
t = talk_to(E, s, CIN, "EventScript_Squatter", f"{OUT}/w1.ss", presses=5, shots=f"{OUT}/weezing")
show("the WEEZING", t)
check("lured away with the SMOKE BALL", E.getvar(f"{OUT}/w1.ss", V) == 6)
t = talk_to(E, f"{OUT}/w1.ss", CIN, "EventScript_Foreman", f"{OUT}/f4.ss", presses=14, shots=f"{OUT}/stairs")
E.run([f"loadstate {OUT}/f4.ss", "wait 120", f"savestate {OUT}/f4.ss"])
show("FOREMAN, the stairs", t)
check("PROTECTOR, done", E.getvar(f"{OUT}/f4.ss", V) == 7 and E.has_item(f"{OUT}/f4.ss", ITEM_PROTECTOR))
shot_at(f"{OUT}/f4.ss", 34, 27, "stage4")

# The new doors.
m = E.go(f"{OUT}/f4.ss", g, n, 29, 29, f"{OUT}/m0.ss")
E.run([f"loadstate {m}", "press UP 16", "wait 120", f"savestate {OUT}/m1.ss", f"shot {OUT}/mart.png"])
w = E.where(f"{OUT}/m1.ss")
check(f"the MART's door ({w[0]})", w[0] == "CinnabarIsland_Mart_hoenn")
h = E.go(f"{OUT}/f4.ss", g, n, 40, 31, f"{OUT}/h0.ss")
E.run([f"loadstate {h}", "press UP 16", "wait 120", f"savestate {OUT}/h1.ss", f"shot {OUT}/house_in.png"])
w = E.where(f"{OUT}/h1.ss")
check(f"the house's door ({w[0]})", w[0] == "CinnabarIsland_House_hoenn")
print("FAILURES:", ", ".join(FAIL) if FAIL else "none")
