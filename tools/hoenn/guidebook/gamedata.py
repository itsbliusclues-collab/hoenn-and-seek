"""Facts the guidebook reads from the game: wild Pokémon, evolutions, types and what beats them,
trainers' teams, item names, the test battles' win rates and the SEEKER'S JOURNAL.
"""
import functools, json, os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, ".."))
import art  # noqa: E402
import where_to_find as W  # noqa: E402

P, text = art.P, art.text
WILD = ("Grass/cave", "Surf", "Headbutt", "Rock Smash", "Old Rod", "Good Rod", "Super Rod")
TYPES = "NORMAL FIGHTING FLYING POISON GROUND ROCK BUG GHOST STEEL MYSTERY FIRE WATER GRASS ELECTRIC PSYCHIC ICE DRAGON DARK FAIRY".split()


# ---------------------------------------------------------------- species
@functools.lru_cache(None)
def species_tokens():
    """Dex number -> SPECIES token."""
    src = text("include/constants/pokedex.h")
    return {i: "SPECIES_" + n for i, n in enumerate(re.findall(r"NATIONAL_DEX_([A-Z0-9_]+),", src[src.index("NATIONAL_DEX_NONE"):]))}


@functools.lru_cache(None)
def dex_number():
    return {v: k for k, v in species_tokens().items()}


@functools.lru_cache(None)
def species_source():
    """The species table after the preprocessor, so the game's own settings are applied."""
    with tempfile.TemporaryDirectory() as d:
        c = os.path.join(d, "s.c")
        with open(c, "w") as f:
            f.write("".join('#include "%s"\n' % h for h in ("global.h", "data.h", "constants/abilities.h", "constants/items.h", "constants/form_change_types.h",
                                                            "battle_main.h", "pokemon.h", "data/pokemon/species_info.h")))
        run = subprocess.run(["arm-none-eabi-cpp", "-iquote", "include", "-iquote", "src", "-Wno-trigraphs", "-DMODERN=1", "-DTESTING=0", "-DPOKEMON_HNS", "-std=gnu17", c],
                             cwd=P(), capture_output=True, text=True)
    return re.findall(r"^    \[(\d+)\] =\s*(.*?)(?=^    \[\d+\] =|\Z)", run.stdout, re.M | re.S)


@functools.lru_cache(None)
def species_bodies():
    """SPECIES token -> its first block in the table."""
    out = {}
    for _, body in species_source():
        nat = re.search(r"natDexNum = NATIONAL_DEX_(\w+)", body)
        if nat:
            out.setdefault("SPECIES_" + nat.group(1), body)
    return out


@functools.lru_cache(None)
def species_info():
    """SPECIES token -> (types, abilities)."""
    out = {}
    for n, body in species_source():
        ty, ab, nat = (re.search(p, body) for p in (r"\.types = \{ (.*?)\s*\}", r"\.abilities = \{ (.*?)\}", r"natDexNum = NATIONAL_DEX_(\w+)"))
        if ty and nat:
            # a changed type is written "8 >= 6 ? TYPE_NEW : TYPE_OLD"
            kept = re.sub(r"\(?\(?(\d+)\)? >= (\d+) \? (\w+) : (\w+)\)?", lambda m: m.group(3 if int(m.group(1)) >= int(m.group(2)) else 4), ty.group(1))
            types = tuple(dict.fromkeys(t[5:] for t in re.findall(r"TYPE_\w+", kept)))
            out.setdefault("SPECIES_" + nat.group(1), (types, re.findall(r"ABILITY_(\w+)", ab.group(1)) if ab else []))
    return out


@functools.lru_cache(None)
def chart():
    """chart()[attacker][defender] -> multiplier."""
    src = text("src/data/types_info.h")
    newer = {"STL_RS": 1, "PSN_RS": .5, "BUG_RS": 1, "PSY_RS": 2, "FIR_RS": .5, "______": 1}
    out = {}
    for t in TYPES:
        row = re.search(r"\[TYPE_%s\]\s*=\s*\{(.*?)\}" % t, src).group(1)
        cells = [c.strip() for c in row.split(",")][1:len(TYPES) + 1]
        out[t] = {d: newer[c] if c in newer else float(c[2:-1]) for d, c in zip(TYPES, cells)}
    return out


