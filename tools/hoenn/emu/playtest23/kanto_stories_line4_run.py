"""2.3 stories, Kanto line 4 (routes and side towns), first batch.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line4_run.py [lost|rails|diglett|route12|all]
K14 lost girl: PEWTER mother -> the girl + DUGTRIO in the tunnel -> battle -> VERMILION
    POKéMON CENTER -> TM106 -> home.
K13 off the rails: SAFFRON engineer -> SAFFRON gate -> GOLDENROD gate -> SAFFRON gate
    -> PORYGON battle (UP-GRADE).
K15 DIGLETT: ROUTE 11 foreman -> tunnel DIGLETT -> museum receptionist -> foreman:
    ROCKY HELMET + SOFT SAND.
ROUTE 12: the two fishermen are back on the pier.
K24 CLEFAIRY's ship (line 4b): MONDAY night CLEFAIRY -> the pile without a MOON STONE
    (needs line) -> with one: STARDUST x3 + CLEFAIRY DOLL. Screenshots + log in ~/emu/k4/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k4"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_LOST_TOLD", "FLAG_HOENN_LOST_FOUND", "FLAG_HOENN_LOST_DONE", "FLAG_HOENN_HIDE_LOST_CAVE",
            "FLAG_HOENN_HIDE_LOST_PC", "FLAG_HOENN_HIDE_LOST_HOME", "FLAG_HOENN_RAILS_TOLD", "FLAG_HOENN_RAILS_CHASE_1",
            "FLAG_HOENN_RAILS_CHASE_2", "FLAG_HOENN_RAILS_DONE", "FLAG_RETURNED_MACHINE_PART",
            "FLAG_HOENN_DIGLETT_TOLD", "FLAG_HOENN_DIGLETT_SEEN", "FLAG_HOENN_DIGLETT_MAP", "FLAG_HOENN_DIGLETT_DONE",
            "FLAG_HOENN_SHIP_TOLD", "FLAG_HOENN_SHIP_DONE")
FAIL = []
ITEM_MOON_STONE = 217  # include/constants/items.h


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def at(map_name, x, y, state, out, face, presses, shots=None):
    g, n = map_of(map_name)
    s = E.go(state, g, n, x, y, f"{OUT}/_at.ss")
    return E.talk(s, out, face=face, presses=presses, shots=shots)


def base():
    s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    return E.set_hour(s, f"{OUT}/_2.ss", 12)


def lost():
    s = base()
    t = talk_to(E, s, "PewterCity_House1_hns", "LostMother", f"{OUT}/l1.ss", presses=6, shots=f"{OUT}/lost_mom")
    show("mother", t)
    check("told", E.getflag(f"{OUT}/l1.ss", C["FLAG_HOENN_LOST_TOLD"]))
    t = at("DiglettsCave_Tunnel_hns", 46, 43, f"{OUT}/l1.ss", f"{OUT}/l2.ss", "RIGHT", 8, f"{OUT}/lost_cave")
    show("girl in the cave", t)
    bt, still = E.fight(f"{OUT}/l2.ss", f"{OUT}/l3.ss", rounds=30)
    show("DUGTRIO", bt)
    t = E.talk(f"{OUT}/l3.ss", f"{OUT}/l4.ss", presses=6, shots=f"{OUT}/lost_after")
    show("after", t)
    check("found", E.getflag(f"{OUT}/l4.ss", C["FLAG_HOENN_LOST_FOUND"]))
    t = talk_to(E, f"{OUT}/l4.ss", "VermilionCity_PokemonCenter_hns", "LostPhone", f"{OUT}/l5.ss", presses=10, shots=f"{OUT}/lost_pc")
    show("phone", t)
    check("done", E.getflag(f"{OUT}/l5.ss", C["FLAG_HOENN_LOST_DONE"]))
    check("TM106", any("SUPER FANG" in x or "TM106" in x for x in t))
    g, n = map_of("PewterCity_House1_hns")
    s = E.go(f"{OUT}/l5.ss", g, n, 7, 5, f"{OUT}/l6.ss")
    check("girl home", not E.getflag(s, C["FLAG_HOENN_HIDE_LOST_HOME"]))


def rails():
    s = E.poke(base(), f"{OUT}/r0.ss", flags_on=[C["FLAG_RETURNED_MACHINE_PART"]])
    t = talk_to(E, s, "SaffronCity_TrainStation_hns", "SaffronStation_EventScript_Nerd", f"{OUT}/r1.ss", presses=9)
    show("engineer", t)
    t = at("SaffronCity_TrainStation_hns", 138, 21, f"{OUT}/r1.ss", f"{OUT}/r2.ss", "UP", 5, f"{OUT}/rails_s1")
    show("SAFFRON gate", t)
    # (the engineer's last box is still closing in r1; the warp's B presses finish it)
    check("told", E.getflag(f"{OUT}/r2.ss", C["FLAG_HOENN_RAILS_TOLD"]))
    check("chase 1", E.getflag(f"{OUT}/r2.ss", C["FLAG_HOENN_RAILS_CHASE_1"]))
    t = at("GoldenrodCity_TrainStation_hns", 17, 21, f"{OUT}/r2.ss", f"{OUT}/r3.ss", "UP", 5, f"{OUT}/rails_g")
    show("GOLDENROD gate", t)
    check("chase 2", E.getflag(f"{OUT}/r3.ss", C["FLAG_HOENN_RAILS_CHASE_2"]))
    t = at("SaffronCity_TrainStation_hns", 138, 21, f"{OUT}/r3.ss", f"{OUT}/r4.ss", "UP", 6, f"{OUT}/rails_s2")
    show("caught", t)
    check("done", E.getflag(f"{OUT}/r4.ss", C["FLAG_HOENN_RAILS_DONE"]))
    bt, still = E.fight(f"{OUT}/r4.ss", f"{OUT}/r5.ss", rounds=30, shots=f"{OUT}/rails_battle")
    show("PORYGON", bt)
    check("PORYGON battle", any("PORYGON" in x for x in bt + t))


def diglett():
    s = base()
    t = talk_to(E, s, "Route11_hns", "Route11_EventScript_Engineer", f"{OUT}/d1.ss", presses=9)
    show("foreman", t)
    check("told", E.getflag(f"{OUT}/d1.ss", C["FLAG_HOENN_DIGLETT_TOLD"]))
    t = talk_to(E, f"{OUT}/d1.ss", "DiglettsCave_Tunnel_hns", "DiglettTunnel", f"{OUT}/d2.ss", presses=8, shots=f"{OUT}/dig_tunnel")
    show("DIGLETT", t)
    check("seen", E.getflag(f"{OUT}/d2.ss", C["FLAG_HOENN_DIGLETT_SEEN"]))
    t = talk_to(E, f"{OUT}/d2.ss", "PewterCity_Museum_1F_hns", "Museum_1F_EventScript_Receptionist", f"{OUT}/d3.ss", presses=5)
    show("museum", t)
    check("map", E.getflag(f"{OUT}/d3.ss", C["FLAG_HOENN_DIGLETT_MAP"]))
    t = talk_to(E, f"{OUT}/d3.ss", "Route11_hns", "Route11_EventScript_Engineer", f"{OUT}/d4.ss", presses=12, shots=f"{OUT}/dig_end")
    show("foreman reroutes", t)
    check("done", E.getflag(f"{OUT}/d4.ss", C["FLAG_HOENN_DIGLETT_DONE"]))
    check("ROCKY HELMET", any("ROCKY HELMET" in x for x in t))


def route12():
    s = base()
    t = talk_to(E, s, "Route12_hns", "Route12_EventScript_NewFisher", f"{OUT}/f1.ss", presses=4, shots=f"{OUT}/r12")
    show("ROUTE 12 fisherman", t)
    check("fisherman reachable", bool(t))


def ship():
    s = E.set_weekday(base(), f"{OUT}/s0.ss", 1)  # MONDAY
    s = E.set_hour(s, f"{OUT}/s0b.ss", 22)
    t = at("MtMoon_Outside_hns", 14, 22, s, f"{OUT}/s1.ss", "LEFT", 8, f"{OUT}/ship_clefairy")
    show("CLEFAIRY", t)
    t = at("MtMoon_Outside_hns", 14, 22, f"{OUT}/s1.ss", f"{OUT}/s2.ss", "DOWN", 6, f"{OUT}/ship_needs")
    show("pile, no stone", t)
    check("told", E.getflag(f"{OUT}/s2.ss", C["FLAG_HOENN_SHIP_TOLD"]))
    check("not done without a stone", not E.getflag(f"{OUT}/s2.ss", C["FLAG_HOENN_SHIP_DONE"]))
    s = E.give_item(f"{OUT}/s2.ss", f"{OUT}/s3.ss", ITEM_MOON_STONE)
    t = at("MtMoon_Outside_hns", 14, 22, s, f"{OUT}/s4.ss", "DOWN", 14, f"{OUT}/ship_done")
    show("pile, stone", t)
    check("done", E.getflag(f"{OUT}/s4.ss", C["FLAG_HOENN_SHIP_DONE"]))
    check("STARDUST", any("STARDUST" in x for x in t))


which = sys.argv[1] if len(sys.argv) > 1 else "all"
for name, fn in (("lost", lost), ("rails", rails), ("diglett", diglett), ("route12", route12), ("ship", ship)):
    if which in (name, "all"):
        fn()
print("FAILURES:", FAIL or "none")
