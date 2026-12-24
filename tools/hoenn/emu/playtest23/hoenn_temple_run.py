"""2.3 H76: the MANAPHY temple (src/hoenn_stories_temple.c, data/scripts/hoenn_stories_temple.inc).
Run from a copy of ~/emu, like hoenn_orbs_run.py (whose helpers it borrows):
    python3 .../playtest23/hoenn_temple_run.py [begin|door|streams|crown|full|after|call|all]
begin    the day the ORB story ends (nothing yet), the crew, RIPTIDE's invitation
door     ROUTE 129 by day and at night, the door both ways, up into the hall, the carvings
streams  from the hall to the crown and back, on foot, along the streams
crown    the scene from every tile you can talk from; the EGG and its moves; it hatches; RIPTIDE is gone after
full     no room for the EGG, saved and reloaded, back with room
after    the door for good, leaving after the EGG, ARCHIE, RIPTIDE meets MANAPHY from three sides
call     BRENDAN
Screenshots go in ./orbs/."""
import json, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "../.."))
import hoenn_orbs_run as R
import hoenn_sky_run as Q
import mon
import pt
from draw_sea_temple import NAMES
from hoenn_orbs_run import E, C, OUT, FAIL, at, check, finish, idle, poke, shot, talk_at
from hoenn_sky_run import has, party
from pt import resolve

F = ["TEMPLE_TOLD_CREW", "TEMPLE_TOLD_RIPTIDE", "TEMPLE_CRADLE_OPEN", "TEMPLE_GOT_EGG", "TEMPLE_TOLD_ARCHIE",
     "TEMPLE_PRINCE_SHOWN", "HIDE_TEMPLE_LIGHT", "HIDE_TEMPLE_RIPTIDE", "HIDE_HIDEOUT_RIPTIDE", "DAILY_ORBS_OVER", "CALL_TEMPLE"]
K = resolve(*["FLAG_HOENN_" + f for f in F])
MANAPHY, TAIL_GLOW, HEART_SWAP = 490, 294, 391
HALL, STREAMS, CRADLE = "SeaTemple_Hall_hoenn", "SeaTemple_Streams_hoenn", "SeaTemple_Cradle_hoenn"


def k(n): return K["FLAG_HOENN_" + n]


def temple(*flags, hour=22):
    return R.base(6, on=[R.fl("REWARDED"), R.fl("TOLD_CREW"), *[k("TEMPLE_" + f) for f in flags]], hour=hour)


def begin():
    s = temple()
    st, t = talk_at(poke(s, "b0", flags_on=[k("DAILY_ORBS_OVER")]), "Route124", 60, 39, "UP", "today")
    check("the day it ended: the usual words", has(t, "watching the water"))
    st, t = talk_at(s, "AquaHideout_1F", 15, 10, "UP", "early")
    check("RIPTIDE before the crew: the shell", has(t, "gave me a shell"))
    st, t = talk_at(s, "Route124", 60, 39, "UP", "crew")
    check("the crew: a second shrine", has(t, "only if you go too") and E.getflag(st, k("TEMPLE_TOLD_CREW")))
    t = E.talk(st, f"{OUT}/crew2.ss", presses=2)
    check("again: only the ask", has(t, "asking to go down") and not has(t, "echo"))
    st, t = talk_at(st, "AquaHideout_1F", 15, 10, "UP", "invite", presses=8)
    check("RIPTIDE's invitation", has(t, "say something") and E.getflag(st, k("TEMPLE_TOLD_RIPTIDE")))
    g = at(st, "AquaHideout_1F", 15, 12, "gone")
    check("RIPTIDE has left the hideout", E.getflag(g, k("HIDE_HIDEOUT_RIPTIDE")) and not E.getflag(g, k("HIDE_TEMPLE_RIPTIDE")))
    shot(g, "hideout_gone")


