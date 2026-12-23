#!/usr/bin/env python3
"""Write the addresses watch.h needs: watch_syms.py ROM.elf DIR (makes DIR/syms.txt)."""
import os, subprocess, sys
WANT = """gObjectEvents gSprites gMapHeader gMain CB2_Overworld gStringVar4 sFirstTextPrinter sGlobalScriptContext
sGlobalScriptContextStatus gBackupMapLayout gSpecialVar_LastTalked gSaveBlock1Ptr""".split()
elf, out = sys.argv[1:3]
os.makedirs(out, exist_ok=True)
syms = dict((p[2], p[0]) for p in (l.split() for l in subprocess.run(["arm-none-eabi-nm", elf], capture_output=True, text=True, check=True).stdout.splitlines()) if len(p) == 3)
missing = [s for s in WANT if s not in syms]
if missing: sys.exit("not in the ELF: " + ", ".join(missing))
open(os.path.join(out, "syms.txt"), "w").write("".join(f"{s} {syms[s]}\n" for s in WANT))
