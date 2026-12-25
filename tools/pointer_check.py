"""Pointers written as plain numbers: data words that relocs.txt lists as pointers but whose word in our
compiled object has no relocation. The ROM still matches, but such a table breaks as soon as code or
data moves (tools/shift_check.py).

usage (after a build): python tools/pointer_check.py [FILE...]
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from elftools.elf.elffile import ELFFile  # noqa: E402
from elftools.elf.relocation import RelocationSection  # noqa: E402
from fmatch import Target  # noqa: E402
from paths import REPO  # noqa: E402

KINDS = (".rodata", ".data")


def main() -> int:
    tgt = Target("eur")
    text = (REPO / "config/eur/arm9/delinks.txt").read_text()
    want = set(sys.argv[1:])
    bad = files = 0
    for m in re.finditer(r"^(\S+):\n((?:[ \t]+[^\n]*\n?)*)", text, re.M):
        obj = REPO / "build/eur" / Path(m[1]).with_suffix(".o")
        if (want and m[1] not in want) or not (REPO / m[1]).exists() or not obj.exists():
            continue
        ranges = {k: (int(s, 16), int(e, 16)) for k, s, e in re.findall(r"(\.\w+) +start:0x(\w+) end:0x(\w+)", m[2])}
        if not any(k in ranges for k in KINDS):
            continue
        files += 1
        elf = ELFFile(open(obj, "rb"))
        rel = {}
        for sec in elf.iter_sections():
            if isinstance(sec, RelocationSection):
                rel.setdefault(sec["sh_info"], set()).update(r["r_offset"] for r in sec.iter_relocations())
        for kind in KINDS:
            if kind not in ranges:
                continue
            at, have = ranges[kind][0], set()
            for i, sec in enumerate(elf.iter_sections()):
                if sec.name == kind and sec["sh_size"]:
                    at = (at + 3) & ~3 if at != ranges[kind][0] else at
                    have |= {at + o for o in rel.get(i, ())}
                    at += sec["sh_size"]
            lost = [a for a, (k, _) in tgt.relocs.items() if ranges[kind][0] <= a < ranges[kind][1] and k == "load" and a not in have]
            if lost:
                bad += len(lost)
                print(f"{m[1]} {kind}: {len(lost)} pointer(s) without relocation: " + " ".join(f"{a:08x}->{tgt.name_of(tgt.relocs[a][1])}" for a in sorted(lost)[:4]))
    print(f"{files} files with data checked, {bad} pointer(s) written as numbers")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
