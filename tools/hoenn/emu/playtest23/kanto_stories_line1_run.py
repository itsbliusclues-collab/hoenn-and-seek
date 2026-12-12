"""2.3 stories, Kanto line 1 (CELADON/SAFFRON): play each story through.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line1_run.py [ditto|hypno|schools|eevee|all]
K19 COPYCAT's DITTO: one face, then the other four -> METAL POWDER + TM123.
K20 HYPNO's naptime (10 PM): a sleepwalker won't wake, beat the father, wake the
three, the father's TM105; day: nobody's out.
K22 Two schools (SABRINA beaten): the four students, then the meeting at the
DOJO MASTER's house -> BLACK BELT + TM109.
K17 EEVEE brothers: TOMMY at home -> ROUTE 7 -> the partner double -> the eldest's
EVERSTONE + EVIOLITE. Screenshots + log in ~/emu/k1/."""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, battle_npc, talk_to
import mon

OUT = "k1"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_DITTO_TOLD", "FLAG_HOENN_DITTO_DONE", "FLAG_HOENN_DITTO_SAW_FIRST",
            "FLAG_HOENN_HYPNO_TOLD", "FLAG_HOENN_HYPNO_DONE", "FLAG_HOENN_HYPNO_WOKE_1", "FLAG_HOENN_HYPNO_WOKE_2",
            "FLAG_HOENN_HYPNO_WOKE_3", "FLAG_HOENN_HIDE_HYPNO_FATHER", "FLAG_HOENN_HIDE_HYPNO_KID_1",
            "FLAG_HOENN_SCHOOLS_TOLD", "FLAG_HOENN_SCHOOLS_DONE", "FLAG_HOENN_HIDE_SCHOOLS_STREET",
            "FLAG_HOENN_HIDE_SCHOOLS_MEETING", "FLAG_DEFEATED_SAFFRON_GYM",
            "VAR_HOENN_STORY_EEVEE", "FLAG_HOENN_EEVEE_DONE", "FLAG_HOENN_HIDE_EEVEE_ROUTE7",
            "FLAG_HOENN_HIDE_EEVEE_YOUNGEST_HOME", "FLAG_HOENN_HIDE_EEVEE_MIDDLE_HOME",
            "SPECIES_MR_MIME", "SPECIES_SNORLAX", "SPECIES_GENGAR", "SPECIES_WIGGLYTUFF", "SPECIES_MACHAMP")
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def set_species(s_in, s_out, slot, species):
    """Change a party Pokemon's species (substruct 0, checksum fixed)."""
    base, raw, sec, subs, pers, otid = mon.read_mon(E, s_in, slot)
    i0 = mon.OFF[0][pers % 24] * 12
    old = struct.unpack_from("<H", sec, i0)[0]
    struct.pack_into("<H", sec, i0, (old & ~0x7ff) | species)
    chk = 0
    for i in range(12):
        v = struct.unpack_from("<I", sec, i * 4)[0]
        chk += v + (v >> 16)
    key = pers ^ otid
    cmds = [f"loadstate {s_in}", f"w16 {base + 28:x} {chk & 0xffff}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {struct.unpack_from('<I', sec, i * 4)[0] ^ key}" for i in range(12)]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def base_state(hour):
    s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    return E.set_hour(s, f"{OUT}/_2_{hour}.ss", hour)


def ditto():
    s = base_state(12)
    # The base party has MACHAMP (slot 1) and no other face on the list.
    t = talk_to(E, s, "SaffronCity_CopyCatsHouse_2F_hns", "CopycatDitto", f"{OUT}/d1.ss", presses=10, shots=f"{OUT}/ditto1")
    show("DITTO, first talk (MACHAMP in the party)", t)
    check("DITTO told", E.getflag(f"{OUT}/d1.ss", C["FLAG_HOENN_DITTO_TOLD"]))
    check("MACHAMP's face seen", E.getflag(f"{OUT}/d1.ss", C["FLAG_HOENN_DITTO_SAW_FIRST"] + 3))
    check("not done yet", not E.getflag(f"{OUT}/d1.ss", C["FLAG_HOENN_DITTO_DONE"]))
    t = talk_to(E, f"{OUT}/d1.ss", "SaffronCity_CopyCatsHouse_2F_hns", "CopycatDitto", f"{OUT}/d2.ss", presses=6)
    show("DITTO, again with nothing new", t)
    check("no new face line", any("see a face" in x for x in t))
    s = f"{OUT}/d2.ss"
    for slot, sp in ((2, "SPECIES_MR_MIME"), (3, "SPECIES_SNORLAX"), (4, "SPECIES_GENGAR"), (5, "SPECIES_WIGGLYTUFF")):
        s = set_species(s, f"{OUT}/d_sp{slot}.ss", slot, C[sp])
    t = talk_to(E, s, "SaffronCity_CopyCatsHouse_2F_hns", "CopycatDitto", f"{OUT}/d3.ss", presses=22, shots=f"{OUT}/ditto3")
    show("DITTO, four more faces", t)
    check("DITTO done", E.getflag(f"{OUT}/d3.ss", C["FLAG_HOENN_DITTO_DONE"]))
    check("TM123 given", any("MAGIC COAT" in x for x in t))
    t = talk_to(E, f"{OUT}/d3.ss", "SaffronCity_CopyCatsHouse_2F_hns", "CopycatDitto", f"{OUT}/d4.ss", presses=4)
    show("DITTO after", t)


