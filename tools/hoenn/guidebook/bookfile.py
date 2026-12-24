#!/usr/bin/env python3
"""Turn the finished web guidebook into files people can keep: a paged PDF, an EPUB, an offline web copy, and a zip of all three.

    bookfile.py SITE OUT      SITE is the folder book.py wrote; OUT gets the files

How it works
  1. Copy the site, with its fonts next to it, so it opens without the internet. That copy is the zip's web/ folder.
  2. Print it through Chromium with print.css (864 x 1152 sheets) and bookprint.js, which moves each chapter's title,
     facts and list of stops onto a sheet of its own. The first print tells which sheet each link lands on, and
     the second prints those page numbers. If numbers moved anything, it prints again until they hold still.
  3. EPUB: every sheet becomes a picture with the words and links laid invisibly on top (a "fixed layout" EPUB, how
     scanned strategy guides are made). A normal EPUB lets the reader app reflow the text, which breaks maps with pins.
Needs node with Playwright, and Python's PyMuPDF and Pillow, plus imagequant and pyoxipng, which keep the EPUB small.
"""
import html, io, json, re, shutil, subprocess, sys, urllib.request, zipfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
W, H = 864, 1152
PICTURE = 1296  # an EPUB page's width in pixels: sharp on a phone when zoomed in, still small enough to send
TITLE = "Pokémon HS2: The complete trainer’s guide"
NAME = "HS2-Guidebook"


def offline(site, to):
    """The site plus its fonts, with nothing fetched from the internet."""
    shutil.rmtree(to, ignore_errors=True)
    shutil.copytree(site, to)
    page = (to / "index.html").read_text()
    link = re.search(r'<link rel="stylesheet" href="(https://fonts[^"]+)">\n?', page)
    ask = urllib.request.Request(html.unescape(link.group(1)), headers={"User-Agent": "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 Chrome/130 Safari/537.36"})
    css, faces = urllib.request.urlopen(ask).read().decode(), ""
    (to / "fonts").mkdir()
    for part, face in re.findall(r"/\* ([\w-]+) \*/\s*(@font-face \{.*?\})", css, re.S):
        if part not in ("latin", "latin-ext"):
            continue
        url = re.search(r"url\((https[^)]+)\)", face).group(1)
        name = url.rsplit("/", 1)[1]
        (to / "fonts" / name).write_bytes(urllib.request.urlopen(url).read())
        faces += face.replace(url, "fonts/" + name) + "\n"
    (to / "fonts.css").write_text(faces)
    page = page.replace(link.group(0), '<link rel="stylesheet" href="fonts.css">\n')
    (to / "index.html").write_text(re.sub(r'<meta name="claude:[^>]*>\n?', "", page))


def print_pdf(web, pdf):
    import pymupdf
    numbers, seen = {}, None
    for go in range(5):
        (pdf.parent / "numbers.json").write_text(json.dumps(numbers))
        subprocess.run(["node", HERE / "bookprint.js", web / "index.html", HERE / "print.css", pdf.parent / "numbers.json", pdf, str(W), str(H)], check=True)
        doc = pymupdf.open(pdf)
        numbers = {k: v["page"] + 1 for k, v in doc.resolve_names().items()}
        print(f"print {go + 1}: {len(doc)} pages, {len(numbers)} places linked to, {pdf.stat().st_size / 1e6:.1f} MB", flush=True)
        if numbers == seen:
            return numbers
        seen = numbers
    sys.exit("the page numbers never settled")


def finish_pdf(pdf, chapters):
    """Bookmarks for the reader app's side panel, and a title."""
    import pymupdf
    doc = pymupdf.open(pdf)
    doc.set_toc([[1, name, page] for name, page in chapters])
    doc.set_metadata({"title": TITLE})
    doc.save(str(pdf) + ".new", garbage=3, deflate=True, use_objstms=1)
    Path(str(pdf) + ".new").replace(pdf)


def few_colors(im):
    """The picture as a PNG with as few colors as it can have and still look the same. Most sheets need only
    64, which makes the EPUB about 30% smaller than 256 colors would. No dithering, which would speckle the pixel art and cost more."""
    import imagequant, oxipng
    for most, quality in ((64, 70), (128, 70), (256, 0)):  # quality: 0 to 100, how close it has to come
        try:
            small = imagequant.quantize_pil_image(im, dithering_level=0, max_colors=most, min_quality=quality)
            break
        except RuntimeError:  # can't come that close with so few colors
            continue
    png = io.BytesIO()
    small.save(png, "PNG")
    return oxipng.optimize_from_memory(png.getvalue(), level=2)


