"""Tag partners' back pictures (Dec 22). Run from ~/emu after
tools/hoenn/emu/setup.sh (needs only pt/base.ss):
    python3 .../playtest23/partner_pics_run.py
The back pictures come last in enum TrainerPicID, so they're the first past 255:
kept in one byte, the ID turns into another trainer's. Starts a tag battle with
every partner, from the field, by pointing the script engine at its battle, and
checks that the partner's own back picture is in the sprites' VRAM, with its own
palette loaded. Shots in ~/emu/partner_pics/. Under a minute."""
import os, re, struct, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import ROOT, Emu, map_of

OUT = "partner_pics"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
# partner -> (the script with the battle, gTrainerBackPic_*). ROBIN is there twice: which one depends on your gender.
WHO = {"LANCE": ("Debug_EventScript_DoLanceMultiBattle", "LanceHns"),
       "SILVER": ("Debug_EventScript_DoSilverMulti_Typhlosion", "SilverHns"),
       "EEVEE_BROTHER": ("HoennSeek_EventScript_EeveeRoute7Battle", "Wally"),
       "ROBIN": ("HoennSeek_EventScript_RobinTrainBattle", "Robin"),
       "BRENDAN": ("HoennSeek_EventScript_TagBrendanBattle", "Brendan"),
       "MAY": ("HoennSeek_EventScript_TagMayBattle", "May"),
       "GREEN": ("HoennSeek_EventScript_GreenTagBattle", "Leaf")}
SOURCE = open(os.path.join(ROOT, "src/data/graphics/trainers.h")).read()
FAIL = []


def rom_bytes(symbol, n):
    with open("pt.gba", "rb") as f:
        f.seek(E.s(symbol) - 0x08000000)
        return f.read(n)


def battle(who):
    script, pic = WHO[who]
    ctx, buf = E.s("sGlobalScriptContext"), E.s("gStringVar4")
    # callnative SavePlayerParty; goto the battle (its label comes after the choose-three screen)
    code = b"\x23" + struct.pack("<I", E.s("SavePlayerParty") | 1) + b"\x05" + struct.pack("<I", E.s(script))
    cmds = [f"loadstate {FIELD}"] + [f"w8 {buf + i:x} {b}" for i, b in enumerate(code)]
    cmds += [f"w8 {E.s('gSelectedOrderFromParty') + i:x} {(1, 2, 3, 0)[i]}" for i in range(4)]
    cmds += [f"w8 {ctx:x} 0", f"w8 {ctx + 1:x} 1", f"w32 {ctx + 8:x} {buf}", f"w8 {E.s('sGlobalScriptContextStatus'):x} 0"]
    for k in range(14):
        cmds += ["wait 60", f"shot {OUT}/{who}_{k}.png"]
    cmds += [f"savestate {OUT}/{who}.ss"]
    E.run(cmds)
    st = f"{OUT}/{who}.ss"
    vram = b"".join(struct.pack("<I", w) for w in E.read_words(st, 0x06010000, 0x8000 // 4))
    # the palette's symbol is next to the picture's in gTrainerBacksprites
    pal = re.search(rf"TRAINER_BACK_SPRITE\(\w+, \d+, gTrainerBackPic_{pic}, (\w+),", SOURCE).group(1)
    colours = b"".join(struct.pack("<I", w) for w in E.read_words(st, E.s("gPlttBufferUnfaded") + 0x200, 0x80))
    # four frames of 0x800; which one they stand in depends on the picture's animation
    sheet = rom_bytes(f"gTrainerBackPic_{pic}", 4 * 0x800)
    return who, any(sheet[i:i + 0x800] in vram for i in range(0, len(sheet), 0x800)), rom_bytes(pal, 32)[2:] in colours


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_battle_style(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss")
FIELD = E.go(s, *map_of("Route29_hns"), 20, 8, f"{OUT}/field.ss")
with ThreadPoolExecutor(4) as pool:
    for who, picture, palette in pool.map(battle, WHO):
        ok = picture and palette
        print(("  OK   " if ok else "  FAIL ") + f"{who}'s back picture and palette ({picture}, {palette})")
        FAIL += [] if ok else [who]
print("FAILURES:", FAIL or "none")
