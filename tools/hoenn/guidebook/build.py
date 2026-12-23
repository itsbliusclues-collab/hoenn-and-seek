#!/usr/bin/env python3
"""Builds the Hoenn & Seek guidebook as a web page for a phone.

    build.py OUT_DIR --shots DIR

chNN.json holds each chapter's words, route and pins; everything else (levels, chances,
teams, items, maps, sprites) is read from the game's data when this runs, so the book
follows the game. --shots is the folder of emulator screenshots (shots_ch01.py).
Writes OUT_DIR/index.html, style.css and img/.

Professor Oak's Challenge: a Pokémon is NEW at the first stop where the player can catch it
with what they have by then (the chapter's "methods"), in the order of the stops.
"""
import argparse, functools, html, json, os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, ".."))
import art  # noqa: E402
from PIL import Image  # noqa: E402

P = art.P
KINDS = {"item": "Item", "hidden": "Hidden item", "berry": "Berry tree", "trainer": "Trainer", "place": "Place", "person": "Person"}

# The whole book, for the contents. (region, title, places, leader picture, level cap)
CONTENTS = [
    ("Johto", [
        ("The first Badge", "New Bark Town to Violet City", "leader_falkner_hns", 11),
        ("Slowpoke's well", "Route 32 to Azalea Town", "leader_bugsy_hns", 16),
        ("Bright lights", "Ilex Forest to Goldenrod City", "leader_whitney_hns", 21),
        ("The burned tower", "Route 35 to Ecruteak City", "leader_morty_hns", 25),
        ("Across the sea", "Olivine City and Cianwood City", "leader_chuck_hns", 31),
        ("The sick Ampharos", "Back to Olivine City", "leader_jasmine_hns", 36),
        ("The red Gyarados", "Mahogany Town and the Lake of Rage", "leader_pryce_hns", 38),
        ("Radio Tower to Dragon's Den", "Goldenrod City to Blackthorn City", "leader_clair_hns", 45),
        ("The Johto League", "Victory Road and the Elite Four", "champion_lance_hns", 56),
    ]),
    ("Kanto", [
        ("Four Badges by land", "Vermilion, Celadon, Cerulean, Fuchsia", "leader_misty_hns", 64),
        ("Four Badges to Blue", "Pewter, Saffron, Seafoam, Viridian", "leader_blue_hns", 69),
        ("The rematch", "The Elite Four at full strength", "elite_four_karen_hns", 70),
    ]),
    ("Hoenn", [
        ("A new shore", "Slateport City to four Badges", "leader_wattson", 73),
        ("Sky and sea", "Petalburg City to Sootopolis City", "leader_winona", 78),
        ("The Hoenn League", "Ever Grande City, Wallace, Brendan and May", "champion_wallace", 84),
    ]),
    ("Beyond", [
        ("The summit", "Mt. Silver and Red", "red_hns", None),
        ("Legends", "Every legendary, and how to wake it", "eusine_hns", None),
        ("Pangea", "The land before the regions", None, None),
    ]),
]
# Johto's Gym towns on the stitched region map, in its 1816-pixel-wide coordinates.
JOHTO_PINS = [("New Bark Town", 773, 540), ("Violet City", 480, 378), ("Azalea Town", 378, 612), ("Goldenrod City", 283, 498),
              ("Ecruteak City", 347, 226), ("Cianwood City", 34, 528), ("Olivine City", 202, 346), ("Mahogany Town", 574, 238), ("Blackthorn City", 770, 268)]

esc = html.escape


def caps(text):
    """The game writes names in capitals; the book sets them in bold instead (plain for everyday words)."""
    keep = {"HP", "TM", "HM", "PC", "EXP"}
    plain = {"Pokémon", "Badge", "Gym", "Egg", "Bag"}
    def one(m):
        words = [w if w in keep else re.sub(r"[A-Z][A-Zé]+", lambda k: k.group(0).capitalize(), w.replace("POKé", "Poké"))
                 .replace("Pokémon".upper(), "Pokémon") for w in re.split(r"([ -])", m.group(0))]
        nice = "".join(words).replace("PokéMON", "Pokémon").replace("PokéMon", "Pokémon").replace("PokéDEX", "Pokédex").replace("PokéDex", "Pokédex")
        return nice if nice in plain or nice in keep else f"<b>{nice}</b>"
    text = esc(text, quote=False).replace("'", "’")
    return re.sub(r"(?:PROF|EXP|MR)\. (?:[A-Zé]{2,}|[A-Z]\w*)|\b[A-Zé]*[A-Z]{2,}[A-Zé]*(?:[ -][A-Zé]*[A-Z]{2,}[A-Zé]*)*(?: \d+)?", one, text)


