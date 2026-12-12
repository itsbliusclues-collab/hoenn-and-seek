"""2.3 stories, Kanto line 2 (LAVENDER): play each story through.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line2_run.py [families|marowak|maiden|all]
K8  FUJI's SUNDAY families: told by FUJI's granddaughter; on a SUNDAY the first
    family picks (FRIEND BALL) and is then at home in CELADON with that pick; a
    second SUNDAY family the same week isn't there; four weeks -> POWER BAND.
K9  MAROWAK: FUJI asks (after a family) -> night by FUJI's house -> the SOUL HOUSE
    stone -> the caretaker -> the RADIO TOWER shelf -> FUJI -> YES -> it joins.
K10 The maiden on ROUTE 12's pier at night -> caretaker -> VERMILION port letter
    -> back at night -> she fades, DUSK STONE + TM112, the GASTLY battle.
Screenshots + log in ~/emu/k2/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k2"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_FAMILIES_TOLD", "FLAG_HOENN_FAMILIES_DONE", "FLAG_HOENN_HIDE_FAMILY_VISIT_1",
            "FLAG_HOENN_HIDE_FAMILY_HOME_1", "FLAG_HOENN_HIDE_FAMILY_PET_1", "FLAG_HOENN_WEEKLY_FUJI_FAMILY",
            "VAR_HOENN_STORY_FAMILIES", "VAR_HOENN_FAMILY_PICKS", "VAR_HOENN_STORY_MAROWAK",
            "FLAG_HOENN_MAROWAK_JOINED", "FLAG_HOENN_HIDE_MAROWAK_HOME", "FLAG_HOENN_HIDE_MAROWAK_DOOR",
            "FLAG_HOENN_HIDE_MAROWAK_GRAVE", "FLAG_HOENN_MAIDEN_MET", "FLAG_HOENN_MAIDEN_KEEPER",
            "FLAG_HOENN_MAIDEN_LETTER", "FLAG_HOENN_MAIDEN_DONE", "FLAG_HOENN_HIDE_MAIDEN")
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def base_state(hour, tag):
    s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0{tag}.ss"), f"{OUT}/_1{tag}.ss")
    return E.set_hour(s, f"{OUT}/_2{tag}_{hour}.ss", hour)


def families():
    s = E.set_weekday(base_state(12, "f"), f"{OUT}/f_sat.ss", "SAT")
    t = talk_to(E, s, "LavenderTown_House1_hns", "Girl", f"{OUT}/f1.ss", presses=8, shots=f"{OUT}/fam_girl")
    show("granddaughter, SATURDAY", t)
    check("told", E.getflag(f"{OUT}/f1.ss", C["FLAG_HOENN_FAMILIES_TOLD"]))
    g, n = map_of("LavenderTown_House1_hns")
    s = E.go(f"{OUT}/f1.ss", g, n, 5, 6, f"{OUT}/f1b.ss")
    check("no family on a SATURDAY", E.getflag(s, C["FLAG_HOENN_HIDE_FAMILY_VISIT_1"]))
    s = E.set_weekday(f"{OUT}/f1.ss", f"{OUT}/f_sun.ss", "SUN")
    s = E.go(s, g, n, 5, 6, f"{OUT}/f2.ss")
    check("first family there on SUNDAY", not E.getflag(s, C["FLAG_HOENN_HIDE_FAMILY_VISIT_1"]))
    check("second family not yet", E.getflag(s, C["FLAG_HOENN_HIDE_FAMILY_VISIT_1"] + 1))
    # The old man: intro (3 pages), the menu, DOWN to CHANSEY, then the lines.
    keys = ["A"] * 5 + ["B", "DOWN", "A"] + ["A"] * 10
    t = talk_to_keys("LavenderTown_House1_hns", "FamilyVisit1", s, f"{OUT}/f3.ss", keys, f"{OUT}/fam_pick")
    show("old man picks", t)
    check("CHANSEY picked (pick 2)", E.getvar(f"{OUT}/f3.ss", C["VAR_HOENN_FAMILY_PICKS"]) == 2)
    check("one family done", E.getvar(f"{OUT}/f3.ss", C["VAR_HOENN_STORY_FAMILIES"]) == 1)
    check("FRIEND BALL", any("FRIEND BALL" in x for x in t))
    g2, n2 = map_of("LavenderTown_House1_hns")
    s = E.go(f"{OUT}/f3.ss", g2, n2, 5, 6, f"{OUT}/f4.ss")
    check("next family waits for next SUNDAY", E.getflag(s, C["FLAG_HOENN_HIDE_FAMILY_VISIT_1"] + 1))
    g3, n3 = map_of("CeladonCity_House2_hns")
    s = E.go(f"{OUT}/f3.ss", g3, n3, 9, 5, f"{OUT}/f5.ss")
    check("old man at home", not E.getflag(s, C["FLAG_HOENN_HIDE_FAMILY_HOME_1"]))
    check("with CHANSEY", not E.getflag(s, C["FLAG_HOENN_HIDE_FAMILY_PET_1"] + 1))
    check("not SLOWPOKE", E.getflag(s, C["FLAG_HOENN_HIDE_FAMILY_PET_1"]))
    E.run([f"loadstate {s}", "wait 30", f"shot {OUT}/fam_home.png"])
    t = talk_to(E, f"{OUT}/f5.ss", "CeladonCity_House2_hns", "FamilyHome1", f"{OUT}/f6.ss", presses=4)
    show("old man at home", t)
    check("CHANSEY line", any("CHANSEY" in x for x in t))
    # Weeks 2-4: the other three families take the first pick.
    s = f"{OUT}/f3.ss"
    for w in (2, 3, 4):
        s = E.next_week(s, f"{OUT}/fw{w}.ss")
        s = E.set_hour(s, f"{OUT}/fw{w}h.ss", 12)
        s = E.go(s, g, n, 5, 6, f"{OUT}/fw{w}g.ss")
        check(f"week {w}: family {w} there", not E.getflag(s, C["FLAG_HOENN_HIDE_FAMILY_VISIT_1"] + w - 1))
        t = talk_to_keys("LavenderTown_House1_hns", f"FamilyVisit{w}", s, f"{OUT}/fw{w}d.ss", ["A"] * 22,
                         f"{OUT}/fam_w{w}" if w == 4 else None)
        show(f"week {w}", t)
        s = f"{OUT}/fw{w}d.ss"
    check("four families", E.getvar(s, C["VAR_HOENN_STORY_FAMILIES"]) == 4)
    check("done (POWER BAND)", E.getflag(s, C["FLAG_HOENN_FAMILIES_DONE"]))
    return s


def talk_to_keys(map_name, match, state, out, keys, shots):
    from pt import objects, spots_next_to
    obj = next(o for o in objects(map_name) if match in str(o[4]))
    g, n = map_of(map_name)
    for px, py, key in spots_next_to(map_name, obj[2], obj[3]):
        s = E.go(state, g, n, px, py, "_talk_w.ss")
        t = E.talk(s, out, face=key, keys=keys, shots=shots)
        if t:
            return t
    return []


def marowak():
    s = E.poke(base_state(12, "m"), f"{OUT}/m0.ss", vars_={C["VAR_HOENN_STORY_FAMILIES"]: 1, C["VAR_HOENN_FAMILY_PICKS"]: 1})
    t = talk_to(E, s, "LavenderTown_SoulHouse_hns", "FujiJournal", f"{OUT}/m1.ss", presses=10, shots=f"{OUT}/mar_ask")
    show("FUJI asks", t)
    check("asked", E.getvar(f"{OUT}/m1.ss", C["VAR_HOENN_STORY_MAROWAK"]) == 1)
    s = E.set_hour(f"{OUT}/m1.ss", f"{OUT}/m1n.ss", 22)
    g, n = map_of("LavenderTown_hns")
    s = E.go(s, g, n, 5, 14, f"{OUT}/m2.ss")
    check("MAROWAK out by FUJI's house at night", not E.getflag(s, C["FLAG_HOENN_HIDE_MAROWAK_DOOR"]))
    check("not at home", E.getflag(s, C["FLAG_HOENN_HIDE_MAROWAK_HOME"]))
    # LAVENDER's night flavor lines ("...Huh?") can pop up on arrival: B them first.
    t = E.talk(s, f"{OUT}/m3.ss", keys=["B", "B", "B", "LEFT", "LEFT", "A", "A", "A", "A"], shots=f"{OUT}/mar_door")
    show("MAROWAK by the door", t)
    E.run([f"loadstate {OUT}/m3.ss", "wait 200", f"shot {OUT}/mar_door_gone.png"])
    check("followed", E.getvar(f"{OUT}/m3.ss", C["VAR_HOENN_STORY_MAROWAK"]) == 2)
    g, n = map_of("LavenderTown_SoulHouse_hns")
    s = E.go(f"{OUT}/m3.ss", g, n, 14, 13, f"{OUT}/m4.ss")
    check("MAROWAK at the stone", not E.getflag(s, C["FLAG_HOENN_HIDE_MAROWAK_GRAVE"]))
    t = E.talk(s, f"{OUT}/m5.ss", face="UP", presses=4, shots=f"{OUT}/mar_stone")
    show("the stone", t)
    check("stone seen", E.getvar(f"{OUT}/m5.ss", C["VAR_HOENN_STORY_MAROWAK"]) == 3)
    t = talk_to(E, f"{OUT}/m5.ss", "LavenderTown_SoulHouse_hns", "Teacher", f"{OUT}/m6.ss", presses=8)
    show("caretaker", t)
    check("book", E.getvar(f"{OUT}/m6.ss", C["VAR_HOENN_STORY_MAROWAK"]) == 4)
    g, n = map_of("LavenderTown_RadioStation_hns")
    s = E.go(f"{OUT}/m6.ss", g, n, 19, 4, f"{OUT}/m7.ss")
    t = E.talk(s, f"{OUT}/m8.ss", face="UP", presses=8, shots=f"{OUT}/mar_book")
    show("burial book", t)
    check("page found", E.getvar(f"{OUT}/m8.ss", C["VAR_HOENN_STORY_MAROWAK"]) == 5)
    keys = ["A"] * 14 + ["A"] + ["A"] * 12  # the truth, the offer, YES
    from pt import objects
    t = talk_to_keys("LavenderTown_SoulHouse_hns", "FujiJournal", f"{OUT}/m8.ss", f"{OUT}/m9.ss", keys, f"{OUT}/mar_truth")
    show("FUJI's truth", t)
    check("joined", E.getflag(f"{OUT}/m9.ss", C["FLAG_HOENN_MAROWAK_JOINED"]))
    check("done", E.getvar(f"{OUT}/m9.ss", C["VAR_HOENN_STORY_MAROWAK"]) == 6)
    check("HEAL BELL", any("HEAL BELL" in x for x in t))
    g, n = map_of("LavenderTown_SoulHouse_hns")
    s = E.go(f"{OUT}/m9.ss", g, n, 14, 13, f"{OUT}/m10.ss")
    t = E.talk(s, f"{OUT}/m11.ss", face="UP", presses=3)
    show("stone after", t)
    check("named stone", any("stood her" in x for x in t))


def maiden():
    s = base_state(12, "d")
    g, n = map_of("Route12_hns")
    s = E.go(s, g, n, 22, 23, f"{OUT}/d0.ss")
    check("no maiden by day", E.getflag(s, C["FLAG_HOENN_HIDE_MAIDEN"]))
    s = E.set_hour(s, f"{OUT}/d0n.ss", 23)
    s = E.go(s, g, n, 22, 23, f"{OUT}/d1.ss")
    check("maiden at night", not E.getflag(s, C["FLAG_HOENN_HIDE_MAIDEN"]))
    t = E.talk(s, f"{OUT}/d2.ss", face="RIGHT", presses=6, shots=f"{OUT}/maid_first")
    show("maiden", t)
    check("met", E.getflag(f"{OUT}/d2.ss", C["FLAG_HOENN_MAIDEN_MET"]))
    t = talk_to(E, f"{OUT}/d2.ss", "LavenderTown_SoulHouse_hns", "Teacher", f"{OUT}/d3.ss", presses=10)
    show("caretaker", t)
    check("keeper", E.getflag(f"{OUT}/d3.ss", C["FLAG_HOENN_MAIDEN_KEEPER"]))
    t = talk_to(E, f"{OUT}/d3.ss", "VermilionCity_PortInside_hns", "VermilionPortIndoor_EventScript_Teacher", f"{OUT}/d4.ss", presses=9, shots=f"{OUT}/maid_port")
    show("port", t)
    check("letter", E.getflag(f"{OUT}/d4.ss", C["FLAG_HOENN_MAIDEN_LETTER"]))
    s = E.go(f"{OUT}/d4.ss", g, n, 22, 23, f"{OUT}/d5.ss")
    t = E.talk(s, f"{OUT}/d6.ss", face="RIGHT", presses=24, shots=f"{OUT}/maid_end")
    show("letter read", t)
    check("done", E.getflag(f"{OUT}/d6.ss", C["FLAG_HOENN_MAIDEN_DONE"]))
    check("TM112", any("PAIN" in x for x in t))
    bt, still = E.fight(f"{OUT}/d6.ss", f"{OUT}/d7.ss", rounds=40, shots=f"{OUT}/maid_battle")
    show("GASTLY battle", bt)
    check("battle over", not still)


which = sys.argv[1] if len(sys.argv) > 1 else "all"
if which in ("families", "all"):
    families()
if which in ("marowak", "all"):
    marowak()
if which in ("maiden", "all"):
    maiden()
print("FAILURES:", FAIL or "none")
