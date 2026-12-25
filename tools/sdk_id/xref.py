"""Condensed call-graph view of HMDS functions in a range, using names from docs/sdk_matches.tsv.

usage: python tools/sdk_id/xref.py LO HI      (prints: addr size name | calls -> ... | called by ...)
"""
import csv
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import ROOT, Hmds, hexaddr  # noqa: E402

h = Hmds()
names = {}
tsv = ROOT / "docs" / "sdk_matches.tsv"
if tsv.exists():
    for r in csv.DictReader(open(tsv), delimiter="\t"):
        names[int(r["address"], 16)] = r["name"]


def nm(a):
    if a in names:
        return names[a]
    f = h.func_containing(a)
    if f is not None and f != a:
        return f"{nm(f)}+{a - f:#x}"
    return h.syms.get(a, hex(a))


lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
for a in h.sorted_funcs:
    if not lo <= a < hi:
        continue
    s = h.sig(a)
    calls = [nm(t) for o, t in sorted(s.calls.items())]
    loads = [nm(t) for o, t in sorted(s.loads.items()) if h.func_containing(t) is not None]
    callers = sorted({nm(h.func_containing(c)) if h.func_containing(c) is not None else hex(c)
                      for c in h.callers.get(a, [])})
    print(f"{hexaddr(a)} {s.size:5x} {names.get(a, '-'):34} calls[{', '.join(calls)}]"
          + (f" fptr[{', '.join(loads)}]" if loads else "") + f" <- [{', '.join(callers[:6])}{'…' if len(callers) > 6 else ''}]")
