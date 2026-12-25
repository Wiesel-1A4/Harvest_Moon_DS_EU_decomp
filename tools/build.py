"""Configure and build. Works in the main checkout and in git worktrees.

usage: python tools/build.py [ninja targets/args...]
  python tools/build.py              # build ROM, check modules, SHA1 check
  python tools/build.py objdiff      # regenerate objdiff.json

configure.py always runs first (about a second), so a stale build.ninja after branch switches,
merges or file renames can't break the build. If the build fails after linking, the first differing
words of the ARM9 binary are printed with the function and source file they belong to.
"""
import bisect
import re
import subprocess
import sys

from paths import REPO, bin_path


def report_differences(version: str = "eur", limit: int = 12) -> None:
    built = REPO / "build" / version / "build" / "arm9.bin"
    orig = REPO / "extract" / version / "arm9" / "arm9.bin"
    if not built.exists() or not orig.exists():
        return
    a, b = orig.read_bytes(), built.read_bytes()
    if a == b:
        return
    from fmatch import Target
    tgt = Target(version)
    starts = sorted(tgt.funcs)
    delinks = (REPO / "config" / version / "arm9" / "delinks.txt").read_text()
    files = sorted((int(s, 16), int(e, 16), p) for p, s, e in re.findall(
        r"^(\S+):\n(?:    \S.*\n)*?    \.text\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)", delinks, re.M))
    print(f"arm9.bin differs from the original (sizes {len(a):#x} / {len(b):#x})")
    moved = first_moved_symbol(version, tgt)
    if moved:
        name, want, got = moved
        k = bisect.bisect_right(starts, want - 1) - 1
        prev = tgt.funcs[starts[k]][0] if k >= 0 else "?"
        f = next((p for s, e, p in files if s <= want - 1 < e), "(delinked)")
        print(f"  layout shifted: {name} is at 0x{got:08x} instead of 0x{want:08x} -> the code before it "
              f"({prev}, {f}) changed size, or an extra/missing function was linked there")
    print("  first differing words (call-offset-only differences skipped):")
    shown = 0
    for i in range(0, min(len(a), len(b)), 4):
        wa, wb = a[i:i + 4], b[i:i + 4]
        if wa == wb or (wa[3] == wb[3] and wa[3] in (0xEB, 0xFA, 0xFB, 0x0B, 0x1B)):
            continue
        addr = 0x02000000 + i
        k = bisect.bisect_right(starts, addr) - 1
        func = tgt.funcs[starts[k]][0] if k >= 0 else "?"
        f = next((p for s, e, p in files if s <= addr < e), "(delinked)")
        print(f"  0x{addr:08x}: original {a[i:i + 4][::-1].hex()} built {b[i:i + 4][::-1].hex()}  "
              f"in {func} (+{addr - starts[k]:#x}) {f}")
        shown += 1
        if shown >= limit:
            break


def first_moved_symbol(version: str, tgt):
    """(name, original address, linked address) of the lowest function whose address changed."""
    elf_path = REPO / "build" / version / "arm9.o"
    if not elf_path.exists():
        return None
    from elftools.elf.elffile import ELFFile
    with open(elf_path, "rb") as fh:
        st = ELFFile(fh).get_section_by_name(".symtab")
        linked = {s.name: s["st_value"] & ~1 for s in st.iter_symbols()
                  if s.name and s["st_info"]["type"] == "STT_FUNC"}
    moved = [(addr, linked[name], name) for addr, (name, mode, size) in tgt.funcs.items()
             if name in linked and linked[name] != addr and 0x02000000 <= addr < 0x02400000]
    if not moved:
        return None
    addr, got, name = min(moved)
    return name, addr, got


cfg = subprocess.run([sys.executable, str(REPO / "configure.py")], cwd=REPO, capture_output=True, text=True)
if cfg.returncode != 0:
    sys.stderr.write(cfg.stdout + cfg.stderr)
    sys.exit(cfg.returncode)
code = subprocess.run([str(bin_path("ninja.exe")), *sys.argv[1:]], cwd=REPO).returncode
if code != 0:
    report_differences()
elif not sys.argv[1:]:
    # always end with the SHA1 verdict, also when ninja had nothing to do
    import hashlib
    rom = REPO / "build" / "hmds_eur.nds"
    expected = re.search(r'"(?:eur)": "([0-9a-f]{40})"', (REPO / "configure.py").read_text())
    digest = hashlib.sha1(rom.read_bytes()).hexdigest()
    ok = expected and digest == expected.group(1)
    print(f"build\\hmds_eur.nds: {'OK' if ok else 'SHA1 MISMATCH'} ({digest})")
    code = 0 if ok else 1
sys.exit(code)
