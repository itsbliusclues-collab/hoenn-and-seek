"""Every big battle at the level cap, with the game's own AI playing the player's side (README.md).

  combat.py prep IDS...              put each team in front of each opponent (states in cb/)
  combat.py trial LO HI SKILL IDS... fight trials LO to HI-1; trial 0 also takes pictures
  combat.py list                     the ids

Run it from the work folder setup.sh makes. Fights run side by side if their ids differ.
Trials already in cb/res_<id>.jsonl are skipped, so a run that stopped can just be started again."""
import itertools,sys,os,json,random,subprocess,re,struct
HERE=os.path.dirname(os.path.abspath(__file__))
sys.path[:0]=[HERE,os.path.dirname(HERE),os.path.join(os.path.dirname(HERE),"playtest_full")]
from pt import Emu,map_of,decode
from enumval import ev
from fp import warp_cmds as _w
import teams, fp
E=Emu("tt.gba","tt.elf"); fp.E=E
H="./harness"; s=E.s
def run(cmds,t=600):
    r=subprocess.run([H,"tt.gba"],input="\n".join(cmds)+"\n",capture_output=True,text=True,timeout=t); return r.stdout.splitlines()
JB=["VIOLET","AZALEA_TOWN","GOLDENROD_CITY","ECRUTEAK","CIANWOOD","OLIVINE_CITY","MAHOGANY_TOWN","BLACKTHORN"]
F=[]
def add(id,name,mp,x,y,lv,b,on=(),off=(),vars_=None,script=None,n=6,face="UP",chain=1): F.append(dict(chain=chain,id=id,name=name,map=mp,x=x,y=y,lv=lv,b=b,on=list(on),off=list(off),vars=vars_ or {},script=script,n=n,face=face))
for i,(nm,m,x,y,lv) in enumerate([("FALKNER","VioletCity_Gym_hns",9,4,11),("BUGSY","AzaleaTown_Gym_hns",11,6,16),("WHITNEY","GoldenrodCity_Gym_hns",15,8,21),("MORTY","EcruteakCity_Gym_hns",4,4,25),("CHUCK","CianwoodGym_hns",10,2,31),("JASMINE","OlivineCity_Gym_hns",8,4,36),("PRYCE","MahoganyTown_Gym_hns",12,4,38),("CLAIR","BlackthornCity_Gym_hns",20,5,45)]):
    add(f"j{i+1}",nm,m,x,y+1,lv,i)
E4=[("WILL","Wills",2),("KOGA","Kogas",2),("BRUNO","Brunos",3),("KAREN","Karens",4),("LANCE","Champions",5)]
for i,(nm,r,st) in enumerate(E4): add(f"je{i+1}",nm,f"PokemonLeague_{r}Room_hns",6,18 if i==4 else 11,56,8,vars_={"VAR_LEAGUE_STATE":i+1 if i else 0})
KO=[(3,"LT. SURGE","VermilionCity_Gym_hns",5,2),(6,"SABRINA","SaffronCity_Gym_hns",14,11),(2,"MISTY","CeruleanCity_Gym_hns",7,6),(4,"ERIKA","CeladonCity_Gym_hns",6,4),(5,"JANINE","FuchsiaCity_Gym_hns",2,11),(1,"BROCK","PewterCity_Gym_hns",6,5),(7,"BLAINE","SeafoamIslands_Gym_hns",18,10),(8,"BLUE","ViridianCity_Gym_hns",5,2)]
KC=[60,62,63,64,66,66,67,69,70]; KORD=[k[0] for k in KO]
# cap order of the leaders' aces (what the cap table assumes)
KA=[(3,60),(4,62),(2,63),(5,64),(1,66),(6,66),(7,67),(8,69)]
kd={k[0]:k for k in KO}
for i,(g,ace) in enumerate(KA):
    k=kd[g]; add(f"k{i+1}",k[1],k[2],k[3],k[4]+1,KC[i],8+i,on=["FLAG_IS_CHAMPION","FLAG_SYS_GAME_CLEAR"]+[f"FLAG_BADGE{8+q:02d}_GET" for q,_ in KA[:i]])
