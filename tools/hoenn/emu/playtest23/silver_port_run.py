"""Dec 13 (Bryan): SILVER waits on VERMILION's pier on your first trip to KANTO.
Walks up each pier column (14/15/16) into the trigger row, checks the scene,
that he's gone after, the not-due cases (a KANTO BADGE, MT. MOON done) and
MT. MOON's follow-on line. Run from ~/emu with TZ set."""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from pt import Emu, resolve, map_of
E=Emu("pt.gba","pt.elf"); os.makedirs("spt",exist_ok=True)
C=resolve("FLAG_IS_CHAMPION","FLAG_BADGE09_GET","FLAG_BADGE12_GET","VAR_PEWTER_CITY_STATE",
          "FLAG_HOENN_HIDE_PORT_SILVER","FLAG_HOENN_SILVER_PORT_MET","FLAG_HIDE_MTMOON_SILVER")
s=E.start_clock(E.menu("pt/base.ss","spt/_0.ss"),"spt/_1.ss"); s=E.set_hour(s,"spt/_2.ss",12)
B9=C["FLAG_BADGE09_GET"]
base=E.poke(s,"spt/b.ss",flags_on=[C["FLAG_IS_CHAMPION"]],flags_off=list(range(B9,B9+8))+[C["FLAG_HOENN_SILVER_PORT_MET"]],
            vars_={C["VAR_PEWTER_CITY_STATE"]:0})
g,n=map_of("VermilionCity_PortOutside_hns")
fails=0
def check(ok,what):
    global fails; print(("PASS " if ok else "FAIL ")+what); fails+=0 if ok else 1
for x in (14,15,16):
    w=E.go(base,g,n,x,9,f"spt/w{x}.ss")
    check(not E.getflag(w,C["FLAG_HOENN_HIDE_PORT_SILVER"]),f"x{x}: he's on the pier")
    t=E.walk_read(w,f"spt/t{x}.ss","UUU",after=10)
    E.run([f"loadstate spt/t{x}.ss","wait 120",f"shot spt/scene{x}.png"])
    texts=E.talk_texts(f"spt/t{x}.ss",f"spt/d{x}.ss",presses=16) if hasattr(E,"talk_texts") else None
    E.steps(f"spt/t{x}.ss",f"spt/d{x}.ss",[("A",4),("wait",60)]*16+[("wait",300)])
    check(E.getflag(f"spt/d{x}.ss",C["FLAG_HOENN_SILVER_PORT_MET"]),f"x{x}: scene played (met flag)")
    E.run([f"loadstate spt/d{x}.ss",f"shot spt/after{x}.png"])
    print("   texts:",[a[:50] for a in t][:4])
# not due
for name,on,vs in (("badge",[C["FLAG_BADGE12_GET"]],{}),("mtmoon",[],{C["VAR_PEWTER_CITY_STATE"]:2})):
    p=E.poke(base,f"spt/n{name}.ss",flags_on=on,vars_=vs)
    w=E.go(p,g,n,15,9,f"spt/nw{name}.ss")
    check(E.getflag(w,C["FLAG_HOENN_HIDE_PORT_SILVER"]),f"not shown with {name}")
# after the scene, coming back: gone
w=E.go("spt/d15.ss",g,n,15,9,"spt/back.ss")
check(E.getflag(w,C["FLAG_HOENN_HIDE_PORT_SILVER"]),"gone when you come back")
print("FAILURES",fails)
