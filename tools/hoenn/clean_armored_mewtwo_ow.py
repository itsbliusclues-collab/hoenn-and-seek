#!/usr/bin/env python3
"""Clean up othienka's armored MEWTWO overworld sheet (Hoenn & Seek 2.3 K5).

The sheet came from a JPEG preview, so its colours were speckled: lavender
greys bleeding into the grey armor, lone purple and black dots, a 15-colour
palette where several colours were the same grey twice.  This keeps his
drawing and frame sizes and only removes that noise:

  * the palette is folded into clean ramps: an outline, five armor greys,
    three purples and the eye blue (the lavender greys join the grey nearest
    in brightness);
  * a pixel that matches none of its four neighbours takes the colour most of
    them share (twice); dark lines and outlines are kept unless a dark pixel
    has no dark neighbour at all; a purple pixel with no purple neighbour is
    armor;
  * a dark grey on the sprite's edge becomes the outline, and lone opaque
    pixels outside the body go;
  * frame 4 gets the blue eye frame 5 has (same visor, one up and left).

    python3 tools/hoenn/clean_armored_mewtwo_ow.py            # writes the game files
    python3 tools/hoenn/clean_armored_mewtwo_ow.py SRC OUT.png  # any sheet

The source is the sheet as othienka's set was first imported (commit
55c176354), read from git.
"""
import io, os, subprocess
import sys
ROOT=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DIR=os.path.join(ROOT,'graphics/pokemon/mewtwo/armored')
GAME=len(sys.argv)<3
if GAME:
    SRC=io.BytesIO(subprocess.check_output(['git','-C',ROOT,'show','55c176354:graphics/pokemon/mewtwo/armored/overworld.png']))
    OUT=os.path.join(DIR,'overworld.png')
else:
    SRC,OUT=sys.argv[1],sys.argv[2]
from PIL import Image
from collections import Counter
src=Image.open(SRC); W,H=src.size; px=src.load()
# frame 4 is missing the eye frame 5 has (same visor, head one up and left)
px[4*32+12,14]=11
# old index -> class: 0 transparent, 'o' outline, grey levels g0..g4, purple p0..p2, 'e' eye
OLD={0:'T',1:'o',2:'o',3:'g0',5:'g0',6:'g1',9:'g2',10:'g2',13:'g3',14:'g3',15:'g4',
     4:'p0',7:'p0',8:'p1',12:'p2',11:'e'}
g=[[OLD[px[x,y]] for x in range(W)] for y in range(H)]
def nb4(x,y):
    for dx,dy in((1,0),(-1,0),(0,1),(0,-1)):
        X,Y=x+dx,y+dy
        if 0<=X<W and 0<=Y<H and X//32==x//32: yield g[Y][X]
        else: yield 'T'
def nb8(x,y):
    for dx in(-1,0,1):
        for dy in(-1,0,1):
            if dx or dy:
                X,Y=x+dx,y+dy
                yield g[Y][X] if 0<=X<W and 0<=Y<H and X//32==x//32 else 'T'
def fam(c): return c[0]
for it in range(2):
    new=[r[:] for r in g]
    for y in range(H):
        for x in range(W):
            c=g[y][x]
            if c in('T','e'): continue
            n4=list(nb4(x,y)); n8=list(nb8(x,y))
            if c=='o':
                # interior outline dots (no transparent within 8) are noise
                if 'T' not in n8 and not any(v in('o','g0') for v in n8):
                    m=Counter(v for v in n4 if v not in('o','T','e')).most_common(1)
                    if m: new[y][x]=m[0][0]
                continue
            if c[0]=='p':
                # lone purple speck inside armor -> grey
                if sum(1 for v in n8 if v[0]=='p')==0:
                    m=Counter(v for v in n4 if v[0]=='g').most_common(1)
                    if m: new[y][x]=m[0][0]
                    continue
            if c in n4: continue
            if c=='g0' and any(v in('o','g0') for v in n8): continue
            inner=[v for v in n4 if v not in('T','o','e')]
            m=Counter(inner).most_common()
            if m and m[0][1]>=2 and fam(m[0][0])==fam(c):
                new[y][x]=m[0][0]
            elif m and m[0][1]>=3:
                new[y][x]=m[0][0]
    g=new
# outline: opaque pixel touching transparent (4-nbr) that is a dark grey -> outline
for y in range(H):
    for x in range(W):
        if g[y][x]=='g0' and 'T' in nb4(x,y): g[y][x]='o'
# remove isolated opaque pixels
for y in range(H):
    for x in range(W):
        if g[y][x]!='T' and all(v=='T' for v in nb8(x,y)): g[y][x]='T'
NEW={'T':0,'o':1,'g0':2,'g1':3,'g2':4,'g3':5,'g4':6,'p0':7,'p1':8,'p2':9,'e':10}
PAL=[(152,208,160),(16,16,20),(48,48,58),(92,92,104),(140,138,156),(178,174,198),(222,216,240),
     (98,44,140),(148,66,189),(186,92,238),(63,151,255)]
SHINY=[(152,208,160),(10,14,15),(42,46,54),(70,86,110),(112,130,164),(148,164,192),(178,176,190),
     (63,124,30),(78,151,12),(142,207,75),(149,86,9)]
out=Image.new('P',(W,H)); op=out.load()
for y in range(H):
    for x in range(W): op[x,y]=NEW[g[y][x]]
def pad(p): return [c for t in p+[(0,0,0)]*(16-len(p)) for c in t]
out.putpalette(pad(PAL)); out.save(OUT)
def wpal(fn,p):
    p=p+[(0,0,0)]*(16-len(p))
    open(fn,'w',newline='\r\n').write('JASC-PAL\n0100\n16\n'+''.join(f'{a} {b} {c}\n' for a,b,c in p))
if GAME:
    wpal(os.path.join(DIR,'overworld_normal.pal'),PAL); wpal(os.path.join(DIR,'overworld_shiny.pal'),SHINY)
