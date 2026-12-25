"""tscan.py SRC ADDR [--as FILE] [T1 T2 [STEP]]: is a near-miss a 100-pcode block split? (scheduling.md [DR3])

fmatches SRC's function at ADDR with compilers whose block limit is T (blocklimit.py make, built on
demand as build/sched/cc_ts_T from build/ra/cc_dump) for T = T1..T2 (default 60..127 step 4; mwcc's
limit is 100, the patch takes 1..127). Prints per T the fmatch score and the number of differing lines.
A T that matches means the ROM's split sits elsewhere: add or remove pcodes before it (class-pointer
return views, scheduling.md [SH2]/[DR3]); flat results mean the difference is not a block split.
Don't run several tscans at once on compilers that do not exist yet (they are built concurrently).
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
a = sys.argv[1:]
asf = None
if "--as" in a:
    i = a.index("--as")
    asf = a[i + 1]
    del a[i:i + 2]
src, addr = a[0], a[1]
t1 = int(a[2]) if len(a) > 2 else 60
t2 = min(int(a[3]) if len(a) > 3 else 127, 127)
step = int(a[4]) if len(a) > 4 else 4
for t in range(t1, t2 + 1, step):
    name = "cc_ts_%d" % t
    d = ROOT / "build" / "sched" / name
    if not (d / "mwccarm.exe").exists():
        subprocess.run([sys.executable, str(ROOT / "tools/sched/blocklimit.py"), "make", str(t), "--out", name],
                       capture_output=True, cwd=ROOT)
    cmd = [sys.executable, str(ROOT / "tools/fmatch.py"), src, addr, "--cc=" + str(d)]
    if asf:
        cmd += ["--as", asf]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    out = r.stdout + r.stderr
    m = re.search(r"^(MATCH|DIFF)\s+([\d.]+)%", out, re.M)
    nd = len(re.findall(r"^\s+[0-9a-f]+!", out, re.M))
    print(t, ("%s %s%% (%d lines)" % (m.group(1), m.group(2), nd)) if m else "ERR " + out.strip()[-120:], flush=True)
