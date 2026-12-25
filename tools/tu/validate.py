"""Validate a proposed split in a scratch git worktree (never in the main checkout).

python tools/tu/validate.py <worktree> [--delinks docs/tu_split_delinks.txt] [--symbols docs/tu_split_symbols.txt]

Writes <worktree>/config/eur/arm9/delinks.txt = module header + proposed file entries, appends the
proposed extra symbols to the worktree's symbols.txt, then runs `python tools/build.py` there and
reports whether the ROM still matches.
"""
import argparse
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("worktree")
    ap.add_argument("--delinks", default=str(ROOT / "docs" / "tu_split_delinks.txt"))
    ap.add_argument("--symbols", default=str(ROOT / "docs" / "tu_split_symbols.txt"))
    args = ap.parse_args()
    wt = Path(args.worktree).resolve()
    if wt == ROOT:
        sys.exit("refusing to modify the main checkout")
    cfg = wt / "config" / "eur" / "arm9"
    # module header from the main checkout's delinks.txt
    hdr = (ROOT / "config" / "eur" / "arm9" / "delinks.txt").read_text().split("\n\n")[0].rstrip("\n")
    body = Path(args.delinks).read_text()
    (cfg / "delinks.txt").write_text(hdr + "\n\n" + body, newline="\n")
    syms = (ROOT / "config" / "eur" / "arm9" / "symbols.txt").read_text()
    extra = Path(args.symbols).read_text() if Path(args.symbols).exists() else ""
    (cfg / "symbols.txt").write_text(syms.rstrip("\n") + "\n" + extra, newline="\n")
    r = subprocess.run([sys.executable, "configure.py"], cwd=wt, capture_output=True, text=True)
    print(r.stdout[-2000:], r.stderr[-4000:])
    r = subprocess.run([sys.executable, "tools/build.py"], cwd=wt, capture_output=True, text=True)
    out = r.stdout + r.stderr
    print(out[-6000:])
    print("RESULT:", "MATCH" if (r.returncode == 0 and "OK" in out) else f"FAIL (rc={r.returncode})")


if __name__ == "__main__":
    main()
