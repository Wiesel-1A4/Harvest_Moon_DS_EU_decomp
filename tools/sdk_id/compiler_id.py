"""Score reference builds (same sources, different compilers/flags) against identified HMDS functions.

Reads docs/sdk_matches.tsv (name <-> address) and, for each reference set given, compares the
function of the same name (from the same object stem) with the HMDS bytes.

usage:
  python tools/sdk_id/compiler_id.py pd_sdk.20base pd_sdk.20sp1 pd_sdk.12sp3 ... [--lib "NitroSDK"] [-v]
Prints per set: exact matches / compared, and per object stem a breakdown; -v lists functions whose
result differs between sets.
"""
import argparse
import csv
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import BUILD, ROOT, Hmds, RefObj, compare_sigs  # noqa: E402


def load_tsv(path):
    rows = []
    with open(path, newline="") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            rows.append(r)
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("sets", nargs="+")
    ap.add_argument("--tsv", default=str(ROOT / "docs" / "sdk_matches.tsv"))
    ap.add_argument("--lib", default="", help="only rows whose library starts with this")
    ap.add_argument("-v", action="store_true")
    a = ap.parse_args()
    h = Hmds()
    rows = [r for r in load_tsv(a.tsv) if r["library"].startswith(a.lib)]
    addr_of = {r["name"]: int(r["address"], 16) for r in rows}
    res = {}  # set -> name -> (exact, score, stem)
    for st in a.sets:
        d = BUILD / "refs" / st
        byname = {}
        for o in sorted(d.glob("*.o")):
            for s in RefObj(o, o.stem).sigs:
                s.stem = o.stem
                byname.setdefault(s.name, s)
        out = {}
        for name, addr in addr_of.items():
            r = byname.get(name)
            if r is None or addr not in h.funcs:
                continue
            g, t, ex = compare_sigs(r, h.sig(addr), allow_size_diff=True)
            out[name] = (ex, g / max(t, 1), r.stem)
        res[st] = out
    names = sorted(set().union(*[set(v) for v in res.values()]))
    for st in a.sets:
        o = res[st]
        n_ex = sum(1 for v in o.values() if v[0])
        print(f"{st:24} exact {n_ex:4}/{len(o):4}  avg similarity {sum(v[1] for v in o.values()) / max(len(o), 1):.3f}")
    # per stem
    stems = defaultdict(lambda: defaultdict(lambda: [0, 0]))
    for st in a.sets:
        for name, (ex, sc, stem) in res[st].items():
            stems[stem][st][0] += ex
            stems[stem][st][1] += 1
    print("\nper object (exact/compared):")
    print(f"{'object':28}" + "".join(f"{s.split('.')[-1]:>11}" for s in a.sets))
    for stem in sorted(stems):
        print(f"{stem:28}" + "".join(f"{stems[stem][s][0]:>5}/{stems[stem][s][1]:<5}" for s in a.sets))
    if a.v:
        print("\nfunctions whose result differs between sets:")
        for n in names:
            vals = [res[s].get(n) for s in a.sets]
            if len({v[0] if v else None for v in vals}) > 1:
                print(f"  {n:40} " + " ".join(("Y" if v and v[0] else ("n" if v else "-")) for v in vals))


if __name__ == "__main__":
    main()
