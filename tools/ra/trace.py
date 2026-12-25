"""trace.py BIN FUNC ATTEMPT [N] (repo root): simplify trace of a dumped colouring attempt (tools/ra/sim.py model):
the last N pushes with the reason (sweep / stuck), degree and cost - shows why a parameter is coloured
late (regalloc.md [RA]).
"""
import sys
sys.path.insert(0, "tools/ra")
import dump
import sim
recs = [r for r in dump.parse(open(sys.argv[1], "rb").read()) if r["name"] == sys.argv[2]]
rec = recs[int(sys.argv[3]) - 1]
N = int(sys.argv[4]) if len(sys.argv) > 4 else 40
nodes, adj = sim.build(rec)
deg = {i: len(adj[i]) for i in nodes}
alive = set(nodes)
order = sorted(nodes)
log = []


def remove(i, why):
    alive.discard(i)
    log.append((i, why, deg[i], nodes[i]["cost"], nodes[i].get("oname", "")))
    for o in adj[i]:
        if o in deg:
            deg[o] -= 1


sweep = 0
while alive:
    progress = True
    while progress:
        progress = False
        rest = []
        sweep += 1
        for i in order:
            if i in alive and deg[i] < sim.K:
                remove(i, "sweep%d" % sweep)
                progress = True
            elif i in alive:
                rest.insert(0, i)
    if not alive:
        break
    best, bv = None, None
    for i in rest:
        f = nodes[i]["flags"]
        v = sim.NEVER if f & 0x80 else sim.ALMOST if f & 0x400 else nodes[i]["cost"] / deg[i]
        if bv is None or v < bv:
            best, bv = i, v
    remove(best, "STUCK c/d=%.3f" % bv)
for i, why, d, c, nm in log[-N:]:
    print("v%-5d %-12s %-18s deg=%-4d cost=%d" % (i, nm, why, d, c))
