"""Sinnoh visitors: PROF. ROWAN, LUCAS and DAWN (Dec 21; hoenn-docs/sinnoh-cameos-plan.md).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
The trio tours ELM's lab (after the JOHTO title), OAK's (KANTO title, ELM's
done) and BIRCH's (WALLACE, OAK's done). In each, LUCAS battles you, then asks
to see an evolution of the lab's kind (BLISSEY by friendship, MACHAMP by
trade, a GLISCOR rewritten into the party for HOENN) and gives his item.
After the third, ROWAN gives an EVERSTONE and a DAWN STONE, and DAWN moves to
LILYCOVE's CONTEST LOBBY. Shots + log in ~/emu/sinnoh_rowan/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
from pt import Emu, map_of, resolve, spots_next_to
from hoenn_items import item_ids
import mon

OUT = "sinnoh_rowan"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
# From the tile LUCAS is talked from (the first free side) to DAWN's side.
DAWN_WALK = {"JOHTO": ("R", "UP"), "KANTO": ("RDD", "LEFT"), "HOENN": ("LL", "UP")}
LABS = [("JOHTO", "NewBarkTown_Lab_hns", (2, 6), (3, 6), (4, 6), "ITEM_SOOTHE_BELL"),
        ("KANTO", "PalletTown_Lab_hns", (16, 14), (17, 14), (17, 15), "ITEM_METAL_COAT"),
        ("HOENN", "LittlerootTown_ProfessorBirchsLab", (4, 2), (5, 2), (3, 2), "ITEM_RAZOR_FANG")]
LOBBY = "LilycoveCity_ContestLobby_hoenn"
NAMES = ["FLAG_SYS_GAME_CLEAR", "FLAG_HAS_MATCH_CALL", "FLAG_IS_KANTO_CHAMPION",
         "FLAG_HOENN_STAMP_WALLACE", "FLAG_HOENN_MET_ROWAN", "FLAG_HOENN_ROWAN_GIFT_GIVEN",
         "FLAG_HOENN_HIDE_VISITOR_DAWN", "VAR_HOENN_ROWAN", "SPECIES_GLISCOR"] + \
        [f"FLAG_HOENN_HIDE_ROWAN_{r}" for r, *_ in LABS] + \
        [f"FLAG_HOENN_ROWAN_DONE_{r}" for r, *_ in LABS]
C = resolve(*NAMES)
ITEMS = item_ids("ITEM_SOOTHE_BELL", "ITEM_METAL_COAT", "ITEM_RAZOR_FANG",
                 "ITEM_EVERSTONE", "ITEM_DAWN_STONE")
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
    sx, sy, face = [s for s in spots_next_to(mapname, *xy)][0]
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


def battle(state, face, name):
    t = E.talk(state, f"{OUT}/{name}.ss", face=face, presses=6, wait=100, shots=f"{OUT}/{name}")
    show(name, t)
    w = win(f"{OUT}/{name}.ss", f"{name}_won")
    t = E.talk(w, f"{OUT}/{name}_after.ss", presses=18, wait=100, shots=f"{OUT}/{name}_after")
    show(f"{name}_after", t)
    return settle(f"{OUT}/{name}_after.ss", f"{name}_after"), t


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


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/_2.ss", flags_off=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_SYS_GAME_CLEAR"]])
s = E.set_battle_style(s, f"{OUT}/_3.ss")
s = E.set_hour(s, f"{OUT}/_4.ss", 12)

o, _ = visit(s, LABS[0][1], LABS[0][2], "j_early")
check("ELM's lab: no ROWAN before the JOHTO title", E.getflag(o, C["FLAG_HOENN_HIDE_ROWAN_JOHTO"]))
cur = E.poke(s, f"{OUT}/champ.ss", flags_on=[C["FLAG_SYS_GAME_CLEAR"]])
o, _ = visit(cur, LABS[1][1], LABS[1][2], "k_early")
check("OAK's lab: not before the KANTO title", E.getflag(o, C["FLAG_HOENN_HIDE_ROWAN_KANTO"]))
cur = E.poke(cur, f"{OUT}/titles.ss", flags_on=[C["FLAG_IS_KANTO_CHAMPION"], C["FLAG_HOENN_STAMP_WALLACE"]])

for i, (region, mapname, rowan, lucas, dawn, item) in enumerate(LABS):
    key = region.lower()
    if region == "HOENN":
        cur = set_species(cur, f"{OUT}/gliscor.ss", 5, C["SPECIES_GLISCOR"])
    st, face = visit(cur, mapname, rowan, key)
    check(f"{region}: trio here", not E.getflag(st, C[f"FLAG_HOENN_HIDE_ROWAN_{region}"]))
    for other in ("JOHTO", "KANTO", "HOENN"):
        if other != region:
            check(f"{region}: not in the {other} lab too", E.getflag(st, C[f"FLAG_HOENN_HIDE_ROWAN_{other}"]))
    E.run([f"loadstate {st}", f"shot {OUT}/{key}_scene.png"])
    st, t = talk(st, face, f"{key}_rowan")
    check(f"{region}: ROWAN talks", len(t) > 0)
    if i == 0:
        check("ROWAN met", E.getflag(st, C["FLAG_HOENN_MET_ROWAN"]))
    sx, sy, f2 = spots_next_to(mapname, *lucas)[0]
    g, n = map_of(mapname)
    st = E.go(st, g, n, sx, sy, f"{OUT}/{key}_lucas_go.ss")
    st, t = battle(st, f2, f"{key}_lucas")
    check(f"{region}: LUCAS's item", E.has_item(st, ITEMS[item]))
    check(f"{region}: lab done", E.getflag(st, C[f"FLAG_HOENN_ROWAN_DONE_{region}"]))
    # Walk to DAWN: a warp reloads the lab, and the trio leaves once the
    # lab is done (they're only there until you walk out).
    path, f3 = DAWN_WALK[region]
    st = E.walk(st, f"{OUT}/{key}_dawn_go.ss", path)
    # Turn first: talk()'s 2-frame tap doesn't always turn you after a walk.
    E.run([f"loadstate {st}", f"press {f3} 3", "wait 20", f"savestate {OUT}/{key}_dawn_turned.ss"])
    st, t = talk(f"{OUT}/{key}_dawn_turned.ss", None, f"{key}_dawn", presses=6)
    check(f"{region}: DAWN talks", len(t) > 0)
    cur = st
    if region != "HOENN":
        o, _ = visit(cur, mapname, rowan, f"{key}_gone")
        check(f"{region}: trio gone once done", E.getflag(o, C[f"FLAG_HOENN_HIDE_ROWAN_{region}"]))

o, _ = visit(cur, LOBBY, (20, 6), "lobby_before")
check("DAWN not in LILYCOVE before ROWAN's gift", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_DAWN"]))
st, face = visit(cur, LABS[2][1], LABS[2][2], "gift")
st, t = talk(st, face, "gift", presses=14)
check("ROWAN's gift given", E.getflag(st, C["FLAG_HOENN_ROWAN_GIFT_GIVEN"]))
check("EVERSTONE", E.has_item(st, ITEMS["ITEM_EVERSTONE"]))
check("DAWN STONE", E.has_item(st, ITEMS["ITEM_DAWN_STONE"]))
o, _ = visit(st, LABS[2][1], LABS[2][2], "birch_after")
check("BIRCH's lab: trio gone after the gift", E.getflag(o, C["FLAG_HOENN_HIDE_ROWAN_HOENN"]))
o, face = visit(st, LOBBY, (20, 6), "lobby")
check("DAWN in LILYCOVE's CONTEST LOBBY", not E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_DAWN"]))
E.run([f"loadstate {o}", f"shot {OUT}/lobby_scene.png"])
r, t = talk(o, face, "lobby_dawn", presses=8)
check("DAWN talks in the lobby", len(t) > 0)

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
