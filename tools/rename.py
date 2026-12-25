"""Rename symbols everywhere: symbols.txt (all modules) plus whole-word references in src/,
libs/ and include/. Records each rename in config/<ver>/renames.txt so integration can replay it.

usage:
  python tools/rename.py OLD NEW [OLD NEW ...]      # rename and record
                                                    # (C++ function still spelled func_X in source: give the
                                                    # mangled pair and the source pair in one call)
  python tools/rename.py --add "NAME kind:data(any) addr:0x0218aa28" [--module main]
                                                    # add a new symbol (e.g. a vtable start) and record
  python tools/rename.py --replay FILE              # apply every line of FILE in order (idempotent):
                                                    #   `OLD NEW` renames, `+ MODULE SYMBOL-LINE` additions,
                                                    #   `fold NAME` removals
  python tools/rename.py --fold NAME                # drop a symbol that points inside another one (vtable+8
                                                    # once the vtable is defined in C++); relocs become
                                                    # BASE+offset, asm `dcd NAME` becomes `dcd BASE+0x..`

Use the exact linker name: for C++ functions that is the mangled name fmatch prints
(e.g. _ZN6NpcRef13GetFriendshipEv); for extern "C" functions and data the plain name.
"""
import argparse
import re
import sys
from pathlib import Path

from paths import REPO

IDENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
# Symbols dsd finds by name (ds-decomp lib/src/config/module.rs); renaming them breaks `dsd rom config`.
DSD_RESERVED = {"Entry", "main", "BuildInfo", "AutoloadCallback", "OverlaySignatures", "__FindExceptionTable"}
SRC_DIRS = ["src", "libs", "include"]
SRC_EXT = {".c", ".cpp", ".h", ".hpp", ".inc", ".s"}


def symbol_files(version: str) -> list[Path]:
    return sorted((REPO / "config" / version).rglob("symbols.txt"))


def final_mapping(pairs: list[tuple[str, str]]) -> dict:
    """Collapse ordered renames into old -> final name (a->b then b->c gives a->c and b->c)."""
    mapping = {}
    for o, n in pairs:
        for k, v in mapping.items():
            if v == o:
                mapping[k] = n
        mapping.setdefault(o, n)
    return {k: v for k, v in mapping.items() if k != v}


def self_mangled(old: str, new: str) -> bool:
    """new is the C++ mangled linker name of a function still spelled `old` in source
    (e.g. func_0209917c -> _Z13func_0209917cv): source code keeps `old`."""
    # Itanium mangling writes each name component as <length><name>
    return new.startswith("_Z") and f"{len(old)}{old}" in new


ASM_REF_LINE = re.compile(r"^\s*(?:b(?:l|lx)?(?:eq|ne|cs|cc|hs|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al)?|dcd)\s+[A-Za-z_]"
                          r"|^\s*(?:void \w+\(void\);|extern char \w+\[\];)\s*$")


_NAMESPACES = None


def namespaces() -> set:
    """Names of all namespaces declared in src/, libs/ and include/ (cached)."""
    global _NAMESPACES
    if _NAMESPACES is None:
        found = set()
        decl = re.compile(r"\bnamespace\s+([A-Za-z_]\w*)\s*\{")
        for d in SRC_DIRS:
            for f in (REPO / d).rglob("*") if (REPO / d).exists() else []:
                if f.suffix in SRC_EXT and f.is_file():
                    found.update(decl.findall(f.read_text(encoding="utf-8", errors="surrogateescape")))
        _NAMESPACES = found - {"std"}
    return _NAMESPACES


def rename_text(text: str, mapping: dict) -> str:
    """Whole-word renames in source text. Self-mangled renames only touch asm operands and the
    baseline's `void X(void);` / `extern char X[];` declarations (the linker name), never C/C++ code."""
    if not mapping:
        return text
    word = r"(?<![A-Za-z0-9_$.:])(?:{})(?![A-Za-z0-9_$])"  # not after `::`
    normal = {k: v for k, v in mapping.items() if not self_mangled(k, v)}
    mangled = {k: v for k, v in mapping.items() if self_mangled(k, v)}

    def pat(m):
        return re.compile(word.format("|".join(re.escape(k) for k in sorted(m, key=len, reverse=True))))

    pn = pat(normal) if normal else None
    pm = pat(mangled) if mangled else None
    # `ns::OLD` where ns is a namespace (namespace views such as vtfn::, palblend::): the
    # extern "C" declaration inside the namespace is renamed, so its qualified uses must be too
    pq = None
    if normal and "::" in text:
        ns = namespaces()
        if ns:
            pq = re.compile(r"(?<![A-Za-z0-9_$])((?:{})::)({})(?![A-Za-z0-9_$])".format(
                "|".join(re.escape(n) for n in sorted(ns, key=len, reverse=True)),
                "|".join(re.escape(k) for k in sorted(normal, key=len, reverse=True))))
    out = []
    for line in text.splitlines(keepends=True):
        cut = line.find("//")  # leave line comments alone
        code, comment = (line, "") if cut < 0 else (line[:cut], line[cut:])
        if pq:
            code = pq.sub(lambda m: m.group(1) + normal[m.group(2)], code)
        if pn:
            code = pn.sub(lambda m: normal[m.group(0)], code)
        if pm and ASM_REF_LINE.match(code):
            code = pm.sub(lambda m: mangled[m.group(0)], code)
        out.append(code + comment)
    return "".join(out)


