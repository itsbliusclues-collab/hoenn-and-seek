#!/usr/bin/env python3
"""2.3, Dec 9 plan section 1: ABSOL roams ROUTES 119, 120 and 121.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/playtest23/absol_roams_run.py [scene|cross|battle|ends|lines] [OUT_DIR]

Needs pt.gba, pt.elf and pt/birch1.ss (setup.sh).

  scene   the ridge scene on ROUTE 120's storm night starts it on ROUTE 120
  cross   walking FORTREE <-> ROUTE 120 forty times: it stays about half the time,
          and never jumps from ROUTE 119 straight to ROUTE 121; warps don't move it
  battle  on each of the three routes, the same walk through the same grass, from the same
          random numbers, meets ABSOL when it's there and doesn't when it's on another
          route. After a battle it's on a neighbouring route, with the HP it had left.
          Not by day, and not on another day of the weather cycle
  ends    knocked out on ROUTE 119: not in the grass any more, back on the ridge, and the
          scene puts the same one on ROUTE 120. Caught on ROUTE 121: the ridge stays empty
  lines   the old man in FORTREE before, during and after; MAY's call; the forecast; the
          storm on ROUTE 121; the POKéDEX's AREA page with ABSOL on each route
"""
import glob
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import mapinfo
import mon
from pt import ROOT, Emu, map_of, resolve, talk_to

PARTS = ["scene", "cross", "battle", "ends", "lines"]
args = sys.argv[1:]
parts = [args.pop(0)] if args and args[0] in PARTS else PARTS
OUT = os.path.abspath(args[0] if args else "absol")
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
fails = []

HAS_CALLS, NO_TRAINERS = 0x1F3, 2406  # FLAG_HAS_MATCH_CALL, FLAG_DISABLE_TRAINERS
ids = resolve("FLAG_HOENN_ABSOL_WOKEN", "FLAG_HOENN_ABSOL_CAUGHT", "SPECIES_ABSOL")
WOKEN, CAUGHT, ABSOL = ids["FLAG_HOENN_ABSOL_WOKEN"], ids["FLAG_HOENN_ABSOL_CAUGHT"], ids["SPECIES_ABSOL"]
REPEL = 0x4021  # VAR_REPEL_STEP_COUNT
ROUTES = {-1: "Route119", 0: "Route120", 1: "Route121"}
FROM_HOME = E.s("sAbsolFromHome")
ROAMERS = 12348  # SaveBlock1's roamer array: 28 bytes each, species +8, HP +0xA, active +0x13


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        fails.append(what)


def values(cmds):
    return [int(l.split(": ")[1], 16) for l in E.run(cmds)]


def signed(v):
    return v - 256 if v > 127 else v


def home(state):
    """Where ABSOL is: -1 = ROUTE 119, 0 = ROUTE 120, 1 = ROUTE 121."""
    return signed(values([f"loadstate {state}", f"r8 {FROM_HOME:x}"])[0])


def put(state, out, where):
    E.run([f"loadstate {state}", f"w8 {FROM_HOME:x} {where & 0xFF}", f"savestate {out}"])
    return out


def absol_slot(state):
    """(address, HP, active) of ABSOL's roamer slot, or None."""
    sb1 = E.ptrs(state)[0]
    for i in range(4):
        a = sb1 + ROAMERS + 28 * i
        species, hp, active = values([f"loadstate {state}", f"r16 {a + 8:x}", f"r16 {a + 10:x}", f"r8 {a + 19:x}"])
        if species == ABSOL:
            return a, hp, active
    return None


