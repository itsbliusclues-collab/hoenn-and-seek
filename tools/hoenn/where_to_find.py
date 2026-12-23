#!/usr/bin/env python3
"""Hoenn & Seek: the where-to-find sheet.

For every national dex species 1-493, every place and way to get it in the HnS
build, with level, method and conditions. Built on tools/hoenn/living_dex.py's
readers (same tables, scripts, trades and gifts it counts), so the two agree.

Usage:
  tools/hoenn/where_to_find.py [--report hoenn-docs/where-to-find.md] [--json FILE]
                               [--site DIR]
  --site writes the phone page (where_to_find.html + data.json) for an artifact.
  regen_all.sh runs it after living_dex.py, so the report follows the data.

What it lists (the non-randomized default game):
  Wild    every slot of every HnS wild table the engine rolls: grass/cave
          (land), surfing, rock smash, and the three rods. Time comes from the
          table's suffix: a map with a _Night table uses its _Day table for
          morning, day and evening; a map with one table uses it all day.
          Weather tables (_Rain, _Storm, _Fog, _Snow) only on that map's
          special-weather days. Chance = the share of that method's rolls.
  Swarm   data/hoenn/swarms.json: one row is picked each day.
  Gift / Egg / Static / Trade / Named gift / Roamer
          the script commands living_dex.py counts. Location: the map whose
          events reach the script (callers followed back through goto/call).
  Evolve / Breed
          for species with no direct source, how to reach them.
  Not in HnS
          living_dex.py's out-of-scope Sinnoh-only lines.
Pangea has no catching (2.2 plan, 3.3), so it isn't listed.
"""
import argparse, json, os, re, sys
from collections import defaultdict, deque

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import living_dex as LD  # noqa: E402

P = LD.P

# ---------------------------------------------------------------- names
SPECIES_NAMES = {}

def load_species_names():
    """SPECIES_X -> in-game name (speciesName), with the form for regional forms."""
    for n in range(1, 10):
        text = open(P('src', 'data', 'pokemon', 'species_info', 'gen_%d_families.h' % n)).read()
        parts = re.split(r'^    \[(SPECIES_[A-Z0-9_]+)\]\s*=', text, flags=re.M)
        for i in range(1, len(parts), 2):
            m = re.search(r'\.speciesName\s*=\s*_\("([^"]*)"\)', parts[i + 1])
            if m:
                SPECIES_NAMES[parts[i]] = m.group(1)

FORM_WORDS = {'ALOLA': 'Alola', 'GALAR': 'Galar', 'HISUI': 'Hisui', 'PALDEA': 'Paldea'}

def nice(sp, base_name=None):
    """SPECIES_MEOWTH_GALAR -> 'Meowth (Galar)'."""
    name = SPECIES_NAMES.get(sp) or re.sub('_NORMAL$', '', sp.replace('SPECIES_', '')).replace('_', ' ').title()
    name = name.title() if name.isupper() else name
    tail = sp.replace('SPECIES_', '')
    if base_name and tail != base_name and tail.startswith(base_name + '_'):
        form = tail[len(base_name) + 1:]
        form = ' '.join(FORM_WORDS.get(w, w.title()) for w in form.split('_'))
        return '%s (%s)' % (name, form)
    return name

def humanize(s):
    """'FuchsiaCity_SafariZoneMountain_hns' -> 'Fuchsia City Safari Zone Mountain'."""
    s = re.sub(r'_(hns|hoenn)$', '', s)
    s = re.sub(r'^Hoenn_', '', s)
    s = s.replace('_', ' ')
    s = re.sub(r'(?<=[a-z])(?=[A-Z0-9])|(?<=[0-9])(?=[A-Z][a-z])', ' ', s)
    s = re.sub(r'\bB (\d) F\b', r'B\1F', s)
    s = re.sub(r'\b(\d) F\b', r'\1F', s)
    s = re.sub(r'\s+', ' ', s).strip()
    s = re.sub(r'(?<=\s)(Of|The|And)(?=\s)', lambda m: m.group(1).lower(), s)
    s = s.replace('Pokemon', 'Pokémon').replace('Pokecenter', 'Pokémon Center').replace('Digletts', "Diglett's")
    s = s.replace('Mt ', 'Mt. ').replace('Bills', "Bill's").replace('Birchs', "Birch's").replace('Brendans', "Brendan's")
    return s.replace('Mays ', "May's ").replace('Stevens', "Steven's").replace('Lanettes', "Lanette's")

# Maps whose section isn't on a region layout: the region you reach them from.
REGION_BY_NAME = [
    (r'^(Cerulean Cave|Diglett|Mt\. Moon|Rock Tunnel|Rocket Hideout|Route 10|Seafoam|Viridian Forest|Power Plant)', 'Kanto'),
    (r'^(Sinjoh|New Sinjoh|Route 49|Route 50|Snowswept)', 'Sinjoh'),
    (r'^(Faraway|Birth|Southern) Island', 'Ticket islands'),
    (r'^Battle Frontier', 'Battle Frontier'),
]

