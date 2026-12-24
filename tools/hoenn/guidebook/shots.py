#!/usr/bin/env python3
"""Takes the guidebook's screenshots in the emulator, from the "shot" and "hero" lines in chapters/.

Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba, pt.elf, pt/base.ss):
    python3 <repo>/tools/hoenn/guidebook/shots.py [--redo] [name ...]
Writes gb/<name>.png, 240x160. Without names it takes the ones that don't exist yet.

    shot NAME Map x,y hour [extras] | caption
extras: +0x888 / -0x888 a flag on or off, 0x40C0=1 a var, k:up:30 hold a key for that many frames,
w:120 wait,
exact the tile as given (otherwise the nearest one you can stand on), lead:155 the Pokémon that follows you (dex number, for Kanto and Hoenn pages).
"""
import json, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "emu"))
sys.path.insert(0, HERE)
import mon  # noqa: E402
import mapinfo  # noqa: E402
from pt import Emu, ROOT  # noqa: E402

E = Emu("pt.gba", "pt.elf")
GROUPS = json.load(open(os.path.join(ROOT, "data/maps/map_groups.json")))


def map_id(name):
    for n in (name, name + "_hns", name + "_hoenn"):
        for g, group in enumerate(GROUPS["group_order"]):
            if n in GROUPS[group]:
                return g, GROUPS[group].index(n)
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


def wanted():
    """{name: (map, x, y, hour, extras)} from every chapter, in order."""
    out, folder = {}, os.path.join(HERE, "chapters")
    for f in sorted(os.listdir(folder)):
        lead = "155" if f < "05" else "156" if f < "08" else "157" if f < "13" else "260"
        for m in re.finditer(r"^(?:shot|hero) ([^|\n]+)", open(os.path.join(folder, f), encoding="utf-8").read(), re.M):
            p = m.group(1).split()
            if len(p) >= 4:
                x, y = map(int, p[2].split(","))
                out[p[0]] = (p[1], x, y, int(p[3]), p[4:] + [f"lead:{lead}"])
    return out


def start_state(lead):
    """The base save with the clock running, nobody calling, no wild battles, trainers asleep."""
    f = f"gb/clock{lead}.ss"
    if not os.path.exists(f):
        if not os.path.exists("gb/a.ss"):
            E.start_clock("pt/base.ss", "gb/a.ss")
        set_species("gb/a.ss", "gb/b.ss", 0, int(lead))
        E.poke("gb/b.ss", f, flags_on=(2405, 2406, 2192), flags_off=(0x1F3,))
    return f


def nearest(m, x, y):
    """The closest tile someone can stand on, reached from one of the map's exits."""
    full = mapinfo.full(m)
    every = frozenset(c for c, _ in mapinfo.NEED if c not in ("surf", "whirlpool", "waterfall"))
    ok = {c[:2] for c in mapinfo.flood(full, {t for e in mapinfo.exits(full) for t in e[3]}, every)[0]} - {(o["x"], o["y"]) for o in mapinfo.map_json(full)["object_events"] if "x" in o}
    return min(ok or {(x, y)}, key=lambda t: (abs(t[0] - x) + abs(t[1] - y), t))


def shoot(name, spec):
    m, x, y, hour, extras = spec
    if "exact" not in extras:
        x, y = nearest(m, x, y)
    s = f"gb/{name}.ss"
    on = [int(e[1:], 0) for e in extras if e[0] == "+"]
    off = [int(e[1:], 0) for e in extras if e[0] == "-"]
    vars_ = {int(e.split("=")[0], 0): int(e.split("=")[1], 0) for e in extras if "=" in e}
    lead = next(e[5:] for e in extras if e.startswith("lead:"))
    E.set_hour(start_state(lead), s, hour)
    if on or off or vars_:
        E.poke(s, s, flags_on=on, flags_off=off, vars_=vars_)
    E.go(s, *map_id(m), x, y, s)
    cmds = [f"loadstate {s}", "wait 200"]
    for e in extras:
        if e.startswith("k:"):
            _, key, n = e.split(":")
            cmds += [f"press {key.upper()} {n}", "wait 20"]
        elif e.startswith("w:"):
            cmds.append(f"wait {e[2:]}")
    E.run(cmds + [f"shot gb/{name}.png", f"savestate {s}"])
    at = E.where(s)
    os.remove(s)
    print(name, at, flush=True)


def main():
    os.makedirs("gb", exist_ok=True)
    args = [a for a in sys.argv[1:] if a != "--redo"]
    todo = wanted()
    for name in args or [n for n in todo if "--redo" in sys.argv or not os.path.exists(f"gb/{n}.png")]:
        try:
            shoot(name, todo[name])
        except Exception as e:
            print(name, "FAILED", repr(e)[:200], flush=True)


if __name__ == "__main__":
    main()