def grass_pair(name):
    """Two grass tiles side by side, at one height, with more grass around them."""
    md = json.load(open(f"{ROOT}/data/maps/{name}/map.json"))
    lay = next(l for l in json.load(open(f"{ROOT}/data/layouts/layouts.json"))["layouts"] if l.get("id") == md["layout"])
    w, h = lay["width"], lay["height"]
    blk = struct.unpack(f"<{w * h}H", mapinfo.rd(lay["blockdata_filepath"]))
    attrs = [struct.unpack(f"<{len(d) // 2}H", d) for d in
             (mapinfo.rd(mapinfo.tileset_attr_path(lay[k].replace("gTileset_", ""))[0]) for k in ("primary_tileset", "secondary_tileset"))]
    taken = {(o["x"] + dx, o["y"]) for o in md["object_events"] for dx in (-1, 0, 1)}

    def grass(x, y):
        b = blk[y * w + x]
        m = b & 0x3FF
        beh = mapinfo.names.get((attrs[0][m] if m < 512 else attrs[1][m - 512]) & 0xFF)
        return beh in ("MB_TALL_GRASS", "MB_LONG_GRASS") and not (b >> 10) & 3 and (x, y) not in taken
    return next((x, y) for y in range(2, h - 2) for x in range(2, w - 3)
                if all(grass(x + i, y) for i in range(3)) and blk[y * w + x] >> 12 == blk[y * w + x + 1] >> 12)


def resolve_ball():
    """ITEM_MASTER_BALL (item IDs are enums, which resolve() can't read)."""
    sys.path.insert(0, HERE)
    from hoenn_items import item_ids
    return item_ids("ITEM_MASTER_BALL")["ITEM_MASTER_BALL"]


def storm_night():
    """ROUTE 120's storm day at 9 PM, no phone calls or trainers. Encounters are off through a REPEL."""
    s = E.set_weather_stage(E.set_hour("pt/birch1.ss", f"{OUT}/_h.ss", 21), f"{OUT}/_w.ss", 1)
    E.poke(s, f"{OUT}/_storm.ss", flags_on=[NO_TRAINERS], flags_off=[HAS_CALLS], vars_={REPEL: 250})
    return f"{OUT}/_storm.ss"


def scene():
    """Walk onto row 52 below the ridge; returns the save where ABSOL roams."""
    s = E.go(storm_night(), *map_of("Route120"), 20, 54, f"{OUT}/_ridge.ss")
    s = put(s, s, 1)  # the scene must bring it home, wherever it was
    E.run([f"loadstate {s}", "press UP 16", "wait 2", "press UP 16", "wait 60", f"shot {OUT}/scene_1.png",
           f"savestate {OUT}/_s1.ss"])
    texts = E.talk(f"{OUT}/_s1.ss", f"{OUT}/_roams.ss", presses=9, shots=f"{OUT}/scene_t")
    return f"{OUT}/_roams.ss", texts


roams, texts = scene()
slot = absol_slot(roams)
if "scene" in parts:
    print("== scene")
    for t in texts:
        print("     " + t.replace("\n", " | "))
    check("the scene plays to its end", any("ridge was empty" in t for t in texts))
    check("ABSOL is out, on ROUTE 120", bool(slot and slot[2]) and home(roams) == 0 and E.getflag(roams, WOKEN))
    check("the player is free", E.where(roams)[0] == "Route120")

if "cross" in parts:
    print("== cross")
    s = E.go(roams, *map_of("FortreeCity"), 38, 9, f"{OUT}/_edge.ss")
    seen = [home(s)]
    check("the warp to FORTREE didn't move it", seen[0] == 0)
    cmds = [f"loadstate {s}"]
    maps = []
    hdr = E.s("gMapHeader") + 8
    for i in range(40):  # over the edge and back, two tiles each side
        key = "RIGHT" if i % 2 == 0 else "LEFT"
        cmds += [f"press {key} 4", "wait 12"] + [f"press {key} 16", "wait 6"] * 3 + ["wait 30", f"r8 {FROM_HOME:x}", f"r32 {hdr:x}"]
    v = values(cmds + [f"savestate {OUT}/_crossed.ss"])
    seen += [signed(x) for x in v[::2]]
    maps = [E.addr2sym.get(m, "?").replace("_MapScripts", "") for m in v[1::2]]
    print("     maps  ", maps[:4], "…")
    print("     places", seen)
    check("forty crossings", all(a != b for a, b in zip(maps, maps[1:])))
    stays = sum(a == b for a, b in zip(seen, seen[1:]))
    check(f"it stays about half the time ({stays} of 40)", 10 <= stays <= 30)
    check("only ever to a neighbouring route", all(abs(a - b) <= 1 for a, b in zip(seen, seen[1:])))
    check("it reaches all three routes", set(seen) == {-1, 0, 1})


