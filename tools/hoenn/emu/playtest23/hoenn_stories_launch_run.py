"""2.3 stories, Hoenn H21-H23: the WINGULL on the launch pad, the LUNATONE at the window, the launch.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_launch_run.py [gulls|lunatone|launch|calls|all]
H21: a pair before you're asked: they just nest -> the scientist asks, gives a POKeBLOCK -> each pair:
     NO, without what it takes, with it -> STAR PIECE.
H22: no LUNATONE by day; at night NO, then YES -> follows; dawn sends it back -> METEOR FALLS: MOON STONE -> TM120.
H23: asks -> WATTSON (bet not over, over), DEVON -> READY; not the same SUNDAY, not at night, not on MONDAY;
     next SUNDAY: NO, then the launch: COMET SHARD -> nothing the next SUNDAY, the fourth has one.
Screenshots + log in ~/emu/launch/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, ".."))
import hoenn_stories_wally_run as W
from pt import map_of, resolve
from hoenn_items import item_ids

W.OUT = OUT = "launch"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E, check, show, settle, at, talk_at, shot, idle = W.E, W.check, W.show, W.settle, W.at, W.talk_at, W.shot, W.idle
F = resolve(*["FLAG_HOENN_" + f for f in (
    "GULLS_TOLD", "HIDE_GULLS_FRONT", "HIDE_GULLS_CLIFF", "HIDE_GULLS_BACK", "GULLS_DONE", "LUNATONE_FOLLOWING", "HIDE_LUNATONE_2F",
    "LUNATONE_HOME", "LUNATONE_STONE", "LUNATONE_TM", "LAUNCH_TOLD", "LAUNCH_BATTERY", "LAUNCH_CHIP", "LAUNCH_READY",
    "HIDE_LAUNCH_CROWD", "LAUNCH_DONE", "BET_DONE", "DAILY_LAUNCH_PARTS", "DAILY_LAUNCH_SIGNAL", "WEEKLY_LAUNCH")],
    "FLAG_RECEIVED_TM_SHOCK_WAVE", "FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON", "TRAINER_WATTSON_1", "HOENN_TRAINER_FLAGS_START",
    "HOENN_TRAINERS_START", "VAR_HOENN_DEOXYS_SIGNAL", "FLAG_BADGE03_GET", "FLAG_HOENN_STAMP_GYM_3")
I = item_ids("ITEM_STAR_PIECE", "ITEM_MOON_STONE", "ITEM_TM120", "ITEM_COMET_SHARD", "ITEM_OLD_ROD", "ITEM_WAILMER_PAIL")
SCI = ("MossdeepCity_SpaceCenter_1F", 7, 3, "UP")
SIG = ("MossdeepCity_SpaceCenter_2F", 5, 7, "UP")
DIRECTOR = ("MossdeepCity", 63, 18, "UP")
KEY = 5  # POCKET_KEY_ITEMS
NO = ["A"] + ["B"] * 9


def on(st, *names): return all(E.getflag(st, F["FLAG_HOENN_" + n]) for n in names)
def poke(st, name, flags=(), off=(), vars_=None):
    return E.poke(st, f"{OUT}/{name}.ss", flags_on=[F["FLAG_HOENN_" + f] for f in flags],
                  flags_off=[F["FLAG_HOENN_" + f] for f in off], vars_=vars_ or {})


def signal(st, tag, presses):
    """The 2F scientist wanders around (5,6): try from below until he's there."""
    g = at(st, *SIG[:3], tag + "g")
    for k in range(12):
        t = E.talk(g, f"{OUT}/{tag}.ss", face="UP", presses=presses, shots=f"{OUT}/{tag}")
        if t:
            break
        E.run([f"loadstate {g}", "wait 97", f"savestate {OUT}/{tag}w{k}.ss"])
        g = f"{OUT}/{tag}w{k}.ss"
    show(tag, t)
    return settle(f"{OUT}/{tag}.ss"), t


