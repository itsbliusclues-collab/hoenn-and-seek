"""2.3 map fit: walk across every connection of each map changed since origin/hoenn (or the maps named)
and check the landing map and tile. Run from ~/emu. Three crossings per edge (first, middle, last).
A BAD line can be a false crossing: mapinfo marks blocked water (rocks) as `~`, one-way ledges push
you two tiles, a 16-frame press surfs two tiles, and some edges meet at different elevations;
check each hit's tiles before calling it a bug."""
import os, sys, json, subprocess
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "../../../.."))
sys.path.insert(0, ROOT + "/tools/hoenn/emu"); import pt
EMU = os.path.expanduser("~/emu")
e = pt.Emu(EMU + "/pt.gba", EMU + "/pt.elf", cwd=EMU)
lay = {L["id"]: L for L in json.load(open(ROOT + "/data/layouts/layouts.json"))["layouts"] if "id" in L}
changed = subprocess.run(["git", "-C", ROOT, "diff", "--name-only", "origin/hoenn", "--", "data/maps"], capture_output=True, text=True).stdout.split()
maps = sorted({p.split("/")[2] for p in changed if p.endswith("map.json")})
byconst = {}
for d in os.listdir(ROOT + "/data/maps"):
    try: mj = json.load(open(f"{ROOT}/data/maps/{d}/map.json"))
    except Exception: continue
    if "id" in mj: byconst[mj["id"]] = d
def info(d):
    mj = json.load(open(f"{ROOT}/data/maps/{d}/map.json")); L = lay[mj["layout"]]
    return mj, L["width"], L["height"]
base = e.set_hour(e.start_clock("pt/base.ss", "ct_clk.ss"), "ct_day.ss", 12)
KEY = {"up": "UP", "down": "DOWN", "left": "LEFT", "right": "RIGHT"}
n = bad = 0
only = sys.argv[1:]
for a in maps:
    if only and a not in only: continue
    mj, wa, ha = info(a)
    if not mj.get("connections"): continue
    ga = pt.grid(a); G, N = pt.map_id(mj["id"])
    for c in mj["connections"]:
        if c["direction"] not in KEY: continue
        b = byconst[c["map"]]; _, wb, hb = info(b); gb = pt.grid(b); o = c["offset"]
        cross = []
        if c["direction"] in ("up", "down"):
            ya, yb = (0, hb - 1) if c["direction"] == "up" else (ha - 1, 0)
            for x in range(wa):
                xb = x - o
                if 0 <= xb < wb and ga[ya][x] in ".~" and gb[yb][xb] in ".~" and (ga[ya][x] == "~") == (gb[yb][xb] == "~"):
                    cross.append((x, ya, xb, yb))
        else:
            xa, xb = (0, wb - 1) if c["direction"] == "left" else (wa - 1, 0)
            for y in range(ha):
                yb = y - o
                if 0 <= yb < hb and ga[y][xa] in ".~" and gb[yb][xb] in ".~" and (ga[y][xa] == "~") == (gb[yb][xb] == "~"):
                    cross.append((xa, y, xb, yb))
        if not cross:
            print(f"{a} {c['direction']} {b}: no crossing", flush=True); continue
        picks = sorted({0, len(cross) // 2, len(cross) - 1})
        for i in picks:
            x, y, xb, yb = cross[i]
            s = e.go(base, G, N, x, y, "ct_a.ss")
            e.run([f"loadstate {s}", "wait 30", f"press {KEY[c['direction']]} 16", "wait 160", "savestate ct_b.ss"])
            name, ax, ay, _ = e.where("ct_b.ss")
            ok = name.startswith(b) and (ax, ay) == (xb, yb)
            n += 1; bad += not ok
            print(f"{a} ({x},{y}) {c['direction']} -> {b} ({xb},{yb}): {name} ({ax},{ay}) {'OK' if ok else 'BAD'}", flush=True)
print(f"{n} crossings, {bad} bad")
