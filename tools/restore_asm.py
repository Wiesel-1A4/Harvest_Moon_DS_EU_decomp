"""Put the asm baseline of one function back (when you give up on its C/C++ version).

usage: python tools/restore_asm.py FILE 0xADDR

The definition below the `// 0xADDR` comment is replaced by the asm2c block for that function,
defined under the function's linker name from symbols.txt (so C++ methods keep their mangled name)
and wrapped in `extern "C" { }` unless it already sits inside such a block. Missing declarations
needed by the asm are then added with tools/fixdecl.py.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from asm2c import Converter  # noqa: E402
from fmatch import Target  # noqa: E402


def definition_span(s: str, start: int) -> int:
    """Index just after the body of the first definition after `start` (brace matching)."""
    i = s.index("{", start)
    depth = 0
    while i < len(s):
        c = s[i]
        if s.startswith("//", i):
            i = s.index("\n", i)
            continue
        if s.startswith("/*", i):
            i = s.index("*/", i) + 2
            continue
        if c in "\"'":
            j = i + 1
            while s[j] != c:
                j += 2 if s[j] == "\\" else 1
            i = j + 1
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    raise SystemExit("unbalanced braces")


def inside_extern_c(s: str, pos: int) -> bool:
    opens = len(re.findall(r'extern\s+"C"\s*\{', s[:pos]))
    closes = len(re.findall(r'\}\s*//\s*extern "C"', s[:pos]))
    return opens > closes


def main() -> int:
    path, addr = Path(sys.argv[1]), int(sys.argv[2], 16)
    tgt = Target("eur")
    name, mode, size = tgt.funcs[addr]
    block = Converter(tgt).convert(addr, addr + size, path.suffix != ".c")
    m = re.search(rf"// 0x{addr:08x}\n(asm void \w+\(void\) \{{\n.*?\n\}})\n", block, re.S)
    asm = m.group(1)
    s = path.read_text(encoding="utf-8")
    # keep a typed prototype if the file declares this linker name (C linkage), otherwise the asm
    # definition `void f(void)` would clash with it ("illegal function overloading")
    headers = ""
    for inc in re.findall(r'#include\s+"([^"]+)"', s):
        h = ROOT / "include" / inc
        if h.exists():
            headers += h.read_text(encoding="utf-8", errors="replace") + "\n"
    decl = re.search(rf"^\s*(?:extern\s+\"C\"\s+)?([^\n;/(]*?\b{re.escape(name)}\s*\([^)]*\))\s*;", s + "\n" + headers,
                     re.M)
    if decl and not decl.group(1).strip().startswith("asm"):
        asm = re.sub(rf"asm void {re.escape(name)}\(void\)", "asm " + decl.group(1).strip(), asm, count=1)
    key = f"// 0x{addr:08x}"
    a = s.index(key)
    body_start = a + len(key)
    end = definition_span(s, body_start)
    if path.suffix != ".c" and not inside_extern_c(s, a):
        new = f'{key}\nextern "C" {{\n{asm}\n}}  // extern "C"'
    else:
        new = f"{key}\n{asm}"
    s = s[:a] + new + s[end:]
    path.write_text(s, encoding="utf-8", newline="\n")
    print(f"restored {name} as asm")
    # inline asm rejects undeclared names: add what the block needs
    subprocess.run([sys.executable, str(ROOT / "tools" / "fixdecl.py"), str(path)], check=False)
    return 0


if __name__ == "__main__":
    sys.exit(main())
