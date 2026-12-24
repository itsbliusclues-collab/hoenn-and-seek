"""2.3 stories, Hoenn line H-5a: MAUVILLE and NEW MAUVILLE.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h5_run.py [lights|wiring|all]
H39: WATTSON (after his NEW MAUVILLE errand) asks -> the ELECTRIKE pack by the generator ->
     MANECTRIC beaten (no catching) -> warped to ROUTE 118 with the pack -> WATTSON: TM119.
H40: the apprentice in the entrance hall -> 3 panels, each only on its circuit -> AIR BALLOON + CELL BATTERY.
Screenshots + log in ~/emu/h5/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

OUT = "h5"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_LIGHTS_TOLD", "FLAG_HOENN_LIGHTS_BEAT", "FLAG_HOENN_LIGHTS_DONE",
            "FLAG_HOENN_HIDE_PACK", "FLAG_HOENN_HIDE_PACK_118", "FLAG_HOENN_HIDE_APPRENTICE",
            "FLAG_HOENN_POWER_TOLD", "FLAG_HOENN_POWER_PANEL_1", "FLAG_HOENN_POWER_PANEL_2",
            "FLAG_HOENN_POWER_PANEL_3", "FLAG_HOENN_POWER_DONE",
            "FLAG_HOENN_STAMP_GYM_3", "FLAG_RECEIVED_TM_SHOCK_WAVE", "FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON",
            "TRAINER_WATTSON_1", "HOENN_TRAINERS_START", "HOENN_TRAINER_FLAGS_START",
            "VAR_NEW_MAUVILLE_STATE", "VAR_TEMP_1", "VAR_TEMP_2")
C.update(item_ids("ITEM_TM119", "ITEM_AIR_BALLOON", "ITEM_CELL_BATTERY"))
WATTSON_BEATEN = C["HOENN_TRAINER_FLAGS_START"] + C["TRAINER_WATTSON_1"] - C["HOENN_TRAINERS_START"]
FAIL = []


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


def base():
    s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.set_weekday(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss", "WED")
    return E.poke(s, f"{OUT}/_4.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_3"], C["FLAG_RECEIVED_TM_SHOCK_WAVE"],
                                                C["FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON"], WATTSON_BEATEN],
                  vars_={C["VAR_NEW_MAUVILLE_STATE"]: 2})


GYM = map_of("MauvilleCity_Gym")
INSIDE = map_of("NewMauville_Inside")
ENTRANCE = map_of("NewMauville_Entrance")
R118 = map_of("Route118")


def wattson(state, out, shots=None, presses=8):
    st = E.go(state, *GYM, 4, 3, out.replace(".ss", "g.ss"))
    t = E.talk(st, out, face="UP", presses=presses, shots=shots)
    return t


def lights():
    s = base()
    st = E.go(s, *INSIDE, 34, 6, f"{OUT}/l0.ss")
    check("no pack before WATTSON asks", E.getflag(st, C["FLAG_HOENN_HIDE_PACK"]))
    t = wattson(s, f"{OUT}/l1.ss", shots=f"{OUT}/wattson_ask")
    show("WATTSON asks", t)
    check("told", E.getflag(f"{OUT}/l1.ss", C["FLAG_HOENN_LIGHTS_TOLD"]))
    t = wattson(settle(f"{OUT}/l1.ss"), f"{OUT}/l2.ss", presses=6)
    show("WATTSON again", t)
    check("retalk ends cleanly", idle(settle(f"{OUT}/l2.ss")) and not E.where(settle(f"{OUT}/l2.ss"))[3])
    st = E.go(settle(f"{OUT}/l2.ss"), *INSIDE, 34, 6, f"{OUT}/l3g.ss")
    check("pack out once told", not E.getflag(st, C["FLAG_HOENN_HIDE_PACK"]))
    E.run([f"loadstate {st}", "wait 60", f"shot {OUT}/pack.png"])
    t = E.talk(st, f"{OUT}/l3.ss", face="UP", presses=5, shots=f"{OUT}/manectric")
    show("MANECTRIC", t)
    E.run([f"loadstate {OUT}/l3.ss"] + ["press B 4", "wait 30"] * 25 + [f"savestate {OUT}/l4b.ss"])
    # no hp poke: re-poking HP every round can keep a 1-HP foe alive; our Atk 999 knocks it out
    # The win drops you on ROUTE 118, where the bot would walk into wild Pokémon.
    st = E.poke(f"{OUT}/l4b.ss", f"{OUT}/l4r.ss", vars_={resolve("VAR_REPEL_STEP_COUNT")["VAR_REPEL_STEP_COUNT"]: 250})
    for k in range(4):
        t, inb = E.fight(st, f"{OUT}/l4_{k}.ss", rounds=20, shots=f"{OUT}/fight{k}", every=10, guard=True)
        st = f"{OUT}/l4_{k}.ss"
        if not inb:
            break
    check("MANECTRIC battle over", not inb)
    for i in range(8):  # the battle's end, the calm text, then the warp
        E.run([f"loadstate {st}"] + ["press A 4", "wait 40"] * 6 + ["wait 120", f"savestate {OUT}/l5_{i}.ss"])
        st = f"{OUT}/l5_{i}.ss"
        w = E.where(st)
        if w[0] == "Route118" and idle(st):
            break
    E.run([f"loadstate {st}", "wait 30", f"shot {OUT}/r118.png"])
    w = E.where(st)
    check("beat, warped to ROUTE 118", E.getflag(st, C["FLAG_HOENN_LIGHTS_BEAT"]) and w[0] == "Route118")
    check("ROUTE 118 pack shown", not E.getflag(st, C["FLAG_HOENN_HIDE_PACK_118"]))
    st2 = E.go(st, *R118, 51, 11, f"{OUT}/l6g.ss")
    t = E.talk(st2, f"{OUT}/l6.ss", face="UP", presses=4, shots=f"{OUT}/pack_home")
    show("pack on ROUTE 118", t)
    st = E.go(settle(f"{OUT}/l6.ss"), *INSIDE, 34, 6, f"{OUT}/l7g.ss")
    check("pack gone from NEW MAUVILLE", E.getflag(st, C["FLAG_HOENN_HIDE_PACK"]))
    t = wattson(st, f"{OUT}/l8.ss", shots=f"{OUT}/wattson_thanks", presses=12)
    show("WATTSON thanks", t)
    st = settle(f"{OUT}/l8.ss", tries=12)
    check("TM119, done", E.has_item(st, C["ITEM_TM119"]) and E.getflag(st, C["FLAG_HOENN_LIGHTS_DONE"]))
    check("SURGE line", any("SURGE" in x for x in t))
    return st


def wiring(st=None):
    st = st or E.poke(base(), f"{OUT}/w0p.ss", flags_on=[C["FLAG_HOENN_LIGHTS_TOLD"], C["FLAG_HOENN_LIGHTS_BEAT"]])
    g = E.go(st, *ENTRANCE, 5, 4, f"{OUT}/w1g.ss")
    check("apprentice out", not E.getflag(g, C["FLAG_HOENN_HIDE_APPRENTICE"]))
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/apprentice.png"])
    t = E.talk(g, f"{OUT}/w1.ss", face="RIGHT", presses=10, shots=f"{OUT}/apprentice_ask")
    show("apprentice asks", t)
    check("told", E.getflag(f"{OUT}/w1.ss", C["FLAG_HOENN_POWER_TOLD"]))
    st = settle(f"{OUT}/w1.ss")
    # panel 3 (28,33), on BLUE: first with no circuit live, then BLUE
    g = E.go(st, *INSIDE, 28, 34, f"{OUT}/w2g.ss")
    t = E.talk(g, f"{OUT}/w2.ss", face="UP", presses=3)
    show("panel 3, dead", t)
    check("dead circuit: not wired", not E.getflag(f"{OUT}/w2.ss", C["FLAG_HOENN_POWER_PANEL_3"]))
    blue = E.poke(settle(f"{OUT}/w2.ss"), f"{OUT}/w3p.ss", vars_={C["VAR_TEMP_1"]: 1})
    t = E.talk(blue, f"{OUT}/w3.ss", face="UP", presses=3, shots=f"{OUT}/panel3")
    show("panel 3, BLUE", t)
    check("panel 3 wired on BLUE", E.getflag(f"{OUT}/w3.ss", C["FLAG_HOENN_POWER_PANEL_3"]))
    # panel 2 (21,14) on GREEN, talked to from (21,15); panel 1 (2,9) on BLUE from (2,10)
    g = E.poke(E.go(settle(f"{OUT}/w3.ss"), *INSIDE, 21, 15, f"{OUT}/w4g.ss"), f"{OUT}/w4p.ss", vars_={C["VAR_TEMP_2"]: 1})
    t = E.talk(g, f"{OUT}/w4.ss", face="UP", presses=3)
    check("panel 2 wired on GREEN", E.getflag(f"{OUT}/w4.ss", C["FLAG_HOENN_POWER_PANEL_2"]))
    g = E.poke(E.go(settle(f"{OUT}/w4.ss"), *INSIDE, 2, 10, f"{OUT}/w5g.ss"), f"{OUT}/w5p.ss", vars_={C["VAR_TEMP_1"]: 1})
    t = E.talk(g, f"{OUT}/w5.ss", face="UP", presses=4, shots=f"{OUT}/panel1")
    show("panel 1, BLUE", t)
    check("panel 1 wired, all three said", E.getflag(f"{OUT}/w5.ss", C["FLAG_HOENN_POWER_PANEL_1"]) and any("three" in x for x in t))
    g = E.go(settle(f"{OUT}/w5.ss"), *ENTRANCE, 5, 4, f"{OUT}/w6g.ss")
    t = E.talk(g, f"{OUT}/w6.ss", face="RIGHT", presses=10, shots=f"{OUT}/apprentice_done")
    show("apprentice thanks", t)
    st = settle(f"{OUT}/w6.ss", tries=12)
    check("AIR BALLOON + CELL BATTERY, done", E.has_item(st, C["ITEM_AIR_BALLOON"]) and E.has_item(st, C["ITEM_CELL_BATTERY"])
          and E.getflag(st, C["FLAG_HOENN_POWER_DONE"]))
    g = E.go(st, *ENTRANCE, 5, 4, f"{OUT}/w7g.ss")
    check("apprentice gone afterwards", E.getflag(g, C["FLAG_HOENN_HIDE_APPRENTICE"]))


which = sys.argv[1] if len(sys.argv) > 1 else "all"
if which in ("lights", "all"):
    done = lights()
if which in ("wiring", "all"):
    wiring()
print("FAILURES:", FAIL or "none")