ITEM_NAMES = {}

def item_name(tok):
    """ITEM_KINGS_ROCK -> "King's Rock" (the bag name from src/data/items.h)."""
    if not ITEM_NAMES:
        text = open(P('src', 'data', 'items.h')).read()
        for k, v in re.findall(r'\[(ITEM_[A-Z0-9_]+)\]\s*=\s*\{\s*\.name\s*=\s*ITEM_NAME\("([^"]*)"\)', text):
            ITEM_NAMES[k] = v
    n = ITEM_NAMES.get(tok.strip(), tok.replace('ITEM_', '').replace('_', ' '))
    return re.sub(r"[A-Za-z][A-Za-z']*", lambda m: m.group(0).capitalize() if m.group(0).isupper() else m.group(0), n).replace('Poké Ball', 'Poké Ball')

# ---------------------------------------------------------------- regions
def mapsec_regions():
    j = json.load(open(P('src', 'data', 'region_map', 'region_map_sections.json')))
    names, region = {}, {}
    for s in j['map_sections'] + j['hns_map_sections']:
        if s.get('name'):
            names.setdefault(s['id'], s['name'])
        if s.get('hoenn'):
            region[s['id']] = 'Hoenn'
    for fname, reg in (('johto', 'Johto'), ('kanto', 'Kanto'), ('sevii123', 'Kanto'),
                       ('sevii45', 'Kanto'), ('sevii67', 'Kanto')):
        text = open(P('src', 'data', 'region_map', 'region_map_layout_%s.h' % fname)).read()
        for ms in set(re.findall(r'MAPSEC_[A-Z0-9_]+', text)):
            region.setdefault(ms, reg)
    return names, region

def map_info(maps):
    """map dir -> (display name, region)."""
    names, region = mapsec_regions()
    hoenn_maps = set(json.load(open(P('data', 'hoenn', 'maps.json')))['items'])
    out = {}
    for d in maps:
        j = json.load(open(P('data', 'maps', d, 'map.json')))
        ms = j.get('region_map_section', '')
        reg = region.get(ms)
        if d in hoenn_maps or d.startswith('Hoenn_'):
            reg = 'Hoenn'
        if re.search(r'Alola|Akala|Melemele|UlaUla|Ulaula|Poni', d):
            reg = 'Alola isles'
        name = humanize(d)
        if not reg or reg == 'Other':
            for pat, r in REGION_BY_NAME:
                if re.search(pat, name):
                    reg = r
                    break
        out[d] = (name, reg or 'Other')
    return out

# ---------------------------------------------------------------- wild
METHOD = {'land_mons': 'Grass/cave', 'water_mons': 'Surf', 'rock_smash_mons': 'Rock Smash'}
RATES = {'land_mons': [20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1],
         'water_mons': [60, 30, 5, 4, 1], 'rock_smash_mons': [60, 30, 5, 4, 1]}
RODS = [('Old Rod', [0, 1], [70, 30]), ('Good Rod', [2, 3, 4], [60, 20, 20]),
        ('Super Rod', [5, 6, 7, 8, 9], [40, 40, 15, 4, 1])]
WEATHER = {'Rain': 'rain days', 'Storm': 'storm days', 'Fog': 'fog days', 'Snow': 'snow days'}