def walk_grass(state, out, wait):
    """Up to 60 steps left and right in the grass, from random numbers set by `wait`.
    The species met (0 = none)."""
    foe, main = E.s("gBattleMons") + 136, E.s("gMain") + 0x439
    cmds = [f"loadstate {state}", f"wait {wait}", f"w16 {foe:x} 0"]
    for i in range(60):
        cmds += [f"press {'RIGHT' if i % 2 == 0 else 'LEFT'} 16", "wait 2"]
    v = values(cmds + ["wait 400", f"r16 {foe:x}", f"r8 {main:x}", f"savestate {out}"])
    return v[0] if v[1] & 2 else 0


def meet(name, where, start=None):
    """In the grass of a route with ABSOL on it: (save before the walk, wait that meets it).
    The battle is in _b_<name>.ss."""
    x, y = grass_pair(name)
    s = E.go(start or roams, *map_of(name), x, y, f"{OUT}/_g.ss")
    E.poke(s, f"{OUT}/_g2.ss", vars_={REPEL: 0})
    here = put(f"{OUT}/_g2.ss", f"{OUT}/_here_{name}.ss", where)
    wait = next((w for w in range(3, 200, 7) if walk_grass(here, f"{OUT}/_b_{name}.ss", w) == ABSOL), None)
    check(f"{name}: ABSOL comes out of the grass at ({x},{y})", wait is not None)
    return here, wait


if "battle" in parts:
    print("== battle")
    for where, name in ROUTES.items():
        here, wait = meet(name, where)
        if wait is None:
            continue
        E.run([f"loadstate {OUT}/_b_{name}.ss", "wait 200", f"shot {OUT}/battle_{name}.png"])
        for other in ROUTES:
            if other != where:
                s = put(here, f"{OUT}/_there.ss", other)
                met = walk_grass(s, f"{OUT}/_there2.ss", wait)
                check(f"{name}: the same walk doesn't meet it while it's on {ROUTES[other]} (met species {met})", met != ABSOL)
        s = E.set_hour(here, f"{OUT}/_day.ss", 12)
        check(f"{name}: nor by day", walk_grass(s, f"{OUT}/_there2.ss", wait) != ABSOL)
        s = E.set_weather_stage(here, f"{OUT}/_calm.ss", 2)
        check(f"{name}: nor on a day without the storm", walk_grass(s, f"{OUT}/_there2.ss", wait) != ABSOL)
        # The battle: hurt it a little, then run from it (or let it run).
        foe = E.s("gBattleMons") + 136
        full = values([f"loadstate {OUT}/_b_{name}.ss", f"r16 {foe + 42:x}"])[0]
        party = E.s("gEnemyParty") + 86  # the HP the roamer slot is saved from
        run = [f"loadstate {OUT}/_b_{name}.ss", f"w16 {foe + 42:x} {full - 20}", f"w16 {party:x} {full - 20}"]
        run += ["press A 4", "wait 120"] * 2 + ["press RIGHT 4", "wait 6", "press DOWN 4", "wait 6", "press A 4", "wait 90"] * 8
        run += ["press B 4", "wait 60"] * 12
        E.run(run + [f"savestate {OUT}/_after.ss"])
        after = absol_slot(f"{OUT}/_after.ss")
        there = home(f"{OUT}/_after.ss")
        check(f"{name}: the battle is over", not E.where(f"{OUT}/_after.ss")[3])
        check(f"{name}: it ran to a neighbouring route ({ROUTES[there]})", abs(there - where) == 1)
        check(f"{name}: it keeps its HP ({after[1]} of {full}) and still roams", after[1] == full - 20 and after[2] == 1)

