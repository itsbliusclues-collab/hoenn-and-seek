"""2.3 H69: the stolen ORBS (src/hoenn_stories_orbs.c, data/scripts/hoenn_stories_orbs.inc).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_orbs_run.py [pyre|red|vents|blue|between|sea|after|legacy|all]
pyre     the old man -> MAXIE and ARCHIE come over -> HUNT; no ORBS in the BAG
red      TABITHA -> the dig's door on 3F -> BLAZE -> he runs -> the RED ORB -> TABITHA after
vents    standing on a vent: the steam pushes you back south
blue     the crew -> the buoy, DIVE, the sea-floor door, up into the hall -> RIPTIDE -> the ORB
between  one ORB, then both: the leaders leave, SEAFOAM
sea      ROUTE 19's rain, ROUTE 20's sun, the double, the thanks -> DONE
after    BLAZE's camp, RIPTIDE's hideout, the leaders back, the fog-day gate
lose     knocked out at SEAFOAM: they're still there; one Pokémon: sent away; from the right
save     saved in the middle, and read back by a fresh emulator
full     a full BAG at both stands and at SEAFOAM: nothing is lost, and it comes later
calls    MAY's call once the ORBS are gone, BRENDAN's when they're safe
gate     the titans' weather needs the story's end, whatever is in the BAG
doors    every new map on foot (or swimming) from its entrance to its end, and the currents back
legacy   had the ORBS already: copies, no items; caught: the other lines and the REPLICA ORB
Screenshots go in ./orbs/. Sections can run side by side, each in its own copy of
~/emu (harness, pt.gba, pt.elf, pt/birch1.ss): they share state files otherwise."""
import json, os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import pt
from pt import Emu, ROOT, map_of, resolve
from hoenn_items import item_ids

OUT = "orbs"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
F = ["LEGACY", "RED_BACK", "BLUE_BACK", "TOLD_TABITHA", "TOLD_CREW", "BLAZE_GONE", "RIPTIDE_GONE", "REWARDED"]
C = resolve(*[f"FLAG_HOENN_ORBS_{f}" for f in F], "VAR_HOENN_ORBS_STATE", "FLAG_HOENN_TEAMS_DOUBLE_WON",
            "FLAG_HOENN_GOT_ORBS", "FLAG_HOENN_CAUGHT_KYOGRE", "FLAG_HOENN_CAUGHT_GROUDON", "FLAG_HOENN_MAGMA_DONE",
            "FLAG_HOENN_AQUA_DONE", "FLAG_HOENN_HIDE_SUMMIT_LEADERS", "VAR_MT_PYRE_STATE",
            "FLAG_HOENN_BM_PHONE", "FLAG_HAS_MATCH_CALL", "FLAG_HOENN_CALL_ORBS_STOLEN", "FLAG_HOENN_CALL_ORBS_SAFE",
            "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT", "FLAG_HIDE_MT_PYRE_SUMMIT_ARCHIE",
            "FLAG_HIDE_MT_PYRE_SUMMIT_MAXIE", "FLAG_HIDE_MT_PYRE_SUMMIT_TEAM_AQUA")
C.update(item_ids("ITEM_RED_ORB", "ITEM_BLUE_ORB", "ITEM_STAR_PIECE", "ITEM_REPEL"))
V = C["VAR_HOENN_ORBS_STATE"]
FAIL = []


def fl(n): return C["FLAG_HOENN_ORBS_" + n]


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what, flush=True)
    if not ok:
        FAIL.append(what)


def idle(state):
    a = E.s("sGlobalScriptContextStatus")
    w = E.read_words(state, a & ~3, 1)[0]
    sh = (a & 3) * 8
    return ((w >> sh) & 0xFF, (w >> (sh + 8)) & 0xFF) == (2, 0)


def now(state):
    """The box that's up already: E.talk only reports what comes after it."""
    return E.parse_text(E.read_words(state, E.s("gStringVar4"), 128) + [0xFFFFFFFF] * 128)[0]


