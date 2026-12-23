"""Reasonable teams per stage of the game, checked against the build's own data.
A line = [(form, min level, min badges)]; the last one that fits is used. MOVES = what
the player would like, best first; each must be a level-up move by now (own or
pre-evolution learnset), or a TM/HM found by this many badges."""
import json,os,re
R=os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)),"../../../.."))+"/"
L={}
for m in re.finditer(r"s(\w+?)LevelUpLearnset\[\] = \{(.*?)\};",open(R+"src/data/pokemon/level_up_learnsets/gen_7.h").read(),re.S):
    L[m[1].lower()]=[(int(a),b) for a,b in re.findall(r"LEVEL_UP_MOVE\(\s*(\d+), MOVE_(\w+)\)",m[2])]
AL=json.load(open(R+"src/data/pokemon/all_learnables.json"))
# TM/HM -> Johto badges when first in reach (9+ = Kanto, by total badges; 17 = Hoenn)
TM=dict(ROOST=1,ROCK_TOMB=1,BULLET_SEED=1,REST=1,U_TURN=2,CUT=2,RETURN=2,SEED_BOMB=2,ZEN_HEADBUTT=2,PAYBACK=2,FIRE_BLAST=5,THUNDER=5,BLIZZARD=5,FOCUS_BLAST=7,
 FLAMETHROWER=5,ICE_BEAM=5,THUNDERBOLT=5,DIG=3,SURF=3,ROCK_SMASH=3,SHADOW_BALL=4,STRENGTH=4,CHARGE_BEAM=4,DRAIN_PUNCH=4,CALM_MIND=7,FLY=4,FOCUS_PUNCH=5,IRON_TAIL=6,
 SLUDGE_BOMB=6,AERIAL_ACE=6,SHADOW_CLAW=6,AVALANCHE=7,WATERFALL=7,DRAGON_PULSE=8,DRAGON_CLAW=8,EARTHQUAKE=8,DARK_PULSE=8,X_SCISSOR=9,
 ROCK_SLIDE=10,STONE_EDGE=12,ENERGY_BALL=12,GIGA_DRAIN=12,PSYCHIC=9,FLASH_CANNON=10,BRICK_BREAK=11,POISON_JAB=13,IRON_HEAD=10,KNOCK_OFF=10,HEAT_WAVE=10,WILL_O_WISP=12,THUNDER_WAVE=12,EARTH_POWER=18,SUPERPOWER=18)
