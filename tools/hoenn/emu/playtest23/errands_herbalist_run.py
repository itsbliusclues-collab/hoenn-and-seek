"""Errand engine (Dec 19), its test errand: the VIRIDIAN herbalist's weekly MINT.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
First talk: her intro, then the MINT menu: B backs out (cancel line, then her daily herb),
next talk ADAMANT MINT is given. The same week she only gives her herb; next week the
MINT is offered again (SERIOUS, the last entry, picked by wrapping UP).
Screenshots + log in ~/emu/errand_mint/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

OUT = "errand_mint"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_ERRAND_HERBALIST_MINT_ASKED", "FLAG_HOENN_ERRAND_HERBALIST_MINT_DONE",
            "FLAG_HOENN_WEEKLY_ERRAND_HERBALIST_MINT", "FLAG_HOENN_DAILY_HERBALIST")
C.update(item_ids("ITEM_ADAMANT_MINT", "ITEM_LONELY_MINT", "ITEM_SERIOUS_MINT"))
FAIL = []
MAP = "ViridianCity_Herbalist_hoenn"


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print("== " + step)
    for t in texts:
        print("     " + t.replace("\n", " | ")[:200])


def talk(state, name, keys):
    g, n = map_of(MAP)
    st = E.go(state, g, n, 4, 4, f"{OUT}/{name}_g.ss")
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face="UP", keys=keys, wait=90, shots=f"{OUT}/{name}")
    show(name, t)
    return out, t


def settle(state, name):
    """Press B until no script runs (a talk left open would swallow the next one)."""
    out = f"{OUT}/{name}_settled.ss"
    E.run([f"loadstate {state}"] + ["press B 4", "wait 40"] * 12 + [f"savestate {out}"])
    return out


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_weekday(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss", "TUE")

# 1. First talk: intro, MINT menu, B backs out.
s, t = talk(s, "first_cancel", ["A"] * 6 + ["B", "B"] + ["A"] * 8)
s = settle(s, "first_cancel")
check("intro sets the asked flag", E.getflag(s, C["FLAG_HOENN_ERRAND_HERBALIST_MINT_ASKED"]))
check("intro text about MINTS", any("MINTS" in x for x in t))
check("backing out of the menu gives no MINT and keeps the week", not E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_HERBALIST_MINT"])
      and not E.has_item(s, C["ITEM_LONELY_MINT"]))
check("cancel line, then her own daily herb", any("Another time" in x for x in t) and E.getflag(s, C["FLAG_HOENN_DAILY_HERBALIST"]))

# 2. Next talk: ready text, menu (ADAMANT = DOWN once), the MINT.
s, t = talk(s, "brew", ["A", "A", "DOWN", "A"] + ["A"] * 8)
s = settle(s, "brew")
check("ADAMANT MINT given", E.has_item(s, C["ITEM_ADAMANT_MINT"]))
check("done + weekly flags set", E.getflag(s, C["FLAG_HOENN_ERRAND_HERBALIST_MINT_DONE"])
      and E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_HERBALIST_MINT"]))

# 3. Same week: only her herb line (the daily herb is already taken today).
s, t = talk(s, "same_week", ["A"] * 4)
s = settle(s, "same_week")
check("same week: no MINT offer", not any("MINT" in x for x in t))

# 4. Next week: offered again; UP from the top wraps to SERIOUS.
s = E.next_week(s, f"{OUT}/_4.ss")
g, n = map_of(MAP)
s = E.go(s, g, n, 4, 4, f"{OUT}/_5.ss")
s = E.set_hour(s, f"{OUT}/_6.ss", 12)
check("weekly flag cleared by the new week", not E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_HERBALIST_MINT"]))
s, t = talk(s, "next_week", ["A", "A", "UP", "A"] + ["A"] * 6)
s = settle(s, "next_week")
check("next week: SERIOUS MINT given", E.has_item(s, C["ITEM_SERIOUS_MINT"])
      and E.getflag(s, C["FLAG_HOENN_WEEKLY_ERRAND_HERBALIST_MINT"]))

print("FAILURES:", FAIL or "none")
