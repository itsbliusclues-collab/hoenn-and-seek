"""Hoenn errands, part A (Dec 19): OLDALE to VERDANTURF.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Plays each errand from its giver's first talk to its reward: OLDALE's ZIGZAGOON bowl (daily,
after JENNY's first HOENN case), PETALBURG's type kid (a type a weekday, then the COVERT CLOAK),
the PETALBURG traveler's three sea rocks (read from the water on ROUTES 105, 108 and 109),
DEWFORD's braille reader (SEALED CHAMBER doors, then the three guardians' rooms), LAVARIDGE's
warm EGG (daily) and VERDANTURF's KIRLIA boy (GARDEVOIR).
Screenshots + log in ~/emu/errands_hoenn_a/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids
import mon

OUT = "errands_hoenn_a"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
TYPES = ["FIRE", "WATER", "GRASS", "ELECTRIC", "ICE", "FIGHTING", "POISON"]
DAYS = ["SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"]
NAMES = (["OLDALE_ZIGZAGOON_DONE", "PETALBURG_TYPES_ASKED", "PETALBURG_TYPES_DONE",
          "SEA_MAP_ASKED", "SEA_MAP_DONE", "SEA_ROCK_105_DONE", "SEA_ROCK_108_DONE", "SEA_ROCK_109_DONE",
          "DEWFORD_BRAILLE_ASKED", "DEWFORD_BRAILLE_DONE", "DEWFORD_GUARDIANS_DONE",
          "LAVARIDGE_EGG_ASKED", "VERDANTURF_KIRLIA_ASKED", "VERDANTURF_KIRLIA_DONE"]
         + [f"PETALBURG_TYPE_{t}_DONE" for t in TYPES])
C = resolve(*["FLAG_HOENN_ERRAND_" + n for n in NAMES],
            "FLAG_HOENN_DAILY_ERRAND_OLDALE_ZIGZAGOON", "FLAG_HOENN_DAILY_ERRAND_LAVARIDGE_EGG",
            "FLAG_REGI_DOORS_OPENED", "FLAG_SYS_REGIROCK_PUZZLE_COMPLETED",
            "FLAG_SYS_REGISTEEL_PUZZLE_COMPLETED", "FLAG_SYS_BRAILLE_REGICE_COMPLETED",
            "VAR_HOENN_JENNY_HOENN", "SPECIES_GARDEVOIR", "SPECIES_CHARMANDER", "SPECIES_BULBASAUR",
            "SPECIES_PIKACHU", "SPECIES_EKANS")
ITEMS = ["OCCA_BERRY", "PASSHO_BERRY", "RINDO_BERRY", "WACAN_BERRY", "YACHE_BERRY", "CHOPLE_BERRY",
         "KEBIA_BERRY", "COVERT_CLOAK", "BIG_PEARL", "HEART_SCALE", "STAR_PIECE"]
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


def talk(state, mapname, x, y, face, name, keys=None):
    g, n = map_of(mapname)
    st = E.go(state, g, n, x, y, f"{OUT}/{name}_g.ss")
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, keys=keys or ["A"] * 12, wait=90, shots=f"{OUT}/{name}")
    show(name, t)
    return settle(out, name), t


def edit_mon(s_in, s_out, slot, fn, box_fn=None):
    """Edit a party Pokémon's decrypted substructs (fn(sec, pers)), checksum fixed."""
    base, raw, sec, subs, pers, otid = mon.read_mon(E, s_in, slot)
    fn(sec, pers)
    chk = sum(v + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
    key = pers ^ otid
    cmds = [f"loadstate {s_in}", f"w16 {base + 28:x} {chk}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))]
    if box_fn:
        cmds += box_fn(base, raw)
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def set_species(s_in, s_out, slot, species):
    def fn(sec, pers):
        i0 = mon.OFF[0][pers % 24] * 12
        struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
    return edit_mon(s_in, s_out, slot, fn)


def make_egg(s_in, s_out, slot, cycles):
    """Turn a party Pokémon into an EGG with `cycles` hatch cycles left (friendship holds them)."""
    def fn(sec, pers):
        i0 = mon.OFF[0][pers % 24] * 12
        sec[i0 + 9] = cycles
        i3 = mon.OFF[3][pers % 24] * 12
        struct.pack_into("<I", sec, i3 + 4, struct.unpack_from("<I", sec, i3 + 4)[0] | (1 << 30))

    def box_fn(base, raw):
        return [f"w8 {base + 19:x} {raw[19] | 4}"]
    return edit_mon(s_in, s_out, slot, fn, box_fn)


def bag_has(state, name):
    return E.has_item(state, I(name))


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.set_battle_style(s, f"{OUT}/_3.ss")
base = s

ONLY = {int(a) for a in sys.argv[1:]}
want = lambda n: not ONLY or n in ONLY

# 1. OLDALE's ZIGZAGOON bowl: silent before JENNY's first HOENN case, then one present a day.
if want(1):
    s, t = talk(base, "OldaleTown_House2", 6, 4, "RIGHT", "oldale_before")
    check("OLDALE kid says his own line before JENNY's case", not any("ZIGZAGOON" in x for x in t))
    g = E.poke(base, f"{OUT}/_jenny.ss", vars_={C["VAR_HOENN_JENNY_HOENN"]: 4})
    s, t = talk(g, "OldaleTown_House2", 6, 4, "RIGHT", "oldale_ask", keys=["A"] * 16)
    check("OLDALE kid tells of the ZIGZAGOON's gifts", any("water bowl" in x for x in t))
    check("OLDALE kid gives today's present", E.getflag(s, C["FLAG_HOENN_DAILY_ERRAND_OLDALE_ZIGZAGOON"]))
    s2, t = talk(s, "OldaleTown_House2", 6, 4, "RIGHT", "oldale_today")
    check("OLDALE kid: one present a day", any("already gave you" in x for x in t))

# 2. PETALBURG's type kid: intro, the day's type (SUN FIRE ... SAT POISON), then the COVERT CLOAK.
if want(2):
    s, t = talk(base, "PetalburgCity_House2", 7, 6, "UP", "types_ask", keys=["A"] * 14)
    check("type kid explains the week", E.getflag(s, F("PETALBURG_TYPES_ASKED")))
    # The debug party: LAPRAS (WATER/ICE) and MACHAMP (FIGHTING) cover three days; slot 6
    # becomes the other types' Pokémon in turn.
    swap = {"FIRE": "SPECIES_CHARMANDER", "GRASS": "SPECIES_BULBASAUR",
            "ELECTRIC": "SPECIES_PIKACHU", "POISON": "SPECIES_EKANS"}
    for typ, day in zip(TYPES, DAYS):
        st = E.set_weekday(s, f"{OUT}/types_{typ}_d.ss", day)
        if typ in swap:
            st = set_species(st, f"{OUT}/types_{typ}_m.ss", 5, C[swap[typ]])
        s, t = talk(st, "PetalburgCity_House2", 7, 6, "UP", f"types_{typ}")
        check(f"{day}: shows a {typ} type", E.getflag(s, F(f"PETALBURG_TYPE_{typ}_DONE")))
    check("all seven berries given", all(bag_has(s, b) for b in ITEMS[:7]))
    s, t = talk(s, "PetalburgCity_House2", 7, 6, "UP", "types_cloak")
    check("COVERT CLOAK after all seven", bag_has(s, "COVERT_CLOAK") and E.getflag(s, F("PETALBURG_TYPES_DONE")))
    # A weekday with its type already shown and no Pokémon of the day's type: his wait line.
    st = E.set_weekday(base, f"{OUT}/types_wait_d.ss", "SUN")
    st = E.poke(st, f"{OUT}/types_wait.ss", flags_on=[F("PETALBURG_TYPES_ASKED")])
    s, t = talk(st, "PetalburgCity_House2", 7, 6, "UP", "types_wait")
    check("no FIRE type on SUNDAY: he asks for one", any("studying FIRE" in x for x in t))

# 3. The traveler's sea rocks: silent before he asks, then each rock's keepsake, then his STAR PIECES.
if want(3):
    s, t = talk(base, "Route105", 7, 23, "LEFT", "rock105_early")
    check("sea rock before the traveler asks: just a rock", any("worn rock" in x for x in t))
    s, t = talk(base, "PetalburgCity_House1", 4, 5, "UP", "sea_ask", keys=["A"] * 14)
    check("traveler asks for the three rocks", E.getflag(s, F("SEA_MAP_ASKED")))
    s, t = talk(s, "Route105", 7, 23, "LEFT", "rock105")
    check("ROUTE 105 rock: BIG PEARL", bag_has(s, "BIG_PEARL") and E.getflag(s, F("SEA_ROCK_105_DONE")))
    s, t = talk(s, "Route108", 27, 12, "LEFT", "rock108")
    check("ROUTE 108 rock: HEART SCALES", bag_has(s, "HEART_SCALE") and E.getflag(s, F("SEA_ROCK_108_DONE")))
    s, t = talk(s, "Route109", 4, 44, "LEFT", "rock109")
    check("ROUTE 109 rock: STAR PIECE", bag_has(s, "STAR_PIECE") and E.getflag(s, F("SEA_ROCK_109_DONE")))
    s, t = talk(s, "PetalburgCity_House1", 4, 5, "UP", "sea_done")
    check("traveler's reward after all three", E.getflag(s, F("SEA_MAP_DONE")))

# 4. DEWFORD's braille reader: the SEALED CHAMBER's doors, then the three guardians' rooms.
if want(4):
    s, t = talk(base, "DewfordTown_House1", 4, 3, "LEFT", "braille_ask", keys=["A"] * 14)
    check("braille reader asks about the chamber", E.getflag(s, F("DEWFORD_BRAILLE_ASKED")))
    g = E.poke(s, f"{OUT}/_doors.ss", flags_on=[C["FLAG_REGI_DOORS_OPENED"]])
    s, t = talk(g, "DewfordTown_House1", 4, 3, "LEFT", "braille_done")
    check("doors open: STAR PIECE", E.getflag(s, F("DEWFORD_BRAILLE_DONE")) and bag_has(s, "STAR_PIECE"))
    s, t = talk(s, "DewfordTown_House1", 4, 3, "LEFT", "guardians_wait")
    check("guardians: he names the three rooms", any("three guardians" in x for x in t))
    g = E.poke(s, f"{OUT}/_rooms.ss", flags_on=[C["FLAG_SYS_REGIROCK_PUZZLE_COMPLETED"],
                                              C["FLAG_SYS_REGISTEEL_PUZZLE_COMPLETED"],
                                              C["FLAG_SYS_BRAILLE_REGICE_COMPLETED"]])
    s, t = talk(g, "DewfordTown_House1", 4, 3, "LEFT", "guardians_done")
    check("three rooms solved: REGIROCK DOLL", E.getflag(s, F("DEWFORD_GUARDIANS_DONE")))

# 5. LAVARIDGE's warm EGG: no EGG = his wait line; with one, its cycles go to 0, once a day.
if want(5):
    s, t = talk(base, "LavaridgeTown_House", 3, 3, "LEFT", "egg_ask", keys=["A"] * 10)
    check("old man tells of the hot springs", E.getflag(s, F("LAVARIDGE_EGG_ASKED")))
    g = make_egg(s, f"{OUT}/_egg.ss", 5, 40)
    s, t = talk(g, "LavaridgeTown_House", 3, 3, "LEFT", "egg_warm")
    check("EGG warmed (0 cycles left)", mon.info(E, s, 5)["friendship"] == 0)
    check("daily flag set", E.getflag(s, C["FLAG_HOENN_DAILY_ERRAND_LAVARIDGE_EGG"]))
    g = make_egg(s, f"{OUT}/_egg2.ss", 5, 40)
    s, t = talk(g, "LavaridgeTown_House", 3, 3, "LEFT", "egg_today")
    check("once a day", mon.info(E, s, 5)["friendship"] == 40 and any("tomorrow" in x for x in t))

# 6. VERDANTURF's KIRLIA boy: a GARDEVOIR in the party.
if want(6):
    s, t = talk(base, "VerdanturfTown_House", 4, 6, "UP", "kirlia_ask", keys=["A"] * 14)
    check("mother asks about GARDEVOIR", E.getflag(s, F("VERDANTURF_KIRLIA_ASKED")))
    g = set_species(s, f"{OUT}/_gard.ss", 5, C["SPECIES_GARDEVOIR"])
    s, t = talk(g, "VerdanturfTown_House", 4, 6, "UP", "kirlia_done")
    check("GARDEVOIR shown: STAR PIECES", E.getflag(s, F("VERDANTURF_KIRLIA_DONE")) and bag_has(s, "STAR_PIECE"))

print()
print("ALL OK" if not FAIL else f"{len(FAIL)} FAILED: " + "; ".join(FAIL))
