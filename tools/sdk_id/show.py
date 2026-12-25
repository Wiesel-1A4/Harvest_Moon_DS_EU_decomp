"""Print the dsd disassembly (build/asm/*.s) of HMDS functions by address.

usage: python tools/sdk_id/show.py 0x021311C8 [0x... ...] [--callers]
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import ROOT, Hmds  # noqa: E402


def load_asm(names):
    """address -> lines of the function (from its label up to arm/thumb_func_end)."""
    funcs = {}
    for p in sorted((ROOT / "build" / "asm").glob("*.s")):
        cur = None
        for line in p.read_text().splitlines():
            m = re.match(r"(\w+): ; 0x([0-9a-fA-F]+)", line)
            if m and m.group(1) in names:
                cur = int(m.group(2), 16)
                funcs[cur] = []
            if cur is not None:
                funcs[cur].append(line)
                if "func_end" in line:
                    cur = None
    return funcs


def main():
    h = Hmds()
    funcs = load_asm({v[0] for v in h.funcs.values()})
    for a in [int(x, 16) for x in sys.argv[1:] if x.startswith("0x")]:
        print("\n".join(funcs.get(a, [f"; no asm for {a:#x}"])))
        if "--callers" in sys.argv:
            cs = sorted(h.callers.get(a, []))
            desc = []
            for c in cs[:20]:
                f = h.func_containing(c)
                desc.append(f"{c:#x}({f:#x})" if f is not None else f"{c:#x}")
            print(f"; callers: {' '.join(desc)}")
        print()


if __name__ == "__main__":
    main()
