"""Dec 20 playtest fixes (Bryan). Run from ~/emu with TZ set.
  python3 dec20_fixes_run.py [heidi|doors|steven|safari|hidden|all]
heidi:  ROUTE 9's PICNICKER HEIDI (trainer 327) battles under her own name (it was the
        FRONTIER BRAIN's slot after 2.1-36d).
doors:  every redrawn front: in through the door, back out to the same tile; a shot of each.
steven: VERMILION's north-exit scene has the new lines; SILPH's STEVEN remembers VERMILION.
safari: the FUCHSIA gate's first-visit welcome has no DEVON backstory.
hidden: ROUTE 21's hidden STARDUST is a STAR PIECE now."""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import pt
from pt import Emu, map_of, resolve

E = Emu("pt.gba", "pt.elf"); os.makedirs("d20", exist_ok=True)
fails = 0
def check(ok, what):
    global fails; print(("PASS " if ok else "FAIL ") + what); fails += 0 if ok else 1

s = E.start_clock(E.menu("pt/base.ss", "d20/_0.ss"), "d20/_1.ss"); BASE = E.set_hour(s, "d20/_2.ss", 12)
BASE = E.poke(BASE, "d20/base.ss", flags_off=[resolve("FLAG_HAS_MATCH_CALL")["FLAG_HAS_MATCH_CALL"]])
which = sys.argv[1] if len(sys.argv) > 1 else "all"
V = resolve("VAR_VERMILION_CITY_STEVEN", "VAR_KANTO_SAFARI_ZONE_PROGRESS")

if which in ("heidi", "all"):
    H = resolve("TRAINER_HEIDI_HNS")["TRAINER_HEIDI_HNS"]
    st = E.poke(BASE, "d20/h_p.ss", flags_off=[1280 + H])
    st = E.go(st, *map_of("Route9_hns"), 30, 43, "d20/h_w.ss")
    t = E.talk(st, "d20/h_t.ss", face="UP", presses=6, shots="d20/heidi")
    check(any("PICNICKER HEIDI" in x for x in t), "HEIDI battles as PICNICKER HEIDI: %s" % t[:3])

DOORS = [("VermilionCity_hns", 37, 4, "VermilionCity_Bunkhouse_hoenn"),
         ("CeladonCity_hns", 45, 19, "CeladonCity_Perfumer_hoenn"), ("CeladonCity_hns", 49, 19, "CeladonCity_StockHouse_hoenn"),
         ("CeladonCity_hns", 45, 29, "CeladonCity_StaffDorm_hoenn"), ("CeladonCity_hns", 49, 29, "CeladonCity_ArtStudio_hoenn"),
         ("CeruleanCity_hns", 47, 20, "CeruleanCity_SwimCoach_hoenn"), ("CeruleanCity_hns", 30, 40, "CeruleanCity_BerryFarmer_hoenn"),
         ("CeruleanCity_hns", 36, 40, "CeruleanCity_FieldStation_hoenn"), ("ViridianCity_hns", 32, 9, "ViridianCity_Herbalist_hoenn"),
         ("SaffronCity_hns", 13, 38, "SaffronCity_DollHouse_hoenn"), ("SaffronCity_hns", 22, 38, "SaffronCity_DojoMaster_hoenn"),
         ("SaffronCity_hns", 14, 44, "SaffronCity_SilphFamily_hoenn"), ("SaffronCity_hns", 18, 44, "SaffronCity_PsychicFamily_hoenn"),
         ("SaffronCity_hns", 22, 44, "SaffronCity_ReporterHouse_hoenn")]
if which in ("doors", "all"):
    for town, x, y, room in DOORS:
        st = E.go(BASE, *map_of(town), x, y + 1, f"d20/d_{room}.ss")
        E.run([f"loadstate {st}", "wait 30", f"shot d20/front_{room}.png"])
        inside = E.steps(st, f"d20/d_{room}_in.ss", [("UP", 16), ("wait", 120)])
        m_in = E.where(inside)
        out = E.steps(inside, f"d20/d_{room}_out.ss", [("DOWN", 16), ("wait", 160)])
        m_out = E.where(out)
        check(room in str(m_in) and town in str(m_out), f"{room}: in {m_in}, out {m_out}")

if which in ("steven", "all"):
    st = E.poke(BASE, "d20/s_p.ss", vars_={V["VAR_VERMILION_CITY_STEVEN"]: 0}, flags_off=[resolve("FLAG_HIDE_VERMILION_STEVEN")["FLAG_HIDE_VERMILION_STEVEN"]])
    st = E.go(st, *map_of("VermilionCity_hns"), 33, 4, "d20/s_w.ss")
    st = E.walk(st, "d20/s_w2.ss", "UU")
    t = E.talk(st, "d20/s_t.ss", presses=16, shots="d20/steven")
    check(any("DEVON" in x for x in t) and not any("habitat" in x or "invasive" in x for x in t), "VERMILION STEVEN, new lines: %s" % t)
    check(any("MOSSDEEP" in x for x in t), "STEVEN points to MOSSDEEP")
    F = resolve("FLAG_GOT_HOENN_STARTER")["FLAG_GOT_HOENN_STARTER"]
    st = E.poke(BASE, "d20/si_p.ss", vars_={V["VAR_VERMILION_CITY_STEVEN"]: 1}, flags_off=[F])
    t = pt.talk_to(E, st, "SaffronCity_SilphCo_hns", "SilphSteven", "d20/si_t.ss", presses=12)
    check(any("from VERMILION" in x for x in t), "SILPH STEVEN remembers VERMILION: %s" % t)

if which in ("safari", "all"):
    # arrive first, then set the var: the ON_FRAME welcome starts after talk() begins reading
    st = E.go(BASE, *map_of("FuchsiaCity_SafariZoneEntrance_hns"), 4, 12, "d20/sf_w.ss")
    st = E.poke(st, "d20/sf_p.ss", vars_={V["VAR_KANTO_SAFARI_ZONE_PROGRESS"]: 0})
    vals = [int(l.split(": ")[1], 16) for l in E.run([f"loadstate {st}", "wait 120"] + E.text_cmds())]
    t = [x for x in E.parse_text(vals) if x]
    check(any("BAOBA built" in x for x in t) and not any("DEVON" in x for x in t), "SAFARI welcome: %s" % t)

if which in ("hidden", "all"):
    st = E.go(BASE, *map_of("Route21_hns"), 8, 90, "d20/hi_w.ss")
    t = E.talk(st, "d20/hi_t.ss", face="UP", presses=4)
    check(any("STAR PIECE" in x for x in t), "ROUTE 21 hidden item: %s" % t)

print("FAILURES", fails)
