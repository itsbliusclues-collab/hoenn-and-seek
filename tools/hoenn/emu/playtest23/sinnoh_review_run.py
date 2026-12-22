"""Sinnoh visitors, the review's fixes (Dec 22; hoenn-docs/notes/sinnoh-visitors.md).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Each check fails on PR #374's own build and passes since:
- BARRY waits in one region at a time (JOHTO, KANTO, HOENN), as his lines say,
  even when you already hold four BADGES in all three.
- ZOEY's first win with a full ITEMS pocket: her ZOOM LENS isn't lost, the win
  just doesn't count as the first.
- PROF. ROWAN, talked to again right after his gift, says goodbye instead of
  sending you to OAK's lab.
Shots + log in ~/emu/sinnoh_review/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
from pt import Emu, SB2_ENCRYPTION_KEY, map_of, resolve, spots_next_to
from hoenn_items import item_ids

OUT = "sinnoh_review"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
REGIONS = ("JOHTO", "KANTO", "HOENN")
C = resolve("FLAG_SYS_GAME_CLEAR", "FLAG_HAS_MATCH_CALL", "FLAG_IS_KANTO_CHAMPION", "FLAG_DISABLE_TRAINERS",
            "FLAG_HOENN_STAMP_WALLACE", "FLAG_HOENN_MET_VISITOR_DAWN", "FLAG_HOENN_MET_ZOEY",
            "FLAG_HOENN_BEAT_ZOEY", "FLAG_HOENN_MET_ROWAN", "FLAG_HOENN_ROWAN_GIFT_GIVEN",
            "VAR_HOENN_ROWAN", "VAR_HOENN_ZOEY_WEEK",
            *[f"FLAG_BADGE{i:02}_GET" for i in range(9, 13)],
            *[f"FLAG_HOENN_STAMP_GYM_{i}" for i in range(1, 5)],
            *[f"FLAG_HOENN_{k}_BARRY_{r}" for k in ("HIDE", "BEAT") for r in REGIONS])
ITEMS = item_ids("ITEM_ZOOM_LENS", "ITEM_NUGGET")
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
    E.run([f"loadstate {state}"] + ["press B 4", "wait 40"] * 10 + [f"savestate {out}"])
    return out


def visit(state, mapname, xy, name):
    sx, sy, face = spots_next_to(mapname, *xy)[0]
    return E.go(state, *map_of(mapname), sx, sy, f"{OUT}/{name}_go.ss"), face


def talk(st, face, name, presses):
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, wait=100, shots=f"{OUT}/{name}")
    show(name, t)
    return out, t


def win(state, name):
    """The foe's lead at 1 HP (written once), the rest fainted, then attack."""
    bm, ep = E.s("gBattleMons"), E.s("gEnemyParty")
    cmds = [f"loadstate {state}", "wait 700"] + [f"w16 {ep + 100 * i + 86:x} 0" for i in range(1, 6)]
    cmds += [f"w16 {bm + 136 + 42:x} 1"]
    for _ in range(120):
        cmds += [f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    E.run(cmds + [f"savestate {OUT}/{name}.ss", f"shot {OUT}/{name}.png"])
    return f"{OUT}/{name}.ss"


def fill_items(s_in, s_out):
    """Every free slot of the ITEMS pocket gets a NUGGET, 99 to a slot (a full stack
    takes no more)."""
    key = E.read_words(s_in, E.read_words(s_in, E.s("gSaveBlock2Ptr"), 1)[0] + SB2_ENCRYPTION_KEY, 1)[0] & 0xFFFF
    slots, cap = E.read_words(s_in, E.s("gBagPockets"), 2)
    words = E.read_words(s_in, slots, cap & 0x3FF)
    cmds = [f"loadstate {s_in}"]
    for k, w in enumerate(words):
        if w & 0xFFFF == 0:
            cmds += [f"w16 {slots + 4 * k:x} {ITEMS['ITEM_NUGGET']}", f"w16 {slots + 4 * k + 2:x} {99 ^ key}"]
    E.run(cmds + ["wait 2", f"savestate {s_out}"])
    return s_out


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/_2.ss", flags_off=[C["FLAG_HAS_MATCH_CALL"]],
           flags_on=[C[n] for n in ("FLAG_SYS_GAME_CLEAR", "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_STAMP_WALLACE",
                                    "FLAG_DISABLE_TRAINERS")])
s = E.set_battle_style(s, f"{OUT}/_3.ss")
s = E.set_hour(s, f"{OUT}/_4.ss", 12)

# BARRY: four BADGES everywhere, one region at a time.
b = E.poke(s, f"{OUT}/badges.ss", flags_on=[C[f"FLAG_BADGE{i:02}_GET"] for i in range(9, 13)] +
           [C[f"FLAG_HOENN_STAMP_GYM_{i}"] for i in range(1, 5)])
for n in range(4):
    st = E.poke(b, f"{OUT}/barry{n}.ss", flags_on=[C[f"FLAG_HOENN_BEAT_BARRY_{r}"] for r in REGIONS[:n]]) if n else b
    st = E.go(st, *map_of("NewBarkTown_hns"), 12, 12, f"{OUT}/barry{n}_go.ss")
    out = [r for r in REGIONS if not E.getflag(st, C[f"FLAG_HOENN_HIDE_BARRY_{r}"])]
    check(f"BARRY: beaten in {n} region(s), waits in {out}", out == list(REGIONS[n:n + 1]))

# ZOEY with no room for the ZOOM LENS.
z = E.poke(s, f"{OUT}/z0.ss", flags_on=[C["FLAG_HOENN_MET_VISITOR_DAWN"], C["FLAG_HOENN_MET_ZOEY"]])
z, face = visit(fill_items(z, f"{OUT}/z1.ss"), "LilycoveCity_ContestHall_hoenn", (23, 26), "zoey")
z, _ = talk(z, face, "zoey_challenge", 4)
z, t = talk(win(z, "zoey_won"), None, "zoey_after", 10)
z = settle(z, "zoey_after")
check("ZOEY: the battle was won (week used)", E.getvar(z, C["VAR_HOENN_ZOEY_WEEK"]) & 0x8000)
check("ZOEY: no ZOOM LENS with a full pocket", not E.has_item(z, ITEMS["ITEM_ZOOM_LENS"]))
check("ZOEY: the first win is still to come", not E.getflag(z, C["FLAG_HOENN_BEAT_ZOEY"]))
check("ZOEY: doesn't explain a lens you didn't get", not any("sharpens" in x for x in t))

# ROWAN after his gift: all three labs done (bits 0-5 of VAR_HOENN_ROWAN).
r = E.poke(s, f"{OUT}/r0.ss", flags_on=[C["FLAG_HOENN_MET_ROWAN"]], vars_={C["VAR_HOENN_ROWAN"]: 0x3F})
r, face = visit(r, "LittlerootTown_ProfessorBirchsLab", (4, 2), "rowan")
r, _ = talk(r, face, "rowan_gift", 14)
r = settle(r, "rowan_gift")
check("ROWAN: gift given", E.getflag(r, C["FLAG_HOENN_ROWAN_GIFT_GIVEN"]))
r, t = talk(r, None, "rowan_again", 5)
check("ROWAN: says goodbye again", any("go home" in x for x in t))
check("ROWAN: doesn't send you to OAK's lab", not any("OAK" in x for x in t))

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
