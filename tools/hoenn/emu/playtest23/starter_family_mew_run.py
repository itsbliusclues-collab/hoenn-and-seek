"""2.3 (Dec 23): your starter meets its family, and MEWTWO senses MEW.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/starter_family_mew_run.py [meadow|tower|lake|mew|words ...]
meadow, tower, lake: the first sighting without your partner (no meeting), then a
        later visit with the evolved one behind you, each one's new line, the first
        sighting and the meeting in one go with the young one, a full BAG (the gift
        waits with the parent), and nothing twice.
mew:    no blur without MEWTWO, by day, or once its piece is found; the three
        meetings in order; MEWTWO in its ball with the FOLLOWER option off.
words:  MR. FUJI's hint, MAY's two calls, MOM's and the aide's lines.
Each part uses files of its own, but they share _menu.ss: one at a time.
Screenshots in ~/emu/family/."""
import glob, os, re, struct, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
import pt, mon
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

OUT = "family"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
SPECIES = ["CHIKORITA", "BAYLEEF", "MEGANIUM", "CYNDAQUIL", "QUILAVA", "TYPHLOSION",
           "TOTODILE", "CROCONAW", "FERALIGATR", "MEWTWO", "LAPRAS"]
ITEMS = ["ITEM_MIRACLE_SEED", "ITEM_CHARCOAL", "ITEM_MYSTIC_WATER", "ITEM_OLD_SEA_MAP", "ITEM_POTION"]
C = resolve(*["SPECIES_" + s for s in SPECIES], "VAR_STARTER_MON", "FLAG_HOENN_GOT_SEEKERS_JOURNAL", "FLAG_HOENN_STARTER_FAMILY_MET",
            "FLAG_HOENN_STARTER_FAMILY_GIFT", "FLAG_HOENN_MEWTWO_SENSED_MEW", "FLAG_HOENN_CHIKORITA_SCENE",
            "FLAG_HOENN_CYNDAQUIL_SCENE", "FLAG_HOENN_TOTODILE_SCENE", "FLAG_HOENN_HIDE_MEW_BLUR",
            "FLAG_HOENN_SEA_MAP_PIECE_1", "FLAG_HOENN_SEA_MAP_PIECE_2", "FLAG_HOENN_SEA_MAP_PIECE_3",
            "FLAG_CAUGHT_MEW", "FLAG_HAS_MATCH_CALL", "FLAG_HOENN_CAUGHT_MEWTWO", "FLAG_HOENN_MEWTWO_TRUSTS",
            "FLAG_HOENN_JOURNAL_PAGE_1", "FLAG_HOENN_JOURNAL_PAGE_6", "FLAG_HOENN_BM_PHONE", "FLAG_HOENN_CALL_MEW",
            "FLAG_SYS_USE_FLASH", "FLAG_HOENN_ARMOR_BROKEN", "VAR_HOENN_HINT_TOGGLE", "VAR_REPEL_STEP_COUNT")
C.update(item_ids(*ITEMS))

MET, GIFT = C["FLAG_HOENN_STARTER_FAMILY_MET"], C["FLAG_HOENN_STARTER_FAMILY_GIFT"]
FAIL = []
f = lambda n: f"{OUT}/{n}.ss"


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t.replace("\n", " "))


def set_lead(s_in, s_out, species, name):
    """The lead becomes this species with this nickname (substruct 0, checksum fixed)."""
    base, raw, sec, subs, pers, otid = mon.read_mon(E, s_in, 0)
    i0 = mon.OFF[0][pers % 24] * 12
    old = struct.unpack_from("<H", sec, i0)[0]
    struct.pack_into("<H", sec, i0, (old & ~0x7ff) | C["SPECIES_" + species])
    chk = sum((v & 0xffff) + (v >> 16) for v in struct.unpack("<12I", sec))
    key = pers ^ otid
    nick = [0xBB + ord(c) - 65 for c in name] + [0xFF] * (10 - len(name))
    cmds = [f"loadstate {s_in}", f"w16 {base + 28:x} {chk & 0xffff}"]
    cmds += [f"w8 {base + 8 + i:x} {b}" for i, b in enumerate(nick)]
    cmds += [f"w32 {base + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", sec))]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def base(hour):
    s = E.start_clock(E.menu("pt/base.ss", f("_0")), f("_1"))
    s = E.set_weekday(s, f("_2"), "TUE")
    s = E.set_hour(s, f("_3"), hour)
    return E.poke(s, f(f"base{hour}"), flags_on=[C["FLAG_SYS_USE_FLASH"]], flags_off=[C["FLAG_HAS_MATCH_CALL"]],
                  vars_={C["VAR_REPEL_STEP_COUNT"]: 250})


