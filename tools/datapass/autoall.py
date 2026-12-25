"""autoall.py FILE [--nostr] [--only KIND,...]: generic data pass [DP2] - every dsd object of the file's
.data/.rodata/.bss ranges (docs/tu_split_delinks.txt) is defined after the functions, in address order,
under its dsd name, inside `namespace dp_def { extern "C" { ... } }` (a namespace view: the code keeps
its own declarations - char[], struct tables, const views - and its codegen is unchanged).

Representation per object: a C string if it is one NUL-terminated printable string padded to 4 (char
arrays are their own .data sections, like literals); `void *[]` words where relocs.txt has a pointer
(functions as `(void *)fn`, data as `(void *)((char *)sym + off)`), plain `u32[]` / `u16[]` / `u8[]`
otherwise; .rodata gets `const`, .bss gets uninitialised arrays. `#pragma explicit_zero_data on`
keeps all-zero .data/.rodata objects out of .bss. Objects the file does not reference keep their dsd
names too (unreferenced dsd objects are TU-local data the original source never named).

Prints the objects; dmatch/fmatch decide (batch.py --gen tools/datapass/autoall.py).
"""
import re, sys
sys.path.insert(0, "tools")
from fmatch import Target

t = Target("eur")
args = sys.argv[1:]
path = args[0]
NOSTR = "--nostr" in args
ONLY = None
if "--only" in args:
    ONLY = args[args.index("--only") + 1].split(",")
tu = open("docs/tu_split_delinks.txt").read().split("\n")
i = tu.index(path + ":")
ranges = []
for line in tu[i + 1:]:
    if not line.strip():
        break
    p = line.split()
    if p[0] == ".text":
        continue
    if ONLY and p[0] not in ONLY:
        continue
    if p[0] not in (".data", ".rodata", ".bss"):
        sys.exit("unsupported kind " + p[0])
    ranges.append((p[0], int(p[1].split(":")[1], 16), int(p[2].split(":")[1], 16)))
if not path.endswith(".cpp"):
    sys.exit("C++ files only (namespace view)")

syms = []  # (addr, name, kind)
for line in open("config/eur/arm9/symbols.txt"):
    m = re.match(r"(\S+) kind:(\S+) addr:0x([0-9a-fA-F]+)", line)
    if m:
        syms.append((int(m.group(3), 16), m.group(1), m.group(2)))
syms.sort()
addrs = [a for a, _, _ in syms]
import bisect


def sym_at_or_below(a):
    k = bisect.bisect_right(addrs, a) - 1
    # prefer a function at exactly a
    cands = [s for s in syms if s[0] == a]
    if cands:
        f = [s for s in cands if s[2].startswith("function")]
        return (f or cands)[0]
    return syms[k] if k >= 0 else None


PRINT = set(range(0x20, 0x7f)) | {10, 9}
TEXT = PRINT | set(range(0x80, 0x100))  # accented letters of the EU languages


def as_strings(b):
    """[(offset, bytes)]: the object is one or more NUL-terminated strings, each 4-aligned (padding
    zeros between them, at most 3 after the last), or None."""
    if NOSTR:
        return None
    res = []
    o = 0
    while o < len(b):
        if 0 not in b[o:]:
            return None
        n = b.index(0, o)
        s = b[o:n]
        # high bytes: accents, Shift-JIS; control codes only in a string with some real text
        if not s or any(c not in TEXT and not (c < 0x20 and sum(x in PRINT for x in s) >= 4) for c in s):
            return None
        res.append((o, s))
        nxt = (n + 4) // 4 * 4
        if any(b[n:min(nxt, len(b))]):
            return None
        o = nxt
    return res


def c_str(b):
    s = ""
    prev_hex = False
    for c in b:
        ch = chr(c)
        if 32 <= c < 127 and ch not in '"\\':
            if prev_hex and ch in "0123456789abcdefABCDEF":
                s += '" "'
            s += ch
            prev_hex = False
        elif ch in '"\\':
            s += "\\" + ch; prev_hex = False
        elif c == 10:
            s += "\\n"; prev_hex = False
        elif c == 9:
            s += "\\t"; prev_hex = False
        else:
            s += "\\x%02x" % c; prev_hex = True
    return '"' + s + '"'


fwd_code = []   # extern "C" void fn(void);
fwd_data = []   # extern "C" char sym[];
own = set()
objs = []       # (kind, addr, size, name)
for kind, s, e in ranges:
    inr = [x for x in syms if s <= x[0] < e and not x[2].startswith("function")]
    # one name per address
    seen = {}
    for x in inr:
        seen.setdefault(x[0], x[1])
    starts = sorted(seen)
    if not starts or starts[0] != s:
        sys.exit("%s range %08x does not start with a symbol" % (kind, s))
    for a, nxt in zip(starts, starts[1:] + [e]):
        objs.append((kind, a, nxt - a, seen[a]))
        own.add(seen[a])

FORCE_STR = set(args[args.index("--str") + 1].split(",")) if "--str" in args else set()
FORCE_WORD = set(args[args.index("--word") + 1].split(",")) if "--word" in args else set()


def relocs_in(a, size):
    return {f: to for f, (k, to) in t.relocs.items() if a <= f < a + size and k == "load"}


strs = {}
weak = {}
for n, (kind, a, size, name) in enumerate(objs):
    if kind == ".bss" or a % 4 or relocs_in(a, size) or name in FORCE_WORD:
        continue
    b = t.read(a, size)
    r = as_strings(b)
    if name in FORCE_STR:
        strs[n] = r or [(0, b.split(b"\0")[0])]
    elif r is not None and size % 4 == 0:
        # a string of 1-2 characters (or an all-zero word = "") may as well be a small int:
        # only taken next to a real string
        (strs if len(r[0][1]) >= 3 else weak)[n] = r
    elif size == 4 and b == b"\0" * 4:
        weak[n] = [(0, b"")]
