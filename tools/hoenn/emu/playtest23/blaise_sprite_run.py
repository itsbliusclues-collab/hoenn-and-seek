"""BLAISE's own sprites (H50, Dec 22): EXPERT M in red robes, gray hair and beard.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/blaise_sprite_run.py
Talks to him from all four sides (he turns to face you), at noon and at night, then
starts his battle for his battle picture. It checks that he's there and that the battle
starts; the colors are for your eyes: <when>_<side>_1.png and battle_*.png in ~/emu/blaise/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, objects

OUT = "blaise"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_GRANDPA", "FLAG_HOENN_HIDE_GRANDPA", "FLAG_HOENN_STAMP_GYM_4",
            "FLAG_RECEIVED_TM_OVERHEAT", "TRAINER_FLANNERY_1", "HOENN_TRAINER_FLAGS_START",
            "HOENN_TRAINERS_START", "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT")
FLANNERY_BEATEN = C["HOENN_TRAINER_FLAGS_START"] + C["TRAINER_FLANNERY_1"] - C["HOENN_TRAINERS_START"]
GYM = "LavaridgeTown_Gym_1F"
HIM = next(o for o in objects(GYM) if "EventScript_Grandpa" in str(o[4]))
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def at(state, x, y, name):
    g, n = map_of(GYM)
    return E.go(state, g, n, x, y, f"{OUT}/{name}.ss")


s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_DISABLE_TRAINERS"], C["FLAG_HOENN_STAMP_GYM_4"],
                                        C["FLAG_RECEIVED_TM_OVERHEAT"], FLANNERY_BEATEN],
           flags_off=[0x1F3], vars_={C["VAR_REPEL_STEP_COUNT"]: 250})
s = E.set_weekday(s, f"{OUT}/_3.ss", "WED")
x, y = HIM[2], HIM[3]
for when, hour in (("day", 12), ("night", 22)):
    t = E.set_hour(s, f"{OUT}/{when}.ss", hour)
    for side, dx, dy, face in (("left", -1, 0, "RIGHT"), ("below", 0, 1, "UP"),
                               ("above", 0, -1, "DOWN"), ("right", 1, 0, "LEFT")):
        g = at(t, x + dx, y + dy, f"{when}_{side}")
        if side == "left":
            check(f"BLAISE is in the GYM ({when})", not E.getflag(g, C["FLAG_HOENN_HIDE_GRANDPA"]))
            E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/{when}.png"])
        text = E.talk(g, f"{OUT}/{when}_{side}_t.ss", face=face, presses=1, shots=f"{OUT}/{when}_{side}")
        print("    ", when, side, [z[:60] for z in text])

# His battle: WATCHED (5) offers it again with a YES/NO box.
b = E.poke(E.set_hour(s, f"{OUT}/b0.ss", 12), f"{OUT}/b1.ss", vars_={C["VAR_HOENN_STORY_GRANDPA"]: 5})
b = at(b, x - 1, y, "b2")
E.run([f"loadstate {b}", "press RIGHT 2", "wait 20"] + ["press A 4", "wait 110"] * 3 +
      [f"savestate {OUT}/b3.ss"])
cmds = [f"loadstate {OUT}/b3.ss"]
for i in range(16):
    cmds += ["wait 40", f"shot {OUT}/battle_{i:02d}.png"]
E.run(cmds + [f"savestate {OUT}/b4.ss"])
check("the battle starts", bool(E.where(f"{OUT}/b4.ss")[3]))
print("FAILED:" if FAIL else "ALL OK", FAIL or "")
sys.exit(bool(FAIL))
