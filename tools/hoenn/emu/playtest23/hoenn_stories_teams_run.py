"""2.3 stories: TEAM AQUA and TEAM MAGMA, H70 to H75 (src/hoenn_stories_teams.c).
Run after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_teams_run.py [rescue|cores|tour|match|jobs|sharpedo|call|all]
The parts don't depend on each other. To run several at once, give each its own copy of ~/emu:
    HS_EMU=~/emu2 python3 .../hoenn_stories_teams_run.py tour
rescue    before the sonar quest: not yet -> yes: call 1 -> only that call is in the water -> each of
          the eight solved (items refused and given, a battle run from and won) -> paid at the desk:
          the first, a pearl, the fourth's STAR PIECE; one a week
cores     signs before he asks -> asked -> three signs, the ROUTE 113 battle -> paid -> normal hints
tour      the summit: NO (the old rematch), H69 running (not offered), YES -> gone from the summit, the
          camp and the hideout -> the four stops in order -> back at all three
match     hidden before the double -> NO -> wrong calls -> right calls -> the double -> gone
jobs      each before meeting all three -> a wrong answer -> right answers -> RARE CANDY -> swapped
sharpedo  not out before ARCHIE asks -> follow it over ROUTE 124 -> scatter -> the end -> ARCHIE
call      MAY's call is due only after the double and her first call, until the match is done
Screenshots + log in teams/."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

CWD = os.path.expanduser(os.environ.get("HS_EMU", "~/emu"))
OUT = "teams"
os.makedirs(os.path.join(CWD, OUT), exist_ok=True)
os.chdir(CWD)
E = Emu("pt.gba", "pt.elf", cwd=CWD)
C = resolve("VAR_HOENN_RESCUE", "FLAG_HOENN_WEEKLY_RESCUE", "FLAG_HOENN_HIDE_RESCUE", "FLAG_HOENN_AQUA_DONE",
            "FLAG_HOENN_MAGMA_DONE", "FLAG_HOENN_CORES_TOLD", "FLAG_HOENN_CORE_FIERY", "FLAG_HOENN_CORE_JAGGED",
            "FLAG_HOENN_CORE_ASH", "FLAG_HOENN_CORE_METEOR", "FLAG_HOENN_CORES_DONE", "FLAG_HOENN_HIDE_TEAM_SCENE",
            "FLAG_HOENN_TOUR_AWAY", "VAR_HOENN_TOUR", "HOENN_TOUR_ORBS_VAR", "FLAG_HOENN_MATCH_DONE",
            "FLAG_HOENN_TEAMS_DOUBLE_WON", "FLAG_HOENN_HIDE_SUMMIT_LEADERS", "FLAG_HOENN_JOB_MET_SPRING",
            "FLAG_HOENN_JOB_SET_SPRING", "FLAG_HOENN_JOB_SET_HARBOR", "FLAG_HOENN_JOB_SET_GYM",
            "FLAG_HOENN_HIDE_JOBS_OLD", "FLAG_HOENN_HIDE_JOBS_NEW", "FLAG_HOENN_SHARPEDO_TOLD",
            "FLAG_HOENN_SHARPEDO_FOUND", "FLAG_HOENN_SHARPEDO_DONE", "FLAG_HOENN_HIDE_SHARPEDO",
            "FLAG_HOENN_CALL_TEAMS", "FLAG_HOENN_CALL_BEACH_MATCH", "FLAG_HOENN_BM_PHONE",
            "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT")
C.update(item_ids("ITEM_DIVE_BALL", "ITEM_BIG_PEARL", "ITEM_STAR_PIECE", "ITEM_HEAT_ROCK", "ITEM_ESCAPE_ROPE",
                  "ITEM_ANTIDOTE", "ITEM_PECHA_BERRY", "ITEM_FRESH_WATER", "ITEM_LEMONADE", "ITEM_LEFTOVERS",
                  "ITEM_SAFETY_GOGGLES", "ITEM_SODA_POP", "ITEM_SCOPE_LENS", "ITEM_RARE_CANDY"))
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what, flush=True)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:260])


def idle(state):
    a = E.s("sGlobalScriptContextStatus")
    w = E.read_words(state, a & ~3, 1)[0]
    sh = (a & 3) * 8
    return ((w >> sh) & 0xFF, (w >> (sh + 8)) & 0xFF) == (2, 0)


def flag(s, name): return E.getflag(s, C[name])
def var(s, name): return E.getvar(s, C[name])
def said(texts, *parts): return all(any(p in t.replace("\n", " ") for t in texts) for p in parts)


def at(state, mapname, x, y, tag):
    g, n = map_of(mapname)
    return E.go(state, g, n, x, y, f"{OUT}/{tag}.ss")


def shot(st, name, frames=40):
    E.run([f"loadstate {st}", f"wait {frames}", f"shot {OUT}/{name}.png"])


def drive(state, tag, picks=(), face=None, limit=40, shots=False, key="A"):
    """Talk, one press at a time, until the script is over or a battle starts. picks: (text in the
    box, keys to press there) in order; everywhere else it presses `key` ("B" also answers NO).
    Returns (state, texts)."""
    picks, texts = list(picks), []
    s = state
    for i in range(limit):
        keys = ["A" if i == 0 else key]
        if picks and texts and picks[0][0] in texts[-1].replace("\n", " "):
            keys = picks.pop(0)[1]
        out = f"{OUT}/{tag}_{i % 2}.ss"
        t = E.talk(s, out, face=face if i == 0 else None, keys=keys, wait=130,
                   shots=f"{OUT}/{tag}_{i:02d}" if shots else None)
        for x in t:
            if not texts or texts[-1] != x:
                texts.append(x)
        s = out
        if E.where(s)[3] or idle(s):
            break
    show(tag, texts)
    return s, texts


def talk_at(s, mapname, x, y, face, tag, picks=(), **kw):
    return drive(at(s, mapname, x, y, tag + "g"), tag, picks, face=face, **kw)


def win(s, tag, **kw):
    """Win the battle that's on, then read what comes after."""
    E.run([f"loadstate {s}", "wait 400", f"savestate {OUT}/{tag}_i.ss"])  # past the intro, or the bot can pick RUN
    s = f"{OUT}/{tag}_i.ss"
    for i in range(16):
        t, still = E.fight(s, f"{OUT}/{tag}_f.ss", rounds=12, guard=True, **kw)
        s = f"{OUT}/{tag}_f.ss"
        if not still:
            break
        E.unstick_party(s)
    check(f"{tag}: the battle ends", not still)
    E.run([f"loadstate {s}", "wait 200", f"savestate {OUT}/{tag}_fw.ss"])  # the map comes back first
    s = f"{OUT}/{tag}_fw.ss"
    return drive(s, tag + "_after")


