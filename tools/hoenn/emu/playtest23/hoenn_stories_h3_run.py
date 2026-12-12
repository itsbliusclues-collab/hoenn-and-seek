"""2.3 stories, Hoenn line H-3: DEWFORD, GRANITE CAVE, ROUTES 108 and 109.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h3_run.py [cave|surf|drink|all]
H33: the tour kid asks -> the tourist on B1F (only once asked; dark without FLASH) -> EVERSTONE.
H34: BRAWLY at his weekend spot asks -> the student off ROUTE 108 (weekends only) -> MUSCLE BAND.
H36: the SEASHORE HOUSE owner asks -> ORAN, PECHA, SITRUS -> three taster battles -> TM116 + 6 SODA POP.
Screenshots + log in ~/emu/h3/."""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from mon import read_mon, set_friendship, OFF
from hoenn_items import item_ids

OUT = "h3"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_CAVE_TOLD", "FLAG_HOENN_CAVE_FOUND", "FLAG_HOENN_CAVE_DONE", "FLAG_HOENN_HIDE_TOURIST",
            "FLAG_HOENN_SURF_TOLD", "FLAG_HOENN_SURF_RESCUED", "FLAG_HOENN_SURF_DONE", "FLAG_HOENN_HIDE_SURF_STUDENT",
            "FLAG_HOENN_DRINK_TOLD", "FLAG_HOENN_DRINK_MADE", "FLAG_HOENN_DRINK_DONE", "FLAG_DEFEATED_SEASHORE_HOUSE",
            "FLAG_HOENN_STAMP_GYM_2", "FLAG_HOENN_WEEKEND_SPOT_BRAWLY", "FLAG_SYS_USE_FLASH")
C.update(item_ids("ITEM_EVERSTONE", "ITEM_MUSCLE_BAND", "ITEM_TM116", "ITEM_SODA_POP",
                  "ITEM_ORAN_BERRY", "ITEM_PECHA_BERRY", "ITEM_SITRUS_BERRY"))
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




def cave():
    s = base()
    dg, dm = map_of("DewfordTown")
    cg, cm = map_of("GraniteCave_B1F")
    st = E.go(s, cg, cm, 14, 21, f"{OUT}/a0.ss")
    check("no tourist before the kid asks", E.getflag(st, C["FLAG_HOENN_HIDE_TOURIST"]))
    st = E.go(s, dg, dm, 8, 3, f"{OUT}/a1g.ss")
    t = E.talk(st, f"{OUT}/a1.ss", face="UP", presses=8, shots=f"{OUT}/kid_ask")
    show("the tour kid", t)
    check("told", E.getflag(f"{OUT}/a1.ss", C["FLAG_HOENN_CAVE_TOLD"]))
    dark = E.poke(settle(f"{OUT}/a1.ss"), f"{OUT}/a2p.ss", flags_off=[C["FLAG_SYS_USE_FLASH"]])
    st = E.go(dark, cg, cm, 14, 21, f"{OUT}/a2g.ss")
    check("tourist out once told", not E.getflag(st, C["FLAG_HOENN_HIDE_TOURIST"]))
    t = E.talk(st, f"{OUT}/a2.ss", face="DOWN", presses=4)
    show("tourist without FLASH", t)
    check("dark: not found yet", not E.getflag(f"{OUT}/a2.ss", C["FLAG_HOENN_CAVE_FOUND"]))
    lit = E.poke(settle(f"{OUT}/a2.ss"), f"{OUT}/a3p.ss", flags_on=[C["FLAG_SYS_USE_FLASH"]])
    t = E.talk(lit, f"{OUT}/a3.ss", face="DOWN", presses=8, shots=f"{OUT}/tourist")
    show("tourist with FLASH", t)
    check("found, tourist gone", E.getflag(f"{OUT}/a3.ss", C["FLAG_HOENN_CAVE_FOUND"]) and E.getflag(f"{OUT}/a3.ss", C["FLAG_HOENN_HIDE_TOURIST"]))
    st = E.go(settle(f"{OUT}/a3.ss"), dg, dm, 8, 3, f"{OUT}/a4g.ss")
    t = E.talk(st, f"{OUT}/a4.ss", face="UP", presses=8, shots=f"{OUT}/kid_done")
    show("the kid, thanks", t)
    check("EVERSTONE, done", E.has_item(f"{OUT}/a4.ss", C["ITEM_EVERSTONE"]) and E.getflag(f"{OUT}/a4.ss", C["FLAG_HOENN_CAVE_DONE"]))
    t = E.talk(settle(f"{OUT}/a4.ss"), f"{OUT}/a5.ss", face="UP", presses=3)
    check("retalk: done line, talk ends", idle(settle(f"{OUT}/a5.ss")) and E.getflag(f"{OUT}/a5.ss", C["FLAG_HOENN_CAVE_DONE"]))