IMMUNE = {"LEVITATE": "GROUND", "WATER_ABSORB": "WATER", "VOLT_ABSORB": "ELECTRIC", "FLASH_FIRE": "FIRE", "DRY_SKIN": "WATER", "LIGHTNING_ROD": "ELECTRIC",
          "MOTOR_DRIVE": "ELECTRIC", "STORM_DRAIN": "WATER", "SAP_SIPPER": "GRASS"}


def weak_to(species, ability=None):
    """[(attacking type, multiplier)] worth using against it, strongest first."""
    types, abilities = species_info()[species]
    ability = ability or (abilities[0] if abilities else "")
    out = []
    for t in TYPES:
        k = 1
        for d in types:
            k *= chart()[t][d]
        if k > 1 and IMMUNE.get(ability) != t:
            out.append((t, k))
    return sorted(out, key=lambda e: -e[1])


@functools.lru_cache(None)
def evolutions():
    """SPECIES token -> [(what it becomes, how)]."""
    W.load_species_names()
    return W.parse_evos()


def token_of(row):
    """The species token of a where-to-find row, regional forms included."""
    base = species_tokens()[row["dex"]]
    m = re.search(r"\((Alola|Galar|Hisui)\)", row["name"])
    return f"{base}_{m.group(1).upper()}" if m else base


# ---------------------------------------------------------------- wild
@functools.lru_cache(None)
def rows():
    with tempfile.TemporaryDirectory() as d:
        f = os.path.join(d, "w.json")
        subprocess.run([sys.executable, P("tools/hoenn/where_to_find.py"), "--json", f], check=True, capture_output=True)
        return json.load(open(f))["rows"]


@functools.lru_cache(None)
def shaken(place):
    """What the "Rock Smash" table of a place is really for. The game keeps one table for both moves
    (RockSmashWildEncounter): a place with trees you can reach uses it for HEADBUTT, one with rocks for
    ROCK SMASH, a few have both, and some have neither, so their table never comes up."""
    import art, mapinfo
    out = set()
    for m in sorted(mapinfo.map_dirs()):
        if m.endswith("_Frlg") or location(m) != place:
            continue
        if any("BREAKABLE_ROCK" in o.get("graphics_id", "") for o in art.map_json(m)["object_events"]):
            out.add("Rock Smash")
        grid, _, _ = art.tiles(m)
        trees = [t for t, v in grid.items() if v[1] == "MB_HEADBUTT_TREE"]
        if trees:
            ways = {t for e in mapinfo.exits(m) for t in e[3]}
            stand = {c[:2] for c in mapinfo.flood(m, ways, frozenset(c for c, _ in mapinfo.NEED), avoid_grass=False)[0]}
            if any((x + dx, y + dy) in stand for x, y in trees for dx, dy in art.STEP):
                out.add("Headbutt")
    return out


@functools.lru_cache(None)
def wild_index():
    out = {}
    for r in rows():
        if r["method"] == "Rock Smash":
            for kind in shaken(r["location"]):
                out.setdefault(r["location"], []).append(dict(r, method=kind))
        elif r["method"] in WILD:
            out.setdefault(r["location"], []).append(r)
    return out


def location(map_name):
    return W.humanize(map_name.split("+")[0]).replace("Dragons Den", "Dragon’s Den")


def wild(place, method, weather=None):
    """[{sp, dex, name, day, night, lo, hi}] by chance, best first. weather: 'rain days'..."""
    out = {}
    for r in wild_index().get(place, []):
        if r["method"] != method or (r.get("cond") or None) != weather:
            continue
        name = re.sub(r"^(Unown).*", r"\1", r["name"])
        e = out.setdefault(name, {"dex": r["dex"], "sp": token_of(r), "name": name, "day": 0, "night": 0, "lo": 999, "hi": 0})
        lv = sorted(int(x) for x in str(r["level"]).split("-"))
        e["lo"], e["hi"] = min(e["lo"], lv[0]), max(e["hi"], lv[-1])
        # "15% day, 50% night" where they differ; pct alone is then only the larger one
        both = re.match(r"(\d+)% day, (\d+)% night", r.get("pct_text", ""))
        day, night = map(int, both.groups()) if both else (r["pct"], r["pct"])
        if r["time"] in ("Any", "Morning/Day/Evening"):
            e["day"] += day
        if r["time"] in ("Any", "Night"):
            e["night"] += night
    return sorted(out.values(), key=lambda e: -max(e["day"], e["night"]))