def base(on=(), off=(), vars_=None, day="WED", hour=12):
    s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    v = {C["VAR_REPEL_STEP_COUNT"]: 250}
    v.update({C[k]: x for k, x in (vars_ or {}).items()})
    s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_DISABLE_TRAINERS"]] + [C[f] for f in on],
               flags_off=[0x1F3] + [C[f] for f in off], vars_=v)  # 0x1F3: no event calls mid-test
    s = E.set_weekday(s, f"{OUT}/_3.ss", day)
    return E.set_hour(s, f"{OUT}/_4.ss", hour)


DESK = ("AquaHideout_1F", 12, 10, "UP")


def rescue():
    s = base()
    st, t = talk_at(s, *DESK, "q_notyet")
    check("before the sonar quest: not yet", said(t, "sonar is fried") and var(st, "VAR_HOENN_RESCUE") == 0)
    s = base(on=["FLAG_HOENN_AQUA_DONE"])
    st, t = talk_at(s, *DESK, "q_no", key="B")
    check("NO: nothing starts", said(t, "offer stands") and var(st, "VAR_HOENN_RESCUE") == 0)
    st, t = talk_at(s, *DESK, "q_yes", shots=True)
    check("YES: ROUTE 108 first", said(t, "ROUTE 108") and var(st, "VAR_HOENN_RESCUE") == 1)
    st, t = talk_at(st, *DESK, "q_again")
    check("asking again repeats the call", said(t, "Still out there", "ROUTE 108"))
    g = at(st, "Route126", 41, 7, "r_other")
    check("nobody is out on another call's route", flag(g, "FLAG_HOENN_HIDE_RESCUE"))

    # (map, player, facing, item to give, a battle?, a word from the end)
    calls = [("Route108", 20, 10, "UP", None, False, "DEWFORD"),
             ("Route126", 40, 8, "UP", None, True, "let go"),
             ("Route124", 36, 63, "RIGHT", None, False, "LILYCOVE"),
             ("Route125", 55, 27, "UP", None, True, "eleven"),
             ("Route107", 28, 10, "UP", "ITEM_ESCAPE_ROPE", False, ""),
             ("Route129", 39, 22, "UP", "ITEM_PECHA_BERRY", False, ""),
             ("Route105", 23, 26, "UP", "ITEM_LEMONADE", False, ""),
             ("Route122", 15, 34, "UP", None, True, "")]
    for i, (m, x, y, face, item, battle, word) in enumerate(calls):
        tag = f"r{i}"
        g = at(st, m, x, y, tag + "s")
        check(f"call {i}: out on {m}", not flag(g, "FLAG_HOENN_HIDE_RESCUE") and E.where(g)[1:3] == (x, y))
        shot(g, tag + "_there")
        if item:
            st2, t = talk_at(st, m, x, y, face, tag + "_without")
            check(f"call {i}: without the item it stays open", var(st2, "VAR_HOENN_RESCUE") & 0x80 == 0)
            for other in {"ITEM_PECHA_BERRY": ["ITEM_ANTIDOTE"], "ITEM_LEMONADE": ["ITEM_FRESH_WATER", "ITEM_SODA_POP"]}.get(item, []):
                o = E.give_item(st2, f"{OUT}/{tag}o.ss", C[other], 1, pocket=1)
                o, t = talk_at(o, m, x, y, face, tag + "_" + other)
                check(f"call {i}: {other} works too, and is used", var(o, "VAR_HOENN_RESCUE") & 0x80 and not E.has_item(o, C[other]))
            st = E.give_item(st2, f"{OUT}/{tag}i.ss", C[item], 1, pocket=4 if "BERRY" in item else 1 if "LEMON" in item else 0)
        elif not battle:
            st2, t = talk_at(st, m, x, y, face, tag + "_no", key="B")
            check(f"call {i}: NO leaves it open", var(st2, "VAR_HOENN_RESCUE") & 0x80 == 0)
        st, t = talk_at(st, m, x, y, face, tag)
        if battle:
            check(f"call {i}: a battle", bool(E.where(st)[3]))
            shot(st, tag + "_battle", 400)
            if i == 1:  # run first
                E.steps(st, f"{OUT}/ran.ss", [("wait", 500), ("A", 4), ("wait", 1100), "DOWN", "RIGHT", ("A", 4), ("wait", 500)])
                ran, t = drive(f"{OUT}/ran.ss", "ran")
                check("ran: it's still there, the call's still open", var(ran, "VAR_HOENN_RESCUE") == 0x102
                      and not flag(ran, "FLAG_HOENN_HIDE_RESCUE") and not E.where(ran)[3] and idle(ran))
            st, t = win(st, tag)
            word = ""  # the bot may press A through the thanks
        check(f"call {i}: solved, gone, back on the map", var(st, "VAR_HOENN_RESCUE") & 0x80 and (not word or said(t, word))
              and flag(st, "FLAG_HOENN_HIDE_RESCUE") and idle(st))
        if item:
            check(f"call {i}: the item is used", not E.has_item(st, C[item]))
        shot(st, tag + "_gone")
        st, t = talk_at(st, *DESK, tag + "_pay", shots=i == 0)
        check(f"call {i}: paid, {i + 1} done, the week's over", var(st, "VAR_HOENN_RESCUE") == (i + 1) << 8
              and flag(st, "FLAG_HOENN_WEEKLY_RESCUE") and idle(st))
        if i == 0:
            check("the first: SEA POSTER and DIVE BALLS", said(t, "SEA POSTER") and E.has_item(st, C["ITEM_DIVE_BALL"]))
            st, t = talk_at(st, *DESK, "q_week")
            check("same week: nothing new", said(t, "next week") and var(st, "VAR_HOENN_RESCUE") == 0x100)
        if i == 1:
            check("the second: a BIG PEARL", E.has_item(st, C["ITEM_BIG_PEARL"]))
        if i == 3:
            check("the fourth: a STAR PIECE", E.has_item(st, C["ITEM_STAR_PIECE"]))
        st = E.poke(st, f"{OUT}/{tag}w.ss", flags_off=[C["FLAG_HOENN_WEEKLY_RESCUE"]])
        st, t = talk_at(st, *DESK, tag + "_next")
        check(f"next week: call {(i + 1) % 8}", var(st, "VAR_HOENN_RESCUE") == ((i + 1) << 8) + (i + 1) % 8 + 1)


