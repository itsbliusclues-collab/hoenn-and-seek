"""Sinnoh visitors: LOOKER and CHARON (Dec 21; hoenn-docs/sinnoh-cameos-plan.md).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
LOOKER turns up in each region's last JENNY city once her five cases there are
done (trackers poked to 20): BLACKTHORN, then VIRIDIAN, then PACIFIDLOG. Each
sighting moves VAR_HOENN_LOOKER on and he walks off. Then CHARON waits in the
MAGMA HIDEOUT 4F; beating him brings LOOKER and JENNY for the arrest, and
LOOKER gives 2 PP MAX and an ABILITY CAPSULE. Shots + log in ~/emu/sinnoh_looker/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
from pt import Emu, map_of, resolve, spots_next_to
from hoenn_items import item_ids

OUT = "sinnoh_looker"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
SIGHTS = [("JOHTO", "BlackthornCity_hns", (24, 43), 1),
          ("KANTO", "ViridianCity_hns", (44, 17), 2),
          ("HOENN", "PacifidlogTown", (11, 16), 3)]
HIDEOUT = "MagmaHideout_4F"
NAMES = ["FLAG_HAS_MATCH_CALL", "VAR_HOENN_LOOKER", "FLAG_HOENN_HIDE_CHARON",
         "FLAG_HOENN_HIDE_LOOKER_HIDEOUT", "FLAG_DISABLE_TRAINERS"] + \
        [f"FLAG_HOENN_HIDE_LOOKER_{r}" for r, *_ in SIGHTS] + \
        [f"VAR_HOENN_JENNY_{r}" for r, *_ in SIGHTS]
C = resolve(*NAMES)
ITEMS = item_ids("ITEM_PP_MAX", "ITEM_ABILITY_CAPSULE")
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


def visit(state, mapname, xy, name, pick=None):
    g, n = map_of(mapname)
    spots = spots_next_to(mapname, *xy)
    sx, sy, face = pick if pick else spots[0]
    return E.go(state, g, n, sx, sy, f"{OUT}/{name}_go.ss"), face


def talk(st, face, name, presses=10):
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, wait=100, shots=f"{OUT}/{name}")
    show(name, t)
    return settle(out, name), t


def win(state, name):
    bm, ep = E.s("gBattleMons"), E.s("gEnemyParty")
    cmds = [f"loadstate {state}", "wait 700"] + [f"w16 {ep + 100 * i + 86:x} 0" for i in range(1, 6)]
    cmds += [f"w16 {bm + 136 + 42:x} 1"]
    for _ in range(120):
        cmds += [f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    cmds += [f"savestate {OUT}/{name}.ss", f"shot {OUT}/{name}.png"]
    E.run(cmds)
    return f"{OUT}/{name}.ss"


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/_2.ss", flags_off=[C["FLAG_HAS_MATCH_CALL"]], flags_on=[C["FLAG_DISABLE_TRAINERS"]])
s = E.set_battle_style(s, f"{OUT}/_3.ss")
s = E.set_hour(s, f"{OUT}/_4.ss", 12)

o, _ = visit(s, SIGHTS[0][1], SIGHTS[0][2], "early")
check("BLACKTHORN: no LOOKER before JOHTO's cases are done", E.getflag(o, C["FLAG_HOENN_HIDE_LOOKER_JOHTO"]))
cur = E.poke(s, f"{OUT}/jenny.ss", vars_={C[f"VAR_HOENN_JENNY_{r}"]: 20 for r, *_ in SIGHTS})

for i, (region, mapname, xy, stage) in enumerate(SIGHTS):
    key = region.lower()
    st, face = visit(cur, mapname, xy, key, pick=(11, 17, "UP") if region == "HOENN" else None)
    check(f"{region}: LOOKER here", not E.getflag(st, C[f"FLAG_HOENN_HIDE_LOOKER_{region}"]))
    for j, (other, *_) in enumerate(SIGHTS):
        if j > i:
            check(f"{region}: not yet in {other}", E.getflag(st, C[f"FLAG_HOENN_HIDE_LOOKER_{other}"]))
    E.run([f"loadstate {st}", f"shot {OUT}/{key}_scene.png"])
    st, t = talk(st, face, f"{key}_looker", presses=14)
    check(f"{region}: LOOKER talks", len(t) > 0)
    check(f"{region}: hunt moves on", E.getvar(st, C["VAR_HOENN_LOOKER"]) == stage)
    o, _ = visit(st, mapname, xy, f"{key}_gone")
    check(f"{region}: LOOKER gone after", E.getflag(o, C[f"FLAG_HOENN_HIDE_LOOKER_{region}"]))
    cur = st

st, face = visit(cur, HIDEOUT, (16, 21), "hideout", pick=(17, 21, "LEFT"))
check("CHARON in the MAGMA HIDEOUT", not E.getflag(st, C["FLAG_HOENN_HIDE_CHARON"]))
E.run([f"loadstate {st}", f"shot {OUT}/hideout_scene.png"])
t = E.talk(st, f"{OUT}/charon.ss", face=face, presses=5, wait=100, shots=f"{OUT}/charon")
show("charon", t)
w = win(f"{OUT}/charon.ss", "charon_won")
t = E.talk(w, f"{OUT}/charon_after.ss", presses=30, wait=100, shots=f"{OUT}/charon_after")
show("charon_after", t)
st = settle(f"{OUT}/charon_after.ss", "charon_after")
check("hunt done", E.getvar(st, C["VAR_HOENN_LOOKER"]) == 5)
check("2 PP MAX", E.has_item(st, ITEMS["ITEM_PP_MAX"]))
check("ABILITY CAPSULE", E.has_item(st, ITEMS["ITEM_ABILITY_CAPSULE"]))
E.run([f"loadstate {st}", f"shot {OUT}/hideout_after.png"])
o, _ = visit(st, HIDEOUT, (16, 21), "hideout_again", pick=(17, 21, "LEFT"))
check("CHARON gone", E.getflag(o, C["FLAG_HOENN_HIDE_CHARON"]))
check("LOOKER gone", E.getflag(o, C["FLAG_HOENN_HIDE_LOOKER_HIDEOUT"]))

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
