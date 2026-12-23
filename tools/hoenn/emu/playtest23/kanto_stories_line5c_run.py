"""2.3 stories, Kanto line 5c: K5 Under the MANSION (one MEWTWO, PROJECT: M; Dec 12).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line5c_run.py
After K4 (CINNABAR rebuilt): BLAINE at the crater's stairs waits for the KANTO
champion title, then for the PROJECT: M page from GIOVANNI's safe, then steps
aside; the lab's two scientists; the terminal's journal page and log; KESSLER at
the back with the armored MEWTWO beside him (talking to MEWTWO first sends you to
him); beating him, he orders MEWTWO to attack: run (it steps back), talk to
KESSLER (it attacks again), run again, then talk to MEWTWO: a MASTER BALL bounces
back into the bag, an ULTRA BALL is lost, and a knockout breaks the armor: the
armored sprite flashes white and turns into MEWTWO's own, KESSLER begs it to
protect him and it teleports away; JENNY takes KESSLER in (3 STAR PIECES). Then the
cameo over the crater on the next arrival, and CERULEAN CAVE's MEWTWO (no pages
needed). A save that caught MEWTWO before 2.3: KESSLER alone, JENNY, and
its MEWTWO trusts you. Screenshots + log in ~/emu/k5c/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to, battle_npc

OUT = "k5c"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_BRICKS", "VAR_HOENN_STORY_QUIZ", "VAR_HOENN_STORY_LAB", "FLAG_BADGE16_GET",
            "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_ARMOR_BROKEN", "FLAG_HOENN_JOURNAL_PAGE_1",
            "FLAG_HOENN_HIDE_ARMORED_MEWTWO", "FLAG_HIDE_CINNABAR_BLUE", "FLAG_HOENN_SAFE_OPEN",
            "FLAG_HOENN_HIDE_LAB_CHIEF", "FLAG_HOENN_HIDE_LAB_JENNY", "FLAG_HOENN_MEWTWO_FREED_SEEN",
            "FLAG_HOENN_HIDE_MEWTWO", "FLAG_HOENN_CAUGHT_MEWTWO", "FLAG_HOENN_MEWTWO_TRUSTS")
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




def fight_until_end(state_in, state_out, hp=None, shots=None, stop=("defeated", "teleported")):
    """Win a battle one round at a time, stop at the last knockout's text ("defeated"
    for a trainer, "teleported" for the armored MEWTWO), then read the rest with B so
    the after-battle script's text isn't mashed away. Returns (texts, still_in_battle)."""
    E.steps(state_in, state_out, [])
    texts = []
    for k in range(120):
        E.unstick_party(state_out)
        bt, still = E.fight(state_out, state_out, rounds=1, hp=hp, guard=True, shots=shots and f"{shots}_{k}", every=1)
        texts += bt
        if not still or any(w in x for x in bt for w in stop):
            break
    E.steps(state_out, state_out + ".pre", [])
    texts += E.talk(state_out, state_out, keys=["B"] * 30, wait=110, shots=shots and f"{shots}_end")
    return texts, E.where(state_out)[3]


def kessler_frames(state_in, presses):
    """Read the scene with B and return the distinct frames KESSLER's sprite shows, in
    order: the frame its animation is on, found through gSprites (the sprite whose
    animations are sAnimTable_Kessler), until he's gone."""
    size, frames = 0x44, []
    base, table = E.s("gSprites"), E.s("sAnimTable_Kessler")
    cmds = [f"loadstate {state_in}"]
    for i in range(presses):
        cmds += ["press B 4", "wait 110"] + [f"r32 {base + n * size + o:x}" for n in range(64) for o in (0x08, 0x28)]
    vals = [int(l.split(": ")[1], 16) for l in E.run(cmds)]
    for i in range(presses):
        for n in range(64):
            anims, word = vals[(i * 64 + n) * 2:(i * 64 + n) * 2 + 2]
            if anims == table:
                anim, cmd = (word >> 16) & 0xFF, word >> 24  # animNum, animCmdIndex
                script = E.read_words(state_in, table + 4 * anim, 1)[0]
                frame = E.read_words(state_in, script + 4 * cmd, 1)[0] & 0xFFFF
                if not frames or frames[-1] != frame:
                    frames.append(frame)
    return frames


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_battle_style(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_2b.ss")  # SET: no "switch?" prompts
s = E.poke(s, f"{OUT}/_3.ss", flags_on=[C["FLAG_BADGE16_GET"], C["FLAG_HIDE_CINNABAR_BLUE"]],
           flags_off=[C["FLAG_IS_KANTO_CHAMPION"], C["FLAG_HOENN_SAFE_OPEN"]],
           vars_={C["VAR_HOENN_STORY_QUIZ"]: 7, C["VAR_HOENN_STORY_BRICKS"]: 7})
FRESH = s

# BLAINE at the stairs: champion, then the page
t = talk_to(E, s, CIN, "EventScript_LabBlaine", f"{OUT}/b0.ss", presses=8, shots=f"{OUT}/blaine_wait")
show("BLAINE, not champion yet", t)
check("BLAINE waits for the champion title", E.getvar(f"{OUT}/b0.ss", V) == 1 and any("champion" in x for x in t))
s = E.poke(f"{OUT}/b0.ss", f"{OUT}/_4.ss", flags_on=[C["FLAG_IS_KANTO_CHAMPION"]])
t = talk_to(E, s, CIN, "EventScript_LabBlaine", f"{OUT}/b1.ss", presses=10, shots=f"{OUT}/blaine_noname")
show("BLAINE, champion, no page", t)
check("BLAINE wants a name: JENNY in VIRIDIAN", E.getvar(f"{OUT}/b1.ss", V) == 1 and any("VIRIDIAN" in x for x in t))
s = E.poke(f"{OUT}/b1.ss", f"{OUT}/_5.ss", flags_on=[C["FLAG_HOENN_SAFE_OPEN"]])
t = talk_to(E, s, CIN, "EventScript_LabBlaine", f"{OUT}/b2.ss", presses=18, shots=f"{OUT}/blaine_open")
show("BLAINE, champion with the page", t)
check("BLAINE tells it: PROJECT: M, MEW's DNA, the fire", any("PROJECT: M" in x for x in t) and any("DNA" in x for x in t) and any("smoke" in x for x in t))
check("BLAINE calls JENNY and steps aside", E.getvar(f"{OUT}/b2.ss", V) == 2 and any("JENNY" in x for x in t))

# down the stairs: stand below the crater's mouth and walk up
g, n = map_of(CIN)
s = E.go(f"{OUT}/b2.ss", g, n, 40, 21, f"{OUT}/c0.ss")
E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/crater.png"])
s = E.steps(s, f"{OUT}/c1.ss", ["UP", ("wait", 200)])
w = E.where(s)
lg, ln = map_of(LAB)
check("the crater's stairs lead into the lab", w[0] == LAB)
E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/lab_arrive.png"])

# the scientists
t, won = battle_npc(E, s, LAB, 1, 6, f"{OUT}/s1.ss", shots=f"{OUT}/sci1")
show("scientist 1", t); check("beat scientist 1", won)
t, won = battle_npc(E, f"{OUT}/s1.ss", LAB, 14, 13, f"{OUT}/s2.ss", shots=f"{OUT}/sci2")
show("scientist 2", t); check("beat scientist 2", won)

# the terminal: FUJI's first page, then PROJECT: M's log
s = E.go(f"{OUT}/s2.ss", lg, ln, 10, 3, f"{OUT}/t0.ss")
t = E.talk(s, f"{OUT}/t1.ss", face="UP", presses=8, shots=f"{OUT}/terminal")
show("terminal", t)
check("the terminal holds FUJI's first page (MEW's DNA)", E.getflag(f"{OUT}/t1.ss", C["FLAG_HOENN_JOURNAL_PAGE_1"]) and any("DNA" in x for x in t))
t = E.talk(f"{OUT}/t1.ss", f"{OUT}/t2.ss", face="UP", presses=4)
show("terminal again", t)
check("then PROJECT: M's log (secured the night of the fire)", any("PROJECT: M" in x for x in t) and any("fire" in x for x in t))

# MEWTWO first: KESSLER stops you
s = E.go(f"{OUT}/t2.ss", lg, ln, 14, 2, f"{OUT}/k0.ss")
t = E.talk(s, f"{OUT}/k1.ss", face="LEFT", presses=4, shots=f"{OUT}/mewtwo_first")
show("MEWTWO before KESSLER", t)
check("KESSLER: go through me (no battle)", any("through me" in x for x in t) and not E.where(f"{OUT}/k1.ss")[3] and E.getvar(f"{OUT}/k1.ss", V) == 2)

# KESSLER sees you once you're right in front of him (sight 1)
s = E.go(f"{OUT}/k1.ss", lg, ln, 12, 5, f"{OUT}/k2.ss")
E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/kessler_and_mewtwo.png"])
s = E.steps(s, f"{OUT}/k3.ss", ["UP", ("wait", 40)])
check("not spotted two tiles away", not E.where(s)[3] and E.where(s)[1:3] == (12, 4))
s = E.steps(s, f"{OUT}/k3.ss", ["UP", ("wait", 120)])
t = E.talk(s, f"{OUT}/k4.ss", keys=["A"] * 6, wait=120, shots=f"{OUT}/kessler")
show("KESSLER spots you", t)
check("KESSLER's battle starts", E.where(f"{OUT}/k4.ss")[3])
bt, still = fight_until_end(f"{OUT}/k4.ss", f"{OUT}/k5.ss", hp=1)
show("KESSLER's battle and after", bt)
check("beat KESSLER", any("defeated" in x for x in bt))
t = bt
E.steps(f"{OUT}/k5.ss", f"{OUT}/k6.ss", [("wait", 300)])
check("he orders MEWTWO to attack", any("Attack!" in x for x in t) and E.getvar(f"{OUT}/k6.ss", V) == 3)
check("the MEWTWO battle starts", E.where(f"{OUT}/k6.ss")[3])

# run from it: it steps back; KESSLER sends it again; run again
def run_away(state_in, tag):
    E.run([f"loadstate {state_in}", "wait 300", "press B 2", "wait 300", "press B 2", "wait 300", f"w16 {E.s('gBattleMons') + 6:x} 999", "wait 2", f"savestate {OUT}/{tag}0.ss"])
    s = E.steps(f"{OUT}/{tag}0.ss", f"{OUT}/{tag}1.ss", [("B", 2), ("wait", 30), ("DOWN", 2), ("RIGHT", 2), ("A", 4), ("wait", 300)])
    return E.talk(s, f"{OUT}/{tag}2.ss", keys=["B"] * 6, wait=120, shots=f"{OUT}/{tag}")


t = run_away(f"{OUT}/k6.ss", "r")
show("ran", t)
check("ran: MEWTWO steps back to his side, state 3", any("Running already" in x for x in t) and not E.where(f"{OUT}/r2.ss")[3]
      and E.getvar(f"{OUT}/r2.ss", V) == 3 and not E.getflag(f"{OUT}/r2.ss", C["FLAG_HOENN_ARMOR_BROKEN"]))
t = E.talk(f"{OUT}/r2.ss", f"{OUT}/r3a.ss", face="UP", presses=4, wait=150)
show("KESSLER after", t)
check("KESSLER sends it again", any("Again!" in x for x in t) and E.where(f"{OUT}/r3a.ss")[3])
t = run_away(f"{OUT}/r3a.ss", "q")
check("ran again", not E.where(f"{OUT}/q2.ss")[3] and E.getvar(f"{OUT}/q2.ss", V) == 3)
E.steps(f"{OUT}/q2.ss", f"{OUT}/r3.ss", [])

# the armored MEWTWO: balls first
s = E.give_item(f"{OUT}/r3.ss", f"{OUT}/m0.ss", ITEM_MASTER_BALL, 1, POCKET_POKE_BALLS)
s = E.give_item(s, f"{OUT}/m1.ss", ITEM_ULTRA_BALL, 1, POCKET_POKE_BALLS)
s = E.go(s, lg, ln, 14, 2, f"{OUT}/m2.ss")
t = E.talk(s, f"{OUT}/m3.ss", face="LEFT", presses=10, wait=150, shots=f"{OUT}/mewtwo")
show("MEWTWO, talked to", t)
check("MEWTWO battle starts again", E.where(f"{OUT}/m3.ss")[3])
lt, bd = E.s("gLastThrownBall"), E.s("gBallToDisplay")


def throw(state_in, state_out, ball, shots):
    """Back out to the action menu, make `ball` the last used ball, throw it with R.
    LAPRAS gets its HP back first: if MEWTWO's turn knocks it out, the B presses
    answer "Use next POKéMON?" with No, and that runs from the battle."""
    cmds = [f"loadstate {state_in}"] + ["press B 2", "wait 40"] * 6 + ["wait 900"]
    cmds += [f"w16 {E.s('gBattleMons') + 42:x} 400", f"w32 {E.s('gBattleMons') + 80:x} 0"]
    cmds += [f"w16 {lt:x} {ball}", f"w16 {bd:x} {ball}", "wait 10", "press R 6", "wait 20"]
    E.run(cmds + [f"savestate {state_out}.pre"])
    return E.talk(f"{state_out}.pre", state_out, keys=["B"] * 16, wait=30, shots=shots)


t = throw(f"{OUT}/m3.ss", f"{OUT}/m4.ss", ITEM_MASTER_BALL, f"{OUT}/master")
show("MASTER BALL", t)
check("the armor deflects the MASTER BALL", any("deflected" in x for x in t))
check("the MASTER BALL is back in the bag", E.has_item(f"{OUT}/m4.ss", ITEM_MASTER_BALL))
t = throw(f"{OUT}/m4.ss", f"{OUT}/m5.ss", ITEM_ULTRA_BALL, f"{OUT}/ultra")
show("ULTRA BALL", t)
check("an ULTRA BALL shatters", any("shattered" in x for x in t))
check("the ULTRA BALL is used up", not E.has_item(f"{OUT}/m5.ss", ITEM_ULTRA_BALL))

bt, still = fight_until_end(f"{OUT}/m5.ss", f"{OUT}/m6.ss", hp=1, shots=f"{OUT}/ko")
show("knock it out", bt)
check("the armor cracks and MEWTWO teleports", any("cracked" in x for x in bt) and any("teleported" in x for x in bt))
check("the battle ends", not still)
t = bt
E.steps(f"{OUT}/m6.ss", f"{OUT}/m7.ss", [])
show("after: MEWTWO, KESSLER, JENNY", t)
check("KESSLER: protect me!", any("Protect me" in x for x in t))
check("then it's gone at once", any("MEWTWO is gone" in x for x in t))
# the flash: frames from the end of the battle on
cmds = [f"loadstate {OUT}/m6.ss.pre"]
for i in range(70):
    cmds += ["press B 2", "wait 4", f"shot {OUT}/flash_{i:02d}.png"]
E.run(cmds)
frames = kessler_frames(f"{OUT}/m6.ss.pre", 30)
print("     his sprite's frames:", frames)
check("KESSLER faces right (frame 9) to MEWTWO, then down (frame 0) for JENNY", 9 in frames and frames[-1] == 0)
check("JENNY arrives: BLAINE told her", any("BLAINE told me" in x for x in t))
check("JENNY arrests KESSLER: PROJECT: M", any("coming with me" in x for x in t))
check("JENNY: last file closed", any("closed now" in x for x in t))
check("armor broken, story done", E.getvar(f"{OUT}/m7.ss", V) == 4 and E.getflag(f"{OUT}/m7.ss", C["FLAG_HOENN_ARMOR_BROKEN"]))
check("MEWTWO, KESSLER and JENNY gone", E.getflag(f"{OUT}/m7.ss", C["FLAG_HOENN_HIDE_ARMORED_MEWTWO"])
      and E.getflag(f"{OUT}/m7.ss", C["FLAG_HOENN_HIDE_LAB_CHIEF"]) and E.getflag(f"{OUT}/m7.ss", C["FLAG_HOENN_HIDE_LAB_JENNY"]))
check("KESSLER's desk: STAR PIECES", E.has_item(f"{OUT}/m7.ss", ITEM_STAR_PIECE))
E.run([f"loadstate {OUT}/m7.ss", "wait 30", f"shot {OUT}/lab_after.png"])
t = E.talk(E.go(f"{OUT}/m7.ss", lg, ln, 10, 3, f"{OUT}/t3.ss"), f"{OUT}/t4.ss", face="UP", presses=4)
show("terminal after", t)
check("terminal: ESCAPED", any("ESCAPED" in x for x in t))

# the cameo on the next arrival on CINNABAR, then CERULEAN CAVE (no pages)
w = E.go(f"{OUT}/m7.ss", g, n, 37, 23, f"{OUT}/cam0.ss")
t = E.talk(w, f"{OUT}/cam1.ss", keys=["A"] * 10, wait=120, shots=f"{OUT}/cameo")
show("cameo", t)
check("the cameo: MEWTWO over the crater, toward CERULEAN", any("crater" in x for x in t) and any("CERULEAN" in x for x in t)
      and E.getflag(f"{OUT}/cam1.ss", C["FLAG_HOENN_MEWTWO_FREED_SEEN"]))
cg, cn = map_of("CeruleanCave_B2F_hns")
s = E.go(f"{OUT}/cam1.ss", cg, cn, 8, 16, f"{OUT}/cave.ss")
check("CERULEAN CAVE's MEWTWO is out with no pages", not E.getflag(s, C["FLAG_HOENN_HIDE_MEWTWO"]))
E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/cave.png"])

# a save that caught MEWTWO before 2.3: KESSLER alone, JENNY
s = E.poke(FRESH, f"{OUT}/o0.ss", flags_on=[C["FLAG_IS_KANTO_CHAMPION"], C["FLAG_HOENN_SAFE_OPEN"], C["FLAG_HOENN_CAUGHT_MEWTWO"]],
           flags_off=[C["FLAG_HOENN_MEWTWO_TRUSTS"]], vars_={V: 2})
s = E.go(s, lg, ln, 12, 5, f"{OUT}/o1.ss")
check("old save: no MEWTWO beside him", E.getflag(s, C["FLAG_HOENN_HIDE_ARMORED_MEWTWO"]))
check("old save: its MEWTWO trusts you (it never wore the armor)", E.getflag(s, C["FLAG_HOENN_MEWTWO_TRUSTS"]))
s = E.steps(s, f"{OUT}/o2.ss", ["UP", "UP", ("wait", 120)])
t = E.talk(s, f"{OUT}/o3.ss", keys=["A"] * 6, wait=120)
t, still = fight_until_end(f"{OUT}/o3.ss", f"{OUT}/o4.ss", hp=1, shots=f"{OUT}/old")
E.steps(f"{OUT}/o4.ss", f"{OUT}/o5.ss", [])
show("old save: KESSLER and JENNY", t)
check("old save: a trainer walked off with it", any("walked off" in x for x in t))
check("old save: JENNY takes him in, story done, armor never broken", any("coming with me" in x for x in t)
      and E.getvar(f"{OUT}/o5.ss", V) == 4 and not E.getflag(f"{OUT}/o5.ss", C["FLAG_HOENN_ARMOR_BROKEN"]))
t = E.talk(E.go(f"{OUT}/o5.ss", lg, ln, 10, 3, f"{OUT}/o6.ss"), f"{OUT}/o7.ss", face="UP", presses=10)
show("old save: terminal", t)
check("old save: terminal says a trainer caught it", any("CERULEAN CAVE" in x for x in t))

print("FAILURES:", FAIL or "none")