def hypno():
    s = base_state(12)
    g, n = map_of("SaffronCity_hns")
    s = E.go(s, g, n, 22, 33, f"{OUT}/h_day.ss")
    check("by day: father hidden", E.getflag(s, C["FLAG_HOENN_HIDE_HYPNO_FATHER"]))
    s = E.set_hour(s, f"{OUT}/h_n.ss", 22)
    s = E.go(s, g, n, 22, 33, f"{OUT}/h_night.ss")
    check("at night: father out", not E.getflag(s, C["FLAG_HOENN_HIDE_HYPNO_FATHER"]))
    check("at night: kid 1 out", not E.getflag(s, C["FLAG_HOENN_HIDE_HYPNO_KID_1"]))
    E.steps(s, f"{OUT}/h_shot.ss", [("wait", 30), ("shot", f"{OUT}/hypno_street.png")])
    t = talk_to(E, s, "SaffronCity_hns", "HypnoKid1", f"{OUT}/h1.ss", presses=5, shots=f"{OUT}/hypno_kid")
    show("a sleepwalker, before the battle", t)
    check("told", E.getflag(f"{OUT}/h1.ss", C["FLAG_HOENN_HYPNO_TOLD"]))
    check("kid 1 not woken yet", not E.getflag(f"{OUT}/h1.ss", C["FLAG_HOENN_HYPNO_WOKE_1"]))
    t, won = battle_npc(E, f"{OUT}/h1.ss", "SaffronCity_hns", 26, 33, f"{OUT}/h2.ss", pre=8, post=8, shots=f"{OUT}/hypno_father")
    show("the father's battle", t)
    check("beat the father", won)
    s = f"{OUT}/h2.ss"
    t = talk_to(E, s, "SaffronCity_hns", "HypnoFather", f"{OUT}/h2b.ss", presses=4)
    show("father, kids still out", t)
    for k in (1, 2, 3):
        t = talk_to(E, s, "SaffronCity_hns", f"HypnoKid{k}", f"{OUT}/h3_{k}.ss", presses=5)
        show(f"wake kid {k}", t)
        s = f"{OUT}/h3_{k}.ss"
        check(f"kid {k} woken", E.getflag(s, C[f"FLAG_HOENN_HYPNO_WOKE_{k}"]))
    t = talk_to(E, s, "SaffronCity_hns", "HypnoFather", f"{OUT}/h4.ss", presses=10, shots=f"{OUT}/hypno_thanks")
    show("father's thanks", t)
    check("done", E.getflag(f"{OUT}/h4.ss", C["FLAG_HOENN_HYPNO_DONE"]))
    s = E.go(f"{OUT}/h4.ss", g, n, 22, 33, f"{OUT}/h5.ss")
    check("father gone next night", E.getflag(s, C["FLAG_HOENN_HIDE_HYPNO_FATHER"]))


def schools():
    s = base_state(12)
    g, n = map_of("SaffronCity_hns")
    s = E.go(s, g, n, 48, 17, f"{OUT}/s0.ss")
    check("before SABRINA: no students", E.getflag(s, C["FLAG_HOENN_HIDE_SCHOOLS_STREET"]))
    s = E.poke(s, f"{OUT}/s1.ss", flags_on=[C["FLAG_DEFEATED_SAFFRON_GYM"]])
    s = E.go(s, g, n, 48, 17, f"{OUT}/s2.ss")
    check("after SABRINA: students out", not E.getflag(s, C["FLAG_HOENN_HIDE_SCHOOLS_STREET"]))
    E.steps(s, f"{OUT}/s_shot.ss", [("wait", 30), ("shot", f"{OUT}/schools_street.png")])
    for i, (x, y) in enumerate(((44, 15), (46, 16), (51, 15), (49, 16))):
        t, won = battle_npc(E, s, "SaffronCity_hns", x, y, f"{OUT}/s3_{i}.ss", pre=8, post=8, shots=f"{OUT}/school{i}" if i == 0 else None)
        show(f"student {i}", t)
        check(f"beat student {i}", won)
        s = f"{OUT}/s3_{i}.ss"
    check("told", E.getflag(s, C["FLAG_HOENN_SCHOOLS_TOLD"]))
    gd, nd = map_of("SaffronCity_DojoMaster_hoenn")
    s = E.go(s, gd, nd, 5, 5, f"{OUT}/s4.ss")
    check("meeting out", not E.getflag(s, C["FLAG_HOENN_HIDE_SCHOOLS_MEETING"]))
    E.steps(s, f"{OUT}/s_shot2.ss", [("wait", 30), ("shot", f"{OUT}/schools_meeting.png")])
    t = talk_to(E, s, "SaffronCity_DojoMaster_hoenn", "EventScript_Npc2", f"{OUT}/s5.ss", presses=20, shots=f"{OUT}/meeting")
    show("the meeting", t)
    check("done", E.getflag(f"{OUT}/s5.ss", C["FLAG_HOENN_SCHOOLS_DONE"]))


