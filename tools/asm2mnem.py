"""Turn asm-baseline functions (raw `dcd` words, see asm2c.py) into readable mwcc inline asm.

Hand-written assembly (CodeWarrior runtime FP emulation, division helpers, SDK asm functions)
has no C source; the readable form uses real mnemonics in the pre-UAL syntax mwcc's inline
assembler expects (`subnes`, `ldrlth`, `stmfd sp!, {...}`, `mov r0, r1, lsl #8`), labels for
branch targets inside the function and `ldr rX, =value` for literal-pool loads (mwcc rebuilds the
pool at the end of the function). Branches into the middle of *another* function cannot be
written as labels in mwcc inline asm; they stay raw `dcd` words with a comment.

The block keeps its prototype line and its `// 0xADDRESS` comment; the bytes come from the ROM
(plus relocs.txt for symbols), not from the source text. Verify with tools/fmatch.py.

usage: python tools/asm2mnem.py FILE [0xADDR ...] [--dry-run] [--version eur]
   (no address: every raw-baseline block of FILE; gap_ blocks only when named explicitly)
"""
import argparse
import re
import sys
from pathlib import Path

from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs
from capstone import arm as carm

sys.path.insert(0, str(Path(__file__).resolve().parent))
from fmatch import Target  # noqa: E402
import srcmeta  # noqa: E402

COND = {carm.ARM_CC_EQ: "eq", carm.ARM_CC_NE: "ne", carm.ARM_CC_HS: "cs", carm.ARM_CC_LO: "cc",
        carm.ARM_CC_MI: "mi", carm.ARM_CC_PL: "pl", carm.ARM_CC_VS: "vs", carm.ARM_CC_VC: "vc",
        carm.ARM_CC_HI: "hi", carm.ARM_CC_LS: "ls", carm.ARM_CC_GE: "ge", carm.ARM_CC_LT: "lt",
        carm.ARM_CC_GT: "gt", carm.ARM_CC_LE: "le"}