def wild_rows(maps_by_id, minfo):
    tables = []
    d = json.load(open(P('src', 'data', 'wild_encounters.json')))
    for grp in d['wild_encounter_groups']:
        if grp.get('label') == 'gWildMonHeaders':
            tables += [e for e in grp['encounters'] if '_hns' in e['base_label'] and 'Unused' not in e['base_label']]
    for f in ('wild_encounters_hoenn.json', 'wild_encounters_weather.json'):
        tables += json.load(open(P('data', 'hoenn', f)))['encounters']
    # Which maps have a night table (per weather kind): decides "Day" vs "Any".
    has_night = set()
    parsed = []
    for e in tables:
        if e['map'] not in maps_by_id:
            continue
        m = re.search(r'_hns(?:_(Rain|Storm|Fog|Snow))?(?:_(Day|Night))?$', e['base_label'])
        weather, tod = (m.group(1), m.group(2)) if m else (None, None)
        if tod == 'Night':
            has_night.add((e['map'], weather))
        parsed.append((e, weather, tod))
    acc = {}
    for e, weather, tod in parsed:
        mapdir = maps_by_id[e['map']]
        loc, reg = minfo[mapdir]
        if tod == 'Night':
            time = 'Night'
        elif (e['map'], weather) in has_night:
            time = 'Morning/Day/Evening'
        else:
            time = 'Any'
        cond = WEATHER.get(weather, '')
        groups = []
        for kind in ('land_mons', 'water_mons', 'rock_smash_mons'):
            mons = e.get(kind, {}).get('mons', [])[:len(RATES[kind])]
            groups.append((METHOD[kind], mons, RATES[kind]))
        fm = e.get('fishing_mons', {}).get('mons', [])
        for rod, idx, rates in RODS:
            groups.append((rod, [fm[i] for i in idx if i < len(fm)], rates))
        for method, mons, rates in groups:
            for mon, rate in zip(mons, rates):
                sp = mon['species']
                if sp == 'SPECIES_NONE':
                    continue
                key = (sp, loc, method, time, cond)
                r = acc.setdefault(key, dict(species=sp, region=reg, location=loc, method=method,
                                             time=time, cond=cond, lo=99, hi=0, pct=0))
                r['lo'] = min(r['lo'], mon['min_level'])
                r['hi'] = max(r['hi'], mon['max_level'])
                r['pct'] += rate
    # Swarms
    for s in json.load(open(P('data', 'hoenn', 'swarms.json')))['swarms']:
        if s['map'] not in minfo:
            continue
        loc, reg = minfo[s['map']]
        sp = 'SPECIES_' + s['species']
        lv = s.get('levels')
        if not lv:   # the map's land table range
            lvs = [(r['lo'], r['hi']) for k, r in acc.items() if k[1] == loc and k[2] == 'Grass/cave']
            lv = [min(a for a, b in lvs), max(b for a, b in lvs)] if lvs else None
        acc[('swarm', sp, s['map'])] = dict(species=sp, region=reg, location=loc, method='Swarm',
                                            time='Any', cond='only on its swarm day (TV/radio/journal say which)',
                                            lo=lv[0] if lv else 0, hi=lv[1] if lv else 0, pct=s['rate'])
    # A map's day and night rows with the same level fold into one "Any" row.
    for key in list(acc):
        if key[0] == 'swarm' or key[3] != 'Morning/Day/Evening':
            continue
        nkey = key[:3] + ('Night',) + key[4:]
        d, n = acc[key], acc.get(nkey)
        if n and (d['lo'], d['hi']) == (n['lo'], n['hi']):
            d['time'] = 'Any'
            if d['pct'] != n['pct']:
                d['pct_text'] = '%d%% day, %d%% night' % (d['pct'], n['pct'])
            d['pct'] = max(d['pct'], n['pct'])
            del acc[nkey]
    out = []
    for r in acc.values():
        out.append(dict(species=r['species'], region=r['region'], location=r['location'], method=r['method'],
                        time=r['time'], cond=r['cond'],
                        level=('%d' % r['lo'] if r['lo'] == r['hi'] else '%d-%d' % (r['lo'], r['hi'])) if r['hi'] else '',
                        pct=r['pct'], pct_text=r.get('pct_text')))
    return out

# ---------------------------------------------------------------- scripts
LABEL_DEF = re.compile(r'^([A-Za-z_][A-Za-z0-9_]*)::?', re.M)

class ScriptIndex:
    """Which map(s) reach a script label: map events, map scripts, callers."""
    def __init__(self, files, maps):
        self.file_labels = {}
        self.defs = {}
        bodies = {}
        for rel in files:
            text = open(P(rel)).read()
            cur = None
            for line in text.split('\n'):
                m = LABEL_DEF.match(line)
                if m:
                    cur = m.group(1)
                    self.defs[cur] = rel
                    bodies[cur] = []
                elif cur:
                    bodies[cur].append(line.split('@')[0])
        self.callers = defaultdict(set)
        tok = re.compile(r'\b([A-Za-z_][A-Za-z0-9_]*)\b')
        for lab, lines in bodies.items():
            for t in set(tok.findall('\n'.join(lines))):
                if t in self.defs and t != lab:
                    self.callers[t].add(lab)
        # fall-through: a label with no terminating end/return runs into the next
        prev = None
        for lab, lines in bodies.items():
            if prev and self.defs[prev] == self.defs[lab]:
                body = [l.strip() for l in bodies[prev] if l.strip()]
                if body and not re.match(r'(end|return|goto|releaseall|step_end)\b', body[-1]):
                    self.callers[lab].add(prev)
            prev = lab
        self.roots = defaultdict(set)   # label -> map dirs
        for d in maps:
            j = json.load(open(P('data', 'maps', d, 'map.json')))
            for key in ('object_events', 'coord_events', 'bg_events'):
                for ev in j.get(key, []) or []:
                    s = ev.get('script')
                    if s:
                        self.roots[s].add(d)
        for lab, f in self.defs.items():
            m = re.match(r'data/maps/([^/]+)/scripts\.inc$', f)
            if m and lab.endswith('_MapScripts'):
                self.roots[lab].add(m.group(1))

    def maps_for(self, label, limit=6):
        seen, q, found = {label}, deque([label]), []
        while q and len(found) < limit:
            lab = q.popleft()
            for d in sorted(self.roots.get(lab, ())):
                if d not in found:
                    found.append(d)
            for c in sorted(self.callers.get(lab, ())):
                if c not in seen:
                    seen.add(c)
                    q.append(c)
        return found

