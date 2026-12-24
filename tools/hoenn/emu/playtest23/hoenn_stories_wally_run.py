"""2.3 stories, Hoenn H18-H20: WALLY goes home, the remedy, VICTORY ROAD alone.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_wally_run.py [home|remedy|road|center|all]
H18: not beaten at VICTORY ROAD: the lab's old talk -> beaten: NO keeps him, YES sends him to
     WANDA's -> rocks still there: he waits -> tunnel: follows, leaving puts him back, a rest,
     the WHISMUR, the west end -> ROUTE 104: NO, then the battle -> home: the scene once, SOOTHE BELL.
H19: Mom asks -> herbalist -> herb only on the storm day and the day after, steam only in the
     evening -> brewed -> Mom -> the HERB SHOP's longer list.
H20: the lab the same day (still there), the next day (he goes) -> B1F -> far end: NO, battle,
     DAWN STONE -> EVER GRANDE: battle, prize, no second prize that week.
Screenshots + log in ~/emu/wally/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

OUT = "wally"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
FLAGS = ["WALLY_FOLLOWING", "HIDE_WALLY_TUNNEL", "HIDE_WALLY_ROAD", "HIDE_WALLY_HOME", "WALLY_BELL", "HIDE_REMEDY_HERB",
         "REMEDY_HERB", "REMEDY_STEAM", "HIDE_SPRING_FILM", "HIDE_WALLY_HALFWAY", "HIDE_WALLY_CENTER", "HIDE_LAB_WALLY",
         "DAILY_WALLY", "WEEKLY_WALLY", "CALL_WALLY", "HIDE_VISITOR_BERTHA"]
C = resolve(*["FLAG_HOENN_" + f for f in FLAGS], "VAR_HOENN_STORY_WALLY", "HOENN_TRAINER_FLAGS_START", "HOENN_TRAINERS_START",
            "TRAINER_WALLY_VR_2", "FLAG_RUSTURF_TUNNEL_OPENED", "FLAG_HIDE_RUSTURF_TUNNEL_ROCK_1", "FLAG_HIDE_RUSTURF_TUNNEL_ROCK_2",
            "FLAG_HIDE_RUSTURF_TUNNEL_WANDA", "FLAG_HIDE_RUSTURF_TUNNEL_WANDAS_BOYFRIEND", "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT",
            "FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY", "FLAG_HIDE_VICTORY_ROAD_ENTRANCE_WALLY",
            "FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY")
C.update(item_ids("ITEM_SOOTHE_BELL", "ITEM_DAWN_STONE", "ITEM_RARE_CANDY", "ITEM_PP_UP", "ITEM_STAR_PIECE", "ITEM_MAX_REVIVE"))
STEP = C["VAR_HOENN_STORY_WALLY"]
BEATEN = C["HOENN_TRAINER_FLAGS_START"] + C["TRAINER_WALLY_VR_2"] - C["HOENN_TRAINERS_START"]
FAIL = []


def F(name): return C["FLAG_HOENN_" + name]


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


def settle(state, tries=12):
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


def base(day="WED", hour=12, step=0, flags=(), off=()):
    s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_DISABLE_TRAINERS"], BEATEN, C["FLAG_RUSTURF_TUNNEL_OPENED"],
                                            C["FLAG_HIDE_VICTORY_ROAD_ENTRANCE_WALLY"],
                                            *[C[k] for k in C if "RUSTURF_TUNNEL_" in k], *flags],
               flags_off=[0x1F3, *off], vars_={C["VAR_REPEL_STEP_COUNT"]: 250, STEP: step})
    s = E.set_weekday(s, f"{OUT}/_3w.ss", day)
    return E.set_hour(s, f"{OUT}/_3.ss", hour)


def talk_at(s, mapname, x, y, face, tag, presses=8, keys=None):
    g = at(s, mapname, x, y, tag + "g")
    t = E.talk(g, f"{OUT}/{tag}.ss", face=face, presses=presses, shots=f"{OUT}/{tag}", keys=keys)
    show(tag, t)
    return settle(f"{OUT}/{tag}.ss"), t


def battle(s, mapname, x, y, face, tag, pre=6, post=14):
    """Talk (YES), win, read what's after. Returns (state, texts after the battle)."""
    g = at(s, mapname, x, y, tag + "g")
    show(tag, E.talk(g, f"{OUT}/{tag}b0.ss", face=face, presses=pre, shots=f"{OUT}/{tag}"))
    for k in range(60):  # short chunks, so the mashing stops soon after the battle ends
        E.unstick_party(f"{OUT}/{tag}b{k}.ss")
        t, on = E.fight(f"{OUT}/{tag}b{k}.ss", f"{OUT}/{tag}b{k + 1}.ss", rounds=8, shots=f"{OUT}/{tag}f{k}", every=8,
                        hp=1, guard=True, moves=(85, 126, 58, 89))  # THUNDERBOLT, FIRE BLAST, ICE BEAM, EARTHQUAKE: GARDEVOIR traces WATER ABSORB
        if not on:
            break
    t = E.talk(f"{OUT}/{tag}b{k + 1}.ss", f"{OUT}/{tag}.ss", keys=["B"] * post, shots=f"{OUT}/{tag}p")
    show(tag + " after", t)
    return settle(f"{OUT}/{tag}.ss"), t


