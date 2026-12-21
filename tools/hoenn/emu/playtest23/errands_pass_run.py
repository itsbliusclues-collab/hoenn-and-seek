"""Region content part 7, the pass (Dec 20): hint lines that point at errands.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
NEW BARK's lass (a reacting hint NPC) mentions ELM's lunch while it isn't done and says
something new once it is.
Hint NPCs take turns between their own talk and their lines, so each check talks several times
and looks for the line among everything said.
Screenshots + log in ~/emu/errands_pass/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, talk_to, resolve

OUT = "errands_pass"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_BADGE01_GET", "FLAG_HOENN_ERRAND_ELM_LUNCH_DONE")
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def hear(state, mapname, match, name, talks=8):
    """Talk `talks` times; return every text said."""
    said = []
    s = state
    for k in range(talks):
        out = f"{OUT}/{name}_{k}.ss"
        t = talk_to(E, s, mapname, match, out, presses=8, shots=f"{OUT}/{name}_{k}" if k < 2 else None)
        said += t
        E.run([f"loadstate {out}"] + ["press B 4", "wait 40"] * 8 + [f"savestate {out}"])
        s = out
    for x in said:
        print("     " + x.replace("\n", " | ")[:200])
    return " ".join(x.replace("\n", " ") for x in said)


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
base = s

# NEW BARK's lass: ELM's lunch.
s = E.poke(base, f"{OUT}/_lunch.ss", flags_on=[C["FLAG_BADGE01_GET"]],
           flags_off=[C["FLAG_HOENN_ERRAND_ELM_LUNCH_DONE"]])
t = hear(s, "NewBarkTown_hns", "Hint_React_NewBarkLass", "lass_before")
check("NEW BARK lass mentions ELM's lunch", "packs him lunch" in t)
s = E.poke(base, f"{OUT}/_lunch_done.ss", flags_on=[C["FLAG_BADGE01_GET"], C["FLAG_HOENN_ERRAND_ELM_LUNCH_DONE"]])
t = hear(s, "NewBarkTown_hns", "Hint_React_NewBarkLass", "lass_after")
check("after the errand: she says he looks healthier", "healthier" in t and "packs him lunch" not in t)

print("\nFAILED: " + ", ".join(FAIL) if FAIL else "\nALL OK")
