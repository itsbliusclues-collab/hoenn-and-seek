"""show.py ID TEAM TRIAL SKILL: the battle turn by turn, with each battler as species:HP:max HP."""
import json,sys
for l in open(f"cb/res_{sys.argv[1]}.jsonl"):
    r=json.loads(l)
    if r["team"]==sys.argv[2] and r["k"]==int(sys.argv[3]) and r["skill"]==int(sys.argv[4]):
        for t in r["log"]:
            if t[1].strip(): print(t[0],t[1].replace("\n"," / "),"|",t[2])
        break
