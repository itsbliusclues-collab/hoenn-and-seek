"""2.3 stories, Hoenn line 9: FLANNERY's grandfather (H50), the egg lady's second egg (H51),
the pearl and the SPOINK (H52), the LAVA COOKIE stand (H53).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h9_run.py [grandpa|egg|spoink|cookie|all]
H50: no BLAISE before FLANNERY's BADGE -> FLANNERY asks to spar -> spar 1 -> again today: no
     -> next day spar 2 -> (poked: two won) spar 3 -> BLAISE: the watch scene, his battle,
     TM118 + CHARCOAL.
H51: the egg woman (first egg taken) tells -> same day: tomorrow -> next day: HAPPINY egg,
     OVAL STONE, DESTINY KNOT.
H52: the GRUMPIG just soaks -> the fading SPOINK on JAGGED PASS -> the GRUMPIG battle ->
     the pearl -> the SPOINK: SHELL BELL, it moves into LAVARIDGE's hot spring.
H53: the cookie lady is out of flour -> FALLARBOR's MART woman gives the flour ->
     cookie lady: 5 LAVA COOKIES -> no second box this week -> next week, another box.
Screenshots + log in ~/emu/h9/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids

OUT = "h9"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_GRANDPA", "FLAG_HOENN_DAILY_GRANDPA_SPAR", "FLAG_HOENN_HIDE_GRANDPA",
            "FLAG_HOENN_STAMP_GYM_4", "FLAG_RECEIVED_TM_OVERHEAT", "TRAINER_FLANNERY_1",
            "HOENN_TRAINER_FLAGS_START", "HOENN_TRAINERS_START",
            "FLAG_RECEIVED_LAVARIDGE_EGG", "FLAG_HOENN_EGG2_TOLD", "FLAG_HOENN_EGG2_GIVEN",
            "FLAG_HOENN_SPOINK_TOLD", "FLAG_HOENN_SPOINK_PEARL", "FLAG_HOENN_SPOINK_DONE",
            "FLAG_HOENN_HIDE_PASS_SPOINK", "FLAG_HOENN_HIDE_SPRING_GRUMPIG", "FLAG_HOENN_HIDE_SPRING_SPOINK",
            "FLAG_HOENN_COOKIE_TOLD", "FLAG_HOENN_COOKIE_FLOUR", "FLAG_HOENN_COOKIE_DONE", "FLAG_HOENN_WEEKLY_COOKIES",
            "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT")
C.update(item_ids("ITEM_TM118", "ITEM_CHARCOAL", "ITEM_OVAL_STONE", "ITEM_DESTINY_KNOT", "ITEM_SHELL_BELL",
                  "ITEM_LAVA_COOKIE"))
FLANNERY_BEATEN = C["HOENN_TRAINER_FLAGS_START"] + C["TRAINER_FLANNERY_1"] - C["HOENN_TRAINERS_START"]
FAIL = []
GYM = "LavaridgeTown_Gym_1F"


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
    s = E.set_weekday(s, f"{OUT}/_3w.ss", "WED")
    return E.set_hour(s, f"{OUT}/_3.ss", 12)


def battle(st, tag, rounds=80):
    """Fight until the battle is over (press B through the intro first)."""
    k, seen = 0, []
    for i in range(10):  # press A through the last boxes until the battle starts
        if E.where(st)[3]:
            break
        E.run([f"loadstate {st}", "press A 4", "wait 90", f"savestate {OUT}/{tag}_in{i}.ss"])
        st = f"{OUT}/{tag}_in{i}.ss"
    while E.where(st)[3] and k < 20:
        E.run([f"loadstate {st}"] + ["press B 4", "wait 30"] * 20 + [f"savestate {OUT}/{tag}b{k}.ss"])
        t, inb = E.fight(f"{OUT}/{tag}b{k}.ss", f"{OUT}/{tag}f{k}.ss", rounds=rounds, shots=f"{OUT}/{tag}{k}", every=20, guard=True, hp=1)
        seen += [x for x in t if "sent out" in x or "defeated" in x or "fainted" in x]
        st, k = f"{OUT}/{tag}f{k}.ss", k + 1
    show(f"battle {tag}", seen[-6:])
    return settle(st, tries=14)


def talk_flannery(s, tag, presses=8):
    t = talk_to(E, s, GYM, "LavaridgeTown_Gym_1F_EventScript_Flannery", f"{OUT}/{tag}.ss", presses=presses, shots=f"{OUT}/{tag}")
    show(tag, t)
    return f"{OUT}/{tag}.ss", t


def talk_grandpa(s, tag, presses=8):
    g = at(s, GYM, 16, 16, tag + "g")
    t = E.talk(g, f"{OUT}/{tag}.ss", face="RIGHT", presses=presses, shots=f"{OUT}/{tag}")
    show(tag, t)
    return f"{OUT}/{tag}.ss", t


def grandpa():
    s = base()
    g = at(s, GYM, 16, 16, "p0g")
    check("no BLAISE before FLANNERY's BADGE", E.getflag(g, C["FLAG_HOENN_HIDE_GRANDPA"]))
    s = E.poke(s, f"{OUT}/p1.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_4"], C["FLAG_RECEIVED_TM_OVERHEAT"], FLANNERY_BEATEN])
    g = at(s, GYM, 16, 16, "p1g")
    check("BLAISE in the GYM", not E.getflag(g, C["FLAG_HOENN_HIDE_GRANDPA"]))
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/blaise.png"])
    st, t = talk_grandpa(s, "p1b", presses=6)
    st = settle(st)
    check("BLAISE's intro", any("BLAISE" in x for x in t))
    st, t = talk_flannery(st, "p2", presses=6)
    check("FLANNERY asks to spar", E.getvar(st, C["VAR_HOENN_STORY_GRANDPA"]) == 1)
    st = battle(st, "spar1")
    check("spar 1 won", E.getvar(st, C["VAR_HOENN_STORY_GRANDPA"]) == 2)
    check("daily spar flag", E.getflag(st, C["FLAG_HOENN_DAILY_GRANDPA_SPAR"]))
    st, t = talk_flannery(st, "p3", presses=4)
    st = settle(st)
    check("no second spar today", E.getvar(st, C["VAR_HOENN_STORY_GRANDPA"]) == 2 and any("tomorrow" in x for x in t))
    # the next day: a new spar
    n = E.next_week(st, f"{OUT}/p4n.ss")
    n = E.set_weekday(at(n, "LavaridgeTown", 10, 10, "p4a"), f"{OUT}/p4w.ss", "THU")
    n = E.set_hour(n, f"{OUT}/p4h.ss", 12)
    check("daily flag cleared next day", not E.getflag(n, C["FLAG_HOENN_DAILY_GRANDPA_SPAR"]))
    n, t = talk_flannery(n, "p5", presses=6)
    n = battle(n, "spar2")
    check("spar 2 won", E.getvar(n, C["VAR_HOENN_STORY_GRANDPA"]) == 3)
    # the third (poked: daily flag off)
    n = E.poke(n, f"{OUT}/p6.ss", flags_off=[C["FLAG_HOENN_DAILY_GRANDPA_SPAR"]])
    n, t = talk_flannery(n, "p7", presses=6)
    n = battle(n, "spar3")
    check("three spars: READY", E.getvar(n, C["VAR_HOENN_STORY_GRANDPA"]) == 4)
    n, t = talk_grandpa(n, "p8", presses=14)
    check("the watch scene", any("CAMERUPT" in x for x in t))
    check("WATCHED", E.getvar(n, C["VAR_HOENN_STORY_GRANDPA"]) >= 5)
    n = battle(n, "blaise")
    check("BLAISE beaten: DONE", E.getvar(n, C["VAR_HOENN_STORY_GRANDPA"]) == 6)
    check("TM118 given", E.has_item(n, C["ITEM_TM118"]))
    check("CHARCOAL given", E.has_item(n, C["ITEM_CHARCOAL"]))
    n, t = talk_flannery(n, "p9", presses=4)
    n = settle(n)
    check("FLANNERY's own line afterwards", not E.where(n)[3])


def egg_woman(s, tag, presses=8):
    t = talk_to(E, s, "LavaridgeTown", "LavaridgeTown_EventScript_EggWoman", f"{OUT}/{tag}.ss", presses=presses, shots=f"{OUT}/{tag}")
    show(tag, t)
    return settle(f"{OUT}/{tag}.ss"), t


def egg():
    s = E.poke(base(), f"{OUT}/e0.ss", flags_on=[C["FLAG_RECEIVED_LAVARIDGE_EGG"]])
    # free a party slot (the debug party is 6)
    import mon
    s2 = f"{OUT}/e0f.ss"
    mon.free_last_slot(E, s, s2)
    s, t = egg_woman(s2, "e1", presses=10)
    check("she tells you", E.getflag(s, C["FLAG_HOENN_EGG2_TOLD"]))
    s, t = egg_woman(s, "e2", presses=4)
    check("same day: tomorrow", not E.getflag(s, C["FLAG_HOENN_EGG2_GIVEN"]) and any("tomorrow" in x for x in t))
    n = E.next_week(s, f"{OUT}/e3n.ss")
    n = E.set_hour(at(n, "LavaridgeTown", 10, 10, "e3a"), f"{OUT}/e3h.ss", 12)
    n, t = egg_woman(n, "e4", presses=12)
    check("the egg given", E.getflag(n, C["FLAG_HOENN_EGG2_GIVEN"]))
    check("OVAL STONE", E.has_item(n, C["ITEM_OVAL_STONE"]))
    check("DESTINY KNOT", E.has_item(n, C["ITEM_DESTINY_KNOT"]))
    n, t = egg_woman(n, "e5", presses=4)
    check("afterwards her own line", E.getflag(n, C["FLAG_HOENN_EGG2_GIVEN"]))


def spoink():
    s = base()
    g = at(s, "LavaridgeTown", 3, 4, "s0g")
    check("GRUMPIG in the hot spring", not E.getflag(g, C["FLAG_HOENN_HIDE_SPRING_GRUMPIG"]))
    check("no SPOINK in the spring yet", E.getflag(g, C["FLAG_HOENN_HIDE_SPRING_SPOINK"]))
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/spring_grumpig.png"])
    t = E.talk(g, f"{OUT}/s1.ss", face="UP", presses=4, shots=f"{OUT}/grumpig_soaks")
    show("GRUMPIG soaks", t)
    s = settle(f"{OUT}/s1.ss")
    check("no battle before the SPOINK", not E.where(s)[3])
    p = at(s, "JaggedPass", 19, 21, "s2g")
    E.run([f"loadstate {p}", "wait 30", f"shot {OUT}/pass_spoink.png"])
    t = E.talk(p, f"{OUT}/s2.ss", face="UP", presses=8, shots=f"{OUT}/pass_spoink")
    show("SPOINK fading", t)
    s = settle(f"{OUT}/s2.ss")
    check("told", E.getflag(s, C["FLAG_HOENN_SPOINK_TOLD"]))
    g = at(s, "LavaridgeTown", 3, 4, "s3g")
    t = E.talk(g, f"{OUT}/s3.ss", face="UP", presses=6, shots=f"{OUT}/grumpig_fight")
    show("GRUMPIG challenge", t)
    s = battle(f"{OUT}/s3.ss", "grumpig")
    check("the pearl", E.getflag(s, C["FLAG_HOENN_SPOINK_PEARL"]))
    g = at(s, "LavaridgeTown", 3, 4, "s4g")
    check("the GRUMPIG has gone", E.getflag(g, C["FLAG_HOENN_HIDE_SPRING_GRUMPIG"]))
    p = at(s, "JaggedPass", 19, 21, "s5g")
    t = E.talk(p, f"{OUT}/s5.ss", face="UP", presses=12, shots=f"{OUT}/pass_pearl")
    show("SPOINK gets its pearl", t)
    s = settle(f"{OUT}/s5.ss")
    check("SHELL BELL", E.has_item(s, C["ITEM_SHELL_BELL"]))
    check("done", E.getflag(s, C["FLAG_HOENN_SPOINK_DONE"]))
    g = at(s, "LavaridgeTown", 3, 4, "s6g")
    check("the SPOINK lives in the hot spring", not E.getflag(g, C["FLAG_HOENN_HIDE_SPRING_SPOINK"]))
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/spring_spoink.png"])
    t = E.talk(g, f"{OUT}/s7.ss", face="UP", presses=4, shots=f"{OUT}/spring_spoink_talk")
    show("SPOINK at home", t)
    p = at(s, "JaggedPass", 19, 21, "s8g")
    check("no SPOINK on the pass", E.getflag(p, C["FLAG_HOENN_HIDE_PASS_SPOINK"]))


def cookie_lady(s, tag, presses=8):
    t = talk_to(E, s, "MtChimney", "MtChimney_EventScript_LavaCookieLady", f"{OUT}/{tag}.ss", presses=presses, shots=f"{OUT}/{tag}")
    show(tag, t)
    return settle(f"{OUT}/{tag}.ss"), t


def cookie():
    s = base()
    s, t = cookie_lady(s, "c1", presses=8)
    check("out of flour", E.getflag(s, C["FLAG_HOENN_COOKIE_TOLD"]))
    t = talk_to(E, s, "FallarborTown_Mart", "FallarborTown_Mart_EventScript_Woman", f"{OUT}/c2.ss", presses=8, shots=f"{OUT}/mart_flour")
    show("MART woman", t)
    s = settle(f"{OUT}/c2.ss")
    check("the flour", E.getflag(s, C["FLAG_HOENN_COOKIE_FLOUR"]))
    s, t = cookie_lady(s, "c3", presses=12)
    check("cookie stand open again", E.getflag(s, C["FLAG_HOENN_COOKIE_DONE"]))
    check("LAVA COOKIES given", E.has_item(s, C["ITEM_LAVA_COOKIE"]))
    check("weekly box taken", E.getflag(s, C["FLAG_HOENN_WEEKLY_COOKIES"]))
    s, t = cookie_lady(s, "c4", presses=4)
    n = E.next_week(s, f"{OUT}/c5n.ss")
    n = E.set_hour(at(n, "MtChimney", 10, 10, "c5a"), f"{OUT}/c5h.ss", 12)
    check("weekly flag cleared", not E.getflag(n, C["FLAG_HOENN_WEEKLY_COOKIES"]))
    n, t = cookie_lady(n, "c6", presses=10)
    check("a new box next week", E.getflag(n, C["FLAG_HOENN_WEEKLY_COOKIES"]))


what = sys.argv[1] if len(sys.argv) > 1 else "all"
if what in ("grandpa", "all"):
    grandpa()
if what in ("egg", "all"):
    egg()
if what in ("spoink", "all"):
    spoink()
if what in ("cookie", "all"):
    cookie()
print("FAILURES:", FAIL or "none")
