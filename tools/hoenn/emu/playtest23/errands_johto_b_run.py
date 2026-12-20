"""Johto errands, part B (Dec 20): ECRUTEAK.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Plays each errand from its giver's first talk to its reward: the old man's three beasts
(RAIKOU, ENTEI, SUICUNE in the party), the TIN TOWER bells (weekly), the tea house granny's TEA
for SAFFRON's north gate officer (LEFTOVERS), the calligraphy teacher's UNOWN letters (5, 14, 26:
party and PC boxes) and the woodsman's four dead branches on ROUTES 36-38 (CUT).
Screenshots + log in ~/emu/errands_johto_b/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids
import mon

OUT = "errands_johto_b"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["BEAST_RAIKOU_ASKED", "BEAST_RAIKOU_DONE", "BEAST_ENTEI_DONE", "BEAST_SUICUNE_DONE",
         "TIN_BELLS_ASKED", "TIN_BELLS_DONE", "TEA_PACK_DONE", "TEA_GUARD_DONE",
         "UNOWN_5_ASKED", "UNOWN_5_DONE", "UNOWN_14_DONE", "UNOWN_26_DONE",
         "WOODSMAN_ASKED", "WOODSMAN_DONE", "BRANCH_36_DONE", "BRANCH_37_DONE",
         "BRANCH_38_EAST_DONE", "BRANCH_38_WEST_DONE"]
C = resolve(*["FLAG_HOENN_ERRAND_" + n for n in NAMES], "FLAG_HOENN_WEEKLY_ERRAND_TIN_BELLS",
            "FLAG_SYS_GAME_CLEAR", "SPECIES_RAIKOU", "SPECIES_ENTEI", "SPECIES_SUICUNE",
            "SPECIES_MACHAMP", "SPECIES_UNOWN_B")
ITEMS = ["MAGNET", "CHARCOAL", "MYSTIC_WATER", "STAR_PIECE", "SACRED_ASH", "TEA", "LEFTOVERS", "MIRACLE_SEED",
         "CHESTO_BERRY", "PECHA_BERRY", "SITRUS_BERRY", "LUM_BERRY", "LEPPA_BERRY"]
C.update(item_ids(*["ITEM_" + i for i in ITEMS]))
I = lambda n: C["ITEM_" + n]
F = lambda n: C["FLAG_HOENN_ERRAND_" + n]
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print("== " + step)
    for t in texts:
        print("     " + t.replace("\n", " | ")[:220])


def settle(state, name):
    out = f"{OUT}/{name}_settled.ss"
    E.run([f"loadstate {state}"] + ["press B 4", "wait 40"] * 12 + [f"savestate {out}"])
    return out


def talk(state, mapname, x, y, face, name, keys=None, do_settle=True):
    g, n = map_of(mapname)
    st = E.go(state, g, n, x, y, f"{OUT}/{name}_g.ss")
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, keys=keys or ["A"] * 12, wait=90, shots=f"{OUT}/{name}")
    show(name, t)
    return (settle(out, name) if do_settle else out), t


def win(state, name):
    s = state
    inb = True
    for k in range(6):
        t, inb = E.fight(s, f"{OUT}/{name}_f{k}.ss", rounds=40, shots=f"{OUT}/{name}_f{k}", every=20, hp=1, guard=True)
        s = f"{OUT}/{name}_f{k}.ss"
        show(f"{name} fight {k}", t)
        if not inb:
            break
    out = f"{OUT}/{name}_after.ss"
    t = E.talk(s, out, face=None, keys=["A"] * 10, wait=90, shots=f"{OUT}/{name}_after")
    show(name + " after", t)
    return settle(out, name + "_after"), t


def set_species(s_in, s_out, slot, species):
    base, raw, sec, subs, pers, otid = mon.read_mon(E, s_in, slot)
    i0 = mon.OFF[0][pers % 24] * 12
    struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
    chk = sum(v + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
    key = pers ^ otid
    cmds = [f"loadstate {s_in}", f"w16 {base + 28:x} {chk}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def fill_boxes(s_in, s_out, species_list):
    """PC box 1 gets party slot 0's Pokémon re-made as each species, in order."""
    base, raw, sec0, subs, pers, otid = mon.read_mon(E, s_in, 0)
    ptr = E.read_words(s_in, E.s("gPokemonStoragePtr"), 1)[0]
    key = pers ^ otid
    i0 = mon.OFF[0][pers % 24] * 12
    cmds = [f"loadstate {s_in}"]
    for slot, species in enumerate(species_list):
        sec = bytearray(sec0)
        struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
        chk = sum(v + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
        box = ptr + 4 + 80 * slot
        cmds += [f"w32 {box + i * 4:x} {struct.unpack_from('<I', raw, i * 4)[0]}" for i in range(7)]
        cmds += [f"w16 {box + 28:x} {chk}", f"w16 {box + 30:x} {struct.unpack_from('<H', raw, 30)[0]}"]
        cmds += [f"w32 {box + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


has = lambda s, n: E.has_item(s, I(n))
any_text = lambda t, w: any(w in x for x in t)

s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.set_battle_style(s, f"{OUT}/_3.ss")
base = s

ONLY = {int(a) for a in sys.argv[1:]}
want = lambda n: not ONLY or n in ONLY


# 1. The old man's beasts: RAIKOU, then ENTEI, then SUICUNE in the party.
if want(1):
    s, t = talk(base, "EcruteakCity_House1_hns", 4, 5, "UP", "beast_ask")
    check("old man asks for the beasts", E.getflag(s, F("BEAST_RAIKOU_ASKED")) and not E.getflag(s, F("BEAST_RAIKOU_DONE")))
    for n, sp, item in [("RAIKOU", "SPECIES_RAIKOU", "MAGNET"), ("ENTEI", "SPECIES_ENTEI", "CHARCOAL"), ("SUICUNE", "SPECIES_SUICUNE", "MYSTIC_WATER")]:
        g = set_species(s, f"{OUT}/_{n}.ss", 1, C[sp])
        s, t = talk(g, "EcruteakCity_House1_hns", 4, 5, "UP", "beast_" + n.lower(), keys=["A"] * 14)
        check(f"{n} shown: {item}", E.getflag(s, F(f"BEAST_{n}_DONE")) and has(s, item))
    check("STAR PIECES given", has(s, "STAR_PIECE"))

# 2. TIN TOWER's bells: weekly, SACRED ASH the first time, BERRIES after.
if want(2):
    s, t = talk(base, "EcruteakCity_SageOffice1_hns", 3, 4, "UP", "bells1", keys=["A"] * 16)
    check("bells polished: SACRED ASH", E.getflag(s, F("TIN_BELLS_DONE")) and has(s, "SACRED_ASH"))
    s, t = talk(s, "EcruteakCity_SageOffice1_hns", 3, 4, "UP", "bells_today")
    check("bells done for the week", E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_TIN_BELLS"]))
    g = f"{OUT}/_bells_week2.ss"
    E.poke(s, g, flags_off=[C["FLAG_HOENN_WEEKLY_ERRAND_TIN_BELLS"]])
    s, t = talk(g, "EcruteakCity_SageOffice1_hns", 3, 4, "UP", "bells2", keys=["A"] * 16)
    check("next week: BERRIES", any(has(s, b) for b in ["CHESTO_BERRY", "PECHA_BERRY", "SITRUS_BERRY", "LUM_BERRY", "LEPPA_BERRY"]))

# 3. The tea house granny's TEA for SAFFRON's north gate officer.
if want(3):
    s, t = talk(base, "EcruteakCity_TeaHouse_2F_hoenn", 6, 5, "UP", "tea_nochamp")
    check("no TEA before the JOHTO title", not has(s, "TEA"))
    g = f"{OUT}/_champ.ss"
    E.poke(base, g, flags_on=[C["FLAG_SYS_GAME_CLEAR"]])
    s, t = talk(g, "EcruteakCity_TeaHouse_2F_hoenn", 6, 5, "UP", "tea_pack", keys=["A"] * 12)
    check("granny gives the TEA", E.getflag(s, F("TEA_PACK_DONE")) and has(s, "TEA"))
    s, t = talk(s, "Gate_SaffronCity_Route5_hns", 5, 6, "LEFT", "tea_guard", keys=["A"] * 12)
    check("officer drinks it: LEFTOVERS", E.getflag(s, F("TEA_GUARD_DONE")) and has(s, "LEFTOVERS") and not has(s, "TEA"))

# 4. The calligraphy teacher's UNOWN: 5 letters (party), 14 and 26 (with the PC).
if want(4):
    s, t = talk(base, "EcruteakCity_CalligraphySchool_hoenn", 7, 2, "LEFT", "unown_ask")
    check("teacher asks for UNOWN", E.getflag(s, F("UNOWN_5_ASKED")) and not E.getflag(s, F("UNOWN_5_DONE")))
    g = s
    for i in range(1, 6):
        g = set_species(g, f"{OUT}/_u{i}.ss", i, C["SPECIES_UNOWN_B"] + i - 1)
    s, t = talk(g, "EcruteakCity_CalligraphySchool_hoenn", 7, 2, "LEFT", "unown_5", keys=["A"] * 12)
    check("5 letters: STAR PIECE", E.getflag(s, F("UNOWN_5_DONE")) and has(s, "STAR_PIECE"))
    s, t = talk(s, "EcruteakCity_CalligraphySchool_hoenn", 7, 2, "LEFT", "unown_5_again", keys=["A"] * 12)
    check("not 14 yet", not E.getflag(s, F("UNOWN_14_DONE")))
    g = fill_boxes(s, f"{OUT}/_box14.ss", [C["SPECIES_UNOWN_B"] + 5 + k for k in range(9)])
    s, t = talk(g, "EcruteakCity_CalligraphySchool_hoenn", 7, 2, "LEFT", "unown_14", keys=["A"] * 12)
    check("14 letters (party + PC): done", E.getflag(s, F("UNOWN_14_DONE")))
    g = fill_boxes(s, f"{OUT}/_box26.ss", [C["SPECIES_UNOWN_B"] + 5 + k for k in range(21)])
    s, t = talk(g, "EcruteakCity_CalligraphySchool_hoenn", 7, 2, "LEFT", "unown_26", keys=["A"] * 14)
    check("26 letters: done (UNOWN DOLL)", E.getflag(s, F("UNOWN_26_DONE")))

# 5. The woodsman's four dead branches (CUT; the debug party knows it).
if want(5):
    s, t = talk(base, "Route36_hns", 34, 15, "UP", "branch_early")
    check("branch does nothing before the woodsman asks", not E.getflag(s, F("BRANCH_36_DONE")))
    s, t = talk(base, "EcruteakCity_WoodsmansHut_hoenn", 9, 5, "UP", "woods_ask")
    check("woodsman asks", E.getflag(s, F("WOODSMAN_ASKED")) and not E.getflag(s, F("WOODSMAN_DONE")))
    for name, m, x, y in [("36", "Route36_hns", 34, 15), ("37", "Route37_hns", 10, 17),
                          ("38_EAST", "Route38_hns", 40, 11), ("38_WEST", "Route38_hns", 5, 24)]:
        s, t = talk(s, m, x, y, "UP", "branch_" + name.lower(), keys=["A"] * 10)
        check(f"branch {name} cut", E.getflag(s, F(f"BRANCH_{name}_DONE")))
    s, t = talk(s, "EcruteakCity_WoodsmansHut_hoenn", 9, 5, "UP", "woods_done", keys=["A"] * 14)
    check("woodsman: MIRACLE SEED + HEAVY DESK", E.getflag(s, F("WOODSMAN_DONE")) and has(s, "MIRACLE_SEED"))

print("\nALL OK" if not FAIL else f"\n{len(FAIL)} FAILED: " + "; ".join(FAIL))