def finish(state, shots=None, rounds=12):
    """Read with B until the script is over; every text on the way."""
    texts = [now(state)]
    for i in range(rounds):
        texts += E.talk(state, state, keys=["B"] * 6, wait=110, shots=shots and f"{shots}_{i}")
        if idle(state):
            break
    return texts


def at(state, mapname, x, y, name):
    g, n = map_of(mapname)
    return E.go(state, g, n, x, y, f"{OUT}/{name}.ss")


def poke(s, name, **kw):
    return E.poke(s, f"{OUT}/{name}.ss", **kw)


def base(state=0, on=(), hour=12):
    s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.poke(s, f"{OUT}/_2.ss",
               flags_on=[C["FLAG_DISABLE_TRAINERS"], C["FLAG_HOENN_TEAMS_DOUBLE_WON"], C["FLAG_HOENN_MAGMA_DONE"],
                         C["FLAG_HOENN_AQUA_DONE"], C["FLAG_HIDE_MT_PYRE_SUMMIT_ARCHIE"],
                         C["FLAG_HIDE_MT_PYRE_SUMMIT_MAXIE"], C["FLAG_HIDE_MT_PYRE_SUMMIT_TEAM_AQUA"], *on],
               flags_off=[0x1F3, C["FLAG_HOENN_HIDE_SUMMIT_LEADERS"]],
               vars_={C["VAR_REPEL_STEP_COUNT"]: 250, C["VAR_MT_PYRE_STATE"]: 3, V: state})
    s = E.set_weekday(s, f"{OUT}/_3w.ss", "WED")
    return E.set_hour(s, f"{OUT}/_3.ss", hour)


def talk_at(s, mapname, x, y, face, tag, presses=4):
    g = at(s, mapname, x, y, tag + "g")
    t = E.talk(g, f"{OUT}/{tag}.ss", face=face, presses=presses, shots=f"{OUT}/{tag}")
    t += finish(f"{OUT}/{tag}.ss", shots=f"{OUT}/{tag}x")
    print(f"== {tag}")
    for x in t:
        print("    ", x[:160])
    return f"{OUT}/{tag}.ss", t


def has(t, w): return any(w in x for x in t)


def battle(s, mapname, x, y, face, tag, pre=8, moves=()):
    """Talk, win, and read what comes after."""
    g = at(s, mapname, x, y, tag + "g")
    out = f"{OUT}/{tag}.ss"
    t = E.talk(g, out, face=face, presses=pre, shots=f"{OUT}/{tag}")
    for k in range(20):
        if E.where(out)[3]:
            break
        t += E.talk(out, out, keys=["B"], shots=f"{OUT}/{tag}w{k}")
    check(f"{tag}: the battle starts", E.where(out)[3])
    for k in range(140):
        E.unstick_party(out)
        bt, still = E.fight(out, out, rounds=1, hp=1, guard=True, every=1, moves=moves)
        t += bt
        if not still or has(bt, "defeated"):
            break
    for k in range(12):
        t += E.talk(out, out, keys=["B"] * 4, wait=110, shots=f"{OUT}/{tag}e{k}")
        if not E.where(out)[3] and idle(out):
            break
    print(f"== {tag}")
    for x in t:
        print("    ", x[:160])
    check(f"{tag}: over", idle(out) and not E.where(out)[3])
    return out, t


def shot(st, name, cmds=(), frames=30):
    E.run([f"loadstate {st}"] + list(cmds) + [f"wait {frames}", f"shot {OUT}/{name}.png"])


