"""Find reference functions whose bytes occur at an address that is NOT a dsd function start
(i.e. dsd merged two functions, or split one).

usage: python tools/sdk_id/embedded.py [LO HI] [--sets ...] [--min-size 0x8]
"""
import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import BUILD, FuncSig, Hmds, RefObj, compare_sigs, hexaddr  # noqa: E402


def sig_at(h, addr, size):
    s = FuncSig(f"@{addr:08x}", "hmds", addr, False, h.read(addr, size))
    for off in range(0, size, 4):
        r = h.relocs.get(addr + off)
        if r:
            (s.calls if ("call" in r[0] or "branch" in r[0]) else s.loads)[off] = r[1]
        else:
            w = int.from_bytes(s.data[off:off + 4], "little")
            if ((w >> 25) & 7) == 5 and (w >> 28) != 0xF:
                imm = w & 0xFFFFFF
                imm -= (1 << 24) if imm & 0x800000 else 0
                to = addr + off + 8 + imm * 4
                if not addr <= to < addr + size:
                    s.calls[off] = to
    return s


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("lo", nargs="?", default="0x021311E8")
    ap.add_argument("hi", nargs="?", default="0x021478F4")
    ap.add_argument("--sets", nargs="*", default=["pd_sdk.20base", "pd_asm", "pd_msl", "pd_nns", "ntr_sdk.20base",
                                                   "ntr_nns"])
    ap.add_argument("--min-size", type=lambda x: int(x, 0), default=0x10)
    a = ap.parse_args()
    h = Hmds()
    lo, hi = int(a.lo, 16), int(a.hi, 16)
    refs = []
    for st in a.sets:
        for o in sorted((BUILD / "refs" / st).glob("*.o")):
            refs += [s for s in RefObj(o, f"{st}/{o.stem}").sigs if s.size >= a.min_size and not s.thumb]
    by_first = {}
    for r in refs:
        by_first.setdefault(r.data[:4], []).append(r)
    starts = set(h.funcs)
    seen = set()
    for addr in range(lo, hi, 4):
        if addr in starts:
            continue
        w = h.read(addr, 4)
        for r in by_first.get(w, []):
            if addr + r.size > hi:
                continue
            s = sig_at(h, addr, r.size)
            if compare_sigs(r, s)[2] and (addr, r.name) not in seen:
                seen.add((addr, r.name))
                f = h.func_containing(addr)
                where = f"inside {h.funcs[f][0]}+{addr - f:#x} (dsd size {h.funcs[f][2]:#x})" if f else "outside any function"
                print(f"{hexaddr(addr)} {r.size:5x} {r.name:32} {r.origin:40} {where}")


if __name__ == "__main__":
    main()
