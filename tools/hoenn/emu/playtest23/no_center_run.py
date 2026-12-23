#!/usr/bin/env python3
"""POKéMON CENTER: NO (IsPokecenterChallengeActivated): the beds, machines and people that heal you
whenever you ask don't, and with the setting off they still do.

Hurts the lead, uses each place with the setting off and on, and reads the lead's HP afterwards.

Run from the harness directory (~/emu) after setup.sh; names pick some places:
    python3 .../playtest23/no_center_run.py [Route26_House1_hns ...]
"""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, ".."), os.path.join(HERE, "..", "..")]
from pt import Emu, map_id, objects, spots_next_to, ROOT
from resolve_consts import resolve

e = Emu("pt.gba", "pt.elf")
D = "no_center"; os.makedirs(D, exist_ok=True)
F = resolve(["FLAG_SYS_POKEMON_GET", "FLAG_HAS_MATCH_CALL"])
LEAD_HP = e.s("gPlayerParty") + 86  # and gPlayerPartyCount: the debug party leaves it 0, so nobody would be healed
fails = []
PLACES = [("Route111_OldLadysRestStop", "RestStopLady"), ("Route119_WeatherInstitute_1F", "Bed"), ("Route26_House1_hns", "HealWoman"),
          ("NationalPark_Normal_hns", "Teacher2"), ("NewBarkTown_Lab_hns", "HealingMachine1"), ("SSTidalRooms", "CruiseBed"),
          ("UlaulaIsle_hns", "Bench_Heal"), ("AkalaIsle_hns", "Bench_Heal"), ("PoniIsle_hns", "Bench_Heal")]


def center_bits():
    """(byte, value) of tx_Challenges_PkmnCenter = 1, from the compiler."""
    import re, subprocess, tempfile
    src = '#include "global.h"\nconst struct ChallengeSettings x = {.tx_Challenges_PkmnCenter = 1};\n'
    with tempfile.NamedTemporaryFile("w", suffix=".c") as f:
        f.write(src); f.flush()
        asm = subprocess.run(["arm-none-eabi-gcc", "-mthumb", "-mcpu=arm7tdmi", "-mabi=apcs-gnu", "-std=gnu17", "-S", "-O0", "-iquote", "include",
                              "-DMODERN=1", "-DTESTING=0", "-DPOKEMON_HNS", "-o", "-", f.name], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    at = 0
    for kind, n in re.findall(r"\.(space|byte)\s+(\d+)", asm[asm.index("\nx:"):]):
        if kind == "byte" and int(n):
            return 0x10 + at, int(n)
        at += int(n) if kind == "space" else 1


BYTE, BIT = center_bits()


def r(state, addr, size=8):
    return int(e.run([f"loadstate {state}", f"r{size} {addr:x}"])[0].split(": ")[1], 16)


def use(name, match, on):
    """(HP after, texts)"""
    md = json.load(open(f"{ROOT}/data/maps/{name}/map.json"))
    tag = f"{D}/{name}_{'no' if on else 'yes'}"
    a = e.ptrs(base)[1] + BYTE
    e.run([f"loadstate {base}", f"w8 {a:x} {(r(base, a) & ~(3 * BIT)) | (BIT if on else 0)}", "wait 2", f"savestate {tag}_0.ss"])
    trig = [t for t in md.get("coord_events") or [] if match in t.get("script", "")]
    spots = []
    if trig:  # a bench: step onto it from beside
        for t in trig:
            for dx, dy, k in ((-1, 0, "RIGHT"), (1, 0, "LEFT"), (0, 1, "UP")):
                spots.append((t["x"] + dx, t["y"] + dy, k))
    else:
        things = [(o[2], o[3]) for o in objects(name) if match in str(o[4])] + \
                 [(b["x"], b["y"]) for b in md.get("bg_events") or [] if match in str(b.get("script"))]
        for x, y in things:
            spots += spots_next_to(name, x, y)
    # not from the other half of the bench, and not from inside an object
    spots = [s for s in spots if (s[0], s[1]) not in {(t["x"], t["y"]) for t in trig} | {(o[2], o[3]) for o in objects(name)}]
    texts = []
    for x, y, key in spots:
        s = e.go(f"{tag}_0.ss", *map_id(md["id"]), x, y, f"{tag}_1.ss")
        e.run([f"loadstate {s}", f"w16 {LEAD_HP:x} 1", f"w8 {e.s('gPlayerPartyCount'):x} 6", "wait 2", f"savestate {s}"])
        keys = [key, key] + ["A"] * 8 if trig else ["A"] * 9  # onto the bench: the first press only turns
        texts = e.talk(s, f"{tag}_2.ss", face=None if trig else key, keys=keys, shots=tag)
        if trig and not any("bench" in t or "challenge" in t for t in texts):
            continue  # that side of the bench is blocked, or someone else answered
        if texts or r(f"{tag}_2.ss", LEAD_HP, 16) > 1:
            break
    e.run([f"loadstate {tag}_2.ss"] + ["press B 4", "wait 60"] * 8 + ["wait 200", f"savestate {tag}_2.ss"])
    return r(f"{tag}_2.ss", LEAD_HP, 16), texts


base = e.poke("pt/base.ss", f"{D}/base.ss", flags_on=[F["FLAG_SYS_POKEMON_GET"]], flags_off=[F["FLAG_HAS_MATCH_CALL"]])
for name, match in PLACES:
    if sys.argv[1:] and name not in sys.argv[1:]:
        continue
    for on in (False, True):
        hp, texts = use(name, match, on)
        ok = (texts or not on) and (hp == 1 if on else hp > 1) and (any("challenge" in t for t in texts) == on)
        print(("OK   " if ok else "FAIL ") + f"{name}, POKéMON CENTER {'NO' if on else 'YES'}: lead's HP 1 to {hp} | " + " / ".join(texts), flush=True)
        if not ok:
            fails.append(f"{name} {'NO' if on else 'YES'}")
print("ALL OK" if not fails else f"{len(fails)} FAILED: " + ", ".join(fails))
sys.exit(bool(fails))
