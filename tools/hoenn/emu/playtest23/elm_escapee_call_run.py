"""Dec 13 (Bryan): ELM's escapee call waits for his EGG and for you to leave VIOLET
(the second badge rings it anyway), and the escapee's journal entry is heard once
the call has rung. Run from ~/emu (pt.gba/pt.elf = the debug build, pt/base.ss from
mkbase.sh). Prints PASS/FAIL and writes eec/journal.png."""
import sys, os, re, glob
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import pt
from pt import Emu, resolve, map_of
E=Emu("pt.gba","pt.elf")
os.makedirs("eec",exist_ok=True)
CALL_FLAGS = sorted({m for f in glob.glob(os.path.join(pt.ROOT, "include/constants/*.h")) for m in re.findall(r"#define (FLAG_HOENN_\w*CALL\w*)", open(f).read())})
CF=resolve(*CALL_FLAGS)
ELM=CF["FLAG_HOENN_CALL_ELM"]
others=[v for k,v in CF.items() if v!=ELM]
C=resolve("FLAG_HAS_MATCH_CALL","FLAG_BADGE01_GET","FLAG_RECEIVED_TOGEPI_EGG","VAR_STARTER_MON",
          "FLAG_SYS_POKENAV_GET","FLAG_ADDED_MATCH_CALL_TO_POKENAV","FLAG_ENABLE_RADIO","FLAG_ENABLE_CONDITION",
          "FLAG_SYS_RIBBON_GET","FLAG_HOENN_GOT_SEEKERS_JOURNAL","FLAG_HIDE_GOLDENROD_ROCKETS")
B1=C["FLAG_BADGE01_GET"]
s=E.start_clock(E.menu("pt/base.ss","eec/_0.ss"),"eec/_1.ss"); s=E.set_hour(s,"eec/_2.ss",12)
base=E.poke(s,"eec/b.ss",flags_on=[C["FLAG_HAS_MATCH_CALL"],B1]+others,flags_off=[ELM]+list(range(B1+1,B1+8)),
            vars_={C["VAR_STARTER_MON"]:1})
gap=E.s("sEventCallGap")
def pace(s,name,mapn,x,y,path="UD"*40):
    E.run([f"loadstate {s}",f"w8 {gap:x} 0","wait 2",f"savestate eec/{name}_g.ss"])
    g,n=map_of(mapn); w=E.go(f"eec/{name}_g.ss",g,n,x,y,f"eec/{name}_w.ss")
    t=E.walk_read(w,f"eec/{name}.ss",path,after=10)
    E.steps(f"eec/{name}.ss",f"eec/{name}.ss",[("A",4),("wait",40)]*10+[("B",4),("wait",40)]*3)
    rang=E.getflag(f"eec/{name}.ss",ELM)
    print("==",name,"rang" if rang else "no call",[x[:60] for x in t][:3]); return f"eec/{name}.ss",rang
fails=0
def check(ok,what):
    global fails
    print(("PASS " if ok else "FAIL ")+what); fails+=0 if ok else 1
_,r=pace(base,"noegg","Route30_hns",30,30); check(not r,"no call before the EGG")
egg=E.poke(base,"eec/egg.ss",flags_on=[C["FLAG_RECEIVED_TOGEPI_EGG"]])
_,r=pace(egg,"violet","VioletCity_hns",30,30,"LR"*40); check(not r,"no call inside VIOLET")
o,r=pace(egg,"route","Route30_hns",30,30); check(r,"call rings on ROUTE 30 with the EGG")
b2=E.poke(base,"eec/b2.ss",flags_on=[B1+1])
_,r=pace(b2,"badge2","Route30_hns",30,30); check(r,"second badge rings it without the EGG")
# the journal's CHIKORITA row is heard: open the POKéGEAR journal, JOHTO tab
j=E.poke(o,"eec/j.ss",flags_on=[C[k] for k in ("FLAG_SYS_POKENAV_GET","FLAG_ADDED_MATCH_CALL_TO_POKENAV","FLAG_ENABLE_RADIO",
         "FLAG_ENABLE_CONDITION","FLAG_SYS_RIBBON_GET","FLAG_HOENN_GOT_SEEKERS_JOURNAL","FLAG_HIDE_GOLDENROD_ROCKETS")])
E.run([f"loadstate {j}","press START 4","wait 30","press DOWN 4","wait 10","press A 4","wait 200"]+["press DOWN 4","wait 10"]*4+
      ["press A 4","wait 120","press R 4","wait 60","shot eec/journal.png","press A 4","wait 60","press A 4","wait 60","shot eec/entry.png"])
print("FAILURES:",fails)