UAL_COND = {"eq", "ne", "hs", "lo", "cs", "cc", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le"}
S_OPS = {"and", "eor", "sub", "rsb", "add", "adc", "sbc", "rsc", "orr", "mov", "bic", "mvn",
         "mul", "mla", "umull", "umlal", "smull", "smlal", "lsl", "lsr", "asr", "ror", "rrx"}
SHIFTS = {"lsl", "lsr", "asr", "ror", "rrx"}
REG_ALIAS = {"sb": "r9", "sl": "r10", "fp": "r11", "ip": "r12"}
REG_NUM = {**{f"r{i}": i for i in range(16)}, "sp": 13, "lr": 14, "pc": 15,
           "r9": 9, "r10": 10, "r11": 11, "r12": 12}
REG_NAME = {i: f"r{i}" for i in range(13)} | {13: "sp", 14: "lr", 15: "pc"}
ASM_START = re.compile(r'^\s*(?:extern\s+"C"\s+)?(?:static\s+)?asm\s+[^(]*\b(\w+)\s*\(.*\{\s*$')
STMT = re.compile(r"^\s*(dcd|bl|b|blx)\s+(\S+)")


def regs(op_str: str) -> str:
    return re.sub(r"\b(sb|sl|fp|ip)\b", lambda m: REG_ALIAS[m.group(1)], op_str)


def reglist(op_str: str) -> str:
    """'{r4, r5, r6, r7, r11, r12, lr}' -> '{r4-r7, r11-r12, lr}'"""
    m = re.match(r"^(.*)\{([^}]*)\}(.*)$", op_str)
    if not m:
        return op_str
    nums = [REG_NUM[r.strip()] for r in m.group(2).split(",")]
    out, i = [], 0
    while i < len(nums):
        j = i
        while j + 1 < len(nums) and nums[j + 1] == nums[j] + 1 and nums[j + 1] <= 12:
            j += 1
        if j - i >= 1 and nums[i] <= 12:
            out.append(f"{REG_NAME[nums[i]]}-{REG_NAME[nums[j]]}")
        else:
            out += [REG_NAME[n] for n in nums[i:j + 1]]
        i = j + 1
    return f"{m.group(1)}{{{', '.join(out)}}}{m.group(3)}"


class Func:
    def __init__(self, tgt: Target, addr: int, size: int, names: dict):
        self.tgt, self.addr, self.size, self.names = tgt, addr, size, names
        self.md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
        self.md.detail = True
        self.data = tgt.read(addr, size)
        self.labels = {}
        self.decls = set()

    def symbol(self, to: int) -> str:
        if to in self.names:
            return self.names[to]
        return None

    def word(self, a: int) -> int:
        return int.from_bytes(self.data[a - self.addr:a - self.addr + 4], "little")

    def reachable(self, insns: dict, entries: set) -> set:
        """Words reachable as code from the entry and from branches anywhere into this function."""
        end = self.addr + self.size
        seen, todo = set(), [self.addr] + sorted(e for e in entries if self.addr <= e < end)
        while todo:
            a = todo.pop()
            while self.addr <= a < end and a not in seen:
                seen.add(a)
                i = insns[a]
                if i is None:
                    break
                cond = i.cc not in (carm.ARM_CC_AL, carm.ARM_CC_INVALID)
                if i.id in (carm.ARM_INS_B, carm.ARM_INS_BL) and i.op_str.startswith("#"):
                    todo.append(int(i.op_str[1:], 0))
                    if i.id == carm.ARM_INS_B and not cond:
                        break
                if not cond and (i.id == carm.ARM_INS_BX or
                                 re.search(r"\bpc\b", i.op_str.split(",")[0]) or
                                 (i.mnemonic.startswith(("pop", "ldm")) and "pc" in i.op_str)):
                    break
                a += 4
        return seen

    def convert(self, entries: set = frozenset()) -> list[str]:
        end = self.addr + self.size
        insns = {}
        for off in range(0, self.size, 4):
            a = self.addr + off
            dis = list(self.md.disasm(self.data[off:off + 4], a))
            insns[a] = dis[0] if dis else None
        code = self.reachable(insns, entries)
        for a in insns:
            if a not in code and a not in self.tgt.relocs:
                insns[a] = None  # data (tables, pools)
        # literal pool words: targets of pc-relative ldr
        pool = {}
        for a, i in insns.items():
            if i is None or a in pool:
                continue
            m = re.match(r"^ldr(\w*)$", i.mnemonic)
            pm = re.match(r"^(\w+), \[pc, #(-?0x[0-9a-f]+|-?\d+)\]$", i.op_str)
            if m and pm and m.group(1) in UAL_COND | {""}:
                t = a + 8 + int(pm.group(2), 0)
                if self.addr <= t < end:
                    pool[t] = a
        # pool must be the tail of the function for `ldr rX, =` to reproduce it
        tail_pool = set()
        t = end - 4
        while t in pool:
            tail_pool.add(t)
            t -= 4
        # branch labels
        for a, i in insns.items():
            if i is None or a in tail_pool or a in self.tgt.relocs:
                continue
            if i.id in (carm.ARM_INS_B, carm.ARM_INS_BL) and i.op_str.startswith("#"):
                t = int(i.op_str[1:], 0)
                if self.addr <= t < end and t != a:
                    self.labels[t] = f"_{t:08x}"
        out = []
        for off in range(0, self.size, 4):
            a = self.addr + off
            if a in tail_pool:
                continue
            if a in self.labels:
                out.append(f"{self.labels[a]}:")
            out.append("    " + self.insn(a, insns[a], pool, tail_pool))
        # the pool words are only dropped if every one of them was rewritten as `ldr =`
        return out

    def raw(self, a: int, note: str) -> str:
        return f"dcd 0x{self.word(a):08x}  // {note}"

    def insn(self, a: int, i, pool: dict, tail_pool: set) -> str:
        r = self.tgt.relocs.get(a)
        if i is None:
            if r:
                return f"dcd {self.sym_or_raise(r[1])}"
            return f"dcd 0x{self.word(a):08x}"
        if r:
            if i.id in (carm.ARM_INS_B, carm.ARM_INS_BL, carm.ARM_INS_BLX) and r[0] != "load":
                return f"{i.mnemonic} {self.sym_or_raise(r[1])}"
            return f"dcd {self.sym_or_raise(r[1])}"
        text = self.mnem(a, i, pool, tail_pool)
        return text if text else self.raw(a, f"{i.mnemonic} {i.op_str}")

    def sym_or_raise(self, to: int) -> str:
        s = self.symbol(to)
        if s is None:
            raise ValueError(f"no symbol at 0x{to:08x}")
        self.decls.add(s)
        return s

    def mnem(self, a: int, i, pool: dict, tail_pool: set):
        w = self.word(a)
        cc = COND.get(i.cc, "")
        mn = i.mnemonic
        # strip the UAL condition suffix
        base = mn
        if cc:
            ual = {"cs": "hs", "cc": "lo"}.get(cc, cc)
            if base.endswith(ual):
                base = base[:-2]
            elif base.endswith(cc):
                base = base[:-len(cc)]
            else:
                return None
        ops = regs(i.op_str)
        s = ""
        if base.endswith("s") and base[:-1] in S_OPS:
            base, s = base[:-1], "s"
        if base in ("b", "bl", "bx", "blx"):
            if base in ("b", "bl") and ops.startswith("#"):
                t = int(ops[1:], 0)
                if t in self.labels:
                    return f"{base}{cc} {self.labels[t]}"
                sym = self.symbol(t)
                if sym and sym in self.names.values() and t not in range(self.addr, self.addr + self.size):
                    self.decls.add(sym)
                    return f"{base}{cc} {sym}"
                return self.raw(a, f"{mn} {self.describe(t)}")
            return f"{base}{cc} {ops}"
        if base in SHIFTS:
            parts = [p.strip() for p in ops.split(",")]
            if base == "rrx":
                return f"mov{cc}{s} {parts[0]}, {parts[1]}, rrx"
            if len(parts) == 3:
                return f"mov{cc}{s} {parts[0]}, {parts[1]}, {base} {parts[2]}"
            return None
        if base in S_OPS or base in ("cmp", "cmn", "tst", "teq", "clz"):
            return f"{base}{cc}{s} {ops}"
        if base in ("push", "pop"):
            if (w >> 25) & 7 == 4:  # block transfer
                return f"{'stm' if base == 'push' else 'ldm'}{cc}fd sp!, {reglist(ops)}"
            # single register: str rX, [sp, #-4]! / ldr rX, [sp], #4
            reg = ops.strip("{}")
            return (f"str{cc} {reg}, [sp, #-4]!" if base == "push" else f"ldr{cc} {reg}, [sp], #4")
        m = re.match(r"^(ldm|stm)(ia|ib|da|db)?$", base)
        if m:
            return f"{m.group(1)}{cc}{m.group(2) or 'ia'} {reglist(ops)}"
        m = re.match(r"^(ldr|str)(b|h|sb|sh|d|bt|t)?$", base)
        if m:
            pm = re.match(r"^(\w+), \[pc, #(-?0x[0-9a-f]+|-?\d+)\]$", ops)
            if pm and m.group(1) == "ldr" and not m.group(2):
                t = a + 8 + int(pm.group(2), 0)
                if t in tail_pool:
                    r = self.tgt.relocs.get(t)
                    val = self.sym_or_raise(r[1]) if r else f"0x{self.word(t):08x}"
                    return f"ldr{cc} {pm.group(1)}, ={val}"
                return None
            if "pc" in ops:
                return None
            return f"{m.group(1)}{cc}{m.group(2) or ''} {ops}"
        if base == "svc":
            return f"swi{cc} {ops.lstrip('#')}"
        if base == "mrs":
            psr = "spsr" if w & (1 << 22) else "cpsr"
            return f"mrs{cc} {REG_NAME[(w >> 12) & 15]}, {psr}"
        if base == "msr":
            psr = "spsr" if w & (1 << 22) else "cpsr"
            fields = "".join(c for bit, c in ((19, "f"), (18, "s"), (17, "x"), (16, "c")) if w & (1 << bit))
            if w & (1 << 25):
                return None
            return f"msr{cc} {psr}_{fields}, {REG_NAME[w & 15]}"
        if base in ("mcr", "mrc"):
            return f"{base}{cc} {ops}"
        return None

    def describe(self, t: int) -> str:
        best = None
        for addr, name in self.names.items():
            if addr <= t and (best is None or addr > best[0]):
                best = (addr, name)
        if best and t - best[0] < 0x2000:
            return f"{best[1]}+0x{t - best[0]:x}" if t != best[0] else best[1]
        return f"0x{t:08x}"


def blocks(text: str):
    """Yield (addr, start_line, end_line, header) of raw asm blocks (0-based line indices)."""
    lines = text.splitlines()
    ann = {}
    for i, l in enumerate(lines):
        m = srcmeta.ADDR_COMMENT.match(l)
        if m:
            ann[i] = int(m.group(2), 16)
    for i, l in enumerate(lines):
        m = ASM_START.match(l)
        if not m:
            continue
        addr = next((ann[j] for j in range(i - 1, max(i - 4, -1), -1) if j in ann), None)
        if addr is None:
            continue
        j = i + 1
        while lines[j].rstrip() != "}":
            j += 1
        body = lines[i + 1:j]
        if not any("nofralloc" in b for b in body[:2]):
            continue
        n = sum(1 for b in body if STMT.match(b))
        yield addr, i, j, m.group(1), n * 4


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("file")
    ap.add_argument("addrs", nargs="*")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--version", default="eur")
    a = ap.parse_args()
    tgt = Target(a.version)
    names = {}  # addr -> symbol name (function symbols win)
    for name, (addr, kind, mode, size) in tgt.syms.items():
        if addr in names and tgt.syms[names[addr]][1] == "function":
            continue
        names[addr] = name
    # every branch target in the library region (code reached from other functions)
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    entries = set()
    lo, hi = 0x02131000, 0x021478f4
    blob = tgt.read(lo, hi - lo)
    for off in range(0, hi - lo, 4):
        w = int.from_bytes(blob[off:off + 4], "little")
        if (w >> 25) & 7 == 5 and (w >> 28) != 15:
            imm = w & 0xFFFFFF
            imm = imm - (1 << 24) if imm & 0x800000 else imm
            entries.add(lo + off + 8 + imm * 4)
    want = {int(x, 16) for x in a.addrs}
    path = Path(a.file)
    text = path.read_text(encoding="utf-8")
    lines = text.splitlines()
    repl = []
    for addr, i, j, fname, size in blocks(text):
        if want and addr not in want:
            continue
        if not want and fname.startswith("gap_"):
            continue
        f = Func(tgt, addr, size, names)
        try:
            body = f.convert(entries)
        except ValueError as e:
            print(f"0x{addr:08x} {fname}: skipped ({e})")
            continue
        header = lines[i].rstrip()
        header = header[:-1].rstrip() if header.endswith("{") else header
        new = [header, "{"] + body + ["}"]
        raw = sum(1 for b in body if b.strip().startswith("dcd 0x"))
        print(f"0x{addr:08x} {fname}: {len(body)} lines, {raw} raw words")
        repl.append((i, j, new))
    if a.dry_run:
        for i, j, new in repl:
            print("\n".join(new))
        return 0
    for i, j, new in sorted(repl, reverse=True):
        lines[i:j + 1] = new
    path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
