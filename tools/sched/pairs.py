"""pairs.py IN_FMATCH EXP_FMATCH PREFIX [--orig]: split both listings into basic blocks (branch
targets and branches), write each block pair with equal instruction multisets as
PREFIX_in_N.txt / PREFIX_exp_N.txt (input order from IN, expected order from EXP)."""
import re
import sys

BR = re.compile(r"^b(eq|ne|lt|gt|le|ge|hi|ls|cc|cs|mi|pl|vs|vc)? #0x([0-9a-f]+)")


def load(path, orig=False):
    raw = open(path, "rb").read()
    txt = raw.decode("utf-16") if raw[:2] in (b"\xff\xfe", b"\xfe\xff") else raw.decode("utf-8", "replace")
    ol = txt.replace("\r", "").replace("﻿", "").split("\n")
    seq = []
    addr = 0
    col = None
    for l in ol:
        if l.startswith(("DIFF", "MATCH")):
            addr = int(l.split()[2], 16)
            col = None
            seq.append((-1, ".word"))
            continue
        if "original" in l and "compiled" in l:
            col = l.index("compiled")
            continue
        if col is None:
            continue
        try:
            off = int(l[:7].strip(), 16)
        except ValueError:
            continue
        s = (l[9:col] if orig else l[col:]).split("  (")[0].strip()
        s = re.sub(r"\[pc, #0x[0-9a-f]+\]", "=lit", s).replace("-> ", "")
        if s and s != "-":
            seq.append((addr + off, s))
    return seq


def blocks(seq):
    targets = set()
    for a, s in seq:
        m = BR.match(s)
        if m:
            targets.add(int(m.group(2), 16))
    res = []
    cur = []
    for a, s in seq:
        if a in targets and cur:
            res.append(cur)
            cur = []
        if s.startswith(".word"):
            if cur:
                res.append(cur)
            cur = []
            continue
        cur.append(s)
        if BR.match(s) or s.startswith(("pop", "addls pc", "bx ", "ldm sp")) or (s.startswith("pop") and "pc" in s):
            res.append(cur)
            cur = []
    if cur:
        res.append(cur)
    # normalise branch targets
    out = []
    for b in res:
        out.append([re.sub(r" #0x[0-9a-f]+$", " T", x) if BR.match(x) else x for x in b])
    return out


a, b, prefix = sys.argv[1], sys.argv[2], sys.argv[3]
A = blocks(load(a))
B = blocks(load(b, "--orig" in sys.argv))
n = 0
k0 = 0
for x in A:
    for k in range(k0, len(B)):
        if sorted(B[k]) == sorted(x):
            if len(x) >= 4:
                open("%s_in_%d.txt" % (prefix, n), "w", newline="\n").write("\n".join(x) + "\n")
                open("%s_exp_%d.txt" % (prefix, n), "w", newline="\n").write("\n".join(B[k]) + "\n")
                n += 1
            k0 = k + 1
            break
print(n, "pairs;", len(A), len(B), "blocks")
