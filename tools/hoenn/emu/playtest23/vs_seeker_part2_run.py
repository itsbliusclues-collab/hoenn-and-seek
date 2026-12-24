"""Vs. Seeker, part 2 (Dec 19; hoenn-docs/vs-seeker-feasibility.md): getting it and
your reputation. Run from ~/emu with TZ set, one test at a time.
  python3 vs_seeker_part2_run.py [walkup|hidden|wins|owned|sight|wally|calls|all]
walkup: ETHAN or LYRA's GOLDENROD scene gives the Seeker and walks off.
hidden: their object stays away during ROCKET's takeover, under 3 JOHTO BADGES,
        without their number, and once you have it.
wins:   a won rematch counts (9 -> 10, JOEY's bit) and 75 steps charge it at 10
        (not at 9).
owned:  JOEY is ROUTE 30's only rematch trainer, so once beaten again he answers
        every time.
sight:  from 50 wins an armed JOEY sees you 7 tiles away (his sight is 5); not at 49.
wally:  beaten at VICTORY ROAD, WALLY is at PROF. BIRCH's lab and battles you
        (his rematch team) whenever you talk to him.
calls:  ETHAN or LYRA's call at 10 wins, BRENDAN's once you carry it in HOENN."""
import sys, os, re, glob
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import pt
from pt import Emu, map_of, resolve

STEP_COUNTER, REMATCHES, REGISTERED = 4326, 4328, 1178   # SaveBlock1, offsetof (Dec 18)
ITEM_VS_SEEKER = 714
TRAINER_FLAGS_START, HOENN_TRAINERS_START, HOENN_TRAINER_FLAGS = 1280, 653, 0x1C00

E = Emu("pt.gba", "pt.elf"); os.makedirs("vs2", exist_ok=True)
fails = 0
def check(ok, what):
    global fails; print(("PASS " if ok else "FAIL ") + what); fails += 0 if ok else 1

def tflag(tid):
    return HOENN_TRAINER_FLAGS + tid - HOENN_TRAINERS_START if tid >= HOENN_TRAINERS_START else TRAINER_FLAGS_START + tid

def r8(state, addr):
    return int(E.run([f"loadstate {state}", f"r8 {addr:x}"])[0].split(": ")[1], 16)

C = resolve("FLAG_HOENN_NEIGHBOR_PHONE_LYRA", "FLAG_HOENN_NEIGHBOR_PHONE_ETHAN", "FLAG_HOENN_SEEKER_GIVEN",
            "FLAG_HOENN_HIDE_SEEKER_NEIGHBOR", "VAR_HOENN_VS_SEEKER_WINS", "VAR_HOENN_VS_SEEKER_BEATEN_0",
            "VAR_GOLDENROD_CITY_STATE", "FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY", "FLAG_HOENN_HIDE_LAB_WALLY",
            "TRAINER_WALLY_VR_2", "TRAINER_WALLY_VR_5", "FLAG_BADGE03_GET", "FLAG_BADGE04_GET",
            "FLAG_BADGE05_GET", "FLAG_BADGE06_GET", "FLAG_BADGE07_GET", "FLAG_BADGE08_GET",
            "FLAG_HIDE_ROUTE_30_NPCS", "FLAG_MOM_VISITED", "FLAG_HOENN_BM_PHONE",
            "FLAG_HOENN_CALL_SEEKER_NAME", "FLAG_HOENN_CALL_SEEKER_HOENN")
PHONE = [C["FLAG_HOENN_NEIGHBOR_PHONE_LYRA"], C["FLAG_HOENN_NEIGHBOR_PHONE_ETHAN"]]
JOEY_ON, JOEY_OFF = [C["FLAG_MOM_VISITED"]], [C["FLAG_HIDE_ROUTE_30_NPCS"]]
WINS, BEATEN0 = C["VAR_HOENN_VS_SEEKER_WINS"], C["VAR_HOENN_VS_SEEKER_BEATEN_0"]