def gulls():
    s = W.base()
    st, t = talk_at(s, "MossdeepCity", 60, 17, "UP", "g_nest", presses=4)
    check("not asked yet: they nest", not on(st, "HIDE_GULLS_FRONT") and bool(t))
    st, t = talk_at(s, *SCI, "g_ask", presses=12)
    check("the scientist asks", on(st, "GULLS_TOLD"))
    shot(at(st, "MossdeepCity", 60, 17, "g_f0"), "gulls_front")
    st, t = talk_at(st, "MossdeepCity", 60, 17, "UP", "g_fno", keys=["A"] * 2 + ["B"] * 4)
    check("front, NO", not on(st, "HIDE_GULLS_FRONT"))
    st, t = talk_at(st, "MossdeepCity", 60, 17, "UP", "g_f", presses=7)
    check("front: his POKeBLOCK", on(st, "HIDE_GULLS_FRONT"))
    x, _ = talk_at(poke(st, "g_f2p", off=["HIDE_GULLS_FRONT"]), "MossdeepCity", 60, 17, "UP", "g_f2", presses=5)
    check("front, no POKeBLOCK left: they stay", not on(x, "HIDE_GULLS_FRONT"))
    st, t = talk_at(st, "MossdeepCity", 69, 13, "RIGHT", "g_c0", presses=5)
    check("cliff, without a rod" if not on(st, "HIDE_GULLS_CLIFF") else "cliff (the save has a rod)", True)
    st = E.give_item(st, f"{OUT}/g_i.ss", I["ITEM_OLD_ROD"], 1, pocket=KEY)
    shot(at(st, "MossdeepCity", 69, 13, "g_c1g"), "gulls_cliff")
    if not on(st, "HIDE_GULLS_CLIFF"):
        st, t = talk_at(st, "MossdeepCity", 69, 13, "RIGHT", "g_c1", presses=7)
    check("cliff: the rod", on(st, "HIDE_GULLS_CLIFF"))
    st, t = talk_at(st, *SCI, "g_left", presses=4)
    check("two of three: not done", not on(st, "GULLS_DONE"))
    st, t = talk_at(st, "MossdeepCity", 63, 6, "RIGHT", "g_b0", presses=5)
    check("back, nothing to splash with", not on(st, "HIDE_GULLS_BACK"))
    st = E.give_item(st, f"{OUT}/g_i2.ss", I["ITEM_WAILMER_PAIL"], 1, pocket=KEY)
    shot(at(st, "MossdeepCity", 63, 6, "g_b1g"), "gulls_back")
    st, t = talk_at(st, "MossdeepCity", 63, 6, "RIGHT", "g_b1", presses=7)
    check("back: the WAILMER PAIL", on(st, "HIDE_GULLS_BACK"))
    st, t = talk_at(st, *SCI, "g_done", presses=10)
    check("STAR PIECE", on(st, "GULLS_DONE") and E.has_item(st, I["ITEM_STAR_PIECE"]))


def lunatone():
    s = W.base(hour=12)
    g = at(s, "MossdeepCity_SpaceCenter_2F", 9, 4, "l_day")
    check("by day: nobody at the window", on(g, "HIDE_LUNATONE_2F"))
    s = E.set_hour(s, f"{OUT}/l_n.ss", 22)
    st, t = signal(s, "l_sig0", 6)
    g = at(s, "MossdeepCity_SpaceCenter_2F", 8, 3, "l_n1")
    shot(g, "window")
    st, t = talk_at(s, "MossdeepCity_SpaceCenter_2F", 8, 3, "RIGHT", "l_no", keys=["A"] * 2 + ["B"] * 4)
    check("NO: it stays", not on(st, "LUNATONE_FOLLOWING"))
    st, t = talk_at(st, "MossdeepCity_SpaceCenter_2F", 8, 3, "RIGHT", "l_yes", presses=6)
    check("YES: it follows", on(st, "LUNATONE_FOLLOWING"))
    g = at(st, "MossdeepCity", 64, 17, "l_f0")
    E.walk(g, f"{OUT}/l_f1.ss", "DDD")
    shot(f"{OUT}/l_f1.ss", "lunatone_follows")
    signal(st, "l_sig1", 3)
    dawn = at(E.set_hour(st, f"{OUT}/l_d.ss", 9), "MossdeepCity", 60, 19, "l_dawn")
    check("morning: gone back", not on(dawn, "LUNATONE_FOLLOWING") and not on(dawn, "LUNATONE_HOME"))
    g = at(st, "MeteorFalls_1F_1R", 26, 18, "l_m0")
    E.walk(g, f"{OUT}/l_m1.ss", "LL")
    t = E.talk(f"{OUT}/l_m1.ss", f"{OUT}/l_m2.ss", presses=12, shots=f"{OUT}/falls")
    show("METEOR FALLS", t)
    st = settle(f"{OUT}/l_m2.ss")
    check("home: MOON STONE", on(st, "LUNATONE_HOME", "LUNATONE_STONE") and not on(st, "LUNATONE_FOLLOWING")
          and E.has_item(st, I["ITEM_MOON_STONE"]))
    st, t = signal(st, "l_tm", 12)
    check("the scientist: TM120", on(st, "LUNATONE_TM") and E.has_item(st, I["ITEM_TM120"]))


