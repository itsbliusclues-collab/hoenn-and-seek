"""2.3 Hoenn stories H1-H9: GABBY & TY (H1-H3), the BERRY growers (H4-H6), the lost
history (H7, H8) and SCOTT's scouts (H9).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h1_h9_run.py [tv|interview|crew|growers|house|fossil|scouts|calls|all]
Each part starts from the base save, so copies of ~/emu can run different parts at once.
tv:       nothing before the first battle -> a lead picked -> they run off, the roads are
          empty -> the right hour only -> filmed, paid, on TV all week -> next week again.
interview: five scoops -> three answers -> 2 STAR PIECES, on TV once.
crew:     (chorus: only the first) all eight filming spots, there at the right time and gone at the wrong one.
growers:  the six seeds, the garden's three days, the BERRY shop, the rare BERRY a day.
house:    LEIF and WILLA, bouquet and fruit, the house goes up, the SHELL BELL.
fossil:   the MANIAC, three rockfalls, the skeleton, the museum, the sea lily.
scouts:   SCOTT, then the first two tests, and LILYCOVE's rule. local, unhurt, pair: the other
          three. lost: losing costs nothing. The party always comes back whole. reward: SCOTT's.
walkin:   the skeleton and the curator, on foot from their real doors.
tvset:    every scoop on TV, and what a girl in FORTREE says after the interview.
saves:    save and reload halfway, and an older save if there is an old.sav. full: a full BAG.
journal:  pictures of the eight entries halfway.
calls:    BRENDAN's and MAY's.
Screenshots + log in ./h1h9/."""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import pt
from pt import Emu, bfs_path, map_of, resolve, talk_to
from hoenn_items import item_ids
import mon

OUT = "h1h9"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
FLAGS = """SCOOP_TOLD SCOOP_ASSIGNED SCOOP_FIRST SCOOP_INTERVIEW_DUE SCOOP_INTERVIEWED
SCOOP_INTERVIEW_ON_TV HIDE_SCOOP_CREW WEEKLY_SCOOP SEEDS_TOLD SEEDS_DONE HIDE_SEEDS GARDEN_TOLD GARDEN_DONE
DAILY_GARDEN DAILY_RARE_BERRY TREEHOUSE_TOLD TREEHOUSE_BOUQUET TREEHOUSE_FRUIT TREEHOUSE_BUILT
TREEHOUSE_WARMED HIDE_NEWLYWEDS SKELETON_TOLD SKELETON_FOUND SKELETON_FOSSIL SKELETON_OTHER
EXHIBIT_TOLD EXHIBIT_FOSSIL EXHIBIT_DONE HIDE_SEA_LILY SCOUTS_TOLD SCOUTS_DONE HIDE_SCOUTS
CALL_SCOTT_DONE CALL_SCOOP_DONE CHORUS_WATCHED CHIMECHO_MET FESTIVAL_SEEN_LANTERNS WAILORD_MOVED
POND_SEEN BAGON_MET TROPIUS_MET STAMP_WALLACE BM_PHONE""".split()
C = resolve(*["FLAG_HOENN_" + f for f in FLAGS], "VAR_HOENN_SCOOP", "VAR_HOENN_GROWERS",
            "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT", "FLAG_SYS_GAME_CLEAR", "FLAG_RECEIVED_TM_DIG",
            "FLAG_SCOTT_GIVES_BATTLE_POINTS",
            "FLAG_BADGE06_GET", "FLAG_SYS_B_DASH", "VAR_HOENN_NEWS")
C.update(item_ids("ITEM_STAR_PIECE", "ITEM_SCOPE_LENS", "ITEM_SHINY_STONE", "ITEM_SHELL_BELL", "ITEM_ROOT_FOSSIL",
                  "ITEM_CLAW_FOSSIL", "ITEM_BLACK_AUGURITE", "ITEM_POMEG_BERRY", "ITEM_TAMATO_BERRY"))
SB1_BERRY_TREES = 0x1DBC   # gSaveBlock1Ptr->berryTrees, 8 bytes each
SB1_GABBY_BATTLES = 0x2A0D  # gabbyAndTyData.battleNum
LEADS = {0: "CHORUS_WATCHED", 1: "CHIMECHO_MET", 2: "FESTIVAL_SEEN_LANTERNS", 3: "WAILORD_MOVED",
         4: "SKELETON_FOUND", 5: "POND_SEEN", 6: "BAGON_MET", 7: "TROPIUS_MET"}
FAIL = []


def F(name):
    return C["FLAG_HOENN_" + name]


def on(st, name):
    return bool(E.getflag(st, F(name)))


def var(st, name):
    return E.getvar(st, C["VAR_HOENN_" + name])


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what, flush=True)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:260].replace("\n", " "))


def idle(state):
    a = E.s("sGlobalScriptContextStatus")
    w = E.read_words(state, a & ~3, 1)[0]
    sh = (a & 3) * 8
    return ((w >> sh) & 0xFF, (w >> (sh + 8)) & 0xFF) == (2, 0)


def settle(state, tries=14):
    for i in range(tries):
        if idle(state) or E.where(state)[3]:  # over, or a battle has begun
            return state
        out = state.replace(".ss", f"_s{i}.ss")
        E.talk(state, out, keys=["B"] * 3)
        state = out
    check(f"the script ends ({state})", False)
    return state


def at(state, mapname, x, y, name):
    g, n = map_of(mapname)
    return E.go(state, g, n, x, y, f"{OUT}/{name}.ss")


def poke(st, tag, flags_on=(), flags_off=(), vars_=None):
    return E.poke(st, f"{OUT}/{tag}p.ss", [F(f) for f in flags_on], [F(f) for f in flags_off],
                  {C["VAR_HOENN_" + k]: v for k, v in (vars_ or {}).items()})


def write8(st, tag, *pairs):
    """Bytes at offsets of SaveBlock1."""
    sb1, _ = E.ptrs(st)
    E.run([f"loadstate {st}"] + [f"w8 {sb1 + off:x} {v}" for off, v in pairs] + ["wait 2", f"savestate {OUT}/{tag}m.ss"])
    return f"{OUT}/{tag}m.ss"