def pyre():
    st, t = talk_at(base(), "MtPyre_Summit", 22, 6, "UP", "pyre")
    check("the stands are empty, and the hunt starts", E.getvar(st, V) == 1 and has(t, "stands"))
    check("MAXIE and ARCHIE's scene", has(t, "burned ours") and has(t, "RED ORB"))
    check("no ORBS yet", not E.has_item(st, C["ITEM_RED_ORB"]) and not E.has_item(st, C["ITEM_BLUE_ORB"]))
    st, t = talk_at(st, "MtPyre_Summit", 22, 6, "UP", "pyre2")
    check("the old man again", has(t, "so bare"))
    st, t = talk_at(st, "MtPyre_Summit", 23, 8, "LEFT", "pyre3")
    check("MAXIE again: where to start", has(t, "JAGGED PASS"))
    # the festival or the tour has them away
    s = poke(base(), "pa", flags_on=[C["FLAG_HOENN_HIDE_SUMMIT_LEADERS"]])
    st, t = talk_at(s, "MtPyre_Summit", 22, 6, "UP", "pyreaway")
    check("leaders away: it doesn't start", E.getvar(st, V) == 0)


def red():
    s = base(1)
    st, t = talk_at(s, "MagmaHideout_1F", 10, 32, "UP", "tab")
    check("TABITHA tells you", E.getflag(st, fl("TOLD_TABITHA")) and has(t, "unsealed"))
    g = at(st, "MagmaHideout_3F_1R", 5, 11, "door")
    shot(g, "door")
    st = E.steps(g, f"{OUT}/door1.ss", ["UP", "UP", "UP"], gap=40)
    E.run([f"loadstate {OUT}/door1.ss", "wait 120", f"savestate {OUT}/door1.ss", f"shot {OUT}/dig_in.png"])
    check("the door leads to the dig", E.where(f"{OUT}/door1.ss")[0] == "MagmaHideout_Dig_hoenn")
    shot(at(s, "MagmaHideout_Dig_hoenn", 16, 10, "digtop"), "dig_top")
    st, t = battle(s, "MagmaHideout_Dig_hoenn", 16, 10, "UP", "blaze")
    check("BLAZE's scene", has(t, "heart") and has(t, "half of the plan") and E.getflag(st, fl("BLAZE_GONE")))
    st, t = talk_at(st, "MagmaHideout_Dig_hoenn", 16, 8, "UP", "redorb")
    check("the RED ORB is in the BAG", E.has_item(st, C["ITEM_RED_ORB"]) and E.getflag(st, fl("RED_BACK")))
    st, t = talk_at(st, "MagmaHideout_1F", 10, 32, "UP", "tab2")
    check("TABITHA laughs again", has(t, "Hehehe"))


def vents():
    s = base(1)
    g = at(s, "MagmaHideout_Dig_hoenn", 9, 32, "v0")
    cmds = [f"loadstate {g}", "wait 60"]
    for i in range(8):
        cmds += [f"shot {OUT}/vent{i}.png", "wait 30"]
    E.run(cmds)
    g = at(s, "MagmaHideout_Dig_hoenn", 9, 31, "v1")
    t = []
    for i in range(6):  # wait for the next blast
        E.run([f"loadstate {g}", "wait 60", f"shot {OUT}/push{i}.png", f"savestate {OUT}/v2.ss"])
        g = f"{OUT}/v2.ss"
        if not idle(g):
            break
    E.run([f"loadstate {g}", "wait 60", f"savestate {g}"])
    t = [now(g)]
    finish(g)
    print("    ", t, E.where(g))
    check("the steam pushes you back", has(t, "blast of steam") and tuple(E.where(g)[1:3]) == (9, 32))


