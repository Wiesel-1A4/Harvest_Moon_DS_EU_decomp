"""dump.py [ra_dump.bin] [FUNC...] [--nbrs] [--pcode] [--who vN]: print the register-colouring dump
written by the patched compiler build/ra/cc_dump (tools/ra/patch_ra.py; record format in its docstring).

Per colouring attempt (a function that spills is coloured again: several attempts):
  == NAME attempt k: result=ok|SPILL nodes=n
  #k v<index> -> r<reg> [name] cost=.. flags=.. deg=N nbrs=v..,r..
     in colouring order (the simplify stack head first). [name] = the node's Object (node+0x04):
     a named local/parameter, or a compiler temporary (@N). Neighbours: rN = real register N (index < 16), vN = vreg.
     --nbrs prints the neighbour list (default: only the degree, plus the neighbours that are
     already coloured at that point, as `busy=`).
  sim: OK | MISMATCH ...  re-run of the colouring rule on the dumped graph: pop in order, take the
     lowest free register of {r0-r3,r12,r14}; when none is free, open the next callee-saved register
     (r4..r11 in order, reset per attempt) and retry; register pairs (flag 0x200) take an even pair.

FUNC filters by substring of the (linkage) function name. Normally used via
`python tools/ra/probe.py FILE.cpp [FUNC...] --cc=<abs>/build/ra/cc_dump --dump`.

--pcode: after each attempt, the function's PCode as it was when that colouring ran (PCOD record,
before the registers are rewritten), numbered through the function, per block (Bn = block index):
    313 ldr          =v1033(r1){0x100}, v16(r7), #1952
  opcode names come from the compiler's own opcode table (mwccarm.exe 0x5e774c, read at run time;
  i-prefixed / l-prefixed names are the generic integer / long-long ops, the lower-case ones ARM;
  `_mov` is the register copy that coalescing works on). Suffix .lsl#/.lsr#/.asr#/.ror# (shift by
  an immediate, an extra #n operand) or .lslr etc. (shift by a register) for shifter operands;
  .m0xNN for load/store addressing modes other than [Rn, #imm] (0xd = [Rn, Rm]).
  Operands: vN(rM) virtual register N and the register it got in this attempt (`--`: none / spilled);
  rN real register; prefix `=` def, `+` use and def; suffix * = last use (flag 4, set by the
  interference-graph builder); {0x..} other operand flags; #imm; @object+offset (memory/symbol, e.g.
  call targets, globals, stack temporaries @N); Bn branch target block. Calls list r13/r14, the
  argument registers (+r0..) and the clobbered registers (=r1..r3, r12, r14) as operands.
  `; call` / `; copy` = PCode flags 8 / 0x10.
--who vN[,vM] (or --who=vN, repeatable): only the instructions using/defining those vregs, with
  their block and D/U.
"""
import os
import struct
import sys

MAGIC = 0x41524144
PCOD_MAGIC = 0x444F4350
OPTAB, N_OPS = 0x5e774c, 0x24a   # opcode table in mwccarm.exe (followed by the condition names)
COND = "eq ne cs cc mi pl vs vc hi ls ge lt gt le al".split()
SHIFT = {1: "", 2: "", 3:"lsl#", 4: "lslr", 5: "lsr#", 6: "lsrr", 7: "asr#", 8: "asrr",
         9: "ror#", 10: "rorr", 11: "rrx"}
VOLATILE = [0, 1, 2, 3, 12, 14]
CALLEE = [4, 5, 6, 7, 8, 9, 10, 11]
FLAG_NAMES = {1: "spilled", 2: "pushed", 4: "coalesced", 0x200: "pair"}


