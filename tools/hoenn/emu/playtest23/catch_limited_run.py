"""Hoenn & Seek (Dec 23): runs that limit catching don't need a full POKéDEX (src/hoenn_catch_limits.c).

    cd ~/emu && python3 <repo>/tools/hoenn/emu/playtest23/catch_limited_run.py OUT_DIR [ROM ELF] [--part N]

On the debug ROM and mkbase.sh's save (pt/base.ss), with every PANGEA condition poked
except the POKéDEX (nothing is caught beyond the save's own):

  1. The ILEX shrine, one challenge setting at a time: none, EASY NUZLOCKE and a party
     limit leave it a shrine; NUZLOCKE (before and after FLAG_END_NUZLOCKE) and both EVO
     LIMITs open it, and with no CELEBI in the party the shrine's own takes you to THE EDGE.
     Not while the GS BALL scene is still to come (VAR_AZALEA_TOWN_STATE 9).
  2. A FIRE run whose journal lacks every entry that needs a POKéMON it can't have:
     still opens (without the setting it doesn't), the GS BALL scene's CELEBI is out of
     the shrine's way, and once you've been, PANGEA stays open with the setting off.
  3. KURT's line, ELM's call (none on a normal run: the POKéDEX isn't full) and the PANGEA tab.
  4. SAMSON OAK: the survey is done on a limited run, and asked for on a normal one.

--part N runs one part (each in its own copy of ~/emu, set through HOME, they can run side
by side). Pass an older ROM and its ELF to see part 1 fail there. Screenshots go in OUT_DIR.
"""
import glob, json, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(HERE, ".."))
import mon
import pt
import struct

PART = 0
if "--part" in sys.argv:
    i = sys.argv.index("--part")
    PART = int(sys.argv[i + 1])
    del sys.argv[i:i + 2]
OUT = os.path.abspath(sys.argv[1])
os.makedirs(OUT, exist_ok=True)
EMU = os.path.expanduser("~/emu")
ROM, ELF = (sys.argv[2], sys.argv[3]) if len(sys.argv) > 3 else (EMU + "/pt.gba", EMU + "/pt.elf")
e = pt.Emu(ROM, ELF, cwd=EMU)
fails = []


def check(what, ok, more=""):
    print(f"  {'OK ' if ok else 'BAD'} {what} {more}", flush=True)
    if not ok:
        fails.append(what)


# FLAG_HOENN_BARRY_ALL_BEATEN is worked out from these on every map load (src/hoenn_barry.c).
BARRY = ["FLAG_HOENN_BEAT_BARRY_JOHTO", "FLAG_HOENN_BEAT_BARRY_KANTO", "FLAG_HOENN_BEAT_BARRY_HOENN"]
C = pt.resolve("FLAG_SYS_GAME_CLEAR", "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_STAMP_WALLACE",
               "FLAG_HOENN_HARD_BEAT_BRIDGETTE", "FLAG_HOENN_HARD_BEAT_AIDAN", "FLAG_HOENN_HARD_BEAT_BROCK",
               "TRAINER_FLAGS_START", "TRAINER_RED_POSTOBC_HNS", "FLAG_HOENN_PANGEA_DEBUG_UNLOCK", "FLAG_END_NUZLOCKE",
               "FLAG_HOENN_PANGEA_ENTERED", "FLAG_HIDE_ILEX_FOREST_SECOND_CELEBI", "VAR_AZALEA_TOWN_STATE",
               "VAR_ALOLA_STATE", "FLAG_CAUGHT_ALL_MELEMELE", "FLAG_CAUGHT_ALL_AKALA", "FLAG_CAUGHT_ALL_ULAULA",
               "FLAG_CAUGHT_ALL_PONI", "FLAG_HOENN_GOT_SEEKERS_JOURNAL", "FLAG_HIDE_GOLDENROD_ROCKETS",
               "FLAG_SYS_POKEMON_GET", "FLAG_SYS_POKEDEX_GET", "FLAG_SYS_POKENAV_GET",
               *BARRY, "offsetof(struct SaveBlock3, challengeSettings.autoRun)")