def blue():
    s = base(1)
    st, t = talk_at(s, "Route124", 60, 39, "UP", "crew")
    check("the crew leaves a buoy", E.getflag(st, fl("TOLD_CREW")) and has(t, "ROUTE 129"))
    g = at(st, "Route129", 16, 16, "buoy")
    shot(g, "buoy")
    for tag, m, x, y in (("sfdoor", "Underwater_Route129", 26, 5), ("cave", "Underwater_SunkenShrine_hoenn", 6, 7),
                         ("hall", "SunkenShrine_Hall_hoenn", 10, 12), ("currents", "SunkenShrine_Currents_hoenn", 12, 15),
                         ("orbroom", "SunkenShrine_Orb_hoenn", 11, 15)):
        shot(at(st, m, x, y, tag), tag)
    g = at(st, "Underwater_Route129", 26, 5, "sf2")
    E.run([f"loadstate {g}", "wait 30", "press UP 16", "wait 30", "press UP 16", "wait 200", f"savestate {OUT}/sf3.ss"])
    check("the sea-floor door", E.where(f"{OUT}/sf3.ss")[0] == "Underwater_SunkenShrine_hoenn")
    E.run([f"loadstate {OUT}/sf3.ss", "wait 30", "press UP 16", "wait 30", "press B 4", "wait 90", "press A 4", "wait 60",
           "press A 4", "wait 400", f"shot {OUT}/up.png", f"savestate {OUT}/sf4.ss"])
    check("up into the hall", E.where(f"{OUT}/sf4.ss")[0] == "SunkenShrine_Hall_hoenn")
    st, t = battle(st, "SunkenShrine_Orb_hoenn", 11, 13, "UP", "riptide")
    check("RIPTIDE's scene", has(t, "It knows it’s home"))
    check("RIPTIDE dives away", E.getflag(st, fl("RIPTIDE_GONE")))
    st, t = talk_at(st, "SunkenShrine_Orb_hoenn", 11, 11, "UP", "blueorb")
    check("the BLUE ORB is in the BAG", E.has_item(st, C["ITEM_BLUE_ORB"]) and E.getflag(st, fl("BLUE_BACK")))
    st, t = talk_at(st, "Route124", 60, 39, "UP", "crew2")
    check("the crew after", has(t, "came back up"))


def between():
    s = base(1, on=[fl("RED_BACK")])
    st, t = talk_at(s, "MtPyre_Summit", 23, 8, "LEFT", "one")
    check("one ORB: the other half", has(t, "Now the blue one"))
    s = poke(s, "b2", flags_on=[fl("BLUE_BACK")])
    st, t = talk_at(s, "MtPyre_Summit", 23, 8, "LEFT", "both")
    check("both: they leave for SEAFOAM", E.getvar(st, V) == 2 and has(t, "right behind you")
          and E.getflag(st, C["FLAG_HOENN_HIDE_SUMMIT_LEADERS"]))
    st, t = talk_at(st, "MtPyre_Summit", 22, 6, "UP", "gone")
    check("the old man: they ran", has(t, "SEAFOAM"))


def sea(legacy=False):
    on = [fl("RED_BACK"), fl("BLUE_BACK")]
    if legacy:
        on += [fl("LEGACY"), C["FLAG_HOENN_CAUGHT_KYOGRE"], C["FLAG_HOENN_CAUGHT_GROUDON"], C["FLAG_HOENN_GOT_ORBS"]]
    tag = "L" if legacy else ""
    s = base(2, on=on)
    g = at(s, "Route19_hns", 20, 30, tag + "r19")
    shot(g, tag + "r19", frames=120)
    t = finish(g)
    check("ROUTE 19's split sky", has(t, "Rain hammers") and E.getvar(g, V) == 3)
    g = at(poke(s, "s20", vars_={V: 2}), "Route20_hns", 30, 9, tag + "r20")
    shot(g, tag + "r20", frames=120)
    t = finish(g)
    check("ROUTE 20's split sky", has(t, "sun is burning") and E.getvar(g, V) == 3)
    st, t = battle(poke(s, "s3", vars_={V: 3}), "Route20_hns", 32, 11, "LEFT", tag + "seafoam", pre=8, moves=(129,) * 4)  # SWIFT: both foes
    check("the thieves argue, the leaders come", has(t, "It hears me") and has(t, "enough, BLAZE"))
    check("the right last lines", has(t, "traveling with" if legacy else "It never looked at me"))
    check("DONE, with STAR PIECES", E.getvar(st, V) == 6 and E.has_item(st, C["ITEM_STAR_PIECE"])
          and E.getflag(st, C["FLAG_HOENN_GOT_ORBS"]) and E.getflag(st, fl("REWARDED")))
    if legacy:
        check("the REPLICA ORB", has(t, "BLAZE’s copy"))
    shot(st, tag + "sea_after", frames=60)


