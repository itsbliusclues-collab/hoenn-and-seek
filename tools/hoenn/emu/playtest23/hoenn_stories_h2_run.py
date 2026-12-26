"""2.3 stories, Hoenn line H-2: PETALBURG, RUSTBORO, ROUTE 116 and VERDANTURF.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h2_run.py [breeder|courier|school|ring|all]
H27: RANDALL (after NORMAN) asks -> NORMAN with a lead below max friendship -> at max -> RANDALL's shop.
H30: the courier asks -> the ZIGZAGOON's box in the west grass (nothing before he asks) -> 2 STAR PIECES, SCOPE LENS
     (its scene from every side: courier_zigzagoon_run.py).
H31: the class only on TUESDAY mornings (ROXANNE's GYM object hidden meanwhile) -> a lead that isn't
     weak to ROCK/GROUND is turned away -> a weak lead battles the student -> EXPERT BELT.
H32: the boyfriend asks -> two rocks of gravel, the third blocked by the WHISMUR -> the ring -> RARE CANDY.
Screenshots + log in ~/emu/h2/."""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from mon import read_mon, set_friendship, OFF
from hoenn_items import item_ids

OUT = "h2"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_BREEDER_TOLD", "FLAG_HOENN_BREEDER_NORMAN_NEED", "FLAG_HOENN_BREEDER_BLESSED",
            "FLAG_HOENN_HIDE_RANDALL_GYM", "FLAG_HOENN_HIDE_RANDALL_SHOP",
            "FLAG_HOENN_COURIER_TOLD", "FLAG_HOENN_COURIER_PACKAGE", "FLAG_HOENN_COURIER_DONE", "FLAG_HOENN_HIDE_COURIER",
            "FLAG_HOENN_HIDE_CLASS", "FLAG_HOENN_CLASS_TOLD", "FLAG_HOENN_CLASS_DONE", "FLAG_HOENN_WEEKEND_GYM_ROXANNE",
            "FLAG_HOENN_RING_TOLD", "FLAG_HOENN_RING_FOUND", "FLAG_HOENN_RING_DONE",
            "FLAG_HOENN_HIDE_RING_ROCK_1", "FLAG_HOENN_HIDE_RING_ROCK_2", "FLAG_HOENN_HIDE_RING_ROCK_3", "FLAG_HOENN_HIDE_RING_WHISMUR",
            "FLAG_HOENN_STAMP_GYM_1", "FLAG_HOENN_STAMP_GYM_5", "FLAG_RUSTURF_TUNNEL_OPENED",
            "FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDAS_BOYFRIEND", "FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDA",
            "HOENN_TRAINER_FLAGS_START", "HOENN_TRAINERS_START", "TRAINER_RANDALL", "SPECIES_MACHAMP")
C.update(item_ids("ITEM_STAR_PIECE", "ITEM_SCOPE_LENS", "ITEM_EXPERT_BELT", "ITEM_RARE_CANDY"))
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


def set_species(state_in, state_out, slot, species):
    """Rewrite a party Pokémon's species (substruct 0) and its checksum, like mon.set_friendship."""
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


def idle(state):
    a = E.s("sGlobalScriptContextStatus")
    w = E.read_words(state, a & ~3, 1)[0]
    sh = (a & 3) * 8
    return ((w >> sh) & 0xFF, (w >> (sh + 8)) & 0xFF) == (2, 0)


def settle(state, tries=8):
    """Press B until the talk is over (or give up), so the next step starts clean."""
    for i in range(tries):
        if idle(state):
            return state
        out = state.replace(".ss", f"_s{i}.ss")
        E.talk(state, out, keys=["B"] * 3)
        state = out
    return state


