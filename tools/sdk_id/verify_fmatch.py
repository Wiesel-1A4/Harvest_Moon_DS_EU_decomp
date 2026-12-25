"""Cross-check identified library functions with tools/fmatch.py by compiling the reference C source.

Copies a reference source file to build/sdk_id/fmatch/, inserts `// 0xADDRESS` annotations (from
docs/sdk_matches.tsv) above the definitions of identified functions, and runs fmatch.py on it with the
reference repo's include paths and flags.

usage:
  python tools/sdk_id/verify_fmatch.py pd lib/NitroSDK/src/OS_system.c [--cc 2.0/base] [--versions] [-v]
  python tools/sdk_id/verify_fmatch.py ntr libraries/spi/src/pm.c --cc 2.0/base
  python tools/sdk_id/verify_fmatch.py nns libraries/snd/src/sndarc_stream.c --cc 1.2/sp3
"""
import argparse
import csv
import os
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import BUILD, ROOT  # noqa: E402
import build_refs as br  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("repo", choices=["pd", "ntr", "nns"])
    ap.add_argument("src", help="source path relative to the repo's build directory")
    ap.add_argument("--cc", default="2.0/base")
    ap.add_argument("--versions", action="store_true")
    ap.add_argument("-v", action="store_true")
    a = ap.parse_args()

    if a.repo == "pd":
        cwd, flags = br.PD, br.PD_CFLAGS + br.PD_INC
    elif a.repo == "ntr":
        cwd, flags = br.NTR, br.ref_sets()["ntr_sdk"][3]
    else:
        cwd, flags = br.NNS, br.ref_sets()["ntr_nns"][3]
    # fmatch splits --flags on whitespace: make every path relative to cwd (they contain no spaces then)
    rel = []
    for f in flags:
        if os.path.isabs(f):
            f = os.path.relpath(f, cwd).replace("\\", "/")
        rel.append(f)
    if any(" " in x for x in rel):
        sys.exit("flag/path with spaces; cannot pass through fmatch --flags")

    src = cwd / a.src
    names = {}
    with open(ROOT / "docs" / "sdk_matches.tsv", newline="") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            names.setdefault(r["name"], r["address"])
    out_dir = BUILD / "fmatch"
    out_dir.mkdir(parents=True, exist_ok=True)
    lines = src.read_text(encoding="utf-8", errors="replace").splitlines()
    res, n = [], 0
    for line in lines:
        m = re.match(r"^(?!\s|#|//|extern\b|typedef\b|static\s+inline\b)[^;=]*?\b([A-Za-z_]\w*)\s*\(", line)
        if m and not line.rstrip().endswith(";") and m.group(1) in names:
            res.append(f"// {names[m.group(1)]}")
            n += 1
        res.append(line)
    # keep relative #include "x.h" working: add the original directory to the include path
    rel += ["-i", os.path.relpath(src.parent, cwd).replace("\\", "/")]
    dst = out_dir / src.name
    dst.write_text("\n".join(res) + "\n", encoding="utf-8")
    print(f"{n} annotated functions -> {dst}")
    cmd = [sys.executable, str(ROOT / "tools" / "fmatch.py"), str(dst), "--cc", a.cc, "--flags", " ".join(rel)]
    if a.versions:
        cmd.append("--versions")
    if a.v:
        cmd.append("-v")
    return subprocess.run(cmd, cwd=cwd).returncode


if __name__ == "__main__":
    sys.exit(main())
