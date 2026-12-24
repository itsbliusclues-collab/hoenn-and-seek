"""CELEBI and the forest of the past (Dec 23, data/scripts/hoenn_past_forest.inc).

    cd ~/emu && python3 <repo>/tools/hoenn/emu/playtest23/past_forest_run.py OUT_DIR [part ...]

On the debug ROM and mkbase.sh's save (pt/base.ss), with the BERRIES laid and KURT's
GS BALL back (VAR_AZALEA_TOWN_STATE 9). Parts (default: all, in this order):

  trip     the shrine at night (it waits), NO at dawn, then the way there and the carpenter
  follow   behind the light to the ring of sun, walking the whole way: halfway, then CELEBI
  caught   the carpenter, the shrine, KURT, state 10; the journal; no second trip
  ko       knocked out: home, the same morning it waits, the next dawn it goes again
  ran      ran: home, and the next dawn again
  lost     whited out: home at a POKEMON CENTER, the journal's step gone
  limited  a FIRE run can't own CELEBI: KURT comes anyway, state 10
  turns    all seven wrong turns, losing the light, a save and reload on the way
  before   KURT's hint, the hint line, the call, and a save that was past all this
  journal  the entry at each step, read in the POKéGEAR (read these screenshots)
  pangea   with PANGEA open: the GS BALL comes first, then the CELEBI you caught takes you there

Needs the states of `trip` and `follow` for the later parts: run those first.
Each part writes a contact sheet, OUT_DIR/<part>.png, of its screenshots.
"""
import glob, json, os, re, struct, sys
from collections import deque
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(HERE, ".."))
import mon
import pt
from PIL import Image

OUT = os.path.abspath(sys.argv[1])
os.makedirs(OUT, exist_ok=True)
PARTS = sys.argv[2:] or ["trip", "follow", "caught", "ko", "ran", "lost", "limited", "turns", "before", "journal", "pangea"]
e = pt.Emu("pt.gba", "pt.elf", cwd=os.path.expanduser("~/emu"))
S = lambda name: f"{OUT}/{name}.ss"
F = ["FLAG_HOENN_SHRINE_OFFERED", "FLAG_HIDE_CELEBI", "FLAG_HIDE_ILEX_FOREST_SECOND_CELEBI", "FLAG_SYS_POKEMON_GET",
     "FLAG_HOENN_NEIGHBOR_BASE_SCENE", "FLAG_HAS_MATCH_CALL", "FLAG_HOENN_DAILY_PAST_FOREST", "FLAG_HOENN_PAST_INSIDE",
     "FLAG_HOENN_PAST_MET", "FLAG_HOENN_PAST_HALFWAY", "FLAG_HOENN_PAST_FOREST_DONE", "FLAG_CAUGHT_CELEBI", "FLAG_HOENN_PANGEA_DEBUG_UNLOCK",
     "FLAG_HOENN_FOREST_OFFERING_ILEX", "FLAG_HOENN_GOT_SEEKERS_JOURNAL",
     "FLAG_HOENN_CALL_PAST_FOREST", "FLAG_HOENN_NEIGHBOR_PHONE_LYRA", "FLAG_HOENN_NEIGHBOR_PHONE_ETHAN",
     "VAR_AZALEA_TOWN_STATE", "VAR_HOENN_PAST_LIGHT"]
C = pt.resolve(*F)
C = {k: int(v) for k, v in C.items()}
ILEX, PAST = pt.map_id("MAP_ILEX_FOREST_HNS"), pt.map_id("MAP_ILEX_FOREST_PAST_HOENN")
fails = []


def check(what, ok, more=""):
    print(f"  {'OK ' if ok else 'BAD'} {what} {more}", flush=True)
    if not ok:
        fails.append(what)


def has(texts, *parts):
    """Each part is somewhere in what was read (boxes joined, curly quotes straightened)."""
    all_ = re.sub(r"[ |]+", " ", " ".join(texts)).replace("’", "'")
    return all(p in all_ for p in parts)


def flag(state, name):
    return e.getflag(state, C[name])


def var(state, name):
    return e.getvar(state, C[name])