def weathers(place):
    return sorted({r["cond"] for r in wild_index().get(place, []) if r.get("cond")})


# ---------------------------------------------------------------- items and trainers
def item_name(token):
    """ITEM_TM_ROAR -> TM Roar, ITEM_KINGS_ROCK -> King's Rock."""
    m = re.match(r"ITEM_(TM|HM)_(\w+)", token)
    if m:
        return m.group(1) + " " + m.group(2).replace("_", " ").title()
    return re.sub(r"\b(Hp|Pp)\b", lambda k: k.group(0).upper(), W.item_name(token))


@functools.lru_cache(None)
def parties():
    """TRAINER token -> its block. Later files win, as they do in the build."""
    out = {}
    for f in ("trainers.party", "trainers_hns.party", "trainers_hoenn.party", "hoenn_silver.party"):
        parts = re.split(r"^=== (\w+) ===\n", text("src/data", f), flags=re.M)
        out.update(zip(parts[1::2], parts[2::2]))
    return out


def party(trainer, ace=None):
    """{name, cls, pic, team: [{sp, name, lv, item, moves, ability}]}. ace: the level the game
    raises the strongest one to, where it scales the team (the gaps stay)."""
    block = re.sub(r"/\*.*?\*/", "", parties()[trainer], flags=re.S)
    head, *mons = [b for b in block.strip().split("\n\n") if b.strip()]
    info = dict(l.split(": ", 1) for l in head.split("\n") if ": " in l)
    team = []
    for b in mons:
        first, *rest = b.strip().split("\n")
        name, _, held = first.partition(" @ ")
        name = re.sub(r"\s*\((M|F)\)$", "", name.strip())
        nick = re.match(r"(.+?) \((.+)\)$", name)
        name = nick.group(2) if nick else name
        shown = {"Pikachu-Starter": "Pikachu", "Tauros-Paldea-Combat": "Paldean Tauros"}.get(name, name)
        get = lambda k: next((l[len(k) + 2:].strip() for l in rest if l.startswith(k + ": ")), None)
        sp = "SPECIES_" + re.sub(r"\W+", "_", name.upper().replace("♀", "_F").replace("♂", "_M").replace("'", "")).strip("_")
        team.append(dict(sp=sp, name=shown, lv=int(get("Level") or 100), item=held.strip(), ability=(get("Ability") or "").upper().replace(" ", "_") or None,
                         moves=[l[2:] for l in rest if l.startswith("- ")]))
    if ace:
        top = max(m["lv"] for m in team)
        for m in team:
            m["lv"] += ace - top
    cls = info.get("Class", "").replace(" Hns", "").replace("Pkmn", "Pokémon")
    return dict(name=info.get("Name", "").title().replace("&", " & ").replace("  ", " "), cls=cls, pic=re.sub(r"\W+", "_", info.get("Pic", "").lower().strip()), team=team)


# ---------------------------------------------------------------- the repo's own records
@functools.lru_cache(None)
def tested():
    """Fight name -> (won, fought) knowing the team, from the level-cap playthrough."""
    out = {}
    for name, won, of in re.findall(r"^\| ([^|]+?) \| \d+ \| [^|]+ \| (\d+)/(\d+) \|", text("hoenn-docs/combat-playthrough.md"), re.M):
        out.setdefault(name, (int(won), int(of)))
    return out


@functools.lru_cache(None)
def journal():
    return {e["key"]: e for e in json.loads(text("data/hoenn/journal.json"))["entries"]}


def journal_when(e):
    """A journal entry's days and times as short labels."""
    w = e.get("when") or {}
    out = []
    if w.get("days"):
        out.append(" ".join(d.title() for d in w["days"]))
    if w.get("times"):
        out.append(", ".join(w["times"]).capitalize())
    return out or ([w["text"]] if w.get("text") and "{" not in w["text"] else [])


if __name__ == "__main__":
    known = {t for n, t in species_tokens().items() if 0 < n <= 493}
    print("species without types:", sorted(known - set(species_info())))
    print("team members not known by that name:", sorted({m["sp"] for t in parties() if "Name:" in parties()[t] for m in party(t)["team"]} - set(species_info()))[:40])