def apply(pairs: list[tuple[str, str]], version: str) -> int:
    changed = 0
    mapping = final_mapping(pairs)
    if not mapping:
        return 0
    for f in symbol_files(version):
        lines = f.read_text().splitlines(keepends=True)
        out = []
        for line in lines:
            first = line.split(" ", 1)
            if first[0] in mapping and len(first) == 2:
                line = mapping[first[0]] + " " + first[1]
            out.append(line)
        if out != lines:
            f.write_text("".join(out), newline="\n")
            changed += 1
    for d in SRC_DIRS:
        for f in (REPO / d).rglob("*") if (REPO / d).exists() else []:
            if f.suffix not in SRC_EXT or not f.is_file():
                continue
            text = f.read_text(encoding="utf-8", errors="surrogateescape")
            new = rename_text(text, mapping)
            if new != text:
                f.write_text(new, encoding="utf-8", errors="surrogateescape", newline="\n")
                changed += 1
    return changed


def add_symbol(line: str, module: str, version: str, record: bool, quiet: bool = False) -> int:
    """Append a symbol line to a module's symbols.txt (no-op if the name exists). 0 = added."""
    name = line.split()[0]
    if not IDENT.match(name) or "addr:0x" not in line or "kind:" not in line:
        sys.exit(f"bad symbol line {line!r} (expected `NAME kind:... addr:0x...`)")
    cfg = REPO / "config" / version / "arm9"
    path = cfg / "symbols.txt" if module == "main" else cfg / module / "symbols.txt"
    text = path.read_text()
    if any(l.split(" ", 1)[0] == name for l in text.splitlines()):
        if not quiet:
            print(f"{name} already exists")
        return 1
    # a replay over an already-final symbols.txt: the symbol may exist under the name a later rename
    # gave it – same kind at the same address means it is there already
    addr = re.search(r"addr:(0x[0-9a-fA-F]+)", line).group(1).lower()
    kind = re.search(r"kind:(\w+)", line).group(1)
    for l in text.splitlines():
        m = re.search(r"kind:(\w+).*addr:(0x[0-9a-fA-F]+)", l)
        if m and m.group(1) == kind and m.group(2).lower() == addr:
            if not quiet:
                print(f"{name}: a {kind} symbol at {addr} exists already ({l.split()[0]})")
            return 1
    path.write_text(text.rstrip("\n") + "\n" + line.strip() + "\n", newline="\n")
    if record:
        with open(REPO / "config" / version / "renames.txt", "a", newline="\n") as f:
            f.write(f"+ {module} {line.strip()}\n")
        print(f"added {name}")
    return 0


