"""Dec 14 (Bryan): Mom's gifts are recipes (src/hoenn_rewards.c) and a TM you already
have becomes a PP UP. Mom: poke her savings just under a threshold, win ROUTE 102's
RICK, walk until she calls, then read her call, the PC and the BAG. TMs: an item ball
(METEOR FALLS' IRON TAIL), a hidden item (ROUTE 8's TORMENT) and a gift (CELADON's
SLEEP TALK), each with and without the TM in the BAG. Run from ~/emu with TZ set."""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pt import Emu, resolve, map_of
from hoenn_items import item_ids

E = Emu("pt.gba", "pt.elf"); os.makedirs("mtm", exist_ok=True)
C = resolve("VAR_HOENN_MOM_BERRY_SAVED", "FLAG_MOM_HAS_GIFT", "FLAG_GOT_TM_SLEEP_TALK",
            "FLAG_ITEM_METEOR_FALLS_1F_1R_TM_IRON_TAIL", "FLAG_HIDDEN_ITEM_ROUTE8_TM_TORMENT")
I = item_ids("ITEM_SUPER_POTION", "ITEM_ANTIDOTE", "ITEM_PARALYZE_HEAL", "ITEM_AWAKENING", "ITEM_BURN_HEAL",
             "ITEM_ICE_HEAL", "ITEM_MASTER_BALL", "ITEM_LEFTOVERS", "ITEM_PP_UP", "ITEM_TM_IRON_TAIL",
             "ITEM_TM_TORMENT", "ITEM_TM_SLEEP_TALK", "ITEM_PECHA_BERRY", "ITEM_PERSIM_BERRY",
             "ITEM_CHERI_BERRY", "ITEM_RAWST_BERRY", "ITEM_ORAN_BERRY", "ITEM_CHESTO_BERRY", "ITEM_ASPEAR_BERRY")
MOM = 13068          # offsetof(struct SaveBlock1, momSavings)
PC = 1180            # offsetof(struct SaveBlock1, pcItems), 50 x {u16 item, u16 quantity}
fails = 0
def check(ok, what):
    global fails; print(("PASS " if ok else "FAIL ") + what); fails += 0 if ok else 1

s = E.start_clock(E.menu("pt/base.ss", "mtm/_0.ss"), "mtm/_1.ss"); s = E.set_hour(s, "mtm/_2.ss", 12)

def pc_items(state):
    sb1, _ = E.ptrs(state)
    out = {}
    for w in E.read_words(state, sb1 + PC, 50):
        if w & 0xFFFF:
            out[w & 0xFFFF] = out.get(w & 0xFFFF, 0) + (w >> 16)
    return out

def mom(state):
    sb1, _ = E.ptrs(state)
    w = E.read_words(state, sb1 + MOM, 2)
    return w[0], w[1] & 0xFFFF

def set_mom(state_in, state_out, money, gifts, berry_saved=0, fill_pc=False):
    sb1, _ = E.ptrs(state_in)
    cmds = [f"loadstate {state_in}", f"w32 {sb1 + MOM:x} {money}", f"w16 {sb1 + MOM + 4:x} {gifts}",
            f"w8 {sb1 + MOM + 6:x} 1", f"w8 {sb1 + MOM + 7:x} 1"]
    for k in range(50):     # an empty PC, or a full one of 50 other items
        cmds.append(f"w32 {sb1 + PC + 4 * k:x} {((1 << 16) | (300 + k)) if fill_pc else 0}")
    E.run(cmds + ["wait 2", f"savestate {state_out}"])
    return E.poke(state_out, state_out, flags_off=[C["FLAG_MOM_HAS_GIFT"]], vars_={C["VAR_HOENN_MOM_BERRY_SAVED"]: berry_saved})

g102, n102 = map_of("Route102")
def battle_and_call(tag, money, gifts, berry_saved=0, fill_pc=False):
    p = set_mom(s, f"mtm/{tag}_p.ss", money, gifts, berry_saved, fill_pc)
    w = E.go(p, g102, n102, 25, 14, f"mtm/{tag}_w.ss")
    E.talk(w, f"mtm/{tag}_t.ss", face="DOWN", presses=8)
    E.fight(f"mtm/{tag}_t.ss", f"mtm/{tag}_f.ss", rounds=40, hp=1)
    E.steps(f"mtm/{tag}_f.ss", f"mtm/{tag}_a.ss", [("B", 4), ("wait", 60)] * 12)
    texts = E.walk_read(f"mtm/{tag}_a.ss", f"mtm/{tag}_c.ss", "UDUDUDUD", after=14, shots=f"mtm/{tag}")
    call = [t for t in texts if "MOM" in t or "×" in t or "PC" in t or "BAG" in t]
    print(f"  [{tag}] call:", call)
    return f"mtm/{tag}_c.ss", call

