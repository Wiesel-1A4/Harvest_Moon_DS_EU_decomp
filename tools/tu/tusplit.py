"""Recover TU cores from reference evidence (see docs/tu_split.md).

python tools/tu/tusplit.py [--out build/tu_cores.txt]

Pipeline (run_pipeline):
 1. hard edges: string literals <-> referrers, __sinit_* <-> the object it constructs, library
    functions of the same SDK object (docs/sdk_matches.tsv); closure (contiguity + order rules)
 2. soft edge groups are accepted tier by tier (tables -> local data -> function fragments -> calls ->
    shared vtables) only if every member lies inside the text interval allowed by the current cores
    (monotone text<->data mapping); after each round the closure is recomputed and checked against
    the different-TU constraints (duplicate literals, per-TU .data marker words, library objects);
    offending groups are found by bisection and dropped. 'local', 'calls' and 'cotable' only attach
    free items to a core, they never join two cores (joins are recorded as "bridges").
"""
import argparse
import bisect
import sys
from collections import defaultdict

import tulib
import evidence as ev
from closure import Closure

DATA_SECS = [".rodata", ".data", ".bss", ".ctor"]


class Split:
    def __init__(self, db):
        self.db = db
        self.cl = Closure(db)
        self.dups = ev.dup_string_groups(db) + ev.marker_cannot_links(db)
        self.rejected = defaultdict(list)

    # --- constraint checks -------------------------------------------------------------
    def conflicts(self):
        bad = []
        for g in self.dups:
            roots = [id(self.cl.find(s)) for s in g]
            if len(set(roots)) < len(roots):
                bad.append(g)
        return bad

    def text_cores(self):
        comps = self.cl.components()
        return {c: d for c, d in comps.items() if ".text" in d}

    def build_maps(self):
        """Per data section: sorted list of (data_lo, data_hi, text_lo, text_hi) of cores."""
        cores = self.text_cores()
        self.core_of = {}
        maps = {}
        for sec in DATA_SECS:
            lst = []
            for c, d in cores.items():
                if sec in d:
                    lst.append((d[sec][0].addr, d[sec][1].end, d[".text"][0].addr, d[".text"][1].end))
            lst.sort()
            maps[sec] = lst
        self.maps = maps
        self.cores = cores

    def allowed_text(self, item):
        """Text interval [lo, hi) in which the TU of a data item must lie (given current cores)."""
        if item.sec == ".text" or item.sec == ".init":
            return None
        c = self.cl.find(item)
        if c in self.cores:
            d = self.cores[c]
            return d[".text"][0].addr, d[".text"][1].end
        lst = self.maps.get(item.sec, [])
        i = bisect.bisect_right(lst, (item.addr, 1 << 40)) - 1
        lo = lst[i][2] if i >= 0 else 0
        j = i + 1
        hi = lst[j][3] if j < len(lst) else 1 << 32
        return lo, hi

    def func_allowed(self, f):
        """Text interval allowed for a function: its own core span, or the gap between cores."""
        c = self.cl.find(f)
        if c in self.cores:
            d = self.cores[c]
            return d[".text"][0].addr, d[".text"][1].end
        return f.addr, f.end

    # --- applying groups ---------------------------------------------------------------
    def snapshot(self):
        return dict(self.cl.p)

    def restore(self, snap):
        self.cl.p = snap

    def apply(self, groups):
        for edges in groups:
            for a, b, _ in edges:
                self.cl.union(a, b)
        self.cl.close()

    def apply_checked(self, groups, tier):
        """Apply groups; if conflicts appear, bisect to find and drop the offending groups."""
        snap = self.snapshot()
        nconf = len(self.conflicts())
        self.apply(groups)
        if len(self.conflicts()) <= nconf:
            return len(groups)
        self.restore(snap)
        if len(groups) == 1:
            self.rejected[tier].append(groups[0])
            return 0
        mid = len(groups) // 2
        n = self.apply_checked(groups[:mid], tier)
        n += self.apply_checked(groups[mid:], tier)
        return n

    # --- tiers -------------------------------------------------------------------------
    def is_core(self, c):
        """component with more than one function or with data"""
        d = self.cores.get(c)
        if d is None:
            return True  # data-only component
        return d[".text"][0] is not d[".text"][1] or len(d) > 1

    def joins_cores(self, g):
        roots = {id(self.cl.find(x)): self.cl.find(x) for e in g for x in e[:2]}
        return sum(1 for r in roots.values() if r in self.cores and self.is_core(r)) > 1

    def counts(self):
        cnt = defaultdict(lambda: [0, 0])
        for it in self.cl.nodes:
            r = self.cl.find(it)
            cnt[id(r)][0 if it.kind == "function" else 1] += 1
        return cnt

    def run_tier(self, name, make_groups, max_rounds=10, attach_only=False):
        self.bridges = getattr(self, "bridges", [])
        for rnd in range(max_rounds):
            self.build_maps()
            groups = make_groups()
            ok = []
            for g in groups:
                if all(self.cl.find(a) is self.cl.find(b) for a, b, _ in g):
                    continue
                if not self.consistent(g):
                    continue
                ok.append(g)
            if attach_only:
                # apply one by one; never join two existing cores (>1 function, or function + data)
                snap = self.snapshot()
                cnt = self.counts()
                applied = []
                for g in ok:
                    roots = {}
                    for e in g:
                        for x in e[:2]:
                            r = self.cl.find(x)
                            roots[id(r)] = r
                    ncore = sum(1 for k in roots if cnt[k][0] >= 1 and (cnt[k][0] > 1 or cnt[k][1] > 0))
                    if ncore > 1:
                        if rnd == 0:
                            self.bridges.append((name, g))
                        continue
                    tot = [sum(cnt[k][0] for k in roots), sum(cnt[k][1] for k in roots)]
                    for a, b, _ in g:
                        self.cl.union(a, b)
                    cnt[id(self.cl.find(g[0][0]))] = tot
                    applied.append(g)
                self.restore(snap)
                ok = applied
            if not ok:
                break
            n = self.apply_checked(ok, name)
            print(f"  {name} round {rnd}: {len(ok)} consistent groups, {n} applied, "
                  f"{len(self.text_cores())} cores", file=sys.stderr)
            if n == 0:
                break

    def consistent(self, g):
        """every data member's allowed text interval must contain every function member's span"""
        funcs = [x for e in g for x in e[:2] if x.kind == "function" and x.sec == ".text"]
        datas = [x for e in g for x in e[:2] if x.kind != "function"]
        for d in datas:
            iv = self.allowed_text(d)
            if iv is None:
                continue
            for f in funcs:
                flo, fhi = self.func_allowed(f)
                if flo < iv[0] or fhi > iv[1]:
                    return False
        return True

    # group builders
    def table_groups(self, gap=0x2000):
        by = defaultdict(list)
        for t, g, w in ev.table_edges(self.db, window=0x4000):
            by[t].append(g)
        out = []
        for t, gs in by.items():
            gs.sort(key=lambda x: x.addr)
            # cluster by text gaps; keep each cluster as its own group (consistency check decides)
            cl = [[gs[0]]]
            for g in gs[1:]:
                if g.addr - cl[-1][-1].end > gap:
                    cl.append([g])
                else:
                    cl[-1].append(g)
            for c in cl:
                out.append([(t, g, "tbl") for g in c])
        return out

    def local_groups(self, window=0x1000):
        by = defaultdict(list)
        for d, f, w in ev.local_edges(self.db, window=window):
            by[d].append((d, f, w))
        return list(by.values())

    def call_groups(self, window=0x800):
        by = defaultdict(list)
        for g, f, w in ev.call_edges(self.db, window=window):
            by[g].append((g, f, w))
        return list(by.values())

    def init_groups(self):
        """static initializers (.init) <-> the .bss/.data items they touch"""
        out = []
        for it in self.db.items:
            if it.sec != ".init":
                continue
            for r in it.refs_out:
                if r.sec in (".bss", ".data"):
                    out.append([(it, r, "init")])
        return out


