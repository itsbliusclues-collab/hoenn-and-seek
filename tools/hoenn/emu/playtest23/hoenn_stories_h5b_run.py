"""2.3 stories, Hoenn line 5b: RYDEL's records (H41) and the bard's song (H42).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h5b_run.py [rydel|bard|all]
H41: nothing before the third BADGE -> RYDEL's board -> a run timed by ROUTE 110's own
     challenge (the end trigger, with the timer poked) -> prize, both records, PONYTA DOLL
     -> a slow run misses the target.
H42: the bard asks (the visiting bard when MAUVILLE's old man isn't one) -> the six town
     signs, one word each -> the song, TM111; the old man as the bard asks too.
Screenshots + log in ~/emu/h5b/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

OUT = "h5b"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_STAMP_GYM_3", "FLAG_HOENN_RYDEL_TOLD", "FLAG_HOENN_RYDEL_REC_TIME",
            "FLAG_HOENN_RYDEL_REC_CLEAN", "FLAG_HOENN_RYDEL_DOLL", "FLAG_HOENN_RYDEL_SEEN_RUN",
            "FLAG_HOENN_WEEKLY_RYDEL_PRIZE", "VAR_HOENN_RYDEL_TIME", "VAR_HOENN_RYDEL_HITS",
            "VAR_CYCLING_CHALLENGE_STATE", "VAR_HOENN_WEEK_SEEN",
            "FLAG_HOENN_BARD_TOLD", "FLAG_HOENN_BARD_DONE", "FLAG_HOENN_HIDE_STORY_BARD",
            "VAR_HOENN_BARD_WORDS")
C.update(item_ids("ITEM_CARBOS", "ITEM_PP_UP", "ITEM_STAR_PIECE", "ITEM_TM111"))
FAIL = []
OLD_MAN_SB1 = 11400  # offsetof(struct SaveBlock1, oldMan); .common.id is its first byte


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


SHOP = map_of("MauvilleCity_BikeShop")
R110 = map_of("Route110")
PC = map_of("MauvilleCity_PokemonCenter_1F")
TARGETS = [(200, 10, "ITEM_CARBOS"), (160, 5, "ITEM_PP_UP"), (250, 0, "ITEM_CARBOS"), (140, 20, "ITEM_STAR_PIECE")]


def talk_at(state, mp, x, y, face, out, presses=8, shots=None, keys=None):
    g = E.go(state, *mp, x, y, out.replace(".ss", "g.ss"))
    return E.talk(g, out, face=face, presses=presses, shots=shots, keys=keys)


def ride(state, out, frames, hits):
    """Finish a ROUTE 110 challenge run: the end trigger at (28-29,92), entered from (28,91),
    with the timer set `frames` back and `hits` collisions."""
    g = E.go(state, *R110, 28, 91, out.replace(".ss", "g0.ss"))
    # poked after the warp: the map load clears it
    g = E.poke(g, out.replace(".ss", "g.ss"), vars_={C["VAR_CYCLING_CHALLENGE_STATE"]: 2})
    now = E.read_words(g, E.s("gMain") + 32, 1)[0]
    E.run([f"loadstate {g}", f"w32 {E.s('sBikeCyclingTimer'):x} {(now - frames) & 0xFFFFFFFF}",
           f"w8 {E.s('gBikeCollisions'):x} {hits}", "press DOWN 6", "wait 60",
           f"savestate {out.replace('.ss', 'w.ss')}"])
    t = E.talk(out.replace(".ss", "w.ss"), out, presses=8, shots=f"{OUT}/ride_{frames}")
    show(f"run: {frames} frames, {hits} bumps", t)
    return settle(out, tries=12), t


def rydel():
    s = base()
    t = talk_at(s, SHOP, 2, 6, "UP", f"{OUT}/r0.ss", presses=3)
    check("no board before the third BADGE", not any("CYCLING ROAD times" in x for x in t))
    st = E.poke(settle(f"{OUT}/r0.ss"), f"{OUT}/r1p.ss", flags_on=[C["FLAG_HOENN_STAMP_GYM_3"]])
    t = talk_at(st, SHOP, 2, 6, "UP", f"{OUT}/r1.ss", presses=8, shots=f"{OUT}/rydel_intro")
    show("RYDEL's intro", t)
    st = settle(f"{OUT}/r1.ss")
    check("told", E.getflag(st, C["FLAG_HOENN_RYDEL_TOLD"]) and any("target" in x for x in t))
    week = E.getvar(st, C["VAR_HOENN_WEEK_SEEN"])
    tgt = TARGETS[week % 4]
    print(f"   week {week}: target {tgt}")
    st, t = ride(st, f"{OUT}/r2.ss", 9 * 60, 0)
    check("run recorded (hook in FinishCyclingRoadChallenge)", 80 <= E.getvar(st, C["VAR_HOENN_RYDEL_TIME"]) <= 120
          and E.getvar(st, C["VAR_HOENN_RYDEL_HITS"]) == 0)
    t = talk_at(st, SHOP, 2, 6, "UP", f"{OUT}/r3.ss", presses=14, shots=f"{OUT}/rydel_records")
    show("RYDEL judges a fast clean run", t)
    st = settle(f"{OUT}/r3.ss", tries=12)
    check("weekly prize", E.has_item(st, C[tgt[2]]) and E.getflag(st, C["FLAG_HOENN_WEEKLY_RYDEL_PRIZE"]))
    check("both records + PONYTA DOLL", E.getflag(st, C["FLAG_HOENN_RYDEL_REC_TIME"])
          and E.getflag(st, C["FLAG_HOENN_RYDEL_REC_CLEAN"]) and E.getflag(st, C["FLAG_HOENN_RYDEL_DOLL"]))
    check("run cleared", E.getvar(st, C["VAR_HOENN_RYDEL_TIME"]) == 0)
    st = E.poke(st, f"{OUT}/r4p.ss", vars_={C["VAR_HOENN_RYDEL_TIME"]: 300, C["VAR_HOENN_RYDEL_HITS"]: 40})
    t = talk_at(st, SHOP, 2, 6, "UP", f"{OUT}/r4.ss", presses=6, shots=f"{OUT}/rydel_slow")
    show("a slow run, prize already taken", t)
    check("already-taken line", any("prize" in x for x in t))


def town_sign(state, name, x, y, out, keys):
    t = talk_at(state, map_of(name), x, y, "UP", out, keys=keys, shots=f"{OUT}/sign_{name}")
    show(f"{name} sign", t)
    return settle(out), t


SIGNS = [("RustboroCity", 19, 50), ("DewfordTown", 10, 11), ("SlateportCity", 16, 23),
         ("LavaridgeTown", 13, 9), ("FortreeCity", 6, 10), ("LilycoveCity", 6, 16)]


def bard():
    s = base()
    sb1 = E.ptrs(s)[0]
    man = E.read_words(s, (sb1 + OLD_MAN_SB1) & ~3, 1)[0] >> (8 * ((sb1 + OLD_MAN_SB1) & 3)) & 0xFF
    print(f"   MAUVILLE's old man is type {man}")
    st, t = town_sign(s, *SIGNS[0], f"{OUT}/b0.ss", ["A"] * 2)
    check("sign is a sign before the bard asks", not any("song" in x for x in t))
    # the visiting bard: the old man isn't the bard
    E.run([f"loadstate {st}", f"w8 {sb1 + OLD_MAN_SB1:x} 1", "wait 2", f"savestate {OUT}/b1p.ss"])
    st = f"{OUT}/b1p.ss"
    g = E.go(st, *PC, 4, 6, f"{OUT}/b1g.ss")
    check("visiting bard out", not E.getflag(g, C["FLAG_HOENN_HIDE_STORY_BARD"]))
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/bard_pc.png"])
    t = talk_at(g, PC, 4, 5, "UP", f"{OUT}/b1.ss", presses=6, shots=f"{OUT}/bard_ask")
    show("the bard asks", t)
    st = settle(f"{OUT}/b1.ss")
    check("told", E.getflag(st, C["FLAG_HOENN_BARD_TOLD"]))
    for k, (name, x, y) in enumerate(SIGNS):
        keys = ["A", "A", "DOWN", "A", "A", "A"] if k == 4 else ["A", "A", "A", "A", "A"]
        st, t = town_sign(st, name, x, y, f"{OUT}/b2_{k}.ss", keys)
        if k == 2:
            t2 = talk_at(st, PC, 4, 5, "UP", f"{OUT}/b2w.ss", presses=4, shots=f"{OUT}/bard_waiting")
            show("bard waiting (3 of 6)", t2)
            st = settle(f"{OUT}/b2w.ss")
    words = E.getvar(st, C["VAR_HOENN_BARD_WORDS"])
    check("six words noted", all((words >> (2 * k)) & 3 for k in range(6)))
    check("FORTREE took its second word", (words >> 8) & 3 == 2)
    t = talk_at(st, PC, 4, 5, "UP", f"{OUT}/b3.ss", presses=14, shots=f"{OUT}/bard_song")
    show("the song", t)
    st = settle(f"{OUT}/b3.ss", tries=12)
    check("sung with the words", any("STONES" in x for x in t) and any("FEATHERS" in x for x in t))
    check("TM111 + done", E.has_item(st, C["ITEM_TM111"]) and E.getflag(st, C["FLAG_HOENN_BARD_DONE"]))
    # the old man as the bard: no visiting bard, he asks himself
    st = E.poke(s, f"{OUT}/b4p.ss", flags_off=[C["FLAG_HOENN_BARD_TOLD"]])
    E.run([f"loadstate {st}", f"w8 {sb1 + OLD_MAN_SB1:x} 0", "wait 2", f"savestate {OUT}/b4q.ss"])
    g = E.go(f"{OUT}/b4q.ss", *PC, 4, 6, f"{OUT}/b4g.ss")
    check("no visiting bard when the old man is one", E.getflag(g, C["FLAG_HOENN_HIDE_STORY_BARD"]))
    t = talk_at(g, PC, 2, 4, "UP", f"{OUT}/b4.ss", presses=6, shots=f"{OUT}/oldman_bard")
    show("the old man bard", t)
    check("he asks for words", E.getflag(settle(f"{OUT}/b4.ss"), C["FLAG_HOENN_BARD_TOLD"]))


which = sys.argv[1] if len(sys.argv) > 1 else "all"
if which in ("rydel", "all"):
    rydel()
if which in ("bard", "all"):
    bard()
print("FAILURES:", FAIL or "none")
