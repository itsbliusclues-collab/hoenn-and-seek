"""2.3 stories, Kanto line 4 (routes and side towns), first batch.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line4_run.py [lost|rails|diglett|route12|all]
K14 lost girl: PEWTER mother -> the girl + DUGTRIO in the tunnel -> battle -> VERMILION
    POKéMON CENTER -> TM106 -> home.
K13 off the rails: SAFFRON engineer -> SAFFRON gate -> GOLDENROD gate -> SAFFRON gate
    -> PORYGON battle (UP-GRADE).
K15 DIGLETT: ROUTE 11 foreman -> tunnel DIGLETT -> museum receptionist -> foreman:
    ROCKY HELMET + SOFT SAND.
ROUTE 12: the two fishermen are back on the pier.
K24 CLEFAIRY's ship (line 4b): MONDAY night CLEFAIRY -> the pile without a MOON STONE
    (needs line) -> with one: STARDUST x3 + CLEFAIRY DOLL.
K12 old challenger (line 4b): ROUTE 23 camp, three SATURDAY battles a week apart ->
    INDIGO's COOLTRAINER -> last battle on SATURDAY (TM122) -> ROUTE 2 house, NELL.
K31 NUGGET BRIDGE (line 4c): SATURDAY morning, five trainers on ROUTE 24 -> the man at
    the end: NUGGET, once a week; the next SATURDAY they're back (trainer flags cleared). Screenshots + log in ~/emu/k4/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k4"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_LOST_TOLD", "FLAG_HOENN_LOST_FOUND", "FLAG_HOENN_LOST_DONE", "FLAG_HOENN_HIDE_LOST_CAVE",
            "FLAG_HOENN_HIDE_LOST_PC", "FLAG_HOENN_HIDE_LOST_HOME", "FLAG_HOENN_RAILS_TOLD", "FLAG_HOENN_RAILS_CHASE_1",
            "FLAG_HOENN_RAILS_CHASE_2", "FLAG_HOENN_RAILS_DONE", "FLAG_RETURNED_MACHINE_PART",
            "FLAG_HOENN_DIGLETT_TOLD", "FLAG_HOENN_DIGLETT_SEEN", "FLAG_HOENN_DIGLETT_MAP", "FLAG_HOENN_DIGLETT_DONE",
            "FLAG_HOENN_SHIP_TOLD", "FLAG_HOENN_SHIP_DONE",
            "FLAG_BADGE16_GET", "FLAG_HOENN_WEEKLY_GORDON", "VAR_HOENN_STORY_GORDON",
            "FLAG_HOENN_HIDE_GORDON_CAMP", "FLAG_HOENN_HIDE_GORDON_HOME",
            "FLAG_HOENN_HIDE_NUGGET_FIVE", "FLAG_HOENN_NUGGET_WON", "FLAG_HOENN_WEEKLY_NUGGET_PRIZE",
            "HOENN_TRAINER_FLAGS_START", "HOENN_TRAINERS_START",
            "TRAINER_ROSE_2", "TRAINER_ROSE_3", "TRAINER_DUSTY_2", "TRAINER_DUSTY_3", "TRAINER_LOLA_2")
NUGGET_FIVE = ["TRAINER_ROSE_2", "TRAINER_ROSE_3", "TRAINER_DUSTY_2", "TRAINER_DUSTY_3", "TRAINER_LOLA_2"]
TFLAG = lambda t: C["HOENN_TRAINER_FLAGS_START"] + t - C["HOENN_TRAINERS_START"]  # TRAINER_FLAG_ID
FAIL = []
ITEM_MOON_STONE = 217  # include/constants/items.h
ITEM_TM122 = 935


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def at(map_name, x, y, state, out, face, presses, shots=None):
    g, n = map_of(map_name)
    s = E.go(state, g, n, x, y, f"{OUT}/_at.ss")
    return E.talk(s, out, face=face, presses=presses, shots=shots)


def base():
    s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    return E.set_hour(s, f"{OUT}/_2.ss", 12)


def lost():
    s = base()
    t = talk_to(E, s, "PewterCity_House1_hns", "LostMother", f"{OUT}/l1.ss", presses=6, shots=f"{OUT}/lost_mom")
    show("mother", t)
    check("told", E.getflag(f"{OUT}/l1.ss", C["FLAG_HOENN_LOST_TOLD"]))
    t = at("DiglettsCave_Tunnel_hns", 46, 43, f"{OUT}/l1.ss", f"{OUT}/l2.ss", "RIGHT", 8, f"{OUT}/lost_cave")
    show("girl in the cave", t)
    bt, still = E.fight(f"{OUT}/l2.ss", f"{OUT}/l3.ss", rounds=30)
    show("DUGTRIO", bt)
    t = E.talk(f"{OUT}/l3.ss", f"{OUT}/l4.ss", presses=6, shots=f"{OUT}/lost_after")
    show("after", t)
    check("found", E.getflag(f"{OUT}/l4.ss", C["FLAG_HOENN_LOST_FOUND"]))
    t = talk_to(E, f"{OUT}/l4.ss", "VermilionCity_PokemonCenter_hns", "LostPhone", f"{OUT}/l5.ss", presses=10, shots=f"{OUT}/lost_pc")
    show("phone", t)
    check("done", E.getflag(f"{OUT}/l5.ss", C["FLAG_HOENN_LOST_DONE"]))
    check("TM106", any("SUPER FANG" in x or "TM106" in x for x in t))
    g, n = map_of("PewterCity_House1_hns")
    s = E.go(f"{OUT}/l5.ss", g, n, 7, 5, f"{OUT}/l6.ss")
    check("girl home", not E.getflag(s, C["FLAG_HOENN_HIDE_LOST_HOME"]))


def rails():
    s = E.poke(base(), f"{OUT}/r0.ss", flags_on=[C["FLAG_RETURNED_MACHINE_PART"]])
    t = talk_to(E, s, "SaffronCity_TrainStation_hns", "SaffronStation_EventScript_Nerd", f"{OUT}/r1.ss", presses=9)
    show("engineer", t)
    t = at("SaffronCity_TrainStation_hns", 138, 21, f"{OUT}/r1.ss", f"{OUT}/r2.ss", "UP", 5, f"{OUT}/rails_s1")
    show("SAFFRON gate", t)
    # (the engineer's last box is still closing in r1; the warp's B presses finish it)
    check("told", E.getflag(f"{OUT}/r2.ss", C["FLAG_HOENN_RAILS_TOLD"]))
    check("chase 1", E.getflag(f"{OUT}/r2.ss", C["FLAG_HOENN_RAILS_CHASE_1"]))
    t = at("GoldenrodCity_TrainStation_hns", 17, 21, f"{OUT}/r2.ss", f"{OUT}/r3.ss", "UP", 5, f"{OUT}/rails_g")
    show("GOLDENROD gate", t)
    check("chase 2", E.getflag(f"{OUT}/r3.ss", C["FLAG_HOENN_RAILS_CHASE_2"]))
    t = at("SaffronCity_TrainStation_hns", 138, 21, f"{OUT}/r3.ss", f"{OUT}/r4.ss", "UP", 6, f"{OUT}/rails_s2")
    show("caught", t)
    check("done", E.getflag(f"{OUT}/r4.ss", C["FLAG_HOENN_RAILS_DONE"]))
    bt, still = E.fight(f"{OUT}/r4.ss", f"{OUT}/r5.ss", rounds=30, shots=f"{OUT}/rails_battle")
    show("PORYGON", bt)
    check("PORYGON battle", any("PORYGON" in x for x in bt + t))


def diglett():
    s = base()
    t = talk_to(E, s, "Route11_hns", "Route11_EventScript_Engineer", f"{OUT}/d1.ss", presses=16)
    show("foreman", t)
    check("told", E.getflag(f"{OUT}/d1.ss", C["FLAG_HOENN_DIGLETT_TOLD"]))
    t = talk_to(E, f"{OUT}/d1.ss", "DiglettsCave_Tunnel_hns", "DiglettTunnel", f"{OUT}/d2.ss", presses=14, shots=f"{OUT}/dig_tunnel")
    show("DIGLETT", t)
    check("seen", E.getflag(f"{OUT}/d2.ss", C["FLAG_HOENN_DIGLETT_SEEN"]))
    t = talk_to(E, f"{OUT}/d2.ss", "PewterCity_Museum_1F_hns", "Museum_1F_EventScript_Receptionist", f"{OUT}/d3.ss", presses=5)
    show("museum", t)
    check("map", E.getflag(f"{OUT}/d3.ss", C["FLAG_HOENN_DIGLETT_MAP"]))
    t = talk_to(E, f"{OUT}/d3.ss", "Route11_hns", "Route11_EventScript_Engineer", f"{OUT}/d4.ss", presses=20, shots=f"{OUT}/dig_end")
    show("foreman reroutes", t)
    check("done", E.getflag(f"{OUT}/d4.ss", C["FLAG_HOENN_DIGLETT_DONE"]))
    check("ROCKY HELMET", any("ROCKY HELMET" in x for x in t))


def route12():
    s = base()
    t = talk_to(E, s, "Route12_hns", "Route12_EventScript_NewFisher", f"{OUT}/f1.ss", presses=4, shots=f"{OUT}/r12")
    show("ROUTE 12 fisherman", t)
    check("fisherman reachable", bool(t))


def ship():
    s = E.set_weekday(base(), f"{OUT}/s0.ss", 1)  # MONDAY
    s = E.set_hour(s, f"{OUT}/s0b.ss", 22)
    t = at("MtMoon_Outside_hns", 14, 22, s, f"{OUT}/s1.ss", "LEFT", 8, f"{OUT}/ship_clefairy")
    show("CLEFAIRY", t)
    t = at("MtMoon_Outside_hns", 14, 22, f"{OUT}/s1.ss", f"{OUT}/s2.ss", "DOWN", 6, f"{OUT}/ship_needs")
    show("pile, no stone", t)
    check("told", E.getflag(f"{OUT}/s2.ss", C["FLAG_HOENN_SHIP_TOLD"]))
    check("not done without a stone", not E.getflag(f"{OUT}/s2.ss", C["FLAG_HOENN_SHIP_DONE"]))
    s = E.give_item(f"{OUT}/s2.ss", f"{OUT}/s3.ss", ITEM_MOON_STONE)
    t = at("MtMoon_Outside_hns", 14, 22, s, f"{OUT}/s4.ss", "DOWN", 14, f"{OUT}/ship_done")
    show("pile, stone", t)
    check("done", E.getflag(f"{OUT}/s4.ss", C["FLAG_HOENN_SHIP_DONE"]))
    check("STARDUST", any("STARDUST" in x for x in t))


def win(state, out, rounds=40):
    """E.fight until the battle is over (a team of six can take more than one go)."""
    texts, cur = [], state
    for k in range(12):
        bt, still = E.fight(cur, f"{out}.{k}", rounds=rounds, hp=1, guard=True)
        texts += bt
        print(f"    (fight {k}: still={still}, {len(bt)} texts, last: {bt[-1][:60] if bt else ''})")
        cur = f"{out}.{k}"
        if not still:
            break
    E.run([f"loadstate {cur}", f"savestate {out}"])
    return texts, still


def ready(state, out, swap=False):
    """Heal; with swap, put the base save's MACHAMP (slot 2) in the lead: GORDON's LAPRAS
    absorbs the lead LAPRAS's water moves. Swaps the two 100-byte party structs."""
    s = E.heal(state, out + ".h")
    if not swap:
        return s
    p = E.s("gPlayerParty")
    a, b = E.read_words(s, p, 25), E.read_words(s, p + 100, 25)
    cmds = [f"loadstate {s}"]
    cmds += [f"w32 {p + 4 * i:x} {w}" for i, w in enumerate(b)] + [f"w32 {p + 100 + 4 * i:x} {w}" for i, w in enumerate(a)]
    E.run(cmds + ["wait 2", f"savestate {out}"])
    return out


