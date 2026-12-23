"""lines.py: every distinct battle line across the trials (numbers and mon names kept), to read for odd text."""
import json,glob,re,collections,sys
C=collections.Counter(); ex={}
for f in glob.glob("cb/res_*.jsonl"):
    for l in open(f):
        r=json.loads(l)
        for t in r["log"]:
            x=re.sub(r"\s+"," ",t[1].replace("\\n"," "))
            C[x]+=1; ex.setdefault(x,(r["id"],r["team"],r["k"]))
for x in sorted(C): print(C[x],ex[x][0],"|",x)
