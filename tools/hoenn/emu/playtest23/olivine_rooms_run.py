"""2.3 P3: OLIVINE's six harbor buildings (1F + 2F) and ECRUTEAK's dance teacher, rebuilt.
Run from ~/emu after tools/hoenn/emu/setup.sh:
  python3 olivine_rooms_run.py [doors|people|signs|special|saves|pics|all]
doors:   in through each door, up and down the stairs, back out to the same tile.
people:  everyone in every room answers, and so do the pets.
signs:   every sign reads, from the tile below it.
special: the tackle shop's mart opens across the counter, the captain rates, the keeper's wife
         gives her daily find once, MORTY (his weekend chain) and FANTINA are in the dance room.
saves:   saves made inside the OLD rooms (OLD=folder of <anything>_<Map>.sav, made on a ROM from
         before Dec 23, 2026) continue on the new room's door mat, and walk out of it. Saves made
         inside the new rooms continue where they were.
pics:    each room whole, stitched, in rooms/pic_<Map>.png."""
import glob, json, os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from pt import Emu, ROOT, map_of, objects, resolve, spots_next_to

E = Emu("pt.gba", "pt.elf")
OUT = "rooms"
os.makedirs(OUT, exist_ok=True)
MODES = sys.argv[1:] or ["all"]
want = lambda m: m in MODES or "all" in MODES
fails = []


def check(ok, what):
    print(("PASS " if ok else "FAIL ") + what)
    if not ok:
        fails.append(what)


OLIVINE = ["HarborOffice", "SailorsHouse", "CaptainsHouse", "TackleShop", "Shipwright", "KeepersHouse"]
ONE = ["OlivineCity_%s_hoenn" % n for n in OLIVINE]
TWO = ["OlivineCity_%s_2F_hoenn" % n for n in OLIVINE]
DANCE = "EcruteakCity_DanceTeacher_hoenn"
ROOMS = ONE + TWO + [DANCE]
load = lambda m: json.load(open(os.path.join(ROOT, "data/maps", m, "map.json")))
warps = {m: [(w["x"], w["y"]) for w in load(m)["warp_events"]] for m in ROOMS}
F = resolve("FLAG_HAS_MATCH_CALL", "FLAG_HOENN_DAILY_KEEPER_GIFT")

s = E.start_clock(E.menu("pt/base.ss", f"{OUT}/_0.ss"), f"{OUT}/_1.ss")
BASE = E.poke(E.set_hour(s, f"{OUT}/_2.ss", 12), f"{OUT}/base.ss", flags_off=[F["FLAG_HAS_MATCH_CALL"]])
at = lambda st: tuple(E.where(st)[:3])


def go(room, x, y, name="go", state=None):
    return E.go(state or BASE, *map_of(room), x, y, f"{OUT}/{name}_{room}.ss")


if want("doors"):
    for room in ONE + [DANCE]:
        d = load(room)["warp_events"][0]
        town = "EcruteakCity_hns" if room == DANCE else "OlivineCity_hns"
        w = load(town)["warp_events"][int(d["dest_warp_id"])]
        st = go(town, w["x"], w["y"] + 1, "front_" + room)
        inside = E.steps(st, f"{OUT}/in_{room}.ss", [("UP", 16), ("wait", 140)])
        check(at(inside)[0] == room, f"{room}: in {at(inside)}")
        if room != DANCE:
            up = room.replace("_hoenn", "_2F_hoenn")
            ux, uy = warps[room][1]
            st = E.steps(go(room, ux - 1, uy), f"{OUT}/up_{room}.ss", [("RIGHT", 16), ("RIGHT", 16), ("wait", 160)])
            check(at(st) == (up, *warps[up][0]), f"{room}: upstairs {at(st)}")
            # The homes' mat is left of the stairs (press right), the harbor rooms' right (left).
            key, back = ("RIGHT", "LEFT") if warps[up][0][0] == 6 else ("LEFT", "RIGHT")
            st = E.steps(st, f"{OUT}/down_{room}.ss", [(key, 16), ("wait", 160)])
            check(at(st) == (room, ux, uy), f"{room}: downstairs {at(st)}")
        out = E.steps(inside, f"{OUT}/out_{room}.ss", [("DOWN", 16), ("wait", 180)])
        check(at(out)[0] == town and abs(at(out)[1] - w["x"]) < 1, f"{room}: out {at(out)}")

if want("people"):
    for room in ROOMS:
        for k, o in enumerate(objects(room)):
            if o[5] not in (None, "0"):
                continue                       # MORTY, FANTINA: "special"
            t = []
            spots = spots_next_to(room, o[2], o[3])
            if "MART_EMPLOYEE" in o[1] or "ATTENDANT_F" in o[1]:
                spots = [(o[2], o[3] + 2, "UP")]     # across the counter
            for x, y, key in spots:
                t = E.talk(go(room, x, y), f"{OUT}/talk.ss", face=key, presses=3)
                if t:
                    break
            check(bool(t), f"{room}: {o[1][14:]} at {o[2]},{o[3]}: {' / '.join(t)[:110]!r}")

if want("signs"):
    for room in ROOMS:
        for b in load(room)["bg_events"]:
            t = E.talk(go(room, b["x"], b["y"] + 1), f"{OUT}/sign.ss", face="UP", presses=2)
            check(bool(t), f"{room}: sign at {b['x']},{b['y']}: {' / '.join(t)[:90]!r}")

