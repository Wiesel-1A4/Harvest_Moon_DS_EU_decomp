"""lst.py: read an fmatch listing (first function), resolve literal loads to symbol names.
load(path, orig=False) -> list of (offset, text)."""
import re


def load(path, orig=False, func=0):
    raw = open(path, "rb").read()
    txt = raw.decode("utf-16") if raw[:2] in (b"\xff\xfe", b"\xfe\xff") else raw.decode("utf-8", "replace")
    ol = txt.replace("\r", "").replace("﻿", "").split("\n")
    heads = [i for i, l in enumerate(ol) if l.startswith(("DIFF", "MATCH"))]
    h = heads[func]
    end = heads[func + 1] if func + 1 < len(heads) else len(ol)
    col = ol[h + 1].index("compiled")
    rows = []
    for l in ol[h + 2:end]:
        try:
            off = int(l[:7].strip(), 16)
        except ValueError:
            continue
        s = (l[9:col] if orig else l[col:]).split("  (")[0].strip().replace("-> ", "")
        rows.append((off, s))
    words = {off: s[len(".word "):].strip() for off, s in rows if s.startswith(".word")}
    out = []
    for off, s in rows:
        m = re.match(r"(ldr\w*) (\w+), \[pc, #(0x[0-9a-f]+|\d+)\]", s)
        if m:
            tgt = off + 8 + int(m.group(3), 0)
            s = "%s %s, =%s" % (m.group(1), m.group(2), words.get(tgt, "lit%x" % tgt))
        out.append((off, s))
    return out
