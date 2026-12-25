"""Per-case comparison of a compiled func_021192d0 with the original (companion of
tools/gen_native_switch.py).

Compiles the given source, splits original and compiled function by their jump tables and
compares every case body separately with branch targets made relative to the case, literal-pool
loads replaced by the loaded value/symbol and calls by their target names, so one wrong case does
not hide the state of the others.

usage:
  python tools/cmp_native_switch.py SRC [--case 0x16 ...] [--all] [--stack]
    --case X   side-by-side listing of these cases
    --all      list every differing case with a short reason
    --stack    treat sp offsets as equal (shows what else differs)
  Other switch functions [PU]: --func 0x020feb68 --end 0x02106b50 --nids 33 --first 0
    (the first jump table of the function is the split; the code before the first case body is
    compared as case "head"; `--case head` lists it).
"""
import argparse
import difflib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import fmatch  # noqa: E402
import srcmeta  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM  # noqa: E402

FUNC = 0x021192D0
TABLE_OFF = 0x24
NIDS, FIRST = 0x12B, 0x13
END = 0x0211F480  # without the out-of-line helper after it


def listing(code, base, name_of_pool, name_of_call, relocs):
    """[(offset, text)] with pc-relative loads resolved; pool words skipped."""
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    md.detail = True
    pools = set()
    insns = {}
    for off in range(0, len(code), 4):
        i = next(md.disasm(code[off:off + 4], base + off), None)
        insns[off] = i
        if i is not None and i.mnemonic.startswith("ldr") and "[pc" in i.op_str:
            for op in i.operands:
                if op.type == 3:
                    pools.add(off + 8 + op.mem.disp)
    out = []
    for off in range(0, len(code), 4):
        if off in pools:
            continue
        i = insns[off]
        if i is None:
            out.append((off, "???"))
            continue
        txt = f"{i.mnemonic} {i.op_str}"
        if i.mnemonic.startswith("ldr") and "[pc" in i.op_str:
            pa = next(off + 8 + op.mem.disp for op in i.operands if op.type == 3)
            txt = f"{i.mnemonic} {i.op_str.split(',')[0]}, ={name_of_pool(pa)}"
        elif i.mnemonic in ("bl", "blx") and i.op_str.startswith("#"):
            txt = f"{i.mnemonic} {name_of_call(off, int(i.op_str[1:], 16))}"
        out.append((off, txt))
    return out


def original():
    tgt = fmatch.Target("eur")
    name, mode, size = tgt.funcs[FUNC]
    code = tgt.read(FUNC, min(size, END - FUNC))  # without the out-of-line helper after it

    def pool(pa):
        r = tgt.relocs.get(FUNC + pa)
        w = int.from_bytes(code[pa:pa + 4], "little")
        return tgt.name_of(r[1]) if r else f"#{w:#x}"

    def call(off, target):
        return tgt.name_of(target)
    return tgt, code, listing(code, FUNC, pool, call, None)


def compiled(src, tgt):
    cc, extra = srcmeta.compiler_override(src)
    obj = fmatch.compile_src(src, cc or fmatch.DEFAULT_CC, fmatch.DEFAULT_FLAGS, extra or "")
    comp = fmatch.Compiled(obj)
    pairs = fmatch.pair_functions(src, comp, tgt)
    cname = next(c for c, a in pairs if a == FUNC)
    shndx, cval, csize = comp.funcs[cname][:3]
    code = comp.bytes_of(cname)
    rel = {off - cval: v for off, v in comp.relocs.get(shndx, {}).items() if cval <= off < cval + csize}

    def pool(pa):
        r = rel.get(pa)
        w = int.from_bytes(code[pa:pa + 4], "little")
        if r:
            caddr = tgt.resolve(r[1])
            nm = tgt.name_of(caddr + r[2]) if caddr is not None else r[1]
            return nm
        return f"#{w:#x}"

    def call(off, target):
        r = rel.get(off)
        if r:
            caddr = tgt.resolve(r[1])
            return tgt.name_of(caddr) if caddr is not None else r[1]
        return f"local+{target - FUNC:#x}"
    return code, listing(code, FUNC, pool, call, rel)