KALL=["FLAG_IS_CHAMPION","FLAG_SYS_GAME_CLEAR"]+[f"FLAG_BADGE{q:02d}_GET" for q in range(9,17)]
for i,(nm,r,st) in enumerate(E4): add(f"ke{i+1}",nm+" (rematch)",f"PokemonLeague_{r}Room_hns",6,18 if i==4 else 11,70,16,on=KALL,vars_={"VAR_LEAGUE_STATE":i+1 if i else 0})
HON=KALL+["FLAG_IS_KANTO_CHAMPION","FLAG_HOENN_METEORITE_DELIVERED","FLAG_HOENN_WINONA_BACK"]
HC=[70,71,72,73,74,75,77,78]
for i,(nm,m,x,y) in enumerate([("ROXANNE","RustboroCity_Gym",5,2),("BRAWLY","DewfordTown_Gym",3,3),("WATTSON","MauvilleCity_Gym",4,2),("FLANNERY","LavaridgeTown_Gym_1F",13,9),("NORMAN","PetalburgCity_Gym",4,2),("WINONA","FortreeCity_Gym",15,2),("TATE & LIZA","MossdeepCity_Gym",23,7),("JUAN","SootopolisCity_Gym_1F",8,2)]):
    add(f"h{i+1}",nm,m,x,y+1,HC[i],17+i,on=HON+[f"FLAG_HOENN_STAMP_GYM_{q}" for q in range(1,i+1)],vars_={"VAR_NEW_MAUVILLE_STATE":2})
H8=HON+[f"FLAG_HOENN_STAMP_GYM_{q}" for q in range(1,9)]
for i,(nm,r) in enumerate([("SIDNEY","Sidneys"),("PHOEBE","Phoebes"),("GLACIA","Glacias"),("DRAKE","Drakes"),("WALLACE","Champions")]):
    add(f"he{i+1}",nm,f"EverGrandeCity_{r}Room",6,12 if i==4 else 13,84,25,on=H8,vars_={"VAR_HOENN_E4_STATE":i})
W=H8+["FLAG_HOENN_STAMP_WALLACE"]
def tag(id,name,lv,b,on,script,n,**k): add(id,name,"Route29_hns",20,8,lv,b,on=on,script=script,n=n,**k)
tag("t1","ARIANA + GRUNT (with LANCE)",38,6,[],"RocketHideout_B2F_EventScript_DoLanceMultiBattle",3)
K3=["FLAG_IS_CHAMPION","FLAG_SYS_GAME_CLEAR","FLAG_BADGE11_GET","FLAG_BADGE12_GET","FLAG_BADGE10_GET"]
tag("t1b","ARIANA + GRUNT at 4 badges (with LANCE)",31,4,[],"RocketHideout_B2F_EventScript_DoLanceMultiBattle",3)
tag("t2","EEVEE brothers (with TOMMY)",64,11,K3,"HoennSeek_EventScript_EeveeRoute7Battle",3)
tag("t3","DREW + ELLE (with ROBIN)",64,11,K3,"HoennSeek_EventScript_RobinTrainBattle",3)
tag("t4","REID + TESSA (with MAY)",70,17,H8[:12],"HoennSeek_EventScript_TagMayBattle",3)
tag("t5","KOJI + MIKA (with BRENDAN)",70,17,H8[:12],"HoennSeek_EventScript_TagBrendanBattle",3)
tag("t6","ROCKET ambush (with GREEN)",70,17,H8[:12],"HoennSeek_EventScript_GreenTagBattle",3)
tag("t7","JENNY's gauntlet: grunt pair",70,16,KALL,"+gauntlet1",6)
tag("t8","JENNY's gauntlet: PROTON + PETREL",70,16,KALL,"+gauntlet3",6)
add("t12","JENNY's whole gauntlet (23 POKéMON, healed between fights)","ViridianCity_hns",44,17,70,16,on=KALL,vars_={"VAR_HOENN_JENNY_KANTO":17},script="HoennSeek_EventScript_Gauntlet",chain=4)
tag("t13","JENNY's gauntlet: the single GRUNT",70,16,KALL,"+gauntlet2",6)
tag("t14","JENNY's gauntlet: ARCHER",70,16,KALL,"+gauntlet4",6)
tag("t9","VOLKNER + FLINT",85,26,W,"HoennSeek_EventScript_VisitorBattleDuo",6)
JC=["FLAG_IS_CHAMPION","FLAG_SYS_GAME_CLEAR"]
for q,(who,lv,b,on) in enumerate([(w,60,8,JC) for w in ("Maylene","Wake","Fantina","Candice","Aaron")]+[(w,70,16,KALL+["FLAG_IS_KANTO_CHAMPION"]) for w in ("Roark","Gardenia","Lucian")]+[(w,85,26,W) for w in ("Byron","Bertha","Flint","Volkner")]+[("Cynthia",90,26,W)]):
    tag(f"v{q+1}",who.upper(),lv,b,on,f"HoennSeek_EventScript_VisitorBattle{who}",6)