def read(state, out, name, n, wait=70, key="B"):
    """Press B n times (B never starts a new talk), reading and photographing before each press."""
    cmds = [f"loadstate {state}"]
    for i in range(n):
        cmds += e.text_cmds() + [f"shot {OUT}/{name}_{i:02d}.png", f"press {key} 4", f"wait {wait}"]
    vals = [int(l.split(": ")[1], 16) for l in e.run(cmds + [f"savestate {out}"])]
    texts = []
    for i in range(n):
        for t in e.parse_text(vals[i * 256:(i + 1) * 256]):
            if t and t not in texts[-3:]:
                texts.append(t)
    return texts


def watch(state, out, name, n, wait=30):
    """n pictures, `wait` frames apart, without touching anything."""
    e.run([f"loadstate {state}"] + sum([[f"wait {wait}", f"shot {OUT}/{name}_{i:02d}.png"] for i in range(n)], []) + [f"savestate {out}"])


# ---------------------------------------------------------------- walking in the old forest
LAY = next(l for l in json.load(open(f"{ROOT}/data/layouts/layouts.json"))["layouts"] if l.get("id") == "LAYOUT_ILEX_FOREST_PAST_HOENN")
W, H = LAY["width"], LAY["height"]
BLOCKS = struct.unpack("<%dH" % (W * H), open(os.path.join(ROOT, LAY["blockdata_filepath"]), "rb").read())
MAP = json.load(open(f"{ROOT}/data/maps/IlexForest_Past_hoenn/map.json"))
SOLID = {(o["x"], o["y"]) for o in MAP["object_events"] if o["flag"] == "0"}
TRAPS = {(t["x"], t["y"]): t["script"] for t in MAP["coord_events"]}
HDR = open(f"{ROOT}/src/data/hoenn_light_paths.h").read().split("sLightStops_PAST_FOREST[] = {")[1].split("};")[0]
STOPS = [(int(x), int(y)) for x, y in re.findall(r"\{\d+, (\d+), (\d+)\}", HDR)]


def path(a, b, avoid=()):
    prev, q = {a: None}, deque([a])
    while q:
        c = q.popleft()
        if c == b:
            break
        for k, dx, dy in (("U", 0, -1), ("D", 0, 1), ("L", -1, 0), ("R", 1, 0)):
            n = (c[0] + dx, c[1] + dy)
            if n in prev or n in SOLID or n in avoid or not (0 <= n[0] < W and 0 <= n[1] < H) or BLOCKS[n[1] * W + n[0]] & 0xC00:
                continue
            prev[n] = (c, k)
            q.append(n)
    out = []
    while prev[b]:
        b, k = prev[b]
        out.append(k)
    return "".join(out[::-1])


def chase(state, out, until, tries=60):
    """Follow the light until its stop is `until` (or a script takes over)."""
    s = state
    for i in range(tries):
        name, x, y, battle = e.where(s)
        stage = var(s, "VAR_HOENN_PAST_LIGHT")
        if name != "IlexForest_Past_hoenn" or stage >= until:
            break
        tx, ty = STOPS[stage]
        p = path((x, y), (tx, ty), TRAPS)
        s2 = S("_ch%d" % (i % 2))
        e.walk(s, s2, p[:max(1, len(p) - 2)][:6])
        e.run([f"loadstate {s2}", "wait 110", f"savestate {s2}"])
        s = s2
        if stage == until - 1 and busy(s):
            break
    e.run([f"loadstate {s}", f"savestate {out}"])
    return out


def busy(state):
    a, b = e.s("sGlobalScriptContextStatus"), e.s("sLockFieldControls")
    v = [int(l.split(": ")[1], 16) for l in e.run([f"loadstate {state}", f"r8 {a:x}", f"r8 {b:x}"])]
    return v != [2, 0]


# ---------------------------------------------------------------- the parts
def base():
    s = e.start_clock("pt/base.ss", S("_c"))
    s = e.poke(s, S("_c1"), flags_on=[C[k] for k in F[:5]], flags_off=[C["FLAG_HAS_MATCH_CALL"]], vars_={C["VAR_AZALEA_TOWN_STATE"]: 9})
    return e.set_battle_style(e.set_hour(s, S("_c2"), 8), S("base"))


