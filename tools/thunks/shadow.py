"""shadow.py SPEC.py: U16Buf vtable shadows for one file [T2].
SPEC defines FILE, SHADOWS = [(cls, base, vt_addr, d1, d0, ptr, ptrc, data, datac, bytesize, t1, t0, section)],
SPLITS = [addr...] (extra data_ symbols), SECTIONS = [name...], INCLUDE_AFTER (line after which the block goes).
Classes are defined in SHADOWS order (= thunk order; vtables of one section come in reverse order)."""
import re, subprocess, sys
spec = {}
exec(open(sys.argv[1]).read(), spec)
FILE = spec["FILE"]
R = [sys.executable, "tools/rename.py"]


def run(*a):
    r = subprocess.run(R + list(a), capture_output=True, text=True)
    out = (r.stdout + r.stderr).strip()
    print(" ".join(a)[:100], "->", out[:200])
    if r.returncode:
        sys.exit("rename failed")


pairs = []
for (cls, base, vt, d1, d0, p, pc, d, dc, bs, t1, t0, sec) in spec["SHADOWS"]:
    q = "2vt%d%s" % (len(cls), cls)
    run("--add", "_ZTVN%sE kind:data(any) addr:0x%08x" % (q, vt))
    pairs += [("func_%08x" % d1, "_ZN%sD1Ev" % q), ("func_%08x" % d0, "_ZN%sD0Ev" % q),
              ("func_%08x" % p, "_ZN%s3PtrEi" % q), ("func_%08x" % pc, "_ZNK%s3PtrEi" % q),
              ("func_%08x" % d, "_ZN%s4DataEv" % q), ("func_%08x" % dc, "_ZNK%s4DataEv" % q),
              ("func_%08x" % bs, "_ZNK%s8ByteSizeEv" % q),
              ("func_%08x" % t1, "_ZThn12_N%sD1Ev" % q), ("func_%08x" % t0, "_ZThn12_N%sD0Ev" % q)]
for a in spec.get("SPLITS", []):
    run("--add", "data_%08x kind:data(any) addr:0x%08x" % (a, a))
run(*[x for pr in pairs for x in pr])

s = open(FILE, encoding="utf8").read()
# key functions -> methods
for (cls, base, vt, *_rest) in spec["SHADOWS"]:
    q = "2vt%d%s" % (len(cls), cls)
    name = "_ZN%s3PtrEi" % q
    pat = re.compile(r"(// 0x[0-9a-f]+\n)u16 \*%s\(([^()]*?) \*self, int i\) \{\n    return ([^\n]*);\n\}\n" % name)
    m = pat.search(s)
    assert m, cls
    t = m.group(2).strip()
    rep = ('}  // extern "C"\n\n/* Key function: emits the vtable and the thunks [T2]. */\n' + m.group(1) +
           "u16 *vt::%s::Ptr(int i) {\n    %s *self = (%s *)this;\n    return %s;\n}\n\nextern \"C\" {\n" % (cls, t, t, m.group(3)))
    s = s[:m.start()] + rep + s[m.end():]
# drop the asm thunks
for (cls, *_r) in spec["SHADOWS"]:
    q = "2vt%d%s" % (len(cls), cls)
    for dn in ("D1", "D0"):
        pat = re.compile(r"// 0x[0-9a-f]+\nasm void _ZThn12_N%s%sEv\(void\) \{\n(?:[^\n]*\n)*?\}\n\n?" % (q, dn))
        m = pat.search(s)
        assert m, (cls, dn)
        s = s[:m.start()] + s[m.end():]
# class block
lines = ["", "/* Vtable shadows of the u16 buffers of this TU (U16BUF_SHADOW, game/U16Buf.h) [T2]. */"]
for sec in spec.get("SECTIONS", []):
    lines.append('#pragma define_section %s ".data" ".bss" abs32 RW' % sec)
tds = []
for (cls, base, *_r) in spec["SHADOWS"]:
    td = "Shadow%sBase" % cls
    tds.append("typedef %s %s;" % (base, td))
lines += tds + ["namespace vt {"]
for (cls, base, vt, d1, d0, p, pc, d, dc, bs, t1, t0, sec) in spec["SHADOWS"]:
    if sec:
        lines.append("#pragma section %s begin" % sec)
    lines.append("U16BUF_SHADOW(%s, Shadow%sBase)" % (cls, cls))
    if sec:
        lines.append("#pragma section %s end" % sec)
lines += ["}  // namespace vt", ""]
anchor = spec["INCLUDE_AFTER"] + "\n"
assert anchor in s
s = s.replace(anchor, anchor + "\n".join(lines) + "\n", 1)
open(FILE, "w", newline="\n").write(s)
print("ok")
