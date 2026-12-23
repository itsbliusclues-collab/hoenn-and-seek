"""2.3 stories, Hoenn line 11: the painter's dragons (H59), a partner's portrait (H60),
the LOTTERY forgery (H61) and the visitor at MT. PYRE (H62).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h11_run.py [dragons|forgery|visitor|all]
H59: the painter asks (TOLD) -> no shards: the waiting line -> the ENIGMA STONE: the colours,
     2 STAR PIECES, DONE -> the canvas reads finished.
H60: YES, COOL -> the portrait shows (artist frame) and hangs -> the wall shows it -> same week:
     "next week" -> next week: a poster in the decoration PC (BLUE POSTER), COPY set.
H61: morning: the clerk asks, watch 1 of 3 -> again in the morning: nothing -> noon: 2 of 3 ->
     evening: LESTER walks in, the battle, PP MAX, DONE -> a free ticket once a week.
H62: the old woman asks -> the grave is plain -> the SOUL HOUSE caretaker's ledger -> the
     grave (GRAVE) -> CLEANSE TAG + SPELL TAG, she's gone.
Screenshots + log in ~/emu/h11/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids

OUT = "h11"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_DRAGONS_TOLD", "FLAG_HOENN_DRAGONS_DONE", "FLAG_HOENN_GOT_ENIGMA_STONE",
            "FLAG_HOENN_PORTRAIT_HUNG", "FLAG_HOENN_PORTRAIT_COPY", "VAR_HOENN_PORTRAIT_WEEK",
            "FLAG_HOENN_FORGERY_TOLD", "FLAG_HOENN_FORGERY_DONE", "FLAG_HOENN_HIDE_FORGER",
            "FLAG_HOENN_WEEKLY_FREE_TICKET", "FLAG_DAILY_PICKED_LOTO_TICKET",
            "FLAG_HOENN_DAILY_WATCH_MORNING", "FLAG_HOENN_DAILY_WATCH_DAY",
            "FLAG_HOENN_VISITOR_TOLD", "FLAG_HOENN_VISITOR_RECORDS", "FLAG_HOENN_VISITOR_GRAVE",
            "FLAG_HOENN_VISITOR_DONE", "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT")
C.update(item_ids("ITEM_STAR_PIECE", "ITEM_PP_MAX", "ITEM_CLEANSE_TAG", "ITEM_SPELL_TAG"))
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


def battle(st, tag, rounds=80):
    k, seen = 0, []
    for i in range(10):
        if E.where(st)[3]:
            break
        E.run([f"loadstate {st}", "press A 4", "wait 90", f"savestate {OUT}/{tag}_in{i}.ss"])
        st = f"{OUT}/{tag}_in{i}.ss"
    while E.where(st)[3] and k < 20:
        E.run([f"loadstate {st}"] + ["press B 4", "wait 30"] * 20 + [f"savestate {OUT}/{tag}b{k}.ss"])
        t, _ = E.fight(f"{OUT}/{tag}b{k}.ss", f"{OUT}/{tag}f{k}.ss", rounds=rounds, shots=f"{OUT}/{tag}{k}", every=6, guard=True)
        seen += [x for x in t if "fainted" in x or "defeated" in x or "CASTFORM" in x]
        st, k = f"{OUT}/{tag}f{k}.ss", k + 1
    show(f"battle {tag}", seen[-8:])
    return settle(st, tries=14)



def new_week(st, tag, hour, where=("LilycoveCity", 27, 10)):
    """next_week lands at midnight; a map load comes before set_hour, or the hour doesn't apply."""
    st = E.next_week(st, f"{OUT}/{tag}w.ss")
    st = at(st, where[0], where[1], where[2], f"{tag}m")
    return E.set_hour(st, f"{OUT}/{tag}h.ss", hour)


def shot(st, name, frames=30):
    E.run([f"loadstate {st}", f"wait {frames}", f"shot {OUT}/{name}.png"])


