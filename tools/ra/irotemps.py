"""irotemps.py LOG [FUNC] [--assign PASS]: read an IRO log written by build/ra/cc_irolog
(tools/ra/irolog.py).

default:        for every @N compiler temporary, the first pass dump that mentions it and that line
                (= which pass created it: IRO_BuildflowGraph = front end, IRO_MoveInvariantExpressions,
                IRO_CommonSubs, IRO_SplitLifetimes ...; higher @N = newer = lower vreg number)
--assign PASS:  in the dump after PASS (e.g. IRO_CommonSubs), each `@N = expr` with the expression
                tree rendered, in temp-number order (needs FUNC)
"""
import re
import sys


def first_seen(log, func):
    cur_fn, cur_pass = None, None
    seen = {}
    for line in open(log, encoding="latin1"):
        m = re.match(r"Dumping function (\S+) (after|before) (.*) \(tick", line)
        if m:
            cur_fn, cur_pass = m.group(1), m.group(2) + " " + m.group(3)
            continue
        if func and cur_fn != func:
            continue
        for t in re.findall(r"@\d+", line):
            if (cur_fn, t) not in seen:
                seen[(cur_fn, t)] = (cur_pass, line.strip()[:110])
    for (fn, t), (p, l) in sorted(seen.items(), key=lambda kv: (kv[0][0] or "", int(kv[0][1][1:]))):
        print("%-12s %-6s %-45s %s" % (fn, t, p, l))


def assigns(log, func, want):
    nodes, block, cur = {}, None, False
    for line in open(log, encoding="latin1"):
        m = re.match(r"Dumping function (\S+) (after|before) (.*) \(tick", line)
        if m:
            if cur:
                break
            cur = m.group(1) == func and m.group(2) == "after" and m.group(3) == want
            continue
        if not cur:
            continue
        mb = re.match(r"Flowgraph node (\d+)", line)
        if mb:
            block = int(mb.group(1))
        mn = re.match(r"\s*(\d+): (\S+)(.*)", line)
        if mn:
            nodes[int(mn.group(1))] = (mn.group(2), mn.group(3).split(), block)

    def render(i, d=0):
        if i not in nodes or d > 12:
            return "?%d" % i
        op, rest, _ = nodes[i]
        if op == "Operand":
            return rest[0]
        if op == "EINDIRECT":
            return "*" + render(int(rest[0]), d + 1)
        args = [int(a) for a in rest if a.isdigit()]
        return "%s(%s)" % (op[1:].lower(), ", ".join(render(a, d + 1) for a in args[:2]))

    out = []
    for i, (op, rest, blk) in nodes.items():
        if op == "EASS":
            lhs = render(int(rest[0]))
            m = re.match(r"\*(@\d+)$", lhs)
            if m:
                out.append((int(m.group(1)[1:]), m.group(1), blk, i, render(int(rest[1]))))
    for _n, t, blk, i, r in sorted(out):
        print("%-6s B%-3s node%-5d = %s" % (t, blk, i, r))


def main():
    a = sys.argv[1:]
    want = None
    if "--assign" in a:
        k = a.index("--assign")
        want = a[k + 1]
        del a[k:k + 2]
    log = a[0]
    func = a[1] if len(a) > 1 else None
    if want:
        assigns(log, func, want)
    else:
        first_seen(log, func)


if __name__ == "__main__":
    main()