def at(s, mapname, x, y, tag):
    return E.go(s, *map_of(mapname), x, y, f(tag))


def play(s, path, tag, presses=26, wait=120):
    """Walk onto the trigger, then read the scene to its end."""
    s = E.walk(s, f(tag + "_w"), path)
    t = E.talk(s, f(tag), presses=presses, wait=wait, shots=f"{OUT}/{tag}", keys=["B"] * presses)
    show(tag, t)
    return f(tag), t


def has(t, words):
    return any(words in x.replace("\n", " ") for x in t)


FAMILIES = {  # map, hour, starter, where you come in, the way to the trigger, the scene's flag
    "meadow": dict(map="Route46_Meadow_hoenn", hour=12, starter=0, at=(11, 9), way="DD", scene="CHIKORITA", item="MIRACLE_SEED",
                   young="CHIKORITA", grown="BAYLEEF", parent=(11, 14, "UP"), kid=(12, 15, "UP"),
                   lines=("level with", "from leaf to tail", "makes room in the sun", "who’s taller")),
    "tower": dict(map="BurnedTower_B1F_hns", hour=22, starter=1, at=(19, 12), way="L", scene="CYNDAQUIL", item="CHARCOAL",
                  young="CYNDAQUIL", grown="TYPHLOSION", parent=(17, 15, "UP"), kid=(19, 15, "LEFT"),
                  lines=("burn a little brighter", "whole cellar is lit", "shifts over", "puffs a tiny flame")),
    "lake": dict(map="LakeOfRage_hns", hour=12, starter=2, at=(28, 41), way="U", scene="TOTODILE", item="MYSTIC_WATER",
                 young="TOTODILE", grown="CROCONAW", parent=None, kid=(28, 39, "UP"),
                 lines=("nose to tail", "as wide as they go", "sprays", "clamped onto")),
}


def family(which):
    F = FAMILIES[which]
    s0 = base(F["hour"])
    s0 = E.poke(s0, f("fam0"), vars_={C["VAR_STARTER_MON"]: F["starter"]})
    scene = C[f"FLAG_HOENN_{F['scene']}_SCENE"]
    item = C["ITEM_" + F["item"]]
    # 1. The first sighting with LAPRAS behind you: today's scene, no meeting.
    s, t = play(at(s0, F["map"], *F["at"], which + "_in"), F["way"], which + "_plain", presses=14)
    check("first sighting without your partner: seen, not met", E.getflag(s, scene) and not E.getflag(s, MET) and not has(t, "noticed"))
    # 2. A later visit with the grown one.
    s = set_lead(s, f("g0"), F["grown"], "SPROUT")
    s, t = play(at(s, F["map"], *F["at"], which + "_in2"), F["way"], which + "_grown", presses=20)
    check("later visit, evolved: met, right line, gift", E.getflag(s, MET) and E.getflag(s, GIFT) and has(t, F["lines"][1])
          and has(t, "all grown up") and E.has_item(s, item))
    grown = s
    # 3. Talking to them with your partner behind you.
    for who, line in (("parent", F["lines"][2]), ("kid", F["lines"][3])):
        if F[who] is None:
            continue
        x, y, face = F[who]
        # Walk the last tile, so your partner is out of its ball.
        w = E.walk(at(grown, F["map"], x + (face == "LEFT"), y + (face == "UP"), f"{which}_{who}_in"), f(f"{which}_{who}_w"), face[0])
        t = E.talk(w, f(f"{which}_{who}"), face=face, presses=4, shots=f"{OUT}/{which}_{who}")
        show(f"{which} {who}", t)
        check(f"{who}'s line with your partner", has(t, line))
    # 4. Never twice.
    s, t = play(at(grown, F["map"], *F["at"], which + "_in4"), F["way"], which + "_again", presses=3)
    check("no second meeting", not has(t, "noticed"))
    # 5. First sighting and meeting in one go, with the young one and a full BAG.
    s = set_lead(s0, f("y0"), F["young"], "SPROUT")
    s = at(s, F["map"], *F["at"], which + "_in5")
    s = fill_items(s, f("full"))
    s, t = play(s, F["way"], which + "_young", presses=30)
    check("first visit, first stage: scene then meeting", E.getflag(s, scene) and E.getflag(s, MET) and has(t, "noticed") and has(t, F["lines"][0]))
    check("full BAG: the gift waits", not E.getflag(s, GIFT))
    # FERALIGATR is out in the water: ask the TOTODILE on the shore
    x, y, face = F["parent"] or F["kid"]
    s = unfill_items(s, f("unfull"))
    s = at(s, F["map"], x, y, which + "_later")
    t = E.talk(s, f(which + "_later2"), face=face, presses=9, shots=f"{OUT}/{which}_later")
    show(which + " gift later", t)
    check("the gift is handed over later", E.getflag(f(which + "_later2"), GIFT) and E.has_item(f(which + "_later2"), item))