def shrine(state, name, answer_no=False, n=8):
    w = e.go(state, *ILEX, 32, 37, S(name + "_w"))
    if answer_no:
        t = e.talk(w, S(name), keys=["A"] * 5 + ["B"] * 3, face="UP", wait=70, shots=f"{OUT}/{name}")
    else:
        t = e.talk(w, S(name), face="UP", presses=n, wait=70)
    return S(name), t


def trip():
    b = base()
    n, t = shrine(e.set_hour(b, S("_night"), 22), "trip_night", n=4)
    check("at night the shrine waits", has(t, "It seems to be waiting for first light."))
    n, t = shrine(b, "trip_no", answer_no=True)
    check("NO at dawn: nothing happens", e.where(n)[0] == "IlexForest_hns" and not busy(n) and not flag(n, "FLAG_HOENN_DAILY_PAST_FOREST"))
    go(b, "trip", True)


def go(b, name, loud=False):
    """From the shrine at dawn to the moment the carpenter sends you after the light."""
    s, t = shrine(b, name + "_shrine")
    watch(s, S("_g1"), name + "_a", 5, 45)
    t = read(S("_g1"), S("_g2"), name + "_b", 3)
    e.run([f"loadstate {S('_g2')}", "wait 220", f"savestate {S('_g3')}"])
    t += read(S("_g3"), S("_g4"), name + "_c", 13)
    watch(S("_g4"), S("_g5"), name + "_d", 10, 35)
    t += read(S("_g5"), S("_g6"), name + "_e", 8)
    e.run([f"loadstate {S('_g6')}", "wait 60", f"savestate {S(name)}"])
    s = S(name)
    ok = e.where(s)[:3] == ("IlexForest_Past_hoenn", 12, 59) and flag(s, "FLAG_HOENN_PAST_MET") and flag(s, "FLAG_HOENN_PAST_INSIDE") and not busy(s)
    check(name + ": you're in the old forest and the light is out", ok, e.where(s))
    if loud:
        for want in ("faster than you could count…", "The shrine is gone.", "It isn't here yet.", "Nobody comes this deep into the wood.",
                     "must have walked past every tree in here twice.", "teasing me since sunup.", "around if you don't."):
            check("  read: " + want, has(t, want))
    return s


def follow(state=None, name="follow", loud=True):
    s = chase(state or S("trip"), S("_f1"), 7)
    check("halfway the light stops", busy(s) and flag(s, "FLAG_HOENN_PAST_HALFWAY"), e.where(s))
    watch(s, S("_f2"), name + "_a", 3, 15)
    t = read(S("_f2"), S("_f3"), name + "_b", 3)
    check("  read: it's laughing", has(t, "It almost looks like it's laughing."))
    s = chase(S("_f3"), S(name + "_near"), len(STOPS))
    check("the ring of sun: the scene starts", busy(s), e.where(s))
    watch(s, S("_f4"), name + "_c", 8, 25)
    t = read(S("_f4"), S("_f5"), name + "_d", 4)
    if loud:
        check("  read: flowers are opening", has(t, "All around it, flowers are opening."))
    s = S("_f5")
    for i in range(8):  # into the battle, up to the action menu
        if e.where(s)[3]:
            break
        e.run([f"loadstate {s}", "press A 4", "wait 60", f"savestate {S('_f6')}"])
        s = S("_f6")
    e.run([f"loadstate {s}", "wait 500", "press A 4", "wait 200", "press A 4", "wait 200", f"shot {OUT}/{name}_e_00.png", f"savestate {S(name)}"])
    bm = e.s("gBattleMons") + 136
    lvl = [int(l.split(": ")[1], 16) for l in e.run([f"loadstate {S(name)}", f"r16 {bm:x}", f"r8 {bm + 44:x}"])]
    check("the battle is with CELEBI", e.where(S(name))[3] and lvl[0] == 251, f"level {lvl[1]}")
    return S(name)


def home(state, name, n):
    """After a battle: reads n boxes."""
    t = read(state, S(name + "_h"), name + "_h", n, 90)
    e.run([f"loadstate {S(name + '_h')}", "wait 250", f"savestate {S(name)}"])
    return S(name), t


def out_of_battle(state, name):
    s = state
    for i in range(14):
        if not e.where(s)[3]:
            break
        e.run([f"loadstate {s}", "press B 4", "wait 90", f"savestate {S('_o')}"])
        s = S("_o")
    e.run([f"loadstate {s}", "wait 40", f"savestate {S(name)}"])
    return S(name)


