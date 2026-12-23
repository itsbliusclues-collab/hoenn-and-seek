"""The Dec 22 playthrough's fixes. Run from ~/emu after tools/hoenn/emu/setup.sh:
    python3 .../playtest23/playthrough_fixes_run.py [cards|barry|mom|wake|clock|center|rivals|pair|all]
cards: two people in one message get a card each (TATE and LIZA, FLINT and VOLKNER);
       H58's list of addresses keeps its headings in the text and has no card.
barry: he says how many of the region's BADGES you hold.
mom:   her tip about your starter's family waits for 3 BADGES (TOTODILE's for 4).
wake:  CRASHER WAKE doesn't mention the red GYARADOS before you've met it.
clock: a wall clock's time leaves the day alone; midnight on SATURDAY starts a new week.
center: midnight passes inside the BATTLE FRONTIER's POKéMON CENTER, then its clock is
       set: the new day's reset still comes once you're outside. It's the only clock
       in a place where no time checks run (InPokemonCenter).
rivals: BRENDAN and MAY outside in LITTLEROOT get a card each.
pair:  a call from two trainers (ANNA & MEG) has both names on its card, and keeps
       "ANNA:" and "MEG:" in the text.
On the build before these fixes, every part but pair fails. Shots in ~/emu/ptfix/."""
import os, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, decode, map_of, objects, resolve, spots_next_to

OUT = "ptfix"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
JOHTO = [f"FLAG_BADGE{i:02}_GET" for i in range(1, 9)]
KANTO = [f"FLAG_BADGE{i:02}_GET" for i in range(9, 17)]
C = resolve("FLAG_HOENN_STAMP_GYM_7", "FLAG_HOENN_STAMP_WALLACE", "FLAG_HOENN_BEAT_VISITOR_FLINT",
            "FLAG_HOENN_BEAT_VISITOR_VOLKNER", "FLAG_HOENN_MET_VISITOR_FLINT", "FLAG_HOENN_MET_VISITOR_VOLKNER",
            "FLAG_HOENN_MET_VISITOR_WAKE", "FLAG_HOENN_BEAT_BARRY_JOHTO", "FLAG_HAS_MATCH_CALL",
            "FLAG_SET_WALL_CLOCK", "FLAG_HOENN_WEEKLY_GORDON", "FLAG_HOENN_POST_TOLD",
            "FLAG_HOENN_DAILY_POST", "FLAG_HOENN_HIDE_BM_OUTSIDE", "FLAG_DISABLE_TRAINERS", "VAR_DAYS",
            "VAR_REPEL_STEP_COUNT", "VAR_ROUTE_STEP_COUNTER_HNS", "VAR_STARTER_MON", "VAR_MAHOGANY_TOWN_STATE", *JOHTO, *KANTO)
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def base(day="SAT", hour=12, on=(), off=(), vars_=None, tag="b"):
    s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/{tag}0.ss"), f"{OUT}/{tag}1.ss")
    s = E.set_weekday(E.set_hour(s, f"{OUT}/{tag}2.ss", hour), f"{OUT}/{tag}3.ss", day)
    return E.poke(s, f"{OUT}/{tag}4.ss", flags_on=[C[f] for f in on],
                  flags_off=[C[f] for f in ("FLAG_HAS_MATCH_CALL", *off)], vars_={C[k]: v for k, v in (vars_ or {}).items()})


def beside(state, mapname, x, y, tag):
    px, py, face = spots_next_to(mapname, x, y)[0]
    return E.go(state, *map_of(mapname), px, py, f"{OUT}/{tag}_w.ss"), face


def card(state):
    """The name on the card (gSpeakerName), or ''."""
    p = E.read_words(state, E.s("gSpeakerName"), 1)[0]
    return decode(E._bytes(E.read_words(state, p & ~3, 6))[p & 3:]) if p else ""


def drawn(png):
    """The card as it's drawn. gSpeakerName isn't enough: the bug was that the name
    changed in memory while the box kept showing the old one."""
    return Image.open(png).convert("RGB").crop((8, 103, 72, 116)).tobytes()


def changes(shots, want):
    """The cards on these pages are drawn alike exactly when they name the same person."""
    d = [drawn(p) for p in shots]
    return all((d[i] == d[j]) == (want[i] == want[j]) for i in range(len(d)) for j in range(i))


