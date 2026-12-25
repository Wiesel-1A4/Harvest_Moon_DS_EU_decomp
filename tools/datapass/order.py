"""order.py FILE: reorder a block of data definitions so mwcc emits them at their original addresses.

The block is the lines between `// order-begin` and `// order-end` markers (one definition per line,
other lines - pragmas, comments - are kept at the top of the block). Each definition's target address comes from its
name: s_unkXXXXXXXX / data_XXXXXXXX (or symbols.txt). mwcc emits same-kind objects in an order that is
a fixed permutation of their definition positions; the script measures it and applies the inverse.
The markers are removed afterwards."""
import re, sys
from pathlib import Path
sys.path.insert(0, "tools")
import srcmeta
from fmatch import DEFAULT_CC, DEFAULT_FLAGS, compile_src, Target
from elftools.elf.elffile import ELFFile

path = Path(sys.argv[1])
t = Target("eur")
src = path.read_text()
m = re.search(r"^// order-begin\n(.*?)^// order-end\n", src, re.S | re.M)
lines = m.group(1).splitlines()
def name_of(l):
    """the declared name: s_unkXXXXXXXX / data_XXXXXXXX, or any symbols.txt name [DP2]"""
    m = re.search(r"\b((?:s_unk|data_)[0-9a-fA-F]{8})\b", l)
    if m:
        return m.group(1)
    ids = [x for x in re.findall(r"\b[A-Za-z_]\w*\b", l.split("=")[0]) if x in t.syms]
    return ids[-1] if ids else None
defs = [l for l in lines if not l.startswith(("#", "/*", " *")) and name_of(l)]
other = [l for l in lines if l not in defs]
def addr(n):
    a = t.resolve(n)
    return a if a is not None else int(n[-8:], 16)

def compiled_order(order):
    body = "\n".join(other + order) + "\n"
    path.write_text(src[:m.start()] + "// order-begin\n" + body + "// order-end\n" + src[m.end():], newline="\n") if False else \
        open(path, "w", newline="\n").write(src[:m.start()] + body + src[m.end():])
    cc, extra = srcmeta.compiler_override(path)
    obj = compile_src(path, cc or DEFAULT_CC, DEFAULT_FLAGS, extra)
    elf = ELFFile(open(obj, "rb"))
    secs = list(elf.iter_sections())
    pos = {}
    for s in elf.get_section_by_name(".symtab").iter_symbols():
        if s.name in [name_of(l) for l in order] and isinstance(s["st_shndx"], int):
            pos[s.name] = (s["st_shndx"], s["st_value"])
    return sorted(pos, key=lambda n: pos[n])

names = [name_of(l) for l in defs]
out = compiled_order(defs)
if len(out) != len(names):
    print("not all symbols found:", out); sys.exit(1)
# out[k] = names[sigma[k]]
sigma = [names.index(n) for n in out]
want = sorted(names, key=addr)  # desired output order
new = [None] * len(defs)
for k, n in enumerate(want):
    new[sigma[k]] = defs[names.index(n)]
final = compiled_order(new)
print("compiled order:", final)
print("OK" if final == want else "permutation model failed (order depends on more than position)")
