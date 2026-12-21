#!/usr/bin/env python3
"""Keep the notes every Claude session reads short and findable.

CLAUDE.md loads in full at the start of every session, on every account that
works on this repo. Until Dec 21, 2026 every part added a paragraph to it and
nothing came out, so it reached 556,000 characters. Now it holds only what every
session needs, and the rest is in hoenn-docs/notes/, one file per topic, which
CLAUDE.md lists in its tables ("Read the notes for your task first").

This stops with an error when:
  - CLAUDE.md is over CORE_LIMIT characters (the size at which Claude Code warns
    that the file is too big to be useful),
  - a topic file is over TOPIC_LIMIT characters: split it, or cut what's no longer true,
  - a topic file isn't named in CLAUDE.md, or CLAUDE.md or a topic file names a
    notes file that doesn't exist,
  - a merge left conflict markers in any of them.

It checks sizes and links, not whether a note is still true: that's up to whoever
changes the code (CLAUDE.md, "Keeping these notes useful").

Usage: tools/hoenn/check_notes.py        (regen_all.sh runs it)
"""
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
CORE = "CLAUDE.md"
NOTES = "hoenn-docs/notes"
SIZES = "hoenn-docs/size-history.md"
CORE_LIMIT = 40_000
TOPIC_LIMIT = 60_000


def read(path):
    with open(os.path.join(ROOT, path), encoding="utf-8") as f:
        return f.read()


def main():
    problems = []
    core = read(CORE)
    topics = sorted(f for f in os.listdir(os.path.join(ROOT, NOTES)) if f.endswith(".md"))
    texts = {f"{NOTES}/{t}": read(f"{NOTES}/{t}") for t in topics}

    if len(core) > CORE_LIMIT:
        problems.append(f"{CORE} is {len(core):,} characters, over {CORE_LIMIT:,}: "
                        f"move what only some sessions need into {NOTES}/")
    for path, text in texts.items():
        if len(text) > TOPIC_LIMIT:
            problems.append(f"{path} is {len(text):,} characters, over {TOPIC_LIMIT:,}: "
                            "split it, or cut what's no longer true")

    # `name.md` in CLAUDE.md's tables is a notes file; so is one in a topic file,
    # unless the same name exists elsewhere in hoenn-docs/ (a plan, a log).
    for t in topics:
        if f"`{t}`" not in core:
            problems.append(f"{NOTES}/{t} isn't in {CORE}'s tables, so nobody will read it")
    elsewhere = {f for _, _, files in os.walk(os.path.join(ROOT, "hoenn-docs")) for f in files}
    for path, text in [(CORE, core), *texts.items()]:
        for name in sorted(set(re.findall(r"`([\w.-]+\.md)`", text))):
            if name not in elsewhere and not os.path.exists(os.path.join(ROOT, name)):
                problems.append(f"{path} names `{name}`, which doesn't exist")

    for path, text in [(CORE, core), (SIZES, read(SIZES)), *texts.items()]:
        for n, line in enumerate(text.split("\n"), 1):
            if re.match(r"(<{7}|>{7}|\|{7}) |={7}$", line):
                problems.append(f"{path}:{n} has a conflict marker")

    if problems:
        sys.exit("check_notes.py:\n" + "\n".join("  - " + p for p in problems))
    total = sum(map(len, texts.values()))
    print(f"{CORE}: {len(core):,} characters (limit {CORE_LIMIT:,}); "
          f"{len(topics)} topic files, {total:,} characters, all listed")


if __name__ == "__main__":
    main()
