"""irolog.py: copy mwccarm 2.0/sp1p5 to build/ra/cc_irolog with the IR optimizer's own debug log on.

usage (repo root): python tools/ra/irolog.py
then:  python tools/ra/probe.py DIR/x.cpp --cc=<abs>/build/ra/cc_irolog   -> writes DIR/x.log

The log dumps the whole front-end IR (flowgraph blocks, numbered expression nodes, `@N` compiler
temporaries) before and after every IRO pass (IRO_BuildflowGraph, DoCommonLoopTransformations /
IRO_MoveInvariantExpressions, IRO_CommonSubs, IRO_SplitLifetimes, ...): the way to see which pass
creates which @temp (regalloc.md [RA] "Order of the front end's @ temps"). About 1 MB per small
function - use cut-down test files. Object code is unchanged. Readers: tools/ra/irotemps.py.

Patches (only the copy in build/ra/cc_irolog):
  0x4f4cd8  `mov byte [0x64641c], 0` -> 1: IRO log on (FUN_005603e0 opens <source stem>.log, "wt")
  0x56033b / 0x56029b  jne -> jmp: FUN_00560330 / FUN_00560290 always take the "Dumping function %s
  after|before %s" branch (FUN_0054b080 dumps the IR); normally a pragma field selects it.
"""
import os
import shutil
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import paths  # noqa: E402


def main():
    src = str(paths.mwcc_dir("2.0/sp1p5"))
    d = os.path.join(ROOT, "build", "ra", "cc_irolog")
    os.makedirs(d, exist_ok=True)
    for f in os.listdir(src):
        p = os.path.join(src, f)
        if os.path.isfile(p):
            shutil.copy2(p, os.path.join(d, f))
    exe = os.path.join(d, "mwccarm.exe")
    data = bytearray(open(exe, "rb").read())
    for va, old, new in ((0x4f4cd8, 0x00, 0x01), (0x56033b, 0x75, 0xEB), (0x56029b, 0x75, 0xEB)):
        o = va - 0x401000 + 0x400
        if data[o] != old:
            sys.exit("unexpected byte at %#x: %02x" % (va, data[o]))
        data[o] = new
    open(exe, "wb").write(bytes(data))
    print(d)


if __name__ == "__main__":
    main()
