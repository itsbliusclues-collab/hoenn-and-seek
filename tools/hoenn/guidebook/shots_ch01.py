#!/usr/bin/env python3
"""Emulator screenshots for the guidebook's first stretch (NEW BARK to FALKNER).

Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba, pt.elf, pt/base.ss):
    python3 <repo>/tools/hoenn/guidebook/shots_ch01.py [name ...]
Writes gb/<name>.png, 240x160. The lead Pokémon is turned into a CYNDAQUIL so the
follower fits the start of the game.
"""
import json, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "emu"))
import mon  # noqa: E402
from pt import Emu, ROOT  # noqa: E402

E = Emu("pt.gba", "pt.elf")
GROUPS = json.load(open(os.path.join(ROOT, "data/maps/map_groups.json")))


def map_id(name):
    for g, group in enumerate(GROUPS["group_order"]):
        if name in GROUPS[group]:
            return g, GROUPS[group].index(name)
    raise KeyError(name)


def set_species(state_in, state_out, slot, species):
    """Rewrite one party Pokémon's species (and the checksum over its data)."""
    base, _, sec, _, pers, otid = mon.read_mon(E, state_in, slot)
    i0 = mon.OFF[0][pers % 24] * 12
    first = struct.unpack_from("<H", sec, i0)[0]
    struct.pack_into("<H", sec, i0, (first & ~0x7FF) | species)
    chk = sum(struct.unpack("<24H", sec)) & 0xFFFF
    key = pers ^ otid
    cmds = [f"loadstate {state_in}", f"w16 {base + 28:x} {chk}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {struct.unpack_from('<I', sec, i * 4)[0] ^ key}" for i in range(12)]
    E.run(cmds + [f"savestate {state_out}"])
    return state_out


# name: (map, x, y, hour, flags on, flags off, vars, keys after arriving)
SHOTS = {
    "newbark": ("NewBarkTown_hns", 13, 12, 10, (), (), {}, []),
    "lab": ("NewBarkTown_Lab_hns", 6, 5, 10, (), (), {}, []),
    "route29": ("Route29_hns", 40, 16, 10, (), (), {}, []),
    "route29night": ("Route29_hns", 66, 13, 21, (), (), {}, []),
    "cherrygrove": ("CherrygroveCity_hns", 28, 15, 10, (), (), {}, []),
    "route30": ("Route30_hns", 25, 28, 10, (), (), {}, []),
    "mrpokemon": ("Route30_hns", 35, 6, 10, (), (), {}, []),
    "route31": ("Route31_hns", 48, 11, 10, (), (), {}, []),
    "darkcave": ("DarkCave_SouthSide_hns", 7, 10, 10, (0x888,), (), {}, []),
    "route46": ("Route46_hns", 11, 35, 10, (), (), {}, []),
    "violet": ("VioletCity_hns", 23, 38, 10, (), (), {}, []),
    "violetnight": ("VioletCity_hns", 30, 16, 21, (), (), {}, []),
    "sprout1": ("SproutTower_1F_hns", 10, 13, 10, (), (), {}, []),
    "sprout3": ("SproutTower_3F_hns", 11, 5, 10, (), (), {"0x40C0": 1}, []),
    "gym": ("VioletCity_Gym_hns", 9, 6, 10, (), (), {}, []),
}


def shoot(name):
    m, x, y, hour, on, off, vars_, keys = SHOTS[name]
    s = f"gb/{name}.ss"
    E.set_hour("gb/clock.ss", s, hour)
    if on or off or vars_:
        E.poke(s, s, flags_on=on, flags_off=off, vars_=vars_)
    E.go(s, *map_id(m), x, y, s)
    E.run([f"loadstate {s}", "wait 200"] + keys + [f"shot gb/{name}.png", f"savestate {s}"])
    print(name, E.where(s))


def main():
    os.makedirs("gb", exist_ok=True)
    if not os.path.exists("gb/clock.ss"):
        E.start_clock("pt/base.ss", "gb/a.ss")
        set_species("gb/a.ss", "gb/b.ss", 0, 155)
        # no phone calls, no wild battles, trainers asleep
        E.poke("gb/b.ss", "gb/clock.ss", flags_on=(2405, 2406, 2192), flags_off=(0x1F3,))
    for name in sys.argv[1:] or SHOTS:
        try:
            shoot(name)
        except Exception as err:  # one bad spot shouldn't lose the rest
            print(name, "FAILED", err)


if __name__ == "__main__":
    main()
