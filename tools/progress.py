"""Decompilation progress: functions/bytes written in C/C++ vs still asm baseline, data defined in source.

usage: python tools/progress.py [--files] [--version eur]
"""
import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from fmatch import Target  # noqa: E402
from paths import REPO  # noqa: E402
import srcmeta  # noqa: E402

ASM_DEF = re.compile(r'^\s*(?:extern\s+"C"\s+)?asm\s+[^(]*\b(\w+)\s*\(', re.M)


# Pictures inside the program (window frames, cells, palettes, resident graphics of the player): they are
# taken from the ROM at build time and stay out of the source on purpose.
PICTURES = ("src/data/data_0218cd3c.c", "src/data/data_0219dedc.c")


def data_progress(delinks: str) -> tuple[int, int, int]:
    """(bytes of .rodata/.data defined in source, total without pictures, picture bytes)"""
    head = delinks.split("\n\n", 1)[0]
    total = sum(int(m[3], 16) - int(m[2], 16) for m in re.finditer(r"(\.rodata|\.data) +start:0x(\w+) end:0x(\w+)", head))
    done = pictures = 0
    for m in re.finditer(r"^(\S+):\n((?:[ \t]+[^\n]*\n?)*)", delinks, re.M):
        size = sum(int(e, 16) - int(s, 16) for s, e in re.findall(r"\.(?:rodata|data) +start:0x(\w+) end:0x(\w+)", m[2]))
        if m[1] in PICTURES:
            pictures += size
        elif (REPO / m[1]).exists():
            done += size
    return done, total - pictures, pictures


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--files", action="store_true", help="per-file breakdown")
    ap.add_argument("--version", default="eur")
    a = ap.parse_args()
    tgt = Target(a.version)
    delinks = (REPO / "config" / a.version / "arm9" / "delinks.txt").read_text()
    files = re.findall(r"^(\S+):\n    complete\n", delinks, re.M)
    text_ranges = {m.group(1): (int(m.group(2), 16), int(m.group(3), 16)) for m in re.finditer(
        r"^(\S+):\n    complete\n(?:    .*\n)*?    \.text\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)", delinks, re.M)}
    total_f = total_b = done_f = done_b = 0
    rows = []
    for path in files:
        src = REPO / path
        if not src.exists():
            continue
        text = src.read_text(encoding="utf-8", errors="replace")
        lines = text.splitlines()
        # asm baseline blocks (tools/asm2c.py: `nofralloc` + raw words); hand-written inline asm with
        # mnemonics (the SDK's own asm functions such as MI_CpuCopy32, DC_FlushRange) counts as source
        asm_lines = {i for i, l in enumerate(lines, 1)
                     if ASM_DEF.match(l) and any("nofralloc" in x for x in lines[i:i + 2])}
        f_total = f_done = b_total = b_done = 0
        annotated = set()
        for line_no, addr in srcmeta.address_annotations(src):
            if addr not in tgt.funcs:
                continue  # gap pseudo-functions / data blocks
            annotated.add(addr)
            size = tgt.funcs[addr][2] or 0
            # asm if one of the next few lines starts an asm definition
            is_asm = any(n in asm_lines for n in range(line_no + 1, line_no + 4))
            f_total += 1
            b_total += size
            if not is_asm:
                f_done += 1
                b_done += size
        # functions the compiler generates from C++ without a `// 0x` line of their own (D0/D2 variants
        # of a defined destructor, inline copies, thunks) lie in the file's .text and count as C
        lo, hi = text_ranges.get(path, (0, 0))
        for addr, info in tgt.funcs.items():
            if lo <= addr < hi and addr not in annotated:
                f_total += 1; f_done += 1
                b_total += info[2] or 0; b_done += info[2] or 0
        total_f += f_total; total_b += b_total; done_f += f_done; done_b += b_done
        rows.append((path, f_done, f_total, b_done, b_total))
    if a.files:
        for path, fd, ft, bd, bt in rows:
            if fd:
                print(f"{fd:4}/{ft:<4} {100 * bd / max(bt, 1):5.1f}%  {path}")
    print(f"functions decompiled: {done_f}/{total_f} ({100 * done_f / max(total_f, 1):.2f}%)")
    print(f"code bytes decompiled: {done_b:#x}/{total_b:#x} ({100 * done_b / max(total_b, 1):.2f}%)")
    d, dt, pic = data_progress(delinks)
    print(f"data bytes in source: {d:#x}/{dt:#x} ({100 * d / dt:.2f}%), besides {pic:#x} bytes of pictures taken from the ROM")
    return 0


if __name__ == "__main__":
    sys.exit(main())
