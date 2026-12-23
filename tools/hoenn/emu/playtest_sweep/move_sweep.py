#!/usr/bin/env python3
"""LAPRAS uses every move in the game on a SNORLAX, one battle each.

    cd ~/emu && python3 <repo>/tools/hoenn/emu/playtest_sweep/move_sweep.py [WORKERS] [FIRST] [LAST]

Needs pt.gba, pt.elf and pt/base.ss (setup.sh). Writes moves/mNNN_0..4.png (during the
move) and _e.png (after it), and groups the moves by where the battle ended up. Most are
back at the menu. The rest should all have a reason: recharging, locked in, switching
out, exploding or fleeing. A move whose animation hangs shows up here.
"""
import collections
import os
import struct
import sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, ".."), os.path.join(HERE, "..", "playtest_full")]
from enumval import ev
from pt import Emu, map_of, resolve

E = Emu("pt.gba", "pt.elf")
S = E.s
WORKERS = int(sys.argv[1]) if len(sys.argv) > 1 else 2
FIRST = int(sys.argv[2]) if len(sys.argv) > 2 else 1
LAST = int(sys.argv[3]) if len(sys.argv) > 3 else ev("MOVES_COUNT")[0] - 1
SNORLAX, MON_SIZE = 143, 136  # sizeof(struct BattlePokemon)
os.makedirs("moves", exist_ok=True)


def run_script(code):
    """Harness commands that make the field run these script bytes."""
    buf, ctx = S("gStringVar4"), S("sGlobalScriptContext")
    return [f"w8 {buf + i:x} {b}" for i, b in enumerate(code)] + [
        f"w8 {ctx:x} 0", f"w8 {ctx + 1:x} 1", f"w32 {ctx + 8:x} {buf}", f"w8 {S('sGlobalScriptContextStatus'):x} 0"]


def start_battle():
    """A wild Lv 100 SNORLAX on ROUTE 29, stopped at the action menu."""
    s = E.start_clock(E.menu("pt/base.ss", "moves/_a.ss"), "moves/_b.ss")
    s = E.set_hour(s, "moves/_c.ss", 12)
    s = E.poke(s, "moves/_d.ss", flags_off=[resolve("FLAG_HAS_MATCH_CALL")["FLAG_HAS_MATCH_CALL"]])
    s = E.go(s, *map_of("Route29_hns"), 20, 8, "moves/_e.ss")
    wild = b"\xb6" + struct.pack("<HBHHBH", SNORLAX, 100, 0, 0, 0, 0) + b"\xb7\x02"  # setwildbattle, dowildbattle, end
    E.run([f"loadstate {s}"] + run_script(wild) + ["wait 560", "press B 4", "wait 330", "savestate moves/_battle.ss"])


def use(moves):
    mons, control = S("gBattleMons"), S("gBattlerControllerFuncs")
    cmds = []
    for m in moves:
        cmds += ["loadstate moves/_battle.ss", f"w16 {mons + 12:x} {m}", f"w8 {mons + 37:x} 20", f"w16 {mons + 6:x} 999"]
        cmds += [f"w16 {mons + MON_SIZE + 12 + 2 * i:x} 150" for i in range(4)]  # the foe only has SPLASH
        cmds += ["press A 4", "wait 30", "press A 4"]
        for shot in range(5):
            cmds += ["wait 48", f"shot moves/m{m:03d}_{shot}.png"]
        cmds += ["wait 700", "press B 4", "wait 200", "press B 4", "wait 200", f"r32 {control:x}",
                 f"r32 {S('gBattleMainFunc'):x}", f"shot moves/m{m:03d}_e.png"]
    values = [int(line.split(": ")[1], 16) & ~1 for line in E.run(cmds, 1200)]
    names = [E.addr2sym.get(v, hex(v)) for v in values]
    return [(m, tuple(names[2 * i:2 * i + 2])) for i, m in enumerate(moves)]


start_battle()
numbers = list(range(FIRST, LAST + 1))
ended = collections.defaultdict(list)
with ThreadPoolExecutor(WORKERS) as pool:
    for result in pool.map(use, [numbers[k:k + 20] for k in range(0, len(numbers), 20)]):
        for move, state in result:
            ended[state].append(move)
for state, moves in sorted(ended.items(), key=lambda kv: -len(kv[1])):
    print(len(moves), *state, "" if len(moves) > 100 else moves)
