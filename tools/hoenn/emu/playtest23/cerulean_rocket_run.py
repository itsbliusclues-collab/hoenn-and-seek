"""Dec 11 (Aidan): the CERULEAN chapter of ROCKET's return, played in the emulator.
Run from ~/emu after tools/hoenn/emu/setup.sh:
    python3 .../playtest23/cerulean_rocket_run.py ROM ELF BASE.ss OUTDIR [step ...]
ROM/ELF/BASE pick the build (run it on a build from before the change too, for
before/after pictures). Steps: vermilion, gym, plant, cape, lookout, engineers, misty, solo, exec, all.
Writes screenshots and texts to ~/emu/OUTDIR/."""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, os.path.join(HERE, "..", "playtest21"))
from pt import Emu, map_of, resolve, talk_to
from p21lib import script_status

ROM, ELF, BASE, OUT = sys.argv[1:5]
STEPS = sys.argv[5:] or ["all"]
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu(ROM, ELF)
C = resolve("VAR_HOENN_JENNY_KANTO", "VAR_KANTO_ROCKET_STORY_STATE", "VAR_CERULEAN_CITY_STATE",
            "FLAG_HAS_MATCH_CALL", "FLAG_RETURNED_MACHINE_PART", "FLAG_HOENN_SQUIRTLE_DONE",
            "FLAG_HIDE_CERULEAN_CAPE_ROCKET", "FLAG_HIDE_CERULEAN_GYM_ROCKET", "FLAG_HIDDEN_ITEM_MACHINE_PART",
            "FLAG_HIDE_ROUTE25_MISTY", "FLAG_HIDE_CERULEAN_GYM_TRAINERS", "FLAG_DISABLE_TRAINERS")
LOG = []


def rec(name, texts, s):
    LOG.append({"step": name, "texts": texts, "where": E.where(s), "status": script_status(s),
                "rocket": E.getvar(s, C["VAR_KANTO_ROCKET_STORY_STATE"]),
                "jenny": E.getvar(s, C["VAR_HOENN_JENNY_KANTO"])})
    print(f"== {name}: {LOG[-1]['where']} rocket {LOG[-1]['rocket']} jenny {LOG[-1]['jenny']} status {LOG[-1]['status']}")
    for t in texts:
        print("   ", t[:200])


def at(s, m, x, y, name):
    g, n = map_of(m)
    w = E.go(s, g, n, x, y, f"{OUT}/{name}_w.ss")
    E.steps(w, w, [("wait", 30), ("shot", f"{OUT}/{name}_arrive.png")])
    return w


def talk(s, face, name, keys, wait=100):
    out = f"{OUT}/{name}.ss"
    t = E.talk(s, out, face=face, keys=keys, wait=wait, shots=f"{OUT}/{name}")
    rec(name, t, out)
    return out


def film(s, name, frames=24, every=10, press_a=0):
    """Screenshots every `every` frames (a walk-off). The first `press_a` frames
    press A first, to close the last boxes before the walk."""
    out = f"{OUT}/{name}.ss"
    keys = []
    for i in range(frames):
        if i < press_a:
            keys += [("A", 2)]
        keys += [("wait", every), ("shot", f"{OUT}/{name}_{i:02d}.png")]
    E.steps(s, out, keys)
    return out


