"""2.3 stories, the sea (H10-H17). Run from ~/emu after tools/hoenn/emu/setup.sh:
    python3 .../playtest23/hoenn_stories_sea_run.py [salvage|peeko|sail|rafts|bottles|crates|derby|passenger|calls|odd|all]
Each story starts from its own base save, so they can run side by side in copies of ~/emu.
H16 STERN too early -> asks -> plate, engine, log on the seafloor -> tooth or scale -> the sub is gone.
H13 BRINEY asks -> the first hop, the end of each beach, the nest from the water -> TM and MYSTIC WATER.
H14 three parts -> the storm voyage to PACIFIDLOG -> the four-stop menu, there and back.
H15 the three rafts, each solved from the water -> the deck is gone -> the girl's WAILMER DOLL.
H10 five bottles -> the castaway with none, some, all -> DEWFORD.
H11 the map bought, a crate opened, the last crate. H12 wrong species, wrong route, small, win, over.
H17 the list, the bell at night (nobody by day), the chest.
Screenshots + log in ./sea/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to, SB2_ENCRYPTION_KEY
from hoenn_items import item_ids
from mon import read_mon, OFF

OUT = "sea"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
FL = """SALVAGE_TOLD SALVAGE_PLATE SALVAGE_ENGINE SALVAGE_LOG SALVAGE_DONE PEEKO_TOLD PEEKO_104 PEEKO_106 PEEKO_FOUND
PEEKO_DONE SAIL_TOLD SAIL_TIMBER SAIL_CLOTH SAIL_RUDDER SAIL_DONE RAFTS_TOLD RAFT_AZURILL RAFT_FISHER RAFT_KID RAFT_ROD
RAFTS_DONE NOTE_1 NOTE_2 NOTE_3 NOTE_4 NOTE_5 CASTAWAY_MET CASTAWAY_DONE DIVE_MAP CRATE_1 CRATE_2 CRATE_3 CRATE_4 CRATE_5
DERBY_TOLD DERBY_WON WEEKLY_DERBY PASSENGER_READ PASSENGER_BELL PASSENGER_CHEST CALL_PEEKO CALL_SAIL CALL_BOTTLE CALL_LIST
AQUA_DONE BM_PHONE""".split()
C = resolve(*["FLAG_HOENN_" + f for f in FL], "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT", "VAR_BRINEY_LOCATION",
            "VAR_HOENN_WEEK_SEEN", "FLAG_RECEIVED_OLD_ROD", "FLAG_RECEIVED_SECRET_POWER", "FLAG_VISITED_DEWFORD_TOWN")
C.update(item_ids("ITEM_DEEP_SEA_TOOTH", "ITEM_DEEP_SEA_SCALE", "ITEM_TM101", "ITEM_MYSTIC_WATER", "ITEM_TM113",
                  "ITEM_BIG_PEARL", "ITEM_FOCUS_SASH", "ITEM_POWER_BELT", "ITEM_REAPER_CLOTH", "ITEM_TM103"))
F = lambda n: C["FLAG_HOENN_" + n]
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


def at(state, mapname, x, y, name):
    g, n = map_of(mapname)
    return E.go(state, g, n, x, y, f"{OUT}/{name}.ss")


def base(day="WED", hour=12):
    s = E.start_clock(E.menu("pt/birch1.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.poke(s, f"{OUT}/_2.ss", flags_on=[C["FLAG_DISABLE_TRAINERS"]], flags_off=[0x1F3],
               vars_={C["VAR_REPEL_STEP_COUNT"]: 250})
    s = E.set_weekday(s, f"{OUT}/_3w.ss", day)
    return E.set_hour(s, f"{OUT}/_3.ss", hour)


def talk_at(s, mapname, x, y, face, tag, presses=8, keys=None):
    g = at(s, mapname, x, y, tag + "g")
    t = E.talk(g, f"{OUT}/{tag}.ss", face=face, presses=presses, shots=f"{OUT}/{tag}", keys=keys)
    show(tag, t)
    return settle(f"{OUT}/{tag}.ss", tries=12), t


def shot(st, name, cmds=(), frames=30):
    E.run([f"loadstate {st}"] + list(cmds) + [f"wait {frames}", f"shot {OUT}/{name}.png"])


def pk(st, name, on=(), off=(), **vars_):
    return E.poke(st, f"{OUT}/{name}.ss", flags_on=[C.get("FLAG_HOENN_" + f, C.get(f)) for f in on],
                  flags_off=[F(f) for f in off], vars_={C[k]: v for k, v in vars_.items()})


def has(t, *words):
    return all(any(w in x.replace("’", "'") for x in t) for w in words)


def got(st, *flags):
    return all(E.getflag(st, F(f)) for f in flags)


def money(st, name, amount=50000):
    """Set the player's money (SB1 +0x494, stored XOR SaveBlock2's encryption key)."""
    sb1, _ = E.ptrs(st)
    sb2 = E._sb2(st)
    key = E.read_words(st, sb2 + SB2_ENCRYPTION_KEY, 1)[0]
    out = f"{OUT}/{name}.ss"
    E.run([f"loadstate {st}", f"w32 {sb1 + 0x494:x} {amount ^ key}", f"savestate {out}"])
    return out


def salvage():
    s = base()
    st, t = talk_at(s, "SlateportCity_SternsShipyard_1F", 8, 10, "UP", "s0")
    check("STERN before AQUA's quest: nobody knows where it is", has(t, "bottom of the sea") and not got(st, "SALVAGE_TOLD"))
    st = pk(st, "s1p", ["AQUA_DONE"])
    st, t = talk_at(st, "SlateportCity_SternsShipyard_1F", 8, 10, "UP", "s1")
    check("STERN asks (TOLD)", got(st, "SALVAGE_TOLD"))
    a, t = talk_at(st, "Route128", 41, 21, "LEFT", "s2")
    check("AQUA's diver says where", has(t, "west", "north end"))
    dry, t = talk_at(st, "SlateportCity_SternsShipyard_1F", 8, 10, "UP", "s2b")
    check("STERN lists what's missing", has(t, "hull plate", "The engine", "the log"))
    # Closing menus with B underwater asks to surface, so each dive starts from the shipyard's state.
    st, t = talk_at(dry, "Underwater_Route128", 26, 22, "UP", "s3")
    check("the plate", got(st, "SALVAGE_PLATE"))
    st, t = talk_at(pk(dry, "s4p", ["SALVAGE_PLATE"]), "Underwater_Route128", 48, 14, "UP", "s4")
    check("the engine", got(st, "SALVAGE_ENGINE"))
    st, t = talk_at(pk(dry, "s5p", ["SALVAGE_PLATE", "SALVAGE_ENGINE"]), "Underwater_SeafloorCavern", 6, 5, "UP", "s5")
    check("the log, and that's everything", got(st, "SALVAGE_LOG") and has(t, "everything"))
    dry = pk(dry, "s6p", ["SALVAGE_PLATE", "SALVAGE_ENGINE", "SALVAGE_LOG"])
    a, t = talk_at(dry, "Underwater_SeafloorCavern", 6, 5, "UP", "s6")
    check("the sub is empty now", has(t, "nothing else aboard"))
    st = pk(dry, "s7p", ["SAIL_TOLD"])
    g = at(st, "SlateportCity_SternsShipyard_1F", 8, 10, "s7g")
    t = E.talk(g, f"{OUT}/s7.ss", face="UP", keys=["A"] * 11 + ["DOWN"] + ["A"] * 16, shots=f"{OUT}/s7")
    show("s7", t)
    st = settle(f"{OUT}/s7.ss", 12)
    check("STERN: one of the two, DONE", got(st, "SALVAGE_DONE")
          and E.has_item(st, C["ITEM_DEEP_SEA_TOOTH"]) != E.has_item(st, C["ITEM_DEEP_SEA_SCALE"]))
    check("...and the rudder in the same talk", got(st, "SAIL_RUDDER"))
    shot(at(st, "Underwater_SeafloorCavern", 6, 7, "s8"), "sub_gone")


def peeko():
    s = base()
    st, t = talk_at(s, "Route104_MrBrineysHouse", 5, 4, "UP", "p0", keys=["A"] * 6 + ["B"] * 6)
    check("BRINEY asks (TOLD)", got(st, "PEEKO_TOLD"))
    check("no LETTER, no GOODS", not has(t, "LETTER"))
    g = at(st, "Route104", 16, 57, "p1g")
    shot(g, "peeko_beach")
    w = E.walk(g, f"{OUT}/p1w.ss", "UU")
    shot(w, "peeko_hop", frames=200)
    for n, m, flag in (("p2", "Route104", "PEEKO_104"), ("p3", "Route106", "PEEKO_106")):
        st = follow(st, m, n, flag)
        check(f"{m}: PEEKO flies on ({flag})", got(st, flag))
    g = at(st, "DewfordTown", 12, 4, "p4g")
    shot(g, "nest")
    st, t = talk_at(st, "DewfordTown", 12, 4, "RIGHT", "p4")
    check("the nest, from the water", got(st, "PEEKO_FOUND"))
    st, t = talk_at(st, "Route104_MrBrineysHouse", 5, 4, "UP", "p5", presses=14)
    check("BRINEY: TM, MYSTIC WATER, DONE", got(st, "PEEKO_DONE") and E.has_item(st, C["ITEM_TM101"])
          and E.has_item(st, C["ITEM_MYSTIC_WATER"]))
    shot(at(st, "Route104_MrBrineysHouse", 6, 5, "p6"), "peeko_home")


def follow(st, mapname, tag, flag):
    """Walk after PEEKO to the end of a map's trail: a few steps toward it, wait for its hop, again."""
    import collections, json
    from pt import grid
    paths = json.load(open(os.path.join(HERE, "../../../../data/hoenn/light_paths.json")))["paths"]
    p = next(x for x in paths if x["map"] == mapname and x["name"].startswith("PEEKO"))
    g, (sx, sy), (ex, ey) = grid(mapname), p["start"], p["end"]
    start = next((sx + dx, sy + dy) for dx, dy in ((0, 1), (1, 0), (-1, 0), (0, -1)) if g[sy + dy][sx + dx] == ".")
    cur = settle(E.steps(at(st, mapname, *start, tag + "g"), f"{OUT}/{tag}_0.ss", [("wait", 200)]))
    for i in range(1, 30):
        _, x, y, _ = E.where(cur)
        prev, q, c = {(x, y): None}, collections.deque([(x, y)]), (x, y)
        while q:
            c = q.popleft()
            if abs(c[0] - ex) + abs(c[1] - ey) <= 1:
                break
            for d, (dx, dy) in ({"D": (0, 1), "R": (1, 0), "U": (0, -1), "L": (-1, 0)}).items():
                n = (c[0] + dx, c[1] + dy)
                if n not in prev and 0 <= n[1] < len(g) and 0 <= n[0] < len(g[0]) and g[n[1]][n[0]] == ".":
                    prev[n] = (c, d)
                    q.append(n)
        path = ""
        while prev[c]:
            c, d = prev[c]
            path = d + path
        nxt = f"{OUT}/{tag}_{i}.ss"
        E.walk(cur, nxt, path[:3])
        E.steps(nxt, nxt, [("wait", 160)])
        cur = nxt
        if E.getflag(cur, F(flag)) or not path:
            break
    print("   at", E.where(cur), "after", i)
    shot(cur, tag + "_end")
    return settle(cur, 12)