def enums(*names):
    """pt.resolve only knows macros; these are enum values."""
    src = '#include "global.h"\n#include "constants/pokemon.h"\n#include "constants/pokedex.h"\n'
    src += "const int v[] = {" + ", ".join(names) + "};\n"
    asm = subprocess.run(["arm-none-eabi-gcc", "-mthumb", "-mcpu=arm7tdmi", "-mabi=apcs-gnu", "-std=gnu17", "-S", "-O0",
                          "-iquote", "include", "-DMODERN=1", "-DTESTING=0", "-DPOKEMON_HNS", "-xc", "-", "-o", "-"],
                         cwd=ROOT, input=src, capture_output=True, text=True, check=True).stdout
    return dict(zip(names, map(int, re.findall(r"\.word\s+(\d+)", asm[asm.index("\nv:"):]))))


FIRE_TYPE = enums("TYPE_FIRE")["TYPE_FIRE"]
AUTORUN = C["offsetof(struct SaveBlock3, challengeSettings.autoRun)"]
CAUGHT = 0x3188  # offsetof(struct SaveBlock1, dexCaught)

# The bitfields after autoRun (struct ChallengeSettings, include/global.h): two bytes of
# randomizer bits, then EvoLimit:2 Nuzlocke:1 Hardcore:1 PartyLimit:3, then OneType:5.
OFF = 31


def settings(state, out, evo=0, nuz=0, party=0, one_type=OFF):
    _, sb3 = e.ptrs(state)
    a = sb3 + AUTORUN + 3
    old = [int(l.split(": ")[1], 16) for l in e.run([f"loadstate {state}", f"r8 {a:x}", f"r8 {a + 1:x}"])]
    e.run([f"loadstate {state}", f"w8 {a:x} {(old[0] & 0x80) | evo | nuz << 2 | party << 4}",
           f"w8 {a + 1:x} {(old[1] & ~31) | one_type}", "wait 2", f"savestate {out}"])
    return out


# ---------------------------------------------------------------- the journal
J = json.load(open(os.path.join(ROOT, "data/hoenn/journal.json")))["entries"]
FIRE = {"CYNDAQUIL_TOWER", "HOOH_DAWN", "MOLTRES_ROOST", "TAUROS_STAMPEDE"}  # what a FIRE run can have


def needs(ent):
    return "needs_species" in ent or any("caught" in c for c in ent["found"])


def journal(entries):
    flags, vars_, caught = set(), {}, set()
    for ent in entries:
        for c in ent["found"]:
            if "flag" in c:
                flags.add(c["flag"])
            if "var" in c:
                vars_[c["var"]] = max(vars_.get(c["var"], 0), int(c.get("min", c.get("value", 1))))
            if "caught" in c:
                caught.add(c["caught"])
    R = pt.resolve(*sorted(flags | set(vars_)))
    return [R[f] for f in flags], {R[v]: n for v, n in vars_.items()}, caught


