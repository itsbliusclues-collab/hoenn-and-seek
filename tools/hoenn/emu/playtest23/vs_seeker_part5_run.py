"""Vs. Seeker, part 5 (Dec 19; hoenn-docs/vs-seeker-feasibility.md): area-news calls.
Rings a phone trainer's route call (the 255-steps-on-their-map call, counter poked)
with the VS. SEEKER held, and reads what they say:
  event    JOEY (ROUTE 30) tells DUNSPARCE's burrow (DARK CAVE), which marks it heard
  leader   with that heard, JOEY tells FALKNER's weekend spot (CHERRYGROVE) and marks it
  swarm    every event heard: IRWIN (ROUTE 35) tells the ROUTE 35 swarm
  jenny    OFFICER JENNY on a case in CHERRYGROVE
  weather  ANTHONY (ROUTE 33) tells ROUTE 33's rain, today and tomorrow
  festival IRWIN (ROUTE 35) tells GOLDENROD's market on a SATURDAY
  region   ALEX (ROUTE 13): KANTO news only after the JOHTO title
  plain    nothing left near JOEY: his old small talk; without the Seeker: small talk too
Run from ~/emu with TZ set:  python3 vs_seeker_part5_run.py [event|leader|...|all]"""
import sys, os, re, glob
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import pt
from pt import Emu, map_of, resolve

REGISTERED = 1178
ITEM_VS_SEEKER = 714
TRAINER_FLAGS_START, HOENN_TRAINERS_START, HOENN_TRAINER_FLAGS = 1280, 653, 0x1C00
REG_FLAGS = 0x310           # TRAINER_REGISTERED_FLAGS_START in this build
HAS_MATCH_CALL = 0x1F3
DISABLE_TRAINERS = 2406
ROUTE_STEPS = 0x40A1        # VAR_ROUTE_STEP_COUNTER_HNS
REPEL = 0x4021

E = Emu("pt.gba", "pt.elf"); os.makedirs("vsn", exist_ok=True)
fails = 0
cases = sys.argv[1:] or ["all"]
def check(ok, what):
    global fails; print(("PASS " if ok else "FAIL ") + what); fails += 0 if ok else 1
def want(c): return c in cases or "all" in cases

def tflag(tid):
    return HOENN_TRAINER_FLAGS + tid - HOENN_TRAINERS_START if tid >= HOENN_TRAINERS_START else TRAINER_FLAGS_START + tid

enum = re.findall(r"^\s+(REMATCH_\w+),", open(os.path.join(pt.ROOT, "include/constants/rematches.h")).read(), re.M)
def slot(name): return enum.index(name)

names = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h"))
                for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
