"""statics.py [--all] [SYM ...]: find a TU's function-local statics in its .bss [PD].

mwcc addresses a TU's statics from the section start (`ldr rX, =section; strb rY, [rX, #off]`), so dsd
sees one .bss symbol at the section start that many functions load, each with its own offsets. For
every .bss symbol (or the given ones) this lists which function uses which offsets (dsd asm in
build/asm/src: a `ldr` of a pool word holding the symbol, then `[reg, #off]` accesses in the same
block). Offsets used by one function only are its local statics (declare them in that function, in
address order; docs/idioms/globals_data.md [PD]). Without --all only symbols with such exclusive
offsets in a function that is still asm in src/ are printed (`(draft)` = an `#if 0` draft exists).
`lea` entries are address computations (`add rX, sym, #n`), which the scan cannot follow.
"""
import argparse
import glob
import re
from collections import defaultdict

ap = argparse.ArgumentParser()
ap.add_argument("syms", nargs="*")
ap.add_argument("--all", action="store_true", help="print every symbol's users and offsets")
args = ap.parse_args()

bss = set()
for line in open("config/eur/arm9/symbols.txt", encoding="utf-8"):
    m = re.match(r"(\S+) kind:bss", line)
    if m:
        bss.add(m.group(1))
if args.syms:
    bss &= set(args.syms)

uses = defaultdict(lambda: defaultdict(set))  # sym -> func -> offsets


def scan(func, body):
    pool = {}
    for l in body:
        m = re.match(r"(\.L_\w+): \.word (\w+)", l.strip())
        if m and m.group(2) in bss:
            pool[m.group(1)] = m.group(2)
    if not pool:
        return
    regs = {}
    for l in body:
        s = l.strip()
        if s.endswith(":"):
            regs = {}
            continue
        m = re.match(r"ldr\s+(\w+), (\.L_\w+)$", s)
        if m:
            if m.group(2) in pool:
                regs[m.group(1)] = pool[m.group(2)]
                uses[pool[m.group(2)]][func]
            else:
                regs.pop(m.group(1), None)
            continue
        m = re.match(r"(\w+)\s+(\w+), \[(\w+)(?:, #(-?0x[0-9a-f]+|-?\d+))?\]", s)
        if m and m.group(3) in regs:
            uses[regs[m.group(3)]][func].add(int(m.group(4), 0) if m.group(4) else 0)
            if not m.group(1).startswith("st"):
                regs.pop(m.group(2), None)
            continue
        m = re.match(r"(?:add|sub)\w*\s+(\w+), (\w+), #(0x[0-9a-f]+|\d+)", s)
        if m and m.group(2) in regs:
            uses[regs[m.group(2)]][func].add(("lea", int(m.group(3), 0)))
        m = re.match(r"\w+\s+(\w+),", s)
        if m and not s.startswith(("str", "cmp", "tst", "push", "pop", "b", "stm")):
            regs.pop(m.group(1), None)
        if s.startswith("bl "):
            for r in ("r0", "r1", "r2", "r3", "ip", "lr"):
                regs.pop(r, None)


for path in glob.glob("build/asm/src/**/*.s", recursive=True):
    func, body = None, []
    for l in open(path, encoding="utf-8", errors="replace").read().split("\n"):
        m = re.match(r"\s*(?:arm|thumb)_func_start (\w+)", l)
        if m:
            if func:
                scan(func, body)
            func, body = m.group(1), []
        elif func:
            body.append(l)
    if func:
        scan(func, body)

asm_funcs, drafts = {}, set()
for path in glob.glob("src/**/*.cpp", recursive=True) + glob.glob("src/**/*.c", recursive=True):
    txt = open(path, encoding="utf-8", errors="replace").read()
    for m in re.finditer(r"^asm [^\n(]*?(\w+)\(", txt, re.M):
        asm_funcs[m.group(1)] = path
    for blk in re.findall(r"^#if 0(.*?)^#endif", txt, re.M | re.S):
        for m in re.finditer(r"^\w[\w\s\*]*?\b(\w+)\([^;]*\)\s*\{", blk, re.M):
            drafts.add(m.group(1))


def fmt(offs):
    return ",".join("%#x" % o if not isinstance(o, tuple) else "lea+%#x" % o[1]
                    for o in sorted(offs, key=lambda o: o if not isinstance(o, tuple) else o[1] + 0x100000))


for sym in sorted(uses):
    fu = uses[sym]
    cnt = defaultdict(int)
    for offs in fu.values():
        for o in offs:
            if not isinstance(o, tuple):
                cnt[o] += 1
    rows = []
    for f, offs in sorted(fu.items()):
        plain = {o for o in offs if not isinstance(o, tuple)}
        excl = bool(plain) and all(cnt[o] == 1 for o in plain) and len(plain) == len(offs)
        tag = ("asm" if f in asm_funcs else "C") + ("+draft" if f in drafts else "") + (" excl" if excl else "")
        rows.append((f, tag, offs, excl and f in asm_funcs))
    if args.all or any(r[3] for r in rows):
        print("%s (%d users)" % (sym, len(fu)))
        for f, tag, offs, _ in rows:
            print("    %-40s %-14s %s" % (f, tag, fmt(offs)))