FILLED = []


def fill_items(s_in, s_out):
    """Every empty BAG slot gets one POTION, so nothing new fits."""
    FILLED.clear()
    sb2 = E.read_words(s_in, E.s("gSaveBlock2Ptr"), 1)[0]
    key = E.read_words(s_in, sb2 + pt.SB2_ENCRYPTION_KEY, 1)[0] & 0xFFFF
    cmds = [f"loadstate {s_in}"]
    for pocket in range(6):
        slots, cap = E.read_words(s_in, E.s("gBagPockets") + 8 * pocket, 2)
        for k, w in enumerate(E.read_words(s_in, slots, cap & 0x3FF) if slots else []):
            if w & 0xFFFF == 0:
                FILLED.append(slots + 4 * k)
                cmds.append(f"w32 {slots + 4 * k:x} {C['ITEM_POTION'] | (1 ^ key) << 16}")
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def unfill_items(s_in, s_out):
    E.run([f"loadstate {s_in}"] + [f"w32 {a:x} 0" for a in FILLED] + [f"savestate {s_out}"])
    return s_out


BLURS = [  # map, from, way to where MEWTWO senses it, way on to the ring
    ("Route1_hns", (17, 7), "D", "D"),
    ("Route22_hns", (22, 17), "R", "RR"),
    ("Route101", (1, 4), "R", "RRR"),
]


def mew():
    s = base(6)
    plain = s
    m, xy, way, on = BLURS[0]
    w = E.walk(at(s, m, *xy, "mew_none"), f("mew_none2"), way + on)
    check("no blur without MEWTWO", E.getflag(w, C["FLAG_HOENN_HIDE_MEW_BLUR"]) and not E.getflag(w, C["FLAG_HOENN_SEA_MAP_PIECE_1"]))
    s = set_lead(s, f("mew0"), "MEWTWO", "MEWTWO")
    noon = E.set_hour(s, f("mew_noon"), 12)
    w = E.walk(at(noon, m, *xy, "mew_noon1"), f("mew_noon2"), way + on)
    check("no blur by day", E.getflag(w, C["FLAG_HOENN_HIDE_MEW_BLUR"]))
    for i, (m, xy, way, on) in enumerate(BLURS):
        s, t = play(at(s, m, *xy, f"mew{i}_in"), way, f"mew{i}_sense", presses=4)
        check(f"{m}: MEWTWO senses it", not E.getflag(s, C["FLAG_HOENN_HIDE_MEW_BLUR"])
              and has(t, "tall grass" if i == 0 else "stopped again"))
        s, t = play(s, on, f"mew{i}_blur", presses=16)
        check(f"{m}: the piece, and what MEWTWO does", E.getflag(s, C[f"FLAG_HOENN_SEA_MAP_PIECE_{i + 1}"])
              and has(t, ("long time", "one step after it", "wants to go")[i]))
    check("the OLD SEA MAP", E.has_item(s, C["ITEM_OLD_SEA_MAP"]))
    m, xy, way, on = BLURS[0]
    w = E.walk(at(s, m, *xy, "mew_done"), f("mew_done2"), way + on)
    check("nothing once it's found", E.getflag(w, C["FLAG_HOENN_HIDE_MEW_BLUR"]))
    # The FOLLOWER option off: MEWTWO leads the party, in its ball.
    s = set_lead(plain, f("ball0"), "MEWTWO", "MEWTWO")
    s = followers_off(s, f("ball1"))
    s, t = play(at(s, m, *xy, "ball_in"), way, "ball_sense", presses=4)
    check("FOLLOWER off: its ball shakes (the box is up before the reader starts: see the picture)", not E.getflag(s, C["FLAG_HOENN_HIDE_MEW_BLUR"]))
    s, t = play(s, on, "ball_blur", presses=10)
    check("FOLLOWER off: the piece, nothing about MEWTWO", E.getflag(s, C["FLAG_HOENN_SEA_MAP_PIECE_1"]) and not has(t, "MEWTWO"))


