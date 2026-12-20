"""Region content plan part 6, GREEN part A (Dec 20).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Checks: the notes say nothing before KANTO CHAMPION; the three notes (MT. MOON, the
SAFARI BEACH, the CERULEAN CAPE) and the third's 'same hand' line; CELADON's stranger
(tip, hurry, the empty alley, the DITTO reveal and walk-off); GREEN on the cape only
at night; her battle won (MET set) and, on a second copy, forfeited with RUN
(the script carries on to her introduction). Screenshots + log in ~/emu/green_a/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, spots_next_to

OUT = "green_a"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_GREEN_NOTE_MOON", "FLAG_HOENN_GREEN_NOTE_SAFARI",
         "FLAG_HOENN_GREEN_NOTE_CAPE", "FLAG_HOENN_GREEN_TIP", "FLAG_HOENN_GREEN_TIP_CHECKED",
         "FLAG_HOENN_GREEN_DITTO_SEEN", "FLAG_HOENN_GREEN_FOUGHT", "FLAG_HOENN_GREEN_MET",
         "FLAG_HOENN_HIDE_GREEN_STRANGER", "FLAG_HOENN_HIDE_GREEN_CAPE", "FLAG_HOENN_HIDE_GREEN_DITTO",
         "FLAG_HOENN_HIDE_TAG_CAPE", "FLAG_HAS_MATCH_CALL"]
C = resolve(*NAMES)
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


def read_at(state, mapname, x, y, name, presses=4, spot=None):
    """Stand next to (x,y) (or on `spot`, a (x, y, face) tuple) and press A."""
    sx, sy, face = spot or spots_next_to(mapname, x, y)[0]
    g, n = map_of(mapname)
    st = E.go(state, g, n, sx, sy, f"{OUT}/{name}_g.ss")
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, wait=90, shots=f"{OUT}/{name}")
    show(name, t)
    return settle(out, name), t


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
# No event calls mid-test; not CHAMPION yet.
s = E.poke(s, f"{OUT}/_3.ss", flags_off=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_IS_KANTO_CHAMPION"]])

# 1. The notes.
s1, t = read_at(s, "MtMoon_Outside_hns", 15, 18, "moon_before")
check("MT. MOON's rock says nothing before CHAMPION", not any("G" in x for x in t) and not E.getflag(s1, C["FLAG_HOENN_GREEN_NOTE_MOON"]))
s = E.poke(s, f"{OUT}/_4.ss", flags_on=[C["FLAG_IS_KANTO_CHAMPION"]])
s, t = read_at(s, "MtMoon_Outside_hns", 15, 18, "moon")
check("MT. MOON's note read", E.getflag(s, C["FLAG_HOENN_GREEN_NOTE_MOON"]))
s, t = read_at(s, "FuchsiaCity_SafariZoneBeach_hns", 33, 41, "safari")
check("the SAFARI BEACH note read", E.getflag(s, C["FLAG_HOENN_GREEN_NOTE_SAFARI"]))
g, n = map_of("CeladonCity_hns")
s0 = E.go(s, g, n, 48, 15, f"{OUT}/celadon_early.ss")
check("no stranger in CELADON after two notes", E.getflag(s0, C["FLAG_HOENN_HIDE_GREEN_STRANGER"]))
s, t = read_at(s, "Route25_hns", 101, 16, "cape_note", presses=6, spot=(100, 16, "RIGHT"))
check("the CAPE note read", E.getflag(s, C["FLAG_HOENN_GREEN_NOTE_CAPE"]))
check("the third note says they're all one hand", any("same" in x for x in t))
s2, t = read_at(s, "Route25_hns", 101, 16, "cape_note_again", spot=(100, 16, "RIGHT"))
check("a note read again: 'Too slow!'", any("slow" in x for x in t))

# 2. CELADON.
s, _ = read_at(s, "CeladonCity_hns", 51, 13, "stranger_tip", presses=6)
check("the stranger is out and gives the tip", E.getflag(s, C["FLAG_HOENN_GREEN_TIP"]))
s, t = read_at(s, "CeladonCity_hns", 51, 13, "stranger_hurry")
check("talked to again: she hurries you", any("Hurry" in x for x in t) and not E.getflag(s, C["FLAG_HOENN_GREEN_TIP_CHECKED"]))
s, t = read_at(s, "CeladonCity_hns", 52, 9, "alley", presses=5)
check("the alley is empty", E.getflag(s, C["FLAG_HOENN_GREEN_TIP_CHECKED"]))
s, t = read_at(s, "CeladonCity_hns", 51, 13, "reveal", presses=14)
check("the stranger was a DITTO", E.getflag(s, C["FLAG_HOENN_GREEN_DITTO_SEEN"]) and any("DITTO" in x for x in t))
E.run([f"loadstate {s}", f"shot {OUT}/reveal_after.png"])
s3 = E.go(s, g, n, 48, 15, f"{OUT}/celadon_after.ss")
check("no stranger and no DITTO after a reload", E.getflag(s3, C["FLAG_HOENN_HIDE_GREEN_STRANGER"]) and E.getflag(s3, C["FLAG_HOENN_HIDE_GREEN_DITTO"]))

# 3. The cape.
g, n = map_of("Route25_hns")
d = E.go(s, g, n, 91, 24, f"{OUT}/cape_day.ss")
check("GREEN isn't on the cape by day", E.getflag(d, C["FLAG_HOENN_HIDE_GREEN_CAPE"]))
night = E.set_hour(s, f"{OUT}/_night.ss", 22)
cape = E.go(night, g, n, 91, 23, f"{OUT}/cape_night.ss")
tag_out = not E.getflag(cape, C["FLAG_HOENN_HIDE_TAG_CAPE"])
check("GREEN waits on the cape at night (unless K30's tag party is there)",
      E.getflag(cape, C["FLAG_HOENN_HIDE_GREEN_CAPE"]) == tag_out)
if tag_out:  # a weekend with MAY's party: clear it for the rest of the test
    cape = E.go(E.poke(night, f"{OUT}/_notag.ss", flags_on=[C["FLAG_HOENN_HIDE_TAG_CAPE"]]), g, n, 91, 23, f"{OUT}/cape_night.ss")
E.run([f"loadstate {cape}", f"shot {OUT}/cape_night.png"])

# Win. The harness's auto-battler drifts into RUN or the party menu against her
# switching Smart AI, so the rest of her party is knocked out in memory and the lead
# kept at 1 HP: one SURF ends it.
cape_set = E.set_battle_style(cape, f"{OUT}/cape_set.ss")
t = E.talk(cape_set, f"{OUT}/cape_intro.ss", face="UP", presses=10, wait=90, shots=f"{OUT}/cape_intro")
show("cape intro", t)
check("her battle starts (FOUGHT set)", E.getflag(f"{OUT}/cape_intro.ss", C["FLAG_HOENN_GREEN_FOUGHT"]))
bm, ep = E.s("gBattleMons"), E.s("gEnemyParty")
cmds = [f"loadstate {OUT}/cape_intro.ss", "wait 600"] + [f"w16 {ep + 100 * i + 86:x} 0" for i in range(1, 6)]
for i in range(60):
    cmds += [f"w16 {bm + 136 + 42:x} 1", f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
cmds += [f"savestate {OUT}/cape_won.ss", f"shot {OUT}/cape_won.png"]
E.run(cmds)
cur = f"{OUT}/cape_won.ss"
t = E.talk(cur, f"{OUT}/cape_who.ss", presses=12, wait=90, shots=f"{OUT}/cape_who")
show("cape after", t)
won = settle(f"{OUT}/cape_who.ss", "cape_who")
check("won: GREEN says who she is (MET)", E.getflag(won, C["FLAG_HOENN_GREEN_MET"]))
t = E.talk(won, f"{OUT}/cape_met.ss", face="UP", presses=4, wait=90, shots=f"{OUT}/cape_met")
show("cape met", t)

# Forfeit.
t = E.talk(cape, f"{OUT}/run_intro.ss", face="UP", presses=10, wait=90)
st = E.steps(f"{OUT}/run_intro.ss", f"{OUT}/run_menu.ss", [("wait", 400)] + ["B"] * 6 + [("wait", 200)], gap=60)
t = E.talk(f"{OUT}/run_menu.ss", f"{OUT}/run_yes.ss", keys=["DOWN", "RIGHT", "A", "UP", "A"] + ["A"] * 14, wait=120,
           shots=f"{OUT}/run")
show("forfeit", t)
r = settle(f"{OUT}/run_yes.ss", "run")
check("RUN forfeits and she still introduces herself (MET)", E.getflag(r, C["FLAG_HOENN_GREEN_MET"]))

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