def sail():
    s = base()
    st = pk(s, "v0p", ["PEEKO_TOLD", "PEEKO_104", "PEEKO_106", "PEEKO_FOUND", "PEEKO_DONE", "SALVAGE_DONE"])
    st = money(st, "v0m")
    st, t = talk_at(st, "Route104_MrBrineysHouse", 5, 4, "UP", "v0", keys=["A"] * 9 + ["B"] * 5)
    check("BRINEY asks for three parts", got(st, "SAIL_TOLD"))
    # A lift to DEWFORD, and home again
    a = at(st, "Route104_MrBrineysHouse", 5, 4, "v1g")
    E.talk(a, f"{OUT}/v1.ss", face="UP", presses=9)
    E.steps(f"{OUT}/v1.ss", f"{OUT}/v1b.ss", [("wait", 1500)])
    a = settle(f"{OUT}/v1b.ss", 12)
    check("the lift to DEWFORD", E.where(a)[0] == "DewfordTown")
    shot(a, "sail_dewford")
    a, t = talk_at(st, "PetalburgWoods", 22, 25, "DOWN", "v2")
    shot(f"{OUT}/v2g.ss", "timber")
    check("the timber needs CUT", has(t, "CUT") )
    timber = got(a, "SAIL_TIMBER")
    print("   timber cut with this party:", timber)
    st = a
    t = talk_to(E, st, "SlateportCity", "DecorClerk", f"{OUT}/v3.ss", presses=9, shots=f"{OUT}/v3")
    show("v3", t)
    st = settle(f"{OUT}/v3.ss", 12)
    check("sailcloth from the stall", got(st, "SAIL_CLOTH"))
    st, t = talk_at(st, "SlateportCity_SternsShipyard_1F", 8, 10, "UP", "v4")
    check("the rudder from STERN", got(st, "SAIL_RUDDER"))
    a, t = talk_at(pk(st, "v4p", off=["SAIL_TIMBER"]), "Route104_MrBrineysHouse", 5, 4, "UP", "v5", keys=["A"] * 4 + ["B"] * 4)
    check("BRINEY says what's missing", has(t, "Timber, from the tree") and not has(t, "A rudder from"))
    st = pk(st, "v6p", ["SAIL_TIMBER"])
    g = at(st, "Route104_MrBrineysHouse", 5, 4, "v6g")
    E.talk(g, f"{OUT}/v6.ss", face="UP", presses=7)
    cur = f"{OUT}/v6.ss"
    for i in range(40):
        nxt = f"{OUT}/v6_{i}.ss"
        E.steps(cur, nxt, [("wait", 90), ("shot", f"{OUT}/voyage_{i:02d}.png"), ("A", 4), ("wait", 30)])
        cur = nxt
        if E.where(cur)[0] == "PacifidlogTown":
            break
    texts = E.talk(cur, f"{OUT}/v7.ss", presses=9)
    show("v7", texts)
    st = settle(f"{OUT}/v7.ss", 12)
    w = E.where(st)
    check("the voyage ends in PACIFIDLOG, DONE", w[0] == "PacifidlogTown" and got(st, "SAIL_DONE"))
    shot(st, "sail_pacifidlog")
    # The route: PACIFIDLOG to SLATEPORT, and BRINEY is wherever you turn up.
    a = at(st, "PacifidlogTown", 8, 27, "v8g")
    t = E.talk(a, f"{OUT}/v8.ss", face="DOWN", keys=["A"] * 3, shots=f"{OUT}/v8")
    E.steps(f"{OUT}/v8.ss", f"{OUT}/v8b.ss", ["DOWN", ("wait", 20), "DOWN", ("wait", 20), ("shot", f"{OUT}/sail_menu.png"), ("A", 4), ("wait", 120), ("A", 4), ("wait", 120), ("A", 4), ("wait", 2200)])
    a = settle(f"{OUT}/v8b.ss", 12)
    check("the route takes you to SLATEPORT's beach", E.where(a)[0] == "Route109")
    shot(a, "sail_slateport")
    a, t = talk_at(a, "DewfordTown", 11, 9, "RIGHT", "v9", keys=["A"] * 2 + ["B"] * 4)
    check("he's in DEWFORD too when you are", has(t, "Where are we bound"))


