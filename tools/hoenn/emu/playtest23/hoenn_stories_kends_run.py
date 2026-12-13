"""2.3 stories: the Hoenn ends of the Kanto stories K26, K27 and K29.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_kends_run.py [link|feud|cozmo|all]
The Kanto ends are the Kanto thread's; this test pokes their hand-off flags.
K26: disk -> LANETTE's test, DITTO stuck -> (BILL's half) -> her PC's DITTO -> DUBIOUS DISC.
K27: VERMILION's letter -> reply; second letter -> lead at max friendship recorded ->
     (VERMILION, the port) -> scarves on offer again.
K29: COZMO leaves for MT. MOON (gone, his wife says so) -> (walked to the square) -> back,
     COMET SHARD + MOON STONE, the display.
Screenshots + log in ~/emu/kends/."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids
from mon import set_friendship

OUT = "kends"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_LINK_DISK", "FLAG_HOENN_LINK_TESTED", "FLAG_HOENN_LINK_BILL_HALF",
            "FLAG_HOENN_LINK_DONE", "FLAG_HOENN_LINK_REWARD", "FLAG_HOENN_FEUD_SCARVES",
            "FLAG_HOENN_COZMO_TRIP", "FLAG_HOENN_COZMO_HOME", "FLAG_HOENN_COZMO_DONE",
            "FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO", "FLAG_HIDE_LANETTES_HOUSE_LANETTE", "FLAG_HOENN_METEORITE_DELIVERED",
            "FLAG_RECEIVED_RED_SCARF", "VAR_SLATEPORT_FAN_CLUB_STATE",
            "VAR_HOENN_FEUD", "VAR_HOENN_FEUD_MON_LO", "VAR_HOENN_FEUD_MON_HI", "VAR_HOENN_STORY_METEOR")
C.update(item_ids("ITEM_DUBIOUS_DISC", "ITEM_COMET_SHARD", "ITEM_MOON_STONE"))
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print(f"== {step}")
    for t in texts:
        print("    ", t[:200])


def idle(state):
    a = E.s("sGlobalScriptContextStatus")
    w = E.read_words(state, a & ~3, 1)[0]
    sh = (a & 3) * 8
    return ((w >> sh) & 0xFF, (w >> (sh + 8)) & 0xFF) == (2, 0)


def settle(state, tries=8):
    for i in range(tries):
        if idle(state):
            return state
        out = state.replace(".ss", f"_s{i}.ss")
        E.talk(state, out, keys=["B"] * 3)
        state = out
    return state


def base():
    s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    return E.set_hour(s, f"{OUT}/_2.ss", 12)


LANETTE = map_of("Route114_LanettesHouse")
CLUB = map_of("SlateportCity_PokemonFanClub")
COZMO = map_of("FallarborTown_CozmosHouse")


def talk_at(state, mp, x, y, face, out, presses=8, shots=None):
    g = E.go(state, *mp, x, y, out.replace(".ss", "g.ss"))
    return E.talk(g, out, face=face, presses=presses, shots=shots)


def link():
    # LANETTE is home once you've met her in FALLARBOR's POKéMON CENTER (Emerald's scene)
    s = E.poke(base(), f"{OUT}/k_p.ss", flags_off=[C["FLAG_HIDE_LANETTES_HOUSE_LANETTE"]])
    t = talk_at(s, LANETTE, 5, 5, "UP", f"{OUT}/k0.ss", presses=6)
    check("no link talk before the disk", not any("DITTO" in x or "link disk" in x for x in t))
    s = E.poke(settle(f"{OUT}/k0.ss"), f"{OUT}/k1p.ss", flags_on=[C["FLAG_HOENN_LINK_DISK"]])
    t = talk_at(s, LANETTE, 5, 5, "UP", f"{OUT}/k1.ss", presses=10, shots=f"{OUT}/lanette_test")
    show("LANETTE's test", t)
    st = settle(f"{OUT}/k1.ss")
    check("test run, DITTO stuck", E.getflag(st, C["FLAG_HOENN_LINK_TESTED"]) and any("DITTO" in x for x in t))
    t = talk_at(st, LANETTE, 7, 2, "UP", f"{OUT}/k2.ss", presses=3)
    check("PC is her usual PC before BILL's half", not E.getflag(f"{OUT}/k2.ss", C["FLAG_HOENN_LINK_DONE"]) and not any("wobbling" in x for x in t))
    s = E.poke(settle(f"{OUT}/k2.ss"), f"{OUT}/k3p.ss", flags_on=[C["FLAG_HOENN_LINK_BILL_HALF"]])
    t = talk_at(s, LANETTE, 7, 2, "UP", f"{OUT}/k3.ss", presses=4, shots=f"{OUT}/lanette_pc")
    show("LANETTE's PC", t)
    E.run([f"loadstate {OUT}/k3.ss"] + ["press B 4", "wait 30"] * 20 + [f"savestate {OUT}/k3b.ss"])
    st = f"{OUT}/k3b.ss"
    for k in range(4):
        t, inb = E.fight(st, f"{OUT}/k4_{k}.ss", rounds=20, guard=True)
        st = f"{OUT}/k4_{k}.ss"
        if not inb:
            break
    check("DITTO battle over", not inb)
    st = settle(st, tries=12)
    check("link done", E.getflag(st, C["FLAG_HOENN_LINK_DONE"]))
    t = talk_at(st, LANETTE, 5, 5, "UP", f"{OUT}/k5.ss", presses=10, shots=f"{OUT}/lanette_disc")
    show("LANETTE thanks", t)
    st = settle(f"{OUT}/k5.ss", tries=12)
    check("DUBIOUS DISC", E.has_item(st, C["ITEM_DUBIOUS_DISC"]) and E.getflag(st, C["FLAG_HOENN_LINK_REWARD"]))
    t = talk_at(st, LANETTE, 5, 5, "UP", f"{OUT}/k6.ss", presses=6)
    check("afterwards she's back to her own lines", not any("DUBIOUS" in x for x in t))


def feud():
    s = base()
    s = E.poke(s, f"{OUT}/f0p.ss", vars_={C["VAR_HOENN_FEUD"]: 1})
    t = talk_at(s, CLUB, 6, 6, "UP", f"{OUT}/f1.ss", presses=12, shots=f"{OUT}/chairman_letter")
    show("letter 1", t)
    st = settle(f"{OUT}/f1.ss")
    check("reply written", E.getvar(st, C["VAR_HOENN_FEUD"]) == 2)
    t = talk_at(st, CLUB, 6, 6, "UP", f"{OUT}/f2.ss", presses=4)
    check("waiting line", E.getvar(settle(f"{OUT}/f2.ss"), C["VAR_HOENN_FEUD"]) == 2 and any("senses" in x for x in t))
    st = E.poke(settle(f"{OUT}/f2.ss"), f"{OUT}/f3p.ss", vars_={C["VAR_HOENN_FEUD"]: 3})
    st = set_friendship(E, st, f"{OUT}/f3f.ss", 0, 120)
    t = talk_at(st, CLUB, 6, 6, "UP", f"{OUT}/f3.ss", presses=8)
    show("letter 2, lead not at max", t)
    st = settle(f"{OUT}/f3.ss")
    check("not yet at friendship 120", E.getvar(st, C["VAR_HOENN_FEUD"]) == 3)
    st = set_friendship(E, st, f"{OUT}/f4f.ss", 0, 255)
    t = talk_at(st, CLUB, 6, 6, "UP", f"{OUT}/f4.ss", presses=10, shots=f"{OUT}/chairman_shown")
    show("letter 2, lead at max", t)
    st = settle(f"{OUT}/f4.ss")
    lo, hi = E.getvar(st, C["VAR_HOENN_FEUD_MON_LO"]), E.getvar(st, C["VAR_HOENN_FEUD_MON_HI"])
    check("shown, lead recorded", E.getvar(st, C["VAR_HOENN_FEUD"]) == 4 and (lo or hi))
    st = E.poke(st, f"{OUT}/f5p.ss", flags_on=[C["FLAG_RECEIVED_RED_SCARF"]],
                vars_={C["VAR_HOENN_FEUD"]: 6, C["VAR_SLATEPORT_FAN_CLUB_STATE"]: 2})
    t = talk_at(st, CLUB, 6, 6, "UP", f"{OUT}/f5.ss", presses=8, shots=f"{OUT}/chairman_done")
    show("after the port", t)
    st = settle(f"{OUT}/f5.ss")
    check("scarves on offer again", E.getflag(st, C["FLAG_HOENN_FEUD_SCARVES"]) and not E.getflag(st, C["FLAG_RECEIVED_RED_SCARF"])
          and E.getvar(st, C["VAR_SLATEPORT_FAN_CLUB_STATE"]) == 1)


def cozmo():
    s = E.poke(base(), f"{OUT}/c0p.ss", flags_on=[C["FLAG_HOENN_METEORITE_DELIVERED"]],
               vars_={C["VAR_HOENN_STORY_METEOR"]: 4})  # H48 settled: it comes first in COZMO's talk
    g = E.go(s, *COZMO, 1, 2, f"{OUT}/c0g.ss")
    t = E.talk(g, f"{OUT}/c0.ss", face="UP", presses=2)
    check("display before", any("handwriting" in x for x in t))
    st = settle(f"{OUT}/c0.ss")
    for k in range(3):  # he wanders, and his hint line takes every other talk
        t = talk_to(E, st, "FallarborTown_CozmosHouse", "HintNpc49", f"{OUT}/c1_{k}.ss", presses=10, shots=f"{OUT}/cozmo_off{k}")
        show("COZMO", t)
        st = settle(f"{OUT}/c1_{k}.ss")
        if E.getflag(st, C["FLAG_HOENN_COZMO_TRIP"]):
            break
    # Until K29's Kanto end is built (HOENN_K29_KANTO_BUILT), COZMO stays home;
    # the rest is tested with the trip flag poked on.
    built = re.search(r"HOENN_K29_KANTO_BUILT\s+(1|TRUE)\b", open(os.path.join(HERE, "../../../../include/constants/hoenn_events_2_3.h")).read()) is not None
    if built:
        check("trip started", E.getflag(st, C["FLAG_HOENN_COZMO_TRIP"]))
    else:
        check("COZMO stays home until the Kanto end is built", not E.getflag(st, C["FLAG_HOENN_COZMO_TRIP"]))
        st = E.poke(st, f"{OUT}/c1p.ss", flags_on=[C["FLAG_HOENN_COZMO_TRIP"]])
    g = E.go(st, *COZMO, 5, 7, f"{OUT}/c2g.ss")
    check("COZMO gone on a reload", E.getflag(g, C["FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO"]))
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/cozmo_away.png"])
    t = talk_to(E, g, "FallarborTown_CozmosHouse", "HintNpc47", f"{OUT}/c2.ss", presses=5)
    show("his wife", t)
    check("wife says he's at MT. MOON", any("MT. MOON" in x for x in t))
    s = E.poke(settle(f"{OUT}/c2.ss"), f"{OUT}/c3p.ss", flags_on=[C["FLAG_HOENN_COZMO_HOME"]])
    g = E.go(s, *COZMO, 6, 5, f"{OUT}/c3g.ss")
    check("COZMO home again", not E.getflag(g, C["FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO"]))
    st = g
    for k in range(3):
        t = talk_to(E, st, "FallarborTown_CozmosHouse", "HintNpc49", f"{OUT}/c3_{k}.ss", presses=12, shots=f"{OUT}/cozmo_home{k}")
        show("COZMO back", t)
        st = settle(f"{OUT}/c3_{k}.ss", tries=12)
        if E.getflag(st, C["FLAG_HOENN_COZMO_DONE"]):
            break
    check("COMET SHARD + MOON STONE", E.has_item(st, C["ITEM_COMET_SHARD"]) and E.has_item(st, C["ITEM_MOON_STONE"])
          and E.getflag(st, C["FLAG_HOENN_COZMO_DONE"]))
    g = E.go(st, *COZMO, 1, 2, f"{OUT}/c4g.ss")
    t = E.talk(g, f"{OUT}/c4.ss", face="UP", presses=3, shots=f"{OUT}/cozmo_display")
    check("display built", any("landings" in x or "side by side" in x for x in t))


which = sys.argv[1] if len(sys.argv) > 1 else "all"
if which in ("link", "all"):
    link()
if which in ("feud", "all"):
    feud()
if which in ("cozmo", "all"):
    cozmo()
print("FAILURES:", FAIL or "none")
