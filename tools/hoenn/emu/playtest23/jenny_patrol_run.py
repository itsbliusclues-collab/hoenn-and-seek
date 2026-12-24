"""2.3 P11d: OFFICER JENNY's night patrol (src/hoenn_jenny_patrol.c).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/jenny_patrol_run.py [beats|post|battle|lose|talk|save|phone|hints|leave ...]   (default: all)
Prints ok/FAIL per check, writes screenshots to ~/emu/jpat/, exits 1 if anything failed.

beats   every city at night: you stand at the side while she walks. She stays on the beat's
        tiles, gets all the way round, and her GROWLITHE stays within two tiles of her
post    the nights she doesn't walk (LOOKER, the gauntlet, AZALEA's grunt, PETREL, the takeover), and by day
talk    every way her talk can end asks for a battle; talking to her and her GROWLITHE in mid-step
battle  each of the five teams at the right badges; once a night, again the next night; NO; the flags
save    save in the middle of a beat and continue: she's still walking
lose    she beats you: black out, no second try tonight
phone   the patrol page on her contact, her call
hints   the three people who tell you about the beats
leave   a solved case reported mid-beat, walking away and back, daybreak
"""
import glob, json, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, os.path.join(HERE, "..", ".."))
import pt
from pt import Emu, map_of, resolve, spots_next_to, grid
from gen_hoenn_jenny import beat_tiles

os.makedirs("jpat", exist_ok=True)
E = Emu("pt.gba", "pt.elf")
CASES = json.load(open(os.path.join(pt.ROOT, "data/hoenn/jenny_cases.json")))["cases"]
N = {}
FAILS = []


def F(*names):
    """Flag, var and trainer numbers by name."""
    miss = [n for n in names if n not in N]
    if miss:
        N.update(resolve(*miss))
    return [N[n] for n in names]


def ok(cond, what):
    print(("ok    " if cond else "FAIL  ") + what, flush=True)
    if not cond:
        FAILS.append(what)
    return cond


REGION_VAR = {"JOHTO": "VAR_HOENN_JENNY_JOHTO", "KANTO": "VAR_HOENN_JENNY_KANTO", "HOENN": "VAR_HOENN_JENNY_HOENN"}
LOOKERS = F("FLAG_HOENN_HIDE_LOOKER_JOHTO", "FLAG_HOENN_HIDE_LOOKER_KANTO", "FLAG_HOENN_HIDE_LOOKER_HOENN")


def base(hour, name="_base"):
    s = E.start_clock(E.menu("pt/base.ss", "jpat/_0.ss"), "jpat/_1.ss")
    s = E.set_weekday(s, "jpat/_2.ss", "TUE")
    s = E.poke(s, "jpat/_3.ss", flags_on=F("FLAG_HIDE_AZALEA_TOWN_ROCKETS", "FLAG_DISABLE_TRAINERS",
                                               "FLAG_HOENN_GENGAR_DONE"),
               vars_={F("VAR_NEWBARKTOWN_LABSTATE")[0]: 5, F("VAR_GOLDENROD_CITY_STATE")[0]: 10, 0x4021: 250,
                      F("VAR_AZALEA_TOWN_STATE")[0]: 6, F("VAR_KANTO_ROCKET_STORY_STATE")[0]: 2,
                      F("VAR_HOENN_GENGAR_STATE")[0]: 1})
    return E.set_hour(s, f"jpat/{name}.ss", hour)


def tracker(case, step=0):
    """Her region's tracker with `case` the current one."""
    same = [c for c in CASES if c["region"] == case["region"]]
    return {F(REGION_VAR[case["region"]])[0]: same.index(case) * 4 + step}


