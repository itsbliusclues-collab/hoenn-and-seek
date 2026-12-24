"""Johto errands, part A (Dec 20): NEW BARK, CHERRYGROVE and GOLDENROD.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Plays each errand from its giver's first talk to its reward: ELM's lunch (his wife packs it,
ELM eats it: EVERSTONE the first day, a BERRY after), the NEW BARK girl's PICHU (PICHU DOLL),
CHERRYGROVE's angler (a WATER POKéMON, LURE BALLS), the old hotshot HOLLIS (a daily battle after
the JOHTO title, EXP. CANDIES), GOLDENROD's PERCY (three days of training battles, LUCKY EGG) and
the MILTANK man (a MOOMOO MILK a day after WHITNEY).
Screenshots + log in ~/emu/errands_johto_a/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids
import mon

OUT = "errands_johto_a"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["ELM_LUNCH_PACK_ASKED", "ELM_LUNCH_DONE", "PICHU_FAN_ASKED", "PICHU_FAN_DONE",
         "CHERRYGROVE_FISHING_ASKED", "CHERRYGROVE_FISHING_DONE", "CHERRYGROVE_HOTSHOT_ASKED",
         "GOLDENROD_COACH_ASKED", "GOLDENROD_COACH_DONE", "GOLDENROD_MILTANK_ASKED"]
DAILY = ["ELM_LUNCH_PACK", "ELM_LUNCH", "CHERRYGROVE_HOTSHOT", "GOLDENROD_COACH", "GOLDENROD_MILTANK"]
C = resolve(*["FLAG_HOENN_ERRAND_" + n for n in NAMES],
            *["FLAG_HOENN_DAILY_ERRAND_" + n for n in DAILY],
            "FLAG_SYS_GAME_CLEAR", "FLAG_HIDE_CHERRYGROVE_GUIDE_GENT_HOUSE",
            "SPECIES_PICHU", "SPECIES_PIDGEY", "SPECIES_LAPRAS", "SPECIES_MACHAMP")
ITEMS = ["EVERSTONE", "LURE_BALL", "EXP_CANDY_M", "LUCKY_EGG", "MOOMOO_MILK",
         "ORAN_BERRY", "SITRUS_BERRY", "LUM_BERRY", "LEPPA_BERRY", "PERSIM_BERRY"]
C.update(item_ids(*["ITEM_" + i for i in ITEMS]))
I = lambda n: C["ITEM_" + n]
F = lambda n: C["FLAG_HOENN_ERRAND_" + n]
D = lambda n: C["FLAG_HOENN_DAILY_ERRAND_" + n]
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


def talk_wander(state, mapname, match, name, presses=14):
    """Someone who walks around: pt.talk_to follows them."""
    out = f"{OUT}/{name}.ss"
    t = talk_to(E, state, mapname, match, out, presses=presses, shots=f"{OUT}/{name}")
    show(name, t)
    return settle(out, name), t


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


def new_day(state, name, flags):
    """The next day, as far as these errands care: their daily flags cleared."""
    out = f"{OUT}/{name}.ss"
    E.poke(state, out, flags_off=[D(f) for f in flags])
    return out


has = lambda s, n: E.has_item(s, I(n))
any_text = lambda t, w: any(w in x for x in t)

s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.set_battle_style(s, f"{OUT}/_3.ss")
base = s

ONLY = {int(a) for a in sys.argv[1:]}
want = lambda n: not ONLY or n in ONLY

# 1. ELM's lunch: his wife packs it, ELM eats it (EVERSTONE first, a BERRY the next day).
if want(1):
    s, t = talk(base, "NewBarkTown_Lab_hns", 6, 4, "UP", "elm_before")
    check("ELM says nothing about lunch before it's packed", not any_text(t, "lunch"))
    s, t = talk_wander(base, "NewBarkTown_House2_hns", "ElmsWife", "lunch_ask")
    check("wife packs the lunch", E.getflag(s, D("ELM_LUNCH_PACK")) and E.getflag(s, F("ELM_LUNCH_PACK_ASKED")))
    s, t = talk(s, "NewBarkTown_Lab_hns", 6, 4, "UP", "lunch_elm", keys=["A"] * 14)
    check("ELM eats it: EVERSTONE", E.getflag(s, D("ELM_LUNCH")) and has(s, "EVERSTONE"))
    s2, t = talk(s, "NewBarkTown_Lab_hns", 6, 4, "UP", "lunch_elm_again")
    check("ELM's own talk again after lunch", not any_text(t, "lunch"))
    s = new_day(s, "_day2", ["ELM_LUNCH_PACK", "ELM_LUNCH"])
    s, t = talk_wander(s, "NewBarkTown_House2_hns", "ElmsWife", "lunch_ask2")
    s, t = talk(s, "NewBarkTown_Lab_hns", 6, 4, "UP", "lunch_elm2", keys=["A"] * 14)
    check("second lunch: a BERRY", any(has(s, b) for b in ["ORAN_BERRY", "SITRUS_BERRY", "LUM_BERRY", "LEPPA_BERRY", "PERSIM_BERRY"]))

# 2. NEW BARK's girl: a PICHU for the PICHU DOLL.
if want(2):
    s, t = talk(base, "NewBarkTown_House1_hns", 5, 5, "UP", "pichu_ask")
    check("girl asks about PICHU", E.getflag(s, F("PICHU_FAN_ASKED")) and not E.getflag(s, F("PICHU_FAN_DONE")))
    g = set_species(s, f"{OUT}/_pichu.ss", 0, C["SPECIES_PICHU"])
    s, t = talk(g, "NewBarkTown_House1_hns", 5, 5, "UP", "pichu_done", keys=["A"] * 14)
    check("PICHU shown: done", E.getflag(s, F("PICHU_FAN_DONE")))

# 3. CHERRYGROVE's angler: a WATER POKéMON (the debug LAPRAS leads) for LURE BALLS.
if want(3):
    g = set_species(base, f"{OUT}/_nowater.ss", 0, C["SPECIES_MACHAMP"])
    s, t = talk(g, "CherrygroveCity_House1_hns", 4, 5, "UP", "angler_ask")
    check("angler asks, nothing yet without a WATER POKéMON", E.getflag(s, F("CHERRYGROVE_FISHING_ASKED")) and not E.getflag(s, F("CHERRYGROVE_FISHING_DONE")))
    g = set_species(s, f"{OUT}/_water.ss", 0, C["SPECIES_LAPRAS"])
    s, t = talk(g, "CherrygroveCity_House1_hns", 4, 5, "UP", "angler_done")
    check("WATER POKéMON shown: LURE BALLS", E.getflag(s, F("CHERRYGROVE_FISHING_DONE")) and has(s, "LURE_BALL"))

# 4. The old hotshot HOLLIS: a battle a day once you're the JOHTO CHAMPION.
if want(4):
    g = f"{OUT}/_gent.ss"
    E.poke(base, g, flags_on=[C["FLAG_SYS_GAME_CLEAR"]], flags_off=[C["FLAG_HIDE_CHERRYGROVE_GUIDE_GENT_HOUSE"]])
    # LAPRAS out of the way: its water moves only heal his POLIWRATH (WATER ABSORB).
    E.run([f"loadstate {g}", f"w16 {E.s('gPlayerParty') + 86:x} 0", f"savestate {OUT}/_gent2.ss"])
    g = f"{OUT}/_gent2.ss"
    s, t = talk(g, "CherrygroveCity_House2_hns", 5, 5, "UP", "hotshot", keys=["A"] * 9, do_settle=False)
    s, t = win(s, "hotshot")
    check("HOLLIS beaten: EXP. CANDY M", E.getflag(s, D("CHERRYGROVE_HOTSHOT")) and has(s, "EXP_CANDY_M"))
    s, t = talk(s, "CherrygroveCity_House2_hns", 5, 5, "UP", "hotshot_today")
    check("HOLLIS: come back tomorrow", any_text(t, "tomorrow"))

# 5. GOLDENROD's PERCY: three days of training battles for a LUCKY EGG.
if want(5):
    s = base
    for day in range(3):
        s, t = talk(s, "GoldenrodCity_House3_hns", 7, 5, "UP", f"coach{day}", keys=["A"] * 8, do_settle=False)
        s, t = win(s, f"coach{day}")
        if day < 2:
            check(f"coach day {day + 1} done, not finished", E.getflag(s, D("GOLDENROD_COACH")) and not E.getflag(s, F("GOLDENROD_COACH_DONE")))
            s = new_day(s, f"_coach_day{day + 2}", ["GOLDENROD_COACH"])
    check("PERCY trained: LUCKY EGG", E.getflag(s, F("GOLDENROD_COACH_DONE")) and has(s, "LUCKY_EGG"))

# 6. The MILTANK man: a MOOMOO MILK a day after WHITNEY's BADGE.
if want(6):
    s, t = talk(base, "GoldenrodCity_House2_hns", 5, 5, "UP", "milk", keys=["A"] * 12)
    check("first MOOMOO MILK", E.getflag(s, D("GOLDENROD_MILTANK")) and has(s, "MOOMOO_MILK"))
    s, t = talk(s, "GoldenrodCity_House2_hns", 5, 5, "UP", "milk_today")
    check("one bottle a day", any_text(t, "One bottle a day"))

print("\nALL OK" if not FAIL else f"\n{len(FAIL)} FAILED: " + "; ".join(FAIL))