def draw(job):
    """One sheet: (number, picture, its words and links as HTML)."""
    import pymupdf
    from PIL import Image
    pdf, first, last = job
    doc, out = pymupdf.open(pdf), []
    for n in range(first, last):
        page = doc[n]
        k = W / page.rect.width
        pix = page.get_pixmap(matrix=pymupdf.Matrix(PICTURE / page.rect.width, PICTURE / page.rect.width), alpha=False)
        im = Image.frombytes("RGB", (pix.width, pix.height), pix.samples)
        box = lambda r: f"left:{r[0] * k:.0f}px;top:{r[1] * k:.0f}px;width:{(r[2] - r[0]) * k:.0f}px;height:{(r[3] - r[1]) * k:.0f}px"
        words = ""
        for b in page.get_text("dict")["blocks"]:
            for line in b.get("lines", []):
                said = "".join(s["text"] for s in line["spans"]).strip()
                if said:
                    words += f'<p style="{box(line["bbox"])};font-size:{line["spans"][0]["size"] * k:.0f}px">{html.escape(said, quote=False)}</p>\n'
        for l in page.get_links():
            to = l.get("page", -1)
            if to >= 0:
                words += f'<a href="p{to + 1:03d}.xhtml" aria-label="Page {to + 1}" style="{box(l["from"])}"></a>\n'
        out.append((n + 1, few_colors(im), words))
    return out


def epub(pdf, chapters, to):
    import pymupdf
    count = len(pymupdf.open(pdf))
    jobs = [(str(pdf), a, min(a + 12, count)) for a in range(0, count, 12)]
    head = '<?xml version="1.0" encoding="utf-8"?>\n<!DOCTYPE html>\n<html xmlns="http://www.w3.org/1999/xhtml" xmlns:epub="http://www.idpf.org/2007/ops" lang="en" xml:lang="en"><head><meta charset="utf-8"/>'
    items = spine = ""
    with zipfile.ZipFile(to, "w") as z, ProcessPoolExecutor() as pool:
        z.writestr("mimetype", "application/epub+zip", zipfile.ZIP_STORED)
        put = lambda name, data: z.writestr(name, data, zipfile.ZIP_DEFLATED)
        put("META-INF/container.xml", '<?xml version="1.0"?>\n<container version="1.0" xmlns="urn:oasis:names:tc:opendocument:xmlns:container"><rootfiles><rootfile full-path="OEBPS/book.opf" media-type="application/oebps-package+xml"/></rootfiles></container>')
        put("META-INF/com.apple.ibooks.display-options.xml", '<?xml version="1.0" encoding="UTF-8"?>\n<display_options><platform name="*"><option name="fixed-layout">true</option><option name="open-to-spread">false</option></platform></display_options>')
        put("OEBPS/page.css", f"html,body{{margin:0;padding:0;width:{W}px;height:{H}px;overflow:hidden}}\nbody{{position:relative}}\nimg{{position:absolute;left:0;top:0;width:{W}px;height:{H}px}}\n"
            "p{position:absolute;margin:0;color:transparent;white-space:nowrap;line-height:1;overflow:hidden}\na{position:absolute;display:block}\n")
        for some in pool.map(draw, jobs):
            for n, picture, words in some:
                z.writestr(f"OEBPS/img/p{n:03d}.png", picture, zipfile.ZIP_STORED)
                put(f"OEBPS/p{n:03d}.xhtml", f'{head}<title>Page {n}</title><meta name="viewport" content="width={W}, height={H}"/><link rel="stylesheet" type="text/css" href="page.css"/></head>\n<body><img src="img/p{n:03d}.png" alt=""/>\n{words}</body></html>')
                items += f'<item id="p{n}" href="p{n:03d}.xhtml" media-type="application/xhtml+xml"/>\n<item id="i{n}" href="img/p{n:03d}.png" media-type="image/png"{" properties=" + chr(34) + "cover-image" + chr(34) if n == 1 else ""}/>\n'
                spine += f'<itemref idref="p{n}"/>\n'
        toc = "".join(f'<li><a href="p{p:03d}.xhtml">{html.escape(name, quote=False)}</a></li>' for name, p in chapters)
        put("OEBPS/nav.xhtml", f'{head}<title>Contents</title></head><body><nav epub:type="toc"><h1>Contents</h1><ol>{toc}</ol></nav></body></html>')
        put("OEBPS/toc.ncx", f'<?xml version="1.0" encoding="UTF-8"?>\n<ncx xmlns="http://www.daisy.org/z3986/2005/ncx/" version="2005-1"><head><meta name="dtb:uid" content="{NAME}"/></head><docTitle><text>{html.escape(TITLE)}</text></docTitle><navMap>'
            + "".join(f'<navPoint id="n{i}" playOrder="{i}"><navLabel><text>{html.escape(name)}</text></navLabel><content src="p{p:03d}.xhtml"/></navPoint>' for i, (name, p) in enumerate(chapters, 1)) + "</navMap></ncx>")
        put("OEBPS/book.opf", f'<?xml version="1.0" encoding="utf-8"?>\n<package xmlns="http://www.idpf.org/2007/opf" version="3.0" unique-identifier="id" prefix="rendition: http://www.idpf.org/vocab/rendition/#">\n<metadata xmlns:dc="http://purl.org/dc/elements/1.1/">'
            f'<dc:identifier id="id">{NAME}</dc:identifier><dc:title>{html.escape(TITLE)}</dc:title><dc:language>en</dc:language><meta property="dcterms:modified">2026-12-23T00:00:00Z</meta>'
            '<meta property="rendition:layout">pre-paginated</meta><meta property="rendition:spread">landscape</meta><meta property="rendition:orientation">auto</meta><meta name="cover" content="i1"/></metadata>\n'
            f'<manifest>\n<item id="nav" href="nav.xhtml" media-type="application/xhtml+xml" properties="nav"/>\n<item id="ncx" href="toc.ncx" media-type="application/x-dtbncx+xml"/>\n<item id="css" href="page.css" media-type="text/css"/>\n{items}</manifest>\n<spine toc="ncx">\n{spine}</spine></package>')


