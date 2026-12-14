"""2.3 stories, Hoenn line 10a: the KECLEON's shop (H54) and WINONA's SWABLU (H55).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h10a_run.py [kecleon|swablu|all]
H54: no DEVON SCOPE: "something unseeable" -> with it: the KECLEON shows itself and asks
     -> the FORTREE SABLEYE appears, the ROUTE 120/119 ones are out -> three SABLEYE
     battles (each drops its bundle) -> TM110 and the shop -> visible on the next load.
H55: WINONA (beaten, AERIAL ACE given) asks -> no SWABLU on a WEDNESDAY -> SATURDAY day:
     the SWABLU on the clifftop, YES (home) -> WINONA: TM102 -> a wing on the bridge,
     none the second time today.
Screenshots + log in ~/emu/h10a/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids

OUT = "h10a"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_KECLEON_SEEN", "FLAG_HOENN_KECLEON_TOLD", "FLAG_HOENN_KECLEON_STOCK_1",
            "FLAG_HOENN_KECLEON_STOCK_2", "FLAG_HOENN_KECLEON_STOCK_3", "FLAG_HOENN_KECLEON_DONE",
            "FLAG_HOENN_HIDE_SABLEYE_120", "FLAG_HOENN_HIDE_SABLEYE_FORTREE", "FLAG_HOENN_HIDE_SABLEYE_119",
            "FLAG_HOENN_SWABLU_TOLD", "FLAG_HOENN_SWABLU_FOUND", "FLAG_HOENN_SWABLU_HOME", "FLAG_HOENN_SWABLU_DONE",
            "FLAG_HOENN_HIDE_CLIFF_SWABLU", "FLAG_HOENN_DAILY_BRIDGE_WING", "FLAG_HOENN_WEEKLY_CHORUS",
            "FLAG_HOENN_STAMP_GYM_6", "FLAG_HOENN_WINONA_BACK", "FLAG_RECEIVED_TM_AERIAL_ACE", "TRAINER_WINONA_1",
            "HOENN_TRAINER_FLAGS_START", "HOENN_TRAINERS_START",
            "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT")
C.update(item_ids("ITEM_DEVON_SCOPE", "ITEM_TM110", "ITEM_TM102", "ITEM_HEALTH_FEATHER", "ITEM_SWIFT_FEATHER"))
WINONA_BEATEN = C["HOENN_TRAINER_FLAGS_START"] + C["TRAINER_WINONA_1"] - C["HOENN_TRAINERS_START"]
FEATHERS = range(C["ITEM_HEALTH_FEATHER"], C["ITEM_SWIFT_FEATHER"] + 1)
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


def battle(st, tag, rounds=80):
    """Press A through the boxes until the battle starts, then fight until it's over."""
    k, seen = 0, []
    for i in range(10):
        if E.where(st)[3]:
            break
        E.run([f"loadstate {st}", "press A 4", "wait 90", f"savestate {OUT}/{tag}_in{i}.ss"])
        st = f"{OUT}/{tag}_in{i}.ss"
    while E.where(st)[3] and k < 20:
        E.run([f"loadstate {st}"] + ["press B 4", "wait 30"] * 20 + [f"savestate {OUT}/{tag}b{k}.ss"])
        t, _ = E.fight(f"{OUT}/{tag}b{k}.ss", f"{OUT}/{tag}f{k}.ss", rounds=rounds, shots=f"{OUT}/{tag}{k}", every=20, guard=True)
        seen += [x for x in t if "fainted" in x or "defeated" in x]
        st, k = f"{OUT}/{tag}f{k}.ss", k + 1
    show(f"battle {tag}", seen[-4:])
    return settle(st, tries=14)


def kecleon_talk(s, tag, presses=6, keys=None):
    g = at(s, "FortreeCity", 8, 14, tag + "g")
    t = E.talk(g, f"{OUT}/{tag}.ss", face="UP", presses=presses, shots=f"{OUT}/{tag}", keys=keys)
    show(tag, t)
    return f"{OUT}/{tag}.ss", t


def sableye(s, mapname, script, flag, tag):
    st = f"{OUT}/{tag}.ss"
    t = talk_to(E, s, mapname, script, st, presses=3, shots=f"{OUT}/{tag}")
    show(tag, t)
    st = battle(st, tag + "_b")
    st = settle(st, tries=10)
    check(f"{tag}: bundle back", E.getflag(st, C[flag]))
    return st


