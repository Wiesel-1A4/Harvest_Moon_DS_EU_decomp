"""Find string anchors (function -> string literal) far off the monotone text->data curve."""
import bisect, tulib, evidence
db = tulib.load()
anchors = []
for s in evidence.literals(db):
    for r in s.refs_in:
        if r.sec in (".text", ".init"):
            anchors.append((r.addr, s.addr, s, r))
        elif r.sec == ".rodata":
            for r2 in r.refs_in:
                if r2.sec == ".text": anchors.append((r2.addr, s.addr, s, r))
anchors.sort(key=lambda a: (a[0], a[1]))
# LIS on data addr (non-decreasing)
tails, tidx, prev = [], [], [None]*len(anchors)
for i, a in enumerate(anchors):
    j = bisect.bisect_right(tails, a[1])
    if j == len(tails): tails.append(a[1]); tidx.append(i)
    else: tails[j] = a[1]; tidx[j] = i
    prev[i] = tidx[j-1] if j > 0 else None
chain = []; k = tidx[-1]
while k is not None: chain.append(anchors[k]); k = prev[k]
chain.reverse()
print("anchors", len(anchors), "LIS", len(chain))
cf = [c[0] for c in chain]; cd = [c[1] for c in chain]
out = []
for a in anchors:
    j = bisect.bisect_right(cf, a[0])
    lo = cd[j-1] if j > 0 else cd[0]
    hi = cd[j] if j < len(cd) else cd[-1]
    dist = 0
    if a[1] < lo: dist = lo - a[1]
    elif a[1] > hi: dist = a[1] - hi
    if dist > 0x800:
        out.append((dist, a))
for dist, a in sorted(out, key=lambda x: -x[0]):
    print(f"dist {dist:6x} func {a[0]:08x} string {a[1]:08x} via {a[3].name} {tulib.ascii_string(db, a[2])[:30]!r}")
