"""Item (and other enum) IDs as the HnS build sees them, for the 2.3 story runs:
resolve_consts.py only sees #defines, and ITEM_* are enum values."""
import os, re, subprocess, tempfile
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))


def item_ids(*names):
    src = ['#include "global.h"', '#include "constants/items.h"']
    src += [f"const int hoenn_i_{i} = ({n});" for i, n in enumerate(names)]
    with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as f:
        f.write("\n".join(src) + "\n")
        path = f.name
    out = subprocess.run(["arm-none-eabi-gcc", "-mthumb", "-mcpu=arm7tdmi", "-mabi=apcs-gnu", "-std=gnu17", "-S", "-O0", "-iquote", "include",
                          "-DMODERN=1", "-DTESTING=0", "-DPOKEMON_HNS", "-o", "-", path], cwd=ROOT, capture_output=True, text=True)
    os.unlink(path)
    if out.returncode:
        raise SystemExit(out.stderr[-2000:])
    vals = {}
    for m in re.finditer(r"^hoenn_i_(\d+):\s*\n\s*\.(word|short|space)\s+(-?\d+)", out.stdout, re.M):
        vals[names[int(m.group(1))]] = int(m.group(3)) if m.group(2) != "space" else 0
    return vals


if __name__ == "__main__":
    import sys
    print(item_ids(*sys.argv[1:]))
