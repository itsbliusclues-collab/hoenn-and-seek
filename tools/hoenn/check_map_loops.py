#!/usr/bin/env python3
"""Check that Johto's and Kanto's map connections add up (2.3 map fit).

    check_map_loops.py [ROOT_MAP ...]

Places every outdoor map reachable from each root by its connections (a
breadth-first tree: each map is put where the first connection found says),
then checks every other connection against those places. A connection whose
partner sits somewhere else is a loop that doesn't close: it prints the error
(dx, dy) and the loop. Then it checks that no two placed maps overlap.
Connections whose maps don't share any edge are ignored (HnS has a few that
only touch at a corner).

Roots default to NewBarkTown_hns (Johto, with the Trainer Hill courtyard
detached since the map fit) and Route10_hns (Kanto). Exit 1 on any error, so
`regen_all.sh` stops when a map change breaks the fit. To fix one, change a
route's size with `resize_map.py`, or the offset of a connection nobody walks
across (a gatehouse or cave stands between the two maps).
"""
import os, sys
from collections import deque
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import render_world_map as R


def check(w, adj, root):
    nm = lambda k: w[k]["name"].replace("_hns", "")
    pos, par, q = {root: (0, 0)}, {root: None}, deque([root])
    while q:
        a = q.popleft()
        for b, d, o in adj[a]:
            if b not in pos:
                pos[b] = R.rel_pos(w, a, pos[a], b, d, o); par[b] = a; q.append(b)

    def path(x):
        p = []
        while x: p.append(nm(x)); x = par[x]
        return p
    bad, done = 0, set()
    for a in pos:
        for b, d, o in adj[a]:
            key = tuple(sorted((a, b)))
            if b not in pos or par[b] == a or par[a] == b or key in done:
                continue
            done.add(key)
            p = R.rel_pos(w, a, pos[a], b, d, o)
            err = (pos[b][0] - p[0], pos[b][1] - p[1])
            if err != (0, 0):
                pa, pb = path(a), path(b); last = None
                while pa and pb and pa[-1] == pb[-1]: last = pa.pop(); pb.pop()
                print("%s %s %s: off by %s; loop %s" % (nm(a), d, nm(b), err, " > ".join(pa + [last] + pb[::-1])))
                bad += 1
    ks = list(pos)
    for i, a in enumerate(ks):
        for b in ks[i + 1:]:
            o = R.overlap(w, {b: pos[b]}, a, pos[a])
            if o:
                print("%s and %s overlap (%d tiles)" % (nm(a), nm(b), o)); bad += 1
    print("%s: %d maps, %d problem(s)" % (w[root]["name"], len(pos), bad))
    return bad


def main():
    w = R.load_world(); adj = R.components(w); ids = {w[k]["name"]: k for k in w}

    def span(a, d, off, b):
        aw, ah = w[a]["lay"]["width"], w[a]["lay"]["height"]
        bw, bh = w[b]["lay"]["width"], w[b]["lay"]["height"]
        return (min(aw, off + bw) - max(0, off)) if d in ("up", "down") else (min(ah, off + bh) - max(0, off))
    for a in adj:
        adj[a] = [(b, d, o) for b, d, o in adj[a] if span(a, d, o, b) > 0]
    roots = sys.argv[1:] or ["NewBarkTown_hns", "Route10_hns"]
    bad = sum(check(w, adj, ids[r]) for r in roots)
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