def base(day="WED", hour=12):
    s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_DISABLE_TRAINERS"], C["FLAG_SYS_GAME_CLEAR"], C["FLAG_BADGE06_GET"]],
               flags_off=[0x1F3], vars_={C["VAR_REPEL_STEP_COUNT"]: 250})
    s = E.set_battle_style(s, f"{OUT}/_2b.ss") or f"{OUT}/_2b.ss"
    s = E.set_weekday(s, f"{OUT}/_3w.ss", day)
    return E.set_hour(s, f"{OUT}/_3.ss", hour)


def when(st, tag, day=None, hour=None):
    if day:
        st = E.set_weekday(st, f"{OUT}/{tag}d.ss", day)
    if hour is not None:
        st = E.set_hour(st, f"{OUT}/{tag}h.ss", hour)
    return st


def new_week(st, tag, hour=12):
    """next_week lands at midnight; a map load comes before set_hour, or the hour doesn't apply."""
    st = E.next_week(st, f"{OUT}/{tag}w.ss")
    st = at(st, "LilycoveCity", 27, 10, f"{tag}x")
    return E.set_hour(st, f"{OUT}/{tag}h.ss", hour)


def talk_at(s, mapname, x, y, face, tag, presses=10, keys=None, warp=True):
    g = at(s, mapname, x, y, tag + "g") if warp else s
    t = E.talk(g, f"{OUT}/{tag}.ss", face=face, presses=presses, shots=f"{OUT}/{tag}", keys=keys)
    show(tag, t)
    return settle(f"{OUT}/{tag}.ss"), " ".join(t).replace("\n", " ")


MOVES = (70, 242, 89, 57)  # STRENGTH, CRUNCH, EARTHQUAKE, SURF: something for every foe


def lose(st, tag):
    """Lose the battle: our side at 1 HP, its attacks at nothing."""
    bm = E.s("gBattleMons")
    for i in range(12):  # past the opening
        if E.where(st)[3]:
            break
        E.run([f"loadstate {st}", "press A 4", "wait 60", f"savestate {OUT}/{tag}i.ss"])
        st = f"{OUT}/{tag}i.ss"
    E.run([f"loadstate {st}"] + ["press B 4", "wait 30"] * 14 + [f"savestate {OUT}/{tag}i.ss"])
    st = f"{OUT}/{tag}i.ss"
    for i in range(40):
        if not E.where(st)[3]:
            return st
        E.run([f"loadstate {st}"] + ([f"w16nz {bm + 42:x} 1", f"w16 {bm + 2:x} 1", f"w16 {bm + 8:x} 1"] + ["press A 4", "wait 40"] * 3) * 6
              + [f"shot {OUT}/{tag}{i}.png", f"savestate {OUT}/{tag}l{i}.ss"])
        st = f"{OUT}/{tag}l{i}.ss"
    check(f"{tag}: lost", False)
    return st


def battle(st, tag, rounds=60, fell=False):
    k, seen = 0, []
    for i in range(12):
        if E.where(st)[3]:
            break
        E.run([f"loadstate {st}", "press A 4", "wait 90", f"savestate {OUT}/{tag}_in{i}.ss"])
        st = f"{OUT}/{tag}_in{i}.ss"
    check(f"{tag}: the battle starts", E.where(st)[3])
    while E.where(st)[3] and k < 20:
        E.run([f"loadstate {st}"] + ["press B 4", "wait 30"] * 14
              + ([f"w8 {E.s('gBattleResults'):x} 1"] if fell else []) + [f"savestate {OUT}/{tag}b{k}.ss"])
        t, _ = E.fight(f"{OUT}/{tag}b{k}.ss", f"{OUT}/{tag}f{k}.ss", rounds=rounds, shots=f"{OUT}/{tag}{k}", every=10, guard=True, moves=MOVES)
        seen += [x for x in t if "defeated" in x or "sent out" in x or "would like" in x]
        st, k = f"{OUT}/{tag}f{k}.ss", k + 1
    show(f"battle {tag}", seen[-10:])
    return st


def scoop_state(st, tag, lead, aired=0):
    """They're waiting to film `lead`."""
    return poke(st, tag, ["SCOOP_TOLD", "SCOOP_ASSIGNED", LEADS[lead]], ["WEEKLY_SCOOP"],
                {"SCOOP": lead | aired << 3})


# ---- H1, H2 -------------------------------------------------------------------
def tv():
    s = base(hour=12)
    s = write8(s, "t0", (SB1_GABBY_BATTLES, 1))
    s = at(s, "Route118", 33, 9, "t0a")
    st, t = talk_at(s, "Route118", 33, 9, "UP", "t1", presses=5, keys=["A"] * 5 + ["B"] * 2)
    check("nothing found: they say what they want, once", on(st, "SCOOP_TOLD") and not on(st, "SCOOP_ASSIGNED"))
    s = poke(s, "t2", ["CHORUS_WATCHED", "CHIMECHO_MET", "WAILORD_MOVED"])
    g = at(s, "Route118", 33, 9, "t2g")
    E.talk(g, f"{OUT}/t2.ss", face="UP", presses=14, shots=f"{OUT}/t2", keys=["A"] * 2)
    # through the intro to the menu
    st, t = talk_at(g, "Route118", 33, 9, "UP", "t2", keys=["A"] * 6 + ["DOWN"] + ["A"] * 8, warp=False)
    check("a lead is picked", on(st, "SCOOP_ASSIGNED"))
    print("   lead", var(st, "SCOOP") & 7)
    st = at(st, "Route118", 33, 9, "t3g")
    st, t = talk_at(st, "Route118", 33, 9, "UP", "t3", presses=3, warp=False)
    check("the roadside is empty", not t)
    st, t = talk_at(st, "Route102", 38, 11, "UP", "t3b", presses=2)
    check("nobody at another spot", "TV" not in t and "GABBY" not in t)
    # NIGHT CHIMES at noon: not there; at night: filmed.
    st = scoop_state(st, "t4", 1)
    s2, t = talk_at(st, "MtPyre_Summit", 23, 30, "UP", "t4", presses=3)
    check("chimes at noon: nobody", not on(s2, "SCOOP_FIRST") and not t)
    st = when(st, "t5", hour=22)
    s2, t = talk_at(st, "MtPyre_Summit", 23, 30, "UP", "t5no", keys=["A", "A", "B", "B", "B"])
    check("NO: they wait", on(s2, "SCOOP_ASSIGNED"))
    st, t = talk_at(st, "MtPyre_Summit", 23, 30, "UP", "t5", presses=14)
    check("filmed: paid, on TV, first scoop", on(st, "SCOOP_FIRST") and on(st, "WEEKLY_SCOOP") and not on(st, "SCOOP_ASSIGNED")
          and E.has_item(st, C["ITEM_SCOPE_LENS"]) and (var(st, "SCOOP") >> 3) & 15 == 1)
    check("they've left", on(st, "HIDE_SCOOP_CREW"))
    st = when(st, "t6", hour=12)
    s2, t = talk_at(st, "Route118", 33, 9, "UP", "t6", presses=3)
    check("same week: the usual rematch", "scoop" not in t.lower() and t)
    s2, t = talk_at(st, "FortreeCity_House1", 1, 1, "UP", "t6tv", presses=2)
    st = new_week(st, "t7")
    s2, t = talk_at(st, "Route118", 33, 9, "UP", "t7", keys=["A"] * 5 + ["B"] * 5)
    check("next week they ask again; B: the battle goes on", not on(s2, "SCOOP_ASSIGNED"))


