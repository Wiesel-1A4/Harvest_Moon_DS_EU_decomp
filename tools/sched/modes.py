"""modes.py NONE NOPOST NORM K [--zero] [--merge]: enumerate pass-1 orders over all N/P mode choices
for message block K, chain into the pass-2 model (ROM registers), report mode strings giving the
ROM and ours. NONE/NOPOST/NORM are fmatch outputs of cc_none, cc_nopost and the normal compiler.
--zero: the block's first `mov rX, #0` is a live-in (rematerialised) value."""
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import model as sim
import lst
import pass1 as p1

DEFAULT = dict(sim.OPT)
P1 = {"sp_lat": 2, "lit_lat": 2, "cls_load": 2, "ldm_nowb_first": "none", "ldm_first": "base",
      "blk_alias": "object", "ptr_alias": True, "auto_obj": 1, "ldr_lat": 2, "str_lat": 1}
P2 = dict(P1, sp_lat=1)
args = sys.argv[1:]
fa, fb, fc, k = args[0], args[1], args[2], int(args[3])
none = p1.find_block(lst.load(fa), k)
nopost = p1.find_block(lst.load(fb), k)
rom = p1.find_block(lst.load(fc, orig=True), k)
ours = p1.find_block(lst.load(fc), k)
drop = set()
if "--zero" in args:
    drop = {next(i for i, s in enumerate(none) if s.startswith("mov") and s.endswith("#0"))}
src = [s for i, s in enumerate(none) if i not in drop]
origs = [[s] for s in src]
if "--merge" in args:
    src, origs = p1.merge_sp(src)
sim.OPT.update(P1)
inss = p1.rename(src, set())
for i, o in zip(inss, origs):
    i.orig = o
sim.build(inss)
if "-t" in args:
    for i in inss:
        print("%2d %-30s h=%d alap=%d cls=%d" % (i.idx, i.text, i.height, i.alap, i.cls))

rc0 = {}
defined = set()
for i in inss:
    for u in sim._regs(i.uses):
        rc0[u] = rc0.get(u, 0) + 1
    for d, _ in i.defs:
        defined.add(d)
for r in list(rc0):
    if r not in defined:
        rc0[r] += 1
for r in defined:
    rc0.setdefault(r, 0)


def unlock(n, done, left):
    return sum(1 for (s, l) in n.succ.values() if not done[s.idx] and left[s.idx] == 1)


def npick(ready, c, done, left):
    best = ready[0]
    for cand in ready[1:]:
        if not (c < best.alap or cand.alap <= c):
            continue
        if c < best.alap and cand.alap <= c:
            best = cand
            continue
        uc, ub = unlock(cand, done, left), unlock(best, done, left)
        if uc > ub or (uc == ub and (cand.height > best.height or (cand.height == best.height and cand.cls < best.cls))):
            best = cand
    return best


def ppick(ready, rc):
    def score(x):
        s = 16
        us = sim._regs(x.uses)
        for u in us:
            rc[u] -= 1
        for u in us:
            if rc[u] == 0:
                s -= 2
        for d, _ in x.defs:
            if d in (13, 15, 16) or d in us:
                continue
            if rc.get(d, 0) != 0:
                s += 1
        for u in us:
            rc[u] += 1
        return s
    best = ready[0]
    bs = score(best)
    for cand in ready[1:]:
        sc = score(cand)
        if sc < bs:
            best, bs = cand, sc
    return best


results = {}
count = [0]


def apply(c, x, st):
    done, left, earliest, rc, order = st
    for u in sim._regs(x.uses):
        rc[u] -= 1
    done[x.idx] = True
    order.append(x)
    for (s, l) in x.succ.values():
        left[s.idx] -= 1
        earliest[s.idx] = max(earliest[s.idx], c + l)


def copy(st):
    return [list(st[0]), list(st[1]), list(st[2]), dict(st[3]), list(st[4])]


def run(c, busy, st, modes):
    n = len(inss)
    while len(st[4]) < n:
        if busy == 0:
            ready = [i for i in inss if not st[0][i.idx] and st[1][i.idx] == 0 and st[2][i.idx] <= c]
            if ready:
                a = npick(ready, c, st[0], st[1])
                b = ppick(ready, st[3])
                if a is not b:
                    for m, x in (("N", a), ("P", b)):
                        s2 = copy(st)
                        apply(c, x, s2)
                        bz = x.occ
                        c2 = c + 1
                        if bz:
                            bz -= 1
                        run(c2, bz, s2, modes + m)
                    return
                apply(c, a, st)
                busy = a.occ
                modes += "-"
        c += 1
        if busy:
            busy -= 1
    finish(st[4], modes)


def finish(order, modes):
    count[0] += 1
    seq_norm = []
    for i in order:
        for o in i.orig:
            seq_norm.append(p1.norm(o))
    pool = list(rom)
    seq = []
    for o in seq_norm:
        j = next((q for q, x in enumerate(pool) if p1.norm(x) == o), None)
        if j is None:
            return
        seq.append(pool.pop(j))
    for x in pool:
        seq.insert(0, x)
    saved = dict(sim.OPT)
    sim.OPT.update(P2)
    out = sim.run(seq)
    sim.OPT.clear()
    sim.OPT.update(saved)
    key = "ROM" if out == rom else ("ours" if out == ours else None)
    if key:
        results.setdefault(key, []).append((modes, " | ".join(seq_norm)))


n = len(inss)
run(0, 0, [[False] * n, [i.npred for i in inss], [0] * n, dict(rc0), []], "")
print("orders", count[0])
for key in ("ours", "ROM"):
    v = results.get(key, [])
    print(key, len(v))
    for m, o in v[:6]:
        print("  ", m)
    if v and "-v" in args:
        print("   e.g.", v[0][1])