def catch(state, out, species):
    """Sets the caught bit (national dex number n is bit n - 1)."""
    R = enums(*["NATIONAL_DEX_" + s for s in sorted(species)])
    sb1, _ = e.ptrs(state)
    by = {}
    for n in R.values():
        by[(n - 1) // 8] = by.get((n - 1) // 8, 0) | 1 << (n - 1) % 8
    old = [int(l.split(": ")[1], 16) for l in e.run([f"loadstate {state}"] + [f"r8 {sb1 + CAUGHT + i:x}" for i in by])]
    e.run([f"loadstate {state}"] + [f"w8 {sb1 + CAUGHT + i:x} {b | o}" for (i, b), o in zip(by.items(), old)]
          + ["wait 2", f"savestate {out}"])
    return out


REST = [C[k] for k in ("FLAG_SYS_GAME_CLEAR", "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_STAMP_WALLACE",
                       "FLAG_HOENN_HARD_BEAT_BRIDGETTE", "FLAG_HOENN_HARD_BEAT_AIDAN", "FLAG_HOENN_HARD_BEAT_BROCK",
                       "FLAG_HOENN_GOT_SEEKERS_JOURNAL", "FLAG_HIDE_GOLDENROD_ROCKETS", "FLAG_HIDE_ILEX_FOREST_SECOND_CELEBI")]
REST += [C[k] for k in BARRY + ["FLAG_SYS_POKEMON_GET", "FLAG_SYS_POKEDEX_GET", "FLAG_SYS_POKENAV_GET"]]
REST.append(C["TRAINER_FLAGS_START"] + C["TRAINER_RED_POSTOBC_HNS"])
clock = e.start_clock("pt/base.ss", "_cl_clock.ss")
clock = e.set_hour(clock, "_cl_noon.ss", 12)


def ready(entries, out):
    fl, va, ca = journal(entries)
    s = e.poke(clock, out, flags_on=REST + fl, flags_off=[C["FLAG_HOENN_PANGEA_DEBUG_UNLOCK"]],
               vars_={**va, C["VAR_AZALEA_TOWN_STATE"]: 10})
    return catch(s, out, ca)


ILEX = pt.map_id("MAP_ILEX_FOREST_HNS")


def shrine(state, name, presses=9):
    """Talks to the shrine; returns the texts and the map you end on."""
    s = e.go(state, *ILEX, 32, 37, "_cl_sh.ss")
    e.run([f"loadstate {s}", "wait 40", f"shot {OUT}/{name}_before.png"])
    t = e.talk(s, "_cl_sh2.ss", face="UP", presses=presses, wait=150, shots=f"{OUT}/{name}")
    e.run(["loadstate _cl_sh2.ss", "wait 500", f"shot {OUT}/{name}_after.png", "savestate _cl_sh3.ss"])
    return t, e.where("_cl_sh3.ss")[0]


def party_celebi(state, out, slot=5):
    """Rewrites a party POKéMON's species to CELEBI (as in pangea_stream_test/prepass_run.py)."""
    base, raw, sec, subs, pers, otid = mon.read_mon(e, state, slot)
    i0 = mon.OFF[0][pers % 24] * 12
    struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | 251)
    words = struct.unpack("<12I", bytes(sec))
    e.run([f"loadstate {state}", f"w16 {base + 28:x} {sum(v + (v >> 16) for v in words) & 0xffff}"]
          + [f"w32 {base + 32 + i * 4:x} {v ^ pers ^ otid}" for i, v in enumerate(words)] + [f"savestate {out}"])
    return out


def elm_call(state, name):
    """Walks ROUTE 34 until ELM rings about the shrine, every other event call already done."""
    calls = sorted({m for f in glob.glob(ROOT + "/include/constants/hoenn_*.h")
                    for m in re.findall(r"#define (FLAG_HOENN_CALL_[A-Z0-9_]+)\s", open(f).read()) if "PANGEA" not in m})
    done = [v for v in pt.resolve("FLAG_HAS_MATCH_CALL", "FLAG_HOENN_BM_PHONE", *calls).values() if v]
    s = e.go(state, *pt.map_id("MAP_ROUTE34_HNS"), 23, 22, "_cl_elm.ss")
    s = e.poke(s, "_cl_elm.ss", flags_on=done, vars_={0x4021: 250})  # VAR_REPEL_STEP_COUNT
    for r in range(20):
        e.run([f"loadstate {s}", f"w8 {e.s('sEventCallGap'):x} 0", "wait 2", f"savestate {s}"])
        t = [x for x in e.walk_read(s, s, "UD" * 18, shots=f"{OUT}/elm_{name}") if "shrine" in x]
        if t:
            return t
    return []


def opens(what, state, name, want, says=None, presses=9):
    t, m = shrine(state, name, presses)
    ok = m.startswith("Pangea_Edge" if want else "IlexForest") and (says is None or any(says in x for x in t))
    check(what, ok, f"-> {m} {t[1:3] if want else t[:1]}")


full = ready(J, "_cl_full.ss")
part = ready([x for x in J if not needs(x) or x["key"] in FIRE], "_cl_part.ss")
fire = settings(part, "_cl_fire.ss", one_type=FIRE_TYPE)

if PART in (0, 1):
    print("1. each setting at the shrine, POKéDEX not full, no CELEBI", flush=True)
    opens("no challenge: only a shrine", settings(full, "_cl_a.ss"), "none", False)
    opens("a party limit: only a shrine", settings(full, "_cl_a.ss", party=3), "party", False)
    opens("NUZLOCKE: the shrine's CELEBI takes you", settings(full, "_cl_a.ss", nuz=1), "nuz", True, "glow")
    opens("NUZLOCKE after RED ended it", e.poke(settings(full, "_cl_a.ss", nuz=1), "_cl_a.ss", flags_on=[C["FLAG_END_NUZLOCKE"]]),
          "nuzend", True)
    opens("EVO LIMIT FIRST", settings(full, "_cl_a.ss", evo=1), "evo1", True)
    opens("EVO LIMIT ALL", settings(full, "_cl_a.ss", evo=2), "evo2", True)
    gs = e.poke(settings(full, "_cl_a.ss", nuz=1), "_cl_gs.ss", vars_={C["VAR_AZALEA_TOWN_STATE"]: 9})
    t, m = shrine(gs, "gsball", presses=1)
    check("the GS BALL scene goes first", m.startswith("IlexForest") and not any("glow" in x for x in t), t[:1])

