"""typed.py FILE [SYM=TYPE ...] [--types TSV] [--dry]: write the raw tables of a data pass with real fields.

The generated data passes (autoall.py) define tables as `u32 x[] = { 0x04020300, ... }`. This tool
rewrites every raw definition (u32/u16/u8/void * arrays, DpBytesN) of the file whose type is known as
`T x[] = { { field, field }, ... }`. The type comes from, in this order:
  1. SYM=TYPE on the command line (TYPE like `u8`, `s16[24]`, `FishRates`, `u8[7][5]`, `const char *`),
  2. the declaration of the symbol in the file's code part (`extern const FishRates x[];`),
  3. a column file (--types): tab-separated with the symbol, type and length columns named
     `suggested name`/`symbol`, `type`, `length`.
Struct layouts are read from the file itself and include/ (plain members, arrays, pointers, nested
structs, bit fields; a struct with unions or methods is refused).

Byte tables become U8Table<N> / S8Table<N> (include/game/data_table.h). After the rewrite the file is
compiled and compared like tools/dmatch.py; tables that break the layout get their raw form back.

A symbol named on the command line is rewritten whatever its definition looks like now (retype):
    python tools/datapass/typed.py src/x.cpp s_Foo=FooEntry s_Bar=u8[7][5]
To cut a table in two, add a symbol at the cut first (tools/rename.py --add "NAME kind:data(any)
addr:0x...") and retype the first half: symbols inside the old extent get definitions of their own
(types from the command line, else u32/u16/bytes).
"""
import argparse
import bisect
import csv
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, "tools")
from fmatch import Target  # noqa: E402

BASE = {"u8": (1, 0), "s8": (1, 1), "char": (1, 1), "u16": (2, 0), "s16": (2, 1), "u32": (4, 0), "s32": (4, 1),
        "int": (4, 1), "BOOL": (4, 1), "fx32": (4, 1), "fx16": (2, 1), "bool": (1, 0), "unsigned int": (4, 0),
        "unsigned short": (2, 0), "short": (2, 1), "unsigned char": (1, 0), "signed char": (1, 1)}
HEXNAME = re.compile(r"(Id|Ids|^id|^item|Items|^map|[Ff]lags?|^text|[Tt]extIds?|[Cc]olou?rs?|[Pp]atch(es)?|[Tt]iles|^tile|^attr|[Ss]cript|^event|^entity|^npc)$")


class Refuse(Exception):
    pass


