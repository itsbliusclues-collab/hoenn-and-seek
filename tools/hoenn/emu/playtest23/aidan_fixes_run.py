"""The four things found while testing #409-#418 together (Dec 24), and their fixes.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/aidan_fixes_run.py [flee|lose|derby|pail|all]
Each part starts from the base save, so copies of ~/emu can run different parts at once.
flee:  SCOTT's scout used to run from a lead at 20% HP or less, and that counted as losing.
lose:  losing to three scouts on a NUZLOCKE: nobody is buried, everyone is back and healthy.
derby: the first win with 0, 1 and 2 free slots: with too few he waits, and nothing is lost.
pail:  the WAILMER PAIL on a patch, by talking and by SELECT: he waters it and says so.
The parts borrow the helpers of the stories' own test scripts. Pictures in their folders."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, ".."), os.path.join(HERE, "../..")]
FAIL = []


def helpers(name):
    """Another run script's functions, without its last line, main()."""
    path = f"{HERE}/{name}_run.py"
    src = re.sub(r"\nmain\(\)\s*$", "\n", open(path).read())
    argv, sys.argv = sys.argv, [path]
    ns = {"__file__": path, "__name__": "helpers"}
    exec(compile(src, path, "exec"), ns)
    sys.argv = argv
    return ns


def check(what, ok):
    print(f"  {'OK  ' if ok else 'FAIL'} {what}", flush=True)
    if not ok:
        FAIL.append(what)


H = helpers("hoenn_stories_h1_h9")
E, OUT = H["E"], H["OUT"]
from hoenn_items import item_ids
from resolve_consts import resolve


def full_count(st, name):
    """The debug party leaves gPlayerPartyCount at 0; healing goes by it."""
    E.run([f"loadstate {st}", f"w8 {E.s('gPlayerPartyCount'):x} 6", "wait 2", f"savestate {OUT}/{name}.ss"])
    return f"{OUT}/{name}.ss"


def to_menu(st, name):
    """From the scout's yes to the battle's first menu."""
    for _ in range(12):
        if E.where(st)[3]:
            break
        E.run([f"loadstate {st}", "press A 4", "wait 60", f"savestate {OUT}/{name}.ss"])
        st = f"{OUT}/{name}.ss"
    E.run([f"loadstate {st}"] + ["press B 4", "wait 30"] * 20 + [f"savestate {OUT}/{name}.ss"])
    return f"{OUT}/{name}.ss"


def flee():
    s = full_count(H["ready"]("fl0"), "fl1")
    lead_hp = E.s("gBattleMons") + 42
    for i, keys in ((0, 8), (1, 6)):
        name, m, x, y, face = H["SCOUTS"][i]
        g = full_count(H["at"](s, m, x, y, "fl2"), "fl2")
        E.talk(g, f"{OUT}/fl3.ss", face=face, keys=["A"] * keys)
        b = to_menu(f"{OUT}/fl3.ss", "fl4")
        top = E.read_words(b, E.s("gPlayerParty") + 88, 1)[0] & 0xFFFF
        # One round at 18% HP. He attacks; before the fix he was gone by the end of it.
        E.run([f"loadstate {b}", f"w16 {lead_hp:x} {top * 18 // 100}"] + ["press A 4", "wait 40"] * 2
              + ["wait 420", f"shot {OUT}/flee_{i}.png", f"savestate {OUT}/fl5.ss"])
        check(f"{name} fights on at 18% HP", E.where(f"{OUT}/fl5.ss")[3])


def lose():
    F = resolve(["FLAG_START_NUZLOCKE", "FLAG_END_NUZLOCKE", "FLAG_SYS_POKEMON_GET"])
    src = open(f"{HERE}/nuzlocke_areas_run.py").read()
    settings = eval(re.search(r"^SETTINGS = ([^#\n]*)", src, re.M)[1], {"e": E, "E": E})
    s = E.poke(H["ready"]("nz0"), f"{OUT}/nz1.ss", flags_on=[F["FLAG_START_NUZLOCKE"], F["FLAG_SYS_POKEMON_GET"]],
               flags_off=[F["FLAG_END_NUZLOCKE"]])
    a = E.ptrs(s)[1] + settings + 6
    v = int(E.run([f"loadstate {s}", f"r8 {a:x}"])[0].split(": ")[1], 16)
    E.run([f"loadstate {s}", f"w8 {a:x} {v | 4}", "wait 2", f"savestate {OUT}/nz1.ss"])
    s = full_count(f"{OUT}/nz1.ss", "nz1")
    old_lose = H["lose"]

    def lose_all(st, tag):  # the robot can't choose who's next, so the other five are down from the start
        st = to_menu(st, tag + "q")
        E.run([f"loadstate {st}"] + [f"w16 {E.s('gPlayerParty') + 100 * k + 86:x} 0" for k in range(1, 6)]
              + [f"savestate {OUT}/{tag}q.ss"])
        return old_lose(f"{OUT}/{tag}q.ss", tag)
    before = H["party"](s)
    for i, keys in ((0, 8), (1, 6), (3, 6)):
        H["lose"] = old_lose if i == 0 else lose_all  # ROSCO lets only one in
        after = H["party"](H["scout_fight"](s, i, f"lo{i}", ["A"] * keys, end="lose"))
        check(f"{H['SCOUTS'][i][0]}: lost on a NUZLOCKE, nobody buried, all healthy", after == before)
    H["lose"] = old_lose


