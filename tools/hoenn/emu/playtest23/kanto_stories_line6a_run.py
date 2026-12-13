"""2.3 stories, Kanto line 6a: the blackout bet (K28).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
WATTSON's lights are back (H39 done) -> LT. SURGE (weekend, VERMILION's port) sends you to
NEW MAUVILLE's generator (a cracked coil) -> WATTSON sends you to the POWER PLANT's (a worn
belt) -> SURGE gives a coil -> fit it at NEW MAUVILLE -> WATTSON gives a belt -> fit it at the
POWER PLANT -> SURGE: both cities went dark, ELECTIRIZER, FLAG_HOENN_BET_DONE.
Screenshots + log in ~/emu/k6a/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids

OUT = "k6a"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_BET", "FLAG_HOENN_BET_DONE", "FLAG_HOENN_LIGHTS_TOLD", "FLAG_HOENN_LIGHTS_BEAT",
            "FLAG_HOENN_LIGHTS_DONE", "FLAG_HOENN_STAMP_GYM_3", "FLAG_RECEIVED_TM_SHOCK_WAVE",
            "FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON", "TRAINER_WATTSON_1", "HOENN_TRAINERS_START",
            "HOENN_TRAINER_FLAGS_START", "VAR_NEW_MAUVILLE_STATE", "FLAG_DEFEATED_VERMILION_GYM")
C.update(item_ids("ITEM_ELECTIRIZER"))
WATTSON_BEATEN = C["HOENN_TRAINER_FLAGS_START"] + C["TRAINER_WATTSON_1"] - C["HOENN_TRAINERS_START"]
V = C["VAR_HOENN_STORY_BET"]
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print("== " + step)
    for t in texts:
        print("     " + t.replace("\n", " | ")[:200])


n = [0]


def step(state, name, fn):
    n[0] += 1
    out = f"{OUT}/{n[0]:02d}_{name}.ss"
    t = fn(state, out)
    show(name, t)
    return out, t


def surge(state, out):  # SURGE is at the docks on weekends
    state = E.set_weekday(state, out.replace(".ss", "_d.ss"), "SAT")
    return talk_to(E, state, "VermilionCity_PortOutside_hns", "Weekend_SURGE", out, presses=14, shots=out[:-3])


def wattson(state, out):
    g, m = map_of("MauvilleCity_Gym")  # WATTSON is in his GYM on weekdays
    state = E.set_weekday(state, out.replace(".ss", "_d.ss"), "WED")
    st = E.go(state, g, m, 4, 3, out.replace(".ss", "_g.ss"))
    return E.talk(st, out, face="UP", presses=12, shots=out[:-3])


def mauville_gen(state, out):
    g, m = map_of("NewMauville_Inside")
    st = E.go(state, g, m, 33, 5, out.replace(".ss", "_g.ss"))
    return E.talk(st, out, face="UP", presses=8, wait=100, shots=out[:-3])


def plant_gen(state, out):
    g, m = map_of("Route10_PowerPlantBackRoom_hns")
    st = E.go(state, g, m, 10, 5, out.replace(".ss", "_g.ss"))
    return E.talk(st, out, face="UP", presses=8, wait=100, shots=out[:-3])


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_weekday(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss", "SAT")
s = E.poke(s, f"{OUT}/_4.ss",
           flags_on=[C["FLAG_HOENN_STAMP_GYM_3"], C["FLAG_RECEIVED_TM_SHOCK_WAVE"],
                     C["FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON"], WATTSON_BEATEN, C["FLAG_DEFEATED_VERMILION_GYM"]],
           vars_={C["VAR_NEW_MAUVILLE_STATE"]: 2})

# before H39 is done: SURGE says his usual line, the generators have nothing new
s, t = step(s, "surge_before", surge)
check("no bet before WATTSON's lights", E.getvar(s, V) == 0 and any("ships" in x for x in t))
s, t = step(s, "plant_before", plant_gen)
check("the POWER PLANT's generator just hums", any("hums" in x for x in t))

s = E.poke(s, f"{OUT}/_5.ss", flags_on=[C["FLAG_HOENN_LIGHTS_TOLD"], C["FLAG_HOENN_LIGHTS_BEAT"], C["FLAG_HOENN_LIGHTS_DONE"]])
s, t = step(s, "surge_start", surge)
check("SURGE: the bet", E.getvar(s, V) == 1)
s, t = step(s, "surge_again", surge)
check("SURGE repeats the errand", E.getvar(s, V) == 1 and any("generator" in x for x in t))
s, t = step(s, "plant_early", plant_gen)
check("the POWER PLANT has nothing yet", E.getvar(s, V) == 1)
s, t = step(s, "wattson_told", wattson)
check("WATTSON laughs, no change", E.getvar(s, V) == 1 and any("SURGE sent you" in x for x in t))
s, t = step(s, "mauville_spy", mauville_gen)
check("a cracked coil", E.getvar(s, V) == 2)
s, t = step(s, "wattson_spied", wattson)
check("WATTSON: go look at SURGE's", E.getvar(s, V) == 3)
s, t = step(s, "plant_spy", plant_gen)
check("a worn belt", E.getvar(s, V) == 4)
s, t = step(s, "surge_coil", surge)
check("SURGE gives a coil", E.getvar(s, V) == 5)
s, t = step(s, "mauville_fix", mauville_gen)
check("the coil fitted", E.getvar(s, V) == 6)
s, t = step(s, "mauville_after", mauville_gen)
check("NEW MAUVILLE's generator is back to its own line", E.getvar(s, V) == 6 and not any("coil" in x for x in t))
s, t = step(s, "surge_mid", surge)
check("SURGE waits", E.getvar(s, V) == 6)
s, t = step(s, "wattson_belt", wattson)
check("WATTSON gives a belt", E.getvar(s, V) == 7)
s, t = step(s, "plant_fix", plant_gen)
check("the belt fitted", E.getvar(s, V) == 8)
s, t = step(s, "surge_end", surge)
check("both lost: ELECTIRIZER", E.getvar(s, V) == 9 and E.getflag(s, C["FLAG_HOENN_BET_DONE"])
      and E.has_item(s, C["ITEM_ELECTIRIZER"]))
s, t = step(s, "surge_after", surge)
check("SURGE's usual line after", any("ships" in x for x in t))
s, t = step(s, "wattson_done", wattson)
check("WATTSON: the battery goes to MOSSDEEP", any("MOSSDEEP" in x for x in t))
s, t = step(s, "wattson_after", wattson)
check("WATTSON's own talk comes back (his rematch isn't blocked)", E.getvar(s, V) == 10 and not any("MOSSDEEP" in x for x in t))

print("FAILURES:", FAIL or "none")
