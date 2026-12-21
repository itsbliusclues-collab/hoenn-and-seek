"""Sinnoh visitors: BARRY and PALMER (Dec 21; hoenn-docs/sinnoh-cameos-plan.md).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
BARRY waits on ROUTE 38, ROUTE 7 and ROUTE 102 once you hold 4 BADGES of that
region; beating him gives his gift and he's gone. After all three he's in the
BATTLE TOWER lobby (CHOICE BAND), then PALMER (LEFTOVERS). Shots + log in
~/emu/sinnoh_barry/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
from pt import Emu, map_of, resolve, spots_next_to
from hoenn_items import item_ids

OUT = "sinnoh_barry"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
REGIONS = [("JOHTO", "Route38_hns", (39, 19), "ITEM_QUICK_CLAW"),
           ("KANTO", "Route7_hns", (11, 12), "ITEM_PP_UP"),
           ("HOENN", "Route102", (21, 8), "ITEM_STAR_PIECE")]
TOWER = "BattleFrontier_BattleTowerLobby_hns"
NAMES = ["FLAG_SYS_GAME_CLEAR", "FLAG_HAS_MATCH_CALL", "FLAG_BADGE01_GET", "FLAG_BADGE02_GET",
         "FLAG_BADGE03_GET", "FLAG_BADGE04_GET", "FLAG_BADGE05_GET", "FLAG_BADGE06_GET",
         "FLAG_BADGE07_GET", "FLAG_BADGE08_GET", "FLAG_BADGE09_GET", "FLAG_BADGE10_GET",
         "FLAG_BADGE11_GET", "FLAG_BADGE12_GET", "FLAG_HOENN_STAMP_GYM_1", "FLAG_HOENN_STAMP_GYM_2",
         "FLAG_HOENN_STAMP_GYM_3", "FLAG_HOENN_STAMP_GYM_4", "FLAG_HOENN_BARRY_ALL_BEATEN",
         "FLAG_HOENN_HIDE_VISITOR_BARRY", "FLAG_HOENN_HIDE_VISITOR_PALMER",
         "FLAG_HOENN_MET_VISITOR_BARRY", "FLAG_HOENN_BEAT_VISITOR_BARRY",
         "FLAG_HOENN_MET_VISITOR_PALMER", "FLAG_HOENN_BEAT_VISITOR_PALMER"] + \
        [f"FLAG_HOENN_{k}_BARRY_{r}" for r, *_ in REGIONS for k in ("HIDE", "BEAT")]
C = resolve(*NAMES)
ITEMS = item_ids("ITEM_QUICK_CLAW", "ITEM_PP_UP", "ITEM_STAR_PIECE", "ITEM_CHOICE_BAND", "ITEM_LEFTOVERS")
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
    g, n = map_of(mapname)
    sx, sy, face = spots_next_to(mapname, *xy)[0]
    return E.go(state, g, n, sx, sy, f"{OUT}/{name}_go.ss"), face


def talk(st, face, name, presses=8):
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, wait=100, shots=f"{OUT}/{name}")
    show(name, t)
    return settle(out, name), t


def win(state, name, double=False):
    """Knock out everyone but the leads, keep the leads at 1 HP (written once in a
    double: re-writing a fainted battler hangs its faint animation)."""
    bm, ep = E.s("gBattleMons"), E.s("gEnemyParty")
    keep = (0, 3) if double else (0,)
    cmds = [f"loadstate {state}", "wait 700"] + [f"w16 {ep + 100 * i + 86:x} 0" for i in range(6) if i not in keep]
    if double:
        cmds += [f"w16 {bm + 136 * b + 42:x} 1" for b in (1, 3)]
        for _ in range(120):
            cmds += [f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    else:
        # once only: a recoil move can faint it mid-turn, and a re-write then hangs
        cmds += [f"w16 {bm + 136 + 42:x} 1"]
        for _ in range(120):
            cmds += [f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    cmds += [f"savestate {OUT}/{name}.ss", f"shot {OUT}/{name}.png"]
    E.run(cmds)
    return f"{OUT}/{name}.ss"


def battle_then_settle(state, face, name, double=False):
    t = E.talk(state, f"{OUT}/{name}.ss", face=face, presses=6, wait=100, shots=f"{OUT}/{name}")
    show(name, t)
    w = win(f"{OUT}/{name}.ss", f"{name}_won", double)
    t = E.talk(w, f"{OUT}/{name}_after.ss", presses=18, wait=100, shots=f"{OUT}/{name}_after")
    show(f"{name}_after", t)
    return settle(f"{OUT}/{name}_after.ss", f"{name}_after"), t


def day(state, name, wd, hour):
    s = E.set_weekday(state, f"{OUT}/{name}_d.ss", wd)
    return E.set_hour(s, f"{OUT}/{name}_h.ss", hour)



s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_SYS_GAME_CLEAR"]], flags_off=[C["FLAG_HAS_MATCH_CALL"]])
base = E.set_battle_style(s, f"{OUT}/_3.ss")

# Johto: hidden with 3 BADGES, out with 4 (the base save has the 8 JOHTO BADGES only)
few = E.poke(base, f"{OUT}/few.ss", flags_off=[C[f"FLAG_BADGE0{i}_GET"] for i in range(4, 9)])
o, _ = visit(few, "Route38_hns", (39, 19), "j_few")
check("JOHTO: not on ROUTE 38 with 3 JOHTO BADGES", E.getflag(o, C["FLAG_HOENN_HIDE_BARRY_JOHTO"]))
o, _ = visit(base, "Route102", (21, 8), "h_none")
check("HOENN: not on ROUTE 102 with no HOENN BADGES", E.getflag(o, C["FLAG_HOENN_HIDE_BARRY_HOENN"]))
o, _ = visit(base, "Route7_hns", (11, 12), "k_none")
check("KANTO: not on ROUTE 7 with no KANTO BADGES", E.getflag(o, C["FLAG_HOENN_HIDE_BARRY_KANTO"]))

cur = E.poke(base, f"{OUT}/stamps.ss", flags_on=[C[f"FLAG_HOENN_STAMP_GYM_{i}"] for i in range(1, 5)] +
           [C[f"FLAG_BADGE{i:02}_GET"] for i in range(9, 13)])
for region, mapname, xy, item in REGIONS:
    key = region.lower()
    st, face = visit(cur, mapname, xy, key)
    check(f"{region}: BARRY is out", not E.getflag(st, C[f"FLAG_HOENN_HIDE_BARRY_{region}"]))
    E.run([f"loadstate {st}", f"shot {OUT}/{key}_scene.png"])
    check(f"{region}: tower BARRY still hidden", E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_BARRY"]))
    r, t = battle_then_settle(st, face, f"{key}_battle")
    check(f"{region}: beaten", E.getflag(r, C[f"FLAG_HOENN_BEAT_BARRY_{region}"]))
    check(f"{region}: his gift", E.has_item(r, ITEMS[item]))
    o, _ = visit(r, mapname, xy, f"{key}_gone")
    check(f"{region}: gone afterwards", E.getflag(o, C[f"FLAG_HOENN_HIDE_BARRY_{region}"]))
    cur = r

g, n = map_of(TOWER)
st, face = visit(cur, TOWER, (21, 3), "tower")
# set on the next map load (HoennUpdateBarry), so read it after the visit
check("ALL_BEATEN after the third region", E.getflag(st, C["FLAG_HOENN_BARRY_ALL_BEATEN"]))
check("TOWER: BARRY is in the lobby", not E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_BARRY"]))
check("TOWER: PALMER not yet", E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_PALMER"]))
E.run([f"loadstate {st}", f"shot {OUT}/tower_scene.png"])
# the first talk goes straight into the battle once you hold the gate (VisitorFirst)
r, t = battle_then_settle(st, face, "tower_battle")
check("TOWER: first talk sets MET", E.getflag(r, C["FLAG_HOENN_MET_VISITOR_BARRY"]))
check("TOWER: BARRY beaten", E.getflag(r, C["FLAG_HOENN_BEAT_VISITOR_BARRY"]))
check("TOWER: CHOICE BAND", E.has_item(r, ITEMS["ITEM_CHOICE_BAND"]))
st, face = visit(r, TOWER, (23, 3), "palmer")
check("TOWER: PALMER came to watch", not E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_PALMER"]))
E.run([f"loadstate {st}", f"shot {OUT}/palmer_scene.png"])
r, t = battle_then_settle(st, face, "palmer_battle")
check("PALMER: first talk sets MET", E.getflag(r, C["FLAG_HOENN_MET_VISITOR_PALMER"]))
check("PALMER: beaten", E.getflag(r, C["FLAG_HOENN_BEAT_VISITOR_PALMER"]))
check("PALMER: LEFTOVERS", E.has_item(r, ITEMS["ITEM_LEFTOVERS"]))
E.run([f"loadstate {r}", f"shot {OUT}/palmer_after.png"])

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
