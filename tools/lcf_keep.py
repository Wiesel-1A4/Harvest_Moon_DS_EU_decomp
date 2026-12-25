"""Add a FORCE_ACTIVE block to dsd's linker script: every symbol of the original program is kept.

The link runs with dead-stripping (like the original build) so code the original link discarded
(unused C2/D2 constructor/destructor variants, unreferenced weak copies of inline functions) is
dropped again, while every function/data symbol that exists in the original - including asm
baseline functions only reached through raw words - is forced to stay.

usage: python tools/lcf_keep.py <in.lcf> <out.lcf> [--version eur]
"""
import argparse
import re
import sys
from pathlib import Path

from abs_symbols import ABS_SYMBOLS
from paths import REPO

IDENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
ASM_DEF = re.compile(r'^\s*(?:extern\s+"C"\s+)?asm\s+[^(]*\b(gap_[0-9a-f]{8})\s*\(', re.M)


def keep_symbols(version: str) -> list[str]:
    names = []
    for f in sorted((REPO / "config" / version).rglob("symbols.txt")):
        for line in f.read_text().splitlines():
            line = line.split("//")[0].strip()
            if not line:
                continue
            name = line.split()[0]
            m = re.search(r"kind:(\w+)", line)
            if m and m.group(1) in ("function", "data", "bss") and IDENT.match(name) and "local" not in line.split():
                names.append(name)
    for d in ("src", "libs"):
        for f in (REPO / d).rglob("*.c*") if (REPO / d).exists() else []:
            names += ASM_DEF.findall(f.read_text(encoding="utf-8", errors="replace"))
    return sorted(set(names))


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("lcf_in", type=Path)
    ap.add_argument("lcf_out", type=Path)
    ap.add_argument("--version", default="eur")
    a = ap.parse_args()
    text = a.lcf_in.read_text()
    # absolute symbols of the original SDK linker script (see tools/abs_symbols.py)
    # Arena starts follow the end of the static data (as in the NitroSDK's own lcf), so a build whose
    # code/data grew or shrank keeps its heaps behind .bss / the TCM contents; in the matching link
    # they evaluate to the original constants.
    # (mwld allows no forward references, so these go after the output sections.)
    computed = {"SDK_MAIN_ARENA_LO": "ARM9_BSS_END",
                "SDK_SECTION_ARENA_ITCM_START": "ITCM_BSS_END",
                "SDK_SECTION_ARENA_DTCM_START": "DTCM_BSS_END"}
    syms = ABS_SYMBOLS.get(a.version, {})
    abs_defs = "".join(f"    {n} = {v:#010x};\n" for n, v in syms.items() if n not in computed)
    late_defs = "".join(f"    {n} = {e};\n" for n, e in computed.items() if n in syms)
    text = re.sub(r"^SECTIONS \{\n", lambda m: m.group(0) + "\n" + abs_defs, text, count=1, flags=re.M)
    end = text.rstrip().rfind("}")
    text = text[:end] + "\n" + late_defs + text[end:]
    # The original link kept no exception-index entries (__exception_table_start__ == _end__): the
    # runtime objects compiled with exceptions on (RUNTIME_CPLUS_StaticInitializers) had their
    # .exceptix sections dead-stripped. dsd's lcf keeps them; drop .exceptix from KEEP_SECTION [EX].
    text = re.sub(r"(KEEP_SECTION \{[^}]*?),\n\s*\.exceptix\n", r"\1\n", text, count=1)
    text = re.sub(r"^\s*EXCEPTION\s*\n", "", text, count=1, flags=re.M)
    block = "FORCE_ACTIVE {\n" + ",\n".join(f"    {n}" for n in keep_symbols(a.version)) + "\n}\n\n"
    a.lcf_out.write_text(block + text, newline="\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