def launch():
    wat = F["HOENN_TRAINER_FLAGS_START"] + F["TRAINER_WATTSON_1"] - F["HOENN_TRAINERS_START"]
    s = W.base("MON", flags=[F["FLAG_HOENN_" + f] for f in ("GULLS_TOLD", "HIDE_GULLS_FRONT", "HIDE_GULLS_CLIFF", "HIDE_GULLS_BACK",
                                                            "GULLS_DONE")]
               + [wat, F["FLAG_RECEIVED_TM_SHOCK_WAVE"], F["FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON"], F["FLAG_BADGE03_GET"],
                  F["FLAG_HOENN_STAMP_GYM_3"]])
    st, t = talk_at(s, *SCI, "c_lun", presses=4)
    check("the LUNATONE first", not on(st, "LAUNCH_TOLD"))
    st, t = talk_at(poke(st, "c_h", ["LUNATONE_HOME", "LUNATONE_STONE", "LUNATONE_TM"]), *SCI, "c_ask", presses=8)
    check("asks for two parts", on(st, "LAUNCH_TOLD"))
    x, t = talk_at(st, "MauvilleCity_Gym", 4, 3, "UP", "c_w0", keys=["A"] * 2 + ["B"] * 6)
    check("WATTSON, bet not over: no battery", not on(x, "LAUNCH_BATTERY"))
    st, t = talk_at(poke(st, "c_bp", ["BET_DONE"]), "MauvilleCity_Gym", 4, 3, "UP", "c_w1", presses=10)
    check("WATTSON: the battery", on(st, "LAUNCH_BATTERY"))
    st, t = talk_at(st, *SCI, "c_half", presses=4)
    check("one part isn't enough", not on(st, "LAUNCH_READY"))
    st, t = talk_at(st, "RustboroCity_DevonCorp_2F", 2, 7, "UP", "c_d", presses=9)
    check("DEVON: the chip", on(st, "LAUNCH_CHIP"))
    st = E.set_weekday(st, f"{OUT}/c_su.ss", "SUN")   # (WATTSON is out on weekends, so the errands were on a MONDAY)
    st, t = talk_at(st, *SCI, "c_ready", presses=6)
    check("READY, but not this SUNDAY", on(st, "LAUNCH_READY", "DAILY_LAUNCH_PARTS"))
    st, t = talk_at(st, *SCI, "c_wait", presses=4)
    check("no crowd today", on(at(st, "MossdeepCity", 63, 18, "c_none"), "HIDE_LAUNCH_CROWD"))
    st = at(E.next_week(st, f"{OUT}/c_nw.ss"), "MossdeepCity", 50, 18, "c_nwg")   # SUNDAY, midnight
    check("SUNDAY after midnight: not at night", on(st, "HIDE_LAUNCH_CROWD"))
    st = at(E.set_hour(st, f"{OUT}/c_12.ss", 12), "MossdeepCity", 63, 18, "c_sun")
    check("SUNDAY at noon: everyone's outside", not on(st, "HIDE_LAUNCH_CROWD"))
    shot(st, "crowd")
    talk_at(st, *SCI, "c_today", presses=3)
    for x, y, d, tag in ((61, 17, "UP", "c_woman"), (67, 18, "UP", "c_boy"), (68, 17, "UP", "c_man")):
        talk_at(st, "MossdeepCity", x, y, d, tag, presses=4)
    st2, t = talk_at(st, *DIRECTOR, "c_no", keys=NO)
    check("NO: not yet", not on(st2, "LAUNCH_DONE"))
    g = at(st, "MossdeepCity", 63, 18, "c_g")
    t = E.talk(g, f"{OUT}/c_l0.ss", face="UP", presses=6, wait=130, shots=f"{OUT}/count")
    show("countdown", t)
    # The liftoff, a picture every 20 frames.
    cmds = [f"loadstate {OUT}/c_l0.ss"]
    for i in range(60):
        if i < 6: cmds.append("press A 2")
        cmds += ["wait 18", f"shot {OUT}/lift_{i:02d}.png"]
    E.run(cmds + [f"savestate {OUT}/c_l1.ss"])
    t = E.talk(f"{OUT}/c_l1.ss", f"{OUT}/c_l2.ss", presses=14, shots=f"{OUT}/after")
    show("after the launch", t)
    st = settle(f"{OUT}/c_l2.ss")
    check("COMET SHARD", on(st, "LAUNCH_DONE", "WEEKLY_LAUNCH", "DAILY_LAUNCH_SIGNAL") and E.has_item(st, I["ITEM_COMET_SHARD"]))
    talk_at(st, *DIRECTOR, "c_after", presses=3)
    # That night the DEOXYS signal counts twice.
    n = E.set_hour(st, f"{OUT}/c_n.ss", 22)
    before = E.getvar(n, F["VAR_HOENN_DEOXYS_SIGNAL"])
    x, t = signal(n, "c_sig", 8)
    check("tonight's signal counts for two", E.getvar(x, F["VAR_HOENN_DEOXYS_SIGNAL"]) == before + 2)
    for week in range(1, 5):
        st = at(E.next_week(st, f"{OUT}/c_w{week}n.ss"), "MossdeepCity", 50, 18, f"c_w{week}g")
        st = at(E.set_hour(st, f"{OUT}/c_w{week}h.ss", 12), "MossdeepCity", 63, 18, f"c_w{week}")
        check(f"{week} week(s) later: {'a launch' if week == 4 else 'none'}", on(st, "HIDE_LAUNCH_CROWD") == (week != 4))
    st, t = talk_at(st, *DIRECTOR, "c_again", presses=14)
    check("the fourth week's launch, seen", on(st, "WEEKLY_LAUNCH"))