def saturday(state, out):
    s = E.next_week(state, f"{OUT}/_nw.ss")
    g, m = map_of("Route23_hns")
    s = E.go(s, g, m, 21, 19, f"{OUT}/_nw2.ss")  # a map load runs the weekly reset
    check("weekly reset", not E.getflag(s, C["FLAG_HOENN_WEEKLY_GORDON"]))
    s = E.set_weekday(s, f"{OUT}/_sat.ss", 6)
    return E.set_hour(s, out, 12)


def gordon():
    """Each step starts from its own poked state (the story var and weekday), so one
    long auto-battle doesn't decide the rest; the weekly reset is checked once."""
    V, W = C["VAR_HOENN_STORY_GORDON"], C["FLAG_HOENN_WEEKLY_GORDON"]
    s = E.poke(base(), f"{OUT}/g0.ss", flags_on=[C["FLAG_BADGE16_GET"]])
    s = ready(E.set_battle_style(s, f"{OUT}/g0s.ss"), f"{OUT}/g0m.ss", swap=True)  # SET: no switch prompts
    sat = E.set_weekday(s, f"{OUT}/g0sat.ss", 6)
    t = at("Route23_hns", 19, 22, E.set_weekday(s, f"{OUT}/g0tue.ss", 2), f"{OUT}/g0t.ss", "DOWN", 9)
    show("GORDON on a TUESDAY", t)
    check("met", E.getvar(f"{OUT}/g0t.ss", V) == 1)
    check("SATURDAYS only", any("SATURDAYS, kid" in x for x in t))
    for n in (1, 2, 3):
        st = E.poke(sat, f"{OUT}/g{n}p.ss", flags_off=[W], vars_={V: n})
        t = at("Route23_hns", 19, 22, st, f"{OUT}/g{n}a.ss", "DOWN", 5, f"{OUT}/gordon{n}")
        show(f"GORDON {n}", t)
        bt, still = win(f"{OUT}/g{n}a.ss", f"{OUT}/g{n}b.ss")
        t = E.talk(f"{OUT}/g{n}b.ss", f"{OUT}/g{n}c.ss", presses=6)
        show(f"after {n}", t)
        check(f"won {n}", E.getvar(f"{OUT}/g{n}c.ss", V) == 1 + n)
        check(f"weekly {n}", E.getflag(f"{OUT}/g{n}c.ss", W))
    t = at("Route23_hns", 19, 22, f"{OUT}/g1c.ss", f"{OUT}/g1d.ss", "DOWN", 4)
    check("one battle a week", any("next SATURDAY" in x for x in t))
    s = saturday(f"{OUT}/g3c.ss", f"{OUT}/g3s.ss")
    check("gone after the third", E.getflag(s, C["FLAG_HOENN_HIDE_GORDON_CAMP"]))
    t = talk_to(E, s, "IndigoPlateau_PokemonCenter_hns", "IndigoPlateau_EventScript_Cooltrainer", f"{OUT}/g5.ss", presses=8, shots=f"{OUT}/gordon_indigo")
    show("INDIGO", t)
    check("AGATHA", any("AGATHA" in x for x in t))
    check("heard", E.getvar(f"{OUT}/g5.ss", V) == 5)
    st = E.poke(sat, f"{OUT}/g6p.ss", flags_off=[W], vars_={V: 5})
    t = at("Route23_hns", 19, 22, st, f"{OUT}/g6a.ss", "DOWN", 10, f"{OUT}/gordon_last")
    show("GORDON back", t)
    bt, still = win(f"{OUT}/g6a.ss", f"{OUT}/g6b.ss")
    t = E.talk(f"{OUT}/g6b.ss", f"{OUT}/g6c.ss", presses=10, shots=f"{OUT}/gordon_end")
    show("after the last", t)
    check("TM122", E.has_item(f"{OUT}/g6c.ss", ITEM_TM122))
    check("retired", E.getvar(f"{OUT}/g6c.ss", V) == 6)
    t = talk_to(E, f"{OUT}/g6c.ss", "Route2_House_hns", "GordonHome", f"{OUT}/g7.ss", presses=5, shots=f"{OUT}/gordon_home")
    show("GORDON at home", t)
    check("home", any("road to the LEAGUE" in x for x in t))
    check("home", any("You found the place" in x for x in t))  # his "GORDON:" label is a name card
    t = talk_to(E, ready(f"{OUT}/g7.ss", f"{OUT}/g7r.ss"), "Route2_House_hns", "GordonGranddaughter", f"{OUT}/g8a.ss", presses=5, shots=f"{OUT}/nell")
    show("NELL", t)
    bt, still = win(f"{OUT}/g8a.ss", f"{OUT}/g8b.ss")
    t = E.talk(f"{OUT}/g8b.ss", f"{OUT}/g8c.ss", presses=4)
    show("NELL after", t)
    check("NELL battled", any("NELL" in x for x in bt) and not still)


