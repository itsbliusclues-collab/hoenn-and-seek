"""Polish playthrough (Dec 14, Aidan): play every OFFICER JENNY case with the world
already ahead of her. Each region starts with its story done (JOHTO: the SLOWPOKE WELL
and the RADIO TOWER; KANTO: the POWER PLANT part, MISTY's GYM, ROCKET's story; HOENN:
every BADGE) and every event lead done before she reaches its city (the ICE PATH
SNEASEL, the SQUIRTLE SQUAD, the GENGAR, the ABSOL, the WAILORD), so each brief,
"already", report, move line, call and walk-off is the one a player who runs ahead sees.
Run from ~/emu after tools/hoenn/emu/setup.sh:
    python3 .../playtest23/jenny_early_run.py [johto|kanto|hoenn|all]
Screenshots and a log (early_log.json) go to ~/emu/p23e/."""
import json, os, sys, re, glob
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, os.path.join(HERE, "..", "playtest21"))
sys.path.insert(0, HERE)
import pt
from pt import Emu, map_of, resolve, battle_npc, spots_next_to
from p21lib import script_status
import jenny_kanto_run as K

ROM = os.environ.get("ROM", "pt")
OUT = "p23e"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu(f"{ROM}.gba", f"{ROM}.elf")
K.E, K.OUT = E, OUT
NAMES = ["VAR_HOENN_JENNY_JOHTO", "VAR_HOENN_JENNY_KANTO", "VAR_HOENN_JENNY_HOENN", "VAR_HOENN_JENNY_CALLS",
         "VAR_NEWBARKTOWN_LABSTATE", "VAR_AZALEA_TOWN_STATE", "VAR_GOLDENROD_CITY_STATE", "VAR_CERULEAN_CITY_STATE",
         "VAR_KANTO_ROCKET_STORY_STATE", "FLAG_HAS_MATCH_CALL", "FLAG_HOENN_SNEASEL_STASH", "FLAG_RETURNED_MACHINE_PART",
         "FLAG_HOENN_SQUIRTLE_DONE", "FLAG_HOENN_GENGAR_DONE", "FLAG_HOENN_ABSOL_WOKEN", "FLAG_HOENN_WAILORD_MOVED",
         "FLAG_HIDE_GOLDENROD_ROCKETS", "FLAG_AMPHAROS_HEALED", "FLAG_SYS_GAME_CLEAR", "FLAG_HOENN_JENNY_GAUNTLET_WON",
         *["FLAG_BADGE%02d_GET" % i for i in range(9, 17)], *["FLAG_HOENN_STAMP_GYM_%d" % i for i in range(1, 9)]]
