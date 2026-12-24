#!/usr/bin/env python3
"""Give Hoenn's Emerald flags, vars and trainers their own IDs in the HnS build.

    python3 tools/hoenn/gen_hoenn_ids.py

Why: in HnS, the Emerald names used by Hoenn scripts are either #defined to 0
(no-ops), collapsed onto one shared ID (all hidden-item flags), or aliased onto
HnS's own Johto/Kanto slots (e.g. VAR_ROUTE121_STATE == VAR_NEWBARKTOWN_LABSTATE).
Emerald trainer constants index HnS's trainer table (a Johto trainer's team).

This script reads the kept Hoenn maps (data/hoenn/maps.json), resolves every
name with the real compiler (with the remap disabled), and writes:

  include/constants/hoenn_flags.h     #undef/#define for remapped flags
  include/constants/hoenn_vars.h      #undef/#define for remapped vars
  include/constants/hoenn_trainers.h  #undef/#define for Hoenn trainers + counts
  src/data/trainers_hoenn.party       the Emerald teams for those trainers
  data/hoenn/remap_report.json        what was remapped/kept and why

Storage (see include/constants/hoenn_layout.h): flags and vars live in
SaveBlock3 (gSaveBlock3Ptr->hoennFlags / hoennVars), reached through hooks in
GetFlagPointer / GetVarPointer.
"""
import glob
import json
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.dirname(__file__))
from resolve_consts import resolve  # noqa: E402

# Must match include/constants/hoenn_layout.h
HOENN_FLAGS_START = 0x1800
HOENN_FLAGS_COUNT = 0x3C0          # story/item/hidden flags (0x1BC0-0x1BFF: hand-defined, hoenn_custom.h)
HOENN_TRAINER_FLAGS_START = 0x1C00
HOENN_TRAINER_FLAGS_COUNT = 0x400
HOENN_VARS_START = 0x7000
HOENN_VARS_COUNT = 0x70           # 0x7070-0x707F: hand-defined, hoenn_custom.h
HNS_TRAINERS = 653                 # TRAINERS_COUNT_HNS upstream; Hoenn trainers follow
HNS_MAX_TRAINERS = 864

# Flags that are genuinely the same thing in both regions: leave shared.
KEEP_FLAG_PREFIXES = ("FLAG_SYS_", "FLAG_BADGE0", "FLAG_RECEIVED_HM_", "FLAG_HIDE_MAP_NAME_POPUP", "FLAG_DONT_TRANSITION_MUSIC",
                      "FLAG_SAFE_FOLLOWER_MOVEMENT", "FLAG_FINITE_TMS", "FLAG_PENDING_DAYCARE_EGG",
                      "FLAG_ADVENTURE_STARTED", "FLAG_RECEIVED_BIKE")
# System flags HnS dropped (0 there) that Hoenn's braille puzzles need (2.0 part 12: the
# Sealed Chamber and Regi caves). src/braille_puzzles.c reads them too; the remap reaches C
# code because hoenn_flags.h is included at the end of flags.h.
REMAP_ZERO_SYS_FLAGS = {"FLAG_SYS_BRAILLE_DIG", "FLAG_SYS_REGIROCK_PUZZLE_COMPLETED",
                        "FLAG_SYS_REGISTEEL_PUZZLE_COMPLETED", "FLAG_SYS_BRAILLE_REGICE_COMPLETED"}
# Flags that are live in HnS but mean "this region's progress": give Hoenn its own.
FORCE_FLAG_PATTERNS = (r"^FLAG_HIDDEN_ITEM_",)
# Badges are NOT remapped: FLAG_BADGE01_GET etc. are the same names HnS uses for its own badges
# (and code does FLAG_BADGE01_GET + n). Hoenn gyms get stamp flags in their scripts instead (part 9).
SKIP_NAMES = {"TRAINER_BATTLE_CONTINUE_SCRIPT", "TRAINER_NONE"}
SKIP_TRAINER_PREFIXES = ("TRAINER_TYPE_", "TRAINER_PIC_", "TRAINER_CLASS_", "TRAINER_ENCOUNTER_MUSIC_", "TRAINER_BATTLE_")
IGNORE_PREFIXES = ("FLAG_TEMP_", "VAR_TEMP_", "VAR_OBJ_GFX_ID_", "VAR_0x8", "VAR_RESULT", "VAR_FACING",
                   "VAR_SPECIAL", "VAR_LAST_TALKED", "FLAG_HIDDEN_ITEMS_START")