def parse_pcode(data, p):
    """PCOD record body at p (after the magic) -> (blocks, p). blocks: [(index, [pcode...])]."""
    blocks = []
    while True:
        bidx = struct.unpack_from("<I", data, p)[0]
        p += 4
        if bidx == 0xFFFFFFFF:
            return blocks, p
        code = []
        while True:
            op = struct.unpack_from("<H", data, p)[0]
            if op == 0xFFFF:
                p += 2
                break
            cond, mode, flags, nops = struct.unpack_from("<BBIH", data, p + 2)
            p += 10
            ops = []
            for _ in range(nops):
                raw = data[p:p + 14]
                p += 14
                o = dict(kind=raw[0], cls=raw[1], flags=struct.unpack_from("<H", raw, 2)[0],
                         reg=struct.unpack_from("<h", raw, 4)[0], raw=raw)
                if o["kind"] == 4:
                    e = data.index(b"\0", p)
                    o["name"] = data[p:e].decode("latin1")
                    p = e + 1
                elif o["kind"] == 6:
                    t = struct.unpack_from("<I", data, p)[0]
                    p += 4
                    o["block"] = -1 if t == 0xFFFFFFFF else t
                ops.append(o)
            code.append(dict(op=op, cond=cond, mode=mode, flags=flags, ops=ops))
        blocks.append((bidx, code))


def parse(data):
    recs, p = [], 0
    u16 = lambda: struct.unpack_from("<H", data, p)[0]  # noqa: E731
    while p + 4 <= len(data):
        magic = struct.unpack_from("<I", data, p)[0]
        if magic == PCOD_MAGIC:
            if not recs:
                raise SystemExit("PCOD record without a DARA record at %#x" % p)
            recs[-1]["pcode"], p = parse_pcode(data, p + 4)
            continue
        if magic != MAGIC:
            raise SystemExit("bad magic at %#x" % p)
        result, n = struct.unpack_from("<II", data, p + 4)
        p += 12
        e = data.index(b"\0", p)
        name = data[p:e].decode("latin1")
        p = e + 1
        order = []
        while True:
            idx = u16()
            p += 2
            if idx == 0xFFFF:
                break
            reg, flags, obj = struct.unpack_from("<HHH", data, p)
            p += 6
            oname = ""
            if obj:
                e = data.index(b"\0", p)
                oname = data[p:e].decode("latin1")
                p = e + 1
            cost, cnt = struct.unpack_from("<iH", data, p)
            p += 6
            nbrs = list(struct.unpack_from("<%dH" % cnt, data, p))
            p += 2 * cnt
            order.append(dict(idx=idx, reg=-1 if reg == 0xFFFF else reg, flags=flags, obj=obj,
                              cost=cost, nbrs=nbrs, oname=oname))
        final = []
        for i in range(n):
            reg, flags = struct.unpack_from("<HH", data, p)
            p += 4
            final.append((-1 if reg == 0xFFFF else reg, flags))
        recs.append(dict(name=name, result=result, n=n, order=order, final=final, pcode=None))
    return recs


def vname(i):
    return ("r%d" % i) if i < 16 else ("v%d" % i)


def simulate(rec):
    """Return {idx: reg} by re-running the colouring rule."""
    on_stack = {nd["idx"] for nd in rec["order"]}
    reg = {}
    for i, (r, _f) in enumerate(rec["final"]):
        if i not in on_stack:
            reg[i] = r if r != -1 or i >= 16 else i
    pair = {i for i, (_r, f) in enumerate(rec["final"]) if f & 0x200}
    avail = set(VOLATILE)
    cursor = 0
    for nd in rec["order"]:
        while True:
            busy = set()
            for o in nd["nbrs"]:
                r = reg.get(o, -1)
                if r != -1:
                    busy.add(r)
                    if o in pair:
                        busy.add(r + 1)
            free = avail - busy
            got = -1
            if nd["flags"] & 0x200:
                for r in range(0, 16, 2):
                    if r in free and r + 1 in free:
                        got = r
                        break
            elif free:
                got = min(free)
            if got == -1 and cursor < len(CALLEE):
                avail.add(CALLEE[cursor])
                cursor += 1
                continue
            reg[nd["idx"]] = got
            break
    return reg


def flagstr(f):
    s = [n for b, n in FLAG_NAMES.items() if f & b]
    rest = f & ~sum(FLAG_NAMES)
    if rest:
        s.append("%#x" % rest)
    return "|".join(s) or "0"


_OPS = None


