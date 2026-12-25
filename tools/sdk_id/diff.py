"""Side-by-side disassembly of a reference function vs an HMDS function.

usage: python tools/sdk_id/diff.py <refset> <function name> <hmds address> [--obj STEM]
e.g.   python tools/sdk_id/diff.py pd_sdk.20base GX_DispOff 0x02136098
"""
import argparse
import sys
from pathlib import Path

from capstone import CS_ARCH_ARM, CS_MODE_ARM, CS_MODE_THUMB, Cs

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import BUILD, Hmds, RefObj  # noqa: E402


def lines(sig, base, other_calls=None):
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB if sig.thumb else CS_MODE_ARM)
    out = []
    off = 0
    while off < sig.size:
        w = sig.data[off:off + 4]
        if off in sig.loads:
            out.append((off, f".word -> {sig.loads[off] if isinstance(sig.loads[off], str) else hex(sig.loads[off])}"))
            off += 4
            continue
        ins = list(md.disasm(sig.data[off:off + 4], base + off, 1))
        if not ins:
            out.append((off, f".word {int.from_bytes(w, 'little'):#010x}"))
            off += 4
            continue
        i = ins[0]
        txt = f"{i.mnemonic} {i.op_str}"
        if off in sig.calls:
            t = sig.calls[off]
            txt = f"{i.mnemonic} {t if isinstance(t, str) else hex(t)}"
        elif i.mnemonic.startswith("b") and i.op_str.startswith("#"):
            txt = f"{i.mnemonic} +{int(i.op_str[1:], 16) - base:#x}"
        out.append((off, txt))
        off += i.size
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("refset")
    ap.add_argument("name")
    ap.add_argument("addr")
    ap.add_argument("--obj")
    a = ap.parse_args()
    h = Hmds()
    addr = int(a.addr, 16)
    ref = None
    for o in sorted((BUILD / "refs" / a.refset).glob("*.o")):
        if a.obj and o.stem != a.obj:
            continue
        for s in RefObj(o).sigs:
            if s.name == a.name:
                ref = s
                break
        if ref:
            break
    if ref is None:
        sys.exit("reference function not found")
    hs = h.sig(addr)
    L = dict(lines(ref, 0))
    R = dict(lines(hs, addr))
    hl = {o: t.replace(hex(addr + 0), "+0x0") for o, t in R.items()}
    print(f"{'ref ' + ref.name + ' (' + hex(ref.size) + ')':52} hmds {hs.name} ({hs.size:#x})")
    for off in sorted(set(L) | set(hl)):
        l, r = L.get(off, ""), hl.get(off, "")
        mark = " " if l == r or (off in ref.calls and off in hs.calls) or (off in ref.loads and off in hs.loads) else "!"
        print(f"{off:5x}{mark} {l:46} {r}")


if __name__ == "__main__":
    main()
