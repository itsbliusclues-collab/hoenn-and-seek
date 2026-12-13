"""Dec 13 (Bryan): OFFICER JENNY in AZALEA stands below the grunt blocking the GYM, and
her lines follow the town's state (KURT home / in the WELL / WELL cleared / BUGSY beaten).
Run from ~/emu with TZ set. Prints each talk's text."""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from pt import Emu, resolve, map_of
E=Emu("pt.gba","pt.elf"); os.makedirs("jaz",exist_ok=True)
C=resolve("VAR_HOENN_JENNY_JOHTO","VAR_AZALEA_TOWN_STATE","FLAG_HIDE_AZALEA_TOWN_ROCKETS","FLAG_VISITED_AZALEA_TOWN")
s=E.start_clock(E.menu("pt/base.ss","jaz/_0.ss"),"jaz/_1.ss"); s=E.set_hour(s,"jaz/_2.ss",12)
g,n=map_of("AzaleaTown_hns")
fails=0
for st in (1,2,3,5):
    off=[C["FLAG_HIDE_AZALEA_TOWN_ROCKETS"]] if st<3 else []
    on=[C["FLAG_VISITED_AZALEA_TOWN"]]+([C["FLAG_HIDE_AZALEA_TOWN_ROCKETS"]] if st>=3 else [])
    p=E.poke(s,f"jaz/p{st}.ss",flags_on=on,flags_off=off,vars_={C["VAR_HOENN_JENNY_JOHTO"]:4,C["VAR_AZALEA_TOWN_STATE"]:st})
    w=E.go(p,g,n,22,26,f"jaz/w{st}.ss")
    t=E.talk(w,f"jaz/t{st}.ss",face="RIGHT",presses=12)
    print("== state",st,"JENNY:"); [print("   ",x) for x in t]
    E.run([f"loadstate jaz/t{st}.ss","press B 4","wait 30",f"shot jaz/s{st}.png"])
    if st<3:
        w2=E.go(p,g,n,22,25,f"jaz/g{st}.ss")
        t=E.talk(w2,f"jaz/gt{st}.ss",face="RIGHT",presses=4)
        print("   GRUNT:",t)
        if not any("OFFICER" in x for x in t): fails+=1; print("FAIL grunt line")
print("FAILURES",fails)
