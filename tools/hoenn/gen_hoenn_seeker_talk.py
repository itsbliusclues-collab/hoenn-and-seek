#!/usr/bin/env python3
"""Vs. Seeker part 3 (Dec 19): the phone trainers' VS. SEEKER lines.

Reads data/hoenn/seeker_talk.json (its _comment documents the format) and writes:
  src/data/hoenn_seeker_talk.h            sSeekerTalk[]: trainer, number line, talk lines
  data/scripts/hoenn_seeker_talk_texts.inc the texts, wrapped like the hint texts

The phone trainers are the entries of sHnsMatchCallTrainers: HnS's own in src/match_call.c
and Hoenn's in src/data/hoenn_match_call.h (gen_hoenn_trainers.py). Every one needs an
entry in the JSON and nothing else may have one. Each trainer's after-rematch line (the
msgbox right after its trainerbattle_rematch) is added at the end of its talk list, so the
script that says it must exist: it's looked up in data/maps/*/scripts.inc and
data/scripts/hoenn_trainers.inc, its text there or in data/text/trainers.inc, and copied (map texts are local labels).

Part 4 (Dec 19): each entry's "train" ("MON morning", "MON day", "MON night") becomes the
row's day and time of day, and a line about it ("Every MONDAY morning I'm out here
training…") goes into its talk list before the after-rematch line.

Also checks that each phone trainer's talk script calls HoennSeek_EventScript_RematchTalk
right after its ShouldTryRematchBattle check (gen_hoenn_trainers.py writes it for Hoenn;
the HnS scripts were edited once). Exit 1 on any problem.
"""
import glob
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_hoenn_hints import wrap as hint_wrap  # noqa: E402


def wrap(text):
    """The hint wrapper, but MT. stays on the line with the word after it."""
    keep = lambda t: t.replace("MT. ", "MT.~")
    return hint_wrap([keep(b) for b in text] if isinstance(text, list) else keep(text)).replace("~", " ")

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))


def P(*a):
    return os.path.join(ROOT, *a)


def phone_trainers():
    hns = re.findall(r"HNS_MC_(?:ENTRY|ITEM)[23]\(\s*\w+,\s*(TRAINER_\w+)", open(P("src/match_call.c")).read())
    hoenn = re.findall(r"HNS_MC_(?:ENTRY|ITEM)[23]\(\s*\w+,\s*(TRAINER_\w+)", open(P("src/data/hoenn_match_call.h")).read())
    return hns + hoenn


def scripts():
    files = sorted(glob.glob(P("data/maps/*/scripts.inc"))) + [P("data/scripts/hoenn_trainers.inc")]
    return {f: open(f).read().splitlines() for f in files}


DAYS = ["SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"]
DAY_NAMES = ["SUNDAY", "MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY"]
TIMES = {"morning": "TIME_MORNING", "day": "TIME_DAY", "night": "TIME_NIGHT"}


def parse_train(t, v):
    m = re.fullmatch(r"(SUN|MON|TUE|WED|THU|FRI|SAT) (morning|day|night)", v or "")
    if not m:
        return None
    return DAYS.index(m.group(1)), m.group(2)


def train_line(name, day, time):
    we = "&" in name  # AMY & LIV, LILA & ROY...
    d = DAY_NAMES[day]
    who = "we're" if we else "I'm"
    obj = "us" if we else "me"
    if time == "morning":
        return f"Every {d} morning {who} out here training. Come find {obj} then!"
    if time == "night":
        return f"Every {d} night {who} out here training. Come find {obj} then!"
    return f"Every {d} {who} out here training all day. Come find {obj} then!"


def trainer_names():
    names = {}
    for f in ["src/data/trainers_hns.party", "data/hoenn/trainer_parties.party", "src/data/trainers_hoenn.party"]:
        if not os.path.exists(P(f)):
            continue
        for m in re.finditer(r"=== (TRAINER_\w+) ===\n(.*?)(?:\n\n|\Z)", open(P(f)).read(), re.S):
            n = re.search(r"^Name: (.*)$", m.group(2), re.M)
            if n:
                names.setdefault(m.group(1), n.group(1).strip())
    return names


def label(t, kind):
    return "HoennSeek_Text_Seeker_%s_%s" % ("".join(w.capitalize() for w in t[len("TRAINER_"):].split("_")), kind)