s = E.start_clock(E.menu("pt/base.ss", "vs2/_0.ss"), "vs2/_1.ss"); s = E.set_hour(s, "vs2/_2.ss", 12)
BASE = s
SEEK = E.give_item(BASE, "vs2/_3.ss", ITEM_VS_SEEKER, 1, pocket=5)
sb1, _ = E.ptrs(SEEK)
E.run([f"loadstate {SEEK}", f"w16 {sb1 + REGISTERED:x} {ITEM_VS_SEEKER}", "wait 2", "savestate vs2/seek.ss"])
SEEK = "vs2/seek.ss"
GR = map_of("GoldenrodCity_hns")
R30 = map_of("Route30_hns")

def at_joey(state, out, wins, armed, extra_on=(), x=24, y=29):
    """JOEY beaten once (and his slot armed if asked), WINS set, on ROUTE 30 at (x,y).
    Arm after the warp: changing maps with the Seeker clears every rematch state."""
    st = E.poke(state, out + "_p.ss", flags_on=[tflag(7)] + JOEY_ON + list(extra_on), flags_off=JOEY_OFF, vars_={WINS: wins})
    st = E.go(st, *R30, x, y, out + "_w.ss")
    b = E.ptrs(st)[0]
    E.run([f"loadstate {st}", f"w8 {b + REMATCHES:x} {1 if armed else 0}", "wait 2", f"savestate {out}.ss"])
    return out + ".ss"

def use_seeker(state, out, wait=2):
    b = E.ptrs(state)[0]
    E.run([f"loadstate {state}", f"w16 {b + STEP_COUNTER:x} 100", f"wait {wait}", "press SELECT 4", "wait 200",
           f"shot {out}.png", "wait 120", f"savestate {out}.ss"])
    return out + ".ss"

def battle_joey(st, prefix):
    """Walk up to JOEY (20,28) and talk; returns (opponent, in battle, state)."""
    st = E.walk(st, prefix + "_walk.ss", "ULLL")
    st = E.steps(st, prefix + "_face.ss", [("LEFT", 2), ("wait", 20)])
    out = E.run([f"loadstate {st}"] + ["press A 4", "wait 60"] * 12 + ["wait 200",
           f"r16 {E.s('gTrainerBattleParameter') + 2:x}", f"r8 {E.s('gMain') + 0x439:x}", f"savestate {prefix}_b.ss"])
    return int(out[0].split(": ")[1], 16), bool(int(out[1].split(": ")[1], 16) & 2), prefix + "_b.ss"

def win(cur, prefix):
    for k in range(8):
        texts, still = E.fight(cur, prefix + "_after.ss", hp=1)
        if not still:
            break
        E.run([f"loadstate {prefix}_after.ss"] + ["press B 4", "wait 20"] * 6 + [f"savestate {prefix}_chunk.ss"])
        cur = prefix + "_chunk.ss"
    E.run([f"loadstate {prefix}_after.ss"] + ["press A 4", "wait 60"] * 10 + [f"savestate {prefix}_done.ss"])
    return prefix + "_done.ss"

cases = sys.argv[1:] or ["all"]
ALL = "all" in cases

if "walkup" in cases or ALL:
    st = E.poke(BASE, "vs2/wu_p.ss", flags_on=PHONE)
    st = E.go(st, *GR, 42, 15, "vs2/wu_w.ss")
    check(not E.getflag(st, C["FLAG_HOENN_HIDE_SEEKER_NEIGHBOR"]), "walkup: their object is out in GOLDENROD")
    texts = E.talk(st, "vs2/wu_t.ss", face="RIGHT", presses=24, shots="vs2/wu")
    print("   ", texts[:6])
    check(any("VS. SEEKER" in t for t in texts), "walkup: they explain the VS. SEEKER")
    check(E.has_item("vs2/wu_t.ss", ITEM_VS_SEEKER), "walkup: the Seeker is in the bag")
    check(E.getflag("vs2/wu_t.ss", C["FLAG_HOENN_SEEKER_GIVEN"]), "walkup: given flag set")
    gone = E.go("vs2/wu_t.ss", *GR, 42, 16, "vs2/wu_back.ss")
    check(E.getflag(gone, C["FLAG_HOENN_HIDE_SEEKER_NEIGHBOR"]), "walkup: gone on the next visit")