def rafts():
    s = base()
    st = pk(s, "r0p", ["PEEKO_TOLD", "PEEKO_FOUND", "PEEKO_DONE", "SAIL_TOLD", "SAIL_DONE"])
    shot(at(pk(s, "r00p"), "Route131", 14, 25, "r00"), "raft_none")
    st, t = talk_at(st, "PacifidlogTown", 10, 24, "UP", "r0")
    check("the girl asks (TOLD)", got(st, "RAFTS_TOLD"))
    shot(at(st, "Route131", 14, 25, "r1s"), "raft1")
    a, t = talk_at(st, "Route131", 17, 24, "LEFT", "r1a", keys=["A"] * 9)
    check("reaching out scares AZURILL", has(t, "hid its face") and not got(a, "RAFT_AZURILL"))
    st, t = talk_at(st, "Route131", 17, 24, "LEFT", "r1", keys=["A"] * 3 + ["DOWN"] + ["A"] * 14)
    check("waiting works: raft 1 home", got(st, "RAFT_AZURILL"))
    shot(st, "raft1_gone")
    shot(at(st, "Route131", 39, 28, "r2s"), "raft2")
    a, t = talk_at(st, "Route131", 36, 27, "RIGHT", "r2a")
    check("the fisherman wants his rod", has(t, "rod") and not got(a, "RAFT_FISHER"))
    st, t = talk_at(a, "Route131", 41, 27, "DOWN", "r2b")
    check("the rod", got(st, "RAFT_ROD"))
    st, t = talk_at(st, "Route131", 36, 27, "RIGHT", "r2c")
    check("raft 2 home", got(st, "RAFT_FISHER"))
    shot(at(st, "Route132", 59, 21, "r3s"), "raft3")
    a, t = talk_at(st, "Route132", 62, 20, "LEFT", "r3a")
    check("the father talks", has(t, "Three days adrift"))
    g = at(st, "Route132", 59, 19, "r3g")
    E.talk(g, f"{OUT}/r3.ss", face="RIGHT", presses=4)
    E.steps(f"{OUT}/r3.ss", f"{OUT}/r3b.ss", [("wait", 500)])
    check("the kid battles", E.where(f"{OUT}/r3b.ss")[3])
    E.fight(f"{OUT}/r3b.ss", f"{OUT}/r3c.ss", rounds=90, guard=True, hp=1)
    t = E.talk(f"{OUT}/r3c.ss", f"{OUT}/r3d.ss", presses=12)
    show("r3d", t)
    st = settle(f"{OUT}/r3d.ss", 12)
    check("raft 3 home, that was the last", got(st, "RAFT_KID"))
    shot(st, "raft3_gone")
    st, t = talk_at(st, "PacifidlogTown", 10, 24, "UP", "r4", presses=12)
    check("the girl's doll, DONE", got(st, "RAFTS_DONE"))
    shot(at(st, "PacifidlogTown", 3, 14, "r5"), "raft_home")
    a, t = talk_at(st, "PacifidlogTown", 3, 14, "RIGHT", "r6")
    check("AZURILL is home", has(t, "same hand"))