# 2.1-12: see "trainers" in main(): appended in this order, never sorted in.
LATE_TRAINERS = [
    "TRAINER_KAYLEE",   # 2.1-12: EXPLORER BRIDGETTE
    "TRAINER_DUDLEY",   # 2.1-14: SKYDIVER AIDAN
    "TRAINER_TERRY",    # 2.1-14: ATHLETE BROCK
    # 2.3 P11b: JENNY's KANTO cases (data/hoenn/jenny_cases.json, data/scripts/hoenn_jenny.inc)
    "TRAINER_LUCAS_2",              # PROTON on ROUTE 25 (case 2)
    "TRAINER_MIKE_1",               # PETREL behind the GAME CORNER (case 3)
    "TRAINER_GRUNT_UNUSED",         # the gauntlet's grunt pair (with CINDY_2)
    "TRAINER_CINDY_2",
    "TRAINER_GINA_AND_MIA_2",       # the gauntlet's single grunt
    "TRAINER_AMY_AND_LIV_3",        # PROTON at the GYM steps (with BRENDAN_PLACEHOLDER)
    "TRAINER_BRENDAN_PLACEHOLDER",  # PETREL at the GYM steps
    "TRAINER_LEAF",                 # ARCHER, the climax
    # 2.3 stories, Kanto line 1 (src/hoenn_stories.c, data/scripts/hoenn_stories_kanto.inc)
    "TRAINER_ANDRES_2",             # K17: the JOLTEON brother
    "TRAINER_ANDRES_3",             # K17: the FLAREON brother
    "TRAINER_BENJAMIN_2",           # K20: the tired father and his HYPNO
    "TRAINER_BENJAMIN_3",           # K22: the DOJO's BLACK BELTs
    "TRAINER_BERNIE_2",
    "TRAINER_BERNIE_3",             # K22: the GYM's PSYCHICs
    "TRAINER_BROOKE_2",
    # 2.3 stories, Kanto line 4b
    "TRAINER_BROOKE_3",             # K12: GORDON's three SATURDAYS
    "TRAINER_BROOKE_4",
    "TRAINER_CALVIN_2",
    "TRAINER_CALVIN_3",             # K12: GORDON's last battle
    "TRAINER_CALVIN_4",             # K12: his granddaughter NELL
    "TRAINER_ROSE_2",               # K31: the NUGGET BRIDGE five
    "TRAINER_ROSE_3",
    "TRAINER_DUSTY_2",
    "TRAINER_DUSTY_3",
    "TRAINER_LOLA_2",
    # 2.3 stories, Kanto line 4d
    "TRAINER_LOLA_3",               # K11: ROBIN if you're a girl: VIRIDIAN, PEWTER, CERULEAN
    "TRAINER_LOLA_4",
    "TRAINER_ROSE_4",
    "TRAINER_RICKY_2",              # K11: ROBIN if you're a boy: VIRIDIAN, PEWTER, CERULEAN
    "TRAINER_RICKY_3",
    "TRAINER_RICKY_4",
    # ROBIN's training (Dec 12)
    "TRAINER_JESSICA_2",            # K11: DREW, a LEAGUE hopeful on ROUTE 22
    "TRAINER_WINSTON_2",            # K11: ELLE, his training partner
    # 2.3 stories, Kanto line 4f
    "TRAINER_RICKY_5",              # K18: the SAFARI cove's poacher
    # 2.3 stories, Kanto line 4i
    "TRAINER_ABIGAIL_2",            # K6: JANINE's five students
    "TRAINER_ABIGAIL_3",
    "TRAINER_ABIGAIL_4",
    "TRAINER_ABIGAIL_5",
    "TRAINER_CAMERON_2",
    # 2.3 stories, Kanto line 4j
    "TRAINER_CAMERON_3",            # K21: DUKE, the CYCLING ROAD gang's leader
    "TRAINER_DALTON_2",             # K4: the VERMILION dockers' boss
    "TRAINER_DALTON_3",             # K5: the CINNABAR lab's first scientist
    "TRAINER_DALTON_4",             # K5: the second scientist
    "TRAINER_DALTON_5",             # K5: ARIANA, at the lab's gate
    # 2.3 stories, Hoenn line H-1 (src/hoenn_stories_hoenn.c; Hoenn lines take M-Z names)
    "TRAINER_MADELINE_2",           # H25: the twins MIA & PIA (a double)
    # 2.3 stories, Hoenn line H-2
    "TRAINER_NICOLAS_2",            # H31: ROXANNE's show-off student
    # 2.3 stories, Hoenn line H-3
    "TRAINER_NICOLAS_3",            # H36: the SEASHORE HOUSE tasters (DWAYNE)
    "TRAINER_MADELINE_3",           # H36: JOHANNA
    "TRAINER_NICOLAS_4",            # H36: SIMON
    # 2.3 stories, Kanto line 6d (appended after the Hoenn lines: never sorted in)
    "TRAINER_CRISTIN_2",            # K30: REID, at the CERULEAN CAPE (with TESSA, vs you and MAY)
    "TRAINER_CRISTIN_3",            # K30: TESSA
    "TRAINER_DYLAN_2",              # K30: KOJI, at SAFFRON's DOJO (with MIKA, vs you and BRENDAN)
    "TRAINER_DYLAN_3",              # K30: MIKA
    # 2.3 stories, Hoenn line H-6
    "TRAINER_PABLO_2",              # H45: the WINSTRATES' weekly family match (VICTOR)
    "TRAINER_PABLO_3",              # H45: VICTORIA
    "TRAINER_PABLO_4",              # H45: VIVI
    "TRAINER_PABLO_5",              # H45: VICKY
    # 2.3 stories, Hoenn line H-9
    "TRAINER_MIGUEL_2",             # H50: FLANNERY's grandfather, BLAISE
    # 2.3 stories, Hoenn line H-10b
    "TRAINER_MIGUEL_3",             # H57: the WEATHER INSTITUTE's scientist (fixed Lv 30: a show, not a test of you)
    # 2.3 stories, Hoenn line H-11
    "TRAINER_MIGUEL_4",             # H61: LESTER, the LOTTERY forger
    # Errands, Kanto part B
    "TRAINER_CORY_2",               # CERULEAN House 2's night burglar, GUS
    # Errands, Johto part A
    "TRAINER_CORY_3",               # CHERRYGROVE's old hotshot, HOLLIS (story ladder)
    "TRAINER_CORY_4",               # GOLDENROD's coached POKéFAN, PERCY (fixed low levels)
    # GREEN (region content plan part 6)
    "TRAINER_CORY_5",               # GREEN at ROUTE 25's cape (top-90 ladder, like SILVER)
    # GREEN part B: the two ROCKET grunts who ambush her on the cape
    "TRAINER_EDWIN_2",
    "TRAINER_EDWIN_3",
    # The Sinnoh visitors, part S1 (src/hoenn_visitors.c; story ladder)
    "TRAINER_GABRIELLE_2",          # MAYLENE, in CIANWOOD
    "TRAINER_GABRIELLE_3",          # CRASHER WAKE, at the LAKE OF RAGE
    "TRAINER_GABRIELLE_4",          # FANTINA, at ECRUTEAK's DANCE THEATER
    "TRAINER_GABRIELLE_5",          # CANDICE, in MAHOGANY
    "TRAINER_THALIA_2",             # AARON, at the NATIONAL PARK
    "TRAINER_THALIA_3",             # ROARK, at the PEWTER MUSEUM
    "TRAINER_THALIA_4",             # GARDENIA, in CELADON
    "TRAINER_THALIA_5",             # LUCIAN, in SAFFRON
    "TRAINER_KATELYN_2",            # BYRON, in RUSTBORO
    "TRAINER_KATELYN_3",            # BERTHA, in LAVARIDGE
    "TRAINER_KATELYN_4",            # FLINT, in MAUVILLE
    "TRAINER_KATELYN_5",            # VOLKNER, in NEW MAUVILLE
    "TRAINER_LYDIA_2",              # VOLKNER, the tag battle
    "TRAINER_LYDIA_3",              # FLINT, the tag battle
    "TRAINER_LYDIA_4",              # CYNTHIA, at SKY PILLAR
    "TRAINER_ISABEL_2",             # BARRY, ROUTE 38 (JOHTO)
    "TRAINER_ISABEL_3",             # BARRY, ROUTE 7 (KANTO)
    "TRAINER_ISABEL_4",             # BARRY, ROUTE 102 (HOENN)
    "TRAINER_ISABEL_5",             # BARRY, BATTLE TOWER lobby
    "TRAINER_LYDIA_5",              # PALMER, BATTLE TOWER lobby
    "TRAINER_CATHERINE_2",          # LUCAS, ELM's lab (PROF. ROWAN's tour)
    "TRAINER_CATHERINE_3",          # LUCAS, OAK's lab
    "TRAINER_CATHERINE_4",          # LUCAS, BIRCH's lab
    "TRAINER_CYNDY_2",              # DAWN, LILYCOVE CONTEST LOBBY
    "TRAINER_CYNDY_3",              # CHARON, MAGMA HIDEOUT 4F (LOOKER's hunt)
    "TRAINER_STEVE_2",              # PAUL, BATTLE FRONTIER dock
    "TRAINER_STEVE_3",              # RILEY, MT. SILVER
    "TRAINER_CYNDY_4",              # ZOEY, LILYCOVE CONTEST HALL
    # 2.3 stories, H10-H17 (the sea)
    "TRAINER_CINDY_3",              # H15: the raft kid, "captain" JONAH
    # 2.3 stories H18-H23 (src/hoenn_stories_wally.c; story ladder)
    "TRAINER_ERNEST_2",             # H18: WALLY, outside PETALBURG
    "TRAINER_ERNEST_3",             # H20: WALLY, at VICTORY ROAD's end and in EVER GRANDE
    # TEAM AQUA and TEAM MAGMA's stories, H70 to H75 (src/hoenn_stories_teams.c; story ladder)
    "TRAINER_JACKI_2",              # H71: the MAGMA digger on ROUTE 113
    "TRAINER_JACKI_3",              # H73: AQUA's champion in the beach match
    "TRAINER_JACKI_4",              # H73: MAGMA's
    # 2.3 stories H1-H9: SCOTT's scouts (H9, src/hoenn_stories_h1_h9.c)
    "TRAINER_ANDRES_4",             # ROSCO, RUSTBORO
    "TRAINER_BENJAMIN_4",           # HALDEN, FALLARBOR (always Lv 50)
    "TRAINER_BERNIE_4",             # ODETTA, LILYCOVE
    "TRAINER_ANNA_AND_MEG_2",       # CASPIAN, MOSSDEEP
    "TRAINER_ANNA_AND_MEG_3",       # TULLY, EVER GRANDE
    "TRAINER_ANNA_AND_MEG_4",       # FREYA, EVER GRANDE
    # H1-H3: GABBY & TY's six teams. Their script (data/scripts/gabby_and_ty.inc) isn't a file this
    # reads, so until Dec 23 they had no Hoenn IDs and fought with JOHTO trainers 51-56's teams.
    "TRAINER_GABBY_AND_TY_1",
    "TRAINER_GABBY_AND_TY_2",
    "TRAINER_GABBY_AND_TY_3",
    "TRAINER_GABBY_AND_TY_4",
    "TRAINER_GABBY_AND_TY_5",
    "TRAINER_GABBY_AND_TY_6",
    # 2.3 H69: the stolen ORBS (src/hoenn_stories_orbs.c)
    "TRAINER_MARIELA",              # the dig's grunts
    "TRAINER_GEORGIA",
    "TRAINER_JAMES_2",              # the sunken shrine's grunts
    "TRAINER_JAMES_3",
    "TRAINER_MARTHA",               # BLAZE, in the dig
    "TRAINER_MARIA_2",              # RIPTIDE, in the shrine
    "TRAINER_MARIA_3",              # BLAZE and RIPTIDE together, at SEAFOAM
    "TRAINER_MARIA_4",
    # 2.3 P11d: OFFICER JENNY on her night patrol (src/hoenn_jenny_patrol.c; top-90 ladder, like SILVER)
    "TRAINER_VALERIE_2",            # JOHTO, fewer than 3 badges
    "TRAINER_VALERIE_3",            # JOHTO, fewer than 8
    "TRAINER_VALERIE_4",            # JOHTO, all 8
    "TRAINER_SAWYER_2",             # KANTO
    "TRAINER_SAWYER_3",             # HOENN
]

