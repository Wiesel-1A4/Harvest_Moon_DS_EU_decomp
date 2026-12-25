"""autorodata.py FILE: define the file's .rodata (only range) from `extern const <int type> data_X[...]`
declarations: each dsd symbol in the range becomes a definition after the functions with the ROM
values; unreferenced 4-aligned gaps become static const u32 arrays."""
import re, sys, glob
sys.path.insert(0, "tools")
from fmatch import Target
t = Target("eur")
path = sys.argv[1]
tu = open("docs/tu_split_delinks.txt").read().split("\n")
i = tu.index(path + ":")
rng = None
for line in tu[i + 1:]:
    if not line.strip():
        break
    p = line.split()
    if p[0] == ".rodata":
        rng = (int(p[1].split(":")[1], 16), int(p[2].split(":")[1], 16))
    elif p[0] != ".text" and "--rodata-only" not in sys.argv:
        sys.exit("has other data kinds (--rodata-only: define only the .rodata)")
s, e = rng
src = open(path).read()
alltext = ""
for g in ("src/**/*.cpp", "src/**/*.c", "include/**/*.h"):
    for fn in glob.glob(g, recursive=True):
        if fn.replace("\\", "/") != path:
            alltext += open(fn, errors="replace").read()
syms = []
for line in open("config/eur/arm9/symbols.txt"):
    m = re.match(r"(\S+) kind:\S+ addr:0x([0-9a-fA-F]+)", line)
    if m and s <= int(m.group(2), 16) < e:
        syms.append((int(m.group(2), 16), m.group(1)))
syms.sort()
LINK = '' if path.endswith('.c') else 'extern "C" '  # [DP2] C library files
SIZES = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "int": 4, "fx16": 2, "fx32": 4, "unsigned short": 2, "unsigned char": 1}
bounds = [a for a, _ in syms] + [e]
out = []
pos = s
for (a, sym), nxt in zip(syms, bounds[1:]):
    if a != pos:
        if pos % 4 or (a - pos) % 4:
            sys.exit("unaligned gap at %08x" % pos)
        words = [int.from_bytes(t.read(x, 4), "little") for x in range(pos, a, 4)]
        out.append("static const u32 s_unk%08x[] = {%s};  /* not referenced */" % (pos, ", ".join("0x%x" % w for w in words)))
    m = re.search(r"^extern (?:\"C\" )?const (u8|s8|u16|s16|u32|s32|int|fx16|fx32|unsigned short|unsigned char) %s(\[[^\]]*\])+;(.*)$" % sym, src, re.M)
    if not m:
        if re.search(r"\b%s\b" % sym, src + alltext):
            sys.exit("symbol used but not as a plain const int array here: " + sym)
        # unreferenced object: words
        if a % 4 or (nxt - a) % 4:
            sys.exit("unreferenced unaligned object " + sym)
        words = [int.from_bytes(t.read(x, 4), "little") for x in range(a, nxt, 4)]
        out.append("static const u32 s_unk%08x[] = {%s};  /* not referenced */" % (a, ", ".join("0x%x" % w for w in words)))
        pos = nxt
        continue
    ty = m.group(1)
    dims = re.findall(r"\[([^\]]*)\]", m.group(0).split(sym, 1)[1])
    sz = SIZES[ty]
    size = nxt - a
    # trailing padding: keep only whole elements up to the next symbol, drop zero padding at the end
    n = size // sz
    vals = [int.from_bytes(t.read(a + k * sz, sz), "little", signed=not ty.startswith("u")) for k in range(n)]
    inner = 1
    for d in dims[1:]:
        inner *= int(d, 0)
    if dims[0].strip():
        want = int(dims[0], 0) * inner
        if want > n:
            sys.exit("declared size larger than the object: " + sym)
        if any(vals[want:]) :
            sys.exit("non-zero bytes after the declared array " + sym)
        vals = vals[:want]
    else:
        while len(vals) > 1 and vals[-1] == 0 and (len(vals) - 1) * sz >= size - 3 and (len(vals) - 1) % inner == 0:
            vals.pop()
    def lit(v):
        return ("0x%x" % v) if v > 9 else str(v)
    if inner > 1:
        rows = ["{" + ", ".join(lit(v) for v in vals[q:q + inner]) + "}" for q in range(0, len(vals), inner)]
    else:
        rows = [lit(v) for v in vals]
    lines = []
    per = 4 if inner > 1 else 12
    for q in range(0, len(rows), per):
        lines.append("    " + ", ".join(rows[q:q + per]) + ",")
    dimtxt = "".join("[%s]" % d for d in dims)
    out.append('%sconst %s %s%s = {\n%s\n};' % (LINK, ty, sym, dimtxt, "\n".join(lines)))
    pos = nxt
if pos != e:
    sys.exit("range not covered")
src = src.rstrip("\n") + "\n\n/* .rodata of the TU, defined after the functions (an initialiser seen before a use is folded). */\n" + "\n".join(out) + "\n"
open(path, "w", newline="\n").write(src)
print("defined", [x for _, x in syms])