# ---------------------------------------------------------------- game data
@functools.lru_cache(None)
def where_rows():
    with tempfile.TemporaryDirectory() as d:
        f = os.path.join(d, "w.json")
        subprocess.run([sys.executable, P("tools/hoenn/where_to_find.py"), "--json", f], check=True, capture_output=True)
        return json.load(open(f))["rows"]


@functools.lru_cache(None)
def species_tokens():
    """Dex number -> SPECIES token."""
    src = art.text("include/constants/pokedex.h")
    body = src[src.index("NATIONAL_DEX_NONE"):]
    names = re.findall(r"NATIONAL_DEX_([A-Z0-9_]+),", body)
    return {i: "SPECIES_" + n for i, n in enumerate(names)}


def wild(location, methods):
    """[{dex, name, day, night, lo, hi}] by chance, best first."""
    out = {}
    for r in where_rows():
        if r["location"] != location or r["method"] not in methods or r.get("cond"):
            continue
        e = out.setdefault(r["dex"], {"dex": r["dex"], "name": r["name"], "day": 0, "night": 0, "lo": 99, "hi": 0})
        lv = [int(x) for x in str(r["level"]).split("-")]
        e["lo"], e["hi"] = min(e["lo"], lv[0]), max(e["hi"], lv[-1])
        # "15% day, 50% night" where they differ; pct alone is then only the larger one
        both = re.match(r"(\d+)% day, (\d+)% night", r.get("pct_text", ""))
        day, night = map(int, both.groups()) if both else (r["pct"], r["pct"])
        if r["time"] in ("Any", "Morning/Day/Evening"):
            e["day"] += day
        if r["time"] in ("Any", "Night"):
            e["night"] += night
    return sorted(out.values(), key=lambda e: -max(e["day"], e["night"]))


@functools.lru_cache(None)
def evolutions():
    import where_to_find as W
    W.load_species_names()
    return W.parse_evos()


def party(trainer):
    """(name, class, [(species token, name, level, item, moves)])"""
    m = re.search(r"=== %s ===\n(.*?)(?=\n=== |\Z)" % trainer, art.text("src/data/trainers_hns.party"), re.S)
    head, *mons = m.group(1).strip().split("\n\n")
    info = dict(l.split(": ", 1) for l in head.split("\n") if ": " in l)
    team = []
    for block in mons:
        first, *rest = block.strip().split("\n")
        name, _, held = first.partition(" @ ")
        lv = next(int(l[7:]) for l in rest if l.startswith("Level: "))
        team.append(("SPECIES_" + re.sub(r"\W+", "_", name.strip().upper()), name.strip(), lv, held.strip(), [l[2:] for l in rest if l.startswith("- ")]))
    return info["Name"].title(), info["Class"].replace(" Hns", ""), team


# ---------------------------------------------------------------- pictures
def trim(im):
    """Cut the black border the GBA draws round a small room."""
    return im.crop(im.point(lambda v: 255 if v > 8 else 0).getbbox())


class Pictures:
    """Writes each picture once and hands back <img> tags with its real size."""
    def __init__(self, out, shots):
        self.dir, self.shots = os.path.join(out, "img"), shots
        os.makedirs(self.dir, exist_ok=True)
        self.size = {}

    def save(self, name, make):
        if name not in self.size:
            im = make()
            im.save(os.path.join(self.dir, name + ".png"))
            self.size[name] = im.size
        return self.size[name]

    def tag(self, name, make, alt="", cls="", scale=1, eager=False):
        w, h = self.save(name, make)
        lazy = "" if eager else ' loading="lazy"'
        return f'<img src="img/{name}.png" width="{round(w * scale)}" height="{round(h * scale)}" alt="{esc(alt)}" class="px {cls}"{lazy}>'

    def mon(self, sp, alt="", scale=1, cls="", eager=False):
        return self.tag("mon_" + art.folder(sp), lambda: art.mon_front(sp), alt, cls, scale, eager)

    def item(self, token, alt="", scale=1):
        return self.tag("item_" + token[5:].lower(), lambda: art.item(token), alt, "it", scale)

    def person(self, name, alt="", scale=1, cls="", eager=False):
        return self.tag("person_" + name, lambda: art.trainer(name), alt, cls, scale, eager)

    def shot(self, name, alt="", cls=""):
        return self.tag("shot_" + name, lambda: trim(Image.open(os.path.join(self.shots, name + ".png")).convert("RGB")), alt, "shot " + cls)


