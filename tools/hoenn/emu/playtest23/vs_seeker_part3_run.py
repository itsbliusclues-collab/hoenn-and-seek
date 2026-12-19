"""Vs. Seeker, part 3 (Dec 19; hoenn-docs/vs-seeker-feasibility.md): the phone trainers'
lines. Run from ~/emu with TZ set, one test at a time.
  python3 vs_seeker_part3_run.py [number|talk|gift|hoenn|all]
number: beating JOEY the first time with the Seeker gives his VS. SEEKER line after the
        POKéGEAR registration; without it, no such line.
talk:   JOEY beaten once only says his usual after-battle line; once you've beaten his
        rematch team, each talk gives the next of his old phone small talk lines, then his
        after-rematch line.
gift:   WADE (his route owned, so he always answers) has a gift one answer in four: the
        Seeker shows a heart, talking hands over the BERRY, the next talk is the rematch.
hoenn:  ROSE (generated Hoenn script) does the same small talk once her rematch team is
        beaten."""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import pt
from pt import Emu, map_of, resolve

STEP_COUNTER, REMATCHES, REGISTERED = 4326, 4328, 1178   # SaveBlock1, offsetof (Dec 18)
ITEM_VS_SEEKER = 714
TRAINER_FLAGS_START, HOENN_TRAINERS_START, HOENN_TRAINER_FLAGS = 1280, 653, 0x1C00

E = Emu("pt.gba", "pt.elf"); os.makedirs("vs3", exist_ok=True)
fails = 0
def check(ok, what):
    global fails; print(("PASS " if ok else "FAIL ") + what); fails += 0 if ok else 1

def tflag(tid):
    return HOENN_TRAINER_FLAGS + tid - HOENN_TRAINERS_START if tid >= HOENN_TRAINERS_START else TRAINER_FLAGS_START + tid

C = resolve("TRAINER_JOEY_HNS", "TRAINER_WADE_HNS", "TRAINER_ROSE_1", "FLAG_HIDE_ROUTE_30_NPCS", "FLAG_MOM_VISITED",
            "FLAG_WADE_HAS_ITEM_HNS", "VAR_WADE_ITEM_HNS", "VAR_HOENN_VS_SEEKER_BEATEN_0", "FLAG_HAS_MATCH_CALL")
JOEY, WADE, ROSE = C["TRAINER_JOEY_HNS"], C["TRAINER_WADE_HNS"], C["TRAINER_ROSE_1"]
JOEY_ON, JOEY_OFF = [C["FLAG_MOM_VISITED"]], [C["FLAG_HIDE_ROUTE_30_NPCS"]]
BEATEN0 = C["VAR_HOENN_VS_SEEKER_BEATEN_0"]

def rematch_row(first):
    """(slot, trainerIds) of a trainer's gRematchTable row (16 bytes: 5 ids, group, num, padding)."""
    base = E.s("gRematchTable")
    out = E.run(["loadstate pt/base.ss"] + [f"r16 {base + 16 * i:x}" for i in range(80)])
    for i, l in enumerate(out):
        if int(l.split(": ")[1], 16) == first:
            ids = E.run(["loadstate pt/base.ss"] + [f"r16 {base + 16 * i + 2 * k:x}" for k in range(5)])
            return i, [int(x.split(": ")[1], 16) for x in ids]
    raise SystemExit(f"no rematch row for {first}")

s = E.start_clock(E.menu("pt/base.ss", "vs3/_0.ss"), "vs3/_1.ss"); s = E.set_hour(s, "vs3/_2.ss", 12)
BASE = E.poke(s, "vs3/_base.ss", flags_off=[C["FLAG_HAS_MATCH_CALL"]])   # no calls in the middle of a test
SEEK = E.give_item(BASE, "vs3/_3.ss", ITEM_VS_SEEKER, 1, pocket=5)
sb1, _ = E.ptrs(SEEK)
E.run([f"loadstate {SEEK}", f"w16 {sb1 + REGISTERED:x} {ITEM_VS_SEEKER}", "wait 2", "savestate vs3/seek.ss"])
SEEK = "vs3/seek.ss"
R30, R31, R118 = map_of("Route30_hns"), map_of("Route31_hns"), map_of("Route118")
JOEY_SLOT, JOEY_IDS = rematch_row(JOEY)

def joey_first_battle(state, prefix):
    """Walk up to an unfought JOEY (20,28) and battle him; returns the texts after the win."""
    st = E.poke(state, prefix + "_p.ss", flags_on=JOEY_ON, flags_off=JOEY_OFF + [tflag(JOEY)])
    st = E.go(st, *R30, 24, 29, prefix + "_w.ss")
    st = E.walk(st, prefix + "_walk.ss", "ULLL")
    st = E.steps(st, prefix + "_up.ss", [("LEFT", 2), ("wait", 20)])
    E.run([f"loadstate {st}"] + ["press A 4", "wait 60"] * 6 + ["wait 300", f"savestate {prefix}_b.ss"])
    cur = prefix + "_b.ss"
    seen = []
    for k in range(20):  # short chunks, so the bot stops pressing A soon after the battle
        texts, still = E.fight(cur, prefix + "_f.ss", rounds=4, hp=1)
        seen += texts
        if not still:
            break
        cur = prefix + "_f.ss"
    return seen + E.talk(prefix + "_f.ss", prefix + "_after.ss", presses=10, wait=90, shots=prefix)

cases = sys.argv[1:] or ["all"]
ALL = "all" in cases

