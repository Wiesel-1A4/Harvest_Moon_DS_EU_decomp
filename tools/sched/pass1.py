"""Pass-1 (pre-RA) helpers for tools/sched/model.py: block extraction from fmatch listings,
virtual-register renaming, frame-address merging; run as a script to compare the pass-1 model
with the cc_nopost order of one block.

usage: p1.py NONE_FMATCH NOPOST_FMATCH K [--drop N,N] [-t] [k=v ...]
  K: index of the block (blocks containing an ldm and a StateMachine_Message call; or --any).
Renames the registers of the unscheduled block (cc_none output) to virtual registers (ldm/stm
register lists, call arguments/results and sp stay physical), runs the pre-RA scheduler model
(class tie-break) and compares the order with the cc_nopost block (pass 1 + RA) modulo register
names. --drop removes instructions of the none block (e.g. a rematerialised constant whose value
is live-in in the real pass 1).
"""
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import model as sim
import lst

BR = re.compile(r"^b(eq|ne|lt|gt|le|ge|hi|ls|cc|cs|mi|pl|vs|vc)? #0x([0-9a-f]+)")
REGN = r"\b(r\d+|ip|lr|sb|sl|fp)\b"



def blocks(rows):
    res, cur = [], []
    for off, s in rows:
        if s.startswith(".word"):
            if cur:
                res.append(cur)
            cur = []
            continue
        cur.append(s)
        if BR.match(s) or s.startswith(("pop", "addls pc", "bx ")):
            res.append(cur)
            cur = []
    if cur:
        res.append(cur)
    return res


def norm(s):
    s = re.sub(r" #0x[0-9a-f]+$", " T", s) if BR.match(s) else s
    return re.sub(REGN, "R", s)


def find_block(rows, k, any_block=False):
    bl = blocks(rows)
    if not any_block:
        bl = [b for b in bl if any(x.startswith("ldm") for x in b) and any("StateMachine_Message" in x for x in b)]
    return [re.sub(r" #0x[0-9a-f]+$", " T", x) if BR.match(x) else x for x in bl[k]]


def merge_sp(block):
    """add rX, sp, #A; add rX, rX, #B -> add rX, sp, #(A+B) (one frame-address pseudo before the
    stack-relative expansion). Returns (lines, origs)."""
    out, origs = [], []
    i = 0
    while i < len(block):
        m = re.match(r"add (\w+), sp, #(0x[0-9a-f]+|\d+)$", block[i])
        if m and i + 1 < len(block):
            m2 = re.match(r"add (\w+), (\w+), #(0x[0-9a-f]+|\d+)$", block[i + 1])
            if m2 and m2.group(1) == m.group(1) and m2.group(2) == m.group(1):
                out.append("add %s, sp, #0x%x" % (m.group(1), int(m.group(2), 0) + int(m2.group(3), 0)))
                origs.append([block[i], block[i + 1]])
                i += 2
                continue
        out.append(block[i])
        origs.append([block[i]])
        i += 1
    return out, origs


def rename(block, drop=()):
    inss = []
    cur = {}
    nid = [100]
    texts = []
    liveins = {}
    for i, s in enumerate(block):
        if i in drop:
            ins = sim.Ins(s, i)
            if ins.defs:
                liveins[len(texts)] = ins.defs[0][0]
            continue
        texts.append(s)
    # call argument setup: defs of r0..r3 within the 4 instructions before a call
    calls = [i for i, s in enumerate(texts) if s.startswith(("bl ", "blx "))]
    argset = set()
    for ci in calls:
        for j in range(ci - 1, max(-1, ci - 5), -1):
            m = re.match(r"(mov|add|ldr|sub)\w* (r[0-3]),", texts[j])
            if m:
                argset.add(j)
    lo = set(sim.OPT.get("liveout", set()))
    for i, s in enumerate(texts):
        if i in liveins:
            v = 900 + i
            cur[liveins[i]] = v
            lo.add(v)
            sim.OPT["liveout"] = lo
        ins = sim.Ins(s, i)
        ins.orig = [s]
        m = lambda r: cur.get(r, r)  # noqa
        ins.uses = [m(r) for r in ins.uses]
        if ins.mem is not None and ins.mem[1] is not None:
            if ins.op in ("ldm", "stm"):
                ins.mem = (ins.mem[0], m(ins.mem[1]), ins.mem[2])
            elif ins.mem[1][0] == "?":
                ins.mem = (ins.mem[0], ("?", m(ins.mem[1][1]), ins.mem[1][2]))
        if ins.addimm:
            ins.addimm = (ins.addimm[0], m(ins.addimm[1]), ins.addimm[2])
        newdefs = []
        fixed_regs = set()
        if ins.op in ("ldm", "stm"):
            fixed_regs = set(sim.reglist(s.split(",", 1)[1]))
        if ins.call or (i in argset and sim.OPT.get("p1_callphys", 1)):
            fixed_regs = {d for d, _ in ins.defs}
        for d, first in ins.defs:
            if d in fixed_regs or d == 13:
                cur[d] = d
                newdefs.append((d, first))
            else:
                v = nid[0]
                nid[0] += 1
                cur[d] = v
                newdefs.append((v, first))
                if ins.addimm and ins.addimm[0] == d:
                    ins.addimm = (v, ins.addimm[1], ins.addimm[2])
                if getattr(ins, "wbdef", None) == d:
                    ins.wbdef = v
        ins.defs = newdefs
        inss.append(ins)
    return inss


def main():
    args = sys.argv[1:]
    drop = set()
    if "--drop" in args:
        k = args.index("--drop")
        drop = {int(x) for x in args[k + 1].split(",")}
        del args[k:k + 2]
    trace = "-t" in args
    anyb = "--any" in args
    args = [a for a in args if a not in ("-t", "--any")]
    a, b, k = args[0], args[1], int(args[2])
    for kv in args[3:]:
        kk, v = kv.split("=")
        sim.OPT[kk] = {"True": True, "False": False}.get(v, int(v) if v.lstrip("-").isdigit() else v)
    none = find_block(lst.load(a), k, anyb)
    nopost = find_block(lst.load(b), k, anyb)
    inss = rename(none, drop)
    sim.build(inss)
    if trace:
        for i in inss:
            print("%2d %-34s lat=%d h=%d alap=%d cls=%d npred=%d succ=%s" % (
                i.idx, i.text, i.lat, i.height, i.alap, i.cls, i.npred,
                ",".join("%d:%d" % (s.idx, l) for (s, l) in i.succ.values())))
    out = sim.schedule(inss, pre_ra=True, trace=trace)
    model = [norm(i.text) for i in out]
    exp = [norm(x) for x in nopost]
    if len(exp) != len(model):
        # nopost may lack dropped instructions
        pass
    print("model pass-1 order vs cc_nopost:")
    for i in range(max(len(model), len(exp))):
        x = model[i] if i < len(model) else ""
        y = exp[i] if i < len(exp) else ""
        print("%s %-40s %s" % (" " if x == y else "!", x, y))


if __name__ == "__main__":
    main()
