"""Region content plan part 6, GREEN part C (Dec 20): her ties to other characters.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Checks: BLUE's visit plays once when you first enter GREEN's house after the
homecoming (BLUE_SCENE, then hidden); PROF. OAK's one-time line once you've met her;
ETHAN or LYRA's note at OAK's lab (once, before she's home); JENNY's file in
VIRIDIAN after K5; DAISY's hint lines; BRENDAN's call once she's home.
Screenshots + log in ~/emu/green_c/."""
import os, sys, re, glob
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import pt
from pt import Emu, map_of, resolve, talk_to

OUT = "green_c"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
CALL_FLAGS = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                     for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
CF = resolve(*CALL_FLAGS)
C = resolve("FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_GREEN_MET", "FLAG_HOENN_GREEN_FOUGHT", "FLAG_HOENN_GREEN_DITTO_SEEN",
            "FLAG_HOENN_GREEN_HOME", "FLAG_HOENN_GREEN_HOMECOMING", "FLAG_HOENN_GREEN_BLUE_SCENE",
            "FLAG_HOENN_HIDE_GREEN_BLUE", "FLAG_HOENN_GREEN_NEIGHBOR_NOTE", "FLAG_HOENN_GREEN_OAK_TOLD",
            "FLAG_HOENN_CALL_GREEN_HOME", "FLAG_HAS_MATCH_CALL", "FLAG_HOENN_BM_PHONE",
            "FLAG_HOENN_NEIGHBOR_STAYED", "FLAG_HOENN_NEIGHBOR_PHONE_LYRA", "FLAG_HOENN_SAFE_OPEN",
            "VAR_HOENN_STORY_LAB", "VAR_HOENN_JENNY_KANTO", "VAR_HOENN_NEIGHBOR_STATE", "HOENN_LAB_DONE", "FLAG_HOENN_HIDE_GREEN_CAPE", "FLAG_BADGE16_GET")
FAIL = []
HOUSE = "PalletTown_House3_hns"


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


def has(texts, word):
    return any(word in t for t in texts)


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
met = E.poke(s, f"{OUT}/met.ss", flags_on=[C["FLAG_IS_KANTO_CHAMPION"], C["FLAG_HOENN_GREEN_MET"], C["FLAG_HOENN_GREEN_FOUGHT"],
                                           C["FLAG_HOENN_GREEN_DITTO_SEEN"], C["FLAG_HOENN_NEIGHBOR_STAYED"],
                                           C["FLAG_HOENN_NEIGHBOR_PHONE_LYRA"]],
             flags_off=[0x1F3], vars_={C["VAR_HOENN_NEIGHBOR_STATE"]: 3})

# 1. PROF. OAK, once.
t = talk_to(E, met, "PalletTown_Lab_hns", "OakJournal", f"{OUT}/oak.ss", presses=6, shots=f"{OUT}/oak")
show("OAK", t)
o = settle(f"{OUT}/oak.ss", "oak")
check("OAK talks about GREEN (OAK_TOLD)", E.getflag(o, C["FLAG_HOENN_GREEN_OAK_TOLD"]) and has(t, "GREEN"))
t = talk_to(E, o, "PalletTown_Lab_hns", "OakJournal", f"{OUT}/oak2.ss", presses=4)
show("OAK again", t)
check("OAK's GREEN line only once", not has(t, "GREEN"))

# 2. ETHAN or LYRA at OAK's lab: the note, once.
t = talk_to(E, met, "PalletTown_Lab_hns", "OaksLabNeighbor", f"{OUT}/nb.ss", presses=5, shots=f"{OUT}/neighbor")
show("neighbor", t)
nb = settle(f"{OUT}/nb.ss", "nb")
check("the neighbor's note (NEIGHBOR_NOTE)", E.getflag(nb, C["FLAG_HOENN_GREEN_NEIGHBOR_NOTE"]))
t = talk_to(E, nb, "PalletTown_Lab_hns", "OaksLabNeighbor", f"{OUT}/nb2.ss", presses=4)
show("neighbor again", t)
check("then their usual line", len(t) > 0 and not has(t, "GREEN"))

