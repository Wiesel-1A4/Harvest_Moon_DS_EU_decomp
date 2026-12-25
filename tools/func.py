"""Show everything known about one function: symbol, asm, callers/callees, Ghidra pseudo-C.

usage:
  python tools/func.py 0x020af95c            # by address
  python tools/func.py func_020af95c         # by symbol name
  python tools/func.py 0x020af95c --no-c     # skip Ghidra output
  python tools/func.py --list 0x020af000 0x020b0000   # functions in an address range

Sources: config/<ver>/arm9/symbols.txt + relocs.txt, build/asm (dsd dis), build/ghidra_c (Ghidra export).
Regenerate asm with: tools/bin/dsd.exe dis --config-path config/eur/arm9/config.yaml --asm-path build/asm --ual
"""
import argparse
import bisect
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import paths  # noqa: E402
from fmatch import Target  # noqa: E402


def load_asm_index(asm_dir: Path) -> dict:
    """name -> (file, first line, last line) for every function in the dsd disassembly."""
    index = {}
    for f in sorted(asm_dir.rglob("*.s")):
        start = name = None
        with open(f, encoding="utf-8", errors="replace") as fh:
            for i, line in enumerate(fh):
                m = re.match(r"\s*(?:arm|thumb)_func_start (\S+)", line)
                if m:
                    name, start = m.group(1), i
                    continue
                m = re.match(r"\s*(?:arm|thumb)_func_end (\S+)", line)
                if m and name:
                    index[name] = (f, start, i)
                    name = None
    return index


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", nargs="?")
    ap.add_argument("--version", default="eur")
    ap.add_argument("--no-c", action="store_true")
    ap.add_argument("--no-asm", action="store_true")
    ap.add_argument("--list", nargs=2, metavar=("START", "END"))
    a = ap.parse_args()

    tgt = Target(a.version)
    if a.list:
        lo, hi = int(a.list[0], 16), int(a.list[1], 16)
        for addr in sorted(x for x in tgt.funcs if lo <= x < hi):
            name, mode, size = tgt.funcs[addr]
            print(f"0x{addr:08x} {size or 0:#7x} {mode:5} {name}")
        return 0
    if not a.func:
        ap.error("give a function address or name")

    addr = int(a.func, 16) if a.func.lower().startswith("0x") else tgt.resolve(a.func)
    if addr is None or addr not in tgt.funcs:
        starts = sorted(tgt.funcs)
        if addr is not None:
            i = bisect.bisect_right(starts, addr) - 1
            if i >= 0:
                print(f"0x{addr:08x} is not a function start; it is inside {tgt.funcs[starts[i]][0]} (0x{starts[i]:08x})")
                return 1
        sys.exit(f"unknown function {a.func}")
    name, mode, size = tgt.funcs[addr]
    end = addr + (size or 0)

    callers = sorted({f for f, (k, t) in tgt.relocs.items() if t == addr})
    starts = sorted(tgt.funcs)

    def owner(x):
        i = bisect.bisect_right(starts, x) - 1
        return tgt.funcs[starts[i]][0] if i >= 0 else "?"

    callees = sorted({(k, t) for f, (k, t) in tgt.relocs.items() if addr <= f < end})
    print(f"{name}  0x{addr:08x}  {mode}  size {size or 0:#x}")
    print("referenced from: " + (", ".join(sorted({owner(c) for c in callers})) or "(nothing - called via pointer/table?)"))
    print("references: " + ", ".join(f"{tgt.name_of(t)}" + ("()" if "call" in k or "branch" in k else "")
                                     for k, t in callees))

    if not a.no_asm:
        asm_dir = ROOT / "build" / "asm"
        if not asm_dir.exists():
            subprocess.run([str(paths.bin_path("dsd.exe")), "dis", "--config-path",
                            str(ROOT / "config" / a.version / "arm9" / "config.yaml"),
                            "--asm-path", str(asm_dir), "--ual"], capture_output=True)
        idx = load_asm_index(asm_dir)
        if name in idx:
            f, s, e = idx[name]
            lines = f.read_text(encoding="utf-8", errors="replace").splitlines()[s:e + 1]
            print("\n--- asm (dsd)\n" + "\n".join(lines))

    if not a.no_c:
        c = paths.ghidra_c_dir() / f"{addr:08x}.c"
        print("\n--- Ghidra pseudo-C (types are guesses; use only as a hint)")
        print(c.read_text(encoding="utf-8", errors="replace") if c.exists()
              else "(no export; run tools/ghidra/run_export.ps1)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