def shot(st, name, cmds=(), frames=30):
    E.run([f"loadstate {st}"] + list(cmds) + [f"wait {frames}", f"shot {OUT}/{name}.png"])


def step(st): return E.getvar(st, STEP)


def home():
    lab = ("LittlerootTown_ProfessorBirchsLab", 9, 6, "UP")
    st, t = talk_at(base(off=[BEATEN]), "PetalburgCity_WallysHouse", 7, 6, "UP", "h_mom0", presses=5)
    check("not beaten: Mom's old talk, no story", step(st) == 0)
    st, t = talk_at(base(), *lab, "h_no", keys=["A"] * 4 + ["B"] + ["A"] + ["B"] * 6)
    check("lab, NO: he stays", step(st) == 0 and not E.getflag(st, F("HIDE_LAB_WALLY")))
    st, t = talk_at(st, *lab, "h_yes", presses=10)
    check("lab, YES: off to WANDA's", step(st) == 1)
    st = at(st, "LittlerootTown_ProfessorBirchsLab", 9, 7, "h_lab2")
    check("gone from the lab", E.getflag(st, F("HIDE_LAB_WALLY")))
    st, t = talk_at(E.poke(st, f"{OUT}/h_bl.ss", flags_off=[C["FLAG_RUSTURF_TUNNEL_OPENED"]]),
                    "VerdanturfTown_WandasHouse", 14, 6, "UP", "h_block", presses=4)
    check("rocks still there: he waits", step(st) == 1)
    st, t = talk_at(E.poke(st, f"{OUT}/h_ub.ss", flags_on=[C["FLAG_RUSTURF_TUNNEL_OPENED"]]),
                    "VerdanturfTown_WandasHouse", 14, 6, "UP", "h_wanda", presses=8)
    check("WANDA's house: he goes ahead", step(st) == 2)
    st, t = talk_at(st, "RusturfTunnel", 29, 15, "RIGHT", "h_tun0", keys=["A"] * 2 + ["B"] + ["A"] + ["B"] * 4)
    check("tunnel, NO", not E.getflag(st, F("WALLY_FOLLOWING")))
    st, t = talk_at(st, "RusturfTunnel", 29, 15, "RIGHT", "h_tun1", presses=6)
    check("tunnel, YES: he follows", E.getflag(st, F("WALLY_FOLLOWING")))
    E.walk(st, f"{OUT}/h_f.ss", "UUU")
    shot(f"{OUT}/h_f.ss", "follows")
    out = at(f"{OUT}/h_f.ss", "Route116", 47, 9, "h_out")
    check("leaving without him: he's back at the entrance", not E.getflag(out, F("WALLY_FOLLOWING"))
          and not E.getflag(out, F("HIDE_WALLY_TUNNEL")) and step(out) == 2)
    # Back and forth (a turn, then a step; running counts twice): a rest within 20 steps.
    t = E.walk_read(f"{OUT}/h_f.ss", f"{OUT}/h_r1.ss", "DU" * 14, shots=f"{OUT}/rest", after=4)
    show("rest", t)
    check("he rests every 20 steps", bool(t))
    st = E.go(settle(f"{OUT}/h_r1.ss"), *map_of("RusturfTunnel"), 22, 5, f"{OUT}/h_w0.ss")
    check("still following after a warp on the same map", E.getflag(st, F("WALLY_FOLLOWING")))
    E.walk(st, f"{OUT}/h_w1.ss", "LLLLL")
    shot(f"{OUT}/h_w1.ss", "whismur", frames=60)
    t = E.talk(f"{OUT}/h_w1.ss", f"{OUT}/h_w2.ss", presses=9, shots=f"{OUT}/whismur")
    show("whismur", t)
    # Look at it: WALLY must stay beside you all scene (he once went into a POKé BALL).
    shot(settle(f"{OUT}/h_w2.ss"), "whismur_done")
    st = settle(f"{OUT}/h_w2.ss")
    st = E.go(st, *map_of("RusturfTunnel"), 5, 6, f"{OUT}/h_e0.ss")
    E.walk(st, f"{OUT}/h_e1.ss", "DL")
    shot(f"{OUT}/h_e1.ss", "tunnel_end", frames=80)
    t = E.talk(f"{OUT}/h_e1.ss", f"{OUT}/h_e2.ss", presses=8, shots=f"{OUT}/end")
    show("tunnel end", t)
    st = settle(f"{OUT}/h_e2.ss")
    check("the west end: he goes on by himself", step(st) == 3 and not E.getflag(st, F("WALLY_FOLLOWING")))
    st, t = talk_at(st, "Route104", 36, 62, "UP", "h_road0", keys=["A"] * 3 + ["B"] + ["A"] + ["B"] * 5)
    check("ROUTE 104, NO", step(st) == 3)
    st, t = battle(st, "Route104", 36, 62, "UP", "h_road", pre=7)
    check("ROUTE 104: beaten, on to his parents'", step(st) == 4)
    st = at(st, "PetalburgCity_WallysHouse", 4, 6, "h_home0")
    t = E.talk(st, f"{OUT}/h_home1.ss", presses=20, shots=f"{OUT}/home")
    show("home", t)
    st = settle(f"{OUT}/h_home1.ss")
    check("the family scene: SOOTHE BELL", step(st) == 5 and E.getflag(st, F("WALLY_BELL")) and E.has_item(st, C["ITEM_SOOTHE_BELL"]))
    E.walk(st, f"{OUT}/h_home2a.ss", "U")
    t = E.talk(f"{OUT}/h_home2a.ss", f"{OUT}/h_home2.ss", face="UP", presses=4)
    check("he's still in the room", bool(t))
    show("still at home", t)
    st = at(settle(f"{OUT}/h_home2.ss"), "LittlerootTown_ProfessorBirchsLab", 9, 7, "h_lab3")
    check("later he's back at the lab", not E.getflag(st, F("HIDE_LAB_WALLY")) and E.getflag(st, F("HIDE_WALLY_HOME")))
    st = at(st, "PetalburgCity_WallysHouse", 4, 6, "h_home3")
    check("the scene plays once", idle(st))