cf = resolve(*names)
calls_on = [v for k, v in cf.items() if not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_")]
calls_on += list(range(cf["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], cf["FLAG_HOENN_CALL_NEIGHBOR_LAST"] + 1))

heard_names = sorted(set(re.findall(r"#define (FLAG_HOENN_HEARD_\w+)", open(os.path.join(pt.ROOT, "include/constants/hoenn_journal.h")).read())))
HEARD = resolve(*heard_names)
ALL_HEARD = list(HEARD.values())

T = resolve("TRAINER_JOEY_HNS", "TRAINER_ANTHONY_HNS", "TRAINER_IRWIN_HNS", "FLAG_HIDE_ROUTE_30_NPCS", "FLAG_MOM_VISITED",
            "FLAG_DEFEATED_VIOLET_GYM", "VAR_HOENN_SWARM_TODAY", "VAR_HOENN_JENNY_JOHTO", "VAR_NEWBARKTOWN_LABSTATE",
            "VAR_GOLDENROD_CITY_STATE", "TRAINER_ALEX_HNS")

s = E.start_clock(E.menu("pt/base.ss", "vsn/_0.ss"), "vsn/_1.ss"); s = E.set_hour(s, "vsn/_2.ss", 12)
plain = s
s = E.give_item(s, "vsn/_3.ss", ITEM_VS_SEEKER, 1, pocket=5)
sb1, _ = E.ptrs(s)
E.run([f"loadstate {s}", f"w16 {sb1 + REGISTERED:x} {ITEM_VS_SEEKER}", "wait 2", "savestate vsn/base.ss"])

def free_tile(mapname):
    """A walkable tile with walkable tiles left and right, away from objects."""
    g = pt.grid(mapname)
    objs = {(o[2], o[3]) for o in pt.objects(mapname)}
    for y in range(3, len(g) - 3):
        for x in range(3, len(g[y]) - 3):
            if g[y][x - 1:x + 2] == "..." and not any(abs(ox - x) + abs(oy - y) < 3 for ox, oy in objs):
                return x, y
    raise SystemExit(f"no free tile on {mapname}")

def ring(tag, base, mapname, trainer, rslot, flags_on=(), flags_off=(), vars_=None, weekday=None):
    """Ring the trainer's route call on their map; returns the texts read."""
    on = [tflag(trainer), REG_FLAGS + rslot, HAS_MATCH_CALL, DISABLE_TRAINERS] + calls_on + list(flags_on)
    v = {REPEL: 250}
    v.update(vars_ or {})
    st = E.poke(base, f"vsn/{tag}_f.ss", flags_on=on, flags_off=list(flags_off), vars_=v)
    if weekday:
        st = E.set_weekday(st, f"vsn/{tag}_d.ss", weekday)
    g, n = map_of(mapname)
    x, y = free_tile(mapname)
    w = E.go(st, g, n, x, y, f"vsn/{tag}_w.ss")
    w = E.walk(w, f"vsn/{tag}_1.ss", "LRL")  # the route counter learns the map
    w = E.poke(w, f"vsn/{tag}_2.ss", vars_={ROUTE_STEPS: 254})
    texts = E.walk_read(w, f"vsn/{tag}_3.ss", "RL", shots=f"vsn/{tag}", after=24)
    print(f"   {tag}: {texts}")
    return texts, f"vsn/{tag}_3.ss"

FAR_SWARM = 3  # row 2, ROUTE 42: near none of the test trainers
JOEY = ("Route30_hns", T["TRAINER_JOEY_HNS"], slot("REMATCH_ROSE"))
joey_on = [T["FLAG_MOM_VISITED"]]
joey_off = [T["FLAG_HIDE_ROUTE_30_NPCS"]]
def joined(texts): return " ".join(texts).upper()

if want("event"):
    off = joey_off + [HEARD["FLAG_HOENN_HEARD_DUNSPARCE_BURROW"]]
    texts, st = ring("ev", "vsn/base.ss", *JOEY, flags_on=joey_on, flags_off=off)
    t = joined(texts)
    check("DARK CAVE" in t and "ROUTE 30" in t, "event: JOEY tells DUNSPARCE's burrow, from around ROUTE 30")
    check(E.getflag(st, HEARD["FLAG_HOENN_HEARD_DUNSPARCE_BURROW"]), "event: the journal entry is heard now")

if want("leader"):
    off = joey_off + [HEARD["FLAG_HOENN_HEARD_LEADER_FALKNER"]]
    on = joey_on + [h for k, h in HEARD.items() if k != "FLAG_HOENN_HEARD_LEADER_FALKNER"] + [T["FLAG_DEFEATED_VIOLET_GYM"]]
    texts, st = ring("ld", "vsn/base.ss", *JOEY, flags_on=on, flags_off=off, vars_={T["VAR_HOENN_SWARM_TODAY"]: FAR_SWARM})
    t = joined(texts)
    check("FALKNER" in t and "CHERRYGROVE" in t, "leader: JOEY tells FALKNER's weekend spot")
    check(E.getflag(st, HEARD["FLAG_HOENN_HEARD_LEADER_FALKNER"]), "leader: FALKNER's journal row is heard now")

if want("swarm"):
    # IRWIN (ROUTE 35) and the ROUTE 35 YANMA swarm (row 0)
    texts, st = ring("sw", "vsn/base.ss", "Route35_hns", T["TRAINER_IRWIN_HNS"], slot("REMATCH_BROOKE"),
                     flags_on=ALL_HEARD, flags_off=[HEARD["FLAG_HOENN_HEARD_DAILY_SWARM"]],
                     vars_={T["VAR_HOENN_SWARM_TODAY"]: 1}, weekday="MON")
    t = joined(texts)
    check("YANMA" in t and "ROUTE 35" in t, "swarm: IRWIN tells today's YANMA swarm on ROUTE 35")
    check(E.getflag(st, HEARD["FLAG_HOENN_HEARD_DAILY_SWARM"]), "swarm: the swarm row is heard")

if want("jenny"):
    texts, st = ring("je", "vsn/base.ss", *JOEY, flags_on=joey_on + ALL_HEARD, flags_off=joey_off,
                     vars_={T["VAR_HOENN_SWARM_TODAY"]: FAR_SWARM, T["VAR_HOENN_JENNY_JOHTO"]: 0, T["VAR_NEWBARKTOWN_LABSTATE"]: 6})
    t = joined(texts)
    check("CHERRYGROVE" in t and ("POLICE" in t or "JENNY" in t), "jenny: JOEY tells of an officer in CHERRYGROVE")

if want("weather"):
    for stage, word in ((1, "TODAY"), (0, "TOMORROW")):
        st0 = E.set_weather_stage("vsn/base.ss", f"vsn/wx{stage}_s.ss", stage)
        texts, st = ring(f"wx{stage}", st0, "Route33_hns", T["TRAINER_ANTHONY_HNS"], slot("REMATCH_RICKY"),
                         flags_on=ALL_HEARD, vars_={T["VAR_HOENN_SWARM_TODAY"]: FAR_SWARM})
        t = joined(texts)
        check("ROUTE 33" in t and ("RAIN" in t or "POURING" in t) and (word in t or stage == 1),
              f"weather: ANTHONY tells ROUTE 33's rain ({word.lower()})")

if want("festival"):
    texts, st = ring("fe", "vsn/base.ss", "Route35_hns", T["TRAINER_IRWIN_HNS"], slot("REMATCH_BROOKE"),
                     flags_on=ALL_HEARD, flags_off=[HEARD["FLAG_HOENN_HEARD_FESTIVAL_MARKET"]],
                     vars_={T["VAR_HOENN_SWARM_TODAY"]: FAR_SWARM, T["VAR_GOLDENROD_CITY_STATE"]: 10}, weekday="SAT")
    check("MARKET" in joined(texts), "festival: IRWIN tells GOLDENROD's market on a SATURDAY")
    check(E.getflag(st, HEARD["FLAG_HOENN_HEARD_FESTIVAL_MARKET"]), "festival: the market's row is heard")

if want("region"):
    # ALEX (ROUTE 13, KANTO): FUJI's families (LAVENDER) are news once you're the JOHTO CHAMPION, never before
    gc = resolve("FLAG_SYS_GAME_CLEAR")["FLAG_SYS_GAME_CLEAR"]
    fam = HEARD["FLAG_HOENN_HEARD_FUJI_FAMILIES"]
    others = [h for h in ALL_HEARD if h != fam]
    alex = ("Route13_hns", T["TRAINER_ALEX_HNS"], slot("REMATCH_ALEX_HNS"))
    texts, st = ring("rg0", "vsn/base.ss", *alex, flags_on=others, flags_off=[fam, gc], vars_={T["VAR_HOENN_SWARM_TODAY"]: FAR_SWARM})
    check(texts and "LAVENDER" not in joined(texts) and not E.getflag(st, fam), "region: before the JOHTO title, no KANTO news")
    texts, st = ring("rg1", "vsn/base.ss", *alex, flags_on=others + [gc], flags_off=[fam], vars_={T["VAR_HOENN_SWARM_TODAY"]: FAR_SWARM})
    check("LAVENDER" in joined(texts) and E.getflag(st, fam), "region: after it, ALEX tells FUJI's families")

if want("plain"):
    v = {T["VAR_HOENN_SWARM_TODAY"]: FAR_SWARM, T["VAR_HOENN_JENNY_JOHTO"]: 999}
    texts, st = ring("pl", "vsn/base.ss", *JOEY, flags_on=joey_on + ALL_HEARD + [T["FLAG_DEFEATED_VIOLET_GYM"]], flags_off=joey_off, vars_=v)
    t = joined(texts)
    check(texts and "YO" in t and "HEARD" not in t, "plain: nothing near, JOEY's old small talk")
    texts, st = ring("pc", plain, *JOEY, flags_on=joey_on, flags_off=joey_off + [HEARD["FLAG_HOENN_HEARD_DUNSPARCE_BURROW"]])
    check(texts and "DARK CAVE" not in joined(texts), "plain: without the Seeker, small talk (no news)")
    check(not E.getflag(st, HEARD["FLAG_HOENN_HEARD_DUNSPARCE_BURROW"]), "plain: without the Seeker nothing is marked heard")

print("FAILURES", fails)
