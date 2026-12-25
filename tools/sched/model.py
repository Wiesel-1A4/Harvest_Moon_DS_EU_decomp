"""Model of mwccarm 2.0's post-RA list scheduler (Scheduler.c + SchedulerARM9.c, reverse engineered
from the compiler binary), for one basic block of ARM asm text.

DAG: built from the last instruction backwards; edges earlier -> later.
  RAW (def -> later use): latency = lat(def) if the def is the instruction's first operand, else 0.
  WAW (def -> later def): same rule. WAR (use -> later def): latency 0.
  memory: store -> later aliasing load/store: lat(store); load -> later aliasing store: lat(load).
  call (bl): barrier, earlier nodes -> bl latency 0; bl -> later nodes latency 0.
  nodes without successors -> final branch (latency 0).
height = max(lat(self), max(edge + height(succ))); alap = maxheight - height.
Schedule: cycle by cycle, one instruction per cycle when the machine is free (multi-cycle
occupancy); best = first ready node in input order; a later ready candidate replaces it if
  (c < best.alap or cand.alap <= c) and
    (best not critical and cand critical) or unlock(cand) > unlock(best) or
    (unlock equal and height(cand) > height(best))
  [pre-RA only: then lower class wins]
unlock(n) = number of successors whose only unscheduled predecessor is n.
"""
import re
import sys

REGS = {"r%d" % i: i for i in range(13)}
REGS.update({"sb": 9, "sl": 10, "fp": 11, "ip": 12, "sp": 13, "lr": 14, "pc": 15})


def reg(s):
    s = s.strip().rstrip("!")
    return REGS[s]


def reglist(s):
    out = []
    for part in s.strip("{} ").split(","):
        part = part.strip()
        if "-" in part:
            a, b = part.split("-")
            out += list(range(reg(a), reg(b) + 1))
        elif part:
            out.append(reg(part))
    return out


# Defaults = the post-RA (pass 2) model that reproduces the cc_nopost -> normal block pairs of six
# source files (226 of 233 non-trivial blocks; the misses are flag-setting cmp/tst details).
OPT = {"lit_lat": 2, "ldr_lat": 2, "str_lat": 1, "sp_lat": 1, "blk_alias": "object", "glob_alias": False,
       "ptr_alias": True, "ldm_first": "base", "ldm_nowb_first": "none", "auto_obj": 1}
# Pre-RA (pass 1) differences: frame-address adds `add rX, sp, #N` have latency 2, the class
# tie-break is on (schedule(pre_ra=True)) and the register-pressure mode needs "p0" = live values at
# block entry minus available registers (fitted: -12 for the 0x02048BCC menu blocks).
PASS1 = {"sp_lat": 2, "cls_load": 2}