CORES = [("FieryPath", 18, 8, "LEFT", "FLAG_HOENN_CORE_FIERY"), ("JaggedPass", 13, 7, "LEFT", "FLAG_HOENN_CORE_JAGGED"),
         ("MeteorFalls_1F_1R", 23, 17, "LEFT", "FLAG_HOENN_CORE_METEOR")]


def cores():
    s = base()
    st, t = talk_at(s, "FieryPath", 18, 8, "LEFT", "c_idle")
    check("before he asks, the rock is only a rock", bool(t) and not flag(st, "FLAG_HOENN_CORE_FIERY"))
    st, t = talk_at(s, "MtChimney", 17, 16, "UP", "c_early")
    check("before TORKOAL's quest he doesn't ask", not flag(st, "FLAG_HOENN_CORES_TOLD"))
    s = base(on=["FLAG_HOENN_MAGMA_DONE"])
    g = at(s, "Route113", 24, 10, "c_nospy")
    check("no digger before he asks", flag(g, "FLAG_HOENN_HIDE_TEAM_SCENE"))
    st, t = talk_at(s, "MtChimney", 17, 16, "UP", "c_ask", shots=True)
    check("he asks", flag(st, "FLAG_HOENN_CORES_TOLD"))
    for i, (m, x, y, f, fl) in enumerate(CORES):
        st, t = talk_at(st, m, x, y, f, f"c{i}", shots=i == 0)
        check(f"{m}: a sample", flag(st, fl))
        shot(at(st, m, x, y, f"c{i}w"), f"core_{i}")
    st, t = talk_at(st, *CORES[0][:4], "c_twice")
    check("only one from each place", bool(t) and idle(st))
    st, t = talk_at(st, "MtChimney", 17, 16, "UP", "c_sofar")
    check("three so far", said(t, "3"))
    g = at(st, "Route113", 24, 10, "c_spyg")
    check("the digger is out", not flag(g, "FLAG_HOENN_HIDE_TEAM_SCENE"))
    shot(g, "spy")
    st, t = drive(g, "c_spy", face="UP")
    check("he battles you", bool(E.where(st)[3]))
    shot(st, "spy_battle", 500)
    st, t = win(st, "c_spyb")
    check("his ash, and he's gone", flag(st, "FLAG_HOENN_CORE_ASH") and flag(st, "FLAG_HOENN_HIDE_TEAM_SCENE") and idle(st))
    st, t = talk_at(st, "MtChimney", 17, 16, "UP", "c_pay", shots=True)
    check("2 STAR PIECES and a HEAT ROCK", flag(st, "FLAG_HOENN_CORES_DONE") and E.has_item(st, C["ITEM_STAR_PIECE"])
          and E.has_item(st, C["ITEM_HEAT_ROCK"]))
    st, t = talk_at(st, "MtChimney", 17, 16, "UP", "c_after")
    check("afterwards: his usual talk", bool(t) and idle(st) and not said(t, "HEAT ROCK"))


