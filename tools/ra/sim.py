"""sim.py DUMP.bin FUNC [--attempt N] [--move vA=POS ...] [--drop vN ...] [--cut vA-vB ...] [--show]:
model of mwcc's graph-colouring register allocator (Coloring.c, regalloc.md [RA]), run on the
interference graph of one colouring attempt dumped by build/ra/cc_dump (tools/ra/patch_ra.py).

1. simplify (FUN_00513590): sweep the virtual registers in ascending index order; a node whose
   current degree is < K (K = 14 allocatable registers) is removed (its neighbours' degrees drop by
   1, by 2 for register pairs) and pushed; sweeps repeat while a sweep removed something. When a
   sweep removes nothing, the remaining node with the smallest cost/degree is pushed (ties: the
   highest index; flag 0x80 = never, 0x400 = almost never) and the sweeps resume.
2. select (FUN_00513930): pop (last pushed first); each node takes the lowest-numbered register
   that none of its coloured neighbours holds, among r0-r3, r12, r14 and the callee-saved
   registers opened so far; if there is none, the next callee-saved register (r4, r5, ... r11) is
   opened for the rest of the function and the node retries.

Without options it checks that the model reproduces the dumped stack order and registers.
What-if options (renumber nodes as if created elsewhere, then re-simulate; prints the changed regs):
  --move vA=N    give vA index N (fractional allowed: 37.5 = between v37 and v38)
  --drop vN      remove a node (as if the value did not exist)
  --cut vA-vB    remove the interference edge between vA and vB
  --cost vN=C    give vN spill cost C (what if it had more / fewer weighted uses)
  --add vA-vB    add an interference edge (vB may be a real register rN): "what if vA were live
                 where vB is" - e.g. a value kept live into a later block (regalloc.md [N2])
  --show         print the full simulated colouring order
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import dump  # noqa: E402

K = 14
NEVER, ALMOST = 3.4028234663852886e+38, 1.7014117331926443e+38
VOLATILE = [0, 1, 2, 3, 12, 14]
CALLEE = [4, 5, 6, 7, 8, 9, 10, 11]


def build(rec):
    nodes = {}
    for nd in rec["order"]:
        nodes[nd["idx"]] = dict(nd)
    adj = {i: set(n["nbrs"]) for i, n in nodes.items()}
    return nodes, adj


def simplify(nodes, adj, key):
    """key: idx -> sort key (index order). Returns the push order."""
    deg = {i: len(adj[i]) for i in nodes}
    pair = {i for i, n in nodes.items() if n["flags"] & 0x200}
    alive = set(nodes)
    order = sorted(nodes, key=lambda i: key[i])
    pushed = []

    def remove(i):
        alive.discard(i)
        pushed.append(i)
        for o in adj[i]:
            if o in deg:
                deg[o] -= 2 if (i in pair or o in pair) else 1

    while alive:
        progress = True
        rest = []
        while progress:
            progress = False
            rest = []
            for i in order:
                if i not in alive:
                    continue
                if deg[i] < K:
                    remove(i)
                    progress = True
                else:
                    rest.insert(0, i)
        if not alive:
            break
        best, bv = None, None
        for i in rest:
            f = nodes[i]["flags"]
            v = NEVER if f & 0x80 else ALMOST if f & 0x400 else nodes[i]["cost"] / deg[i]
            if bv is None or v < bv:
                best, bv = i, v
        remove(best)
    return pushed


def select(nodes, adj, stack, fixed):
    reg = dict(fixed)
    pair = {i for i, n in nodes.items() if n["flags"] & 0x200}
    avail = set(VOLATILE)
    cursor = 0
    for i in stack:
        while True:
            busy = set()
            for o in adj[i]:
                r = reg.get(o, -1)
                if r != -1:
                    busy.add(r)
                    if o in pair:
                        busy.add(r + 1)
            free = avail - busy
            got = -1
            if i in pair:
                got = next((r for r in range(0, 16, 2) if r in free and r + 1 in free), -1)
            elif free:
                got = min(free)
            if got == -1 and cursor < len(CALLEE):
                avail.add(CALLEE[cursor])
                cursor += 1
                continue
            reg[i] = got
            break
    return reg


def vn(s):
    return int(s.lstrip("vr"))


def main():
    a = sys.argv[1:]
    path, func = a[0], a[1]
    attempt = -1
    moves, drops, cuts, costs, adds = {}, set(), [], {}, []
    show = "--show" in a
    k = 2
    while k < len(a):
        if a[k] == "--attempt":
            attempt = int(a[k + 1]) - 1
            k += 2
        elif a[k] == "--move":
            v, p = a[k + 1].split("=")
            moves[vn(v)] = float(p)
            k += 2
        elif a[k] == "--drop":
            drops.add(vn(a[k + 1]))
            k += 2
        elif a[k] == "--cost":
            v, c = a[k + 1].split("=")
            costs[vn(v)] = float(c)
            k += 2
        elif a[k] == "--cut":
            x, y = a[k + 1].split("-")
            cuts.append((vn(x), vn(y)))
            k += 2
        elif a[k] == "--add":
            x, y = a[k + 1].split("-")
            adds.append((vn(x), vn(y)))
            k += 2
        else:
            k += 1
    recs = [r for r in dump.parse(open(path, "rb").read()) if func in r["name"]]
    rec = recs[attempt]
    nodes, adj = build(rec)
    fixed = {i: (r if r != -1 else i) for i, (r, _f) in enumerate(rec["final"]) if i not in nodes}
    for i in range(16):
        fixed[i] = i
    # check
    key = {i: i for i in nodes}
    pushed = simplify(nodes, adj, key)
    stack = pushed[::-1]
    dumped = [n["idx"] for n in rec["order"]]
    reg0 = select(nodes, adj, stack, fixed)
    ok_order = stack == dumped
    ok_reg = all(reg0[i] == nodes[i]["reg"] for i in nodes)
    print("model: stack order %s, registers %s (%d nodes)" % (
        "OK" if ok_order else "DIFFERS", "OK" if ok_reg else "DIFFER", len(nodes)))
    if not ok_order:
        for j, (x, y) in enumerate(zip(stack, dumped)):
            if x != y:
                print("  first difference at #%d: model v%d, dump v%d" % (j, x, y))
                break
    if not (moves or drops or cuts or costs or adds):
        if show:
            for j, i in enumerate(stack):
                print("  #%-4d v%-5d -> r%d" % (j, i, reg0[i]))
        return
    for d in drops:
        for o in adj.pop(d, ()):
            if o in adj:
                adj[o].discard(d)
        nodes.pop(d, None)
    for v, c in costs.items():
        nodes[v]["cost"] = c
    for x, y in cuts:
        adj[x].discard(y)
        adj[y].discard(x)
    for x, y in adds:
        for p, q in ((x, y), (y, x)):
            if p in adj:
                adj[p].add(q)
    key ={i: moves.get(i, i) for i in nodes}
    stack = simplify(nodes, adj, key)[::-1]
    reg1 = select(nodes, adj, stack, fixed)
    for j, i in enumerate(stack):
        mark = "" if reg1[i] == reg0.get(i) else "   (was r%d)" % reg0.get(i, -1)
        if show or mark:
            print("  #%-4d v%-5d -> r%d%s" % (j, i, reg1[i], mark))


if __name__ == "__main__":
    main()