README = """POKEMON HS2 (HEART & SOUL + HOENN & SEEK)
The complete trainer's guide

The same guidebook three ways. Pick the one that suits you.

  {n}.epub   Page by page, for Apple Books and other e-book apps.
  {n}.pdf    The same pages, for anything that opens a PDF, or for printing.
  web/index.html   The web version. Open it on a computer. You can tick off the Pokemon you
                   catch and search the item dex, and it works without the internet.
                   Keep the web folder in one piece.

Heads up: the guide shows puzzle answers, every boss team and where every Pokemon is.
It stops at the gate of Pangea's Heart, so the ending isn't spoiled.

A fan-made guide to a fan-made game. Pokemon belongs to Nintendo, Creatures and Game Freak.
The fonts, Barlow and Kanit, are under the SIL Open Font License.
"""


def main():
    site, out = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()
    out.mkdir(parents=True, exist_ok=True)
    web, pdf, book = out / "web", out / f"{NAME}.pdf", out / f"{NAME}.epub"
    offline(site, web)
    at = print_pdf(web, pdf)
    chapters = [("Cover", 1), ("What’s inside", at["contents"])] + [
        (html.unescape(name), at[i]) for i, name in re.findall(r'<li><a href="#(\w+)"><b>.*?<strong>(.*?)</strong>', (web / "index.html").read_text())]
    chapters = [(f"{int(i)}. {n}" if (i := next((k[1:] for k, p in at.items() if re.fullmatch(r"c\d\d", k) and p == pg), None)) else n, pg) for n, pg in chapters]
    finish_pdf(pdf, chapters)
    epub(pdf, chapters, book)
    with zipfile.ZipFile(out / f"{NAME}.zip", "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr(f"{NAME}/README.txt", README.format(n=NAME))
        for f in [book, pdf, *sorted(p for p in web.rglob("*") if p.is_file())]:
            z.write(f, f"{NAME}/{f.relative_to(out)}")
    for f in (pdf, book, out / f"{NAME}.zip"):
        print(f"{f.name}: {f.stat().st_size / 1e6:.1f} MB")


if __name__ == "__main__":
    main()