changed = True
while changed:
    changed = False
    for n in list(weak):
        if n - 1 in strs or n + 1 in strs:
            strs[n] = weak.pop(n); changed = True

defs = []
bytestructs = set()
for n_obj, (kind, a, size, name) in enumerate(objs):
    const = "const " if kind == ".rodata" else ""
    if kind == ".bss":
        if a % 4 == 0 and size % 4 == 0:
            defs.append((kind, "u32 %s[%d];" % (name, size // 4)))
        elif a % 2 == 0 and size % 2 == 0:
            defs.append((kind, "u16 %s[%d];" % (name, size // 2)))
        else:
            bytestructs.add(size)
            defs.append((kind, "DpBytes%d %s;" % (size, name)))
        continue
    b = t.read(a, size)
    rel = {f: to for f, (k, to) in t.relocs.items() if a <= f < a + size and k == "load"}
    sts = strs.get(n_obj)
    if sts is not None:
        for o, st in sts:
            # an unreferenced string after the first one gets an address name (dsd did not split there)
            defs.append((kind, "%schar %s[] = %s;" % (const, name if o == 0 else "data_%08x" % (a + o), c_str(st))))
        continue
    if a % 4 == 0 and size % 4 == 0:
        words = [int.from_bytes(b[o:o + 4], "little") for o in range(0, size, 4)]
        if any(f % 4 for f in rel):
            sys.exit("unaligned pointer in " + name)
        if rel:
            items = []
            for o, w in enumerate(words):
                f = a + 4 * o
                if f not in rel:
                    items.append("NULL" if w == 0 else "(void *)0x%x" % w)
                    continue
                to = rel[f]
                tgt = sym_at_or_below(to)
                if tgt is None:
                    sys.exit("no symbol for pointer %08x" % to)
                ta, tn, tk = tgt
                if tk.startswith("function"):
                    if w != ta and w != ta + 1:
                        sys.exit("pointer into a function %08x" % w)
                    if tn not in own and tn not in fwd_code:
                        fwd_code.append(tn)
                    items.append("(void *)%s" % tn)
                else:
                    if tn not in own and tn not in fwd_data:
                        fwd_data.append(tn)
                    off = w - ta
                    items.append("(void *)%s" % tn if off == 0 else "(void *)((char *)%s + %#x)" % (tn, off))
            per = 3
            body = "\n".join("    " + ", ".join(items[q:q + per]) + "," for q in range(0, len(items), per))
            defs.append((kind, "void *%s%s[] = {\n%s\n};" % ("const " if const else "", name, body)))
        else:
            body = "\n".join("    " + ", ".join("0x%08x" % w for w in words[q:q + 8]) + "," for q in range(0, len(words), 8))
            defs.append((kind, "%su32 %s[] = {\n%s\n};" % (const, name, body)))
        continue
    if rel:
        # an unaligned table cannot hold pointers: dsd took byte values for an address (fishing s8 tables)
        print("note: ignoring relocs in the unaligned object %s: %s" % (name, " ".join("%08x" % f for f in rel)))
    if a % 2 == 0 and size % 2 == 0:
        hw = [int.from_bytes(b[o:o + 2], "little") for o in range(0, size, 2)]
        body = "\n".join("    " + ", ".join("0x%04x" % w for w in hw[q:q + 12]) + "," for q in range(0, len(hw), 12))
        defs.append((kind, "%su16 %s[] = {\n%s\n};" % (const, name, body)))
    else:
        # a u8 array would be a char array = its own section; a struct stays in the shared one
        bytestructs.add(size)
        body = "\n".join("    " + ", ".join("0x%02x" % w for w in b[q:q + 16]) + "," for q in range(0, len(b), 16))
        defs.append((kind, "%sDpBytes%d %s = {{\n%s\n}};" % (const, size, name, body)))

out = ["", "/*", " * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.",
       " * A namespace view: the code above keeps its own declarations of these names.", " */",
       "namespace dp_def {"]
for n in sorted(bytestructs):
    out.append("struct DpBytes%d { u8 b[%d]; };  /* byte table outside a char-array section */" % (n, n))
out.append('extern "C" {')
for fn in fwd_code:
    out.append("void %s(void);" % fn)
for d in fwd_data:
    out.append("extern char %s[];" % d)
# forward declarations of own objects that are pointed to before their definition
pointed = set()
for _, txt in defs:
    for nm in own:
        if re.search(r"\b%s\b" % re.escape(nm), txt.split("=", 1)[1] if "=" in txt else ""):
            pointed.add(nm)
for kind, a, size, name in objs:
    if name in pointed:
        txt = [d for k, d in defs if re.search(r"\b%s\b" % re.escape(name), d.split("=")[0])][0]
        decl = txt.split("=")[0].strip().rstrip(";")
        decl = re.sub(r"\[\d*\]", "[]", decl)
        out.append("extern %s;" % decl)
out.append("#pragma explicit_zero_data on")
for kind, d in defs:
    # a const in a braced linkage block has internal linkage: `extern` keeps the symbol global
    out.append(("extern " + d) if kind == ".rodata" else d)
out.append("#pragma explicit_zero_data reset")
out.append("}  // extern \"C\"")
out.append("}  // namespace dp_def")
src = open(path).read().rstrip("\n") + "\n" + "\n".join(out) + "\n"
open(path, "w", newline="\n").write(src)
print("objects:", " ".join("%s:%s" % (k[1:], n) for k, a, s, n in objs))