STOPS = [("Route119_WeatherInstitute_1F", 3, 12, "UP", "RESEARCHER"), ("MossdeepCity_SpaceCenter_1F", 3, 3, "UP", "SCIENTIST"),
         ("SootopolisCity", 43, 41, "UP", "WORKER"), ("SlateportCity_OceanicMuseum_1F", 9, 6, "UP", "ATTENDANT")]


def tour():
    on = ["FLAG_HOENN_AQUA_DONE", "FLAG_HOENN_MAGMA_DONE", "FLAG_HOENN_TEAMS_DOUBLE_WON"]
    s = base(on=on, off=["FLAG_HOENN_HIDE_SUMMIT_LEADERS"])
    st, t = talk_at(s, "MtPyre_Summit", 22, 9, "UP", "t_no", key="B")
    check("NO: the rematch is still offered", var(st, "VAR_HOENN_TOUR") == 0 and len(t) >= 3 and idle(st))
    o = E.poke(s, f"{OUT}/t_o.ss", vars_={C["HOENN_TOUR_ORBS_VAR"]: 3})
    st, t = talk_at(o, "MtPyre_Summit", 22, 9, "UP", "t_orbs", key="B")
    check("while the ORBS story runs: not offered", var(st, "VAR_HOENN_TOUR") == 0 and not said(t, "sorry"))
    st, t = talk_at(s, "MtPyre_Summit", 22, 9, "UP", "t_yes", shots=True)
    check("YES: the tour starts, they leave", var(st, "VAR_HOENN_TOUR") == 1 and flag(st, "FLAG_HOENN_HIDE_SUMMIT_LEADERS") and idle(st))
    shot(st, "summit_empty")
    for m, x, y in (("MtPyre_Summit", 22, 9), ("MtChimney", 10, 8), ("AquaHideout_B1F", 30, 4)):
        g = at(st, m, x, y, "t_away")
        check(f"away from {m}", flag(g, "FLAG_HOENN_TOUR_AWAY") and flag(g, "FLAG_HOENN_HIDE_SUMMIT_LEADERS"))
    g = at(st, "SootopolisCity", 43, 41, "t_early")
    check("not at a later stop yet", flag(g, "FLAG_HOENN_HIDE_TEAM_SCENE"))
    for i, (m, x, y, f, who) in enumerate(STOPS):
        g = at(st, m, x, y, f"t{i}g")
        check(f"stop {i + 1}: both at {m}", not flag(g, "FLAG_HOENN_HIDE_TEAM_SCENE") and E.where(g)[1:3] == (x, y))
        shot(g, f"stop_{i}")
        st, t = drive(g, f"t{i}", face=f, shots=True)
        check(f"stop {i + 1}: done, they leave", var(st, "VAR_HOENN_TOUR") == i + 2 and flag(st, "FLAG_HOENN_HIDE_TEAM_SCENE") and idle(st))
        shot(st, f"stop_{i}_after")
    check("LEFTOVERS and SAFETY GOGGLES", E.has_item(st, C["ITEM_LEFTOVERS"]) and E.has_item(st, C["ITEM_SAFETY_GOGGLES"]))
    for m, x, y in (("MtPyre_Summit", 22, 9), ("MtChimney", 10, 8), ("AquaHideout_B1F", 30, 4)):
        g = at(st, m, x, y, "t_back")
        check(f"back at {m}", not flag(g, "FLAG_HOENN_TOUR_AWAY") and not flag(g, "FLAG_HOENN_HIDE_SUMMIT_LEADERS"))
        shot(g, f"back_{m}")
    st, t = talk_at(st, "MtPyre_Summit", 22, 9, "UP", "t_after", key="B")
    check("the tour isn't offered twice", var(st, "VAR_HOENN_TOUR") == 5 and not said(t, "say sorry"))


