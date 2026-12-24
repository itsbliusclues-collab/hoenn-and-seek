# The guidebook (Dec 2026, Aidan)

Read this before you change the guidebook, or when a change to the game makes a page of it wrong.

A visual strategy guide in 18 chapters: the best route, every map with the way drawn on it, items, wild Pokémon, bosses, puzzle answers, and PROF. OAK's Challenge (which species are new at each stop, all 419 placed). It's a web page: Aidan's [private artifact](https://claude.ai/artifact/H6nmrrtR8E3TPwRXJwMuv1). It isn't part of the ROM, or of `regen_all.sh`.

## How it's made

- **`tools/hoenn/guidebook/book.py`** builds it; its docstring lists every command a chapter can use. **`chapters/NN.guide`** holds only what a person has to write: the order, the words, where routes start and end. Maps, items, encounters, teams, levels, journal rumors and win rates are read from the game, so rebuilding picks up most changes by itself.
- **Routes are computed, not drawn** (`mapinfo.py`: walls, heights, ledges, ice, boulders, sideways stairs, currents). A route that no longer exists is listed at the end of the build as `no way from … to …`. Treat that as a bug in the page or in the game: SKY PILLAR's unreachable mural was found this way.
- **Only what you can do yet:** a route uses the field moves the earlier chapters gave you (`have Strength`). Out-of-order chapters break this.
- **Build:** `python3 tools/hoenn/guidebook/book.py OUT --shots DIR --worlds DIR`, about 2 minutes. It needs the arm toolchain, for the preprocessor. The screenshots (`shots.py`, run from `~/emu`) and the three region maps aren't in git; without them their pictures are left out.

## The item dex (`items.py`)

- The last section: every item a player can get, what it does, its price and every place it comes from. It reads scripts, maps, shops and tables, so it needs no writing. A reward given from C or a table it doesn't know has to be added to `EXTRA` or `POOLS`.
- It only counts maps you can walk to from NEW BARK TOWN (`reachable()`). That's how K25's sailor was found standing in a gate no door leads to. When an item you just added is missing, check that first.

## The book files (`bookfile.py`)

- `python3 tools/hoenn/guidebook/bookfile.py SITE OUT` turns the built page into an EPUB, a PDF (about 660 sheets), an offline web copy and a zip of all three, in about 4 minutes. They aren't in git: hand them out from there.
- `bookprint.js` rearranges the page into sheets and fills in page numbers; `print.css` is their look. The EPUB is one picture per sheet with the words and links laid over it, because reflowing text breaks maps with pins. Those pictures are most of the zip's size, so each gets as few colors as it can without looking different (`few_colors`; `pip install imagequant pyoxipng`). The zip is about 100 MB.
- Don't run it, or `book.py`, while `regen_all.sh` or a build is running: they read files the other is rewriting.
- After changing a layout, look for nearly empty sheets and check the EPUB (`pip install epubcheck`).

## Rules

- Puzzle answers go in the map picture. HEADBUTT and ROCK SMASH are always separate lists. A side story shows the face of who it's about (`faces.py`). (Aidan)
- Style and structure come from the old Prima guides, never their words or art.
- The book stops at the gate of PANGEA's HEART. Never describe or quote what's inside.
