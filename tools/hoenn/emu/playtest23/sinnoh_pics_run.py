"""The SINNOH visitors' battle pictures (Dec 22; tools/hoenn/install_sinnoh_pics.py).
Run from ~/emu after tools/hoenn/emu/setup.sh (needs only pt/base.ss):
    python3 .../playtest23/sinnoh_pics_run.py
Starts all 21 battles, and VOLKNER and FLINT's tag battle, straight from the
field: it points the script engine at each one's own trainerbattle command in
the ROM. Checks that each PNG's own pixels are in the sprites' VRAM. Shots in ~/emu/sinnoh_pics/. About a minute."""
import os, struct, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve

OUT = "sinnoh_pics"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
ROM = open("pt.gba", "rb").read()
WHO = {"MAYLENE": "GABRIELLE_2", "CRASHER_WAKE": "GABRIELLE_3", "FANTINA": "GABRIELLE_4", "CANDICE": "GABRIELLE_5",
       "AARON": "THALIA_2", "ROARK": "THALIA_3", "GARDENIA": "THALIA_4", "LUCIAN": "THALIA_5",
       "BYRON": "KATELYN_2", "BERTHA": "KATELYN_3", "FLINT": "KATELYN_4", "VOLKNER": "KATELYN_5",
       "CYNTHIA": "LYDIA_4", "BARRY": "ISABEL_5", "PALMER": "LYDIA_5", "LUCAS": "CATHERINE_4", "DAWN": "CYNDY_2",
       "CHARON": "CYNDY_3", "PAUL": "STEVE_2", "RILEY": "STEVE_3", "ZOEY": "CYNDY_4", "VOLKNER_AND_FLINT": "LYDIA_2"}
IDS = resolve(*[f"TRAINER_{t}" for t in WHO.values()])
FAIL = []


def tiles(name):
    """The PNG as the game's 4bpp tiles."""
    from PIL import Image
    im = Image.open(os.path.join(HERE, f"../../../../graphics/hoenn/sinnoh/{name.lower()}_front_pic.png"))
    px = im.load()
    return b"".join(bytes(px[tx + x, ty + y] | px[tx + x + 1, ty + y] << 4 for y in range(8) for x in (0, 2, 4, 6))
                    for ty in range(0, 64, 8) for tx in range(0, 64, 8))


def command(trainer):
    """Where the ROM has `trainerbattle... TRAINER_X`: opcode, flags, no object, the trainer."""
    at = -1
    while True:
        at = ROM.index(b"\x5c", at + 1)
        if ROM[at + 2:at + 5] == b"\0" + struct.pack("<H", trainer) and ROM[at + 12] == 8:
            return 0x08000000 + at


def battle(who):
    ctx = E.s("sGlobalScriptContext")
    cmds = [f"loadstate {FIELD}", f"w8 {ctx:x} 0", f"w8 {ctx + 1:x} 1", f"w32 {ctx + 8:x} {command(IDS['TRAINER_' + WHO[who]])}",
            f"w8 {E.s('sGlobalScriptContextStatus'):x} 0"]
    for k in range(9):
        cmds += ["wait 60", f"shot {OUT}/{who}_{k}.png"]
    cmds += [f"savestate {OUT}/{who}.ss"]
    E.run(cmds)
    vram = b"".join(struct.pack("<I", w) for w in E.read_words(f"{OUT}/{who}.ss", 0x06010000, 0x8000 // 4))
    return who, [n for n in who.split("_AND_") if tiles(n) not in vram]


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_battle_style(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss")
FIELD = E.go(s, *map_of("Route29_hns"), 20, 8, f"{OUT}/field.ss")
with ThreadPoolExecutor(4) as pool:
    for who, missing in pool.map(battle, WHO):
        ok = not missing
        print(("  OK   " if ok else "  FAIL ") + f"{who}'s picture is on screen")
        FAIL += missing
print("FAILURES:", FAIL or "none")
