"""Try several versions of a code region and keep the one that matches best.

Mark the region in the source with two comment lines:

    // VAR
    ...current code...
    // VAR-END

and write the candidates to a text file, separated by lines containing only `----`. Each candidate
replaces the region, the function is scored with tools/fmatch.py, and the best one (or --keep N) is
left in the file (the marker lines stay; remove them when done).

usage: python tools/variants.py src/file.cpp 0xADDRESS candidates.txt [--marker VAR] [--keep N]
"""
import argparse
import srcmeta
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", type=Path)
    ap.add_argument("addr")
    ap.add_argument("candidates", type=Path)
    ap.add_argument("--marker", default="VAR")
    ap.add_argument("--keep", type=int)
    a = ap.parse_args()

    text = a.src.read_text(encoding="utf-8")
    begin = re.search(rf"^[ \t]*//[ \t]*{re.escape(a.marker)}[ \t]*\n", text, re.M)
    end = re.search(rf"^[ \t]*//[ \t]*{re.escape(a.marker)}-END[ \t]*$", text, re.M)
    if not begin or not end or end.start() < begin.end():
        sys.exit(f"no `// {a.marker}` ... `// {a.marker}-END` region in {a.src}")
    if len(re.findall(rf"^[ \t]*//[ \t]*{re.escape(a.marker)}[ \t]*$", text, re.M)) > 1:
        sys.exit(f"more than one `// {a.marker}` region in {a.src}; remove the stale one first")
    if srcmeta.ADDR_COMMENT.search(text[begin.end():end.start()]) or \
            re.search(r"^\s*//\s*(?:0x)?[0-9a-fA-F]{8}\b", text[begin.end():end.start()], re.M):
        sys.exit("the region contains a `// 0xADDRESS` line: put `// VAR` ... `// VAR-END` inside one "
                 "function body (a region spanning functions can delete one of them)")
    head, tail = text[:begin.end()], text[end.start():]
    cands = [c.strip("\n") + "\n" for c in re.split(r"^----[ \t]*$", a.candidates.read_text(encoding="utf-8"),
                                                     flags=re.M)]
    scores = []
    for i, c in enumerate(cands):
        a.src.write_text(head + c + tail, encoding="utf-8", newline="\n")
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "fmatch.py"), str(a.src), a.addr],
                           capture_output=True, text=True, cwd=ROOT)
        m = re.search(r"^(MATCH|DIFF)\s+([\d.]+)%", r.stdout, re.M)
        score = float(m.group(2)) if m else -1.0
        scores.append(score)
        print(f"variant {i}: {score:5.1f}%" + ("" if m else "  (compile error)"))
        if not m:
            print("   " + (r.stdout + r.stderr).strip().splitlines()[-1][:200] if (r.stdout + r.stderr).strip() else "")
    best = a.keep if a.keep is not None else max(range(len(scores)), key=lambda k: scores[k])
    a.src.write_text(head + cands[best] + tail, encoding="utf-8", newline="\n")
    print(f"kept variant {best}")
    return 0 if scores[best] == 100.0 else 1


if __name__ == "__main__":
    sys.exit(main())
