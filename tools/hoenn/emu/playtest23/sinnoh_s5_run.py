"""Sinnoh visitors, part S5: VOLKNER + FLINT (Dec 21; hoenn-docs/sinnoh-cameos-plan.md).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
FLINT outside MAUVILLE's GAME CORNER and VOLKNER in NEW MAUVILLE on weekday
evenings, not on weekends; both talk only until WALLACE is beaten; VOLKNER won't
battle until FLINT is beaten; each first win gives its gift. The next week, the
duo: FLINT stands beside VOLKNER (gone from MAUVILLE), the tag battle, the
ELECTIRIZER + MAGMARIZER. VOLKNER stays out of the generator room while the
ELECTRIKE pack (story H39) is in it. Weekend spots: VOLKNER at the POWER PLANT,
FANTINA in the CONTEST LOBBY, once met. WATTSON's mention, once.
Screenshots + log in ~/emu/sinnoh_s5/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
from pt import Emu, map_of, resolve, spots_next_to
from hoenn_items import item_ids

OUT = "sinnoh_s5"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
FLINT_XY = (7, 15)
VOLKNER_XY = (32, 6)
WEEKEND = [("VOLKNER", "Route10_PowerPlantBackRoom_hns", (14, 4)),
           ("FANTINA", "LilycoveCity_ContestLobby_hns", (12, 7))]
WATTSON_XY = (4, 2)
NAMES = ["FLAG_SYS_GAME_CLEAR", "FLAG_HAS_MATCH_CALL", "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_STAMP_WALLACE",
         "FLAG_HOENN_STAMP_GYM_3", "FLAG_HOENN_LIGHTS_TOLD", "FLAG_HOENN_LIGHTS_BEAT", "FLAG_HOENN_LIGHTS_DONE",
         "HOENN_VISITOR_WEEKLY_FLAGS", "FLAG_HOENN_VISITOR_DUO_WON", "FLAG_HOENN_HIDE_VISITOR_FLINT_DUO",
         "FLAG_HOENN_HIDE_VISITOR_VOLKNER_WEEKEND", "FLAG_HOENN_HIDE_VISITOR_FANTINA_WEEKEND",
         "FLAG_HOENN_MET_VISITOR_FANTINA", "FLAG_HOENN_MENTIONED_VISITOR_VOLKNER",
         "FLAG_RECEIVED_TM_SHOCK_WAVE", "FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON", "TRAINER_WATTSON_1",
         "HOENN_TRAINERS_START", "HOENN_TRAINER_FLAGS_START", "VAR_NEW_MAUVILLE_STATE"]
for v in ("FLINT", "VOLKNER"):
    NAMES += [f"FLAG_HOENN_{k}_VISITOR_{v}" for k in ("HIDE", "MET", "BEAT")]
C = resolve(*sorted(set(NAMES)))
ITEMS = item_ids("ITEM_LIFE_ORB", "ITEM_CHOICE_SPECS", "ITEM_ELECTIRIZER", "ITEM_MAGMARIZER")
FLINT_I, VOLKNER_I = 10, 11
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
        # our two stay up (a battler that hasn't fainted can be re-written)
        for _ in range(120):
            cmds += [f"w16 {bm + 136 * b + 42:x} 300" for b in (0, 2)]
            cmds += [f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    else:
        # once only: recoil (FLARE BLITZ) can faint it mid-turn, and a re-write then hangs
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
s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_SYS_GAME_CLEAR"], C["FLAG_IS_KANTO_CHAMPION"]],
           flags_off=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_HOENN_STAMP_WALLACE"]])
base = E.set_battle_style(s, f"{OUT}/_3.ss")

# out on weekday evenings, not on weekends
sat = day(base, "sat", "SAT", 19)
o, _ = visit(sat, "MauvilleCity", FLINT_XY, "flint_sat")
check("FLINT isn't out on SATURDAY", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_FLINT"]))
noon = day(base, "noon", "MON", 12)
o, _ = visit(noon, "MauvilleCity", FLINT_XY, "flint_noon")
check("FLINT isn't out at noon", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_FLINT"]))

mon = day(base, "mon", "MON", 19)
st, face = visit(mon, "MauvilleCity", FLINT_XY, "flint")
check("FLINT is out on MONDAY evening", not E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_FLINT"]))
E.run([f"loadstate {st}", f"shot {OUT}/flint_scene.png"])
a, t = talk(st, face, "flint_first")
check("FLINT: first talk sets MET", E.getflag(a, C["FLAG_HOENN_MET_VISITOR_FLINT"]))
a, t = talk(a, face, "flint_again", presses=4)
check("FLINT: no battle before WALLACE", not E.getflag(a, C["FLAG_HOENN_BEAT_VISITOR_FLINT"]))
flint_met = a

# VOLKNER before FLINT is beaten: met, talk only
champ = E.poke(flint_met, f"{OUT}/champ.ss", flags_on=[C["FLAG_HOENN_STAMP_WALLACE"]])
st, vface = visit(champ, "NewMauville_Inside", VOLKNER_XY, "volk")
check("VOLKNER is out in NEW MAUVILLE", not E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_VOLKNER"]))
E.run([f"loadstate {st}", f"shot {OUT}/volk_scene.png"])
a, t = talk(st, vface, "volk_first")
check("VOLKNER: first talk sets MET", E.getflag(a, C["FLAG_HOENN_MET_VISITOR_VOLKNER"]))
a, t = talk(a, vface, "volk_before_flint", presses=4)
check("VOLKNER: no battle before FLINT is beaten", not E.getflag(a, C["FLAG_HOENN_BEAT_VISITOR_VOLKNER"]))
volk_met = a

# the pack (H39) keeps him out
pk = E.poke(volk_met, f"{OUT}/pack.ss", flags_on=[C["FLAG_HOENN_LIGHTS_TOLD"]], flags_off=[C["FLAG_HOENN_LIGHTS_BEAT"]])
o, _ = visit(pk, "NewMauville_Inside", VOLKNER_XY, "volk_pack")
check("VOLKNER stays out while the ELECTRIKE pack is in", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_VOLKNER"]))

# FLINT's battle, then VOLKNER's
st, face = visit(volk_met, "MauvilleCity", FLINT_XY, "flint_b")
w, t = battle_then_settle(st, face, "flint_yes")
check("FLINT beaten (BEAT + this week's flag)", E.getflag(w, C["FLAG_HOENN_BEAT_VISITOR_FLINT"])
      and E.getflag(w, C["HOENN_VISITOR_WEEKLY_FLAGS"] + FLINT_I))
check("FLINT's gift: LIFE ORB", E.has_item(w, ITEMS["ITEM_LIFE_ORB"]))
st, vface = visit(w, "NewMauville_Inside", VOLKNER_XY, "volk_b")
w, t = battle_then_settle(st, vface, "volk_yes")
check("VOLKNER beaten", E.getflag(w, C["FLAG_HOENN_BEAT_VISITOR_VOLKNER"]))
check("VOLKNER's gift: CHOICE SPECS", E.has_item(w, ITEMS["ITEM_CHOICE_SPECS"]))
both = w

# the duo, next week
nw = E.next_week(both, f"{OUT}/nw.ss")
nw = E.go(nw, *map_of("MauvilleCity"), 9, 17, f"{OUT}/nw_go.ss")
nw = day(nw, "nw", "MON", 20)
o, _ = visit(nw, "MauvilleCity", FLINT_XY, "duo_mauville")
check("duo: FLINT gone from MAUVILLE", E.getflag(o, C["FLAG_HOENN_HIDE_VISITOR_FLINT"]))
st, vface = visit(nw, "NewMauville_Inside", VOLKNER_XY, "duo")
check("duo: FLINT beside VOLKNER", not E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_FLINT_DUO"]))
E.run([f"loadstate {st}", f"shot {OUT}/duo_scene.png"])
w, t = battle_then_settle(st, vface, "duo_yes", double=True)
check("duo: won (DUO_WON)", E.getflag(w, C["FLAG_HOENN_VISITOR_DUO_WON"]))
check("duo: ELECTIRIZER + MAGMARIZER", E.has_item(w, ITEMS["ITEM_ELECTIRIZER"]) and E.has_item(w, ITEMS["ITEM_MAGMARIZER"]))
check("duo: counts as both weekly battles", E.getflag(w, C["HOENN_VISITOR_WEEKLY_FLAGS"] + FLINT_I)
      and E.getflag(w, C["HOENN_VISITOR_WEEKLY_FLAGS"] + VOLKNER_I))
a, t = talk(w, vface, "duo_done", presses=4)
check("duo: no second battle this week", "LYDIA" not in " ".join(t))

# weekend spots
wk = E.poke(both, f"{OUT}/wk.ss", flags_on=[C["FLAG_HOENN_MET_VISITOR_FANTINA"]])
wk = day(wk, "wk", "SAT", 12)
for nm, mp, xy in WEEKEND:
    st, face = visit(wk, mp, xy, f"{nm.lower()}_wk")
    check(f"{nm}'s weekend spot is out on SATURDAY", not E.getflag(st, C[f"FLAG_HOENN_HIDE_VISITOR_{nm}_WEEKEND"]))
    E.run([f"loadstate {st}", f"shot {OUT}/{nm.lower()}_wk_scene.png"])
    a, t = talk(st, face, f"{nm.lower()}_wk_talk", presses=6)
    check(f"{nm} talks at the weekend spot", len(t) > 0)
wd = day(both, "wd", "WED", 12)
st, face = visit(wd, WEEKEND[0][1], WEEKEND[0][2], "volk_wd")
check("VOLKNER isn't at the POWER PLANT on a weekday", E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_VOLKNER_WEEKEND"]))
unmet = E.poke(base, f"{OUT}/unmet.ss", flags_off=[C["FLAG_HOENN_MET_VISITOR_VOLKNER"]])
unmet = day(unmet, "unmet", "SAT", 12)
st, face = visit(unmet, WEEKEND[0][1], WEEKEND[0][2], "volk_unmet")
check("VOLKNER isn't at the POWER PLANT before you've met him", E.getflag(st, C["FLAG_HOENN_HIDE_VISITOR_VOLKNER_WEEKEND"]))

# WATTSON's mention (a hint, so before you've met VOLKNER; H39 done so his own scenes stay quiet)
wt = E.poke(volk_met, f"{OUT}/watt.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_3"], C["FLAG_HOENN_LIGHTS_DONE"],
                                                   C["FLAG_HOENN_LIGHTS_TOLD"], C["FLAG_HOENN_LIGHTS_BEAT"],
                                                   C["FLAG_RECEIVED_TM_SHOCK_WAVE"], C["FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON"],
                                                   C["HOENN_TRAINER_FLAGS_START"] + C["TRAINER_WATTSON_1"] - C["HOENN_TRAINERS_START"]],
            flags_off=[C["FLAG_HOENN_MET_VISITOR_VOLKNER"], C["FLAG_HOENN_STAMP_WALLACE"]],
            vars_={C["VAR_NEW_MAUVILLE_STATE"]: 2})
wt = day(wt, "watt", "MON", 12)
wx, wy = WATTSON_XY
st, face = visit(wt, "MauvilleCity_Gym", (wx, wy), "wattson")
a, t = talk(st, face, "wattson_first", presses=14)
check("WATTSON mentions VOLKNER", E.getflag(a, C["FLAG_HOENN_MENTIONED_VISITOR_VOLKNER"]) and "VOLKNER" in " ".join(t))
a, t = talk(a, face, "wattson_again", presses=14)
check("WATTSON mentions him only once", "VOLKNER" not in " ".join(t))

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
