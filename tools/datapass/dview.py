"""dview.py src/file.cpp: dump the file's data ranges (tu_split) with symbols, bytes and users."""
import re, sys, subprocess
from pathlib import Path
sys.path.insert(0, "tools")
from fmatch import Target

f = sys.argv[1]
tu = open("docs/tu_split_delinks.txt").read().split("\n")
i = tu.index(f + ":")
ranges = []
for line in tu[i + 1:]:
    if not line.strip():
        break
    p = line.split()
    if p[0] != ".text":
        ranges.append((p[0], int(p[1].split(":")[1], 16), int(p[2].split(":")[1], 16)))
syms = []
for line in open("config/eur/arm9/symbols.txt"):
    m = re.match(r"(\S+) kind:(\S+) addr:0x([0-9a-fA-F]+)", line)
    if m:
        syms.append((int(m.group(3), 16), m.group(1), m.group(2)))
syms.sort()
t = Target("eur")
srcfiles = [p for p in list(Path("src").rglob("*.cpp")) + list(Path("src").rglob("*.c")) + list(Path("include").rglob("*.h")) + list(Path("libs").rglob("*.c"))]
texts = {p: p.read_text(errors="replace") for p in srcfiles}
for kind, s, e in ranges:
    endsym = [x for x in syms if x[0] == e]
    print(f"== {kind} {s:08x}-{e:08x}" + ("" if endsym else f"   !! no symbol at end {e:08x} (rename.py --add)"))
    inr = [x for x in syms if s <= x[0] < e]
    bounds = [x[0] for x in inr] + [e]
    if not inr or inr[0][0] != s:
        bounds = [s] + bounds
        inr = [(s, "?", "")] + inr
    for (a, name, kind2), nxt in zip(inr, bounds[1:]):
        users = [str(p) for p, txt in texts.items() if re.search(r"\b" + re.escape(name) + r"\b", txt)]
        print(f"  {a:08x} {nxt - a:#5x} {name} {kind2}  users: {' '.join(users)}")
        if kind == ".bss":
            continue
        b = t.read(a, nxt - a)
        for o in range(0, len(b), 16):
            chunk = b[o:o + 16]
            words = " ".join(f"{int.from_bytes(chunk[k:k+4], 'little'):08x}" for k in range(0, len(chunk) - 3, 4))
            asc = "".join(chr(c) if 32 <= c < 127 else "." for c in chunk)
            nm = ""
            for k in range(0, len(chunk) - 3, 4):
                w = int.from_bytes(chunk[k:k+4], "little")
                if 0x02000000 <= w < 0x02400000:
                    n = t.name_of(w)
                    if n:
                        nm += f" [{w:08x}={n}]"
            print(f"     +{o:03x}: {words:36} {asc}{nm}")