if "number" in cases or ALL:
    t = joey_first_battle(SEEK, "vs3/nm")
    print("   ", t)
    check(any("Registered" in x for x in t), "number: JOEY registered in the POKéGEAR")
    check(any("VS. SEEKER" in x and "ROUTE 30" in x for x in t), "number: his VS. SEEKER line follows")
    t = joey_first_battle(BASE, "vs3/nm0")
    print("   ", t)
    check(any("Registered" in x for x in t) and not any("VS. SEEKER" in x for x in t),
          "number: without the Seeker, no VS. SEEKER line")

if "talk" in cases or ALL:
    st = E.poke(BASE, "vs3/tk0.ss", flags_on=JOEY_ON + [tflag(JOEY)], flags_off=JOEY_OFF + [tflag(i) for i in JOEY_IDS[1:]])
    st = E.go(st, *R30, 21, 28, "vs3/tk0w.ss")
    t = E.talk(st, "vs3/tk0t.ss", face="LEFT", presses=4)
    print("   ", t)
    check(t and not any("raring" in x or "sharper" in x for x in t), "talk: before a rematch, his usual line")
    st = E.poke(BASE, "vs3/tk1.ss", flags_on=JOEY_ON + [tflag(JOEY), tflag(JOEY_IDS[1])], flags_off=JOEY_OFF)
    cur = E.go(st, *R30, 21, 28, "vs3/tk1w.ss")
    # Keep pressing A: each closed box is followed by a new talk, so the lines come in turn.
    t = E.talk(cur, "vs3/tk_all.ss", face="LEFT", presses=16, shots="vs3/tk")
    print("   ", t)
    order = [next((k for k in ("raring", "sharper", "strategies") if k in x), None) for x in t]
    order = [o for o in order if o]
    seen = order + [None] * 4
    check(seen[0] == "raring", "talk: first small-talk line")
    check(seen[1] == "sharper", "talk: next talk, next line")
    check(seen[2] == "strategies", "talk: then his after-rematch line")
    check("{STR_VAR" not in " ".join(t) and "RATTATA" in t[0], "talk: the Pokémon is filled in")

if "gift" in cases or ALL:
    slot, ids = rematch_row(WADE)
    st = E.poke(SEEK, "vs3/gf_p.ss", flags_on=[tflag(WADE)], flags_off=[C["FLAG_WADE_HAS_ITEM_HNS"]],
                vars_={BEATEN0 + slot // 16: 1 << (slot % 16)})
    st = E.go(st, *R31, 25, 18, "vs3/gf_w.ss")
    got = None
    for k in range(24):
        b = E.ptrs(st)[0]
        E.run([f"loadstate {st}", f"w16 {b + STEP_COUNTER:x} 100", f"w8 {b + REMATCHES + slot:x} 0",
               f"wait {3 + 7 * k}", "press SELECT 4", "wait 130", f"shot vs3/gf_{k}.png", "wait 190", f"savestate vs3/gf_{k}.ss"])
        if E.getflag(f"vs3/gf_{k}.ss", C["FLAG_WADE_HAS_ITEM_HNS"]):
            got = k
            break
    check(got is not None, f"gift: WADE found something after {got} tries (1 in 4 per answer)")
    if got is not None:
        item = E.getvar(f"vs3/gf_{got}.ss", C["VAR_WADE_ITEM_HNS"])
        t = pt.talk_to(E, f"vs3/gf_{got}.ss", "Route31_hns", "Bugcatcher_Wade", "vs3/gf_t.ss", presses=8)
        print("   ", t)
        check(any("found something" in x for x in t), "gift: he hands it over when you talk")
        check(E.has_item("vs3/gf_t.ss", item), f"gift: the item ({item}) is in the bag")
        check(not E.getflag("vs3/gf_t.ss", C["FLAG_WADE_HAS_ITEM_HNS"]), "gift: flag cleared")
        # Talk again from where you stand. talk_to warped next to him, which clears the
        # Seeker's rematches, so arm his slot again as the Seeker had.
        E.run(["loadstate vs3/gf_t.ss", f"w8 {E.ptrs('vs3/gf_t.ss')[0] + REMATCHES + slot:x} 1"] + ["press B 4", "wait 30"] * 3 + ["press A 4", "wait 60"] * 6 +
              ["wait 300", f"r8 {E.s('gMain') + 0x439:x}", "savestate vs3/gf_r.ss"])
        inb = bool(int(E.run(["loadstate vs3/gf_r.ss", f"r8 {E.s('gMain') + 0x439:x}"])[0].split(": ")[1], 16) & 2)
        check(inb, "gift: the next talk is the rematch")

if "hoenn" in cases or ALL:
    slot, ids = rematch_row(ROSE)
    st = E.poke("pt/birch1.ss", "vs3/hn_p.ss", flags_on=[tflag(ROSE), tflag(ids[1])])
    cur = E.go(st, *R118, 7, 11, "vs3/hn_w.ss")
    t = E.talk(cur, "vs3/hn_all.ss", face="DOWN", presses=12, shots="vs3/hn")
    print("   ", t)
    order = [next((k for k in ("smell of the flowers", "blooming", "aroma") if k in x), None) for x in t]
    order = [o for o in order if o] + [None] * 3
    check(order[0] == "smell of the flowers", "hoenn: ROSE's first small-talk line")
    check(order[1] == "blooming", "hoenn: her second")
    check(order[2] == "aroma", "hoenn: then her after-rematch line")

print("FAILS:", fails)