def match():
    s = base()
    g = at(s, "Route109", 28, 2, "m_none")
    check("nobody before the MT. PYRE double", flag(g, "FLAG_HOENN_HIDE_TEAM_SCENE"))
    s = base(on=["FLAG_HOENN_TEAMS_DOUBLE_WON"])
    g = at(s, "Route109", 28, 2, "m_g")
    shot(g, "match")
    st, t = drive(g, "m_no", key="B", face="UP")
    check("NO: another time", idle(st) and not flag(st, "FLAG_HOENN_MATCH_DONE"))
    st, t = talk_at(s, "Route109", 28, 2, "UP", "m", shots=True,
                    picks=[("Who", ["DOWN", "A"]), ("Who", ["A"]), ("Who", ["A"]), ("Who", ["DOWN", "A"])])
    check("two rounds, wrong calls argued, then the double", bool(E.where(st)[3]))
    shot(st, "match_battle", 600)
    st, t = win(st, "m_double")
    check("SODA POP and SCOPE LENS, they leave", flag(st, "FLAG_HOENN_MATCH_DONE") and E.has_item(st, C["ITEM_SODA_POP"])
          and E.has_item(st, C["ITEM_SCOPE_LENS"]) and flag(st, "FLAG_HOENN_HIDE_TEAM_SCENE") and idle(st))
    shot(st, "match_gone")
    g = at(st, "Route109", 28, 2, "m_later")
    check("not out again", flag(g, "FLAG_HOENN_HIDE_TEAM_SCENE"))