def split(lst, code):
    """{body offset: [ids]} and per body the normalised instruction list."""
    by = dict(lst)
    table = next(o for o, x in lst if x.startswith("addls pc, pc")) + 8
    targets = {}
    for k in range(NIDS):
        t = by[table + 4 * k]
        m = re.match(r"b #0x([0-9a-f]+)", t)
        targets.setdefault(int(m.group(1), 16) - FUNC, []).append(FIRST + k)
    dflt = int(re.match(r"b #0x([0-9a-f]+)", by[table - 4]).group(1), 16) - FUNC
    order = sorted(set(targets) | {dflt})
    targets.setdefault(0, ["head"])
    order = [0] + order
    bodies = {}
    for i, t in enumerate(order):
        end = order[i + 1] if i + 1 < len(order) else 1 << 30
        body = [(o, x) for o, x in lst if t <= o < end]
        norm = []
        for o, x in body:
            m = re.match(r"(b\w*) #0x([0-9a-f]+)$", x)
            if m:
                d = int(m.group(2), 16) - FUNC
                rel = d - t
                x = f"{m.group(1)} L{rel:+#x}" if t <= d < end else f"{m.group(1)} OUT"
            norm.append(x)
        key = tuple(targets.get(t, ["default"]))
        bodies[key] = (t, norm)
    return bodies


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", type=Path)
    ap.add_argument("--case", nargs="*", action="extend", default=[])
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--stack", action="store_true")
    ap.add_argument("--stacklist", action="store_true", help="print the sp offsets used per case")
    ap.add_argument("--regs", action="store_true", help="ignore callee-saved register allocation")
    ap.add_argument("--epi", action="store_true", help="ignore the frame size (epilogue sp adds, push/pop lists)")
    ap.add_argument("--func", type=lambda x: int(x, 0), default=FUNC)
    ap.add_argument("--end", type=lambda x: int(x, 0), default=END)
    ap.add_argument("--nids", type=lambda x: int(x, 0), default=NIDS)
    ap.add_argument("--first", type=lambda x: int(x, 0), default=FIRST)
    a = ap.parse_args()
    globals().update(FUNC=a.func, END=a.end, NIDS=a.nids, FIRST=a.first)
    tgt, ocode, olst = original()
    ccode, clst = compiled(a.src, tgt)
    ob = split(olst, ocode)
    cb = split(clst, ccode)

    def norm_sp(x):
        return re.sub(r"sp, #0x[0-9a-f]+", "sp, #N", x) if a.stack else x

    def norm_regs(lst):
        """Rename callee-saved registers by order of first appearance (allocation-independent)."""
        if a.epi:
            lst = [x for x in lst if not x.startswith("add sp, sp,")]
            lst = ["pop" if x.startswith("pop") else x for x in lst]
        if a.stack:
            out = []
            spregs = set()
            for x in lst:
                m = re.match(r"add (\w+), (\w+), #", x)
                if m and m.group(2) in spregs and m.group(1) == m.group(2):
                    continue
                if m and m.group(2) == "sp":
                    spregs.add(m.group(1))
                else:
                    w = re.match(r"(?!str|cmp|tst|b)\w+ (\w+),", x)
                    if w:
                        spregs.discard(w.group(1))
                    if x.startswith(("bl", "b ")):
                        spregs = set()
                out.append(x)
            lst = out
        if not a.regs:
            return lst
        m = {}
        out = []
        for x in lst:
            def sub(mm):
                r = mm.group(0)
                if r not in m:
                    m[r] = f"R{len(m)}"
                return m[r]
            if x.startswith(("push", "pop")):  # register lists name every saved register
                out.append(x.split()[0])
                continue
            out.append(re.sub(r"\b(r4|r5|r6|r7|r8|r9|r10|r11|sb|sl|fp)\b", sub, x))
        return out

    want = {int(x, 16) if x not in ("head", "default") else x for x in a.case}
    nsame = ntot = 0
    same_cases = diff_cases = 0
    rows = []
    for key in sorted(ob, key=lambda k: ob[k][0]):
        o = norm_regs([norm_sp(x) for x in ob[key][1]])
        c = norm_regs([norm_sp(x) for x in cb.get(key, (0, []))[1]])
        sm = difflib.SequenceMatcher(None, o, c, autojunk=False)
        good = sum(b.size for b in sm.get_matching_blocks())
        nsame += good
        ntot += max(len(o), len(c))
        ok = o == c
        same_cases += ok
        diff_cases += not ok
        ids = ",".join(hex(i) if isinstance(i, int) else i for i in key[:3])
        if not ok:
            rows.append((ob[key][0], ids, len(o), len(c), good))
        if want & set(key):
            print(f"=== case {ids}  orig @{FUNC + ob[key][0]:08x}  {'SAME' if ok else 'DIFF'}")
            for tag, i1, i2, j1, j2 in sm.get_opcodes():
                for k in range(max(i2 - i1, j2 - j1)):
                    x = o[i1 + k] if i1 + k < i2 else ""
                    y = c[j1 + k] if j1 + k < j2 else ""
                    print(f"  {' ' if tag == 'equal' else '!'} {x:<44} {y}")
    if a.stacklist:
        def offs(lst):
            res = set()
            regs = {}
            for x in lst:
                m = re.match(r"add (\w+), sp, #(0x[0-9a-f]+|\d+)$", x)
                if m:
                    regs[m.group(1)] = int(m.group(2), 0)
                    res.add(int(m.group(2), 0))
                    continue
                m = re.match(r"add (\w+), (\w+), #(0x[0-9a-f]+|\d+)$", x)
                if m and m.group(2) in regs:
                    v = regs[m.group(2)] + int(m.group(3), 0)
                    res.discard(regs[m.group(2)])
                    res.add(v)
                    regs[m.group(1)] = v
                    continue
                for mm in re.finditer(r"\[sp, #(0x[0-9a-f]+|\d+)\]", x):
                    res.add(int(mm.group(1), 0))
            return sorted(o for o in res if o >= 0x10)
        for key in sorted(ob, key=lambda k: ob[k][0]):
            o, c = offs(ob[key][1]), offs(cb.get(key, (0, []))[1])
            if o or c:
                ids = ",".join(hex(i) if isinstance(i, int) else i for i in key[:3])
                print(f"  {ids:<8} orig {' '.join(hex(x) for x in o):<40} comp {' '.join(hex(x) for x in c)}")
    print(f"cases: {same_cases} same, {diff_cases} differ; instructions {nsame}/{ntot} "
          f"({100.0 * nsame / max(ntot, 1):.1f}%); size orig {len(ocode):#x} compiled {len(ccode):#x}")
    if a.all:
        for t, ids, no, nc, good in rows:
            print(f"  @{FUNC + t:08x} {ids:<14} orig {no:3} compiled {nc:3} common {good:3}")


if __name__ == "__main__":
    main()