def pages(state, face, tag, n):
    """Talk and press A n times: [(card, all the text so far)], with a shot of each."""
    out, s = [], state
    for k in range(n):
        keys = [(face, 2), ("wait", 20)] if k == 0 else []
        s = E.steps(s, f"{OUT}/{tag}{k}.ss", keys + [("A", 4), ("wait", 130), ("shot", f"{OUT}/{tag}{k}.png")])
        text = decode(E._bytes(E.read_words(s, E.s("gStringVar4"), 128))).replace("\n", " ")
        out.append((card(s), text))
    print(f"== {tag}:", [c for c, _ in out], "|", out[0][1][:300])
    return out


def cards():
    s, f = beside(base(on=["FLAG_HOENN_STAMP_GYM_7"], tag="c"), "MossdeepCity_SpaceCenter_1F", 7, 5, "tl")
    got = [c for c, _ in pages(s, f, "tl", 4)]
    check("TATE, LIZA (two pages), TATE", got == ["TATE", "LIZA", "LIZA", "TATE"])
    check("and the box shows them", changes([f"{OUT}/tl{k}.png" for k in range(4)], got))
    s = base("TUE", 20, on=["FLAG_HOENN_STAMP_WALLACE", "FLAG_HOENN_BEAT_VISITOR_FLINT", "FLAG_HOENN_BEAT_VISITOR_VOLKNER",
                            "FLAG_HOENN_MET_VISITOR_FLINT", "FLAG_HOENN_MET_VISITOR_VOLKNER"], tag="d")
    s, f = beside(s, "NewMauville_Inside", 32, 6, "duo")
    got = [c for c, _ in pages(s, f, "duo", 4)]
    check("FLINT, VOLKNER, FLINT, VOLKNER", got == ["FLINT", "VOLKNER"] * 2)
    check("and the box shows them", changes([f"{OUT}/duo{k}.png" for k in range(4)], got))
    # H58's letters. The woman wanders: try from each side until she answers.
    b, got = base(on=["FLAG_HOENN_POST_TOLD"], tag="p"), []
    for x, y, face in spots_next_to("FortreeCity_House4", 6, 4):
        s = E.go(b, *map_of("FortreeCity_House4"), x, y, f"{OUT}/post_w.ss")
        got = pages(s, face, "post", 9)
        if any("FORTREE: the" in t for _, t in got):
            break
    check("the addresses keep FORTREE: and LILYCOVE:", any("FORTREE: the" in t and "LILYCOVE: the" in t for _, t in got))
    check("no place on a card", not any(c in ("FORTREE", "LILYCOVE") for c, _ in got))


def barry():
    for n, word in ((4, "four"), (7, "seven"), (8, "eight")):
        s, f = beside(base("MON", on=JOHTO[:n], off=JOHTO[n:], tag="bj"), "Route38_hns", 39, 19, f"bj{n}")
        t = pages(s, f, f"bj{n}_", 3)
        check(f"JOHTO, {n} BADGES: {word}", any(f"with {word} JOHTO BADGES" in x for _, x in t))
    s, f = beside(base("MON", on=JOHTO + KANTO[:6] + ["FLAG_HOENN_BEAT_BARRY_JOHTO"], off=KANTO[6:], tag="bk"), "Route7_hns", 11, 12, "bk")
    t = pages(s, f, "bk", 3)
    check("KANTO, 6 BADGES: six", any("got six KANTO BADGES?" in x for _, x in t))


def mom():
    house = "NewBarkTown_PlayersHouse_1F_hns"
    who = next(o for o in objects(house) if o[0] == "LOCALID_MOM")
    for starter, need in ((0, 3), (1, 3), (2, 4)):
        for n in (need - 1, need):
            s = base("MON", on=JOHTO[:n], off=JOHTO[n:] + KANTO, vars_={"VAR_STARTER_MON": starter}, tag="m")
            s, f = beside(s, house, who[2], who[3], "mom")
            seen = []
            for talk in range(4):  # her hint lines take turns with her own talk
                p = pages(s, f, f"mom{starter}_{n}_{talk}_", 3)
                seen += [c for c, t in p if "dropped by today" in t]
                s = E.steps(f"{OUT}/mom{starter}_{n}_{talk}_2.ss", f"{OUT}/momx.ss", [("B", 4), ("wait", 60)] * 8)
            check(f"starter {starter}, {n} BADGES: tip {'said, on MOM’s card' if n == need else 'not yet'}",
                  ("MOM" in seen) if n == need else not seen)