def after():
    s = base(6, on=[C["FLAG_HOENN_GOT_ORBS"], fl("REWARDED")])
    st, t = talk_at(s, "MtChimney", 10, 14, "UP", "camp")
    check("BLAZE counts vents", has(t, "thirty-one"))
    st, t = talk_at(s, "AquaHideout_1F", 15, 10, "UP", "hideout")
    check("RIPTIDE's shell", has(t, "shell"))
    st, t = talk_at(s, "MtPyre_Summit", 23, 8, "LEFT", "back", presses=2)
    check("the leaders are back", has(t, "MAXIE") or has(t, "ARCHIE"))
    s = poke(base(6, on=[C["FLAG_HOENN_GOT_ORBS"]]), "rw")
    st, t = talk_at(s, "MtPyre_Summit", 23, 8, "LEFT", "reward", presses=3)
    check("a reward that didn't fit comes later", E.has_item(st, C["ITEM_STAR_PIECE"]) and E.getflag(st, fl("REWARDED")))


def legacy():
    st, t = talk_at(base(0, on=[C["FLAG_HOENN_GOT_ORBS"]]), "MtPyre_Summit", 22, 6, "UP", "Lpyre")
    check("old save: they found empty stands", has(t, "not pleased") and has(t, "copies") and E.getflag(st, fl("LEGACY")))
    s = base(1, on=[fl("LEGACY"), C["FLAG_HOENN_GOT_ORBS"], fl("BLAZE_GONE"), fl("RIPTIDE_GONE")])
    st, t = talk_at(s, "MagmaHideout_Dig_hoenn", 16, 8, "UP", "Lred")
    check("a red copy, no item", has(t, "copy") and not E.has_item(st, C["ITEM_RED_ORB"]) and E.getflag(st, fl("RED_BACK")))
    st, t = talk_at(s, "SunkenShrine_Orb_hoenn", 11, 11, "UP", "Lblue")
    check("a blue copy, no item", has(t, "copy") and not E.has_item(st, C["ITEM_BLUE_ORB"]) and E.getflag(st, fl("BLUE_BACK")))
    sea(legacy=True)


def party_hp(state, name, hps):
    """Set the party's HP (0: fainted). None leaves one alone."""
    p, out = E.s("gPlayerParty"), f"{OUT}/{name}.ss"
    E.run([f"loadstate {state}"] + [f"w16 {p + 100 * i + 86:x} {h}" for i, h in enumerate(hps) if h is not None]
          + ["wait 2", f"savestate {out}"])
    return out


def lose():
    s = base(3, on=[fl("RED_BACK"), fl("BLUE_BACK")])
    st, t = talk_at(party_hp(s, "l1", [None] + [0] * 5), "Route20_hns", 32, 11, "LEFT", "onemon", presses=8)
    check("one Pokémon: sent away", has(t, "One POK") and not E.where(st)[3] and E.getvar(st, V) == 3)
    g = at(party_hp(s, "l2", [1, 1, 0, 0, 0, 0]), "Route20_hns", 29, 11, "loseg")
    out = f"{OUT}/lose.ss"
    E.talk(g, out, face="RIGHT", presses=8, shots=f"{OUT}/lose")
    for k in range(20):
        if E.where(out)[3]:
            break
        E.talk(out, out, keys=["B"])
    check("from the left: the battle", E.where(out)[3])
    for k in range(40):
        E.run([f"loadstate {out}", "mash A 6 40", f"savestate {out}"])
        if not E.where(out)[3]:
            break
    finish(out)
    print("     after the knockout:", E.where(out), "state", E.getvar(out, V))
    check("knocked out: somewhere else, the story waits", E.where(out)[0] != "Route20_hns" and E.getvar(out, V) == 3)
    g = at(out, "Route20_hns", 30, 9, "lose2")
    shot(g, "lose2")