def rd(p):
    with open(os.path.join(ROOT, p), errors="ignore") as f:
        return f.read()


def scan(files, pat):
    out = set()
    for f in files:
        if os.path.exists(os.path.join(ROOT, f)):
            out |= set(re.findall(pat, rd(f)))
    return {n for n in out if not n.startswith(IGNORE_PREFIXES)}


def species_key(name):
    return re.sub(r"[^A-Z0-9]+", "_", name.upper()).strip("_")


def species_evolutions():
    """SPECIES_X -> first evolution target, from src/data/pokemon/species_info."""
    evo, cur = {}, None
    for path in sorted(glob.glob(os.path.join(ROOT, "src/data/pokemon/species_info/*.h"))):
        text = open(path).read()
        for m in re.finditer(r"^\s*\[SPECIES_(\w+)\]\s*=|\.evolutions\s*=\s*EVOLUTION\(\{EVO_\w+,[^,]*,\s*SPECIES_(\w+)", text, re.M):
            if m.group(1):
                cur = m.group(1)
            elif cur and cur not in evo:
                evo[cur] = m.group(2)
    return evo


def evolve_block(block, evo, iv):
    head, _, mons = block.partition("\n\n")
    out = []
    for mon in mons.strip("\n").split("\n\n"):
        lines = [l for l in mon.split("\n") if not l.startswith("- ")]
        lines = [f"IVs: {iv} HP / {iv} Atk / {iv} Def / {iv} SpA / {iv} SpD / {iv} Spe" if l.startswith("IVs:") else l for l in lines]
        first = lines[0]
        name, sep, item = first.partition(" @ ")
        key = species_key(name)
        while key in evo and evo[key] != key:
            key = evo[key]
        lines[0] = key.replace("_", " ").title().replace(" ", "-") + (sep + item if sep else "")
        out.append("\n".join(lines))
    return head + "\n\n" + "\n\n".join(out) + "\n"


