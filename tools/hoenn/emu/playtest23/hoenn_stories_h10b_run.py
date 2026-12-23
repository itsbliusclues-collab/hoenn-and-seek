"""2.3 stories, Hoenn line 10b: the bog readings (H56), the CASTFORM test (H57) and the
PELIPPER post (H58).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h10b_run.py [bog|castform|post|all]
H56: the INSTITUTE's field worker asks -> the three gauges are out -> each is still on a
     normal day and records on its weather day (119: stage 2, 120 and 121: stage 1) ->
     three rocks, PEAT BLOCK and LIGHT CLAY -> nothing more this week -> a PEAT BLOCK next week.
H57: CASTFORM not leading: "put it at the front" (TOLD_NEED) -> leading: YES, the battle
     (PELIPPER, TORKOAL, SNOVER) -> a weather rock (HEAT ROCK first) -> his old line after.
H58: the bird-post lady asks; can't start in the evening -> noon: five letters -> two
     delivered, then 7 PM: the third is late -> she takes them back -> next day: all five ->
     3 RETRO MAIL -> nothing more this week -> next week a round gives a PP UP.
Screenshots + log in ~/emu/h10b/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids
from mon import read_mon, OFF

OUT = "h10b"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_BOG_TOLD", "FLAG_HOENN_BOG_READ_119", "FLAG_HOENN_BOG_READ_120", "FLAG_HOENN_BOG_READ_121",
            "FLAG_HOENN_BOG_DONE", "FLAG_HOENN_HIDE_GAUGES", "VAR_HOENN_BOG_PAID", "FLAG_HOENN_WEEKLY_PEAT",
            "FLAG_HOENN_CASTFORM_TOLD", "FLAG_HOENN_CASTFORM_TOLD_NEED", "FLAG_HOENN_CASTFORM_DONE", "FLAG_RECEIVED_CASTFORM",
            "FLAG_HOENN_POST_TOLD", "FLAG_HOENN_POST_DONE", "VAR_HOENN_POST", "FLAG_HOENN_DAILY_POST", "FLAG_HOENN_WEEKLY_POST",
            "SPECIES_CASTFORM_NORMAL", "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT")
C.update(item_ids("ITEM_DAMP_ROCK", "ITEM_SMOOTH_ROCK", "ITEM_ICY_ROCK", "ITEM_HEAT_ROCK", "ITEM_PEAT_BLOCK",
                  "ITEM_LIGHT_CLAY", "ITEM_RETRO_MAIL", "ITEM_PP_UP"))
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


def set_species(state_in, state_out, slot, species):
    """Rewrite a party Pokémon's species (substruct 0) and its checksum (as in h3's run)."""
    b, raw, sec, subs, pers, otid = read_mon(E, state_in, slot)
    i0 = OFF[0][pers % 24] * 12
    w = struct.unpack_from('<H', sec, i0)[0]
    struct.pack_into('<H', sec, i0, (w & ~0x7ff) | species)
    chk = 0
    for i in range(12):
        v = struct.unpack_from('<I', sec, i * 4)[0]
        chk += v + (v >> 16)
    cmds = [f"loadstate {state_in}", f"w16 {b + 28:x} {chk & 0xffff}"]
    for i in range(12):
        cmds.append(f"w32 {b + 32 + i * 4:x} {struct.unpack_from('<I', sec, i * 4)[0] ^ (pers ^ otid)}")
    cmds.append(f"savestate {state_out}")
    E.run(cmds)
    return state_out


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


GAUGES = [("Route119", 3, 34, "FLAG_HOENN_BOG_READ_119", 2, 0),
          ("Route120", 38, 65, "FLAG_HOENN_BOG_READ_120", 1, 0),
          ("Route121", 17, 5, "FLAG_HOENN_BOG_READ_121", 1, 0)]


def bog():
    s = base()
    st, t = talk_at(s, "Route119_WeatherInstitute_1F", 5, 5, "UP", "b0")
    check("the field worker asks", E.getflag(st, C["FLAG_HOENN_BOG_TOLD"]))
    for i, (m, x, y, flag, wet, dry) in enumerate(GAUGES):
        st = E.set_weather_stage(st, f"{OUT}/b{i}d_w.ss", dry)
        g = at(st, m, x, y, f"b{i}d")
        check(f"{m}: gauge out", not E.getflag(g, C["FLAG_HOENN_HIDE_GAUGES"]))
        E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/gauge_{m}.png"])
        st, t = talk_at(st, m, x, y, "UP", f"b{i}s", presses=4)
        check(f"{m}: still on a normal day", any("still" in x for x in t) and not E.getflag(st, C[flag]))
        st = E.set_weather_stage(st, f"{OUT}/b{i}w_w.ss", wet)
        st, t = talk_at(st, m, x, y, "UP", f"b{i}r", presses=4)
        check(f"{m}: records on its weather day", E.getflag(st, C[flag]))
    st = E.set_weather_stage(st, f"{OUT}/b5_w.ss", 0)
    st, t = talk_at(st, "Route119_WeatherInstitute_1F", 5, 5, "UP", "b5", presses=16)
    check("three rocks", all(E.has_item(st, C[i]) for i in ("ITEM_DAMP_ROCK", "ITEM_SMOOTH_ROCK", "ITEM_ICY_ROCK")))
    check("PEAT BLOCK + LIGHT CLAY, done", E.has_item(st, C["ITEM_PEAT_BLOCK"]) and E.has_item(st, C["ITEM_LIGHT_CLAY"])
          and E.getflag(st, C["FLAG_HOENN_BOG_DONE"]) and E.getvar(st, C["VAR_HOENN_BOG_PAID"]) == 3)
    st, t = talk_at(st, "Route119_WeatherInstitute_1F", 5, 5, "UP", "b6", presses=4)
    check("nothing more this week", any("next week" in x for x in t))
    st = new_week(st, "b7", 12)
    st, t = talk_at(st, "Route119_WeatherInstitute_1F", 5, 5, "UP", "b7", presses=4)
    check("a PEAT BLOCK next week", E.getflag(st, C["FLAG_HOENN_WEEKLY_PEAT"]) and any("PEAT" in x for x in t))


def castform():
    s = base()
    s = E.poke(s, f"{OUT}/c0p.ss", flags_on=[C["FLAG_RECEIVED_CASTFORM"]])
    st, t = talk_at(s, "Route119_WeatherInstitute_2F", 2, 3, "UP", "c1", presses=10)
    check("asks; CASTFORM not leading", E.getflag(st, C["FLAG_HOENN_CASTFORM_TOLD"]) and E.getflag(st, C["FLAG_HOENN_CASTFORM_TOLD_NEED"]))
    st = set_species(st, f"{OUT}/c2s.ss", 0, C["SPECIES_CASTFORM_NORMAL"])
    g = at(st, "Route119_WeatherInstitute_2F", 2, 3, "c2g")
    E.run([f"loadstate {g}", "press A 4", "wait 120", "press A 4", "wait 90", f"shot {OUT}/castform_ask.png",
           f"savestate {OUT}/c2a.ss"])
    t = E.talk(g, f"{OUT}/c2.ss", face="UP", presses=3, keys=["A"] * 3, shots=f"{OUT}/c2")
    show("c2", t)
    st = battle(f"{OUT}/c2.ss", "c3")
    check("the test is done", E.getflag(st, C["FLAG_HOENN_CASTFORM_DONE"]))
    check("HEAT ROCK given (the first one you don't have)", E.has_item(st, C["ITEM_HEAT_ROCK"]))
    st, t = talk_at(st, "Route119_WeatherInstitute_2F", 2, 3, "UP", "c4", presses=4)


POST = [("FortreeCity_House1", "FortreeCity_House1_EventScript_ExpertF"),
        ("FortreeCity_House5", "FortreeCity_House5_EventScript_Man"),
        ("LilycoveCity_House2", "LilycoveCity_House2_EventScript_FatMan"),
        ("LilycoveCity_House3", "LilycoveCity_House3_EventScript_PokefanF"),
        ("LilycoveCity_House4", "LilycoveCity_House4_EventScript_Man2")]


def lady(st, tag, presses=8):
    """She wanders round her room, so find her by her script. A first press can miss her,
    so go on with A until the talk ends: settle's B would answer NO to "Will you carry them?"."""
    out = f"{OUT}/{tag}.ss"
    t = talk_to(E, st, "FortreeCity_House4", "FortreeCity_House4_EventScript_Woman", out, presses=presses,
                shots=f"{OUT}/{tag}")
    for i in range(12):
        if idle(out):
            break
        t += E.talk(out, f"{OUT}/{tag}_a{i}.ss", presses=1, shots=f"{OUT}/{tag}_a{i}")
        out = f"{OUT}/{tag}_a{i}.ss"
    show(tag, t)
    return settle(out, tries=12), t


