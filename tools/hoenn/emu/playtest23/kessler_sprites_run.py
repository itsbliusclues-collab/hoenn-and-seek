"""KESSLER's own sprites (Dec 22, OgJazz's art; tools/hoenn/install_kessler_sprites.py).
Run from ~/emu after tools/hoenn/emu/setup.sh (needs only pt/base.ss):
    python3 .../playtest23/kessler_sprites_run.py
CINNABAR's lab with KESSLER at the back: down, left (you talk from his left)
and the battle's intro; every pose and walking frame, by setting his sprite's
animation (no scene makes him walk); that right shows its own frames, not left's
mirrored; and the credits page that names OgJazz. On a ROM from before the
sprites it takes the same "before" shots and skips the rest.
The whole K5 story is kanto_stories_line5c_run.py. Shots in ~/emu/kessler/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve

OUT = "kessler"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_LAB", "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_SAFE_OPEN")
LAB = map_of("CinnabarIsland_Lab_hoenn")
NEW = "sAnimTable_Kessler" in E.syms
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_battle_style(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss")
s = E.poke(s, f"{OUT}/_4.ss", flags_on=[C["FLAG_IS_KANTO_CHAMPION"], C["FLAG_HOENN_SAFE_OPEN"]],
           vars_={C["VAR_HOENN_STORY_LAB"]: 2})

# in the lab, two tiles away (he spots you at one)
s = E.go(s, *LAB, 12, 4, f"{OUT}/lab.ss")
E.run([f"loadstate {s}", "wait 60", f"shot {OUT}/lab_down.png"])

# his left side: he turns to you, and the battle starts
left = E.go(s, *LAB, 11, 2, f"{OUT}/left.ss")
t = E.talk(left, f"{OUT}/battle.ss", face="RIGHT", keys=["A"] * 10, wait=60, shots=f"{OUT}/talk")
for x in t:
    print("    ", x[:120])
check("KESSLER's battle starts", E.where(f"{OUT}/battle.ss")[3])

if NEW:
    # his sprite: the one in gSprites that uses his animation table
    size, table = 0x44, E.s("sAnimTable_Kessler")
    words = E.read_words(s, E.s("gSprites"), 64 * size // 4)
    mine = [i for i in range(64) if int(words[i * size // 4 + 2]) == table]
    check("one sprite on screen uses KESSLER's animations", len(mine) == 1)
    spr = E.s("gSprites") + mine[0] * size
    flags = (words[mine[0] * size // 4 + 0x3C // 4] >> 24) & 0xFF  # byte 0x3F
    # (animation, name): the five shots of each cover its whole loop
    for anim, name in enumerate(["face_down", "face_up", "face_left", "face_right",
                                 "walk_down", "walk_up", "walk_left", "walk_right"]):
        cmds = [f"loadstate {s}", "wait 30", f"w8 {spr + 0x2A:x} {anim}", f"w8 {spr + 0x2C:x} 0",
                f"w8 {spr + 0x3F:x} {flags & ~0x11 | 4}", "wait 4"]
        for k in range(4):
            cmds += [f"shot {OUT}/{name}_{k}.png", "wait 8"]
        E.run(cmds)
    # the credits, straight from the field, as if rolled from THE HEART (Hoenn & Seek's pages first)
    E.run([f"loadstate {s}", f"w8 {E.s('sRollingFromHeart'):x} 1",
           f"w32 {E.s('gMain') + 4:x} {E.s('CB2_StartCreditsSequence') | 1}"]
          + [c for k in range(110) for c in ("wait 60", f"shot {OUT}/credits_{k:03d}.png")])

print("FAILURES:", FAIL or "none")