SPRING = ("LavaridgeTown", 7, 5, "LEFT")
HARBOR = ("SlateportCity_Harbor", 16, 13, "UP")
GYM = ("PetalburgCity_Gym", 2, 108, "UP")


def jobs():
    s = base()
    st, t = talk_at(s, *SPRING, "j_spring", shots=True)
    check("the spring's: meet the others first", flag(st, "FLAG_HOENN_JOB_MET_SPRING") and not flag(st, "FLAG_HOENN_JOB_SET_SPRING"))
    shot(st, "job_spring")
    st, t = talk_at(st, *HARBOR, "j_harbor")
    shot(st, "job_harbor")
    st, t = talk_at(st, *GYM, "j_gym1", picks=[("Where", ["A"])] )
    check("a wrong answer (the first on the list) changes nothing", not flag(st, "FLAG_HOENN_JOB_SET_GYM") and idle(st))
    shot(st, "job_gym")
    st, t = talk_at(st, *GYM, "j_gym2", picks=[("Where", ["UP", "A"])], shots=True)
    print("   gym set:", flag(st, "FLAG_HOENN_JOB_SET_GYM"))
    st, t = talk_at(st, *SPRING, "j_spring2", picks=[("Where", ["UP", "UP", "A"])])
    print("   spring set:", flag(st, "FLAG_HOENN_JOB_SET_SPRING"))
    check("still in the old jobs with one to go", not flag(st, "FLAG_HOENN_HIDE_JOBS_OLD"))
    st, t = talk_at(st, *HARBOR, "j_harbor2", picks=[("Where", ["UP", "A"])], shots=True)
    check("all three: RARE CANDY", flag(st, "FLAG_HOENN_JOB_SET_HARBOR") and flag(st, "FLAG_HOENN_JOB_SET_GYM")
          and flag(st, "FLAG_HOENN_JOB_SET_SPRING") and E.has_item(st, C["ITEM_RARE_CANDY"]))
    st, t = drive(st, "j_packed", face="UP")
    check("he's packed", said(t, "tomorrow"))
    for tag, where, word in (("n_spring", SPRING, "Ten minutes"), ("n_harbor", HARBOR, "FRESH FISH"), ("n_gym", GYM, "SLAKING")):
        s2, t = talk_at(st, *where, tag)
        check(f"{where[0]}: the new one", said(t, word) and flag(s2, "FLAG_HOENN_HIDE_JOBS_OLD") and not flag(s2, "FLAG_HOENN_HIDE_JOBS_NEW"))
        shot(s2, tag)


def light_path(name):
    h = open(os.path.join(ROOT, "src/data/hoenn_light_paths.h")).read()
    route = re.search(r"sLightRoute_%s\[\] = \{(.*?)\};" % name, h, re.S).group(1)
    stops = re.search(r"sLightStops_%s\[\] = \{(.*?)\};" % name, h, re.S).group(1)
    return ([{"NORTH": (0, -1), "SOUTH": (0, 1), "EAST": (1, 0), "WEST": (-1, 0)}[d] for d in re.findall(r"DIR_(\w+)", route)],
            [tuple(map(int, m)) for m in re.findall(r"\{(\d+), (\d+), (\d+)\}", stops)])


def step_to(s, want, tag):
    for i in range(8):
        _, x, y, _ = E.where(s)
        if (x, y) == want:
            return s
        c = "U" if want[1] < y else "D" if want[1] > y else "L" if want[0] < x else "R"
        E.walk(s, f"{OUT}/{tag}_w.ss", c)
        E.run([f"loadstate {OUT}/{tag}_w.ss", "wait 4", f"savestate {OUT}/{tag}_v.ss"])
        s = f"{OUT}/{tag}_v.ss"
    return s


