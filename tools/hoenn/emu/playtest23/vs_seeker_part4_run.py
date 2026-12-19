"""Vs. Seeker, part 4 (Dec 19; hoenn-docs/vs-seeker-feasibility.md): training days.
Run from ~/emu with TZ set, one test at a time.
  python3 vs_seeker_part4_run.py [answer|evening|night|journal|all]
answer:  JOEY (SATURDAY morning) answers every time on SATURDAY morning, and only
         sometimes on SATURDAY afternoon or on FRIDAY morning.
evening: GINA (SATURDAY day) still answers every time at 6 PM.
night:   RALPH (TUESDAY night) answers every time at 10 PM TUESDAY and 2 AM WEDNESDAY
         (the night began on TUESDAY), and not always at 10 PM WEDNESDAY.
journal: TODAY on a SATURDAY lists Morning, Daytime and Night training while you hold
         the Seeker (screenshots: who and where), and none of them without it."""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import pt
from pt import Emu, map_of, resolve

STEP_COUNTER, REMATCHES, REGISTERED = 4326, 4328, 1178   # SaveBlock1, offsetof (Dec 18)
ITEM_VS_SEEKER = 714
TRAINER_FLAGS_START = 1280

E = Emu("pt.gba", "pt.elf"); os.makedirs("vs4", exist_ok=True)
fails = 0
def check(ok, what):
    global fails; print(("PASS " if ok else "FAIL ") + what); fails += 0 if ok else 1

C = resolve("TRAINER_JOEY_HNS", "TRAINER_GINA_HNS", "TRAINER_RALPH_HNS", "TRAINER_TULLY_HNS",
            "FLAG_HIDE_ROUTE_30_NPCS", "FLAG_MOM_VISITED", "FLAG_HAS_MATCH_CALL",
            "FLAG_HIDE_GOLDENROD_ROCKETS", "FLAG_HOENN_GOT_SEEKERS_JOURNAL")
JOEY, GINA, RALPH, TULLY = (C[k] for k in ("TRAINER_JOEY_HNS", "TRAINER_GINA_HNS", "TRAINER_RALPH_HNS", "TRAINER_TULLY_HNS"))
tflag = lambda t: TRAINER_FLAGS_START + t
FOUGHT = [tflag(t) for t in (JOEY, GINA, RALPH, TULLY)]

def rematch_slot(first):
    base = E.s("gRematchTable")
    out = E.run(["loadstate pt/base.ss"] + [f"r16 {base + 16 * i:x}" for i in range(80)])
    for i, l in enumerate(out):
        if int(l.split(": ")[1], 16) == first:
            return i
    raise SystemExit(f"no rematch row for {first}")

