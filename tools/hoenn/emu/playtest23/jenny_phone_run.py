"""Dec 11 (Bryan): calling OFFICER JENNY from the POKéGEAR. Run from ~/emu (pt.gba/pt.elf = the
debug build, pt/base.ss from mkbase.sh). Calls her in 8 states and writes jp/<state>_g.png
(the contact list, then the call's pages) to look at."""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
os.makedirs('jp', exist_ok=True)
import pt
from pt import Emu, resolve, map_of, decode
E=Emu("pt.gba","pt.elf")
C=resolve("VAR_HOENN_JENNY_JOHTO","VAR_HOENN_JENNY_KANTO","VAR_HOENN_JENNY_HOENN","FLAG_HOENN_JENNY_PHONE","FLAG_SYS_POKENAV_GET","FLAG_ADDED_MATCH_CALL_TO_POKENAV","VAR_AZALEA_TOWN_STATE","VAR_GOLDENROD_CITY_STATE","FLAG_SYS_GAME_CLEAR")
s=E.start_clock(E.menu("pt/base.ss","jp/_0.ss"),"jp/_1.ss")
s=E.set_hour(s,"jp/_2.ss",12)
base=E.poke(s,"jp/b.ss",flags_on=[C["FLAG_SYS_POKENAV_GET"],C["FLAG_ADDED_MATCH_CALL_TO_POKENAV"],C["FLAG_SYS_GAME_CLEAR"]])
def call(name, mapn, x, y, vars_, flags_on=()):
    s=E.poke(base,f"jp/{name}_p.ss",vars_=vars_,flags_on=list(flags_on))
    g,n=map_of(mapn); s=E.go(s,g,n,x,y,f"jp/{name}_w.ss")
    a=E.s("gStringVar4")
    E.run([f"loadstate {s}","press B 4","wait 30","press START 4","wait 40","press DOWN 4","wait 10","press A 4","wait 200","press DOWN 4","wait 20","press A 4","wait 120",
           "press DOWN 4","wait 30",f"shot jp/{name}_list","press A 4","wait 40","press A 4","wait 250",f"shot jp/{name}_c1","press A 4","wait 150",f"shot jp/{name}_c2","press A 4","wait 150",f"shot jp/{name}_c3","press A 4","wait 150",f"shot jp/{name}_c4",f"savestate jp/{name}.ss"])
    from PIL import Image
    ims=[Image.open(f"jp/{name}_list")]+[Image.open(f"jp/{name}_c{i}") for i in range(1,5)]
    w,h=ims[0].size; out=Image.new("RGB",(w*5,h))
    for i,im in enumerate(ims): out.paste(im,(i*w,0))
    out.save(f"jp/{name}_g.png")

call("remind","NewBarkTown_hns",12,12,{C["VAR_HOENN_JENNY_JOHTO"]:5})
call("sister","VermilionCity_hns",30,20,{C["VAR_HOENN_JENNY_JOHTO"]:5})
call("report","NewBarkTown_hns",12,12,{C["VAR_HOENN_JENNY_JOHTO"]:6})
call("wait","NewBarkTown_hns",12,12,{C["VAR_HOENN_JENNY_JOHTO"]:4,C["VAR_AZALEA_TOWN_STATE"]:0})
call("brief","NewBarkTown_hns",12,12,{C["VAR_HOENN_JENNY_JOHTO"]:4,C["VAR_AZALEA_TOWN_STATE"]:5})
call("takeover","NewBarkTown_hns",12,12,{C["VAR_HOENN_JENNY_JOHTO"]:8,C["VAR_GOLDENROD_CITY_STATE"]:6})
call("done","NewBarkTown_hns",12,12,{C["VAR_HOENN_JENNY_JOHTO"]:20})
call("hoennopen","VermilionCity_hns",30,20,{C["VAR_HOENN_JENNY_JOHTO"]:20,C["VAR_HOENN_JENNY_HOENN"]:5})