def breeder():
    s = E.poke(E.set_weekday(base(), f"{OUT}/b0w.ss", "WED"), f"{OUT}/b0.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_5"], C["HOENN_TRAINER_FLAGS_START"] + C["TRAINER_RANDALL"] - C["HOENN_TRAINERS_START"]])
    g, m = map_of("PetalburgCity_Gym")
    t = talk_to(E, s, "PetalburgCity_Gym", "PetalburgCity_Gym_EventScript_Randall", f"{OUT}/b1.ss", presses=14, shots=f"{OUT}/randall")
    show("RANDALL confides", t)
    check("told", E.getflag(f"{OUT}/b1.ss", C["FLAG_HOENN_BREEDER_TOLD"]))
    lead = set_friendship(E, settle(f"{OUT}/b1.ss"), f"{OUT}/b1f.ss", 0, 120)
    t = talk_to(E, lead, "PetalburgCity_Gym", "PetalburgCity_Gym_EventScript_Norman", f"{OUT}/b2.ss", presses=5, shots=f"{OUT}/norman_no")
    show("NORMAN, friendship 120", t)
    check("not yet", E.getflag(f"{OUT}/b2.ss", C["FLAG_HOENN_BREEDER_NORMAN_NEED"]) and not E.getflag(f"{OUT}/b2.ss", C["FLAG_HOENN_BREEDER_BLESSED"]))
    full = set_friendship(E, settle(f"{OUT}/b2.ss"), f"{OUT}/b2f.ss", 0, 255)
    t = talk_to(E, full, "PetalburgCity_Gym", "PetalburgCity_Gym_EventScript_Norman", f"{OUT}/b3.ss", presses=7, shots=f"{OUT}/norman_yes")
    show("NORMAN, max friendship", t)
    check("blessed", E.getflag(f"{OUT}/b3.ss", C["FLAG_HOENN_BREEDER_BLESSED"]))
    check("talk ends, no battle", idle(settle(f"{OUT}/b3.ss")) and not E.where(settle(f"{OUT}/b3.ss"))[3])
    st = E.go(settle(f"{OUT}/b3.ss"), *map_of("PetalburgCity_House1"), 7, 5, f"{OUT}/b4.ss")
    check("RANDALL in his shop, not the GYM", not E.getflag(st, C["FLAG_HOENN_HIDE_RANDALL_SHOP"]) and E.getflag(st, C["FLAG_HOENN_HIDE_RANDALL_GYM"]))
    t = E.talk(st, f"{OUT}/b5.ss", face="RIGHT", presses=5, shots=f"{OUT}/shop")
    show("the shop", t)
    check("shop opens", any("breeder" in x for x in t))


def courier():
    s = base()
    g, m = map_of("Route116")
    st = E.go(s, g, m, 8, 15, f"{OUT}/c0.ss")
    E.talk(st, f"{OUT}/c0b.ss", face="UP", presses=3)
    check("the package does nothing before he asks", not E.getflag(f"{OUT}/c0b.ss", C["FLAG_HOENN_COURIER_PACKAGE"]))
    st = E.go(s, g, m, 44, 12, f"{OUT}/c1g.ss")
    t = E.talk(st, f"{OUT}/c1.ss", face="UP", presses=12, shots=f"{OUT}/courier")
    show("the courier", t)
    check("told", E.getflag(f"{OUT}/c1.ss", C["FLAG_HOENN_COURIER_TOLD"]))
    st = E.go(f"{OUT}/c1.ss", g, m, 8, 15, f"{OUT}/c2g.ss")
    t = E.talk(st, f"{OUT}/c2.ss", face="UP", presses=9, shots=f"{OUT}/package")
    show("the package", t)
    check("package found", E.getflag(f"{OUT}/c2.ss", C["FLAG_HOENN_COURIER_PACKAGE"]))
    st = E.go(f"{OUT}/c2.ss", g, m, 44, 12, f"{OUT}/c3g.ss")
    t = E.talk(st, f"{OUT}/c3.ss", face="UP", presses=14, shots=f"{OUT}/courier_done")
    show("handed back", t)
    check("STAR PIECES, SCOPE LENS, done", E.has_item(f"{OUT}/c3.ss", C["ITEM_STAR_PIECE"]) and E.has_item(f"{OUT}/c3.ss", C["ITEM_SCOPE_LENS"])
          and E.getflag(f"{OUT}/c3.ss", C["FLAG_HOENN_COURIER_DONE"]) and E.getflag(f"{OUT}/c3.ss", C["FLAG_HOENN_HIDE_COURIER"]))