def setup():
    s = E.start_clock(E.menu(BASE, f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
    s = E.set_hour(s, f"{OUT}/_2.ss", 12)
    # As the S.S. AQUA leaves you in VERMILION (SSAqua_1F_hns's flagheap).
    return E.poke(s, f"{OUT}/start.ss",
                  flags_on=[C["FLAG_HIDE_CERULEAN_CAPE_ROCKET"], C["FLAG_HIDE_CERULEAN_GYM_ROCKET"],
                            C["FLAG_HIDDEN_ITEM_MACHINE_PART"], C["FLAG_HIDE_ROUTE25_MISTY"],
                            C["FLAG_HIDE_CERULEAN_GYM_TRAINERS"], C["FLAG_DISABLE_TRAINERS"]],
                  flags_off=[C["FLAG_HAS_MATCH_CALL"], C["FLAG_RETURNED_MACHINE_PART"], C["FLAG_HOENN_SQUIRTLE_DONE"]],
                  vars_={C["VAR_KANTO_ROCKET_STORY_STATE"]: 0, C["VAR_CERULEAN_CITY_STATE"]: 0,
                         C["VAR_HOENN_JENNY_KANTO"]: 0})


def state(s, name, rocket=None, cerulean=None, jenny=None, on=(), off=()):
    v = {}
    if rocket is not None: v[C["VAR_KANTO_ROCKET_STORY_STATE"]] = rocket
    if cerulean is not None: v[C["VAR_CERULEAN_CITY_STATE"]] = cerulean
    if jenny is not None: v[C["VAR_HOENN_JENNY_KANTO"]] = jenny
    return E.poke(s, f"{OUT}/{name}.ss", flags_on=[C[f] for f in on], flags_off=[C[f] for f in off], vars_=v)


if __name__ == "__main__":
    s0 = setup()
    do = lambda k: "all" in STEPS or k in STEPS
    if do("vermilion"):
        w = at(s0, "VermilionCity_hns", 31, 18, "v1")
        b = talk(w, "UP", "v1_brief", ["A"] * 12)
        b = state(b, "v1_done", on=["FLAG_HOENN_SQUIRTLE_DONE"])
        w = at(b, "VermilionCity_hns", 31, 18, "v2")
        # The report: A until the move line's last box, then film the walk-off.
        r = talk(w, "UP", "v2_report", ["A"] * 8, wait=90)
        film(r, "v2_walk", frames=60, every=12, press_a=30)
    if do("gym"):
        w = at(s0, "CeruleanCity_Gym_hns", 4, 17, "g1")
        talk(w, "UP", "g1_statue", ["A"] * 5)
        w = at(s0, "CeruleanCity_hns", 36, 32, "g2")
        talk(w, "UP", "g2_sign", ["A"] * 5)
        # The fisher wanders: try each side until he answers.
        t = talk_to(E, s0, "CeruleanCity_hns", "Fisher", f"{OUT}/g3_fisher.ss", presses=4,
                    shots=f"{OUT}/g3_fisher")
        rec("g3_fisher", t, f"{OUT}/g3_fisher.ss")
    if do("plant"):
        j = state(s0, "p_jenny", jenny=4)
        w = at(j, "Route10_PowerPlantEntrance_hns", 3, 19, "p1")
        talk(w, "UP", "p1_jenny", ["A"] * 6)
        w = at(s0, "Route10_PowerPlantEntrance_hns", 3, 19, "p0")
        talk(w, "UP", "p0_cop", ["A"] * 6)
        # The scene: walk down onto the trigger at state 1, from each of its two tiles.
        for x, tag in ((6, "p2"), (7, "p3")):
            j1 = state(j, f"{tag}_s1", rocket=1)
            w = at(j1, "Route10_PowerPlantEntrance_hns", x, 14, tag)
            w = E.steps(w, f"{OUT}/{tag}_step.ss", ["DOWN", ("wait", 10)])
            t = talk(w, None, f"{tag}_scene", ["A"] * 6, wait=110)
            film(t, f"{tag}_leave", frames=50, every=12, press_a=30)
        # The officer's version (JENNY still in VERMILION).
        c1 = state(s0, "p4_s1", rocket=1)
        w = at(c1, "Route10_PowerPlantEntrance_hns", 6, 14, "p4")
        w = E.steps(w, f"{OUT}/p4_step.ss", ["DOWN", ("wait", 10)])
        talk(w, None, "p4_cop_scene", ["A"] * 10, wait=110)
    if do("cape"):
        w = at(s0, "Route25_hns", 100, 19, "c1")
        talk(w, "UP", "c1_man", ["A"] * 4)
        w = at(s0, "Route25_hns", 101, 17, "c2")  # MISTY is at (100,17)
        talk(w, "LEFT", "c2_misty", ["A"] * 6)
        c = state(s0, "c3_s", rocket=7, cerulean=2, on=["FLAG_RETURNED_MACHINE_PART"])
        w = at(c, "Route25_hns", 99, 23, "c3")
        w = E.steps(w, f"{OUT}/c3_walk.ss", ["UP", "UP", ("wait", 10)])
        talk(w, None, "c3_scene", ["A"] * 16, wait=110)
    if do("lookout"):
        for r, cer, ret, tag in ((2, 0, False, "l2"), (3, 0, False, "l3"), (5, 0, False, "l5"), (6, 0, False, "l6"),
                                 (7, 2, True, "l7"), (7, 3, True, "l8")):
            st = state(s0, f"{tag}_s", rocket=r, cerulean=cer, jenny=4, on=["FLAG_RETURNED_MACHINE_PART"] if ret else [])
            if cer >= 3:
                st = state(st, f"{tag}_s2", off=["FLAG_HIDE_CERULEAN_GYM_TRAINERS"])
            w = at(st, "CeruleanCity_hns", 35, 9, tag)
            talk(w, "UP", f"{tag}_jenny", ["A"] * 8)
        st = state(s0, "l1_s", rocket=1, jenny=4)
        at(st, "CeruleanCity_hns", 35, 9, "l1")  # state 1: she's at the POWER PLANT, not here
    if do("engineers"):
        w = at(s0, "Route9_PokemonCenter_hns", 3, 6, "e1")
        talk(w, "UP", "e1_engineer", ["A"] * 5)
        w = at(s0, "Route9_PokemonCenter_hns", 1, 7, "e2")
        talk(w, "UP", "e2_engineer", ["A"] * 4)
    if do("misty"):
        # MISTY back in her GYM (after the cape): the intro before her battle, then her line once beaten.
        m = state(s0, "m_s", rocket=7, cerulean=3, on=["FLAG_RETURNED_MACHINE_PART"],
                  off=["FLAG_HIDE_CERULEAN_GYM_TRAINERS"])
        w = at(m, "CeruleanCity_Gym_hns", 7, 7, "m1")
        talk(w, "UP", "m1_intro", ["A"] * 8)
        m = E.set_weekday(m, f"{OUT}/m2_wed.ss", "WED")  # beaten = away on weekends
        d = E.poke(m, f"{OUT}/m2_s.ss", flags_on=[resolve("FLAG_DEFEATED_CERULEAN_GYM")["FLAG_DEFEATED_CERULEAN_GYM"]])
        w = at(d, "CeruleanCity_Gym_hns", 7, 7, "m2")
        talk(w, "UP", "m2_after", ["A"] * 6)
    if do("solo"):
        # Everything in CERULEAN already done before VERMILION's report: her move line says so.
        b = state(s0, "so_s", rocket=7, cerulean=3, jenny=1, on=["FLAG_RETURNED_MACHINE_PART", "FLAG_HOENN_SQUIRTLE_DONE"],
                  off=["FLAG_HIDE_CERULEAN_GYM_TRAINERS"])
        w = at(b, "VermilionCity_hns", 31, 18, "so1")
        talk(w, "UP", "so1_report", ["A"] * 14, wait=90)
    if do("exec"):
        # The executive (PROTON) in the tall grass west of NUGGET BRIDGE, once JENNY has briefed you.
        e = state(s0, "x_s", rocket=7, cerulean=3, jenny=5, on=["FLAG_RETURNED_MACHINE_PART"],
                  off=["FLAG_HIDE_CERULEAN_GYM_TRAINERS"])
        w = at(e, "Route24_hns", 9, 12, "x1")
        talk(w, "DOWN", "x1_proton", ["A"] * 6, wait=110)
    json.dump(LOG, open(os.path.join(os.path.expanduser("~/emu"), OUT, "log.json"), "w"), indent=1, ensure_ascii=False)
