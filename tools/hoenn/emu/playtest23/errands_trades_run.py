"""Region content plan part 5 (Dec 20): the four in-game trades.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
For each trader: a party Pokémon is turned into the species they want, the talk runs
to YES, the PC view opens (UP, UP, A = the party; RIGHT = slot 1; A, A = SELECT), the
trade scene plays, then the test checks the Pokémon received (species, nickname,
CORPHY's CRABHAMMER, SWEETIE's HEART SCALE, NOCTY shiny), the done flag, the
Pokémon you gave standing in the house, and the trader's after line. Also: VERMILION's
wrong-species line and RUSTBORO's NO.
Screenshots + log in ~/emu/errands_trades/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids
import mon

OUT = "errands_trades"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_TRADE_MAGIKARP_DONE", "FLAG_HOENN_TRADE_CORPHISH_DONE", "FLAG_HOENN_TRADE_LUVDISC_DONE",
            "FLAG_HOENN_TRADE_HOOTHOOT_DONE", "FLAG_HOENN_HIDE_TRADED_MON",
            "SPECIES_GOLDEEN", "SPECIES_LOTAD", "SPECIES_WAILMER", "SPECIES_SPEAROW", "SPECIES_MAGIKARP",
            "SPECIES_CORPHISH", "SPECIES_LUVDISC", "SPECIES_HOOTHOOT")
MOVE_CRABHAMMER = 152  # an enum in include/constants/moves.h, so resolve() can't read it
C.update(item_ids("ITEM_HEART_SCALE"))
FAIL = []

# (key, map, talk tile, facing, wanted, received, nickname, after-line word)
TRADES = [
    ("MAGIKARP", "VermilionCity_House1_hns", (4, 5), "UP", "GOLDEEN", "MAGIKARP", "SALESMAN", "tank"),
    ("CORPHISH", "RustboroCity_House3", (5, 5), "LEFT", "LOTAD", "CORPHISH", "CORPHY", "splendidly"),
    ("LUVDISC", "SootopolisCity_House4", (5, 3), "UP", "WAILMER", "LUVDISC", "SWEETIE", "WAILMER"),
    ("HOOTHOOT", "VioletCity_House2_hns", (8, 6), "UP", "SPEAROW", "HOOTHOOT", "NOCTY", "SPEAROW"),
]
PC_PICK_SLOT1 = ["UP", "UP", "A", ("wait", 60), "RIGHT", "A", ("wait", 30), "A"]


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


def edit_mon(s_in, s_out, slot, species):
    base, raw, sec, subs, pers, otid = mon.read_mon(E, s_in, slot)
    sec = bytearray(sec)
    i0 = mon.OFF[0][pers % 24] * 12
    struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
    chk = sum(v + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
    key = pers ^ otid
    cmds = [f"loadstate {s_in}", f"w16 {base + 28:x} {chk}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def mon_facts(state, slot):
    base, raw, sec, subs, pers, otid = mon.read_mon(E, state, slot)
    name = bytes(raw[8:18])
    nick = "".join(chr(ord("A") + b - 0xBB) if 0xBB <= b <= 0xD4 else "" for b in name.split(b"\xff")[0])
    moves = struct.unpack_from("<4H", subs[1], 0)
    sv = (otid >> 16) ^ (otid & 0xffff) ^ (pers >> 16) ^ (pers & 0xffff)
    modifier = (struct.unpack_from("<H", raw, 30)[0] >> 14) & 1
    return dict(species=struct.unpack_from("<H", subs[0], 0)[0] & 0x7ff,
                item=struct.unpack_from("<H", subs[0], 2)[0] & 0x3ff,
                nick=nick, moves=moves, shiny=bool((sv < 8) ^ modifier))


def pages_to_yesno(state, mapname, tile, face, name):
    """Talk (a probe whose state is thrown away) and count the pages up to the trade question."""
    g, n = map_of(mapname)
    st = E.go(state, g, n, tile[0], tile[1], f"{OUT}/{name}_probe_g.ss")
    t = E.talk(st, f"{OUT}/{name}_probe.ss", face=face, keys=["A"] * 12, wait=90)
    pages = 0
    for x in t:
        pages += x.count(" | ") + 1
        if "trade" in x.lower() and "?" in x:
            return pages, t
    return None, t


def start_talk(state, mapname, tile, face, name, presses):
    g, n = map_of(mapname)
    st = E.go(state, g, n, tile[0], tile[1], f"{OUT}/{name}_g.ss")
    out = f"{OUT}/{name}_q.ss"
    t = E.talk(st, out, face=face, keys=["A"] * presses, wait=90, shots=f"{OUT}/{name}_q")
    return out, t


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
base = s
ONLY = set(sys.argv[1:])

for key, mapname, tile, face, want, got, nick, after_word in TRADES:
    if ONLY and key not in ONLY:
        continue
    k = key.lower()
    pages, t = pages_to_yesno(base, mapname, tile, face, k)
    show(k + " probe", t)
    check(f"{key}: the trader asks for a {want}", pages is not None)
    if pages is None:
        continue
    print(f"     ({pages} pages to the question)")

    if key == "MAGIKARP":  # slot 1 is still MACHAMP: the wrong-species line
        q, _ = start_talk(base, mapname, tile, face, k + "_wrong", pages + 1)  # + A = YES
        # Stop before the last A (SELECT) so the talk reads the line it prints.
        E.steps(q, f"{OUT}/{k}_wrong_pc.ss", PC_PICK_SLOT1[:-1], gap=30)
        t = E.talk(f"{OUT}/{k}_wrong_pc.ss", f"{OUT}/{k}_wrong.ss", keys=["A", "A", "A"], wait=120, shots=f"{OUT}/{k}_wrong")
        show(k + " wrong", t)
        s2 = settle(f"{OUT}/{k}_wrong.ss", k + "_wrong")
        check(f"{key}: a MACHAMP is turned down", any("no GOLDEEN" in x for x in t) and not E.getflag(s2, C[f"FLAG_HOENN_TRADE_{key}_DONE"]))
    if key == "CORPHISH":  # NO at the question
        q, _ = start_talk(base, mapname, tile, face, k + "_no", pages)
        t = E.talk(q, f"{OUT}/{k}_no.ss", keys=["B", "A", "A"], wait=90, shots=f"{OUT}/{k}_no")
        show(k + " no", t)
        s2 = settle(f"{OUT}/{k}_no.ss", k + "_no")
        check(f"{key}: NO leaves the trade undone", not E.getflag(s2, C[f"FLAG_HOENN_TRADE_{key}_DONE"]))

    g0 = edit_mon(base, f"{OUT}/_{k}_want.ss", 1, C["SPECIES_" + want])
    q, _ = start_talk(g0, mapname, tile, face, k, pages + 1)  # + A = YES
    E.steps(q, f"{OUT}/{k}_pc.ss", PC_PICK_SLOT1, gap=30)
    t = E.talk(f"{OUT}/{k}_pc.ss", f"{OUT}/{k}_traded.ss", keys=["A"] * 24, wait=120, shots=f"{OUT}/{k}_trade")
    show(k + " trade", t)
    s = settle(f"{OUT}/{k}_traded.ss", k + "_traded")
    f = mon_facts(s, 1)
    print("     received:", f)
    check(f"{key}: the done flag is set", E.getflag(s, C[f"FLAG_HOENN_TRADE_{key}_DONE"]))
    check(f"{key}: slot 1 is {nick} the {got}", f["species"] == C["SPECIES_" + got] and f["nick"] == nick)
    if key == "CORPHISH":
        check("CORPHY knows CRABHAMMER once", f["moves"].count(MOVE_CRABHAMMER) == 1)
    if key == "LUVDISC":
        check("SWEETIE holds a HEART SCALE", f["item"] == C["ITEM_HEART_SCALE"])
    if key == "HOOTHOOT":
        check("NOCTY is shiny", f["shiny"])
    else:
        check(f"{nick} is not shiny", not f["shiny"])
    check(f"{key}: the {want} you gave is in the house", not E.getflag(s, C["FLAG_HOENN_HIDE_TRADED_MON"]))
    E.run([f"loadstate {s}", f"shot {OUT}/{k}_home.png"])
    # Talk again (re-enter the house first: the home object comes from the map load too).
    g, n = map_of(mapname)
    s3 = E.go(s, g, n, tile[0], tile[1], f"{OUT}/{k}_again_g.ss")
    check(f"{key}: still in the house after a reload", not E.getflag(s3, C["FLAG_HOENN_HIDE_TRADED_MON"]))
    t = E.talk(s3, f"{OUT}/{k}_again.ss", face=face, keys=["A"] * 5, wait=90, shots=f"{OUT}/{k}_again")
    show(k + " again", t)
    check(f"{key}: the after line", any(after_word in x for x in t))

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
