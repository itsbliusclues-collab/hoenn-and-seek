"""2.3 stories, Kanto line 4e: K2 a letter never sent.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/kanto_stories_line4e_run.py
K1's safe open (poked) -> SILVER on ROUTE 22 at night only -> the letter read out -> YES
(give it) or NO (tear it up) -> his INDIGO battle -> 2 STAR PIECES -> gone from ROUTE 22;
outside VIRIDIAN's GYM on a MONDAY night, with the line for the choice.
Screenshots + log in ~/emu/k4e/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to

OUT = "k4e"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_SAFE_OPEN", "FLAG_HOENN_HIDE_SILVER_LETTER", "FLAG_HOENN_HIDE_SILVER_GYM",
            "FLAG_HOENN_LETTER_GIVEN", "FLAG_HOENN_LETTER_DONE")
ITEM_STAR_PIECE = 144
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def win(state, out, rounds=40):
    texts, cur = [], state
    for k in range(12):
        bt, still = E.fight(cur, f"{out}.{k}", rounds=rounds, hp=1, guard=True)
        texts += bt
        cur = f"{out}.{k}"
        if not still:
            break
    E.run([f"loadstate {cur}", f"savestate {out}"])
    return texts, still


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_battle_style(s, f"{OUT}/_s.ss")
day = E.set_hour(s, f"{OUT}/day.ss", 12)
g, m = map_of("Route22_hns")
check("not before the safe", E.getflag(E.go(E.set_hour(s, f"{OUT}/n0.ss", 22), g, m, 30, 19, f"{OUT}/n0g.ss"),
                                       C["FLAG_HOENN_HIDE_SILVER_LETTER"]))
s = E.poke(s, f"{OUT}/open.ss", flags_on=[C["FLAG_HOENN_SAFE_OPEN"]])
check("not by day", E.getflag(E.go(E.set_hour(s, f"{OUT}/d1.ss", 12), g, m, 30, 19, f"{OUT}/d1g.ss"),
                              C["FLAG_HOENN_HIDE_SILVER_LETTER"]))
# MONDAY night (22:00), so VIRIDIAN's GYM night comes after on the same state.
night = E.set_hour(E.set_weekday(s, f"{OUT}/mon.ss", 1), f"{OUT}/night.ss", 22)
check("on ROUTE 22 at night", not E.getflag(E.go(night, g, m, 30, 19, f"{OUT}/n1g.ss"), C["FLAG_HOENN_HIDE_SILVER_LETTER"]))

for tag, answer in (("give", "A"), ("tear", "B")):
    st = E.heal(night, f"{OUT}/{tag}h.ss")
    t = talk_to(E, st, "Route22_hns", "SilverLetter", f"{OUT}/{tag}1.ss", presses=17, shots=f"{OUT}/{tag}_read")
    show(f"{tag}: SILVER and the letter", t)
    check(f"{tag}: the letter read out", any("Become something I couldn" in x for x in t))
    t = E.talk(f"{OUT}/{tag}1.ss", f"{OUT}/{tag}2.ss", keys=["A"] * 3 + [answer] + ["A"] * 4, shots=f"{OUT}/{tag}_choice")
    show(f"{tag}: the choice", t)
    bt, still = win(f"{OUT}/{tag}2.ss", f"{OUT}/{tag}3.ss")
    check(f"{tag}: battled SILVER", not still)
    t = E.talk(f"{OUT}/{tag}3.ss", f"{OUT}/{tag}4.ss", presses=10, shots=f"{OUT}/{tag}_after")
    show(f"{tag}: after", t)
    check(f"{tag}: settled", E.getflag(f"{OUT}/{tag}4.ss", C["FLAG_HOENN_LETTER_DONE"]))
    check(f"{tag}: given = {tag == 'give'}", E.getflag(f"{OUT}/{tag}4.ss", C["FLAG_HOENN_LETTER_GIVEN"]) == (tag == "give"))
    check(f"{tag}: STAR PIECES", E.has_item(f"{OUT}/{tag}4.ss", ITEM_STAR_PIECE))
    check(f"{tag}: gone from ROUTE 22", E.getflag(E.go(f"{OUT}/{tag}4.ss", g, m, 30, 19, f"{OUT}/{tag}5.ss"), C["FLAG_HOENN_HIDE_SILVER_LETTER"]))
    t = talk_to(E, f"{OUT}/{tag}4.ss", "ViridianCity_hns", "SilverGym", f"{OUT}/{tag}6.ss", presses=4, shots=f"{OUT}/{tag}_gym")
    show(f"{tag}: VIRIDIAN's GYM", t)
    check(f"{tag}: his line", any(("He trained here" in x) if tag == "give" else ("BLUE" in x) for x in t))
print("FAILURES:", FAIL or "none")