def school():
    g, m = map_of("RustboroCity_PokemonSchool")
    s = E.poke(base(8), f"{OUT}/k0.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_1"]])
    wed = E.go(E.set_weekday(s, f"{OUT}/k0w.ss", "WED"), g, m, 7, 3, f"{OUT}/k0wg.ss")
    check("no class on WEDNESDAY", E.getflag(wed, C["FLAG_HOENN_HIDE_CLASS"]))
    tue = E.set_weekday(s, f"{OUT}/k1t.ss", "TUE")
    noon = E.go(E.set_hour(tue, f"{OUT}/k1n.ss", 12), g, m, 7, 3, f"{OUT}/k1ng.ss")
    check("no class on a TUESDAY afternoon", E.getflag(noon, C["FLAG_HOENN_HIDE_CLASS"]))
    st = E.go(tue, g, m, 7, 3, f"{OUT}/k1g.ss")
    check("class on a TUESDAY morning, ROXANNE out of her GYM",
          not E.getflag(st, C["FLAG_HOENN_HIDE_CLASS"]) and E.getflag(st, C["FLAG_HOENN_WEEKEND_GYM_ROXANNE"]))
    E.run([f"loadstate {st}", "wait 30", f"shot {OUT}/class.png"])
    # a MACHAMP lead isn't weak to ROCK or GROUND
    champ = set_species(st, f"{OUT}/k1m.ss", 0, C["SPECIES_MACHAMP"])
    t = E.talk(champ, f"{OUT}/k2.ss", face="LEFT", presses=12, shots=f"{OUT}/roxanne_lead")
    show("ROXANNE, MACHAMP lead", t)
    check("told, sent to change lead", E.getflag(f"{OUT}/k2.ss", C["FLAG_HOENN_CLASS_TOLD"]) and any("front" in x for x in t))
    st2 = E.go(f"{OUT}/k2.ss", g, m, 5, 7, f"{OUT}/k3g.ss")
    t = E.talk(st2, f"{OUT}/k3.ss", face="UP", presses=4)
    show("student, MACHAMP lead", t)
    check("student turns it away", any("no test" in x for x in t) and not E.getflag(f"{OUT}/k3.ss", C["FLAG_HOENN_CLASS_DONE"]))
    # LAPRAS (WATER/ICE) is weak to ROCK
    st3 = E.go(E.poke(tue, f"{OUT}/k4p.ss", flags_on=[C["FLAG_HOENN_CLASS_TOLD"]]), g, m, 5, 7, f"{OUT}/k4g.ss")
    t = E.talk(st3, f"{OUT}/k4.ss", face="UP", presses=4, shots=f"{OUT}/student")
    show("student, LAPRAS lead", t)
    t, inb = E.fight(f"{OUT}/k4.ss", f"{OUT}/k5.ss", rounds=60, shots=f"{OUT}/class_battle", guard=True)
    t = E.talk(f"{OUT}/k5.ss", f"{OUT}/k6.ss", presses=24, shots=f"{OUT}/class_after")
    show("after the battle", t)
    check("EXPERT BELT, done", E.has_item(f"{OUT}/k6.ss", C["ITEM_EXPERT_BELT"]) and E.getflag(f"{OUT}/k6.ss", C["FLAG_HOENN_CLASS_DONE"]))
    # walk (no warp: a map load hides the class once it's done) up beside him
    E.run([f"loadstate {settle(f'{OUT}/k6.ss')}", "press UP 16", "wait 30", "press RIGHT 3", "wait 20", f"savestate {OUT}/k6g.ss"])
    t = E.talk(f"{OUT}/k6g.ss", f"{OUT}/k6r.ss", presses=3)
    show("student again", t)
    check("no second battle", any("long list" in x for x in t) and not E.where(f"{OUT}/k6r.ss")[3])
    st4 = E.go(E.set_weekday(settle(f"{OUT}/k6.ss"), f"{OUT}/k7w.ss", "TUE"), g, m, 7, 3, f"{OUT}/k7.ss")
    check("no class once done", E.getflag(st4, C["FLAG_HOENN_HIDE_CLASS"]))