class Ins:
    def __init__(self, text, idx):
        self.text = text
        self.idx = idx
        self.defs = []      # (reg, first_operand)
        self.uses = []
        self.mem = None     # ('L'|'S', lo, hi) on the stack, or ('L'|'S', None) unknown
        self.lat = 1
        self.occ = 1
        self.call = False
        self.branch = False
        self.cls = 1
        self.addimm = None
        self.islit = False
        self.parse()

    def parse(self):
        t = self.text.split(";")[0].strip()
        m = re.match(r"(\w+)\s*(.*)", t)
        op, rest = m.group(1), m.group(2)
        cond = None
        base_ops = ("ldrsb", "ldrsh", "ldrb", "ldrh", "strb", "strh", "smull", "umull", "smlal",
                    "umlal", "smulbb", "ldr", "str", "ldm", "stm", "mov", "mvn", "add", "adc", "sub",
                    "sbc", "rsb", "rsc", "and", "orr", "eor", "bic", "cmp", "cmn", "tst", "teq", "mul",
                    "mla", "lsl", "lsr", "asr", "ror", "push", "pop", "blx", "bl", "bx", "b")
        CC = ("eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le", "hs", "lo")
        setf = False
        for b in base_ops:
            if op.startswith(b):
                suf = op[len(b):]
                if suf == "" or suf in CC or suf == "s" or (suf[:2] in CC and suf[2:] == "s"):
                    if suf.endswith("s") and suf not in CC:
                        setf = True
                        suf = suf[:-1]
                    cond = suf or None
                    op = b
                    break
        self.op = op
        self.cond = cond
        if cond:
            self.uses.append(16)
        if op in ("bl", "blx"):
            self.call = True
            self.uses += [0, 1, 2, 3]
            self.defs = [(0, True), (1, False), (2, False), (3, False), (12, False), (14, False), (16, False)]
            return
        if op in ("b", "bx"):
            self.branch = True
            # [DR] pass 1 of 0x02124320 (`ldr; ldrb; cmp; bne` vs an index chain) is reproduced
            # only with the block-ending branch at latency 2 (cmp height 3): pass br_lat=2.
            self.lat = OPT.get("br_lat", 1)
            return
        if op in ("push", "pop"):
            self.branch = op == "pop"
            self.mem = ("S" if op == "push" else "L", None, None)
            return
        if op in ("ldm", "stm"):
            base, lst = rest.split(",", 1)
            wb = base.strip().endswith("!")
            b = reg(base)
            self.wbdef = b if wb else None
            regs = reglist(lst)
            n = len(regs)
            self.occ = n - OPT.get("blk_minus", 0)
            if self.occ <= 1:
                self.occ = 2
            self.lat = self.occ
            if not OPT.get("blk_regs", True):
                regs_dep = []
            else:
                regs_dep = regs
            if op == "ldm":
                if wb:
                    first_base = OPT["ldm_first"] == "base"
                    self.defs.append((b, first_base))
                    self.defs += [(r, (not first_base) and i == 0) for i, r in enumerate(regs_dep)]
                else:
                    nb = OPT.get("ldm_nowb_first", "reg0") == "reg0"
                    self.defs += [(r, nb and i == 0) for i, r in enumerate(regs_dep)]
                self.uses.append(b)
                self.mem = ("L", b, n * 4)
            else:
                if wb:
                    self.defs.append((b, True))
                self.uses.append(b)
                self.uses += regs_dep
                self.mem = ("S", b, n * 4)
            return
        if op in ("ldr", "ldrb", "ldrh", "ldrsb", "ldrsh", "str", "strb", "strh"):
            rd, addr = rest.split(",", 1)
            rd = reg(rd)
            addr = addr.strip()
            size = 4 if op in ("ldr", "str") else (1 if op.endswith("b") else 2)
            if addr.startswith("="):
                self.islit = True
                self.defs.append((rd, True))
                self.lat = OPT["lit_lat"]
                self.cls = OPT.get("cls_lit", 4)
                return
            m2 = re.match(r"\[(\w+)(?:, #(-?0x[0-9a-f]+|-?\d+))?\](!?)$", addr)
            idx = None
            if m2:
                base = reg(m2.group(1))
                off = int(m2.group(2), 0) if m2.group(2) else 0
                wb = m2.group(3) == "!"
            else:
                m3 = re.match(r"\[(\w+), (\w+)(?:, (lsl|lsr|asr) #\d+)?\]$", addr)
                m4 = re.match(r"\[(\w+)\], #(-?0x[0-9a-f]+|-?\d+)$", addr)
                if m3:
                    base = reg(m3.group(1))
                    idx = reg(m3.group(2))
                    off = None
                    wb = False
                elif m4:
                    base = reg(m4.group(1))
                    off = 0
                    wb = True
                else:
                    raise ValueError(addr)
            if op.startswith("ldr"):
                self.defs.append((rd, True))
            if wb:
                self.defs.append((base, not op.startswith("ldr")))
            self.uses.append(base)
            if idx is not None:
                self.uses.append(idx)
            known = base == 13 and off is not None
            if op.startswith("ldr"):
                self.cls = OPT.get("cls_load", 3)
                self.lat = OPT["ldr_lat"] if op == "ldr" else OPT["ldr_lat"] + 1
                self.mem = ("L", ("sp", off, size) if known else ("?", base, off))
            else:
                self.uses.append(rd)
                self.mem = ("S", ("sp", off, size) if known else ("?", base, off))
                self.lat = OPT["str_lat"]
            if cond:
                if op.startswith("ldr"):
                    self.uses.append(rd)
            return
        ops = [o.strip() for o in rest.split(",")]
        if op in ("cmp", "cmn", "tst", "teq"):
            self.defs.append((16, True))
            srcs = ops
        elif op in ("smull", "umull", "smlal", "umlal"):
            self.defs += [(reg(ops[0]), True), (reg(ops[1]), False)]
            srcs = ops[2:]
            self.lat = self.occ = 6
            if op in ("smlal", "umlal"):
                self.uses += [reg(ops[0]), reg(ops[1])]
        else:
            rd = reg(ops[0])
            self.defs.append((rd, True))
            srcs = ops[1:]
            if cond:
                self.uses.append(rd)
            if op in ("mul", "mla", "smulbb"):
                self.lat = self.occ = 3 if op != "smulbb" else 1
        if setf:
            self.defs.append((16, False))
        for o in srcs:
            o = o.strip()
            if o.startswith("#"):
                continue
            mm = re.match(r"(\w+)", o)
            if mm and mm.group(1) in REGS:
                self.uses.append(REGS[mm.group(1)])
            mm = re.search(r"(lsl|lsr|asr|ror) (\w+)$", o)
            if mm and mm.group(2) in REGS:
                self.uses.append(REGS[mm.group(2)])
                self.lat = self.occ = 2
        if op == "add" and not cond and len(ops) == 3 and ops[2].startswith("#") and ops[1] in REGS:
            self.addimm = (reg(ops[0]), reg(ops[1]), int(ops[2][1:], 0))
            if ops[1] == "sp":
                self.lat = OPT.get("sp_lat", 1)
        self.cls = 2 if self.uses else 4
        if self.uses == [13] and OPT.get("sp_noop"):
            self.cls = 4

