"""Sinnoh visitors: the one-offs PAUL, REGGIE, ZOEY and RILEY (Dec 21;
hoenn-docs/sinnoh-cameos-plan.md, "Tier 3"). Run from ~/emu after
tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
REGGIE (ROUTE 34 DAY-CARE) after the JOHTO title; PAUL (BATTLE FRONTIER dock)
after the KANTO title, one battle a week; REGGIE's DESTINY KNOT once PAUL is
beaten. ZOEY (LILYCOVE CONTEST HALL) once DAWN is met, its SAILOR away while
she's in; her battle after WALLACE gives a ZOOM LENS. RILEY (MT. SILVER) reads
the lead's aura, battles once a week, the first win gives a RIOLU EGG.
Last, ETHAN or LYRA's call about the visitors. Shots + log in ~/emu/sinnoh_extras/."""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
import pt
from pt import Emu, map_of, resolve, spots_next_to
from hoenn_items import item_ids

OUT = "sinnoh_extras"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["FLAG_HAS_MATCH_CALL", "FLAG_DISABLE_TRAINERS", "FLAG_SYS_GAME_CLEAR",
         "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_MET_VISITOR_DAWN", "FLAG_HOENN_STAMP_WALLACE",
         "FLAG_HOENN_HIDE_PAUL", "FLAG_HOENN_MET_PAUL", "FLAG_HOENN_BEAT_PAUL",
         "FLAG_HOENN_HIDE_REGGIE", "FLAG_HOENN_REGGIE_GIFT", "FLAG_HOENN_HIDE_ZOEY",
         "FLAG_HOENN_BEAT_ZOEY", "FLAG_HOENN_ZOEY_HALL_AWAY", "FLAG_HOENN_HIDE_RILEY",
         "FLAG_HOENN_BEAT_RILEY", "FLAG_HOENN_RILEY_GIFT",
         "FLAG_HOENN_NEIGHBOR_PHONE_LYRA", "FLAG_HOENN_HEARD_VISITOR_ROWAN",
         "VAR_HOENN_PAUL_WEEK", "VAR_HOENN_RILEY_WEEK"]
C = resolve(*NAMES)
C2 = resolve("SPECIES_RIOLU")
ITEMS = item_ids("ITEM_DESTINY_KNOT", "ITEM_ZOOM_LENS")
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


def visit(state, mapname, xy, name, pick=None):
    g, n = map_of(mapname)
    sx, sy, face = pick if pick else spots_next_to(mapname, *xy)[0]
    return E.go(state, g, n, sx, sy, f"{OUT}/{name}_go.ss"), face


def talk(st, face, name, presses=10):
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, wait=100, shots=f"{OUT}/{name}")
    show(name, t)
    return out, t


def win(state, name):
    bm, ep = E.s("gBattleMons"), E.s("gEnemyParty")
    cmds = [f"loadstate {state}", "wait 700"] + [f"w16 {ep + 100 * i + 86:x} 0" for i in range(1, 6)]
    cmds += [f"w16 {bm + 136 + 42:x} 1"]
    for _ in range(120):
        cmds += [f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    cmds += [f"savestate {OUT}/{name}.ss", f"shot {OUT}/{name}.png"]
    E.run(cmds)
    return f"{OUT}/{name}.ss"


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/_2.ss", flags_off=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_SYS_GAME_CLEAR"],
                                         C["FLAG_IS_KANTO_CHAMPION"]],
           flags_on=[C["FLAG_DISABLE_TRAINERS"]])
s = E.set_battle_style(s, f"{OUT}/_3.ss")
s = E.set_hour(s, f"{OUT}/_4.ss", 12)

# REGGIE and PAUL wait for their titles.
o, _ = visit(s, "Route34_DayCare_hns", (3, 3), "reggie_early")
check("REGGIE: not before the JOHTO title", E.getflag(o, C["FLAG_HOENN_HIDE_REGGIE"]))
o, _ = visit(s, "BattleFrontier_OutsideWest_hns", (25, 66), "paul_early")
check("PAUL: not before the KANTO title", E.getflag(o, C["FLAG_HOENN_HIDE_PAUL"]))
s = E.poke(s, f"{OUT}/_5.ss", flags_on=[C["FLAG_SYS_GAME_CLEAR"], C["FLAG_IS_KANTO_CHAMPION"]])

st, face = visit(s, "Route34_DayCare_hns", (3, 3), "reggie")
check("REGGIE: at the DAY-CARE", not E.getflag(st, C["FLAG_HOENN_HIDE_REGGIE"]))
E.run([f"loadstate {st}", f"shot {OUT}/reggie_scene.png"])
st, t = talk(st, face, "reggie_first", presses=8)
check("REGGIE: talks", len(t) > 0)
st = settle(st, "reggie_first")

st, face = visit(st, "BattleFrontier_OutsideWest_hns", (25, 66), "paul")
check("PAUL: on the dock", not E.getflag(st, C["FLAG_HOENN_HIDE_PAUL"]))
E.run([f"loadstate {st}", f"shot {OUT}/paul_scene.png"])
b, t = talk(st, face, "paul_first", presses=5)
w = win(b, "paul_won")
st, t = talk(w, face, "paul_after", presses=8)
st = settle(st, "paul_after")
check("PAUL: beaten", E.getflag(st, C["FLAG_HOENN_BEAT_PAUL"]))
check("PAUL: week used", E.getvar(st, C["VAR_HOENN_PAUL_WEEK"]) & 0x8000)
st2, t = talk(st, face, "paul_wait", presses=4)
check("PAUL: no second battle this week", len(t) > 0 and not any("What will" in x for x in t))