def ring():
    s = E.poke(base(), f"{OUT}/r0.ss", flags_on=[C["FLAG_RUSTURF_TUNNEL_OPENED"]],
               flags_off=[C["FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDAS_BOYFRIEND"], C["FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDA"]])
    tg, tm = map_of("RusturfTunnel")
    st = E.go(s, tg, tm, 21, 16, f"{OUT}/r0g.ss")
    check("no rocks before he asks", E.getflag(st, C["FLAG_HOENN_HIDE_RING_ROCK_1"]) and E.getflag(st, C["FLAG_HOENN_HIDE_RING_WHISMUR"]))
    t = talk_to(E, s, "VerdanturfTown_WandasHouse", "HoennSeek_EventScript_WandasBoyfriend", f"{OUT}/r1.ss", presses=16, shots=f"{OUT}/bf_ask")
    show("the boyfriend", t)
    check("told", E.getflag(f"{OUT}/r1.ss", C["FLAG_HOENN_RING_TOLD"]))
    st = E.go(f"{OUT}/r1.ss", tg, tm, 21, 16, f"{OUT}/r2g.ss")
    check("rocks and WHISMUR out", not E.getflag(st, C["FLAG_HOENN_HIDE_RING_ROCK_1"]) and not E.getflag(st, C["FLAG_HOENN_HIDE_RING_WHISMUR"]))
    E.run([f"loadstate {st}", "wait 30", f"shot {OUT}/rocks.png"])
    t = E.talk(st, f"{OUT}/r2.ss", face="LEFT", presses=8, shots=f"{OUT}/rock1")
    show("rock 1", t)
    check("rock 1: gravel", E.getflag(f"{OUT}/r2.ss", C["FLAG_HOENN_HIDE_RING_ROCK_1"]) and not E.getflag(f"{OUT}/r2.ss", C["FLAG_HOENN_RING_FOUND"]))
    st = E.go(f"{OUT}/r2.ss", tg, tm, 28, 13, f"{OUT}/r3g.ss")
    t = E.talk(st, f"{OUT}/r3.ss", face="LEFT", presses=3, shots=f"{OUT}/napping")
    show("rock 3 with the WHISMUR", t)
    check("rock 3 blocked by the WHISMUR", any("WHISMUR" in x for x in t) and not E.getflag(f"{OUT}/r3.ss", C["FLAG_HOENN_HIDE_RING_ROCK_3"]))
    st = E.go(f"{OUT}/r3.ss", tg, tm, 28, 14, f"{OUT}/r4g.ss")
    t = E.talk(st, f"{OUT}/r4.ss", face="LEFT", keys=["A"] * 3 + ["B"] * 5, wait=60, shots=f"{OUT}/whismur")  # it walks 17 tiles off screen
    show("the WHISMUR", t)
    check("WHISMUR wandered off", E.getflag(f"{OUT}/r4.ss", C["FLAG_HOENN_HIDE_RING_WHISMUR"]))
    st = E.go(f"{OUT}/r4.ss", tg, tm, 28, 13, f"{OUT}/r5g.ss")
    t = E.talk(st, f"{OUT}/r5.ss", face="LEFT", presses=8, shots=f"{OUT}/rock3")
    show("rock 3", t)
    check("the ring", E.getflag(f"{OUT}/r5.ss", C["FLAG_HOENN_RING_FOUND"]))
    t = talk_to(E, f"{OUT}/r5.ss", "VerdanturfTown_WandasHouse", "HoennSeek_EventScript_WandasBoyfriend", f"{OUT}/r6.ss", presses=12, shots=f"{OUT}/bf_done")
    show("the ring back", t)
    check("RARE CANDY, done", E.getflag(f"{OUT}/r6.ss", C["FLAG_HOENN_RING_DONE"]) and E.has_item(f"{OUT}/r6.ss", C["ITEM_RARE_CANDY"]))
    st = E.go(f"{OUT}/r6.ss", tg, tm, 21, 16, f"{OUT}/r7.ss")
    check("rocks gone once done", E.getflag(st, C["FLAG_HOENN_HIDE_RING_ROCK_2"]) and E.getflag(st, C["FLAG_HOENN_HIDE_RING_WHISMUR"]))


which = sys.argv[1] if len(sys.argv) > 1 else "all"
for name, fn in (("breeder", breeder), ("courier", courier), ("school", school), ("ring", ring)):
    if which in (name, "all"):
        fn()
print("FAILURES:", FAIL or "none")
