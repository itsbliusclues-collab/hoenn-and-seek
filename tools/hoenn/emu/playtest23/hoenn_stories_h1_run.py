"""2.3 stories, Hoenn line H-1: LITTLEROOT and PETALBURG WOODS.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h1_run.py [pages|twins|recipe|researcher|shroomish|all]
H24: BIRCH asks -> the six pages (one before he asks does nothing) -> MACHO BRACE.
H25: the twins in the morning only -> judge 3 mornings (one a morning) -> the double -> SOFT SAND.
H26: MAY's mother asks -> without berries -> with PECHA/CHERI/LEPPA -> POKéBLOCK CASE + blocks.
H28: the researcher follows -> the north exit -> QUICK CLAW; leaving another way loses him again.
H29: the SHROOMISH ring only on ROUTE 104's rain day -> step in -> a mushroom, once a day.
Screenshots + log in ~/emu/h1/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids

OUT = "h1"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_PAGES_TOLD", "FLAG_HOENN_PAGE_1", "FLAG_HOENN_PAGES_DONE",
            "FLAG_HOENN_HIDE_TWINS_RACE", "FLAG_HOENN_TWINS_JUDGED_1", "FLAG_HOENN_TWINS_JUDGED_2",
            "FLAG_HOENN_TWINS_DONE", "FLAG_HOENN_DAILY_TWINS",
            "FLAG_HOENN_RECIPE_TOLD", "FLAG_HOENN_RECIPE_DONE",
            "FLAG_HOENN_HIDE_RESEARCHER", "FLAG_HOENN_RESEARCHER_FOLLOWING", "FLAG_HOENN_RESEARCHER_DONE",
            "FLAG_HOENN_HIDE_SHROOMISH_RING", "FLAG_HOENN_DAILY_SHROOMISH", "FLAG_HOENN_SHROOMISH_FOUND")
C.update(item_ids("ITEM_MACHO_BRACE", "ITEM_SOFT_SAND", "ITEM_PECHA_BERRY", "ITEM_CHERI_BERRY", "ITEM_LEPPA_BERRY",
                  "ITEM_POKEBLOCK_CASE", "ITEM_QUICK_CLAW", "ITEM_BIG_MUSHROOM", "ITEM_BALM_MUSHROOM"))
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def base(hour=12):
    s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    return E.set_hour(s, f"{OUT}/_2.ss", hour)


PAGES = [("Route101", 6, 5, "DOWN"), ("Route101", 11, 16, "RIGHT"), ("Route102", 13, 6, "RIGHT"),
         ("Route102", 33, 5, "RIGHT"), ("Route103", 5, 5, "RIGHT"), ("Route103", 15, 3, "RIGHT")]


def page(state, n, out):
    m, x, y, face = PAGES[n]
    g, mn = map_of(m)
    s = E.go(state, g, mn, x, y, f"{OUT}/_pg.ss")
    return E.talk(s, out, face=face, presses=5, shots=f"{OUT}/page{n + 1}" if n in (0, 5) else None)


def pages():
    s = base()
    t = page(s, 0, f"{OUT}/p0.ss")
    check("a page before BIRCH asks: nothing", not E.getflag(f"{OUT}/p0.ss", C["FLAG_HOENN_PAGE_1"]))
    t = talk_to(E, s, "LittlerootTown_ProfessorBirchsLab", "HoennSeek_EventScript_Birch", f"{OUT}/p1.ss", presses=14, shots=f"{OUT}/birch_ask")
    show("BIRCH asks", t)
    check("told", E.getflag(f"{OUT}/p1.ss", C["FLAG_HOENN_PAGES_TOLD"]))
    st = f"{OUT}/p1.ss"
    for n in range(6):
        t = page(st, n, f"{OUT}/pp{n}.ss")
        show(f"page {n + 1}", t)
        st = f"{OUT}/pp{n}.ss"
        check(f"page {n + 1} picked up", E.getflag(st, C["FLAG_HOENN_PAGE_1"] + n))
    t = page(st, 0, f"{OUT}/pagain.ss")
    check("a page only once", t == [] or not any("picked up" in x for x in t))
    t = talk_to(E, st, "LittlerootTown_ProfessorBirchsLab", "HoennSeek_EventScript_Birch", f"{OUT}/p9.ss", presses=14, shots=f"{OUT}/birch_done")
    show("BIRCH, all six", t)
    check("MACHO BRACE", E.has_item(f"{OUT}/p9.ss", C["ITEM_MACHO_BRACE"]) and E.getflag(f"{OUT}/p9.ss", C["FLAG_HOENN_PAGES_DONE"]))


def twins_talk(state, out, presses=14, keys=None, shots=None):
    g, m = map_of("Route103")
    s = E.go(state, g, m, 11, 8, f"{OUT}/_tw.ss")
    return E.talk(s, out, face="RIGHT", presses=presses, keys=keys, shots=shots)


def twins():
    g, m = map_of("Route103")
    noon = base(12)
    check("no twins at noon", E.getflag(E.go(noon, g, m, 11, 8, f"{OUT}/t0.ss"), C["FLAG_HOENN_HIDE_TWINS_RACE"]))
    morn = base(8)
    check("twins in the morning", not E.getflag(E.go(morn, g, m, 11, 8, f"{OUT}/t1g.ss"), C["FLAG_HOENN_HIDE_TWINS_RACE"]))
    keys = ["A"] * 9 + ["DOWN", "A"] + ["A"] * 6  # race, then pick PIA's
    t = twins_talk(morn, f"{OUT}/t1.ss", keys=keys, shots=f"{OUT}/race1")
    show("race 1", t)
    check("judged 1", E.getflag(f"{OUT}/t1.ss", C["FLAG_HOENN_TWINS_JUDGED_1"]))
    t = twins_talk(f"{OUT}/t1.ss", f"{OUT}/t1b.ss", presses=3)
    check("one race a morning", any("tomorrow morning" in x for x in t) and not E.getflag(f"{OUT}/t1b.ss", C["FLAG_HOENN_TWINS_JUDGED_2"]))
    s = E.poke(f"{OUT}/t1.ss", f"{OUT}/t2p.ss", flags_off=[C["FLAG_HOENN_DAILY_TWINS"]])
    t = twins_talk(s, f"{OUT}/t2.ss", keys=["A"] * 9 + ["DOWN", "DOWN", "A"] + ["A"] * 6)
    show("race 2 (a tie)", t)
    check("judged 2", E.getflag(f"{OUT}/t2.ss", C["FLAG_HOENN_TWINS_JUDGED_2"]))
    s = E.poke(f"{OUT}/t2.ss", f"{OUT}/t3p.ss", flags_off=[C["FLAG_HOENN_DAILY_TWINS"]])
    t = twins_talk(s, f"{OUT}/t3.ss", presses=8, shots=f"{OUT}/challenge")
    show("the challenge", t)
    t, inb = E.fight(f"{OUT}/t3.ss", f"{OUT}/t4.ss", rounds=40, shots=f"{OUT}/double", guard=True)
    t = E.talk(f"{OUT}/t4.ss", f"{OUT}/t5.ss", presses=12, shots=f"{OUT}/twins_after")
    show("after the double", t)
    check("SOFT SAND, done", E.has_item(f"{OUT}/t5.ss", C["ITEM_SOFT_SAND"]) and E.getflag(f"{OUT}/t5.ss", C["FLAG_HOENN_TWINS_DONE"]))


def recipe():
    s = base()
    t = talk_to(E, s, "LittlerootTown_MaysHouse_1F", "HoennSeek_EventScript_MaysMom", f"{OUT}/r1.ss", presses=12, shots=f"{OUT}/recipe_ask")
    show("asks", t)
    check("told", E.getflag(f"{OUT}/r1.ss", C["FLAG_HOENN_RECIPE_TOLD"]))
    t = talk_to(E, f"{OUT}/r1.ss", "LittlerootTown_MaysHouse_1F", "HoennSeek_EventScript_MaysMom", f"{OUT}/r2.ss", presses=4)
    check("no berries: reminder", any("PECHA" in x for x in t) and not E.getflag(f"{OUT}/r2.ss", C["FLAG_HOENN_RECIPE_DONE"]))
    st = f"{OUT}/r1.ss"
    for i, b in enumerate(("ITEM_PECHA_BERRY", "ITEM_CHERI_BERRY", "ITEM_LEPPA_BERRY")):
        st = E.give_item(st, f"{OUT}/rb{i}.ss", C[b], 1, pocket=4)
    t = talk_to(E, st, "LittlerootTown_MaysHouse_1F", "HoennSeek_EventScript_MaysMom", f"{OUT}/r3.ss", presses=14, shots=f"{OUT}/recipe_done")
    show("with the berries", t)
    check("done, berries used", E.getflag(f"{OUT}/r3.ss", C["FLAG_HOENN_RECIPE_DONE"]) and not E.has_item(f"{OUT}/r3.ss", C["ITEM_PECHA_BERRY"]))
    check("POKéBLOCK CASE", E.has_item(f"{OUT}/r3.ss", C["ITEM_POKEBLOCK_CASE"]))


def researcher():
    s = base()
    g, m = map_of("PetalburgWoods")
    check("he's in the woods", not E.getflag(E.go(s, g, m, 44, 23, f"{OUT}/w0.ss"), C["FLAG_HOENN_HIDE_RESEARCHER"]))
    t = E.talk(f"{OUT}/w0.ss", f"{OUT}/w1.ss", face="UP", presses=12, shots=f"{OUT}/lost")
    show("lost", t)
    check("following", E.getflag(f"{OUT}/w1.ss", C["FLAG_HOENN_RESEARCHER_FOLLOWING"]))
    # leave by the south: lost again
    s2 = E.go(f"{OUT}/w1.ss", *map_of("Route104"), 17, 30, f"{OUT}/w2.ss")
    check("left another way: lost again", not E.getflag(s2, C["FLAG_HOENN_RESEARCHER_FOLLOWING"]))
    s3 = E.go(f"{OUT}/w1.ss", g, m, 14, 8, f"{OUT}/w3.ss")
    t = E.walk_read(s3, f"{OUT}/w4.ss", "UU", shots=f"{OUT}/exit", after=10)
    show("the north exit", t)
    check("QUICK CLAW, done", E.has_item(f"{OUT}/w4.ss", C["ITEM_QUICK_CLAW"]) and E.getflag(f"{OUT}/w4.ss", C["FLAG_HOENN_RESEARCHER_DONE"]))


def shroomish():
    s = base()
    g, m = map_of("PetalburgWoods")
    check("no ring on a dry day", E.getflag(E.go(s, g, m, 43, 12, f"{OUT}/s0.ss"), C["FLAG_HOENN_HIDE_SHROOMISH_RING"]))
    found = None
    for stage in range(4):
        r = E.set_weather_stage(s, f"{OUT}/s1_{stage}.ss", stage)
        st = E.go(r, g, m, 43, 12, f"{OUT}/s1g_{stage}.ss")
        if not E.getflag(st, C["FLAG_HOENN_HIDE_SHROOMISH_RING"]):
            found = st
            break
    check("the ring on ROUTE 104's rain day", found is not None)
    if not found:
        return
    E.run([f"loadstate {found}", "wait 30", f"shot {OUT}/ring.png"])
    got = False
    for tries in range(12):
        t = E.walk_read(found, f"{OUT}/s2.ss", "UU", shots=f"{OUT}/ring_step" if tries == 0 else None, after=6)
        if E.getflag(f"{OUT}/s2.ss", C["FLAG_HOENN_SHROOMISH_FOUND"]):
            show("stepped in", t)
            got = True
            break
        found = E.steps(found, f"{OUT}/s2w.ss", [("wait", 37 + tries * 11)])
    check("a mushroom", got and (E.has_item(f"{OUT}/s2.ss", C["ITEM_BIG_MUSHROOM"]) or E.has_item(f"{OUT}/s2.ss", C["ITEM_BALM_MUSHROOM"])))
    check("once a rain day", E.getflag(E.go(f"{OUT}/s2.ss", g, m, 43, 12, f"{OUT}/s3.ss"), C["FLAG_HOENN_HIDE_SHROOMISH_RING"]))


which = sys.argv[1] if len(sys.argv) > 1 else "all"
for name, fn in (("pages", pages), ("twins", twins), ("recipe", recipe), ("researcher", researcher), ("shroomish", shroomish)):
    if which in (name, "all"):
        fn()
print("FAILURES:", FAIL or "none")