def new_week(st, tag, hour):
    """next_week lands at midnight; a map load comes before set_hour, or the hour doesn't apply."""
    st = E.next_week(st, f"{OUT}/{tag}w.ss")
    st = at(st, "FortreeCity", 8, 14, f"{tag}m")
    return E.set_hour(st, f"{OUT}/{tag}h.ss", hour)


def deliver(st, i, tag):
    m, script = POST[i]
    out = f"{OUT}/{tag}.ss"
    for i in range(5):  # a wanderer can step away: wait a bit longer, so they move differently
        t = talk_to(E, st, m, script, out, presses=6, shots=f"{OUT}/{tag}")
        if t:
            break
        st = E.steps(st, f"{OUT}/{tag}_w{i}.ss", [("wait", 37)])
    show(tag, t)
    return settle(out, tries=12), t


def post():
    s = base(hour=19)
    st, t = lady(s, "p0")
    check("she asks; too late to start in the evening", E.getflag(st, C["FLAG_HOENN_POST_TOLD"])
          and E.getvar(st, C["VAR_HOENN_POST"]) == 0 and any("6 PM" in x for x in t))
    st = E.set_hour(st, f"{OUT}/p1h.ss", 12)
    st, t = lady(st, "p1")
    check("noon: she gives five letters", E.getvar(st, C["VAR_HOENN_POST"]) == 0x20 and E.getflag(st, C["FLAG_HOENN_DAILY_POST"]))
    g = at(st, "FortreeCity_House4", 6, 5, "p1z")
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/post_house.png"])
    st, t = deliver(st, 0, "p2")
    st, t = deliver(st, 2, "p3")
    check("two delivered", E.getvar(st, C["VAR_HOENN_POST"]) == 0x25)
    st = E.set_hour(st, f"{OUT}/p4h.ss", 19)
    st, t = deliver(st, 4, "p4")
    check("7 PM: late", E.getvar(st, C["VAR_HOENN_POST"]) == 0x40)
    st, t = lady(st, "p5")
    check("she takes them back", E.getvar(st, C["VAR_HOENN_POST"]) == 0)
    # The next day: daily flags only clear when the day count moves, so clear the post's.
    st = E.poke(st, f"{OUT}/p6d.ss", flags_off=[C["FLAG_HOENN_DAILY_POST"]])
    st = E.set_hour(st, f"{OUT}/p6h.ss", 10)
    st, t = lady(st, "p6")
    check("next morning: letters again", E.getvar(st, C["VAR_HOENN_POST"]) == 0x20)
    for i in range(5):
        st, t = deliver(st, i, f"p7_{i}")
    check("all five delivered", E.getvar(st, C["VAR_HOENN_POST"]) == 0x3F)
    st, t = lady(st, "p8", presses=10)
    check("3 RETRO MAIL, done", E.has_item(st, C["ITEM_RETRO_MAIL"]) and E.getflag(st, C["FLAG_HOENN_POST_DONE"])
          and E.getvar(st, C["VAR_HOENN_POST"]) == 0)
    st, t = talk_to(E, st, "FortreeCity_House4", "HoennSeek_EventScript_PostPelipper", f"{OUT}/p8p.ss", presses=4), None
    st = settle(f"{OUT}/p8p.ss")
    st = E.set_weekday(st, f"{OUT}/p9w.ss", "FRI")
    st = E.set_hour(st, f"{OUT}/p9h.ss", 10)
    st, t = lady(st, "p9")
    check("nothing more this week", E.getvar(st, C["VAR_HOENN_POST"]) == 0)
    st = new_week(st, "p10", 10)
    st, t = lady(st, "p10")
    for i in range(5):
        st, t = deliver(st, i, f"p11_{i}")
    st, t = lady(st, "p12")
    check("next week's round: a PP UP", E.has_item(st, C["ITEM_PP_UP"]) and E.getflag(st, C["FLAG_HOENN_WEEKLY_POST"]))


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    if what in ("bog", "all"):
        bog()
    if what in ("castform", "all"):
        castform()
    if what in ("post", "all"):
        post()
    print("FAILED:" if FAIL else "ALL OK", *FAIL, sep="\n  ")


main()