def ring(st, tag, mapname, x, y):
    """Pace up and down with every other event call already had; the texts of the call that comes."""
    E.run([f"loadstate {st}", f"w8 {E.s('sEventCallGap'):x} 0", "wait 2", f"savestate {OUT}/{tag}g.ss"])
    w = at(f"{OUT}/{tag}g.ss", mapname, x, y, tag + "w")
    t = E.walk_read(w, f"{OUT}/{tag}.ss", "UD" * 40, after=12, shots=f"{OUT}/{tag}")
    show(tag, t)
    return settle(f"{OUT}/{tag}.ss"), t


def calls():
    """H20's call from WALLY and H23's from MAY."""
    import glob, re, pt
    names = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                    for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
    cf = resolve(*names, "FLAG_HAS_MATCH_CALL", "FLAG_HOENN_WALLY_PHONE", "FLAG_HOENN_BM_PHONE", "FLAG_HOENN_DAILY_WALLY")
    mine = (cf["FLAG_HOENN_CALL_WALLY"], cf["FLAG_HOENN_WEEKLY_LAUNCH_CALL"])
    had = [v for k, v in cf.items() if k in names and v not in mine] + [cf["FLAG_HOENN_WALLY_PHONE"], cf["FLAG_HOENN_BM_PHONE"]]
    s = E.poke(W.base("SUN", step=9, flags=had + [cf["FLAG_HOENN_DAILY_WALLY"]], off=mine), f"{OUT}/p_0.ss",
               flags_on=[cf["FLAG_HAS_MATCH_CALL"]])  # (base() switches the phone off)
    st, t = ring(s, "p_same", "Route104", 27, 60)
    check("the same day: WALLY doesn't call yet", W.step(st) == 9)
    s = E.poke(s, f"{OUT}/p_n.ss", flags_off=[cf["FLAG_HOENN_DAILY_WALLY"]])
    st, t = ring(s, "p_wally", "Route104", 27, 60)
    check("the next day: WALLY calls, and is on his way", W.step(st) == 10 and any("VICTORY" in x for x in t))
    st = poke(st, "p_r", ["LAUNCH_READY"])
    x, t = ring(st, "p_may", "Route104", 27, 60)
    check("launch SUNDAY: MAY calls", E.getflag(x, cf["FLAG_HOENN_WEEKLY_LAUNCH_CALL"]) and bool(t))
    st = E.poke(E.set_weekday(st, f"{OUT}/p_mo.ss", "MON"), f"{OUT}/p_mo2.ss", flags_off=[mine[1]])
    x, t = ring(st, "p_mon", "Route104", 27, 60)
    check("MONDAY: she doesn't", not E.getflag(x, cf["FLAG_HOENN_WEEKLY_LAUNCH_CALL"]))


if __name__ == "__main__":
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    for name, fn in (("gulls", gulls), ("lunatone", lunatone), ("launch", launch), ("calls", calls)):
        if what in (name, "all"):
            fn()
    print("FAILED:" if W.FAIL else "ALL OK", *W.FAIL, sep="\n  ")
