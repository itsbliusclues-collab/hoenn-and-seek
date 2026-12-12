"""2.0 part 35a: MEWTWO's story from start to finish (Dec 12, Bryan's walkthrough).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/mewtwo_run.py [pages|battle|all]
pages:  MR. FUJI before any page (HnS's own line), the crater (no page since K5: the
        lab's terminal has page 1, poked here), FUJI's hints, the
        SILPH CO., GAME CORNER, MAHOGANY hideout pages, the cameo on the next CINNABAR
        arrival, the GOLDENROD warehouse page, FUJI's last page, MEWTWO on B2F.
        CERULEAN CAVE needs the armor broken too (K5).
battle: knocked out (gone today, back tomorrow), ran (stays), caught (gone for good,
        FUJI's thanks, BRENDAN's call).
Screenshots + log in ~/emu/mewtwo/."""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import pt
from pt import Emu, map_of, resolve
import mon

OUT = "mewtwo"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["FLAG_HOENN_JOURNAL_PAGE_%d" % i for i in range(1, 7)] + [
    "FLAG_HOENN_FUJI_JOURNAL", "FLAG_HOENN_MEWTWO_CAMEO", "FLAG_HOENN_HIDE_CINNABAR_MEWTWO",
    "FLAG_HOENN_HIDE_MEWTWO", "FLAG_HOENN_MEWTWO_MET", "FLAG_HOENN_CAUGHT_MEWTWO",
    "FLAG_HOENN_DAILY_MEWTWO_GONE", "FLAG_HOENN_CALL_MEWTWO", "FLAG_HAS_MATCH_CALL",
    "FLAG_HOENN_BM_PHONE", "FLAG_HIDE_CERULEANCAVE_GUARD", "FLAG_HOENN_ARMOR_BROKEN"]
C = resolve(*NAMES)
PAGES = [C["FLAG_HOENN_JOURNAL_PAGE_%d" % i] for i in range(1, 7)]
FAIL = []
LOG = open(os.path.join(os.path.expanduser("~/emu"), OUT, "log.txt"), "a")


def check(what, ok):
    line = ("  OK   " if ok else "  FAIL ") + what
    print(line); LOG.write(line + "\n")
    if not ok:
        FAIL.append(what)


def show(tag, texts):
    print(f"--- {tag}"); LOG.write(f"--- {tag}\n")
    for t in texts:
        print("   | " + t.replace("\n", " ")); LOG.write("   | " + t.replace("\n", " ") + "\n")


def at(state, mapname, x, y, tag):
    g, m = map_of(mapname)
    return E.go(state, g, m, x, y, f"{OUT}/{tag}.ss")


def read(state, mapname, x, y, face, tag, presses=8):
    w = at(state, mapname, x, y, tag + "_w")
    t = E.talk(w, f"{OUT}/{tag}.ss", face=face, presses=presses, shots=f"{OUT}/{tag}")
    show(tag, t)
    return f"{OUT}/{tag}.ss", t


def fuji(state, tag, presses=14):
    return read(state, "LavenderTown_SoulHouse_hns", 11, 12, "UP", tag, presses)


def base():
    s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.set_weekday(s, f"{OUT}/_2.ss", "TUE")
    s = E.set_hour(s, f"{OUT}/_3.ss", 13)
    return E.set_battle_style(s, f"{OUT}/base.ss")


