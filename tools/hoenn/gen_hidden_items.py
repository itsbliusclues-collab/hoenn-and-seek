#!/usr/bin/env python3
"""Late-game hidden items for KANTO and HOENN (Dec 20, Bryan).

By the time you reach KANTO you have eight JOHTO BADGES, and HOENN comes after
KANTO's title, so a hidden POTION or ULTRA BALL there is worth nothing.
data/hoenn/hidden_items.json lists what each cheap item becomes; this rewrites
the hidden_item bg events in place:
- KANTO: every *_hns map whose region_map_section is in KANTO's range
  (MAPSEC_PALLET_TOWN..MAPSEC_POWER_PLANT, as GetRegionForSectionId reads it);
- HOENN: every kept Emerald map (data/hoenn/maps.json).
A pool target picks one entry by a hash of the map name and the spot's x, y, so the
result is the same on every run and neighbouring spots differ. A target is never a
source, so a second run changes nothing (checked). JOHTO keeps HnS's items.

Run after gen_hoenn_wild (tools/hoenn/regen_all.sh does), whose own item table
upgrades HOENN's early items first; this one takes them the rest of the way.
Usage: tools/hoenn/gen_hidden_items.py [--report]
"""
import glob, json, os, re, sys, zlib

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)


def kanto_sections():
    t = open(P("include/constants/region_map_sections.h")).read()
    names = re.findall(r"^\s*(MAPSEC_\w+)", t[:t.index("MAPSEC_COUNT")], re.M)
    a, b = names.index("MAPSEC_PALLET_TOWN"), names.index("MAPSEC_POWER_PLANT")
    return set(names[a:b + 1])


def main():
    rules = json.load(open(P("data/hoenn/hidden_items.json")))["upgrade"]
    targets = {t for v in rules.values() for t in (v if isinstance(v, list) else [v])}
    clash = targets & set(rules)
    if clash:
        sys.exit("hidden_items.json: these are both a source and a target: " + ", ".join(sorted(clash)))
    kanto = kanto_sections()
    hoenn = set(json.load(open(P("data/hoenn/maps.json")))["items"])
    changed, report = 0, []
    for path in sorted(glob.glob(P("data/maps/*/map.json"))):
        name = os.path.basename(os.path.dirname(path))
        raw = open(path).read()
        d = json.loads(raw)
        if name in hoenn:
            region = "HOENN"
        elif name.endswith("_hns") and d.get("region_map_section") in kanto:
            region = "KANTO"
        else:
            continue
        hit = False
        for b in d.get("bg_events", []):
            if b.get("type") != "hidden_item" or b["item"] not in rules:
                continue
            new = rules[b["item"]]
            if isinstance(new, list):
                new = new[zlib.crc32(f"{name}:{b['x']}:{b['y']}".encode()) % len(new)]
            report.append((region, name, b["x"], b["y"], b["item"], new))
            b["item"] = new
            hit = True
            changed += 1
        if hit:
            open(path, "w").write(json.dumps(d, indent=2, ensure_ascii=False) + "\n")
    if "--report" in sys.argv:
        for r in report:
            print("%-6s %-40s (%3d,%3d) %s -> %s" % r)
    print(f"hidden items: {changed} upgraded")


if __name__ == "__main__":
    main()