def opcodes():
    """[(name, format)] indexed by PCode opcode, read from the compiler's opcode table (0x5e774c,
    0x1c bytes per entry: name, operand format, ...; names use %s for the condition)."""
    global _OPS
    if _OPS is None:
        _OPS = []
        try:
            sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
            import paths
            d = open(os.path.join(str(paths.mwcc_dir("2.0/sp1p5")), "mwccarm.exe"), "rb").read()
            pe = struct.unpack_from("<I", d, 0x3C)[0]
            nsec, = struct.unpack_from("<H", d, pe + 6)
            opt, = struct.unpack_from("<H", d, pe + 20)
            secs = [struct.unpack_from("<IIII", d, pe + 24 + opt + 40 * i + 8) for i in range(nsec)]

            def off(va):
                for vs, rva, rs, raw in secs:
                    if 0x400000 + rva <= va < 0x400000 + rva + rs:
                        return raw + va - 0x400000 - rva
                raise ValueError(hex(va))

            def cstr(va):
                o = off(va)
                return d[o:d.index(b"\0", o)].decode("latin1")

            for i in range(N_OPS):
                name_p, fmt_p = struct.unpack_from("<II", d, off(OPTAB + 0x1C * i))
                _OPS.append((cstr(name_p), cstr(fmt_p)))
            if _OPS[0x25][0] != "iMUL":
                raise ValueError("unexpected opcode table")
        except (OSError, ValueError, ImportError) as e:
            sys.stderr.write("dump.py: no opcode names (%s)\n" % e)
            _OPS = []
    return _OPS


def opname(ins):
    ops = opcodes()
    if ins["op"] >= len(ops):
        return "op%#x" % ins["op"], ""
    name, fmt = ops[ins["op"]]
    cond = COND[ins["cond"]] if ins["cond"] < len(COND) else "c%d" % ins["cond"]
    name = name.replace("%s", "" if cond == "al" else cond)
    if ins["mode"]:
        if any(t.lstrip("=+") == "s" for t in fmt.split(",")):
            sh = SHIFT.get(ins["mode"], "m%d" % ins["mode"])
            name += "." + sh if sh else ""
        elif ins["mode"] != 0xC:          # 0xc: [Rn, #imm] (the plain load/store form)
            name += ".m%#x" % ins["mode"]
    return name, fmt


def regname(r, rec):
    if r < 16:
        return "r%d" % r
    if r < len(rec["final"]):
        f = rec["final"][r][0]
        return "v%d(%s)" % (r, "r%d" % f if f != -1 else "--")
    return "v%d(?)" % r


def opstr(o, rec):
    k = o["kind"]
    pre = {1: "", 2: "=", 3: "+"}.get(o["flags"] & 3, "")
    if k == 0:
        if o["cls"] == 0:
            s = regname(o["reg"], rec)
        else:
            s = "k%d:%d" % (o["cls"], o["reg"])
        extra = o["flags"] & ~7
        return pre + s + ("*" if o["flags"] & 4 else "") + ("{%#x}" % extra if extra else "")
    raw = o["raw"]
    if k == 1:
        return pre + "psr%d" % o["reg"]
    if k == 2:
        v = struct.unpack_from("<i", raw, 2)[0]
        return "#%d" % v if -4096 <= v <= 4096 else "#%#x" % (v & 0xFFFFFFFF)
    if k == 3:
        return "#d:" + raw[2:10].hex()
    if k == 4:
        offset = struct.unpack_from("<i", raw, 2)[0]
        return "@%s%s" % (o["name"] or "?", "%+d" % offset if offset else "")
    if k == 6:
        return "B%d" % o["block"]
    return "?%d:%s" % (k, raw[1:].hex())