def pages():
    s = base()
    s, t = fuji(s, "fuji0", presses=8)
    check("FUJI with no pages: HnS's own lines (no journal talk)", not any("page" in x for x in t))
    s, t = read(s, "CinnabarIsland_hns", 39, 21, "UP", "p1_crater", presses=4)
    check("crater: no page any more, a hint at the lab (K5)", not E.getflag(s, PAGES[0]) and any("under the island" in x for x in t))
    # K5's lab terminal gives page 1 and the armor breaks there (kanto_stories_line5c_run.py).
    s = E.poke(s, f"{OUT}/p1_lab.ss", flags_on=[PAGES[0], C["FLAG_HOENN_ARMOR_BROKEN"]])
    s, t = fuji(s, "fuji1", presses=16)
    check("FUJI intro + hints for SILPH/GAME CORNER/MAHOGANY/GOLDENROD", all(any(k in x for x in t) for k in ("SILPH", "GAME", "MAHOGANY", "GOLDENROD")))
    check("FUJI met flag", E.getflag(s, C["FLAG_HOENN_FUJI_JOURNAL"]))
    s, t = read(s, "SaffronCity_SilphCo_hns", 15, 4, "UP", "p2_silph")
    check("2 of 6", any("2 of 6" in x for x in t))
    s, t = read(s, "CeladonCity_GameCorner_hns", 1, 10, "LEFT", "p3_gamecorner")
    check("3 of 6", any("3 of 6" in x for x in t))
    s, t = read(s, "RocketHideout_B3F_hns", 11, 3, "UP", "p4_hideout")
    check("4 of 6", any("4 of 6" in x for x in t))
    check("cameo not seen yet", not E.getflag(s, C["FLAG_HOENN_MEWTWO_CAMEO"]))
    # The next arrival on CINNABAR plays the cameo (ON_FRAME).
    w = at(s, "CinnabarIsland_hns", 37, 23, "cameo_w")
    t = E.talk(w, f"{OUT}/cameo.ss", keys=["wait"] * 0 + ["A"] * 10, wait=120, shots=f"{OUT}/cameo")
    show("cameo on arrival", t)
    s = f"{OUT}/cameo.ss"
    check("cameo seen", E.getflag(s, C["FLAG_HOENN_MEWTWO_CAMEO"]))
    check("cameo lines", any("pale" in x for x in t) and any("CERULEAN" in x for x in t))
    check("cameo MEWTWO hidden again", E.getflag(s, C["FLAG_HOENN_HIDE_CINNABAR_MEWTWO"]))
    w = at(s, "CinnabarIsland_hns", 37, 23, "cameo2_w")
    t = E.talk(w, f"{OUT}/cameo2.ss", presses=3, shots=f"{OUT}/cameo2")
    check("no second cameo", not any("pale" in x for x in t))
    s = at(s, "CeruleanCave_B2F_hns", 8, 16, "b2f_5")
    check("B2F with 4 pages: no MEWTWO", E.getflag(s, C["FLAG_HOENN_HIDE_MEWTWO"]))
    E.steps(s, s, [("shot", f"{OUT}/b2f_5pages.png")])
    s, t = fuji(s, "fuji4", presses=12)
    check("FUJI lists only the warehouse now", any("GOLDENROD" in x for x in t) and not any("SILPH" in x for x in t))
    s, t = read(s, "GoldenrodCity_UndergroundStorage_hns", 17, 14, "DOWN", "p5_warehouse")
    check("5 of 6", any("5 of 6" in x for x in t))
    s, t = fuji(s, "fuji5", presses=16)
    check("FUJI gives the last page", E.getflag(s, PAGES[5]))
    check("all six", any("all six" in x for x in t))
    s, t = fuji(s, "fuji6", presses=6)
    check("FUJI after: go gently", any("trainer" in x for x in t))
    s = at(s, "CeruleanCave_B2F_hns", 8, 15, "b2f_6")
    check("B2F with 6 pages: MEWTWO out", not E.getflag(s, C["FLAG_HOENN_HIDE_MEWTWO"]))
    n = E.poke(s, f"{OUT}/b2f_noarmor.ss", flags_off=[C["FLAG_HOENN_ARMOR_BROKEN"]])
    check("B2F with 6 pages but the armor whole: no MEWTWO (K5)", not b2f_shown(n, "b2f_noarmor"))
    E.steps(s, s, [("shot", f"{OUT}/b2f_6pages.png")])
    E.steps(s, f"{OUT}/ready.ss", [])
    return f"{OUT}/ready.ss"


def flags(state, *names):
    return {n.replace("FLAG_HOENN_", ""): E.getflag(state, C[n]) for n in names}


def encounter(state, tag):
    """Talk to MEWTWO from below its islet and get to the battle menu."""
    w = at(state, "CeruleanCave_B2F_hns", 8, 15, tag + "_w")
    t = E.talk(w, f"{OUT}/{tag}_t.ss", face="UP", keys=["A"] * 3, wait=200, shots=f"{OUT}/{tag}_t")
    show(tag, t)
    check(f"{tag}: MEWTWO's line + battle", any("opens its eyes" in x for x in t) and E.callback2(f"{OUT}/{tag}_t.ss") == "BattleMainCB2")
    return E.steps(f"{OUT}/{tag}_t.ss", f"{OUT}/{tag}_m.ss", [("wait", 200), ("A", 4), ("wait", 500), ("shot", f"{OUT}/{tag}_menu.png")])


def out_of_battle(state, tag, n=14):
    k = []
    for i in range(n):
        k += [("B", 4), ("wait", 150)]
    k += [("shot", f"{OUT}/{tag}_after.png")]
    return E.steps(state, f"{OUT}/{tag}_after.ss", k)


def b2f_shown(state, tag):
    s = at(state, "CeruleanCave_B2F_hns", 8, 16, tag)
    E.steps(s, s, [("shot", f"{OUT}/{tag}.png")])
    return not E.getflag(s, C["FLAG_HOENN_HIDE_MEWTWO"])