def surf():
    s = E.poke(base(), f"{OUT}/s0.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_2"]])
    bg, bm = map_of("Route109")
    sg, sm = map_of("Route108")
    sat = E.set_weekday(s, f"{OUT}/s0w.ss", "SAT")
    st = E.go(sat, bg, bm, 10, 11, f"{OUT}/s1g.ss")
    check("BRAWLY at his spot on SATURDAY", not E.getflag(st, C["FLAG_HOENN_WEEKEND_SPOT_BRAWLY"]))
    t = E.talk(st, f"{OUT}/s1.ss", face="UP", presses=10, shots=f"{OUT}/brawly_ask")
    show("BRAWLY asks", t)
    check("told", E.getflag(f"{OUT}/s1.ss", C["FLAG_HOENN_SURF_TOLD"]))
    st = E.go(settle(f"{OUT}/s1.ss"), sg, sm, 47, 10, f"{OUT}/s2g.ss")
    check("student out on ROUTE 108", not E.getflag(st, C["FLAG_HOENN_HIDE_SURF_STUDENT"]))
    E.run([f"loadstate {st}", "wait 30", f"shot {OUT}/student.png"])
    t = E.talk(st, f"{OUT}/s2.ss", face="UP", presses=6, shots=f"{OUT}/student_tow")
    show("the student", t)
    check("rescued", E.getflag(f"{OUT}/s2.ss", C["FLAG_HOENN_SURF_RESCUED"]))
    wed = E.go(E.set_weekday(f"{OUT}/s1.ss", f"{OUT}/s3w.ss", "WED"), sg, sm, 47, 10, f"{OUT}/s3g.ss")
    check("no student on a weekday", E.getflag(wed, C["FLAG_HOENN_HIDE_SURF_STUDENT"]))
    st = E.go(settle(f"{OUT}/s2.ss"), bg, bm, 10, 11, f"{OUT}/s4g.ss")
    t = E.talk(st, f"{OUT}/s4.ss", face="UP", presses=8, shots=f"{OUT}/brawly_done")
    show("BRAWLY, thanks", t)
    check("MUSCLE BAND, done", E.has_item(f"{OUT}/s4.ss", C["ITEM_MUSCLE_BAND"]) and E.getflag(f"{OUT}/s4.ss", C["FLAG_HOENN_SURF_DONE"]))
    t = E.talk(settle(f"{OUT}/s4.ss"), f"{OUT}/s5.ss", face="UP", presses=8)
    show("BRAWLY again", t)
    check("retalk: his usual weekend line, no battle", idle(settle(f"{OUT}/s5.ss")) and not E.where(settle(f"{OUT}/s5.ss"))[3])


def drink():
    s = base()
    g, m = map_of("Route109_SeashoreHouse")
    st = E.go(s, g, m, 6, 3, f"{OUT}/d0g.ss")
    t = E.talk(st, f"{OUT}/d1.ss", face="UP", presses=8, shots=f"{OUT}/owner_ask")
    show("the owner asks", t)
    check("told", E.getflag(f"{OUT}/d1.ss", C["FLAG_HOENN_DRINK_TOLD"]))
    t = E.talk(settle(f"{OUT}/d1.ss"), f"{OUT}/d2.ss", face="UP", presses=4)
    show("no berries", t)
    check("still needs berries", not E.getflag(f"{OUT}/d2.ss", C["FLAG_HOENN_DRINK_MADE"]))
    st = settle(f"{OUT}/d2.ss")
    for i, b in enumerate(("ITEM_ORAN_BERRY", "ITEM_PECHA_BERRY", "ITEM_SITRUS_BERRY")):
        st = E.give_item(st, f"{OUT}/db{i}.ss", C[b], 1, pocket=4)
    t = E.talk(st, f"{OUT}/d3.ss", face="UP", presses=8, shots=f"{OUT}/owner_mix")
    show("the drink", t)
    check("made, berries used", E.getflag(f"{OUT}/d3.ss", C["FLAG_HOENN_DRINK_MADE"]) and not E.has_item(f"{OUT}/d3.ss", C["ITEM_SITRUS_BERRY"]))
    # the three battles run back to back: B through each intro, then auto-win (foes at 1 HP)
    st, k, seen = f"{OUT}/d3.ss", 0, []
    while E.where(st)[3] and k < 6:
        E.run([f"loadstate {st}"] + ["press B 4", "wait 30"] * 25 + [f"savestate {OUT}/d4b_{k}.ss"])
        t, inb = E.fight(f"{OUT}/d4b_{k}.ss", f"{OUT}/d4_{k}.ss", rounds=80, shots=f"{OUT}/taster{k}", every=20, guard=True, hp=1)
        seen += [x for x in t if "sent out" in x]
        st, k = f"{OUT}/d4_{k}.ss", k + 1
    show("the tasters' battles", seen)
    check("all three tasters battled", all(any(n in x for x in seen) for n in ("DWAYNE", "JOHANNA", "SIMON")))
    t = E.talk(st, f"{OUT}/d5.ss", presses=10, shots=f"{OUT}/owner_won")
    show("after the tasters", t)
    st = f"{OUT}/d5.ss"
    st = settle(st, tries=12)
    check("TM116, SODA POP, done", E.has_item(st, C["ITEM_TM116"]) and E.has_item(st, C["ITEM_SODA_POP"])
          and E.getflag(st, C["FLAG_HOENN_DRINK_DONE"]) and E.getflag(st, C["FLAG_DEFEATED_SEASHORE_HOUSE"]))
    st = E.go(st, g, m, 6, 3, f"{OUT}/d6g.ss")
    t = E.talk(st, f"{OUT}/d6.ss", face="UP", presses=6, shots=f"{OUT}/owner_again")
    show("owner again", t)
    check("owner gives his soda pop line", any("SODA POP" in x or "soda" in x.lower() for x in t))
    check("retalk: no battle", not E.where(settle(f"{OUT}/d6.ss"))[3])


which = sys.argv[1] if len(sys.argv) > 1 else "all"
for name, fn in (("cave", cave), ("surf", surf), ("drink", drink)):
    if which in (name, "all"):
        fn()
print("FAILURES:", FAIL or "none")