# ---------------------------------------------------------------- blocks
def pin_text(pic, pin):
    note = f'<small>{caps(pin["note"])}</small>' if pin.get("note") else ""
    if pin["kind"] == "trainer":
        name, cls, team = party(pin["trainer"])
        mons = "".join(f'<span>{pic.mon(sp, n, .62)}<i>Lv {lv}</i></span>' for sp, n, lv, _, _ in team)
        return f'<div><strong>{esc(cls)} {esc(name)}</strong><div class="team">{mons}</div>{note}</div>'
    icon = pic.item(pin["item"], "", 1.15) if pin.get("item") else ""
    kind = "" if pin["kind"] in ("place", "person") else f'<small>{KINDS[pin["kind"]]}</small>'
    return f'{icon}<div><strong>{esc(pin["name"])}</strong>{kind}{note}</div>'


def map_figure(pic, m, first, cls=""):
    """One map with its route line and numbered pins, and the key under it."""
    name = m["map"]
    x0, y0, w, h = m["crop"]
    extra = tuple(tuple(e) for e in m.get("extra", []))
    key = f'map_{name}_{x0}_{y0}'
    pic.save(key, lambda: art.map_image(name, "day", extra).crop((x0 * 16, y0 * 16, (x0 + w) * 16, (y0 + h) * 16)))
    lines = ""
    for k in ("route", "route2"):
        if m.get(k):
            # keep the corners only, so the line has round joins instead of a step a tile
            pts = art.walk(name, m[k])
            pts = [p for i, p in enumerate(pts) if i in (0, len(pts) - 1) or (pts[i + 1][0] - p[0], pts[i + 1][1] - p[1]) != (p[0] - pts[i - 1][0], p[1] - pts[i - 1][1])]
            xy = " ".join(f"{(x - x0) * 16 + 8},{(y - y0) * 16 + 10}" for x, y in pts)
            lines += f'<polyline class="case" points="{xy}"/><polyline class="{k}" points="{xy}"/>'
    pins = keys = ""
    for i, p in enumerate(m["pins"], first):
        left, top = ((p["x"] - x0) * 16 + 8) / (w * 16) * 100, ((p["y"] - y0) * 16 + 4) / (h * 16) * 100
        pins += f'<b class="pin {p["kind"]}" style="left:{left:.2f}%;top:{top:.2f}%">{i}</b>'
        keys += f'<li><b class="pin {p["kind"]}">{i}</b>{pin_text(pic, p)}</li>'
    label = f'<figcaption>{esc(m["label"])}</figcaption>' if m.get("label") else ""
    html_ = (f'<figure class="map {cls}" style="--w:{w * 16}">{label}<div class="canvas"><img class="px" src="img/{key}.png" width="{w * 16}" height="{h * 16}" alt="Map of {esc(name.replace("_hns", ""))}" loading="lazy">'
             f'<svg viewBox="0 0 {w * 16} {h * 16}" aria-hidden="true">{lines}</svg>{pins}</div><ol class="key">{keys}</ol></figure>')
    return html_, first + len(m["pins"])


def chance(e, time):
    v = e[time]
    return f'<span class="{time}{" none" if not v else ""}"><i style="width:{v}%"></i><em>{v}%</em></span>' if v else f'<span class="{time} none"><em>no</em></span>'


def wild_table(pic, title, mons, new):
    rows = ""
    for e in mons:
        sp = species_tokens()[e["dex"]]
        lv = f'{e["lo"]}' if e["lo"] == e["hi"] else f'{e["lo"]}–{e["hi"]}'
        rows += (f'<li class="{"new" if e["dex"] in new else ""}">{pic.mon(sp, "", 1)}<div><strong>{esc(e["name"])}</strong>'
                 f'<small>Lv {lv}</small></div><div class="odds">{chance(e, "day")}{chance(e, "night")}</div></li>')
    return f'<section class="wild"><h4>{esc(title)}<span class="day">Day</span><span class="night">Night</span></h4><ul>{rows}</ul></section>'