def bottles():
    s = base()
    st, t = talk_at(s, "Route131", 22, 18, "UP", "b0")
    check("the castaway, no notes", got(st, "CASTAWAY_MET") and has(t, "five pieces"))
    shot(f"{OUT}/b0g.ss", "castaway")
    from pt import spots_next_to, grid
    for i, (m, x, y) in enumerate([("Route105", 14, 59), ("Route109", 26, 33), ("Route128", 51, 30), ("Route132", 33, 29), ("Route134", 27, 29)], 1):
        sx, sy, key = next(p for p in spots_next_to(m, x, y) if grid(m)[p[1]][p[0]] == ".")
        st, t = talk_at(st, m, sx, sy, key, f"b{i}", presses=9)
        if i == 1:
            shot(f"{OUT}/b1g.ss", "bottle")
        check(f"bottle {i} on {m}", got(st, f"NOTE_{i}"))
        if i == 3:
            a, t = talk_at(st, "Route131", 22, 18, "UP", "b3c")
            check("the castaway counts them", has(t, "3 of my five"))
    check("the fifth completes the chart", has(t, "all five pieces"))
    st, t = talk_at(st, "Route131", 22, 18, "UP", "b6", presses=14)
    check("rescued: TM113, DONE (AQUA's crew)", got(st, "CASTAWAY_DONE") and E.has_item(st, C["ITEM_TM113"]) and has(t, "AQUA"))
    a, t = talk_at(st, "DewfordTown", 13, 12, "UP", "b7")
    check("he fishes in DEWFORD now", has(t, "I live here now"))
    shot(f"{OUT}/b7g.ss", "castaway_dewford")


