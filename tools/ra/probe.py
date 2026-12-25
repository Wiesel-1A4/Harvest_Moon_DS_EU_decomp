"""probe.py FILE.cpp [FUNC...] [--cc=PATH] [--extra=FLAGS]: compile a stand-alone test file with the
game's flags and print the disassembly of its functions (all, or the named ones; relocations shown as
symbol names). For allocator experiments on cut-down functions (tools/ra/, regalloc.md [RA]).

--cc: a compiler version under tools/mwccarm (default 2.0/sp1p5) or an absolute directory, e.g.
build/sched/cc_none or build/ra/cc_dump (see tools/ra/patch_ra.py).
--dump: with the cc_dump compiler, compile in a fresh temp directory (where the compiler writes
ra_dump.bin) and print the colouring dump (tools/ra/dump.py) of the selected functions after the
disassembly. --nbrs: list all neighbours in the dump instead of the busy registers. --pcode: also
print each attempt's PCode (virtual registers as vN(rM)); --who vN[,vM]: only the instructions that
use/define vN (see tools/ra/dump.py).
"""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import paths  # noqa: E402
from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs  # noqa: E402
from elftools.elf.elffile import ELFFile  # noqa: E402
from elftools.elf.relocation import RelocationSection  # noqa: E402


def cc_flags():
    src = open(ROOT / "configure.py", encoding="utf8").read()
    i = src.index("CC_FLAGS = ")
    j = src.index("])", i)
    flags = []
    for line in src[i:j].split("\n")[1:]:
        line = line.strip()
        if line.startswith('"'):
            flags.append(line[1:line.index('"', 1)])
    return " ".join(flags)


def compile_file(src, cc="2.0/sp1p5", extra="", cwd=None):
    src = Path(src).resolve()
    d = Path(cc) if os.path.isabs(cc) else paths.mwcc_dir(cc)
    mw = d / "mwccarm.exe"
    lang = "-lang=c++" if str(src).endswith((".cpp", ".cp")) else "-lang=c"
    out = Path(tempfile.mkdtemp(prefix="probe_")) / "t.o"
    cmd = [sys.executable, str(ROOT / "tools" / "mw.py"), str(mw), *cc_flags().split(), lang, *extra.split()]
    for inc in (ROOT / "include", ROOT / "libs" / "include", Path(src).parent):
        cmd += ["-i", str(inc)]
    cmd += ["-c", str(src), "-o", str(out)]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=cwd)
    if r.returncode != 0 or not out.exists():
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit("compile failed")
    return out, r.stdout + r.stderr


def disasm(obj, only=()):
    elf = ELFFile(open(obj, "rb"))
    sym = elf.get_section_by_name(".symtab")
    funcs = []
    for s in sym.iter_symbols():
        if s["st_info"]["type"] == "STT_FUNC" and s["st_shndx"] not in ("SHN_UNDEF", "SHN_ABS"):
            funcs.append((s.name, s["st_shndx"], s["st_value"], s["st_size"]))
    rel = {}
    for sec in elf.iter_sections():
        if isinstance(sec, RelocationSection) and sec["sh_info"]:
            for r in sec.iter_relocations():
                rel[(sec["sh_info"], r["r_offset"])] = sym.get_symbol(r["r_info_sym"]).name
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    out = []
    for name, shndx, val, size in funcs:
        if name.startswith("$"):
            continue
        if only and name not in only and not any(o in name for o in only):
            continue
        data = elf.get_section(shndx).data()[val:val + size]
        out.append("%s:" % name)
        for off in range(0, len(data), 4):
            w = data[off:off + 4]
            r = rel.get((shndx, val + off))
            ins = list(md.disasm(w, off))
            txt = ("%s %s" % (ins[0].mnemonic, ins[0].op_str)) if ins else ".word %#x" % int.from_bytes(w, "little")
            if r:
                if txt.startswith("bl"):
                    txt = "bl %s" % r
                else:
                    txt = ".word %s" % r
            out.append("  %4x  %s" % (off, txt))
    return "\n".join(out)


def main():
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import dump as radump
    args, nbrs, pcode, who = radump.split_args(sys.argv[1:])
    cc = "2.0/sp1p5"
    extra = ""
    rest = []
    dump = "--dump" in args
    for a in args:
        if a == "--dump" or a.startswith("--keep="):
            continue
        if a.startswith("--cc="):
            cc = a[5:]
        elif a.startswith("--extra="):
            extra = a[8:]
        else:
            rest.append(a)
    cwd = tempfile.mkdtemp(prefix="radump_") if dump else None
    obj, msgs = compile_file(rest[0], cc, extra, cwd)
    if msgs.strip():
        sys.stderr.write(msgs)
    print(disasm(obj, rest[1:]))
    if dump:
        f = Path(cwd) / "ra_dump.bin"
        if not f.exists():
            raise SystemExit("no ra_dump.bin: --dump needs --cc=<abs>/build/ra/cc_dump")
        print(radump.report(radump.parse(f.read_bytes()), rest[1:], nbrs, pcode, who))
        for a in args:
            if a.startswith("--keep="):  # keep the raw dump (for tools/ra/sim.py)
                Path(a[7:]).write_bytes(f.read_bytes())


if __name__ == "__main__":
    main()
