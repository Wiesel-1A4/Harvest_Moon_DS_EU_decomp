"""Per reference source file: how many of its functions are present in HMDS and match exactly.

Uses docs/sdk_matches.tsv (name -> address) and the objects built by build_refs.py.
Writes docs/sdk_ref_files.tsv:
  repo_path  set  compiler  present  exact  hmds_range  differing_functions

usage: python tools/sdk_id/file_report.py
"""
import csv
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import BUILD, ROOT, Hmds, RefObj, compare_sigs, hexaddr  # noqa: E402
import build_refs as br  # noqa: E402
from match import STEM_PREFIX, canonical_object  # noqa: E402

# reference set -> (build_refs set name, compiler used for this report)
SETS = {
    "pd_sdk.20base": ("pd_sdk", "2.0/base"),
    "pd_msl": ("pd_msl", "2.0/sp1 (-ipa file)"),
    "pd_nns": ("pd_nns", "1.2/sp3"),
    "ntr_sdk.20base": ("ntr_sdk", "2.0/base"),
    "ntr_nns": ("ntr_nns", "1.2/sp3"),
    "st_msl.20sp1": ("st_msl", "2.0/sp1"),
}


def main():
    h = Hmds()
    names, statics, counts = {}, {}, {}
    with open(ROOT / "docs" / "sdk_matches.tsv", newline="") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            a = int(r["address"], 16)
            counts[r["name"]] = counts.get(r["name"], 0) + 1
            m = re.search(r"static in (\S+)", r["evidence"])
            if m:  # static functions: the same name may exist in several objects
                statics[(r["name"], canonical_object(m.group(1)))] = a
            else:
                names.setdefault(r["name"], a)
    sets = br.ref_sets()
    rows = []
    for st, (bset, cc) in SETS.items():
        srcs = sets[bset][1]
        for src, kind in srcs:
            obj = BUILD / "refs" / st / (br.obj_stem(src) + ".o")
            if kind != "c" or not obj.exists():
                continue
            present, exact, diff, addrs = 0, 0, [], []
            canon = canonical_object(STEM_PREFIX.get(st.split(".")[0], "") + obj.stem)
            for s in RefObj(obj).sigs:
                a = statics.get((s.name, canon)) if s.local else names.get(s.name)
                if a is None and s.local and counts.get(s.name) == 1:
                    a = names.get(s.name)  # named from a reference where it was global (pokediamond asm)
                if a is None or a not in h.funcs:
                    continue
                present += 1
                addrs.append(a)
                g, t, ex = compare_sigs(s, h.sig(a), allow_size_diff=True)
                if ex:
                    exact += 1
                else:
                    diff.append(f"{s.name}({100 * g // max(t, 1)}%)")
            if present:
                rng = f"{hexaddr(min(addrs))}-{hexaddr(max(addrs) + h.funcs[max(addrs)][2])}"
                rel = src.relative_to(br.REFS).as_posix()
                rows.append((min(addrs), rel, st, cc, present, exact, rng, " ".join(diff)))
    rows.sort()
    out = ROOT / "docs" / "sdk_ref_files.tsv"
    with open(out, "w", newline="\n") as f:
        f.write("\t".join(["repo_path", "set", "compiler", "present_in_hmds", "exact", "hmds_range",
                           "differing_functions"]) + "\n")
        for r in rows:
            f.write("\t".join(str(x) for x in r[1:]) + "\n")
    full = [r for r in rows if r[4] == r[5]]
    print(f"{len(rows)} reference C files have functions in HMDS; {len(full)} match completely -> {out}")


if __name__ == "__main__":
    main()
