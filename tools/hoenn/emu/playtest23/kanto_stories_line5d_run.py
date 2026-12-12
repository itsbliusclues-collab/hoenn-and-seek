"""2.3 stories, Kanto line 5d: K34 ERIKA's garden.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line5d_run.py
After JENNY's CELADON case, ERIKA in the lot east of CELADON asks for ten names and
three seeds; NPCs sign (their own scripts call the petition first), the florist, the
WARDEN and CERULEAN's granny give seeds; then the garden is planted (soil, flowers,
4 berry trees) and ERIKA gives 2 STAR PIECES. Screenshots + log in ~/emu/k5d/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k5d"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_GARDEN", "VAR_HOENN_JENNY_KANTO", "FLAG_HOENN_GARDEN_SIGN_1",
            "FLAG_HOENN_HIDE_GARDEN_TREES", "FLAG_HOENN_HIDE_GARDEN_ERIKA")
V = C["VAR_HOENN_STORY_GARDEN"]
ITEM_STAR_PIECE = 144
CEL = "CeladonCity_hns"
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def shot_at(state, x, y, name):
    g, n = map_of(CEL)
    s = E.go(state, g, n, x, y, f"{OUT}/_shot.ss")
    E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/{name}.png"])


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.poke(s, f"{OUT}/_3.ss", vars_={C["VAR_HOENN_JENNY_KANTO"]: 12})
shot_at(s, 55, 33, "lot_before")
t = talk_to(E, s, CEL, "EventScript_GardenErika", f"{OUT}/e1.ss", presses=10, shots=f"{OUT}/erika")
show("ERIKA", t)
check("ERIKA asks for names and seeds", E.getvar(f"{OUT}/e1.ss", V) == 1)

t = talk_to(E, f"{OUT}/e1.ss", CEL, "EventScript_Teacher1", f"{OUT}/n1.ss", presses=4)
show("a CELADON NPC signs", t)
check("the first name", any("1 of ten names" in x for x in t))
t = talk_to(E, f"{OUT}/n1.ss", CEL, "EventScript_Teacher1", f"{OUT}/n2.ss", presses=4)
show("the same NPC again", t)
check("signs only once (their own line)", not any("petition" in x for x in t))
s = E.poke(f"{OUT}/n2.ss", f"{OUT}/n3.ss", flags_on=[C["FLAG_HOENN_GARDEN_SIGN_1"] + i for i in range(9) if i != 9])
t = talk_to(E, s, "SaffronCity_hns", "EventScript_Elli", f"{OUT}/n4.ss", presses=4)
show("the tenth name (SAFFRON)", t)
check("ten names", any("ten names" in x for x in t))

t = talk_to(E, f"{OUT}/n4.ss", "CeladonCity_FloristsHouse_hoenn", "hoenn_EventScript_Npc0", f"{OUT}/s1.ss", presses=4)
show("the florist", t)
check("the florist's seeds", any("1 of three" in x for x in t))
t = talk_to(E, f"{OUT}/s1.ss", "CeruleanCity_House3_hns", "EventScript_Granny", f"{OUT}/s2.ss", presses=4)
show("CERULEAN's granny", t)
check("the granny's seeds", any("2 of three" in x for x in t))
# the base save has no POKéBLOCK CASE: the WARDEN's first talk hands it over
talk_to(E, f"{OUT}/s2.ss", "FuchsiaCity_SafariZoneEntrance_hns", "SafariWarden", f"{OUT}/s2b.ss", presses=6)
t = talk_to(E, f"{OUT}/s2b.ss", "FuchsiaCity_SafariZoneEntrance_hns", "SafariWarden", f"{OUT}/s3.ss", presses=4)
show("the WARDEN", t)
check("the WARDEN's seeds", any("3 of three" in x for x in t))

t = talk_to(E, f"{OUT}/s3.ss", CEL, "EventScript_GardenErika", f"{OUT}/e2.ss", presses=16, shots=f"{OUT}/plant")
show("ERIKA plants the garden", t)
check("the garden is planted", E.getvar(f"{OUT}/e2.ss", V) == 2)
check("2 STAR PIECES", E.has_item(f"{OUT}/e2.ss", ITEM_STAR_PIECE))
check("the berry trees are there", not E.getflag(f"{OUT}/e2.ss", C["FLAG_HOENN_HIDE_GARDEN_TREES"]))
shot_at(f"{OUT}/e2.ss", 55, 32, "garden")
E.run([f"loadstate {OUT}/e2.ss", "wait 30", f"shot {OUT}/garden_here.png"])
print("FAILURES:", FAIL or "none")