def crates():
    s = money(base(), "c0m")
    from pt import objects, spots_next_to
    o = next(o for o in objects("Route124_DivingTreasureHuntersHouse") if "TreasureHunter" in o[4])
    x, y, key = spots_next_to("Route124_DivingTreasureHuntersHouse", o[2], o[3])[0]
    st, t = talk_at(s, "Route124_DivingTreasureHuntersHouse", x, y, key, "c0", presses=12)
    check("the map, 5000", got(st, "DIVE_MAP"))
    dry = st
    for i, (m, x, y) in enumerate([("124", 59, 13), ("124", 41, 50), ("126", 42, 12), ("126", 46, 70), ("127", 36, 58)], 1):
        sx, sy, key = spots_next_to("Underwater_Route" + m, x, y)[0]
        dry = pk(dry, f"c{i}p", [f"CRATE_{k}" for k in range(1, i)])
        st, t = talk_at(dry, "Underwater_Route" + m, sx, sy, key, f"c{i}", presses=7)
        check(f"crate {i}", got(st, f"CRATE_{i}"))
        if i == 1:
            shot(f"{OUT}/c1g.ss", "crate")
    check("the last crate says so, FOCUS SASH", has(t, "last crate") and E.has_item(st, C["ITEM_FOCUS_SASH"]))