def interview():
    s = base(hour=12)
    s = write8(s, "i0", (SB1_GABBY_BATTLES, 7))
    s = poke(s, "i0", ["SCOOP_TOLD", "SCOOP_FIRST", "SCOOP_INTERVIEW_DUE", "WEEKLY_SCOOP"], vars_={"SCOOP": 5 << 3})
    s2, t = talk_at(s, "Route118", 33, 9, "UP", "i0", keys=["A"] * 2 + ["B"] * 6)
    check("later: still due", on(s2, "SCOOP_INTERVIEW_DUE"))
    st, t = talk_at(s, "Route118", 33, 9, "UP", "i1", keys=["A"] * 4 + ["DOWN", "A", "A", "DOWN", "DOWN", "A", "A", "A"] + ["A"] * 8)
    check("interviewed", on(st, "SCOOP_INTERVIEWED") and on(st, "SCOOP_INTERVIEW_ON_TV") and not on(st, "SCOOP_INTERVIEW_DUE"))
    ans = var(st, "SCOOP") >> 7
    check(f"one answer each ({ans:09b})", all(bin(ans >> k & 7).count("1") == 1 for k in (0, 3, 6)))


CREW = [(0, "MeteorFalls_Clifftop_hoenn", 14, 9, "SAT", 8, "WED", 8), (1, "MtPyre_Summit", 23, 30, "WED", 22, "WED", 12),
        (2, "MtPyre_Summit", 23, 30, "MON", 22, "WED", 22), (3, "Route131_Atoll_hoenn", 10, 30, "WED", 12, None, None),
        (4, "DesertUnderpass", 84, 14, "WED", 12, None, None), (5, "Route102", 38, 11, "WED", 8, "WED", 12),
        (6, "MeteorFalls_B1F_2R", 3, 13, "WED", 8, "WED", 12), (7, "Route119_Orchard_hoenn", 4, 10, "WED", 8, "WED", 12)]


def crew(only=range(8)):
    for lead, m, x, y, day, hour, bday, bhour in CREW:
        if lead not in only:
            continue
        face = "DOWN" if m == "DesertUnderpass" else "UP"
        s = scoop_state(base(day, hour), f"c{lead}", lead, aired=lead % 5)
        s = settle(at(s, m, x, y, f"c{lead}g"))  # the chorus has its own words on arrival
        st, t = talk_at(s, m, x, y, face, f"c{lead}", presses=14, warp=False)
        check(f"lead {lead} on {m}: filmed", on(st, "WEEKLY_SCOOP") and on(st, "HIDE_SCOOP_CREW"))
        if bday:
            s = scoop_state(base(bday, bhour), f"c{lead}x", lead)
            st = at(s, m, x, y, f"c{lead}xg")
            check(f"lead {lead}: not at the wrong time", on(st, "HIDE_SCOOP_CREW"))


