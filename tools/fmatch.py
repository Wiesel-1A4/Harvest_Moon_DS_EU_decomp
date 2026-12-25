"""Compile one source file and compare its functions with the original ROM code.

Self-contained (does not touch delinks.txt), so several people can use it in parallel.
Relocated words (calls, literal-pool pointers) are compared by the address they resolve to,
using config/<ver>/arm9/{symbols,relocs}.txt for the original and symbol names for the build.

Functions are paired with original addresses by a `// 0xADDRESS` comment above the definition
(see tools/srcmeta.py), or by name if the compiled name is a known symbol / func_XXXXXXXX.

usage:
  python tools/fmatch.py src/foo.cpp                   # every annotated/known function in the file
  python tools/fmatch.py src/foo.cpp 0x020af95c        # only this address (or a symbol name)
  python tools/fmatch.py src/foo.cpp -v                # also print listings of matching functions
  python tools/fmatch.py src/foo.cpp --versions        # score every mwcc version (compiler ID)
  python tools/fmatch.py src/foo.cpp --cc 1.2/sp3 --extra=-O4,s   (the `=` is required: a separate
                                                                    value starting with `-` is read as an option)

Output per function: MATCH/DIFF, score, compiled symbol name (put mangled C++ names into
symbols.txt when integrating), and a side-by-side listing with '!' on differing lines.
Exit code 0 only if every compared function matches.
"""
import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from capstone import CS_ARCH_ARM, CS_MODE_ARM, CS_MODE_THUMB, Cs
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import paths  # noqa: E402
from abs_symbols import ABS_SYMBOLS, LINKER_SYMBOLS  # noqa: E402
import srcmeta  # noqa: E402

DEFAULT_CC = "2.0/sp1p5"
# Keep in sync with configure.py CC_FLAGS (minus -nolink/-msgstyle, which fmatch adds itself).
DEFAULT_FLAGS = ("-O4,p -enum int -char signed -str reuse -proc arm946e -gccext,on -fp soft "
                 "-inline noauto -Cpp_exceptions off -RTTI off -interworking -w off -sym on -gccinc")
ALL_VERSIONS = ["1.2/base", "1.2/sp2", "1.2/sp2p3", "1.2/sp3", "1.2/sp4",
                "2.0/base", "2.0/sp1", "2.0/sp1p2", "2.0/sp1p5", "2.0/sp1p6", "2.0/sp1p7",
                "2.0/sp2", "2.0/sp2p2", "2.0/sp2p3", "2.0/sp2p4"]

R_ARM_PC24, R_ARM_ABS32, R_ARM_THM_PC22, R_ARM_CALL, R_ARM_JUMP24 = 1, 2, 10, 28, 29
CALL_RELOCS = (R_ARM_PC24, R_ARM_CALL, R_ARM_JUMP24, R_ARM_THM_PC22)

HEX_NAME = re.compile(r"^(?:func|data|bss)?_([0-9a-fA-F]{8})$")


# ---------------------------------------------------------------------------
# Original ROM side

