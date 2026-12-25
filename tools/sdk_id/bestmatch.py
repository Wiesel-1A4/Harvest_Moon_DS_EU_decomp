"""For each HMDS function in a range, list the best fuzzy reference candidates (any object).

usage: python tools/sdk_id/bestmatch.py LO HI [--sets ...] [--min 0.6] [--top 1] [--unnamed]
"""
import argparse
import csv
import difflib
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import BUILD, ROOT, Hmds, RefObj, hexaddr  # noqa: E402
from match import norm_tokens  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("lo")
    ap.add_argument("hi")
    ap.add_argument("--sets", nargs="*", default=["pd_sdk.20base", "pd_asm", "pd_msl", "pd_nns"])
    ap.add_argument("--min", type=float, default=0.5)
    ap.add_argument("--top", type=int, default=1)
    ap.add_argument("--unnamed", action="store_true", help="skip functions already in docs/sdk_matches.tsv")
    a = ap.parse_args()
    h = Hmds()
    named = {}
    tsv = ROOT / "docs" / "sdk_matches.tsv"
    if tsv.exists():
        for r in csv.DictReader(open(tsv), delimiter="\t"):
            named[int(r["address"], 16)] = r["name"]
    refs = []
    for st in a.sets:
        for o in sorted((BUILD / "refs" / st).glob("*.o")):
            for s in RefObj(o, f"{st}/{o.stem}").sigs:
                s.toks = norm_tokens(s)
                refs.append(s)
    lo, hi = int(a.lo, 16), int(a.hi, 16)
    for addr in h.sorted_funcs:
        if not lo <= addr < hi:
            continue
        if a.unnamed and addr in named:
            continue
        s = h.sig(addr)
        ts = norm_tokens(s)
        scored = []
        for r in refs:
            if r.thumb != s.thumb or abs(r.size - s.size) > max(0x20, s.size // 3):
                continue
            sm = difflib.SequenceMatcher(None, ts, r.toks, autojunk=False)
            if sm.real_quick_ratio() < a.min or sm.quick_ratio() < a.min:
                continue
            scored.append((sm.ratio(), r))
        scored.sort(key=lambda x: -x[0])
        best = [f"{sc:.2f} {r.name}@{r.origin}({r.size:#x})" for sc, r in scored[:a.top] if sc >= a.min]
        print(f"{hexaddr(addr)} {s.size:5x} {named.get(addr, '-'):32} {'  '.join(best)}")


if __name__ == "__main__":
    main()
