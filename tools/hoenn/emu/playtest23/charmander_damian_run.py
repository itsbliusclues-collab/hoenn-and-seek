"""Charmander must be won from DAMIAN (Aidan, Dec 11 2026): play the whole chain.
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build):
    python3 .../playtest23/charmander_damian_run.py
Route 24 at 6 PM (rain, Charmander) -> shield it -> Cerulean Pokemon Center:
healing, DAMIAN walks in and claims it -> outside the Gym: lose to him (white
out, he stays) -> beat him: Charmander joins. Then state 3 (won, no room) is
replayed at the Center. Screenshots + log in ~/emu/p23c/."""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import pt
from pt import Emu, map_of, resolve, battle_npc, spots_next_to

OUT = "p23c"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("VAR_HOENN_CHARMANDER_STATE", "FLAG_HOENN_CHARMANDER_DONE", "FLAG_HOENN_CHARMANDER_TRAINER_BEATEN",
            "FLAG_HOENN_HIDE_CHARMANDER_TRAINER", "FLAG_HOENN_HIDE_CHARMANDER")
LOG = []


def st(s):
    return {"state": E.getvar(s, C["VAR_HOENN_CHARMANDER_STATE"]),
            "done": E.getflag(s, C["FLAG_HOENN_CHARMANDER_DONE"]),
            "beaten": E.getflag(s, C["FLAG_HOENN_CHARMANDER_TRAINER_BEATEN"]),
            "where": E.where(s)}


def log(step, s, texts=()):
    rec = {"step": step, **st(s), "texts": list(texts)}
    LOG.append(rec)
    print(f"== {step}: {rec['state']=} {rec['done']=} {rec['beaten']=} where={rec['where']}")
    for t in texts:
        print("   ", t[:170])


def party_hp(s, out, hps):
    """Set the party's current HP (struct Pokemon is 100 bytes, hp u16 at +86)."""
    base = E.s("gPlayerParty")
    E.run([f"loadstate {s}"] + [f"w16 {base + 100 * i + 86:x} {hp}" for i, hp in enumerate(hps)] + [f"savestate {out}"])
    return out


def lose(s, out):
    """Lose the current battle by forfeiting (HnS's RUN in a trainer battle asks
    "give up? ... the same as losing"; default NO, so UP first), then clear the
    white-out text. Call it at the first "What will ... do?" menu."""
    E.run([f"loadstate {s}"] + ["press B 4", "wait 80"] * 8 + [ "press DOWN 2", "wait 10", "press RIGHT 2", "wait 10", "press A 4", "wait 80",
           "press A 4", "wait 60", "press A 4", "wait 60", "press UP 2", "wait 10", "press A 4", "wait 120",
           f"shot {OUT}/05_lost.png"] + ["press A 4", "wait 150"] * 3 + ["wait 400", "press A 4", "wait 200",
           f"shot {OUT}/05_whited_out.png", f"savestate {out}"])
    return out


def species_in_party(s):
    """Count the party's Pokemon (gPlayerPartyCount)."""
    a = E.s("gPlayerPartyCount")
    w = E.read_words(s, a & ~3, 1)[0]
    return (w >> ((a & 3) * 8)) & 0xFF


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 18)  # evening

# 1. Route 24: Charmander in the rain. Talk from below (24,6), YES to shield it.
g, n = map_of("Route24_hns")
s = E.go(s, g, n, 24, 6, f"{OUT}/r24.ss")
E.steps(s, f"{OUT}/r24_shot.ss", [("UP", 2), ("wait", 30), ("shot", f"{OUT}/01_route24_rain.png")])
t = E.talk(s, f"{OUT}/shield.ss", face="UP", keys=["A"] * 6, wait=110, shots=f"{OUT}/shield")
log("route 24: shield it", f"{OUT}/shield.ss", t)

# 2. The Center: healing, then DAMIAN walks in and claims it. Keep pressing A
#    and screenshot each step.
t = E.talk(f"{OUT}/shield.ss", f"{OUT}/center.ss", keys=["A"] * 22, wait=100, shots=f"{OUT}/center")
E.steps(f"{OUT}/center.ss", f"{OUT}/center.ss", [("B", 4), ("wait", 60)] * 3)
log("center: healed, DAMIAN claims it", f"{OUT}/center.ss", t)
assert E.getvar(f"{OUT}/center.ss", C["VAR_HOENN_CHARMANDER_STATE"]) == 2

# 3. Re-entering the Center: no repeat scene, no DAMIAN in the room.
gp, np_ = map_of("CeruleanCity_PokemonCenter_hns")
s = E.go(f"{OUT}/center.ss", gp, np_, 7, 6, f"{OUT}/center2.ss")
E.steps(s, f"{OUT}/center2.ss", [("wait", 60), ("shot", f"{OUT}/03_center_after.png")])
log("center again: quiet", f"{OUT}/center2.ss")

