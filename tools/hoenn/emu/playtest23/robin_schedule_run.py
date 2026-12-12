"""2.3 stories, K11: ROBIN's schedule after the RARE CANDY (Dec 12, Bryan).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/robin_schedule_run.py
From a poked state (VAR_HOENN_STORY_ROBIN 7, DONE), for each weekday and time:
ROBIN is on ROUTE 1 with PIDGEOT in the morning, at OAK's lab on MONDAY, WEDNESDAY
and FRIDAY days (ROUTE 1 the other days), in PALLET in the evening and nowhere at
night; each place's line is checked by talking to them. Before the RARE CANDY
(state 6, CALLED) they're on ROUTE 1 at any hour.
Screenshots + log in ~/emu/robin_sched/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve

OUT = "robin_sched"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_ROBIN", "FLAG_HOENN_HIDE_ROBIN_PIDGEOT", "FLAG_HOENN_HIDE_ROBIN_LAB",
            "FLAG_HOENN_HIDE_ROBIN_PALLET")
V = C["VAR_HOENN_STORY_ROBIN"]
FAIL = []
PLACES = {"ROUTE1": ("Route1_hns", 16, 31, "FLAG_HOENN_HIDE_ROBIN_PIDGEOT", "train here every"),
          "LAB": ("PalletTown_Lab_hns", 11, 18, "FLAG_HOENN_HIDE_ROBIN_LAB", "field notes"),
          "PALLET": ("PalletTown_hns", 13, 15, "FLAG_HOENN_HIDE_ROBIN_PALLET", "home for dinner")}


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def where(state, day, hour, tag, lines=True):
    """Visit all three places on `day` at `hour`; return the place ROBIN is shown at
    (or None), and the line they say there."""
    s = E.set_weekday(state, f"{OUT}/{tag}_d.ss", day)
    s = E.set_hour(s, f"{OUT}/{tag}_h.ss", hour)
    found, line = [], ""
    for name, (mapname, x, y, flag, words) in PLACES.items():
        g, m = map_of(mapname)
        st = E.go(s, g, m, x, y, f"{OUT}/{tag}_{name}.ss")
        if not E.getflag(st, C[flag]):
            found.append(name)
            t = E.talk(st, f"{OUT}/{tag}_{name}_t.ss", face="UP", presses=6,
                       shots=f"{OUT}/{tag}_{name}")
            line = " / ".join(t)
            if lines:
                check(f"{tag}: {name} line", any(words in x for x in t))
    return found, line


base = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
done = E.poke(base, f"{OUT}/done.ss", vars_={V: 7})
called = E.poke(base, f"{OUT}/called.ss", vars_={V: 6})

CASES = [("MON", 8, "ROUTE1"), ("MON", 13, "LAB"), ("TUE", 13, "ROUTE1"), ("WED", 13, "LAB"),
         ("THU", 13, "ROUTE1"), ("FRI", 13, "LAB"), ("SAT", 13, "ROUTE1"), ("SUN", 13, "ROUTE1"),
         ("TUE", 18, "PALLET"), ("FRI", 18, "PALLET"), ("WED", 22, None), ("SAT", 3, None)]
for day, hour, want in CASES:
    tag = f"{day}{hour}"
    found, line = where(done, day, hour, tag)
    print(f"    {tag}: {found} {line[:120]}")
    check(f"{tag}: ROBIN at {want or 'nowhere'}", found == ([want] if want else []))

for day, hour in [("MON", 13), ("TUE", 22)]:
    tag = f"called{day}{hour}"
    found, line = where(called, day, hour, tag, lines=False)
    check(f"{tag}: before the RARE CANDY, on ROUTE 1", found == ["ROUTE1"])
print("FAILURES:", FAIL or "none")