if "hidden" in cases or ALL:
    st = E.poke(BASE, "vs2/hd_1.ss", flags_on=PHONE, vars_={C["VAR_GOLDENROD_CITY_STATE"]: 6})
    check(E.getflag(E.go(st, *GR, 42, 16, "vs2/hd_1w.ss"), C["FLAG_HOENN_HIDE_SEEKER_NEIGHBOR"]), "hidden: during the takeover")
    st = E.poke(BASE, "vs2/hd_2.ss", flags_on=PHONE, flags_off=[C[f"FLAG_BADGE0{i}_GET"] for i in range(3, 9)])
    check(E.getflag(E.go(st, *GR, 42, 16, "vs2/hd_2w.ss"), C["FLAG_HOENN_HIDE_SEEKER_NEIGHBOR"]), "hidden: with 2 JOHTO BADGES")
    st = E.poke(BASE, "vs2/hd_3.ss", flags_off=PHONE)
    check(E.getflag(E.go(st, *GR, 42, 16, "vs2/hd_3w.ss"), C["FLAG_HOENN_HIDE_SEEKER_NEIGHBOR"]), "hidden: without their number")
    st = E.poke(SEEK, "vs2/hd_4.ss", flags_on=PHONE)
    check(E.getflag(E.go(st, *GR, 42, 16, "vs2/hd_4w.ss"), C["FLAG_HOENN_HIDE_SEEKER_NEIGHBOR"]), "hidden: once you have a Seeker")

if "wins" in cases or ALL:
    st = at_joey(SEEK, "vs2/wn", 9, True)
    opp, inb, b = battle_joey(st, "vs2/wn")
    check(inb and opp == 483, f"wins: armed JOEY rematch (got {opp})")
    if inb:
        done = win(b, "vs2/wn")
        check(E.getvar(done, WINS) == 10, f"wins: rematch win counted (wins {E.getvar(done, WINS)})")
        check(E.getvar(done, BEATEN0) & 1 == 1, "wins: JOEY's slot marked beaten in a rematch")
    for wins, expect in ((9, False), (10, True)):
        st = E.poke(SEEK, f"vs2/ch{wins}_p.ss", vars_={WINS: wins})
        st = E.go(st, *R30, 24, 29, f"vs2/ch{wins}_w.ss")
        b0 = E.ptrs(st)[0]
        E.run([f"loadstate {st}", f"w16 {b0 + STEP_COUNTER:x} 75", "wait 2", f"savestate vs2/ch{wins}.ss"])
        texts = E.talk(f"vs2/ch{wins}.ss", f"vs2/ch{wins}_t.ss", keys=["SELECT"] + ["B"] * 3, wait=150)
        charging = any("step" in t.lower() for t in texts)
        print(f"   wins {wins}: {texts[:2]}")
        check(charging != expect, f"wins: at {wins} wins 75 steps {'charge' if expect else 'do not charge'} it")

if "owned" in cases or ALL:
    BEAT = {BEATEN0: 1}
    ok = 0
    for t in range(4):
        st = E.poke(SEEK, f"vs2/ow{t}_p.ss", flags_on=[tflag(7), tflag(483)] + JOEY_ON, flags_off=JOEY_OFF, vars_={BEATEN0: 1, WINS: 1})
        st = E.go(st, *R30, 24, 29, f"vs2/ow{t}_w.ss")
        used = use_seeker(st, f"vs2/ow{t}", wait=2 + 17 * t)
        ok += r8(used, E.ptrs(used)[0] + REMATCHES) == 1
    check(ok == 4, f"owned: JOEY answered {ok} of 4 tries (ROUTE 30 is yours)")

if "sight" in cases or ALL:
    for wins, expect in ((49, False), (50, True)):
        st = at_joey(SEEK, f"vs2/sg{wins}", wins, True, x=27, y=29)
        joey = E.s('gObjectEvents')
        out = E.run([f"loadstate {st}", "press UP 16", "wait 4", f"r8 {E.s('gNoOfApproachingTrainers'):x}",
                     f"r8 {E.s('sGlobalScriptContextStatus'):x}", "wait 90", f"shot vs2/sight{wins}.png", f"savestate vs2/sg{wins}_2.ss"])
        n = max(int(out[0].split(": ")[1], 16), 1 if int(out[1].split(": ")[1], 16) == 1 else 0)
        print(f"   wins {wins}: {E.where('vs2/sg%d_2.ss' % wins)}, approaching {out[0]}, script {out[1]}")
        check((n > 0) == expect, f"sight: at {wins} wins JOEY {'comes' if expect else 'does not come'} from 7 tiles ({n} approaching)")

