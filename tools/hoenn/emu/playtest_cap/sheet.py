"""sheet.py OUT TEAM SUFFIXES IDS…: one labelled row per fight."""
import sys
from PIL import Image,ImageDraw
out,t,suf=sys.argv[1:4]; ids=sys.argv[4:]; suf=suf.split(",")
W=Image.new("RGB",(244*len(suf),174*len(ids)),"#222"); d=ImageDraw.Draw(W)
for r,i in enumerate(ids):
    for c,x in enumerate(suf):
        d.text((c*244+3,r*174+1),f"{i} {x}",fill="white")
        try: W.paste(Image.open(f"cb/{i}_{t}_{x}.png").convert("RGB").resize((240,160)),(c*244+2,r*174+12))
        except Exception as e: d.text((c*244+3,r*174+50),"missing",fill="red")
W.save(out)
