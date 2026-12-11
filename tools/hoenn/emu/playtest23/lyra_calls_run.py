"""Dec 11 (Bryan): LYRA/ETHAN's KANTO call order. Run from ~/emu (pt.gba/pt.elf = the debug build,
pt/base.ss from mkbase.sh). Prints PASS/FAIL."""
import sys, os, re, glob
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import pt
from pt import Emu, resolve, map_of
E=Emu("pt.gba","pt.elf")
os.makedirs("ly",exist_ok=True)
CALL_FLAGS = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h")) for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
CF=resolve(*CALL_FLAGS)
first, last = CF["FLAG_HOENN_CALL_NEIGHBOR_FIRST"], CF["FLAG_HOENN_CALL_NEIGHBOR_LAST"]
others=[v for k,v in CF.items() if not k.startswith("FLAG_HOENN_CALL_NEIGHBOR_") and v not in range(first,last+1)]
C=resolve("FLAG_HAS_MATCH_CALL","FLAG_SYS_GAME_CLEAR","FLAG_HOENN_NEIGHBOR_PHONE_LYRA","VAR_HOENN_NEIGHBOR_STATE","FLAG_BADGE09_GET","FLAG_HOENN_NEIGHBOR_STAYED","FLAG_HOENN_NEIGHBOR_TOWN_FIRST","FLAG_HOENN_HIDE_NEIGHBOR_TOWN")
B9=C["FLAG_BADGE09_GET"]
s=E.start_clock(E.menu("pt/base.ss","ly/_0.ss"),"ly/_1.ss"); s=E.set_hour(s,"ly/_2.ss",12)
base=E.poke(s,"ly/b.ss",flags_on=[C["FLAG_HAS_MATCH_CALL"],C["FLAG_SYS_GAME_CLEAR"],C["FLAG_HOENN_NEIGHBOR_PHONE_LYRA"]]+others+list(range(first,first+4)),
            vars_={C["VAR_HOENN_NEIGHBOR_STATE"]:3})
gap=E.s("sEventCallGap")
def pace(s,name,mapn="NewBarkTown_hns",x=12,y=12):
    g,n=map_of(mapn); w=E.go(s,g,n,x,y,f"ly/{name}_w.ss")
    t=E.walk_read(w,f"ly/{name}.ss","RL"*60,after=10)
    E.steps(f"ly/{name}.ss",f"ly/{name}.ss",[("A",4),("wait",40)]*8+[("B",4),("wait",40)]*3)
    print("==",name,[x[:70] for x in t]); return f"ly/{name}.ss",t
# 1: two Kanto badges, champion call never rang -> champion first, then KANTO2
s1=E.poke(base,"ly/s1.ss",flags_on=[B9,B9+1])
o,t=pace(s1,"k2_first")
print("PASS champion first" if any("CHAMPION" in x for x in t) else "FAIL champion first")
E.run([f"loadstate {o}",f"w8 {gap:x} 0","wait 2","savestate ly/s1b.ss"])
o,t=pace("ly/s1b.ss","k2_second")
print("PASS kanto2 next" if any("Two KANTO" in x for x in t) else "FAIL kanto2 next")
# 2: eight Kanto badges, stayed, nothing rung in Kanto -> no call at all
s2=E.poke(base,"ly/s2.ss",flags_on=list(range(B9,B9+8))+[C["FLAG_HOENN_NEIGHBOR_STAYED"]])
o,t=pace(s2,"stayed")
print("PASS no call after lab scene" if not any("LYRA" in x or "KANTO" in x for x in t) else "FAIL stayed")
# 3: Vermilion walk-up hidden until the champion call rang
s3=E.poke(base,"ly/s3.ss",flags_on=[B9])
g,n=map_of("VermilionCity_hns"); w=E.go(s3,g,n,30,20,"ly/v1.ss")
print("hide flag before champion call:",E.getflag(w,C["FLAG_HOENN_HIDE_NEIGHBOR_TOWN"]))
s4=E.poke(s3,"ly/s4.ss",flags_on=[first+4]); w=E.go(s4,g,n,30,20,"ly/v2.ss")
print("hide flag after champion call:",E.getflag(w,C["FLAG_HOENN_HIDE_NEIGHBOR_TOWN"]))
