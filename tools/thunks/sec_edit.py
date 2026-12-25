"""sec_edit.py FILE SPEC: remove compiler-emitted vtables from the autoall block and wrap ranges
of definitions in #pragma section NAME begin/end [T2].
SPEC: python file with CUT = [(first_def_line_prefix, stop_def_line_prefix)] (removed),
WRAP = [(section, first_prefix, stop_prefix_or_None)] (stop = first definition NOT in the section)."""
import sys
spec = {}
exec(open(sys.argv[2]).read(), spec)
p = sys.argv[1]
s = open(p, encoding="utf8").read()
a = s.index("namespace dp_def {")
head, tail = s[:a], s[a:]
for start, stop in spec["CUT"]:
    i = tail.index(start)
    j = tail.index(stop)
    tail = tail[:i] + "/* (compiler-emitted vtable here) */\n" + tail[j:]
for sec, start, stop in spec["WRAP"]:
    i = tail.index(start)
    tail = tail[:i] + "#pragma section %s begin\n" % sec + tail[i:]
    j = tail.index(stop) if stop else tail.index("#pragma explicit_zero_data reset")
    tail = tail[:j] + "#pragma section %s end\n" % sec + tail[j:]
open(p, "w", newline="\n").write(head + tail)