def stack_range(ins, regval):
    """Memory range of a load/store: ('sp', lo, hi) when the base is sp or a register holding a
    known sp offset; None when unknown."""
    if ins.mem[1] is None:
        return None
    if ins.op in ("ldm", "stm"):
        b = ins.mem[1]
        if b in regval:
            lo = regval[b]
            return (lo, lo + ins.mem[2])
        return None
    a = ins.mem[1]
    if a[0] == "sp":
        return (a[1], a[1] + a[2])
    if a[0] == "?" and a[1] in regval and a[2] is not None:
        size = 4 if ins.op in ("ldr", "str") else (1 if ins.op.endswith("b") else 2)
        lo = regval[a[1]] + a[2]
        return (lo, lo + size)
    return None


def build(block, alias_unknown=True):
    """block: list of Ins. Returns nodes with succ edges."""
    n = len(block)
    # track sp-relative pointer registers in program order (for ldm/stm ranges)
    regval = {}
    ranges = []
    lit = set()
    for ins in block:
        r = None
        ins.glob = False
        if ins.mem is not None:
            r = stack_range(ins, regval)
            base = ins.mem[1][1] if isinstance(ins.mem[1], tuple) else ins.mem[1]
            if r is None and base in lit:
                ins.glob = True
        ranges.append(r)
        newlit = False
        if ins.islit:
            newlit = True
        elif ins.op in ("add", "sub", "mov") and ins.uses and all(u in lit for u in ins.uses[:1]):
            newlit = True
        for d, _ in ins.defs:
            lit.discard(d)
        if newlit and ins.defs:
            lit.add(ins.defs[0][0])
        if ins.addimm:
            dst, src, imm = ins.addimm
            if src == 13:
                regval[dst] = imm
                continue
            if src in regval:
                regval[dst] = regval[src] + imm
                continue
        if ins.op in ("ldm", "stm") and ins.mem and ins.mem[1] is not None and ins.text.split(",")[0].endswith("!"):
            b = ins.mem[1]
            if b in regval:
                ranges[-1] = (regval[b], regval[b] + ins.mem[2])
                v = regval[b] + ins.mem[2]
                for d, _ in ins.defs:
                    regval.pop(d, None)
                regval[getattr(ins, "wbdef", b) or b] = v
            continue
        for d, _ in ins.defs:
            regval.pop(d, None)
    for i, ins in enumerate(block):
        ins.range = ranges[i]
        ins.succ = {}
        ins.npred = 0
        ins.height = ins.lat
    # backward build
    last_defs = {}   # reg -> list of later def nodes (most recent def)
    later_uses = {}  # reg -> list of later uses since that def
    loads, stores, barriers = [], [], []
    branch = None

    def edge(a, b, lat):
        if b.idx in a.succ:
            return
        a.succ[b.idx] = (b, lat)
        b.npred += 1
        if lat + b.height > a.height:
            a.height = lat + b.height

    def cls_of(x):
        if x.range is not None:
            return "stack"
        if x.glob:
            return "glob"
        return "ptr"

    objects = list(OPT.get("objects", []))
    if OPT.get("auto_obj"):
        for k, ins in enumerate(block):
            if ins.call and k > 0:
                for j in range(k - 1, max(-1, k - 4), -1):
                    ai = block[j].addimm
                    if ai and ai[1] == 13 and block[j].text.startswith("add r1"):
                        lo = ai[2]
                        objects.append((lo, lo + 0x28))
                        break
        # template copy destinations: stm ranges following a global ldm, merged
        lo = hi = None
        for ins in block:
            if ins.op == "stm" and ins.range is not None and ins.npred >= 0:
                if lo is None:
                    lo, hi = ins.range
                elif ins.range[0] == hi:
                    hi = ins.range[1]
                else:
                    break
        if lo is not None:
            objects.append((lo, hi + 4))

    def obj(r):
        for lo, hi in objects:
            if lo <= r[0] < hi:
                return (lo, hi)
        return r

    def may_alias(a, b):
        ca, cb = cls_of(a), cls_of(b)
        if ca == "stack" and cb == "stack":
            blk = a.op in ("ldm", "stm") or b.op in ("ldm", "stm")
            mode = OPT["blk_alias"] if blk else "range"
            if mode == "all":
                return True
            ra, rb = a.range, b.range
            if mode == "object":
                return obj(ra) == obj(rb)
            return ra[0] < rb[1] and rb[0] < ra[1]
        if "glob" in (ca, cb) and "stack" in (ca, cb):
            return OPT["glob_alias"]
        if "ptr" in (ca, cb) and "stack" in (ca, cb):
            return OPT["ptr_alias"]
        return True

    for ins in reversed(block):
        if ins.call:
            for later in block[ins.idx + 1:]:
                edge(ins, later, 0)
        # defs
        for r, first in ins.defs:
            lat = ins.lat if first else 0
            for u in later_uses.get(r, []):
                if u is not ins:
                    edge(ins, u, lat)
            for d in last_defs.get(r, []):
                if d is not ins:
                    edge(ins, d, lat)
            last_defs[r] = [ins]
            later_uses[r] = []
        # uses
        for r in ins.uses:
            for d in last_defs.get(r, []):
                if d is not ins:
                    edge(ins, d, 0)
            later_uses.setdefault(r, []).append(ins)
        if ins.mem is not None:
            kind = ins.mem[0]
            if kind == "S":
                for x in loads:
                    if may_alias(ins, x):
                        edge(ins, x, ins.lat if OPT.get("sl", 1) else 0)
                for x in stores:
                    if may_alias(ins, x):
                        edge(ins, x, ins.lat if OPT.get("ss", 1) else 0)
                stores.append(ins)
            else:
                for x in stores:
                    if may_alias(ins, x):
                        edge(ins, x, ins.lat if OPT.get("ls", 1) else 0)
                loads.append(ins)
        if ins.call:
            barriers.append(ins)
        for bnode in barriers:
            if bnode is not ins:
                edge(ins, bnode, 0)
        if ins.branch:
            branch = ins
        elif not ins.succ and branch is not None:
            edge(ins, branch, 0)
    maxh = max(i.height for i in block)
    for i in block:
        i.alap = maxh - i.height
    return block


