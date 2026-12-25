"""Shared helpers for SDK/library identification (tools/sdk_id).

- Hmds: the original ARM9 (arm9.bin + itcm/dtcm) with dsd symbols and relocations.
- RefObj: functions of a compiled/assembled reference object (.o, ELF) with their relocations.
- FuncSig: one function's bytes + per-word relocation info, comparable across both sides.

Comparison rule (compare_sigs): word by word (ARM; thumb is compared per halfword except bl pairs),
  * a word relocated as a call/branch on either side only has to be a branch on both sides
    (target checked separately through the call graph),
  * a word relocated as data (literal pool pointer) on either side is a wildcard,
  * everything else must be identical.
"""
import re
from dataclasses import dataclass, field
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

ROOT = Path(__file__).resolve().parents[2]
REFS = ROOT / "external" / "refs"
BUILD = ROOT / "build" / "sdk_id"

R_ARM_PC24, R_ARM_ABS32, R_ARM_THM_PC22, R_ARM_CALL, R_ARM_JUMP24 = 1, 2, 10, 28, 29
CALL_RELOCS = (R_ARM_PC24, R_ARM_CALL, R_ARM_JUMP24, R_ARM_THM_PC22)


@dataclass
class FuncSig:
    name: str           # symbol name (reference) or func_XXXXXXXX (HMDS)
    origin: str         # object file (reference) or "hmds"
    addr: int           # HMDS address, or offset in section for references
    thumb: bool
    data: bytes
    calls: dict = field(default_factory=dict)   # offset -> target (name for refs, address for HMDS)
    loads: dict = field(default_factory=dict)   # offset -> target (name+addend / address)

    @property
    def size(self):
        return len(self.data)


# ---------------------------------------------------------------------------
class Hmds:
    def __init__(self, version="eur"):
        cfg = ROOT / "config" / version / "arm9"
        ext = ROOT / "extract" / version / "arm9"
        if not (ext / "arm9.bin").exists():  # fall back to the (byte-identical) dsd rebuild output
            ext = ROOT / "build" / version / "build"
        self.modules = [(0x02000000, (ext / "arm9.bin").read_bytes())]
        for name, base in (("itcm", 0x01FF8000), ("dtcm", 0x027E0000)):
            p = ext / f"{name}.bin"
            if p.exists():
                self.modules.append((base, p.read_bytes()))
        self.funcs = {}   # addr -> (name, thumb, size)
        self.syms = {}    # addr -> name (any kind)
        self.relocs = {}  # from -> (kind, to)
        for sub in ("", "itcm", "dtcm"):
            d = cfg / sub if sub else cfg
            self._load_symbols(d / "symbols.txt")
            self._load_relocs(d / "relocs.txt")
        self.callers = {}  # to -> [from addr]
        for frm, (kind, to) in self.relocs.items():
            self.callers.setdefault(to, []).append(frm)
        self.sorted_funcs = sorted(self.funcs)

    def _load_symbols(self, path):
        if not path.exists():
            return
        for line in path.read_text().splitlines():
            m = re.match(r"(\S+)\s+kind:(\w+)(?:\(([^)]*)\))?\s+addr:0x([0-9a-fA-F]+)", line.strip())
            if not m:
                continue
            name, kind, opts, addr = m.group(1), m.group(2), m.group(3) or "", int(m.group(4), 16)
            if kind == "function":
                size = int(re.search(r"size=0x([0-9a-fA-F]+)", opts).group(1), 16)
                self.funcs[addr] = (name, "thumb" in opts, size)
                self.syms[addr] = name
            else:
                self.syms.setdefault(addr, name)

    def _load_relocs(self, path):
        if not path.exists():
            return
        pat = re.compile(r"from:0x([0-9a-fA-F]+)\s+kind:(\S+)\s+to:0x([0-9a-fA-F]+)(?:\s+add:(-?0x[0-9a-fA-F]+|-?\d+))?")
        for line in path.read_text().splitlines():
            m = pat.search(line)
            if m:
                to = int(m.group(3), 16) + (int(m.group(4), 0) if m.group(4) else 0)
                self.relocs[int(m.group(1), 16)] = (m.group(2), to)

    def read(self, addr, size):
        for base, data in self.modules:
            if base <= addr and addr + size <= base + len(data):
                return data[addr - base: addr - base + size]
        raise KeyError(hex(addr))

    def func_containing(self, addr):
        import bisect
        i = bisect.bisect_right(self.sorted_funcs, addr) - 1
        if i >= 0:
            f = self.sorted_funcs[i]
            if addr < f + self.funcs[f][2]:
                return f
        return None

    def sig(self, addr) -> FuncSig:
        name, thumb, size = self.funcs[addr]
        s = FuncSig(name, "hmds", addr, thumb, self.read(addr, size))
        for off in range(0, size, 2):
            r = self.relocs.get(addr + off)
            if not r and not thumb and off % 4 == 0 and off + 4 <= size:
                # unrelocated ARM branch leaving the function (e.g. tail branch into another function)
                w = int.from_bytes(s.data[off:off + 4], "little")
                if ((w >> 25) & 7) == 5 and (w >> 28) != 0xF:
                    imm = w & 0xFFFFFF
                    if imm & 0x800000:
                        imm -= 1 << 24
                    to = addr + off + 8 + imm * 4
                    if not addr <= to < addr + size:
                        s.calls[off] = to
                continue
            if not r:
                continue
            kind, to = r
            if "call" in kind or "branch" in kind:
                s.calls[off] = to
            else:
                s.loads[off] = to
        return s

    def all_sigs(self):
        return [self.sig(a) for a in self.sorted_funcs]


