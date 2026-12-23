"""Packs the guidebook's pictures into a few big sheets, so the page loads a handful of files
instead of a thousand. A picture is placed with CSS: .s classes for sprites (fixed size, --k
scales them) and .m classes for maps and screenshots (as wide as their box).
"""
import os

from PIL import Image

LIMIT = 4096  # iPhones stop drawing much bigger pictures
PAD = 2


def pack(sizes, width):
    """Skyline packing, tallest first. {key: (w, h)} -> ({key: (x, y)}, height)."""
    sky, at, tall = [(0, 0, width)], {}, 0  # (x, y, w) steps, left to right
    for key, (w, h) in sorted(sizes.items(), key=lambda e: (-e[1][1], -e[1][0], str(e[0]))):
        best = None
        for i, (x, _, _) in enumerate(sky):
            if x + w > width:
                break
            y = j = 0
            left = w
            while left > 0:
                y = max(y, sky[i + j][1])
                left -= sky[i + j][2]
                j += 1
            if best is None or (y, x) < best[:2]:
                best = (y, x)
        y, x = best
        at[key] = (x, y)
        tall = max(tall, y + h)
        new = []
        for sx, sy, sw in sky:
            if sx + sw <= x or sx >= x + w:
                new.append((sx, sy, sw))
            else:
                if sx < x:
                    new.append((sx, sy, x - sx))
                if sx + sw > x + w:
                    new.append((x + w, sy, sx + sw - x - w))
        sky = sorted(new + [(x, y + h, w)])
    return at, tall


class Sheet:
    """One group of pictures, written as one or more <name>-N.webp files."""
    def __init__(self, name, sprite):
        self.name, self.sprite, self.pics, self.ids = name, sprite, {}, {}

    def add(self, key, make):
        if key not in self.pics:
            self.pics[key] = make()
            self.ids[key] = f"{self.name}{len(self.ids)}"
        return self.ids[key]

    def write(self, folder):
        """Saves the sheets, returns their CSS."""
        todo, css, n = dict(self.pics), "", 0
        while todo:
            n += 1
            sizes = {k: (p.width + PAD * 2, p.height + PAD * 2) for k, p in todo.items()}
            area = sum(w * h for w, h in sizes.values())
            width = min(LIMIT, max(max(w for w, _ in sizes.values()), int(area ** .5 * 1.05)))
            at, tall = pack(sizes, width)
            if tall > LIMIT:
                at, tall = pack(sizes, LIMIT)
            keep = {k for k, (x, y) in at.items() if y + sizes[k][1] <= LIMIT}
            used_w = max(at[k][0] + sizes[k][0] for k in keep)
            used_h = max(at[k][1] + sizes[k][1] for k in keep)
            sheet = Image.new("RGBA" if self.sprite else "RGB", (used_w, used_h))
            names = []
            for k in keep:
                p, (x, y) = todo.pop(k), at[k]
                if not self.sprite:  # smear the edge so a scaled map shows no seam
                    sheet.paste(p.resize((p.width + PAD * 2, p.height + PAD * 2), Image.NEAREST), (x, y))
                sheet.paste(p, (x + PAD, y + PAD))
                i, names = self.ids[k], names + [self.ids[k]]
                w, h, px, py = p.width, p.height, x + PAD, y + PAD
                if self.sprite:
                    css += f".{i}{{--w:{w};--h:{h};--x:{px};--y:{py}}}"
                else:
                    fx = px / (used_w - w) * 100 if used_w > w else 0
                    fy = py / (used_h - h) * 100 if used_h > h else 0
                    css += f".{i}{{aspect-ratio:{w}/{h};background-size:{used_w / w * 100:.4f}% {used_h / h * 100:.4f}%;background-position:{fx:.4f}% {fy:.4f}%}}"
            file = f"{self.name}-{n}.webp"
            sheet.save(os.path.join(folder, file), lossless=True, quality=60, method=4)
            url = f"background-image:url(img/{file})"
            css += ",".join("." + i for i in names) + "{" + url + (f";--W:{used_w}" if self.sprite else "") + "}\n"
        return css
