"""Kanto errands, part A (Dec 19): PALLET to CERULEAN.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Each errand is played from its giver's first talk to its reward: RED's MOM and her
PIKACHU, MR. MIME's sweeping, VIRIDIAN's old man and his drink, the fisherman and the
forest bugs, BROCK's siblings' hide-and-seek, the bike shop's scorched bike, the BADGE
fan's four rewards and the swim coach's ballet. Screenshots + log in ~/emu/errands_kanto_a/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids
import mon

OUT = "errands_kanto_a"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["RED_MOM_PIKACHU_DONE", "MIMEY_SWEEP_DONE", "COFFEE_GRAMPS_ASKED", "COFFEE_GRAMPS_DONE",
         "VIRIDIAN_FISHER_ASKED", "VIRIDIAN_FISHER_DONE", "PEWTER_KIDS_ASKED", "PEWTER_KIDS_DONE",
         "PEWTER_KID_MUSEUM_DONE", "PEWTER_KID_GYM_DONE", "PEWTER_KID_MART_DONE", "PEWTER_KID_ROUTE3_DONE",
         "BIKE_PIKACHU_ASKED", "BIKE_PIKACHU_DONE", "BADGE_FAN_2_DONE", "BADGE_FAN_4_DONE",
         "BADGE_FAN_6_DONE", "BADGE_FAN_8_DONE", "SWIM_BALLET_ASKED", "SWIM_BALLET_DONE"]
C = resolve(*["FLAG_HOENN_ERRAND_" + n for n in NAMES], "FLAG_HOENN_DAILY_ERRAND_MIMEY_SWEEP",
            *[f"FLAG_BADGE{n:02d}_GET" for n in range(9, 17)])
C.update(item_ids("ITEM_LIGHT_BALL", "ITEM_HARD_STONE", "ITEM_STARDUST", "ITEM_EVERSTONE", "ITEM_HONEY",
                  "ITEM_TINY_MUSHROOM", "ITEM_ULTRA_BALL", "ITEM_FRESH_WATER", "ITEM_SITRUS_BERRY",
                  "ITEM_MAX_REVIVE", "ITEM_POWER_HERB", "ITEM_EJECT_BUTTON", "ITEM_SHED_SHELL",
                  "ITEM_LIFE_ORB", "ITEM_MYSTIC_WATER"))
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
    """Press B until no script runs (a talk left open would swallow the next one)."""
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


def talk_wander(state, mapname, match, name, presses=12):
    out = f"{OUT}/{name}.ss"
    t = talk_to(E, state, mapname, match, out, presses=presses, shots=f"{OUT}/{name}")
    show(name, t)
    return settle(out, name), t


def set_species(s_in, s_out, slot, species):
    """Change a party Pokémon's species (substruct 0, checksum fixed)."""
    base, raw, sec, subs, pers, otid = mon.read_mon(E, s_in, slot)
    i0 = mon.OFF[0][pers % 24] * 12
    struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
    chk = sum(v + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
    key = pers ^ otid
    cmds = [f"loadstate {s_in}", f"w16 {base + 28:x} {chk}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_weekday(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss", "TUE")
base = s

# 1. PALLET: RED's MOM wants to see a PIKACHU (none in the party: her own lines).
s, t = talk(base, "PalletTown_RedsHouse_1F_hns", 6, 4, "RIGHT", "mom_nopika")
check("MOM without a PIKACHU: no LIGHT BALL", not E.has_item(s, C["ITEM_LIGHT_BALL"]))
p = set_species(s, f"{OUT}/_pika.ss", 1, 25)            # MACHAMP -> PIKACHU
s, t = talk(p, "PalletTown_RedsHouse_1F_hns", 6, 4, "RIGHT", "mom_pika")
check("MOM with a PIKACHU: LIGHT BALL", E.has_item(s, C["ITEM_LIGHT_BALL"]) and E.getflag(s, F("RED_MOM_PIKACHU_DONE")))
pika = s

# 2. MR. MIME sweeps: help once a day for a BERRY.
s, t = talk_wander(pika, "PalletTown_RedsHouse_1F_hns", "ErrandMimey", "mimey")
check("MR. MIME: daily flag + done", E.getflag(s, C["FLAG_HOENN_DAILY_ERRAND_MIMEY_SWEEP"]) and E.getflag(s, F("MIMEY_SWEEP_DONE")))
s, t = talk_wander(s, "PalletTown_RedsHouse_1F_hns", "ErrandMimey", "mimey_again")
check("MR. MIME the same day: no second help", not any("help" in x.lower() and "?" in x for x in t))

# 3. VIRIDIAN's old man: first his story, then a drink for 3 ULTRA BALLS.
s, t = talk_wander(base, "ViridianCity_hns", "ViridianCity_EventScript_Gramps", "gramps_ask")
check("old man asks for a drink", E.getflag(s, F("COFFEE_GRAMPS_ASKED")))
s = E.give_item(s, f"{OUT}/_water.ss", C["ITEM_FRESH_WATER"], 1, pocket=1)   # MEDICINE
s, t = talk_wander(s, "ViridianCity_hns", "ViridianCity_EventScript_Gramps", "gramps_drink", presses=16)
check("FRESH WATER taken, 3 ULTRA BALLS given", E.getflag(s, F("COFFEE_GRAMPS_DONE"))
      and not E.has_item(s, C["ITEM_FRESH_WATER"]) and E.has_item(s, C["ITEM_ULTRA_BALL"]))

# 4. The fisherman wants to see a forest bug, weekly.
s, t = talk(base, "ViridianCity_House1_hns", 6, 5, "UP", "fisher_ask")
check("fisherman asks", E.getflag(s, F("VIRIDIAN_FISHER_ASKED")))
s = set_species(s, f"{OUT}/_cater.ss", 2, 10)           # PIDGEOT -> CATERPIE
s, t = talk(s, "ViridianCity_House1_hns", 6, 5, "UP", "fisher_bug")
check("fisherman with a CATERPIE: reward", E.getflag(s, F("VIRIDIAN_FISHER_DONE"))
      and (E.has_item(s, C["ITEM_SITRUS_BERRY"]) or E.has_item(s, C["ITEM_MAX_REVIVE"])))

# 5. PEWTER: BROCK's siblings are hiding; find all four, then their grandpa.
s, t = talk(base, "PewterCity_Museum_1F_hns", 24, 6, "UP", "kid_early")
check("a kid before their grandpa asks: not found yet", not E.getflag(s, F("PEWTER_KID_MUSEUM_DONE")))
s, t = talk(s, "PewterCity_House2_hns", 5, 5, "UP", "kids_ask")
check("grandpa asks", E.getflag(s, F("PEWTER_KIDS_ASKED")))
for mapname, x, y, face, key, item in [("PewterCity_Museum_1F_hns", 24, 6, "UP", "MUSEUM", "ITEM_STARDUST"),
                                       ("PewterCity_Gym_hns", 10, 11, "RIGHT", "GYM", "ITEM_EVERSTONE"),
                                       ("PewterCity_Mart_hns", 10, 8, "UP", "MART", "ITEM_HONEY"),
                                       ("Route3_hns", 13, 15, "UP", "ROUTE3", "ITEM_TINY_MUSHROOM")]:
    s, t = talk(s, mapname, x, y, face, "kid_" + key.lower())
    check(f"kid at the {key}: found, treasure", E.getflag(s, F(f"PEWTER_KID_{key}_DONE")) and E.has_item(s, C[item]))
s, t = talk(s, "PewterCity_House2_hns", 5, 5, "UP", "kids_done")
check("grandpa: HARD STONE", E.getflag(s, F("PEWTER_KIDS_DONE")) and E.has_item(s, C["ITEM_HARD_STONE"]))

# 6. CERULEAN bike shop: the scorched bike and a PIKACHU.
s, t = talk(base, "CeruleanCity_BikeShop_hns", 10, 5, "UP", "bike_ask")
check("bike owner tells the story", E.getflag(s, F("BIKE_PIKACHU_ASKED")))
s = set_species(s, f"{OUT}/_pika2.ss", 1, 25)
s, t = talk(s, "CeruleanCity_BikeShop_hns", 10, 5, "UP", "bike_pika")
check("bike owner with a PIKACHU: PIKA CUSHION", E.getflag(s, F("BIKE_PIKACHU_DONE")))

# 7. The BADGE fan: a reward at 2, 4, 6 and 8 KANTO BADGES.
s = E.poke(base, f"{OUT}/_badges.ss", flags_on=[C[f"FLAG_BADGE{n:02d}_GET"] for n in range(9, 17)])
for i, item in enumerate(["ITEM_POWER_HERB", "ITEM_EJECT_BUTTON", "ITEM_SHED_SHELL", "ITEM_LIFE_ORB"]):
    s, t = talk(s, "CeruleanCity_House1_hns", 4, 5, "UP", f"badges_{i}", keys=["A"] * 5)
    check(f"BADGE fan: one reward per talk ({i + 1})", sum(E.getflag(s, F(f"BADGE_FAN_{n}_DONE")) for n in (2, 4, 6, 8)) == i + 1)
    check(f"BADGE fan reward {i + 1}: {item[5:]}", E.has_item(s, C[item]))

# 8. The swim coach: LAPRAS (the lead) dances.
s, t = talk(base, "CeruleanCity_SwimCoach_hoenn", 4, 7, "LEFT", "swim")
s, t2 = talk(s, "CeruleanCity_SwimCoach_hoenn", 4, 7, "LEFT", "swim2")
check("swim coach: MYSTIC WATER", E.getflag(s, F("SWIM_BALLET_DONE")) and E.has_item(s, C["ITEM_MYSTIC_WATER"]))

print("FAILURES:", FAIL or "none")