tag("t10","MAXIE + ARCHIE",85,26,W,"HoennSeek_EventScript_SummitBattle",6)
tag("t11","BRENDAN + MAY",84,26,W,"HoennSeek_EventScript_RivalsBattle",6)
add("red","RED","MtSilver_SummitDay_hns",10,7,90,26,on=W+["FLAG_HOENN_BEAT_BM"],off=["FLAG_HIDE_MTSILVER_RED"])
# the friends: on arrival in Hoenn, after WALLACE, after RED, and HARD (all Lv 100)
RED=W+["FLAG_HOENN_BEAT_BM","TRAINER_FLAGS_START+TRAINER_RED_HNS","TRAINER_FLAGS_START+TRAINER_RED_POSTOBC_HNS"]
for q,(when,lv,b,on,hard) in enumerate([("on arrival",70,17,HON,0),("after WALLACE",85,26,W,0),("after RED",90,26,RED,0),("HARD",100,26,RED,1)]):
    for w,who in enumerate(("BRIDGETTE","AIDAN","BROCK")):
        tag(f"f{q*3+w+1}",f"{who} ({when})",lv,b,on,f"+friend{w}{hard}",6)
FD={f["id"]:f for f in F}
TN=["CYNDAQUIL","TOTODILE","CHIKORITA"]
def sp(n): return "SPECIES_"+re.sub(r"\W","_",n.upper())
def script_bytes(f):
    if f["script"].startswith("+gauntlet"):
        who={"1":("TRAINER_GRUNT_UNUSED","TRAINER_CINDY_2"),"2":("TRAINER_GINA_AND_MIA_2",),"3":("TRAINER_AMY_AND_LIV_3","TRAINER_BRENDAN_PLACEHOLDER"),"4":("TRAINER_LEAF",)}[f["script"][-1]]
        return b"\x05"+struct.pack("<I",find_battle(*ev(*who)))
    if f["script"].startswith("+friend"): # VAR_0x8004 = the friend, VAR_0x8005 = HARD, then past the question
        return struct.pack("<BHHBHH",0x16,0x8004,int(f["script"][-2]),0x16,0x8005,int(f["script"][-1]))+b"\x05"+struct.pack("<I",s("HoennSeek_EventScript_FriendBattle"))
    # a tag battle's label comes after the choose-three screen: save the party and pick the first three as that screen does
    pre=b"\x23"+struct.pack("<I",s("SavePlayerParty")|1) if f["n"]==3 else b""
    return pre+b"\x05"+struct.pack("<I",s(f["script"]))
def find_battle(a,b=0):
    # the trainerbattle command in the ROM with these opponents (b=0: a single): op 5C, flags, localA, A(2) ... B at +18
    rom=open("tt.gba","rb").read(); i=-1
    while 1:
        i=rom.find(b"\x5c",i+1)
        if i<0: raise SystemExit("no battle")
        if struct.unpack_from("<H",rom,i+3)[0]==a and struct.unpack_from("<H",rom,i+18)[0]==b: return 0x8000000+i
