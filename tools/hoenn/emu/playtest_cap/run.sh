#!/bin/bash
# run.sh LO HI SKILL IDS…: trials LO to HI-1 of each fight, one fight per core. Run it from the work folder.
HERE=$(cd "$(dirname "$0")" && pwd)
range="$1 $2 $3"; shift 3
printf '%s\n' "$@" | xargs -P"$(nproc)" -I{} sh -c "python3 '$HERE/combat.py' trial $range {} >> log/{}.txt 2>&1"