def dragons():
    s = base()
    # The 2F curator's first-visit scene plays on arrival: get it out of the way first.
    s, t = talk_at(s, "LilycoveCity_LilycoveMuseum_2F", 2, 3, "DOWN", "dz", presses=14)
    st, t = talk_at(s, "LilycoveCity_LilycoveMuseum_2F", 2, 3, "RIGHT", "d0")
    check("the painter asks", E.getflag(st, C["FLAG_HOENN_DRAGONS_TOLD"]) and any("SOUTHERN" in x for x in t))
    st, t = talk_at(st, "LilycoveCity_LilycoveMuseum_2F", 2, 3, "RIGHT", "d1", presses=4)
    check("waiting line", any("gray" in x for x in t))
    st, t = talk_at(st, "LilycoveCity_LilycoveMuseum_2F", 2, 3, "UP", "d1c", presses=3)
    check("canvas grey", any("gray" in x for x in t))
    st = E.poke(st, f"{OUT}/d2p.ss", flags_on=[C["FLAG_HOENN_GOT_ENIGMA_STONE"]])
    g = at(st, "LilycoveCity_LilycoveMuseum_2F", 2, 3, "d2g")
    # The colours, STAR PIECES, then the portrait offer: NO.
    t = E.talk(g, f"{OUT}/d2.ss", face="RIGHT", presses=12, shots=f"{OUT}/d2",
               keys=["A"] * 9 + ["B"] * 3)
    show("d2", t)
    st = settle(f"{OUT}/d2.ss", tries=12)
    check("dragons done, 2 STAR PIECES", E.getflag(st, C["FLAG_HOENN_DRAGONS_DONE"]) and E.has_item(st, C["ITEM_STAR_PIECE"]))
    st, t = talk_at(st, "LilycoveCity_LilycoveMuseum_2F", 2, 3, "UP", "d3c", presses=3)
    check("canvas finished", any("LATIAS" in x for x in t))
    # H60: YES, then COOL (first row), then through the painting.
    g = at(st, "LilycoveCity_LilycoveMuseum_2F", 2, 3, "d4g")
    E.run([f"loadstate {g}", "press RIGHT 3", "wait 10", "press A 4", "wait 90", "press A 4", "wait 60",
           "press A 4", "wait 60", f"shot {OUT}/portrait_style.png", "press A 4", "wait 60",
           "press A 4", "wait 200", "press A 4", "wait 200", f"shot {OUT}/portrait_done.png",
           "press A 4", "wait 300", f"shot {OUT}/portrait_painting.png", f"savestate {OUT}/d4a.ss"])
    st = settle(f"{OUT}/d4a.ss", tries=16)
    check("portrait hung", E.getflag(st, C["FLAG_HOENN_PORTRAIT_HUNG"]) and (E.getvar(st, C["VAR_HOENN_PORTRAIT_WEEK"]) & 0x8000))
    g = at(st, "LilycoveCity_LilycoveMuseum_2F", 19, 3, "d5g")
    E.run([f"loadstate {g}", "press UP 3", "wait 10", "press A 4", "wait 120", "press A 4", "wait 300",
           f"shot {OUT}/portrait_wall.png", f"savestate {OUT}/d5a.ss"])
    st = settle(f"{OUT}/d5a.ss", tries=16)
    st, t = talk_at(st, "LilycoveCity_LilycoveMuseum_2F", 2, 3, "RIGHT", "d6", presses=4)
    check("same week: come back next week", any("next week" in x for x in t))
    st = new_week(st, "d7", 12)
    st, t = talk_at(st, "LilycoveCity_LilycoveMuseum_2F", 2, 3, "RIGHT", "d7", presses=6)
    check("next week: a poster, COPY", E.getflag(st, C["FLAG_HOENN_PORTRAIT_COPY"]) and E.getvar(st, C["VAR_HOENN_PORTRAIT_WEEK"]) == 0
          and any("poster" in x for x in t))


def clerk(st, tag, presses=24):
    return talk_at(st, "LilycoveCity_DepartmentStore_1F", 10, 4, "UP", tag, presses=presses,
                   keys=["A"] * 3 + ["B"] * (presses - 3))


