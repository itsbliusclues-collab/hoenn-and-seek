"""Johto errands, part C (Dec 20): OLIVINE, CIANWOOD, BLACKTHORN, ROUTE 34.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Plays each errand from its giver's first talk to its reward: MELODY's birds (one in the party,
then all three caught), the captain's wife's LAPRAS (the debug lead), the CIANWOOD letter carried
to the LIGHTHOUSE sailor (weekly), the BLACKTHORN granny's hatched dragon and the ROUTE 34
breeder's hatched Pokémon (met level 0 = hatched from an EGG).
Screenshots + log in ~/emu/errands_johto_c/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids
import mon

OUT = "errands_johto_c"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["BIRDS_ONE_ASKED", "BIRDS_ONE_DONE", "BIRDS_ALL_DONE", "CAPTAIN_LAPRAS_ASKED", "CAPTAIN_LAPRAS_DONE",
         "LETTER_PACK_DONE", "LETTER_GRANDSON_DONE", "DRAGON_HATCHED_ASKED", "DRAGON_HATCHED_DONE",
         "BREEDER_HATCHED_ASKED", "BREEDER_HATCHED_DONE"]
C = resolve(*["FLAG_HOENN_ERRAND_" + n for n in NAMES], "FLAG_HOENN_WEEKLY_ERRAND_LETTER_PACK",
            "FLAG_HOENN_WEEKLY_ERRAND_LETTER_GRANDSON", "FLAG_BADGE05_GET",
            "SPECIES_ARTICUNO", "SPECIES_ZAPDOS", "SPECIES_MOLTRES", "SPECIES_DRATINI", "SPECIES_MACHAMP",
            "SPECIES_LAPRAS")
ITEMS = ["STAR_PIECE", "PP_MAX", "BERRY_JUICE", "DRAGON_FANG", "DESTINY_KNOT"]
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
    for later in (0, 45, 140, 310):  # she may have wandered off: try again a little later
        if later:
            E.run([f"loadstate {st}", f"wait {later}", f"savestate {st}"])
        t = E.talk(st, out, face=face, keys=keys or ["A"] * 12, wait=90, shots=f"{OUT}/{name}")
        if t:
            break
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


def edit_mon(s_in, s_out, slot, species=None, met_level=None):
    """Rewrite a party Pokémon's species and/or met level (0 = hatched), fixing the checksum."""
    base, raw, sec, subs, pers, otid = mon.read_mon(E, s_in, slot)
    sec = bytearray(sec)
    if species is not None:
        i0 = mon.OFF[0][pers % 24] * 12
        struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
    if met_level is not None:
        i3 = mon.OFF[3][pers % 24] * 12 + 2
        struct.pack_into("<H", sec, i3, (struct.unpack_from("<H", sec, i3)[0] & ~0x7f) | met_level)
    chk = sum(v + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
    key = pers ^ otid
    cmds = [f"loadstate {s_in}", f"w16 {base + 28:x} {chk}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def set_caught(s_in, s_out, species_list):
    """Mark national dex numbers caught (SaveBlock1 + 12680, bit (n-1)%8 of byte (n-1)/8)."""
    sb1 = E.read_words(s_in, E.s("gSaveBlock1Ptr"), 1)[0]
    bytes_ = {}
    for n in species_list:
        bytes_.setdefault((n - 1) // 8, 0)
        bytes_[(n - 1) // 8] |= 1 << ((n - 1) % 8)
    cur = {}
    for b, m in bytes_.items():
        w = E.read_words(s_in, (sb1 + 12680 + b) & ~3, 1)[0]
        cur[b] = (w >> (8 * ((sb1 + 12680 + b) & 3))) & 0xff
    E.run([f"loadstate {s_in}"] + [f"w8 {sb1 + 12680 + b:x} {cur[b] | m}" for b, m in bytes_.items()] + [f"savestate {s_out}"])
    return s_out


has = lambda s, n: E.has_item(s, I(n))
any_text = lambda t, w: any(w in x for x in t)

s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.set_battle_style(s, f"{OUT}/_3.ss")
base = s

ONLY = {int(a) for a in sys.argv[1:]}
want = lambda n: not ONLY or n in ONLY



# 1. MELODY: one of the three birds in the party, then all three caught.
if want(1):
    s, t = talk(base, "OlivineCity_House2_hns", 9, 4, "UP", "melody_ask")
    check("MELODY asks for a bird", E.getflag(s, F("BIRDS_ONE_ASKED")) and not E.getflag(s, F("BIRDS_ONE_DONE")))
    g = edit_mon(s, f"{OUT}/_zapdos.ss", 1, species=C["SPECIES_ZAPDOS"])
    s, t = talk(g, "OlivineCity_House2_hns", 9, 4, "UP", "melody_one", keys=["A"] * 14)
    check("ZAPDOS shown: STAR PIECE", E.getflag(s, F("BIRDS_ONE_DONE")) and has(s, "STAR_PIECE"))
    s, t = talk(s, "OlivineCity_House2_hns", 9, 4, "UP", "melody_not_all")
    check("not all three caught yet", not E.getflag(s, F("BIRDS_ALL_DONE")))
    g = set_caught(s, f"{OUT}/_birds.ss", [144, 145, 146])
    s, t = talk(g, "OlivineCity_House2_hns", 9, 4, "UP", "melody_all", keys=["A"] * 16)
    check("all three caught: PP MAX", E.getflag(s, F("BIRDS_ALL_DONE")) and has(s, "PP_MAX"))

# 2. The captain's wife: the debug lead is a LAPRAS.
if want(2):
    g = edit_mon(base, f"{OUT}/_nolapras.ss", 0, species=C["SPECIES_MACHAMP"])
    s, t = talk(g, "OlivineCity_CaptainsHouse_hoenn", 7, 7, "RIGHT", "lapras_ask")
    check("wife asks for a LAPRAS", E.getflag(s, F("CAPTAIN_LAPRAS_ASKED")) and not E.getflag(s, F("CAPTAIN_LAPRAS_DONE")))
    g = edit_mon(s, f"{OUT}/_lapras.ss", 0, species=C["SPECIES_LAPRAS"])
    s, t = talk(g, "OlivineCity_CaptainsHouse_hoenn", 7, 7, "RIGHT", "lapras_show", keys=["A"] * 14)
    check("LAPRAS shown: done (LAPRAS DOLL)", E.getflag(s, F("CAPTAIN_LAPRAS_DONE")))

# 3. The CIANWOOD letter to the LIGHTHOUSE sailor (weekly).
if want(3):
    g = f"{OUT}/_nobadge.ss"
    E.poke(base, g, flags_off=[C["FLAG_BADGE05_GET"]])
    s, t = talk(g, "CianwoodHouse1_hns", 4, 5, "UP", "letter_nobadge")
    check("no letter before the fifth BADGE", not E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_LETTER_PACK"]))
    s, t = talk(base, "OlivineCity_Lighthouse_hns", 5, 4, "UP", "grandson_early", keys=["A"] * 8)
    check("sailor has nothing before the letter", not E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_LETTER_GRANDSON"]))
    s, t = talk(base, "CianwoodHouse1_hns", 4, 5, "UP", "letter_pack", keys=["A", "A", "A", "A", "A"] + ["A"] * 8)
    check("granny gives the letter", E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_LETTER_PACK"]))
    s, t = talk(s, "OlivineCity_Lighthouse_hns", 5, 4, "UP", "grandson", keys=["A"] * 12)
    check("sailor reads it: BERRY JUICE", E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_LETTER_GRANDSON"]) and has(s, "BERRY_JUICE"))
    s, t = talk(s, "CianwoodHouse1_hns", 4, 5, "UP", "letter_today")
    check("one letter a week (the weekly flag stays set)", E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_LETTER_PACK"]))

# 4. BLACKTHORN's granny: a DRAGON-type you hatched yourself.
if want(4):
    s, t = talk(base, "BlackthornCity_House1_hns", 2, 5, "UP", "dragon_ask")
    check("granny asks for a hatched dragon", E.getflag(s, F("DRAGON_HATCHED_ASKED")) and not E.getflag(s, F("DRAGON_HATCHED_DONE")))
    g = edit_mon(s, f"{OUT}/_dratini_caught.ss", 1, species=C["SPECIES_DRATINI"], met_level=30)
    s, t = talk(g, "BlackthornCity_House1_hns", 2, 5, "UP", "dragon_caught")
    check("a caught DRATINI doesn't count", not E.getflag(s, F("DRAGON_HATCHED_DONE")))
    g = edit_mon(s, f"{OUT}/_dratini_hatched.ss", 1, met_level=0)
    s, t = talk(g, "BlackthornCity_House1_hns", 2, 5, "UP", "dragon_hatched", keys=["A"] * 14)
    check("hatched DRATINI: DRAGON FANG", E.getflag(s, F("DRAGON_HATCHED_DONE")) and has(s, "DRAGON_FANG"))

# 5. The ROUTE 34 breeder: any POKéMON you hatched.
if want(5):
    s, t = talk(base, "Route34_BreedersHouse_hoenn", 8, 4, "RIGHT", "breeder_ask")
    check("breeder asks", E.getflag(s, F("BREEDER_HATCHED_ASKED")) and not E.getflag(s, F("BREEDER_HATCHED_DONE")))
    g = edit_mon(s, f"{OUT}/_hatched.ss", 2, met_level=0)
    s, t = talk(g, "Route34_BreedersHouse_hoenn", 8, 4, "RIGHT", "breeder_done", keys=["A"] * 14)
    check("hatched POKéMON: DESTINY KNOT", E.getflag(s, F("BREEDER_HATCHED_DONE")) and has(s, "DESTINY_KNOT"))

print("\nALL OK" if not FAIL else f"\n{len(FAIL)} FAILED: " + "; ".join(FAIL))