def save():
    s = base(1, on=[fl("RED_BACK"), fl("TOLD_CREW"), fl("RIPTIDE_GONE")])
    g = at(s, "SunkenShrine_Orb_hoenn", 11, 11, "sv0")
    out, p = f"{OUT}/sv1.ss", f"{OUT}/orbs.sav"
    if os.path.exists(p):
        os.remove(p)
    E.run([f"load {p}", f"loadstate {g}", "press B 4", "wait 30", "press START 4", "wait 40", f"shot {OUT}/menu.png"]
          + ["press DOWN 4", "wait 10"] * 3 + ["press A 4", "wait 60", "mash A 10 40", "wait 300"])
    E.run([f"load {p}", "wait 300", "mash START 6 40", "mash A 3 60", "wait 400", "press B 4", "wait 60",
           f"savestate {out}", f"shot {OUT}/reload.png"])
    check("saved in the shrine: back in the shrine", E.where(out)[0] == "SunkenShrine_Orb_hoenn"
          and E.getvar(out, V) == 1 and E.getflag(out, fl("RED_BACK")) and E.getflag(out, fl("RIPTIDE_GONE")))
    t = E.talk(out, out, face="UP", presses=4, shots=f"{OUT}/svorb") + finish(out)
    check("the BLUE ORB after a reload", E.has_item(out, C["ITEM_BLUE_ORB"]))


def calls():
    ev = resolve(*sorted(set(re.findall(r"FLAG_HOENN_CALL_\w+", " ".join(
        open(os.path.join(ROOT, "include/constants", f)).read()
        for f in os.listdir(os.path.join(ROOT, "include/constants")) if f.startswith("hoenn"))))))
    done = [v for k, v in ev.items() if v and not k.endswith(("ORBS_STOLEN", "ORBS_SAFE"))]
    for state, word, flag, tag in ((1, "MT. PYRE", "FLAG_HOENN_CALL_ORBS_STOLEN", "stolen"),
                                   (6, "SEAFOAM", "FLAG_HOENN_CALL_ORBS_SAFE", "safe")):
        s = poke(base(state, on=[C["FLAG_HOENN_BM_PHONE"], *done]), tag + "p",
                 flags_on=[C["FLAG_HAS_MATCH_CALL"]])  # base() keeps the phone off
        g = at(s, "LittlerootTown", 10, 10, tag + "g")
        out, t = f"{OUT}/{tag}.ss", []
        for _ in range(5):
            t += E.walk_read(g, out, "LLLRRR" * 14, shots=f"{OUT}/{tag}", after=8)
            g = out
            if E.getflag(out, C[flag]):
                break
        for x in t:
            print("    ", x[:220])
        check(f"the call: {tag}", E.getflag(out, C[flag]))


def gate():
    s = base(1, on=[fl("LEGACY")])
    s = E.give_item(E.give_item(s, f"{OUT}/g1.ss", C["ITEM_RED_ORB"]), f"{OUT}/g2.ss", C["ITEM_BLUE_ORB"])
    seen = {}
    for tag, kw in (("hunt", {}), ("done", dict(flags_on=[C["FLAG_HOENN_GOT_ORBS"]], vars_={V: 6}))):
        p = poke(s, "g" + tag, **kw)
        seen[tag] = []
        for stage in range(7):
            q = E.set_weather_stage(p, f"{OUT}/gs.ss", stage)
            seen[tag].append(E.weather(at(q, "Route19_hns", 20, 30, "gw")))
    print("     ROUTE 19 by stage:", seen)
    check("the BLUE ORB's downpour only after the story", seen["hunt"] != seen["done"])