def followers_off(s_in, s_out):
    """HnS's FOLLOWER option (followerEnable 1 = off, sic): its bit, from the compiler."""
    src = ('#include "global.h"\nconst struct ChallengeSettings cs = {.followerEnable = 1};\n'
           'const int off = offsetof(struct SaveBlock3, challengeSettings);\n')
    path = os.path.join(pt.ROOT, "build", "_follower_opt.c")
    open(path, "w").write(src)
    subprocess.run(["arm-none-eabi-gcc", "-mthumb", "-mcpu=arm7tdmi", "-mabi=apcs-gnu", "-std=gnu17", "-c", "-iquote", "include",
                    "-DMODERN=1", "-DTESTING=0", "-DPOKEMON_HNS", "-o", path + ".o", path], cwd=pt.ROOT, check=True)
    subprocess.run(["arm-none-eabi-objcopy", "-O", "binary", "-j", ".rodata", path + ".o", path + ".bin"], check=True)
    raw = open(path + ".bin", "rb").read()
    for ext in ("", ".o", ".bin"):
        os.unlink(path + ext)
    off = int.from_bytes(raw[-4:], "little")
    k = next(i for i, b in enumerate(raw[:-4]) if b)
    a = E.ptrs(s_in)[1] + off + k
    old = E.read_words(s_in, a & ~3, 1)[0] >> 8 * (a & 3) & 0xFF
    E.run([f"loadstate {s_in}", f"w8 {a:x} {old | raw[k]}", "wait 2", f"savestate {s_out}"])
    return s_out


def words():
    s = base(12)
    PIECES = [C[f"FLAG_HOENN_SEA_MAP_PIECE_{i}"] for i in (1, 2, 3)]
    # MR. FUJI, once MEWTWO chose you.
    w = E.poke(s, f("fuji0"), flags_on=[C[k] for k in ("FLAG_HOENN_CAUGHT_MEWTWO", "FLAG_HOENN_MEWTWO_TRUSTS",
               "FLAG_HOENN_ARMOR_BROKEN", "FLAG_HOENN_JOURNAL_PAGE_1", "FLAG_HOENN_JOURNAL_PAGE_6")])
    for tag, on, want in (("fuji", [], True), ("fuji_whole", PIECES, False)):
        x = at(E.poke(w, f(tag + "1"), flags_on=on), "LavenderTown_SoulHouse_hns", 11, 12, tag + "_in")
        t = E.talk(x, f(tag), face="UP", presses=12, shots=f"{OUT}/{tag}")
        show(tag, t)
        check(f"FUJI's hint {'given' if want else 'no longer given'}", has(t, "some peace") and has(t, "first light") == want)
    # MAY's call, with and without MEWTWO's help. Every other event call is marked done.
    others = sorted({k for h in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                     for k in re.findall(r"define (FLAG_HOENN_CALL_\w+)", open(h).read())} - {"FLAG_HOENN_CALL_MEW"})
    done = [v for v in resolve(*others).values() if v]
    for tag, on in (("call_old", []), ("call_new", [C["FLAG_HOENN_MEWTWO_SENSED_MEW"]])):
        x = E.poke(s, f(tag + "0"), flags_on=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_HOENN_BM_PHONE"]] + done + PIECES + on)
        x = at(x, "CeruleanCity_hns", 20, 20, tag + "1")
        t = []
        for _ in range(3):
            t += E.walk_read(x, f(tag), "RL" * 40, shots=f"{OUT}/{tag}", after=12)
            x = f(tag)
            if has(t, "MAY"):
                break
        show(tag, t)
        check(f"MAY's call ({tag})", has(t, "sea chart") and has(t, "Yours, right?") == bool(on))
    # MOM's and the aide's extra lines: turn the shared toggle through their lines.
    s = set_lead(E.poke(s, f("hint0"), flags_on=[C["FLAG_HOENN_GOT_SEEKERS_JOURNAL"]], vars_={C["VAR_STARTER_MON"]: 0}), f("hint1"), "BAYLEEF", "SPROUT")
    for tag, m, xy, face, want in (("mom", "NewBarkTown_PlayersHouse_1F_hns", (2, 3), "UP", "like SPROUT's"),
                                   ("aide", "NewBarkTown_Lab_hns", (9, 10), "UP", "your partner's")):
        x, found = at(s, m, *xy, tag + "_in"), False
        for n in range(8):
            y = E.poke(x, f(f"{tag}_{n}a"), vars_={C["VAR_HOENN_HINT_TOGGLE"]: n << 1 | 1})
            if tag == "aide":  # she wanders
                t = pt.talk_to(E, y, m, "HintNpc28", f(f"{tag}_{n}"), presses=4, shots=f"{OUT}/{tag}_{n}")
            else:
                t = E.talk(y, f(f"{tag}_{n}"), face=face, presses=4, shots=f"{OUT}/{tag}_{n}")
            if has(t, want.replace("'", "’")):
                show(tag, t); found = True
                break
            print("     ", tag, n, [q[:60] for q in t])
        check(f"{tag}'s line", found)


if __name__ == "__main__":
    for part in sys.argv[1:] or ["meadow", "tower", "lake", "mew", "words"]:
        print(f"#### {part}")
        family(part) if part in FAMILIES else globals()[part]()
    print("FAILED: " + "; ".join(FAIL) if FAIL else "ALL OK")
