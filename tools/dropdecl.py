"""Remove asm-baseline declarations of names that now have a real (typed) declaration/definition.

The asm baseline declares every referenced symbol as `void NAME(void);` / `extern char NAME[];`.
Once NAME gets a typed prototype (in the file or an included header) those lines cause
"illegal function overloading". This drops them; asm blocks keep compiling because the typed
declaration is visible.

usage: python tools/dropdecl.py FILE NAME [NAME ...]
"""
import re
import sys
from pathlib import Path


def main() -> int:
    path, names = Path(sys.argv[1]), sys.argv[2:]
    text = path.read_text(encoding="utf-8")
    out, dropped = [], []
    for line in text.splitlines(keepends=True):
        m = re.match(r"^\s*(?:void (\w+)\(void\);|extern char (\w+)\[\];)\s*$", line)
        if m and (m.group(1) or m.group(2)) in names:
            dropped.append(m.group(1) or m.group(2))
            continue
        out.append(line)
    path.write_text("".join(out), encoding="utf-8", newline="\n")
    print("dropped:", ", ".join(dropped) if dropped else "nothing")
    return 0


if __name__ == "__main__":
    sys.exit(main())