def main():
    kept = json.load(open(os.path.join(ROOT, "data/hoenn/maps.json")))["items"]
    hoenn_files = [f"data/maps/{m}/{x}" for m in kept for x in ("scripts.inc", "map.json")]
    # Hoenn & Seek's own scripts (part 16: they start battles with Emerald trainer IDs too).
    hoenn_files += sorted(os.path.relpath(p, ROOT) for p in glob.glob(os.path.join(ROOT, "data/scripts/hoenn_*.inc"))
                          if not p.endswith("hoenn_new_game.inc"))
    hns_maps = [os.path.relpath(os.path.dirname(p), ROOT) for p in glob.glob(os.path.join(ROOT, "data/maps/*/map.json"))
                if json.load(open(p)).get("game_version") == "hns"]
    hns_map_files = [f"{d}/{x}" for d in hns_maps for x in ("scripts.inc", "map.json")]

    # FLAG_HOENN_* / VAR_HOENN_* are hand-defined in constants/hoenn_custom.h.
    flags = {n for n in scan(hoenn_files, r"\bFLAG_[A-Z0-9_]+\b") if not n.startswith("FLAG_HOENN_")}
    vars_ = {n for n in scan(hoenn_files, r"\bVAR_[A-Z0-9_]+\b") if not n.startswith("VAR_HOENN_")}
    trainers = {t for t in scan(hoenn_files, r"\bTRAINER_[A-Z0-9_]+\b") if not t.endswith("_HNS") and not t.startswith(SKIP_TRAINER_PREFIXES)} - SKIP_NAMES

    hns_var_owned = set(re.findall(r"^#define\s+(VAR_\w+)", rd("include/constants/vars_hns.h"), re.M))
    hns_flag_text = rd("include/constants/flags_hns.h")
    hns_map_vars = scan(hns_map_files, r"\bVAR_[A-Z0-9_]+\b")

    # Resolve everything as HnS sees it today (remap disabled).
    all_hns_flags = set(re.findall(r"^#define\s+(FLAG_\w+)\s", hns_flag_text, re.M))
    all_vars = set(re.findall(r"^#define\s+(VAR_\w+)\s", rd("include/constants/vars.h") + rd("include/constants/vars_hns.h"), re.M))
    vals = resolve(flags | vars_ | trainers | all_hns_flags | all_vars, ("POKEMON_HNS", "HOENN_NO_REMAP"))

    def ids_to_names(names):
        d = {}
        for n in names:
            if vals.get(n):
                d.setdefault(vals[n], set()).add(n)
        return d
    flag_ids = ids_to_names(all_hns_flags)
    var_ids = ids_to_names(all_vars)

    report = {"flags": {}, "vars": {}, "trainers": {}}

    # ---- flags
    remap_flags = []
    for n in sorted(flags):
        v = vals.get(n)
        if v is None:
            report["flags"][n] = "undefined in HnS (left alone)"
            continue
        # FLAG_RECEIVED_HM_{FLY,DIVE,WATERFALL} are defined as 0 in HnS (unused there): give Hoenn real ones.
        if n.startswith(KEEP_FLAG_PREFIXES) and not (n.startswith("FLAG_RECEIVED_HM_") and v == 0) \
                and not (n in REMAP_ZERO_SYS_FLAGS and v == 0):
            report["flags"][n] = f"shared system flag {hex(v)}"
            continue
        forced = any(re.search(p, n) for p in FORCE_FLAG_PATTERNS)
        aliased = v and len(flag_ids.get(v, ())) > 1
        if v == 0 or forced or aliased:
            remap_flags.append(n)
            report["flags"][n] = "remapped: " + ("was 0 (no-op)" if v == 0 else "region progress" if forced else f"shared ID {hex(v)} with {sorted(flag_ids[v] - {n})[:2]}")
        else:
            report["flags"][n] = f"kept {hex(v)}"
    # hidden-item flags first: their offset from FLAG_HIDDEN_ITEMS_START must fit 13 bits
    remap_flags.sort(key=lambda n: (not n.startswith("FLAG_HIDDEN_ITEM_"), n))
    if len(remap_flags) > HOENN_FLAGS_COUNT:
        sys.exit(f"too many Hoenn flags: {len(remap_flags)} > {HOENN_FLAGS_COUNT}")

    # ---- vars
    remap_vars = []
    for n in sorted(vars_):
        v = vals.get(n)
        others = sorted(var_ids.get(v, set()) - {n}) if v else []
        if n in hns_var_owned or n in hns_map_vars:
            report["vars"][n] = f"kept: HnS owns or uses this name ({hex(v) if v else v})"
        elif any(o == n + "_UNSAFE" for o in others):
            report["vars"][n] = f"kept: engine var HnS deliberately shares ({hex(v)})"
        else:
            remap_vars.append(n)
            report["vars"][n] = "remapped: " + (f"aliased onto {others[:2]}" if others else f"Emerald-only slot {hex(v) if v else v}")
    if len(remap_vars) > HOENN_VARS_COUNT:
        sys.exit(f"too many Hoenn vars: {len(remap_vars)} > {HOENN_VARS_COUNT}")

    # ---- trainers
    party = rd("src/data/trainers.party")
    blocks = {}
    for m in re.finditer(r"^=== (TRAINER_\w+) ===\n(.*?)(?=^=== |\Z)", party, re.M | re.S):
        blocks[m.group(1)] = m.group(0)
    # Part 14: trainers curated out (NPCs, fake fights, unreachable story trainers) get no ID.
    roles_path = os.path.join(ROOT, "data/hoenn/trainer_roles.json")
    if os.path.exists(roles_path):
        trainers -= set(json.load(open(roles_path))["exclude"])
        # Part 16c: phone trainers' rematch teams (the last Emerald tier) get IDs too.
        trainers |= set(json.load(open(roles_path)).get("rematch", {}).values())
    # Part 14: data/hoenn/trainer_parties.party replaces Emerald teams. A block's lines
    # before the first blank line replace those header keys; the rest replaces the Pokemon.
    over_path = os.path.join(ROOT, "data/hoenn/trainer_parties.party")
    if os.path.exists(over_path):
        for m in re.finditer(r"^=== (TRAINER_\w+) ===\n(.*?)(?=^=== |\Z)", rd("data/hoenn/trainer_parties.party"), re.M | re.S):
            name, body = m.group(1), m.group(2).strip("\n")
            if name not in blocks:
                sys.exit(f"trainer_parties.party: unknown trainer {name}")
            o_head, _, o_mons = body.partition("\n\n")
            head, _, mons = blocks[name].partition("\n\n")
            head_lines = head.split("\n")
            for line in o_head.split("\n"):
                key = line.split(":", 1)[0] + ":"
                idx = [i for i, l in enumerate(head_lines) if l.startswith(key)]
                if idx:
                    head_lines[idx[0]] = line
                else:
                    head_lines.append(line)
            blocks[name] = "\n".join(head_lines) + "\n\n" + (o_mons.strip("\n") or mons.strip("\n")) + "\n"
    # Part 14: hopeful/strong route trainers are scaled to Lv 54-72 in-game, so evolve
    # their Pokemon fully and drop Emerald's movesets (level-up moves come from the new level).
    if os.path.exists(roles_path):
        roles = json.load(open(roles_path))["roles"]
        overridden = set(re.findall(r"^=== (TRAINER_\w+) ===", rd("data/hoenn/trainer_parties.party"), re.M)) if os.path.exists(over_path) else set()
        evo = species_evolutions()
        for t, r in roles.items():
            if r in ("hopeful", "strong", "elite") and t in blocks and t not in overridden:
                blocks[t] = evolve_block(blocks[t], evo, 12 if r == "hopeful" else 24)
        for t in json.load(open(roles_path)).get("rematch", {}).values():
            if t in blocks and t not in overridden:
                blocks[t] = evolve_block(blocks[t], evo, 28)
    missing = sorted(t for t in trainers if t not in blocks)
    if missing:
        sys.exit(f"Hoenn scripts reference trainers with no Emerald party data: {missing}")
    # 2.1-12: trainers added from 2.1 on (the friend trainers' renamed Emerald slots)
    # take IDs after the sorted ones, in this order, so no earlier trainer's ID (and
    # its defeated flag in a 2.0 save) moves. Add new ones at the end of the list.
    # A script that fights a curated-out name would get no Hoenn ID and load whichever
    # Johto trainer has its Emerald number, so stop here (H69's BLAZE was a ROCKET GRUNT).
    lost = [t for t in LATE_TRAINERS if t not in trainers]
    if lost:
        sys.exit(f"LATE_TRAINERS that no script uses, or that trainer_roles.json excludes: {lost}")
    late = [t for t in LATE_TRAINERS if t in trainers]
    hoenn_trainers = sorted(trainers - set(late)) + late
    if len(hoenn_trainers) > HOENN_TRAINER_FLAGS_COUNT:
        sys.exit("too many Hoenn trainers for the trainer flag block")
    trainers_count = HNS_TRAINERS + len(hoenn_trainers)
    max_trainers = max(HNS_MAX_TRAINERS, (trainers_count + 7) // 8 * 8)
    for i, t in enumerate(hoenn_trainers):
        report["trainers"][t] = HNS_TRAINERS + i

    # ---- write headers
    gen = "// Generated by tools/hoenn/gen_hoenn_ids.py from data/hoenn/maps.json. Do not edit.\n"

    def header(guard, body):
        return (f"#ifndef {guard}\n#define {guard}\n{gen}// Hoenn & Seek: give Hoenn its own IDs. Disabled by HOENN_NO_REMAP (used by the generator).\n"
                "// IS_HNS must be known here: config/randomizer.h includes constants/vars.h before\n"
                "// constants/global.h in the .s files, and the include guard would then skip the remap.\n"
                "#include \"constants/global.h\"\n"
                f"#if IS_HNS && !defined(HOENN_NO_REMAP)\n{body}#endif\n#endif // {guard}\n")

    fb = "".join(f"#undef {n}\n#define {n} 0x{HOENN_FLAGS_START + i:X}\n" for i, n in enumerate(remap_flags))
    fb += f"#define HOENN_FLAGS_USED {len(remap_flags)}\n"
    vb = "".join(f"#undef {n}\n#define {n} 0x{HOENN_VARS_START + i:X}\n" for i, n in enumerate(remap_vars))
    vb += f"#define HOENN_VARS_USED {len(remap_vars)}\n"
    tb = "".join(f"#undef {t}\n#define {t} {HNS_TRAINERS + i}\n" for i, t in enumerate(hoenn_trainers))
    tb += (f"#define HOENN_TRAINERS_START {HNS_TRAINERS}\n"
           f"#undef TRAINERS_COUNT_HNS\n#define TRAINERS_COUNT_HNS {trainers_count}\n"
           f"#undef MAX_TRAINERS_COUNT_HNS\n#define MAX_TRAINERS_COUNT_HNS {max_trainers}\n")
    for path, guard, body in (("include/constants/hoenn_flags.h", "GUARD_CONSTANTS_HOENN_FLAGS_H", fb),
                              ("include/constants/hoenn_vars.h", "GUARD_CONSTANTS_HOENN_VARS_H", vb),
                              ("include/constants/hoenn_trainers.h", "GUARD_CONSTANTS_HOENN_TRAINERS_H", tb)):
        with open(os.path.join(ROOT, path), "w") as f:
            f.write(header(guard, body))

    with open(os.path.join(ROOT, "src/data/trainers_hoenn.party"), "w") as f:
        f.write("".join(blocks[t].rstrip("\n") + "\n\n" for t in hoenn_trainers))
    with open(os.path.join(ROOT, "data/hoenn/remap_report.json"), "w") as f:
        json.dump(report, f, indent=1, sort_keys=True)
        f.write("\n")

    kept_flags = sum(1 for v in report["flags"].values() if not v.startswith("remapped"))
    print(f"flags: {len(remap_flags)} remapped, {kept_flags} kept shared")
    print(f"vars:  {len(remap_vars)} remapped, {len(vars_) - len(remap_vars)} kept shared")
    print(f"trainers: {len(hoenn_trainers)} Hoenn trainers -> IDs {HNS_TRAINERS}..{trainers_count - 1}; "
          f"TRAINERS_COUNT_HNS={trainers_count}, MAX_TRAINERS_COUNT_HNS={max_trainers}")


if __name__ == "__main__":
    main()