def main():
    data = json.load(open(P("data/hoenn/seeker_talk.json")))
    entries = {k: v for k, v in data.items() if not k.startswith("_")}
    trainers = phone_trainers()
    errors = []
    missing = [t for t in trainers if t not in entries]
    extra = [t for t in entries if t not in trainers]
    if missing:
        errors.append("no seeker_talk.json entry for " + ", ".join(missing))
    if extra:
        errors.append("seeker_talk.json entries that aren't phone trainers: " + ", ".join(extra))

    src = scripts()
    bodies = {}
    texts_src = dict(src)
    texts_src[P("data/text/trainers.inc")] = open(P("data/text/trainers.inc")).read().splitlines()
    for f, lines in texts_src.items():
        for i, l in enumerate(lines):
            m = re.match(r"(\w+)::?\s*$", l)
            if m:
                body = []
                for n in lines[i + 1:]:
                    mm = re.match(r'\s*\.string\s+"(.*)"\s*$', n)
                    if not mm:
                        break
                    body.append(mm.group(1))
                if body:
                    bodies.setdefault(m.group(1), "".join(body))
    after = {}
    talk_called = set()
    for f, lines in src.items():
        for i, l in enumerate(lines):
            s = l.strip()
            m = re.match(r"trainerbattle_rematch(?:_double)?\s+(TRAINER_\w+)\s*,", s)
            if m:
                for n in lines[i + 1:i + 4]:
                    mm = re.match(r"\s*msgbox\s+(\w+)", n)
                    if mm:
                        after.setdefault(m.group(1), mm.group(1))
                        break
            if s == "specialvar VAR_RESULT, ShouldTryRematchBattle":
                # the trainer is on the trainerbattle line above
                t = None
                for back in range(i - 1, max(i - 6, -1), -1):
                    mm = re.match(r"\s*trainerbattle_\w+\s+(TRAINER_\w+)", lines[back])
                    if mm:
                        t = mm.group(1)
                        break
                if t and i + 2 < len(lines) and lines[i + 2].strip().startswith("call HoennSeek_EventScript_RematchTalk"):
                    talk_called.add(t)
    for t in trainers:
        if t not in after or after[t] not in bodies:
            errors.append(f"{t}: can't find the msgbox after its trainerbattle_rematch")
        if t not in talk_called:
            errors.append(f"{t}: its talk script doesn't call HoennSeek_EventScript_RematchTalk after ShouldTryRematchBattle")
    names = trainer_names()
    for t in trainers:
        if t in entries and parse_train(t, entries[t].get("train")) is None:
            errors.append(f"{t}: needs \"train\": \"DAY morning|day|night\" (DAY = SUN..SAT)")
        if t not in names:
            errors.append(f"{t}: no Name: in the party files")
    if errors:
        sys.exit("gen_hoenn_seeker_talk.py:\n  " + "\n  ".join(errors))

    texts = ["@ Generated by tools/hoenn/gen_hoenn_seeker_talk.py from data/hoenn/seeker_talk.json. Do not edit.", ""]
    hdr = ["// Generated by tools/hoenn/gen_hoenn_seeker_talk.py from data/hoenn/seeker_talk.json. Do not edit.",
           "// Included by src/hoenn_vs_seeker.c (Vs. Seeker parts 3 and 4).", ""]
    rows = []
    for t in trainers:
        e = entries[t]
        num = label(t, "Number")
        texts += [f"{num}::", f'\t.string "{wrap(e["number"])}$"', ""]
        hdr.append(f"extern const u8 {num}[];")
        talk = []
        for n, line in enumerate(e["talk"], 1):
            lab = label(t, f"Talk{n}")
            texts += [f"{lab}::", f'\t.string "{wrap(line)}$"', ""]
            hdr.append(f"extern const u8 {lab}[];")
            talk.append(lab)
        day, time = parse_train(t, e["train"])
        lab = label(t, "Training")
        texts += [f"{lab}::", f'\t.string "{wrap(train_line(names[t], day, time))}$"', ""]
        hdr.append(f"extern const u8 {lab}[];")
        talk.append(lab)
        lab = label(t, "AfterRematch")  # a copy of their own after-rematch line
        body = bodies[after[t]].rstrip("$")  # re-wrapped like ours (no one-word last lines)
        boxes = [re.sub(r"\\[nl]", " ", b).strip() for b in body.split("\\p")]
        texts += [f"{lab}::", f'\t.string "{wrap(boxes)}$"', ""]
        hdr.append(f"extern const u8 {lab}[];")
        talk.append(lab)
        arr = "sSeekerTalk_" + t[len("TRAINER_"):]
        hdr.append(f"static const u8 *const {arr}[] = {{ " + ", ".join(talk) + " };")
        rows.append(f"    {{ {t}, {num}, {arr}, ARRAY_COUNT({arr}), {day}, {TIMES[time]} }},")
    hdr += ["", "static const struct HoennSeekerTalk sSeekerTalk[] =", "{"] + rows + ["};", ""]
    open(P("data/scripts/hoenn_seeker_talk_texts.inc"), "w").write("\n".join(texts))
    open(P("src/data/hoenn_seeker_talk.h"), "w").write("\n".join(hdr))
    print(f"gen_hoenn_seeker_talk.py: {len(trainers)} phone trainers")


if __name__ == "__main__":
    main()
