"""2.3 stories, Kanto line 6b: the Kanto ends of K26 (BILL & LANETTE's link) and K27 (the fan club feud).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
K26: BILL (GOLDENROD) gives the link disk after K13 -> LANETTE's test (Hoenn end, talked to here) ->
     BILL's PC: half a DITTO (a wild battle) -> LANETTE's half (poked) -> BILL: LINKED wallpaper.
K27: VERMILION's chairman: letter 1 -> SLATEPORT's chairman (Hoenn end, talked to here) -> letter 2 ->
     SLATEPORT records the lead -> VERMILION: another lead, then the same one -> the port meeting: SOOTHE BELL.
Screenshots + log in ~/emu/k6b/."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
from hoenn_items import item_ids

OUT = "k6b"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
C = resolve("FLAG_HOENN_RAILS_DONE", "FLAG_GOT_EEVEE", "FLAG_HIDE_GOLDENROD_BILL", "FLAG_HOENN_LINK_DISK",
            "FLAG_HOENN_LINK_TESTED", "FLAG_HOENN_LINK_BILL_HALF", "FLAG_HOENN_LINK_DONE", "FLAG_HOENN_LINK_THANKS",
            "FLAG_VISITED_SLATEPORT_CITY", "VAR_FAN_CLUB_GUY", "VAR_HOENN_FEUD", "VAR_HOENN_FEUD_MON_LO",
            "VAR_HOENN_FEUD_MON_HI", "FLAG_HOENN_HIDE_FEUD_PORT", "FLAG_HOENN_HIDE_FEUD_CLUB",
            "FLAG_HIDE_LANETTES_HOUSE_LANETTE")
C.update(item_ids("ITEM_SOOTHE_BELL"))
FEUD = C["VAR_HOENN_FEUD"]
FAIL = []


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print("== " + step)
    for t in texts:
        print("     " + t.replace("\n", " | ")[:200])


def talk_at(state, mapname, x, y, face, name, presses=10, keys=None):
    g, n = map_of(mapname)
    st = E.go(state, g, n, x, y, f"{OUT}/{name}_g.ss")
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, keys=keys, wait=90, shots=f"{OUT}/{name}")
    show(name, t)
    return out, t


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_weekday(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/_3.ss", "WED")
s = E.poke(s, f"{OUT}/_4.ss", flags_on=[C["FLAG_GOT_EEVEE"]], flags_off=[C["FLAG_HIDE_GOLDENROD_BILL"], C["FLAG_HIDE_LANETTES_HOUSE_LANETTE"]])

# ---- K26
BILL = ("GoldenrodCity_BillsHouse_hns", 5, 5, "UP")
s, t = talk_at(s, *BILL, "bill_before")
check("no disk before K13", not E.getflag(s, C["FLAG_HOENN_LINK_DISK"]))
s = E.poke(s, f"{OUT}/_5.ss", flags_on=[C["FLAG_HOENN_RAILS_DONE"]])
s, t = talk_at(s, *BILL, "bill_disk")
check("BILL gives the link disk", E.getflag(s, C["FLAG_HOENN_LINK_DISK"]) and any("LANETTE" in x for x in t))
s, t = talk_at(s, "GoldenrodCity_BillsHouse_hns", 0, 2, "UP", "billpc_early")
check("BILL's PC is plain before the test", any("notes" in x for x in t))
s, t = talk_at(s, "Route114_LanettesHouse", 5, 5, "UP", "lanette_test", presses=10)
tested = E.getflag(s, C["FLAG_HOENN_LINK_TESTED"])
check("LANETTE's test (Hoenn end) traps the DITTO", tested)
if not tested:
    s = E.poke(s, f"{OUT}/_6.ss", flags_on=[C["FLAG_HOENN_LINK_TESTED"]])
s, t = talk_at(s, *BILL, "bill_stuck")
check("BILL: his half is in the PC", any("PC" in x for x in t))
def swap_lead(state_in, state_out):
    """Swap the first two party slots: an Imposter DITTO copies LAPRAS's
    WATER ABSORB, and fight() (moves 1-3: SURF first) then heals it forever."""
    party = E.s("gPlayerParty")
    w = E.read_words(state_in, party, 50)  # slots 0 and 1, 100 bytes each
    a, b = w[:25], w[25:]
    cmds = [f"loadstate {state_in}"] + [f"w32 {party + 4 * k:x} {v}" for k, v in enumerate(b + a)]
    E.run(cmds + ["wait 2", f"savestate {state_out}"])
    return state_out


s = swap_lead(s, f"{OUT}/_lead.ss")
s, t = talk_at(s, "GoldenrodCity_BillsHouse_hns", 0, 2, "UP", "billpc_ditto", presses=4)
bt, still = E.fight(s, f"{OUT}/ditto.ss", rounds=200, hp=1)
s = f"{OUT}/ditto.ss"
E.run([f"loadstate {s}"] + ["press B 4", "wait 60"] * 8 + [f"savestate {OUT}/ditto2.ss"]); s = f"{OUT}/ditto2.ss"
check("BILL's half is out", not still and E.getflag(s, C["FLAG_HOENN_LINK_BILL_HALF"]))
s, t = talk_at(s, *BILL, "bill_herhalf")
check("BILL points back to LANETTE", any("ROUTE 114" in x for x in t))
s = E.poke(s, f"{OUT}/_7.ss", flags_on=[C["FLAG_HOENN_LINK_DONE"]])
s, t = talk_at(s, *BILL, "bill_thanks")
check("BILL: LINKED wallpaper", E.getflag(s, C["FLAG_HOENN_LINK_THANKS"]) and any("LINKED" in x for x in t))
s, t = talk_at(s, *BILL, "bill_after")
check("BILL's own talk after", not any("LINKED" in x for x in t))

# ---- K27
CLUB = ("VermilionCity_FanClub_hns", 5, 5, "UP")
s = E.poke(s, f"{OUT}/_8.ss", vars_={C["VAR_FAN_CLUB_GUY"]: 1})
s, t = talk_at(s, *CLUB, "club_before")
check("no letter before SLATEPORT", E.getvar(s, FEUD) == 0)
s = E.poke(s, f"{OUT}/_9.ss", flags_on=[C["FLAG_VISITED_SLATEPORT_CITY"]])
s, t = talk_at(s, *CLUB, "club_letter1")
check("letter 1", E.getvar(s, FEUD) == 1)
s, t = talk_at(s, "SlateportCity_PokemonFanClub", 6, 6, "UP", "slate_letter1")
check("SLATEPORT's reply (Hoenn end)", E.getvar(s, FEUD) == 2)
if E.getvar(s, FEUD) != 2:
    s = E.poke(s, f"{OUT}/_10.ss", vars_={FEUD: 2})
s, t = talk_at(s, *CLUB, "club_letter2")
check("letter 2", E.getvar(s, FEUD) == 3)
# SLATEPORT records the lead (max friendship needed there): record the second party slot instead,
# so VERMILION first sees a different lead
party = E.s("gPlayerParty")
p0, p1 = E.read_words(s, party, 1)[0], E.read_words(s, party + 100, 1)[0]
s = E.poke(s, f"{OUT}/_11.ss", vars_={FEUD: 4, C["VAR_HOENN_FEUD_MON_LO"]: p1 & 0xFFFF, C["VAR_HOENN_FEUD_MON_HI"]: p1 >> 16})
s, t = talk_at(s, *CLUB, "club_other")
check("another POKeMON: not yet", E.getvar(s, FEUD) == 4 and any("very same" in x for x in t))
s = E.poke(s, f"{OUT}/_12.ss", vars_={C["VAR_HOENN_FEUD_MON_LO"]: p0 & 0xFFFF, C["VAR_HOENN_FEUD_MON_HI"]: p0 >> 16})
s, t = talk_at(s, *CLUB, "club_same")
check("the same POKeMON: speechless", E.getvar(s, FEUD) == 5 and E.getflag(s, C["FLAG_HOENN_HIDE_FEUD_CLUB"]))
g, n = map_of("VermilionCity_PortOutside_hns")
st = E.go(s, g, n, 19, 6, f"{OUT}/port_g.ss")
E.run([f"loadstate {st}", "wait 30", f"shot {OUT}/port.png"])
check("both chairmen on the port", not E.getflag(st, C["FLAG_HOENN_HIDE_FEUD_PORT"]))
s, t = talk_at(s, "VermilionCity_PortOutside_hns", 19, 6, "UP", "port_meet", presses=14)
check("portraits swapped: SOOTHE BELL", E.getvar(s, FEUD) == 6 and E.has_item(s, C["ITEM_SOOTHE_BELL"]))
s, t = talk_at(s, *CLUB, "club_after")
check("the chairman is back in his club", not E.getflag(s, C["FLAG_HOENN_HIDE_FEUD_CLUB"]) and E.getflag(s, C["FLAG_HOENN_HIDE_FEUD_PORT"]))
check("VERMILION's own talk after", E.getvar(s, FEUD) == 6)

print("FAILURES:", FAIL or "none")