def fold_symbol(name: str, version: str, record: bool, quiet: bool = False) -> int:
    """Remove a data symbol that points into the middle of another one (e.g. dsd's vtable+8 symbol
    once the vtable is defined in C++): relocations become `to:BASE add:OFFSET`, asm operands
    `dcd NAME` become `dcd BASE+0xOFFSET`. 0 = folded, 1 = nothing to do."""
    cfg = REPO / "config" / version / "arm9"
    path = cfg / "symbols.txt"
    lines = path.read_text().splitlines()
    entries = []
    for l in lines:
        m = re.match(r"(\S+) kind:(\w+).*addr:0x([0-9a-fA-F]+)", l)
        if m:
            entries.append((int(m.group(3), 16), m.group(1), m.group(2)))
    target = next((e for e in entries if e[1] == name), None)
    if target is None:
        if not quiet:
            print(f"{name} not in symbols.txt")
        return 1
    addr = target[0]
    below = [e for e in entries if e[0] < addr and e[2] in ("data", "bss") and e[1] != name]
    if not below:
        sys.exit(f"no symbol below {name} to fold into")
    base_addr, base, _ = max(below)
    off = addr - base_addr
    path.write_text("\n".join(l for l in lines if l.split(" ", 1)[0] != name) + "\n", newline="\n")
    for rel in cfg.rglob("relocs.txt"):
        text = rel.read_text()
        new = re.sub(rf"(kind:\S+ )to:0x{addr:08x}( module)", rf"\1to:0x{base_addr:08x} add:0x{off:x}\2", text)
        if new != text:
            rel.write_text(new, newline="\n")
    pat = re.compile(rf"(?<![A-Za-z0-9_$.:]){re.escape(name)}(?![A-Za-z0-9_$])")
    for d in SRC_DIRS:
        for f in (REPO / d).rglob("*") if (REPO / d).exists() else []:
            if f.suffix not in SRC_EXT or not f.is_file():
                continue
            text = f.read_text(encoding="utf-8", errors="surrogateescape")
            out = []
            for l in text.splitlines(keepends=True):
                if re.match(r"^\s*dcd\s", l):
                    l = pat.sub(f"{base}+0x{off:x}", l)
                elif re.match(rf"^\s*extern char {re.escape(name)}\[\];\s*$", l):
                    l = f"extern char {base}[];\n"
                elif pat.search(l.split("//")[0]):
                    print(f"{f.relative_to(REPO)}: C/C++ code still uses {name} -> use {base} + {off:#x}: {l.strip()}")
                out.append(l)
            new = "".join(out)
            if new != text:
                f.write_text(new, encoding="utf-8", errors="surrogateescape", newline="\n")
    if record:
        with open(REPO / "config" / version / "renames.txt", "a", newline="\n") as f:
            f.write(f"fold {name}\n")
        print(f"folded {name} into {base}+{off:#x}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*")
    ap.add_argument("--replay", type=Path)
    ap.add_argument("--add", metavar="SYMBOL_LINE", help="symbols.txt line of a new symbol")
    ap.add_argument("--fold", metavar="NAME", help="remove a symbol pointing inside another one")
    ap.add_argument("--module", default="main", choices=["main", "itcm", "dtcm"])
    ap.add_argument("--version", default="eur")
    a = ap.parse_args()

    if a.add:
        return add_symbol(a.add, a.module, a.version, record=True)
    if a.fold:
        return fold_symbol(a.fold, a.version, record=True)
    if a.replay:
        # renames and additions in log order; renames between additions are applied in one pass
        pairs, n_add, n_files = [], 0, 0
        for l in a.replay.read_text().splitlines():
            if not l.strip() or l.startswith("#"):
                continue
            if l.startswith("+ "):
                n_files += apply(pairs, a.version) if pairs else 0
                pairs = []
                _, module, line = l.split(" ", 2)
                n_add += add_symbol(line, module, a.version, record=False, quiet=True) == 0
            elif l.startswith("fold "):
                n_files += apply(pairs, a.version) if pairs else 0
                pairs = []
                fold_symbol(l.split()[1], a.version, record=False, quiet=True)
            else:
                pairs.append(tuple(l.split()[:2]))
        n_files += apply(pairs, a.version) if pairs else 0
        print(f"replayed renames/additions ({n_add} symbol(s) added), {n_files} file(s) changed")
        return 0
    else:
        if len(a.names) % 2:
            ap.error("give OLD NEW pairs")
        pairs = list(zip(a.names[::2], a.names[1::2]))
        record = True
    for o, n in pairs:
        if not IDENT.match(n):
            sys.exit(f"invalid name {n!r}")
        if o in DSD_RESERVED and not a.replay:
            sys.exit(f"{o} is a name dsd looks up (rom config/init); it must keep this name")
    existing = set()
    for f in symbol_files(a.version):
        existing |= {l.split(" ", 1)[0] for l in f.read_text().splitlines() if l.strip()}
    for o, n in pairs:
        if n in existing and o in existing:
            sys.exit(f"{n} already exists in symbols.txt")
        # the source spelling of a C++ function renamed in the same call (`_Z13func_0209e198j
        # _Z14Recipe_IsKnownj func_0209e198 Recipe_IsKnown`): the code keeps no symbol of its own
        companion = any(o2.startswith(f"_Z{len(o)}{o}") and n2.startswith(f"_Z{len(n)}{n}")
                        for o2, n2 in pairs)
        if o not in existing and not a.replay and not companion:
            sys.exit(f"{o} is not in symbols.txt")
    n_files = apply(pairs, a.version)
    if record:
        with open(REPO / "config" / a.version / "renames.txt", "a", newline="\n") as f:
            for o, n in pairs:
                f.write(f"{o} {n}\n")
    print(f"renamed {len(pairs)} symbol(s), {n_files} file(s) changed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