def set_mon(state_in, state_out, slot, species, met=None, iv=None, pers=None):
    """Rewrite a party Pokémon's species, met location and IVs, with a new checksum."""
    b, raw, sec, subs, pid, otid = read_mon(E, state_in, slot)
    i0, i3 = OFF[0][pid % 24] * 12, OFF[3][pid % 24] * 12
    w = struct.unpack_from('<H', sec, i0)[0]
    struct.pack_into('<H', sec, i0, (w & ~0x7ff) | species)
    if met is not None:
        sec[i3 + 1] = met
    if iv is not None:
        v = struct.unpack_from('<I', sec, i3 + 4)[0]
        struct.pack_into('<I', sec, i3 + 4, (v & 0xC0000000) | sum(v5 << (5 * k) for k, v5 in enumerate(iv)))
    chk = 0
    for i in range(12):
        v = struct.unpack_from('<I', sec, i * 4)[0]
        chk += v + (v >> 16)
    cmds = [f"loadstate {state_in}", f"w16 {b + 28:x} {chk & 0xffff}"]
    for i in range(12):
        cmds.append(f"w32 {b + 32 + i * 4:x} {struct.unpack_from('<I', sec, i * 4)[0] ^ (pid ^ otid)}")
    E.run(cmds + [f"savestate {state_out}"])
    return state_out


def fisher_spot(st):
    """The derby's fisherman walks left and right: stand where he is just after the warp."""
    for x in (12, 11, 13, 10, 14):
        g = at(st, "DewfordTown", x, 13, "fsp")
        if E.talk(g, f"{OUT}/fsp2.ss", face="DOWN", presses=1):
            return x
    return 12


def mapsec(st):
    """The region map section the player is in (gMapHeader.regionMapSectionId)."""
    return int(E.run([f"loadstate {st}", f"r8 {E.s('gMapHeader') + 0x14:x}"])[0].split(": ")[1], 16)