# ---------------------------------------------------------------------------
class RefObj:
    """Functions of one reference ELF object."""

    def __init__(self, path: Path, label: str = None, stem: str = None):
        self.path = Path(path)
        self.label = label or self.path.name
        self.stem = stem or self.path.stem
        self.sigs = []
        with open(path, "rb") as fh:
            elf = ELFFile(fh)
            symtab = elf.get_section_by_name(".symtab")
            syms = list(symtab.iter_symbols())
            thumb_marks, data_marks = {}, {}
            for s in syms:
                if s.name in ("$t", "$a", "$d"):
                    (thumb_marks if s.name != "$d" else data_marks).setdefault(s["st_shndx"], []).append(
                        (s["st_value"], s.name))
            relocs = {}
            for sec in elf.iter_sections():
                if isinstance(sec, RelocationSection) and sec["sh_info"]:
                    d = relocs.setdefault(sec["sh_info"], {})
                    for r in sec.iter_relocations():
                        sym = symtab.get_symbol(r["r_info_sym"])
                        nm = sym.name
                        if not nm:  # section symbol
                            nm = elf.get_section(sym["st_shndx"]).name if isinstance(sym["st_shndx"], int) else "?"
                        if (sym.name and sym["st_info"]["bind"] == "STB_LOCAL"
                                and sym["st_info"]["type"] == "STT_FUNC"):
                            nm = f"{self.stem}:{nm}"  # static function: qualify with the object
                        d[r["r_offset"]] = (r["r_info_type"], nm, r.entry.get("r_addend", 0), sym)
            # function symbols (sizes may be 0 for some assembler output: derive from next symbol)
            by_sec = {}
            # hand-written asm (e.g. libsyscall) may only have untyped labels: accept global NOTYPE then
            has_func = any(s["st_info"]["type"] == "STT_FUNC" and not s.name.startswith("$") for s in syms)
            ok_types = ("STT_FUNC",) if has_func else ("STT_FUNC", "STT_NOTYPE")
            for s in syms:
                if s["st_info"]["type"] not in ok_types or s.name.startswith("$") or not s.name:
                    continue
                if s["st_info"]["type"] == "STT_NOTYPE" and s["st_info"]["bind"] != "STB_GLOBAL":
                    continue
                if not isinstance(s["st_shndx"], int):
                    continue
                by_sec.setdefault(s["st_shndx"], []).append(s)
            for shndx, lst in sorted(by_sec.items()):
                sec = elf.get_section(shndx)
                if sec["sh_type"] != "SHT_PROGBITS":
                    continue
                data = sec.data()
                starts = sorted({(x["st_value"] & ~1) for x in lst})
                seen = set()
                for s in sorted(lst, key=lambda x: x["st_value"]):
                    val = s["st_value"] & ~1
                    if (val, s.name) in seen:
                        continue
                    seen.add((val, s.name))
                    size = s["st_size"]
                    if not size:
                        nxt = [x for x in starts if x > val]
                        size = (nxt[0] if nxt else len(data)) - val
                    marks = [m for m in thumb_marks.get(shndx, []) if m[0] <= val]
                    thumb = bool(s["st_value"] & 1) or (bool(marks) and max(marks)[1] == "$t")
                    sig = FuncSig(s.name, self.label, val, thumb, data[val:val + size])
                    sig.local = s["st_info"]["bind"] == "STB_LOCAL"
                    sig.key = f"{self.stem}:{s.name}" if sig.local else s.name
                    for off, (typ, nm, add, sym) in relocs.get(shndx, {}).items():
                        if val <= off < val + size:
                            if typ in CALL_RELOCS:
                                sig.calls[off - val] = nm
                            else:
                                sig.loads[off - val] = nm if not add else f"{nm}+{add:#x}"
                    sig.section = sec.name
                    sig.index = len(self.sigs)
                    self.sigs.append(sig)


# ---------------------------------------------------------------------------
def _is_branch_word(w: int) -> bool:
    return ((w >> 25) & 7) == 5  # b/bl/blx(imm)


def compare_sigs(a: FuncSig, b: FuncSig, allow_size_diff=False):
    """Return (n_equal_units, n_units, exact). Units are 4-byte ARM words / 2-byte thumb halfwords."""
    if a.size != b.size and not allow_size_diff:
        return 0, max(a.size, b.size) // 4, False
    n = min(a.size, b.size)
    step = 2 if (a.thumb or b.thumb) else 4
    good = total = 0
    off = 0
    while off < n:
        width = step
        if step == 2 and (off in a.calls or off in b.calls):
            width = 4
        wa = a.data[off:off + width]
        wb = b.data[off:off + width]
        total += 1
        if off in a.calls or off in b.calls:
            if width == 4 and len(wa) == 4 and len(wb) == 4:
                if step == 4:
                    ia, ib = int.from_bytes(wa, "little"), int.from_bytes(wb, "little")
                    ok = _is_branch_word(ia) and _is_branch_word(ib) and (
                        (ia >> 28) == (ib >> 28) or (ia >> 28) == 0xF or (ib >> 28) == 0xF)
                else:
                    ok = True
            else:
                ok = False
        elif off in a.loads or off in b.loads:
            ok = len(wa) == len(wb)
        else:
            ok = wa == wb
        good += ok
        off += width
    if a.size != b.size:
        total += abs(a.size - b.size) // step
    return good, total, (good == total and a.size == b.size)


def hexaddr(a):
    return f"0x{a:08X}"