# ---- H4, H5 -------------------------------------------------------------------
def growers():
    s = base()
    st, t = talk_at(s, "Route104_PrettyPetalFlowerShop", 4, 7, "UP", "g0", presses=16)
    if not on(st, "SEEDS_TOLD"):
        st, t = talk_at(st, "Route104_PrettyPetalFlowerShop", 4, 7, "UP", "g0b", presses=16)
    check("the owner asks for seeds", on(st, "SEEDS_TOLD"))
    SPOTS = [(1, "Route113", 60, 11, "UP"), (4, "FortreeCity", 37, 17, "DOWN"), (5, "SafariZone_South", 8, 30, "UP")]
    for bit, m, x, y, face in SPOTS:
        st, t = talk_at(st, m, x, y, face, f"g{bit}", presses=4)
        check(f"seed {bit} on {m}", var(st, "GROWERS") >> bit & 1)
        again = at(st, m, x, y, f"g{bit}again")
        check(f"seed {bit} is gone", on(again, "HIDE_SEEDS"))
    s2 = at(st, "MtPyre_Exterior", 12, 19, "g2day")
    check("no seed on MT. PYRE by day", on(s2, "HIDE_SEEDS"))
    st = when(st, "g2", hour=22)
    st, t = talk_at(st, "MtPyre_Exterior", 12, 19, "UP", "g2", presses=4)
    check("seed 2 at night", var(st, "GROWERS") >> 2 & 1)
    st = when(st, "g3", hour=12)
    st, t = talk_at(st, "Route104_PrettyPetalFlowerShop", 4, 7, "UP", "g3", keys=["A"] * 3 + ["B"] * 8)
    check("so far: 4", "4" in t)
    # ROUTE 119 on its rain day only.
    got = 0
    for stage in range(4):
        sd = E.set_weather_stage(st, f"{OUT}/g5{stage}.ss", stage)
        sd = at(sd, "Route119", 26, 37, f"g5{stage}")
        if not on(sd, "HIDE_SEEDS"):
            got, rain = got + 1, sd
    check("ROUTE 119's seed is out one day in four", got == 1)
    st, t = talk_at(rain, "Route119", 26, 37, "UP", "g5r", presses=4)
    check("seed 0 on the rain day", var(st, "GROWERS") & 1)
    st = when(st, "g6", hour=12)
    st, t = talk_at(st, "Route123_BerryMastersHouse", 4, 5, "UP", "h0", presses=14)
    check("the BERRY MASTER asks", on(st, "GARDEN_TOLD"))
    E.talk(at(st, "Route123_BerryMastersHouse", 7, 5, "h0wg"), f"{OUT}/h0w.ss", face="UP", presses=2, shots=f"{OUT}/h0w")
    st, t = talk_at(st, "Route123_BerryMastersHouse", 4, 5, "UP", "h1", presses=10)
    check("dry patches don't count", not on(st, "DAILY_GARDEN"))
    trees = [15, 30, 58, 60]
    for day in range(3):
        st = write8(st, f"h2{day}", *[p for t in trees for p in ((SB1_BERRY_TREES + 8 * t, 7), (SB1_BERRY_TREES + 8 * t + 1, 3),
                    (SB1_BERRY_TREES + 8 * t + 2, 0xFF), (SB1_BERRY_TREES + 8 * t + 3, 0x0F), (SB1_BERRY_TREES + 8 * t + 5, 0x40))])
        st, t = talk_at(st, "Route123_BerryMastersHouse", 4, 5, "UP", f"h2{day}", presses=20)
        check(f"garden day {day + 1}", (var(st, "GROWERS") >> 6 & 3) == day + 1 and on(st, "DAILY_GARDEN"))
        if day < 2:
            st, t = talk_at(st, "Route123_BerryMastersHouse", 4, 5, "UP", f"h2{day}t", presses=8)
            check("same day: come back tomorrow", (var(st, "GROWERS") >> 6 & 3) == day + 1)
            st = E._shift_time(st, f"{OUT}/h2{day}n.ss", 86400) or f"{OUT}/h2{day}n.ss"
            st = at(st, "Route123_BerryMastersHouse", 5, 6, f"h2{day}n2")
            check("a new day", not on(st, "DAILY_GARDEN"))
    check("garden done, six BERRIES, the last seed", on(st, "GARDEN_DONE") and E.has_item(st, C["ITEM_TAMATO_BERRY"])
          and var(st, "GROWERS") & 63 == 63)
    s2, t = talk_at(st, "Route123_BerryMastersHouse", 4, 5, "UP", "h3", presses=14)
    check("a rare BERRY a day", on(s2, "DAILY_RARE_BERRY"))
    s2, t = talk_at(s2, "Route123_BerryMastersHouse", 4, 5, "UP", "h3b", presses=8)
    st, t = talk_at(st, "Route104_PrettyPetalFlowerShop", 4, 7, "UP", "g7", presses=16)
    check("all six: SHINY STONE", on(st, "SEEDS_DONE") and E.has_item(st, C["ITEM_SHINY_STONE"]))
    g = at(st, "Route104_PrettyPetalFlowerShop", 4, 7, "g8g")
    t = E.talk(g, f"{OUT}/g8.ss", face="UP", shots=f"{OUT}/g8", keys=["A"] * 4)
    show("g8", t)
    E.run([f"loadstate {OUT}/g8.ss", "wait 120", f"shot {OUT}/g8shop.png"])
    st, t = talk_at(st, "Route104_PrettyPetalFlowerShop", 4, 7, "UP", "g9", keys=["A", "A", "B"] + ["B"] * 9)


# ---- H6 -----------------------------------------------------------------------
def house():
    s = base()
    st, t = talk_at(s, "FortreeCity", 32, 13, "UP", "l0", presses=10)
    check("LEIF asks", on(st, "TREEHOUSE_TOLD"))
    st, t = talk_at(st, "FortreeCity", 32, 13, "UP", "l1", presses=4)
    st, t = talk_at(st, "FortreeCity", 30, 11, "RIGHT", "l1b", presses=3)
    st, t = talk_at(st, "Route104_PrettyPetalFlowerShop", 4, 7, "UP", "l2", presses=20)
    if not on(st, "TREEHOUSE_BOUQUET"):
        st, t = talk_at(st, "Route104_PrettyPetalFlowerShop", 4, 7, "UP", "l2b", presses=16)
    check("the bouquet", on(st, "TREEHOUSE_BOUQUET"))
    st, t = talk_at(st, "FortreeCity", 32, 13, "UP", "l3", presses=4)
    st = poke(st, "l4", ["TROPIUS_MET"])
    st, t = talk_at(st, "Route119_Orchard_hoenn", *ORCHARD_TREE, "l4", presses=6)
    check("the fruit", on(st, "TREEHOUSE_FRUIT"))
    E.run([f"loadstate {at(st, 'FortreeCity', 32, 13, 'l5b')}", "wait 60", f"shot {OUT}/house_before.png"])
    g = at(st, "FortreeCity", 32, 13, "l5g")
    t = E.talk(g, f"{OUT}/l5.ss", face="UP", shots=f"{OUT}/l5", keys=["A"] * 9)
    show("l5", t)
    st = settle(f"{OUT}/l5.ss")
    check("the house is up, they've moved in", on(st, "TREEHOUSE_BUILT") and on(st, "HIDE_NEWLYWEDS"))
    E.run([f"loadstate {st}", "wait 60", f"shot {OUT}/house_after.png"])
    st = at(st, "FortreeCity", 28, 14, "l6g")
    E.run([f"loadstate {st}", "wait 60", f"shot {OUT}/house_reload.png", "press UP 16", "wait 200",
           f"shot {OUT}/house_inside.png", f"savestate {OUT}/l6.ss"])
    print("   inside:", E.where(f"{OUT}/l6.ss"))
    g, n = map_of("FortreeCity_Treehouse_hoenn")
    check("walked in through the door", E.where(f"{OUT}/l6.ss")[:2] == (g, n) or "Treehouse" in str(E.where(f"{OUT}/l6.ss")))
    st, t = talk_at(f"{OUT}/l6.ss", "FortreeCity_Treehouse_hoenn", 5, 5, "UP", "l7", presses=12)
    check("SHELL BELL", on(st, "TREEHOUSE_WARMED") and E.has_item(st, C["ITEM_SHELL_BELL"]))
    st, t = talk_at(st, "FortreeCity_Treehouse_hoenn", 5, 5, "UP", "l8", presses=3)
    st, t = talk_at(st, "FortreeCity_Treehouse_hoenn", 5, 5, "LEFT", "l9", presses=3)
    st, t = talk_at(st, "FortreeCity_Treehouse_hoenn", 3, 3, "UP", "l10", presses=3)
    st, t = talk_at(st, "FortreeCity_Treehouse_hoenn", 8, 3, "UP", "l11", presses=3)
    g = at(st, "FortreeCity_Treehouse_hoenn", 5, 5, "l12g")
    E.run([f"loadstate {g}", "press DOWN 16", "wait 20", "press DOWN 16", "wait 200", f"shot {OUT}/house_out.png", f"savestate {OUT}/l12.ss"])
    print("   outside:", E.where(f"{OUT}/l12.ss"))