def objects(state_cmds):
    """Run commands with ("objs",) entries in them; for each, {graphicsId: (x, y, movement type)} of the active objects."""
    a, cmds, n = E.s("gObjectEvents"), [], 0
    for c in state_cmds:
        if c == "objs":
            n += 1
            for i in range(16):
                b = a + 0x24 * i
                cmds += [f"r32 {b:x}", f"r32 {b + 4:x}", f"r32 {b + 0x10:x}"]
        else:
            cmds.append(c)
    vals = [int(l.split(": ")[1], 16) for l in E.run(cmds)]
    out = []
    for k in range(n):
        d = {}
        for i in range(16):
            act, gfx, xy = vals[(k * 16 + i) * 3:(k * 16 + i) * 3 + 3]
            if act & 1:
                d.setdefault(gfx & 0xFFFF, []).append(((xy & 0xFFFF) - 7, (xy >> 16) - 7))
        out.append(d)
    return out


# resolve() can't read event_objects.h.
G_JENNY = int(re.search(r"#define OBJ_EVENT_GFX_OFFICER_JENNY\s+(\d+)",
                        open(os.path.join(pt.ROOT, "include/constants/event_objects.h")).read()).group(1))
G_PET = (1 << 14) + F("SPECIES_GROWLITHE")[0]  # OBJ_EVENT_MON + species


def home(case):
    return tuple(case["city"]["beat"][0])


def has_pet(case):
    m = json.load(open(os.path.join(pt.ROOT, "data/maps", case["city"]["map"], "map.json")))
    return any(o.get("flag") == "FLAG_HOENN_JENNY_HIDE_" + case["region"] and "GROWLITHE" in o["graphics_id"]
               for o in m["object_events"])


def side_spot(case):
    """A free tile off the beat from which most of it is on screen."""
    tiles, g = set(beat_tiles(case["key"], case["city"]["beat"])), grid(case["city"]["map"])
    near = {(x + dx, y + dy) for x, y in tiles for dx in (-1, 0, 1) for dy in (-1, 0, 1)}
    best = None
    for y in range(len(g)):
        for x in range(len(g[y])):
            if g[y][x] != "." or (x, y) in tiles:
                continue
            seen = sum(-7 <= bx - x <= 8 and -6 <= by - y <= 7 for bx, by in tiles)
            score = (seen, (x, y) not in near)
            # You have to be able to walk up to her from there (not on a raft's dead end).
            if (best is None or score > best[0]) and pt.bfs_path(case["city"]["map"], (x, y), tuple(case["city"]["beat"][1])):
                best = (score, (x, y))
    return best[1]


def arrive(s, case, name, spot=None, step=0, **poke):
    vars_ = {**tracker(case, step), **poke.pop("vars_", {})}
    s = E.poke(s, f"jpat/{name}_p.ss", vars_=vars_, **poke)
    g, n = map_of(case["city"]["map"])
    x, y = spot or side_spot(case)
    return E.go(s, g, n, x, y, f"jpat/{name}.ss")


