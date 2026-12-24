"""2.3: RAYQUAZA's story (src/hoenn_stories_sky.c, data/scripts/hoenn_stories_sky.inc).
Run from a copy of ~/emu, like hoenn_orbs_run.py (whose helpers it borrows):
    python3 .../playtest23/hoenn_sky_run.py [start|roof|tower|knockout|ending|late|all]
start     what starts it and what holds it; the scientist, the old man, MAY's call, the pair outside
roof      the meeting at the carving -> JADE ORB, SHOWN; the pair's words, and they walk home
tower     noon: RAYQUAZA comes down, caught
knockout  knocked out: it rises, gone until tomorrow; ran: it stays where it came down
ending    MT. PYRE, the STAR PIECES (and a full BAG), the new tale; all three on the roof
late      already had the JADE ORB; already caught RAYQUAZA; both titans but no ORB story
Screenshots go in ./orbs/."""
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hoenn_orbs_run as R
import mon
from hoenn_orbs_run import E, C, OUT, FAIL, V, at, bag, check, finish, fl, idle, poke, shot, talk_at
from pt import map_of, resolve
from hoenn_items import item_ids

K = resolve("VAR_HOENN_SKY_STATE", "FLAG_HOENN_CALL_SKY", "FLAG_HOENN_HIDE_PILLAR_LEADERS", "FLAG_HOENN_HIDE_SKY_TRIO",
            "FLAG_HOENN_SKY_TOWER_SEEN", "FLAG_HOENN_GOT_JADE_ORB", "FLAG_HOENN_CAUGHT_RAYQUAZA",
            "FLAG_HOENN_HIDE_RAYQUAZA", "FLAG_HOENN_DAILY_RAYQUAZA_GONE", "FLAG_RECEIVED_CASTFORM",
            "FLAG_HOENN_HIDE_SUMMIT_LEADERS")
I = item_ids("ITEM_JADE_ORB", "ITEM_MASTER_BALL")
S = K["VAR_HOENN_SKY_STATE"]
KYOGRE, GROUDON, RAYQUAZA = 382, 383, 384
TITANS = [C["FLAG_HOENN_CAUGHT_KYOGRE"], C["FLAG_HOENN_CAUGHT_GROUDON"], C["FLAG_HOENN_GOT_ORBS"]]


KEY_POCKET = 5  # POCKET_KEY_ITEMS


def has(texts, words):
    """Is it in there, wherever the lines break?"""
    return any(words in x.replace(" | ", " ") for x in texts)


def sky(state=0, on=(), orbs=6, hour=12, rewarded=True):
    s = R.base(orbs, on=TITANS + [fl("REWARDED")] * rewarded + list(on), hour=hour)
    return poke(s, "sky", vars_={S: state})


def party(state, name, **slots):
    """party(s, "x", s1=KYOGRE): other species in the party (the same Pokémon otherwise)."""
    out = f"{OUT}/{name}.ss"
    for slot, species in slots.items():
        set_species(state, out, int(slot[1:]), species)
        state = out
    return out