def state(id,t): return f"cb/{id}_{t}.ss"
def prep(id,t):
    f=FD[id]; d=f"cb/{id}_{t}"
    names=f["on"]+f["off"]+list(f["vars"])+["FLAG_IS_CHAMPION","FLAG_IS_KANTO_CHAMPION","FLAG_HAS_MATCH_CALL"]
    v=dict(zip(names,ev(*names)))
    b1=ev("FLAG_BADGE01_GET")[0]; nb=min(8,f["b"])
    on=[v[x] for x in f["on"]]+[b1+i for i in range(nb)]+[2406,0x22,ev("FLAG_SYS_POKEMON_GET")[0]]
    off=[v[x] for x in f["off"]]+[b1+i for i in range(nb,8)]+[v["FLAG_HAS_MATCH_CALL"]]
    for i in range(8): (on if i<nb else off).append(DEF[i])
    E.poke("tt_base.ss",d+"_p.ss",flags_on=on,flags_off=off,vars_={v[k]:x for k,x in f["vars"].items()})
    tm=teams.build(t,f["lv"],f["b"])[:]
    blob=b""
    allv=ev(*sum([[sp(a),"ITEM_"+i]+["MOVE_"+m for m in (mv+["NONE"]*4)[:4]] for a,l,i,mv in tm],[]))
    for k,(a,l,i,mv) in enumerate(tm):
        x=allv[k*6:k*6+6]; e=min(85,l)
        blob+=struct.pack("<HH4B6B4H2x",x[0],x[1],l,15,0,0,*[e]*6,*x[2:6])
    blob=blob.ljust(24*6,b"\0")
    m=s("gTestMons"); c=[f"loadstate {d}_p.ss"]
    c+=[f"w8 {m+i:x} {b}" for i,b in enumerate(blob)]
    if f["script"]:
        sb=script_bytes(f).ljust(16,b"\0"); c+=[f"w8 {s('gTestScript')+i:x} {b}" for i,b in enumerate(sb)]
    c+=dbg(7)
    g,n=map_of(f["map"]); c+=_w(g,n,f["x"],f["y"],None,420)
    if f["script"]: c+=[ "press B 4","wait 20"]
    elif "Room" in f["map"]: c+=["wait 200"]+["press UP 16","wait 6"]*10+["wait 60"]
    else: c+=["press UP 3","wait 20"]
    c+=[f"shot {d}_pre.png",f"savestate {d}_t.ss"]; run(c)
    p=fp.party(d+"_t.ss"); w=E.where(d+"_t.ss")
    print(id,t,"party",[a[0] for a in p],"at",w,flush=True)