ORCHARD_TREE = (10, 5, "UP")


# ---- H7, H8 -------------------------------------------------------------------
def fossil():
    s = base()
    s2, t = talk_at(s, "SlateportCity_OceanicMuseum_2F", 7, 5, "UP", "m0", presses=4)
    check("the curator has nothing yet", not on(s2, "EXHIBIT_TOLD"))
    st, t = talk_at(s, "Route114_FossilManiacsHouse", 3, 3, "UP", "f0", presses=8)
    st = E.poke(st, f"{OUT}/f0q.ss", flags_on=[C["FLAG_RECEIVED_TM_DIG"]])
    st, t = talk_at(st, "Route114_FossilManiacsHouse", 3, 3, "UP", "f0b", presses=8)
    st, t = talk_at(st, "Route114_FossilManiacsTunnel", 6, 6, "UP", "f1", presses=14)
    if not on(st, "SKELETON_TOLD"):
        st, t = talk_at(st, "Route114_FossilManiacsTunnel", 6, 6, "UP", "f1b", presses=14)
    check("the MANIAC asks", on(st, "SKELETON_TOLD"))
    st, t = talk_at(st, "Route114_FossilManiacsTunnel", 6, 6, "UP", "f2", presses=5)
    # Three rocks: from (81,17) down and west.
    g = at(st, "DesertUnderpass", 80, 17, "f3g")
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/rock1.png"])
    s2 = E.talk(g, f"{OUT}/f3.ss", face="DOWN", shots=f"{OUT}/f3", keys=["A"] * 6)
    show("rock 1", s2)
    st, t = talk_at(st, "DesertUnderpass", 75, 21, "UP", "f4", presses=10)
    check("the skeleton: BLACK AUGURITE", on(st, "SKELETON_FOUND") and E.has_item(st, C["ITEM_BLACK_AUGURITE"]))
    st, t = talk_at(st, "DesertUnderpass", 75, 21, "UP", "f5", presses=3)
    E.run([f"loadstate {at(st, 'DesertUnderpass', 80, 17, 'f5b')}", "wait 30", f"shot {OUT}/rock_gone.png"])
    st, t = talk_at(st, "Route114_FossilManiacsTunnel", 6, 6, "UP", "f6", keys=["A"] * 4 + ["DOWN"] + ["A"] * 10)
    a, b = (E.has_item(st, C[f"ITEM_{k}_FOSSIL"]) for k in ("ROOT", "CLAW"))
    check(f"one FOSSIL (root {a}, claw {b})", on(st, "SKELETON_FOSSIL") and a != b)
    st, t = talk_at(st, "Route114_FossilManiacsTunnel", 6, 6, "UP", "f7", presses=5)
    st, t = talk_at(st, "Route114_FossilManiacsHouse", 3, 3, "UP", "f7b", presses=5)
    st, t = talk_at(st, "SlateportCity_OceanicMuseum_2F", 7, 5, "UP", "m1", presses=10)
    check("the curator asks", on(st, "EXHIBIT_TOLD"))
    st, t = talk_at(st, "SlateportCity_OceanicMuseum_2F", 7, 5, "UP", "m2", presses=4)
    s2 = at(st, "Route124_Trench_hoenn", 17, 19, "m3day")
    check("no sea lily by day", on(s2, "HIDE_SEA_LILY"))
    st = when(st, "m3", hour=22)
    st, t = talk_at(st, "Route124_Trench_hoenn", 17, 19, "UP", "m3", presses=5)
    check("the sea lily", on(st, "EXHIBIT_FOSSIL"))
    st = when(st, "m4", hour=12)
    st, t = talk_at(st, "SlateportCity_OceanicMuseum_2F", 7, 5, "UP", "m4", presses=16)
    check("the exhibit: STAR PIECES", on(st, "EXHIBIT_DONE") and E.has_item(st, C["ITEM_STAR_PIECE"]))
    st, t = talk_at(st, "SlateportCity_OceanicMuseum_2F", 5, 5, "DOWN", "m5", presses=3)
    check("its sign", t)
    st, t = talk_at(st, "SlateportCity_OceanicMuseum_2F", 7, 5, "UP", "m6", presses=3)
    st, t = talk_at(st, "Route114_FossilManiacsTunnel", 6, 6, "UP", "f8", presses=12)
    check("the other FOSSIL", all(E.has_item(st, C[f"ITEM_{k}_FOSSIL"]) for k in ("ROOT", "CLAW")) and on(st, "SKELETON_OTHER"))
    st, t = talk_at(st, "Route114_FossilManiacsTunnel", 6, 6, "UP", "f9", presses=4)


# ---- H9 -----------------------------------------------------------------------
def party(st):
    """(personality, HP, level) of all six."""
    a = E.s("gPlayerParty")
    w = E.read_words(st, a, 150)
    return [(w[25 * i], (w[25 * i + 21] >> 16) & 0xFFFF, w[25 * i + 21] & 0xFF) for i in range(6)]


SCOUTS = [("One", "RustboroCity", 24, 23, "UP"), ("Fifty", "FallarborTown", 14, 11, "UP"),
          ("Local", "LilycoveCity", 30, 18, "UP"), ("Unhurt", "MossdeepCity", 28, 19, "UP"),
          ("Pair", "EverGrandeCity", 21, 50, "UP")]