def wake():
    for state, red in ((0, False), (2, True)):
        s = base("TUE", off=["FLAG_HOENN_MET_VISITOR_WAKE"], vars_={"VAR_MAHOGANY_TOWN_STATE": state}, tag="w")
        s, f = beside(s, "LakeOfRage_hns", 49, 32, "wake")
        t = pages(s, f, f"wake{state}_", 6)
        check(f"MAHOGANY state {state}: red GYARADOS {'named' if red else 'kept quiet'}",
              any("CRASHER WAKE" in x for _, x in t) and any("red GYARADOS" in x for _, x in t) == red)


def clock():
    s = base("WED", on=["FLAG_SET_WALL_CLOCK"], tag="k")
    s = E.go(s, *map_of("CherrygroveCity_PokemonCenter_hns"), 3, 2, f"{OUT}/k_w.ss")
    # YES, SATURDAY; then R in the clock view, a bit later, A, YES.
    s = E.steps(s, f"{OUT}/k_day.ss", [("UP", 4), ("wait", 20), ("A", 4), ("wait", 150), ("UP", 2), ("wait", 10), ("A", 4), ("wait", 90),
                                      ("A", 4), ("wait", 60)] + [("DOWN", 2), ("wait", 8)] * 6 + [("A", 4), ("wait", 120), ("shot", f"{OUT}/k_day.png")])
    s = E.steps(s, f"{OUT}/k_time.ss", [("A", 4), ("wait", 120), ("A", 4), ("wait", 240), ("shot", f"{OUT}/k_view.png"),
                                       ("R", 4), ("wait", 40), ("RIGHT", 60), ("wait", 20), ("A", 4), ("wait", 60), ("shot", f"{OUT}/k_time.png"),
                                       ("UP", 2), ("wait", 5), ("A", 4), ("wait", 250)])
    s = E.go(s, *map_of("Route29_hns"), 20, 10, f"{OUT}/k_out.ss")
    c = E.clock(s)
    check(f"SATURDAY and the new time: {c['weekday']} {c['hour']}:{c['minute']:02}", c["weekday"] == "SAT" and c["minute"] != 0)
    s = E.poke(s, f"{OUT}/k_wk.ss", flags_on=[C["FLAG_HOENN_WEEKLY_GORDON"]])
    s = E._shift_time(s, f"{OUT}/k_mid.ss", (23 - c["hour"]) * 3600 + (59 - c["minute"]) * 60)
    s = E.steps(s, f"{OUT}/k_mid2.ss", [("wait", 60)])
    check("11:59 PM: the week's flags hold", E.getflag(s, C["FLAG_HOENN_WEEKLY_GORDON"]))
    # The harness's clock follows the computer's, not the emulated frames: move it on.
    s = E.steps(E._shift_time(s, f"{OUT}/k_sun0.ss", 120), f"{OUT}/k_sun.ss", [("wait", 60)])
    s = E.go(s, *map_of("Route29_hns"), 20, 10, f"{OUT}/k_sun2.ss")  # time checks run on a map load, and now and then
    check(f"past midnight: {E.clock(s)['weekday']}, a new week", E.clock(s)["weekday"] == "SUN" and not E.getflag(s, C["FLAG_HOENN_WEEKLY_GORDON"]))