def _regs(lst):
    return [r for r in lst if r not in (13, 15, 16)]


def schedule(block, pre_ra=False, trace=False):
    for i in block:
        i.left = i.npred
        i.earliest = 0
        i.done = False
    # register pressure bookkeeping (pre-RA only)
    rc = {}
    defined = set()
    for i in block:
        for u in _regs(i.uses):
            rc[u] = rc.get(u, 0) + 1
        for d, _ in i.defs:
            defined.add(d)
    liveout = OPT.get("liveout", set())
    nlo = OPT.get("notliveout", set())
    for r in list(rc):
        if (r not in defined and r not in nlo) or r in liveout:
            rc[r] = rc.get(r, 0) + 1      # live-in values are live-out (long-lived)
    for r in defined:
        rc.setdefault(r, 1 if r in liveout else 0)
    live = [OPT.get("p0", -100)]

    def pscore(x):
        k = max(1, live[0])
        s = 16
        us = _regs(x.uses)
        for u in us:
            rc[u] -= 1
        for u in us:
            if rc[u] == 0:
                s -= 1 + k
        for d, _ in x.defs:
            if d in (13, 15, 16) or d in us:
                continue
            if rc.get(d, 0) != 0:
                s += k
        for u in us:
            rc[u] += 1
        return s

    def commit(x):
        us = _regs(x.uses)
        for u in us:
            rc[u] -= 1
            if rc[u] == 0:
                live[0] -= 1
        for d, _ in x.defs:
            if d in (13, 15, 16) or d in us:
                continue
            if rc.get(d, 0) != 0:
                live[0] += 1
    out = []
    c = 0
    busy = 0
    while len(out) < len(block):
        if busy == 0:
            ready = [i for i in block if not i.done and i.left == 0 and i.earliest <= c]
            best = None
            if ready and pre_ra and OPT.get("press", 1) and live[0] >= 0:
                best = ready[0]
                bs = pscore(best)
                for cand in ready[1:]:
                    sc = pscore(cand)
                    if sc < bs:
                        best, bs = cand, sc
                ready = []
            if ready:
                best = ready[0]

                def unlock(n):
                    return sum(1 for (s, l) in n.succ.values() if not s.done and s.left == 1)
                for cand in ready[1:]:
                    if not (c < best.alap or cand.alap <= c):
                        continue
                    if c < best.alap and cand.alap <= c:
                        best = cand
                        continue
                    uc, ub = unlock(cand), unlock(best)
                    if uc > ub:
                        best = cand
                    elif uc == ub:
                        if cand.height > best.height:
                            best = cand
                        elif cand.height == best.height and pre_ra and (
                                (cand.cls > best.cls) if OPT.get("cls_rev") else (cand.cls < best.cls)):
                            best = cand
            if best is not None:
                if trace:
                    print("  c=%2d %-34s h=%d alap=%d live=%d" % (c, best.text, best.height, best.alap, live[0]))
                if pre_ra:
                    commit(best)
                best.done = True
                out.append(best)
                for (s, l) in best.succ.values():
                    s.left -= 1
                    s.earliest = max(s.earliest, c + l)
                busy = best.occ
        c += 1
        if busy:
            busy -= 1
    return out