def comment_near(lines, i):
    """The nearest comment above line i inside the same script (a hint for conditions)."""
    for j in range(i - 1, max(-1, i - 25), -1):
        s = lines[j].strip()
        if LABEL_DEF.match(lines[j]):
            break
        if s.startswith('@') or s.startswith('//'):
            return s.lstrip('@/ ').strip()
    return ''

NO_CATCH = re.compile(r'^\s*setflag\s+FLAG_NO(?:_WILD)?_CATCHING\b')

def no_catch(lines, i):
    """TRUE if the battle started near line i has catching switched off."""
    start = i
    while start > 0 and not LABEL_DEF.match(lines[start]) and i - start < 15:
        start -= 1
    end = i
    while end < len(lines) - 1 and end - i < 15 and not re.match(r'\s*(dowildbattle|special\w*\s+(?:VAR_RESULT,\s*)?Hoenn\w*Wild|end\b|return\b)', lines[end]):
        end += 1
    return any(NO_CATCH.match(l) for l in lines[start:end + 1])

def script_rows(files, idx, minfo):
    rows = []
    trade_text = open(P('src', 'data', 'trade.h')).read()
    trades = {}
    for name, body in re.findall(r'\[(INGAME_TRADE_[A-Z0-9_]+)\]\s*=\s*\{(.*?)\n\s*\},', trade_text, re.S):
        sp = re.search(r'\.species\s*=\s*(SPECIES_[A-Z0-9_]+)', body)
        req = re.search(r'\.requestedSpecies\s*=\s*(SPECIES_[A-Z0-9_]+)', body)
        nick = re.search(r'\.nickname\s*=\s*_\("([^"]*)"\)', body)
        trades[name] = (sp.group(1) if sp else None, req.group(1) if req else None, nick.group(1) if nick else '')
    named_text = open(P('src', 'scrcmd.c')).read()
    nbody = named_text[named_text.index('bool8 ScrCmd_givenamedmon'):]
    nbody = nbody[:nbody.index('\n}\n')]
    named = {int(n): sp for n, sp in re.findall(r'case (\d+):[^\n]*\n\s*species = (SPECIES_[A-Z0-9_]+);', nbody)}

    seen_trade = set()
    for rel in files:
        lines = open(P(rel)).read().split('\n')
        text_code = '\n'.join(l.split('@')[0] for l in lines)
        users = set(LD.VAR_USERS.findall(text_code))
        label = None
        for i, line in enumerate(lines):
            m = LABEL_DEF.match(line)
            if m:
                label = m.group(1)
                continue
            code = line.split('@')[0].strip()
            if not code:
                continue
            code = LD.plain_battle(code)
            found = []   # (species, method, level)
            m = re.match(r'(givemon|giveegg|seteventmon|setwildbattle)\s+(SPECIES_[A-Z0-9_]+)\s*(?:,\s*([^,\s]+))?(.*)', code)
            if m:
                cmd, sp, lv, rest = m.groups()
                method = {'givemon': 'Gift', 'giveegg': 'Egg gift', 'seteventmon': 'Static battle',
                          'setwildbattle': 'Static battle'}[cmd]
                found.append((sp, method, lv if lv and lv.isdigit() else ''))
                if cmd == 'setwildbattle':
                    m2 = re.match(r',\s*[^,]*,\s*(SPECIES_[A-Z0-9_]+)\s*,\s*(\d+)', rest)
                    if m2:
                        found.append((m2.group(1), method, m2.group(2)))
            m = re.match(r'setvar\s+(VAR_[A-Za-z0-9_]+)\s*,\s*(SPECIES_[A-Z0-9_]+)', code)
            if m:
                var, sp = m.groups()
                window = [l.split('@')[0] for l in lines[i + 1:i + 12]]
                wtext = '\n'.join(window)
                if var in users or (var in ('VAR_0x8004', 'VAR_0x8005') and LD.WILD_SPECIALS.search(wtext)):
                    lv = ''
                    for w in window:
                        mm = re.match(r'\s*setvar\s+VAR_[A-Za-z0-9_]+\s*,\s*(\d+)\s*$', w)
                        if mm:
                            lv = mm.group(1); break
                    gm = re.search(r'^\s*(givemon|giveegg|seteventmon|setwildbattle)\s+' + re.escape(var) + r'\s*(?:,\s*(\d+))?', wtext, re.M)
                    method = 'Gift'
                    if gm:
                        method = {'givemon': 'Gift', 'giveegg': 'Egg gift'}.get(gm.group(1), 'Static battle')
                        lv = gm.group(2) or lv
                    elif LD.WILD_SPECIALS.search(wtext):
                        s = LD.WILD_SPECIALS.search(wtext).group(1)
                        method = 'Egg gift' if 'Egg' in s else 'Static battle'
                    found.append((sp, method, lv))
            for t in re.findall(r'\b(INGAME_TRADE_[A-Z0-9_]+)\b', code):
                if t in trades and (t, rel) not in seen_trade and trades[t][0]:
                    seen_trade.add((t, rel))
                    sp, req, nick = trades[t]
                    found.append((sp, 'Trade', '', 'give %s; nicknamed %s' % (nice(req) if req else '?', nick)))
            m = re.match(r'givenamedmon\s+(\d+)', code)
            if m and int(m.group(1)) in named:
                found.append((named[int(m.group(1))], 'Gift', ''))
            if not found:
                continue
            maps_hit = idx.maps_for(label) if label else []
            mm = re.match(r'data/maps/([^/]+)/scripts\.inc$', rel)
            if not maps_hit and (mm or os.path.basename(rel).startswith('gift_')):
                continue   # unreachable: an unused map label, or a Mystery Gift script; a map script nothing reaches (test labels like Route25_BillsHouse_Test)
            if label in DROP_LABELS:
                continue
            if no_catch(lines, i):
                continue   # FLAG_NO_WILD_CATCHING: a battle you can't catch from (EV dojo, totems...)
            if label and 'GameCorner' in label:
                found = [(f[0], 'Game Corner prize', '', '%s coins' % f[2] if f[2] else '') for f in found]
            if maps_hit:
                locs = []
                for d in maps_hit:
                    if d in minfo and minfo[d][0] not in [l for l, r in locs]:
                        locs.append(minfo[d])
                region = locs[0][1] if locs else 'Other'
                loc = ' / '.join(l for l, r in locs[:2]) + (' …' if len(locs) > 2 else '')
            else:
                region, loc = 'Other', ''
            hint = comment_near(lines, i)
            for f in found:
                sp, method, lv = f[:3]
                if method == 'Static battle' and lv in ('', '0', '1'):
                    lv = 'scaled'
                cond = f[3] if len(f) > 3 else ''
                if not loc:
                    loc = 'Event: ' + humanize(re.sub(r'_?EventScript_?', ' ', label or rel))
                rows.append(dict(species=sp, region=region, location=loc, method=method, time='', cond=cond,
                                 level=lv, pct=None, src='%s:%d' % (rel, i + 1), label=label or '', hint=hint))
    return rows