# 4. Outside the Gym: DAMIAN at (37,32). Lose first: lead at 1 HP, the rest fainted.
gc, nc = map_of("CeruleanCity_hns")
s = E.go(f"{OUT}/center2.ss", gc, nc, 36, 32, f"{OUT}/gym.ss")
E.steps(s, f"{OUT}/gym.ss", [("wait", 30), ("shot", f"{OUT}/04_damian_at_gym.png")])
party_hp(f"{OUT}/gym.ss", f"{OUT}/gym_weak.ss", [1, 0, 0, 0, 0, 0])
t = E.talk(f"{OUT}/gym_weak.ss", f"{OUT}/lose.ss", face="RIGHT", keys=["A"] * 6, wait=100, shots=f"{OUT}/lose")
lose(f"{OUT}/lose.ss", f"{OUT}/lose.ss")
log("lost to DAMIAN: whited out", f"{OUT}/lose.ss", t)
assert E.getvar(f"{OUT}/lose.ss", C["VAR_HOENN_CHARMANDER_STATE"]) == 2
assert not E.getflag(f"{OUT}/lose.ss", C["FLAG_HOENN_CHARMANDER_TRAINER_BEATEN"])
assert not E.where(f"{OUT}/lose.ss")[3], "still in battle"

# 5. Rematch and win: Charmander runs out of the Center and joins.
s = E.heal(f"{OUT}/lose.ss", f"{OUT}/healed.ss")
s = E.go(s, gc, nc, 36, 32, f"{OUT}/gym2.ss")
E.steps(s, f"{OUT}/gym2.ss", [("wait", 30), ("shot", f"{OUT}/06_damian_still_there.png")])
before = species_in_party(f"{OUT}/gym2.ss")
texts, won = battle_npc(E, f"{OUT}/gym2.ss", "CeruleanCity_hns", 37, 32, f"{OUT}/won.ss", pre=6, post=1,
                        shots=f"{OUT}/win")
t = E.talk(f"{OUT}/won.ss", f"{OUT}/joined.ss", keys=["A"] * 10 + ["B"] * 6, wait=100, shots=f"{OUT}/joined")
log("beat DAMIAN: Charmander joins", f"{OUT}/joined.ss", texts + t)
print("party before/after:", before, species_in_party(f"{OUT}/joined.ss"))
assert E.getvar(f"{OUT}/joined.ss", C["VAR_HOENN_CHARMANDER_STATE"]) == 4
assert E.getflag(f"{OUT}/joined.ss", C["FLAG_HOENN_CHARMANDER_DONE"])

# 6. DAMIAN is gone from the Gym.
s = E.go(f"{OUT}/joined.ss", gc, nc, 36, 32, f"{OUT}/gone.ss")
E.steps(s, f"{OUT}/gone.ss", [("wait", 30), ("shot", f"{OUT}/08_damian_gone.png")])
log("after: DAMIAN gone", f"{OUT}/gone.ss")

# 7. Won with no room (state 3): the Center's nurse hands it over on the next visit.
E.poke(f"{OUT}/gone.ss", f"{OUT}/s3.ss", flags_off=[C["FLAG_HOENN_CHARMANDER_DONE"]],
       vars_={C["VAR_HOENN_CHARMANDER_STATE"]: 3})
s = E.go(f"{OUT}/s3.ss", gp, np_, 7, 6, f"{OUT}/s3c.ss")
t = E.talk(s, f"{OUT}/s3done.ss", keys=["A"] * 8 + ["B"] * 4, wait=100, shots=f"{OUT}/s3")
log("state 3: nurse hands it over", f"{OUT}/s3done.ss", t)
assert E.getvar(f"{OUT}/s3done.ss", C["VAR_HOENN_CHARMANDER_STATE"]) == 4

# 8. A save from before Dec 11 with CHARMANDER already joined (old state 2 + DONE)
#    and DAMIAN not yet beaten: he's still there, and the win gives no second one.
E.poke(f"{OUT}/gym2.ss", f"{OUT}/old.ss", flags_on=[C["FLAG_HOENN_CHARMANDER_DONE"]])
s = E.go(f"{OUT}/old.ss", gc, nc, 36, 32, f"{OUT}/old.ss")
texts, won = battle_npc(E, s, "CeruleanCity_hns", 37, 32, f"{OUT}/old_won.ss", pre=6, post=1)
t = E.talk(f"{OUT}/old_won.ss", f"{OUT}/old_done.ss", keys=["A"] * 6, wait=100)
log("old save: beat DAMIAN, no second CHARMANDER", f"{OUT}/old_done.ss", t)
assert not any("received CHARMANDER" in x or "came running" in x for x in t)
assert E.getvar(f"{OUT}/old_done.ss", C["VAR_HOENN_CHARMANDER_STATE"]) == 4

json.dump(LOG, open(os.path.join(os.path.expanduser("~/emu"), OUT, "log.json"), "w"), indent=1)
print("ALL OK")
