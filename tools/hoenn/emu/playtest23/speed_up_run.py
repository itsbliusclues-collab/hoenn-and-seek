#!/usr/bin/env python3
"""SPEED UP (src/hoenn_speedup.c): how far you walk in 90 frames at OFF / x2 / x3
on Route 29 and in GOLDENROD, how many frames were shown twice, that L in the
field switches it off and on, and that the OPTIONS screen saves it.

Run from the harness directory (~/emu) after setup.sh:
    python3 .../playtest23/speed_up_run.py
"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
from pt import Emu, map_id

e = Emu("pt.gba", "pt.elf")
GM = e.s("gMain")
fails = []

def sb2(state):
    return e._sb2(state)  # the block moves on some map loads: read it every time

def bits(state):
    a = sb2(state)
    v = int(e.run([f"loadstate {state}", f"r16 {a + 0x14:x}"])[0].split(": ")[1], 16)
    return (v >> 12) & 3, (v >> 14) & 1

def set_speed(state, out, speed, paused=0):
    a = sb2(state)
    v = int(e.run([f"loadstate {state}", f"r16 {a + 0x14:x}"])[0].split(": ")[1], 16)
    v = (v & ~(7 << 12)) | (speed << 12) | (paused << 14)
    e.run([f"loadstate {state}", f"w16 {a + 0x14:x} {v}", f"savestate {out}"])
    return out

def frames(state):
    a = sb2(state)
    o = e.run([f"loadstate {state}", f"r32 {GM + 0x20:x}", f"r8 {a + 0x10:x}", f"r8 {a + 0x11:x}", f"r8 {a + 0x12:x}"])
    v = [int(l.split(": ")[1], 16) for l in o]
    return v[0], (v[1] * 60 + v[2]) * 60 + v[3]

def walk(state, tag):
    before = frames(state)
    out = f"spd_{tag}.ss"
    e.run([f"loadstate {state}", "wait 5", "press LEFT 90", "wait 30", f"savestate {out}"])
    after = frames(out)
    vbl, loops = after[0] - before[0], after[1] - before[1]
    return e.where(out)[1], vbl - loops

def check(cond, msg):
    print(("OK   " if cond else "FAIL ") + msg)
    if not cond:
        fails.append(msg)

for mapc, x, y in (("MAP_ROUTE29_HNS", 60, 26), ("MAP_GOLDENROD_CITY_HNS", 45, 23)):
    g, n = map_id(mapc)
    s = e.go("pt/base.ss", g, n, x, y, "spd_start.ss")
    tiles = []
    for speed in (0, 1, 2):
        endx, twice = walk(set_speed(s, f"spd_s{speed}.ss", speed), f"{mapc}_{speed}")
        tiles.append(x - endx)
        print(f"{mapc} speed {speed}: {x - endx} tiles, {twice} frame(s) shown twice")
    check(tiles[1] > tiles[0] and tiles[2] >= tiles[1], f"{mapc}: x2 and x3 walk further than OFF")
    if mapc == "MAP_ROUTE29_HNS":
        check(tiles[1] >= tiles[0] * 1.6, "Route 29: x2 is at least 1.6 times as far")
        paused, _ = walk(set_speed(s, "spd_p.ss", 2, paused=1), "paused")
        check(x - paused == tiles[0], "Route 29: paused walks like OFF")

# L in the field switches it off and on
g, n = map_id("MAP_ROUTE29_HNS")
s = set_speed(e.go("pt/base.ss", g, n, 60, 26, "spd_l.ss"), "spd_l0.ss", 2)
e.run([f"loadstate {s}", "press L 4", "wait 20", "savestate spd_l1.ss"])
check(bits("spd_l1.ss") == (2, 1), "L switches x3 off")
e.run(["loadstate spd_l1.ss", "press L 4", "wait 20", "savestate spd_l2.ss"])
check(bits("spd_l2.ss") == (2, 0), "L switches it back on")
s = set_speed("spd_l0.ss", "spd_off.ss", 0)
e.run([f"loadstate {s}", "press L 4", "wait 20", "savestate spd_l3.ss"])
check(bits("spd_l3.ss") == (0, 0), "L does nothing while SPEED UP is OFF")

# OPTIONS: START, UP, UP = OPTION; DOWN to SPEED UP; RIGHT twice = x3; B saves
s = set_speed("spd_l0.ss", "spd_o.ss", 0)
e.run([f"loadstate {s}", "press START 4", "wait 40", "press UP 4", "wait 10", "press UP 4", "wait 10",
       "press A 4", "wait 90", "press DOWN 4", "wait 15", "press RIGHT 4", "wait 15", "press RIGHT 4", "wait 15",
       "shot spd_options.png", "press B 4", "wait 90", "press B 4", "wait 40", "savestate spd_o2.ss"])
check(bits("spd_o2.ss") == (2, 0), "OPTIONS saves x3")

print("FAILURES:", ", ".join(fails) if fails else "none")
sys.exit(1 if fails else 0)