# Scripts the parser reaches that the game never runs in HnS, with why.
DROP_LABELS = {
    # Emerald's Johto starter balls on Birch's table: VAR_DEX_UPGRADE_JOHTO_STARTER_STATE
    # is 6 (1.0 part 16b), so the balls never appear.
    'LittlerootTown_ProfessorBirchsLab_EventScript_GiveChikorita',
    'LittlerootTown_ProfessorBirchsLab_EventScript_GiveCyndaquil',
    'LittlerootTown_ProfessorBirchsLab_EventScript_GiveTotodile',
}

# Sources the parser can't see (a species held in a var the give command reads).
HAND_ROWS = [
    dict(species='SPECIES_CHIKORITA', region='Johto', location="New Bark Town, Prof. Elm's lab", method='Gift', level='5',
         cond='Starter: pick one of the three', src='data/maps/NewBarkTown_Lab_hns/scripts.inc'),
    dict(species='SPECIES_CYNDAQUIL', region='Johto', location="New Bark Town, Prof. Elm's lab", method='Gift', level='5',
         cond='Starter: pick one of the three', src='data/maps/NewBarkTown_Lab_hns/scripts.inc'),
    dict(species='SPECIES_TOTODILE', region='Johto', location="New Bark Town, Prof. Elm's lab", method='Gift', level='5',
         cond='Starter: pick one of the three', src='data/maps/NewBarkTown_Lab_hns/scripts.inc'),
]

def extra_rows(dist):
    rows = [dict(r, time='', pct=None, hand=True) for r in HAND_ROWS]
    for e in dist.get('extra_sources', []):
        why = e['why']
        method = 'Roamer' if 'roamer' in why.lower() else 'Special'
        region = 'Hoenn' if 'Route 1' in why else ('Johto' if 'Johto' in why or 'Ice Path' in why else 'Other')
        for sp in e['species']:
            rows.append(dict(species=sp, region=region, location=why, method=method, time='', cond='',
                             level='', pct=None, src=e['file']))
    return rows

# ---------------------------------------------------------------- journal
DAY_NAMES = {'SUN': 'Sun', 'MON': 'Mon', 'TUE': 'Tue', 'WED': 'Wed', 'THU': 'Thu', 'FRI': 'Fri', 'SAT': 'Sat'}

def when_text(w):
    if not w:
        return ''
    if w.get('text') and '{' not in w['text']:
        return w['text']
    bits = []
    if w.get('days'):
        bits.append('/'.join(DAY_NAMES[d] for d in w['days']))
    if w.get('times'):
        bits.append('/'.join(w['times']))
    if w.get('hour') is not None:
        bits.append('around %d:00' % w['hour'])
    if w.get('tide'):
        bits.append('%s tide' % w['tide'])
    if w.get('weather'):
        bits.append('special-weather day')
    return ', '.join(bits)