def forgery():
    s = base(hour=8)
    st, t = clerk(s, "f0")
    check("morning: she asks, watch 1", E.getflag(st, C["FLAG_HOENN_FORGERY_TOLD"]) and E.getflag(st, C["FLAG_HOENN_DAILY_WATCH_MORNING"]))
    check("the first count says 1 of three", any("1" in x and "three" in x for x in t))
    st, t = clerk(st, "f1", presses=6)
    check("again this morning: no count", not any("three" in x for x in t))
    st = E.set_hour(st, f"{OUT}/f2h.ss", 12)
    st, t = clerk(st, "f2", presses=6)
    check("noon: 2 of three", any("2" in x and "three" in x for x in t))
    st = E.set_hour(st, f"{OUT}/f3h.ss", 18)
    g = at(st, "LilycoveCity_DepartmentStore_1F", 10, 4, "f3g")
    E.run([f"loadstate {g}", "press UP 3", "wait 10", "press A 4", "wait 90", "press A 4", "wait 150",
           f"shot {OUT}/forger_in.png", "press A 4", "wait 60", "press A 4", "wait 60", "press A 4", "wait 60",
           f"savestate {OUT}/f3a.ss"])
    # LESTER's own sprites: walking up to the counter, then his pic as the battle opens.
    E.run([f"loadstate {g}", "press UP 3", "wait 10", "press A 4", "wait 90", "press A 4"]
          + [c for i in range(12) for c in ("wait 8", f"shot {OUT}/lester_walk{i:02d}.png")])
    E.run([f"loadstate {OUT}/f3a.ss"]
          + [c for i in range(30) for c in (("press A 4",) if i < 8 else ()) + ("wait 40", f"shot {OUT}/lester_intro{i:02d}.png")])
    st = battle(f"{OUT}/f3a.ss", "f4")
    for i in range(6):
        E.run([f"loadstate {st}", "press A 4", "wait 90", f"savestate {OUT}/f5_{i}.ss"])
        st = f"{OUT}/f5_{i}.ss"
    st = settle(st, tries=14)
    check("LESTER caught: PP MAX, DONE, he's gone", E.getflag(st, C["FLAG_HOENN_FORGERY_DONE"])
          and E.has_item(st, C["ITEM_PP_MAX"]) and E.getflag(st, C["FLAG_HOENN_HIDE_FORGER"]))
    st = E.poke(st, f"{OUT}/f6p.ss", flags_on=[C["FLAG_DAILY_PICKED_LOTO_TICKET"]])
    st, t = clerk(st, "f6", presses=6)
    check("a free ticket this week", E.getflag(st, C["FLAG_HOENN_WEEKLY_FREE_TICKET"]))


def visitor():
    s = base()
    st, t = talk_at(s, "MtPyre_1F", 14, 12, "RIGHT", "v0")
    check("she asks about RUSTY", E.getflag(st, C["FLAG_HOENN_VISITOR_TOLD"]))
    st, t = talk_at(st, "MtPyre_2F", 7, 4, "UP", "v1", presses=3)
    check("the grave is plain before the ledger", not E.getflag(st, C["FLAG_HOENN_VISITOR_GRAVE"]))
    out = f"{OUT}/v2.ss"
    t = talk_to(E, st, "LavenderTown_SoulHouse_hns", "Teacher", out, presses=8, shots=f"{OUT}/v2")
    show("v2", t)
    st = settle(out, tries=12)
    check("the caretaker's ledger", E.getflag(st, C["FLAG_HOENN_VISITOR_RECORDS"]))
    st, t = talk_at(st, "MtPyre_2F", 7, 4, "UP", "v3", presses=3)
    check("RUSTY's grave", E.getflag(st, C["FLAG_HOENN_VISITOR_GRAVE"]))
    st, t = talk_at(st, "MtPyre_1F", 14, 12, "RIGHT", "v4", presses=10)
    check("two tags, she's gone", E.getflag(st, C["FLAG_HOENN_VISITOR_DONE"]) and E.has_item(st, C["ITEM_CLEANSE_TAG"])
          and E.has_item(st, C["ITEM_SPELL_TAG"]))


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    if what in ("dragons", "all"):
        dragons()
    if what in ("forgery", "all"):
        forgery()
    if what in ("visitor", "all"):
        visitor()
    print("FAILED:" if FAIL else "ALL OK", *FAIL, sep="\n  ")


main()
