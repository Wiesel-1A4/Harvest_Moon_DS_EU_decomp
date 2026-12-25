"""Union-find over items with the TU layout rules:

* contiguity: a TU covers one contiguous index range in every section, so everything between two
  members of a component (in the same section) belongs to it;
* order: TUs appear in the same order in every section, so two components that are ordered
  differently in two sections must be the same TU.

`Closure.add(a, b)` records a same-TU edge; `Closure.close()` applies the rules to a fixpoint.
"""
import sys
from collections import defaultdict

SECS = [".text", ".init", ".rodata", ".ctor", ".data", ".bss"]


class Closure:
    def __init__(self, db, secs=SECS):
        self.db = db
        self.secs = secs
        self.nodes = [it for it in db.items if it.sec in secs]
        self.idx = {s: [it for it in self.nodes if it.sec == s] for s in secs}
        self.pos = {}
        for s in secs:
            for i, it in enumerate(self.idx[s]):
                self.pos[it] = i
        self.p = {it: it for it in self.nodes}
        self.log = []

    def find(self, x):
        p = self.p
        while p[x] is not x:
            p[x] = p[p[x]]
            x = p[x]
        return x

    def union(self, a, b, why=None):
        a, b = self.find(a), self.find(b)
        if a is b:
            return False
        # keep the lower-address root for determinism
        if b.addr < a.addr:
            a, b = b, a
        self.p[b] = a
        if why:
            self.log.append(why)
        return True

    def spans(self):
        span = defaultdict(dict)
        for it in self.nodes:
            c = self.find(it)
            p = self.pos[it]
            s = span[c].get(it.sec)
            span[c][it.sec] = (p, p) if s is None else (min(s[0], p), max(s[1], p))
        return span

    def close(self, verbose=False):
        changed = True
        while changed:
            changed = False
            span = self.spans()
            for c, d in span.items():
                for sec, (a, b) in d.items():
                    lst = self.idx[sec]
                    for p in range(a, b + 1):
                        if self.union(c, lst[p]):
                            changed = True
            if changed:
                continue
            comps = list(span.keys())
            for i, s1 in enumerate(self.secs):
                for s2 in self.secs[i + 1:]:
                    both = sorted((span[c][s1][0], span[c][s2][0], c) for c in comps
                                  if s1 in span[c] and s2 in span[c])
                    mx = None
                    for a, b, c in both:
                        if mx is not None and b < mx[0]:
                            if verbose:
                                print(f"  order-merge {s1}/{s2}: {self.fmt(mx[1])}  with  {self.fmt(c)}", file=sys.stderr)
                            if self.union(mx[1], c):
                                changed = True
                        if mx is None or b > mx[0]:
                            mx = (b, c)

    def components(self):
        """component root -> {sec: (first_item, last_item)}"""
        span = self.spans()
        out = {}
        for c, d in span.items():
            out[c] = {s: (self.idx[s][a], self.idx[s][b]) for s, (a, b) in d.items()}
        return out

    def fmt(self, c):
        span = self.spans()[self.find(c)]
        parts = []
        for s, (a, b) in span.items():
            parts.append(f"{s} {self.idx[s][a].addr:08x}-{self.idx[s][b].end:08x}")
        return ", ".join(parts)
