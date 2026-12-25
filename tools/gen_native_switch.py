"""Generator for the script-native dispatcher func_021192d0 (src/script_native_game.cpp).

The function is one 25 KB `switch` over native ids 0x13..0x13D. This script disassembles it from
the ROM, splits it into case bodies (body address order = source order), translates every
straight-line case symbolically into C++ (pops, calls, loads/stores, pushes, returns) and takes
the complicated cases from a hand-written snippet file.

usage:
  python tools/gen_native_switch.py [--manual FILE] [--out FILE] [--list] [--case 0x16]
    --manual  hand-written case bodies (default: every tools/native_switch/*.cpp): blocks
              `//@case 0x16` ... up to the next `//@case` / `//@end`; their text replaces the
              generated body (everything between `case 0x16: {` and its closing brace).
    --out     output file (default build/scratch/native_gen.cpp); `//@proto` blocks of the manual
              files go into the prelude (types, inline helpers, prototypes that replace the
              generated ones)
    --list    print the cases the translator could not handle
    --case X  print the annotated listing and the translation of one case
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from fmatch import Target  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM  # noqa: E402

START, END = 0x021192D0, 0x0211F4F4
HELPER = 0x0211F480          # out-of-line message helper after the function
TABLE, NIDS, FIRST = 0x021192F4, 0x12B, 0x13
DEFAULT = 0x0211F3D4
REGS = ["r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r8", "sb", "sl", "fp", "ip", "lr"]


# ---------------------------------------------------------------------------------------------
# listing

def disassemble():
    tgt = Target("eur")
    code = tgt.read(START, END - START)
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    md.detail = True
    raw = {}
    for off in range(0, len(code), 4):
        a = START + off
        raw[a] = (int.from_bytes(code[off:off + 4], "little"), next(md.disasm(code[off:off + 4], a), None))
    pools = set()
    for a, (w, i) in raw.items():
        if a not in pools and i is not None and i.mnemonic.startswith("ldr") and "[pc" in i.op_str:
            for op in i.operands:
                if op.type == 3:
                    pools.add(a + 8 + op.mem.disp)
    ins = []
    for a in sorted(raw):
        w, i = raw[a]
        if a in pools:
            r = tgt.relocs.get(a)
            ins.append((a, w, f".word {tgt.name_of(r[1]) if r else hex(w)}"))
            continue
        txt = f"{i.mnemonic} {i.op_str}" if i else "???"
        if i and i.mnemonic in ("bl", "blx") and i.op_str.startswith("#"):
            txt = f"{i.mnemonic} {tgt.name_of(int(i.op_str[1:], 16))}"
        elif i and i.mnemonic.startswith("ldr") and "[pc" in i.op_str:
            pa = next(a + 8 + op.mem.disp for op in i.operands if op.type == 3)
            pw = int.from_bytes(tgt.read(pa, 4), "little")
            r = tgt.relocs.get(pa)
            val = tgt.name_of(r[1]) if r else f"#0x{pw:x}"
            txt = f"{i.mnemonic} {i.op_str.split(',')[0]}, ={val}"
        ins.append((a, w, txt))
    return tgt, ins


def split_cases(ins):
    by = {a: t for a, _, t in ins}
    targets = {}
    for k in range(NIDS):
        m = re.match(r"b #0x([0-9a-f]+)", by[TABLE + 4 * k])
        targets.setdefault(int(m.group(1), 16), []).append(FIRST + k)
    order = sorted(targets)
    out = []
    for i, t in enumerate(order):
        end = order[i + 1] if i + 1 < len(order) else DEFAULT + 0x14
        out.append((t, end, targets[t], [x for x in ins if t <= x[0] < end and not x[2].startswith(".word")]))
    return out


# ---------------------------------------------------------------------------------------------
# values

class Fail(Exception):
    pass


class V:
    """A symbolic value. kind: int | ptr | self | sp."""

    def __init__(self, kind, expr=None, base=None, off=0, const=None, tag=None, vid=None):
        self.kind, self.expr, self.base, self.off, self.const, self.tag, self.vid = kind, expr, base, off, const, tag, vid

    def c(self, want=None):
        if self.kind == "int":
            if want == "ptr":
                if self.const == 0:
                    return "NULL"
                return f"(void *){self.expr}"
            return self.expr
        if self.kind == "self":
            return "self"
        if self.kind == "sp":
            return self.case.obj_ref(self.off)
        if self.kind == "addoff":
            if self.case.is_ptr(self.base):
                return f"PTR({self.base.c()}, {self.off:#x})"
            return f"({self.base.c()} + {self.off:#x})"
        if self.kind == "ptr":
            if self.base == "self":
                return f"P({self.off:#x})"
            if self.off == 0:
                return self.base
            return f"PTR({self.base}, {self.off:#x})"
        raise Fail(f"value kind {self.kind}")


def const(n):
    n &= 0xFFFFFFFF
    s = n - (1 << 32) if n & 0x80000000 else n
    return V("int", expr=(hex(s) if s >= 10 or s < -9 else str(s)) if s >= 0 else f"-{-s:#x}" if s < -9 else str(s), const=s)


TYPES = {"ldr": "s32", "ldrh": "u16", "ldrsh": "s16", "ldrb": "u8", "ldrsb": "s8",
         "str": "s32", "strh": "u16", "strb": "u8"}


# ---------------------------------------------------------------------------------------------
# translation of one case

class Case:
    def __init__(self, ids, body, protos, nargs):
        self.ids, self.body, self.protos, self.nargs = ids, body, protos, nargs
        self.stmts = []
        self.nvar = 0
        self.npop = 0
        self.vals = {}     # vid -> usage kind ('ptr' if used as a pointer)
        self.decl = {}     # vid -> statement index of its declaration
        self.stkw = {}     # sp offset -> (type, value) of stores into stack objects
        self.objs = {}     # sp offset -> C type of a stack object (declared at the top of the case)

    def newvar(self, prefix):
        self.nvar += 1
        return f"{prefix}{self.nvar}"

    def obj_ref(self, off, want_type=None):
        """C expression for the address sp+off."""
        for base, ty in self.objs.items():
            if ty == "RefObj" and off == base + 4:
                return f"o{base:x}.Data()"
        if off not in self.objs:
            self.objs[off] = want_type or "u32"
        elif want_type and self.objs[off] == "u32":
            self.objs[off] = want_type
        return f"&o{off:x}"

    def obj_word(self, off, ty):
        """Value of a word read back from a stack object."""
        if off in self.objs:
            return f"o{off:x}" if self.objs[off] in ("u32", "int", "s32") else f"*(({ty} *)&o{off:x})"
        for base, t in self.objs.items():
            if base < off < base + 0x28:
                return f"LD({ty}, &o{base:x}, {off - base:#x})"
        self.objs[off] = "u32"
        return f"o{off:x}"

    def run(self):
        R = {"r0": V("self"), "r4": V("self"), "r1": V("int", expr="id")}
        fresh = set()
        prev_call_res = None
        stk = {}
        lines = self.body
        i = 0
        while i < len(lines):
            a, w, t = lines[i]
            i += 1
            m = re.match(r"(\w+)\s*(.*)", t)
            op, args = m.group(1), m.group(2)
            ops = [x.strip() for x in re.split(r",(?![^\[]*\])", args)] if args else []
            if op == "add" and ops[1] == "sp" and ops[0] == "sp":
                continue
            if op == "pop":
                rv = R.get("r0")
                if rv is None:
                    raise Fail("return value unknown")
                self.stmts.append(f"return {rv.c()};")
                if i != len(lines):
                    raise Fail("code after return")
                return
            if op in ("mov", "mvn") and len(ops) == 2:
                d, s = ops
                if s.startswith("#"):
                    v = int(s[1:], 0)
                    R[d] = const(~v if op == "mvn" else v)
                else:
                    if op == "mvn":
                        raise Fail("mvn reg")
                    R[d] = R.get(s) or self.fail(f"mov from unknown {s}")
                fresh.add(d)
                continue
            if op in ("add", "sub", "rsb") and len(ops) == 3:
                d, s, x = ops
                if s == "sp":
                    if op != "add" or not x.startswith("#"):
                        raise Fail("sp arithmetic")
                    R[d] = V("sp", off=int(x[1:], 0))
                    R[d].case = self
                    fresh.add(d)
                    continue
                base = R.get(s) or self.fail(f"{op} from unknown {s}")
                if base.kind == "sp":
                    if op != "add" or not x.startswith("#"):
                        raise Fail("sp arithmetic 2")
                    R[d] = V("sp", off=base.off + int(x[1:], 0))
                    R[d].case = self
                    fresh.add(d)
                    continue
                if x.startswith("#"):
                    n = int(x[1:], 0)
                    if op == "sub":
                        n = -n
                    if op == "rsb":
                        R[d] = V("int", expr=f"({n} - {base.c()})")
                    elif base.kind == "self":
                        R[d] = V("ptr", base="self", off=n)
                    elif base.kind == "ptr":
                        R[d] = V("ptr", base=base.base, off=base.off + n)
                    elif base.kind == "int" and base.const is not None:
                        R[d] = const(base.const + n)
                    elif base.kind == "int" and base.tag and base.tag[0] == "ptrval":
                        R[d] = V("ptr", base=base.expr, off=n)
                    elif base.kind == "int" and base.vid and n > 0 and self.is_ptr(base):
                        R[d] = V("ptr", base=base.expr, off=n)
                    elif base.kind == "int" and base.vid and n > 0:
                        R[d] = V("addoff", base=base, off=n)
                        R[d].case = self
                    else:
                        R[d] = V("int", expr=f"({base.c()} + {n:#x})" if n >= 0 else f"({base.c()} - {-n:#x})")
                else:
                    mm = re.match(r"(\w+)(?:\s*,\s*lsl #(\d+))?$", x)
                    if not mm:
                        mm2 = re.match(r"(\w+), lsl #(\d+)", x)
                        raise Fail(f"add form {x}")
                    other = R.get(mm.group(1)) or self.fail("add unknown")
                    sh = int(mm.group(2) or 0)
                    oe = other.c() if not sh else f"({other.c()} << {sh})"
                    if op == "add" and (base.kind in ("ptr", "self") or (base.tag and base.tag[0] == "ptrval")):
                        R[d] = V("ptr", base=f"PTR({base.c()}, {oe})", off=0)
                    elif op == "add":
                        R[d] = V("int", expr=f"({base.c()} + {oe})")
                    elif op == "sub":
                        R[d] = V("int", expr=f"({base.c()} - {oe})")
                    else:
                        R[d] = V("int", expr=f"({oe} - {base.c()})")
                fresh.add(d)
                continue
            if op in ("lsl", "asr", "lsr") and len(ops) == 3 and ops[2].startswith("#"):
                d, s, n = ops[0], ops[1], int(ops[2][1:], 0)
                v = R.get(s) or self.fail("shift unknown")
                if op == "lsl":
                    R[d] = V("int", expr=f"({v.c()} << {n})", tag=("lsl", v, n))
                else:
                    if v.tag and v.tag[0] == "lsl" and v.tag[2] == n and n in (16, 24):
                        ty = {(16, "asr"): "s16", (16, "lsr"): "u16", (24, "asr"): "s8", (24, "lsr"): "u8"}[(n, op)]
                        R[d] = V("int", expr=f"({ty}){v.tag[1].c()}")
                    else:
                        cast = "(u32)" if op == "lsr" else ""
                        R[d] = V("int", expr=f"({cast}{v.c()} >> {n})")
                fresh.add(d)
                continue
            if op in ("and", "orr", "eor", "bic") and len(ops) == 3:
                d, s, x = ops
                v = R.get(s) or self.fail("and unknown")
                if op == "and" and x == "#0xff":
                    R[d] = V("int", expr=f"(u8){v.c()}")
                elif x.startswith("#"):
                    n = int(x[1:], 0)
                    sym = {"and": "&", "orr": "|", "eor": "^", "bic": "& ~"}[op]
                    R[d] = V("int", expr=f"({v.c()} {sym}{n:#x})" if op == "bic" else f"({v.c()} {sym} {n:#x})")
                else:
                    o = R.get(x) or self.fail("and unknown 2")
                    sym = {"and": "&", "orr": "|", "eor": "^", "bic": "& ~"}[op]
                    R[d] = V("int", expr=f"({v.c()} {sym} {o.c()})")
                fresh.add(d)
                continue
            if op == "mul" and len(ops) == 3:
                d, s, x = ops
                R[d] = V("int", expr=f"({R[s].c()} * {R[x].c()})")
                fresh.add(d)
                continue
            if op in TYPES and op.startswith("ldr"):
                d, mem = ops[0], ops[1]
                if mem.startswith("="):
                    sym = mem[1:]
                    if sym.startswith("#"):
                        R[d] = const(int(sym[1:], 0))
                    else:
                        R[d] = V("int", expr=f"(u32){sym}", tag=("sym", sym))
                    fresh.add(d)
                    continue
                mm = re.match(r"\[(\w+)(?:, #(-?0x[0-9a-f]+|-?\d+))?\]$", mem)
                mm2 = re.match(r"\[(\w+), (\w+)\]$", mem)
                ty = TYPES[op]
                if mm:
                    off = int(mm.group(2), 0) if mm.group(2) else 0
                    if mm.group(1) == "sp":
                        R[d] = V("int", expr=self.obj_word(off, ty))
                        fresh.add(d)
                        continue
                    b = R.get(mm.group(1)) or self.fail("load base unknown")
                    if b.kind == "sp":
                        if off == 0 and op == "ldr":
                            R[d] = V("int", expr="?vptr", tag=("vptr", b))
                        else:
                            R[d] = V("int", expr=self.obj_word(b.off + off, ty))
                        fresh.add(d)
                        continue
                    if b.kind == "addoff":
                        self.use_ptr(b.base)
                        R[d] = V("int", expr=f"LD({ty}, {b.base.expr}, {b.off + off:#x})")
                        fresh.add(d)
                        continue
                    if b.tag and b.tag[0] == "vptr" and op == "ldr":
                        R[d] = V("int", expr="?vslot", tag=("vslot", b.tag[1], off))
                        fresh.add(d)
                        continue
                    if off == 0 and op == "ldr" and (b.kind in ("ptr", "self") or b.vid):
                        R[d] = V("int", expr=f"LD(s32, {b.c() if b.kind != 'int' else b.expr}, 0)", tag=("vptr", b))
                        if b.kind == "int":
                            self.use_ptr(b)
                        fresh.add(d)
                        continue
                    if b.kind == "int" and b.tag and b.tag[0] == "sym":
                        sym = b.tag[1]
                        if sym == "data_021c0e20" and off == 0 and op == "ldr":
                            R[d] = V("int", expr="GD", tag=("ptrval",))
                        else:
                            R[d] = V("int", expr=f"LD({ty}, {sym}, {off:#x})", tag=("ld", sym))
                    elif b.kind == "self":
                        R[d] = V("int", expr=f"F({ty}, {off:#x})", tag=("selfld", off))
                    elif b.kind == "ptr":
                        R[d] = V("int", expr=f"LD({ty}, {b.c()}, {off:#x})")
                    elif b.kind == "int":
                        self.use_ptr(b)
                        R[d] = V("int", expr=f"LD({ty}, {b.expr}, {off:#x})")
                    else:
                        raise Fail("load base kind")
                elif mm2:
                    b = R.get(mm2.group(1))
                    x = R.get(mm2.group(2))
                    if b is None or x is None:
                        raise Fail("load reg unknown")
                    if b.kind == "int":
                        self.use_ptr(b)
                    be = b.expr if b.kind == "int" and not (b.tag and b.tag[0] == "sym") else (b.tag[1] if b.tag and b.tag[0] == "sym" else b.c())
                    R[d] = V("int", expr=f"LD({ty}, PTR({be}, {x.c()}), 0)")
                else:
                    raise Fail(f"load form {mem}")
                fresh.add(d)
                # value loaded from memory: if later used as pointer it gets a cast in LD
                continue
            if op in TYPES and op.startswith("str"):
                s, mem = ops[0], ops[1]
                v = R.get(s) or self.fail("store unknown")
                mm = re.match(r"\[(\w+)(?:, #(-?0x[0-9a-f]+|-?\d+))?\]$", mem)
                if not mm:
                    raise Fail(f"store form {mem}")
                off = int(mm.group(2), 0) if mm.group(2) else 0
                if mm.group(1) == "sp":
                    if off < 0x10:
                        stk[off] = v
                        continue
                    self.stkw[off] = (TYPES[op], v)
                    continue
                b = R.get(mm.group(1)) or self.fail("store base unknown")
                if b.kind == "sp":
                    self.stkw[b.off + off] = (TYPES[op], v)
                    continue
                ty = TYPES[op]
                if b.kind == "addoff":
                    self.use_ptr(b.base)
                    self.stmts.append(f"LD({ty}, {b.base.expr}, {b.off + off:#x}) = {v.c()};")
                    continue
                if b.kind == "self":
                    self.stmts.append(f"F({ty}, {off:#x}) = {v.c()};")
                elif b.kind == "ptr":
                    self.stmts.append(f"LD({ty}, {b.c()}, {off:#x}) = {v.c()};")
                elif b.kind == "int":
                    self.use_ptr(b)
                    be = b.tag[1] if b.tag and b.tag[0] == "sym" else b.expr
                    self.stmts.append(f"LD({ty}, {be}, {off:#x}) = {v.c()};")
                continue
            if op == "stm" and ops[0] == "sp":
                regs = re.findall(r"\w+", args.split("{")[1])
                for k, r in enumerate(regs):
                    stk[4 * k] = R.get(r) or self.fail("stm unknown")
                continue
            if op in ("bl", "blx"):
                # loads still held in callee-saved registers happened before the call: materialise them
                for r in ("r5", "r6", "r7", "r8", "sb", "sl", "fp"):
                    v = R.get(r)
                    if v is not None and v.kind == "int" and v.expr and ("LD(" in v.expr or "F(" in v.expr) \
                            and not re.fullmatch(r"[a-z]\d+", v.expr):
                        nv = self.newvar("v")
                        self.stmts.append(f"int {nv} = {v.expr};")
                        nval = V("int", expr=nv)
                        for r2 in list(R):
                            if R[r2] is v:
                                R[r2] = nval
            if op == "bl":
                name = ops[0]
                n = self.nargs.get(name)
                if n is None:
                    raise Fail(f"no arity for {name}")
                argv = []
                for k in range(min(n, 4)):
                    r = f"r{k}"
                    v = R.get(r)
                    if v is None:
                        raise Fail(f"{name}: arg {r} unknown")
                    argv.append(v)
                for k in range(4, n):
                    v = stk.get(4 * (k - 4))
                    if v is None:
                        raise Fail(f"{name}: stack arg {k} unknown")
                    argv.append(v)
                stk = {}
                call = self.emit_call(name, argv)
                for r in ("r0", "r1", "r2", "r3", "ip", "lr"):
                    R.pop(r, None)
                if call is not None:
                    R["r0"] = call
                fresh = set()
                continue
            if op == "blx" and len(ops) == 1:
                fv = R.get(ops[0])
                if not fv or not (fv.tag and fv.tag[0] == "vslot"):
                    raise Fail("blx target")
                obj, slot = fv.tag[1], fv.tag[2]
                this = R.get("r0")
                if this is None or not (this is obj or (this.kind == obj.kind and this.c() == obj.c())):
                    raise Fail("blx this")
                # arguments: argument registers written since the last call (not the slot/vptr temps)
                n = 0
                for k in (1, 2, 3):
                    r = f"r{k}"
                    if r in fresh and r != ops[0] and not (R.get(r) and R[r].tag and R[r].tag[0] in ("vptr", "vslot")):
                        n = k
                argv = [R[f"r{k}"] for k in range(1, n + 1)]
                vid = self.newvar("t")
                self.stmts.append(("VCALL", obj, slot, argv, vid))
                for r in ("r0", "r1", "r2", "r3", "ip", "lr"):
                    R.pop(r, None)
                R["r0"] = V("int", expr=vid, vid=vid)
                fresh = set()
                continue
            raise Fail(f"unhandled: {t}")
        raise Fail("no return")

    def fail(self, msg):
        raise Fail(msg)

    def use_ptr(self, v):
        if v.vid:
            self.vals[v.vid] = "ptr"
            c = VID_CALLEE.get(v.vid + "@" + hex(self.ids[0]))
            if c:
                RET_PTR.add(c)

    def emit_call(self, name, argv):
        if name == "ScriptVM_PopInt":
            if argv[0].kind != "ptr" or argv[0].base != "self" or argv[0].off != 8:
                raise Fail("pop on other vm")
            self.npop += 1
            v = f"a{self.npop}"
            self.stmts.append(f"int {v} = POP();")
            return V("int", expr=v)
        if name == "ScriptVM_PopString":
            self.npop += 1
            v = f"s{self.npop}"
            self.stmts.append(f"const char *{v} = POPSTR();")
            return V("int", expr=v, tag=("ptrval",))
        if name == "ScriptVM_Push":
            if argv[0].kind != "ptr" or argv[0].base != "self" or argv[0].off != 8:
                raise Fail("push on other vm")
            self.stmts.append(f"PUSH({argv[1].c()});")
            return None
        if name == "StateMachine_Message" and argv[1].kind == "sp":
            n0 = argv[1].off
            w = {k: self.stkw.get(n0 + k) for k in range(0, 0x28, 4)}
            if w[0] and w[0][1].tag == ("sym", "data_02174b3c"):
                if not w[4] or w[4][1].const is None:
                    raise Fail("message type unknown")
                extras = []
                for k in (8, 0xC, 0x10):
                    if w[k]:
                        extras.append(w[k][1])
                    else:
                        break
                vid = self.newvar("t")
                self.stmts.append(("POST", argv[0], w[4][1], extras, vid + f"@{n0:x}"))
                for k in range(0, 0x28):
                    self.stkw.pop(n0 + k, None)
                return V("int", expr=vid, vid=vid)
        for v in argv:
            if v.kind == "sp":
                base = v.off
                if name in OBJ_TYPES:
                    self.obj_ref(base, OBJ_TYPES[name])
                # plain words stored into a stack object right before the call (by-reference argument)
                for off in sorted(self.stkw):
                    if base <= off < base + 4 and self.objs.get(base, "u32") in ("u32",):
                        self.obj_ref(base)
                        ty, val = self.stkw.pop(off)
                        self.stmts.append(f"o{base:x} = {val.c()};")
        if name == "_ZN6NpcRefC1Ei":
            if argv[0].kind != "sp":
                raise Fail("NpcRef not on stack")
            self.objs[argv[0].off] = "NpcRef!"
            self.stmts.append(f"NpcRef o{argv[0].off:x}({argv[1].c()});")
            return None
        if name in METHODS:
            if argv[0].kind != "sp":
                raise Fail("method on non-stack object")
            vid = self.newvar("t")
            self.stmts.append(("METHOD", f"o{argv[0].off:x}", METHODS[name], argv[1:], vid))
            return V("int", expr=vid, vid=vid)
        if name == "StateMachine_Message" and argv[1].kind == "sp":
            n0 = argv[1].off
            w = {k: self.stkw.get(n0 + k) for k in range(0, 0x28, 4)}
            if w[0] and w[0][1].tag == ("sym", "data_02174b3c"):
                if not w[4] or w[4][1].const is None:
                    raise Fail("message type unknown")
                extras = []
                for k in (8, 0xC, 0x10):
                    if w[k]:
                        extras.append(w[k][1])
                    else:
                        break
                vid = self.newvar("t")
                self.stmts.append(("POST", argv[0], w[4][1], extras, vid + f"@{n0:x}"))
                for k in range(0, 0x28):
                    self.stkw.pop(n0 + k, None)
                return V("int", expr=vid, vid=vid)
        proto = self.protos.setdefault(name, {"sites": [], "nparams": 0})
        proto["nparams"] = max(proto["nparams"], len(argv))
        cargs = list(enumerate(argv))
        vid = self.newvar("t")
        VID_CALLEE[vid + "@" + hex(self.ids[0])] = name
        self.stmts.append(("CALL", name, cargs, vid))
        proto["sites"].append((self, cargs))
        res = V("int", expr=vid, vid=vid)
        return res

    def is_ptr(self, v):
        if v.kind in ("ptr", "self", "sp") or (v.tag and v.tag[0] == "ptrval"):
            return True
        if v.vid:
            c = VID_CALLEE.get(v.vid + "@" + hex(self.ids[0]))
            if c in RET_PTR or (c in CXX and CXX[c][1] and "*" in CXX[c][1].split(CXX[c][0] + "(")[0]):
                return True
        return False

    def render(self, protos):
        out = []
        for off in sorted(self.objs, reverse=True):
            ty = self.objs[off]
            if not ty.endswith("!"):
                out.append(f"{ty} o{off:x};")
        if self.stkw:
            raise Fail(f"unconsumed stack stores {sorted(hex(x) for x in self.stkw)}")
        for s in self.stmts:
            if isinstance(s, tuple) and s[0] in ("VCALL", "POST", "METHOD"):
                kind, obj, x, argv, vid = s
                args = [v.c() if not self.is_ptr(v) else f"(int){v.c()}" for v in argv]
                if kind == "VCALL" and obj.c().endswith(".Data()"):
                    call = f"{obj.c()}->v{x:02X}({', '.join(args)})"
                elif kind == "VCALL" and (x, len(argv)) in VOBJ_SLOTS:
                    call = f"((VObj *){obj.c()})->v{x:02X}({', '.join(args)})"
                elif kind == "VCALL":
                    call = f"VC{len(argv)}(int, {obj.c()}, {x:#x}{''.join(', ' + a for a in args)})"
                elif kind == "METHOD":
                    call = f"{obj}.{x}({', '.join(args)})"
                else:
                    sm = obj.c()
                    sm = sm if sm.startswith("F(StateMachine") else f"(StateMachine *){sm}"
                    vid, mo = vid.split("@")
                    if argv:
                        # messages with plain words: a direct local (its stack slot is in the
                        # function-level group of the original, not with the inline Post messages)
                        out.append(f"StateMsgW{len(argv)} m{mo}({x.c()}{''.join(', ' + a for a in args)});")
                        call = f"StateMachine_Message({sm}, (StateMsg *)&m{mo})"
                    else:
                        call = f"StateMachine_Post({sm}, {x.c()})"
                if self.used(vid):
                    out.append(f"int {vid} = {call};")
                else:
                    out.append(f"{call};")
                continue
            if isinstance(s, tuple):
                _, name, cargs, vid = s
                params = protos[name]["ptypes"]
                args = []
                for k, v in cargs:
                    want = params[k] if k < len(params) else "int"
                    e = v.c()
                    if want.endswith("*"):
                        if not self.is_ptr(v):
                            e = "NULL" if v.const == 0 else f"({want}){e}"
                        elif want != "void *":
                            e = f"({want}){e}"
                    elif self.is_ptr(v):
                        e = f"(int){e}"
                    args.append(e)
                call = f"{CXX.get(name, (name,))[0]}({', '.join(args)})"
                if self.used(vid):
                    rt = "void *" if name in RET_PTR else "int"
                    if name in CXX:
                        rt = CXX[name][1].split(CXX[name][0] + "(")[0].strip() if CXX[name][1] else "BOOL"
                    protos[name]["rets"].add(rt)
                    out.append(f"{rt}{'' if rt.endswith('*') else ' '}{vid} = {call};")
                else:
                    out.append(f"{call};")
            else:
                out.append(s)
        return out

    def used(self, vid):
        pat = re.compile(rf"\b{vid}\b")
        for s in self.stmts:
            if isinstance(s, tuple):
                vals = [v for _, v in s[2]] if s[0] == "CALL" else list(s[3]) + ([s[1]] if isinstance(s[1], V) else [])
                if s[0] == "POST":
                    vals.append(s[2])
                if any(pat.search(self.cexpr(v)) for v in vals):
                    return True
            elif pat.search(s):
                return True
        return False

    @staticmethod
    def cexpr(v):
        try:
            return v.c()
        except Fail:
            return ""


# ---------------------------------------------------------------------------------------------
# arity inference

def infer_arity(cases, tgt):
    """Number of arguments per callee: the highest argument register (or stack slot) written since
    the previous call at any call site; r0 still holding the previous call's result (or `self` at
    the start of a case) counts when the callee reads r0."""
    nargs = dict(FIXED_ARITY)
    for t, end, ids, body in cases:
        setr = {"r0keep"}
        targets = {int(m.group(1), 16) for _, _, x in body for m in [re.match(r"b\w* #0x([0-9a-f]+)$", x)] if m}
        for a, w, txt in body:
            if a in targets:
                setr = set()
            if re.match(r"b\w* #0x", txt) or re.match(r"\w+(eq|ne|lt|gt|le|ge|hi|ls|lo|hs|mi|pl) ", txt):
                setr = set()
            m = re.match(r"bl (\S+)", txt)
            if m:
                name = m.group(1)
                n = 1 if "r0keep" in setr and callee_reads_r0(tgt, name) else 0
                setr.discard("r0keep")
                for k in range(4):
                    if f"r{k}" in setr:
                        n = k + 1
                stk = [o for o in setr if isinstance(o, int)]
                if stk:
                    n = max(n, 4 + max(stk) // 4 + 1)
                if name not in FIXED_ARITY:
                    nargs[name] = max(nargs.get(name, 0), n)
                setr = {"r0keep"}
                continue
            mm = re.match(r"(\w+)\s+(\w+)(.*)", txt)
            if not mm:
                continue
            op, d, rest = mm.group(1), mm.group(2), mm.group(3)
            # a register read after its last write is a scratch value, not an argument
            for r in re.findall(r"\b(r[0-3])\b", rest if not op.startswith(("str", "cmp", "tst")) else d + rest):
                setr.discard(r)
            if d == "r0" and not op.startswith(("str", "cmp", "tst")):
                setr.discard("r0keep")
            if op.startswith(("str", "cmp", "tst", "push", "pop")) or op in ("b", "bne", "beq"):
                if op.startswith("str"):
                    ms = re.search(r"\[sp(?:, #(0x[0-9a-f]+|\d+))?\]", txt)
                    if ms:
                        off = int(ms.group(1), 0) if ms.group(1) else 0
                        if off < 0x10:
                            setr.add(off)
                continue
            if op == "stm" and d == "sp":
                regs = re.findall(r"\w+", txt.split("{")[1])
                for k in range(len(regs)):
                    setr.add(4 * k)
                continue
            setr.add(d)
    return nargs


FIXED_ARITY = {"ScriptVM_PopInt": 1, "ScriptVM_PopString": 1, "ScriptVM_Push": 2,
               "StateMachine_Message": 2, "ScriptVM_CallNative_base": 2}

# callees with C++ linkage or real names: linker name -> (call name, declaration or None)
CXX = {
    "_Z12GetEventFlagj": ("GetEventFlag", "BOOL GetEventFlag(u32 id);"),
    "_Z12SetEventFlagjb": ("SetEventFlag", "void SetEventFlag(u32 id, bool value);"),
    "_Z13func_020997c8i": ("func_020997c8", "u32 func_020997c8(int i);"),
    "_Z13func_0209d5fcj": ("func_0209d5fc", "void func_0209d5fc(u32 index);"),
    "_Z13func_0209e35ci": ("func_0209e35c", "int func_0209e35c(int recipe);"),
    "_Z13func_0209e494iPjS_": ("func_0209e494", "void func_0209e494(int recipe, u32 *a, u32 *b);"),
    "_Z14Dish_GetRecipei": ("Dish_GetRecipe", "int Dish_GetRecipe(int item);"),
    "_Z14Entity_GetNamei": ("Entity_GetName", "const char *Entity_GetName(int entity);"),
    "_Z8AddMoneyi": ("AddMoney", "u32 AddMoney(int amount);"),
    "_Z8SetMoneyj": ("SetMoney", "void SetMoney(u32 money);"),
    "_Z9AddMedalsi": ("AddMedals", "u32 AddMedals(int amount);"),
    "_Z9SetMedalsj": ("SetMedals", "void SetMedals(u32 medals);"),
    "0x0211f480": ("PostMsg8", "static BOOL PostMsg8(StateMachine *sm, u32 v);"),
}


def callee_reads_r0(tgt, name, cache={}):
    """Does the callee read r0 before writing it (first basic block)?"""
    if name in cache:
        return cache[name]
    addr = tgt.resolve(name) if not name.startswith("0x") else int(name, 16)
    res = False
    if addr is not None:
        md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
        try:
            code = tgt.read(addr, 0x40)
        except KeyError:
            code = b""
        for i in md.disasm(code, addr):
            ops = i.op_str
            mn = i.mnemonic
            if mn.startswith("push") or mn.startswith("stm"):
                if "r0" in ops:
                    res = True
                    break
                continue
            regs = re.findall(r"\br\d+\b|\bsb\b|\bsl\b|\bfp\b|\bip\b|\blr\b", ops)
            if mn.startswith(("str", "cmp", "tst", "cmn")):
                if "r0" in regs:
                    res = True
                    break
            elif regs:
                if "r0" in regs[1:]:
                    res = True
                    break
                if regs[0] == "r0":
                    break
            if mn.startswith("b"):
                break
    cache[name] = res
    return res


# ---------------------------------------------------------------------------------------------

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--manual", nargs="*", default=[str(p) for p in sorted((ROOT / "tools/native_switch").glob("*.cpp"))])
    ap.add_argument("--out", default=str(ROOT / "build/scratch/native_gen.cpp"))
    ap.add_argument("--arity", default=str(ROOT / "tools/native_switch/arity.txt"),
                    help="overrides: lines `name N`")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--case")
    ap.add_argument("--only", nargs="*", default=[], help="emit only these cases (experiments)")
    a = ap.parse_args()

    ONLY.update(int(x, 16) for x in a.only)
    tgt, ins = disassemble()
    cases = split_cases(ins)
    nargs = infer_arity(cases, tgt)
    ov = Path(a.arity)
    if ov.exists():
        for line in ov.read_text().splitlines():
            p = line.split("#")[0].split()
            if len(p) == 2:
                nargs[p[0]] = int(p[1])
    manual = {}
    global EXTRA_PROTO
    for mf in a.manual:
        mp = Path(mf)
        if not mp.exists():
            continue
        cur = None
        for line in mp.read_text().splitlines():
            m = re.match(r"//@case (0x[0-9a-fA-F]+)", line)
            if m:
                cur = int(m.group(1), 16)
                manual[cur] = []
                continue
            if line.startswith("//@proto"):
                cur = "proto"
                continue
            if line.startswith("//@end"):
                cur = None
                continue
            if cur == "proto":
                EXTRA_PROTO.append(line)
            elif cur is not None:
                manual[cur].append(line)
    protos = {}
    results = []
    failed = []
    for t, end, ids, body in cases:
        if t == DEFAULT:
            continue
        cid = ids[0]
        if cid in manual:
            # still translated (when possible) so that the prototypes do not depend on the manual set
            try:
                Case(ids, body, protos, nargs).run()
            except Fail:
                pass
            results.append((t, ids, None, manual[cid]))
            continue
        c = Case(ids, body, protos, nargs)
        try:
            c.run()
            results.append((t, ids, c, None))
        except Fail as e:
            failed.append((cid, t, str(e), len(body)))
            results.append((t, ids, None, None))
        if a.case and int(a.case, 16) in ids:
            for x in body:
                print(f"{x[0]:08x}  {x[2]}")
    # prototypes: a parameter is a pointer when some site passes a pointer and the others
    # constants; a callee returns a pointer when a result is used as one (fixed point)
    for it in range(4):
        for name, p in protos.items():
            pt = []
            for k in range(p["nparams"]):
                kinds = set()
                for c, cargs in p["sites"]:
                    if k < len(cargs):
                        v = cargs[k][1]
                        kinds.add("ptr" if c.is_ptr(v) else ("const" if v.const is not None else "int"))
                pt.append("void *" if "ptr" in kinds and "int" not in kinds else "int")
            p["ptypes"] = pt
            for c, cargs in p["sites"]:
                for k, v in cargs:
                    if pt[k] == "void *" and v.vid:
                        c.use_ptr(v)
        for name, p in protos.items():
            p["rets"] = set()
    # parameter types of functions declared in the //@proto blocks (the generated calls cast to them)
    for line in EXTRA_PROTO:
        m = re.match(r'\s*(?:extern "C"\s+)?(?:static\s+)?[\w\s\*&]*?\b(\w+)\(([^()]*)\);', line)
        if m and m.group(1) in protos and not line.lstrip().startswith(("#", "//", "/*")):
            ps = [x.strip() for x in m.group(2).split(",") if x.strip() and x.strip() != "void"]
            types = []
            for x in ps:
                mm = re.match(r"(.*?[\s\*&])(\w+)$", x)
                if mm and mm.group(1).strip() and mm.group(2) not in ("int", "u32", "s32", "u16", "s16", "u8", "s8", "BOOL", "bool", "char"):
                    x = mm.group(1).strip()
                x = re.sub(r"\s+\*", " *", x)
                types.append(x if x.endswith("*") else "int")
            PTYPES.setdefault(m.group(1), types)
    for name, p in protos.items():
        if name in PTYPES:
            p["ptypes"] = PTYPES[name]
        if name in CXX and CXX[name][1]:
            m = re.match(r".*?\((.*)\);", CXX[name][1])
            p["ptypes"] = [(x.strip().rsplit("*", 1)[0].strip() + " *") if "*" in x else "int" for x in m.group(1).split(",")] if m.group(1) else []
    rendered = {}
    for k, (t, ids, c, man) in enumerate(results):
        if c is not None:
            try:
                c.render(protos)          # first pass creates the stack objects
                rendered[t] = msg_temporaries(c.render(protos))
            except Fail as e:
                failed.append((ids[0], t, str(e), len(c.body)))
                results[k] = (t, ids, None, None)
    if a.case:
        for t, ids, c, man in results:
            if int(a.case, 16) in ids:
                print("\n".join(rendered.get(t, man or ["<failed>"])))
        return
    if a.list:
        for cid, t, msg, n in failed:
            print(f"case {cid:#x} @{t:08x} ({n} insns): {msg}")
        print(f"{len(failed)} cases need manual work")
    write_file(Path(a.out), results, rendered, protos, nargs, ins)


def write_file(path, results, rendered, protos, nargs, ins):
    L = []
    L.append(PRELUDE)
    for name in sorted(CXX):
        if CXX[name][1]:
            L.append(CXX[name][1])
    L.append("")
    L.extend(EXTRA_PROTO)
    extra = "\n".join(EXTRA_PROTO)
    L.append("")
    L.append("extern \"C\" {")
    syms = set()
    for t, s in rendered.items():
        for line in s:
            syms |= set(re.findall(r"\bdata_[0-9a-f]{8}\b", line))
    for t, ids, c, man in results:
        for line in man or []:
            syms |= set(re.findall(r"\bdata_[0-9a-f]{8}\b", line))
    for sname in sorted(syms - {"data_021c0e20", "data_02174b3c"}):
        if not re.search(rf"\b{sname}\b", extra):
            L.append(f"extern char {sname}[];")
    for name in sorted(set(protos) | set(nargs)):
        if name in KNOWN or name in CXX or re.search(rf"\b{re.escape(name)}\b", extra) or name.startswith("0x"):
            continue
        if name in protos:
            p = protos[name]
            rt = "void *" if name in RET_PTR else ("int " if p["rets"] else "void ")
            ps = ", ".join(p["ptypes"]) or "void"
        else:
            rt = "int "
            ps = ", ".join(["int"] * nargs[name]) or "void"
        L.append(f"{rt}{name}({ps});")
    L.append("}  // extern \"C\"")
    L.append("")
    L.append("// 0x021192d0")
    L.append("extern \"C\" int func_021192d0(EventScript *self, int id) {")
    L.append("    switch (id) {")
    for t, ids, c, man in results:
        if ONLY and not set(ids) & ONLY:
            continue
        for cid in ids:
            L.append(f"    case {cid:#x}:")
        L[-1] += " {"
        if man is not None:
            L.extend(man)
        elif t in rendered:
            L.extend("        " + s for s in rendered[t])
        else:
            L.append(f"        /* TODO @{t:08x} */")
            L.append("        return 1;")
        L.append("    }")
    L.append("    }")
    L.append("    return self->vm.ScriptRunner::CallNative(id);")
    L.append("}")
    L.append("")
    L.append(EPILOGUE)
    path.write_text("\n".join(L) + "\n", newline="\n") if False else open(path, "w", newline="\n").write("\n".join(L) + "\n")


MSG_CLASSES = {"func_020606f4": "TextMsg", "func_0211f590": "TextMsgS6", "func_0211f4f4": "TextMsgS5"}


def msg_temporaries(lines):
    """`MsgBuf o; ctor(&o, ...); StateMachine_Message(sm, &o); func_020063c8(&o);` -> a temporary
    message object: `SendMsg(sm, TextMsg(...));` (its stack slot is allocated after all locals)."""
    out = list(lines)
    drop = set()
    for i, l in enumerate(lines):
        m = re.match(r"(func_\w+)\(&(o[0-9a-f]+), (.*)\);$", l)
        if not m or m.group(1) not in MSG_CLASSES:
            continue
        o = m.group(2)
        if i + 2 >= len(lines):
            continue
        m2 = re.match(rf"(?:int (\w+) = )?StateMachine_Message\((.*), \(StateMsg \*\)&{o}\);$", lines[i + 1])
        if not m2 or lines[i + 2] != f"func_020063c8(&{o});":
            continue
        res = f"int {m2.group(1)} = " if m2.group(1) else ""
        out[i] = f"{res}Post{MSG_CLASSES[m.group(1)]}({m2.group(2)}, {m.group(3)});"
        out[i + 1] = out[i + 2] = None
        drop.add(f"MsgBuf {o};")
    return [x for x in out if x is not None and x not in drop]


OBJ_TYPES = {"AnimalRef_Init": "RefObj", "SpriteRef_Init": "RefObj", "func_020606f4": "MsgBuf",
             "func_0211f590": "MsgBuf", "func_0211f4f4": "MsgBuf"}
METHODS = {"_ZN6NpcRef12AddAffectionEi": "AddAffection", "_ZN6NpcRef12GetDailyFlagEv": "GetDailyFlag",
           "_ZN6NpcRef12SetAffectionEi": "SetAffection", "_ZN6NpcRef8SetFlag2Ei": "SetFlag2",
           "_ZN6NpcRef8SetFlagsEii": "SetFlags"}
VOBJ_SLOTS = {(0x14, 2), (0x18, 0), (0x20, 1)}  # virtual slots of VObj (native_common.cpp)
PTYPES = {"StateMachine_Message": ["StateMachine *", "StateMsg *"]}  # typed parameters of declared callees
VID_CALLEE = {}   # "tN@case" -> callee
RET_PTR = set()   # callees whose result is used as a pointer
EXTRA_PROTO = []  # //@proto lines of the manual files
ONLY = set()      # --only

KNOWN = {"ScriptVM_PopInt", "ScriptVM_PopString", "ScriptVM_Push", "StateMachine_Message", "ScriptVM_CallNative_base",
         "_ZN12ScriptRunner10CallNativeEi"}

PRELUDE = r'''// Script native dispatcher of the event script VM (generated by tools/gen_native_switch.py,
// then edited by hand).

#include "game/ScriptVM.h"
#include "game/StateMachine.h"

struct EventScriptVM : public ScriptRunner {
};

/* The event script manager: primary base (vtable data_0218c344), the script VM at +8. */
struct EventScript {
    void *vtable;
    u32 unk4;
    EventScriptVM vm;
};

extern "C" {
s32 ScriptVM_PopInt(ScriptVM *self);
const char *ScriptVM_PopString(ScriptVM *self);
void ScriptVM_Push(ScriptVM *self, s32 value);

extern struct GameData *data_021c0e20;
}

#define POP() ScriptVM_PopInt(&self->vm)
#define POPSTR() ScriptVM_PopString(&self->vm)
#define PUSH(v) ScriptVM_Push(&self->vm, (v))
static inline u8 *GDI() { return (u8 *)data_021c0e20; }
#define GD GDI()
#define P(off) ((u8 *)self + (off))
#define PTR(b, off) ((u8 *)(b) + (off))
#define F(T, off) (*(T *)((u8 *)self + (off)))
#define LD(T, b, off) (*(T *)((u8 *)(b) + (off)))
#define VCALL0(obj, slot) ((void (*)(void *))(*(void ***)(obj))[(slot) / 4])(obj)
'''

EPILOGUE = r'''// 0x0211f480
static BOOL PostMsg8(StateMachine *sm, u32 v) {
    return StateMachine_Post(sm, 8, v, 0, 0, 0) != -1;
}
'''

if __name__ == "__main__":
    main()
