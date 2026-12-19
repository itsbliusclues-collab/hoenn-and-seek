#!/usr/bin/env python3
"""Vs. Seeker part 5 (Dec 19): the data for area-news calls.

Reads data/hoenn/seeker_news.json (its _comment explains the topics), data/hoenn/journal.json,
data/hoenn/leader_weekends.json, the rematch table (src/battle_setup.c's HnS block and
src/data/hoenn_rematches.h), the party files (trainer classes, for the voices) and every
map.json, and writes src/data/hoenn_seeker_news.h:

  sNewsNear[REMATCH_*]   each phone trainer's home map section, voice and nearby map sections:
                         the home map, maps up to two connections away, and the maps one warp
                         from any of those (caves and towers have sections of their own).
  sNewsEvents[]          journal entries that can be news: entry id, heard flag, rumor text and
                         the map sections the rumor names (or 'places' by hand).
  sNewsLeaders[]         leaders' weekend spots: name, badge flag, journal heard flag, section.
  voices and topic lines as strings.

Run by regen_all.sh. Also writes hoenn-docs/seeker-news.md (which entries are news, which aren't, and\neach trainer's nearby sections); --report prints it too.
"""
import glob
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "hoenn"))
import gen_hoenn_seeker_talk as talk  # noqa: E402
import gen_hoenn_hints as hints  # noqa: E402

OUT = "src/data/hoenn_seeker_news.h"
PANGEA = {"THE EDGE", "OLD FOREST", "RIVERLANDS", "THE SHORE", "THE DEEP", "CAVERNS", "HIGHLANDS",
          "DUNE SEA", "EMBER PEAKS", "FROSTREACH", "SUNKEN RUINS", "THE HEART"}
NOT_PLACES = {"UNDERWATER", "SECRET BASE"}
EXTRA_NAMES = {"MOOMOO FARM": "MAPSEC_ROUTE_39", "LIGHTHOUSE": "MAPSEC_OLIVINE_LIGHTHOUSE",
               "RUINS": "MAPSEC_RUINS_OF_ALPH", "CYCLING ROAD": "MAPSEC_ROUTE_17",
               "SEAFOAM": "MAPSEC_SEAFOAM_ISLANDS"}


def P(*a):
    return os.path.join(ROOT, *a)


def c_str(s):
    s = s.replace("{HOME}", "{STR_VAR_3}")
    return 'COMPOUND_STRING("%s")' % s.replace("\\", "\\\\").replace('"', '\\"')


def section_names():
    secs = json.load(open(P("src/data/region_map/region_map_sections.json")))["hns_map_sections"]
    names = {}
    for s in secs:
        n = s.get("name")
        if not n or n in NOT_PLACES or n in PANGEA:
            continue
        for a in {n, re.sub(r" (CITY|TOWN|ISLAND|ISLANDS|ISLE)$", "", n)}:
            names.setdefault(a, []).append(s["id"])
    for k, v in EXTRA_NAMES.items():
        names.setdefault(k, []).append(v)
    return names, {s["id"] for s in secs if s.get("name") in PANGEA}


def places_in(text, names):
    t = text.upper()
    found = []
    for n in sorted(names, key=len, reverse=True):
        rx = r"(?<![A-Z0-9.])" + re.escape(n) + r"(?![A-Z0-9])(?!'S CAVE)"
        if re.search(rx, t):
            for s in names[n]:
                if s not in found:
                    found.append(s)
            t = re.sub(rx, "#", t)
    return found


def maps():
    out = {}
    for f in glob.glob(P("data/maps/*/map.json")):
        d = json.load(open(f))
        if "id" not in d:
            continue
        out[d["id"]] = {
            "folder": os.path.basename(os.path.dirname(f)),
            "sec": d.get("region_map_section"),
            "conn": [c["map"] for c in (d.get("connections") or [])],
            "warps": [w["dest_map"] for w in d.get("warp_events", [])],
        }
    return out


def rematch_homes():
    homes = {}
    src = open(P("src/battle_setup.c")).read()
    hns = src[src.index("#if IS_HNS"):]
    hns = hns[:hns.index("#else")]
    body = hns + open(P("src/data/hoenn_rematches.h")).read()
    for m in re.finditer(r"\[(REMATCH_\w+)\]\s*=\s*REMATCH\((TRAINER_\w+),.*?,\s*(MAP_\w+)\)", body):
        homes[m.group(1)] = (m.group(2), m.group(3))
    return homes


def near_sections(home, mp, pangea):
    seen = {home}
    frontier = [home]
    for _ in range(2):
        nxt = []
        for m in frontier:
            for c in mp.get(m, {}).get("conn", []):
                if c not in seen:
                    seen.add(c)
                    nxt.append(c)
        frontier = nxt
    outdoor = set(seen)
    for m in outdoor:
        for w in mp.get(m, {}).get("warps", []):
            if w in mp:
                seen.add(w)
    secs = []
    first = mp[home]["sec"]
    for m in [home] + sorted(seen - {home}):
        s = mp.get(m, {}).get("sec")
        if not s or s in ("MAPSEC_NONE", "MAPSEC_DYNAMIC", "MAPSEC_SECRET_BASE") or s in pangea or s in secs:
            continue
        secs.append(s)
    return first, secs