def door():
    for tag, hour in (("day", 12), ("night", 22)):
        s = temple("TOLD_CREW", "TOLD_RIPTIDE", hour=hour)
        g = at(s, "Route129", 44, 24, "sea" + tag)
        shot(g, "sea_" + tag)
        check(f"{tag}: the light is {'on' if tag == 'night' else 'off'}", E.getflag(g, k("HIDE_TEMPLE_LIGHT")) == (tag == "day"))
        g = at(s, "Underwater_Route129", 32, 22, "floor" + tag)
        shot(g, "floor_" + tag)
        out = f"{OUT}/door{tag}.ss"
        if tag == "day":
            t = E.talk(g, out, face="UP", presses=1, shots=f"{OUT}/doorday")
            check("day: smooth stone", has(t, "swear there was a door"))
        E.run([f"loadstate {g}", "wait 20", "press UP 16", "wait 20", "press UP 16", "wait 240", f"savestate {out}"])
        check(f"{tag}: the door", E.where(out)[0] == ("Underwater_SeaTemple_hoenn" if tag == "night" else "Underwater_Route129"))
    shot(out, "cave")
    up = f"{OUT}/up.ss"
    E.run([f"loadstate {out}", "wait 30", "press UP 16", "wait 30", "press B 4", "wait 90", "press A 4", "wait 60",
           "press A 4", "wait 400", f"savestate {up}"])
    check("up into the hall", E.where(up)[0] == HALL)
    shot(up, "hall_up")
    down = f"{OUT}/down.ss"
    E.run([f"loadstate {up}", "wait 30", "press A 4", "wait 90", "press A 4", "wait 60", "press A 4", "wait 60",
           "press A 4", "wait 400", f"savestate {down}"])
    check("DIVE from the pool, back to the cave", E.where(down)[0] == "Underwater_SeaTemple_hoenn")
    E.run([f"loadstate {out}", "wait 30", "press DOWN 16", "wait 30", "press DOWN 16", "wait 240", f"savestate {OUT}/back.ss"])
    check("back out, in front of the door", E.where(f"{OUT}/back.ss")[:3] == ("Underwater_Route129", 32, 22))
    for x, tag, words in ((7, "wave", "calms the waves"), (12, "crownsign", "find the way out")):
        st, t = talk_at(s, HALL, x, 2, "UP", tag, presses=2)
        check(f"carving: {tag}", has(t, words))
    st, t = talk_at(poke(s, "nk", flags_off=[k("TEMPLE_TOLD_CREW"), k("TEMPLE_TOLD_RIPTIDE")]), "Underwater_Route129", 32, 22, "UP", "nocrew", presses=1)
    check("before the story: just a wall", not has(t, "stone"))


def stream_path(start, goal):
    lay = next(x for x in json.load(open(os.path.join(R.ROOT, "data/layouts/layouts.json")))["layouts"]
               if x.get("id") == "LAYOUT_SEA_TEMPLE_STREAMS_HOENN")
    w = lay["width"]
    b = struct.unpack(f"<{w * lay['height']}H", open(os.path.join(R.ROOT, lay["blockdata_filepath"]), "rb").read())
    flow = {v: {">": (1, 0), "<": (-1, 0), "^": (0, -1), "v": (0, 1)}[n[6]] for n, v in NAMES.items() if n.startswith("stream")}

    def free(x, y): return 0 <= y < lay["height"] and not b[y * w + x] & 0xC00

    def slide(x, y):
        while (d := flow.get(b[y * w + x] & 0x3FF)) and free(x + d[0], y + d[1]):
            x, y = x + d[0], y + d[1]
        return x, y
    prev, q = {start: None}, [start]
    for c in q:
        for key, (dx, dy) in dict(U=(0, -1), D=(0, 1), L=(-1, 0), R=(1, 0)).items():
            if free(c[0] + dx, c[1] + dy) and (n := slide(c[0] + dx, c[1] + dy)) not in prev:
                prev[n] = (c, key)
                q.append(n)
    path, c = [], goal
    while prev.get(c):
        c, key = prev[c]
        path.append((key, c))
    return path[::-1]


def streams():
    s = temple("TOLD_CREW", "TOLD_RIPTIDE")
    out = f"{OUT}/st0.ss"
    E.run([f"loadstate {at(s, HALL, 9, 3, 'sg')}", "press UP 16", "wait 20", "press UP 16", "wait 240", f"savestate {out}"])
    check("the hall's arch", E.where(out)[0] == STREAMS)
    shot(out, "streams_in")
    for tag, goal, to in (("in", (15, 1), CRADLE), ("out", (6, 15), HALL)):
        g = out
        start = E.where(g)[1:3]
        p = stream_path(start, goal)
        print(f"     {tag}: {start}, {len(p)} presses,", "".join(a for a, _ in p))
        check(f"streams {tag}: there's a way", len(p) > 0)
        out = R.drive(g, p, f"{OUT}/st{tag}.ss")
        if E.where(out)[0] == STREAMS and tag == "out":  # on the mat: step off it, south
            E.run([f"loadstate {out}", "press DOWN 16", "wait 200", f"savestate {out}"])
        E.run([f"loadstate {out}", "wait 120", f"savestate {out}"])
        check(f"streams {tag}: through", E.where(out)[0] == to)
        shot(out, "streams_to_" + tag)
        if tag == "in":
            E.run([f"loadstate {out}", "press DOWN 16", "wait 30", "press DOWN 16", "wait 240", f"savestate {out}"])
            check("back through the mat", E.where(out)[0] == STREAMS)
    g = at(s, STREAMS, 10, 10, "ride")  # a picture of a ride with a follower
    shot(g, "stream_still")
    E.run([f"loadstate {g}", "press DOWN 16", "wait 20", "press DOWN 6"] + sum([["wait 14", f"shot {OUT}/ride{i}.png"] for i in range(4)], []))


