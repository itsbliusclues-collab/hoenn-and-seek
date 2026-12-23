"""2.3 stories, K11: ROBIN's sprites (Dec 22, Aidan: RichardPT and Remer's sheet).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/robin_sprites_run.py [OUT]
As a boy and as a girl: ROBIN on each of their seven maps, from poked states; the
battle's intro in VIRIDIAN
(front pic and class); the tag battle on ROUTE 22 (back pic, idle and throwing). On a
build with OBJ_EVENT_GFX_ROBIN it checks that every ROBIN on screen uses it, with
its own palette loaded. Screenshots in ~/emu/OUT/ (default robin_sprites)."""
import json, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import ROOT, Emu, map_of, resolve

OUT = sys.argv[1] if len(sys.argv) > 1 else "robin_sprites"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_ROBIN", "VAR_HOENN_ROBIN_TRAINED", "FLAG_HOENN_DAILY_ROBIN_TRAIN")
V, T = C["VAR_HOENN_STORY_ROBIN"], C["VAR_HOENN_ROBIN_TRAINED"]
# (resolve() doesn't read event_objects.h)
_H = open(os.path.join(ROOT, "include/constants/event_objects.h")).read()
for k in ("OBJ_EVENT_GFX_ROBIN", "OBJ_EVENT_PAL_TAG_ROBIN"):
    m = re.search(rf"#define {k}\s+(\w+)", _H)
    C[k] = int(m.group(1), 0) if m else None
SB2_GENDER = 8  # gSaveBlock2Ptr->playerGender
NEW = "gObjectEventPal_Robin" in E.syms
FAIL = []

# place -> (map, ROBIN's tile, story state, weekday, hour)
PLACES = {
    "PALLET": ("PalletTown_hns", (13, 14), 0, "TUE", 12),
    "ROUTE 1": ("Route1_hns", None, 1, "TUE", 12),
    "VIRIDIAN": ("ViridianCity_hns", None, 2, "TUE", 12),
    "PEWTER": ("PewterCity_hns", None, 3, "TUE", 12),
    "CERULEAN": ("CeruleanCity_hns", None, 4, "TUE", 12),
    "ROUTE 22": ("Route22_hns", None, 5, "TUE", 12),
    "HOME, ROUTE 1": ("Route1_hns", "HOME", 7, "TUE", 12),
    "LAB": ("PalletTown_Lab_hns", None, 7, "MON", 13),
}


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def robin_tile(folder, which):
    """ROBIN's tile on a map, from its map.json."""
    for o in json.load(open(os.path.join(ROOT, "data/maps", folder, "map.json")))["object_events"]:
        lid = o.get("local_id", "")
        if lid.startswith("LOCALID_HOENN_ROBIN") and "PIDG" not in lid and (which == "HOME") == ("HOME" in lid):
            return o["x"], o["y"]


def as_gender(state, out, gender):
    sb2 = E.read_words(state, E.s("gSaveBlock2Ptr"), 1)[0]
    E.run([f"loadstate {state}", f"w8 {sb2 + SB2_GENDER:x} {gender}", f"savestate {out}"])
    return out


def on_screen(state, tag):
    """Every object with ROBIN's graphics has ROBIN's palette in its sprite's slot."""
    base, sprites, tags = E.s("gObjectEvents"), E.s("gSprites"), E.s("sSpritePaletteTags")
    words = E.read_words(state, base, 16 * 9)
    raw = E._bytes(words)
    found = 0
    for i in range(16):
        o = raw[i * 0x24:(i + 1) * 0x24]
        if not o[0] & 1 or int.from_bytes(o[4:6], "little") != C["OBJ_EVENT_GFX_ROBIN"]:
            continue
        found += 1
        oam = E._bytes(E.read_words(state, sprites + o[0x23] * 0x44 + 4, 1))
        slot = oam[1] >> 4
        t = E._bytes(E.read_words(state, tags, 8))
        check(f"{tag}: ROBIN's palette in slot {slot}",
              int.from_bytes(t[slot * 2:slot * 2 + 2], "little") == C["OBJ_EVENT_PAL_TAG_ROBIN"])
    check(f"{tag}: one ROBIN on screen", found == 1)


base = E.set_battle_style(E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss"), f"{OUT}/_2.ss")
for gender, who in enumerate(("boy", "girl")):
    g0 = as_gender(base, f"{OUT}/{who}.ss", gender)
    for place, (folder, which, story, day, hour) in PLACES.items():
        tag = f"{who}_{place.replace(', ', '_').replace(' ', '')}"
        x, y = which if isinstance(which, tuple) else robin_tile(folder, which)
        s = E.set_hour(E.set_weekday(g0, f"{OUT}/_d.ss", day), f"{OUT}/_h.ss", hour)
        s = E.poke(s, f"{OUT}/_p.ss", vars_={V: story, T: 0}, flags_off=[C["FLAG_HOENN_DAILY_ROBIN_TRAIN"]])
        g, m = map_of(folder)
        s = E.go(s, g, m, x, y + 1, f"{OUT}/{tag}.ss")
        E.steps(s, f"{OUT}/{tag}_u.ss", [("UP", 2), ("wait", 40), ("shot", f"{OUT}/{tag}.png")])
        if NEW:
            on_screen(f"{OUT}/{tag}_u.ss", tag)

    # The battle's intro: ROBIN slides in, the class and name in the text.
    keys = [("A", 4), ("wait", 110)] * 3
    E.steps(f"{OUT}/{who}_VIRIDIAN_u.ss", f"{OUT}/{who}_b.ss",
            keys + [x for k in range(14) for x in (("wait", 40), ("shot", f"{OUT}/{who}_battle{k:02d}.png"))])
    # The tag battle: pick three, then a picture every few frames through the throw.
    pick = ["UP", "UP", "LEFT", "A", "A", "RIGHT", "A", "A", "DOWN", "A", "A", "A"]
    E.talk(f"{OUT}/{who}_ROUTE22_u.ss", f"{OUT}/{who}_t0.ss", keys=["A"] * 6, wait=100, shots=f"{OUT}/{who}_ask")
    E.talk(f"{OUT}/{who}_t0.ss", f"{OUT}/{who}_t1.ss", keys=pick, wait=50, shots=f"{OUT}/{who}_pick")
    E.steps(f"{OUT}/{who}_t1.ss", f"{OUT}/{who}_t2.ss",
            [x for k in range(130) for x in ([("A", 3)] if k % 12 == 0 else []) + [("wait", 8), ("shot", f"{OUT}/{who}_tag{k:03d}.png")]])
print("FAILURES:", FAIL or "none")
