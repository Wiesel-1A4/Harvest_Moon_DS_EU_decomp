"""shift_check.py ORIG_DIR NEW_DIR SHIFT_POINT DELTA: check that a build with inserted code is shiftable.

Build a test ROM whose layout moved (e.g. append an `asm` function named gap_0badc0de - names gap_XXXXXXXX
are kept by tools/lcf_keep.py - with DELTA bytes of `nop`s to src/main.cpp, then python tools/build.py; the
matching checks fail, the modules still land in build/eur/build/). Then compare word by word:
  python tools/shift_check.py extract/eur/arm9 build/eur/build 020013a0 40
(SHIFT_POINT = address of the inserted code, DELTA = its size, hex). Every original word that looks like
a main-RAM address >= SHIFT_POINT must have moved by DELTA in the new image; the ones that did not are
listed as UNSHIFTED. Most of those are not pointers (ARM instructions with the EQ condition read as
0x02xxxxxx, packed byte / u16 tables) - check the ones that land on a symbol or sit between other
pointers. Result for this repo: no real pointer is left behind (docs/STATUS.md).
"""
import struct
import sys
from collections import Counter

od, nd, P, D = sys.argv[1], sys.argv[2], int(sys.argv[3], 16), int(sys.argv[4], 16)
BASE = 0x02000000
END = 0x022C2080  # original bss end


def words(b):
    return struct.unpack("<%dI" % (len(b) // 4), b[: len(b) // 4 * 4])


def moved(a):
    return a + D if P <= a <= END else a


def is_branch(w):
    return (w & 0x0E000000) == 0x0A000000 and (w >> 28) != 0xF or (w & 0xFE000000) == 0xFA000000


res = Counter()
bad = []
for name, base, shifted_module in (("arm9.bin", BASE, True), ("itcm.bin", 0x01FF8000, False), ("dtcm.bin", 0x027E0000, False)):
    o = open(f"{od}/{name}", "rb").read()
    n = open(f"{nd}/{name}", "rb").read()
    ow, nw = words(o), words(n)
    for i, w in enumerate(ow):
        a = base + 4 * i
        a2 = moved(a) if shifted_module else a
        j = (a2 - base) // 4
        if j >= len(nw):
            continue
        v = nw[j]
        if BASE <= w <= END and (w >= P):
            if v == w + D:
                res["pointer relocated"] += 1
            elif v == w:
                res["UNSHIFTED pointer-like word"] += 1
                bad.append((name, a, w))
            else:
                res["pointer-like, changed otherwise"] += 1
        elif v == w:
            res["same"] += 1
        elif is_branch(w) and is_branch(v):
            res["branch offset changed"] += 1
        else:
            res["other change"] += 1
            if res["other change"] <= 15:
                print("other change at %08x: %08x -> %08x (%s)" % (a, w, v, name))
for k, v in sorted(res.items()):
    print("%-34s %d" % (k, v))
print()
for name, a, w in bad:
    print("UNSHIFTED  %s  at %08x  value %08x" % (name, a, w))
