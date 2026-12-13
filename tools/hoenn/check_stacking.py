#!/usr/bin/env python3
"""Hoenn & Seek 2.3 (Dec 13, Bryan): no two events stacked on one tile.

    tools/hoenn/check_stacking.py [--all] [--map NAME ...]

Lists every tile of a built map where two events can be there at the same time:
  - two objects (people, Pokémon, items) shown together on one tile;
  - an object standing on a trigger (coord event) or a warp;
  - two triggers on one tile that can both fire (the engine runs only the first
    in the map's list whose var matches, so the second is silently skipped);
  - two signs or hidden items on one tile (the engine only reads the first);
  - a sign or hidden item under an object.
An object's place is its map.json tile, plus every tile a script moves it to with a
fixed `setobjectxyperm LOCALID, x, y` (a scene's own steps are left out: those are
moves inside one script, not where it stands on arrival).

When two events can't be out together it isn't a stack:
  - two triggers on the same var with different values;
  - FLAG_DAY_POKEMON next to FLAG_NIGHT_POKEMON;
  - flag groups check_screens.EXCLUSIVE lists (the story never shows both sides);
  - objects whose hide flag the post-Emerald new game sets and nothing ever clears;
  - a pair listed in data/hoenn/stack_exceptions.json, each with the reason the
    story or the code keeps them apart (or why sharing the tile is the point).
Every exception names a reason; an exception that no longer matches anything is an
error too, so the file can't fill up with stale entries.

Only pairs that involve Hoenn & Seek's content are checked (a LOCALID_HOENN_ object,
a HoennSeek_ script, a FLAG_HOENN_/VAR_HOENN_ flag or var, or a *_hoenn map); --all
also lists Heart & Soul's and Emerald's own (Emerald's GABBY and TY rotating between
three copies on one tile, its gym trainers buried on LAVARIDGE's sand holes...).
A moved place isn't compared with a warp (scenes bring people in through doors and up
stairs) or with an object the scripts move too (the scene moves both). Pangea's streamed pool slots are skipped (their
generator places them).

Exit status 1 if anything stacks. Runs in regen_all.sh.
"""
import argparse, collections, itertools, json, os, re, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_screens as CS  # noqa: E402  (built maps, EXCLUSIVE groups)


def P(*a):
    return os.path.join(ROOT, *a)


EXCEPTIONS = P("data/hoenn/stack_exceptions.json")
POOL_SLOT = "HoennSeek_EventScript_PangeaSlot"
DAY_NIGHT = {"FLAG_DAY_POKEMON", "FLAG_NIGHT_POKEMON"}
NO_FLAG = ("", "0", None)
# Light glows: the engine draws these as sprites, not objects (IsLightSpriteGfxId),
# so nothing stands there.
LIGHTS = {"OBJ_EVENT_GFX_LIGHT_SPRITE", "OBJ_EVENT_GFX_LIGHT_HNS", "OBJ_EVENT_GFX_POKE_CENTER_LIGHT_HNS",
          "OBJ_EVENT_GFX_MART_LIGHT_HNS", "OBJ_EVENT_GFX_SMALL_LIGHT_HNS"}


def never_cleared_flags():
    """Flags the post-Emerald new game sets that no script or C code ever clears."""
    set_at_start = set(re.findall(r"setflag (FLAG_\w+)", open(P("data/scripts/hoenn_new_game.inc")).read()))
    cleared = set()
    for base, _, files in os.walk(P("data")):
        for f in files:
            if f.endswith(".inc") or f.endswith(".s"):
                cleared |= set(re.findall(r"clearflag (FLAG_\w+)", open(os.path.join(base, f), errors="ignore").read()))
    for base, _, files in os.walk(P("src")):
        for f in files:
            if f.endswith(".c") or f.endswith(".h"):
                t = open(os.path.join(base, f), errors="ignore").read()
                cleared |= set(re.findall(r"FlagClear\((FLAG_\w+)\)", t))
                cleared |= set(re.findall(r"FlagSetTo\((FLAG_\w+)", t))
    return set_at_start - cleared


def scripted_moves():
    """LOCALID -> {(x, y)} from fixed setobjectxyperm lines in any script file."""
    moves = collections.defaultdict(set)
    files = [P("data/scripts", f) for f in os.listdir(P("data/scripts")) if f.endswith(".inc")]
    for d in os.listdir(P("data/maps")):
        f = P("data/maps", d, "scripts.inc")
        if os.path.exists(f):
            files.append(f)
    for f in files:
        for lid, x, y in re.findall(r"setobjectxyperm\s+(LOCALID_\w+),\s*(\d+),\s*(\d+)", open(f, errors="ignore").read()):
            moves[lid].add((int(x), int(y)))
    return moves


def ours(e, folder):
    if folder.endswith("_hoenn"):
        return True
    for k in ("local_id", "script", "flag", "var"):
        v = str(e.get(k) or "")
        if v.startswith(("LOCALID_HOENN", "HoennSeek", "FLAG_HOENN", "VAR_HOENN")):
            return True
    return False


