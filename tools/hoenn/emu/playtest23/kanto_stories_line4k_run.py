"""2.3 stories, Kanto line 4k: K16 the song of JIGGLYPUFF.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line4k_run.py
JIGGLYPUFF is in VIRIDIAN on SUNDAYS, PEWTER on MONDAYS (and so on), by day. Talk to it:
with a lead that falls asleep you wake up later, it's gone for the day; with a lead
holding a CHESTO BERRY it joins (SOOTHE BELL) and gives TM108.
Screenshots + log in ~/emu/k4k/."""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
import mon

OUT = "k4k"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_HIDE_PUFF_VIRIDIAN", "FLAG_HOENN_HIDE_PUFF_PEWTER", "FLAG_HOENN_PUFF_DONE",
            "FLAG_HOENN_DAILY_PUFF_SANG", "FLAG_HOENN_PUFF_HEARD")
ITEM_TM108, ITEM_CHESTO_BERRY, SPECIES_JIGGLYPUFF = 921, 515, 39
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def set_lead_item(state_in, state_out, item):
    base, raw, sec, subs, pers, otid = mon.read_mon(E, state_in, 0)
    i0 = mon.OFF[0][pers % 24] * 12
    old = struct.unpack_from('<H', sec, i0 + 2)[0]
    struct.pack_into('<H', sec, i0 + 2, (old & ~0x3ff) | item)
    chk = 0
    for i in range(12):
        v = struct.unpack_from('<I', sec, i * 4)[0]
        chk += v + (v >> 16)
    chk &= 0xffff
    key = pers ^ otid
    cmds = [f"loadstate {state_in}", f"w16 {base + 28:x} {chk}"]
    for i in range(12):
        cmds.append(f"w32 {base + 32 + i * 4:x} {struct.unpack_from('<I', sec, i * 4)[0] ^ key}")
    E.run(cmds + [f"savestate {state_out}"])
    return state_out


def party_has(state, species):
    return any(mon.info(E, state, i)["species"] == species for i in range(6))


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
sun = E.set_weekday(s, f"{OUT}/_sun.ss", "SUN")
gv, mv = map_of("ViridianCity_hns")
gp, mp = map_of("PewterCity_hns")
check("SUNDAY: in VIRIDIAN", not E.getflag(E.go(sun, gv, mv, 30, 38, f"{OUT}/v0.ss"), C["FLAG_HOENN_HIDE_PUFF_VIRIDIAN"]))
mon_ = E.set_weekday(s, f"{OUT}/_mon.ss", "MON")
check("MONDAY: not in VIRIDIAN", E.getflag(E.go(mon_, gv, mv, 30, 38, f"{OUT}/v1.ss"), C["FLAG_HOENN_HIDE_PUFF_VIRIDIAN"]))
check("MONDAY: in PEWTER", not E.getflag(E.go(mon_, gp, mp, 19, 31, f"{OUT}/p1.ss"), C["FLAG_HOENN_HIDE_PUFF_PEWTER"]))
night = E.set_hour(sun, f"{OUT}/_night.ss", 23)
check("not at night", E.getflag(E.go(night, gv, mv, 30, 38, f"{OUT}/v2.ss"), C["FLAG_HOENN_HIDE_PUFF_VIRIDIAN"]))
print("lead:", mon.info(E, sun, 0))
nocure = set_lead_item(sun, f"{OUT}/_noitem.ss", 0)
t = talk_to(E, nocure, "ViridianCity_hns", "EventScript_Puff", f"{OUT}/a1.ss", presses=9, shots=f"{OUT}/asleep")
show("the song, asleep", t)
check("fell asleep", E.getflag(f"{OUT}/a1.ss", C["FLAG_HOENN_DAILY_PUFF_SANG"]) and any("drew on your face" in x for x in t))
check("gone for the day", E.getflag(E.go(f"{OUT}/a1.ss", gv, mv, 30, 38, f"{OUT}/a2.ss"), C["FLAG_HOENN_HIDE_PUFF_VIRIDIAN"]))
awake = set_lead_item(E.poke(nocure, f"{OUT}/b0.ss", flags_off=[C["FLAG_HOENN_DAILY_PUFF_SANG"]]), f"{OUT}/b1.ss", ITEM_CHESTO_BERRY)
awake = mon.free_last_slot(E, awake, f"{OUT}/b2.ss")
t = talk_to(E, awake, "ViridianCity_hns", "EventScript_Puff", f"{OUT}/b3.ss", presses=12, shots=f"{OUT}/awake")
show("the song, awake", t)
check("joined + TM108", E.getflag(f"{OUT}/b3.ss", C["FLAG_HOENN_PUFF_DONE"]) and E.has_item(f"{OUT}/b3.ss", ITEM_TM108)
      and party_has(f"{OUT}/b3.ss", SPECIES_JIGGLYPUFF))
nxt = E.set_weekday(f"{OUT}/b3.ss", f"{OUT}/c0.ss", "MON")
check("never back", E.getflag(E.go(nxt, gp, mp, 19, 31, f"{OUT}/c1.ss"), C["FLAG_HOENN_HIDE_PUFF_PEWTER"]))
print("FAILURES:", FAIL or "none")
