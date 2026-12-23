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
legacy   had the ORBS already: copies, no items; caught: the other lines and the REPLICA ORB
Screenshots + log in ~/emu/orbs/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

OUT = "orbs"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
F = ["LEGACY", "RED_BACK", "BLUE_BACK", "TOLD_TABITHA", "TOLD_CREW", "BLAZE_GONE", "RIPTIDE_GONE", "REWARDED"]
C = resolve(*[f"FLAG_HOENN_ORBS_{f}" for f in F], "VAR_HOENN_ORBS_STATE", "FLAG_HOENN_TEAMS_DOUBLE_WON",
            "FLAG_HOENN_GOT_ORBS", "FLAG_HOENN_CAUGHT_KYOGRE", "FLAG_HOENN_CAUGHT_GROUDON", "FLAG_HOENN_MAGMA_DONE",
            "FLAG_HOENN_AQUA_DONE", "FLAG_HOENN_HIDE_SUMMIT_LEADERS", "VAR_MT_PYRE_STATE",
            "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT", "FLAG_HIDE_MT_PYRE_SUMMIT_ARCHIE",
            "FLAG_HIDE_MT_PYRE_SUMMIT_MAXIE", "FLAG_HIDE_MT_PYRE_SUMMIT_TEAM_AQUA")
C.update(item_ids("ITEM_RED_ORB", "ITEM_BLUE_ORB", "ITEM_STAR_PIECE"))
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


def finish(state, shots=None, rounds=12):
    """Read with B until the script is over; every text on the way."""
    texts = []
    for i in range(rounds):
        if idle(state):
            break
        texts += E.talk(state, state, keys=["B"] * 6, wait=110, shots=shots and f"{shots}_{i}")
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


def battle(s, mapname, x, y, face, tag, pre=8):
    """Talk, win, and read what comes after."""
    g = at(s, mapname, x, y, tag + "g")
    out = f"{OUT}/{tag}.ss"
    t = E.talk(g, out, face=face, presses=pre, shots=f"{OUT}/{tag}")
    for k in range(20):
        if E.where(out)[3]:
            break
        t += E.talk(out, out, keys=["B"], shots=f"{OUT}/{tag}w{k}")
    check(f"{tag}: the battle starts", E.where(out)[3])
    for k in range(60):
        E.unstick_party(out)
        bt, still = E.fight(out, out, rounds=1, hp=1, guard=True, every=1)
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
    for i in range(6):
        t += E.talk(g, f"{OUT}/v2.ss", keys=["SELECT"], wait=60, shots=f"{OUT}/push{i}")
        g = f"{OUT}/v2.ss"
        if has(t, "steam"):
            break
    finish(g)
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
    check("RIPTIDE's scene", has(t, "it knows it's home") or has(t, "It knows it's home"))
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
    st, t = battle(poke(s, "s3", vars_={V: 3}), "Route20_hns", 32, 11, "LEFT", tag + "seafoam", pre=8)
    check("the thieves argue, the leaders come", has(t, "It hears me") and has(t, "enough, BLAZE"))
    check("the right last lines", has(t, "traveling with" if legacy else "It never looked at me"))
    check("DONE, with STAR PIECES", E.getvar(st, V) == 6 and E.has_item(st, C["ITEM_STAR_PIECE"])
          and E.getflag(st, C["FLAG_HOENN_GOT_ORBS"]) and E.getflag(st, fl("REWARDED")))
    if legacy:
        check("the REPLICA ORB", has(t, "BLAZE's copy"))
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


ALL = dict(pyre=pyre, red=red, vents=vents, blue=blue, between=between, sea=sea, after=after, legacy=legacy)
if __name__ == "__main__":
    want = sys.argv[1:] or ["all"]
    for k, f in ALL.items():
        if k in want or "all" in want:
            print(f"---- {k}", flush=True)
            f()
    print("FAILED: " + "; ".join(FAIL) if FAIL else "all OK")
    sys.exit(bool(FAIL))