def scout_fight(st, i, tag, keys, end="win"):
    name, m, x, y, face = SCOUTS[i]
    g = at(st, m, x, y, tag + "g")
    before = party(g)
    t = E.talk(g, f"{OUT}/{tag}.ss", face=face, shots=f"{OUT}/{tag}", keys=keys)
    show(tag, t)
    inb = f"{OUT}/{tag}.ss"
    inb = lose(inb, tag + "L") if end == "lose" else battle(inb, tag + "F", fell=end == "fell")  # fell: as if one had fainted
    t = E.talk(inb, f"{OUT}/{tag}e.ss", presses=3, shots=f"{OUT}/{tag}e")
    show(tag + " end", t)
    st = settle(f"{OUT}/{tag}e.ss")
    after = party(st)
    check(f"{name}: the party is back whole", [p[0] for p in before] == [p[0] for p in after] and all(b[2] <= a[2] for b, a in zip(before, after)))
    print("   levels", [p[2] for p in before], [p[2] for p in after], "HP", [p[1] for p in after])
    return st


def scouts():
    s = base()
    s = poke(s, "s0", ["STAMP_WALLACE"])
    st, t = talk_at(s, "BattleFrontier_ScottsHouse_hns", 2, 4, "UP", "s0", presses=16)
    if not on(st, "SCOUTS_TOLD"):
        st, t = talk_at(st, "BattleFrontier_ScottsHouse_hns", 2, 4, "UP", "s0b", presses=16)
    check("SCOTT asks", on(st, "SCOUTS_TOLD"))
    # Refused, then every test.
    s2, t = talk_at(st, "RustboroCity", 24, 23, "UP", "s1no", keys=["A"] * 3 + ["B"] * 5)
    st = scout_fight(st, 0, "s1", ["A"] * 5 + ["A", "A", "A"])
    check("test 1", var(st, "GROWERS") >> 8 & 1)
    st, t = talk_at(st, "RustboroCity", 24, 23, "UP", "s1b", presses=3)
    st = scout_fight(st, 1, "s2", ["A"] * 6)
    check("test 2", var(st, "GROWERS") >> 9 & 1)
    st, t = talk_at(st, "LilycoveCity", 30, 18, "UP", "s3no", presses=8)
    check("LILYCOVE turns JOHTO's POKéMON away", not var(st, "GROWERS") >> 10 & 1)
    st, t = talk_at(st, "BattleFrontier_ScottsHouse_hns", 2, 4, "UP", "s5", presses=8)
    check("SCOTT counts", "2 of my" in t)


def ready(tag):
    return poke(base(), tag, ["STAMP_WALLACE", "SCOUTS_TOLD"])


def local():
    s = ready("o0")
    header = E.s("gMapHeader")  # regionMapSectionId, +0x14 (an enum: resolve() can't read it)
    lilycove = E.read_words(at(s, "LilycoveCity", 30, 18, "o0l"), header + 0x14, 1)[0] & 0xFF
    for slot in range(6):
        s = mon.set_met_location(E, s, f"{OUT}/o1{slot}.ss", slot, lilycove)
    st = scout_fight(s, 2, "o2", ["A"] * 6)
    check("test 3, everybody met in HOENN", var(st, "GROWERS") >> 10 & 1)


def unhurt():
    s = ready("u0")
    st = scout_fight(s, 3, "u1", ["A"] * 6)
    check("test 4", var(st, "GROWERS") >> 11 & 1)
    st = scout_fight(s, 3, "u2", ["A"] * 6, end="fell")
    check("test 4: a win with one down doesn't count", not var(st, "GROWERS") >> 11 & 1)


def lost():
    s = ready("x0")
    # ROSCO only: with a full party the robot can't pick who's next. aidan_fixes_run.py does HALDEN and CASPIAN.
    for i, keys in ((0, ["A"] * 8),):
        st = scout_fight(s, i, f"x{i}", keys, end="lose")
        check("lost: still here, not passed, no white-out", var(st, "GROWERS") == 0 and E.where(st)[:2] == E.where(at(s, *SCOUTS[i][1:4], "xw"))[:2])


def pair():
    s = ready("p0")
    # The list opens on CANCEL: UP, UP, LEFT to the first POKéMON, then ENTRY on three of them.
    st = scout_fight(s, 4, "p1", ["A"] * 7 + ["R", "UP", "UP", "LEFT", "A", "A", "RIGHT", "A", "A", "DOWN", "A", "A"])
    check("test 5, beside JULES", var(st, "GROWERS") >> 12 & 1)



def walkin():
    """What check_reach.py can't prove: the skeleton, on foot from the tunnel's back door, and the museum."""
    s = E.poke(poke(base(), "w0", ["SKELETON_TOLD"]), f"{OUT}/w0q.ss", flags_on=[C["FLAG_SYS_B_DASH"]])
    st = at(s, "DesertUnderpass", 10, 12, "w1")
    path = bfs_path("DesertUnderpass", E.where(st)[1:3], (71, 21))
    st = E.walk(st, f"{OUT}/w2.ss", path) or f"{OUT}/w2.ss"
    print("   at", E.where(st))
    t = E.talk(st, f"{OUT}/w3.ss", face="RIGHT", shots=f"{OUT}/w3", keys=["A"] * 3)  # ROCK SMASH? YES
    show("the third rockfall", t)
    E.run([f"loadstate {OUT}/w3.ss", "wait 300", f"savestate {OUT}/w4.ss"])
    st = E.walk(settle(f"{OUT}/w4.ss"), f"{OUT}/w5.ss", "RRRR") or f"{OUT}/w5.ss"
    print("   at", E.where(st))
    st, t = talk_at(st, "DesertUnderpass", 75, 21, "UP", "w6", presses=8, warp=False)
    check("the skeleton, on foot", on(st, "SKELETON_FOUND"))
    st = at(st, "SlateportCity_OceanicMuseum_2F", 6, 1, "w7")
    x, y = E.where(st)[1:3]
    st = E.walk(st, f"{OUT}/w8.ss", bfs_path("SlateportCity_OceanicMuseum_2F", (x, y), (7, 5))) or f"{OUT}/w8.ss"
    E.run([f"loadstate {st}", "wait 60", f"savestate {st}"])  # the last step ends
    st, t = talk_at(st, "SlateportCity_OceanicMuseum_2F", 7, 5, "UP", "w9", presses=8, warp=False)
    check("the curator, on foot", on(st, "EXHIBIT_TOLD"))


