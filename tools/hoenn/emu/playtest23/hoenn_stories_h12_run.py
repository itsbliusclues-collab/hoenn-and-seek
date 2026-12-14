"""2.3 stories, Hoenn line 12: STEVEN's ARON (H63), the bell for SOOTOPOLIS (H64), the
diving dare (H65) and the CAVE OF ORIGIN's guard (H66).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h12_run.py [aron|bell|dare|guard|all]
H63: the ARON in STEVEN's house -> NO: it stays -> YES: it follows (FOLLOWING, house object
     hidden) -> GRANITE CAVE 1F's LAIRON: METAL COAT, DONE -> STEVEN's letter has a P.S.
H64: SHOAL CAVE's old man asks (TOLD) -> 4 + 4: the reminder -> 8 + 8: SHELL BELL, DONE, the
     salt and shells gone -> SOOTOPOLIS's hook: empty before, the bell after.
H65: TAD asks (TOLD) -> B on the bubbles under the crater (6,6) surfaces in the air pocket ->
     WES: KING'S ROCK, FOUND, gone -> TAD: HEART SCALE, DONE.
H66: before JUAN's chain: the guard's own talk -> chain done: he retires to (14,41), the cave
     door is free -> a later visit puts him on the shore.
Screenshots + log in ~/emu/h12/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids

OUT = "h12"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_ARON_FOLLOWING", "FLAG_HOENN_ARON_DONE", "FLAG_HOENN_HIDE_ARON_HOUSE",
            "FLAG_HOENN_HIDE_ARON_FAMILY", "FLAG_HOENN_BELL_TOLD", "FLAG_HOENN_BELL_DONE",
            "FLAG_HOENN_DARE_TOLD", "FLAG_HOENN_DARE_FOUND", "FLAG_HOENN_DARE_DONE",
            "FLAG_HOENN_GUARD_RETIRED", "VAR_HOENN_CHAIN_JUAN",
            "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT")
C.update(item_ids("ITEM_METAL_COAT", "ITEM_SHOAL_SALT", "ITEM_SHOAL_SHELL", "ITEM_SHELL_BELL",
                  "ITEM_KINGS_ROCK", "ITEM_HEART_SCALE"))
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


def at(state, mapname, x, y, name):
    g, n = map_of(mapname)
    return E.go(state, g, n, x, y, f"{OUT}/{name}.ss")


def base(day="WED", hour=12):
    s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_DISABLE_TRAINERS"]], flags_off=[0x1F3],
               vars_={C["VAR_REPEL_STEP_COUNT"]: 250})
    s = E.set_weekday(s, f"{OUT}/_3w.ss", day)
    return E.set_hour(s, f"{OUT}/_3.ss", hour)


def talk_at(s, mapname, x, y, face, tag, presses=8, keys=None):
    g = at(s, mapname, x, y, tag + "g")
    t = E.talk(g, f"{OUT}/{tag}.ss", face=face, presses=presses, shots=f"{OUT}/{tag}", keys=keys)
    show(tag, t)
    return settle(f"{OUT}/{tag}.ss", tries=12), t


def shot(st, name, cmds=(), frames=30):
    E.run([f"loadstate {st}"] + list(cmds) + [f"wait {frames}", f"shot {OUT}/{name}.png"])


def aron():
    s = base()
    st, t = talk_at(s, "MossdeepCity_StevensHouse", 9, 5, "UP", "a0", keys=["A"] * 4 + ["DOWN", "A"] + ["A"] * 3)
    check("NO: it stays", not E.getflag(st, C["FLAG_HOENN_ARON_FOLLOWING"]) and any("chewing" in x for x in t))
    st, t = talk_at(st, "MossdeepCity_StevensHouse", 9, 5, "UP", "a1", keys=["A"] * 8)
    check("YES: it follows, the house's ARON hidden", E.getflag(st, C["FLAG_HOENN_ARON_FOLLOWING"])
          and E.getflag(st, C["FLAG_HOENN_HIDE_ARON_HOUSE"]))
    g = at(st, "MossdeepCity", 30, 24, "a2g")
    shot(g, "aron_follows", ["press RIGHT 16", "wait 20", "press RIGHT 16", "wait 20"])
    st, t = talk_at(st, "GraniteCave_1F", 31, 11, "UP", "a3", presses=10)
    check("the LAIRON: METAL COAT, DONE", E.getflag(st, C["FLAG_HOENN_ARON_DONE"])
          and not E.getflag(st, C["FLAG_HOENN_ARON_FOLLOWING"]) and E.has_item(st, C["ITEM_METAL_COAT"]))
    shot(at(st, "GraniteCave_1F", 31, 12, "a4g"), "lairon_home")
    st, t = talk_at(st, "GraniteCave_1F", 31, 11, "UP", "a4", presses=4)
    check("the LAIRON at home", any("asleep" in x for x in t))


def bell():
    s = base()
    st, t = talk_at(s, "SootopolisCity", 13, 45, "RIGHT", "b0", presses=3)
    check("the hook is empty", any("empty hook" in x for x in t))
    st, t = talk_at(st, "ShoalCave_LowTideEntranceRoom", 19, 15, "LEFT", "b1", presses=10)
    check("he asks (TOLD)", E.getflag(st, C["FLAG_HOENN_BELL_TOLD"]))
    st = E.give_item(st, f"{OUT}/b2i.ss", C["ITEM_SHOAL_SALT"], 4)
    st = E.give_item(st, f"{OUT}/b2j.ss", C["ITEM_SHOAL_SHELL"], 4)
    st, t = talk_at(st, "ShoalCave_LowTideEntranceRoom", 19, 15, "LEFT", "b2", presses=4)
    check("4 + 4: the reminder", not E.getflag(st, C["FLAG_HOENN_BELL_DONE"]) and any("8 SHOAL SALT" in x for x in t))
    st = E.give_item(st, f"{OUT}/b3i.ss", C["ITEM_SHOAL_SALT"], 8)
    st = E.give_item(st, f"{OUT}/b3j.ss", C["ITEM_SHOAL_SHELL"], 8)
    st, t = talk_at(st, "ShoalCave_LowTideEntranceRoom", 19, 15, "LEFT", "b3", presses=10)
    check("8 + 8: SHELL BELL, DONE", E.getflag(st, C["FLAG_HOENN_BELL_DONE"]) and E.has_item(st, C["ITEM_SHELL_BELL"]))
    st, t = talk_at(st, "SootopolisCity", 13, 45, "RIGHT", "b4", presses=4)
    check("the bell hangs by the lake", any("great SHELL BELL" in x for x in t))


def dare():
    s = base()
    st, t = talk_at(s, "SootopolisCity", 13, 45, "UP", "d0", presses=8)
    check("TAD asks (TOLD)", E.getflag(st, C["FLAG_HOENN_DARE_TOLD"]))
    shot(at(st, "SootopolisCity", 13, 46, "d0s"), "dare_boy")
    g = at(st, "Underwater_SootopolisCity", 6, 6, "d1g")
    shot(g, "bubbles")
    E.run([f"loadstate {g}", "wait 30", "press B 4", "wait 90", "press A 4", "wait 60", "press A 4",
           "wait 400", f"shot {OUT}/air_pocket.png", f"savestate {OUT}/d1.ss"])
    st = settle(f"{OUT}/d1.ss")
    check("B on the bubbles: the air pocket", E.where(st)[0] == "SootopolisCity_AirPocket_hoenn")
    st, t = talk_at(st, "SootopolisCity_AirPocket_hoenn", 10, 5, "UP", "d2", presses=10)
    check("WES: KING'S ROCK, FOUND", E.getflag(st, C["FLAG_HOENN_DARE_FOUND"]) and E.has_item(st, C["ITEM_KINGS_ROCK"]))
    # Back down: DIVE from the pocket's water lands on the bubbles.
    g = at(st, "SootopolisCity_AirPocket_hoenn", 10, 17, "d2bg")
    E.run([f"loadstate {g}", "wait 30", "press A 4", "wait 90", "press A 4", "wait 60", "press A 4",
           "wait 400", f"savestate {OUT}/d2b.ss"])
    w = E.where(settle(f"{OUT}/d2b.ss"))
    check("DIVE from the pocket: back on the bubbles", w[0] == "Underwater_SootopolisCity" and w[1:3] == (6, 6))
    g = at(st, "Underwater_SootopolisCity", 12, 10, "d3g")
    E.run([f"loadstate {g}", "wait 30", "press B 4", "wait 90", "press A 4", "wait 60", "press A 4",
           "wait 400", f"savestate {OUT}/d3.ss"])
    st = settle(f"{OUT}/d3.ss")
    check("elsewhere in the lake: SOOTOPOLIS as before", E.where(st)[0] == "SootopolisCity")
    st, t = talk_at(st, "SootopolisCity", 13, 45, "UP", "d4", presses=10)
    check("TAD: HEART SCALE, DONE", E.getflag(st, C["FLAG_HOENN_DARE_DONE"]) and E.has_item(st, C["ITEM_HEART_SCALE"]))


def guard():
    s = base()
    st, t = talk_at(s, "SootopolisCity", 31, 19, "UP", "g0", presses=6)
    check("before JUAN's chain: his own talk", not E.getflag(st, C["FLAG_HOENN_GUARD_RETIRED"]))
    st = E.poke(st, f"{OUT}/g1p.ss", vars_={C["VAR_HOENN_CHAIN_JUAN"]: 4})
    st, t = talk_at(st, "SootopolisCity", 31, 19, "UP", "g1", presses=10)
    check("chain done: he retires", E.getflag(st, C["FLAG_HOENN_GUARD_RETIRED"]))
    g = at(st, "SootopolisCity", 31, 19, "g2g")
    E.run([f"loadstate {g}", "press UP 16", "wait 20", "press UP 16", "wait 20", "press UP 16", "wait 200",
           f"savestate {OUT}/g2.ss"])
    check("the way to CAVE OF ORIGIN is open", E.where(f"{OUT}/g2.ss")[0] != "SootopolisCity" or E.where(f"{OUT}/g2.ss")[2] <= 17)
    shot(at(st, "SootopolisCity", 14, 43, "g3g"), "guard_shore")
    st, t = talk_at(st, "SootopolisCity", 14, 40, "DOWN", "g3", presses=4)
    check("on the shore later", any("retire" in x.lower() or "shore" in x.lower() or "lake" in x.lower() for x in t))


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    for name, fn in (("aron", aron), ("bell", bell), ("dare", dare), ("guard", guard)):
        if what in (name, "all"):
            fn()
    print("FAILED:" if FAIL else "ALL OK", *FAIL, sep="\n  ")


main()