def pcode_lines(rec, who=()):
    """Listing of rec's PCode; with who (vreg numbers), only the instructions using/defining them."""
    out = []
    n = 0
    for bidx, code in rec["pcode"] or ():
        if not who:
            out.append("  B%d:" % bidx)
        for ins in code:
            regs = {}
            for o in ins["ops"]:
                if o["kind"] == 0 and o["cls"] == 0:
                    regs[o["reg"]] = regs.get(o["reg"], 0) | o["flags"]
            hit = [w for w in who if w in regs]
            if not who or hit:
                name, _fmt = opname(ins)
                line = "  %5d %-12s %s" % (n, name, ", ".join(opstr(o, rec) for o in ins["ops"]))
                tags = [t for b, t in ((8, "call"), (0x10, "copy")) if ins["flags"] & b]
                if tags:
                    line += "   ; " + ",".join(tags)
                if who:
                    line = "  B%-4d" % bidx + line[2:] + "   <- " + " ".join(
                        "%s:%s" % (vname(w), "D" * bool(regs[w] & 2) + "U" * bool(regs[w] & 1)) for w in hit)
                out.append(line)
            n += 1
    return out


def report(recs, only=(), show_nbrs=False, pcode=False, who=()):
    out = []
    seen = {}
    for rec in recs:
        if only and not any(o in rec["name"] for o in only):
            continue
        k = seen[rec["name"]] = seen.get(rec["name"], 0) + 1
        out.append("== %s attempt %d: result=%s nodes=%d (stack %d)" % (
            rec["name"] or "?", k, "ok" if rec["result"] else "SPILL", rec["n"], len(rec["order"])))
        done = {i: r for i, (r, _f) in enumerate(rec["final"]) if i < 16}
        stacked = {nd["idx"] for nd in rec["order"]}
        for i, (r, _f) in enumerate(rec["final"]):
            if i >= 16 and i not in stacked:
                done[i] = r
        for j, nd in enumerate(rec["order"]):
            line = "  #%-3d %-5s -> %-4s %-10s cost=%d flags=%s deg=%d" % (
                j, vname(nd["idx"]), "r%d" % nd["reg"] if nd["reg"] != -1 else "--",
                "[%s]" % nd["oname"] if nd["obj"] else "", nd["cost"], flagstr(nd["flags"]),
                len(nd["nbrs"]))
            if show_nbrs:
                line += " nbrs=" + ",".join(vname(o) for o in nd["nbrs"])
            else:
                busy = sorted((done[o], o) for o in nd["nbrs"] if done.get(o, -1) != -1)
                line += " busy=" + ",".join("r%d:%s" % (r, vname(o)) if o >= 16 else "r%d" % r
                                            for r, o in busy)
            out.append(line)
            done[nd["idx"]] = nd["reg"]
        sim = simulate(rec)
        bad = [(nd["idx"], nd["reg"], sim[nd["idx"]]) for nd in rec["order"] if sim[nd["idx"]] != nd["reg"]]
        if bad:
            out.append("  sim: MISMATCH " + " ".join("%s dumped r%d sim r%d" % (vname(i), a, b) for i, a, b in bad))
        else:
            out.append("  sim: OK")
        if (pcode or who) and rec["pcode"] is None:
            out.append("  (no PCOD record: dump written by an older cc_dump)")
        elif who:
            out.append("  who %s:" % " ".join(vname(w) for w in who))
            out += pcode_lines(rec, who)
        elif pcode:
            out.append("  pcode:")
            out += pcode_lines(rec)
    return "\n".join(out)


def split_args(argv):
    """-> (positional args, nbrs, pcode, who). --who vN / --who=vN,vM (repeatable)."""
    rest, who = [], []
    nbrs = pcode = False
    i = 0
    while i < len(argv):
        a = argv[i]
        if a == "--who" and i + 1 < len(argv):
            a = "--who=" + argv[i + 1]
            i += 1
        if a.startswith("--who="):
            who += [int(w.lstrip("vr")) for w in a[6:].split(",") if w]
        elif a == "--nbrs":
            nbrs = True
        elif a == "--pcode":
            pcode = True
        else:
            rest.append(a)
        i += 1
    return rest, nbrs, pcode, who


def main():
    args, nbrs, pcode, who = split_args(sys.argv[1:])
    args = [a for a in args if not a.startswith("--")]
    path = "ra_dump.bin"
    if args and args[0].endswith(".bin"):
        path = args.pop(0)
    print(report(parse(open(path, "rb").read()), args, nbrs, pcode, who))


if __name__ == "__main__":
    main()