def tvset():
    """The TV in the newlyweds' house: coming soon, the scoop, the interview once. And what people say."""
    s = poke(base(), "v0", ["TREEHOUSE_BUILT", "SCOOP_TOLD"])
    s = E.poke(s, f"{OUT}/v0q.ss", vars_={C["VAR_HOENN_NEWS"]: 0})
    tv = ("FortreeCity_Treehouse_hoenn", 8, 3, "UP")
    st = scoop_state(s, "v1", 3)
    s2, t = talk_at(st, *tv, "v1", presses=3)
    check("coming soon: WAILORD LAGOON", "WAILORD LAGOON" in t)
    for lead in range(8):
        st = poke(s, f"v2{lead}", ["WEEKLY_SCOOP", "SCOOP_FIRST"], ["SCOOP_ASSIGNED"], {"SCOOP": lead | 1 << 3})
        s2, t = talk_at(st, *tv, f"v2{lead}", presses=4)
        check(f"scoop {lead} on TV", "GABBY" in t or "scoop" in t.lower())
    st = poke(s, "v3", ["SCOOP_FIRST", "SCOOP_INTERVIEWED", "SCOOP_INTERVIEW_ON_TV"], vars_={"SCOOP": 5 << 3 | 0b100010001 << 7})
    st, t = talk_at(st, *tv, "v3", presses=4)
    check("the interview, once", not on(st, "SCOOP_INTERVIEW_ON_TV"))
    st = at(st, "MauvilleCity_PokemonCenter_1F", 7, 6, "v4")
    said = set()
    for i in range(14):
        t = " ".join(talk_to(E, E.poke(st, f"{OUT}/v5.ss", vars_={C["VAR_REPEL_STEP_COUNT"]: 200 + i}), "FortreeCity", "React_FortreeGirl", f"{OUT}/v6.ss", presses=2))
        st = f"{OUT}/v6.ss" if idle(f"{OUT}/v6.ss") else settle(f"{OUT}/v6.ss")
        said.add(t[:120])
    show("the girl in FORTREE", sorted(said))