st, face = visit(st, "Route34_DayCare_hns", (3, 3), "reggie2")
st, t = talk(st, face, "reggie_knot", presses=10)
st = settle(st, "reggie_knot")
check("REGGIE: DESTINY KNOT after PAUL", E.has_item(st, ITEMS["ITEM_DESTINY_KNOT"]))
check("REGGIE: gift flag", E.getflag(st, C["FLAG_HOENN_REGGIE_GIFT"]))

# ZOEY: after DAWN; the SAILOR steps out.
o, _ = visit(st, "LilycoveCity_ContestHall_hoenn", (23, 26), "zoey_early")
check("ZOEY: not before DAWN", E.getflag(o, C["FLAG_HOENN_HIDE_ZOEY"]))
check("ZOEY: SAILOR there before DAWN", not E.getflag(o, C["FLAG_HOENN_ZOEY_HALL_AWAY"]))
st = E.poke(st, f"{OUT}/_6.ss", flags_on=[C["FLAG_HOENN_MET_VISITOR_DAWN"]],
            flags_off=[C["FLAG_HOENN_STAMP_WALLACE"]])
z, face = visit(st, "LilycoveCity_ContestHall_hoenn", (23, 26), "zoey")
check("ZOEY: in the hall", not E.getflag(z, C["FLAG_HOENN_HIDE_ZOEY"]))
check("ZOEY: SAILOR away", E.getflag(z, C["FLAG_HOENN_ZOEY_HALL_AWAY"]))
E.run([f"loadstate {z}", f"shot {OUT}/zoey_scene.png"])
z, t = talk(z, face, "zoey_first", presses=8)
z = settle(z, "zoey_first")
z, t = talk(z, face, "zoey_locked", presses=6)
z = settle(z, "zoey_locked")
check("ZOEY: no battle before WALLACE", not E.getflag(z, C["FLAG_HOENN_BEAT_ZOEY"]))
z = E.poke(z, f"{OUT}/_7.ss", flags_on=[C["FLAG_HOENN_STAMP_WALLACE"]])
b, t = talk(z, face, "zoey_challenge", presses=4)
w = win(b, "zoey_won")
z, t = talk(w, face, "zoey_after", presses=10)
z = settle(z, "zoey_after")
check("ZOEY: beaten", E.getflag(z, C["FLAG_HOENN_BEAT_ZOEY"]))
check("ZOEY: ZOOM LENS", E.has_item(z, ITEMS["ITEM_ZOOM_LENS"]))

# RILEY: aura read, battle, RIOLU EGG.
r, face = visit(st, "MtSilver_Outside_hns", (31, 17), "riley")
check("RILEY: at MT. SILVER", not E.getflag(r, C["FLAG_HOENN_HIDE_RILEY"]))
E.run([f"loadstate {r}", f"shot {OUT}/riley_scene.png"])
from mon import free_last_slot, info
r = free_last_slot(E, r, f"{OUT}/_free.ss")
b, t = talk(r, face, "riley_first", presses=9)
check("RILEY: reads an aura", any("aura" in x.lower() for x in t))
w = win(b, "riley_won")
r, t = talk(w, face, "riley_after", presses=12)
r = settle(r, "riley_after")
check("RILEY: beaten", E.getflag(r, C["FLAG_HOENN_BEAT_RILEY"]))
check("RILEY: RIOLU EGG given", E.getflag(r, C["FLAG_HOENN_RILEY_GIFT"]))
check("RILEY: the egg is a RIOLU in slot 6", info(E, r, 5)["species"] == C2["SPECIES_RIOLU"])
check("RILEY: week used", E.getvar(r, C["VAR_HOENN_RILEY_WEEK"]) & 0x8000)
E.run([f"loadstate {r}", f"shot {OUT}/riley_after.png"])

# ETHAN or LYRA's call about the visitors, once you're JOHTO CHAMPION.
CF = resolve(*sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                      for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())}))
others = [v for k, v in CF.items() if k != "FLAG_HOENN_CALL_SINNOH" and not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_")]
others += list(range(CF["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], CF["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))
MATCH_CALL = 0x1F3  # FLAG_HAS_MATCH_CALL in this build (the header's number differs)
c = E.poke(s, f"{OUT}/call.ss", flags_on=[MATCH_CALL, C["FLAG_HOENN_NEIGHBOR_PHONE_LYRA"]] + others,
           flags_off=[CF["FLAG_HOENN_CALL_SINNOH"]])
E.run([f"loadstate {c}", f"w8 {E.s('sEventCallGap'):x} 0", "wait 2", f"savestate {OUT}/call_g.ss"])
w = E.go(f"{OUT}/call_g.ss", *map_of("NewBarkTown_hns"), 12, 12, f"{OUT}/call_w.ss")
t = E.walk_read(w, f"{OUT}/call_r.ss", "LR" * 20, after=14, shots=f"{OUT}/call")
show("call", t)
check("CALL: it's about SINNOH", any("SINNOH" in x for x in t))
check("CALL: rang once", E.getflag(f"{OUT}/call_r.ss", CF["FLAG_HOENN_CALL_SINNOH"]))
check("CALL: PROF. ROWAN heard of", E.getflag(f"{OUT}/call_r.ss", C["FLAG_HOENN_HEARD_VISITOR_ROWAN"]))

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
