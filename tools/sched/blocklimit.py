"""blocklimit.py: mwcc's 100-pcode block split (scheduling.md [SH2]).

CodeGenStmts.c FUN_004ffc90 (mwccarm 2.0/sp1p5) starts a new pcode block before a statement once
the current block holds more than 100 pcodes (`cmp word [edx+0x28], 0x64` at va 0x4ffcd1). The
split is a scheduling barrier for pass 1 (and for the post-RA peephole); fallthrough blocks are
merged again later (FUN_00502290) only when they hold < 100 pcodes together.

usage (repo root):
  python tools/sched/blocklimit.py make T [--from DIR] [--out NAME]
        copy the compiler (default build/ra/cc_dump, so probe.py --dump works) to build/sched/NAME
        (default cc_thr) with the limit set to T (1..127)
  python tools/sched/blocklimit.py blocks FILE.cpp FUNC [T]
        compile FILE with limit T (default 100) via build/sched/cc_thr and print the first pcode of
        every block (tools/ra/probe.py --dump --pcode)
  python tools/sched/blocklimit.py profile FILE.cpp FUNC LO HI
        for T = LO..HI print where the first split after B1 falls: the count of the first block at a
        statement start is T+1 where the split position moves past that statement
To measure how many pcodes a source change adds before a split: profile both versions.
"""
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OFF = 0x4ffcd1 - 0x401000 + 0x400


def make(t, src=None, name="cc_thr"):
    src = src or os.path.join(ROOT, "build", "ra", "cc_dump")
    if not os.path.isdir(src):
        sys.exit("no %s (python tools/ra/patch_ra.py builds build/ra/cc_dump)" % src)
    d = os.path.join(ROOT, "build", "sched", name)
    os.makedirs(d, exist_ok=True)
    for f in os.listdir(src):
        p = os.path.join(src, f)
        if os.path.isfile(p):
            shutil.copy2(p, os.path.join(d, f))
    setlimit(d, t)
    return d


def setlimit(d, t):
    exe = os.path.join(d, "mwccarm.exe")
    data = bytearray(open(exe, "rb").read())
    if data[OFF - 4:OFF] != bytes.fromhex("66837a28"):
        sys.exit("unexpected bytes at the limit compare")
    data[OFF] = t
    open(exe, "wb").write(bytes(data))


def blocks(copy, func, t):
    d = os.path.join(ROOT, "build", "sched", "cc_thr")
    if not os.path.isdir(d):
        make(t)
    setlimit(d, t)
    r = subprocess.run([sys.executable, "tools/ra/probe.py", copy, func, "--cc=" + d, "--dump", "--pcode"],
                       cwd=ROOT, capture_output=True, text=True)
    L = (r.stdout + r.stderr).split("\n")
    st = [i for i, l in enumerate(L) if l.strip() == "pcode:"]
    if not st:
        sys.exit((r.stdout + r.stderr)[-2000:])
    e = st[1] if len(st) > 1 else len(L)
    out = []
    for i in range(st[0], e):
        if re.match(r"\s+B\d+:$", L[i]):
            out.append((L[i].strip(), re.sub(r"\s+", " ", L[i + 1].strip())[:80] if i + 1 < e else ""))
    return out


def main():
    a = sys.argv[1:]
    if not a:
        sys.exit(__doc__)
    if a[0] == "make":
        src = a[a.index("--from") + 1] if "--from" in a else None
        name = a[a.index("--out") + 1] if "--out" in a else "cc_thr"
        print(make(int(a[1]), src, name))
    elif a[0] == "blocks":
        for b, first in blocks(a[1], a[2], int(a[3]) if len(a) > 3 else 100):
            print("%-5s %s" % (b, first))
    elif a[0] == "profile":
        last = None
        for t in range(int(a[3]), int(a[4]) + 1):
            bl = blocks(a[1], a[2], t)
            pos = bl[2][1] if len(bl) > 2 else None
            if pos != last:
                print("T=%3d first split before: %s" % (t, pos))
                last = pos
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
