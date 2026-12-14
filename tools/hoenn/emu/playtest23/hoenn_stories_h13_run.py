"""2.3 stories, Hoenn line 13: the CORSOLA reef (H67) and the ELITE FOUR's open house (H68).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/hoenn_stories_h13_run.py [reef|house|all]
H67: the reef keeper asks (TOLD) -> no CORSOLA: come back -> a CORSOLA: visit 1, the daily flag
     -> again today: tomorrow -> visits 2 and 3 on later days: BIG PEARL, DONE, the two CORSOLA
     under the rafts.
H68: SUNDAY before WALLACE: nobody at the table, the LEAGUE open -> after WALLACE: the four at
     the table (EXPERT away), one line each, MET -> the door guards say the LEAGUE is closed ->
     MONDAY: the guards let you through as before -> SUNDAY again: they block the door.
Screenshots + log in ~/emu/h13/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve, talk_to
from hoenn_items import item_ids
from mon import read_mon, OFF

OUT = "h13"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_STORY_REEF", "FLAG_HOENN_DAILY_REEF", "FLAG_HOENN_HIDE_REEF_CORSOLA",
            "FLAG_HOENN_HIDE_E4_OPEN_HOUSE", "FLAG_HOENN_E4_OPEN_HOUSE_AWAY", "FLAG_HOENN_E4_OPEN_HOUSE_MET",
            "FLAG_HOENN_STAMP_WALLACE", "FLAG_ENTERED_ELITE_FOUR", "SPECIES_CORSOLA",
            "FLAG_DISABLE_TRAINERS", "VAR_REPEL_STEP_COUNT")
C.update(item_ids("ITEM_BIG_PEARL"))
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


def set_species(state_in, state_out, slot, species):
    """Rewrite a party Pokémon's species (substruct 0) and its checksum (as in h3's run)."""
    b, raw, sec, subs, pers, otid = read_mon(E, state_in, slot)
    i0 = OFF[0][pers % 24] * 12
    w = struct.unpack_from('<H', sec, i0)[0]
    struct.pack_into('<H', sec, i0, (w & ~0x7ff) | species)
    chk = 0
    for i in range(12):
        v = struct.unpack_from('<I', sec, i * 4)[0]
        chk += v + (v >> 16)
    cmds = [f"loadstate {state_in}", f"w16 {b + 28:x} {chk & 0xffff}"]
    for i in range(12):
        cmds.append(f"w32 {b + 32 + i * 4:x} {struct.unpack_from('<I', sec, i * 4)[0] ^ (pers ^ otid)}")
    cmds.append(f"savestate {state_out}")
    E.run(cmds)
    return state_out



def shot(st, name, cmds=(), frames=30):
    E.run([f"loadstate {st}"] + list(cmds) + [f"wait {frames}", f"shot {OUT}/{name}.png"])


def reef():
    s = base()
    st, t = talk_at(s, "PacifidlogTown", 19, 22, "UP", "r0", presses=10)
    check("she asks (TOLD), no CORSOLA yet", E.getvar(st, C["VAR_HOENN_STORY_REEF"]) == 1
          and any("catch a CORSOLA" in x for x in t))
    st = set_species(st, f"{OUT}/r1s.ss", 1, C["SPECIES_CORSOLA"])
    st, t = talk_at(st, "PacifidlogTown", 19, 22, "UP", "r1", presses=8)
    check("visit 1: buds, the daily flag", E.getvar(st, C["VAR_HOENN_STORY_REEF"]) == 2
          and E.getflag(st, C["FLAG_HOENN_DAILY_REEF"]))
    st, t = talk_at(st, "PacifidlogTown", 19, 22, "UP", "r2", presses=4)
    check("again today: tomorrow", E.getvar(st, C["VAR_HOENN_STORY_REEF"]) == 2 and any("tomorrow" in x for x in t))
    st = E.poke(st, f"{OUT}/r3p.ss", flags_off=[C["FLAG_HOENN_DAILY_REEF"]])
    st, t = talk_at(st, "PacifidlogTown", 19, 22, "UP", "r3", presses=8)
    check("visit 2: branched", E.getvar(st, C["VAR_HOENN_STORY_REEF"]) == 3)
    shot(at(st, "PacifidlogTown", 19, 22, "r3s"), "reef_before")
    st = E.poke(st, f"{OUT}/r4p.ss", flags_off=[C["FLAG_HOENN_DAILY_REEF"]])
    st, t = talk_at(st, "PacifidlogTown", 19, 22, "UP", "r4", presses=14)
    check("visit 3: BIG PEARL, DONE, the CORSOLA out", E.getvar(st, C["VAR_HOENN_STORY_REEF"]) == 5
          and E.has_item(st, C["ITEM_BIG_PEARL"]) and not E.getflag(st, C["FLAG_HOENN_HIDE_REEF_CORSOLA"]))
    shot(at(st, "PacifidlogTown", 18, 22, "r5s"), "reef_after")
    st, t = talk_at(st, "PacifidlogTown", 19, 22, "UP", "r5", presses=4)
    check("afterwards: the coral glows", any("glowing" in x for x in t))


def house():
    s = base(day="SUN")
    g = at(s, "EverGrandeCity_PokemonCenter_1F", 8, 5, "h0g")
    check("SUNDAY before WALLACE: nobody at the table", E.getflag(g, C["FLAG_HOENN_HIDE_E4_OPEN_HOUSE"])
          and not E.getflag(g, C["FLAG_HOENN_E4_OPEN_HOUSE_AWAY"]))
    shot(g, "table_before")
    s = E.poke(s, f"{OUT}/h1p.ss", flags_on=[C["FLAG_HOENN_STAMP_WALLACE"]])
    g = at(s, "EverGrandeCity_PokemonCenter_1F", 8, 5, "h1g")
    check("after WALLACE: the four at the table, EXPERT away", not E.getflag(g, C["FLAG_HOENN_HIDE_E4_OPEN_HOUSE"])
          and E.getflag(g, C["FLAG_HOENN_E4_OPEN_HOUSE_AWAY"]))
    shot(g, "open_house")
    st, t = talk_at(s, "EverGrandeCity_PokemonCenter_1F", 9, 6, "RIGHT", "h2", presses=6)
    check("SIDNEY's line, MET", E.getflag(st, C["FLAG_HOENN_E4_OPEN_HOUSE_MET"]) and any("lunches" in x for x in t))
    st, t = talk_at(st, "EverGrandeCity_PokemonCenter_1F", 9, 7, "RIGHT", "h3", presses=6)
    check("PHOEBE's line", any("Grandma" in x for x in t))
    st, t = talk_at(st, "EverGrandeCity_PokemonCenter_1F", 13, 5, "DOWN", "h4", presses=6)
    check("GLACIA's line", any("tea" in x for x in t))
    st, t = talk_at(st, "EverGrandeCity_PokemonCenter_1F", 10, 8, "RIGHT", "h5", presses=6)
    check("DRAKE's line", any("tide" in x for x in t))
    st, t = talk_at(st, "EverGrandeCity_PokemonLeague_1F", 9, 3, "UP", "h6", presses=6)
    check("the LEAGUE is closed", any("closed on SUNDAYS" in x for x in t)
          and not E.getflag(st, C["FLAG_ENTERED_ELITE_FOUR"]))
    m = E.poke(st, f"{OUT}/h7p.ss", flags_on=list(range(0x1BC0, 0x1BC8)))  # the eight Hoenn BADGES
    m = E.set_weekday(m, f"{OUT}/h7w.ss", "MON")
    st, t = talk_at(m, "EverGrandeCity_PokemonLeague_1F", 9, 3, "UP", "h7", presses=8)
    check("MONDAY: the guards let you through", E.getflag(st, C["FLAG_ENTERED_ELITE_FOUR"]))
    g = at(st, "EverGrandeCity_PokemonCenter_1F", 8, 5, "h8g")
    check("MONDAY: nobody at the table", E.getflag(g, C["FLAG_HOENN_HIDE_E4_OPEN_HOUSE"]))
    sn = E.set_weekday(st, f"{OUT}/h9w.ss", "SUN")
    g = at(sn, "EverGrandeCity_PokemonLeague_1F", 9, 4, "h9g")
    check("SUNDAY again: the guards block the door", not E.getflag(g, C["FLAG_ENTERED_ELITE_FOUR"]))


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    for name, fn in (("reef", reef), ("house", house)):
        if what in (name, "all"):
            fn()
    print("FAILED:" if FAIL else "ALL OK", *FAIL, sep="\n  ")


main()
