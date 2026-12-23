"""Screenshots of GORDON's and NELL's recolored sprites (Dec 22 2026, 2.3 K12).

GORDON at his ROUTE 23 camp on a SATURDAY and his battle intro, then ROUTE 2's
house after he retires (him, NELL and both TAUROS at once) and NELL's battle
intro. Run from the harness directory (tools/hoenn/emu/setup.sh makes ~/emu):
    python3 <repo>/tools/hoenn/emu/gordon_nell/shots.py
Writes gn/*.png; pick the frames for the grid by eye. GORDON's four battles
themselves are tested by playtest23/kanto_stories_line4_run.py gordon.
"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from pt import Emu, map_of, objects, resolve, spots_next_to

E = Emu("pt.gba", "pt.elf")
os.makedirs(os.path.join(E.cwd, "gn"), exist_ok=True)
C = resolve("FLAG_BADGE16_GET", "VAR_HOENN_STORY_GORDON", "FLAG_HOENN_WEEKLY_GORDON")

s = E.set_hour(E.start_clock(E.menu("pt/base.ss", "gn/_m.ss"), "gn/_c.ss"), "gn/_h.ss", 12)
sat = E.poke(E.set_weekday(s, "gn/_d.ss", 6), "gn/sat.ss", flags_on=[C["FLAG_BADGE16_GET"]])


def visit(name, state, map_name, script, presses):
    """Stand next to the person, take the map shot, then talk into the battle."""
    o = next(o for o in objects(map_name) if script in str(o[4]))
    g, n = map_of(map_name)
    for x, y, key in spots_next_to(map_name, o[2], o[3]):
        s = E.go(state, g, n, x, y, f"gn/{name}_w.ss")
        if E.where(s)[1:3] == (x, y):
            break
    E.steps(s, f"gn/{name}_w2.ss", [("wait", 60), ("shot", f"gn/{name}_map.png")])
    texts = E.talk(f"gn/{name}_w2.ss", f"gn/{name}_t.ss", face=key, keys=["A"] * presses, wait=45,
                   shots=f"gn/{name}_talk")
    print(name, (x, y, key), "in battle:", E.where(f"gn/{name}_t.ss")[3])
    for t in texts:
        print("   ", t[:120])


visit("gordon", sat, "Route23_hns", "GordonCamp", 18)
home = E.poke(sat, "gn/home.ss", vars_={C["VAR_HOENN_STORY_GORDON"]: 6})
visit("gordon_home", home, "Route2_House_hns", "GordonHome", 3)
visit("nell", home, "Route2_House_hns", "GordonGranddaughter", 14)