def journal_notes(rows):
    """Give event rows the SEEKER'S JOURNAL's hint for the event (matched by species name,
    then by a place word): its timing and what the rumor says."""
    entries = json.load(open(P('data', 'hoenn', 'journal.json')))['entries']
    for r in rows:
        if r['method'] not in ('Gift', 'Egg gift', 'Static battle', 'Roamer', 'Special') or r.get('hand'):
            continue
        up = SPECIES_NAMES.get(r['species'], '').upper()
        if not up:
            continue
        pat = re.compile(r'\b' + re.escape(up) + r'\b')
        cands = [e for e in entries if pat.search(' '.join([e.get('title', ''), e.get('rumor', ''), e.get('found_text', '')]))]
        words = [w.upper() for w in re.findall(r'[A-Za-z]{4,}', r['location']) if w.lower() not in ('city', 'town', 'route', 'house', 'cave')]
        nums = re.findall(r'\d+', r['location'])
        def score(e):
            t = ' '.join([e.get('rumor', ''), e.get('title', ''), e.get('found_text', '')] +
                         [p.get('text', '') for p in e.get('progress', [])]).upper()
            return sum(w in t for w in words) + sum(('ROUTE ' + n) in t for n in nums)
        cands.sort(key=score, reverse=True)
        # Best evidence: the entry's found flag is set near the give/battle line.
        near = ''
        if r.get('src') and ':' in r['src']:
            f, ln = r['src'].rsplit(':', 1)
            if os.path.exists(P(f)):
                ls = open(P(f)).read().split('\n')
                near = '\n'.join(ls[max(0, int(ln) - 60):int(ln) + 60])
        flagged = [e for e in cands if any(c.get('flag') and re.search(r'\b' + c['flag'] + r'\b', near)
                                           for c in e.get('found', []))]
        if flagged:
            cands = flagged
        elif cands and score(cands[0]) == 0:
            continue
        if cands:
            e = cands[0]
            r['journal'] = e.get('title', '')
            r['when'] = when_text(e.get('when'))
            r['rumor'] = e.get('rumor', '')

# ---------------------------------------------------------------- evolutions
def parse_evos():
    """species -> [(target, text)], with the evolution method in words."""
    out = defaultdict(list)
    for n in range(1, 10):
        text = open(P('src', 'data', 'pokemon', 'species_info', 'gen_%d_families.h' % n)).read()
        parts = re.split(r'^    \[(SPECIES_[A-Z0-9_]+)\]\s*=', text, flags=re.M)
        for i in range(1, len(parts), 2):
            body = parts[i + 1]
            k = body.find('.evolutions = EVOLUTION(')
            if k < 0:
                continue
            j = k + len('.evolutions = EVOLUTION(')
            depth, start = 1, j
            while depth and j < len(body):
                depth += {'(': 1, ')': -1}.get(body[j], 0)
                j += 1
            inner = '\n'.join(l for l in body[start:j - 1].split('\n') if not l.strip().startswith('#'))
            # top-level {...} entries
            depth, cur, entries = 0, '', []
            for ch in inner:
                if ch == '{':
                    depth += 1
                    if depth == 1:
                        cur = ''
                        continue
                if ch == '}':
                    depth -= 1
                    if depth == 0:
                        entries.append(cur)
                        continue
                if depth >= 1:
                    cur += ch
            for ent in entries:
                m = re.match(r'\s*(EVO_[A-Z_]+)\s*,\s*([^,]+?)\s*,\s*(SPECIES_[A-Z0-9_]+)(.*)', ent, re.S)
                if not m:
                    continue
                kind, param, target, rest = m.groups()
                conds = re.findall(r'\{\s*(IF_[A-Z_]+)\s*(?:,\s*([^}]*))?\}', rest)
                conds = [(c, v) for c, v in conds if c != "IF_NOT_REGION"]
                if any(c == 'IF_REGION' for c, _ in conds):
                    continue   # another region's evolution (Hisui etc.)
                out[parts[i]].append((target, evo_text(kind, param, conds)))
    return out