def set_species(s_in, s_out, slot, species):
    base, raw, sec, subs, pers, otid = mon.read_mon(E, s_in, slot)
    i0 = mon.OFF[0][pers % 24] * 12
    struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
    chk = sum((v & 0xffff) + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
    key = pers ^ otid
    cmds = [f"loadstate {s_in}", f"w16 {base + 28:x} {chk}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))]
    E.run(cmds + ["wait 2", f"savestate {s_out}"])


def start():
    s = sky()
    g = at(s, "SkyPillar_Outside", 14, 10, "s0")
    check("both titans, the ORB story over: it starts", E.getvar(g, S) == 1
          and not E.getflag(g, K["FLAG_HOENN_HIDE_PILLAR_LEADERS"]) and E.getflag(g, K["FLAG_HOENN_HIDE_SUMMIT_LEADERS"]))
    shot(g, "pillar_out")
    st, t = talk_at(s, "SkyPillar_Outside", 13, 9, "UP", "pair")
    check("without the titans along", has(t, "Go and get them"))
    p = party(s, "pp", s1=KYOGRE, s2=GROUDON)
    st, t = talk_at(p, "SkyPillar_Outside", 15, 9, "UP", "pairgo")
    check("with both: go up", has(t, "side by side"))
    st, t = talk_at(poke(s, "sc", flags_on=[K["FLAG_RECEIVED_CASTFORM"]]), "Route119_WeatherInstitute_2F", 2, 3, "UP", "chart")
    check("the scientist's chart", has(t, "flying in circles"))
    t = E.talk(st, f"{OUT}/chart2.ss", presses=2)
    check("he's himself again after that", not has(t, "flying in circles") and len(t) > 0)
    st, t = talk_at(s, "MtPyre_Summit", 22, 6, "UP", "legend")
    check("the old man: go and show it", has(t, "didn’t take a side") or has(t, "wanted quiet"))
    for tag, kw in (("the ORB story still running", dict(orbs=3)), ("a reward still owed", dict(rewarded=False))):
        g = at(sky(**kw), "SkyPillar_Outside", 14, 10, "sh")
        check(f"held: {tag}", E.getvar(g, S) == 0)
    g = at(poke(s, "aw", flags_on=[K["FLAG_HOENN_HIDE_SUMMIT_LEADERS"]]), "SkyPillar_Outside", 14, 10, "sh")
    check("held: MAXIE and ARCHIE are away", E.getvar(g, S) == 0)


def call():
    names = set()
    for f in os.listdir(os.path.join(R.ROOT, "include/constants")):
        if f.startswith("hoenn"):
            names |= set(re.findall(r"FLAG_HOENN_CALL_\w+", open(os.path.join(R.ROOT, "include/constants", f)).read()))
    done = [v for k, v in resolve(*sorted(names)).items() if v and k != "FLAG_HOENN_CALL_SKY"]
    s = poke(sky(1, on=[C["FLAG_HOENN_BM_PHONE"], *done]), "cp", flags_on=[C["FLAG_HAS_MATCH_CALL"]])
    g, out, t = at(s, "LittlerootTown", 10, 10, "callg"), f"{OUT}/skycall.ss", []
    for _ in range(4):
        t += E.walk_read(g, out, "LLLRRR" * 14, shots=f"{OUT}/skycall", after=8)
        g = out
        if E.getflag(out, K["FLAG_HOENN_CALL_SKY"]):
            break
    print("    ", t)
    check("MAY's call", E.getflag(out, K["FLAG_HOENN_CALL_SKY"]) and has(t, "losing its mind"))


def roof():
    s = sky(1)
    st, t = talk_at(s, "SkyPillar_Top", 14, 15, "UP", "alone")
    check("without them the carving is dull", has(t, "restless") and E.getvar(st, S) == 1)
    p = party(s, "pr", s1=KYOGRE, s2=GROUDON)
    g = at(p, "SkyPillar_Top", 14, 15, "roofg")
    E.run([f"loadstate {g}", "press UP 4", "wait 20"] + sum([["press A 4", "wait 90", f"shot {OUT}/roof{i:02d}.png"] for i in range(40)], [])
          + [f"savestate {OUT}/roof.ss"])
    st = f"{OUT}/roof.ss"
    finish(st)
    check("the JADE ORB, SHOWN", E.has_item(st, I["ITEM_JADE_ORB"]) and E.getflag(st, K["FLAG_HOENN_GOT_JADE_ORB"])
          and E.getvar(st, S) == 2)
    shot(st, "roof_after")
    st, t = talk_at(st, "SkyPillar_Outside", 13, 9, "UP", "saw")
    check("they saw it", has(t, "thank you"))
    check("they walk home", E.getvar(st, S) == 3 and E.getflag(st, K["FLAG_HOENN_HIDE_PILLAR_LEADERS"])
          and not E.getflag(st, K["FLAG_HOENN_HIDE_SUMMIT_LEADERS"]))
    shot(st, "pair_gone")
    g = at(st, "MtPyre_Summit", 23, 9, "sumback")
    check("back on MT. PYRE", not E.getflag(g, K["FLAG_HOENN_HIDE_SUMMIT_LEADERS"]) and E.getvar(g, S) == 3)
    shot(g, "summit_back")


def walk_in(s, tag):
    """Into the tower, up to the triggers; every step of the scene, up to the battle."""
    g = at(s, "EmbeddedTower_hns", 14, 24, tag + "g")
    out = f"{OUT}/{tag}.ss"
    E.run([f"loadstate {g}", "press UP 16", "wait 20", "press UP 16", "wait 60", f"shot {OUT}/{tag}_noon.png",
           "press A 4", "wait 110", "press A 4"] + sum([["wait 30", f"shot {OUT}/{tag}_{i:02d}.png"] for i in range(22)], [])
          + [f"savestate {out}"])
    for i in range(12):
        if E.where(out)[3]:
            return out
        E.talk(out, out, keys=["A"], wait=80, shots=f"{OUT}/{tag}w{i}")
    return out


def tower_state(orb_state=3, hour=12, **kw):
    s = sky(orb_state, on=[K["FLAG_HOENN_GOT_JADE_ORB"]], hour=hour, **kw)
    return E.give_item(s, f"{OUT}/tj.ss", I["ITEM_JADE_ORB"], pocket=KEY_POCKET)


def end_battle(out, outcome):
    """End it from outside: gBattleOutcome with the engine's own way out isn't reachable, so
    win by knocking it out, or run with the menu's RUN."""
    t = []
    if outcome == "win":
        for k in range(40):
            bt, still = E.fight(out, out, rounds=1, hp=1, guard=True, every=1)
            t += bt
            if not still:
                break
    else:
        for k in range(25):
            E.run([f"loadstate {out}", "press B 4", "wait 60", "press DOWN 4", "wait 6", "press RIGHT 4", "wait 6",
                   "press A 4", "wait 120", f"savestate {out}"])
            if not E.where(out)[3]:
                break
    E.run([f"loadstate {out}", "wait 60", f"savestate {out}"])
    return t + finish(out, shots=f"{OUT}/end{outcome}")


def knockout():
    g = at(tower_state(hour=11), "EmbeddedTower_hns", 14, 24, "early")
    check("before noon nobody comes", E.getflag(g, K["FLAG_HOENN_HIDE_RAYQUAZA"]))
    out = walk_in(tower_state(), "down")
    check("noon: RAYQUAZA comes down, and the battle", E.where(out)[3] and E.getflag(out, K["FLAG_HOENN_SKY_TOWER_SEEN"]))
    ko = f"{OUT}/ko.ss"
    E.steps(out, ko, [])
    t = end_battle(ko, "win")
    print("    ", t[-3:])
    check("knocked out: another noon", has(t, "another noon") and E.getflag(ko, K["FLAG_HOENN_DAILY_RAYQUAZA_GONE"])
          and not E.getflag(ko, K["FLAG_HOENN_CAUGHT_RAYQUAZA"]))
    ran = f"{OUT}/ran.ss"
    E.steps(out, ran, [])
    t = end_battle(ran, "run")
    print("    ", t[-3:])
    check("ran: it can wait", has(t, "It can wait"))
    shot(ran, "ran")
    t = E.talk(E.walk(ran, f"{OUT}/ran2.ss", "UU"), f"{OUT}/ran3.ss", face="UP", presses=3, shots=f"{OUT}/ran3")
    check("and it's still there to talk to", has(t, "JADE ORB"))


def tower():
    s = E.give_item(tower_state(), f"{OUT}/tb.ss", I["ITEM_MASTER_BALL"])
    out = walk_in(s, "catch")
    # The battle's end in one poke: the wild Pokémon caught (gBattleOutcome 7 is B_OUTCOME_CAUGHT).
    ok = E.where(out)[3]
    check("the battle", ok)
    cm = E.s("gBattleOutcome")
    main = E.s("gBattleMainFunc")
    E.run([f"loadstate {out}", f"w8 {cm:x} 7", f"w32 {main:x} {E.s('HandleEndTurn_FinishBattle') | 1}", "wait 400",
           f"savestate {out}", f"shot {OUT}/caught.png"])
    t = finish(out)
    print("    ", t)
    check("caught: the BALL is warm", has(t, "BALL is warm") and E.getflag(out, K["FLAG_HOENN_CAUGHT_RAYQUAZA"]))
    g = at(out, "MtPyre_Summit", 23, 9, "tend")
    check("next stop MT. PYRE", E.getvar(g, S) == 4)


def ending():
    s = sky(3, on=[K["FLAG_HOENN_CAUGHT_RAYQUAZA"], K["FLAG_HOENN_GOT_JADE_ORB"]])
    f = bag(s, "ef", True)
    st, t = talk_at(f, "MtPyre_Summit", 22, 6, "UP", "endfull")
    check("a full BAG: the scene, the thanks owed", has(t, "one pair of hands") and has(t, "keep it here") and E.getvar(st, S) == 5)
    st, t = talk_at(bag(st, "ef2", False), "MtPyre_Summit", 22, 6, "UP", "endowed")
    check("he hands them over", has(t, "still have something") and E.has_item(st, C["ITEM_STAR_PIECE"]) and E.getvar(st, S) == 6)
    st, t = talk_at(s, "MtPyre_Summit", 21, 5, "RIGHT", "end")
    check("from his other side", has(t, "one pair of hands") and E.getvar(st, S) == 6 and E.has_item(st, C["ITEM_STAR_PIECE"]))
    st, t = talk_at(st, "MtPyre_Summit", 22, 6, "UP", "tale", presses=2)
    check("the new tale", has(t, "that time, they did"))
    st, t = talk_at(st, "SkyPillar_Top", 14, 15, "UP", "restnone")
    check("the carving without all three", has(t, "hollow"))
    st, t = talk_at(party(st, "p3", s1=KYOGRE, s2=GROUDON, s3=RAYQUAZA), "SkyPillar_Top", 14, 15, "UP", "rest")
    check("all three rest on the roof", has(t, "looking at the view"))
    shot(st, "rest_after")
    t = E.talk(E.walk(st, f"{OUT}/rest2.ss", "LL"), f"{OUT}/rest3.ss", face="DOWN", presses=2)
    check("and they can be talked to", has(t, "looking at the view"))


def late():
    s = party(sky(0, on=[K["FLAG_HOENN_GOT_JADE_ORB"]]), "pl", s1=KYOGRE, s2=GROUDON)
    st, t = talk_at(s, "SkyPillar_Top", 14, 15, "UP", "lateorb", presses=6)
    finish(st, rounds=20)
    check("had the ORB: the meeting, and no second one", E.getvar(st, S) == 2 and not E.has_item(st, I["ITEM_JADE_ORB"]))
    g = at(sky(0, on=[K["FLAG_HOENN_CAUGHT_RAYQUAZA"], K["FLAG_HOENN_GOT_JADE_ORB"]]), "MtPyre_Summit", 23, 9, "latec")
    check("had RAYQUAZA: the ending waits", E.getvar(g, S) == 4 and not E.getflag(g, K["FLAG_HOENN_HIDE_SUMMIT_LEADERS"]))
    st, t = talk_at(sky(0, orbs=0, rewarded=False), "SkyPillar_Top", 14, 15, "UP", "lateold")
    check("both titans, no ORB story: the old way", E.has_item(st, I["ITEM_JADE_ORB"]) and E.getvar(st, S) == 0)


ALL = dict(start=start, call=call, roof=roof, tower=tower, knockout=knockout, ending=ending, late=late)
if __name__ == "__main__":
    want = sys.argv[1:] or ["all"]
    for k, f in ALL.items():
        if k in want or "all" in want:
            print(f"---- {k}", flush=True)
            f()
    print("FAILED: " + "; ".join(FAIL) if FAIL else "all OK")
    sys.exit(bool(FAIL))
