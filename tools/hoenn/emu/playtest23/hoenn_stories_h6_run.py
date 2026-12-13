"""2.3 stories, Hoenn line 6: the VOLBEAT light show (H43), the WINSTRATES' anniversary
(H45), the cable car's day off (H46).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h6_run.py [volbeat|winstrate|cable|all]
H43: the yard Pokémon are themselves by day -> FRIDAY night they dance over the pond and the
     dim VOLBEAT sits on the bank -> PRETTY PETAL's flower -> its tail lights -> TM114.
H45: nothing before VICKY is beaten -> VICTOR asks -> VERMILION's port gives the letter ->
     WIDE LENS -> the weekly four-battle family match, then "next week".
H46: a normal day, the cable car runs -> the rain day: staff car up, the family follows you,
     they wait in ROUTE 112's station, LAVA COOKIES; leaving the way down sends them back.
Screenshots + log in ~/emu/h6/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids

OUT = "h6"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_VOLBEAT_MET", "FLAG_HOENN_VOLBEAT_FLOWER", "FLAG_HOENN_VOLBEAT_DONE",
            "FLAG_HOENN_VOLBEAT_REWARD", "FLAG_HOENN_WINSTRATE_TOLD", "FLAG_HOENN_WINSTRATE_LETTER",
            "FLAG_HOENN_WINSTRATE_DONE", "FLAG_HOENN_WEEKLY_WINSTRATES", "FLAG_HOENN_CABLE_LEADING",
            "FLAG_HOENN_CABLE_DONE", "FLAG_HOENN_HIDE_CABLE_TOP", "FLAG_HOENN_HIDE_CABLE_BOTTOM",
            "HOENN_TRAINER_FLAGS_START", "HOENN_TRAINERS_START", "TRAINER_VICKY",
            "FLAG_HOENN_MAIDEN_KEEPER", "FLAG_HOENN_MAIDEN_LETTER")
C.update(item_ids("ITEM_TM114", "ITEM_WIDE_LENS", "ITEM_LAVA_COOKIE"))
VICKY_BEATEN = C["HOENN_TRAINER_FLAGS_START"] + C["TRAINER_VICKY"] - C["HOENN_TRAINERS_START"]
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


def talk_at(state, mp, x, y, face, out, presses=8, shots=None, keys=None):
    g = E.go(state, *mp, x, y, out.replace(".ss", "g.ss"))
    return E.talk(g, out, face=face, presses=presses, shots=shots, keys=keys)


R117 = map_of("Route117")
SHOP = map_of("Route104_PrettyPetalFlowerShop")


def volbeat():
    s = base()
    g = E.go(s, *R117, 21, 5, f"{OUT}/v0.ss")
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/yard_day.png"])
    st = E.set_hour(E.set_weekday(s, f"{OUT}/v1w.ss", "FRI"), f"{OUT}/v1h.ss", 22)
    g = E.go(st, *R117, 21, 5, f"{OUT}/v1.ss")
    E.run([f"loadstate {g}", "wait 60", f"shot {OUT}/show_night.png"])
    t = talk_at(st, R117, 21, 4, "UP", f"{OUT}/v2.ss", presses=4, shots=f"{OUT}/volbeat_dim")
    show("the dim VOLBEAT", t)
    st = settle(f"{OUT}/v2.ss")
    check("met the dim VOLBEAT", E.getflag(st, C["FLAG_HOENN_VOLBEAT_MET"]) and any("dark" in x for x in t))
    t = talk_at(st, SHOP, 4, 7, "UP", f"{OUT}/v3.ss", presses=8, shots=f"{OUT}/petal_flower")
    show("PRETTY PETAL", t)
    st = settle(f"{OUT}/v3.ss")
    check("flower dusted", E.getflag(st, C["FLAG_HOENN_VOLBEAT_FLOWER"]))
    st = E.set_hour(E.set_weekday(st, f"{OUT}/v4w.ss", "FRI"), f"{OUT}/v4h.ss", 22)
    t = talk_at(st, R117, 21, 4, "UP", f"{OUT}/v4.ss", presses=8, shots=f"{OUT}/volbeat_lit")
    show("the flower", t)
    st = settle(f"{OUT}/v4.ss")
    check("tail lit", E.getflag(st, C["FLAG_HOENN_VOLBEAT_DONE"]) and any("lit up" in x for x in t))
    g = E.go(st, *R117, 21, 5, f"{OUT}/v5.ss")
    E.run([f"loadstate {g}", "wait 60", f"shot {OUT}/show_lit.png"])
    t = talk_at(st, SHOP, 4, 7, "UP", f"{OUT}/v6.ss", presses=8, shots=f"{OUT}/petal_tm")
    show("PRETTY PETAL thanks", t)
    st = settle(f"{OUT}/v6.ss")
    check("TM114", E.has_item(st, C["ITEM_TM114"]) and E.getflag(st, C["FLAG_HOENN_VOLBEAT_REWARD"]))
    st = E.set_weekday(st, f"{OUT}/v7w.ss", "SAT")
    g = E.go(st, *R117, 21, 5, f"{OUT}/v7.ss")
    t = E.talk(g, f"{OUT}/v7t.ss", face="UP", presses=3)
    check("no show on SATURDAY night (the bank tile is empty)", not any("VOLBEAT" in x for x in t))


HOUSE = map_of("Route111_WinstrateFamilysHouse")
PORT = map_of("VermilionCity_PortInside_hns")


def winstrate():
    s = base()
    t = talk_at(s, HOUSE, 4, 6, "UP", f"{OUT}/w0.ss", presses=4)
    check("VICTOR's own line before VICKY is beaten", not any("anniversary" in x for x in t))
    st = E.poke(settle(f"{OUT}/w0.ss"), f"{OUT}/w1p.ss", flags_on=[VICKY_BEATEN])
    t = talk_at(st, HOUSE, 4, 6, "UP", f"{OUT}/w1.ss", presses=8, shots=f"{OUT}/victor_told")
    show("VICTOR tells you", t)
    st = settle(f"{OUT}/w1.ss")
    check("told", E.getflag(st, C["FLAG_HOENN_WINSTRATE_TOLD"]))
    t = talk_at(st, HOUSE, 7, 6, "UP", f"{OUT}/w1v.ss", presses=4, keys=["A"] * 4)
    show("VIVI (hint NPC)", t)
    st = settle(f"{OUT}/w1v.ss")
    t = talk_at(st, PORT, 3, 6, "UP", f"{OUT}/w2.ss", presses=6, shots=f"{OUT}/port_letter")
    show("VERMILION port", t)
    st = settle(f"{OUT}/w2.ss")
    check("letter", E.getflag(st, C["FLAG_HOENN_WINSTRATE_LETTER"]))
    t = talk_at(st, HOUSE, 4, 6, "UP", f"{OUT}/w3.ss", presses=12, shots=f"{OUT}/victor_reads")
    show("VICTOR reads it", t)
    st = settle(f"{OUT}/w3.ss")
    check("WIDE LENS + done", E.has_item(st, C["ITEM_WIDE_LENS"]) and E.getflag(st, C["FLAG_HOENN_WINSTRATE_DONE"]))
    t = talk_at(st, HOUSE, 4, 6, "UP", f"{OUT}/w4.ss", presses=4, shots=f"{OUT}/match_ask")
    show("family match", t)
    st, k, seen = f"{OUT}/w4.ss", 0, []
    while E.where(st)[3] and k < 8:
        E.run([f"loadstate {st}"] + ["press B 4", "wait 30"] * 25 + [f"savestate {OUT}/w5b_{k}.ss"])
        t, inb = E.fight(f"{OUT}/w5b_{k}.ss", f"{OUT}/w5_{k}.ss", rounds=80, shots=f"{OUT}/match{k}", every=20, guard=True, hp=1)
        seen += [x for x in t if "sent out" in x or "defeated" in x]
        st, k = f"{OUT}/w5_{k}.ss", k + 1
    show("the battles", seen)
    st = settle(st, tries=12)
    check("weekly match won", E.getflag(st, C["FLAG_HOENN_WEEKLY_WINSTRATES"]))
    t = talk_at(st, HOUSE, 4, 6, "UP", f"{OUT}/w6.ss", presses=4)
    show("again this week", t)
    check("next week line", any("next week" in x for x in t))


R112S = map_of("Route112_CableCarStation")
TOPS = map_of("MtChimney_CableCarStation")
JAGGED = map_of("JaggedPass")


def cable():
    s = E.set_weather_stage(base(), f"{OUT}/c0w.ss", 1)  # not ROUTE 112's rain day
    t = talk_at(s, R112S, 6, 7, "UP", f"{OUT}/c0.ss", keys=["A", "B", "A", "A"])
    show("a normal day", t)
    check("the cable car runs", any("ready" in x.lower() for x in t))
    st = E.set_weather_stage(settle(f"{OUT}/c0.ss"), f"{OUT}/c1w.ss", 0)  # (0 + offset 2) % 4 == 2
    g = E.go(st, *R112S, 6, 7, f"{OUT}/c1g.ss")
    check("no family below yet", E.getflag(g, C["FLAG_HOENN_HIDE_CABLE_BOTTOM"]))
    t = E.talk(g, f"{OUT}/c1.ss", face="UP", presses=3, shots=f"{OUT}/staff_car")
    show("rain day, ROUTE 112's attendant", t)
    check("closed, staff car offered", any("staff car" in x for x in t))
    g = E.go(settle(f"{OUT}/c1.ss"), *TOPS, 6, 7, f"{OUT}/c2g.ss")
    check("family at the top", not E.getflag(g, C["FLAG_HOENN_HIDE_CABLE_TOP"]))
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/family_top.png"])
    t = E.talk(g, f"{OUT}/c2a.ss", face="UP", presses=3)
    show("top attendant", t)
    check("top: take JAGGED PASS", any("JAGGED" in x for x in t))
    t = talk_at(settle(f"{OUT}/c2a.ss"), TOPS, 9, 9, "UP", f"{OUT}/c3.ss", presses=8, shots=f"{OUT}/family_ask")
    show("the family", t)
    st = settle(f"{OUT}/c3.ss")
    check("leading", E.getflag(st, C["FLAG_HOENN_CABLE_LEADING"]))
    # leaving the way down sends them back up
    g = E.go(st, *map_of("LavaridgeTown"), 10, 10, f"{OUT}/c4g.ss")
    check("left the way down: not leading", not E.getflag(g, C["FLAG_HOENN_CABLE_LEADING"]))
    g = E.go(g, *TOPS, 6, 8, f"{OUT}/c4t.ss")
    check("family back at the top", not E.getflag(g, C["FLAG_HOENN_HIDE_CABLE_TOP"]))
    t = talk_at(g, TOPS, 9, 9, "UP", f"{OUT}/c5.ss", presses=8)
    st = settle(f"{OUT}/c5.ss")
    g = E.go(st, *JAGGED, 18, 10, f"{OUT}/c6j.ss")
    check("still leading on JAGGED PASS", E.getflag(g, C["FLAG_HOENN_CABLE_LEADING"]))
    g = E.go(g, *R112S, 9, 9, f"{OUT}/c6g.ss")
    check("family below", not E.getflag(g, C["FLAG_HOENN_HIDE_CABLE_BOTTOM"]))
    E.run([f"loadstate {g}", "wait 30", f"shot {OUT}/family_bottom.png"])
    t = E.talk(g, f"{OUT}/c7.ss", face="UP", presses=8, shots=f"{OUT}/family_thanks")
    show("the family below", t)
    st = settle(f"{OUT}/c7.ss")
    check("LAVA COOKIES + done", E.has_item(st, C["ITEM_LAVA_COOKIE"]) and E.getflag(st, C["FLAG_HOENN_CABLE_DONE"])
          and not E.getflag(st, C["FLAG_HOENN_CABLE_LEADING"]))
    t = talk_at(st, R112S, 6, 7, "UP", f"{OUT}/c8.ss", presses=3)
    check("closed, no staff car after", any("closed" in x for x in t) and not any("staff car" in x for x in t))


which = sys.argv[1] if len(sys.argv) > 1 else "all"
for name, fn in (("volbeat", volbeat), ("winstrate", winstrate), ("cable", cable)):
    if which in (name, "all"):
        fn()
print("FAILURES:", FAIL or "none")