def evo_text(kind, param, conds):
    if kind == 'EVO_LEVEL':
        t = 'Lv %s' % param if param.strip() not in ('0',) else 'level up'
    elif kind == 'EVO_ITEM':
        t = 'use ' + item_name(param)
    elif kind == 'EVO_TRADE':
        t = 'trade'
    elif kind == 'EVO_SPLIT_FROM_EVO':
        return 'when Nincada evolves, with a free party slot and a spare Poké Ball'
    else:
        t = kind.replace('EVO_', '').replace('_', ' ').lower()
    bits = []
    for c, v in conds:
        v = (v or '').strip()
        if c == 'IF_MIN_FRIENDSHIP':
            bits.append('high friendship')
        elif c == 'IF_TIME':
            bits.append({'TIME_DAY': 'day', 'TIME_NIGHT': 'night', 'TIME_MORNING': 'morning',
                         'TIME_EVENING': 'evening'}.get(v, v.lower()))
        elif c == 'IF_NOT_TIME':
            bits.append('not ' + v.replace('TIME_', '').lower())
        elif c == 'IF_HOLD_ITEM':
            bits.append('holding ' + item_name(v))
        elif c == 'IF_KNOWS_MOVE':
            bits.append('knowing ' + v.replace('MOVE_', '').replace('_', ' ').title())
        elif c == 'IF_GENDER':
            bits.append('female' if 'FEMALE' in v else 'male')
        elif c == 'IF_ATK_GT_DEF':
            bits.append('Atk > Def')
        elif c == 'IF_ATK_LT_DEF':
            bits.append('Atk < Def')
        elif c == 'IF_ATK_EQ_DEF':
            bits.append('Atk = Def')
        elif c == 'IF_MIN_BEAUTY':
            bits.append('high Beauty')
        elif c == 'IF_PID_UPPER_MODULO_10_GT':
            bits.append('personality (random)')
        elif c == 'IF_PID_UPPER_MODULO_10_LE':
            bits.append('personality (random)')
        elif c == 'IF_IN_MAPSEC':
            bits.append('in ' + v.replace('MAPSEC_', '').replace('_', ' ').title())
        elif c == 'IF_KNOWS_MOVE_TYPE':
            bits.append('knowing a %s move' % v.replace('TYPE_', '').title())
        elif c == 'IF_SPECIES_IN_PARTY':
            bits.append('with %s in party' % nice(v))
        else:
            bits.append((c.replace('IF_', '') + ' ' + v).replace('_', ' ').lower().strip())
    seen = []
    for b in bits:
        if b not in seen:
            seen.append(b)
    return t + (' (' + ', '.join(seen) + ')' if seen else '')

# ---------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--json', help='every row as JSON, with the script line it came from (src)')
    ap.add_argument('--report', default='hoenn-docs/where-to-find.md')
    ap.add_argument('--site', help='write the phone page (index.html + data.json) into this folder')
    args = ap.parse_args()
    load_species_names()
    dist = json.load(open(P('data', 'hoenn', 'distribution.json')))
    info = LD.load_species()
    res = LD.load_aliases()
    maps = LD.compiled_maps()
    maps_by_id = {v: k for k, v in maps.items()}
    minfo = map_info(maps)
    files = LD.script_files(dist, maps)
    idx = ScriptIndex(files, maps)

    srows = script_rows(files, idx, minfo)
    have_event = {r['species'] for r in srows}
    # distribution.json's extras are for the living dex check; skip one whose species a
    # script row already covers (the Ice Path SNEASEL is its static battle).
    rows = wild_rows(maps_by_id, minfo) + srows + [r for r in extra_rows(dist) if r.get('hand') or r['species'] not in have_event]
    for r in rows:
        r['species'] = res(r['species'])
    journal_notes(rows)
    # One row per species, place, method, level and condition (a battle and its
    # rematch script, or HnS's and Hoenn & Seek's copy of one event, are one row).
    seen, uniq = set(), []
    for r in rows:
        k = (r['species'], r['location'], r['method'], r.get('time', ''), r.get('cond', ''), r.get('level', ''))
        if k not in seen:
            seen.add(k)
            uniq.append(r)
    rows = uniq
    evos = parse_evos()
    pre = defaultdict(list)
    for s, lst in evos.items():
        for t, how in lst:
            pre[res(t)].append((s, how))

    # Which species the living dex says you can get, and how (for evolve/breed rows).
    direct = defaultdict(list)
    for r in rows:
        direct[r['species']].append(r)
    for d in info.values():
        d['evos'] = {res(t) for t in d['evos']}
    have = LD.closure({k: ['x:direct'] for k in direct}, info)

    by_dex = defaultdict(list)
    for s, d in info.items():
        if 1 <= d['dex'] <= 493:
            by_dex[d['dex']].append(s)

    # Scope, as living_dex.py decides it
    fam = {}
    def find(x):
        while fam.setdefault(x, x) != x:
            fam[x] = fam[fam[x]]; x = fam[x]
        return x
    for sp, d in info.items():
        for t in d['evos']:
            if t in info:
                fam[find(sp)] = find(t)
    old_families = {find(sp) for sp, d in info.items() if 1 <= d['dex'] <= 386}
    in_scope = set(range(1, 387))
    for sp, d in info.items():
        if 387 <= d['dex'] <= 493 and (find(sp) in old_families or sp in have):
            in_scope.add(d['dex'])

    out = []
    for n in range(1, 494):
        forms = sorted(by_dex.get(n, []), key=lambda s: (s.count('_'), s))
        if not forms:
            continue
        base = next((f for f in forms if f.endswith('_NORMAL')), forms[0])  # ARCEUS_NORMAL, not ARCEUS_BUG
        base_name = base.replace('SPECIES_', '')
        if n not in in_scope:
            out.append(dict(dex=n, name=nice(base), species=base, region='—', location='Not in HS2',
                            method='Unobtainable', time='', cond='Sinnoh-only line; HnS has no source', level='', pct=None))
            continue
        any_row = False
        for s in forms:
            name = nice(s, base_name)
            srows = direct.get(s, [])
            for r in srows:
                rr = dict(r); rr.update(dex=n, name=name)
                out.append(rr); any_row = True
            # Evolve rows: always list how it evolves from its pre-evolution
            for p, how in pre.get(s, []):
                if p in have:
                    out.append(dict(dex=n, name=name, species=s, region='—', location='Evolve %s' % nice(p, p.replace('SPECIES_', '').split('_')[0]),
                                    method='Evolve', time='', cond=how, level='', pct=None))
                    any_row = True
            if s in have and not srows and not pre.get(s):
                why = sorted(have[s])
                b = [w for w in why if w.startswith('bred from ')]
                if b:
                    parent = b[0][len('bred from '):]
                    out.append(dict(dex=n, name=name, species=s, region='—', location='Breed %s (Day-Care)' % nice(parent),
                                    method='Breed', time='', cond='', level='1', pct=None))
                    any_row = True
        if not any_row:
            out.append(dict(dex=n, name=nice(base), species=base, region='—', location='No source found',
                            method='Unobtainable', time='', cond='', level='', pct=None))

    out.sort(key=lambda r: (r['dex'], r['name'] != nice(by_dex[r['dex']][0] if by_dex[r['dex']] else ''),
                            r['name'], order(r['method']), r['region'], r['location'], r.get('time', '')))
    keep = ['dex', 'name', 'region', 'location', 'method', 'time', 'cond', 'level', 'pct', 'pct_text', 'when', 'journal', 'rumor', 'src']
    data = [{k: r.get(k) for k in keep if r.get(k) not in (None, '')} for r in out]
    commit = os.popen('git -C %s rev-parse --short HEAD' % ROOT_Q()).read().strip()
    if args.json:
        with open(P(args.json), 'w') as f:
            json.dump(dict(generated_by='tools/hoenn/where_to_find.py', commit=commit, rows=data), f, indent=0, ensure_ascii=False)
    write_md(P(args.report), data)
    if args.site:
        write_site(args.site, data, commit)
    print('%d rows, %d species' % (len(data), len({r['dex'] for r in data})))