# 3. JENNY in VIRIDIAN after K5's lab: GREEN's file.
j = E.poke(met, f"{OUT}/jenny.ss", flags_on=[C["FLAG_HOENN_SAFE_OPEN"], C["FLAG_BADGE16_GET"]],
           vars_={C["VAR_HOENN_STORY_LAB"]: C["HOENN_LAB_DONE"], C["VAR_HOENN_JENNY_KANTO"]: 20})
t = talk_to(E, j, "ViridianCity_hns", "JennyViridian", f"{OUT}/jenny_t.ss", presses=8)
show("JENNY (finale gift first)", t)
if not has(t, "DITTO"):
    j2 = settle(f"{OUT}/jenny_t.ss", "jenny1")
    t = talk_to(E, j2, "ViridianCity_hns", "JennyViridian", f"{OUT}/jenny_t2.ss", presses=5, shots=f"{OUT}/jenny")
show("JENNY", t)
check("JENNY mentions GREEN's DITTO file", has(t, "DITTO"))

# 4. DAISY's hint lines (they alternate with her own).
texts = []
st = met
for i in range(4):
    t = talk_to(E, st, "PalletTown_House2_hns", "Hint_GREEN_Daisy", f"{OUT}/daisy{i}.ss", presses=4,
                shots=f"{OUT}/daisy{i}" if i < 2 else None)
    st = settle(f"{OUT}/daisy{i}.ss", f"daisy{i}"); texts += t
show("DAISY", texts)
check("DAISY talks about GREEN", has(texts, "GREEN"))

# 5. Home: BLUE's visit, once.
home = E.poke(met, f"{OUT}/home.ss", flags_on=[C["FLAG_HOENN_GREEN_HOME"], C["FLAG_HOENN_GREEN_HOMECOMING"], C["FLAG_HOENN_HIDE_GREEN_CAPE"]])
g, n = map_of(HOUSE)
h = E.go(home, g, n, 4, 7, f"{OUT}/blue_in.ss")
E.steps(h, f"{OUT}/blue_0.ss", [("wait", 120), ("shot", f"{OUT}/blue_0.png")])
t = E.talk(f"{OUT}/blue_0.ss", f"{OUT}/blue.ss", keys=["A"] * 14, wait=90, shots=f"{OUT}/blue")
show("BLUE's visit", t)
b = settle(f"{OUT}/blue.ss", "blue")
check("BLUE's visit played (BLUE_SCENE)", E.getflag(b, C["FLAG_HOENN_GREEN_BLUE_SCENE"]) and has(t, "BLUE") or has(t, "Gramps"))
E.run([f"loadstate {b}", f"shot {OUT}/blue_after.png"])
b2 = E.go(b, g, n, 4, 7, f"{OUT}/blue_re.ss")
check("BLUE is gone on the next visit", E.getflag(b2, C["FLAG_HOENN_HIDE_GREEN_BLUE"]))

# 6. BRENDAN's call once she's home.
others = [v for k, v in CF.items() if v != C["FLAG_HOENN_CALL_GREEN_HOME"] and not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_")]
others += list(range(CF["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], CF["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))
MATCH_CALL = 0x1F3  # FLAG_HAS_MATCH_CALL in this build (the header's number differs, CLAUDE.md)
c = E.poke(b, f"{OUT}/call.ss", flags_on=[MATCH_CALL, C["FLAG_HOENN_BM_PHONE"]] + others,
           flags_off=[C["FLAG_HOENN_CALL_GREEN_HOME"]])
gap = E.s("sEventCallGap")
E.run([f"loadstate {c}", f"w8 {gap:x} 0", "wait 2", f"savestate {OUT}/call_g.ss"])
w = E.go(f"{OUT}/call_g.ss", *map_of("NewBarkTown_hns"), 12, 12, f"{OUT}/call_w.ss")
t = E.walk_read(w, f"{OUT}/call_r.ss", "LR" * 20, after=14, shots=f"{OUT}/call")
show("call", t)
E.steps(f"{OUT}/call_r.ss", f"{OUT}/call_done.ss", [("A", 4), ("wait", 40)] * 10 + [("B", 4), ("wait", 40)] * 3)
check("BRENDAN's call rang (CALL_GREEN_HOME)", E.getflag(f"{OUT}/call_done.ss", C["FLAG_HOENN_CALL_GREEN_HOME"]))

print("FAILED: " + "; ".join(FAIL) if FAIL else "ALL OK")
