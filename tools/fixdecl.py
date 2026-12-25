"""Add missing declarations for names referenced by asm blocks.

usage: python tools/fixdecl.py src/file.cpp
For each `bl X` / `b X` / `dcd X` in asm blocks: if X is neither declared before the block
(in the file or included headers) nor defined later as C, add `void X(void);` /
`extern char X[];` right after the first `extern "C" {` line. If X is defined later as C
with a signature, print it so a typed declaration can be added by hand.
"""
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent

def included_text(text: str, seen: set) -> str:
    """Contents of every header included by `text`, following nested includes."""
    out = ""
    for inc in re.findall(r'#include\s+[<"]([^">]+)[">]', text):
        for base in (REPO / "include", REPO / "libs" / "include", REPO / "libs" / "nitro" / "include"):
            p = base / inc
            if p.exists() and p not in seen:
                seen.add(p)
                h = p.read_text(encoding="utf-8", errors="replace")
                out += h + "\n" + included_text(h, seen)
                break
    return out


def declarations(text: str) -> str:
    """`text` without comments and asm block bodies: a name mentioned only there (`// calls X`,
    `bl X` in an earlier asm block) is not declared."""
    text = re.sub(r"//[^\n]*|/\*.*?\*/", "", text, flags=re.S)
    return re.sub(r"^(asm [^\n]*\{)\n.*?^\}", r"\1}", text, flags=re.S | re.M)


path = sys.argv[1]
text = open(path, encoding="utf-8").read()
hdr = declarations(included_text(text, set()))

adds = []
manual = []
for m in re.finditer(r"^asm [^\n]*\{\n(.*?)^\}", text, re.S | re.M):
    before = declarations(text[:m.start()])
    for name in re.findall(r"\b(?:bl|b|dcd)\s+([A-Za-z_]\w*)", m.group(1)):
        if name in adds or name in manual:
            continue
        if re.search(r"\b" + re.escape(name) + r"\b", before + hdr):
            continue
        cdef = re.search(r"^([^\n/]*\b" + re.escape(name) + r"\([^)]*\))\s*\{", text[m.end():], re.M)
        if cdef and not cdef.group(1).startswith("asm"):
            manual.append(name)
            print("needs typed decl:", cdef.group(1) + ";")
            continue
        adds.append(name)

if adds:
    lines = []
    for n in adds:
        lines.append(("extern char %s[];" if n.startswith("data_") else "void %s(void);") % n)
    i = text.index('extern "C" {\n') + len('extern "C" {\n')
    text = text[:i] + "\n".join(lines) + "\n" + text[i:]
    open(path, "w", encoding="utf-8", newline="\n").write(text)
print("added:", adds)