def write_site(out, data, commit):
    """The phone page: tools/hoenn/where_to_find.html + a compact data.json.
    data.json: {commit, mons: [[dex, name, [[region, place, method, time, cond, level, chance,
    chance_text, when, journal, rumor], ...]], ...]} grouped by dex number and form name."""
    import shutil
    os.makedirs(out, exist_ok=True)
    mons, cur = [], None
    for r in data:
        key = (r['dex'], r['name'])
        if cur is None or cur[0] != key:
            cur = (key, [r['dex'], r['name'], []])
            mons.append(cur[1])
        cur[1][2].append([r.get(k, '') if r.get(k) is not None else '' for k in
                          ('region', 'location', 'method', 'time', 'cond', 'level', 'pct', 'pct_text', 'when', 'journal', 'rumor')])
    with open(os.path.join(out, 'data.json'), 'w') as f:
        json.dump(dict(commit=commit, mons=mons), f, ensure_ascii=False, separators=(',', ':'))
    shutil.copy(P('tools', 'hoenn', 'where_to_find.html'), os.path.join(out, 'index.html'))

def ROOT_Q():
    return "'%s'" % LD.ROOT

ORDER = ['Gift', 'Egg gift', 'Trade', 'Static battle', 'Roamer', 'Special', 'Grass/cave', 'Surf', 'Rock Smash',
         'Old Rod', 'Good Rod', 'Super Rod', 'Swarm', 'Evolve', 'Breed', 'Unobtainable']
def order(m):
    return ORDER.index(m) if m in ORDER else 99

def write_md(path, data):
    with open(path, 'w') as f:
        f.write('# Where to find every Pokémon (generated)\n\n')
        f.write('Generated by `tools/hoenn/where_to_find.py` from the build data. Do not edit; re-run the tool (`regen_all.sh` does). '
                'The default game (randomizer off). Chance is the share of that method\'s encounters on that map at that time. '
                '"Morning/Day/Evening" means the map has a separate night table. Weather tables only roll on that map\'s special-weather days. '
                'Pangea has no catching, so it isn\'t listed. The phone version: `where_to_find.py --site DIR`.\n\n')
        f.write('| # | Pokémon | Region | Where | How | Time | Lv | Chance | Notes |\n|---|---|---|---|---|---|---|---|---|\n')
        for r in data:
            f.write('| %d | %s | %s | %s | %s | %s | %s | %s | %s |\n' % (
                r['dex'], r['name'], r.get('region', ''), r.get('location', '').replace('|', '/'), r['method'],
                r.get('time', ''), r.get('level', ''), r.get('pct_text') or r.get('pct', ''),
                '; '.join(x for x in (r.get('cond', ''), r.get('when', ''), r.get('journal') and 'journal: ' + r['journal']) if x).replace('|', '/')))

if __name__ == '__main__':
    main()