def battle():
    ready = E.poke(base(), f"{OUT}/r0.ss", flags_on=PAGES + [C["FLAG_HOENN_MEWTWO_CAMEO"], C["FLAG_HOENN_FUJI_JOURNAL"], C["FLAG_HOENN_ARMOR_BROKEN"]])
    # Ran: it stays.
    m = encounter(ready, "ran")
    # Our speed 999 so the escape roll always works (a slower lead may fail it).
    E.run([f"loadstate {m}", f"w16 {E.s('gBattleMons') + 6:x} 999", "wait 2", f"savestate {OUT}/ran_spd.ss"])
    m = f"{OUT}/ran_spd.ss"
    s = E.steps(m, f"{OUT}/ran_r.ss", [("DOWN", 2), ("RIGHT", 2), ("A", 4), ("wait", 200), ("shot", f"{OUT}/ran_run.png")])
    s = out_of_battle(s, "ran", 4)
    f = flags(s, "FLAG_HOENN_MEWTWO_MET", "FLAG_HOENN_CAUGHT_MEWTWO", "FLAG_HOENN_DAILY_MEWTWO_GONE", "FLAG_HOENN_HIDE_MEWTWO")
    print("  ran:", f)
    check("ran: MEWTWO stays", not f["HIDE_MEWTWO"] and not f["CAUGHT_MEWTWO"] and not f["DAILY_MEWTWO_GONE"])
    check("ran: journal counts it as met", f["MEWTWO_MET"])
    # Knocked out: gone today, back tomorrow.
    m = encounter(ready, "ko")
    t, still = E.fight(m, f"{OUT}/ko_f.ss", rounds=30, hp=1, shots=f"{OUT}/ko_f")
    s = out_of_battle(f"{OUT}/ko_f.ss", "ko", 10)
    f = flags(s, "FLAG_HOENN_CAUGHT_MEWTWO", "FLAG_HOENN_DAILY_MEWTWO_GONE", "FLAG_HOENN_HIDE_MEWTWO")
    print("  ko:", f, E.callback2(s))
    check("ko: gone for today", f["DAILY_MEWTWO_GONE"] and f["HIDE_MEWTWO"] and not f["CAUGHT_MEWTWO"])
    check("ko: not there on a re-entry the same day", not b2f_shown(s, "ko_same_day"))
    n = E.next_week(s, f"{OUT}/ko_n.ss")
    n = E.set_hour(E.go(n, *map_of("CeruleanCity_hns"), 20, 20, f"{OUT}/ko_n2.ss"), f"{OUT}/ko_n3.ss", 13)
    check("ko: back the next day", b2f_shown(n, "ko_next_day"))
    # Caught: gone for good, FUJI thanks you, BRENDAN calls.
    s = E.give_item(ready, f"{OUT}/c_m.ss", 4, 1, pocket=2)  # ITEM_MASTER_BALL
    s = mon.free_last_slot(E, s, f"{OUT}/c_f.ss")
    m = encounter(s, "catch")
    s = E.steps(m, f"{OUT}/catch_b.ss", [("UP", 2), ("LEFT", 2), ("RIGHT", 2), ("A", 4), ("wait", 60),
                                         ("RIGHT", 2), ("RIGHT", 2), ("A", 4), ("wait", 30), ("A", 4), ("wait", 30)])
    s = out_of_battle(s, "catch", 14)
    f = flags(s, "FLAG_HOENN_CAUGHT_MEWTWO", "FLAG_HOENN_HIDE_MEWTWO", "FLAG_HOENN_DAILY_MEWTWO_GONE")
    print("  caught:", f)
    check("caught: gone", f["CAUGHT_MEWTWO"] and f["HIDE_MEWTWO"])
    n = E.next_week(s, f"{OUT}/c_n.ss")
    n = E.set_hour(E.go(n, *map_of("CeruleanCity_hns"), 20, 20, f"{OUT}/c_n2.ss"), f"{OUT}/c_n3.ss", 13)
    check("caught: not back the next week", not b2f_shown(n, "caught_next_week"))
    s2, t = fuji(s, "fuji_thanks", presses=6)
    check("FUJI thanks you", any("peace" in x for x in t))
    # BRENDAN's call: every other event call marked done so only this one is due.
    others = sorted({m_ for f_ in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                     for m_ in re.findall(r"define (FLAG_HOENN_CALL_\w+)", open(f_).read())} - {"FLAG_HOENN_CALL_MEWTWO"})
    OC = resolve(*others)
    s3 = E.poke(s, f"{OUT}/call0.ss", flags_on=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_HOENN_BM_PHONE"]] + [OC[k] for k in others])
    w = E.go(s3, *map_of("CeruleanCity_hns"), 20, 20, f"{OUT}/call1.ss")
    t = []
    for _ in range(3):
        t += E.walk_read(w, f"{OUT}/call.ss", "RL" * 40, shots=f"{OUT}/call", after=10)
        if any("BRENDAN" in x for x in t):
            break
        w = f"{OUT}/call.ss"
    show("call", t)
    check("BRENDAN calls about MEWTWO", any("MEWTWO" in x for x in t) and E.getflag(f"{OUT}/call.ss", C["FLAG_HOENN_CALL_MEWTWO"]))


if __name__ == "__main__":
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    if what in ("pages", "all"):
        pages()
    if what in ("battle", "all"):
        battle()
    print("FAILURES:", FAIL if FAIL else "none")