class Target:
    def __init__(self, version: str):
        cfg = ROOT / "config" / version / "arm9"
        ext = ROOT / "extract" / version / "arm9"
        self.modules = [(0x02000000, (ext / "arm9.bin").read_bytes())]
        for name, base in (("itcm", 0x01FF8000), ("dtcm", 0x027E0000)):
            p = ext / f"{name}.bin"
            if p.exists():
                self.modules.append((base, p.read_bytes()))
        self.syms = {}      # name -> (addr, kind, mode, size)
        self.by_addr = {}   # addr -> name (functions preferred)
        self.funcs = {}     # addr -> (name, mode, size)
        self.relocs = {}    # from -> (kind, to)
        self.link_consts = {}  # from -> linker-script symbol name (relocs.txt link_time_const)
        self.abs_syms = {**ABS_SYMBOLS.get(version, {}), **LINKER_SYMBOLS.get(version, {})}  # linker-script constants (no reloc in the ROM)
        for sub in ("", "itcm", "dtcm"):
            d = cfg / sub if sub else cfg
            self._load_symbols(d / "symbols.txt")
            self._load_relocs(d / "relocs.txt")

    def _load_symbols(self, path: Path):
        if not path.exists():
            return
        for line in path.read_text().splitlines():
            line = line.split("//")[0].strip()
            kind_m = re.search(r"kind:(\w+)(?:\(([^)]*)\))?", line)
            addr_m = re.search(r"addr:0x([0-9a-fA-F]+)", line)
            if not line or not kind_m or not addr_m:
                continue
            name, kind, opts = line.split()[0], kind_m.group(1), (kind_m.group(2) or "")
            addr = int(addr_m.group(1), 16)
            mode = "thumb" if "thumb" in opts else "arm"
            size_m = re.search(r"size=0x([0-9a-fA-F]+)", opts)
            size = int(size_m.group(1), 16) if size_m else None
            self.syms[name] = (addr, kind, mode, size)
            if kind == "function":
                self.funcs[addr] = (name, mode, size)
            if kind == "function" or addr not in self.by_addr:
                self.by_addr[addr] = name

    def _load_relocs(self, path: Path):
        if not path.exists():
            return
        pat = re.compile(r"\s*from:0x([0-9a-fA-F]+)\s+kind:(\S+)\s+to:0x([0-9a-fA-F]+)(?:\s+add:(-?0x[0-9a-fA-F]+|-?\d+))?")
        ltc = re.compile(r"\s*from:0x([0-9a-fA-F]+)\s+kind:link_time_const\((\w+)\)")
        for line in path.read_text().splitlines():
            m = pat.match(line)
            if m:
                to = int(m.group(3), 16) + (int(m.group(4), 0) if m.group(4) else 0)
                self.relocs[int(m.group(1), 16)] = (m.group(2), to)
            elif (m := ltc.match(line)):
                # word holding a symbol of dsd's linker script (ARM9_CTOR_START, __exception_table_start__)
                self.link_consts[int(m.group(1), 16)] = m.group(2)

    def read(self, addr: int, size: int) -> bytes:
        for base, data in self.modules:
            if base <= addr and addr + size <= base + len(data):
                return data[addr - base: addr - base + size]
        raise KeyError(f"address 0x{addr:08x} not in any module")

    def resolve(self, name: str):
        if name in self.syms:
            return self.syms[name][0]
        if name in self.abs_syms:
            return self.abs_syms[name]
        m = HEX_NAME.match(name)
        return int(m.group(1), 16) if m else None

    def name_of(self, addr: int) -> str:
        return self.by_addr.get(addr, f"0x{addr:08x}")


# ---------------------------------------------------------------------------
# Compiled side

