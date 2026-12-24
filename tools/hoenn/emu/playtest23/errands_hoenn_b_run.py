"""Hoenn errands, part B (Dec 19): FORTREE to SOOTOPOLIS and ROUTES 119, 131, 132.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Plays each errand from its giver's first talk to its reward: FORTREE's POKéDEX kid (100 and 200
caught), the MOSSDEEP-FORTREE letter run, MOSSDEEP's SECRET BASE fan (4 decorations), LILYCOVE's
magician and the KIRLIA at the harbor, the seamstress (a contest RIBBON), the deep-sea man
(CLAMPERL), PACIFIDLOG's four logs, the dragon girl (ALTARIA), SOOTOPOLIS's water dance and
ROUTE 119's WINGULL woman (PELIPPER, then her weekly find).
Screenshots + log in ~/emu/errands_hoenn_b/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids
import mon

OUT = "errands_hoenn_b"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["FORTREE_DEX_100_DONE", "FORTREE_DEX_200_DONE", "MOSSDEEP_LETTER_ASKED",
         "MOSSDEEP_BASE_4_DONE", "MOSSDEEP_BASE_4_ASKED", "LILYCOVE_MAGIC_ASKED", "LILYCOVE_MAGIC_DONE",
         "HARBOR_KIRLIA_DONE", "HARBOR_KIRLIA_HIDE", "LILYCOVE_SCARVES_ASKED", "LILYCOVE_DEEP_SEA_ASKED",
         "PACIFIDLOG_LOGS_ASKED", "PACIFIDLOG_LOGS_DONE", "LOG_131_EAST_DONE", "LOG_131_WEST_DONE",
         "LOG_132_EAST_DONE", "LOG_132_WEST_DONE", "PACIFIDLOG_SKY_DONE", "SOOTOPOLIS_DANCE_ASKED",
         "ROUTE119_PELIPPER_DONE"]
WEEKLY = ["MOSSDEEP_LETTER", "FORTREE_REPLY", "MOSSDEEP_LETTER_PAY", "LILYCOVE_SCARVES",
          "LILYCOVE_DEEP_SEA", "SOOTOPOLIS_DANCE", "ROUTE119_WINGULL"]
C = resolve(*["FLAG_HOENN_ERRAND_" + n for n in NAMES],
            *["FLAG_HOENN_WEEKLY_ERRAND_" + n for n in WEEKLY],
            "FLAG_HOENN_STAMP_GYM_8", "SPECIES_CLAMPERL", "SPECIES_ALTARIA", "SPECIES_PELIPPER")
ITEMS = ["TIMER_BALL", "STAR_PIECE", "HEART_SCALE", "BIG_PEARL", "MYSTIC_WATER", "DAMP_ROCK"]
C.update(item_ids(*["ITEM_" + i for i in ITEMS]))
I = lambda n: C["ITEM_" + n]
F = lambda n: C["FLAG_HOENN_ERRAND_" + n]
W = lambda n: C["FLAG_HOENN_WEEKLY_ERRAND_" + n]
SB1_DEX_CAUGHT, SB1_BASES, BASE_DECOR = 12680, 0x21BC, 0x12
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




def set_ribbon(s_in, s_out, slot):
    """Give a party Pokémon a NORMAL rank COOL RIBBON (substruct 3, ribbon bits at +8)."""
    def fn(sec, pers):
        i3 = mon.OFF[3][pers % 24] * 12
        struct.pack_into("<I", sec, i3 + 8, struct.unpack_from("<I", sec, i3 + 8)[0] | 1)
    return edit_mon(s_in, s_out, slot, fn)


def set_dex(s_in, s_out, caught):
    sb1, _ = E.ptrs(s_in)
    full, rest = divmod(caught, 8)
    cmds = [f"loadstate {s_in}"] + [f"w8 {sb1 + SB1_DEX_CAUGHT + i:x} 255" for i in range(full)]
    if rest:
        cmds.append(f"w8 {sb1 + SB1_DEX_CAUGHT + full:x} {(1 << rest) - 1}")
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def set_base(s_in, s_out, decor):
    """Own a base (ID 1) with `decor` decorations out (decoration ID 1 each)."""
    sb1, _ = E.ptrs(s_in)
    b = sb1 + SB1_BASES
    cmds = [f"loadstate {s_in}", f"w8 {b:x} 1"]
    cmds += [f"w8 {b + BASE_DECOR + i:x} {1 if i < decor else 0}" for i in range(16)]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def talk_wander(state, mapname, match, name, presses=12):
    """Talk to a wandering NPC (tries each side of it)."""
    out = f"{OUT}/{name}.ss"
    t = talk_to(E, state, mapname, match, out, presses=presses, shots=f"{OUT}/{name}")
    show(name, t)
    return settle(out, name), t


def bag_has(state, name):
    return E.has_item(state, I(name))


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.set_battle_style(s, f"{OUT}/_3.ss")
base = s

ONLY = {int(a) for a in sys.argv[1:]}
want = lambda n: not ONLY or n in ONLY

# 1. FORTREE's POKéDEX kid: 100 caught for TIMER BALLS, then 200 for STAR PIECES.
if want(1):
    g = set_dex(base, f"{OUT}/_dex50.ss", 50)
    s, t = talk_wander(g, "FortreeCity_House3", "SchoolKidM", "dex_ask")
    check("dex kid: 50 caught isn't enough", not E.getflag(s, F("FORTREE_DEX_100_DONE")))
    g = set_dex(s, f"{OUT}/_dex100.ss", 100)
    s, t = talk_wander(g, "FortreeCity_House3", "SchoolKidM", "dex_100")
    check("100 caught: TIMER BALLS", E.getflag(s, F("FORTREE_DEX_100_DONE")) and bag_has(s, "TIMER_BALL"))
    s2, t = talk_wander(s, "FortreeCity_House3", "SchoolKidM", "dex_200_wait")
    check("200 step asks for 200", any("200" in x for x in t))
    g = set_dex(s, f"{OUT}/_dex200.ss", 200)
    s, t = talk_wander(g, "FortreeCity_House3", "SchoolKidM", "dex_200")
    check("200 caught: STAR PIECES", E.getflag(s, F("FORTREE_DEX_200_DONE")) and bag_has(s, "STAR_PIECE"))

# 2. The letter run: MOSSDEEP twin -> FORTREE treehouse man -> twin pays a HEART SCALE, weekly.
if want(2):
    s, t = talk(base, "MossdeepCity_House2", 4, 5, "UP", "letter_ask", keys=["A"] * 14)
    check("twin hands over the letter", E.getflag(s, W("MOSSDEEP_LETTER")))
    s, t = talk(s, "FortreeCity_House5", 2, 5, "UP", "letter_reply", keys=["A"] * 14)
    check("FORTREE man writes back", E.getflag(s, W("FORTREE_REPLY")))
    s, t = talk(s, "MossdeepCity_House2", 4, 5, "UP", "letter_pay")
    check("twin pays a HEART SCALE", E.getflag(s, W("MOSSDEEP_LETTER_PAY")) and bag_has(s, "HEART_SCALE"))
    s, t = talk(s, "MossdeepCity_House2", 4, 5, "UP", "letter_today")
    check("twin: next week", any("next week" in x for x in t))

# 3. MOSSDEEP's base fan: 4 decorations out for the RED TENT.
if want(3):
    s, t = talk(base, "MossdeepCity_House4", 6, 7, "UP", "base_ask", keys=["A"] * 12)
    check("base fan explains", E.getflag(s, F("MOSSDEEP_BASE_4_ASKED")) and not E.getflag(s, F("MOSSDEEP_BASE_4_DONE")))
    g = set_base(s, f"{OUT}/_base4.ss", 4)
    s, t = talk(g, "MossdeepCity_House4", 6, 7, "UP", "base_4")
    check("4 decorations: RED TENT", E.getflag(s, F("MOSSDEEP_BASE_4_DONE")))

# 4. LILYCOVE's magician: the KIRLIA waits at the harbor, then 2 STAR PIECES.
if want(4):
    s, t = talk(base, "LilycoveCity_Harbor", 14, 12, "UP", "kirlia_early")
    check("harbor KIRLIA hidden before the magician asks", E.getflag(s, F("HARBOR_KIRLIA_HIDE")))
    s, t = talk(base, "LilycoveCity_House1", 4, 6, "UP", "magic_ask", keys=["A"] * 12)
    check("magician asks", E.getflag(s, F("LILYCOVE_MAGIC_ASKED")))
    s, t = talk(s, "LilycoveCity_Harbor", 14, 12, "UP", "kirlia", keys=["A"] * 10)
    check("KIRLIA at the harbor goes home", E.getflag(s, F("HARBOR_KIRLIA_DONE")))
    s, t = talk(s, "LilycoveCity_House1", 4, 6, "UP", "magic_done")
    check("magician's 2 STAR PIECES", E.getflag(s, F("LILYCOVE_MAGIC_DONE")) and bag_has(s, "STAR_PIECE"))

# 5. The seamstress: a contest RIBBON in the party, weekly scarf.
if want(5):
    s, t = talk(base, "LilycoveCity_House3", 7, 5, "UP", "scarf_ask", keys=["A"] * 12)
    check("seamstress asks, no RIBBON yet", E.getflag(s, F("LILYCOVE_SCARVES_ASKED")) and not E.getflag(s, W("LILYCOVE_SCARVES")))
    g = set_ribbon(s, f"{OUT}/_ribbon.ss", 0)
    s, t = talk(g, "LilycoveCity_House3", 7, 5, "UP", "scarf_done")
    check("RIBBON shown: this week's scarf", E.getflag(s, W("LILYCOVE_SCARVES")))

# 6. The deep-sea man: a CLAMPERL.
if want(6):
    s, t = talk_wander(base, "LilycoveCity_House4", "EventScript_Man1", "sea_ask")
    check("sea man asks", E.getflag(s, F("LILYCOVE_DEEP_SEA_ASKED")))
    g = set_species(s, f"{OUT}/_clamperl.ss", 5, C["SPECIES_CLAMPERL"])
    s, t = talk_wander(g, "LilycoveCity_House4", "EventScript_Man1", "sea_done")
    check("CLAMPERL shown: this week's find", E.getflag(s, W("LILYCOVE_DEEP_SEA")))

# 7. PACIFIDLOG's logs: four sea rocks on ROUTES 131-132, then BIG PEARL + MYSTIC WATER.
if want(7):
    s, t = talk(base, "Route131", 55, 18, "LEFT", "log_early")
    check("log rock before the rafter asks: just a rock", not E.getflag(s, F("LOG_131_EAST_DONE")))
    s, t = talk(base, "PacifidlogTown_House1", 3, 6, "UP", "logs_ask", keys=["A"] * 14)
    check("rafter asks for the logs", E.getflag(s, F("PACIFIDLOG_LOGS_ASKED")))
    for nm, mp, x, y, face in [("131_EAST", "Route131", 55, 18, "LEFT"), ("131_WEST", "Route131", 14, 27, "LEFT"),
                               ("132_EAST", "Route132", 47, 11, "UP"), ("132_WEST", "Route132", 41, 12, "UP")]:
        s, t = talk(s, mp, x, y, face, f"log_{nm}")
        check(f"log {nm} floated home", E.getflag(s, F(f"LOG_{nm}_DONE")))
    s, t = talk(s, "PacifidlogTown_House1", 3, 6, "UP", "logs_done")
    check("rafter's BIG PEARL + MYSTIC WATER", E.getflag(s, F("PACIFIDLOG_LOGS_DONE"))
          and bag_has(s, "BIG_PEARL") and bag_has(s, "MYSTIC_WATER"))

# 8. The dragon girl: an ALTARIA.
if want(8):
    s, t = talk(base, "PacifidlogTown_House4", 7, 6, "UP", "sky_ask", keys=["A"] * 12)
    g = set_species(s, f"{OUT}/_altaria.ss", 5, C["SPECIES_ALTARIA"])
    s, t = talk(g, "PacifidlogTown_House4", 7, 6, "UP", "sky_done")
    check("ALTARIA shown: STAR PIECES", E.getflag(s, F("PACIFIDLOG_SKY_DONE")) and bag_has(s, "STAR_PIECE"))

# 9. SOOTOPOLIS's water dance: after JUAN, +20 friendship for the lead, weekly.
if want(9):
    s, t = talk(base, "SootopolisCity_House3", 2, 5, "UP", "dance_before")
    check("no dance before JUAN's BADGE", not E.getflag(s, F("SOOTOPOLIS_DANCE_ASKED")))
    g = E.poke(base, f"{OUT}/_juan.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_8"]])
    g = edit_mon(g, f"{OUT}/_fr.ss", 0, lambda sec, p: sec.__setitem__(mon.OFF[0][p % 24] * 12 + 9, 100))
    s, t = talk(g, "SootopolisCity_House3", 2, 5, "UP", "dance", keys=["A"] * 16)
    check("danced: weekly flag", E.getflag(s, W("SOOTOPOLIS_DANCE")))
    check("lead's friendship 100 -> 120", mon.info(E, s, 0)["friendship"] == 120)
    check("the thanks names the lead", any("danced beautifully" in x for x in t))
    s, t = talk(s, "SootopolisCity_House3", 2, 5, "UP", "dance_today")
    check("dance: next week", any("next week" in x for x in t))

# 10. ROUTE 119's WINGULL woman: a PELIPPER for the DAMP ROCK, then a weekly find.
if want(10):
    s, t = talk(base, "Route119_House", 7, 3, "UP", "wingull_ask", keys=["A"] * 12)
    g = set_species(s, f"{OUT}/_pelipper.ss", 5, C["SPECIES_PELIPPER"])
    s, t = talk(g, "Route119_House", 7, 3, "UP", "wingull_pelipper")
    check("PELIPPER shown: DAMP ROCK", E.getflag(s, F("ROUTE119_PELIPPER_DONE")) and bag_has(s, "DAMP_ROCK"))
    s, t = talk(s, "Route119_House", 7, 3, "UP", "wingull_find")
    check("weekly WINGULL find", E.getflag(s, W("ROUTE119_WINGULL")))

print()
print("ALL OK" if not FAIL else f"{len(FAIL)} FAILED: " + "; ".join(FAIL))
