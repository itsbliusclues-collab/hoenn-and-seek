"""The last recolored characters (Dec 23; tools/hoenn/draw_last_recolors.py): KENJI, SHIN,
HOLLIS, PERCY, JANINE's five students and ANAMARIA.
Run from ~/emu after tools/hoenn/emu/setup.sh (needs only pt/base.ss):
    python3 .../playtest23/last_recolors_run.py
Battles: starts each one from the field, by pointing the script engine at its script, and
checks that the PNG's own pixels are in the sprites' VRAM and its palette is loaded.
Maps: goes to everyone's spots and checks that their sprite is drawn there, colors
included; ANAMARIA is talked to from every side she can be reached from.
Shots in ~/emu/last_recolors/. About a minute."""
import os, struct, sys
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import ROOT, Emu, map_of, resolve

OUT = "last_recolors"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_HIDE_EEVEE_ROUTE7", "FLAG_HOENN_HIDE_EEVEE_MIDDLE_HOME", "FLAG_HOENN_EEVEE_DONE",
            "FLAG_HOENN_HIDE_EEVEE_YOUNGEST_HOME", "VAR_HOENN_STORY_EEVEE",
            "FLAG_HIDE_CHERRYGROVE_GUIDE_GENT_HOUSE", "FLAG_HIDE_GUIDE_GENT_CHERRYGROVE", "FLAG_HOENN_HIDE_ORGANIZER_YOUNGSTER")
S = "HoennSeek_EventScript_"
BATTLES = {S + "EeveeRoute7Battle": ["kenji", "shin"], S + "ErrandHotshotService": ["hollis"],
           S + "ErrandCoachService": ["percy"], S + "Ninja1": ["ninja_koji"], S + "Ninja2": ["ninja_aya"],
           S + "Ninja3": ["ninja_hanzo"], S + "Ninja4": ["ninja_shizuka"], S + "Ninja5": ["ninja_ryuji"]}
EEVEE_HOME, EEVEE_ROUTE7 = "eevee_home", "eevee_route7"
# shot name: (map, x, y you stand on, the way you face, who's on screen, the state to start from)
SPOTS = {"route7": ("Route7_hns", 6, 8, "UP", ["kenji", "shin"], EEVEE_ROUTE7),
         "mansion": ("CeladonCity_Apartments_2F_hns", 5, 19, "UP", ["kenji", "shin"], EEVEE_HOME),
         "guide_gent": ("CherrygroveCity_hns", 55, 10, "UP", ["hollis"], EEVEE_HOME),
         "hollis_home": ("CherrygroveCity_House2_hns", 5, 5, "UP", ["hollis"], EEVEE_HOME),
         "percy_home": ("GoldenrodCity_House3_hns", 7, 5, "UP", ["percy"], EEVEE_HOME),
         "anamaria": ("CherrygroveCity_House3_hns", 2, 5, "UP", ["anamaria"], EEVEE_HOME),
         "anamaria_side": ("CherrygroveCity_House3_hns", 1, 4, "RIGHT", ["anamaria"], EEVEE_HOME)}
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def picture(name, frame=None):
    """(tiles, palette) of a PNG as the GBA has them; frame picks one of a walking sheet."""
    im = Image.open(os.path.join(ROOT, f"graphics/hoenn/people/{name}.png"))
    top, high = (0, im.height) if frame is None else (32 * frame, 32)
    px, pal = im.load(), im.getpalette()[:48]
    tiles = b"".join(bytes(px[tx + x, ty + y] | px[tx + x + 1, ty + y] << 4 for y in range(8) for x in (0, 2, 4, 6))
                     for ty in range(top, top + high, 8) for tx in range(0, im.width, 8))
    colors = [pal[3 * i] >> 3 | pal[3 * i + 1] >> 3 << 5 | pal[3 * i + 2] >> 3 << 10 for i in range(1, 16)]
    return tiles, struct.pack("<15H", *colors)