if PART in (0, 2):
    print("2. a FIRE run", flush=True)
    opens("its journal without the setting: only a shrine", settings(part, "_cl_a.ss", nuz=1), "fire_off", False)
    opens("ONE TYPE FIRE opens", fire, "fire", True, "glow")
    e.run([f"loadstate _cl_sh3.ss", "wait 200"] + ["press A 4", "wait 120"] * 5 + ["savestate _cl_been.ss"])
    check("the way there is remembered", e.getflag("_cl_been.ss", C["FLAG_HOENN_PANGEA_ENTERED"]))
    opens("again: it asks", "_cl_been.ss", "again", True, "shrine’s CELEBI", presses=4)
    opens("a CELEBI of your own still comes out of its ball", party_celebi(fire, "_cl_own.ss"), "own", True, "POKé BALL")
    back = e.poke(fire, "_cl_back.ss", flags_off=[C["FLAG_HIDE_ILEX_FOREST_SECOND_CELEBI"]])
    opens("the GS BALL scene's CELEBI makes room", back, "second", True, "glow")
    t, m = shrine(settings("_cl_been.ss", "_cl_a.ss"), "been_off")
    check("been there, setting off: it waits for your CELEBI", any("CELEBI" in x for x in t) and m.startswith("IlexForest"), t[:1])

if PART in (0, 3):
    print("3. what people and the journal say", flush=True)
    for name, s in (("limited", fire), ("normal", settings(full, "_cl_n.ss"))):
        t = pt.talk_to(e, s, "AzaleaTown_KurtsHouse_hns", "PangeaKurt", "_cl_k.ss", presses=4, shots=f"{OUT}/kurt_{name}")
        print("    KURT:", t[:2])
        check(f"KURT, {name}", any("go anyway" in x for x in t) == (name == "limited"))
        t = elm_call(s, name)
        print("    ELM:", t[:1])
        check(f"ELM, {name}", any("challenge" in x and "even without one" in x for x in t) == (name == "limited") and (name == "limited" or not t))
        k = lambda seq, gap=20: sum([[f"press {b} 4", f"wait {gap}"] for b in seq], [])
        e.run([f"loadstate {s}"] + k("BBB") + ["wait 30"] + k(["START", "DOWN", "DOWN", "DOWN", "A"]) + ["wait 150"] + k(["DOWN"] * 4 + ["A"])
              + ["wait 120", f"shot {OUT}/journal_{name}_today.png"] + k("R", 90) + [f"shot {OUT}/journal_{name}_johto.png"]
              + k("A", 90) + [f"shot {OUT}/journal_{name}_entry.png"] + k("B", 60)
              + k("RRR", 90) + [f"shot {OUT}/journal_{name}_pangea.png"] + k(["DOWN", "A"], 60)
              + [f"shot {OUT}/journal_{name}_dex.png"])

if PART in (0, 4):
    print("4. SAMSON OAK", flush=True)
    isles = [C["FLAG_CAUGHT_ALL_" + i] for i in ("MELEMELE", "AKALA", "ULAULA", "PONI")]
    for name, s in (("limited", fire), ("normal", settings(full, "_cl_n.ss"))):
        s = e.poke(s, "_cl_so.ss", vars_={C["VAR_ALOLA_STATE"]: 2})
        t = pt.talk_to(e, s, "Melemele_PlayerHouse_hns", "SamsonOakVilla_Dialogue", "_cl_so2.ss", presses=14, shots=f"{OUT}/samson_{name}")
        print("    SAMSON OAK:", t)
        done = [e.getflag("_cl_so2.ss", f) for f in isles]
        check(f"SAMSON OAK, {name}: isles done {done}", all(done) if name == "limited" else not any(done))

print("ALL OK" if not fails else f"FAILED: {fails}")
sys.exit(bool(fails))
