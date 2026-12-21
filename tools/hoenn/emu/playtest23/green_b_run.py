"""Region content plan part 6, GREEN part B (Dec 20).
Run from ~/emu after tools/hoenn/emu/setup.sh (pt.gba/pt.elf = the debug build).
Checks: GREEN's mother in PALLET's new house before GREEN comes home; on the cape
(GREEN met), the two ROCKET grunts walk in; NO sends them off; YES picks three and
wins the tag battle with GREEN (ROCKETS_WON); she asks to go home, NO waits, YES
warps into the house, where the homecoming plays; the cape is empty afterwards; her
mother's happy line; GREEN at home: the weekly rumor, then a battle (won), then the
DITTO trade (a CLEFAIRY in slot 1 becomes DITTY JR.), then her idle line; the photo.
Screenshots + log in ~/emu/green_b/."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
from pt import Emu, map_of, resolve
import mon

OUT = "green_b"
os.makedirs(os.path.join(os.path.expanduser("~/emu"), OUT), exist_ok=True)
E = Emu("pt.gba", "pt.elf")
NAMES = ["FLAG_IS_KANTO_CHAMPION", "FLAG_HOENN_GREEN_MET", "FLAG_HOENN_GREEN_FOUGHT", "FLAG_HOENN_GREEN_DITTO_SEEN",
         "FLAG_HOENN_HIDE_GREEN_CAPE", "FLAG_HOENN_HIDE_TAG_CAPE", "FLAG_HAS_MATCH_CALL",
         "FLAG_HOENN_GREEN_ROCKETS_WON", "FLAG_HOENN_HIDE_GREEN_ROCKETS", "FLAG_HOENN_GREEN_HOME",
         "FLAG_HOENN_HIDE_GREEN_HOME", "FLAG_HOENN_GREEN_TRADED", "FLAG_HOENN_GREEN_MOM_TOLD",
         "FLAG_HOENN_GREEN_HOMECOMING", "FLAG_HOENN_WEEKLY_GREEN_BATTLE", "FLAG_HOENN_WEEKLY_GREEN_RUMOR",
         "FLAG_HIDE_ROUTE25_SUICUNE", "SPECIES_CLEFAIRY", "SPECIES_DITTO"]
C = resolve(*NAMES)
FAIL = []
HOUSE = "PalletTown_House3_hns"


def check(what, ok):
    print(("  OK   " if ok else "  FAIL ") + what)
    if not ok:
        FAIL.append(what)


def show(step, texts):
    print("== " + step)
    for t in texts:
        print("     " + t.replace("\n", " | ")[:220])


def settle(state, name):
    out = f"{OUT}/{name}_settled.ss"
    E.run([f"loadstate {state}"] + ["press B 4", "wait 40"] * 12 + [f"savestate {out}"])
    return out


def talk_at(state, mapname, x, y, face, name, presses=6, keys=None):
    g, n = map_of(mapname)
    st = E.go(state, g, n, x, y, f"{OUT}/{name}_g.ss")
    out = f"{OUT}/{name}.ss"
    t = E.talk(st, out, face=face, presses=presses, keys=keys, wait=90, shots=f"{OUT}/{name}")
    show(name, t)
    return out, t


def edit_mon(s_in, s_out, slot, species):
    base, raw, sec, subs, pers, otid = mon.read_mon(E, s_in, slot)
    sec = bytearray(sec)
    i0 = mon.OFF[0][pers % 24] * 12
    struct.pack_into("<H", sec, i0, (struct.unpack_from("<H", sec, i0)[0] & ~0x7ff) | species)
    chk = sum(v + (v >> 16) for v in struct.unpack("<12I", bytes(sec))) & 0xffff
    key = pers ^ otid
    cmds = [f"loadstate {s_in}", f"w16 {base + 28:x} {chk}"]
    cmds += [f"w32 {base + 32 + i * 4:x} {v ^ key}" for i, v in enumerate(struct.unpack("<12I", bytes(sec)))]
    E.run(cmds + [f"savestate {s_out}"])
    return s_out


def species_of(state, slot):
    base, raw, sec, subs, pers, otid = mon.read_mon(E, state, slot)
    name = bytes(raw[8:18]).split(b"\xff")[0]
    nick = "".join(chr(ord("A") + b - 0xBB) if 0xBB <= b <= 0xD4 else (" " if b == 0 else ".") for b in name)
    return struct.unpack_from("<H", subs[0], 0)[0] & 0x7ff, nick


def ask_yes(s, name, face, until, extra=True):
    """Press A one box at a time until a text containing `until` shows, then once more."""
    texts, st = [], s
    for i in range(16):
        out = f"{OUT}/{name}_ask{i}.ss"
        t = E.talk(st, out, face=face if i == 0 else None, presses=1, wait=100, shots=f"{OUT}/{name}_ask{i}")
        texts += t; st = out
        if any(until in x for x in t):
            if not extra:
                return st, texts
            E.talk(st, f"{OUT}/{name}_ask.ss", presses=1, wait=100)
            return f"{OUT}/{name}_ask.ss", texts
    return st, texts


s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
s = E.set_hour(s, f"{OUT}/_2.ss", 22)
s = E.poke(s, f"{OUT}/_3.ss", flags_on=[C["FLAG_IS_KANTO_CHAMPION"], C["FLAG_HOENN_GREEN_MET"], C["FLAG_HOENN_GREEN_FOUGHT"], C["FLAG_HOENN_GREEN_DITTO_SEEN"],
                                         C["FLAG_HOENN_HIDE_TAG_CAPE"], C["FLAG_HIDE_ROUTE25_SUICUNE"]],
           flags_off=[C["FLAG_HAS_MATCH_CALL"]])
s = E.set_battle_style(s, f"{OUT}/_4.ss")

# 1. The house before.
st, t = talk_at(s, HOUSE, 7, 5, "UP", "mom_first")
st = settle(st, "mom_first")
check("GREEN's mother: worried line (MOM_TOLD)", E.getflag(st, C["FLAG_HOENN_GREEN_MOM_TOLD"]))
check("GREEN isn't home yet", E.getflag(st, C["FLAG_HOENN_HIDE_GREEN_HOME"]))
E.run([f"loadstate {st}", f"shot {OUT}/house_before.png"])
st2, t = talk_at(st, HOUSE, 4, 2, "UP", "photo", presses=3)
check("the photo reads", len(t) > 0)
s = st  # keep MOM_TOLD

# 2. The cape: ROCKETS walk in, NO.
g, n = map_of("Route25_hns")
cape = E.go(s, g, n, 91, 23, f"{OUT}/cape.ss")
check("GREEN on the cape, rockets hidden", not E.getflag(cape, C["FLAG_HOENN_HIDE_GREEN_CAPE"]) and E.getflag(cape, C["FLAG_HOENN_HIDE_GREEN_ROCKETS"]))
q, t = ask_yes(cape, "rockets", "UP", "ROCKET")
show("rockets in", t)
E.run([f"loadstate {q}", f"shot {OUT}/rockets_in.png"])
# Get to the YES/NO and say NO.
q2, t2 = ask_yes(q, "rockets_tag", None, "?")
t = E.talk(q2, f"{OUT}/no.ss", keys=["B"] + ["A"] * 8, wait=90, shots=f"{OUT}/no")
show("NO", t)
no = settle(f"{OUT}/no.ss", "no")
check("NO: the grunts leave (hidden again, not won)", E.getflag(no, C["FLAG_HOENN_HIDE_GREEN_ROCKETS"]) and not E.getflag(no, C["FLAG_HOENN_GREEN_ROCKETS_WON"]))

# 3. YES and the tag battle.
q, t = ask_yes(cape, "tag", "UP", "Pick")
show("tag talk", t)
E.steps(q, f"{OUT}/tag_m0.ss", [("wait", 200)])
E.talk(f"{OUT}/tag_m0.ss", f"{OUT}/tag_m.ss", keys=["UP", "UP", "LEFT", "A", "A", "RIGHT", "A", "A", "DOWN", "A", "A"], wait=50,
       shots=f"{OUT}/tag_menu")
E.steps(f"{OUT}/tag_m.ss", f"{OUT}/tag_b.ss", [("wait", 400), ("shot", f"{OUT}/tag_battle.png")])
t, still = E.fight(f"{OUT}/tag_b.ss", f"{OUT}/tag_w.ss", rounds=30, shots=f"{OUT}/tag_fight", every=6)
cur, k = f"{OUT}/tag_w.ss", 0
while still and k < 10:
    E.unstick_party(cur)
    t2, still = E.fight(cur, cur, rounds=12)
    t += t2; k += 1
show("tag battle", t)
check("the tag battle ends", not still)
check("won: ROCKETS_WON", E.getflag(cur, C["FLAG_HOENN_GREEN_ROCKETS_WON"]))

# 4. Ask home: NO, then YES.
t = E.talk(cur, f"{OUT}/after_tag.ss", presses=2, wait=90, shots=f"{OUT}/after_tag")
show("after tag", t)
# The fight's A presses answered YES already; replay the question from the cape
# with ROCKETS_WON set and GREEN not home yet.
cur = settle(f"{OUT}/after_tag.ss", "after_tag")
hn0 = E.poke(cur, f"{OUT}/home_reset.ss", flags_off=[C["FLAG_HOENN_GREEN_HOME"], C["FLAG_HOENN_GREEN_HOMECOMING"]])
hn0 = E.go(hn0, g, n, 91, 23, f"{OUT}/home_cape.ss")
# A starts the talk; B turns the pages and answers NO at the YES/NO.
t = E.talk(hn0, f"{OUT}/home_no.ss", face="UP", keys=["A"] + ["B"] * 5, wait=90, shots=f"{OUT}/home_no")
show("home NO", t)
hn = settle(f"{OUT}/home_no.ss", "home_no")
check("NO: not home yet", not E.getflag(hn, C["FLAG_HOENN_GREEN_HOME"]) and E.where(hn)[0] == "Route25_hns")
q, t = ask_yes(hn, "home2", "UP", "home")
t = E.talk(q, f"{OUT}/home_yes.ss", keys=["A"] * 4, wait=90)
E.steps(f"{OUT}/home_yes.ss", f"{OUT}/home_in.ss", [("wait", 300), ("shot", f"{OUT}/homecoming_0.png")])
t = E.talk(f"{OUT}/home_in.ss", f"{OUT}/homecoming.ss", keys=["A"] * 20, wait=90, shots=f"{OUT}/homecoming")
show("homecoming", t)
hc = settle(f"{OUT}/homecoming.ss", "homecoming")
check("GREEN_HOME set", E.getflag(hc, C["FLAG_HOENN_GREEN_HOME"]))
check("the homecoming played", E.getflag(hc, C["FLAG_HOENN_GREEN_HOMECOMING"]))
check("we're in the house", E.where(hc)[0] == HOUSE)
E.run([f"loadstate {hc}", f"shot {OUT}/house_after.png"])
c2 = E.go(hc, g, n, 91, 23, f"{OUT}/cape_after.ss")
check("the cape is empty now", E.getflag(c2, C["FLAG_HOENN_HIDE_GREEN_CAPE"]))
h = E.go(hc, *map_of(HOUSE), 4, 6, f"{OUT}/house_reload.ss")
check("GREEN is home after a reload", not E.getflag(h, C["FLAG_HOENN_HIDE_GREEN_HOME"]))

# 5. Her mother, happy.
st, t = talk_at(hc, HOUSE, 7, 5, "UP", "mom_happy", presses=4)
hc = settle(st, "mom_happy")

# 6. GREEN at home: rumor, battle, trade, idle.
st, t = talk_at(hc, HOUSE, 4, 5, "UP", "green_rumor", presses=6)
st = settle(st, "green_rumor")
check("first talk: the weekly rumor", E.getflag(st, C["FLAG_HOENN_WEEKLY_GREEN_RUMOR"]))
st, t = talk_at(st, HOUSE, 4, 5, "UP", "green_battle", presses=3)
bm, ep = E.s("gBattleMons"), E.s("gEnemyParty")
cmds = [f"loadstate {st}", "wait 600"] + [f"w16 {ep + 100 * i + 86:x} 0" for i in range(1, 6)]
for i in range(60):
    cmds += [f"w16 {bm + 136 + 42:x} 1", f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
cmds += [f"savestate {OUT}/home_won.ss", f"shot {OUT}/home_won.png"]
E.run(cmds)
for k in range(10):
    if not E.where(f"{OUT}/home_won.ss")[3]:
        break
    cmds = [f"loadstate {OUT}/home_won.ss"]
    for i in range(30):
        cmds += [f"w16 {bm + 136 + 42:x} 1", f"w8 {bm + 37:x} 20", "press A 4", "wait 40"]
    E.run(cmds + [f"savestate {OUT}/home_won.ss"])
t = E.talk(f"{OUT}/home_won.ss", f"{OUT}/home_won2.ss", presses=8, wait=90, shots=f"{OUT}/home_won")
show("home battle after", t)
st = settle(f"{OUT}/home_won2.ss", "home_won")
check("second talk: a battle, won (weekly flag)", E.getflag(st, C["FLAG_HOENN_WEEKLY_GREEN_BATTLE"]))
st = edit_mon(st, f"{OUT}/_clefairy.ss", 1, C["SPECIES_CLEFAIRY"])
g3, n3 = map_of(HOUSE)
q = E.go(st, g3, n3, 4, 5, f"{OUT}/trade_g.ss")
probe = E.talk(q, f"{OUT}/trade_probe.ss", face="UP", keys=["A"] * 12, wait=90)
pages = None; n_ = 0
for x in probe:
    n_ += x.count(" | ") + 1
    if "trade me" in x:
        pages = n_; break
show("trade ask", probe)
print("     pages to the trade question:", pages)
E.talk(q, f"{OUT}/trade_q.ss", face="UP", keys=["A"] * ((pages or 3) + 1), wait=90, shots=f"{OUT}/trade_q")
E.steps(f"{OUT}/trade_q.ss", f"{OUT}/trade_pc.ss", ["UP", "UP", "A", ("wait", 60), "RIGHT", "A", ("wait", 30), "A"], gap=30)
t = E.talk(f"{OUT}/trade_pc.ss", f"{OUT}/traded.ss", keys=["A"] * 24, wait=120, shots=f"{OUT}/trade")
show("trade", t)
tr = settle(f"{OUT}/traded.ss", "traded")
sp, nick = species_of(tr, 1)
print("     slot 1:", sp, nick)
check("the trade happened (TRADED, slot 1 is DITTO 'DITTY JR.')",
      E.getflag(tr, C["FLAG_HOENN_GREEN_TRADED"]) and sp == C["SPECIES_DITTO"] and nick.startswith("DITTY"))
r = E.go(tr, g3, n3, 4, 6, f"{OUT}/traded_reload.ss")
E.run([f"loadstate {r}", f"shot {OUT}/house_clefairy.png"])
st, t = talk_at(tr, HOUSE, 4, 5, "UP", "green_idle", presses=3)
check("then her idle line", len(t) > 0)

print()
print("FAILURES:" if FAIL else "ALL OK", *FAIL, sep="\n  ")