def classes():
    out = {}
    for f in ["src/data/trainers_hns.party", "data/hoenn/trainer_parties.party", "src/data/trainers_hoenn.party"]:
        if not os.path.exists(P(f)):
            continue
        for m in re.finditer(r"=== (TRAINER_\w+) ===\n(.*?)(?:\n\n|\Z)", open(P(f)).read(), re.S):
            c = re.search(r"^Class: (.*)$", m.group(2), re.M)
            if c:
                out.setdefault(m.group(1), re.sub(r" Hns$", "", c.group(1).strip()))
    return out


def journal_order():
    keys = re.findall(r"\}, // (\w+)\n", open(P("src/data/hoenn_journal.h")).read())
    return {k: i for i, k in enumerate(keys)}


def hint_heard_flags():
    return set(re.findall(r"(FLAG_HOENN_HEARD_\w+), //", open(P("src/data/hoenn_journal_hints.h")).read()))


def camel(key):
    return "".join(w.capitalize() for w in key.split("_"))


def main():
    report = "--report" in sys.argv
    cfg = json.load(open(P("data/hoenn/seeker_news.json")))
    names, pangea = section_names()
    mp = maps()
    homes = rematch_homes()
    cls = classes()
    order = journal_order()
    hinted = hint_heard_flags()
    errors = []

    voices = list(cfg["voices"].keys())
    voice_of = {}
    for v, d in cfg["voices"].items():
        for c in d["classes"]:
            voice_of[c] = v

    # Phone trainers: the ones in sHnsMatchCallTrainers (part 3's list).
    phone = set(talk.phone_trainers())
    tnames = talk.trainer_names()
    near_rows = []
    for slot, (trainer, home) in sorted(homes.items()):
        if trainer not in phone:
            continue
        if home not in mp:
            errors.append("%s: home map %s has no map.json" % (slot, home))
            continue
        first, secs = near_sections(home, mp, pangea)
        voice = "pair" if "&" in tnames.get(trainer, "") else voice_of.get(cls.get(trainer, ""), "plain")
        near_rows.append((slot, trainer, first, voice, secs))

    # Journal entries that can be news.
    jcfg = cfg["journal"]
    entries = json.load(open(P("data/hoenn/journal.json")))["entries"]
    events, left_out = [], []
    for e in entries:
        k = e["key"]
        if k in jcfg["skip"] or any(k.startswith(p) for p in jcfg["skip_prefixes"]):
            continue
        places = jcfg["places"].get(k) or places_in(e.get("rumor", ""), names)
        flag = "FLAG_HOENN_HEARD_" + k
        if not places:
            left_out.append((k, "no place in its rumor"))
            continue
        gate = jcfg.get("gates", {}).get(k)
        if flag not in hinted and gate is None:
            left_out.append((k, "no hint line feeds it"))
            continue
        if k not in order:
            errors.append("%s: not in src/data/hoenn_journal.h (run gen_hoenn_journal.py first)" % k)
            continue
        events.append((k, order[k], flag, places, gate))
    for part in ("places", "gates"):
        for k in jcfg.get(part, {}):
            if k not in {e["key"] for e in entries}:
                errors.append("%s: no journal entry %s" % (part, k))

    # Leaders' weekend spots.
    leaders = []
    lw = json.load(open(P("data/hoenn/leader_weekends.json")))["leaders"]
    for l in lw:
        spot = l.get("spot", {}).get("map")
        mid = next((i for i, m in mp.items() if m["folder"] == spot), None)
        if mid is None:
            errors.append("leader %s: spot map %s not found" % (l["key"], spot))
            continue
        name = l["key"].replace("_", " & ") if l["key"] == "TATE_LIZA" else l["key"]
        leaders.append((l["key"], name, l["beaten"], "FLAG_HOENN_HEARD_LEADER_" + l["key"], mp[mid]["sec"]))

    if errors:
        for e in errors:
            print("gen_hoenn_seeker_news.py: " + e, file=sys.stderr)
        sys.exit(1)

    L = []
    L.append("// Generated by tools/hoenn/gen_hoenn_seeker_news.py from data/hoenn/seeker_news.json, journal.json,")
    L.append("// leader_weekends.json, the rematch table and the maps. Do not edit. Included by src/hoenn_seeker_news.c.")
    L.append("")
    for i, v in enumerate(voices):
        L.append("#define NEWS_VOICE_%s %d" % (v.upper(), i))
    L.append("#define NEWS_VOICE_COUNT %d" % len(voices))
    L.append("")
    for v in voices:
        d = cfg["voices"][v]
        L.append("static const u8 *const sNewsOpeners_%s[] = { %s };" % (v, ", ".join(c_str(s) for s in d["openers"])))
        L.append("static const u8 *const sNewsClosers_%s[] = { %s };" % (v, ", ".join(c_str(s) for s in d["closers"])))
    L.append("static const struct NewsVoice sNewsVoices[NEWS_VOICE_COUNT] = {")
    for v in voices:
        L.append("    { sNewsOpeners_%s, ARRAY_COUNT(sNewsOpeners_%s), sNewsClosers_%s, ARRAY_COUNT(sNewsClosers_%s) }," % (v, v, v, v))
    L.append("};")
    L.append("")
    for slot, trainer, first, voice, secs in near_rows:
        L.append("static const u8 sNear_%s[] = { %s }; // %s" % (slot, ", ".join(secs), trainer))
    L.append("static const struct NewsNear sNewsNear[REMATCH_TABLE_ENTRIES] = {")
    for slot, trainer, first, voice, secs in near_rows:
        L.append("    [%s] = { sNear_%s, %d, %s, NEWS_VOICE_%s }," % (slot, slot, len(secs), first, voice.upper()))
    L.append("};")
    L.append("")
    for k, idx, flag, places, gate in events:
        L.append("extern const u8 HoennSeek_Text_Journal%sRumor[];" % camel(k))
        L.append("static const u8 sPlaces_%s[] = { %s };" % (k, ", ".join(places)))
    L.append("static const struct NewsEvent sNewsEvents[] = {")
    for k, idx, flag, places, gate in events:
        # gate NULL: the entry's hint lines decide (one of them would be said now)
        g = "NULL, 0, FALSE" if gate is None else hints.conds_c(gate) + ", TRUE"
        L.append("    { HoennSeek_Text_Journal%sRumor, sPlaces_%s, %d, %d, %s, %s }, // %s" % (camel(k), k, len(places), idx, flag, g, k))
    L.append("};")
    L.append("")
    L.append("static const struct NewsLeader sNewsLeaders[] = {")
    for k, name, beaten, heard, sec in leaders:
        L.append("    { %s, %s, %s, %s }, // %s" % (c_str(name), beaten, heard, sec, k))
    L.append("};")
    L.append("")
    t = cfg["topics"]
    L.append("static const u8 *const sNewsSwarm[] = { %s };" % ", ".join(c_str(s) for s in t["swarm"]))
    L.append("static const u8 *const sNewsLeaderLines[] = { %s };" % ", ".join(c_str(s) for s in t["leader"]))
    L.append("static const u8 *const sNewsJenny[] = { %s };" % ", ".join(c_str(s) for s in t["jenny"]))
    L.append("static const u8 *const sNewsFestival[HOENN_FESTIVAL_COUNT] = {")
    for f, s in t["festival"].items():
        L.append("    [%s] = %s," % (f, c_str(s)))
    L.append("};")
    for when in ("today", "tomorrow"):
        L.append("static const u8 *const sNewsWeather_%s[NEWS_WEATHER_COUNT] = {" % when)
        for kind in ("rain", "storm", "fog", "snow"):
            L.append("    [NEWS_WEATHER_%s] = %s," % (kind.upper(), c_str(t["weather_" + when][kind])))
        L.append("};")
    os.makedirs(os.path.dirname(P(OUT)), exist_ok=True)
    text = "\n".join(L) + "\n"
    old = open(P(OUT)).read() if os.path.exists(P(OUT)) else None
    if old != text:
        open(P(OUT), "w").write(text)

    R = []
    if True:
        R.append("# Vs. Seeker area news (generated)\n")
        R.append("Written by tools/hoenn/gen_hoenn_seeker_news.py (regen_all.sh). What each phone trainer counts as near them,")
        R.append("and which journal entries their calls can tell (data/hoenn/seeker_news.json decides the rest).\n")
        R.append("%d entries can be news; %d trainers have a nearby list.\n" % (len(events), len(near_rows)))
        R.append("## Journal entries\n")
        near_all = {s for row in near_rows for s in row[4]}
        for k, idx, flag, places, gate in events:
            far = "" if any(p in near_all for p in places) else " (no phone trainer near it)"
            R.append("- %s: %s%s" % (k, ", ".join(p[len("MAPSEC_"):] for p in places), far))
        R.append("\n## Left out\n")
        for k, why in left_out:
            R.append("- %s: %s" % (k, why))
        R.append("\n## Trainers\n")
        for slot, trainer, first, voice, secs in near_rows:
            R.append("- %s (%s, %s): %s" % (trainer, first[len("MAPSEC_"):], voice, ", ".join(s[len("MAPSEC_"):] for s in secs)))
    rep = "\n".join(R) + "\n"
    rp = P("hoenn-docs/seeker-news.md")
    if not os.path.exists(rp) or open(rp).read() != rep:
        open(rp, "w").write(rep)
    if report:
        print(rep)


if __name__ == "__main__":
    main()