def fill_party(state, name, size):
    """`size` Pokémon: copies of the first one, and nothing after them (the game counts the slots itself)."""
    out, base = f"{OUT}/{name}.ss", E.s("gPlayerParty")
    words = E.read_words(state, base, 25)
    E.run([f"loadstate {state}"] + [f"w32 {base + 100 * i + 4 * j:x} {w}" for i in range(1, 6) for j, w in enumerate(words if i < size else [0] * 25)]
          + [f"w8 {E.s('gPlayerPartyCount'):x} {size}", "wait 2", f"savestate {out}"])
    return out


def egg(state):
    n = E.read_words(state, E.s("gPlayerPartyCount") & ~3, 1)[0] >> 8 * (E.s("gPlayerPartyCount") & 3) & 0xFF
    subs = mon.read_mon(E, state, n - 1)[3]
    return struct.unpack_from("<H", subs[0], 0)[0] & 0x7FF, [v & 0x7FF for v in struct.unpack_from("<4H", subs[1], 0)], n


def crown():
    s = fill_party(temple("TOLD_CREW", "TOLD_RIPTIDE"), "one", 1)
    shot(at(s, CRADLE, 8, 9, "cg"), "cradle")
    for tag, x, y, face in (("below", 8, 6, "UP"), ("left", 7, 5, "RIGHT"), ("right", 9, 5, "LEFT"), ("dais", 8, 4, "UP")):
        g = at(s, CRADLE, x, y, tag + "g")
        out = f"{OUT}/{tag}.ss"
        key = dict(UP="UP", LEFT="LEFT", RIGHT="RIGHT")[face]
        n = 46
        E.run([f"loadstate {g}", f"press {key} 4", "wait 20"]
              + sum([["press A 4", "wait 70", f"shot {OUT}/{tag}{i:02d}.png"] for i in range(n)], []) + [f"savestate {out}"])
        finish(out)
        sp, moves, size = egg(out)
        print("    ", tag, E.where(out), sp, moves, size)
        check(f"{tag}: the EGG", E.getflag(out, k("TEMPLE_GOT_EGG")) and sp == MANAPHY and TAIL_GLOW in moves and HEART_SWAP in moves)
        check(f"{tag}: in front of the crown", E.where(out)[1:3] == (8, 4))
        shot(out, f"{tag}_after")
    # Hatch it: no cycles left, then walk until it does.
    hatch = f"{OUT}/hatch.ss"
    mon.set_friendship(E, at(out, CRADLE, 8, 9, "hg"), hatch, 1, 0)
    E.run([f"loadstate {hatch}", "wait 10"] + ["press LEFT 16", "wait 4", "press RIGHT 16", "wait 4", "press B 4", "wait 4"] * 140
          + sum([[f"shot {OUT}/hatch{i}.png", "press A 4", "wait 200"] for i in range(5)], []) + ["press B 4", "wait 200"] * 4 + [f"savestate {hatch}"])
    subs = mon.read_mon(E, hatch, 1)[3]
    sp, moves = struct.unpack_from("<H", subs[0], 0)[0] & 0x7FF, [v & 0x7FF for v in struct.unpack_from("<4H", subs[1], 0)]
    is_egg = struct.unpack_from("<I", subs[3], 4)[0] >> 30 & 1
    print("     hatched:", sp, moves, "still an EGG" if is_egg else "")
    check("it hatches into MANAPHY", sp == MANAPHY and not is_egg and HEART_SWAP in moves)
    t = E.talk(out, f"{OUT}/again.ss", face="UP", presses=2)
    check("the crown again: leave it", has(t, "Leave the crown"))
    g = at(out, CRADLE, 8, 9, "later")
    check("RIPTIDE went home", E.getflag(g, k("HIDE_TEMPLE_RIPTIDE")) and not E.getflag(g, k("HIDE_HIDEOUT_RIPTIDE")))