def compile_src(src: Path, cc: str, flags: str, extra: str) -> Path:
    mw = paths.mwcc_dir(cc) / "mwccarm.exe"
    lang = "-lang=c++" if src.suffix in (".cpp", ".cc", ".cp") else "-lang=c"
    out = Path(tempfile.mkdtemp(prefix="fmatch_")) / (src.stem + ".o")
    cmd = [sys.executable, str(ROOT / "tools" / "mw.py"), str(mw), *flags.split(), lang, *extra.split(),
           "-nolink", "-msgstyle", "gcc"]
    for inc in (ROOT / "include", ROOT / "libs" / "include", ROOT / "libs" / "nitro" / "include", src.parent):
        cmd += ["-i", str(inc)]
    cmd += ["-c", str(src), "-o", str(out)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0 or not out.exists():
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit(f"compile failed ({cc})")
    return out


class Compiled:
    def __init__(self, path: Path):
        self.elf = ELFFile(open(path, "rb"))
        self.symtab = self.elf.get_section_by_name(".symtab")
        self.funcs = {}   # name -> (section index, value, size, thumb, weak)
        self.mapping = {}  # section index -> sorted [(offset, 'a'|'t'|'d')] ($a/$t/$d symbols)
        self.thumb_secs = set()
        for s in self.symtab.iter_symbols():
            shndx = s["st_shndx"]
            if s.name in ("$a", "$t", "$d"):
                self.mapping.setdefault(shndx, []).append((s["st_value"], s.name[1]))
                if s.name == "$t":
                    self.thumb_secs.add(shndx)
            elif (s["st_info"]["type"] == "STT_FUNC" and not s.name.startswith("$")
                  and shndx not in ("SHN_UNDEF", "SHN_ABS")):
                self.funcs[s.name] = (shndx, s["st_value"] & ~1, s["st_size"], bool(s["st_value"] & 1),
                                      s["st_info"]["bind"] not in ("STB_GLOBAL", "STB_LOCAL"))  # weak, or mwcc inline copies (binding 13)
        self.relocs = {}  # section index -> {offset: (type, symname, addend, sym)}
        for sec in self.elf.iter_sections():
            if isinstance(sec, RelocationSection) and sec["sh_info"]:
                d = self.relocs.setdefault(sec["sh_info"], {})
                target = self.elf.get_section(sec["sh_info"]).data()
                for r in sec.iter_relocations():
                    sym = self.symtab.get_symbol(r["r_info_sym"])
                    name = sym.name or self.elf.get_section(sym["st_shndx"]).name
                    if sec.is_RELA():
                        addend = r["r_addend"]
                    elif r["r_info_type"] == R_ARM_ABS32:  # REL: the addend is stored in the word
                        addend = int.from_bytes(target[r["r_offset"]:r["r_offset"] + 4], "little", signed=True)
                    else:
                        addend = 0
                    d[r["r_offset"]] = (r["r_info_type"], name, addend, sym)
        for v in self.mapping.values():
            v.sort()
        self.lines = self._function_lines()

    def is_data(self, shndx: int, off: int) -> bool:
        kind = None
        for o, k in self.mapping.get(shndx, []):
            if o > off:
                break
            kind = k
        return kind == "d"

    def bytes_of(self, name: str) -> bytes:
        shndx, value, size = self.funcs[name][:3]
        return self.elf.get_section(shndx).data()[value:value + size]

    def _function_lines(self) -> dict:
        """First source line of each function, from its DWARF 2 line-program fragment."""
        out = {}
        lines_sec = None
        for i, sec in enumerate(self.elf.iter_sections()):
            if sec.name == ".debug_line" and sec["sh_size"]:
                lines_sec = sec.data()
                hdr = lines_sec
                # unit_length u32, version u16, header_length u32, min_inst u8, default_is_stmt u8
                line_base = int.from_bytes(hdr[12:13], "little", signed=True)
                line_range, opcode_base = hdr[13], hdr[14]
                std_lens = list(hdr[15:15 + opcode_base - 1])
                break
        if lines_sec is None:
            return out
        for s in self.symtab.iter_symbols():
            if not s.name.startswith(".dwarf_line."):
                continue
            blob = lines_sec[s["st_value"]: s["st_value"] + s["st_size"]]
            line = _first_line(blob, line_base, line_range, opcode_base, std_lens)
            if line:
                out[s.name[len(".dwarf_line."):]] = line
        return out


def _uleb(b, i):
    v = shift = 0
    while True:
        x = b[i]; i += 1
        v |= (x & 0x7F) << shift; shift += 7
        if not x & 0x80:
            return v, i


def _sleb(b, i):
    v = shift = 0
    while True:
        x = b[i]; i += 1
        v |= (x & 0x7F) << shift; shift += 7
        if not x & 0x80:
            if x & 0x40:
                v -= 1 << shift
            return v, i


def _first_line(b, line_base, line_range, opcode_base, std_lens):
    i, line = 0, 1
    while i < len(b):
        op = b[i]; i += 1
        if op >= opcode_base:
            line += line_base + (op - opcode_base) % line_range
            return line
        if op == 0:
            n, i = _uleb(b, i)
            i += n
        elif op == 1:
            return line
        elif op == 3:
            d, i = _sleb(b, i)
            line += d
        elif op == 9:
            i += 2
        else:
            for _ in range(std_lens[op - 1] if op - 1 < len(std_lens) else 0):
                _, i = _uleb(b, i)
    return None


# ---------------------------------------------------------------------------
# Pairing compiled functions with original addresses

def pair_functions(src: Path, comp: Compiled, tgt: Target) -> list[tuple[str, int]]:
    pairs, used = [], set()
    annotations = srcmeta.address_annotations(src)
    strong = {n: v for n, v in comp.funcs.items() if not v[4]}
    # names already in symbols.txt pair by name first: one C++ definition can emit several functions
    # (a destructor gives D1, D0 and D2) and the `// 0x` comment must not grab the wrong one
    claimed = set()
    for name in comp.funcs:  # weak copies too (template instances whose original is here)
        addr = tgt.resolve(name)
        if addr is not None and addr in tgt.funcs and not HEX_NAME.match(name):
            pairs.append((name, addr))
            used.add(name)
            claimed.add(addr)
    annotations = [(l, a) for l, a in annotations if a not in claimed]
    by_line = sorted((comp.lines[n], n) for n in strong if n in comp.lines)
    for ann_line, addr in annotations:
        cands = [n for l, n in by_line if l > ann_line and n not in used]
        if not cands:
            print(f"warning: // 0x{addr:08x} (line {ann_line}) has no function below it")
            continue
        # the first function defined after the annotation
        name = min(cands, key=lambda n: comp.lines[n])
        used.add(name)
        pairs.append((name, addr))
    for name in strong:
        if name in used:
            continue
        addr = tgt.resolve(name)
        if addr is not None and addr in tgt.funcs:
            pairs.append((name, addr))
    return pairs


def layout_warnings(comp: Compiled, pairs: list[tuple[str, int]]) -> list[str]:
    """Code the original doesn't have, or functions emitted in a different order, shift every
    later address in the ROM even when each paired function matches on its own."""
    out = []
    paired = {n for n, _ in pairs}
    referenced = {v[1] for shndx, rels in comp.relocs.items()
                  if not comp.elf.get_section(shndx).name.startswith(".debug") for v in rels.values()}
    for name, (shndx, val, size, thumb, weak) in comp.funcs.items():
        if comp.elf.get_section(shndx).name == ".init":
            continue  # static initialisers (__sinit_*): .init data of the file, checked by dmatch
        if name not in paired and size and name in referenced:
            # unreferenced extras (unused C2/D0/D2 variants, ...) are dead-stripped by the link
            kind = "weak/inline copy" if weak else "function"
            out.append(f"compiled {kind} '{name}' ({size:#x} bytes) is called but has no original "
                       f"counterpart here; it will shift the ROM (an inline function mwcc didn't inline? "
                       f"if the original has it elsewhere, see docs/idioms/cpp_classes.md)")
    by_section = sorted(pairs, key=lambda p: (comp.funcs[p[0]][0], comp.funcs[p[0]][1]))
    addrs = [a for _, a in by_section]
    if addrs != sorted(addrs):
        out.append("functions are emitted in a different order than the original addresses: keep the source "
                   "definitions in address order")
    return out


# ---------------------------------------------------------------------------
# Compare

def compare(tgt: Target, comp: Compiled, cname: str, taddr: int, verbose: bool):
    shndx, cval, csize, cthumb, _ = comp.funcs[cname]
    tname, tmode, tsize = tgt.funcs.get(taddr, (None, None, None))
    thumb = (tmode == "thumb") if tmode else (cthumb or shndx in comp.thumb_secs)
    tsize = tsize or csize
    tbytes = tgt.read(taddr, tsize)
    cbytes = comp.bytes_of(cname)
    crel = {off - cval: v for off, v in comp.relocs.get(shndx, {}).items() if cval <= off < cval + csize}

    step = 2 if thumb else 4
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB if thumb else CS_MODE_ARM)
    pools = literal_pool_words(md, tbytes, taddr, thumb)
    rows, good, total, warn = [], 0, 0, []
    n = max(len(tbytes), len(cbytes))
    off = 0
    while off < n:
        width = step
        tr = tgt.relocs.get(taddr + off)
        cr = crel.get(off)
        if thumb and ((tr and "call" in tr[0]) or (cr and cr[0] == R_ARM_THM_PC22)):
            width = 4
        tw, cw = tbytes[off:off + width], cbytes[off:off + width]
        ok = tw == cw
        tdesc = cdesc = None
        if tr or cr:
            tdesc = f"-> {tgt.name_of(tr[1])}" if tr else "(no reloc)"
            if cr:
                ctype, csym, cadd, symobj = cr
                caddr = tgt.resolve(csym)
                defined_here = symobj["st_shndx"] != "SHN_UNDEF"
                if ctype in CALL_RELOCS:
                    cadd = 0  # PC bias, not a real offset
                resolved = None if caddr is None else caddr + cadd
                cdesc = f"-> {csym}" + (f"+{cadd:#x}" if cadd else "")
                if tr and resolved is not None:
                    ok = resolved == tr[1] and kind_compatible(tw, cw, ctype, thumb)
                elif tr:
                    # local/static or a new name: can't resolve, accept if the instruction shape agrees
                    ok = kind_compatible(tw, cw, ctype, thumb)
                    if ok and not defined_here:
                        warn.append(f"+{off:#x}: '{csym}' is not in symbols.txt; original -> {tgt.name_of(tr[1])}")
                elif ctype == R_ARM_ABS32 and tgt.link_consts.get(taddr + off) == csym and not cadd:
                    # symbol defined by dsd's linker script: same name as the original's reloc
                    cdesc = f"= {csym}"
                    ok = True
                elif csym in tgt.abs_syms and ctype == R_ARM_ABS32:
                    # absolute linker-script symbol: the original has the plain value
                    ok = int.from_bytes(tw, "little") == (tgt.abs_syms[csym] + cadd) & 0xFFFFFFFF
                    cdesc = f"= {csym}" + (f"+{cadd:#x}" if cadd else "")
                elif resolved is not None and ctype == R_ARM_ABS32:
                    # the original word has no relocation in relocs.txt (dsd missed it): compare values
                    ok = int.from_bytes(tw, "little") == resolved & 0xFFFFFFFF
                elif resolved is not None and ctype in CALL_RELOCS and not thumb and len(tw) == 4:
                    # unrelocated ARM branch in the original: compare its target and opcode bits
                    tv, cv = int.from_bytes(tw, "little"), int.from_bytes(cw, "little")
                    imm = tv & 0xFFFFFF
                    target = taddr + off + 8 + ((imm - (1 << 24) if imm & 0x800000 else imm) << 2)
                    ok = (tv & 0xFF000000) == (cv & 0xFF000000) and target == resolved
                else:
                    ok = False
            else:
                cdesc = "(no reloc)"
                # a plain constant that dsd took for a pointer (e.g. 0x027e0021, a DTCM-range value)
                ok = tr[0] == "load" and tw == cw
        total += width
        good += width if ok else 0
        is_word = bool((tr and tr[0] == "load") or (cr and cr[0] == R_ARM_ABS32)
                       or (taddr + off) in pools)
        rows.append((off, ok, dis(md, tw, taddr + off, tdesc, is_word), dis(md, cw, taddr + off, cdesc, is_word)))
        off += width
    if len(tbytes) != len(cbytes):
        warn.append(f"size differs: original {len(tbytes):#x}, compiled {len(cbytes):#x}")
    matched = good == total and len(tbytes) == len(cbytes)
    lines = []
    if verbose or not matched:
        lines.append(f"  {'off':>5}  {'original':<46} {'compiled':<46}")
        for off, ok, a, b in rows:
            lines.append(f"  {off:5x}{' ' if ok else '!'} {a:<46} {b:<46}")
    lines += [f"warning: {w}" for w in warn]  # column 0, so listing filters keep them
    return matched, 100.0 * good / max(total, 1), lines