def remedy():
    mom = ("PetalburgCity_WallysHouse", 7, 6, "UP")
    shop = ("LavaridgeTown_HerbShop", 3, 4, "UP")
    st, t = talk_at(base("THU", step=5), *mom, "r_mom", presses=8)
    check("no bell yet (full BAG): Mom hands it over, and asks", E.has_item(st, C["ITEM_SOOTHE_BELL"]) and step(st) == 6)
    st, t = talk_at(st, *shop, "r_shop0", keys=["A"] * 8 + ["B"] * 4)
    check("the herbalist tells", step(st) == 7)
    for stage in range(4):
        g = at(E.set_weather_stage(st, f"{OUT}/r_wx{stage}.ss", stage), "Route119", 12, 101, f"r_herb{stage}")
        print(f"   stage {stage}: herb out = {not E.getflag(g, F('HIDE_REMEDY_HERB'))}")
        if stage == 2:
            check("storm day: the herb is up", not E.getflag(g, F("HIDE_REMEDY_HERB")))
        if stage in (0, 1):
            check(f"stage {stage}: no herb", E.getflag(g, F("HIDE_REMEDY_HERB")))
        if stage == 3:
            check("the day after: still there", not E.getflag(g, F("HIDE_REMEDY_HERB")))
            shot(g, "herb")
            t = E.talk(g, f"{OUT}/r_pick.ss", face="UP", presses=6, shots=f"{OUT}/pick")
            show("herb", t)
            st = settle(f"{OUT}/r_pick.ss")
    check("picked", E.getflag(st, F("REMEDY_HERB")))
    st, t = talk_at(st, *shop, "r_shop1", keys=["A"] * 3 + ["B"] * 5)
    g = at(st, "LavaridgeTown", 6, 5, "r_spring0")
    shot(g, "spring_day")
    st, t = talk_at(st, "LavaridgeTown", 6, 5, "LEFT", "r_dir0", presses=4)
    check("noon: not yet", not E.getflag(st, F("REMEDY_STEAM")))
    st = E.set_hour(st, f"{OUT}/r_ev.ss", 18)
    st, t = talk_at(st, "LavaridgeTown", 6, 5, "LEFT", "r_dir1", presses=16)
    check("evening: the steam", E.getflag(st, F("REMEDY_STEAM")))
    g = at(st, "LavaridgeTown", 6, 5, "r_spring1")
    check("the film has packed up", E.getflag(g, F("HIDE_SPRING_FILM")))
    st, t = talk_at(st, *shop, "r_shop2", presses=8)
    check("brewed", step(st) == 8)
    shot(f"{OUT}/r_shop2.ss", "herb_shop_mart")
    st, t = talk_at(st, *mom, "r_mom2", presses=8)
    check("Mom has the remedy", step(st) == 9 and E.getflag(st, F("DAILY_WALLY")))
    st, t = talk_at(st, "LittlerootTown_ProfessorBirchsLab", 9, 6, "UP", "r_lab", keys=["A"] * 2 + ["B"] * 6)
    check("the same day he's still at the lab", step(st) == 9)