def caught():
    s = e.give_item(S("follow"), S("_k1"), 4, 1, pocket=2)  # ITEM_MASTER_BALL
    s = mon.free_last_slot(e, s, S("_k2"))
    s = e.steps(s, S("_k3"), [("UP", 2), ("LEFT", 2), ("RIGHT", 2), ("A", 4), ("wait", 60), ("RIGHT", 2), ("RIGHT", 2),
                              ("A", 4), ("wait", 30), ("A", 4), ("wait", 700), ("shot", f"{OUT}/caught_a_00.png")])
    s = out_of_battle(s, "caught_field")
    watch(s, S("_k4"), "caught_b", 6, 25)
    s, t = home(S("_k4"), "caught", 34)
    check("caught: FLAG_CAUGHT_CELEBI", flag(s, "FLAG_CAUGHT_CELEBI"))
    for want in ("There you are! And the light's gone out.", "I couldn't tell you why.", "They won't believe a word.",
                 "Three little stone dishes, and a hollow in the middle.", "It's the same sun on the ground.",
                 "I saw the light from my workshop.", "That was my grandfather. He built this shrine.",
                 "He was telling the truth the whole time.", "I feel like making something."):
        check("  read: " + want, has(t, want))
    check("caught: home, state 10, the quest is over",
          e.where(s)[:3] == ("IlexForest_hns", 32, 37) and var(s, "VAR_AZALEA_TOWN_STATE") == 10 and not busy(s)
          and flag(s, "FLAG_HOENN_PAST_FOREST_DONE") and not flag(s, "FLAG_HOENN_PAST_INSIDE") and flag(s, "FLAG_HIDE_CELEBI"), e.where(s))
    n, t = shrine(e.set_hour(e.next_week(s, S("_k5")), S("_k6"), 8), "caught_later", n=4)
    check("caught: the shrine is a shrine again", has(t, "honor of the forest") and not has(t, "GS BALL"), t)


def ko():
    t, still = e.fight(S("follow"), S("_ko1"), rounds=8, hp=1)
    s = out_of_battle(S("_ko1"), "ko_field")
    s, t = home(s, "ko", 8)
    check("knocked out: CELEBI spins and you're home", has(t, "the whole forest spun with it…", "Perhaps at the next dawn…")
          and e.where(s)[:3] == ("IlexForest_hns", 32, 37) and not busy(s), e.where(s))
    check("knocked out: the GS BALL is still to use", var(s, "VAR_AZALEA_TOWN_STATE") == 9 and not flag(s, "FLAG_CAUGHT_CELEBI"))
    n, t = shrine(s, "ko_again", n=4)
    check("the same morning it waits", has(t, "waiting for first light."))
    d = e.next_week(s, S("_ko2"))
    d = e.go(d, *ILEX, 30, 40, S("_ko3"))
    go(e.set_hour(d, S("_ko4"), 8), "ko_next")


def ran():
    e.run([f"loadstate {S('follow')}", f"w16 {e.s('gBattleMons') + 6:x} 999", "wait 2", f"savestate {S('_r1')}"])
    s = e.steps(S("_r1"), S("_r2"), [("DOWN", 2), ("RIGHT", 2), ("A", 4), ("wait", 200)])
    s = out_of_battle(s, "ran_field")
    s, t = home(s, "ran", 8)
    check("ran: home, and the GS BALL is still to use", has(t, "Perhaps at the next dawn…") and var(s, "VAR_AZALEA_TOWN_STATE") == 9
          and e.where(s)[0] == "IlexForest_hns" and not busy(s), e.where(s))