def derby():
    s = base()
    st = E.poke(s, f"{OUT}/f0p.ss", flags_on=[C["FLAG_RECEIVED_OLD_ROD"]])
    week = E.getvar(st, C["VAR_HOENN_WEEK_SEEN"]) % 9
    print("   derby week", week)
    st, t = talk_at(st, "DewfordTown", fisher_spot(st), 13, "DOWN", "f0", keys=["A"] * 5 + ["B"] * 5)
    check("the derby is explained (TOLD)", got(st, "DERBY_TOLD") and has(t, "mark to beat"))
    from resolve_consts import resolve as R
    weeks = [("WAILMER", 107), ("TENTACOOL", 108), ("SHARPEDO", 124), ("PELIPPER", 106), ("LUVDISC", 128), ("MAGIKARP", 109), ("HORSEA", 133), ("CORSOLA", 128), ("WINGULL", 105)]
    sp, route = weeks[week]
    ids = R([f"SPECIES_{sp}"])
    ok, bad = (mapsec(at(st, m, x, y, "fsec")) for m, x, y in ((f"Route{route}", 20, 20), ("Route101", 10, 10)))

    def show_mon(st, tag):
        g = at(st, "DewfordTown", fisher_spot(st), 13, tag + "g")
        E.talk(g, f"{OUT}/{tag}y.ss", face="DOWN", keys=["A"] * 3)
        E.steps(f"{OUT}/{tag}y.ss", f"{OUT}/{tag}z.ss", [("wait", 150), ("A", 4), ("wait", 60), ("A", 4), ("wait", 200)])
        t = E.talk(f"{OUT}/{tag}z.ss", f"{OUT}/{tag}.ss", presses=10, shots=f"{OUT}/{tag}")
        show(tag, t)
        return settle(f"{OUT}/{tag}.ss", 12), t
    a, t = show_mon(st, "f1")
    check("another species", has(t, "That's not"))
    a, t = show_mon(set_mon(st, f"{OUT}/f2s.ss", 0, ids[f"SPECIES_{sp}"], bad), "f2")
    check("another route", has(t, "wasn't caught on"))
    res = {}
    for k, iv in enumerate(((0,) * 6, (15, 15, 0, 0, 0, 0), (15, 8, 0, 0, 0, 0), (9, 14, 0, 0, 0, 0), (12, 9, 0, 0, 0, 0), (15, 5, 0, 0, 0, 0))):  # HP times ATK xor DEF
        a, t = show_mon(set_mon(st, f"{OUT}/f3s{k}.ss", 0, ids[f"SPECIES_{sp}"], ok, iv), f"f3{k}")
        res["win" if has(t, "derby is yours") else "small" if has(t, "Keep fishing") else "?"] = a
        if "win" in res and "small" in res:
            break
    print("   sizes tried:", sorted(res))
    check("a small one", "small" in res)
    check("a winner", "win" in res)
    if "win" in res:
        a = res["win"]
        check("POWER BELT, WON, this week done", got(a, "DERBY_WON", "WEEKLY_DERBY") and E.has_item(a, C["ITEM_POWER_BELT"]))
        a, t = talk_at(a, "DewfordTown", fisher_spot(a), 13, "DOWN", "f4")
        check("over for this week", has(t, "already won"))


def passenger():
    s = base(hour=23)
    a, t = talk_at(s, "SlateportCity_OceanicMuseum_2F", 12, 5, "UP", "n0")
    check("the display is dark before STERN's gift", has(t, "coming soon"))
    st = pk(s, "n1p", ["SALVAGE_DONE"])
    a, t = talk_at(st, "AbandonedShip_Deck", 13, 10, "LEFT", "n1", presses=6)
    check("DUSKULL waits, without the name", has(t, "waiting for someone") and not got(a, "PASSENGER_BELL"))
    shot(f"{OUT}/n1g.ss", "duskull")
    a, t = talk_at(st, "AbandonedShip_Rooms_1F", 3, 12, "UP", "n1c")
    check("the chest is locked", has(t, "rusted shut"))
    st, t = talk_at(st, "SlateportCity_OceanicMuseum_2F", 12, 5, "UP", "n2")
    check("the list (READ)", got(st, "PASSENGER_READ") and has(t, "TOBY"))
    shot(f"{OUT}/n2g.ss", "museum")
    day = E.set_hour(st, f"{OUT}/n3h.ss", 12)
    shot(at(day, "AbandonedShip_Deck", 13, 10, "n3g"), "duskull_day")
    st, t = talk_at(st, "AbandonedShip_Deck", 13, 10, "LEFT", "n4", presses=16)
    check("the bell: REAPER CLOTH", got(st, "PASSENGER_BELL") and E.has_item(st, C["ITEM_REAPER_CLOTH"]))
    shot(st, "duskull_gone")
    st, t = talk_at(st, "AbandonedShip_Rooms_1F", 3, 12, "UP", "n5")
    shot(f"{OUT}/n5g.ss", "chest")
    check("the chest: TM103", got(st, "PASSENGER_CHEST") and E.has_item(st, C["ITEM_TM103"]))
    a, t = talk_at(st, "SlateportCity_OceanicMuseum_2F", 12, 5, "UP", "n6")
    check("the list has its tick", has(t, "put it there"))