def eevee():
    s = base_state(12)
    t = talk_to(E, s, "CeladonCity_Apartments_2F_hns", "EeveeEldest", f"{OUT}/e0.ss", presses=6, shots=f"{OUT}/eevee_eldest")
    show("eldest, before", t)
    t = talk_to(E, f"{OUT}/e0.ss", "CeladonCity_Apartments_2F_hns", "EeveeYoungest", f"{OUT}/e1.ss", presses=12, shots=f"{OUT}/eevee_tommy")
    show("TOMMY at home", t)
    check("state 1", E.getvar(f"{OUT}/e1.ss", C["VAR_HOENN_STORY_EEVEE"]) == 1)
    g, n = map_of("Route7_hns")
    s = E.go(f"{OUT}/e1.ss", g, n, 5, 10, f"{OUT}/e2.ss")
    check("ROUTE 7 scene out", not E.getflag(s, C["FLAG_HOENN_HIDE_EEVEE_ROUTE7"]))
    E.steps(s, f"{OUT}/e_shot.ss", [("wait", 30), ("shot", f"{OUT}/eevee_route7.png")])
    # TOMMY: YES, then the half-party menu opens on CANCEL: UP, UP, LEFT to the
    # first Pokemon, then ENTRY on three of them (the menu confirms by itself).
    s = E.go(s, g, n, 5, 9, f"{OUT}/e3.ss")
    t = E.talk(s, f"{OUT}/e4.ss", face="UP", keys=["A"] * 4, wait=100)
    show("TOMMY on ROUTE 7", t)
    E.talk(f"{OUT}/e4.ss", f"{OUT}/e5.ss", keys=["UP", "UP", "LEFT", "A", "A", "RIGHT", "A", "A", "DOWN", "A", "A"], wait=50)
    E.steps(f"{OUT}/e5.ss", f"{OUT}/e6.ss", [("wait", 400)])
    t, still = E.fight(f"{OUT}/e6.ss", f"{OUT}/e7.ss", rounds=30, shots=f"{OUT}/eevee_battle", every=5)
    s, k = f"{OUT}/e7.ss", 0
    while still and k < 10:
        E.unstick_party(s)
        t2, still = E.fight(s, f"{OUT}/e7.ss", rounds=12)
        t += t2; k += 1
    show("the partner double", t)
    check("won the double", not still and E.getvar(s, C["VAR_HOENN_STORY_EEVEE"]) == 2)
    species = [mon.info(E, s, i)["species"] for i in range(6)]
    check("party back to six", 0 not in species)
    show("after the double", E.talk(s, f"{OUT}/e8.ss", keys=["A"] * 6, wait=90, shots=f"{OUT}/eevee_won"))
    check("ROUTE 7 scene gone", E.getflag(f"{OUT}/e8.ss", C["FLAG_HOENN_HIDE_EEVEE_ROUTE7"]))
    t = talk_to(E, f"{OUT}/e8.ss", "CeladonCity_Apartments_2F_hns", "EeveeEldest", f"{OUT}/e9.ss", presses=16, shots=f"{OUT}/eevee_reward")
    show("the eldest's reward", t)
    check("done", E.getflag(f"{OUT}/e9.ss", C["FLAG_HOENN_EEVEE_DONE"]))
    check("middle brothers home", not E.getflag(f"{OUT}/e9.ss", C["FLAG_HOENN_HIDE_EEVEE_MIDDLE_HOME"]))
    E.steps(f"{OUT}/e9.ss", f"{OUT}/e10.ss", [("B", 4), ("wait", 60), ("shot", f"{OUT}/eevee_home.png")])


if __name__ == "__main__":
    which = sys.argv[1] if len(sys.argv) > 1 else "all"
    for name, fn in (("ditto", ditto), ("hypno", hypno), ("schools", schools), ("eevee", eevee)):
        if which in (name, "all"):
            fn()
    print("FAILURES:", FAIL if FAIL else "none")