def watch(s, frames, every, shot=None):
    cmds = [f"loadstate {s}"]
    for i in range(frames // every):
        cmds += [f"wait {every}", "objs"]
        if shot and i == frames // every // 3:
            cmds.append(f"shot {shot}.png")
    return objects(cmds)


def beats(night):
    for case in CASES:
        key, tiles = case["key"], beat_tiles(case["key"], case["city"]["beat"])
        s = arrive(night, case, "b_" + key)
        # A lap: 16 frames a tile, up to 100 more at a corner, and the odd wait for a passer-by.
        lap = len(tiles) * 17 + len(case["city"]["beat"]) * 110 + 500
        seen, off, far, alone = set(), [], 0, 0
        for o in watch(s, lap, 8, f"jpat/beat_{key}"):
            j, p = o.get(G_JENNY), o.get(G_PET)
            if j:
                seen.add(j[0])
                if j[0] not in tiles:
                    off.append(j[0])
                if has_pet(case):
                    if not p:
                        alone += 1
                    else:
                        far = max(far, abs(p[0][0] - j[0][0]) + abs(p[0][1] - j[0][1]))
        want = set(tiles)
        ok(not off and len(seen) == len(want) and far <= 3,
           f"{key}: walked {len(seen)}/{len(want)} tiles, off the beat {off[:3]}, pet at most {far} away, alone {alone}, from {E.where(s)[1:3]}")


def standing(s, case, name, where=None):
    pos = [o.get(G_JENNY, [None])[0] for o in watch(s, 480, 40, f"jpat/post_{name}")]
    return set(pos) == {where or home(case)}, set(pos)


def post(night):
    C = {c["key"]: c for c in CASES}
    LOOK = F("VAR_HOENN_LOOKER")[0]
    day = base(13, "_day")
    for k in ("SENTRET", "SQUAD", "SHOPLIFTER"):
        r = standing(arrive(day, C[k], "p_day" + k), C[k], "day_" + k)
        ok(r[0], f"by day she stands at her post in {k} {r[1]}")
    s = arrive(night, C["ICE_THIEF"], "p_lk", step=4, vars_={LOOK: 0})  # solved: 5 * 4
    r = standing(s, C["ICE_THIEF"], "looker")
    ok(r[0], f"LOOKER's there: she stands {r[1]}")
    s = arrive(night, C["ICE_THIEF"], "p_lk2", step=4, vars_={LOOK: 1})
    r = standing(s, C["ICE_THIEF"], "looker_met")
    ok(not r[0] and len(r[1]) > 3, "LOOKER's gone: she walks")
    s = arrive(night, C["TAILS"], "p_az", flags_off=F("FLAG_HIDE_AZALEA_TOWN_ROCKETS"))
    r = standing(s, C["TAILS"], "grunt")
    ok(r[0], f"AZALEA's grunt is at the GYM: she stands {r[1]}")
    kb = F(*[f"FLAG_BADGE{i:02d}_GET" for i in range(9, 17)])
    s = arrive(night, C["GAUNTLET"], "p_g1", flags_on=kb)
    r = standing(s, C["GAUNTLET"], "gauntlet")
    ok(r[0], f"the gauntlet is open: she stands {r[1]}")
    s = arrive(night, C["GAUNTLET"], "p_g2", flags_off=kb)
    r = standing(s, C["GAUNTLET"], "gauntlet_wait")
    ok(not r[0], "the gauntlet isn't open yet: she walks")
    s = arrive(night, C["BACK_ROOM"], "p_pe", step=1)
    r = standing(s, C["BACK_ROOM"], "petrel")
    ok(r[0], f"PETREL is out: she watches the front {r[1]}")
    s = arrive(night, C["UNDERGROUND"], "p_tk", vars_={F("VAR_GOLDENROD_CITY_STATE")[0]: 7})
    ok(standing(s, C["UNDERGROUND"], "takeover")[1] == {None}, "the takeover: she isn't here")


def reach(s, case, out, tries=40):
    """Walk up to her wherever she is now and return (state, key that faces her)."""
    for _ in range(tries):
        o = watch(s, 4, 4)[0]
        if G_JENNY not in o:
            return None
        jx, jy = o[G_JENNY][0]
        _, px, py, _ = E.where(s)
        for (dx, dy), key in pt.FACE_FROM.items():
            if (px, py) == (jx + dx, jy + dy):
                return s, key
        taken = {p for v in o.values() for p in v}
        goals = [(jx + dx, jy + dy) for dx, dy in pt.FACE_FROM if (jx + dx, jy + dy) not in taken]
        paths = [p for p in (pt.bfs_path(case["city"]["map"], (px, py), q) for q in goals) if p]
        if not paths:
            E.steps(s, out, [("wait", 40)])
        else:
            E.walk(s, out, min(paths, key=len)[:2])
        s = out
    return None


def talk_her(s, case, name, keys, wait=110, shots=None):
    """Catch up with her, press A at once (she doesn't stand still for it), then `keys`."""
    for _ in range(8):
        r = reach(s, case, f"jpat/{name}_r.ss")
        if not r:
            break
        E.run([f"loadstate {r[0]}", f"press {r[1]} 2", "wait 2", "press A 4", "wait 4", f"savestate jpat/{name}.ss"])
        if int(E.run([f"loadstate jpat/{name}.ss", f"r8 {E.s('sLockFieldControls'):x}"])[0].split(": ")[1], 16):
            # E.talk reads what's shown after each key, so the first box is read here.
            v = [int(l.split(": ")[1], 16) for l in E.run([f"loadstate jpat/{name}.ss", "wait 150"] + E.text_cmds())]
            return [E.parse_text(v)[0]] + E.talk(f"jpat/{name}.ss", f"jpat/{name}.ss", keys=keys, wait=wait, shots=shots), f"jpat/{name}.ss"
        s = f"jpat/{name}.ss"
    ok(False, f"{name}: couldn't walk up to her")
    return [], s


ASK = {"JOHTO": "How about a battle", "KANTO": "Battle me", "HOENN": "battle me"}


def in_battle(s):
    return E.where(s)[3]


def foe(s):
    a = E.s("gBattleMons") + 136
    v = [int(l.split(": ")[1], 16) for l in E.run([f"loadstate {s}", f"r16 {a:x}", f"r8 {a + 44:x}"])]
    return v


def battle(night):
    C = {c["key"]: c for c in CASES}
    jb = F(*[f"FLAG_BADGE{i:02d}_GET" for i in range(1, 9)])
    DAILY, WON = F("FLAG_HOENN_DAILY_JENNY_SPAR", "FLAG_HOENN_JENNY_SPAR_WON")
    T = F("SPECIES_SNUBBULL", "SPECIES_MIGHTYENA", "SPECIES_GRANBULL", "SPECIES_LINOONE")
    runs = [("johto0", "SENTRET", 1, 0, 0, T[0]), ("johto4", "MEDICINE", 1, 4, 0, T[1]), ("johto8", "MEDICINE", 1, 8, 0, T[1]),
            ("kanto", "SQUAD", 1, 8, 1, T[2]), ("hoenn", "ZIGZAGOON", 1, 8, 2, T[3])]
    for name, key, step, badges, region, first in runs:
        case = C[key]
        s = arrive(night, case, "f_" + name, step=step, flags_on=jb[:badges], flags_off=jb[badges:])
        s = E.set_battle_style(s, s)
        t, s = talk_her(s, case, "f_" + name + "_t", ["A"] * 9, shots=f"jpat/f_{name}")
        for _ in range(4):
            if in_battle(s):
                break
            t += E.talk(s, s, presses=2)
        ok(any(ASK[case["region"]] in x for x in t), f"{name}: she asks for a battle")
        if not ok(in_battle(s), f"{name}: the battle starts"):
            print("   ", t); continue
        E.steps(s, s, [("wait", 700)])
        sp, lv = foe(s)
        ok(sp == first, f"{name}: first out is species {sp} (want {first}) at Lv {lv}")
        ok(E.getflag(s, DAILY + region), f"{name}: tonight's battle is used")
        going = True
        for _ in range(20):
            E.steps(s, s, [("B", 4), ("wait", 30)] * 6)  # out of any menu a stray A opened
            _, going = E.fight(s, s, rounds=25, hp=1, guard=True, moves=(57, 57, 57, 57))  # SURF
            if not going:
                break
        ok(not going, f"{name}: won")
        t = E.talk(s, s, presses=8, shots=f"jpat/f_{name}_w")
        ok(E.getflag(s, WON + region), f"{name}: beaten flag")
        E.steps(s, s, [("B", 4), ("wait", 60)] * 4)
        E.walk(s, s, "UUDDLLRR")  # out of her way, whichever side of her you are
        a = {o.get(G_JENNY, [None])[0] for o in watch(s, 600, 40)}
        ok(len(a) > 2, f"{name}: she walks on afterwards {sorted(x for x in a if x)[:4]}")
        t, s2 = talk_her(s, case, "f_" + name + "_2", ["A"] * 6 + ["B"] * 4)
        ok(t and not any(ASK[case["region"]] in x for x in t) and not in_battle(s2), f"{name}: no second battle tonight")
        if FAILS and FAILS[-1].startswith(name):
            print("   ", t)
        if name == "kanto":  # the same night past midnight, then the next night
            c = E.clock(s2)
            m = E._shift_time(s2, "jpat/f_mid.ss", (24 - c["hour"] + 1) * 3600)
            m = arrive(m, case, "f_mid2", step=step)
            ok(E.getflag(m, DAILY + region), "at 1 AM it's still the same night")
            m = E.set_hour(m, "jpat/f_noon.ss", 13)
            m = arrive(m, case, "f_noon2", step=step)
            m = E.set_hour(m, "jpat/f_next.ss", 21)
            m = arrive(m, case, "f_next2", step=step)
            ok(not E.getflag(m, DAILY + region), "the next night she has a battle again")


def lose(night):
    """She beats you: you black out as in any battle, and tonight's battle is used up."""
    case = next(c for c in CASES if c["key"] == "MEDICINE")
    DAILY, WON = F("FLAG_HOENN_DAILY_JENNY_SPAR", "FLAG_HOENN_JENNY_SPAR_WON")
    s = arrive(night, case, "x0", step=1)
    pp, bm = E.s("gPlayerParty"), E.s("gBattleMons")
    E.run([f"loadstate {s}", f"w16 {pp + 86:x} 1"] + [f"w16 {pp + 100 * i + 86:x} 0" for i in range(1, 6)] + ["savestate jpat/x1.ss"])
    t, s = talk_her("jpat/x1.ss", case, "x_t", ["A"] * 9)
    E.steps(s, s, [("wait", 900)])
    ok(in_battle(s), "lose: the battle starts")
    for _ in range(12):  # our last Pokémon at 1 HP SPLASHes at full-strength foes
        cmds = [f"loadstate {s}"]
        for _ in range(6):
            cmds += [f"w16nz {bm + 42:x} 1"] + [f"w16 {bm + 12 + 2 * m:x} 150" for m in range(4)] + ["press A 4", "wait 60"] * 3
        E.run(cmds + [f"savestate {s}"])
        if not in_battle(s):
            break
    E.steps(s, s, [("A", 4), ("wait", 90)] * 16 + [("B", 4), ("wait", 60)] * 6 + [("shot", "jpat/lose_after.png")])
    ok(not in_battle(s) and E.where(s)[0] != case["city"]["map"], f"lose: blacked out to {E.where(s)[:3]}")
    ok(E.getflag(s, DAILY) and not E.getflag(s, WON), "lose: tonight's battle is used, and she isn't beaten")
    s = arrive(s, case, "x2", step=1)
    t, s = talk_her(s, case, "x_2", ["A"] * 6 + ["B"] * 4)
    ok(t and not any(ASK["JOHTO"] in x for x in t), "lose: no second try tonight")


def talk(night):
    C = {c["key"]: c for c in CASES}
    kb = F(*[f"FLAG_BADGE{i:02d}_GET" for i in range(9, 17)])
    DAILY = F("FLAG_HOENN_DAILY_JENNY_SPAR")[0]
    LOOK, SQ = F("VAR_HOENN_LOOKER", "VAR_HOENN_SQUIRTLE_STATE")
    ways = [("wait", "TAILS", dict(vars_={F("VAR_AZALEA_TOWN_STATE")[0]: 3})), ("remind", "MEDICINE", dict(step=1)),
            ("done", "ICE_THIEF", dict(step=4, vars_={LOOK: 9})),
            ("kwait", "GAUNTLET", dict(flags_off=kb)), ("officer", "SQUAD", dict(step=1)),
            ("safe", "GAUNTLET", dict(step=4, flags_on=kb, vars_={LOOK: 9})),
            ("hdone", "SNORING", dict(step=4, vars_={LOOK: 9}))]
    given = F("FLAG_HOENN_JENNY_GOT_DOLL", "FLAG_HOENN_JENNY_GOT_SECOND", "FLAG_HOENN_JENNY_GOT_THIRD")
    for name, key, kw in ways:
        case = C[key]
        kw.setdefault("flags_on", [])
        kw["flags_on"] = list(kw["flags_on"]) + given
        s = arrive(night, case, "t_" + name, **kw)
        t, s = talk_her(s, case, "t_" + name + "_t", ["A"] * 3 + ["B"] * 9, shots=f"jpat/t_{name}")
        ok(any(ASK[case["region"]] in x for x in t), f"{name}: her talk ends in the offer")
        ok(not in_battle(s) and not E.getflag(s, DAILY + ["JOHTO", "KANTO", "HOENN"].index(case["region"])),
           f"{name}: NO costs nothing")
        if FAILS and name in FAILS[-1]:
            print("   ", t)
    # Mid-step: at every phase of her step, stand in her way or beside her and press A.
    case = C["MEDICINE"]
    s0 = arrive(night, case, "m0", spot=(24, 43), step=1)
    hits = 0
    for f in range(0, 40, 5):
        E.steps(s0, "jpat/m1.ss", [("wait", 1 + f)])
        t, s = talk_her("jpat/m1.ss", case, "m_t", ["A"] * 2 + ["B"] * 8, shots="jpat/m")
        E.walk(s, "jpat/m2.ss", "UURRR")  # out of her way, and out from between her and GROWLITHE (she waits for it)
        s = "jpat/m2.ss"
        st = {x.get(G_JENNY, [None])[0] for x in watch(s, 400, 40)}
        hits += bool(t) and len(st) > 1
    ok(hits == 8, f"talked to her at 8 moments of her step, and she walked on after each: {hits}")


def save(night):
    case = next(c for c in CASES if c["key"] == "MEDICINE")
    tiles = beat_tiles(case["key"], case["city"]["beat"])
    s = arrive(night, case, "s0", step=1)
    E.run([f"loadstate {s}", "wait 330", "savestate jpat/s1.ss"])
    before = watch("jpat/s1.ss", 4, 4)[0].get(G_JENNY)
    if os.path.exists("jpat/s.sav"):
        os.remove("jpat/s.sav")
    # SAVE is the menu's second entry from the bottom: UP goes round to EXIT, OPTION, SAVE.
    E.run(["load jpat/s.sav", "loadstate jpat/s1.ss", "press START 4", "wait 40"] + ["press UP 4", "wait 10"] * SAVE_UP
          + ["shot jpat/save_menu.png", "press A 4", "wait 60", "mash A 10 40", "wait 300", "shot jpat/save_done.png"])
    E.run(["load jpat/s.sav", "wait 300", "mash START 6 40", "mash A 3 60", "wait 400", "press B 4", "wait 60",
           "shot jpat/save_after.png", "savestate jpat/s3.ss"])
    ok(E.where("jpat/s3.ss")[:3] == E.where("jpat/s1.ss")[:3], f"saved and continued in {E.where('jpat/s3.ss')[:3]}")
    seen = {o.get(G_JENNY, [None])[0] for o in watch("jpat/s3.ss", 640, 16)} - {None}
    ok(len(seen) > 6 and seen <= set(tiles), f"she was at {before}, and walks on after CONTINUE: {len(seen)} tiles")


SAVE_UP = 3


def contact(s, name):
    """Her page in the POKéGEAR's phone: the texts of the call."""
    E.run([f"loadstate {s}", "press B 4", "wait 30", "press START 4", "wait 40", "press DOWN 4", "wait 10", "press A 4", "wait 200",
           "press DOWN 4", "wait 20", "press A 4", "wait 120", "press DOWN 4", "wait 30", f"shot jpat/{name}_list.png",
           "press A 4", "wait 40", "press A 4", "wait 250", "press A 4", "wait 150", f"savestate jpat/{name}.ss"])
    a, out = E.s("gStringVar4"), []
    v = E.run([f"loadstate jpat/{name}.ss"] + [f"r8 {a + i:x}" for i in range(900)])
    text = pt.decode([int(l.split(": ")[1], 16) for l in v])
    for i in range(7):
        E.steps(f"jpat/{name}.ss", f"jpat/{name}.ss", [("shot", f"jpat/{name}_{i}.png"), ("A", 4), ("wait", 150)])
    return text


def phone(night):
    J, K, H = F("VAR_HOENN_JENNY_JOHTO", "VAR_HOENN_JENNY_KANTO", "VAR_HOENN_JENNY_HOENN")
    has = F("FLAG_SYS_POKENAV_GET", "FLAG_ADDED_MATCH_CALL_TO_POKENAV", "FLAG_SYS_GAME_CLEAR", "FLAG_HOENN_JENNY_PHONE")
    g, n = map_of("NewBarkTown_hns")
    LOOK, AZ = F("VAR_HOENN_LOOKER", "VAR_AZALEA_TOWN_STATE")
    # brief and report are business first; LOOKER is with her until you've met him.
    for name, vars_, says in (("wait", {J: 4, AZ: 0}, True), ("brief", {J: 4}, False), ("remind", {J: 5}, True),
                              ("report", {J: 6}, False), ("looker", {J: 20, LOOK: 0}, False), ("done", {J: 20, LOOK: 1}, True)):
        s = E.go(E.poke(night, "jpat/ph_p.ss", flags_on=has, vars_=vars_), g, n, 12, 12, "jpat/ph.ss")
        t = str(contact(s, "ph_" + name))
        ok(("walking my beat" in t) == says, f"phone, {name}: {t[-150:]}")

    # Her call: at night only, once, and not before you have her number.
    calls = sorted({m for f in glob.glob(pt.ROOT + "/include/constants/hoenn_*.h")
                    for m in re.findall(r"#define (FLAG_HOENN_CALL_[A-Z0-9_]+)\s", open(f).read())
                    if "PANGEA" not in m and m != "FLAG_HOENN_CALL_JENNY_PATROL"})
    done = [v for v in resolve("FLAG_HAS_MATCH_CALL", "FLAG_HOENN_BM_PHONE", *calls).values() if v]
    mine, = F("FLAG_HOENN_CALL_JENNY_PATROL")

    def rings(b, flags_on, flags_off, name, rounds, tracker=5):
        s = E.go(E.poke(b, "jpat/c_p.ss", flags_on=flags_on, flags_off=flags_off, vars_={J: tracker, 0x4021: 250}), g, n, 12, 12, f"jpat/{name}.ss")
        for _ in range(rounds):
            E.run([f"loadstate {s}", f"w8 {E.s('sEventCallGap'):x} 0", "wait 2", f"savestate {s}"])
            t = [x for x in E.walk_read(s, s, "LR" * 18, shots=f"jpat/{name}") if "nights" in x or "beat round" in x]
            if t:
                return t, s
        return [], s
    t, s = rings(night, done + has, [mine], "call", 6)
    ok(t, f"she calls at night: {t}")
    ok(E.getflag(s, mine), "and only once")
    ok(not rings(base(13, "_day"), done + has, [mine], "call_day", 3)[0], "she doesn't call by day")
    ok(not rings(night, done + has[:3], [mine, has[3]], "call_no", 3, tracker=1)[0], "nor before you have her number")


LEAVES = ("MEDICINE", "ZIGZAGOON", "SQUAD")


def leave(night):
    """From the middle of a beat: she leaves after a solved case, you walk away and come back, morning comes."""
    C = {c["key"]: c for c in CASES}
    for key in LEAVES:
        case = C[key]
        s = arrive(night, case, "l0", step=2)
        E.run([f"loadstate {s}", "wait 330", "savestate jpat/l1.ss"])
        t, s = talk_her("jpat/l1.ss", case, "l_" + key, ["A"] * 24 + ["B"] * 4, shots=f"jpat/l_{key}")
        E.run([f"loadstate {s}"] + ["press B 4", "wait 60"] * 20 + ["savestate jpat/l2.ss", f"shot jpat/l_{key}_end.png"])
        o = watch("jpat/l2.ss", 4, 4)[0]
        solved = E.getvar("jpat/l2.ss", F(REGION_VAR[case["region"]])[0])
        n = [c for c in CASES if c["region"] == case["region"]].index(case)
        w = E.where("jpat/l2.ss")
        E.walk("jpat/l2.ss", "jpat/l3.ss", "UDLR")
        moved = E.run(["loadstate jpat/l3.ss", f"r16 {E.s('gMain'):x}"]) and E.where("jpat/l3.ss")
        ok(G_JENNY not in o and G_PET not in o and solved == (n + 1) * 4, f"{key}: reported mid-beat, she and her GROWLITHE left; tracker {solved}, at {w} {moved}")

    case = C["MEDICINE"]
    tiles = set(beat_tiles(case["key"], case["city"]["beat"]))
    s = arrive(night, case, "a0", step=1, spot=(24, 46))
    away = pt.bfs_path(case["city"]["map"], (24, 46), (24, 26)) or pt.bfs_path(case["city"]["map"], (24, 46), (22, 30))
    seen, off, dup = set(), [], 0
    E.steps(s, "jpat/a1.ss", [("wait", 60)])
    s = "jpat/a1.ss"
    back = "".join({"U": "D", "D": "U", "L": "R", "R": "L"}[k] for k in reversed(away))
    gone = 0
    for path in (away, back, away, back):
        for i in range(0, len(path), 3):
            E.walk(s, "jpat/a1.ss", path[i:i + 3])
            s = "jpat/a1.ss"
            j = watch(s, 2, 2)[0].get(G_JENNY, [])
            gone += not j
            dup += len(j) > 1
            seen |= set(j)
            off += [x for x in j if x not in tiles]
    # People bump into you on the way: end up in the middle of the plaza, or your own Pokémon can be on her
    # beat (she waits for it, as she does for you).
    for _ in range(4):
        px, py = E.where(s)[1:3]
        if (px, py) != (24, 46):
            E.walk(s, s, pt.bfs_path(case["city"]["map"], (px, py), (24, 46)))
    after = {o.get(G_JENNY, [None])[0] for o in watch(s, 480, 40)}
    ok(gone and seen and not off and not dup and len(after) > 4, f"walked away and back twice: off screen {gone} times, {len(seen)} tiles, off the beat {off}, walking after {len(after)}")

    c = E.clock("jpat/a1.ss")
    s = E._shift_time("jpat/a1.ss", "jpat/d1.ss", (24 + 6 - c["hour"]) * 3600 - c["minute"] * 60)
    lap = len(beat_tiles(case["key"], case["city"]["beat"])) * 17 + 1200
    E.run([f"loadstate {s}", f"wait {lap}", "savestate jpat/d2.ss", "shot jpat/morning.png"])
    r = standing("jpat/d2.ss", case, "morning")
    ok(r[0], f"morning: she's back at her post {r[1]}, clock {E.clock('jpat/d2.ss')}")


def hints(night):
    """The three people who tell you about the beats, and what the journal says."""
    for region, m in (("JOHTO", "CherrygroveCity_PokemonCenter_hns"), ("KANTO", "VermilionCity_PokemonCenter_hns"),
                      ("HOENN", "OldaleTown_PokemonCenter_1F")):
        s = E.poke(night, "jpat/h_p.ss", vars_={F(REGION_VAR[region])[0]: 1})
        npcs = json.load(open(os.path.join(pt.ROOT, "data/hoenn/npc_hints.json")))["npcs"]
        # The generator swaps in its own script: HoennSeek_EventScript_HintNpc<row>.
        script = "HoennSeek_EventScript_HintNpc%d" % next(i for i, x in enumerate(npcs) if f"STORY_JENNY_PATROL_{region[0]}" in x["lines"])
        o = next(x for x in json.load(open(os.path.join(pt.ROOT, "data/maps", m, "map.json")))["object_events"] if x["script"] == script)
        g, n = map_of(m)
        said, tries = [], 0
        while tries < 14 and not any("JENNY" in x for x in said):
            tries += 1
            for x, y, key in spots_next_to(m, o["x"], o["y"]):
                w = E.go(s, g, n, x, y, "jpat/h.ss")
                got = E.talk(w, "jpat/h.ss", face=key, keys=["A"] * 6 + ["B"] * 2, shots=f"jpat/hint_{region}")
                if got:
                    said += got
                    s = "jpat/h.ss"
                    break
        ok(any("JENNY" in x for x in said), f"{m}: told about the beat after {tries} talks")


def main():
    parts = sys.argv[1:] or ["beats", "post", "talk", "battle", "lose", "save", "phone", "hints", "leave"]
    night = base(21)
    for p in parts:
        print("==", p, flush=True)
        globals()[p](night)
    print("%d failed" % len(FAILS))
    sys.exit(bool(FAILS))


if __name__ == "__main__":
    main()
