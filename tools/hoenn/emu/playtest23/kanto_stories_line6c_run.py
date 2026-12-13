"""2.3 stories, Kanto line 6c: the Kanto end of K29 (COZMO's moon rock).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
COZMO leaves FALLARBOR (Hoenn end, talked to here) -> lost in MT. MOON's cave: on a day he
asks you to come back on a MONDAY night -> on a MONDAY night he follows you out to the
CLEFAIRY square -> he watches the dance and goes home -> FALLARBOR: COMET SHARD, MOON STONE.
Screenshots + log in ~/emu/k6c/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

OUT = "k6c"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_METEORITE_DELIVERED", "FLAG_HOENN_COZMO_GAVE_METEORITE", "FLAG_HOENN_COZMO_TRIP",
            "FLAG_HOENN_COZMO_FOUND", "FLAG_HOENN_COZMO_LEADING", "FLAG_HOENN_COZMO_HOME", "FLAG_HOENN_COZMO_DONE",
            "FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO", "FLAG_HOENN_HIDE_COZMO_CAVE", "FLAG_HOENN_HIDE_COZMO_SQUARE",
            "FLAG_HIDE_MTMOON_SILVER", "VAR_PEWTER_CITY_STATE", "VAR_HOENN_STORY_METEOR")
C.update(item_ids("ITEM_COMET_SHARD", "ITEM_MOON_STONE"))
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print("== " + step)
    for t in texts:
        print("     " + t.replace("\n", " | ")[:200])


def talk_at(state, mapname, x, y, face, name, presses=10):
    g, n = map_of(mapname)
    st = E.go(state, g, n, x, y, f"{OUT}/{name}_g.ss")
    E.run([f"loadstate {st}", "wait 30", f"shot {OUT}/{name}_g.png"])
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, wait=90, shots=f"{OUT}/{name}")
    show(name, t)
    return out, t


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_weekday(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss", "WED")
s = E.poke(s, f"{OUT}/_4.ss", flags_on=[C["FLAG_HOENN_METEORITE_DELIVERED"], C["FLAG_HOENN_COZMO_GAVE_METEORITE"], C["FLAG_HIDE_MTMOON_SILVER"]],
           flags_off=[C["FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO"]], vars_={C["VAR_PEWTER_CITY_STATE"]: 2,  # SILVER's MT. MOON battle done
                  C["VAR_HOENN_STORY_METEOR"]: 4})  # H48 (the stolen meteorite) settled: it comes first in COZMO's talk

s, t = talk_at(s, "FallarborTown_CozmosHouse", 6, 5, "UP", "cozmo_off", presses=14)
check("COZMO leaves for MT. MOON (Hoenn end)", E.getflag(s, C["FLAG_HOENN_COZMO_TRIP"]))
if not E.getflag(s, C["FLAG_HOENN_COZMO_TRIP"]):
    s = E.poke(s, f"{OUT}/_5.ss", flags_on=[C["FLAG_HOENN_COZMO_TRIP"], C["FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO"]])

CAVE = ("MtMoon_Cave_hns", 45, 28, "RIGHT")
s, t = talk_at(s, *CAVE, "cave_day")
check("lost in the cave: come back on a MONDAY night", E.getflag(s, C["FLAG_HOENN_COZMO_FOUND"])
      and not E.getflag(s, C["FLAG_HOENN_COZMO_LEADING"]) and any("MONDAY" in x for x in t))
s = E.set_weekday(s, f"{OUT}/_6.ss", 1)  # MONDAY
s = E.set_hour(s, f"{OUT}/_7.ss", 22)
s, t = talk_at(s, *CAVE, "cave_lead", presses=6)
E.run([f"loadstate {s}", "wait 200", f"shot {OUT}/square.png", f"savestate {OUT}/square.ss"]); s = f"{OUT}/square.ss"
where = E.where(s)
check("he follows you out to the square", where[0] == "MtMoon_Outside_hns" and E.getflag(s, C["FLAG_HOENN_COZMO_LEADING"])
      and not E.getflag(s, C["FLAG_HOENN_HIDE_COZMO_SQUARE"]))
s, t = talk_at(s, "MtMoon_Outside_hns", 12, 17, "RIGHT", "square_dance", presses=10)
check("he watches the dance and goes home", E.getflag(s, C["FLAG_HOENN_COZMO_HOME"])
      and not E.getflag(s, C["FLAG_HOENN_COZMO_LEADING"]))
g, n = map_of("MtMoon_Cave_hns")
st = E.go(s, g, n, 45, 28, f"{OUT}/cave_after.ss")
check("he's gone from the cave", E.getflag(st, C["FLAG_HOENN_HIDE_COZMO_CAVE"]))
s = E.set_weekday(s, f"{OUT}/_8.ss", "WED")
s = E.poke(s, f"{OUT}/_9.ss", flags_off=[C["FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO"]])
s, t = talk_at(s, "FallarborTown_CozmosHouse", 6, 5, "UP", "cozmo_home", presses=14)
check("FALLARBOR: COMET SHARD and MOON STONE (Hoenn end)", E.getflag(s, C["FLAG_HOENN_COZMO_DONE"])
      and E.has_item(s, C["ITEM_COMET_SHARD"]))

print("FAILURES:", FAIL or "none")