def calls():
    names = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                    for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
    cf = resolve(*names)
    others = [v for k, v in cf.items() if v and not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_")]
    others += list(range(cf["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], cf["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))
    for who, extra, word in (("SCOTT", ["STAMP_WALLACE"], "SCOTT"), ("SCOOP", ["CHIMECHO_MET"], "GABBY")):
        s = poke(base(), "k0" + who, extra + ["BM_PHONE"])
        s = E.poke(s, f"{OUT}/k1.ss", flags_on=[0x1F3] + others, flags_off=[F(f"CALL_{who}_DONE")])
        E.run([f"loadstate {s}", f"w8 {E.s('sEventCallGap'):x} 0", "wait 2", f"savestate {OUT}/k2.ss"])
        w = at(f"{OUT}/k2.ss", "LilycoveCity", 27, 10, "k3" + who)
        t = E.walk_read(w, f"{OUT}/k4{who}.ss", "LR" * 24, after=14, shots=f"{OUT}/k{who}")
        show(who, t)
        check(f"the call about {who}", on(f"{OUT}/k4{who}.ss", f"CALL_{who}_DONE") and any(word in x for x in t))


def reward():
    s = base()
    s = poke(s, "r0", ["STAMP_WALLACE", "SCOUTS_TOLD"], vars_={"GROWERS": 0x1F00})
    s = E.poke(s, f"{OUT}/r0q.ss", flags_on=[C["FLAG_SCOTT_GIVES_BATTLE_POINTS"]])
    st, t = talk_at(s, "BattleFrontier_ScottsHouse_hns", 2, 4, "UP", "r0", presses=16)
    check("SCOTT's reward", on(st, "SCOUTS_DONE") and E.has_item(st, C["ITEM_STAR_PIECE"]))
    st = at(st, "RustboroCity", 24, 23, "r1")
    check("the scouts have gone home", on(st, "HIDE_SCOUTS"))


def save_reload(st, tag, sav=None):
    """SAVE from the START menu into a .sav, then boot a fresh emulator from it and CONTINUE.
    With `sav`, just the second half: an existing save (one made before the change)."""
    out = f"{OUT}/{tag}r.ss"
    if not sav:
        sav = f"{OUT}/{tag}.sav"
        if os.path.exists(sav):
            os.remove(sav)
        E.run([f"load {sav}", f"loadstate {st}", "press B 4", "wait 30", "press START 4", "wait 40"]
              + ["press DOWN 4", "wait 10"] * SAVE_ROW + ["press A 4", "wait 60", f"shot {OUT}/{tag}_save.png", "mash A 10 40", "wait 300"])
    check(f"{tag}: a .sav to load", os.path.exists(sav))
    E.run([f"load {sav}", "wait 300", "mash START 6 40", "mash A 3 60", "wait 400", "press B 4", "wait 60",
           f"shot {OUT}/{tag}_loaded.png", f"savestate {out}"])
    return out


SAVE_ROW = 3  # rows down to SAVE in the START menu: POKeMON, BAG, the player (no POKeDEX in the base save)


def saves():
    """Save and reload halfway through every line; a full BAG at each reward; and, with old.sav in
    the working folder (made on a ROM from before these stories), that save too."""
    s = poke(base(), "y0", ["SCOOP_TOLD", "SCOOP_ASSIGNED", "WAILORD_MOVED", "SEEDS_TOLD", "GARDEN_TOLD", "TREEHOUSE_TOLD",
                            "TREEHOUSE_BUILT", "SKELETON_TOLD", "SCOUTS_TOLD", "STAMP_WALLACE"], vars_={"SCOOP": 3 | 2 << 3, "GROWERS": 0b0010101000110})
    s = at(s, "FortreeCity", 32, 13, "y1")
    r = save_reload(s, "y2")
    check("still in FORTREE", E.where(r)[:3] == E.where(s)[:3])
    check("both vars and the flags are back", var(r, "SCOOP") == var(s, "SCOOP") and var(r, "GROWERS") == var(s, "GROWERS")
          and all(on(r, f) for f in ("SCOOP_ASSIGNED", "SEEDS_TOLD", "TREEHOUSE_BUILT", "SKELETON_TOLD", "SCOUTS_TOLD")))
    st, t = talk_at(r, "Route131_Atoll_hoenn", 10, 30, "UP", "y3", presses=14)
    check("the scoop goes on after the reload", on(st, "WEEKLY_SCOOP"))
    if os.path.exists("old.sav"):
        r = save_reload(None, "z0", sav="old.sav")
        check("an older save: nothing of ours is set", var(r, "SCOOP") == 0 and var(r, "GROWERS") == 0
              and not any(on(r, f) for f in ("SCOOP_TOLD", "SEEDS_TOLD", "GARDEN_TOLD", "SKELETON_TOLD", "SCOUTS_TOLD")))
        r = E.menu(r, f"{OUT}/z1.ss")
        for m, x, y in (("RustboroCity", 24, 23), ("FortreeCity", 32, 13), ("Route102", 38, 11)):
            g = at(r, m, x, y, "z2" + m)
            check(f"an older save on {m}: only who should be there", on(g, "HIDE_SCOUTS") and on(g, "HIDE_SCOOP_CREW")
                  and on(g, "HIDE_SEEDS") and not on(g, "HIDE_NEWLYWEDS"))
    else:
        print("   (no old.sav: skipped)")


def full():
    """A full BAG: every reward waits, and nothing is marked done."""
    s = base()
    sb2 = E.read_words(s, E.s("gSaveBlock2Ptr"), 1)[0]
    key = E.read_words(s, sb2 + pt.SB2_ENCRYPTION_KEY, 1)[0] & 0xFFFF
    # Every slot of ITEMS holds 999 POTIONS. The FOSSIL MANIAC's gift isn't here: fossils go in
    # KEY ITEMS, which has a slot for every key item there is (HOENN_KEY_POCKET_CAPACITY).
    slots, cap = E.read_words(s, E.s("gBagPockets"), 2)
    potion = item_ids("ITEM_POTION")["ITEM_POTION"]
    E.run([f"loadstate {s}"] + [c for i in range(cap & 0x3FF) for c in (f"w16 {slots + 4 * i:x} {potion}", f"w16 {slots + 4 * i + 2:x} {999 ^ key}")]
          + ["wait 2", f"savestate {OUT}/n0.ss"])
    s = write8(f"{OUT}/n0.ss", "n0", (SB1_GABBY_BATTLES, 7))
    for tag, flags, vars_, where, done in (
            ("n1", ["SCOOP_TOLD", "SCOOP_ASSIGNED", "WAILORD_MOVED"], {"SCOOP": 3}, ("Route131_Atoll_hoenn", 10, 30, "UP"), "WEEKLY_SCOOP"),
            ("n2", ["SCOOP_TOLD", "SCOOP_INTERVIEW_DUE"], {}, ("Route118", 33, 9, "UP"), "SCOOP_INTERVIEWED"),
            ("n3", ["SEEDS_TOLD"], {"GROWERS": 63}, ("Route104_PrettyPetalFlowerShop", 4, 7, "UP"), "SEEDS_DONE"),
            ("n4", ["TREEHOUSE_BUILT"], {}, ("FortreeCity_Treehouse_hoenn", 5, 5, "UP"), "TREEHOUSE_WARMED"),
            ("n5", ["SKELETON_TOLD"], {}, ("DesertUnderpass", 75, 21, "UP"), "SKELETON_FOUND"),
            ("n7", ["EXHIBIT_TOLD", "EXHIBIT_FOSSIL"], {}, ("SlateportCity_OceanicMuseum_2F", 7, 5, "UP"), "EXHIBIT_DONE"),
            ("n8", ["STAMP_WALLACE", "SCOUTS_TOLD"], {"GROWERS": 0x1F00}, ("BattleFrontier_ScottsHouse_hns", 2, 4, "UP"), "SCOUTS_DONE")):
        st = poke(s, tag, flags, vars_=vars_)
        st = E.poke(st, f"{OUT}/{tag}q.ss", flags_on=[C["FLAG_SCOTT_GIVES_BATTLE_POINTS"]])
        st, t = talk_at(st, *where, tag, presses=12)
        check(f"full BAG: {done} waits", not on(st, done))


def journal():
    """The eight entries, halfway: read j_*.png."""
    s = poke(base(), "j0", ["SCOOP_TOLD", "SCOOP_ASSIGNED", "SCOOP_FIRST", "SEEDS_TOLD", "GARDEN_TOLD", "TREEHOUSE_TOLD", "SKELETON_TOLD",
                            "EXHIBIT_TOLD", "SCOUTS_TOLD", "STAMP_WALLACE"], vars_={"SCOOP": 3 | 1 << 3, "GROWERS": 0b0001001000001})
    gear = [2194, 582, 606, 771, 2204]
    s = E.poke(s, f"{OUT}/j1.ss", flags_on=gear + list(resolve("FLAG_HOENN_GOT_SEEKERS_JOURNAL").values()))
    s = E.poke(at(s, "FortreeCity", 32, 14, "j2"), f"{OUT}/j3.ss", flags_on=gear)
    keys = lambda seq, gap=20: sum([[f"press {k} 4", f"wait {gap}"] for k in seq], [])
    cmds = [f"loadstate {s}"] + keys(["B", "B", "B"]) + ["wait 30"] + keys(["START", "DOWN", "A"]) + ["wait 150", f"shot {OUT}/j_gear.png"]
    cmds += keys(["DOWN"] * 4) + keys(["A"]) + ["wait 120", f"shot {OUT}/j_today.png"] + keys(["L"]) + ["wait 60"]
    cmds += keys(["DOWN"] * 130, 8) + ["wait 30", f"shot {OUT}/j_end.png"]
    for k in range(8):
        cmds += keys(["A"]) + ["wait 60", f"shot {OUT}/j_{k}.png"] + keys(["B", "UP"])
    E.run(cmds)


PARTS = dict(tv=tv, chorus=lambda: crew([0]), interview=interview, crew=crew, growers=growers, house=house, fossil=fossil, scouts=scouts, local=local, unhurt=unhurt, lost=lost, pair=pair, walkin=walkin, tvset=tvset, calls=calls, saves=saves, full=full, journal=journal, reward=reward)


def main():
    what = sys.argv[1:] or ["all"]
    for name, part in PARTS.items():
        if name in what or ("all" in what and name != "chorus"):
            print(f"######## {name}")
            part()
    print("FAILED:" if FAIL else "ALL OK", *FAIL, sep="\n  ")


main()