def literal_pool_words(md, code: bytes, addr: int, thumb: bool) -> set:
    """Addresses loaded by pc-relative `ldr` in the original function (its literal pool)."""
    md.detail = True
    pools = set()
    step = 2 if thumb else 4
    for off in range(0, len(code) - step + 1, step):
        if off + addr in pools:
            continue
        i = next(md.disasm(code[off:off + 4], addr + off), None)
        if i is None or not i.mnemonic.startswith("ldr") or "[pc" not in i.op_str:
            continue
        for op in i.operands:
            if op.type == 3:  # ARM_OP_MEM
                base = (addr + off + (4 if thumb else 8)) & (~3 if thumb else ~0)
                pools.add(base + op.mem.disp)
    md.detail = False
    return pools


AS_PATH = None  # --as: repo path whose delinks.txt entry a private copy stands for


def file_text_range(src: Path, version: str):
    """(start, end) of the file's .text range in delinks.txt, or None."""
    try:
        rel = AS_PATH or src.resolve().relative_to(ROOT.resolve()).as_posix()
    except ValueError:
        return None
    text = (ROOT / "config" / version / "arm9" / "delinks.txt").read_text()
    m = re.search(rf"^{re.escape(rel)}:\n((?:[ \t]+[^\n]*\n?)*)", text, re.M)
    if not m:
        return None
    t = re.search(r"\.text\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)", m.group(1))
    return (int(t.group(1), 16), int(t.group(2), 16)) if t else None


