"""DUKE's own sprites (Dec 22 2026): the CYCLING ROAD gang's leader in ROUTE 18's gate.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/duke_sprite_run.py
Pokes a winning time, so talking to him starts the battle. Takes a picture of him from
every side he can face, the battle's opening and the fight's end, and of the ordinary
BIKER in ROUTE 16's gate, who must not change. Run it in a folder with an older ROM for
the "before" pictures (his graphics check fails there).
Screenshots in ./duke/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, spots_next_to

OUT = "duke"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf", cwd=os.getcwd())
C = resolve("FLAG_HOENN_CYCLE_DONE", "VAR_HOENN_CYCLE_BEST")
GFX_DUKE = 563  # OBJ_EVENT_GFX_DUKE (include/constants/event_objects.h)
FINISH, START = "Gate_FuchsiaCity_Route18_hns", "Gate_CeladonCity_Route16_hns"
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def graphics(state):
    """The graphics ids of the objects on the map (gObjectEvents, 0x24 bytes each; u16 at +4)."""
    words = E.read_words(state, E.s("gObjectEvents"), 16 * 9)
    raw = b"".join(w.to_bytes(4, "little") for w in words)
    return [int.from_bytes(raw[i * 36 + 4:i * 36 + 6], "little") for i in range(16) if raw[i * 36] & 1]


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(E.set_battle_style(s, f"{OUT}/_s.ss"), f"{OUT}/_2.ss", 12)
s = E.heal(E.set_weekday(s, f"{OUT}/_3.ss", "SAT"), f"{OUT}/_4.ss")
g, m = map_of(FINISH)
room = E.go(s, g, m, 6, 6, f"{OUT}/_room.ss")
E.run([f"loadstate {room}", "wait 30", f"shot {OUT}/room.png"])
print("objects:", graphics(room))
check("DUKE's own graphics", GFX_DUKE in graphics(room))

# He turns to face you from each side.
for px, py, key in spots_next_to(FINISH, 3, 4):
    side = E.go(s, g, m, px, py, f"{OUT}/_side.ss")
    texts = E.talk(side, f"{OUT}/_side2.ss", face=key, presses=1, shots=f"{OUT}/face_{key}")
    check(f"talks when you face {key}", any("battles me" in t for t in texts))

# A winning time: he battles you.
won = E.poke(s, f"{OUT}/_won.ss", vars_={C["VAR_HOENN_CYCLE_BEST"]: 500})
near = E.go(won, g, m, 4, 4, f"{OUT}/_near.ss")
E.run([f"loadstate {near}", "press LEFT 6", "wait 20", "press A 4", "wait 120", "press A 4", "wait 120",
       "press A 4"] + [c for i in range(12) for c in ("wait 40", f"shot {OUT}/battle_{i:02d}.png")]
      + [f"savestate {OUT}/_b0.ss"])
cur, still = f"{OUT}/_b0.ss", True
for k in range(16):
    texts, still = E.fight(cur, f"{OUT}/_b{k + 1}.ss", rounds=30, hp=1, guard=True,
                           shots=f"{OUT}/fight{k:02d}", every=2)
    cur = f"{OUT}/_b{k + 1}.ss"
    if not still:
        break
E.talk(cur, f"{OUT}/_end.ss", presses=6, shots=f"{OUT}/after")
check("battle ends and the story goes on", not still and E.getflag(f"{OUT}/_end.ss", C["FLAG_HOENN_CYCLE_DONE"]))

g, m = map_of(START)
start = E.go(s, g, m, 5, 5, f"{OUT}/_start.ss")
E.run([f"loadstate {start}", "wait 30", f"shot {OUT}/starter.png"])
check("the starter is an ordinary BIKER", 404 in graphics(start) and GFX_DUKE not in graphics(start))
print("FAILURES:", FAIL or "none")