class Ev:
    """One event at one tile. kind: object / trigger / warp / sign."""

    def __init__(self, kind, x, y, cond, name, mine, moved=False):
        self.kind, self.x, self.y, self.cond, self.name, self.mine, self.moved = kind, x, y, cond, name, mine, moved

    def label(self):
        c = self.cond or "always"
        return "%s %s [%s]%s" % (self.kind, self.name, c, " (moved by a script)" if self.moved else "")


def events(folder, m, hidden_for_good, moves):
    out = []
    for o in m.get("object_events") or []:
        if o.get("type", "object") != "object" or o.get("script") == POOL_SLOT or o.get("graphics_id") in LIGHTS:
            continue
        flag = o.get("flag")
        if flag in hidden_for_good:
            continue
        flag = None if flag in NO_FLAG else flag
        name = o.get("local_id") or "%s@%s" % (o.get("graphics_id", "?").replace("OBJ_EVENT_GFX_", ""), o.get("script"))
        mine = ours(o, folder)
        out.append(Ev("object", o["x"], o["y"], flag, name, mine))
        for x, y in sorted(moves.get(o.get("local_id"), ())):
            if (x, y) != (o["x"], o["y"]):
                out.append(Ev("object", x, y, flag, name, mine, moved=True))
    for c in m.get("coord_events") or []:
        if c.get("type") != "trigger" or c.get("script") in (None, "NULL", "0x0"):
            continue
        out.append(Ev("trigger", c["x"], c["y"], "%s=%s" % (c["var"], c["var_value"]), c["script"], ours(c, folder)))
    for w in m.get("warp_events") or []:
        out.append(Ev("warp", w["x"], w["y"], None, "warp to %s" % w.get("dest_map"), False))
    for b in m.get("bg_events") or []:
        if b.get("type") == "secret_base":
            name = "secret base %s" % b.get("secret_base_id")
        elif b.get("type") == "hidden_item":
            name = "hidden %s" % b.get("item")
        else:
            name = "sign %s" % b.get("script")
        cond = b.get("flag") if b.get("type") == "hidden_item" else None
        out.append(Ev("sign", b["x"], b["y"], cond, name, ours(b, folder)))
    return out


def apart(a, b):
    """True when the two events can never be out at the same time (without the exceptions file)."""
    if a.kind == "trigger" and b.kind == "trigger":
        va, xa = a.cond.split("=", 1)
        vb, xb = b.cond.split("=", 1)
        if va == vb and xa != xb:
            return True
    if a.kind == "object" and b.kind == "object" and a.name == b.name:
        return True  # one object, a script moves it here (or it stands here already)
    fa, fb = a.cond, b.cond
    if {fa, fb} == DAY_NIGHT:
        return True
    for sa, sb in CS.EXCLUSIVE:
        if (fa in sa and fb in sb) or (fa in sb and fb in sa):
            return True
    return False


STACKING_KINDS = {
    ("object", "object"), ("object", "trigger"), ("object", "warp"), ("trigger", "trigger"),
    ("sign", "sign"), ("object", "sign"),
}


def key_of(e):
    return e.name


def check(maps_only=None, show_all=False):
    hidden_for_good = never_cleared_flags()
    moves = scripted_moves()
    moves_by_name = set(moves)
    exc = json.load(open(EXCEPTIONS))["exceptions"] if os.path.exists(EXCEPTIONS) else []
    used = [False] * len(exc)
    hits = []
    for folder, m in CS.hns_maps():
        if maps_only and folder not in maps_only:
            continue
        by_tile = collections.defaultdict(list)
        for e in events(folder, m, hidden_for_good, moves):
            by_tile[(e.x, e.y)].append(e)
        for (x, y), evs in sorted(by_tile.items()):
            for a, b in itertools.combinations(evs, 2):
                if (a.kind, b.kind) not in STACKING_KINDS:
                    a, b = b, a
                if (a.kind, b.kind) not in STACKING_KINDS:
                    continue
                if not show_all and not (a.mine or b.mine):
                    continue
                if a.moved and (b.kind == "warp" or b.name in moves_by_name):
                    continue  # coming in through a door, or a scene that moves both
                if b.moved and (a.kind == "warp" or a.name in moves_by_name):
                    continue
                if apart(a, b):
                    continue
                matched = False
                for i, x_ in enumerate(exc):
                    if x_["map"] != folder:
                        continue
                    names = set(x_["events"])
                    if {key_of(a), key_of(b)} <= names and ("tile" not in x_ or tuple(x_["tile"]) == (x, y)):
                        used[i] = matched = True
                if not matched:
                    hits.append((folder, (x, y), a, b))
    stale = [] if maps_only else [x_ for i, x_ in enumerate(exc) if not used[i]]
    return hits, stale


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--all", action="store_true", help="also list Heart & Soul's own stacks")
    ap.add_argument("--map", nargs="*", help="only these map folders")
    a = ap.parse_args(argv)
    hits, stale = check(set(a.map) if a.map else None, a.all)
    for folder, (x, y), e1, e2 in hits:
        print("%s (%d,%d): %s  +  %s" % (folder, x, y, e1.label(), e2.label()))
    for x_ in stale:
        print("stale exception (matches nothing now): %s %s" % (x_["map"], x_["events"]))
    print("check_stacking: %d stacked pair(s), %d stale exception(s)" % (len(hits), len(stale)))
    return 1 if (hits or stale) else 0


if __name__ == "__main__":
    sys.exit(main())