def oak_blurb(pic, names):
    """names: [(token, name, how)]"""
    if not names:
        return ""
    mons = "".join(f'<li>{pic.mon(sp, "", 1)}<strong>{esc(n)}</strong><small>{caps(how)}</small></li>' for sp, n, how in names)
    word = "one new Pokémon" if len(names) == 1 else f"{len(names)} new Pokémon"
    return (f'<aside class="oak"><header>{pic.person("professor_oak_frlg", "Professor Oak", 1.25)}<p><b>Professor Oak’s Challenge</b>'
            f'Oh! There {"is" if len(names) == 1 else "are"} {word} here!</p></header><ul>{mons}</ul></aside>')


def how(e):
    if e["day"] and not e["night"]:
        return f'Day, {e["day"]}%'
    if e["night"] and not e["day"]:
        return f'Night, {e["night"]}%'
    return f'{max(e["day"], e["night"])}%'


def chapter(pic, ch):
    seen, caught, body, nav = set(), [], "", ""
    extras = {}
    for sp, place, text in ch["oak"]["extra"]:
        extras.setdefault(place, []).append((sp, text))
    name_of = {v: k for k, v in species_tokens().items()}
    for s in ch["stops"]:
        nav += f'<a href="#{s["id"]}">{esc(s["name"])}</a>'
        body += f'<section class="stop" id="{s["id"]}"><h3>{esc(s["name"])}</h3>'
        lead = "<ol class='steps'>" + "".join(f"<li>{caps(t)}</li>" for t in s.get("steps", [])) + "</ol>"
        if s.get("shot"):
            lead += f'<figure class="snap">{pic.shot(s["shot"], s["shot_note"])}<figcaption>{caps(s["shot_note"])}</figcaption></figure>'
        if s.get("battle"):
            body += rival(pic, s["battle"])
        body += f'<div class="lead{" two" if s.get("shot") else ""}">{lead}</div>'
        new = []
        if s.get("starters"):
            body += starters(pic, ch)
            for sp in ("SPECIES_CHIKORITA", "SPECIES_CYNDAQUIL", "SPECIES_TOTODILE"):
                new.append((sp, sp[8:].title(), "Pick one"))
        maps, pins = "", 1
        for m in s.get("maps", []):
            f, pins = map_figure(pic, m, pins)
            maps += f
        if maps:
            body += f'<div class="maps n{len(s["maps"])}{" floors" if s.get("floors") else ""}">{maps}</div>'
        tables = ""
        for loc in s.get("wild", []):
            mons = wild(loc, ch["methods"])
            fresh = {e["dex"] for e in mons} - seen
            seen |= fresh
            new += [(species_tokens()[e["dex"]], e["name"], how(e)) for e in mons if e["dex"] in fresh]
            if mons:
                tables += wild_table(pic, ("Wild on " if loc.startswith("Route") else "Wild in ") + loc.replace(" South Side", ""), mons, fresh)
        for sp, text in extras.get(s["name"], []):
            seen.add(name_of[sp])
            new.append((sp, sp[8:].title(), text))
        body += f'<div class="catch">{tables}{oak_blurb(pic, new)}</div></section>'
        caught += [(sp, n, s["name"].replace("Side trip: ", "")) for sp, n, _ in new]
    # what those can already evolve into under the level cap
    todo = list(caught)
    for sp, n, _ in todo:
        for target, text in evolutions().get(sp, []):
            m = re.match(r"Lv (\d+)$", text)
            if m and int(m.group(1)) <= ch["cap"] and target not in [c[0] for c in caught]:
                entry = (target, target[8:].replace("_", " ").title(), f"{n} at Lv {m.group(1)}")
                caught.append(entry)
                todo.append(entry)
    body += checklist(pic, ch, caught) + gym(pic, ch)
    return nav, body, caught