if want("special"):
    st = go("OlivineCity_TackleShop_hoenn", 3, 6)
    E.run([f"loadstate {st}", "press UP 2", "wait 20"] + ["press A 4", "wait 90"] * 4 + [f"shot {OUT}/mart.png"])
    st = go("OlivineCity_CaptainsHouse_hoenn", 5, 5)
    t = E.talk(st, f"{OUT}/rate.ss", face="LEFT", presses=5)
    check(any("LAPRAS" in x for x in t), f"captain rates the lead: {t}")
    st = go("OlivineCity_KeepersHouse_hoenn", 3, 4)
    t = E.talk(st, f"{OUT}/gift.ss", face="LEFT", presses=9)
    check(E.getflag(f"{OUT}/gift.ss", F["FLAG_HOENN_DAILY_KEEPER_GIFT"]), f"keeper's wife gives: {t[:3]}")
    t = E.talk(f"{OUT}/gift.ss", f"{OUT}/gift2.ss", presses=4)
    check(any("already been" in x for x in t), f"...once a day: {t}")
    # The two who come on their days: MORTY for his chain's third step (two done, a new weekend),
    # FANTINA on THURSDAY evening. Each talks from the tile below.
    N = resolve("FLAG_SYS_GAME_CLEAR", "FLAG_DEFEATED_ECRUTEAK_CITY_GYM", "VAR_HOENN_CHAIN_MORTY", "VAR_HOENN_CHAIN_MORTY_WEEKEND")
    for who, day, hour, x, y in (("MORTY", "SAT", 12, 3, 5), ("FANTINA", "THU", 22, 6, 4)):
        st = E.set_hour(E.set_weekday(BASE, f"{OUT}/_d.ss", day), f"{OUT}/_h.ss", hour)
        st = E.poke(st, f"{OUT}/_g.ss", flags_on=[N["FLAG_SYS_GAME_CLEAR"], N["FLAG_DEFEATED_ECRUTEAK_CITY_GYM"]],
                    vars_={N["VAR_HOENN_CHAIN_MORTY"]: 2, N["VAR_HOENN_CHAIN_MORTY_WEEKEND"]: 0})
        t = E.talk(go(DANCE, x, y, who, st), f"{OUT}/{who}_t.ss", face="UP", presses=12, shots=f"{OUT}/{who}")
        check(any(("REAPER CLOTH" if who == "MORTY" else "HEARTHOME") in x for x in t), f"{who} in the dance room: {t}")

RELOAD = ["wait 300", "mash START 6 40", "mash A 2 60", "wait 400"]
if want("saves"):
    for sav in sorted(glob.glob(os.path.join(os.environ.get("OLD", "none"), "*.sav"))):
        room = next(r for r in ROOMS if r in sav)
        st = f"{OUT}/old.ss"
        shot = f"{OUT}/old_{os.path.basename(sav)[:-4]}.png"
        E.run([f"load {sav}"] + RELOAD + [f"savestate {st}", f"shot {shot}"])
        check(at(st) == (room, *warps[room][0]), f"old save in {os.path.basename(sav)}: continues at {at(st)}")
        out = E.steps(st, f"{OUT}/old_out.ss", [("DOWN", 16), ("wait", 180)])
        check(at(out)[0] in ("OlivineCity_hns", "EcruteakCity_hns"), f"...and out: {at(out)}")
    for room, x, y in (("OlivineCity_HarborOffice_hoenn", 6, 8), ("OlivineCity_KeepersHouse_2F_hoenn", 3, 7), (DANCE, 4, 7)):
        sav, st = f"{OUT}/new.sav", f"{OUT}/new.ss"
        if os.path.exists(sav):
            os.remove(sav)
        E.run([f"load {sav}", f"loadstate {go(room, x, y)}", "press START 6", "wait 40"] + ["press DOWN 4", "wait 10"] * 2
              + ["press A 4", "wait 60", "mash A 4 60", "wait 300"])
        E.run([f"load {sav}"] + RELOAD + [f"savestate {st}"])
        check(at(st) == (room, x, y), f"new save in {room}: continues at {at(st)}")

if want("pics"):
    from PIL import Image
    objs = E.s("gObjectEvents")
    for room in ROOMS:
        lay = next(l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
                   if l.get("id") == load(room)["layout"])
        w, h = lay["width"], lay["height"]
        pic = Image.new("RGB", (w * 16, h * 16))
        for n, py in enumerate((h - 4, 4)):          # bottom half first; the top's shot goes over it
            st = go(room, 5, py, "pic")
            # The player is object 0: byte 1's bit 5 makes it invisible.
            v = E.run([f"loadstate {st}", f"r8 {objs + 1:x}"])
            flags = int(v[0].split(": ")[1], 16)
            E.run([f"loadstate {st}", f"w8 {objs + 1:x} {flags | 0x20}", "wait 30", f"shot {OUT}/_p.png"])
            shot = Image.open(f"{OUT}/_p.png").convert("RGB")
            ox, oy = 5 * 16 - 112, py * 16 - 72       # the map pixel at the screen's corner
            top, bottom = max(0, oy), min(h * 16, oy + 160)
            pic.paste(shot.crop((-ox, top - oy, -ox + w * 16, bottom - oy)), (0, top))
        pic.save(f"{OUT}/pic_{room}.png")
        print("pic", room)

print("%d failed" % len(fails))
sys.exit(bool(fails))