if "ends" in parts:
    print("== ends")
    meet("Route119", -1)
    E.poke(f"{OUT}/_b_Route119.ss", f"{OUT}/_b_Route119.ss", vars_={REPEL: 250})  # no second battle after it
    for later in range(0, 200, 23):  # it may run before LAPRAS moves: try again a little later
        E.run([f"loadstate {OUT}/_b_Route119.ss", f"wait {900 + later}", f"savestate {OUT}/_b2.ss"])
        E.fight(f"{OUT}/_b2.ss", f"{OUT}/_ko.ss", rounds=24, hp=1, guard=True)
        E.steps(f"{OUT}/_ko.ss", f"{OUT}/_ko.ss", [("B", 4), ("wait", 60)] * 8)
        a, hp, active = absol_slot(f"{OUT}/_ko.ss")
        if not active:
            break
    check(f"knocked out: it stops roaming (HP {hp}, active {active})", not active and not E.where(f"{OUT}/_ko.ss")[3])
    kept = values([f"loadstate {OUT}/_ko.ss"] + [f"r32 {a:x}", f"r32 {a + 4:x}"])  # IVs, personality
    s = E.poke(f"{OUT}/_ko.ss", f"{OUT}/_ko2.ss", vars_={REPEL: 250}) or f"{OUT}/_ko2.ss"
    s = E.go(s, *map_of("Route120"), 20, 54, f"{OUT}/_ko3.ss")
    E.run([f"loadstate {s}", "press UP 16", "wait 2", "press UP 16", "wait 60", f"shot {OUT}/again.png", f"savestate {OUT}/_k1.ss"])
    E.talk(f"{OUT}/_k1.ss", f"{OUT}/_k2.ss", presses=9)
    a, hp, active = absol_slot(f"{OUT}/_k2.ss")
    same = values([f"loadstate {OUT}/_k2.ss"] + [f"r32 {a:x}", f"r32 {a + 4:x}"]) == kept
    check(f"the ridge brings the same one back, healthy, on ROUTE 120 (HP {hp})", bool(active and hp > 1 and same) and home(f"{OUT}/_k2.ss") == 0)

    ball = resolve_ball()  # in the bag first, and a free party slot for ABSOL
    s = E.give_item(mon.free_last_slot(E, roams, f"{OUT}/_free.ss"), f"{OUT}/_ball.ss", ball, 1, 2)
    meet("Route121", 1, s)
    E.poke(f"{OUT}/_b_Route121.ss", f"{OUT}/_b_Route121.ss", vars_={REPEL: 250})
    lt, bd = E.s("gLastThrownBall"), E.s("gBallToDisplay")
    E.run([f"loadstate {OUT}/_b_Route121.ss", "wait 400"] + ["press B 4", "wait 200"] * 4 + [f"w16 {lt:x} {ball}", f"w16 {bd:x} {ball}", "wait 10", "press R 6", "wait 20"]
          + ["press B 4", "wait 60"] * 40 + [f"shot {OUT}/caught.png", f"savestate {OUT}/_c.ss"])
    check("caught: its flag is set", E.getflag(f"{OUT}/_c.ss", CAUGHT))
    check("caught: the battle is over", not E.where(f"{OUT}/_c.ss")[3])
    check("caught: it stops roaming", not absol_slot(f"{OUT}/_c.ss")[2])
    s = E.poke(f"{OUT}/_c.ss", f"{OUT}/_c2.ss", vars_={REPEL: 250}) or f"{OUT}/_c2.ss"
    s = E.go(s, *map_of("Route120"), 20, 54, f"{OUT}/_c3.ss")
    E.run([f"loadstate {s}", "press UP 16", "wait 2", "press UP 16", "wait 60", f"shot {OUT}/empty_ridge.png",
           "press UP 16", "wait 20", f"savestate {OUT}/_c4.ss"])
    check("caught: no scene on row 52", E.where(f"{OUT}/_c4.ss")[2] == 51)

