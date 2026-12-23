"""Sinnoh visitors, part S6: CYNTHIA (Dec 21; hoenn-docs/sinnoh-cameos-plan.md).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
The RUINS OF ALPH lab on weekday mornings and days (talk only: first, again, and
after WALLACE the line about SKY PILLAR); not there on weekends. SKY PILLAR on
weekend mornings/days after WALLACE: her wait line until you hold all three
titles, then the battle and the SHINY STONE. SINJOH's lab object only with
VAR_SINJOH_STORYLINE 7 once she's met. After RED (Dec 23) the same six come with
EVs and natures, at the same levels. Screenshots + log in ~/emu/sinnoh_s6/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
from pt import Emu, map_of, resolve, spots_next_to
from hoenn_items import item_ids

OUT = "sinnoh_s6"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
LAB = ("RuinsOfAlph_Lab_hns", (9, 6))
PILLAR = ("SkyPillar_Outside", (18, 7))
SINJOH = "SinjohRuins_House1_hns"
NAMES = ["FLAG_SYS_GAME_CLEAR", "FLAG_HAS_MATCH_CALL", "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_STAMP_WALLACE",
         "FLAG_HOENN_HIDE_VISITOR_CYNTHIA", "FLAG_HOENN_MET_VISITOR_CYNTHIA", "FLAG_HOENN_BEAT_VISITOR_CYNTHIA",
         "FLAG_HOENN_HIDE_VISITOR_CYNTHIA_PILLAR", "FLAG_HOENN_HIDE_VISITOR_CYNTHIA_SINJOH",
         "FLAG_HOENN_VISITOR_CYNTHIA_PILLAR_MET", "VAR_SINJOH_STORYLINE",
         "TRAINER_FLAGS_START+TRAINER_RED_HNS"]
C = resolve(*NAMES)
ITEMS = item_ids("ITEM_SHINY_STONE")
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


def visit(state, mapname, xy, name):
    g, n = map_of(mapname)
    sx, sy, face = spots_next_to(mapname, *xy)[0]
    return E.go(state, g, n, sx, sy, f"{OUT}/{name}_go.ss"), face


def talk(st, face, name, presses=8):
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, wait=100, shots=f"{OUT}/{name}")
    show(name, t)
    return settle(out, name), t


def win(state, name, double=False):
    """Knock out everyone but the leads, keep the leads at 1 HP (written once in a
    double: re-writing a fainted battler hangs its faint animation)."""
    bm, ep = E.s("gBattleMons"), E.s("gEnemyParty")
    keep = (0, 3) if double else (0,)
    cmds = [f"loadstate {state}", "wait 700"] + [f"w16 {ep + 100 * i + 86:x} 0" for i in range(6) if i not in keep]
    if double:
        cmds += [f"w16 {bm + 136 * b + 42:x} 1" for b in (1, 3)]
        for _ in range(120):
            cmds += [f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    else:
        # once only: a recoil move can faint it mid-turn, and a re-write then hangs
        cmds += [f"w16 {bm + 136 + 42:x} 1"]
        for _ in range(120):
            cmds += [f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    cmds += [f"savestate {OUT}/{name}.ss", f"shot {OUT}/{name}.png"]
    E.run(cmds)
    return f"{OUT}/{name}.ss"


def battle_then_settle(state, face, name, double=False):
    t = E.talk(state, f"{OUT}/{name}.ss", face=face, presses=6, wait=100, shots=f"{OUT}/{name}")
    show(name, t)
    w = win(f"{OUT}/{name}.ss", f"{name}_won", double)
    t = E.talk(w, f"{OUT}/{name}_after.ss", presses=18, wait=100, shots=f"{OUT}/{name}_after")
    show(f"{name}_after", t)
    return settle(f"{OUT}/{name}_after.ss", f"{name}_after"), t


def day(state, name, wd, hour):
    s = E.set_weekday(state, f"{OUT}/{name}_d.ss", wd)
    return E.set_hour(s, f"{OUT}/{name}_h.ss", hour)


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_SYS_GAME_CLEAR"]],
           flags_off=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_HOENN_STAMP_WALLACE"], C["FLAG_IS_KANTO_CHAMPION"]])
base = E.set_battle_style(s, f"{OUT}/_3.ss")

sat = day(base, "sat", "SAT", 10)
o, _ = visit(sat, *LAB, "lab_sat")
check("CYNTHIA isn't at the lab on SATURDAY", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_CYNTHIA"]))
night = day(base, "night", "TUE", 21)
o, _ = visit(night, *LAB, "lab_night")
check("CYNTHIA isn't at the lab at night", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_CYNTHIA"]))

tue = day(base, "tue", "TUE", 10)
st, face = visit(tue, *LAB, "lab")
check("CYNTHIA is at the lab on a TUESDAY morning", not E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_CYNTHIA"]))
E.run([f"loadstate {st}", f"shot {OUT}/lab_scene.png"])
a, t = talk(st, face, "lab_first", presses=10)
check("lab: first talk sets MET", E.getflag(a, C["FLAG_HOENN_MET_VISITOR_CYNTHIA"]) and "CYNTHIA" in " ".join(t))
a, t = talk(a, face, "lab_again", presses=8)
check("lab: no battle", not E.getflag(a, C["FLAG_HOENN_BEAT_VISITOR_CYNTHIA"]) and len(t) > 0)
met = a
w = E.poke(met, f"{OUT}/wallace.ss", flags_on=[C["FLAG_HOENN_STAMP_WALLACE"]])
st, face = visit(w, *LAB, "lab_w")
a, t = talk(st, face, "lab_pillar", presses=8)
check("lab after WALLACE names SKY PILLAR", "SKY PILLAR" in " ".join(t))
check("lab: still no battle", not E.getflag(a, C["FLAG_HOENN_BEAT_VISITOR_CYNTHIA"]))

# SKY PILLAR: before WALLACE not out; then wait line; then battle with all titles
o, _ = visit(day(met, "p0", "SAT", 12), *PILLAR, "pillar_pre")
check("not at SKY PILLAR before WALLACE", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_CYNTHIA_PILLAR"]))
ps = day(w, "p1", "SAT", 12)
st, face = visit(ps, *PILLAR, "pillar")
check("at SKY PILLAR on SATURDAY after WALLACE", not E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_CYNTHIA_PILLAR"]))
E.run([f"loadstate {st}", f"shot {OUT}/pillar_scene.png"])
a, t = talk(st, face, "pillar_first", presses=10)
check("SKY PILLAR: first meeting", E.getflag(a, C["FLAG_HOENN_VISITOR_CYNTHIA_PILLAR_MET"]))
a, t = talk(a, face, "pillar_wait", presses=8)
check("SKY PILLAR: no battle without the KANTO title", not E.getflag(a, C["FLAG_HOENN_BEAT_VISITOR_CYNTHIA"]))
o, _ = visit(day(w, "p2", "MON", 12), *PILLAR, "pillar_mon")
check("not at SKY PILLAR on a weekday", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_CYNTHIA_PILLAR"]))

allt = E.poke(a, f"{OUT}/all.ss", flags_on=[C["FLAG_IS_KANTO_CHAMPION"]])
st, face = visit(allt, *PILLAR, "pillar_all")
r, t = battle_then_settle(st, face, "pillar_battle")
check("SKY PILLAR: CYNTHIA beaten", E.getflag(r, C["FLAG_HOENN_BEAT_VISITOR_CYNTHIA"]))
check("SKY PILLAR: SHINY STONE", E.has_item(r, ITEMS["ITEM_SHINY_STONE"]))
E.run([f"loadstate {r}", f"shot {OUT}/pillar_after.png"])

# After RED: the same team and levels, but stronger (EVs and natures)
def foe_team(state, face, name):
    """Start her battle: (level, max HP, Attack, Defense, Speed, Sp. Atk, Sp. Def) of each of her six."""
    out = f"{OUT}/{name}.ss"
    E.talk(state, out, face=face, presses=6, wait=100)
    E.run([f"loadstate {out}", "wait 900", f"savestate {out}", f"shot {OUT}/{name}.png"])
    ep = E.s("gEnemyParty")
    team = []
    for i in range(6):
        w = E.read_words(out, ep + 100 * i + 84, 4)
        half = [x for v in w for x in (v & 0xFFFF, v >> 16)]
        team.append((half[0] & 0xFF, *half[2:8]))
    return team


before = foe_team(st, face, "team_before_red")
red = E.poke(st, f"{OUT}/red.ss", flags_on=[C["TRAINER_FLAGS_START+TRAINER_RED_HNS"]])
after = foe_team(red, face, "team_after_red")
print("     before RED", before, "\n     after RED ", after)
check("before RED: Lv 86-90", [m[0] for m in before] == [86, 86, 87, 87, 88, 90])
check("after RED: the same levels", [m[0] for m in after] == [m[0] for m in before])
check("after RED: all six are stronger", all(sum(a[1:]) > sum(b[1:]) + 50 for a, b in zip(after, before)))
check("after RED: GARCHOMP hits harder", after[5][2] > before[5][2] + 60)

# SINJOH: her object only at storyline 7 once met
g, n = map_of(SINJOH)
o = E.poke(base, f"{OUT}/sj0.ss", vars_={C["VAR_SINJOH_STORYLINE"]: 7})
o = E.go(o, g, n, 4, 9, f"{OUT}/sj0_go.ss")
check("SINJOH: not there before you've met her", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_CYNTHIA_SINJOH"]))
o = E.poke(met, f"{OUT}/sj1.ss", vars_={C["VAR_SINJOH_STORYLINE"]: 7})
o = E.go(o, g, n, 4, 9, f"{OUT}/sj1_go.ss")
check("SINJOH: beside STEVEN once met", not E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_CYNTHIA_SINJOH"]))
check("SINJOH: hidden at the lab meanwhile", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_CYNTHIA"]))
E.run([f"loadstate {o}", f"shot {OUT}/sinjoh_scene.png"])
o = E.poke(met, f"{OUT}/sj2.ss", vars_={C["VAR_SINJOH_STORYLINE"]: 8})
o = E.go(o, g, n, 4, 9, f"{OUT}/sj2_go.ss")
check("SINJOH: gone after the plate", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_CYNTHIA_SINJOH"]))

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