def currents_path(start, goal):
    """The sunken shrine's currents: the shortest swim, sliding along every current."""
    m = "SunkenShrine_Currents_hoenn"
    lay = next(x for x in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
               if x.get("name") == m + "_Layout")
    w = lay["width"]
    blocks = struct.unpack(f"<{w * lay['height']}H", open(os.path.join(ROOT, lay["blockdata_filepath"]), "rb").read())
    attrs = b"".join(open(os.path.join(ROOT, "data/tilesets", t, "metatile_attributes.bin"), "rb").read().ljust(n, b"\0")
                     for t, n in (("primary/general", 1024), ("secondary/pacifidlog", 0)))
    flow = {0x50: (1, 0), 0x51: (-1, 0), 0x52: (0, -1), 0x53: (0, 1)}  # MB_EASTWARD_CURRENT…
    walls = pt.grid(m)

    def free(x, y): return walls[y][x] == "." or walls[y][x] == "~" or (x, y) == goal

    def slide(x, y):
        for _ in range(99):
            d = flow.get(attrs[2 * (blocks[y * w + x] & 0x3FF)])
            if not d or not free(x + d[0], y + d[1]):
                break
            x, y = x + d[0], y + d[1]
        return x, y

    prev, q = {start: None}, [start]
    for c in q:
        for k, (dx, dy) in dict(U=(0, -1), D=(0, 1), L=(-1, 0), R=(1, 0)).items():
            if free(c[0] + dx, c[1] + dy):
                n = slide(c[0] + dx, c[1] + dy)
                if n not in prev:
                    prev[n] = (c, k)
                    q.append(n)
    path, c = [], goal
    while prev.get(c):
        c, k = prev[c]
        path.append((k, c))
    return path[::-1]


def drive(g, path, out):
    """Press each step until it lands where the plan says it does, currents and all."""
    keys = dict(U="UP", D="DOWN", L="LEFT", R="RIGHT")
    E.steps(g, out, [])
    for i, (k, frm) in enumerate(path):
        want = path[i + 1][1] if i + 1 < len(path) else None
        for _ in range(4):  # a press can be spent on turning, or on getting on and off the Pokémon
            E.run([f"loadstate {out}", f"press {keys[k]} 6", "wait 200", f"savestate {out}"])
            if E.where(out)[1:3] != frm:
                break
            # at the water's edge: talk to it, YES, and the Pokémon swims out one tile
            E.run([f"loadstate {out}", "press A 4", "wait 100", "press A 4", "wait 100", "press A 4", "wait 300",
                   f"savestate {out}"])
            finish(out)
            if E.where(out)[1:3] != frm:
                break
        if want and E.where(out)[1:3] != want:
            print("     off course at step", i, E.where(out), "wanted", want)
            return out
    return out


def doors():
    m = "SunkenShrine_Currents_hoenn"
    s = base(1, on=[fl("TOLD_CREW"), fl("RIPTIDE_GONE"), fl("BLAZE_GONE")])
    for tag, start, goal, to in (("in", (5, 19), (18, 2), "SunkenShrine_Orb_hoenn"),
                                 ("out", (18, 4), (5, 20), "SunkenShrine_Hall_hoenn")):
        p = currents_path(start, goal)
        print(f"     currents {tag}: {len(p)} presses,", "".join(k for k, _ in p))
        check(f"currents {tag}: there's a way", len(p) > 0)
        out = drive(at(s, m, *start, "cg" + tag), p, f"{OUT}/c{tag}.ss")
        if E.where(out)[1:3] == goal:  # the way out is a mat: step off it, south
            E.run([f"loadstate {out}", "press DOWN 16", "wait 120", f"savestate {out}"])
        E.run([f"loadstate {out}", "wait 120", f"savestate {out}", f"shot {OUT}/c{tag}.png"])
        check(f"currents {tag}: through the door", E.where(out)[0] == to)
    # The dig: around the guards, timing the vents, up to the drill.
    m, out = "MagmaHideout_Dig_hoenn", f"{OUT}/dw.ss"
    E.steps(at(s, m, 18, 42, "dg"), out, [])
    pushed = 0
    for _ in range(140):
        x, y = E.where(out)[1:3]
        if (x, y) == (16, 8):
            break
        k = pt.bfs_path(m, (x, y), (16, 8))[0]
        E.run([f"loadstate {out}", f"press {dict(U='UP', D='DOWN', L='LEFT', R='RIGHT')[k]} 6", "wait 20", f"savestate {out}"])
        if not idle(out):
            pushed += 1
            finish(out)
    print("     the dig: pushed back", pushed, "times")
    check("the dig, from the door to the drill", E.where(out)[1:3] == (16, 8))