S={ # line: (forms, wanted moves, item)
"Cyndaquil":([("Cyndaquil",1,0),("Quilava",14,0),("Typhlosion",36,0)],"FLAMETHROWER LAVA_PLUME FLAME_WHEEL EMBER EARTHQUAKE FOCUS_BLAST SHADOW_CLAW SWIFT QUICK_ATTACK TACKLE SMOKESCREEN","CHARCOAL"),
"Totodile":([("Totodile",1,0),("Croconaw",18,0),("Feraligatr",30,0)],"WATERFALL SURF WATER_GUN ICE_FANG CRUNCH EARTHQUAKE BITE SLASH SCRATCH RAGE","MYSTIC_WATER"),
"Chikorita":([("Chikorita",1,0),("Bayleef",16,0),("Meganium",32,0)],"ENERGY_BALL GIGA_DRAIN SEED_BOMB PETAL_DANCE MAGICAL_LEAF RAZOR_LEAF EARTHQUAKE BODY_SLAM RETURN SYNTHESIS TACKLE POISON_POWDER REFLECT","MIRACLE_SEED"),
"Mareep":([("Mareep",1,0),("Flaaffy",15,0),("Ampharos",30,0)],"THUNDERBOLT DISCHARGE THUNDER_SHOCK POWER_GEM FOCUS_BLAST DRAGON_PULSE THUNDER_WAVE CONFUSE_RAY RETURN TACKLE COTTON_SPORE GROWL","MAGNET"),
"Geodude":([("Geodude",1,0),("Graveler",25,0),("Golem",31,4)],"EARTHQUAKE BULLDOZE DIG MAGNITUDE ROCK_SLIDE STONE_EDGE ROCK_BLAST ROCK_THROW ROCK_TOMB BRICK_BREAK RETURN TACKLE DEFENSE_CURL ROLLOUT","HARD_STONE"),
"Gastly":([("Gastly",1,0),("Haunter",25,0),("Gengar",26,4)],"SHADOW_BALL SLUDGE_BOMB THUNDERBOLT FOCUS_BLAST HYPNOSIS NIGHT_SHADE SUCKER_PUNCH PAYBACK LICK CONFUSE_RAY CURSE SPITE","SPELL_TAG"),
"Hoothoot":([("Hoothoot",1,0),("Noctowl",20,0)],"AIR_SLASH FLY WING_ATTACK PECK HYPNOSIS CONFUSION TACKLE FORESIGHT","SITRUS_BERRY"),
"Bellsprout":([("Bellsprout",1,0),("Weepinbell",21,0),("Victreebel",22,4)],"LEAF_BLADE RAZOR_LEAF VINE_WHIP SLUDGE_BOMB ACID SLEEP_POWDER GROWTH WRAP POISON_POWDER","MIRACLE_SEED"),
"Zubat":([("Zubat",1,0),("Golbat",22,0),("Crobat",23,3)],"FLY AIR_SLASH WING_ATTACK LEECH_LIFE POISON_FANG BITE U_TURN CONFUSE_RAY ABSORB SUPERSONIC ASTONISH","SHARP_BEAK"),
"Wooper":([("Wooper",1,0),("Quagsire",20,0)],"EARTHQUAKE MUD_BOMB MUD_SHOT SURF WATER_GUN SLAM TAIL_WHIP YAWN AMNESIA","SOFT_SAND"),
"Pidgey":([("Pidgey",1,0),("Pidgeotto",18,0),("Pidgeot",36,0)],"FLY WING_ATTACK GUST RETURN QUICK_ATTACK TACKLE SAND_ATTACK TWISTER ROOST","SHARP_BEAK"),
"Abra":([("Kadabra",16,2),("Alakazam",25,4)],"PSYCHIC PSYBEAM CONFUSION SHADOW_BALL ENERGY_BALL FOCUS_BLAST DISABLE RECOVER REFLECT","TWISTED_SPOON"),
"Growlithe":([("Growlithe",1,2),("Arcanine",34,5)],"FLAMETHROWER FLAME_WHEEL EMBER CRUNCH EXTREME_SPEED PLAY_ROUGH BITE RETURN DIG LEER","CHARCOAL"),
"Houndour":([("Houndour",1,3),("Houndoom",24,3)],"FLAMETHROWER FIRE_FANG EMBER CRUNCH DARK_PULSE BITE SHADOW_BALL SLUDGE_BOMB SMOG RETURN HOWL","BLACK_GLASSES"),
"Magikarp":([("Gyarados",20,3)],"WATERFALL SURF ICE_FANG CRUNCH EARTHQUAKE BITE DRAGON_RAGE DRAGON_DANCE STRENGTH RETURN TWISTER LEER","MYSTIC_WATER"),
"Heracross":([("Heracross",1,3)],"CLOSE_COMBAT BRICK_BREAK MEGAHORN AERIAL_ACE ROCK_SMASH EARTHQUAKE STONE_EDGE FURY_ATTACK FEINT HORN_ATTACK NIGHT_SLASH","BLACK_BELT"),
"Scyther":([("Scyther",1,3),("Scizor",25,6)],"X_SCISSOR BULLET_PUNCH IRON_HEAD FURY_CUTTER WING_ATTACK SLASH NIGHT_SLASH METAL_CLAW BRICK_BREAK SWORDS_DANCE U_TURN PURSUIT QUICK_ATTACK","SILVER_POWDER"),
"Lapras":([("Lapras",1,4)],"SURF ICE_BEAM THUNDERBOLT PSYCHIC BODY_SLAM ICE_SHARD WATER_PULSE CONFUSE_RAY SING","NEVER_MELT_ICE"),
"Togepi":([("Togepi",1,1),("Togetic",16,1),("Togekiss",30,7)],"AIR_SLASH MOONBLAST ANCIENT_POWER DRAINING_KISS FAIRY_WIND FLY FLAMETHROWER AURA_SPHERE METRONOME FOLLOW_ME CHARM RETURN YAWN","SITRUS_BERRY"),
"Machop":([("Machop",1,1),("Machoke",28,0),("Machamp",29,4)],"CROSS_CHOP DYNAMIC_PUNCH SUBMISSION BRICK_BREAK VITAL_THROW REVENGE LOW_SWEEP KARATE_CHOP STONE_EDGE ROCK_TOMB KNOCK_OFF EARTHQUAKE DIG RETURN LOW_KICK","BLACK_BELT"),
"Magnemite":([("Magnemite",1,4),("Magneton",30,4),("Magnezone",31,9)],"THUNDERBOLT DISCHARGE SPARK THUNDER_SHOCK FLASH_CANNON MIRROR_SHOT MAGNET_BOMB THUNDER_WAVE TRI_ATTACK SONIC_BOOM","MAGNET"),
"Swinub":([("Piloswine",33,7),("Mamoswine",34,8)],"EARTHQUAKE ICE_FANG AVALANCHE ICE_SHARD STONE_EDGE ROCK_SLIDE TAKE_DOWN MUD_BOMB","SOFT_SAND"),
"Dratini":([("Dragonite",55,8)],"DRAGON_CLAW OUTRAGE FLY EARTHQUAKE THUNDER_PUNCH EXTREME_SPEED ICE_BEAM DRAGON_RUSH","DRAGON_FANG"),
"Larvitar":([("Tyranitar",55,8)],"CRUNCH STONE_EDGE ROCK_SLIDE EARTHQUAKE FIRE_FANG ICE_FANG","SITRUS_BERRY"),
}
TEAMS={ # slots: [(min badges, line)], the last that fits
"CYNDAQUIL":[[(0,"Cyndaquil")],[(0,"Mareep")],[(0,"Geodude"),(8,"Swinub")],[(0,"Gastly")],[(0,"Hoothoot"),(3,"Magikarp")],[(0,"Bellsprout"),(3,"Heracross")]],
"TOTODILE":[[(0,"Totodile")],[(0,"Gastly"),(2,"Abra")],[(0,"Mareep"),(4,"Magnemite")],[(0,"Geodude"),(2,"Growlithe")],[(0,"Bellsprout")],[(0,"Zubat"),(8,"Dratini")]],
"CHIKORITA":[[(0,"Chikorita")],[(0,"Geodude"),(3,"Houndour")],[(0,"Wooper"),(4,"Lapras")],[(0,"Mareep"),(3,"Scyther")],[(0,"Hoothoot"),(1,"Togepi")],[(0,"Gastly"),(1,"Machop"),(8,"Larvitar")]],
}
STATUS=set("SMOKESCREEN GROWL TAIL_WHIP LEER POISON_POWDER REFLECT SYNTHESIS COTTON_SPORE THUNDER_WAVE CONFUSE_RAY HYPNOSIS DEFENSE_CURL CURSE SPITE FORESIGHT SLEEP_POWDER GROWTH SUPERSONIC YAWN AMNESIA SAND_ATTACK ROOST DISABLE RECOVER HOWL DRAGON_DANCE SWORDS_DANCE FOLLOW_ME CHARM METRONOME SING".split())
FAM=[set(x.split()) for x in ["FLAMETHROWER LAVA_PLUME FLAME_WHEEL EMBER FIRE_FANG","WATERFALL SURF WATER_GUN WATER_PULSE","ENERGY_BALL GIGA_DRAIN SEED_BOMB PETAL_DANCE MAGICAL_LEAF RAZOR_LEAF VINE_WHIP LEAF_BLADE","THUNDERBOLT DISCHARGE THUNDER_SHOCK SPARK","EARTHQUAKE BULLDOZE DIG MAGNITUDE MUD_BOMB MUD_SHOT","ROCK_SLIDE STONE_EDGE ROCK_BLAST ROCK_THROW ROCK_TOMB ROLLOUT","AIR_SLASH FLY WING_ATTACK PECK GUST AERIAL_ACE","PSYCHIC PSYBEAM CONFUSION","CRUNCH BITE DARK_PULSE","CLOSE_COMBAT BRICK_BREAK ROCK_SMASH CROSS_CHOP DYNAMIC_PUNCH SUBMISSION VITAL_THROW REVENGE LOW_SWEEP KARATE_CHOP LOW_KICK","MOONBLAST DRAINING_KISS FAIRY_WIND","SLUDGE_BOMB ACID","ICE_FANG AVALANCHE ICE_BEAM","SHADOW_BALL NIGHT_SHADE LICK","RETURN BODY_SLAM TACKLE SLASH SCRATCH QUICK_ATTACK STRENGTH TAKE_DOWN SWIFT","FLASH_CANNON MIRROR_SHOT MAGNET_BOMB","DRAGON_CLAW OUTRAGE DRAGON_RUSH DRAGON_PULSE DRAGON_RAGE TWISTER","X_SCISSOR FURY_CUTTER U_TURN LEECH_LIFE MEGAHORN","IRON_HEAD METAL_CLAW","FALSE_SWIPE SLASH PURSUIT","HORN_ATTACK FURY_ATTACK FEINT"]]
def key(n): return n.lower().replace("_","")
def build(team,level,badges):
    out=[]
    for slot in TEAMS[team]:
        ln=[l for b,l in slot if b<=badges][-1]; forms,want,item=S[ln]
        ok=[f for f in forms if f[1]<=level and f[2]<=badges] or [forms[0]]
        form=ok[-1][0]; fam=[f[0] for f in forms[:forms.index(ok[-1])+1]]
        pre={"Kadabra":["Abra"],"Gyarados":["Magikarp"],"Piloswine":["Swinub"],"Dragonite":["Dratini","Dragonair"],"Tyranitar":["Larvitar","Pupitar"]}.get(fam[0],[])
        fam=pre+fam; lv=set()
        for f in fam: lv|={m for l,m in L[key(f)] if l<=level}
        al=set(AL[form.upper()]) if form.upper() in AL else set()
        legal=lambda m: m in lv or (TM.get(m,99)<=badges and "MOVE_"+m in al)
        mv=[]
        for m in want.split():
            if len(mv)==4: break
            if legal(m) and not any(m in F and any(x in F for x in mv) for F in FAM) and not(m in STATUS and sum(x in STATUS for x in mv)>=1): mv.append(m)
        for m in want.split():
            if len(mv)<4 and legal(m) and m not in mv: mv.append(m)
        out.append((form,level,item if badges>=2 else ("ORAN_BERRY" if item!="CHARCOAL" else "ORAN_BERRY"),mv))
    return out
if __name__=="__main__":
    for lvl,b in((11,0),(16,1),(21,2),(25,3),(31,4),(36,5),(38,6),(45,7),(56,8),(60,8),(66,12),(70,17)):
        for t in TEAMS:
            print(lvl,b,t); [print("    ",f,i,"/".join(m)) for f,l,i,m in build(t,lvl,b)]
