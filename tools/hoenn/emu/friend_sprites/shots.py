"""Screenshots of the three friend trainers' sprites (Dec 9 2026: the
commissioned trainer pics and the overworlds drawn from them).

For each friend: stand next to them at noon (overworld shot), talk until the
battle starts (shots of the intro, where the trainer pic slides in), then
win. Run from the harness directory (tools/hoenn/emu/setup.sh makes ~/emu):
    python3 <repo>/tools/hoenn/emu/friend_sprites/shots.py
Writes fs/<name>_*.png; pick the frames for the grid by eye.
"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import pt
from pt import Emu, objects, spots_next_to, map_of

FRIENDS = [("brock", "Route115", "FriendBrock"),
           ("bridgette", "LilycoveCity", "FriendBridgette"),
           ("aidan", "Route119", "FriendAidan")]

E = Emu("pt.gba", "pt.elf")
os.makedirs(os.path.join(E.cwd, "fs"), exist_ok=True)
# A Wednesday noon: on weekends a friend can be away on the S.S. TIDAL.
noon = E.set_hour(E.set_weekday(E.start_clock(E.menu("pt/birch1.ss", "fs/_m.ss"), "fs/_c.ss"),
                                "fs/_d.ss", "WED"), "fs/noon.ss", 12)
only = sys.argv[1:]
for name, m, needle in FRIENDS:
    if only and name not in only: continue
    o = next(o for o in objects(m) if needle in str(o[4]))
    g, n = map_of(m)
    for px, py, key in spots_next_to(m, o[2], o[3]):
        if (m, px, py) == ("Route115", 12, 36): continue  # water: you'd surf
        s = E.go(noon, g, n, px, py, f"fs/{name}_w.ss")
        if E.where(s)[1:3] == (px, py): break
    # overworld: wait a bit so the follower catches up, then a shot
    E.steps(s, f"fs/{name}_w2.ss", [("wait", 60), ("shot", f"fs/{name}_ow.png")])
    t = E.talk(f"fs/{name}_w2.ss", f"fs/{name}_t.ss", face=key, keys=["A"] * 16, wait=45,
               shots=f"fs/{name}_talk")
    print(name, (px, py, key), "in battle:", E.where(f"fs/{name}_t.ss")[3])
    for x in t: print("   ", x[:120])