class Types:
    def __init__(self, texts):
        self.src = {}
        for t in texts:
            t = re.sub(r"/\*.*?\*/", " ", t, flags=re.S)
            t = re.sub(r"//[^\n]*", " ", t)
            for m in re.finditer(r"\bstruct\s+(\w+)\s*\{", t):
                self.src.setdefault(m[1], self._body(t, m.end()))
            for m in re.finditer(r"\btypedef\s+struct\s*\w*\s*\{", t):
                b = self._body(t, m.end())
                n = re.match(r"\s*(\w+)\s*;", t[m.end() + len(b) + 1:])
                if n:
                    self.src.setdefault(n[1], b)
        self.cache = {}

    @staticmethod
    def _body(t, i):
        d, j = 1, i
        while d:
            d += {"{": 1, "}": -1}.get(t[j], 0)
            j += 1
        return t[i:j - 1]

    def layout(self, name):
        """(size, align, [(offset, member name, type, dims)])"""
        if name in self.cache:
            return self.cache[name]
        if name not in self.src:
            raise Refuse(f"unknown type {name}")
        body = self.src[name]
        if "{" in body or "(" in body:
            raise Refuse(f"{name}: unions or functions")
        off, al, out = 0, 1, []
        unit = None  # open bit-field unit: (offset, size, next bit)
        for d in body.split(";"):
            d = " ".join(d.split())
            if not d:
                continue
            m = re.match(r"(?:(?:const|struct|volatile|enum)\s+)*((?:unsigned |signed )?\w+)\s*(?:const\s*)?(.*)$", d)
            if ":" in d:
                s, _ = self.size(m[1])
                for dec in m[2].split(","):
                    b = re.match(r"\s*(\w*)\s*:\s*(\d+)\s*$", dec)
                    if not b:
                        raise Refuse(f"{name}: cannot read `{d}`")
                    w = int(b[2])
                    if unit is None or unit[1] != s or unit[2] + w > 8 * s:
                        off = (off + s - 1) // s * s
                        unit = (off, s, 0)
                        off += s
                    if b[1]:
                        out.append((unit[0], b[1], (m[1], unit[2], w), []))
                    unit = (unit[0], s, unit[2] + w)
                    al = max(al, s)
                continue
            unit = None
            for dec in m[2].split(","):
                p = re.match(r"\s*(\**)\s*(?:const\s+)?(\w+)\s*((?:\[\s*\w+\s*\])*)\s*$", dec)
                if not p:
                    raise Refuse(f"{name}: cannot read `{d}`")
                ty = m[1] + (" " + p[1] if p[1] else "")
                if p[1] and re.match(r"const\b", d):
                    ty = "const " + ty
                dims = [int(x, 0) for x in re.findall(r"\[\s*(\w+)\s*\]", p[3])]
                s, a = self.size(ty)
                off = (off + a - 1) // a * a
                out.append((off, p[2], ty, dims))
                n = 1
                for x in dims:
                    n *= x
                off += s * n
                al = max(al, a)
        self.cache[name] = ((off + al - 1) // al * al, al, out)
        return self.cache[name]

    def size(self, ty):
        if ty.endswith("*"):
            return 4, 4
        if ty in BASE:
            return BASE[ty][0], BASE[ty][0]
        s, a, _ = self.layout(ty)
        return s, a


class Emit:
    def __init__(self, tgt, types, local):
        self.t, self.types, self.local = tgt, types, local  # local: names defined in the block -> C type
        self.used = set()
        self.syms = sorted((v[0], n, v[1] if len(v) > 1 else "") for n, v in tgt.syms.items())
        self.addrs = [s[0] for s in self.syms]

    def ptr(self, a, ty):
        w = int.from_bytes(self.t.read(a, 4), "little")
        r = self.t.relocs.get(a)
        if r is None:
            return "NULL" if w == 0 else f"({ty})0x{w:x}"
        to = r[1]
        name = self.t.name_of(to)
        off = 0
        if name.startswith("0x"):
            i = bisect.bisect_right(self.addrs, to) - 1
            off, name = to - self.syms[i][0], self.syms[i][1]
        self.used.add(name)
        if off:
            return f"({ty})((char *){name} + {off:#x})"
        have = self.local.get(name)
        ro = 0x02147c3c <= to < 0x02174660      # .rodata: const, needs a cast for a plain pointer
        if have and re.sub(r"\bconst\b|\s", "", have) == re.sub(r"\bconst\b|\s|\*$", "", ty) and (not ro or "const" in ty):
            return name
        return f"({ty}){name}"

    def num(self, a, ty):
        if isinstance(ty, tuple):
            ty, bit, w = ty
            v = self.num(a, ty) >> bit & ((1 << w) - 1)
            return v - (1 << w) if BASE[ty][1] and v >> (w - 1) else v
        s, sg = BASE[ty]
        return int.from_bytes(self.t.read(a, s), "little", signed=bool(sg))

    def leaves(self, ty, dims, a, path):
        """nested lists of (path, value | text)"""
        if dims:
            n, rest = dims[0], dims[1:]
            s, _ = self.types.size(ty)
            for x in rest:
                s *= x
            return [self.leaves(ty, rest, a + i * s, path) for i in range(n)]
        if isinstance(ty, tuple):
            return (path, self.num(a, ty))
        if ty.endswith("*"):
            return (path, self.ptr(a, ty))
        if ty in BASE:
            if BASE[ty][0] == 4 and a in self.t.relocs:     # an address in an integer member stays an address
                return (path, self.ptr(a, ty))
            return (path, self.num(a, ty))
        return [self.leaves(t2, d2, a + o, path + "." + n) for o, n, t2, d2 in self.types.layout(ty)[2]]

    @staticmethod
    def flat(x):
        return [x] if isinstance(x, tuple) else [z for y in x for z in Emit.flat(y)]

    def table(self, ty, dims, a, name):
        tree = self.leaves(ty, dims, a, "")
        # one number style per member
        by = {}
        for p, v in self.flat(tree):
            if isinstance(v, int):
                by.setdefault(p, []).append(v)
        style = {}
        for p, vs in by.items():
            leaf = p.rsplit(".", 1)[-1] or name
            big = max(abs(v) for v in vs)
            hexed = (HEXNAME.search(leaf) and not leaf.startswith(("num", "n_", "count")) and big > 9 and p != "") or (p == "" and re.search(r"(Ids|Items|Flags|Colou?rs|Texts)(_\w+)?$", name))
            style[p] = "x" if (hexed and min(vs) >= 0) or big >= 10_000_000 else "d"

        def txt(l):
            p, v = l
            if not isinstance(v, int):
                return v
            if style[p] == "x" and v >= 0:
                return f"0x{v:0{max(2, (max(map(abs, by[p])).bit_length() + 3) // 4)}X}" if v > 9 or max(by[p]) > 9 else str(v)
            return str(v)

        def inner(x):
            return txt(x) if isinstance(x, tuple) else "{ " + ", ".join(inner(y) for y in x) + " }"
        if isinstance(tree, tuple):
            return txt(tree)
        if not any(isinstance(y, list) for y in tree):      # plain array (or a single struct)
            cells = [txt(y) for y in tree]
            if dims and len({p for p, _ in tree}) == 1:
                w = max(map(len, cells))
                per = max(1, min(16 if w <= 5 else 12, 100 // (w + 2)))
                for k in (dims[-1],):
                    if len(dims) > 1 and k <= per:
                        per = k
                return "{\n" + "".join("    " + ", ".join(c.rjust(w) for c in cells[i:i + per]) + ",\n"
                                       for i in range(0, len(cells), per)) + "}"
            return "{ " + ", ".join(cells) + " }"
        rows = [[inner(y) for y in r] if isinstance(r, list) else [txt(r)] for r in tree]
        if len({len(r) for r in rows}) == 1 and all(len(r) <= 20 for r in rows):
            w = [max(len(r[i]) for r in rows) for i in range(len(rows[0]))]
            rows = [[(c + ("," if i < len(r) - 1 else "")).ljust(w[i] + 1) if not re.match(r"-?(0x)?[0-9A-F]+$", c)
                     else c.rjust(w[i]) + ("," if i < len(r) - 1 else "") for i, c in enumerate(r)] for r in rows]
            lines = ["{ " + " ".join(r).rstrip() + " }," for r in rows]
            if max(map(len, lines)) <= 150:
                return "{\n" + "".join("    " + l + "\n" for l in lines) + "}"
        return "{\n" + "".join("    " + inner(r) + ",\n" for r in tree) + "}"


def text_of(b):
    """b as C string literals (one per NUL-terminated string), or None if it is no text. The last NUL
    is the literal's own."""
    if not b or b[-1] or not b[0] or sum(32 <= c < 127 for c in b) * 2 < len(b.rstrip(b"\0")) or not b.strip(b"\0"):
        return None
    out, cur, hexed = [], "", False
    for i, c in enumerate(b[:-1]):
        if c == 0:
            cur += "\\0"
            if b[i + 1]:
                out.append(cur)
                cur = ""
            hexed = False
            continue
        ch = chr(c)
        if 32 <= c < 127:
            if hexed and ch in "0123456789abcdefABCDEF":
                cur += '" "'
            cur += "\\" + ch if ch in '"\\' else ch
            hexed = False
        elif c in (9, 10):
            cur += {9: "\\t", 10: "\\n"}[c]
            hexed = False
        else:
            cur += f"\\x{c:02x}"
            hexed = True
    out.append(cur)
    out = [re.sub(r"\\0(?=[0-7])", '\\\\0" "', x) for x in out if x]
    return "\n        ".join(f'"{x}"' for x in out)


RAW = re.compile(r"^(?P<ext>extern )?(?P<const>const )?(?P<ty>u32|u16|u8|void \*const |void \*|DpBytes\d+)\s*(?P<name>\w+)"
                 r"(?P<dim>\[\])? = \{.*?^\};\n", re.M | re.S)


def find_def(block, name):
    """the definition of `name` in the block (any form), as a match object"""
    return re.search(rf"^(?:extern )?(?:const )?[A-Za-z_][\w<> ]*?[ *]+(?:const )?{re.escape(name)}(?:\[\w*\])* = "
                     rf"(?:\{{\n.*?^\}}(?: \}})?;|\{{ \{{\n.*?^\}} \}};|[^\n]*;(?=\n)|[^\n]*\n(?:        \"[^\n]*\n)*?        \"[^\n]*;(?=\n))\n",
                     block, re.M | re.S)


def raw_def(tgt, syms, a, e, const):
    """raw definition of the bytes [a, e) under its symbol name"""
    n, b, c = syms[a], tgt.read(a, e - a), "extern const " if const else ""
    if a % 4 == 0 and len(b) % 4 == 0:
        return f"{c}u32 {n}[] = {{\n    " + ", ".join(f"0x{int.from_bytes(b[i:i + 4], 'little'):08x}" for i in range(0, len(b), 4)) + ",\n};\n"
    if a % 2 == 0 and len(b) % 2 == 0:
        return f"{c}u16 {n}[] = {{\n    " + ", ".join(f"0x{int.from_bytes(b[i:i + 2], 'little'):04x}" for i in range(0, len(b), 2)) + ",\n};\n"
    return f"{c}U8Table<{len(b)}> {n} = {{ {{\n    " + ", ".join(map(str, b)) + ",\n} };\n"


def parse_type(s):
    s = s.strip()
    dims = [int(x, 0) if x else None for x in re.findall(r"\[\s*(\w*)\s*\]", s)]
    return re.sub(r"\s*\[.*", "", s).strip(), dims


def dmatch(path):
    r = subprocess.run([sys.executable, "tools/dmatch.py", path], capture_output=True, text=True)
    return r.returncode == 0, r.stdout + r.stderr


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file")
    ap.add_argument("types", nargs="*")
    ap.add_argument("--types", dest="tsv")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--adds", help="append new symbol lines to this file instead of running rename.py --add")
    a = ap.parse_args()
    p = Path(a.file)
    src = p.read_text(encoding="utf-8", errors="surrogateescape")
    cut = src.find("namespace dp_def {")
    if cut < 0:
        sys.exit("no dp_def block (run tools/datapass/autoall.py first)")
    code, block = src[:cut], src[cut:]
    tgt = Target("eur")
    types = Types([code] + [f.read_text(encoding="utf-8", errors="replace") for f in sorted(Path("include").rglob("*.h"))])
    want = dict(x.split("=", 1) for x in a.types)
    tsv = {}
    if a.tsv:
        for r in csv.DictReader(open(a.tsv, encoding="utf-8"), delimiter="\t", quoting=csv.QUOTE_NONE):
            if r["type"] and r["type"] != "?":
                tsv[int(r["address"], 16)] = (r["type"], r["length"] or "")
    # retype: bring the named definitions back to raw form, cut at the symbols inside them
    if want:
        by_addr = {v[0]: k for k, v in sorted(tgt.syms.items(), reverse=True)}
        defined = sorted(tgt.syms[n][0] for n in set(re.findall(r"\b(\w+)(?:\[\w*\])* = ", block)) if n in tgt.syms)
        ends = [int(x, 16) for f in ("config/eur/arm9/delinks.txt", "docs/tu_split_delinks.txt")
                for x in re.findall(r"start:0x\w+ end:0x(\w+)", re.search(rf"^{re.escape(a.file)}:\n((?:[ \t]+[^\n]*\n?)*)",
                                                                       open(f).read(), re.M)[1])]
        for n in list(want):
            if n not in tgt.syms:
                sys.exit(f"{n} is not in symbols.txt")
            m = find_def(block, n)
            if m is None:
                continue
            ad = tgt.syms[n][0]
            end = min(x for x in defined + ends if x > ad)
            cuts = sorted(x for x in by_addr if ad <= x < end)
            const = bool(re.match(r"extern const |const |extern \w+ \*\s*const|extern void \*const", m[0]))
            if any(ad <= f < end for f in tgt.relocs):
                const_txt = "const " if const else ""
                txt = "".join(("extern " if const else "") + f"void *{const_txt}{by_addr[x]}[] = {{\n    "
                              + ", ".join(["NULL"] * ((y - x) // 4)) + ",\n};\n" for x, y in zip(cuts, cuts[1:] + [end]))
            else:
                txt = "".join(raw_def(tgt, by_addr, x, y, const) for x, y in zip(cuts, cuts[1:] + [end]))
            block = block[:m.start()] + txt + block[m.end():]
            for x in cuts[1:]:
                want.setdefault(by_addr[x], "")
        only = set(want)
    else:
        only = None
    code_nc = re.sub(r"//[^\n]*", "", re.sub(r"/\*.*?\*/", " ", code, flags=re.S))
    decl = {}
    for m in re.finditer(r"^\s*extern\s+(?:\"C\"\s+)?((?:const\s+)?(?:struct\s+)?\w+(?:\s+(?:int|char|short))?(?:\s*\*+)?(?:\s*const)?)\s*"
                         r"(\w+)\s*((?:\[[^\]]*\])*)\s*;", code_nc, re.M):
        decl.setdefault(m[2], (m[1], m[3]))
    addrs = sorted(v[0] for v in tgt.syms.values())
    local = {m["name"]: m["ty"].strip() for m in RAW.finditer(block)}
    local.update({m[1]: "char" for m in re.finditer(r"\bchar (\w+)\[\]", block)})
    em = Emit(tgt, types, local)
    done, skipped, edits = [], [], []

    def templates_at(b):
        """offset of a MenuTemplates block at the end of b, else -1 (its entries are permuted per file)"""
        w = [int.from_bytes(b[i:i + 4], "little") for i in range(0, len(b) - 3, 4)][-61:]
        nz = {i: v for i, v in enumerate(w) if v}
        win, scr = [1, 8, 15], [21, 29, 37, 45, 53]
        ok = (len(w) == 61 and set(nz) == set(win + scr) and sorted(nz[i] for i in win) == [2, 3, 4]
              and sorted(nz[i] for i in scr) == [2, 3, 4, 5, 6])
        return len(b) - 244 if ok else -1

    added = []
    for m in RAW.finditer(block):
        name = m["name"]
        if only is not None and name not in only:
            continue
        ad = tgt.syms[name][0]
        size = addrs[bisect.bisect_right(addrs, ad)] - ad
        raw_n = len(re.findall(r"0x[0-9a-fA-F]+|\(void \*\)|NULL|\b\d+\b", m[0].split("=", 1)[1]))
        rsize = {"u32": 4, "u16": 2, "u8": 1}.get(m["ty"].strip(), 4) * raw_n
        if m["ty"].startswith("DpBytes"):
            rsize = int(m["ty"][7:])
        elif m["ty"].startswith("void"):
            rsize = 4 * raw_n if "((char" not in m[0] else size
        size = rsize if m["ty"].strip() in ("u32", "u16", "u8") else min(size, rsize) or size
        tail = ""
        k = templates_at(tgt.read(ad, size)) if (ad + size) % 4 == 0 else -1
        if k >= 0:
            o = ad + k
            c3 = [int.from_bytes(tgt.read(o + 28 * i + 4, 4), "little") for i in range(3)]
            c5 = [int.from_bytes(tgt.read(o + 84 + 32 * i, 4), "little") for i in range(5)]
            nm = name if k == 0 else f"s_MenuTemplates_{o:08x}"
            tail = (f"extern const MenuTemplates {nm} = {{ {{ " + ", ".join(f"{{ 0, {c} }}" for c in c3)
                    + " }, { " + ", ".join(f"{{ {c} }}" for c in c5) + " } };\n")
            if k == 0:
                edits.append((m[0], tail, name))
                continue
            added.append((nm, o))
            size = k
        got = None
        if want.get(name):
            got = want[name]
        elif name in decl and re.sub(r"const|\s", "", decl[name][0]) not in ("char", "void*", "void"):
            got = re.sub(r"^const\s+(?!.*\*)", "", decl[name][0]) + re.sub(r"\[\s*[A-Za-z_]\w*[^\]]*\]", "[]", decl[name][1])
        elif ad in tsv:
            got = tsv[ad][0] + (tsv[ad][1] if tsv[ad][1].count("[") > 1 else "[]" if tsv[ad][1] else "")
        if got is None or got.startswith("void"):
            skipped.append((name, "type not known"))
            continue
        ty, dims = parse_type(got.replace("struct ", ""))
        ty = re.sub(r"\s*\*\s*const$", " *", ty)
        ty = re.sub(r"\s*(\*+)$", r" \1", ty)
        try:
            es, _ = types.size(ty)
            n = 1
            for x in dims[1:]:
                n *= x or 1
            if not dims and size == es:
                dims = []
            else:
                rem = size % (es * n)
                if 0 < rem < 4 and size > rem and not any(tgt.read(ad + size - rem, rem)) and not tail:
                    size -= rem     # alignment padding
                if size % (es * n):
                    raise Refuse(f"{size} bytes are no multiple of {ty} ({es * n})")
                dims = [size // (es * n)] + dims[1:]
            body = em.table(ty, dims, ad, name)
        except (Refuse, KeyError, IndexError) as e:
            skipped.append((name, str(e)))
            if not tail:
                continue
            ty, dims = "u32" if size % 4 == 0 else "u16", [size // (4 if size % 4 == 0 else 2)]
            body = em.table(ty, dims, ad, name)
            es, n = types.size(ty)[0], 1
        c = "extern const " if m["const"] or "*const" in m["ty"] else ""
        if ty.startswith("const ") and ty.endswith("*") and c:
            pre = f"extern {ty}const "
        else:
            pre = c + ty + ("" if ty.endswith("*") else " ")
        if ty in ("u8", "s8", "char", "bool") and dims:
            tot = es * n * dims[0]
            s = text_of(tgt.read(ad, tot)) if ty in ("char", "u8") else None
            new = f"{c}CharTable<{tot}> {name} = {{ {s} }};\n" if s else \
                  f"{c}{'S8' if ty == 's8' else 'U8'}Table<{tot}> {name} = {{ {body} }};\n"
            if len(dims) > 1 and not s:
                if ty == "s8" or len(dims) > 3:
                    skipped.append((name, "no table struct for this shape in data_table.h"))
                    continue
                new = f"{c}U8Table{len(dims)}<{', '.join(map(str, dims))}> {name} = {{ {body} }};\n"
        else:
            new = pre + name + "".join("[]" if i == 0 else f"[{x}]" for i, x in enumerate(dims)) + f" = {body};\n"
        if new + tail != m[0]:
            edits.append((m[0], new + tail, name))
    out = block
    for old, new, name in edits:
        out = out.replace(old, new, 1)
    if a.dry:
        print("\n".join(e[1] for e in edits)); print("skipped:", skipped)
        return 0

    def finish(b):
        c = code
        if re.search(r"[US]8Table\d?<|CharTable<|MenuTemplates ", b) and "game/data_table.h" not in c:
            incs = list(re.finditer(r'^#include "[^"]+"\n', c, re.M))
            k = incs[-1].end() if incs else 0
            c = c[:k] + ('' if incs else '#include "types.h"\n') + '#include "game/data_table.h"\n' + c[k:]
        for n in re.findall(r"struct (DpBytes\d+) ", b):
            if len(re.findall(rf"\b{n}\b", b)) == 1:
                b = re.sub(rf"^struct {n} [^\n]*\n", "", b, flags=re.M)
        # forward declarations follow the new types
        for old, new, name in edits:
            if new in b:
                head = new.split(" = ")[0]
                b = re.sub(rf"^extern (?!.* = )[^\n=]*\b{name}(\[\])*;\n", (head if head.startswith("extern") else "extern " + head) + ";\n", b, flags=re.M)
        for name in re.findall(r"^(?:extern )?(?:const )?(?:[US]8|Char)Table\d?<[\d, ]+> (\w+) = ", b, re.M):
            b = re.sub(rf"(?<=[ (*)]){name}(?=[,)]| \}})", "&" + name, b)
        return c + b
    p.write_text(finish(out), encoding="utf-8", errors="surrogateescape", newline="\n")
    ok, log = dmatch(a.file)
    if not ok:
        # keep what still matches: halve the set until the bad ones stand alone
        good = block

        def attempt(part):
            nonlocal good
            out = good
            for old, new, _ in part:
                out = out.replace(old, new, 1)
            p.write_text(finish(out), encoding="utf-8", errors="surrogateescape", newline="\n")
            k, lg = dmatch(a.file)
            if k:
                good = out
                done.extend(e[2] for e in part)
            elif len(part) == 1:
                skipped.append((part[0][2], "does not match: " + (lg.strip().splitlines() or ["?"])[-1][:110]))
            else:
                attempt(part[:len(part) // 2])
                attempt(part[len(part) // 2:])
        p.write_text(src, encoding="utf-8", errors="surrogateescape", newline="\n")
        if want or dmatch(a.file)[0]:
            for half in (edits[:len(edits) // 2], edits[len(edits) // 2:]):
                if half:
                    attempt(half)
        else:
            print("the file does not match before the rewrite:", dmatch(a.file)[1].strip()[-400:])
        p.write_text(finish(good) if done else src, encoding="utf-8", errors="surrogateescape", newline="\n")
        ok, log = dmatch(a.file)
    else:
        done = [e[2] for e in edits]
    final = p.read_text(encoding="utf-8", errors="surrogateescape")
    for nm, o in added:
        if f" {nm} =" in final and a.adds:
            with open(a.adds, "a") as f:
                f.write(f"{nm} kind:data(any) addr:0x{o:08x}\n")
        elif f" {nm} =" in final:
            subprocess.run([sys.executable, "tools/rename.py", "--add", f"{nm} kind:data(any) addr:0x{o:08x}"], capture_output=True)
    print(f"{a.file}: {len(done)} typed, {len(skipped)} left raw, dmatch {'OK' if ok else 'FAILED'}")
    for s in skipped:
        print("   left:", *s)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