def derby():
    S, T = helpers("hoenn_stories_sea"), helpers("hoenn_stories_teams")
    C, F, got = S["C"], S["F"], S["got"]
    fish = resolve(["SPECIES_MAGIKARP"])["SPECIES_MAGIKARP"]
    belt = item_ids("ITEM_POWER_BELT")["ITEM_POWER_BELT"]
    s = E.poke(S["base"](), "x0.ss", flags_on=[C["FLAG_RECEIVED_OLD_ROD"], F("DERBY_TOLD")])
    here = S["mapsec"](S["at"](s, "Route109", 20, 20, "xsec"))
    for free in (0, 1, 2):
        for iv in ((15, 15, 0, 0, 0, 0), (15, 8, 0, 0, 0, 0), (9, 14, 0, 0, 0, 0), (0,) * 6):  # until one is big enough
            m = T["fill"](S["set_mon"](s, "xm.ss", 0, fish, here, iv), "xf", free)
            g = S["at"](m, "DewfordTown", 12, 13, "xg")
            for _ in range(25):  # he strolls: wait until he's below you
                g2 = E.poke(g, "xg2.ss", vars_={C["VAR_HOENN_WEEK_SEEN"]: 41})
                if E.talk(g2, "xy.ss", face="DOWN", keys=["A"]):
                    break
                E.run([f"loadstate {g}", "wait 60", "savestate xg3.ss"])
                g = "xg3.ss"
            E.talk("xy.ss", "xy2.ss", keys=["A"] * 2)
            E.steps("xy2.ss", "xz.ss", [("wait", 150), ("A", 4), ("wait", 60), ("A", 4), ("wait", 200)])
            if "derby is yours" in " ".join(E.talk("xz.ss", "xe.ss", presses=22, shots=f"derby_{free}")).replace("\n", " "):
                break
        e = S["settle"]("xe.ss", 20)
        has = (bool(E.has_item(e, belt)), bool(got(e, "DERBY_WON")), bool(got(e, "WEEKLY_DERBY")))
        check(f"{free} free slots: " + ("belt and prize" if free > 1 else "he waits for room"), has == (free > 1,) * 3)


def pail():
    trees = list(resolve([f"BERRY_TREE_ROUTE_123_GREPA_{i}" for i in (1, 2, 3, 4)]).values())
    item = item_ids("ITEM_WAILMER_PAIL")["ITEM_WAILMER_PAIL"]
    B, SELECT_ITEM = H["SB1_BERRY_TREES"], 0x49A  # gSaveBlock1Ptr->registeredItem
    st = E.give_item(H["poke"](H["base"](), "p0", ["GARDEN_TOLD"]), f"{OUT}/p1.ss", item, 1, pocket=5)
    st = H["write8"](st, "p2", *[q for t in trees for q in (  # four planted, dry patches
        (B + 8 * t, 7), (B + 8 * t + 1, 1), (B + 8 * t + 2, 0xFF), (B + 8 * t + 3, 0x0F), (B + 8 * t + 5, 0))],
        (SELECT_ITEM, item & 0xFF), (SELECT_ITEM + 1, item >> 8))
    for i, (x, face) in enumerate(((14, "UP"), (15, "UP"), (14, "DOWN"), (15, "DOWN"))):
        g = H["at"](st, "Route123", x, 4, f"p{i}g")
        if i < 2:  # by talking to the patch
            t = E.talk(g, f"{OUT}/p{i}t.ss", face=face, keys=["A"] * 4, shots=f"{OUT}/pail_talk{i}")
            st = H["settle"](f"{OUT}/p{i}t.ss")
            check(f"patch {i + 1}, talking: he waters it and says so", "delighted" in " ".join(t))
        else:      # by SELECT
            E.run([f"loadstate {g}", "wait 60", f"press {face} 4", "wait 30", "press SELECT 4", "wait 60",
                   f"shot {OUT}/pail_select{i}.png", "wait 240", "press A 4", "wait 60", f"savestate {OUT}/p{i}t.ss"])
            st = f"{OUT}/p{i}t.ss"
        E.walk(st, f"{OUT}/p{i}w.ss", "R" if x == 14 else "L")
        check(f"patch {i + 1}: you can walk on", E.where(f"{OUT}/p{i}w.ss")[1] != x)
    a, t = H["talk_at"](st, "Route123_BerryMastersHouse", 4, 5, "UP", "pm", presses=16)
    check("all four count: the garden's day is done", H["on"](a, "DAILY_GARDEN"))


PARTS = {f.__name__: f for f in (flee, lose, derby, pail)}
for part in sys.argv[1:] or ["all"]:
    for name, f in PARTS.items():
        if part in (name, "all"):
            print("==", name)
            f()
print(f"{len(FAIL)} failed" + "".join("\n  " + x for x in FAIL))
