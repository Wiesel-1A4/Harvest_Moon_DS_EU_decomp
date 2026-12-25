"""Generate an "asm baseline" C++ source for an address range of .text.

Every original function becomes an `extern "C"` mwcc inline-asm function whose body is the
original machine code: plain words are emitted verbatim (`dcd 0x...` with the disassembly as a
comment) and only relocated words are symbolic (`bl func_x`, `b func_x`, `dcd data_y`), so the
linker resolves them. The result matches byte for byte by construction; decompiling means
replacing one asm function at a time with C++ (keep its `// 0xADDRESS` line).

Code not covered by any function symbol (dsd analysis gaps) is emitted as `asm void
gap_XXXXXXXX()` pseudo-functions so the layout stays exact.

usage: python tools/asm2c.py START END [-o out.cpp] [--version eur]
"""
import argparse
import bisect
import re
import sys
from pathlib import Path

from capstone import CS_ARCH_ARM, CS_MODE_ARM, CS_MODE_THUMB, Cs

sys.path.insert(0, str(Path(__file__).resolve().parent))
from fmatch import Target  # noqa: E402

IDENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
COND = ["eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le", "", ""]


class Converter:
    def __init__(self, tgt: Target):
        self.tgt = tgt
        self.md_arm = Cs(CS_ARCH_ARM, CS_MODE_ARM)
        self.md_thumb = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
        # all symbols sorted, to express reloc targets that point inside a symbol as sym+off
        self.sym_addrs = sorted(set(a for a, *_ in tgt.syms.values()))
        self.sym_at = {}
        for name, (addr, kind, mode, size) in tgt.syms.items():
            if addr not in self.sym_at or kind == "function":
                self.sym_at[addr] = (name, kind)
        self.decls = {}  # name -> "func" | "data"

    def symref(self, to: int, want_func: bool) -> str:
        if to in self.sym_at:
            name, kind = self.sym_at[to]
            self.decls.setdefault(name, "func" if kind == "function" or want_func else "data")
            return name
        i = bisect.bisect_right(self.sym_addrs, to) - 1
        base = self.sym_addrs[i]
        name, kind = self.sym_at[base]
        self.decls.setdefault(name, "func" if kind == "function" else "data")
        return f"{name}+0x{to - base:x}"

    def nameable(self, to: int) -> bool:
        i = bisect.bisect_right(self.sym_addrs, to) - 1
        name = self.sym_at[self.sym_addrs[i]][0] if i >= 0 else ""
        return bool(IDENT.match(name))

    def words(self, addr: int, size: int, thumb: bool) -> list[str]:
        out = []
        data = self.tgt.read(addr, size)
        md = self.md_thumb if thumb else self.md_arm
        off = 0
        while off < size:
            a = addr + off
            r = self.tgt.relocs.get(a)
            if thumb:
                if r and "call" in r[0]:
                    sym = self.symref(r[1], True)
                    op = "bl" if r[0] == "thumb_call" else "blx"
                    out.append(f"    {op} {sym}")
                    off += 4
                    continue
                if r and r[0] == "load" and off + 4 <= size and a % 4 == 0:
                    out.append(f"    dcd {self.symref(r[1], False)}")
                    off += 4
                    continue
                hw = int.from_bytes(data[off:off + 2], "little")
                out.append(f"    dch 0x{hw:04x}  // {self.dis(md, data[off:off + 2], a)}")
                off += 2
                continue
            w = int.from_bytes(data[off:off + 4], "little")
            if r and not self.nameable(r[1]):
                # e.g. dsd's `.L_xxx` labels for calls into the middle of a function: keep the raw
                # word (identical bytes as long as the layout is unchanged)
                out.append(f"    dcd 0x{w:08x}  // {self.dis(md, data[off:off + 4], a)} -> 0x{r[1]:08x}")
            elif r:
                kind, to = r
                cond = COND[w >> 28]
                if kind == "arm_call":
                    out.append(f"    bl{cond} {self.symref(to, True)}")
                elif kind == "arm_call_thumb":
                    # mwld turns bl -> thumb into blx (an explicit blx gets its opcode bits zeroed)
                    out.append(f"    bl {self.symref(to, True)}")
                elif kind == "arm_branch":
                    out.append(f"    b{cond} {self.symref(to, True)}")
                elif kind == "load":
                    out.append(f"    dcd {self.symref(to, False)}")
                else:
                    raise SystemExit(f"0x{a:08x}: unsupported relocation kind {kind}")
            else:
                out.append(f"    dcd 0x{w:08x}  // {self.dis(md, data[off:off + 4], a)}")
            off += 4
        return out

    @staticmethod
    def dis(md, b: bytes, a: int) -> str:
        i = next(md.disasm(b, a), None)
        return f"{i.mnemonic} {i.op_str}".strip() if i else "?"

    def gap_blocks(self, start: int, end: int) -> list:
        """Split bytes not covered by functions at every (data/label) symbol, so names like
        BuildInfo still exist in the object."""
        cuts = sorted(a for a in self.sym_at if start < a < end and IDENT.match(self.sym_at[a][0]))
        out = []
        for s, e in zip([start] + cuts, cuts + [end]):
            name = self.sym_at[s][0] if s in self.sym_at and IDENT.match(self.sym_at[s][0]) else f"gap_{s:08x}"
            out.append((s, name, "arm", e - s, True))
        return out

    def convert(self, start: int, end: int, cpp: bool = True) -> str:
        funcs = sorted((a, v) for a, v in self.tgt.funcs.items() if start <= a < end)
        blocks, pos = [], start
        for a, (name, mode, size) in funcs + [(end, (None, None, 0))]:
            if a > pos:
                blocks += self.gap_blocks(pos, a)
            if name is not None:
                blocks.append((a, name, mode, size, False))
                pos = a + size
        if pos > end:
            raise SystemExit(f"function at 0x{funcs[-1][0]:08x} extends past range end 0x{end:08x}")

        bodies = []
        defined = set()
        for a, name, mode, size, is_gap in blocks:
            thumb = mode == "thumb"
            body = self.words(a, size, thumb)
            lines = [f"// 0x{a:08x}" + ("  (not a function: dsd analysis gap)" if is_gap else "")]
            if thumb:
                lines.append("#pragma thumb on")
            lines.append(f"asm void {name}(void) {{")
            lines.append("    nofralloc")
            lines += body
            lines.append("}")
            if thumb:
                lines.append("#pragma thumb off")
            bodies.append("\n".join(lines))
            defined.add(name)

        # Declare everything referenced, including functions defined later in this file:
        # the inline assembler rejects forward references to undeclared names.
        decl_lines = []
        for name in sorted(self.decls):
            if name in defined or self.decls[name] == "func":
                decl_lines.append(f"void {name}(void);")
            else:
                decl_lines.append(f"extern char {name}[];")
        header = [
            "// Asm baseline generated by tools/asm2c.py: each function is the original machine code.",
            "// Decompile by replacing an `asm` function with C/C++ (keep its `// 0xADDRESS` comment);",
            "// check with `python tools/fmatch.py <this file>` and `python tools/build.py`.",
            "",
        ]
        if not cpp:
            return "\n".join(header + decl_lines + [""] + ["\n\n".join(bodies), ""])
        return "\n".join(header + ['extern "C" {', ""] + decl_lines + [""] +
                         ["\n\n".join(bodies), "", '}  // extern "C"', ""])


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("start")
    ap.add_argument("end")
    ap.add_argument("-o", "--out", type=Path)
    ap.add_argument("--version", default="eur")
    a = ap.parse_args()
    cpp = not (a.out and a.out.suffix == ".c")
    text = Converter(Target(a.version)).convert(int(a.start, 16), int(a.end, 16), cpp)
    if a.out:
        a.out.parent.mkdir(parents=True, exist_ok=True)
        a.out.write_text(text, encoding="utf-8", newline="\n")
    else:
        sys.stdout.write(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
