"""2.0 part 35a + 2.3 K5: MEWTWO's story from start to finish (one MEWTWO, Dec 12).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/mewtwo_run.py [pages|battle|trust|all]
pages:  MR. FUJI before any page (HnS's own line), the crater (no page since K5: the
        lab's terminal has page 1, poked here), FUJI's hints, the SILPH CO., GAME
        CORNER, MAHOGANY hideout pages (no cameo at four pages any more), the
        GOLDENROD warehouse page, FUJI's last page; CERULEAN CAVE is empty until the
        armor is broken (kanto_stories_line5c_run.py plays the lab), then MEWTWO is
        out whatever the pages; FUJI hears it's alive.
battle: knocked out (gone today, back tomorrow), ran (stays), caught (gone for good,
        it won't look at you, BRENDAN's call).
trust:  the caught MEWTWO disobeys and you say to see MR. FUJI after its battles (not
        after one it wasn't in); FUJI asks you to bring it from the PC, then meets it;
        the line says CINNABAR at night; no scene by day; at night it chooses you,
        then obeys and nothing more is said; FUJI's thanks.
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
    "FLAG_HOENN_BM_PHONE", "FLAG_HIDE_CERULEANCAVE_GUARD", "FLAG_HOENN_ARMOR_BROKEN",
    "FLAG_HOENN_MEWTWO_FREED_SEEN", "FLAG_HOENN_MEWTWO_FUJI", "FLAG_HOENN_MEWTWO_TRUSTS"]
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
    global PAGE0
    s = base()
    PAGE0 = s
    s, t = fuji(s, "fuji0", presses=8)
    check("FUJI with no pages: HnS's own lines (no journal talk)", not any("page" in x for x in t))
    s, t = read(s, "CinnabarIsland_hns", 39, 21, "UP", "p1_crater", presses=4)
    check("crater: no page any more, a hint at the lab (K5)", not E.getflag(s, PAGES[0]) and any("under the island" in x for x in t))
    # K5's lab terminal gives page 1 (kanto_stories_line5c_run.py plays the lab).
    s = E.poke(s, f"{OUT}/p1_lab.ss", flags_on=[PAGES[0]])
    s, t = fuji(s, "fuji1", presses=16)
    check("FUJI intro + hints for SILPH/GAME CORNER/MAHOGANY/GOLDENROD", all(any(k in x for x in t) for k in ("SILPH", "GAME", "MAHOGANY", "GOLDENROD")))
    check("FUJI met flag", E.getflag(s, C["FLAG_HOENN_FUJI_JOURNAL"]))
    s, t = read(s, "SaffronCity_SilphCo_hns", 15, 4, "UP", "p2_silph")
    check("2 of 6 (page 2: the child grown from MEW's DNA)", any("2 of 6" in x for x in t) and any("DNA" in x for x in t))
    s, t = read(s, "CeladonCity_GameCorner_hns", 1, 10, "LEFT", "p3_gamecorner")
    check("3 of 6", any("3 of 6" in x for x in t))
    s, t = read(s, "RocketHideout_B3F_hns", 11, 3, "UP", "p4_hideout")
    check("4 of 6", any("4 of 6" in x for x in t))
    w = at(s, "CinnabarIsland_hns", 37, 23, "cameo_w")
    t = E.talk(w, f"{OUT}/cameo.ss", presses=3, shots=f"{OUT}/cameo")
    check("no cameo at four pages any more (it follows the lab)", not any("crater" in x for x in t) and not E.getflag(f"{OUT}/cameo.ss", C["FLAG_HOENN_MEWTWO_CAMEO"]))
    s, t = fuji(s, "fuji4", presses=12)
    check("FUJI lists only the warehouse now", any("GOLDENROD" in x for x in t) and not any("SILPH" in x for x in t))
    s, t = read(s, "GoldenrodCity_UndergroundStorage_hns", 17, 14, "DOWN", "p5_warehouse")
    check("5 of 6 (page 5: men in black in the smoke)", any("5 of 6" in x for x in t) and any("smoke" in x for x in t))
    s, t = fuji(s, "fuji5", presses=16)
    check("FUJI gives the last page", E.getflag(s, PAGES[5]))
    check("page 6: if it lives and is ever free", any("If it lives" in x for x in t))
    check("all six", any("all six" in x for x in t))
    check("B2F with 6 pages but the armor whole: no MEWTWO", not b2f_shown(s, "b2f_noarmor"))
    s, t = fuji(s, "fuji6", presses=6)
    check("FUJI after: go gently", any("trainer" in x for x in t))
    a0 = E.poke(PAGE0, f"{OUT}/armor0.ss", flags_on=[C["FLAG_HOENN_ARMOR_BROKEN"]])
    check("armor broken, no pages: MEWTWO is in CERULEAN CAVE", b2f_shown(a0, "b2f_armor_nopages"))
    a6 = E.poke(s, f"{OUT}/armor6.ss", flags_on=[C["FLAG_HOENN_ARMOR_BROKEN"]])
    s, t = fuji(a6, "fuji7", presses=8)
    check("FUJI after the lab: BLAINE called, it's alive", any("alive" in x for x in t))
    check("armor broken, six pages: MEWTWO out", b2f_shown(a6, "b2f_6pages"))
    return a6


def flags(state, *names):
    return {n.replace("FLAG_HOENN_", ""): E.getflag(state, C[n]) for n in names}


def encounter(state, tag):
    """Talk to MEWTWO from below its islet and get to the battle menu."""
    w = at(state, "CeruleanCave_B2F_hns", 8, 15, tag + "_w")
    t = E.talk(w, f"{OUT}/{tag}_t.ss", face="UP", keys=["A"] * 4, wait=200, shots=f"{OUT}/{tag}_t")
    show(tag, t)
    check(f"{tag}: MEWTWO's line + battle", any("opens its eyes" in x for x in t) and E.callback2(f"{OUT}/{tag}_t.ss") == "BattleMainCB2")
    return E.steps(f"{OUT}/{tag}_t.ss", f"{OUT}/{tag}_m.ss", [("wait", 200), ("A", 4), ("wait", 500), ("shot", f"{OUT}/{tag}_menu.png")])


def out_of_battle(state, tag, n=14):
    """B through the end of a battle; the texts go to OUT_TEXTS."""
    global OUT_TEXTS
    OUT_TEXTS = E.talk(state, f"{OUT}/{tag}_after.ss", keys=["B"] * n, wait=150, shots=f"{OUT}/{tag}_after")
    return f"{OUT}/{tag}_after.ss"


def b2f_shown(state, tag):
    s = at(state, "CeruleanCave_B2F_hns", 8, 16, tag)
    E.steps(s, s, [("shot", f"{OUT}/{tag}.png")])
    return not E.getflag(s, C["FLAG_HOENN_HIDE_MEWTWO"])


def battle():
    ready = E.poke(base(), f"{OUT}/r0.ss", flags_on=PAGES + [C["FLAG_HOENN_MEWTWO_CAMEO"], C["FLAG_HOENN_FUJI_JOURNAL"],
                                                          C["FLAG_HOENN_ARMOR_BROKEN"], C["FLAG_HOENN_MEWTWO_FREED_SEEN"]])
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
    show("after the catch", OUT_TEXTS)
    check("caught: it never once looked at you", any("never once looked" in x for x in OUT_TEXTS))
    global CAUGHT
    CAUGHT = s
    n = E.next_week(s, f"{OUT}/c_n.ss")
    n = E.set_hour(E.go(n, *map_of("CeruleanCity_hns"), 20, 20, f"{OUT}/c_n2.ss"), f"{OUT}/c_n3.ss", 13)
    check("caught: not back the next week", not b2f_shown(n, "caught_next_week"))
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
    check("BRENDAN calls about MEWTWO (BLAINE told OAK)", any("BLAINE" in x for x in t) and E.getflag(f"{OUT}/call.ss", C["FLAG_HOENN_CALL_MEWTWO"]))


DISOBEY = ("loafing", "won't obey", "turned away", "began to nap", "pretended not to notice", "hurt itself", "fast asleep")


def swap_slots(state_in, state_out, a, b):
    base = E.s("gPlayerParty")
    wa = E.read_words(state_in, base + 100 * a, 25)
    wb = E.read_words(state_in, base + 100 * b, 25)
    cmds = [f"loadstate {state_in}"]
    cmds += [f"w32 {base + 100 * a + 4 * i:x} {v}" for i, v in enumerate(wb)]
    cmds += [f"w32 {base + 100 * b + 4 * i:x} {v}" for i, v in enumerate(wa)]
    E.run(cmds + [f"savestate {state_out}"])
    return state_out


def wild_battle(state, tag, rounds=8):
    """Walk in CERULEAN CAVE B2F until a wild battle, fight `rounds` turns with the
    foe kept at 300 HP, run, then read the overworld. Returns (battle texts, after texts)."""
    s = at(state, "CeruleanCave_B2F_hns", 12, 23, tag + "_w")
    s = E.heal(s, f"{OUT}/{tag}_h.ss")
    for k in range(60):
        s = E.steps(s, f"{OUT}/{tag}_walk.ss", [("LEFT", 8), ("wait", 10), ("RIGHT", 8), ("wait", 10)])
        if E.where(s)[3]:
            break
    check(f"{tag}: a wild battle starts", E.where(s)[3])
    s = E.steps(s, f"{OUT}/{tag}_m.ss", [("wait", 200), ("A", 4), ("wait", 500)])
    bt, still = E.fight(s, f"{OUT}/{tag}_f.ss", rounds=rounds, hp=300, guard=True, shots=f"{OUT}/{tag}_f", every=2)
    s = f"{OUT}/{tag}_f.ss"
    for k in range(8):  # the fight can stop in the middle of a turn, or MEWTWO naps: try RUN until it works
        E.run([f"loadstate {s}", f"w16 {E.s('gBattleMons') + 6:x} 999", f"w16nz {E.s('gBattleMons') + 42:x} 200",
               "wait 2", f"savestate {OUT}/{tag}_r{k}.ss"])
        s = E.steps(f"{OUT}/{tag}_r{k}.ss", f"{OUT}/{tag}_s{k}.ss",
                    [("B", 2), ("wait", 200)])
        if E.where(s)[3]:  # still in the battle: RUN (pressed later, it would close FUJI's line)
            s = E.steps(s, f"{OUT}/{tag}_t{k}.ss", [("DOWN", 2), ("RIGHT", 2), ("A", 4), ("wait", 300)])
        if not E.where(s)[3]:
            break
    out = E.run([f"loadstate {s}"] + E.text_cmds())  # the line is already up, and talk() starts by clearing it
    up = E.parse_text([int(l.split(": ")[1], 16) for l in out])[0]
    after = [up] if up else []
    after += E.talk(s, f"{OUT}/{tag}_after.ss", keys=["A"] * 6, wait=120, shots=f"{OUT}/{tag}_after")
    show(tag + " (battle)", bt)
    show(tag + " (after)", after)
    check(f"{tag}: the battle is over", not E.where(f"{OUT}/{tag}_after.ss")[3])
    return f"{OUT}/{tag}_after.ss", bt, after


def trust():
    s = swap_slots(CAUGHT, f"{OUT}/tr0.ss", 0, 5)  # the caught MEWTWO (slot 6) leads
    s, bt, after = wild_battle(s, "tr_b1", rounds=10)
    n = sum(1 for x in bt if any(d in x for d in DISOBEY))
    check(f"MEWTWO disobeys ({n} distinct disobedient lines in 10 turns; a nap lasts turns)", n >= 1)
    check("after the battle: see MR. FUJI", any("FUJI" in x for x in after))
    # MEWTWO in the party but never sent out: nothing is said.
    s2 = swap_slots(s, f"{OUT}/tr1.ss", 0, 5)
    s2, bt, after = wild_battle(s2, "tr_b2", rounds=2)
    check("MEWTWO never sent out: no line after the battle", not any("FUJI" in x or "MEWTWO" in x for x in after))
    # FUJI with MEWTWO in the PC: bring it.
    pc = mon.free_last_slot(E, swap_slots(s, f"{OUT}/tr_pc1.ss", 0, 5), f"{OUT}/tr_pc2.ss")
    _, t = fuji(pc, "fuji_bring", presses=6)
    check("FUJI: bring it here (MEWTWO in a box)", any("bring it here" in x for x in t) and not E.getflag(_, C["FLAG_HOENN_MEWTWO_FUJI"]))
    s, t = fuji(s, "fuji_meet", presses=16)
    check("FUJI meets MEWTWO and says sorry", any("sorry" in x for x in t) and E.getflag(s, C["FLAG_HOENN_MEWTWO_FUJI"]))
    check("FUJI: take it home, CINNABAR at night", any("CINNABAR" in x for x in t))
    s, bt, after = wild_battle(s, "tr_b3", rounds=4)
    check("after the battle: CINNABAR at night", any("CINNABAR" in x for x in after))
    d = at(s, "CinnabarIsland_hns", 37, 23, "tr_day")
    t = E.talk(d, f"{OUT}/tr_day2.ss", presses=3, shots=f"{OUT}/tr_day")
    check("CINNABAR by day: nothing happens", not E.getflag(f"{OUT}/tr_day2.ss", C["FLAG_HOENN_MEWTWO_TRUSTS"]))
    n = E.set_hour(s, f"{OUT}/tr_n0.ss", 22)
    n = at(n, "CinnabarIsland_hns", 37, 23, "tr_night")
    t = E.talk(n, f"{OUT}/tr_night2.ss", keys=["A"] * 16, wait=120, shots=f"{OUT}/tr_night")
    show("CINNABAR at night", t)
    check("at night MEWTWO chooses you", any("my choice" in x for x in t) and E.getflag(f"{OUT}/tr_night2.ss", C["FLAG_HOENN_MEWTWO_TRUSTS"]))
    check("its line: made here, not born", any("Not born" in x for x in t))
    s = E.set_hour(f"{OUT}/tr_night2.ss", f"{OUT}/tr_n3.ss", 13)
    s, bt, after = wild_battle(s, "tr_b4", rounds=8)
    n = sum(1 for x in bt if any(d in x for d in DISOBEY))
    check(f"after it trusts you: it obeys ({n} disobedient turns)", n == 0)
    check("after it trusts you: nothing said after the battle", not any("FUJI" in x or "CINNABAR" in x for x in after))
    _, t = fuji(s, "fuji_thanks", presses=6)
    check("FUJI thanks you", any("peace" in x for x in t))


if __name__ == "__main__":
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    if what in ("pages", "all"):
        pages()
    if what in ("battle", "trust", "all"):
        battle()
    if what in ("trust", "all"):
        trust()
    print("FAILURES:", FAIL if FAIL else "none")
