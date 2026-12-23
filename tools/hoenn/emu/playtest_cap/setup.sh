#!/bin/bash
# Build the self-playing test ROM and its base save, outside the repo.
#   tools/hoenn/emu/playtest_cap/setup.sh [WORK_DIR]     (default: ~/emu/cap)
# The ROM is a copy of the working tree plus testrom.patch: never commit the patched files.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$HERE/../../../.." && pwd)
DIR=${1:-$HOME/emu/cap}
SRC=$DIR/src
mkdir -p "$DIR/cb" "$DIR/log" "$SRC"
gcc -O2 -o "$DIR/harness" "$HERE/../harness.c" -lmgba -lpng
# The build folder goes along, so only the patched files compile again.
(cd "$REPO" && tar cf - --exclude=.git --exclude=dist --exclude=baserom .) | tar xf - -C "$SRC"
cd "$SRC"
[ -d .git ] || { git init -q; git -c user.name=test -c user.email=test@localhost commit -q --allow-empty -m "test ROM"; } # the build asks git for its history
git apply "$HERE/testrom.patch"
make hns -j"$(nproc)"
cp pokehns.gba "$DIR/tt.gba"; cp pokehns.elf "$DIR/tt.elf"
cd "$DIR"
ln -sf tt.gba pt.gba; ln -sf tt.elf pt.elf # fp.py opens pt.* when it's imported
"$HERE/../mkbase.sh" tt.gba tt_0.ss
# Wednesday noon: every leader is in. Battle style SET.
python3 - "$HERE/.." <<'PY'
import sys; sys.path.insert(0, sys.argv[1])
from pt import Emu
e = Emu("tt.gba", "tt.elf")
e.start_clock("tt_0.ss", "tt_1.ss"); e.set_hour("tt_1.ss", "tt_2.ss", 12)
e.set_weekday("tt_2.ss", "tt_3.ss", "WED"); e.set_battle_style("tt_3.ss", "tt_base.ss")
PY
echo "ready: cd $DIR"
