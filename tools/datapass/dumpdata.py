"""dumpdata.py FILE: compile and print each data section's words with symbol names."""
import sys
from pathlib import Path
sys.path.insert(0, "tools")
import srcmeta
from fmatch import DEFAULT_CC, DEFAULT_FLAGS, compile_src
from elftools.elf.elffile import ELFFile
src = Path(sys.argv[1])
cc, extra = srcmeta.compiler_override(src)
obj = compile_src(src, cc or DEFAULT_CC, DEFAULT_FLAGS, extra)
elf = ELFFile(open(obj, "rb"))
secs = list(elf.iter_sections())
syms = list(elf.get_section_by_name(".symtab").iter_symbols())
for i, s in enumerate(secs):
    if s.name in (".data", ".rodata", ".bss", ".sdata") and s["sh_size"]:
        print(f"sec{i} {s.name} size {s['sh_size']:#x}")
        names = {}
        for x in syms:
            if x["st_shndx"] == i and x.name and not x.name.startswith("$"):
                names.setdefault(x["st_value"], []).append(x.name)
        d = s.data() if s.name != ".bss" else b"\0" * s["sh_size"]
        for o in range(0, len(d), 4):
            w = int.from_bytes(d[o:o + 4], "little")
            print(f"  +{o:03x} {w:08x} {' '.join(names.get(o, []) + names.get(o+1, []) + names.get(o+2, []) + names.get(o+3, []))}")
