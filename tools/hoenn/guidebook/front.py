"""The guidebook's front: cover, the route over each region, and the contents."""
import html, os

from PIL import Image

import art
from sheets import Sheet

esc = html.escape

# Chapter number and place on each region's map, in the map picture's own pixels.
PINS = {
    "johto": [(1, "New Bark Town", 773, 500), (1, "Violet City", 480, 338), (2, "Azalea Town", 378, 572), (3, "Goldenrod City", 283, 458), (4, "Ecruteak City", 347, 186),
              (5, "Cianwood City", 34, 488), (6, "Olivine City", 202, 306), (7, "Mahogany Town", 574, 198), (8, "Blackthorn City", 770, 228)],
    "kanto": [(10, "Vermilion City", 508, 456), (10, "Celadon City", 368, 302), (10, "Fuchsia City", 374, 638), (10, "Lavender Town", 702, 306), (11, "Cerulean City", 520, 146), (11, "Pewter City", 140, 156), (11, "Saffron City", 508, 302), (12, "Cinnabar Island", 176, 766), (12, "Viridian City", 140, 370), (12, "Pallet Town", 140, 499)],
    "hoenn": [(13, "Slateport City", 335, 388), (13, "Rustboro City", 70, 210), (13, "Dewford Town", 134, 488), (13, "Mauville City", 337, 204), (13, "Lavaridge Town", 242, 97),
              (14, "Petalburg City", 114, 330), (14, "Fallarbor Town", 164, 15), (14, "Fortree City", 496, 15), (14, "Lilycove City", 712, 115), (14, "Mossdeep City", 958, 160), (14, "Sootopolis City", 846, 250),
              (15, "Pacifidlog Town", 694, 373), (15, "Ever Grande City", 1083, 290), (15, "Littleroot Town", 216, 388)],
}
SIZE = {"johto": (830, 757), "kanto": (750, 816), "hoenn": (1112, 516)}
SAY = {"johto": "Eight Badges, then the League. Tap a number to open its chapter.",
       "kanto": "Eight more Badges, in the order that keeps the levels fair.",
       "hoenn": "Eight Badges again, a second League, and a lot of water in between."}


def page(pic, chapters, worlds):
    cover = (pic.mon("SPECIES_HO_OH", "Ho-Oh", 3, "hooh") + pic.mon("SPECIES_LUGIA", "Lugia", 3, "lugia") + pic.mon("SPECIES_RAYQUAZA", "Rayquaza", 3, "ray")
             + pic.person("gold_hns", "Your trainer", 4, "gold") + "".join(pic.mon("SPECIES_" + s, s.title(), 2, s.lower()) for s in ("CHIKORITA", "CYNDAQUIL", "TOTODILE")))
    atlas, sheets = "", []
    for region, pins in PINS.items():
        f = worlds and os.path.join(worlds, region + ".png")
        if not f or not os.path.exists(f):
            continue
        sheet = Sheet("w" + region, False)
        cls = sheet.add(region, lambda: Image.open(f).convert("RGB"))
        sheets.append(sheet)
        w, h = SIZE[region]
        dots = "".join(f'<a class="gp" href="#c{n:02d}" style="left:{x / w * 100:.2f}%;top:{y / h * 100:.2f}%"><i>{n}</i><span>{esc(t)}</span></a>' for n, t, x, y in pins)
        atlas += f'<div class="world"><h3>{region.title()}</h3><p>{SAY[region]}</p><div class="globe"><div class="m {cls}" role="img" aria-label="Map of {region.title()} with the chapters in order"></div>{dots}</div></div>'
    toc, regions = "", {}
    for c in chapters:
        regions.setdefault(c["region"], []).append(c)
    for region, cs in regions.items():
        rows = ""
        for c in cs:
            boss = next((v for s in reversed(c["stops"]) for k, v in s["items"] if k == "boss" and ("badge" in v or c.get("face"))), None)
            if c.get("face", "").isupper():
                face = pic.mon("SPECIES_" + c["face"], "", 1.1)
            else:
                import gamedata as G
                face = pic.person(c.get("face") or G.party(boss["head"].split("|")[0].split(",")[0].strip())["pic"], "", 1.1)
            rows += (f'<li><a href="#c{c["n"]:02d}"><b>{c["n"]}</b>{face}<span><strong>{esc(c["title"].replace(chr(39), "’"))}</strong><small>{esc(c["places"])}</small></span>' + (f'<em>Lv {c["cap"]}</em>' if c.get("cap") else "<em></em>") + "</a></li>")
        toc += f'<section class="part {region.lower()}"><h3>{esc(region)}</h3><ol>{rows}</ol></section>'
    toc += '<section class="part"><h3>Reference</h3><ol><li><a href="#pokedex"><b>★</b>' + pic.mon("SPECIES_MEW", "", 1.1) + "<span><strong>The full Pokédex</strong><small>Every Pokémon, and where to find it first</small></span><em></em></a></li>"
    toc += '<li><a href="#items"><b>★</b>' + pic.item("ITEM_MASTER_BALL", 1.6) + "<span><strong>The item dex</strong><small>Every item, what it does and where to get it</small></span><em></em></a></li></ol></section>"
    return (f'<div id="home"><header class="cover"><div class="title"><h1>Hoenn &amp; Seek</h1><p>The complete trainer’s guide</p></div><div class="art">{cover}</div>'
            '<p class="blurb">The best route through Johto, Kanto and Hoenn, with every map, item, Gym and catch along the way</p></header>'
            f'<section class="atlas"><h2>The best route</h2>{atlas}</section>'
            f'<nav class="toc" id="contents" aria-label="Chapters"><h2>What’s inside</h2><div>{toc}</div></nav></div>'), sheets
