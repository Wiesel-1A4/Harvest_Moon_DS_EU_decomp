"""autobss_c.py FILE.c [--bss-only]: data pass for a C library file whose only data is .bss [DP2]: every
dsd object of the range is defined after the functions - with the file's own `extern T name...;`
declaration turned into a definition (`T name...;`; an anonymous `extern struct {...} name;` gets a tag
first), or as an array of the object's size when the file does not declare it.

A sizing pass compiles the file once and reads the declared objects' sizes: a dsd symbol that lies
inside a declared object (dsd split a struct) is dropped and printed as `FOLD name` (run
tools/rename.py --fold on it after the build passes); room after a declared object that is smaller
than its dsd extent becomes an unreferenced `s_unkXXXXXXXX` array. Finally order.py permutes the
definitions so that mwcc emits them in address order. dmatch decides
(batch.py --gen tools/datapass/autobss_c.py); --bss-only leaves other data kinds to the caller."""
import re, subprocess, sys
sys.path.insert(0, "tools")
import srcmeta
from fmatch import DEFAULT_CC, DEFAULT_FLAGS, compile_src
from elftools.elf.elffile import ELFFile
from pathlib import Path
args = sys.argv[1:]
path = args[0]
tu = open("docs/tu_split_delinks.txt").read().split("\n")
i = tu.index(path + ":")
rng = None
for line in tu[i + 1:]:
    if not line.strip():
        break
    p = line.split()
    if p[0] == ".bss":
        rng = (int(p[1].split(":")[1], 16), int(p[2].split(":")[1], 16))
    elif p[0] != ".text" and "--bss-only" not in args:
        sys.exit("has other data kinds: " + p[0] + " (--bss-only: define only the .bss)")
if rng is None:
    sys.exit("no .bss")
s, e = rng
seen = {}
for line in open("config/eur/arm9/symbols.txt"):
    m = re.match(r"(\S+) kind:(\S+) addr:0x([0-9a-fA-F]+)", line)
    if m and s <= int(m.group(3), 16) < e and not m.group(2).startswith("function"):
        seen.setdefault(int(m.group(3), 16), m.group(1))
starts = sorted(seen)
if not starts or starts[0] != s:
    sys.exit("range does not start with a symbol")
orig = open(path).read()
src = orig
declared = {}  # name -> definition text (from the file's declaration)
for a in starts:
    name = seen[a]
    m = re.search(r"^extern\s+([^;]*?\b%s\b[^;]*);" % re.escape(name), src, re.M)  # also (*name[N])(...)
    anon = re.search(r"^extern struct \{[^}]*\} %s;" % re.escape(name), src, re.M)
    if anon:
        # anonymous struct declaration: give it a tag so the definition can name the type
        src = src[:anon.start()] + "extern struct Dp_%s {" % name + src[anon.start() + len("extern struct {"):]
        declared[name] = "struct Dp_%s %s;" % (name, name)
    elif m and "," not in m.group(1):
        declared[name] = m.group(1) + ";"


def array(name, a, size):
    if a % 4 == 0 and size % 4 == 0:
        return "u32 %s[%d];" % (name, size // 4)
    if a % 2 == 0 and size % 2 == 0:
        return "u16 %s[%d];" % (name, size // 2)
    return "u8 %s[%d];" % (name, size)


def write(defs):
    open(path, "w", newline="\n").write(
        src.rstrip("\n") + "\n\n/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */\n"
        + "// order-begin\n" + "\n".join(defs) + "\n// order-end\n")


# sizing pass: compile with the declared objects only
write([declared[n] for n in declared])
cc, extra = srcmeta.compiler_override(Path(path))
try:
    obj = compile_src(Path(path), cc or DEFAULT_CC, DEFAULT_FLAGS, extra)
except Exception as ex:
    open(path, "w", newline="\n").write(orig)
    sys.exit("compile failed: %s" % ex)
sizes = {}
for sym in ELFFile(open(obj, "rb")).get_section_by_name(".symtab").iter_symbols():
    if sym.name in declared:
        sizes[sym.name] = sym["st_size"]
defs = []
folds = []
end_prev = s
for a, nxt in zip(starts, starts[1:] + [e]):
    name = seen[a]
    if a < end_prev:
        folds.append(name)  # inside the previous declared object
        continue
    if a > end_prev:
        if a - end_prev >= 4 or a % 4 != 0:
            defs.append(array("s_unk%08x" % end_prev, end_prev, a - end_prev))
    if name in declared:
        defs.append(declared[name])
        sz = sizes.get(name, nxt - a)
        end_prev = a + sz
    else:
        defs.append(array(name, a, nxt - a))
        end_prev = nxt
if end_prev < e and e - end_prev >= 4:
    defs.append(array("s_unk%08x" % end_prev, end_prev, e - end_prev))
write(defs)
print("defined:", " ".join(re.findall(r"\b(\w+)\s*(?:\[[^\]]*\])*;", " ".join(defs))))
for f in folds:
    print("FOLD", f)
r = subprocess.run([sys.executable, "tools/datapass/order.py", path], capture_output=True, text=True)
print((r.stdout + r.stderr).strip())