def video(state):
    words = lambda addr, n: b"".join(struct.pack("<I", w) for w in E.read_words(state, addr, n // 4))
    return words(0x06010000, 0x8000), words(E.s("gPlttBufferUnfaded") + 0x200, 0x200)


def battle(script):
    ctx, buf = E.s("sGlobalScriptContext"), E.s("gStringVar4")
    # callnative SavePlayerParty; goto the script (the double's label comes after the choose-three screen)
    code = b"\x23" + struct.pack("<I", E.s("SavePlayerParty") | 1) + b"\x05" + struct.pack("<I", E.s(script))
    who = BATTLES[script]
    cmds = [f"loadstate {FIELD}"] + [f"w8 {buf + i:x} {b}" for i, b in enumerate(code)]
    cmds += [f"w8 {E.s('gSelectedOrderFromParty') + i:x} {(1, 2, 3, 0)[i]}" for i in range(4)]
    cmds += [f"w8 {ctx:x} 0", f"w8 {ctx + 1:x} 1", f"w32 {ctx + 8:x} {buf}", f"w8 {E.s('sGlobalScriptContextStatus'):x} 0"]
    if who[0].startswith("ninja"):   # these talk first
        cmds += ["wait 60", f"shot {OUT}/{who[0]}_talk.png"] + ["press A 4", "wait 50"] * 5
    else:                            # the double shows both teams' parties first
        cmds += [f"wait {480 if len(who) == 2 else 0}"]
    shots = [f"{OUT}/battle_{who[0]}_{k:02d}" for k in range(16)]
    for shot in shots:
        cmds += ["wait 30", f"shot {shot}.png", f"savestate {shot}.ss"]
    E.run(cmds)
    seen = set()
    for shot in shots:
        vram, pals = video(f"{shot}.ss")
        seen |= {w for w in who if (p := picture(f"{w}_front_pic")) and p[0] in vram and p[1] in pals}
    return [(f"{w}'s battle picture, in its own colors", w in seen) for w in who]


def look(name):
    _, _, _, face, who, _ = SPOTS[name]
    end = f"{OUT}/{name}_end.ss"
    # one step's press only turns you; A talks
    E.run([f"loadstate {OUT}/{name}.ss", "wait 30", f"press {face} 4", "wait 20", f"shot {OUT}/{name}.png",
           f"savestate {OUT}/{name}_still.ss", "press A 4", "wait 120", f"shot {OUT}/{name}_talk.png", f"savestate {end}"])
    out = []
    vram, pals = map(b"".join, zip(video(f"{OUT}/{name}_still.ss"), video(end)))
    for w in who:
        drawn = any(picture(f"{w}_overworld", f)[0] in vram for f in range(9))
        # SHIN's colors are in his brother's palette, so his PNG has the same one
        out.append((f"{w} at {name}, in their own colors", drawn and picture(f"{w}_overworld")[1] in pals))
    return out


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_battle_style(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss")
off = [C["FLAG_HIDE_CHERRYGROVE_GUIDE_GENT_HOUSE"], C["FLAG_HIDE_GUIDE_GENT_CHERRYGROVE"], 0x1F3]
STATES = {
    EEVEE_ROUTE7: E.poke(s, f"{OUT}/{EEVEE_ROUTE7}.ss", vars_={C["VAR_HOENN_STORY_EEVEE"]: 1},
                         flags_off=off + [C["FLAG_HOENN_HIDE_EEVEE_ROUTE7"]]),
    EEVEE_HOME: E.poke(s, f"{OUT}/{EEVEE_HOME}.ss", vars_={C["VAR_HOENN_STORY_EEVEE"]: 2},
                       flags_on=[C["FLAG_HOENN_EEVEE_DONE"], C["FLAG_HOENN_HIDE_ORGANIZER_YOUNGSTER"]],
                       flags_off=off + [C["FLAG_HOENN_HIDE_EEVEE_MIDDLE_HOME"], C["FLAG_HOENN_HIDE_EEVEE_YOUNGEST_HOME"]])}
FIELD = E.go(s, *map_of("Route29_hns"), 20, 8, f"{OUT}/field.ss")
for name, (m, x, y, _, _, state) in SPOTS.items():      # one at a time: warps share a file
    E.go(STATES[state], *map_of(m), x, y, f"{OUT}/{name}.ss")
with ThreadPoolExecutor(4) as pool:
    for results in list(pool.map(battle, BATTLES)) + list(pool.map(look, SPOTS)):
        for r in results:
            check(*r)
print("FAILURES:", FAIL or "none")
sys.exit(bool(FAIL))
