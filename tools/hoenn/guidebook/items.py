"""Every item a player can get, for the guidebook's item dex: what it does and where it comes from.

Nothing here is written by hand except EXTRA (what C code gives, which no script mentions) and WORDS.
The rest is read from the game:
  what it does    gItemsInfo, through the preprocessor, so HnS's own #ifs and settings apply
  on the map      item balls, hidden items and berry trees in map.json
  shops           pokemart lists, setitemandprice counters, the badge-by-badge Marts (src/shop.c)
  gifts, prizes   giveitem and its cousins, in any script that something on a map leads to
  wild            what wild Pokémon hold
A script counts for a map only if one of its people, signs, triggers or map scripts leads there, and
a map counts only if you can get to it from NEW BARK TOWN. So a leftover script gives nothing.

    python3 items.py            what was found, and which items a script gives that nothing leads to
"""
import collections, functools, json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, ".."))
import art, mapinfo  # noqa: E402
import gamedata as G  # noqa: E402
import key_item_audit as K  # noqa: E402

P, text = art.P, art.text
GIVE = re.compile(r"^\s*(?:giveitem|additem|finditem|giveitem_msg)\s+(?:[^,\n]*,\s*)?(ITEM_\w+)", re.M)
STD = re.compile(r"^\s*setvar\s+VAR_0x8000\s*,\s*(ITEM_\w+)", re.M)
PRICED = re.compile(r"^\s*setitemandprice\s+(ITEM_\w+)\s*,\s*(\w+)", re.M)
SELL = 2  # a shop pays half (GetItemSellPrice, src/item.c)
HUB = 25  # a script this many maps share is a common one (a phone call, a nurse), not something of theirs


# ---------------------------------------------------------------- what an item is
SPLIT = r"\b(Elec|Fight|[Pp]ara|[Pp]ro|Poké)- (?=[a-z])"  # words the BAG's narrow box broke in two; any other hyphen belongs there


def joined(text):
    """A description without its line breaks."""
    text = re.sub(SPLIT, r"\1", re.sub(r"\s+", " ", text).strip()).replace("Psy chic", "Psychic")
    return re.sub(r"(\w)- (?!and\b|or\b)(\w)", r"\1-\2", text)