def nugget():
    s = ready(E.set_battle_style(base(), f"{OUT}/n0s.ss"), f"{OUT}/n0m.ss", swap=True)
    s = E.set_hour(E.set_weekday(s, f"{OUT}/n0w.ss", 6), f"{OUT}/n0.ss", 10)
    g, m = map_of("Route24_hns")
    check("out on SATURDAY", not E.getflag(E.go(s, g, m, 18, 20, f"{OUT}/n0g.ss"), C["FLAG_HOENN_HIDE_NUGGET_FIVE"]))
    t = talk_to(E, s, "Route24_hns", "NuggetRecruiter", f"{OUT}/n1.ss", presses=6, shots=f"{OUT}/nugget_man")
    show("the man, too early", t)
    check("beat all five first", any("Beat all five" in x for x in t))
    # One real battle (the first trainer); the other four are marked beaten, since the
    # auto-battler can stall on a strong team and the battles are ordinary trainer battles.
    t = talk_to(E, ready(f"{OUT}/n1.ss", f"{OUT}/n1r.ss"), "Route24_hns", "HoennSeek_EventScript_Nugget1", f"{OUT}/n1a.ss", presses=4, shots=f"{OUT}/nugget1")
    show("trainer 1", t)
    bt, still = win(f"{OUT}/n1a.ss", f"{OUT}/n1b.ss")
    check("beat trainer 1", not still and E.getflag(f"{OUT}/n1b.ss", TFLAG(C["TRAINER_ROSE_2"])))
    st = E.poke(f"{OUT}/n1b.ss", f"{OUT}/n5b.ss", flags_on=[TFLAG(C[t]) for t in NUGGET_FIVE[1:]])
    E.talk(st, f"{OUT}/n6c.ss", presses=3)
    t = talk_to(E, f"{OUT}/n6c.ss", "Route24_hns", "NuggetRecruiter", f"{OUT}/n7.ss", presses=8, shots=f"{OUT}/nugget_prize")
    show("the man", t)
    check("NUGGET", E.getflag(f"{OUT}/n7.ss", C["FLAG_HOENN_WEEKLY_NUGGET_PRIZE"]) and E.getflag(f"{OUT}/n7.ss", C["FLAG_HOENN_NUGGET_WON"]))
    s = saturday(f"{OUT}/n7.ss", f"{OUT}/n8.ss")
    s = E.go(s, g, m, 18, 20, f"{OUT}/n9.ss")
    check("prize again next week", not E.getflag(s, C["FLAG_HOENN_WEEKLY_NUGGET_PRIZE"]))
    check("back for a rematch", not any(E.getflag(s, TFLAG(C[t])) for t in NUGGET_FIVE))
    s = E.set_hour(f"{OUT}/n9.ss", f"{OUT}/n11.ss", 18)
    check("gone in the evening", E.getflag(E.go(s, g, m, 18, 20, f"{OUT}/n12.ss"), C["FLAG_HOENN_HIDE_NUGGET_FIVE"]))


which = sys.argv[1] if len(sys.argv) > 1 else "all"
for name, fn in (("lost", lost), ("rails", rails), ("diglett", diglett), ("route12", route12), ("ship", ship), ("gordon", gordon), ("nugget", nugget)):
    if which in (name, "all"):
        fn()
print("FAILURES:", FAIL or "none")
