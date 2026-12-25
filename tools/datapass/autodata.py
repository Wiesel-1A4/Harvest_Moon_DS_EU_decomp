"""autodata.py FILE: data pass for a .data range made of leading unreferenced words + vtables/pointer
tables. Edits FILE in place (TuRef block after the includes, tables appended); prints what it did."""
import re, sys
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
    if p[0] == ".data":
        rng = (int(p[1].split(":")[1], 16), int(p[2].split(":")[1], 16))
    elif p[0] != ".text":
        sys.exit("has other data kinds: " + p[0])
s, e = rng
words = [int.from_bytes(t.read(a, 4), "little") for a in range(s, e, 4)]
def is_code(w):
    return 0x02000000 <= w < 0x02147000 and t.name_of(w) and t.resolve(t.name_of(w)) == w
# pointer runs
runs = []
k = 0
while k < len(words):
    if is_code(words[k]):
        j = k
        while j < len(words) and (is_code(words[j]) or (words[j] == 0 and j + 1 < len(words) and is_code(words[j + 1]) and not (j + 2 < len(words) and words[j + 1] == 0))):
            j += 1
        runs.append((k, j))
        k = j
    else:
        k += 1
# merge: a run's header = 2 zero words before it
if not runs:
    sys.exit("no pointer runs")
if all(w == 0 for w in words[runs[-1][1]:]):
    runs[-1] = (runs[-1][0], len(words))  # trailing NULL slots of the last table
first_hdr = runs[0][0] - 2
if first_hdr < 0 or words[first_hdr] or words[first_hdr + 1]:
    sys.exit("first run has no {0,0} header")
lead = words[:first_hdr]
if any(0x02000000 <= w < 0x02400000 for w in lead):
    sys.exit("pointer-like word in the leading words")
for a, b in runs:
    for w in words[a:b]:
        if w and not is_code(w):
            sys.exit("non-code word in a run")
src = open(path).read()
import glob
alltext = ""
for g in ("src/**/*.cpp", "src/**/*.c", "include/**/*.h"):
    for fn in glob.glob(g, recursive=True):
        alltext += open(fn, errors="replace").read()
symbols = {}
for line in open("config/eur/arm9/symbols.txt"):
    m = re.match(r"(\S+) kind:\S+ addr:0x([0-9a-fA-F]+)", line)
    if m:
        symbols[int(m.group(2), 16)] = m.group(1)
decls = []
out = []
pos = first_hdr
for n, (a, b) in enumerate(runs):
    if a - 2 != pos:
        # words between: must be zeros forming the header only
        sys.exit("gap before run at %08x" % (s + 4 * a))
    hdr_addr = s + 4 * (a - 2)
    body_addr = s + 4 * a
    sym = symbols.get(body_addr)
    used = sym and re.search(r"\b%s\b" % sym, alltext)
    items = []
    for w in words[a:b]:
        if w == 0:
            items.append("NULL")
        else:
            fn = t.name_of(w)
            if fn not in decls:
                decls.append(fn)
            items.append("(void *)vtfn::" + fn)
    body = ",\n".join("    " + ", ".join(items[q:q + 3]) for q in range(0, len(items), 3))
    out.append("#pragma explicit_zero_data on\nstatic void *s_unk%08x[] = {NULL, NULL};  /* vtable header */\n"
               "#pragma explicit_zero_data reset" % hdr_addr)
    if used:
        out.append('extern "C" void *%s[] = {\n%s,\n};' % (sym, body))
        src = re.sub(r"^extern (const )?(char|void \*) ?%s\[\];" % sym, "extern void *%s[];  /* defined at the end of the file */" % sym, src, flags=re.M)
    else:
        out.append("static void *s_unk%08x[] = {\n%s,\n};  /* unreferenced copy */" % (body_addr, body))
    pos = b
if pos != len(words):
    sys.exit("trailing words after the last run")
block = ""
if lead:
    n = len(lead)
    order = [lead[q] for q in range(n - 2, -1, -1)] + [lead[n - 1]] if n > 1 else lead
    def lit(v):
        return "(int)0x%08X" % v if v >= 0x80000000 else ("0x%x" % v if v > 9 else str(v))
    block = ("\n/*\n * Unreferenced .data words at the start of the TU, {%s}: const-ref\n"
             " * temporaries of an unused static function (code dropped by mwcc, globals_data.md [DP]).\n */\n"
             "static void TuRef(const int &v);\nstatic void Unused() {\n%s}\n") % (
        ", ".join(lit(v) for v in lead), "".join("    TuRef(%s);\n" % lit(v) for v in order))
m = re.search(r'^extern "C" \{', src, re.M)
src = src[:m.start()] + block.lstrip("\n") + "\n" + src[m.start():] if block else src
tail = "\n/* Vtables of the TU ({0, 0} header, then the slots), written out. */\nnamespace vtfn {\n" + \
    "".join('extern "C" void %s(void);\n' % d for d in decls) + "}\n" + "\n".join(out) + "\n"
src = src.rstrip("\n") + "\n" + tail
for a, sym in symbols.items():
    if s <= a < e and re.search(r"\b%s\b" % re.escape(sym), alltext):
        if not re.search(r'^extern "C" void \*%s\[\] = ' % re.escape(sym), src, re.M):
            sys.exit("referenced symbol not defined by the generated data: " + sym)
open(path, "w", newline="\n").write(src)
print("lead", [hex(x) for x in lead], "runs", [(hex(s + 4 * a), b - a) for a, b in runs])