def center():
    s = base("WED", 23, on=["FLAG_SET_WALL_CLOCK"], tag="n")
    s = E.go(s, *map_of("BattleFrontier_PokemonCenter_1F_hns"), 3, 2, f"{OUT}/n_w.ss")
    s = E.poke(s, f"{OUT}/n_in.ss", flags_on=[C["FLAG_HOENN_DAILY_POST"]])
    day = E.clock(s)["days"]
    s = E.steps(E._shift_time(s, f"{OUT}/n_mid0.ss", 2 * 3600), f"{OUT}/n_mid.ss", [("wait", 60)])
    check("past midnight inside: nothing has reset yet", E.getvar(s, C["VAR_DAYS"]) == day and E.getflag(s, C["FLAG_HOENN_DAILY_POST"]))
    # NO to the day, then R in the clock view, a bit later, A, YES.
    s = E.steps(s, f"{OUT}/n_time.ss", [("UP", 4), ("wait", 20), ("A", 4), ("wait", 150), ("A", 4), ("wait", 120), ("A", 4), ("wait", 240),
                                       ("R", 4), ("wait", 40), ("RIGHT", 60), ("wait", 20), ("A", 4), ("wait", 60), ("shot", f"{OUT}/n_time.png"),
                                       ("UP", 2), ("wait", 5), ("A", 4), ("wait", 250)])
    c = E.clock(s)
    print("   ", c, "VAR_DAYS", E.getvar(s, C["VAR_DAYS"]))
    check("the clock was set, still the new day", c["days"] == day + 1 and c["minute"] > 2)
    s = E.go(s, *map_of("Route29_hns"), 20, 10, f"{OUT}/n_out.ss")
    check("outside: the day's flags reset", not E.getflag(s, C["FLAG_HOENN_DAILY_POST"]) and E.getvar(s, C["VAR_DAYS"]) == day + 1)


def rivals():
    s = base(off=["FLAG_HOENN_HIDE_BM_OUTSIDE"], tag="r")
    g = E.go(s, *map_of("LittlerootTown"), 9, 11, f"{OUT}/r_w.ss")
    if E.getflag(g, C["FLAG_HOENN_HIDE_BM_OUTSIDE"]):  # the map load decides who's out
        print("    (hidden by the map load)")
    got = [c for c, _ in pages(g, "UP", "r", 5)]
    print("   ", got)
    check("MAY, BRENDAN, MAY, BRENDAN", [c for i, c in enumerate(got) if i == 0 or got[i - 1] != c][:4] == ["MAY", "BRENDAN", "MAY", "BRENDAN"])
    check("and the box shows them", changes([f"{OUT}/r{k}.png" for k in range(5)], got))


# include/constants/rematches.h (REMATCH_ANNA_AND_MEG, an enum) and hoenn_trainers.h.
# The registered flags start at 0x310 (flags_hns.h), Hoenn trainers' beaten flags at 0x1C00 for number 653 (TRAINER_FLAG_ID).
ANNA_AND_MEG_SLOT, ANNA_AND_MEG = 29, 665


def pair():
    s = base(on=["FLAG_DISABLE_TRAINERS"], vars_={"VAR_REPEL_STEP_COUNT": 250}, tag="q")
    s = E.go(s, *map_of("Route117"), 31, 8, f"{OUT}/q_w.ss")
    s = E.poke(s, f"{OUT}/q_0.ss", flags_on=[C["FLAG_HAS_MATCH_CALL"]])
    s = E.steps(s, f"{OUT}/q_1.ss", ["LEFT", "RIGHT"])  # the route counter starts over on a new map
    # The route counter (HnsUpdateRouteStepCounter): 255 steps on a trainer's own route and they ring.
    s = E.poke(s, f"{OUT}/q_2.ss", flags_on=[0x310 + ANNA_AND_MEG_SLOT, 0x1C00 + ANNA_AND_MEG - 653],
               vars_={C["VAR_ROUTE_STEP_COUNTER_HNS"]: 250})
    s = E.steps(s, f"{OUT}/q_3.ss", ["LEFT", "RIGHT"] * 4 + [("wait", 300), ("shot", f"{OUT}/q_3.png")])
    got = []
    for k in range(3):
        s = E.steps(s, f"{OUT}/q{k}.ss", [("A", 4), ("wait", 130), ("shot", f"{OUT}/q{k}.png")])
        got.append((card(s), decode(E._bytes(E.read_words(s, E.s("gStringVar4"), 128))).replace("\n", " ")))
    print("== pair:", got)
    check("one card with both names", any(c == "ANNA & MEG" for c, _ in got))
    check("each line keeps its name", any("ANNA:" in t and "MEG:" in t for _, t in got))


PARTS = {"cards": cards, "barry": barry, "mom": mom, "wake": wake, "clock": clock,
         "center": center, "rivals": rivals, "pair": pair}
for name in PARTS if len(sys.argv) < 2 or sys.argv[1] == "all" else sys.argv[1:]:
    PARTS[name]()
print("FAILURES:", FAIL if FAIL else "none")
