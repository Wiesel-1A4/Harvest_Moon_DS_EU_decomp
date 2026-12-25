"""Let the linker deduplicate inline functions / vtables / template instances like the original link.

mwcc emits such definitions with ELF binding 13 (an mwcc-specific "weak/multi-def" class). mwld
keeps the binding-13 copy from the object that comes FIRST on the command line and drops the others;
a strong (GLOBAL) definition of the same name elsewhere is a "Multiply-defined" error, and a
`__declspec(weak)` one (binding 14) always loses. The original link therefore kept the first emitted
copy in link order - which is where it sits in the ROM, i.e. in an asm-baseline or delinked object.

This step collects every name some compiled object defines with binding 13, and gives the same
binding to other objects' definitions of those names (patched copies in <outdir>). The objects file
(link order, from dsd) then makes the original copy win, exactly as in the original build.

usage: python tools/weak_fix.py <objects.txt> <out_objects.txt> <outdir>
"""
import shutil
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

MULTIDEF = 13


def defined_symbols(path: Path):
    """[(index, name, binding)] of symbols defined in the object."""
    raw = path.read_bytes()
    with open(path, "rb") as fh:
        elf = ELFFile(fh)
        st = elf.get_section_by_name(".symtab")
        off, ent = st["sh_offset"], st["sh_entsize"]
        out = []
        for i, s in enumerate(st.iter_symbols()):
            if s.name and s["st_shndx"] not in ("SHN_UNDEF", "SHN_ABS") and s["st_info"]["type"] != "STT_SECTION":
                out.append((i, s.name, raw[off + i * ent + 12] >> 4))  # raw binding (pyelftools names 13 LOPROC)
        return out, off, ent


def is_delinked(obj: str) -> bool:
    return "delinks" in Path(obj).parts


def main() -> int:
    objs_in, objs_out, outdir = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
    objects = [l.strip().strip('"') for l in objs_in.read_text().splitlines() if l.strip()]
    info = {o: defined_symbols(Path(o)) for o in objects}
    definers = {}
    for o in objects:
        for _, name, b in info[o][0]:
            if b != 0:
                definers.setdefault(name, []).append((o, b))
    multidef = {name for name, ds in definers.items() if any(b == MULTIDEF for _, b in ds)}
    # A vtable is emitted strong by the file that defines the class's key function, while the
    # original sits in delinked data: same name defined twice, one copy delinked -> also multi-def,
    # and the delinked (original) copy must win.
    originals = set()
    for name, ds in definers.items():
        if len(ds) < 2:
            continue
        delinked = [o for o, b in ds if is_delinked(o)]
        if delinked:
            multidef.add(name)
            originals.add(delinked[0])
        elif name in multidef:
            strong = [o for o, b in ds if b != MULTIDEF]
            if strong:
                originals.add(strong[0])  # asm baseline copy at the original address

    outdir.mkdir(parents=True, exist_ok=True)
    result, patched = [], 0
    for o in objects:
        syms, off, ent = info[o]
        fix = [i for i, name, b in syms if name in multidef and b in (1, 2, 14)]
        if not fix:
            result.append(o)
            continue
        data = bytearray(Path(o).read_bytes())
        for i in fix:
            p = off + i * ent + 12  # st_info
            data[p] = (MULTIDEF << 4) | (data[p] & 0xF)
        dst = outdir / Path(o).name
        if dst.exists() and dst.read_bytes() != data and str(dst) in result:
            sys.exit(f"weak_fix: two objects named {dst.name}")
        dst.write_bytes(data)
        result.append(str(dst))
        patched += 1
    # mwld keeps the first binding-13 definition on the command line: objects holding original
    # copies go first (the LCF places every section explicitly, so order changes nothing else)
    first = [r for r, o in zip(result, objects) if o in originals]
    result = first + [r for r in result if r not in first]
    objs_out.write_text("".join(f'"{o}"\n' for o in result), newline="\n")
    print(f"weak_fix: {len(multidef)} multi-def names, {patched} object(s) patched")
    return 0


if __name__ == "__main__":
    sys.exit(main())