def road():
    st, t = talk_at(base(step=9), "LittlerootTown_ProfessorBirchsLab", 9, 6, "UP", "v_lab", presses=8)
    check("a day later: he sets out from the lab", step(st) == 10)
    g = at(st, "VictoryRoad_B1F", 9, 4, "v_half0")
    shot(g, "halfway")
    st, t = talk_at(st, "VictoryRoad_B1F", 9, 4, "RIGHT", "v_half", presses=12)
    check("B1F: met", step(st) == 11 and E.getflag(st, F("HIDE_WALLY_HALFWAY")))
    st, t = talk_at(st, "VictoryRoad_1F", 31, 10, "UP", "v_no", keys=["A"] * 3 + ["B"] + ["A"] + ["B"] * 5)
    check("the far end, NO", step(st) == 11)
    st, t = battle(st, "VictoryRoad_1F", 31, 10, "UP", "v_end", pre=7)
    check("the far end: DAWN STONE", step(st) == 12 and E.has_item(st, C["ITEM_DAWN_STONE"]))
    g = at(st, "VictoryRoad_1F", 31, 10, "v_gone")
    check("gone from VICTORY ROAD", E.getflag(g, C["FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY"]))


def center():
    st = base("MON", step=12)
    g = at(st, "EverGrandeCity_PokemonCenter_1F", 4, 6, "v_pc0")
    shot(g, "center")
    prizes = [C[k] for k in ("ITEM_RARE_CANDY", "ITEM_PP_UP", "ITEM_STAR_PIECE", "ITEM_MAX_REVIVE")]
    before = [E.has_item(st, p) for p in prizes]
    st, t = battle(st, "EverGrandeCity_PokemonCenter_1F", 3, 6, "UP", "v_pc", pre=5, post=8)
    check("EVER GRANDE: a prize this week", E.getflag(st, F("WEEKLY_WALLY")) and before != [E.has_item(st, p) for p in prizes])
    after = [E.has_item(st, p) for p in prizes]
    st, t = battle(st, "EverGrandeCity_PokemonCenter_1F", 3, 6, "UP", "v_pc2", pre=5, post=5)
    check("a second win: no second prize", idle(st) and after == [E.has_item(st, p) for p in prizes])
    for m, x, y, tag in (("PetalburgCity_WallysHouse", 7, 6, "v_mom"), ("PetalburgCity_WallysHouse", 3, 5, "v_dad"),
                         ("VerdanturfTown_WandasHouse", 2, 5, "v_aunt")):
        talk_at(st, m, x, y, "UP", tag, presses=4)


if __name__ == "__main__":
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    for name, fn in (("home", home), ("remedy", remedy), ("road", road), ("center", center)):
        if what in (name, "all"):
            fn()
    print("FAILED:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
