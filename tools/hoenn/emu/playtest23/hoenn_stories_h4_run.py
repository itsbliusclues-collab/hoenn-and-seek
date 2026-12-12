"""2.3 stories, Hoenn line H-4: DEWFORD's trend and SLATEPORT.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h4_run.py [trend|names|skitty|all]
H35: DEWFORD's trend boy lets you pick the week's phrase (EASY CHAT) -> five towns' people say it.
H37: the NAME RATER mixed up two nicknames -> the PC sailor and the shipyard fan give clues -> pick BREEZE.
H38: the market's doll clerk asks -> the SKITTY bolts to the beach -> the crate holds the SILK SCARF.
Screenshots + log in ~/emu/h4/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids

OUT = "h4"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_TREND_SET", "FLAG_HOENN_WEEKLY_TREND_SET", "VAR_HOENN_TREND_WEEK",
            "VAR_HOENN_TREND_WORD_1", "VAR_HOENN_TREND_WORD_2",
            "FLAG_HOENN_NAMES_TOLD", "FLAG_HOENN_NAMES_SAILOR", "FLAG_HOENN_NAMES_FAN", "FLAG_HOENN_NAMES_DONE",
            "FLAG_HOENN_SKITTY_TOLD", "FLAG_HOENN_SKITTY_RAN", "FLAG_HOENN_SKITTY_FOUND", "FLAG_HOENN_SKITTY_DONE",
            "FLAG_HOENN_HIDE_MARKET_SKITTY", "FLAG_HOENN_HEARD_TRENDY_PHRASE")
C.update(item_ids("ITEM_RARE_CANDY", "ITEM_SILK_SCARF"))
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


def go_talk(state, mapname, x, y, face, tag, presses=6, shots=None):
    g, m = map_of(mapname)
    st = E.go(state, g, m, x, y, f"{OUT}/{tag}g.ss")
    t = E.talk(st, f"{OUT}/{tag}.ss", face=face, presses=presses, shots=shots)
    show(tag, t)
    return settle(f"{OUT}/{tag}.ss"), t


def trend():
    s = base()
    st, t = go_talk(s, "DewfordTown", 1, 7, "UP", "t1", presses=3, shots=f"{OUT}/boy_ask")
    check("heard the week's phrase", E.getflag(st, C["FLAG_HOENN_HEARD_TRENDY_PHRASE"]))
    check("a phrase was rolled for the week", E.getvar(st, C["VAR_HOENN_TREND_WEEK"]) != 0)
    rolled = (E.getvar(st, C["VAR_HOENN_TREND_WORD_1"]), E.getvar(st, C["VAR_HOENN_TREND_WORD_2"]))
    # YES, then the EASY CHAT screen: word 1 (A, A, A), word 2 (RIGHT, A, A, A), then START + A
    g, m = map_of("DewfordTown")
    st = E.go(s, g, m, 1, 7, f"{OUT}/t2g.ss")
    # talk, two boxes, YES, a box -> EASY CHAT (prefilled with the week's phrase); word 1 -> group -> first word,
    # then DOWN to the buttons, RIGHT twice to OK, A, YES, then the boy's lines
    keys = ["UP"] + ["A"] * 8 + ["A", "DOWN", "RIGHT", "RIGHT", "A", "A"] + ["A"] * 6
    E.run([f"loadstate {st}"] + sum(([f"press {k} 4", "wait 60"] for k in keys), [])
          + [f"savestate {OUT}/t2.ss"])
    st = settle(f"{OUT}/t2.ss", tries=12)
    w1, w2 = E.getvar(st, C["VAR_HOENN_TREND_WORD_1"]), E.getvar(st, C["VAR_HOENN_TREND_WORD_2"])
    print("   words", hex(w1), hex(w2))
    check("the phrase changed", (w1, w2) != rolled)
    check("your phrase set for the week", E.getflag(st, C["FLAG_HOENN_TREND_SET"]) and E.getflag(st, C["FLAG_HOENN_WEEKLY_TREND_SET"]))
    st2, t = go_talk(st, "DewfordTown", 1, 7, "UP", "t3", presses=3)
    check("boy again: it's yours this week", idle(st2))
    g2, m2 = map_of("SlateportCity")
    sl = E.go(st, g2, m2, 8, 43, f"{OUT}/t5g.ss")
    texts = []
    for k in range(2):
        t = talk_to(E, sl, "SlateportCity", "TrendSlateport", f"{OUT}/t5_{k}.ss", presses=3)
        texts += t or []
        sl = settle(f"{OUT}/t5_{k}.ss")
    show("SLATEPORT girl", texts)
    check("SlateportCity: the girl repeats the phrase on one of two talks", any("MUDKIP" in x for x in texts))
    for i, (mp, x, y, face) in enumerate((("MauvilleCity", 17, 15, "UP"), ("FortreeCity", 32, 11, "UP"),
                                          ("RustboroCity", 21, 47, "UP"), ("LilycoveCity", 15, 19, "UP"))):
        texts = []
        cur = st
        for k in range(2):
            cur, t = go_talk(cur, mp, x, y, face, f"t4_{i}_{k}", presses=3, shots=f"{OUT}/town{i}_{k}" if k == 0 else None)
            texts += t
        check(f"{mp}: someone repeats the phrase on one of two talks", any("MUDKIP" in x for x in texts))


    nw = E.next_week(st, f"{OUT}/t6w.ss")
    nw = E.set_hour(E.go(nw, g, m, 1, 7, f"{OUT}/t6a.ss"), f"{OUT}/t6b.ss", 12)
    nw = E.go(nw, g, m, 1, 7, f"{OUT}/t6g.ss")
    check("next week: a new phrase, the boy asks again",
          not E.getflag(nw, C["FLAG_HOENN_WEEKLY_TREND_SET"])
          and (E.getvar(nw, C["VAR_HOENN_TREND_WORD_1"]), E.getvar(nw, C["VAR_HOENN_TREND_WORD_2"])) != (w1, w2))


def names():
    s = base()
    st, t = go_talk(s, "SlateportCity_NameRatersHouse", 7, 6, "UP", "n1", presses=8, shots=f"{OUT}/rater_ask")
    check("told", E.getflag(st, C["FLAG_HOENN_NAMES_TOLD"]))
    st, t = go_talk(st, "SlateportCity_NameRatersHouse", 7, 6, "UP", "n2", presses=4)
    check("rater waits for both owners", not E.getflag(st, C["FLAG_HOENN_NAMES_DONE"]))
    st, t = go_talk(st, "SlateportCity_PokemonCenter_1F", 2, 4, "UP", "n3", presses=5, shots=f"{OUT}/sailor")
    check("sailor's clue", E.getflag(st, C["FLAG_HOENN_NAMES_SAILOR"]))
    st, t = go_talk(st, "SlateportCity_House", 5, 4, "LEFT", "n4", presses=5, shots=f"{OUT}/fan")
    check("fan's clue", E.getflag(st, C["FLAG_HOENN_NAMES_FAN"]))
    # wrong answer first (ZIGZAGOON), then the right one (WINGULL)
    g, m = map_of("SlateportCity_NameRatersHouse")
    st = E.go(st, g, m, 7, 6, f"{OUT}/n5g.ss")
    E.run([f"loadstate {st}", "press UP 4", "wait 20"] + ["press A 4", "wait 90"] * 2 + [f"shot {OUT}/rater_menu.png", "press DOWN 4", "wait 20"]
          + ["press A 4", "wait 40"] * 4 + [f"shot {OUT}/rater_wrong.png", f"savestate {OUT}/n5.ss"])
    st = settle(f"{OUT}/n5.ss")
    check("wrong pick: not done", not E.getflag(st, C["FLAG_HOENN_NAMES_DONE"]))
    E.run([f"loadstate {st}", "press UP 4", "wait 20"] + ["press A 4", "wait 90"] * 2
          + ["press A 4", "wait 40"] * 6 + [f"shot {OUT}/rater_right.png", f"savestate {OUT}/n6.ss"])
    st = settle(f"{OUT}/n6.ss")
    check("right pick: RARE CANDY, done", E.getflag(st, C["FLAG_HOENN_NAMES_DONE"]) and E.has_item(st, C["ITEM_RARE_CANDY"]))
    st, t = go_talk(st, "SlateportCity_PokemonCenter_1F", 2, 4, "UP", "n7", presses=4)
    check("sailor back to his own lines", idle(st))


def skitty():
    s = base()
    st, t = go_talk(s, "SlateportCity", 5, 52, "UP", "k1", presses=8, shots=f"{OUT}/clerk_ask")
    check("told", E.getflag(st, C["FLAG_HOENN_SKITTY_TOLD"]))
    st, t = go_talk(st, "SlateportCity", 6, 49, "UP", "k2", presses=4, shots=f"{OUT}/skitty_bolt")
    check("SKITTY ran", E.getflag(st, C["FLAG_HOENN_SKITTY_RAN"]))
    g, m = map_of("SlateportCity")
    st = E.go(st, g, m, 31, 56, f"{OUT}/k3g.ss")
    E.run([f"loadstate {st}", "wait 30", f"shot {OUT}/beach.png"])
    st2, t = go_talk(st, "SlateportCity", 31, 57, "DOWN", "k3", presses=6, shots=f"{OUT}/crate")
    check("SILK SCARF found", E.getflag(st2, C["FLAG_HOENN_SKITTY_FOUND"]) and E.has_item(st2, C["ITEM_SILK_SCARF"]))
    st, t = go_talk(st2, "SlateportCity", 5, 52, "UP", "k4", presses=8, shots=f"{OUT}/clerk_done")
    check("done", E.getflag(st, C["FLAG_HOENN_SKITTY_DONE"]))
    st = E.go(st, g, m, 6, 49, f"{OUT}/k5g.ss")
    check("SKITTY home again", not E.getflag(st, C["FLAG_HOENN_HIDE_MARKET_SKITTY"]))
    E.run([f"loadstate {st}", "wait 30", f"shot {OUT}/skitty_home.png"])


which = sys.argv[1] if len(sys.argv) > 1 else "all"
for name, fn in (("trend", trend), ("names", names), ("skitty", skitty)):
    if which in (name, "all"):
        fn()
print("FAILURES:", FAIL or "none")