def run_pipeline(db, tiers=("strings", "tables", "local", "calls", "cotable"), lib=True):
    import libobjs
    sp = Split(db)
    hard = [ev.string_edges(db), ev.sinit_edges(db)]
    if lib:
        groups = libobjs.groups(db)
        edges = []
        for obj, fs in groups:
            edges += [(a, b, "lib") for a, b in zip(fs, fs[1:])]
        hard.append(edges)
        sp.dups += [[g1[1][0], g2[1][0]] for g1, g2 in zip(groups, groups[1:])]
        sp.lib_groups = groups
    sp.apply(hard)
    print(f"hard edges: {len(sp.text_cores())} comps, conflicts {len(sp.conflicts())}", file=sys.stderr)
    if "tables" in tiers:
        sp.run_tier("tables", sp.table_groups)
    if "local" in tiers:
        sp.run_tier("local", sp.local_groups, attach_only=True)
    # pieces of functions dsd split at branch targets (checked against cannot-links)
    n = sp.apply_checked([[e] for e in ev.fragment_edges(db)], "frag")
    print(f"fragments: {n} applied", file=sys.stderr)
    if "calls" in tiers:
        sp.run_tier("calls", sp.call_groups, attach_only=True)
    if "cotable" in tiers:
        sp.run_tier("cotable", lambda: [[e] for e in ev.cotable_edges(db)], attach_only=True)
    for k, v in sp.rejected.items():
        print(f"rejected {k}: {len(v)}", file=sys.stderr)
    sp.build_maps()
    return sp


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(tulib.ROOT / "build" / "tu_cores.txt"))
    ap.add_argument("--tiers", default="strings,tables,local,calls,cotable")
    args = ap.parse_args()
    db = tulib.load()
    sp = run_pipeline(db, args.tiers.split(","))
    cores = sorted(sp.cores.values(), key=lambda d: d[".text"][0].addr)
    with open(args.out, "w") as f:
        for d in cores:
            line = f"text {d['.text'][0].addr:08x}-{d['.text'][1].end:08x}"
            for sec in (".init", ".rodata", ".ctor", ".data", ".bss"):
                if sec in d:
                    line += f"  {sec} {d[sec][0].addr:08x}-{d[sec][1].end:08x}"
            f.write(line + "\n")
    print(f"{len(cores)} cores -> {args.out}", file=sys.stderr)
    return sp


if __name__ == "__main__":
    main()
