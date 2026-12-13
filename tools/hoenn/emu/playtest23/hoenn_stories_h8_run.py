"""2.3 stories, Hoenn line 8: the glassblower's orders (H47), the meteorite thief (H48),
ROXANNE's field trip (H49).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h8_run.py [glass|meteor|trip|all]
H47: the glassblower offers an order (WHITE FLUTE for LILYCOVE) -> again: "carrying" ->
     the wrong customer says her own line -> LILYCOVE's woman takes it -> he pays 100 ash ->
     no second order this week -> (poked: four done, MOSSDEEP's order) -> the fifth gives
     the GLASS ORNAMENT.
H48: COZMO (meteorite delivered) says it vanished -> the SOLROCK in METEOR FALLS 1F:
     YES = the meteorite, it floats off -> COZMO takes it back: TM121 + COMET SHARD.
     The other way: NO = left with it -> COZMO: the same reward, and the SOLROCK stays.
H49: ROXANNE at her ROUTE 114 spot on SATURDAY asks -> her student in METEOR FALLS ->
     the crater, the pebble and the crystal -> ROXANNE: HARD STONE + SMOOTH ROCK.
Screenshots + log in ~/emu/h8/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids

OUT = "h8"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_GLASS_WORKSHOP_STATE", "VAR_ASH_GATHER_COUNT", "VAR_HOENN_GLASS_ORDER", "VAR_HOENN_GLASS_DONE",
            "FLAG_HOENN_WEEKLY_GLASS_ORDER", "FLAG_HOENN_GLASS_ORNAMENT",
            "VAR_HOENN_STORY_METEOR", "FLAG_HOENN_HIDE_METEOR_SOLROCK", "FLAG_HOENN_METEORITE_DELIVERED",
            "FLAG_HOENN_TRIP_TOLD", "FLAG_HOENN_TRIP_ROCK_1", "FLAG_HOENN_TRIP_DONE", "FLAG_HOENN_HIDE_TRIP_STUDENT",
            "FLAG_HOENN_STAMP_GYM_1", "FLAG_HOENN_WEEKEND_SPOT_ROXANNE", "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT")
C.update(item_ids("ITEM_METEORITE", "ITEM_TM121", "ITEM_COMET_SHARD", "ITEM_HARD_STONE", "ITEM_SMOOTH_ROCK"))
FAIL = []
FALLS = "MeteorFalls_1F_1R"


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def idle(state):
    a = E.s("sGlobalScriptContextStatus")
    w = E.read_words(state, a & ~3, 1)[0]
    sh = (a & 3) * 8
    return ((w >> sh) & 0xFF, (w >> (sh + 8)) & 0xFF) == (2, 0)


def settle(state, tries=8):
    for i in range(tries):
        if idle(state):
            return state
        out = state.replace(".ss", f"_s{i}.ss")
        E.talk(state, out, keys=["B"] * 3)
        state = out
    return state


def at(state, mapname, x, y, name):
    g, n = map_of(mapname)
    return E.go(state, g, n, x, y, f"{OUT}/{name}.ss")


def base():
    s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_DISABLE_TRAINERS"]], flags_off=[0x1F3],
               vars_={C["VAR_REPEL_STEP_COUNT"]: 250})
    return E.set_hour(s, f"{OUT}/_3.ss", 12)


def talk_glass(s, tag, presses=8):
    g = at(s, "Route113_GlassWorkshop", 2, 4, tag + "g")
    t = E.talk(g, f"{OUT}/{tag}.ss", face="UP", presses=presses, shots=f"{OUT}/{tag}")
    return settle(f"{OUT}/{tag}.ss"), t


def glass():
    s = E.poke(base(), f"{OUT}/g0.ss", vars_={C["VAR_GLASS_WORKSHOP_STATE"]: 2, C["VAR_ASH_GATHER_COUNT"]: 50})
    s, t = talk_glass(s, "g1")
    show("order offered", t)
    check("he offers the WHITE FLUTE for LILYCOVE", any("WHITE FLUTE" in x and "LILYCOVE" in x for x in t))
    check("order taken: customer 1", E.getvar(s, C["VAR_HOENN_GLASS_ORDER"]) == 1)
    check("weekly flag set", E.getflag(s, C["FLAG_HOENN_WEEKLY_GLASS_ORDER"]))
    s, t = talk_glass(s, "g2", presses=4)
    show("again", t)
    check("he reminds you of the order", any("LILYCOVE" in x for x in t))
    # the wrong customer: MOSSDEEP's woman says her own line
    t = talk_to(E, s, "MossdeepCity", "MossdeepCity_EventScript_Woman", f"{OUT}/g3.ss", presses=4)
    show("wrong customer", t)
    s = settle(f"{OUT}/g3.ss")
    check("the wrong customer keeps her own line", E.getvar(s, C["VAR_HOENN_GLASS_ORDER"]) == 1)
    t = talk_to(E, s, "LilycoveCity", "LilycoveCity_EventScript_Woman2", f"{OUT}/g4.ss", presses=8, shots=f"{OUT}/lilycove")
    show("LILYCOVE's woman", t)
    s = settle(f"{OUT}/g4.ss")
    check("delivered", E.getvar(s, C["VAR_HOENN_GLASS_ORDER"]) == 0x10)
    s, t = talk_glass(s, "g5", presses=8)
    show("paid", t)
    check("100 ash paid", E.getvar(s, C["VAR_ASH_GATHER_COUNT"]) == 150)
    check("one delivery done", E.getvar(s, C["VAR_HOENN_GLASS_DONE"]) == 1)
    s, t = talk_glass(s, "g6", presses=10)
    show("no second order this week", t)
    check("no new order this week", E.getvar(s, C["VAR_HOENN_GLASS_ORDER"]) == 0)
    # the fifth: poke four done and MOSSDEEP's order
    s = E.poke(s, f"{OUT}/g7.ss", vars_={C["VAR_HOENN_GLASS_DONE"]: 4, C["VAR_HOENN_GLASS_ORDER"]: 5})
    t = talk_to(E, s, "MossdeepCity", "MossdeepCity_EventScript_Woman", f"{OUT}/g8.ss", presses=8, shots=f"{OUT}/mossdeep")
    show("MOSSDEEP's woman", t)
    s = settle(f"{OUT}/g8.ss")
    check("MOSSDEEP's order delivered", E.getvar(s, C["VAR_HOENN_GLASS_ORDER"]) == 0x10)
    s, t = talk_glass(s, "g9", presses=12)
    show("fifth delivery", t)
    check("GLASS ORNAMENT given", E.getflag(s, C["FLAG_HOENN_GLASS_ORNAMENT"]))
    # next week: a new order (customer 1 again: 5 done)
    n = at(E.next_week(s, f"{OUT}/gn0.ss"), "Route113", 20, 10, "gn1")
    n, t = talk_glass(E.set_hour(n, f"{OUT}/gn2.ss", 12), "gn3")
    show("next week", t)
    check("a new order next week", E.getvar(n, C["VAR_HOENN_GLASS_ORDER"]) == 1)


def talk_cozmo(s, tag, var_from):
    for k in range(3):
        t = talk_to(E, s, "FallarborTown_CozmosHouse", "HintNpc49", f"{OUT}/{tag}{k}.ss", presses=12, shots=f"{OUT}/{tag}{k}")
        show(f"COZMO {tag}{k}", t)
        s = settle(f"{OUT}/{tag}{k}.ss")
        if E.getvar(s, C["VAR_HOENN_STORY_METEOR"]) != var_from:
            break
    return s


def meteor():
    s = E.poke(base(), f"{OUT}/m0.ss", flags_on=[C["FLAG_HOENN_METEORITE_DELIVERED"]])
    g = at(s, FALLS, 12, 20, "m0f")
    check("no SOLROCK before COZMO asks", E.getflag(g, C["FLAG_HOENN_HIDE_METEOR_SOLROCK"]))
    s = talk_cozmo(s, "m1", 0)
    check("COZMO: the meteorite is missing", E.getvar(s, C["VAR_HOENN_STORY_METEOR"]) == 1)
    missing = s
    # take it back
    g = at(s, FALLS, 12, 20, "m2f")
    check("SOLROCK out in METEOR FALLS", not E.getflag(g, C["FLAG_HOENN_HIDE_METEOR_SOLROCK"]))
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/solrock.png"])
    t = talk_to(E, g, FALLS, "MeteorSolrock", f"{OUT}/m3.ss", presses=10, shots=f"{OUT}/solrock_yes")
    show("SOLROCK, YES", t)
    s = settle(f"{OUT}/m3.ss")
    check("meteorite in the bag", E.has_item(s, C["ITEM_METEORITE"]))
    check("state TAKEN", E.getvar(s, C["VAR_HOENN_STORY_METEOR"]) == 2)
    s = talk_cozmo(s, "m4", 2)
    check("COZMO took it back (DONE_TAKEN)", E.getvar(s, C["VAR_HOENN_STORY_METEOR"]) == 4)
    check("meteorite handed over", not E.has_item(s, C["ITEM_METEORITE"]))
    check("TM121 given", E.has_item(s, C["ITEM_TM121"]))
    check("COMET SHARD given", E.has_item(s, C["ITEM_COMET_SHARD"]))
    g = at(s, FALLS, 12, 20, "m5f")
    check("no SOLROCK once it's taken", E.getflag(g, C["FLAG_HOENN_HIDE_METEOR_SOLROCK"]))
    # the other way: leave it
    g = at(missing, FALLS, 12, 20, "m6f")
    t = talk_to(E, g, FALLS, "MeteorSolrock", f"{OUT}/m7.ss", presses=4, shots=f"{OUT}/solrock_no")
    # NO: the YES/NO box is up after the asks; press DOWN, A
    s = settle(f"{OUT}/m7.ss")
    if E.getvar(s, C["VAR_HOENN_STORY_METEOR"]) == 1:
        E.talk(f"{OUT}/m7.ss", f"{OUT}/m7b.ss", keys=["A"] * 2 + ["DOWN", "A", "A", "A"], wait=60, shots=f"{OUT}/solrock_no_b")
        s = settle(f"{OUT}/m7b.ss")
    check("state LEFT", E.getvar(s, C["VAR_HOENN_STORY_METEOR"]) == 3)
    s = talk_cozmo(s, "m8", 3)
    check("COZMO: left it (DONE_LEFT)", E.getvar(s, C["VAR_HOENN_STORY_METEOR"]) == 5)
    check("TM121 given (left)", E.has_item(s, C["ITEM_TM121"]))
    g = at(s, FALLS, 12, 20, "m9f")
    check("the SOLROCK stays when left", not E.getflag(g, C["FLAG_HOENN_HIDE_METEOR_SOLROCK"]))
    t = talk_to(E, g, FALLS, "MeteorSolrock", f"{OUT}/m10.ss", presses=4)
    show("SOLROCK at home", t)


def read_sign(s, x, y, face, tag):
    g = at(s, FALLS, x, y, tag + "g")
    t = E.talk(g, f"{OUT}/{tag}.ss", face=face, presses=4, shots=f"{OUT}/{tag}")
    show(tag, t)
    return settle(f"{OUT}/{tag}.ss")


def trip():
    s = E.poke(base(), f"{OUT}/t0.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_1"]])
    s = E.set_weekday(s, f"{OUT}/t0w.ss", "SAT")
    g = at(s, "Route114", 28, 10, "t1g")
    check("ROXANNE at her spot on SATURDAY", not E.getflag(g, C["FLAG_HOENN_WEEKEND_SPOT_ROXANNE"]))
    t = E.talk(g, f"{OUT}/t1.ss", face="UP", presses=8, shots=f"{OUT}/roxanne_ask")
    show("ROXANNE asks", t)
    s = settle(f"{OUT}/t1.ss")
    check("trip told", E.getflag(s, C["FLAG_HOENN_TRIP_TOLD"]))
    g = at(s, FALLS, 12, 20, "t2g")
    check("her student is in METEOR FALLS", not E.getflag(g, C["FLAG_HOENN_HIDE_TRIP_STUDENT"]))
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/student.png"])
    t = talk_to(E, g, FALLS, "TripStudent", f"{OUT}/t3.ss", presses=4)
    show("student", t)
    s = settle(f"{OUT}/t3.ss")
    s = read_sign(s, 11, 21, "RIGHT", "t_crater")  # the crater is walkable: face it from the side
    s = read_sign(s, 3, 21, "DOWN", "t_pebble")
    s = read_sign(s, 10, 24, "LEFT", "t_crystal")
    r = C["FLAG_HOENN_TRIP_ROCK_1"]
    check("three rocks found", all(E.getflag(s, r + i) for i in range(3)))
    g = at(s, "Route114", 28, 10, "t4g")
    t = E.talk(g, f"{OUT}/t4.ss", face="UP", presses=10, shots=f"{OUT}/roxanne_done")
    show("ROXANNE thanks", t)
    s = settle(f"{OUT}/t4.ss")
    check("trip done", E.getflag(s, C["FLAG_HOENN_TRIP_DONE"]))
    check("HARD STONE given", E.has_item(s, C["ITEM_HARD_STONE"]))
    check("SMOOTH ROCK given", E.has_item(s, C["ITEM_SMOOTH_ROCK"]))
    g = at(s, FALLS, 12, 20, "t5g")
    check("the student goes home", E.getflag(g, C["FLAG_HOENN_HIDE_TRIP_STUDENT"]))
    # WEDNESDAY: no ROXANNE at her spot, no student
    w = E.set_weekday(f"{OUT}/t1.ss", f"{OUT}/t6w.ss", "WED")
    g = at(w, FALLS, 12, 20, "t6g")
    check("no student on a weekday", E.getflag(g, C["FLAG_HOENN_HIDE_TRIP_STUDENT"]))


what = sys.argv[1] if len(sys.argv) > 1 else "all"
if what in ("glass", "all"):
    glass()
if what in ("meteor", "all"):
    meteor()
if what in ("trip", "all"):
    trip()
print("FAILURES:", FAIL or "none")
