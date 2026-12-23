"""summary.py: wins per fight, skill level and team, from cb/res_*.jsonl. "odd" = no win or loss (stuck, draw)."""
import json,glob,os,re,sys
R={}
for f in glob.glob("cb/res_*.jsonl"):
    for l in open(f):
        r=json.loads(l); R[(r["id"],r["skill"],r["team"],r["k"])]=r
ids=sorted({k[0] for k in R},key=lambda i:(["j","je","k","ke","h","he","t","v","red","f"].index(re.match(r"[a-z]+",i)[0]),int(re.sub(r"\D","",i) or 0),i))
for i in ids:
    o=[]
    for sk in (2,1):
        c=[]
        for t in ("CYNDAQUIL","TOTODILE","CHIKORITA"):
            x=[r for k,r in R.items() if k[:3]==(i,sk,t)]
            c.append(f"{sum(r['out']==1 for r in x)}/{len(x)}")
        x=[r for k,r in R.items() if k[0]==i and k[1]==sk]
        w=[r for r in x if r["out"]==1]
        o.append(f"sk{sk} {' '.join(c):18s} = {100*len(w)//max(1,len(x)):3d}% left {sum(r['left'] for r in w)/max(1,len(w)):.1f} odd {sum(r['out'] not in(1,2) for r in x)}")
    print(f"{i:4s}",max((r["foelv"] for k,r in R.items() if k[0]==i),key=len)," | ".join(o))