def owns_data(src: Path, version: str) -> bool:
    """True once the file's delinks.txt entry includes data sections (its data pass is done)."""
    try:
        rel = AS_PATH or src.resolve().relative_to(ROOT.resolve()).as_posix()
    except ValueError:
        return False
    text = (ROOT / "config" / version / "arm9" / "delinks.txt").read_text()
    m = re.search(rf"^{re.escape(rel)}:\n((?:[ \t]+[^\n]*\n?)*)", text, re.M)
    return bool(m and re.search(r"^\s+\.(data|rodata|bss)\s", m.group(1), re.M))


def kind_compatible(tw: bytes, cw: bytes, ctype: int, thumb: bool) -> bool:
    if len(tw) < 4 or len(cw) < 4:
        return False
    if ctype == R_ARM_ABS32 or thumb:
        return True  # pool word (value checked via symbol) / thumb bl pair (may become blx)
    t, c = int.from_bytes(tw, "little"), int.from_bytes(cw, "little")
    if (t >> 28) == 0xF:  # blx imm (H bit set by the linker), or a bl the linker turns into blx
        return (c >> 25) == 0x7D or (c >> 24) & 0xF == 0xB
    return (t >> 24) == (c >> 24)


def dis(md, data: bytes, addr: int, note, is_word: bool) -> str:
    if not data:
        return "-"
    if is_word:
        return (f".word {note}" if note else f".word 0x{int.from_bytes(data, 'little'):08x}")[:46]
    insns = list(md.disasm(data, addr))
    if not insns:
        return f".word 0x{int.from_bytes(data, 'little'):08x}"
    txt = "; ".join(f"{i.mnemonic} {i.op_str}".strip() for i in insns)
    if note and insns[0].mnemonic.startswith("b"):
        txt = f"{insns[0].mnemonic} {note}"
    elif note:
        txt = f"{txt}  {note}"
    return txt[:46]


