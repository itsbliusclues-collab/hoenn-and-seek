"""2.3 stories, Kanto line 5c: K5 Under the MANSION (the armored MEWTWO).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line5c_run.py
After K4 (CINNABAR rebuilt): BLAINE at the crater's stairs waits for the KANTO
champion title, then steps aside; the lab's two scientists and ARIANA (3 STAR
PIECES); the terminal's journal page; the armored MEWTWO: a MASTER BALL bounces
back into the bag, an ULTRA BALL is lost, and a knockout breaks the armor (it
teleports away, the battle ends). CERULEAN CAVE's MEWTWO waits only after that.
Screenshots + log in ~/emu/k5c/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to, battle_npc

OUT = "k5c"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_BRICKS", "VAR_HOENN_STORY_QUIZ", "VAR_HOENN_STORY_LAB", "FLAG_BADGE16_GET",
            "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_ARMOR_BROKEN", "FLAG_HOENN_JOURNAL_PAGE_1",
            "FLAG_HOENN_HIDE_ARMORED_MEWTWO", "FLAG_HIDE_CINNABAR_BLUE")
V = C["VAR_HOENN_STORY_LAB"]
ITEM_ULTRA_BALL, ITEM_MASTER_BALL, ITEM_STAR_PIECE = 3, 4, 144
POCKET_POKE_BALLS = 2
CIN, LAB = "CinnabarIsland_hns", "CinnabarIsland_Lab_hoenn"
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.poke(s, f"{OUT}/_3.ss", flags_on=[C["FLAG_BADGE16_GET"], C["FLAG_HIDE_CINNABAR_BLUE"]],
           flags_off=[C["FLAG_IS_KANTO_CHAMPION"]],
           vars_={C["VAR_HOENN_STORY_QUIZ"]: 7, C["VAR_HOENN_STORY_BRICKS"]: 7})

# BLAINE at the stairs
t = talk_to(E, s, CIN, "EventScript_LabBlaine", f"{OUT}/b0.ss", presses=8, shots=f"{OUT}/blaine_wait")
show("BLAINE, not champion yet", t)
check("BLAINE waits for the champion title", E.getvar(f"{OUT}/b0.ss", V) == 1 and any("champion" in x for x in t))
s = E.poke(f"{OUT}/b0.ss", f"{OUT}/_4.ss", flags_on=[C["FLAG_IS_KANTO_CHAMPION"]])
t = talk_to(E, s, CIN, "EventScript_LabBlaine", f"{OUT}/b1.ss", presses=14, shots=f"{OUT}/blaine_open")
show("BLAINE, champion", t)
check("BLAINE steps aside", E.getvar(f"{OUT}/b1.ss", V) == 2)

# down the stairs: stand below the crater's mouth and walk up
g, n = map_of(CIN)
s = E.go(f"{OUT}/b1.ss", g, n, 40, 21, f"{OUT}/c0.ss")
E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/crater.png"])
s = E.steps(s, f"{OUT}/c1.ss", ["UP", ("wait", 200)])
w = E.where(s)
lg, ln = map_of(LAB)
check("the crater's stairs lead into the lab", w[0] == LAB)
print("   where:", w, "lab is", lg, ln)
E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/lab_arrive.png"])

# the scientists and ARIANA
t, won = battle_npc(E, s, LAB, 1, 6, f"{OUT}/s1.ss", shots=f"{OUT}/sci1")
show("scientist 1", t); check("beat scientist 1", won)
t, won = battle_npc(E, f"{OUT}/s1.ss", LAB, 10, 13, f"{OUT}/s2.ss", shots=f"{OUT}/sci2")
show("scientist 2", t); check("beat scientist 2", won)
t, won = battle_npc(E, f"{OUT}/s2.ss", LAB, 12, 10, f"{OUT}/a1.ss", post=12, shots=f"{OUT}/ariana")
show("ARIANA", t); check("beat ARIANA", won)
check("ARIANA ran (state 3)", E.getvar(f"{OUT}/a1.ss", V) == 3)
check("ARIANA's case: STAR PIECES", E.has_item(f"{OUT}/a1.ss", ITEM_STAR_PIECE))

# the terminal: FUJI's first page
s = E.go(f"{OUT}/a1.ss", lg, ln, 10, 3, f"{OUT}/t0.ss")
t = E.talk(s, f"{OUT}/t1.ss", face="UP", presses=8, shots=f"{OUT}/terminal")
show("terminal", t)
check("the terminal holds FUJI's first page", E.getflag(f"{OUT}/t1.ss", C["FLAG_HOENN_JOURNAL_PAGE_1"]))
t = E.talk(f"{OUT}/t1.ss", f"{OUT}/t2.ss", face="UP", presses=4)
show("terminal again", t)
check("then PROJECT: ARMOR's log", any("ARMOR" in x for x in t))

# the armored MEWTWO: balls first
s = E.give_item(f"{OUT}/t2.ss", f"{OUT}/m0.ss", ITEM_MASTER_BALL, 1, POCKET_POKE_BALLS)
s = E.give_item(s, f"{OUT}/m1.ss", ITEM_ULTRA_BALL, 1, POCKET_POKE_BALLS)
s = E.go(s, lg, ln, 13, 3, f"{OUT}/m2.ss")
t = E.talk(s, f"{OUT}/m3.ss", face="UP", presses=10, wait=150, shots=f"{OUT}/mewtwo")
show("MEWTWO wakes", t)
check("MEWTWO battle starts", E.where(f"{OUT}/m3.ss")[3])
lt, bd = E.s("gLastThrownBall"), E.s("gBallToDisplay")


def throw(state_in, state_out, ball, shots):
    """Back out to the action menu, make `ball` the last used ball, throw it with R."""
    cmds = [f"loadstate {state_in}"] + ["press B 2", "wait 40"] * 6 + ["wait 900"]
    cmds += [f"w16 {lt:x} {ball}", f"w16 {bd:x} {ball}", "wait 10", "press R 6", "wait 20"]
    E.run(cmds + [f"savestate {state_out}.pre"])
    return E.talk(f"{state_out}.pre", state_out, keys=["B"] * 16, wait=30, shots=shots)


t = throw(f"{OUT}/m3.ss", f"{OUT}/m4.ss", ITEM_MASTER_BALL, f"{OUT}/master")
show("MASTER BALL", t)
check("the armor deflects the MASTER BALL", any("deflected" in x for x in t))
check("the MASTER BALL is back in the bag", E.has_item(f"{OUT}/m4.ss", ITEM_MASTER_BALL))
check("still in battle", E.where(f"{OUT}/m4.ss")[3])
t = throw(f"{OUT}/m4.ss", f"{OUT}/m5.ss", ITEM_ULTRA_BALL, f"{OUT}/ultra")
show("ULTRA BALL", t)
check("an ULTRA BALL shatters", any("shattered" in x for x in t))
check("the ULTRA BALL is used up", not E.has_item(f"{OUT}/m5.ss", ITEM_ULTRA_BALL))

bt, still = E.fight(f"{OUT}/m5.ss", f"{OUT}/m6.ss", rounds=20, hp=1, guard=True, shots=f"{OUT}/ko", every=2)
show("knock it out", bt)
check("the armor cracks and MEWTWO teleports", any("cracked" in x for x in bt) and any("teleported" in x for x in bt))
check("the battle ends", not still)
t = E.talk(f"{OUT}/m6.ss", f"{OUT}/m7.ss", keys=["B"] * 8, wait=100, shots=f"{OUT}/after")
show("after", t)
check("armor broken, story done", E.getvar(f"{OUT}/m7.ss", V) == 4 and E.getflag(f"{OUT}/m7.ss", C["FLAG_HOENN_ARMOR_BROKEN"]))
check("the pod is empty", E.getflag(f"{OUT}/m7.ss", C["FLAG_HOENN_HIDE_ARMORED_MEWTWO"]))
E.run([f"loadstate {OUT}/m7.ss", "wait 30", f"shot {OUT}/lab_after.png"])

print("FAILURES:", FAIL or "none")
