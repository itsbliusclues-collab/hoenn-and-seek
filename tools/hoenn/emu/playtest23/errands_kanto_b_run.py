"""Kanto errands, part B (Dec 19): CERULEAN's burglar, VERMILION's and LAVENDER's houses.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Each errand is played from its giver's first talk to its reward: the CERULEAN old man and
GUS the burglar (night only, a battle, he runs off), the VERMILION boy and the old truck
(STRENGTH on three days, then the 'MEW' is a DITTO), the PIKACHU gentleman, the LAVENDER
channeler and the PSYCHIC SCHOOL teacher (a HAUNTER in the party), and the NAME RATER's
music box (three nights). Screenshots + log in ~/emu/errands_kanto_b/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids
import mon

OUT = "errands_kanto_b"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["CERULEAN_LOOT_ASKED", "CERULEAN_LOOT_DONE", "CERULEAN_BURGLAR_DONE", "CERULEAN_BURGLAR_HIDE",
         "VERMILION_KID_ASKED", "VERMILION_KID_DONE", "VERMILION_TRUCK_DONE",
         "VERMILION_TRUCK_STEP1", "VERMILION_TRUCK_STEP2", "VERMILION_PIKACHU_ASKED", "VERMILION_PIKACHU_DONE",
         "LAVENDER_HAUNTER_ASKED", "LAVENDER_HAUNTER_DONE", "SCHOOL_LAUGH_DONE",
         "MUSIC_BOX_DONE", "MUSIC_BOX_STEP1", "MUSIC_BOX_STEP2"]
C = resolve(*["FLAG_HOENN_ERRAND_" + n for n in NAMES], "FLAG_HOENN_DAILY_ERRAND_VERMILION_TRUCK",
            "FLAG_HOENN_DAILY_ERRAND_MUSIC_BOX")
C.update(item_ids("ITEM_NUGGET", "ITEM_STAR_PIECE", "ITEM_QUICK_POWDER", "ITEM_THUNDER_STONE",
                  "ITEM_SPELL_TAG", "ITEM_CLEANSE_TAG"))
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


def talk(state, mapname, x, y, face, name, keys=None, do_settle=True):
    g, n = map_of(mapname)
    st = E.go(state, g, n, x, y, f"{OUT}/{name}_g.ss")
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, keys=keys or ["A"] * 12, wait=90, shots=f"{OUT}/{name}")
    show(name, t)
    return (settle(out, name) if do_settle else out), t


def talk_wander(state, mapname, match, name, presses=12):
    out = f"{OUT}/{name}.ss"
    t = talk_to(E, state, mapname, match, out, presses=presses, shots=f"{OUT}/{name}")
    show(name, t)
    return settle(out, name), t


def win(state, name):
    """Fight until the battle is over, then press A through what follows."""
    s = state
    for k in range(6):
        t, inb = E.fight(s, f"{OUT}/{name}_f{k}.ss", rounds=40, shots=f"{OUT}/{name}_f{k}", every=20)
        s = f"{OUT}/{name}_f{k}.ss"
        show(f"{name} fight {k}", t)
        if not inb:
            break
    out = f"{OUT}/{name}_after.ss"
    t = E.talk(s, out, face=None, keys=["A"] * 10, wait=90, shots=f"{OUT}/{name}_after")
    show(name + " after", t)
    return settle(out, name + "_after"), inb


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
s = E.set_battle_style(s, f"{OUT}/_4.ss")   # SET: no switch prompts
base = s

# 1. CERULEAN: the old man asks; GUS only shows at night, after the ask.
s, t = talk_wander(base, "CeruleanCity_House2_hns", "CeruleanCity_House2_EventScript_Man", "guru_ask")
check("old man asks about the thief", E.getflag(s, F("CERULEAN_LOOT_ASKED")))
check("by day the burglar stays hidden", E.getflag(E.go(s, *map_of("CeruleanCity_House2_hns"), 9, 4, f"{OUT}/_day.ss"),
                                                    F("CERULEAN_BURGLAR_HIDE")))
n = E.set_hour(s, f"{OUT}/_night.ss", 22)
s, t = talk(n, "CeruleanCity_House2_hns", 9, 4, "RIGHT", "burglar", keys=["A"] * 4, do_settle=False)
check("at night GUS is there and talks", any("plumber" in x for x in t))
s, inb = win(s, "burglar")
check("GUS beaten and gone", not inb and E.getflag(s, F("CERULEAN_BURGLAR_DONE")))
s, t = talk_wander(s, "CeruleanCity_House2_hns", "CeruleanCity_House2_EventScript_Man", "guru_done", presses=14)
check("old man: NUGGET + STAR PIECE", E.getflag(s, F("CERULEAN_LOOT_DONE"))
      and E.has_item(s, C["ITEM_NUGGET"]) and E.has_item(s, C["ITEM_STAR_PIECE"]))

# 2. VERMILION: the boy, then the truck on three days (STRENGTH: the debug party has it).
s, t = talk(base, "VermilionCity_hns", 59, 47, "UP", "truck_early")
check("the truck before the boy asks: just a truck", not E.getflag(s, F("VERMILION_TRUCK_STEP1")))
s, t = talk_wander(s, "VermilionCity_House2_hns", "VermilionCity_House2_EventScript_Youngster", "kid_ask")
check("boy tells about the MEW", E.getflag(s, F("VERMILION_KID_ASKED")))
for day in range(3):
    if day == 2:  # LAPRAS out of the way: a DITTO copying it would only meet WATER ABSORB
        E.run([f"loadstate {s}", f"w16 {E.s('gPlayerParty') + 86:x} 0", f"savestate {OUT}/_nolapras.ss"])
        s = f"{OUT}/_nolapras.ss"
    s, t = talk(s, "VermilionCity_hns", 59, 47, "UP", f"truck_{day}", keys=["A"] * (6 if day < 2 else 6), do_settle=day < 2)
    if day < 2:
        check(f"truck push {day + 1}", E.getflag(s, F(f"VERMILION_TRUCK_STEP{day + 1}")))
        s2, t2 = talk(s, "VermilionCity_hns", 59, 47, "UP", f"truck_{day}_again")
        check(f"truck push {day + 1}: once a day", not E.getflag(s2, F(f"VERMILION_TRUCK_STEP{day + 2}"))
              if day == 0 else not E.getflag(s2, F("VERMILION_TRUCK_DONE")))
        s = E.poke(s2, f"{OUT}/_day{day}.ss", flags_off=[C["FLAG_HOENN_DAILY_ERRAND_VERMILION_TRUCK"]])
s, inb = win(s, "ditto")
check("third push: DITTO battle, truck done", not inb and E.getflag(s, F("VERMILION_TRUCK_DONE")))
s, t = talk_wander(s, "VermilionCity_House2_hns", "VermilionCity_House2_EventScript_Youngster", "kid_done", presses=14)
check("boy: QUICK POWDER", E.getflag(s, F("VERMILION_KID_DONE")) and E.has_item(s, C["ITEM_QUICK_POWDER"]))

# 3. The gentleman wants to see a PIKACHU walking with you.
s, t = talk_wander(base, "VermilionCity_House3_hns", "VermilionCity_House3_EventScript_Gentleman", "gent_ask")
check("gentleman asks", E.getflag(s, F("VERMILION_PIKACHU_ASKED")) and not E.getflag(s, F("VERMILION_PIKACHU_DONE")))
p = set_species(s, f"{OUT}/_pika.ss", 0, 25)               # LAPRAS (lead) -> PIKACHU
s, t = talk_wander(p, "VermilionCity_House3_hns", "VermilionCity_House3_EventScript_Gentleman", "gent_pika", presses=14)
check("gentleman with a PIKACHU: THUNDER STONE", E.getflag(s, F("VERMILION_PIKACHU_DONE"))
      and E.has_item(s, C["ITEM_THUNDER_STONE"]))

# 4. LAVENDER channeler -> PSYCHIC SCHOOL teacher with a HAUNTER.
s, t = talk(base, "SaffronCity_PsychicSchool_2F_hoenn", 5, 5, "UP", "teacher_early")
check("teacher before the ask: her own talk", not E.getflag(s, F("SCHOOL_LAUGH_DONE")))
s, t = talk(s, "LavenderTown_House2_hns", 5, 5, "UP", "chan_ask")
check("channeler asks", E.getflag(s, F("LAVENDER_HAUNTER_ASKED")))
s, t = talk(s, "SaffronCity_PsychicSchool_2F_hoenn", 5, 5, "UP", "teacher_noghost")
check("teacher without a HAUNTER: no laugh", not E.getflag(s, F("SCHOOL_LAUGH_DONE")))
h = set_species(s, f"{OUT}/_haunter.ss", 5, 93)            # WOBBUFFET -> HAUNTER
s, t = talk(h, "SaffronCity_PsychicSchool_2F_hoenn", 5, 5, "UP", "teacher_laugh")
check("teacher laughs at the HAUNTER", E.getflag(s, F("SCHOOL_LAUGH_DONE")))
s, t = talk(s, "LavenderTown_House2_hns", 5, 5, "UP", "chan_done")
check("channeler: SPELL TAG", E.getflag(s, F("LAVENDER_HAUNTER_DONE")) and E.has_item(s, C["ITEM_SPELL_TAG"]))

# 5. The music box: silent by day, a little more each night.
s, t = talk(base, "LavenderTown_House3_hns", 9, 2, "UP", "box_day")
check("music box by day: won't wind", not E.getflag(s, F("MUSIC_BOX_STEP1")))
s = E.set_hour(s, f"{OUT}/_bn.ss", 21)
for night in range(3):
    s, t = talk(s, "LavenderTown_House3_hns", 9, 2, "UP", f"box_{night}")
    if night < 2:
        check(f"music box night {night + 1}", E.getflag(s, F(f"MUSIC_BOX_STEP{night + 1}")))
        s = E.poke(s, f"{OUT}/_bn{night}.ss", flags_off=[C["FLAG_HOENN_DAILY_ERRAND_MUSIC_BOX"]])
check("music box third night: CLEANSE TAG", E.getflag(s, F("MUSIC_BOX_DONE")) and E.has_item(s, C["ITEM_CLEANSE_TAG"]))

print("FAILURES:", FAIL or "none")