@functools.lru_cache(None)
def table():
    """ITEM token -> {name, does, price, pocket, sort, num}, in the bag's own order."""
    src = subprocess.run(["arm-none-eabi-cpp", "-iquote", "include", "-iquote", "src", "-Wno-trigraphs", "-DMODERN=1", "-DTESTING=0", "-DPOKEMON_HNS",
                          "-std=gnu17", "-P", "src/item.c"], cwd=P(), capture_output=True, text=True, check=True).stdout
    said = {n: "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', b)) for n, b in re.findall(r"^static const u8 (\w+)\[\]\s*=\s*_\((.*?)\);", src, re.M | re.S)}
    body = src[src.index("const struct ItemInfo gItemsInfo[] ="):]
    out = {}
    for token, b in re.findall(r"^    \[(ITEM_\w+)\]\s*=\s*\{(.*?)^    \},", body, re.M | re.S):
        words = lambda key: re.search(r"\.%s\s*=(.*?)(?=^\s*\.\w+\s*=|\Z)" % key, b, re.M | re.S)
        d = words("description")
        d = d and ("".join(re.findall(r'"((?:[^"\\]|\\.)*)"', d.group(1))) or said.get(d.group(1).strip().rstrip(","), ""))
        name = re.search(r'\.name\s*=.*_\("((?:[^"\\]|\\.)*)"\)', b)
        price = words("price")
        price = price.group(1).strip().rstrip(",") if price else "0"
        pocket = re.search(r"\.pocket\s*=\s*(\w+)", b)
        sort = re.search(r"\.sortType\s*=\s*ITEM_TYPE_(\w+)", b)
        out[token] = dict(name=name.group(1) if name else "", does=joined((d or "").replace("\\n", " ").replace("\\l", " ")), price=price,
                          pocket=pocket.group(1)[7:] if pocket else "", sort=sort.group(1) if sort else "", num=len(out))
    return out


# ---------------------------------------------------------------- which maps, which scripts
@functools.lru_cache(None)
def labels():
    """label -> (body, the label after it if the script runs on into it, file)."""
    out = {}
    files = [P("data/scripts", f) for f in sorted(os.listdir(P("data/scripts"))) if f.endswith(".inc") and f != "debug.inc" and "frlg" not in f]
    files += [P("data/maps", m, "scripts.inc") for m in built()]
    for f in files:
        if not os.path.exists(f):
            continue
        parts = re.split(r"^(\w+)::?.*$", re.sub(r"@.*", "", open(f, encoding="utf-8").read()), flags=re.M)
        names, bodies = parts[1::2], parts[2::2]
        for i, (n, b) in enumerate(zip(names, bodies)):
            last = (b.strip().split("\n") or [""])[-1].split()
            runs_on = last[:1] and last[0] not in ("end", "return", "goto", "pokemartlistend", ".string", ".byte", ".4byte", ".2byte", "step_end", "gotostd", "endram")
            out[n] = (b, names[i + 1] if (runs_on or not last) and i + 1 < len(names) else None, os.path.basename(f) if "scripts/" in f else os.path.basename(os.path.dirname(f)))
    return out


@functools.lru_cache(None)
def built():
    return {f: m for f, m in K.built_maps() if not f.endswith("_Frlg")}


def leads(label):
    """Every label a script can get to, itself included."""
    seen, todo = set(), [label]
    while todo:
        l = todo.pop()
        if l in seen or l not in labels():
            continue
        seen.add(l)
        body, after, _ = labels()[l]
        todo += [w for w in re.findall(r"\b[A-Za-z]\w{5,}\b", re.sub(r"\.string.*", "", body)) if w in labels()]
        if after:
            todo.append(after)
    return seen


@functools.lru_cache(None)
def starts(m):
    """[(what it is, label)]: everything on a map that runs a script."""
    d = built()[m]
    own = lambda k: d.get(k) or []
    out = [("person", o["script"], o) for o in own("object_events") if o.get("script") not in (None, "0", "0x0", "NULL")]
    out += [("sign", b["script"], b) for b in own("bg_events") if b.get("script")] + [("trigger", c["script"], c) for c in own("coord_events") if c.get("script")]
    return out + [("map", m + "_MapScripts", {})]


@functools.lru_cache(None)
def scripts_of(m):
    """label -> what on this map leads to it first."""
    out = {}
    for kind, label, o in starts(m):
        for l in leads(label):
            out.setdefault(l, (kind, o))
    return out


@functools.lru_cache(None)
def reachable():
    """Maps you can get to from NEW BARK TOWN: edges, warps, and warps in scripts."""
    ids = {m["id"]: f for f, m in built().items()}
    seen, todo = set(), ["NewBarkTown_hns"]
    while todo:
        m = todo.pop()
        if m in seen:
            continue
        seen.add(m)
        d = built()[m]
        near = [c["map"] for c in d.get("connections") or []] + [w["dest_map"] for w in d.get("warp_events") or []]
        for l in scripts_of(m):
            near += re.findall(r"\bMAP_[A-Z0-9_]+\b", labels()[l][0])
        todo += [ids[n] for n in near if n in ids]
    return seen


# ---------------------------------------------------------------- where each item comes from
# What only C code gives: tokens (or where to read them) -> the source's words.
EXTRA = [
    ("Prize", "BARRY, in JOHTO", "ITEM_QUICK_CLAW"), ("Prize", "BARRY, in KANTO", "ITEM_PP_UP"), ("Prize", "BARRY, in HOENN", "ITEM_STAR_PIECE"),
    ("Gift", "yours from the start", "ITEM_EXP_SHARE ITEM_GB_PLAYER"),
    ("Prize", "RYDEL's bike run, MAUVILLE CITY", "ITEM_CARBOS ITEM_PP_UP ITEM_STAR_PIECE"),
    ("Gift", "the CASTFORM scientist, ROUTE 119", "ITEM_HEAT_ROCK ITEM_ICY_ROCK ITEM_DAMP_ROCK ITEM_SMOOTH_ROCK"),
    ("Held", "ABSOL, the one that roams HOENN", "ITEM_RAZOR_CLAW"),
    ("Gift", "PROF. ROWAN, in JOHTO", "ITEM_SOOTHE_BELL"), ("Gift", "PROF. ROWAN, in KANTO", "ITEM_METAL_COAT"), ("Gift", "PROF. ROWAN, in HOENN", "ITEM_RAZOR_FANG"),
    ("Gift", "the diver's crates, on the sea floor", "ITEM_BIG_PEARL ITEM_STAR_PIECE ITEM_PEARL_STRING ITEM_FOCUS_SASH"),
    ("Gift", "the FOSSIL MANIAC, ROUTE 114, for the lost skeleton", "ITEM_ROOT_FOSSIL ITEM_CLAW_FOSSIL"),
    ("Prize", "WALLY in EVER GRANDE, once a week", "ITEM_RARE_CANDY ITEM_PP_UP ITEM_STAR_PIECE ITEM_MAX_REVIVE"),
]
# A pool in C: (kind, words, file, name of the array)
POOLS = [
    ("Gift", "from Mom, when she shops with your savings", "src/hoenn_rewards.c", r"s(?:Pool|Fixed)_\w+"),
    ("Battle Points", "BATTLE FRONTIER exchange corner", "src/data/battle_frontier/battle_frontier_exchange_corner.h", r"sBP\w+Entries2?"),
    ("Pickup", "a Pokémon with PICKUP may find it after a battle", "src/battle_script_commands.c", "sPickupTable"),
    ("Gift", "the stone seller's table", "src/hoenn_specials.c", r"s(?:Evolution|Other)Stones"),
    ("Berry tree", "the hidden orchard's tree, one BERRY a day", "src/hoenn_hidden.c", "sOrchardBerries"),
    ("Made by", "KURT in AZALEA TOWN, from a BERRY", "src/shop.c", "sKurtBallShopItems"),
    ("Prize", "the fishing derby", "src/hoenn_stories_sea.c", "sDerbyPrizes"),
    ("Prize", "GABBY and TY, for a scoop", "src/hoenn_stories_h1_h9.c", r"s(?:First|Later)"),
    ("Gift", "the BERRY MASTER's garden, once it's in order", "src/hoenn_stories_h1_h9.c", "sRare"),
]
# Scripts that many maps share: what to say instead of a place.
SHARED = {
    "EventScript_RockSmashBlueShard": ("Rock Smash", "sometimes in a smashed rock"), "EventScript_RockSmashRedShard": ("Rock Smash", "sometimes in a smashed rock"),
    "EventScript_RockSmashGreenShard": ("Rock Smash", "sometimes in a smashed rock"), "EventScript_RockSmashYellowShard": ("Rock Smash", "sometimes in a smashed rock"),
    "EventScript_RockSmashHeartscale": ("Rock Smash", "sometimes in a smashed rock"),
    "HoennSeek_EventScript_VisitorDuoFirstWin": ("Prize", "FLINT and VOLKNER, the first time you beat them together"),
    "HoennSeek_EventScript_JennyThirdThanks": ("Gift", "OFFICER JENNY, for solved cases"), "HoennSeek_EventScript_JennyFireStone": ("Gift", "OFFICER JENNY, for solved cases"),
    "HoennSeek_EventScript_BrineyPeekoFound": ("Gift", "MR. BRINEY, for finding PEEKO"),
    "HoennSeek_EventScript_GymRareCandies": ("Prize", "each HOENN GYM LEADER"),
    "CableClub_EventScript_DistributeEonTicket": None,
}
SKIP_MAPS = re.compile(r"Test|Heart|Prototype")  # PANGEA's HEART stays a surprise


@functools.lru_cache(None)
def alias():
    """Any ITEM_ token -> the one the item table uses (ITEM_TM05 is ITEM_TM_ROAR)."""
    real = set(re.findall(r"\bITEM_[A-Z0-9_]+\b", "".join(b for b, _, _ in labels().values()) + "".join(text(f) for _, _, f, _ in POOLS) + " ".join(e[2] for e in EXTRA) + text("src/shop.c")))
    for m in built().values():
        real |= set(re.findall(r"\bITEM_[A-Z0-9_]+\b", json.dumps(m)))
    names = sorted(real | set(table()))
    while True:  # the compiler knows them all; what it doesn't know isn't an item
        src = '#include "global.h"\n#include "constants/items.h"\n' + "".join(f"const int item_{t} = {t};\n" for t in names)
        run = subprocess.run(["arm-none-eabi-gcc", "-mthumb", "-mcpu=arm7tdmi", "-mabi=apcs-gnu", "-std=gnu17", "-S", "-O0", "-iquote", "include", "-DMODERN=1", "-DTESTING=0", "-DPOKEMON_HNS",
                              "-x", "c", "-o", "-", "-"], cwd=P(), input=src, capture_output=True, text=True)
        bad = {names[int(n) - 3] for n in re.findall(r"^<stdin>:(\d+):\d+: error", run.stderr, re.M)}
        if not run.returncode:
            break
        if not bad:
            raise RuntimeError(run.stderr[-2000:])
        names = [t for t in names if t not in bad]
    num = {t: int(v) if w == "word" else 0 for t, w, v in re.findall(r"^item_(ITEM_\w+):\s*\n\s*\.(word|space)\s+(-?\d+)", run.stdout, re.M)}
    by = {num[t]: t for t in table() if num.get(t) is not None}
    return {t: by[num[t]] for t in num if num[t] in by}


@functools.lru_cache(None)
def sources():
    """ITEM token -> [(kind, map name or None, words)] in a fixed order, each once."""
    out = collections.defaultdict(list)

    def add(token, kind, m, words=""):
        t = alias().get(token)
        if t and t != "ITEM_NONE" and (kind, m, words) not in out[t]:
            out[t].append((kind, m, words))
    marts = text("src/shop.c")
    for n, name in enumerate("Zero One Two Three Four Five Six Seven Eight".split()):
        got = re.search(r"sShopInventory_%sBadges?\[\] = \{(.*?)\}" % name, marts, re.S).group(1)
        for t in re.findall(r"ITEM_\w+", got):
            if not any(k == "Mart" for k, _, _ in out[alias().get(t, t)]):
                add(t, "Mart", None, "any Mart" + (f", from {n} BADGE{'S' if n > 1 else ''} on" if n else ""))
    use = collections.Counter(l for m in reachable() for l in scripts_of(m))
    for m in sorted(reachable()):
        if SKIP_MAPS.search(m):
            continue
        d = built()[m]
        for o in d.get("object_events") or []:
            it = mapinfo.item_of(o)
            if it:
                add(it, "On the ground", m)
            elif mapinfo.berry_of(o):
                add(mapinfo.berry_of(o), "Berry tree", m)
        for b in d.get("bg_events") or []:
            if b.get("type") == "hidden_item":
                add(b["item"], "Hidden", m)
        for l in scripts_of(m):
            body = labels()[l][0]
            given = GIVE.findall(body) + STD.findall(body) + [t for r in re.findall(r"^\s*randomelement (.*)", body, re.M) for t in re.findall(r"ITEM_\w+", r)]
            looks = scripts_of(m)[l][1].get("graphics_id", "")
            if "ITEM_BALL" in looks or "GFX_POKE_BALL" in looks and "finditem" in body:  # an item ball: on the ground, whatever its script says
                for t in given:
                    add(t, "On the ground", m)
                continue
            if l in SHARED:
                if SHARED[l]:
                    for t in given:
                        add(t, SHARED[l][0], None, SHARED[l][1])
                continue
            if use[l] > HUB:
                continue
            for p in re.findall(r"^\s*pokemart (\w+)", body, re.M):
                for t in re.findall(r"\.2byte (ITEM_\w+)", labels().get(p, ("",))[0]):
                    add(t, "Shop", m)
            for t in given:
                coins = "removecoins" in body
                add(t, "Game Corner" if coins else "Gift", m, "")
    for kind, words, t in EXTRA:
        for one in t.split():
            add(one, kind, None, words)
    for who, t in re.findall(r"\[HOENN_VISITOR_(\w+)\] = \{.*?\.rewardItem = (ITEM_\w+)", text("src/hoenn_visitors.c"), re.S):
        add(t, "Prize", None, f"{'CRASHER ' if who == 'WAKE' else ''}{who}, a visitor from SINNOH")
    for c in json.loads(text("data/hoenn/jenny_cases.json"))["cases"]:
        if c.get("reward"):
            add(c["reward"][0], "Prize", None, f"OFFICER JENNY's case in {G.location(c['city']['map']).upper()}")
    for kind, words, f, name in POOLS:
        for body in re.findall(r"\b%s\[\]\s*=\s*\{(.*?)\};" % name, text(f), re.S):
            for t in re.findall(r"ITEM_\w+", body):
                add(t, kind, None, words)
    for t, holders in held().items():
        add(t, "Held", None, "wild " + ", ".join(f"{n} ({pct}%)" for n, pct in holders[:3]))
    return {t: v for t, v in out.items() if v and t not in K.UNREACHABLE and "E_READER" not in t}


@functools.lru_cache(None)
def held():
    """ITEM token -> [(Pokémon, chance)] for the ones that can be met in the wild."""
    wild = {G.token_of(r): r["name"] for r in G.rows() if r["method"] in G.WILD}
    out = collections.defaultdict(list)
    for sp, body in G.species_bodies().items():
        if sp in wild:
            both = [re.search(r"\.item%s = (ITEM_\w+)" % k, body) for k in ("Common", "Rare")]
            a, b = (x and x.group(1) for x in both)
            if a and a == b:
                out[a].append((wild[sp], 100))
                continue
            for t, pct in ((a, 50), (b, 5)):
                if t and t != "ITEM_NONE":
                    out[t].append((wild[sp], pct))
    return {t: sorted(v, key=lambda e: -e[1]) for t, v in out.items()}


# ---------------------------------------------------------------- the dex pages
GROUPS = [("Poké Balls", "POKE_BALLS"), ("Medicine", "MEDICINE"), ("Battle items", "BATTLE"), ("Evolution items", "EVOLUTION"), ("Held items", "HELD"), ("Berries", "BERRIES"),
          ("Mints", "MINT"), ("Things to sell or trade", "SELL"), ("Everything else", "OTHER"), ("TMs and HMs", "TM_HM"), ("Key items", "KEY_ITEMS")]
SORTS = {"X_ITEM": "BATTLE", "BATTLE_ITEM": "BATTLE", "EVOLUTION_ITEM": "EVOLUTION", "EVOLUTION_STONE": "EVOLUTION", "NATURE_MINT": "MINT", "SELLABLE": "SELL", "RELIC": "SELL", "SHARD": "SELL",
         "FIELD_USE": "OTHER", "FLUTE": "OTHER", "MAIL": "OTHER"}


def group(token):
    t = table()[token]
    if t["pocket"] in ("POKE_BALLS", "TM_HM", "BERRIES", "KEY_ITEMS"):
        return t["pocket"]
    if t["sort"] in SORTS:
        return SORTS[t["sort"]]
    return "MEDICINE" if t["pocket"] == "MEDICINE" else "HELD" if "HELD" in t["sort"] or t["sort"] in ("PLATE", "INCENSE", "GEM") else "OTHER"


@functools.lru_cache(None)
def machines():
    """["Focus Punch", ...]: what TM01, TM02... teach."""
    src = text("include/constants/tms_hms.h")
    src = src[src.index("#define FOREACH_TM(F)"):]
    return [m.replace("_", " ").title() for m in re.findall(r"F\((\w+)\)", src[:src.index("\n\n")])]


def title(token):
    num = table()[token]["name"]
    if num.startswith("TM"):
        return num + " " + machines()[int(num[2:]) - 1]
    if num.startswith("HM"):
        return num + " " + token[8:].replace("_", " ").title()
    name = G.item_name(token).replace("{Pokeblock}", "Pokéblock").replace("'", "’")
    for a, c in (("Gs Ball", "GS Ball"), ("Gb Player", "GB Player"), ("Secretpotion", "SecretPotion"), ("Squirtbottle", "SquirtBottle"), (" To ", " to ")):
        name = name.replace(a, c)
    return name


def price(token):
    """What a shop asks, from "(8 >= 6) ? 5000 * (1): 10000" and the like."""
    c = re.sub(r"\s+", " ", table()[token]["price"])
    choose = lambda m: m.group(2) if eval(m.group(1).replace("&&", " and ").replace("||", " or "), {}) else m.group(3)
    c = re.sub(r"\((\([^()]*\)) \? (\w+) : (\w+)\)", choose, c)  # a choice inside the sum, then the whole
    c = re.sub(r"^(\([^()]*\)) \? (.+?) ?: (.+)$", choose, c)
    return int(eval(c, {}))


PLACE = [("Mahoganytown", "Mahogany Town"), (" Normal", ""), ("SSAqua Room SSE", "S.S. Aqua"), ("Captains", "Captain’s"), ("Maniacs", "Maniac’s"), ("Masters", "Master’s"), ("Familys", "Family’s"),
         ("Copy Cats", "Copycat’s"), ("Raters", "Rater’s"), ("Woodsmans", "Woodsman’s"), ("Dragons Den", "Dragon’s Den"), ("Pokémons", "Pokémon’s"), ("Mr ", "Mr. "), ("Breeders", "Breeder’s"),
         ("Safari Zone Gate Safari Zone", "Safari Zone"), ("Silph Co", "Silph Co."), ("Flat 2 2F", "flats 2F"), ("Lilycove City Lilycove Museum", "Lilycove Museum"), ("Birch's", "Birch’s"),
         ("Tunnel NS", "Underground Path"), ("Victory Road Kanto", "Victory Road (Kanto)"), ("Department Store", "Dept. Store"), ("Puzzle and Reward Chambers", "chambers"),
         ("Ulaula", "Ula’ula"), ("Ula Ula", "Ula’ula"), ("Melemele Isle Surf", "Melemele Surf")]


def place(m):
    """A map's name the way a person would write it."""
    n = G.location(m)
    gate = re.match(r"Gate (?:[A-Z][a-z]+ City )?(.+)", n)
    if gate:
        return gate.group(1) + " gate"
    for a, c in PLACE:
        n = n.replace(a, c)
    n = re.sub(r"\b(Kurt|Scott|Cozmo|Florist|Keeper|Red|Wally|Wanda|Cutter)s (House|Office|Hut)", r"\1’s \2", n).replace("'", "’")
    return re.sub(r" (1F|B1F|2F|3F) \dR$", r" \1", n)


if __name__ == "__main__":
    t, s = table(), sources()
    print(len(t), "items,", len(s), "can be got")
    given = set()
    for b, _, _ in labels().values():
        given |= {alias().get(x) for x in GIVE.findall(b) + STD.findall(b)}
    print("in scripts, but nothing leads there:", sorted(x for x in given - set(s) if x))
    print("no source at all:", " ".join(x[5:] for x in t if x not in s))
    use = collections.Counter(l for m in reachable() for l in scripts_of(m))
    print("shared by several maps:", [(l, n) for l, n in use.most_common() if n > 3 and l not in SHARED and (GIVE.search(labels()[l][0]) or STD.search(labels()[l][0]))])
    for x in sys.argv[1:]:
        print(x, t["ITEM_" + x], s.get("ITEM_" + x))