def merge(lines):
    """add rX, sp, #A; add rX, rX, #B (large frame offsets) -> one pseudo instruction."""
    out = []
    i = 0
    while i < len(lines):
        m = re.match(r"add (\w+), sp, #(0x[0-9a-f]+|\d+)$", lines[i])
        if m and i + 1 < len(lines):
            m2 = re.match(r"add (\w+), (\w+), #(0x[0-9a-f]+|\d+)$", lines[i + 1])
            if m2 and m2.group(1) == m.group(1) and m2.group(2) == m.group(1):
                out.append(("add %s, sp, #0x%x" % (m.group(1), int(m.group(2), 0) + int(m2.group(3), 0)),
                            [lines[i], lines[i + 1]]))
                i += 2
                continue
        out.append((lines[i], [lines[i]]))
        i += 1
    return out


def run(lines, trace=False, alias_unknown=True):
    merged = merge(lines) if OPT.get("merge") else [(l, [l]) for l in lines]
    block = [Ins(l, i) for i, (l, _) in enumerate(merged)]
    for ins, (_, orig) in zip(block, merged):
        ins.orig = orig
    build(block, alias_unknown)
    if trace:
        for i in block:
            print("%2d %-34s lat=%d occ=%d h=%d alap=%d npred=%d succ=%s" % (
                i.idx, i.text, i.lat, i.occ, i.height, i.alap, i.npred,
                ",".join("%d:%d" % (s.idx, l) for (s, l) in i.succ.values())))
    res = []
    for i in schedule(block, trace=trace):
        res += i.orig
    return res


if __name__ == "__main__":
    lines = [l.strip() for l in open(sys.argv[1]).read().split("\n") if l.strip()]
    out = run(lines, trace="-t" in sys.argv)
    for l in out:
        print(l)