def full():
    s = fill_party(temple("TOLD_CREW", "TOLD_RIPTIDE"), "six", 6)
    st, t = talk_at(s, CRADLE, 8, 6, "UP", "noroom", presses=14)
    check("no room: RIPTIDE keeps watch", has(t, "free hand") and E.getflag(st, k("TEMPLE_CRADLE_OPEN"))
          and not E.getflag(st, k("TEMPLE_GOT_EGG")))
    shot(st, "noroom_after")
    g = at(st, CRADLE, 8, 8, "wait")
    shot(g, "cradle_waiting")
    check("a day later, still there", not E.getflag(g, k("HIDE_TEMPLE_RIPTIDE")))
    st, t = talk_at(fill_party(st, "five", 5), CRADLE, 7, 6, "UP", "room", presses=10)
    check("with room: the EGG", has(t, "Both hands") and E.getflag(st, k("TEMPLE_GOT_EGG")) and egg(st)[0] == MANAPHY)


def after():
    s = temple("TOLD_CREW", "TOLD_RIPTIDE", "CRADLE_OPEN", "GOT_EGG")
    g = at(s, "Underwater_SeaTemple_hoenn", 9, 7, "leave")
    E.run([f"loadstate {g}", "press DOWN 16", "wait 30", "press DOWN 16", "wait 240", f"savestate {OUT}/left.ss"])
    check("the way out after the EGG", E.where(f"{OUT}/left.ss")[:3] == ("Underwater_Route129", 32, 22))
    t = E.talk(f"{OUT}/left.ss", f"{OUT}/left2.ss", face="UP", presses=1, shots=f"{OUT}/doorafter")
    check("the door doesn't open again", has(t, "keeping its breath"))
    st, t = talk_at(s, "Route124", 60, 39, "UP", "crewafter")
    check("the crew: the usual words", has(t, "watching the water"))
    m = json.load(open(os.path.join(R.ROOT, "data/maps/AquaHideout_B1F/map.json")))
    a = next(o for o in m["object_events"] if o["script"] == "HoennSeek_EventScript_Archie")
    walls = pt.grid("AquaHideout_B1F")
    x, y, face = next((a["x"] + dx, a["y"] + dy, f) for dx, dy, f in ((0, 1, "UP"), (1, 0, "LEFT"), (-1, 0, "RIGHT"), (0, -1, "DOWN"))
                      if walls[a["y"] + dy][a["x"] + dx] == ".")
    st, t = talk_at(s, "AquaHideout_B1F", x, y, face, "archie")
    check("ARCHIE", has(t, "Best report") and E.getflag(st, k("TEMPLE_TOLD_ARCHIE")))
    t = E.talk(st, f"{OUT}/archie2.ss", presses=2)
    check("ARCHIE says it once", len(t) > 0 and not has(t, "Best report"))
    st, t = talk_at(s, "AquaHideout_1F", 15, 10, "UP", "noprince")
    check("RIPTIDE without MANAPHY: the shell", has(t, "gave me a shell"))
    p = party(s, "mp", s1=MANAPHY)
    for tag, x, y, face in (("prince", 15, 10, "UP"), ("princel", 14, 9, "RIGHT"), ("princer", 16, 9, "LEFT")):
        st, t = talk_at(p, "AquaHideout_1F", x, y, face, tag, presses=6)
        check(f"{tag}: Your Highness", has(t, "Your Highness") and has(t, "salt water") and E.getflag(st, k("TEMPLE_PRINCE_SHOWN")))
    t = E.talk(st, f"{OUT}/prince2.ss", presses=2)
    check("once", has(t, "shell") and not has(t, "Highness"))


def call():
    names = set()
    for f in os.listdir(os.path.join(R.ROOT, "include/constants")):
        if f.startswith("hoenn"):
            names |= set(re.findall(r"FLAG_HOENN_CALL_\w+", open(os.path.join(R.ROOT, "include/constants", f)).read()))
    done = [v for n, v in resolve(*sorted(names)).items() if v and n != "FLAG_HOENN_CALL_TEMPLE"]
    s = poke(temple("TOLD_CREW", "TOLD_RIPTIDE", "GOT_EGG", hour=12), "cp", flags_on=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_HOENN_BM_PHONE"], *done])
    g, out, t = at(s, "LittlerootTown", 10, 10, "callg"), f"{OUT}/tcall.ss", []
    for _ in range(4):
        t += E.walk_read(g, out, "LLLRRR" * 14, shots=f"{OUT}/tcall", after=8)
        g = out
        if E.getflag(out, k("CALL_TEMPLE")):
            break
    print("    ", t)
    check("BRENDAN's call", E.getflag(out, k("CALL_TEMPLE")) and has(t, "WAILMER"))


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    every = dict(begin=begin, door=door, streams=streams, crown=crown, full=full, after=after, call=call)
    for name in (every if sys.argv[1:] in ([], ["all"]) else sys.argv[1:]):
        print("----", name)
        every[name]()
    print("FAILED: " + "; ".join(FAIL) if FAIL else "all OK")
    sys.exit(bool(FAIL))