def lost():
    p = e.s("gPlayerParty")
    bm = e.s("gBattleMons")
    e.run([f"loadstate {S('follow')}"] + [f"w16 {p + 100 * i + 86:x} 0" for i in range(1, 6)] + [f"w16 {bm + 42:x} 1", f"w16 {bm + 4:x} 1", f"w16 {bm + 6:x} 1", f"w16 {bm + 10:x} 1", f"savestate {S('_l1')}"])
    s = S("_l1")
    for i in range(20):
        if e.where(s)[0] != "IlexForest_Past_hoenn":
            break
        e.run([f"loadstate {s}", f"w16nz {bm + 42:x} 1", "press A 4", "wait 200", f"savestate {S('_l2')}"])
        s = S("_l2")
    e.run([f"loadstate {s}"] + ["press B 4", "wait 60"] * 20 + [f"shot {OUT}/lost_a_00.png", f"savestate {S('lost')}"])
    s = S("lost")
    check("whited out: away from the forest, the journal's step gone, the GS BALL still to use",
          e.where(s)[0] not in ("IlexForest_Past_hoenn", "IlexForest_hns") and not flag(s, "FLAG_HOENN_PAST_INSIDE")
          and var(s, "VAR_AZALEA_TOWN_STATE") == 9, e.where(s))


def limited():
    """The ONE TYPE setting, as catch_limited_run.py pokes it (two bytes after autoRun + 3)."""
    k = "offsetof(struct SaveBlock3, challengeSettings.autoRun)"
    a = e.ptrs(S("follow"))[1] + pt.resolve(k)[k] + 4
    old = int(e.run([f"loadstate {S('follow')}", f"r8 {a:x}"])[0].split(": ")[1], 16)
    e.run([f"loadstate {S('follow')}", f"w8 {a:x} {(old & ~31) | 10}", "wait 2", f"savestate {S('_m1')}"])  # 10: TYPE_FIRE in the settings' list
    e.fight(S("_m1"), S("_m2"), rounds=8, hp=1)
    s = out_of_battle(S("_m2"), "limited_field")
    s, t = home(s, "limited", 16)
    check("a run that can't own it: KURT comes with HnS's lines, state 10", has(t, "the whole forest spun with it…", "The legends about that SHRINE")
          and not has(t, "at the next dawn") and var(s, "VAR_AZALEA_TOWN_STATE") == 10 and not busy(s), e.where(s))


def turns():
    for (x, y), script in sorted(TRAPS.items(), key=lambda t: t[1]):
        side = script.split("PastWrong")[1]
        if any(f"turns_{side}" in g for g in glob.glob(f"{OUT}/turns_{side}_*.png")):
            continue  # one tile of each
        want = re.search(r"PastWrong%s::\n\tsetvar VAR_0x8004, (\d+)\n\tsetvar VAR_0x8005, (\d+)" % side,
                         open(f"{ROOT}/data/scripts/hoenn_past_forest.inc").read())
        want = (int(want[1]), int(want[2]))
        # Stand at the clearing with the light at the stop nearest to it, then walk down the wrong path.
        # (Not beside it: the light would be in the way, and drift on.)
        dist = lambda i: max(abs(STOPS[i][0] - want[0]), abs(STOPS[i][1] - want[1]))
        near = min((i for i in range(1, len(STOPS)) if dist(i) > 5), key=dist)
        s = e.poke(S("trip"), S("_t1"), flags_on=[C["FLAG_HOENN_PAST_HALFWAY"]], vars_={C["VAR_HOENN_PAST_LIGHT"]: near})
        s = e.go(s, *PAST, *want, S("_t2"))
        # The wait: one frame in the middle of the warp makes a save state that doesn't load
        # (the emulator starts over, as if the game had crashed; it hadn't).
        keys = [{"U": "UP", "D": "DOWN", "L": "LEFT", "R": "RIGHT"}[k] for k in path(want, (x, y))]
        e.steps(s, S("_t3"), keys + [("wait", 4)], gap=2)
        before = var(S("_t3"), "VAR_HOENN_PAST_LIGHT")
        e.run([f"loadstate {S('_t3')}", "wait 200", f"savestate {S('_t4')}"])
        t = read(S("_t4"), S("_t5"), f"turns_{side}", 3)
        s = S("_t5")
        check(f"wrong turn {side}: back in the clearing", has(t, "You've come back to the last clearing.") and e.where(s)[1:3] == want
              and not busy(s) and var(s, "VAR_HOENN_PAST_LIGHT") == before, (e.where(s), "light", before))
        e.walk(s, S("_t6"), "DU")
        check(f"  and the light isn't lost", not busy(S("_t6")) or not has(read(S("_t6"), S("_t7"), "_t", 1), "The light is gone"))
    # Losing it: two stops on, then back the way you came.
    s = chase(S("trip"), S("_t8"), 3)
    e.walk(s, S("_t9"), path(e.where(s)[1:3], (8, 56), TRAPS))
    s = S("_t9")
    check("walk away and the light is lost", busy(s), e.where(s))
    e.run([f"loadstate {s}", "wait 60", f"savestate {S('_t10')}"])
    t = read(S("_t10"), S("_t11"), "turns_lost_a", 3)
    e.run([f"loadstate {S('_t11')}", "wait 200", f"savestate {S('_t12')}"])
    t += read(S("_t12"), S("turns_lost"), "turns_lost_b", 4)
    s = S("turns_lost")
    check("lost: back beside the carpenter, the light at its start", has(t, "back where you started.", "It always does.")
          and e.where(s)[1:3] == (12, 59) and var(s, "VAR_HOENN_PAST_LIGHT") == 0 and not busy(s), e.where(s))
    t = e.talk(s, S("_t13"), face="LEFT", presses=4, shots=f"{OUT}/turns_talk")
    check("the carpenter, talked to again", has(t, "The path's a liar."))
    s = chase(s, S("_t14"), 4)
    check("and you can follow it again", var(s, "VAR_HOENN_PAST_LIGHT") == 4 and not busy(s))
    # Save halfway there (START, SAVE from the bottom of the menu), switch off, continue.
    sav = f"{OUT}/turns.sav"
    if os.path.exists(sav):
        os.remove(sav)
    here = e.where(s)
    save_and_reload(s, sav, S("turns_reload"))
    r = S("turns_reload")
    check("save, switch off, continue: same spot, same stop", e.where(r)[:3] == here[:3] and var(r, "VAR_HOENN_PAST_LIGHT") == 4 and not busy(r), e.where(r))
    r = chase(r, S("_t15"), 6)
    check("and the light goes on", var(r, "VAR_HOENN_PAST_LIGHT") == 6 and not busy(r))
    e.run([f"loadstate {r}", f"shot {OUT}/turns_reload_00.png"])


