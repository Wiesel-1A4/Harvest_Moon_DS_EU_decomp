"""Compare a source file's data (.rodata/.data/.bss/.init/.ctor) with the original ROM.

A file's data ranges come from its entry in config/<ver>/arm9/delinks.txt, or - before its data
pass - from the reference layout docs/tu_split_delinks.txt. The compiled object's sections of each
kind are laid out like the linker does (object order, every section 4-aligned: dsd's LCF uses
ALIGNALL(4)), pointers are resolved (symbols.txt names, or this object's own symbols at their laid-out
address) and compared with the original words.

usage:
  python tools/dmatch.py src/file.cpp          # report per section
  python tools/dmatch.py src/file.cpp -v       # list every object/symbol placement
Exit code 0 only if every data section matches (bss: size and symbol placement).

Data pass workflow: define the file's data in C/C++, check with dmatch until every section matches,
then copy the data ranges from docs/tu_split_delinks.txt into the file's delinks.txt entry and run
python tools/build.py (the ROM must still match).
"""
import argparse
import re
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

sys.path.insert(0, str(Path(__file__).resolve().parent))
import srcmeta  # noqa: E402
from fmatch import DEFAULT_CC, DEFAULT_FLAGS, R_ARM_ABS32, Target, compile_src  # noqa: E402
from paths import REPO  # noqa: E402

DATA_KINDS = (".rodata", ".data", ".bss", ".init", ".ctor")
ENTRY = re.compile(r"^(\S+):\n((?:[ \t]+[^\n]*\n?)*)", re.M)
SECTION = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)", re.M)