if "wally" in cases or ALL:
    # His own story comes first (2.3 H18). This is the day after H19, when he's resting at the lab.
    w = pt.resolve("VAR_HOENN_STORY_WALLY", "HOENN_WALLY_BREATHES", "FLAG_HOENN_DAILY_WALLY")
    h = E.poke("pt/birch1.ss", "vs2/wl_p.ss", flags_on=[tflag(C["TRAINER_WALLY_VR_2"]), w["FLAG_HOENN_DAILY_WALLY"]],
               vars_={w["VAR_HOENN_STORY_WALLY"]: w["HOENN_WALLY_BREATHES"]})
    lab = map_of("LittlerootTown_ProfessorBirchsLab")
    st = E.go(h, *lab, 9, 6, "vs2/wl_w.ss")
    check(not E.getflag(st, C["FLAG_HOENN_HIDE_LAB_WALLY"]) and E.getflag(st, C["FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY"]),
          "wally: at the lab, gone from VICTORY ROAD")
    texts = E.talk(st, "vs2/wl_t.ss", face="UP", presses=3, shots="vs2/wl")
    print("   ", texts[:3])
    check(any("always battle you" in t for t in texts), "wally: offers a battle")
    out = E.run(["loadstate vs2/wl_t.ss"] + ["press A 4", "wait 80"] * 6 + ["wait 300",
          f"r16 {E.s('gTrainerBattleParameter') + 2:x}", f"r8 {E.s('gMain') + 0x439:x}", "shot vs2/wally_battle.png"])
    opp, inb = int(out[0].split(": ")[1], 16), bool(int(out[1].split(": ")[1], 16) & 2)
    check(inb and opp == C["TRAINER_WALLY_VR_5"], f"wally: battle with his rematch team ({opp}, in battle {inb})")

if "calls" in cases or ALL:
    names = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                    for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
    cf = resolve(*names)
    mine = {C["FLAG_HOENN_CALL_SEEKER_NAME"], C["FLAG_HOENN_CALL_SEEKER_HOENN"]}
    done = [v for k, v in cf.items() if not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_") and v not in mine]
    done += list(range(cf["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], cf["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))
    gap = E.s("sEventCallGap")
    st = E.poke(SEEK, "vs2/cl_p.ss", flags_on=[0x1F3, C["FLAG_HOENN_SEEKER_GIVEN"]] + PHONE + done, vars_={WINS: 10, BEATEN0: 1})
    st = E.go(st, *map_of("NewBarkTown_hns"), 12, 12, "vs2/cl_w.ss")
    E.run([f"loadstate {st}", f"w8 {gap:x} 0", "wait 2", "savestate vs2/cl_0.ss"])
    texts = E.walk_read("vs2/cl_0.ss", "vs2/cl_1.ss", "LRLRLRLRLRLRLRLRLRLR", after=14, shots="vs2/callname")
    print("   ", texts[:4])
    check(any("keep asking me about you" in t for t in texts) and any("ROUTE 30" in t for t in texts),
          "calls: ETHAN or LYRA's call at 10 wins names ROUTE 30")
    h = E.poke("pt/birch1.ss", "vs2/ch_p.ss", flags_on=[0x1F3, C["FLAG_HOENN_SEEKER_GIVEN"], C["FLAG_HOENN_BM_PHONE"]] + done)
    h = E.give_item(h, "vs2/ch_g.ss", ITEM_VS_SEEKER, 1, pocket=5)
    st = E.go(h, *map_of("Route101"), 10, 10, "vs2/ch_w.ss")
    E.run([f"loadstate {st}", f"w8 {gap:x} 0", "wait 2", "savestate vs2/ch_0.ss"])
    texts = E.walk_read("vs2/ch_0.ss", "vs2/ch_1.ss", "LRLRLRLRLRLRLRLRLRLR", after=14, shots="vs2/callhoenn")
    print("   ", texts[:4])
    check(any("know the signal" in t for t in texts), "calls: BRENDAN's call in HOENN")

print("FAILURES", fails)
