#!/usr/bin/env python3
"""Start-of-game settings that used to clash with our content (Dec 23).

  stats   TRAINER STATS: HARD gives a trainer's Pokémon perfect IVs and 510 EVs, never above 252 in a
          stat and never below its own build; NORMAL leaves the build alone; an old save's SCALE and
          EXTREM count as HARD.
  twins, rivals, duo
          PARTY LIMIT 1: TATE & LIZA, BRENDAN & MAY and VOLKNER & FLINT battle a single Pokémon, and
          the battle plays through to the end. Without the limit, TATE & LIZA still refuse one.
  lucas   EVO LIMIT: LUCAS says one that could have evolved is okay, and takes a MACHOKE for MACHAMP.
          Without the limit he doesn't.

Run from the harness directory (~/emu) after setup.sh; names pick some parts:
    python3 .../playtest23/challenge_settings_run.py [stats twins rivals duo lucas]
"""
import os, re, struct, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, ".."), os.path.join(HERE, "..", "..")]
import mon
from pt import Emu, ROOT, map_of, objects, resolve, spots_next_to

OUT = "challenge_settings"
os.makedirs(OUT, exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HAS_MATCH_CALL", "FLAG_SYS_GAME_CLEAR", "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_STAMP_WALLACE",
            "FLAG_HOENN_STAMP_GYM_7", "FLAG_HOENN_METEORITE_DELIVERED", "FLAG_HOENN_ROWAN_DONE_KANTO", "VAR_HOENN_ROWAN",
            "SPECIES_MACHOKE", "FLAG_HOENN_HIDE_BM_OUTSIDE", "FLAG_HOENN_BEAT_BM", "FLAG_HOENN_BEAT_VISITOR_FLINT",
            "FLAG_HOENN_BEAT_VISITOR_VOLKNER", "FLAG_HOENN_MET_VISITOR_FLINT", "FLAG_HOENN_MET_VISITOR_VOLKNER",
            "FLAG_HOENN_VISITOR_DUO_WON")
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what, flush=True)
    if not ok:
        FAIL.append(what)


