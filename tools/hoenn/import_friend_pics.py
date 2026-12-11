#!/usr/bin/env python3
"""Hoenn & Seek: import the friend trainers' commissioned trainer pics.

Aidan commissioned the three friends' battle pics on Fiverr (delivered
Dec 9 2026 as "PKMNTR_..._Sprites" zips: Char1..3, each with an x1, x2 and
x10 PNG and a background JPG). The x1 PNGs are 64x64 RGBA, which is the
trainer pic size, but use up to 50 colours (the artist's greys drift by a
few points); the GBA needs one 16-colour palette with index 0 transparent.

This tool takes each x1 PNG, reduces its opaque pixels to at most 15
colours by merging the cheapest pair again and again (Lab distance times the
pixels that change, so the artist's one-off near-identical shades go first
and every real colour area keeps its own; no dithering, so flat areas stay flat) and writes an indexed PNG over the
friend's front pic in hoenn-docs/2.1-mockups/friends/. Then
tools/hoenn/install_friend_sprites.py puts it into the build.

  Char1 -> brock      (blue jacket, black hair)
  Char2 -> bridgette  (mustard beanie, green hoodie)
  Char3 -> aidan      (black helmet, goggles, wing suit)

Usage: tools/hoenn/import_friend_pics.py UNZIPPED_DIR
       (the folder holding Char1/ Char2/ Char3/)
"""
import os
import sys

from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
OUT = os.path.join(ROOT, "hoenn-docs/2.1-mockups/friends")
CHARS = {1: "brock", 2: "bridgette", 3: "aidan"}
TRANSPARENT = (115, 197, 164)  # HnS's usual index-0 green, never drawn


def lab(c):
    """sRGB -> CIE L*a*b*: distances there follow what the eye sees, so a
    Poke Ball's red doesn't merge into skin the way it does in RGB."""
    def lin(v):
        v /= 255
        return v / 12.92 if v <= 0.04045 else ((v + 0.055) / 1.055) ** 2.4
    r, g, b = (lin(v) for v in c)
    xyz = (0.4124 * r + 0.3576 * g + 0.1805 * b,
           0.2126 * r + 0.7152 * g + 0.0722 * b,
           0.0193 * r + 0.1192 * g + 0.9505 * b)
    fx, fy, fz = (t ** (1 / 3) if t > 0.008856 else 7.787 * t + 16 / 116
                  for t in (xyz[0] / 0.9505, xyz[1], xyz[2] / 1.089))
    return (116 * fy - 16, 500 * (fx - fy), 200 * (fy - fz))


def to_indexed(path):
    src = Image.open(path).convert("RGBA")
    assert src.size == (64, 64), f"{path}: {src.size}"
    opaque = [(x, y) for y in range(64) for x in range(64)
              if src.getpixel((x, y))[3] >= 128]
    colours = {}
    for p in opaque:
        c = src.getpixel(p)[:3]
        colours[c] = colours.get(c, 0) + 1
    # groups: representative colour -> (pixel count, member colours)
    groups = {c: (n, [c]) for c, n in colours.items()}
    while len(groups) > 15:
        keys = list(groups)
        best = None
        for i, a in enumerate(keys):
            for b in keys[i + 1:]:
                # Cost of a merge: how far apart, times how many pixels
                # change colour (the smaller group's), so rare stray
                # shades go first and big flat areas keep their colour.
                d = sum((x - y) ** 2 for x, y in zip(lab(a), lab(b)))
                d *= min(groups[a][0], groups[b][0])
                if best is None or d < best[0]:
                    best = (d, a, b)
        _, a, b = best
        (na, ma), (nb, mb) = groups.pop(a), groups.pop(b)
        keep = a if na >= nb else b  # the more common colour stays exact
        groups[keep] = (na + nb, ma + mb)
    reps = sorted(groups, key=lambda c: -groups[c][0])
    index = {m: i + 1 for i, r in enumerate(reps) for m in groups[r][1]}
    out = Image.new("P", (64, 64), 0)
    pal = list(TRANSPARENT) + [v for r in reps for v in r]
    pal += [0] * (48 - len(pal))
    out.putpalette(pal + [0] * (768 - 48))
    px = out.load()
    for p in opaque:
        px[p] = index[src.getpixel(p)[:3]]
    return out


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    for n, name in CHARS.items():
        path = os.path.join(sys.argv[1], f"Char{n}", "x1", f"Trainer {n}.png")
        im = to_indexed(path)
        im.save(os.path.join(OUT, f"{name}_front_pic.png"), bits=4)
        print(f"Char{n} -> {name}_front_pic.png ({len(set(im.tobytes())) - 1} colours)")


if __name__ == "__main__":
    main()
