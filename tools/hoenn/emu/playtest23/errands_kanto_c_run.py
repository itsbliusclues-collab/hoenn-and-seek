"""Kanto errands, part C (Dec 19): CELADON to ROUTE 16, FUCHSIA and CINNABAR.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Plays each errand from its giver's first talk to its reward: the MANSION manager and his
MEOWTH in the GAME CORNER at night, the chef's eat-a-thon (SNORLAX, weekly), the perfumer
(GLOOM), the stock clerk and the DEPT. STORE ROOF worker (daily), the doll collector
(10 and 25 dolls), the reporter (journal finds: asks and waits), the WARDEN's
granddaughter (a SAFARI BALL Pokémon), ROUTE 16's SUPER NERD (FLY), the BUG CLUB (three
kinds of BUG, then weekly) and the strange thing off CINNABAR (a garbled PORYGON, weekly).
Screenshots + log in ~/emu/errands_kanto_c/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids
import mon

OUT = "errands_kanto_c"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["CELADON_MEOWTH_ASKED", "CELADON_MEOWTH_DONE", "GAMECORNER_MEOWTH_DONE", "GAMECORNER_MEOWTH_HIDE",
         "EATATHON_ASKED", "EATATHON_DONE", "PERFUMER_GLOOM_ASKED", "PERFUMER_GLOOM_DONE",
         "STOCK_CLERK_ASKED", "STOCK_CLERK_DONE", "ROOF_RESTOCK_DONE",
         "DOLLS_10_ASKED", "DOLLS_10_DONE", "DOLLS_25_DONE", "REPORTER_40_ASKED", "REPORTER_40_DONE",
         "FUCHSIA_SAFARI_ASKED", "FUCHSIA_SAFARI_DONE", "CINNABAR_GLITCH_DONE", "COFFEE_GRAMPS_DONE",
         "ROUTE16_FLY_ASKED", "ROUTE16_FLY_DONE", "BUG_CLUB_JOIN_ASKED", "BUG_CLUB_JOIN_DONE", "BUG_CLUB_WEEKLY_DONE"]
C = resolve(*["FLAG_HOENN_ERRAND_" + n for n in NAMES],
            "FLAG_HOENN_WEEKLY_ERRAND_EATATHON", "FLAG_HOENN_DAILY_ERRAND_STOCK_CLERK",
            "FLAG_HOENN_DAILY_ERRAND_ROOF_RESTOCK", "FLAG_HOENN_WEEKLY_ERRAND_CINNABAR_GLITCH",
            "FLAG_HOENN_WEEKLY_ERRAND_BUG_CLUB_WEEKLY")
ITEMS = ["LUCK_INCENSE", "LEFTOVERS", "SMOKE_BALL", "SHARP_BEAK", "SILVER_POWDER", "LUCKY_PUNCH", "MAX_REVIVE",
         "STAR_PIECE", "FRESH_WATER", "SODA_POP", "LEMONADE", "SITRUS_BERRY", "LUM_BERRY", "LEPPA_BERRY",
         "SHED_SHELL", "NET_BALL"]
C.update(item_ids(*["ITEM_" + i for i in ITEMS]))
I = lambda n: C["ITEM_" + n]
F = lambda n: C["FLAG_HOENN_ERRAND_" + n]
DOLLS = 9720            # offsetof(struct SaveBlock1, decorationDolls), 40 u8 slots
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




def edit_sub0(s_in, s_out, slot, fn):
    """Edit a party Pokémon's substruct 0 (fn(sec, offset)), checksum fixed."""
    base, raw, sec, subs, pers, otid = mon.read_mon(E, s_in, slot)
    i0 = mon.OFF[0][pers % 24] * 12
    fn(sec, i0)
    chk = sum(v + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
    key = pers ^ otid
    cmds = [f"loadstate {s_in}", f"w16 {base + 28:x} {chk}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def set_species(s_in, s_out, slot, species):
    def fn(sec, i0):
        struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
    return edit_sub0(s_in, s_out, slot, fn)


def set_ball(s_in, s_out, slot, ball):
    def fn(sec, i0):
        struct.pack_into("<H", sec, i0 + 10, (struct.unpack_from("<H", sec, i0 + 10)[0] & ~0x3f) | ball)
    return edit_sub0(s_in, s_out, slot, fn)


def dolls(state):
    sb1 = E.ptrs(state)[0]
    words = E.read_words(state, sb1 + DOLLS, 10)
    return [b for b in struct.pack("<10I", *words) if b]


def set_dolls(s_in, s_out, n):
    sb1 = E.ptrs(s_in)[0]
    cmds = [f"loadstate {s_in}"] + [f"w8 {sb1 + DOLLS + i:x} {(81 + i) if i < n else 0}" for i in range(40)]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_weekday(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss", "TUE")
s = E.set_battle_style(s, f"{OUT}/_4.ss")   # SET: no switch prompts
base = s

ONLY = {int(a) for a in sys.argv[1:]}
want = lambda n: not ONLY or n in ONLY

# 1. The MANSION manager's MEOWTH: asked by day, found in the GAME CORNER at night.
if want(1):
    s, t = talk_wander(base, "CeladonCity_Apartments_1F_hns", "CeladonCity_Apartments_1F_EventScript_Manager", "mgr_ask")
    check("manager asks about his MEOWTH", E.getflag(s, F("CELADON_MEOWTH_ASKED")))
    d = E.go(s, *map_of("CeladonCity_GameCorner_hns"), 16, 12, f"{OUT}/_gcday.ss")
    check("by day the MEOWTH isn't in the GAME CORNER", E.getflag(d, F("GAMECORNER_MEOWTH_HIDE")))
    n = E.set_hour(s, f"{OUT}/_gcn.ss", 22)
    s, t = talk(n, "CeladonCity_GameCorner_hns", 16, 11, "UP", "gc_meowth")
    check("at night the MEOWTH is there and goes home", E.getflag(s, F("GAMECORNER_MEOWTH_DONE")))
    s = E.set_hour(s, f"{OUT}/_gcd.ss", 12)
    s, t = talk_wander(s, "CeladonCity_Apartments_1F_hns", "CeladonCity_Apartments_1F_EventScript_Manager", "mgr_done", presses=14)
    check("manager: LUCK INCENSE", E.getflag(s, F("CELADON_MEOWTH_DONE")) and E.has_item(s, I("LUCK_INCENSE")))

# 2. The chef's eat-a-thon: a SNORLAX, weekly, LEFTOVERS the first time.
if want(2):
    s, t = talk(base, "CeladonCity_House1_hns", 8, 4, "RIGHT", "chef_ask")
    check("chef asks for a big eater", E.getflag(s, F("EATATHON_ASKED")) and not E.getflag(s, F("EATATHON_DONE")))
    p = set_species(s, f"{OUT}/_snorlax.ss", 4, 143)          # MILTANK -> SNORLAX
    s, t = talk(p, "CeladonCity_House1_hns", 8, 4, "RIGHT", "chef_win", keys=["A"] * 14)
    check("eat-a-thon: LEFTOVERS + berries", E.getflag(s, F("EATATHON_DONE")) and E.has_item(s, I("LEFTOVERS"))
          and E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_EATATHON"]))
    s2, t = talk(s, "CeladonCity_House1_hns", 8, 4, "RIGHT", "chef_again")
    check("eat-a-thon: once a week", E.getflag(s2, C["FLAG_HOENN_WEEKLY_ERRAND_EATATHON"]))

# 3. The perfumer wants to smell a GLOOM.
if want(3):
    s, t = talk_wander(base, "CeladonCity_Perfumer_hoenn", "CeladonCity_Perfumer_hoenn_EventScript_Npc0", "perf_ask")
    check("perfumer asks", E.getflag(s, F("PERFUMER_GLOOM_ASKED")))
    p = set_species(s, f"{OUT}/_gloom.ss", 5, 44)             # WOBBUFFET -> GLOOM
    s, t = talk_wander(p, "CeladonCity_Perfumer_hoenn", "CeladonCity_Perfumer_hoenn_EventScript_Npc0", "perf_done", presses=14)
    check("perfumer: SMOKE BALL", E.getflag(s, F("PERFUMER_GLOOM_DONE")) and E.has_item(s, I("SMOKE_BALL")))

# 4. The stock clerk's crate goes to the ROOF worker, once a day.
if want(4):
    s, t = talk_wander(base, "CeladonCity_DepartmentStore_RoofDay_hns", "CeladonDept6_EventScript_Youngster", "roof_early")
    check("ROOF worker before the crate: his own talk", not E.getflag(s, C["FLAG_HOENN_DAILY_ERRAND_ROOF_RESTOCK"]))
    s, t = talk_wander(s, "CeladonCity_StockHouse_hoenn", "CeladonCity_StockHouse_hoenn_EventScript_Npc0", "stock_ask")
    check("clerk hands over a crate", E.getflag(s, F("STOCK_CLERK_ASKED")))
    s, t = talk_wander(s, "CeladonCity_DepartmentStore_RoofDay_hns", "CeladonDept6_EventScript_Youngster", "roof_sign", presses=14)
    check("ROOF worker signs for it", E.getflag(s, C["FLAG_HOENN_DAILY_ERRAND_ROOF_RESTOCK"]))
    s, t = talk_wander(s, "CeladonCity_StockHouse_hoenn", "CeladonCity_StockHouse_hoenn_EventScript_Npc0", "stock_pay", presses=14)
    paid = any(E.has_item(s, I(x)) for x in ("FRESH_WATER", "SODA_POP", "LEMONADE"))
    check("clerk pays in drinks, once today", paid and E.getflag(s, C["FLAG_HOENN_DAILY_ERRAND_STOCK_CLERK"]))

# 5. The doll collector: 10 dolls, then 25.
if want(5):
    s, t = talk_wander(base, "SaffronCity_DollHouse_hoenn", "SaffronCity_DollHouse_hoenn_EventScript_Npc0", "doll_ask")
    check("doll collector asks", E.getflag(s, F("DOLLS_10_ASKED")) and not E.getflag(s, F("DOLLS_10_DONE")))
    p = set_dolls(s, f"{OUT}/_d10.ss", 10)
    s, t = talk_wander(p, "SaffronCity_DollHouse_hoenn", "SaffronCity_DollHouse_hoenn_EventScript_Npc0", "doll_10", presses=14)
    check("10 dolls: SEEDOT DOLL", E.getflag(s, F("DOLLS_10_DONE")) and 100 in dolls(s))
    p = set_dolls(s, f"{OUT}/_d25.ss", 25)
    s, t = talk_wander(p, "SaffronCity_DollHouse_hoenn", "SaffronCity_DollHouse_hoenn_EventScript_Npc0", "doll_25", presses=14)
    check("25 dolls: PORYGON DOLL", E.getflag(s, F("DOLLS_25_DONE")) and 139 in dolls(s))

# 6. The reporter: asks for stories (the debug save has few journal finds).
if want(6):
    s, t = talk_wander(base, "SaffronCity_ReporterHouse_hoenn", "SaffronCity_ReporterHouse_hoenn_EventScript_Npc0", "rep_ask")
    check("reporter asks, nothing paid yet", E.getflag(s, F("REPORTER_40_ASKED")) and not E.getflag(s, F("REPORTER_40_DONE")))

# 7. The WARDEN's granddaughter: a SAFARI BALL Pokémon.
if want(7):
    s, t = talk_wander(base, "FuchsiaCity_House2_hns", "FuchsiaCity_House2_EventScript_Granddaughter", "girl_ask")
    check("granddaughter asks", E.getflag(s, F("FUCHSIA_SAFARI_ASKED")) and not E.getflag(s, F("FUCHSIA_SAFARI_DONE")))
    p = set_ball(s, f"{OUT}/_safari.ss", 1, 23)               # MACHAMP in a SAFARI BALL
    s, t = talk_wander(p, "FuchsiaCity_House2_hns", "FuchsiaCity_House2_EventScript_Granddaughter", "girl_done", presses=14)
    check("granddaughter: LUCKY PUNCH + MAX REVIVE", E.getflag(s, F("FUCHSIA_SAFARI_DONE"))
          and E.has_item(s, I("LUCKY_PUNCH")) and E.has_item(s, I("MAX_REVIVE")))

# 8. ROUTE 16's SUPER NERD: a Pokémon that knows FLY (the debug PIDGEOT).
if want(8):
    s, t = talk_wander(base, "Route16_House_hns", "Route16FuchsiaSpeechHouse_EventScript_SuperNerd", "nerd", presses=14)
    check("SUPER NERD sees PIDGEOT's FLY: SHARP BEAK", E.getflag(s, F("ROUTE16_FLY_DONE")) and E.has_item(s, I("SHARP_BEAK")))

# 9. The BUG CLUB: three kinds of BUG to join, then a weekly meeting.
if want(9):
    def club(state, name, presses=14):
        """The leader is a hint NPC: every other talk is a hint line, so talk twice."""
        st, t = talk_wander(state, "Route6_BugClub_hoenn", "Route6_BugClub_hoenn_Npc0", name + "_a", presses)
        st, t2 = talk_wander(st, "Route6_BugClub_hoenn", "Route6_BugClub_hoenn_Npc0", name + "_b", presses)
        return st
    s = club(base, "club_ask")
    check("BUG CLUB leader asks", E.getflag(s, F("BUG_CLUB_JOIN_ASKED")) and not E.getflag(s, F("BUG_CLUB_JOIN_DONE")))
    p = set_species(s, f"{OUT}/_b1.ss", 1, 10)
    p = set_species(p, f"{OUT}/_b2.ss", 4, 13)
    p = set_species(p, f"{OUT}/_b3.ss", 5, 46)               # CATERPIE, WEEDLE, PARAS
    s = club(p, "club_join")
    check("joined the BUG CLUB: SILVER POWDER", E.getflag(s, F("BUG_CLUB_JOIN_DONE")) and E.has_item(s, I("SILVER_POWDER")))
    s = club(s, "club_week")
    check("weekly meeting: SHED SHELL or NET BALL",
          E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_BUG_CLUB_WEEKLY"])
          and (E.has_item(s, I("SHED_SHELL")) or E.has_item(s, I("NET_BALL"))))

# 10. Off CINNABAR: after VIRIDIAN's old man's tale, a garbled PORYGON once a week.
if want(10):
    s, t = talk(base, "CinnabarIsland_hns", 59, 22, "LEFT", "coast_early")
    check("the coast before the tale: just waves", not E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_CINNABAR_GLITCH"]))
    g = E.poke(base, f"{OUT}/_gramps.ss", flags_on=[F("COFFEE_GRAMPS_DONE")])
    s, t = talk(g, "CinnabarIsland_hns", 59, 22, "LEFT", "coast", keys=["A"] * 4, do_settle=False)
    s, inb = win(s, "glitch")
    check("the PORYGON beaten: STAR PIECE, done this week", not inb
          and E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_CINNABAR_GLITCH"]) and E.has_item(s, I("STAR_PIECE")))
    s, t = talk(s, "CinnabarIsland_hns", 59, 22, "LEFT", "coast_again")
    check("only once a week", not any("POKé" in x and "appeared" in x for x in t))

print("FAILURES:", FAIL or "none")