def calls(only=None):
    """Each event call rings once its story is ready for it (every other call marked done)."""
    import glob, re
    names = sorted({m for f in glob.glob(os.path.join(HERE, "../../../../include/constants/*.h"))
                    for m in re.findall(r"define (FLAG_HOENN_CALL_\w+)", open(f).read())})
    ids = resolve(*names, "FLAG_HAS_MATCH_CALL")
    for call, on, word in (("PEEKO", [], "MR. BRINEY"), ("SAIL", ["SAIL_DONE", "PEEKO_TOLD"], "rafts broke loose"),
                           ("BOTTLE", ["NOTE_2", "PEEKO_TOLD"], "note in a bottle"),
                           ("LIST", ["SALVAGE_DONE", "PEEKO_TOLD"], "passenger list")):
        if only and call != only:
            continue
        s = pk(base(), f"k{call}", on + ["BM_PHONE"] + (["FLAG_VISITED_DEWFORD_TOWN"] if call == "PEEKO" else []))
        s = E.poke(s, f"{OUT}/k{call}2.ss", flags_on=[ids["FLAG_HAS_MATCH_CALL"]] + [ids[n] for n in names],
                   flags_off=[F("CALL_" + call)])
        w, t = at(s, "DewfordTown", 6, 11, f"k{call}g"), []
        for i in range(5):
            out = f"{OUT}/k{call}_{i}.ss"
            t += E.walk_read(w, out, "LR" * 40, shots=f"{OUT}/k{call}", after=8)
            w = settle(out, 12)
            if E.getflag(w, F("CALL_" + call)):
                break
        show(call, t)
        check(f"the call about {call}", E.getflag(w, F("CALL_" + call)) and has(t, word))


def odd():
    """Other orders: the castaway when BRINEY sails, the new hint girl on ROUTE 104's beach."""
    s = pk(base(), "o0", ["SAIL_DONE", "PEEKO_DONE", "PEEKO_TOLD", "SAIL_TOLD"] + [f"NOTE_{i}" for i in range(1, 6)])
    st, t = talk_at(s, "Route131", 22, 18, "UP", "o1", presses=14)
    check("the castaway goes home on BRINEY's boat", got(st, "CASTAWAY_DONE") and has(t, "called MR. BRINEY"))
    t = []
    for i in range(3):
        t += talk_to(E, base() if i == 0 else f"{OUT}/o2_{i - 1}.ss", "Route104", "SEA_BeachGirl", f"{OUT}/o2_{i}.ss", presses=4)
    show("o2", t)
    check("the beach girl's hint", has(t, "white feathers"))
    day = E.set_hour(pk(base(), "o3p", ["PASSENGER_READ", "SALVAGE_DONE"]), f"{OUT}/o3h.ss", 12)
    g = at(day, "AbandonedShip_Deck", 13, 10, "o3")
    check("no DUSKULL by day", not E.talk(g, f"{OUT}/o3b.ss", face="LEFT", presses=1))


def main():
    what = sys.argv[1:] or ["all"]
    for w in what:
        if w.startswith("calls:"):
            calls(w[6:])
    for fn in (salvage, peeko, sail, rafts, bottles, crates, derby, passenger, calls, odd):
        if "all" in what or fn.__name__ in what:
            fn()
    print("FAILED:" if FAIL else "ALL OK", *FAIL, sep="\n  ")


main()
