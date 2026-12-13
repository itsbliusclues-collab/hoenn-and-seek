"""K30 merge fix: BRENDAN and MAY are never in LITTLEROOT and KANTO at once.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
After MAY's call (back in HOENN): on a weekday they're outside LITTLEROOT; on a
weekend, while a KANTO tag battle is still to do, they're away. Once both tag
battles are done, the weekend no longer matters. After you beat them, the same
for their homes."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve

OUT = "bmlr"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_BM_PHONE", "FLAG_HOENN_BM_BACK_CALLED", "FLAG_HOENN_BEAT_BM",
            "FLAG_HOENN_HIDE_BM_OUTSIDE", "FLAG_HOENN_HIDE_BM_HOME",
            "FLAG_HOENN_TAG_KNOT", "FLAG_HOENN_TAG_BRENDAN_WON",
            "FLAG_HOENN_HIDE_TAG_CAPE", "FLAG_HOENN_HIDE_TAG_DOJO")
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


g, n = map_of("LittlerootTown")
s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 12)
s = E.poke(s, f"{OUT}/_3.ss", flags_on=[C["FLAG_HOENN_BM_PHONE"], C["FLAG_HOENN_BM_BACK_CALLED"]],
           flags_off=[C["FLAG_HOENN_HIDE_BM_OUTSIDE"]])
back = s


def visit(state, day, name):
    st = E.set_weekday(state, f"{OUT}/{name}_d.ss", day)
    st = E.go(st, g, n, 10, 12, f"{OUT}/{name}.ss")
    E.steps(st, f"{OUT}/{name}_s.ss", [("wait", 30), ("shot", f"{OUT}/{name}.png")])
    return st, E.getflag(st, C["FLAG_HOENN_HIDE_BM_OUTSIDE"]), E.getflag(st, C["FLAG_HOENN_HIDE_BM_HOME"])


print("== back in HOENN, KANTO tag battles still to do")
st, out_h, home_h = visit(back, "WED", "wed")
check("WEDNESDAY: outside LITTLEROOT", not out_h and home_h)
st, out_h, home_h = visit(st, "SAT", "sat")
check("SATURDAY: away (in KANTO)", out_h and home_h)
check("SATURDAY: MAY at the cape, BRENDAN at the DOJO",
      not E.getflag(st, C["FLAG_HOENN_HIDE_TAG_CAPE"]) and not E.getflag(st, C["FLAG_HOENN_HIDE_TAG_DOJO"]))

print("== MAY done, BRENDAN still to do")
s2 = E.poke(back, f"{OUT}/_4.ss", flags_on=[C["FLAG_HOENN_TAG_KNOT"]])
st, out_h, home_h = visit(s2, "SAT", "sat_may")
check("SATURDAY: still away while BRENDAN trains", out_h and home_h)

print("== both done")
s3 = E.poke(s2, f"{OUT}/_5.ss", flags_on=[C["FLAG_HOENN_TAG_BRENDAN_WON"]])
st, out_h, home_h = visit(s3, "SAT", "sat_done")
check("SATURDAY: outside LITTLEROOT again", not out_h and home_h)

print("== after you've beaten them")
s4 = E.poke(back, f"{OUT}/_6.ss", flags_on=[C["FLAG_HOENN_BEAT_BM"]])
st, out_h, home_h = visit(s4, "WED", "beat_wed")
check("WEDNESDAY: at home", out_h and not home_h)
st, out_h, home_h = visit(st, "SUN", "beat_sun")
check("SUNDAY: away (in KANTO)", out_h and home_h)

print("== before MAY's call: LITTLEROOT left alone")
s5 = E.poke(back, f"{OUT}/_7.ss", flags_off=[C["FLAG_HOENN_BM_BACK_CALLED"]], flags_on=[C["FLAG_HOENN_HIDE_BM_OUTSIDE"]])
st, out_h, home_h = visit(s5, "WED", "pre_wed")
check("before the call: nobody in LITTLEROOT", out_h and home_h)

print(f"\n{len(FAIL)} failure(s)")
sys.exit(1 if FAIL else 0)