def dbg(n): return ["press B 4","wait 20","press R+START 6","wait 60"]+["press DOWN 2","wait 6"]*5+["press A 4","wait 30"]+["press DOWN 2","wait 6"]*(n-1)+["press A 4","wait 60"]
DEF=[]
OPT=E._sb2("tt_base.ss")+0x14
def txt(hexs): return decode(bytes.fromhex(hexs))
def trial(id,t,k,skill,shots=False):
    f=FD[id]; d=f"cb/{id}_{t}"; rnd=random.Random(f"{id}{t}{k}{skill}")
    m=s("gMain")+0x439; bt,bo,bm=s("gDisplayedStringBattle"),s("gBattleOutcome"),s("gBattleMons")
    c=[f"loadstate {d}_t.ss",f"w8 {s('gTestSkill'):x} {skill}",f"w8 {bo:x} 0"]
    # tag battles: a different three of the six every trial
    pick=random.Random(id+t).sample(list(itertools.combinations(range(1,7),3)),20)[k%20] if f["n"]==3 else None
    if pick: c+=[f"w8 {s('gSelectedOrderFromParty')+i:x} {pick[i] if i<3 else 0}" for i in range(4)]
    if f["script"]: c+=dbg(8)
    c+=[f"tobattle {m:x} 6000","wait 5"]+[f"w32 {s('gRngValue')+4*i:x} {rnd.getrandbits(32)}" for i in range(4)]
    c+=[f"r8 {s('gEnemyPartyCount'):x}" if 'gEnemyPartyCount' in E.syms else f"r8 {m:x}"]
    if shots: c+=[f"wait 330",f"shot {d}_s1.png",f"battle {bt:x} {bo:x} 1500 {bm:x}",f"shot {d}_s2.png"]
    if not shots: c+=[f"w16 {OPT:x} {2|0x200|0x400|0x2000}"]
    c+=[f"battle {bt:x} {bo:x} 200000 {bm:x}"]
    # a gauntlet: talk on to the next battle, while the last one was won
    for j in range(1,f["chain"]): c+=["press A 4","wait 60"]*12+[f"tobattle {m:x} 6000","wait 120",f"r8 {bo:x}",f"battle {bt:x} {bo:x} 60000 {bm:x}"]
    pp,ep=s("gPlayerParty"),s("gEnemyParty")
    c+=[f"r16 {q+100*i+o:x}" for q in(pp,ep) for i in range(6) for o in (86,88)]+[f"r8 {ep+100*i+84:x}" for i in range(6)]+[f"r16 {s('gBattleTurnCounter'):x}"]
    if shots: c+=sum([["press A 4","wait 80",f"shot {d}_z{i:02d}.png"] for i in range(14)],[])+[f"savestate {d}_done.ss"]
    o=run(c)
    b=int([l for l in o if l.startswith(f"{m:08x}")][0].split(": ")[1],16)
    ends=[l for l in o if l.startswith("END")]
    vals=[int(l.split(": ")[1],16) for l in o[max(i for i,l in enumerate(o) if l.startswith("END"))+1:] if re.match(r"[0-9a-f]{8}: ",l)]
    T=[(l.split()[1],(txt(l.split()[2]) if l.split()[2]!='|' else ''),l.split("|")[1].strip()) for l in o if l.startswith("T ") and len(l.split())>3]
    hp=vals[:24]; P=[(hp[2*i],hp[2*i+1]) for i in range(6) if hp[2*i+1]]; O=[(hp[12+2*i],hp[13+2*i]) for i in range(6) if hp[13+2*i]]
    r=dict(pick=pick,id=id,team=t,k=k,skill=skill,battle=b,out=int(ends[-1].split()[2]) if ends else -1,won=[int(x.split()[2]) for x in ends],frames=sum(int(x.split()[1]) for x in ends),left=sum(a>0 for a,_ in P),n=len(P),foe=sum(a>0 for a,_ in O),fn=len(O),foelv=[x for x in vals[24:30] if x],turns=vals[30],log=T)
    return r
if __name__=="__main__":
    os.makedirs("cb",exist_ok=True)
    DEF[:]=[0x227+i for i in range(8)]
    if sys.argv[1]=="list":
        for f in F: print(f["id"],f["name"],"at level",f["lv"])
        sys.exit()
    ids=[a for a in sys.argv[2:] if a in FD] or list(FD)
    if sys.argv[1]=="prep":
        for i in ids:
            for t in TN: prep(i,t)
    else:
        lo,hi,sk=map(int,sys.argv[2:5])
        for i in ids:
            done=set() if not os.path.exists(f"cb/res_{i}.jsonl") else {(r["team"],r["k"],r["skill"]) for r in map(json.loads,open(f"cb/res_{i}.jsonl"))}
            for t in TN:
                for k in range(lo,hi):
                    if (t,k,sk) in done: continue
                    try: r=trial(i,t,k,sk,shots=(k==0))
                    except Exception as e: print("ERR",i,t,k,repr(e)[:200],flush=True); continue
                    open(f"cb/res_{i}.jsonl","a").write(json.dumps(r)+"\n")
                    print(i,FD[i]["name"],t,k,"sk",sk,{1:"WON",2:"LOST",3:"DREW"}.get(r["out"],r["out"]),f"left {r['left']}/{r['n']} foe {r['foe']}/{r['fn']} foelv {r['foelv']} turns {r['turns']} fr {r['frames']}",flush=True)
