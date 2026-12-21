"""Vs. Seeker, part 1 (Dec 18; hoenn-docs/vs-seeker-feasibility.md): the engine.
Uses the Seeker (registered, SELECT) next to JOEY (ROUTE 30), ROSE (ROUTE 118)
and NICOLAS (METEOR FALLS 1F 2R, a cave), retrying until the trainer answers
(31%), then checks the "wants a rematch" byte is 1, that the rematch team is the
right one, that the byte clears after the battle, and that a player without
the Seeker keeps the phone's step counter. Run from ~/emu with TZ set.
  python3 vs_seeker_run.py [joey|rose|nicolas|phone|calls|charge|all]"""
import sys, os, re, glob
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from pt import Emu, map_of, resolve

# SaveBlock1 offsets in this build (offsetof, Dec 18)
STEP_COUNTER, REMATCHES, REGISTERED = 4326, 4328, 1178
ITEM_VS_SEEKER = 714
TRAINER_FLAGS_START, HOENN_TRAINERS_START, HOENN_TRAINER_FLAGS = 1280, 653, 0x1C00

E = Emu("pt.gba", "pt.elf"); os.makedirs("vss", exist_ok=True)
fails = 0
def check(ok, what):
    global fails; print(("PASS " if ok else "FAIL ") + what); fails += 0 if ok else 1

def tflag(tid):
    return HOENN_TRAINER_FLAGS + tid - HOENN_TRAINERS_START if tid >= HOENN_TRAINERS_START else TRAINER_FLAGS_START + tid

def r8(state, addr):
    return int(E.run([f"loadstate {state}", f"r8 {addr:x}"])[0].split(": ")[1], 16)

def r16(state, addr):
    return int(E.run([f"loadstate {state}", f"r16 {addr:x}"])[0].split(": ")[1], 16)

s = E.start_clock(E.menu("pt/base.ss", "vss/_0.ss"), "vss/_1.ss"); s = E.set_hour(s, "vss/_2.ss", 12)
s = E.give_item(s, "vss/_3.ss", ITEM_VS_SEEKER, 1, pocket=5)
sb1, _ = E.ptrs(s)
E.run([f"loadstate {s}", f"w16 {sb1 + REGISTERED:x} {ITEM_VS_SEEKER}", "wait 2", "savestate vss/base.ss"])
check(E.has_item("vss/base.ss", ITEM_VS_SEEKER), "the Seeker is in the bag")

FL = resolve("FLAG_HIDE_ROUTE_30_NPCS", "FLAG_MOM_VISITED")
SCENE = {"joey": ([FL["FLAG_MOM_VISITED"]], [FL["FLAG_HIDE_ROUTE_30_NPCS"]])}  # the route's trainers out, the old scene's JOEY gone

def seek_until_answer(name, mapname, x, y, first, slot, tries=20):
    """Warp next to the trainer with a charged Seeker and use it until they answer.
    Returns the state right after the answer, or None."""
    g, n = map_of(mapname)
    on, off = SCENE.get(name, ([], []))
    st = E.poke("vss/base.ss", f"vss/{name}_f.ss", flags_on=[tflag(first)] + on, flags_off=off)
    for t in range(tries):
        w = E.go(st, g, n, x, y, f"vss/{name}_w.ss")
        sb1, _ = E.ptrs(w)
        E.run([f"loadstate {w}", f"w16 {sb1 + STEP_COUNTER:x} 100", f"wait {2 + 13 * t}",  # vary the frame: the answer is Random()
               "press SELECT 4", "wait 200", f"shot vss/{name}_emote{t}.png", "wait 120", f"shot vss/{name}_try{t}.png", f"savestate vss/{name}_used.ss"])
        if r8(f"vss/{name}_used.ss", sb1 + REMATCHES + slot):
            print(f"   {name}: answered on try {t + 1}")
            return f"vss/{name}_used.ss"
    return None

def trainer_case(name, mapname, x, y, first, expect, slot, approach_path, face=None):
    used = seek_until_answer(name, mapname, x, y, first, slot)
    check(used is not None, f"{name}: answered the Seeker")
    if not used:
        return
    sb1, _ = E.ptrs(used)
    check(r8(used, sb1 + REMATCHES + slot) == 1, f"{name}: the rematch byte is 1 (not a truncated trainer ID)")
    E.run([f"loadstate {used}", "press B 4", "wait 30", f"shot vss/{name}_answer.png"])
    # Walk into sight (or talk), and the battle starts with the rematch team
    st = E.walk(used, f"vss/{name}_walk.ss", approach_path) if approach_path else used
    if face:
        st = E.steps(st, f"vss/{name}_face.ss", [(face, 2), ("wait", 20)])
    cmds = [f"loadstate {st}"] + ["press A 4", "wait 60"] * 12 + ["wait 200", f"shot vss/{name}_battle.png",
            f"r16 {E.s('gTrainerBattleParameter') + 2:x}", f"r8 {E.s('gMain') + 0x439:x}", f"savestate vss/{name}_b.ss"]
    out = E.run(cmds)
    opp, inb = int(out[0].split(": ")[1], 16), int(out[1].split(": ")[1], 16) & 2
    check(inb and opp == expect, f"{name}: battle with the rematch team {expect} (got {opp}, in battle {bool(inb)})")
    if inb:
        cur = f"vss/{name}_b.ss"
        for k in range(8):  # Hoenn rematch teams are six strong: fight in chunks, B out of any menu between
            texts, still = E.fight(cur, f"vss/{name}_after.ss", hp=1)
            if not still:
                break
            E.run([f"loadstate vss/{name}_after.ss"] + ["press B 4", "wait 20"] * 6 + [f"savestate vss/{name}_chunk.ss"])
            cur = f"vss/{name}_chunk.ss"
        E.run([f"loadstate vss/{name}_after.ss"] + ["press A 4", "wait 60"] * 10 + [f"savestate vss/{name}_done.ss"])
        done = f"vss/{name}_done.ss"
        sb1d, _ = E.ptrs(done)  # SaveBlock1 moves around
        check(not E.where(done)[3] and r8(done, sb1d + REMATCHES + slot) == 0, f"{name}: battle over, rematch byte cleared")
        check(E.getflag(f"vss/{name}_done.ss", tflag(expect)), f"{name}: rematch team marked fought")