def kecleon():
    s = base()
    st, t = kecleon_talk(s, "k0", presses=3)
    st = settle(st)
    check("without the DEVON SCOPE: something unseeable", any("unseeable" in x.lower() or "something" in x.lower() for x in t)
          and not E.getflag(st, C["FLAG_HOENN_KECLEON_SEEN"]))
    s = E.give_item(s, f"{OUT}/k1i.ss", C["ITEM_DEVON_SCOPE"], pocket=5)
    st, t = kecleon_talk(s, "k1", presses=10)
    st = settle(st)
    check("the scope shows the KECLEON", E.getflag(st, C["FLAG_HOENN_KECLEON_SEEN"]))
    check("it tells about the SABLEYE", E.getflag(st, C["FLAG_HOENN_KECLEON_TOLD"]))
    E.run([f"loadstate {st}", "wait 30", f"shot {OUT}/kecleon_seen.png"])
    st = sableye(st, "FortreeCity", "HoennSeek_EventScript_SableyeFortree", "FLAG_HOENN_KECLEON_STOCK_2", "k2")
    r = at(st, "Route120", 31, 14, "k3a")
    check("ROUTE 120 SABLEYE out", not E.getflag(r, C["FLAG_HOENN_HIDE_SABLEYE_120"]))
    st = sableye(r, "Route120", "HoennSeek_EventScript_SableyeRoute120", "FLAG_HOENN_KECLEON_STOCK_1", "k3")
    r = at(st, "Route119", 16, 31, "k4a")
    st = sableye(r, "Route119", "HoennSeek_EventScript_SableyeRoute119", "FLAG_HOENN_KECLEON_STOCK_3", "k4")
    st = at(st, "Route119", 16, 31, "k4z")
    check("ROUTE 119 SABLEYE gone after its bundle", E.getflag(st, C["FLAG_HOENN_HIDE_SABLEYE_119"]))
    st, t = kecleon_talk(st, "k5", presses=8)
    E.run([f"loadstate {st}", "wait 60", f"shot {OUT}/kecleon_shop.png", "press A 4", "wait 60", f"shot {OUT}/kecleon_shop_list.png"])
    st = settle(st, tries=12)
    check("TM110 given", E.has_item(st, C["ITEM_TM110"]))
    check("the shop is open (DONE)", E.getflag(st, C["FLAG_HOENN_KECLEON_DONE"]))
    st, t = kecleon_talk(st, "k6", presses=3)
    E.run([f"loadstate {st}", "wait 60", f"shot {OUT}/kecleon_again.png"])
    settle(st, tries=12)


def swablu():
    s = base("WED")
    s = E.poke(s, f"{OUT}/w0.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_6"], C["FLAG_HOENN_WINONA_BACK"],
                                             C["FLAG_RECEIVED_TM_AERIAL_ACE"], WINONA_BEATEN])
    st = f"{OUT}/w1.ss"
    t = talk_to(E, s, "FortreeCity_Gym", "FortreeCity_Gym_EventScript_Winona", st, presses=6, shots=f"{OUT}/w1")
    show("WINONA asks", t)
    st = settle(st)
    check("WINONA asks about the SWABLU", E.getflag(st, C["FLAG_HOENN_SWABLU_TOLD"]))
    c = at(st, "MeteorFalls_Clifftop_hoenn", 9, 7, "w2")
    check("no SWABLU on a WEDNESDAY", E.getflag(c, C["FLAG_HOENN_HIDE_CLIFF_SWABLU"]))
    c = E.set_weekday(c, f"{OUT}/w3w.ss", "SAT")
    c = E.set_hour(c, f"{OUT}/w3h.ss", 13)
    c = at(c, "MeteorFalls_Clifftop_hoenn", 9, 6, "w3")
    check("the SWABLU waits on a SATURDAY", not E.getflag(c, C["FLAG_HOENN_HIDE_CLIFF_SWABLU"]))
    E.run([f"loadstate {c}", "wait 30", f"shot {OUT}/cliff_swablu.png"])
    t = E.talk(c, f"{OUT}/w4.ss", face="UP", presses=6, shots=f"{OUT}/w4")
    show("SWABLU", t)
    st = settle(f"{OUT}/w4.ss")
    check("found, sent home (YES)", E.getflag(st, C["FLAG_HOENN_SWABLU_FOUND"]) and E.getflag(st, C["FLAG_HOENN_SWABLU_HOME"]))
    st = E.set_weekday(st, f"{OUT}/w5w.ss", "MON")
    st5 = f"{OUT}/w5.ss"
    t = talk_to(E, st, "FortreeCity_Gym", "FortreeCity_Gym_EventScript_Winona", st5, presses=8, shots=f"{OUT}/w5")
    show("WINONA thanks", t)
    st = settle(st5)
    check("TM102 given", E.has_item(st, C["ITEM_TM102"]) and E.getflag(st, C["FLAG_HOENN_SWABLU_DONE"]))
    b = at(st, "FortreeCity", 13, 4, "w6")
    t = E.talk(b, f"{OUT}/w6t.ss", face="RIGHT", presses=4, shots=f"{OUT}/w6")
    show("bridge", t)
    st = settle(f"{OUT}/w6t.ss")
    check("a wing on the bridge", any(E.has_item(st, i) for i in FEATHERS) and E.getflag(st, C["FLAG_HOENN_DAILY_BRIDGE_WING"]))
    b = at(st, "FortreeCity", 21, 14, "w7")
    t = E.talk(b, f"{OUT}/w7t.ss", face="RIGHT", presses=3)
    show("bridge again", t)
    check("nothing more today", not t)


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    if what in ("kecleon", "all"):
        kecleon()
    if what in ("swablu", "all"):
        swablu()
    print("FAILED:" if FAIL else "ALL OK", *FAIL, sep="\n  ")


main()