def bag(state, name, full):
    """Fill the ITEMS pocket's empty slots with REPELS (a stack each), or take them out."""
    out = f"{OUT}/{name}.ss"
    sb2 = E.read_words(state, E.s("gSaveBlock2Ptr"), 1)[0]
    key = E.read_words(state, sb2 + pt.SB2_ENCRYPTION_KEY, 1)[0] & 0xFFFF
    slots, cap = E.read_words(state, E.s("gBagPockets"), 2)
    cmds = [f"loadstate {state}"]
    for k, w in enumerate(E.read_words(state, slots, cap & 0x3FF)):
        if full and w & 0xFFFF == 0:
            cmds.append(f"w32 {slots + 4 * k:x} {((999 ^ key) << 16) | C['ITEM_REPEL']}")
        elif not full and w & 0xFFFF == C["ITEM_REPEL"]:
            cmds.append(f"w32 {slots + 4 * k:x} {key << 16}")
    E.run(cmds + ["wait 2", f"savestate {out}"])
    return out


def full():
    s = bag(base(1, on=[fl("BLAZE_GONE"), fl("RIPTIDE_GONE")]), "f0", True)
    for m, y, orb, back in (("MagmaHideout_Dig_hoenn", 8, "ITEM_RED_ORB", "RED_BACK"),
                            ("SunkenShrine_Orb_hoenn", 11, "ITEM_BLUE_ORB", "BLUE_BACK")):
        x = 16 if back == "RED_BACK" else 11
        st, t = talk_at(s, m, x, y, "UP", "full" + back)
        check(f"{orb}: no room, it stays", has(t, "no room") and not E.getflag(st, fl(back)) and not E.has_item(st, C[orb]))
        st, t = talk_at(bag(st, "fe" + back, False), m, x, y, "UP", "room" + back)
        check(f"{orb}: with room", E.has_item(st, C[orb]) and E.getflag(st, fl(back)))
    s = bag(base(3, on=[fl("RED_BACK"), fl("BLUE_BACK")]), "f3", True)
    st, t = battle(s, "Route20_hns", 32, 11, "LEFT", "fullsea", moves=(129,) * 4)
    check("SEAFOAM: DONE, the STAR PIECES owed", E.getvar(st, V) == 6 and not E.has_item(st, C["ITEM_STAR_PIECE"])
          and not E.getflag(st, fl("REWARDED")))
    st, t = talk_at(bag(st, "f4", False), "MtPyre_Summit", 23, 8, "LEFT", "fullpyre", presses=3)
    check("MAXIE hands them over", E.has_item(st, C["ITEM_STAR_PIECE"]) and E.getflag(st, fl("REWARDED")))


ALL = dict(pyre=pyre, red=red, vents=vents, blue=blue, between=between, sea=sea, after=after, lose=lose, save=save, calls=calls, full=full, gate=gate, doors=doors, legacy=legacy)
if __name__ == "__main__":
    want = sys.argv[1:] or ["all"]
    for k, f in ALL.items():
        if k in want or "all" in want:
            print(f"---- {k}", flush=True)
            f()
    print("FAILED: " + "; ".join(FAIL) if FAIL else "all OK")
    sys.exit(bool(FAIL))