cases = sys.argv[1:] or ["all"]
if "joey" in cases or "all" in cases:
    # JOEY (20,28): use the Seeker from (24,29), then walk up to him (he spins while he waits,
    # so he may spot you on the way) and talk
    trainer_case("joey", "Route30_hns", 24, 29, 7, 483, 0, "ULLL", face="LEFT")
if "rose" in cases or "all" in cases:
    # ROSE (7,12) faces up: use it from (8,10), walk down beside her and talk
    trainer_case("rose", "Route118", 8, 10, 854, 855, 56, "DD", face="LEFT")
if "nicolas" in cases or "all" in cases:
    # NICOLAS (13,2) faces down, sight 1, a cave map: use it from (11,3), walk up beside him and talk
    trainer_case("nicolas", "MeteorFalls_1F_2R", 11, 3, 831, 832, 53, "UR", face="RIGHT")
if "phone" in cases or "all" in cases:
    # Without the Seeker, the phone's rematch step counter keeps counting past 100
    g, n = map_of("Route30_hns")
    w = E.go("pt/base.ss", g, n, 24, 29, "vss/ph_w.ss")
    sb1, _ = E.ptrs(w)
    E.run([f"loadstate {w}", f"w16 {sb1 + STEP_COUNTER:x} 150", "wait 2", "savestate vss/ph_0.ss"])
    st = E.walk("vss/ph_0.ss", "vss/ph_1.ss", "LRLRLR")
    c = r16(st, sb1 + STEP_COUNTER)
    check(c >= 150, f"phone: step counter not reset without the Seeker (150 -> {c})")
if "calls" in cases or "all" in cases:
    # With the Seeker, JOEY's 255-steps-on-his-route call still rings but no longer arms a rematch
    g, n = map_of("Route30_hns")
    import pt
    names = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                    for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
    cf = resolve(*names)  # every event call done, so none rings first
    calls_on = [v for k, v in cf.items() if not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_")]
    calls_on += list(range(cf["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], cf["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))
    st = E.poke("vss/base.ss", "vss/c_f.ss", flags_on=[tflag(7), 0x1F3, 0x310] + SCENE["joey"][0] + calls_on, flags_off=SCENE["joey"][1])
    w = E.go(st, g, n, 24, 29, "vss/c_w.ss")
    w = E.walk(w, "vss/c_1.ss", "LRL")  # the route counter learns the map
    w = E.poke(w, "vss/c_2.ss", vars_={0x40A1: 254})
    texts = E.walk_read(w, "vss/c_3.ss", "RL", after=14)
    sb1, _ = E.ptrs("vss/c_3.ss")
    check(any("JOEY" in t.upper() or "RATTATA" in t.upper() or "ROUTE 30" in t.upper() for t in texts), f"calls: JOEY's route call rang ({texts[:2]})")
    check(r8("vss/c_3.ss", sb1 + REMATCHES + 0) == 0, "calls: the call didn't arm a rematch")
    # Control: the same call without the Seeker asks for a battle and arms the rematch
    st = E.poke("vss/_2.ss", "vss/cc_f.ss", flags_on=[tflag(7), 0x1F3, 0x310] + SCENE["joey"][0] + calls_on, flags_off=SCENE["joey"][1])
    w = E.walk(E.go(st, g, n, 24, 29, "vss/cc_w.ss"), "vss/cc_1.ss", "LRL")
    w = E.poke(w, "vss/cc_2.ss", vars_={0x40A1: 254})
    texts = E.walk_read(w, "vss/cc_3.ss", "RL", after=14)
    sb1, _ = E.ptrs("vss/cc_3.ss")
    check(r8("vss/cc_3.ss", sb1 + REMATCHES + 0) != 0, f"calls: without the Seeker the same call arms it ({texts[:1]})")
if "charge" in cases or "all" in cases:
    # The recharge finishing (100 steps after an answer) runs its script and lets you walk on
    used = "vss/joey_used.ss"
    if os.path.exists(used):
        sb1, _ = E.ptrs(used)
        st = E.run([f"loadstate {used}", "press B 4", "wait 30", f"w16 {sb1 + STEP_COUNTER:x} {99 << 8 | 100}", "wait 2", "savestate vss/ch_0.ss"])
        st = E.walk("vss/ch_0.ss", "vss/ch_1.ss", "DDU")
        sb1, _ = E.ptrs(st)
        check(r16(st, sb1 + STEP_COUNTER) >> 8 == 0 and r8(st, sb1 + REMATCHES) == 0 and E.where(st)[1:3] != (24, 29),
              f"charge: recharge done, rematch states cleared, you can walk ({E.where(st)})")
print("FAILURES", fails)
