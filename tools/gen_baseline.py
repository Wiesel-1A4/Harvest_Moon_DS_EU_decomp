"""Create asm-baseline sources for file entries in delinks.txt and mark them complete.

For every file entry whose source does not exist yet, whose only section is .text and whose
range contains no Thumb functions, write the asm baseline (tools/asm2c.py) to the source path and
add `complete` to the entry. Data sections stay in dsd's delinked gap objects until a data pass.

usage: python tools/gen_baseline.py [--version eur] [--dry] [paths...]   (default: all entries)
"""
import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from asm2c import Converter  # noqa: E402
from fmatch import Target  # noqa: E402
from paths import REPO  # noqa: E402

ENTRY = re.compile(r"^(\S[^\n]*):\n((?:[ \t]+[^\n]*\n?)*)", re.M)
SECTION = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)", re.M)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="*")
    ap.add_argument("--version", default="eur")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--text-only", action="store_true",
                    help="also baseline files that own data; keep only their .text range in delinks.txt")
    a = ap.parse_args()

    delinks = REPO / "config" / a.version / "arm9" / "delinks.txt"
    text = delinks.read_text()
    tgt = Target(a.version)
    made, skipped = 0, []

    def visit(m: re.Match) -> str:
        nonlocal made
        path, body = m.group(1), m.group(2)
        if a.paths and path not in a.paths:
            return m.group(0)
        secs = SECTION.findall(body)
        if "complete" in body or (REPO / path).exists():
            return m.group(0)
        text_secs = [s for s in secs if s[0] == ".text"]
        if not text_secs:
            return m.group(0)  # data-only file: stays delinked
        if len(secs) > 1 and not a.text_only:
            skipped.append(f"{path}: has data sections (see --text-only)")
            return m.group(0)
        start, end = int(text_secs[0][1], 16), int(text_secs[0][2], 16)
        if any(start <= x < end and v[1] == "thumb" for x, v in tgt.funcs.items()):
            skipped.append(f"{path}: contains Thumb code")
            return m.group(0)
        if not a.dry:
            out = REPO / path
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_text(Converter(tgt).convert(start, end, out.suffix != ".c"), encoding="utf-8",
                           newline="\n")
        made += 1
        if a.text_only:
            # data ranges stay in dsd's gap objects until the file's data pass
            # (full layout: docs/tu_split_delinks.txt)
            body = "".join(line + "\n" for line in body.splitlines()
                           if not SECTION.match(line) or line.split()[0] == ".text")
        return f"{path}:\n    complete\n{body}"

    new = ENTRY.sub(visit, text)
    if not a.dry:
        delinks.write_text(new, newline="\n")
    print(f"generated {made} baseline files" + (" (dry run)" if a.dry else ""))
    for s in skipped:
        print("skipped", s)
    return 0


if __name__ == "__main__":
    sys.exit(main())