C = resolve(*NAMES)
K.C.update(C)
CALL_FLAGS = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                     for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
CF = resolve(*CALL_FLAGS)
CALL_ON = [v for k, v in CF.items() if not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_")]
CALL_ON += list(range(CF["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], CF["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))
CASES = {c["key"]: c for c in json.load(open(os.path.join(pt.ROOT, "data/hoenn/jenny_cases.json")))["cases"]}
LOG = []
REGION_VAR = {"JOHTO": "VAR_HOENN_JENNY_JOHTO", "KANTO": "VAR_HOENN_JENNY_KANTO", "HOENN": "VAR_HOENN_JENNY_HOENN"}
SPOT = {"SNORING": (11, 17, "LEFT"), "SQUAD": None}
CITY_XY = {"SQUAD": (31, 17)}  # VERMILION: the 2.0 officer is her


def log(name, m, texts, s, region):
    rec = {"step": name, "map": m, "texts": texts, "tracker": E.getvar(s, C[REGION_VAR[region]]), "status": script_status(s)}
    LOG.append(rec)
    print(f"== {name}: tracker {rec['tracker']} status {rec['status']}")
    for x in texts:
        print("   ", x[:180])


def talk_at(s, m, x, y, name, region, keys=None, wait=100, spot=None):
    g, n = map_of(m)
    for px, py, key in ([spot] if spot else spots_next_to(m, x, y)):
        w = E.go(s, g, n, px, py, f"{OUT}/_w.ss")
        if E.where(w)[1:3] != (px, py):
            continue
        out = f"{OUT}/{name}.ss"
        t = E.talk(w, out, face=key, keys=keys or ["A"] * 16, wait=wait, shots=f"{OUT}/{name}")
        E.steps(out, out, [("B", 4), ("wait", 60)] * 3)
        log(name, m, t, out, region)
        return out
    raise SystemExit(f"{name}: no free tile next to {m} ({x},{y})")


def jenny(s, key, name, **kw):
    c = CASES[key]
    x, y = CITY_XY.get(key, (c["city"].get("x"), c["city"].get("y")))
    kw.setdefault("spot", SPOT.get(key))
    return talk_at(s, c["city"]["map"], x, y, name, c["region"], **kw)


def lead(s, key, name, region):
    l = CASES[key]["lead"]
    if l["kind"] == "talk":
        return talk_at(s, l["map"], l["x"], l["y"], name, region, keys=["A"] * 8)
    if l["kind"] == "wild":
        return talk_at(s, l["map"], l["x"], l["y"], name, region, keys=["A"] * 70, wait=120)
    t, won = battle_npc(E, s, l["map"], l["x"], l["y"], f"{OUT}/{name}.ss", pre=12, shots=f"{OUT}/{name}")
    out = f"{OUT}/{name}.ss"
    log(name, l["map"], t + [f"(won: {won})"], out, region)
    return out


def walk_for_call(s, m, x, y, name, region):
    g, n = map_of(m)
    w = E.go(s, g, n, x, y, f"{OUT}/_c.ss")
    out = f"{OUT}/{name}.ss"
    t = []
    for _ in range(6):
        t += E.walk_read(w, out, "LR" * 40, shots=f"{OUT}/{name}", after=10)
        E.steps(out, out, [("A", 4), ("wait", 40)] * 6 + [("B", 4), ("wait", 40)] * 3)
        if any("JENNY" in x for x in t):
            break
        w = out
    log(name, m, t, out, region)
    return out


def start(flags_on=(), flags_off=(), vars_=None, hour=12):
    s = E.start_clock(E.menu(f"{ROM}/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.set_weekday(s, f"{OUT}/_2.ss", "WED")
    s = E.set_hour(s, f"{OUT}/_3.ss", hour)
    return E.poke(s, f"{OUT}/_start.ss", flags_on=[C["FLAG_HAS_MATCH_CALL"]] + CALL_ON + list(flags_on),
                  flags_off=list(flags_off), vars_=vars_ or {})


def johto():
    # The whole JOHTO story done before she leaves CHERRYGROVE, the ICE PATH's hoard found too.
    s = start(flags_on=[C["FLAG_HOENN_SNEASEL_STASH"], C["FLAG_HIDE_GOLDENROD_ROCKETS"], C["FLAG_AMPHAROS_HEALED"]],
              vars_={C["VAR_NEWBARKTOWN_LABSTATE"]: 5, C["VAR_AZALEA_TOWN_STATE"]: 5, C["VAR_GOLDENROD_CITY_STATE"]: 10})
    s = jenny(s, "SENTRET", "j1_brief")
    s = lead(s, "SENTRET", "j1_lead", "JOHTO")
    s = jenny(s, "SENTRET", "j1_report", keys=["A"] * 24)
    s = walk_for_call(s, "AzaleaTown_hns", 40, 18, "j1_call", "JOHTO")
    s = jenny(s, "TAILS", "j2_brief")
    s = lead(s, "TAILS", "j2_lead", "JOHTO")
    s = jenny(s, "TAILS", "j2_report", keys=["A"] * 24)
    s = walk_for_call(s, "OlivineCity_hns", 20, 46, "j2_call", "JOHTO")
    s = jenny(s, "MEDICINE", "j3_brief")
    s = lead(s, "MEDICINE", "j3_lead", "JOHTO")
    s = jenny(s, "MEDICINE", "j3_report", keys=["A"] * 24)
    s = walk_for_call(s, "GoldenrodCity_hns", 22, 24, "j3_call", "JOHTO")
    s = jenny(s, "UNDERGROUND", "j4_brief")
    s = lead(s, "UNDERGROUND", "j4_lead", "JOHTO")
    s = jenny(s, "UNDERGROUND", "j4_report", keys=["A"] * 24)
    s = walk_for_call(s, "BlackthornCity_hns", 20, 46, "j4_call", "JOHTO")
    s = jenny(s, "ICE_THIEF", "j5_already", keys=["A"] * 30)
    s = jenny(s, "ICE_THIEF", "j5_done", keys=["A"] * 6)


def kanto():
    # KANTO's story done before she leaves VERMILION: the part back, MISTY found, ROCKET's
    # story over, the SQUIRTLE SQUAD and the GENGAR done, every KANTO BADGE.
    s = start(flags_on=[C["FLAG_SYS_GAME_CLEAR"], C["FLAG_RETURNED_MACHINE_PART"], C["FLAG_HOENN_SQUIRTLE_DONE"],
                        C["FLAG_HOENN_GENGAR_DONE"]] + [C["FLAG_BADGE%02d_GET" % i] for i in range(9, 17)],
              vars_={C["VAR_CERULEAN_CITY_STATE"]: 3, C["VAR_KANTO_ROCKET_STORY_STATE"]: 7})
    s = jenny(s, "SQUAD", "k1_already", keys=["A"] * 30)
    s = walk_for_call(s, "CeruleanCity_hns", 20, 23, "k1_call", "KANTO")
    s = jenny(s, "LOOKOUT", "k2_brief")
    s = lead(s, "LOOKOUT", "k2_lead", "KANTO")
    s = jenny(s, "LOOKOUT", "k2_report", keys=["A"] * 24)
    s = walk_for_call(s, "CeladonCity_hns", 35, 27, "k2_call", "KANTO")
    s = jenny(s, "BACK_ROOM", "k3_brief")
    s = E.set_hour(s, f"{OUT}/_n.ss", 22)
    s = lead(s, "BACK_ROOM", "k3_lead", "KANTO")
    s = E.set_hour(s, f"{OUT}/_d.ss", 12)
    s = jenny(s, "BACK_ROOM", "k3_report", keys=["A"] * 24)
    s = walk_for_call(s, "LavenderTown_hns", 20, 10, "k3_call", "KANTO")
    s = jenny(s, "SHADOWS", "k4_already", keys=["A"] * 30)
    s = walk_for_call(s, "ViridianCity_hns", 30, 20, "k4_call", "KANTO")
    s = K.gauntlet(s, "k5_gauntlet", from_key="LEFT")
    s = jenny(s, "GAUNTLET", "k5_done", keys=["A"] * 6)


def hoenn():
    # Every BADGE, the ABSOL and the WAILORD before she leaves OLDALE.
    s = start(flags_on=[C["FLAG_HOENN_ABSOL_WOKEN"], C["FLAG_HOENN_WAILORD_MOVED"]]
              + [C["FLAG_HOENN_STAMP_GYM_%d" % i] for i in range(1, 9)])
    s = jenny(s, "ZIGZAGOON", "h1_brief")
    s = lead(s, "ZIGZAGOON", "h1_lead", "HOENN")
    s = jenny(s, "ZIGZAGOON", "h1_report", keys=["A"] * 24)
    s = walk_for_call(s, "DewfordTown", 8, 13, "h1_call", "HOENN")
    s = jenny(s, "SANDCASTLES", "h2_brief")
    s = lead(s, "SANDCASTLES", "h2_lead", "HOENN")
    s = jenny(s, "SANDCASTLES", "h2_report", keys=["A"] * 24)
    s = walk_for_call(s, "MauvilleCity", 20, 10, "h2_call", "HOENN")
    s = jenny(s, "SHOPLIFTER", "h3_brief")
    s = lead(s, "SHOPLIFTER", "h3_lead", "HOENN")
    s = jenny(s, "SHOPLIFTER", "h3_report", keys=["A"] * 24)
    s = walk_for_call(s, "FortreeCity", 10, 10, "h3_call", "HOENN")
    s = jenny(s, "BAD_LUCK", "h4_already", keys=["A"] * 30)
    s = walk_for_call(s, "PacifidlogTown", 16, 15, "h4_call", "HOENN")
    s = jenny(s, "SNORING", "h5_already", keys=["A"] * 30)
    s = jenny(s, "SNORING", "h5_done", keys=["A"] * 6)


if __name__ == "__main__":
    which = sys.argv[1] if len(sys.argv) > 1 else "all"
    for name, fn in (("johto", johto), ("kanto", kanto), ("hoenn", hoenn)):
        if which in ("all", name):
            fn()
    json.dump(LOG, open(os.path.join(os.path.expanduser("~/emu"), OUT, f"early_log_{which}.json"), "w"), indent=1)