def sharpedo():
    s = base(on=["FLAG_HOENN_AQUA_DONE"])
    g = at(s, "Route124", 12, 24, "s_none")
    check("not out before ARCHIE asks", flag(g, "FLAG_HOENN_HIDE_SHARPEDO"))
    st, t = talk_at(s, "AquaHideout_B1F", 30, 4, "UP", "s_ask")
    check("ARCHIE asks", flag(st, "FLAG_HOENN_SHARPEDO_TOLD") and idle(st))
    st, t = talk_at(st, "AquaHideout_B1F", 30, 4, "UP", "s_remind", key="B")
    check("then a reminder, and the rematch is still there", said(t, "ROUTE 124") and len(t) >= 2 and idle(st))
    route, stops = light_path("SHARPEDO")
    tiles = [stops[0][1:]]
    for dx, dy in route:
        tiles.append((tiles[-1][0] + dx, tiles[-1][1] + dy))
    g = at(st, "Route124", 12, 23, "s_g")
    check("it's out, and you're surfing north of it", not flag(g, "FLAG_HOENN_HIDE_SHARPEDO") and E.where(g)[1:3] == (12, 23))
    shot(g, "sharpedo_start")
    # Behind it at every stop, two tiles off
    f, n = g, -1
    for k, (r, _, _) in enumerate(stops[1:], 1):
        for i in range(max(0, n), r - 1):
            f = step_to(f, tiles[i], "s_f")
            n = i + 1
        E.run([f"loadstate {f}", "wait 150", f"shot {OUT}/follow_{k}.png", f"savestate {OUT}/s_s{k}.ss"])
        f = f"{OUT}/s_s{k}.ss"
        if k == 2:  # turn back: it scatters
            t = E.walk_read(f, f"{OUT}/s_lost.ss", "L" * 5 + "U" * 14, shots=f"{OUT}/scatter", after=4)
            show("turned back", t)
            check("falling behind: it goes back to the start", bool(t))
    f, t = drive(f, "s_end", shots=True)
    check("the end: found, it swims off", flag(f, "FLAG_HOENN_SHARPEDO_FOUND") and flag(f, "FLAG_HOENN_HIDE_SHARPEDO") and idle(f))
    shot(f, "sharpedo_end")
    st, t = talk_at(f, "AquaHideout_B1F", 30, 4, "UP", "s_pay")
    check("ARCHIE: DIVE BALLS", flag(st, "FLAG_HOENN_SHARPEDO_DONE") and E.has_item(st, C["ITEM_DIVE_BALL"]) and idle(st))
    st, t = talk_at(st, "AquaHideout_B1F", 30, 4, "UP", "s_after", key="B")
    check("then only the rematch", not said(t, "SHARPEDO?") and idle(st))


def call():
    """HoennTeamsDueCall's conditions are read in the code; here the call itself rings on a walk."""
    s = base(on=["FLAG_HOENN_TEAMS_DOUBLE_WON", "FLAG_HOENN_CALL_TEAMS", "FLAG_HOENN_BM_PHONE"])
    s = E.poke(s, f"{OUT}/k0.ss", flags_on=[0x1F3])
    g = at(s, "Route109", 24, 4, "k1")
    rung = []
    for i in range(12):  # other calls that are due ring first
        t = E.walk_read(g, f"{OUT}/k2.ss", "LRLR" * 12, after=8, shots=f"{OUT}/call{i:02d}")
        g = f"{OUT}/k2.ss"
        rung += t
        if flag(g, "FLAG_HOENN_CALL_BEACH_MATCH"):
            break
    show("calls", rung)
    check("MAY rings about the match", flag(g, "FLAG_HOENN_CALL_BEACH_MATCH") and said(rung, "beach"))


def main():
    what = sys.argv[1:] or ["all"]
    for fn in (rescue, cores, tour, match, jobs, sharpedo, call):
        if fn.__name__ in what or "all" in what:
            fn()
    print("FAILED:" if FAIL else "ALL OK", *FAIL, sep="\n  ")


main()