PARTS = sys.argv[1:] or ["mom", "tm"]
if "mom" in PARTS:
  # A: her first gift, a medicine mix of 15
  st, call = battle_and_call("med", 13499, 0)
  items = pc_items(st)
  meds = sum(items.get(I[k], 0) for k in ("ITEM_SUPER_POTION", "ITEM_ANTIDOTE", "ITEM_PARALYZE_HEAL",
                                          "ITEM_AWAKENING", "ITEM_BURN_HEAL", "ITEM_ICE_HEAL"))
  check(meds == 15, f"medicine mix: 15 in the PC ({items})")
  money, gifts = mom(st)
  check(gifts & 1 and money < 13499, f"gift 0 bought, savings {money}")
  check(any("SUPER POTION" in t for t in call), "her call lists what she bought")

  # B: the MASTER BALLS at 500,000: 3
  st, call = battle_and_call("mb", 499999, 0x1FF)
  check(pc_items(st).get(I["ITEM_MASTER_BALL"], 0) == 3, "3 MASTER BALLS at 500,000 saved")
  check(350000 <= mom(st)[0] < 360000, f"MASTER BALLS cost 150,000 (savings {mom(st)[0]})")
  # the SNORLAX DOLL at 300,000, and not a step before
  st, call = battle_and_call("doll", 299999, 0xFF)
  check(mom(st)[1] & 0x100 and any("SNORLAX" in t for t in call), f"SNORLAX DOLL at 300,000 saved ({call})")
  st, call = battle_and_call("nodoll", 290000, 0xFF)
  check(not mom(st)[1] & 0x100, "no SNORLAX DOLL below 300,000")

  # C: the berry run: 75 in a mix
  st, call = battle_and_call("ber", 500000, 0x3FF, berry_saved=34499)
  bs = {k: pc_items(st).get(I[k], 0) for k in I if k.endswith("_BERRY")}
  check(sum(bs.values()) == 75 and all(v % 5 == 0 for v in bs.values()) and sum(1 for v in bs.values() if v) > 1,
        f"75 berries in a mix ({bs})")
  check(E.getvar(st, C["VAR_HOENN_MOM_BERRY_SAVED"]) < 34499, "berry savings start over")
  check(any("BERRIES" in t for t in call), "the berry call")

  # D: a full PC: the LEFTOVERS go in the BAG
  st, call = battle_and_call("bag", 449999, 0x3F, fill_pc=True)
  check(E.has_item(st, I["ITEM_LEFTOVERS"]), "2 LEFTOVERS in the BAG when the PC is full")
  check(any("BAG" in t for t in call), "her call says the BAG")

# TMs
def tm_case(tag, map_name, x, y, face, tm, flag, presses=8, start=None):
    g, n = map_of(map_name)
    base = E.poke(start or s, f"mtm/{tag}_0.ss", flags_off=[flag])
    for owned in (False, True):
        b = E.give_item(base, f"mtm/{tag}_{owned}_g.ss", tm, 1, pocket=3) if owned else base
        w = E.go(b, g, n, x, y, f"mtm/{tag}_{owned}_w.ss")
        t = E.talk(w, f"mtm/{tag}_{owned}_t.ss", face=face, presses=presses)
        got_ppup = E.has_item(f"mtm/{tag}_{owned}_t.ss", I["ITEM_PP_UP"])
        said = any("already have" in x for x in t)
        if owned:
            check(got_ppup and said, f"{tag}: owned TM -> PP UP ({[x[:40] for x in t][:3]})")
        else:
            check(not got_ppup and not said and E.has_item(f"mtm/{tag}_{owned}_t.ss", tm),
                  f"{tag}: new TM is kept ({[x[:40] for x in t][:3]})")

if "tm" in PARTS:
  tm_case("ball", "MeteorFalls_1F_1R", 2, 5, "UP", I["ITEM_TM_IRON_TAIL"], C["FLAG_ITEM_METEOR_FALLS_1F_1R_TM_IRON_TAIL"])
  tm_case("hidden", "Route8_hns", 18, 3, "UP", I["ITEM_TM_TORMENT"], C["FLAG_HIDDEN_ITEM_ROUTE8_TM_TORMENT"])
  tm_case("gift", "CeladonCity_Apartments_RoofHouse_hns", 4, 5, "UP", I["ITEM_TM_SLEEP_TALK"], C["FLAG_GOT_TM_SLEEP_TALK"], presses=40,
          start=E.set_hour(s, "mtm/night.ss", 22))   # he only tells his tale at night
print("FAILURES", fails)
