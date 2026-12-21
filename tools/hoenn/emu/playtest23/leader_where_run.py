"""Dec 20 (Bryan): every GYM LEADER says where to find them next. Run from ~/emu with TZ set.
  python3 leader_where_run.py
Talks to leaders in their GYMs on a WEDNESDAY in each state of HoennSeek_EventScript_LeaderWhere_<KEY>
(data/scripts/hoenn_weekends.inc): the one-time cameo out, the DOJO open, neither (weekend only),
BLAINE before BLUE, CHUCK and BLUE's DOJO scenes, two HOENN leaders."""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import pt
from pt import Emu, resolve

E = Emu("pt.gba", "pt.elf"); os.makedirs("lw", exist_ok=True)
fails = 0
def check(ok, what):
    global fails; print(("PASS " if ok else "FAIL ") + what); fails += 0 if ok else 1

def F(*names):
    r = resolve(*names); return [r[n] for n in names]

s = E.start_clock(E.menu("pt/base.ss", "lw/_0.ss"), "lw/_1.ss")
s = E.set_weekday(s, "lw/_2.ss", "WED"); s = E.set_hour(s, "lw/_3.ss", 12)
BASE = E.poke(s, "lw/base.ss", flags_off=F("FLAG_HAS_MATCH_CALL"), flags_on=F("FLAG_DISABLE_TRAINERS"))

def say(name, map_, script, on=(), off=(), presses=10):
    st = E.poke(BASE, f"lw/{name}_p.ss", flags_on=list(on), flags_off=list(off))
    t = pt.talk_to(E, st, map_, script, f"lw/{name}_t.ss", presses=presses)
    print("   ", name, t)
    return " ".join(t)

beat, cam, dojo, trade = F("FLAG_DEFEATED_PEWTER_GYM", "FLAG_HIDE_DIGLETT_BROCK", "FLAG_HIDE_DOJO_BROCK", "FLAG_PEWTER_GYM_NPC_TRADE_COMPLETED")
t = say("brock_cameo", "PewterCity_Gym_hns", "Brock", on=[beat, dojo], off=[cam])
check("DIGLETT" in t and "PEWTER MUSEUM" not in t, "BROCK, cameo out: names DIGLETT'S CAVE")
t = say("brock_dojo", "PewterCity_Gym_hns", "Brock", on=[beat, cam, trade], off=[dojo])
check("FIGHTING DOJO" in t and "PEWTER MUSEUM" in t, "BROCK, DOJO open (trade done): DOJO + weekend spot")
t = say("brock_week", "PewterCity_Gym_hns", "Brock", on=[beat, cam, dojo])
check("PEWTER MUSEUM" in t and "FIGHTING DOJO" not in t, "BROCK, neither: weekend spot only")

beat, cam, dojo = F("FLAG_DEFEATED_CERULEAN_GYM", "FLAG_HIDE_CAPE_MISTY", "FLAG_HIDE_DOJO_MISTY")
t = say("misty_cameo", "CeruleanCity_Gym_hns", "Misty", on=[beat, dojo], off=[cam])
check("CERULEAN CAPE" in t, "MISTY, cameo out: names the CERULEAN CAPE")
t = say("misty_dojo", "CeruleanCity_Gym_hns", "Misty", on=[beat, cam], off=[dojo])
check("FIGHTING DOJO" in t and "SEAFOAM" in t, "MISTY, DOJO open: DOJO + weekend spot")

beat, cam, dojo = F("FLAG_DEFEATED_SAFFRON_GYM", "FLAG_HIDE_OLIVINE_SABRINA", "FLAG_HIDE_DOJO_SABRINA")
t = say("sabrina_cameo", "SaffronCity_Gym_hns", "Sabrina", on=[beat, dojo], off=[cam], presses=24)
check("OLIVINE" in t, "SABRINA, cameo out: names OLIVINE's port")

beat, cam, dojo = F("FLAG_DEFEATED_VIOLET_GYM", "FLAG_HIDE_CELADON_FALKNER", "FLAG_HIDE_DOJO_FALKNER")
t = say("falkner_week", "VioletCity_Gym_hns", "Falkner", on=[beat, cam, dojo])
check("CHERRYGROVE" in t, "FALKNER before KANTO: weekend spot")
t = say("falkner_cameo", "VioletCity_Gym_hns", "Falkner", on=[beat, dojo], off=[cam])
check("CELADON DEPT. STORE" in t, "FALKNER, cameo out: names the CELADON DEPT. STORE")

beat, dojo, verm = F("FLAG_DEFEATED_CIANWOOD_GYM", "FLAG_HIDE_DOJO_CHUCK", "FLAG_VISITED_VERMILION_CITY")
t = say("chuck_goto", "CianwoodGym_hns", "Chuck", on=[beat, dojo, verm])
check("DOJO" in t and "MT. MORTAR" in t, "CHUCK sends you to the DOJO, then his weekend spot")

beat, dojo, blue = F("FLAG_DEFEATED_CINNABAR_ISLAND_GYM", "FLAG_HIDE_DOJO_BLAINE", "FLAG_DEFEATED_VIRIDIAN_GYM")
hide = F("FLAG_HIDE_SEAFOAM_BLAINE")[0]
t = say("blaine_before", "SeafoamIslands_Gym_hns", "Blaine", on=[beat, dojo], off=[blue, hide])
check("VIRIDIAN" in t and "CINNABAR" in t, "BLAINE before BLUE: go home to CINNABAR once VIRIDIAN's LEADER loses")

beat, dojo = F("FLAG_DEFEATED_VIRIDIAN_GYM", "FLAG_HIDE_DOJO_BLUE")
t = say("blue_dojo", "ViridianCity_Gym_hns", "Blue", on=[beat], off=[dojo])
check("FIGHTING DOJO" in t and "ROUTE 22" in t, "BLUE, DOJO open: DOJO + ROUTE 22")

stamp, tm, rox, wal = F("FLAG_HOENN_STAMP_GYM_1", "FLAG_RECEIVED_TM_ROCK_TOMB", "TRAINER_ROXANNE_1", "FLAG_HOENN_STAMP_WALLACE")
H0, HF = F("HOENN_TRAINERS_START", "HOENN_TRAINER_FLAGS_START")
t = say("roxanne", "RustboroCity_Gym", "Roxanne", on=[stamp, tm, HF + rox - H0], off=[wal])
check("ROUTE 114" in t, "ROXANNE: weekend spot on ROUTE 114")
stamp, tm, tl = F("FLAG_HOENN_STAMP_GYM_7", "FLAG_RECEIVED_TM_CALM_MIND", "TRAINER_TATE_AND_LIZA_1")
t = say("tateliza", "MossdeepCity_Gym", "TateAndLiza", on=[stamp, tm, HF + tl - H0], off=[wal], presses=12)
check("SPACE CENTER" in t, "TATE & LIZA: weekend spot at the SPACE CENTER")

print("FAILURES", fails)