def starters(pic, ch):
    info = [
        ("SPECIES_CYNDAQUIL", "fire", "Our pick", "Melts Bugsy’s bugs, Jasmine’s Steelix and Pryce’s ice. Johto has few other good Fire types this early."),
        ("SPECIES_TOTODILE", "water", "Steady", "No bad Gym for it in Johto and no standout one either. It’s tough and hits hard."),
        ("SPECIES_CHIKORITA", "grass", "Brave choice", "Falkner’s birds and Bugsy’s bugs both beat Grass, so bring friends for the first two Gyms."),
    ]
    cards = "".join(f'<li class="{t}">{pic.mon(sp, "", 2)}<h4>{sp[8:].title()}</h4><b>{tag}</b><p>{txt}</p></li>' for sp, t, tag, txt in info)
    return f'<ul class="starters">{cards}</ul><p class="aside">{caps(ch["oak"]["starters_note"])}</p>'


def rival(pic, b):
    picks = [("Chikorita", "Cyndaquil"), ("Cyndaquil", "Totodile"), ("Totodile", "Chikorita")]
    rows = "".join(f'<li>{pic.mon("SPECIES_" + a.upper(), a, .8)}<small>you</small><i>vs</i>{pic.mon("SPECIES_" + c.upper(), c, .8)}<small>him, Lv 5</small></li>' for a, c in picks)
    return (f'<div class="rival"><div class="face">{pic.person(b["pic"], "Your rival", 3)}</div><div><h4>Rival battle: {b["who"]}</h4><p class="where">{b["where"]}</p>'
            f'<p>{caps(b["text"])}</p><ul class="match">{rows}</ul><p class="tip"><b>Tip</b> {caps(b["tip"])}</p></div>'
            f'<div class="film">{pic.shot(b["shot2"], "The thief blocks the road")}{pic.shot(b["shot"], "The battle begins")}</div></div>')


def checklist(pic, ch, caught):
    cells = "".join(f'<li><label><input type="checkbox" id="c-{art.folder(sp)}"><span>{pic.mon(sp, "", 1)}<strong>{esc(n)}</strong><small>{caps(w)}</small></span></label></li>' for sp, n, w in caught)
    # only one of the three starters can be picked this early
    total = len(caught) - 2
    return (f'<section class="challenge" id="oak"><header>{pic.person("professor_oak_frlg", "Professor Oak", 2.5)}<div><h3>Professor Oak’s Challenge</h3><p>{caps(ch["oak"]["intro"])}</p>'
            f'<p class="count"><b id="got">0</b> of {total} before Falkner</p></div></header><ul>{cells}</ul><p class="fine">Tap a Pokémon when you’ve caught it. You get one starter now, so {total} is a full page.</p></section>')


def gym(pic, ch):
    g = ch["gym"]
    fig, _ = map_figure(pic, g, 1, "gymmap")
    _, _, team = party(g["leader"])
    held = lambda i: f'<p>{pic.item("ITEM_" + i.upper().replace(" ", "_"), "", 1)} {esc(i)}</p>' if i else ""
    foes = "".join(f'<li>{pic.mon(sp, n, 2)}<div><h5>{n}<span>Lv {lv}</span></h5>{held(it)}<p class="moves">{" ".join(f"<span>{esc(x)}</span>" for x in mv)}</p></div></li>' for sp, n, lv, it, mv in team)
    allies = "".join(f'<li>{pic.mon(sp, "", 1.25)}<div><strong>{sp[8:].title()}</strong><small>{esc(a)}</small><small>{caps(b)}</small></div></li>' for sp, a, b in g["team"])
    prizes = "".join(f'<li>{pic.item(t, "", 1.5)}<div><strong>{caps(a)}</strong><small>{caps(b)}</small></div></li>' for t, a, b in g["rewards"])
    badge = pic.tag("badge_zephyr", lambda: badge_pic(g["badge_index"]), g["badge"], "", 3)
    return (f'<section class="gym" id="gym"><header><div class="who"><p>Violet City Gym</p><h3>{g["name"]}</h3><p class="types">{g["type"]} type <span>weak to {", ".join(g["weak"])}</span></p></div>'
            f'{pic.person(g["pic"], g["name"], 5, "hero")}</header><div class="inside"><div><h4>His team</h4><ul class="foes">{foes}</ul><h4>How to win</h4><p>{caps(g["plan"])}</p><p class="tip"><b>Watch out</b> {caps(g["warning"])}</p>'
            f'<h4>Bring one of these</h4><ul class="allies">{allies}</ul></div><div><h4>Through the Gym</h4>{fig}<div class="prize">{badge}<div><h4>{g["badge"]}</h4><p>Level cap goes from {ch["cap"]} to {g["next_cap"]}</p></div></div><ul class="allies">{prizes}</ul>'
            f'<p class="tested"><b>{g["tested"]}</b> test battles won at Lv {ch["cap"]} with an everyday team and no items</p></div></div></section>'
            f'<section class="stop" id="after"><h3>Before you leave Violet City</h3><ol class="steps">{"".join(f"<li>{caps(t)}</li>" for t in ch["after"])}</ol></section>')