def file_ranges(path: str, version: str) -> dict:
    """{kind: (start, end)} for the file: delinks.txt entry if it has data, else the reference layout."""
    for source in (REPO / "config" / version / "arm9" / "delinks.txt", REPO / "docs" / "tu_split_delinks.txt"):
        for m in ENTRY.finditer(source.read_text()):
            if m.group(1) == path:
                secs = {k: (int(s, 16), int(e, 16)) for k, s, e in SECTION.findall(m.group(2))}
                if any(k in DATA_KINDS for k in secs):
                    return secs
    return {}


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", type=Path)
    ap.add_argument("--version", default="eur")
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("--as", dest="as_path", default=None,
                    help="treat SRC (a private copy, e.g. build/scratch/x/file.cpp) as this repo path (src/file.cpp)")
    a = ap.parse_args()

    rel_path = a.as_path or a.src.resolve().relative_to(REPO.resolve()).as_posix()
    ranges = file_ranges(rel_path, a.version)
    tgt = Target(a.version)
    cc, extra = srcmeta.compiler_override(a.src)
    obj = compile_src(a.src, cc or DEFAULT_CC, DEFAULT_FLAGS, extra)
    elf = ELFFile(open(obj, "rb"))
    secs = list(elf.iter_sections())
    symtab = elf.get_section_by_name(".symtab")
    syms = [s for s in symtab.iter_symbols()]

    # lay out every data kind
    placed = {}  # section index -> address
    sizes = {}
    for kind in DATA_KINDS:
        idx = [i for i, s in enumerate(secs) if s.name == kind and s["sh_size"]]
        if not idx:
            continue
        base = ranges.get(kind, (None, None))[0]
        off = 0
        for i in idx:
            align = max(4, secs[i]["sh_addralign"] or 1)
            off = (off + align - 1) // align * align
            placed[i] = (base + off) if base is not None else None
            off += secs[i]["sh_size"]
        sizes[kind] = off

    def sym_addr(s):
        sh = s["st_shndx"]
        if isinstance(sh, int) and sh in placed and placed[sh] is not None:
            return placed[sh] + s["st_value"]
        if isinstance(sh, int) and secs[sh].name.startswith(".text"):
            return tgt.resolve(s.name)
        return tgt.resolve(s.name)

    relocs = {}  # (section index, offset) -> (symbol, addend)
    for rs in elf.iter_sections():
        if isinstance(rs, RelocationSection) and rs["sh_info"] in placed:
            data = secs[rs["sh_info"]].data()
            for r in rs.iter_relocations():
                if r["r_info_type"] != R_ARM_ABS32:
                    continue
                add = r["r_addend"] if rs.is_RELA() else int.from_bytes(data[r["r_offset"]:r["r_offset"] + 4], "little")
                relocs[(rs["sh_info"], r["r_offset"])] = (syms[r["r_info_sym"]], add)

    all_ok = True
    for kind in sorted(set(ranges) | set(sizes), key=lambda k: DATA_KINDS.index(k) if k in DATA_KINDS else 99):
        if kind not in DATA_KINDS:
            continue
        start, end = ranges.get(kind, (None, None))
        csize = sizes.get(kind, 0)
        if start is None:
            print(f"{kind}: object has {csize:#x} bytes but the file owns no {kind} range")
            all_ok = False
            continue
        want = end - start
        problems = []
        if not (want - 3 <= csize <= want):  # trailing padding to the next 4-aligned section
            problems.append(f"size {csize:#x}, original range {want:#x}")
        if kind != ".bss":
            for i, s in enumerate(secs):
                if i not in placed or s.name != kind:
                    continue
                data = s.data()
                addr = placed[i]
                for o in range(0, len(data)):
                    if (i, o - o % 4) in relocs and o % 4:
                        continue
                    if (i, o) in relocs:
                        sym, add = relocs[(i, o)]
                        got = sym_addr(sym)
                        orig = int.from_bytes(tgt.read(addr + o, 4), "little")
                        if got is None:
                            problems.append(f"0x{addr + o:08x}: pointer to unknown symbol '{sym.name}'")
                        elif got + add != orig:
                            problems.append(f"0x{addr + o:08x}: pointer {sym.name}+{add:#x} = 0x{got + add:08x}, "
                                            f"original 0x{orig:08x} ({tgt.name_of(orig)})")
                        continue
                    if addr + o >= end:
                        break
                    if tgt.read(addr + o, 1)[0] != data[o]:
                        owner = next((x.name for x in syms if x["st_shndx"] == i and
                                      x["st_value"] <= o < x["st_value"] + max(x["st_size"], 1)), "?")
                        problems.append(f"0x{addr + o:08x}: byte {data[o]:02x}, original "
                                        f"{tgt.read(addr + o, 1)[0]:02x} (in {owner} +{o:#x})")
                        break
        # symbol placement vs original symbol names
        for s in syms:
            sh = s["st_shndx"]
            if isinstance(sh, int) and sh in placed and secs[sh].name == kind and s.name and \
                    not s.name.startswith((".", "$", "@")) and s["st_info"]["bind"] != "STB_LOCAL":
                want_addr = tgt.resolve(s.name)
                # weak (binding 13) vtables have one copy per TU that uses them (mwld keeps them
                # all); symbols.txt names only one of the copies [TH]
                weak = s["st_info"]["bind"] not in ("STB_GLOBAL", "STB_LOCAL")
                if want_addr is not None and want_addr != placed[sh] + s["st_value"] and \
                        not (weak and s.name.startswith("_ZTV")):
                    problems.append(f"symbol {s.name} lands at 0x{placed[sh] + s['st_value']:08x}, "
                                    f"original 0x{want_addr:08x}")
        ok = not problems
        all_ok &= ok
        print(f"{'MATCH' if ok else 'DIFF '} {kind:8} 0x{start:08x}-0x{end:08x} ({csize:#x} bytes compiled)")
        for p in problems[:15]:
            print("   ", p)
        if a.verbose:
            for i, s in enumerate(secs):
                if i in placed and s.name == kind:
                    names = [x.name for x in syms if x["st_shndx"] == i and x.name and not x.name.startswith("$")]
                    print(f"      0x{placed[i]:08x} {s['sh_size']:#6x} sec{i} {', '.join(names[:6])}")
    if not ranges:
        print("no data ranges known for this file")
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
