"""Sinnoh visitors, parts S2-S4 (Dec 21; hoenn-docs/sinnoh-cameos-plan.md).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
For each of KANTO's ROARK, GARDENIA, LUCIAN and HOENN's BYRON, BERTHA: out on one
of their days and hours, gone on a day off; the first talk (MET set); a second
talk without their region's title (no battle); with the title, the challenge, a
win, the gift. Then the VS. SEEKER: MAYLENE, beaten this week, takes a second
battle that day once you hold it (the daily flag), and not a third. Then a mention:
BROCK, beaten, tells you ROARK is at the museum (once).
Screenshots + log in ~/emu/sinnoh_s2/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)
from pt import Emu, map_of, resolve, spots_next_to
from hoenn_items import item_ids

OUT = "sinnoh_s2"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
ITEM_VS_SEEKER = 714
BROCK_XY = (6, 5)
# name, map, (x, y), (a day, hour) they're out, a day they're not, gift, the title flag
V = [
    ("ROARK", "PewterCity_Museum_1F_hns", (4, 5), ("SAT", 9), "MON", "ITEM_WEAKNESS_POLICY", "FLAG_IS_KANTO_CHAMPION"),
    ("GARDENIA", "CeladonCity_hns", (5, 31), ("MON", 9), "SUN", "ITEM_BIG_ROOT", "FLAG_IS_KANTO_CHAMPION"),
    ("LUCIAN", "SaffronCity_hns", (54, 33), ("TUE", 22), "MON", "ITEM_WISE_GLASSES", "FLAG_IS_KANTO_CHAMPION"),
    ("BYRON", "RustboroCity", (13, 17), ("MON", 9), "SUN", "ITEM_ASSAULT_VEST", "FLAG_HOENN_STAMP_WALLACE"),
    ("BERTHA", "LavaridgeTown", (8, 9), ("WED", 12), "SUN", "ITEM_LEFTOVERS", "FLAG_HOENN_STAMP_WALLACE"),
]
ORDER = ["MAYLENE", "WAKE", "FANTINA", "CANDICE", "AARON", "ROARK", "GARDENIA", "LUCIAN", "BYRON", "BERTHA"]
NAMES = ["FLAG_SYS_GAME_CLEAR", "FLAG_HAS_MATCH_CALL", "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_STAMP_WALLACE",
         "HOENN_VISITOR_WEEKLY_FLAGS", "HOENN_VISITOR_DAILY_FLAGS", "FLAG_DEFEATED_PEWTER_GYM",
         "FLAG_HIDE_DOJO_BROCK", "FLAG_HOENN_MENTIONED_VISITOR_ROARK", "FLAG_HOENN_MET_VISITOR_MAYLENE",
         "FLAG_HOENN_BEAT_VISITOR_MAYLENE", "FLAG_HOENN_HIDE_VISITOR_MAYLENE", "FLAG_HOENN_MET_VISITOR_ROARK"]
for v in V:
    NAMES += [f"FLAG_HOENN_{k}_VISITOR_{v[0]}" for k in ("HIDE", "MET", "BEAT")]
C = resolve(*sorted(set(NAMES)))
ITEMS = item_ids(*[v[5] for v in V])
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print("== " + step)
    for t in texts:
        print("     " + t.replace("\n", " | ")[:220])


def settle(state, name):
    out = f"{OUT}/{name}_settled.ss"
    E.run([f"loadstate {state}"] + ["press B 4", "wait 40"] * 10 + [f"savestate {out}"])
    return out


def visit(state, mapname, xy, name):
    g, n = map_of(mapname)
    sx, sy, face = [s for s in spots_next_to(mapname, *xy) if s[2] != "LEFT" or mapname != "CianwoodCity_hns"][0]
    return E.go(state, g, n, sx, sy, f"{OUT}/{name}_go.ss"), face


def talk(st, face, name, presses=8, keys=None):
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, wait=100, shots=f"{OUT}/{name}", keys=keys)
    show(name, t)
    return settle(out, name), t


def win(state, name):
    bm, ep = E.s("gBattleMons"), E.s("gEnemyParty")
    cmds = [f"loadstate {state}", "wait 700"] + [f"w16 {ep + 100 * i + 86:x} 0" for i in range(1, 6)]
    cmds += [f"w16 {bm + 136 + 42:x} 1"]  # once: a foe knocked out and set back to 1 HP hangs the battle
    for _ in range(120):
        cmds += [f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    cmds += [f"savestate {OUT}/{name}.ss", f"shot {OUT}/{name}.png"]
    E.run(cmds)
    return f"{OUT}/{name}.ss"


def battle_then_settle(state, face, name):
    t = E.talk(state, f"{OUT}/{name}.ss", face=face, presses=6, wait=100, shots=f"{OUT}/{name}")
    show(name, t)
    w = win(f"{OUT}/{name}.ss", f"{name}_won")
    t = E.talk(w, f"{OUT}/{name}_after.ss", presses=18, wait=100, shots=f"{OUT}/{name}_after")
    show(f"{name}_after", t)
    return settle(f"{OUT}/{name}_after.ss", f"{name}_after")


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.poke(s, f"{OUT}/_2.ss", flags_off=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_SYS_GAME_CLEAR"],
                                          C["FLAG_IS_KANTO_CHAMPION"], C["FLAG_HOENN_STAMP_WALLACE"]])
s = E.set_battle_style(s, f"{OUT}/_3.ss")
base = s

for v in V:
    nm = v[0].lower()
    i = ORDER.index(v[0])
    off = E.set_weekday(base, f"{OUT}/{nm}_off_day.ss", v[4])
    off = E.set_hour(off, f"{OUT}/{nm}_off_h.ss", v[3][1])
    o, _ = visit(off, v[1], v[2], f"{nm}_off")
    check(f"{v[0]} isn't out on {v[4]}", E.getflag(o, C[f"FLAG_HOENN_HIDE_VISITOR_{v[0]}"]))

    on = E.set_weekday(base, f"{OUT}/{nm}_on_day.ss", v[3][0])
    on = E.set_hour(on, f"{OUT}/{nm}_on_h.ss", v[3][1])
    st, face = visit(on, v[1], v[2], f"{nm}_on")
    check(f"{v[0]} is out on {v[3][0]} at {v[3][1]}", not E.getflag(st, C[f"FLAG_HOENN_HIDE_VISITOR_{v[0]}"]))
    E.run([f"loadstate {st}", f"shot {OUT}/{nm}_scene.png"])
    a, t = talk(st, face, f"{nm}_first")
    check(f"{v[0]}: first talk sets MET", E.getflag(a, C[f"FLAG_HOENN_MET_VISITOR_{v[0]}"]))
    # the JOHTO title alone isn't enough
    j = E.poke(a, f"{OUT}/{nm}_johto.ss", flags_on=[C["FLAG_SYS_GAME_CLEAR"]])
    a, t = talk(j, face, f"{nm}_again", presses=4)
    check(f"{v[0]}: no battle before {v[6]}", not E.getflag(a, C[f"FLAG_HOENN_BEAT_VISITOR_{v[0]}"]))

    champ = E.poke(a, f"{OUT}/{nm}_champ.ss", flags_on=[C[v[6]]])
    w = battle_then_settle(champ, face, f"{nm}_yes")
    check(f"{v[0]}: beaten (BEAT + this week's flag)", E.getflag(w, C[f"FLAG_HOENN_BEAT_VISITOR_{v[0]}"])
          and E.getflag(w, C["HOENN_VISITOR_WEEKLY_FLAGS"] + i))
    check(f"{v[0]}: gift {v[5]} in the BAG", E.has_item(w, ITEMS[v[5]]))

# VS. SEEKER: MAYLENE, beaten this week
weekly, daily = C["HOENN_VISITOR_WEEKLY_FLAGS"], C["HOENN_VISITOR_DAILY_FLAGS"]
m = E.set_weekday(base, f"{OUT}/seek_d.ss", "MON")
m = E.set_hour(m, f"{OUT}/seek_h.ss", 9)
m = E.poke(m, f"{OUT}/seek_p.ss", flags_on=[C["FLAG_SYS_GAME_CLEAR"], C["FLAG_HOENN_MET_VISITOR_MAYLENE"],
                                             C["FLAG_HOENN_BEAT_VISITOR_MAYLENE"], weekly + 0])
st, face = visit(m, "CianwoodCity_hns", (16, 33), "seek_noitem")
a, t = talk(st, face, "seek_noitem", presses=4)
check("MAYLENE: beaten this week, no VS. SEEKER: no battle", not E.getflag(a, daily + 0)
      and "SEEKER" not in " ".join(t))
sk = E.give_item(a, f"{OUT}/seek_item.ss", ITEM_VS_SEEKER, 1, pocket=5)
w = battle_then_settle(sk, face, "seek_battle")
check("MAYLENE: VS. SEEKER rematch won sets today's flag", E.getflag(w, daily + 0))
d, t = talk(w, face, "seek_done", presses=4)
check("MAYLENE: no third battle today", "SEEKER" not in " ".join(t))

# mention: BROCK, beaten, on a weekday
b = E.set_weekday(base, f"{OUT}/brock_d.ss", "MON")
b = E.set_hour(b, f"{OUT}/brock_h.ss", 12)
b = E.poke(b, f"{OUT}/brock_p.ss", flags_on=[C["FLAG_DEFEATED_PEWTER_GYM"], C["FLAG_HIDE_DOJO_BROCK"]],
           flags_off=[C["FLAG_HOENN_MET_VISITOR_ROARK"]])
st, face = visit(b, "PewterCity_Gym_hns", BROCK_XY, "brock")
a, t = talk(st, face, "brock_first", presses=10)
check("BROCK mentions ROARK", E.getflag(a, C["FLAG_HOENN_MENTIONED_VISITOR_ROARK"]) and "ROARK" in " ".join(t))
a, t = talk(a, face, "brock_again", presses=10)
check("BROCK mentions ROARK only once", "ROARK" not in " ".join(t))

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