# ---------------------------------------------------------------------------

def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", type=Path)
    ap.add_argument("only", nargs="*", help="restrict to these addresses (0x...) or symbol names")
    ap.add_argument("--version", default="eur")
    ap.add_argument("--cc", default=None, help=f"compiler version (default: file directive or {DEFAULT_CC})")
    ap.add_argument("--flags", default=DEFAULT_FLAGS)
    ap.add_argument("--extra", default=None, help="flags appended to the defaults (default: file directive); write --extra=-O4,s")
    ap.add_argument("--versions", action="store_true", help="score every compiler version")
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("--as", dest="as_path", default=None,
                    help="treat SRC (a private copy, e.g. build/scratch/x/file.cpp) as this repo path (src/file.cpp)")
    a = ap.parse_args()
    global AS_PATH
    AS_PATH = a.as_path

    tgt = Target(a.version)
    dir_cc, dir_extra = srcmeta.compiler_override(a.src)
    cc = a.cc or dir_cc or DEFAULT_CC
    extra = a.extra if a.extra is not None else dir_extra

    want = set()
    for o in a.only:
        addr = int(o, 16) if o.lower().startswith("0x") else tgt.resolve(o)
        if addr is None:
            sys.exit(f"unknown function {o}")
        want.add(addr)

    def run(cc_ver: str):
        comp = Compiled(compile_src(a.src, cc_ver, a.flags, extra))
        pairs = [(c, t) for c, t in pair_functions(a.src, comp, tgt) if not want or t in want]
        if not pairs:
            print("no functions to compare: add a `// 0xADDRESS` comment above each definition")
        return comp, pairs

    if a.versions:
        for v in ALL_VERSIONS:
            try:
                comp, pairs = run(v)
            except SystemExit as e:
                print(f"{v:<10} {e}")
                continue
            scores = [compare(tgt, comp, c, t, False)[:2] for c, t in pairs]
            nmatch = sum(1 for m, _ in scores if m)
            avg = sum(s for _, s in scores) / max(len(scores), 1)
            print(f"{v:<10} matched {nmatch}/{len(scores)}  avg {avg:5.1f}%")
        return 0

    comp, pairs = run(cc)
    all_ok = bool(pairs)
    if not want:
        for w in layout_warnings(comp, pairs):
            print("warning:", w)
            all_ok = False
        text_range = file_text_range(a.src, a.version)
        if text_range:
            for line_no, addr in srcmeta.address_annotations(a.src):
                if not text_range[0] <= addr < text_range[1]:
                    print(f"warning: // 0x{addr:08x} (line {line_no}) is outside this file's .text range "
                          f"0x{text_range[0]:08x}-0x{text_range[1]:08x} (function in the wrong file?)")
                    all_ok = False
    data = [(sec.name, sec["sh_size"]) for sec in comp.elf.iter_sections()
            if sec.name in (".data", ".rodata", ".bss", ".sdata", ".sbss") and sec["sh_size"]]
    if data and owns_data(a.src, a.version):
        print("data: this file owns its data ranges - check them with python tools/dmatch.py")
    elif data:
        print("warning: object defines data " + ", ".join(f"{n} {sz:#x}" for n, sz in data) +
              " (string literals/statics/tables). Until this file's data pass, reference the original"
              " data via extern symbols (data_XXXXXXXX) instead; see docs/MATCHING.md.")
    src_lines = a.src.read_text(encoding="utf-8", errors="replace").splitlines()
    asm_def = re.compile(r'^\s*(?:extern\s+"C"\s+)?(?:static\s+)?asm\s')
    # (asm) = still the raw baseline (`nofralloc` + dcd words, as counted by tools/progress.py);
    # hand-written inline asm with real mnemonics (runtime FP emulation, SDK asm) is [inline asm]
    asm_addrs, inline_asm = set(), set()
    for line_no, addr in srcmeta.address_annotations(a.src):
        for k in range(line_no, min(line_no + 3, len(src_lines))):
            if asm_def.match(src_lines[k]):
                raw = any("nofralloc" in x for x in src_lines[k + 1:k + 3])
                (asm_addrs if raw else inline_asm).add(addr)
                break
    for cname, taddr in pairs:
        ok, score, lines = compare(tgt, comp, cname, taddr, a.verbose)
        all_ok &= ok
        tname = tgt.name_of(taddr)
        label = f"0x{taddr:08x} {tname}" + (f"  [compiled: {cname}]" if cname != tname else "")
        print(f"{'MATCH' if ok else 'DIFF '} {score:5.1f}%  {label}" + ("  (asm)" if taddr in asm_addrs else
                                                                "  [inline asm]" if taddr in inline_asm else ""))
        for l in lines:
            print(l)
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