if "lines" in parts:
    print("== lines")
    for label, on, off, want in (("before", [], [WOKEN, CAUGHT], "stands on the"), ("roaming", [WOKEN], [CAUGHT], "come down"),
                                 ("caught", [WOKEN, CAUGHT], [], None)):
        E.poke(roams, f"{OUT}/_l.ss", flags_on=on, flags_off=off)
        got = talk_to(E, f"{OUT}/_l.ss", "FortreeCity", "HintNpc42", f"{OUT}/_l2.ss", presses=7, shots=f"{OUT}/oldman_{label}")
        for t in got:
            print(f"     {label}: " + t.replace("\n", " | "))
        both = [any(w in t.replace("’", "'") for t in got) for w in ("stands on the", "come down")]
        check(f"the old man's line {label}", both == [want == "stands on the", want == "come down"])
    s = E.go(roams, *map_of("Route121"), 20, 6, f"{OUT}/_r121.ss")
    E.run([f"loadstate {s}", "wait 120", f"shot {OUT}/route121_storm.png"])
    check(f"ROUTE 121 storms on the same day (weather {E.weather(s)})", E.weather(s) == E.weather(roams))
    E.poke(roams, f"{OUT}/_wi0.ss", flags_on=resolve("FLAG_VISITED_SLATEPORT_CITY").values())  # no HOENN forecast before that
    s = E.go(f"{OUT}/_wi0.ss", *map_of("Route119_WeatherInstitute_1F"), 2, 12, f"{OUT}/_wi.ss")
    got = E.talk(s, f"{OUT}/_wi2.ss", face="UP", presses=9, shots=f"{OUT}/forecast")
    print("     forecast:", [t.replace("\n", " | ") for t in got])
    check("the forecast names ROUTES 119 to 121", any("119 to 121" in t for t in got))

    # MAY's call: every other call has rung already.
    names = sorted(set(re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", "".join(open(p).read() for p in glob.glob(f"{ROOT}/include/constants/hoenn_*.h")))))
    calls = resolve(*names, "FLAG_HOENN_BM_PHONE")
    phone = calls.pop("FLAG_HOENN_BM_PHONE")
    mine = calls.pop("FLAG_HOENN_CALL_ABSOL")
    E.poke(roams, f"{OUT}/_p.ss", flags_on=[v for v in calls.values() if v]
           + list(range(calls["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], calls["FLAG_HOENN_CALL_NEIGHBOR_LAST"])) + [HAS_CALLS, phone], flags_off=[mine])
    s = E.go(f"{OUT}/_p.ss", *map_of("OldaleTown"), 8, 10, f"{OUT}/_p1.ss")
    E.run([f"loadstate {s}", f"w8 {E.s('sEventCallGap'):x} 0", "wait 2", f"savestate {OUT}/_p2.ss"])
    got = E.walk_read(f"{OUT}/_p2.ss", f"{OUT}/_p3.ss", "RL" * 60, after=14, shots=f"{OUT}/call")
    print("     call:", [t.replace("\n", " | ") for t in got])
    check("MAY says where it runs", any("ROUTES 119, 120 and 121" in t.replace("\n", " ") for t in got))

    # The AREA page. National list, with the cursor put on ABSOL (HnS lists it as No. 395).
    dex = resolve("FLAG_SYS_POKEDEX_GET", "FLAG_SYS_NATIONAL_DEX")
    E.poke(roams, f"{OUT}/_d.ss", flags_on=dex.values())
    sb1, sb2 = E.ptrs(f"{OUT}/_d.ss")[0], E.read_words(f"{OUT}/_d.ss", E.s("gSaveBlock2Ptr"), 1)[0]
    seen_bytes = [f"w8 {sb1 + 12544 + i:x} 255" for i in range(100)]
    for where, name in ROUTES.items():
        E.run([f"loadstate {OUT}/_d.ss", f"w8 {FROM_HOME:x} {where & 0xFF}", f"w8 {sb2 + 0x19:x} 1", f"w8 {sb2 + 0x1A:x} {0xDA}"] + seen_bytes
              + [f"w16 {E.s('sLastSelectedPokemon'):x} 394", "press START 4", "wait 60", "press A 4", "wait 200",
                 f"shot {OUT}/dex_{name}_list.png", "press A 4", "wait 200", f"shot {OUT}/dex_{name}_entry.png",
                 "press RIGHT 4", "wait 200", f"shot {OUT}/dex_{name}_r1.png"])

print("FAILURES:", fails or "none")
sys.exit(bool(fails))