def badge_pic(i):
    im = art.paletted("graphics/trainer_card/hns/combined_badges.png").crop((i * 16, 0, i * 16 + 16, 16))
    return im.crop(im.getbbox())


def region_picture(world):
    """Johto from the stitched world map, with the empty sea of nothing cut out."""
    Image.MAX_IMAGE_PIXELS = None
    im = Image.open(world).convert("RGB")
    k = im.width / 1816
    im = im.crop((0, int(40 * k), int(830 * k), int(797 * k))).resize((1660, 1514), Image.LANCZOS).convert("RGBA")
    im.putdata([(0, 0, 0, 0) if abs(r - 24) + abs(g - 26) + abs(b - 32) < 14 else (r, g, b, 255) for r, g, b, _ in im.getdata()])
    return im.quantize(255)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("--shots", required=True)
    ap.add_argument("--world", required=True, help="johto-kanto.png from render_world_map.py --no-labels")
    a = ap.parse_args()
    pic = Pictures(a.out, a.shots)
    ch = json.load(open(os.path.join(HERE, "ch01.json"), encoding="utf-8"))
    nav, body, caught = chapter(pic, ch)

    w, h = pic.save("johto", lambda: region_picture(a.world))
    pins = "".join(f'<b class="gp" style="left:{x / 830 * 100:.2f}%;top:{(y - 40) / 757 * 100:.2f}%"><i>{n or "Start"}</i><span>{esc(t)}</span></b>' for n, (t, x, y) in enumerate(JOHTO_PINS))
    toc, n = "", 0
    for region, chapters in CONTENTS:
        rows = ""
        for title, places, who, cap in chapters:
            n += 1
            face = pic.person(who, "", 1.25) if who else pic.mon("SPECIES_CELEBI", "", 1.25)
            inner = f'<b>{n}</b>{face}<span><strong>{esc(title)}</strong><small>{esc(places)}</small></span>' + (f'<em>Lv {cap}</em>' if cap else "<em></em>")
            rows += f'<li><a href="#chapter">{inner}</a></li>' if n == 1 else f"<li><div>{inner}</div></li>"
        toc += f'<section class="part"><h3>{region}</h3><ol>{rows}</ol></section>'
    cover = (pic.mon("SPECIES_HO_OH", "Ho-Oh", 3, "hooh", True) + pic.mon("SPECIES_LUGIA", "Lugia", 3, "lugia", True) + pic.mon("SPECIES_RAYQUAZA", "Rayquaza", 3, "ray", True)
             + pic.person("gold_hns", "Your trainer", 4, "gold", True) + "".join(pic.mon("SPECIES_" + s, s.title(), 2, s.lower(), True) for s in ("CHIKORITA", "CYNDAQUIL", "TOTODILE")))
    page = open(os.path.join(HERE, "page.html"), encoding="utf-8").read()
    for k, v in {"COVER": cover, "JOHTO": f'<img class="px" src="img/johto.png" width="{w}" height="{h}" alt="Map of Johto with the Gyms in order">{pins}', "TOC": toc, "NAV": nav,
                 "BODY": body, "NEWCOUNT": str(len(caught) - 2), "CAP": str(ch["cap"]), "HERO": pic.shot("newbark", "New Bark Town")}.items():
        page = page.replace("{{%s}}" % k, v)
    open(os.path.join(a.out, "index.html"), "w", encoding="utf-8").write(page)
    open(os.path.join(a.out, "style.css"), "w").write(open(os.path.join(HERE, "style.css")).read())
    print(len(caught), "Pokémon:", ", ".join(c[1] for c in caught))


if __name__ == "__main__":
    main()