def field(name, value):
    """(offset in SaveBlock3, bits) of a challengeSettings field set to value, from the compiler."""
    src = '#include "global.h"\nconst struct ChallengeSettings x = {.%s = %d};\n' % (name, value)
    with tempfile.NamedTemporaryFile("w", suffix=".c") as f:
        f.write(src); f.flush()
        asm = subprocess.run(["arm-none-eabi-gcc", "-mthumb", "-mcpu=arm7tdmi", "-mabi=apcs-gnu", "-std=gnu17", "-S", "-O0", "-iquote", "include",
                              "-DMODERN=1", "-DTESTING=0", "-DPOKEMON_HNS", "-o", "-", f.name], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    at = 0
    for kind, n in re.findall(r"\.(space|byte)\s+(\d+)", asm[asm.index("\nx:"):]):
        if kind == "byte" and int(n):
            return 0x10 + at, int(n)
        at += int(n) if kind == "space" else 1


def setting(state, out, name, value):
    at, bits = field(name, value)
    a = E.ptrs(state)[1] + at
    old = E.read_words(state, a & ~3, 1)[0] >> (8 * (a & 3)) & 0xFF
    E.run([f"loadstate {state}", f"w8 {a:x} {old | bits}", "wait 2", f"savestate {out}"])
    return out


def only_lead(state, out):
    p = E.s("gPlayerParty")
    E.run([f"loadstate {state}"] + [f"w32 {p + 100 + 4 * i:x} 0" for i in range(125)] + [f"w8 {E.s('gPlayerPartyCount'):x} 1", "wait 2", f"savestate {out}"])
    return out


def foes(state):
    """[(EVs, IVs)] of the enemy party, both in the order HP Atk Def Spe SpA SpD."""
    team = []
    for slot in range(6):
        raw = struct.pack("<25I", *E.read_words(state, E.s("gEnemyParty") + 100 * slot, 25))
        pers, otid = struct.unpack_from("<II", raw)
        if not raw[84]:
            break
        sec = b"".join(struct.pack("<I", w ^ pers ^ otid) for w in struct.unpack_from("<12I", raw, 32))
        sub = lambda t: sec[mon.OFF[t][pers % 24] * 12:][:12]
        iv = struct.unpack_from("<I", sub(3), 4)[0]
        team.append((tuple(sub(2)[:6]), tuple(iv >> 5 * i & 31 for i in range(6))))
    return team


def face_object(state, map_name, match, name):
    o = next(o for o in objects(map_name) if match in str(o[4]))
    x, y, key = spots_next_to(map_name, o[2], o[3])[0]
    return E.go(state, *map_of(map_name), x, y, f"{OUT}/{name}_go.ss"), key


def in_battle(state):
    return E.callback2(state) == "BattleMainCB2"


def start(state, key, name, presses=12):
    out = f"{OUT}/{name}.ss"
    t = E.talk(state, out, face=key, presses=presses, wait=100)
    E.run([f"loadstate {out}", "wait 700", f"savestate {out}", f"shot {OUT}/{name}.png"])
    return out, t


def win(state, name):
    """Fight in short stretches, backing out of the party menu when the bot strays into it, until
    the player is back on the map."""
    cur = f"{OUT}/{name}_f.ss"
    E.run([f"loadstate {state}", f"savestate {cur}"])
    for i in range(12):
        E.fight(cur, cur, rounds=30, shots=f"{OUT}/{name}_f{i}", every=30, guard=True)
        if E.callback2(cur) == "CB2_Overworld":
            break
        if not in_battle(cur):
            E.run([f"loadstate {cur}"] + ["press B 4", "wait 90"] * 3 + ["wait 200", "press UP 4", "wait 20", "press LEFT 4", "wait 20", f"savestate {cur}"])
    return cur


base = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
base = E.poke(base, f"{OUT}/_2.ss", flags_off=[C["FLAG_HAS_MATCH_CALL"]],
              flags_on=[C[f] for f in ("FLAG_SYS_GAME_CLEAR", "FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_METEORITE_DELIVERED")])
base = E.set_hour(E.set_battle_style(base, f"{OUT}/_3.ss"), f"{OUT}/_4.ss", 12)
parts = sys.argv[1:] or ["stats", "twins", "rivals", "duo", "lucas"]

if "stats" in parts:
    for map_name, who in (("MossdeepCity_Gym", "TateAndLiza"), ("MossdeepCity_Gym", "Preston")):
        st, key = face_object(base, map_name, f"EventScript_{who}", who)
        teams = {}
        for label, value in (("NORMAL", 0), ("SCALE", 1), ("HARD", 2), ("EXTREM", 3)):
            s = setting(st, f"{OUT}/{who}_{label}_0.ss", "tx_Challenges_TrainerScalingEVs", value) if value else st
            s, _ = start(s, key, f"{who}_{label}", presses=8)
            teams[label] = foes(s)
        print(f"  {who}\n     NORMAL {teams['NORMAL']}\n     HARD   {teams['HARD']}")
        hard = teams["HARD"]
        check(f"{who}: battle read", bool(hard) and len(hard) == len(teams["NORMAL"]))
        check(f"{who}: HARD is 510 EVs, at most 252 each", all(sum(ev) == 510 and max(ev) <= 252 for ev, _ in hard))
        check(f"{who}: HARD never lowers the build", all(h >= n for (he, _), (ne, _) in zip(hard, teams["NORMAL"]) for h, n in zip(he, ne)))
        check(f"{who}: HARD has perfect IVs", all(iv == (31,) * 6 for _, iv in hard))
        check(f"{who}: old SCALE and EXTREM saves are HARD", teams["SCALE"] == hard == teams["EXTREM"])

if "twins" in parts:
    st, key = face_object(base, "MossdeepCity_Gym", "EventScript_TateAndLiza", "twins")
    st = only_lead(st, f"{OUT}/twins_1.ss")
    r, t = start(st, key, "twins_nolimit", presses=8)
    print("    ", t)
    check("TATE & LIZA: one Pokémon without the limit is refused", not in_battle(r))
    st = setting(st, f"{OUT}/twins_2.ss", "tx_Challenges_PartyLimit", 5)
    r, t = start(st, key, "twins_limit", presses=8)
    check("TATE & LIZA: PARTY LIMIT 1 battles", in_battle(r))
    t = E.talk(win(r, "twins"), f"{OUT}/twins_end2.ss", presses=12, wait=100, shots=f"{OUT}/twins_e")
    print("    ", t)
    check("TATE & LIZA: won with one Pokémon, the stamp is given", E.getflag(f"{OUT}/twins_end2.ss", C["FLAG_HOENN_STAMP_GYM_7"]))


def play(who, s, map_name, match):
    """Talk, battle with the lead alone, win. Returns the state afterwards."""
    name = match.lower()  # for the files: the harness can't take spaces
    s = setting(only_lead(s, f"{OUT}/{name}_1.ss"), f"{OUT}/{name}_2.ss", "tx_Challenges_PartyLimit", 5)
    st, key = face_object(s, map_name, match, name)
    r, t = start(st, key, f"{name}_start", presses=10)
    print("    ", t)
    check(f"{who}: PARTY LIMIT 1 battles", in_battle(r))
    r = win(r, name)
    check(f"{who}: the battle ends", E.callback2(r) == "CB2_Overworld")
    t = E.talk(r, f"{OUT}/{name}_end2.ss", presses=12, wait=100, shots=f"{OUT}/{name}_e")
    print("    ", t)
    return f"{OUT}/{name}_end2.ss"

all_titles = E.poke(base, f"{OUT}/titles.ss", flags_off=[C["FLAG_HOENN_HIDE_BM_OUTSIDE"], C["FLAG_HOENN_BEAT_BM"]],
                    flags_on=[C[f] for f in ("FLAG_HOENN_STAMP_WALLACE", "FLAG_HOENN_BEAT_VISITOR_FLINT", "FLAG_HOENN_BEAT_VISITOR_VOLKNER",
                                             "FLAG_HOENN_MET_VISITOR_FLINT", "FLAG_HOENN_MET_VISITOR_VOLKNER")])
if "rivals" in parts:
    r = play("BRENDAN & MAY", all_titles, "LittlerootTown", "RivalsOutside")
    check("BRENDAN & MAY: beaten", E.getflag(r, C["FLAG_HOENN_BEAT_BM"]))
if "duo" in parts:
    evening = E.set_hour(E.set_weekday(all_titles, f"{OUT}/duo_d.ss", "MON"), f"{OUT}/duo_h.ss", 19)
    r = play("VOLKNER & FLINT", evening, "NewMauville_Inside", "Volkner")
    check("VOLKNER & FLINT: won", E.getflag(r, C["FLAG_HOENN_VISITOR_DUO_WON"]))

if "lucas" in parts:
    s = E.poke(base, f"{OUT}/lucas_0.ss", vars_={C["VAR_HOENN_ROWAN"]: resolve("HOENN_ROWAN_TEST(0)|HOENN_ROWAN_SHOWN(0)|HOENN_ROWAN_TEST(1)")["HOENN_ROWAN_TEST(0)|HOENN_ROWAN_SHOWN(0)|HOENN_ROWAN_TEST(1)"]})
    s = only_lead(s, f"{OUT}/lucas_1.ss")
    st, key = face_object(s, "PalletTown_Lab_hns", "LucasKanto", "lucas")

    def lead_is(state, out, species):
        at, raw, sec, subs, pers, otid = mon.read_mon(E, state, 0)
        i0 = mon.OFF[0][pers % 24] * 12
        struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
        chk = sum(v + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
        E.run([f"loadstate {state}", f"w16 {at + 28:x} {chk}"] + [f"w32 {at + 32 + i * 4:x} {v ^ pers ^ otid}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))] + [f"savestate {out}"])
        return out

    limited = setting(st, f"{OUT}/lucas_2.ss", "tx_Challenges_EvoLimit", 2)
    machoke = lead_is(st, f"{OUT}/lucas_3.ss", C["SPECIES_MACHOKE"])
    for label, state, line, done in (("no limit, MACHOKE", machoke, False, False), ("EVO LIMIT, the starter", limited, True, False),
                                     ("EVO LIMIT, MACHOKE", lead_is(limited, f"{OUT}/lucas_4.ss", C["SPECIES_MACHOKE"]), False, True)):
        tag = label.replace(", ", "_").replace(" ", "")
        t = E.talk(state, f"{OUT}/lucas_{tag}.ss", face=key, presses=12, wait=100, shots=f"{OUT}/lucas_{tag}")
        text = " ".join(t).replace("\n", " ")
        print("    ", label, t)
        check(f"LUCAS, {label}: {'offers' if line else 'no'} other choice", ("could have" in text) == line)
        check(f"LUCAS, {label}: {'done' if done else 'not done'}", E.getflag(f"{OUT}/lucas_{tag}.ss", C["FLAG_HOENN_ROWAN_DONE_KANTO"]) == done)

print("\n" + ("FAILURES:\n  " + "\n  ".join(FAIL) if FAIL else "ALL OK"))