s = E.start_clock(E.menu("pt/base.ss", "vs4/_0.ss"), "vs4/_1.ss")
BASE = E.poke(s, "vs4/_base.ss", flags_on=[C["FLAG_MOM_VISITED"]] + FOUGHT,
              flags_off=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_HIDE_ROUTE_30_NPCS"]])
SEEK = E.give_item(BASE, "vs4/_2.ss", ITEM_VS_SEEKER, 1, pocket=5)
E.run([f"loadstate {SEEK}", f"w16 {E.ptrs(SEEK)[0] + REGISTERED:x} {ITEM_VS_SEEKER}", "wait 2", "savestate vs4/seek.ss"])
SEEK = "vs4/seek.ss"

def at(day, hour, mapname, x, y, tag):
    st = E.set_weekday(SEEK, f"vs4/{tag}_d.ss", day)
    st = E.set_hour(st, f"vs4/{tag}_h.ss", hour)
    return E.go(st, *map_of(mapname), x, y, f"vs4/{tag}_w.ss")

def answers(state, slot, tries, tag):
    """How many of `tries` Seeker uses arm the trainer's rematch (charge reset each time)."""
    n = 0
    for k in range(tries):
        b = E.ptrs(state)[0]
        E.run([f"loadstate {state}", f"w16 {b + STEP_COUNTER:x} 100", f"w8 {b + REMATCHES + slot:x} 0",
               f"wait {3 + 11 * k}", "press SELECT 4", "wait 130", f"shot vs4/{tag}_{k}.png", "wait 190",
               f"savestate vs4/{tag}_{k}.ss"])
        v = int(E.run([f"loadstate vs4/{tag}_{k}.ss", f"r8 {E.ptrs(f'vs4/{tag}_{k}.ss')[0] + REMATCHES + slot:x}"])[0].split(": ")[1], 16)
        n += 1 if v else 0
    return n

cases = sys.argv[1:] or ["all"]
ALL = "all" in cases

if "answer" in cases or ALL:
    slot = rematch_slot(JOEY)
    print("    JOEY", E.clock(at("SAT", 8, "Route30_hns", 21, 28, "a1")))
    n = answers("vs4/a1_w.ss", slot, 6, "a1")
    check(n == 6, f"answer: JOEY answers SATURDAY morning ({n}/6)")
    n = answers(at("SAT", 13, "Route30_hns", 21, 28, "a2"), slot, 10, "a2")
    check(0 < n < 10, f"answer: SATURDAY afternoon only sometimes ({n}/10)")
    n = answers(at("FRI", 8, "Route30_hns", 21, 28, "a3"), slot, 10, "a3")
    check(0 < n < 10, f"answer: FRIDAY morning only sometimes ({n}/10)")

if "evening" in cases or ALL:
    slot = rematch_slot(GINA)
    x, y, _ = [p for p in pt.spots_next_to("Route34_hns", 32, 15) if pt.grid("Route34_hns")[p[1]][p[0]] == "."][0]
    n = answers(at("SAT", 18, "Route34_hns", x, y, "e1"), slot, 6, "e1")
    check(n == 6, f"evening: GINA (day) answers at 6 PM ({n}/6)")

if "night" in cases or ALL:
    slot = rematch_slot(RALPH)
    spot = pt.spots_next_to("Route32_hns", 25, 57)
    spot = [p for p in spot if pt.grid("Route32_hns")[p[1]][p[0]] == "."][0]
    n = answers(at("TUE", 22, "Route32_hns", spot[0], spot[1], "n1"), slot, 6, "n1")
    check(n == 6, f"night: RALPH answers TUESDAY 10 PM ({n}/6)")
    n = answers(at("WED", 2, "Route32_hns", spot[0], spot[1], "n2"), slot, 6, "n2")
    check(n == 6, f"night: and at 2 AM WEDNESDAY, still TUESDAY's night ({n}/6)")
    n = answers(at("WED", 22, "Route32_hns", spot[0], spot[1], "n3"), slot, 10, "n3")
    check(0 < n < 10, f"night: WEDNESDAY 10 PM only sometimes ({n}/10)")

def keys(seq, gap=20):
    return sum([[f"press {k} 4", f"wait {gap}"] for k in seq], [])

if "journal" in cases or ALL:
    flags = [2194, 582, 606, 771, 2204, C["FLAG_HOENN_GOT_SEEKERS_JOURNAL"], C["FLAG_HIDE_GOLDENROD_ROCKETS"]]
    for tag, src in (("j", SEEK), ("j0", BASE)):
        st = E.set_weekday(src, f"vs4/{tag}_d.ss", "SAT")
        st = E.set_hour(st, f"vs4/{tag}_h.ss", 12)
        st = E.go(st, *map_of("Route30_hns"), 21, 28, f"vs4/{tag}_w.ss")
        st = E.poke(st, f"vs4/{tag}_f.ss", flags_on=flags)
        cmds = [f"loadstate {st}"] + keys(["B", "B", "B"]) + ["wait 30"] + keys(["START", "DOWN", "A"]) + ["wait 150"] + \
               keys(["DOWN"] * 4) + keys(["A"]) + ["wait 120", f"shot vs4/{tag}_today.png"] + \
               keys(["DOWN"] * 40, 8) + ["wait 30", f"shot vs4/{tag}_end.png"]
        if tag == "j":
            for k in range(3):
                cmds += keys(["A"]) + ["wait 60", f"shot vs4/j_row{k}.png"] + keys(["B", "UP"])
        E.run(cmds, timeout=600)
    print("    journal: read vs4/j_today.png, vs4/j_end.png, vs4/j_row0-2.png, vs4/j0_end.png")

print("FAILURES", fails)