def save_and_reload(state, sav, out):
    """The game's own save, onto a flash file, then a fresh start from it."""
    e.run([f"load {sav}", f"loadstate {state}", "press START 4", "wait 40"] +
          ["press UP 4", "wait 12"] * 3 + [f"shot {OUT}/_menu.png", "press A 4", "wait 90"] + ["press A 4", "wait 120"] * 8 + ["wait 300", f"shot {OUT}/_saved.png"])
    e.run([f"load {sav}", "wait 300", "mash START 6 40", "mash A 2 60", "wait 300"] + ["press B 4", "wait 60"] * 4 + [f"shot {OUT}/_cont.png", f"savestate {out}"])


def before():
    b = S("base") if os.path.exists(S("base")) else base()
    house = pt.map_id("MAP_AZALEA_TOWN_KURTS_HOUSE_HNS")
    t = pt.talk_to(e, b, "AzaleaTown_KurtsHouse_hns", "PangeaKurt", S("_b1"), presses=8, shots=f"{OUT}/before_kurt")
    check("KURT's hint", has(t, "the shrine is only half here.", "He always went to see it at dawn."), t)
    # The call: every other one is off, since only its own condition is met here.
    s = e.poke(b, S("_b2"), flags_on=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_HOENN_NEIGHBOR_PHONE_LYRA"]])
    s = e.go(s, *pt.map_id("MAP_NEW_BARK_TOWN_HNS"), 12, 12, S("_b3"))
    got = []
    for i in range(10):
        e.run([f"loadstate {s}", f"w16 {e.s('sEventCallGap'):x} 0", f"savestate {S('_b4')}"])
        got += e.walk_read(S("_b4"), S("_b5"), "LRLRLRLR", shots=f"{OUT}/before_call{i}", after=10)
        s = S("_b5")
        if flag(s, "FLAG_HOENN_CALL_PAST_FOREST"):
            break
    check("the call", has(got, "shrine has started to glow!", "happen there at dawn."), got[-3:])
    # A save that was done with CELEBI before all this.
    s = e.poke(b, S("_b6"), vars_={C["VAR_AZALEA_TOWN_STATE"]: 10})
    n, t = shrine(s, "before_old", n=4)
    e.run([f"loadstate {n}"] + ["press B 4", "wait 70"] * 4 + [f"savestate {n}"])  # the last A may have opened it again
    check("an old save at state 10: the shrine is just a shrine", has(t, "honor of the forest") and not has(t, "GS BALL") and not busy(n), t)


def journal():
    row = [x["key"] for x in json.load(open(f"{ROOT}/data/hoenn/journal.json"))["entries"] if x["page"] == "johto"].index("CELEBI_OFFERINGS")
    gear = [2194, 582, 606, C["FLAG_HOENN_GOT_SEEKERS_JOURNAL"]]  # the POKéGEAR, as journal_wallpaper_test.py
    three = [C["FLAG_HOENN_FOREST_OFFERING_ILEX"] + i for i in range(3)]
    keys = lambda seq, gap=20: sum([[f"press {k} 4", f"wait {gap}"] for k in seq], [])
    for name, state, on, off, v in [("1_berries", "base", three, [C["FLAG_HOENN_SHRINE_OFFERED"]], 7),
                                    ("2_laid", "base", three, [], 9), ("3_inside", "trip", [], [], 9),
                                    ("4_done", "base", [C["FLAG_HOENN_PAST_FOREST_DONE"]], [], 10), ("5_old_save", "base", [], [], 10)]:
        s = e.poke(S(state), S("_j"), flags_on=gear + on, flags_off=off, vars_={C["VAR_AZALEA_TOWN_STATE"]: v})
        e.run([f"loadstate {s}"] + keys(["B", "B", "B"]) + ["wait 30"] +
              keys(["START", "DOWN", "DOWN", "A"]) + ["wait 150"] + keys(["DOWN"] * 4) + keys(["A"]) + ["wait 120"] + keys(["R"], 90) +
              keys(["DOWN"] * row, 8) + ["wait 30"] + keys(["A"], 60) + [f"shot {OUT}/journal_{name}_read.png"])


def pangea():
    b = S("base")
    # Open, no CELEBI yet, the GS BALL still to use: the trip to the past, not "it's waiting for a CELEBI".
    s = e.poke(b, S("_p1"), flags_on=[C["FLAG_HOENN_PANGEA_DEBUG_UNLOCK"]])
    n, t = shrine(s, "pangea_first", n=8)
    check("PANGEA open, state 9: the GS BALL comes first", has(t, "It looks like the GS BALL would fit"), t)
    read(n, S("_p2"), "pangea_a", 10, 90)
    check("  and it takes you to the old forest", e.where(S("_p2"))[0] == "IlexForest_Past_hoenn", e.where(S("_p2")))
    # Night, state 9, no CELEBI: it waits.
    n, t = shrine(e.set_hour(s, S("_p3"), 22), "pangea_night", n=4)
    check("  at night it waits for dawn", has(t, "waiting for first light."), t)
    # The CELEBI caught in the past, in the party: the same shrine now leads to PANGEA.
    c = f"{os.path.dirname(OUT)}/pf_caught/caught.ss" if not os.path.exists(S("caught")) else S("caught")
    s = e.poke(c, S("_p4"), flags_on=[C["FLAG_HOENN_PANGEA_DEBUG_UNLOCK"]])
    n, t = shrine(s, "pangea_then", n=6)
    read(n, S("_p5"), "pangea_b", 12, 120)
    check("PANGEA open and your CELEBI with you: the way there", e.where(S("_p5"))[0].startswith("Pangea"), (e.where(S("_p5")), t))


def sheet(part):
    shots = [f for f in sorted(glob.glob(f"{OUT}/{part}_*.png"))]
    if not shots:
        return
    cols = 6
    im = Image.new("RGB", (cols * 244, (len(shots) + cols - 1) // cols * 164))
    for i, f in enumerate(shots):
        im.paste(Image.open(f).convert("RGB"), (i % cols * 244, i // cols * 164))
    im.save(f"{OUT}/{part}.png")


for p in PARTS:
    print("==", p, flush=True)
    for f in glob.glob(f"{OUT}/{p}_*.png"):
        os.remove(f)
    globals()[p]()
    sheet(p)
print("FAILED: " + ", ".join(fails) if fails else "all good")
sys.exit(bool(fails))
