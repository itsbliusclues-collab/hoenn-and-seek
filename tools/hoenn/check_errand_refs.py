#!/usr/bin/env python3
"""Hoenn & Seek (Dec 21): every errand is pointed at by two voices
(hoenn-docs/region-content-plan.md, design rules 2 and 6).

Errands are grouped into jobs: an errand gated on another errand's flags, or given
by the same person, belongs to that errand's job (the PEWTER kids, a doll
collector's two milestones). A job needs at least two voices, other than its
giver's own intro:
  - a hint line some NPC actually says (npc_hints.json "npcs", or a building NPC's
    "hints" in buildings.json) whose conditions name one of the job's flags, or
    that an errand lists in "refs" as "line:KEY";
  - a journal entry (journal.json) that names one of the job's flags, or that an
    errand lists as "journal:KEY";
  - a second person in the job (TRUCK in VERMILION_KID's job: the kid sends you
    to it), counted once per extra giver;
  - "call:HOENN_CALL_X" or "label:Script_Label" in "refs": a phone call or a
    hand-written script that brings it up (the name must exist in the source).
A ref that doesn't exist stops the run too. Writes hoenn-docs/errand-refs.md
(each job and its voices) and exits 1 if any job has fewer than two.
regen_all.sh runs it after the errand and hint generators.
"""
import glob, json, os, re, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)
NEEDED = 2


def flags_of(key):
    """Every flag name gen_hoenn_errands.py gives an errand (prefix match covers _STEPn)."""
    return (f"FLAG_HOENN_ERRAND_{key}_", f"FLAG_HOENN_DAILY_ERRAND_{key}",
            f"FLAG_HOENN_WEEKLY_ERRAND_{key}")


def named_flags(obj):
    return set(re.findall(r"FLAG_HOENN_(?:DAILY_|WEEKLY_)?ERRAND_[A-Z0-9_]+", json.dumps(obj)))


def belongs(flag, key):
    # FLAG_HOENN_ERRAND_<KEY>_<SUFFIX> or the daily/weekly flag exactly.
    a, b, c = flags_of(key)
    return flag in (b, c) or (flag.startswith(a) and re.fullmatch(r"(ASKED|DONE|HIDE|STEP\d+)", flag[len(a):]))


def main():
    errands = json.load(open(P("data", "hoenn", "errands.json")))["errands"]
    hints = json.load(open(P("data", "hoenn", "npc_hints.json")))
    journal = json.load(open(P("data", "hoenn", "journal.json")))["entries"]
    buildings = json.load(open(P("data", "hoenn", "buildings.json")))
    keys = [e["key"] for e in errands]
    by_key = {e["key"]: e for e in errands}

    # Hint lines some NPC says.
    said = set()
    for n in hints["npcs"]:
        said.update(n.get("lines", []))

    def walk(o):
        if isinstance(o, dict):
            if isinstance(o.get("hints"), list):
                said.update(o["hints"])
            for v in o.values():
                walk(v)
        elif isinstance(o, list):
            for v in o:
                walk(v)
    walk(buildings)

    # Source text for call:/label: refs.
    source = ""
    for f in glob.glob(P("data", "scripts", "hoenn_*.inc")) + glob.glob(P("src", "hoenn_*.c")) \
            + glob.glob(P("include", "constants", "hoenn_phone.h")):
        if not f.endswith("hoenn_errands.inc"):
            source += open(f, encoding="utf-8", errors="replace").read()

    # Jobs: union-find over gates and givers.
    parent = {k: k for k in keys}

    def find(k):
        while parent[k] != k:
            parent[k] = parent[parent[k]]
            k = parent[k]
        return k

    def union(a, b):
        parent[find(a)] = find(b)
    first_by_giver = {}
    for e in errands:
        if e["giver"] in first_by_giver:
            union(e["key"], first_by_giver[e["giver"]])
        else:
            first_by_giver[e["giver"]] = e["key"]
        for fl in named_flags(e.get("gate", [])):
            for k in keys:
                if k != e["key"] and belongs(fl, k):
                    union(e["key"], k)
    jobs = {}
    for k in keys:
        jobs.setdefault(find(k), []).append(k)

    errors, rows = [], []
    for members in sorted(jobs.values(), key=lambda m: keys.index(m[0])):
        voices = []
        mine = lambda obj: any(belongs(f, k) for f in named_flags(obj) for k in members)
        for lk, line in hints["lines"].items():
            if lk in said and mine(line.get("if", [])):
                voices.append(f"line:{lk}")
        for ent in journal:
            if mine(ent):
                voices.append(f"journal:{ent['key']}")
        givers = []
        for k in members:
            g = by_key[k]["giver"]
            if g not in givers:
                givers.append(g)
        voices += [f"giver:{g}" for g in givers[1:]]
        for k in members:
            for ref in by_key[k].get("refs", []):
                kind, _, name = ref.partition(":")
                if kind == "line":
                    if name not in hints["lines"]:
                        errors.append(f"{k}: ref {ref}: no such hint line")
                    elif name not in said:
                        errors.append(f"{k}: ref {ref}: no NPC says that line")
                elif kind == "journal":
                    if not any(e["key"] == name for e in journal):
                        errors.append(f"{k}: ref {ref}: no such journal entry")
                elif kind in ("call", "label"):
                    if not re.search(r"\b" + re.escape(name) + r"\b", source):
                        errors.append(f"{k}: ref {ref}: not found in the hoenn sources")
                else:
                    errors.append(f"{k}: ref {ref}: kind must be line, journal, call or label")
                if ref not in voices:
                    voices.append(ref)
        ok = len(voices) >= NEEDED
        rows.append((members, voices, ok))
        if not ok:
            errors.append(f"job {members[0]} ({', '.join(members)}): {len(voices)} voice(s): {', '.join(voices) or 'none'}")

    out = ["# Errand references", "",
           "Generated by `tools/hoenn/check_errand_refs.py`: every errand job needs two voices "
           "besides its giver (a hint line someone says, a journal entry, a second person in the job, "
           "a call or a script). See `hoenn-docs/region-content-plan.md`, design rules 2 and 6.", "",
           f"{len(rows)} jobs, {len(keys)} errands.", "",
           "| Job | Errands | Voices |", "|---|---|---|"]
    for members, voices, ok in rows:
        out.append(f"| {members[0]}{'' if ok else ' **(short)**'} | {len(members)} | {', '.join(voices)} |")
    open(P("hoenn-docs", "errand-refs.md"), "w").write("\n".join(out) + "\n")
    if errors:
        print("check_errand_refs.py:\n  " + "\n  ".join(errors))
        sys.exit(1)
    print(f"check_errand_refs.py: {len(rows)} jobs, all with {NEEDED}+ voices")


if __name__ == "__main__":
    main()
