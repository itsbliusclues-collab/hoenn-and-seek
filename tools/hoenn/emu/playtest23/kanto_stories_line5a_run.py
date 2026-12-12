"""2.3 stories, Kanto line 5a: K3 BLAINE's lost quiz.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line5a_run.py
BLAINE (CINNABAR's POKéMON CENTER, weekends, once beaten) -> riddle 1 -> scrolls at the
crater (CINNABAR), the islet (ROUTE 20), the ice by the sea (SEAFOAM 1F), the sea grass
(ROUTE 21) -> CINNABAR's NURSE has the book -> BLAINE: MAGMARIZER, then his shop.
Screenshots + log in ~/emu/k5a/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k5a"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_QUIZ", "FLAG_DEFEATED_CINNABAR_ISLAND_GYM")
V = C["VAR_HOENN_STORY_QUIZ"]
ITEM_MAGMARIZER = 231
PC = "CinnabarIsland_PokemonCenter_hns"
SCROLLS = [("CinnabarIsland_hns", 37, 20, "RIGHT"), ("Route20_hns", 13, 6, "RIGHT"),
           ("SeafoamIslands_1F_hns", 21, 46, "LEFT"), ("Route21_hns", 18, 50, "RIGHT")]
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def read(state, n, out, presses=5, shots=None):
    m, x, y, face = SCROLLS[n]
    g, num = map_of(m)
    s = E.go(state, g, num, x, y, f"{out}_w.ss")
    return E.talk(s, out, face=face, presses=presses, shots=shots)


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.set_weekday(E.poke(s, f"{OUT}/_3.ss", flags_on=[C["FLAG_DEFEATED_CINNABAR_ISLAND_GYM"]]), f"{OUT}/_4.ss", "SAT")
t = read(s, 0, f"{OUT}/s0.ss", presses=2)
check("no scroll before the quiz", E.getvar(f"{OUT}/s0.ss", V) == 0 and not t)
t = talk_to(E, s, PC, "Weekend_BLAINE", f"{OUT}/b1.ss", presses=8, shots=f"{OUT}/blaine")
show("BLAINE", t)
check("riddle 1", E.getvar(f"{OUT}/b1.ss", V) == 1)
cur = f"{OUT}/b1.ss"
t = read(cur, 1, f"{OUT}/x.ss", presses=2)
check("scrolls in order (ROUTE 20 first: nothing)", E.getvar(f"{OUT}/x.ss", V) == 1)
for n in range(4):
    t = read(cur, n, f"{OUT}/s{n + 1}.ss", presses=7, shots=f"{OUT}/scroll{n + 1}")
    show(f"scroll {n + 1}", t)
    check(f"riddle {n + 2}", E.getvar(f"{OUT}/s{n + 1}.ss", V) == n + 2)
    cur = f"{OUT}/s{n + 1}.ss"
t = read(cur, 0, f"{OUT}/again.ss", presses=4)
check("an old scroll reads again", E.getvar(f"{OUT}/again.ss", V) == 5 and any("still here" in x for x in t))
g, m = map_of(PC)
nurse = E.go(cur, g, m, 7, 4, f"{OUT}/n0.ss")
t = E.talk(nurse, f"{OUT}/n1.ss", face="UP", presses=5, shots=f"{OUT}/nurse")
show("the NURSE", t)
check("the book", E.getvar(f"{OUT}/n1.ss", V) == 6)
t = talk_to(E, f"{OUT}/n1.ss", PC, "Weekend_BLAINE", f"{OUT}/b2.ss", presses=8, shots=f"{OUT}/prize")
show("BLAINE, the book", t)
check("MAGMARIZER", E.has_item(f"{OUT}/b2.ss", ITEM_MAGMARIZER) and E.getvar(f"{OUT}/b2.ss", V) == 7)
t = talk_to(E, f"{OUT}/b2.ss", PC, "Weekend_BLAINE", f"{OUT}/b3.ss", presses=2, shots=f"{OUT}/shop")
show("BLAINE's shop", t)
check("his shop", any("MAGMARIZERS" in x for x in t))
t = E.talk(E.go(f"{OUT}/b2.ss", g, m, 7, 4, f"{OUT}/n2.ss"), f"{OUT}/n3.ss", face="UP", presses=2)
check("the NURSE heals again", not any("riddle book" in x for x in t))
print("FAILURES:", FAIL or "none")
