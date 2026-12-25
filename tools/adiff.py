"""Aligned diff of an fmatch listing (original vs compiled), robust to size shifts.

usage: python adiff.py fmatch_output.txt [context]
Normalises pc-relative literal offsets and branch targets, aligns with difflib and prints the
differing chunks with original offsets.
"""
import difflib
import re
import sys

path = sys.argv[1]
ctx = int(sys.argv[2]) if len(sys.argv) > 2 else 2
lines = open(path, encoding="utf-8", errors="replace").read().split("\n")
orig, comp = [], []
for l in lines:
    m = re.match(r"\s+([0-9a-f]+)[! ] (.{46}) (.*)$", l)
    if not m:
        continue
    off = int(m.group(1), 16)
    a = m.group(2).rstrip()
    b = m.group(3).rstrip()
    if a and a != "-":
        orig.append((off, a))
    if b and b != "-":
        comp.append((off, b))


def norm(s):
    # [GI]: negative pc offsets, and `b (no reloc)` (target inside the function) == `b #0x...`
    s = s.replace("  (no reloc)", "").replace(" (no reloc)", "")
    s = re.sub(r"\[pc, #-?0x[0-9a-f]+\]", "[pc]", s)
    s = re.sub(r"\[pc, #-?\d+\]", "[pc]", s)
    s = re.sub(r"^(b[a-z]*) #0x[0-9a-f]+$", r"\1 L", s)
    s = re.sub(r"^(b(?:eq|ne|cs|cc|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al)?)$", r"\1 L", s)
    return s


A = [norm(x[1]) for x in orig]
B = [norm(x[1]) for x in comp]
sm = difflib.SequenceMatcher(None, A, B, autojunk=False)
ndiff = 0
if len(sys.argv) > 4:
    lo, hi = int(sys.argv[3], 16), int(sys.argv[4], 16)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        n = max(i2 - i1, j2 - j1)
        for k in range(n):
            o = orig[i1 + k] if i1 + k < i2 else None
            c = comp[j1 + k] if j1 + k < j2 else None
            ref = o[0] if o else (orig[i1][0] if i1 < len(orig) else 0)
            if lo <= ref <= hi:
                print("%s %5s %-44s | %s" % (" " if tag == "equal" else "!", "%x" % o[0] if o else "",
                                             o[1] if o else "", c[1] if c else ""))
    sys.exit(0)
for tag, i1, i2, j1, j2 in sm.get_opcodes():
    if tag == "equal":
        continue
    ndiff += max(i2 - i1, j2 - j1)
    print("---- %s orig[%x..] comp[%x..]" % (tag, orig[i1][0] if i1 < len(orig) else -1,
                                             comp[j1][0] if j1 < len(comp) else -1))
    for k in range(max(0, i1 - ctx), i1):
        print("   %5x   %s" % (orig[k][0], orig[k][1]))
    n = max(i2 - i1, j2 - j1)
    for k in range(n):
        a = "%5x %-44s" % (orig[i1 + k][0], orig[i1 + k][1]) if i1 + k < i2 else " " * 50
        b = comp[j1 + k][1] if j1 + k < j2 else ""
        print(" ! %s | %s" % (a, b))
print("total differing lines: %d of %d / %d" % (ndiff, len(A), len(B)))
