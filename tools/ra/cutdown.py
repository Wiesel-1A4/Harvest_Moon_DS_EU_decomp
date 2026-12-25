"""cutdown.py IN OUT KEEPNAME (for tools/ra/irolog.py logs of big TUs, regalloc.md [RA]): empty the bodies of all `// 0xADDR` C functions except the one whose
definition line contains KEEPNAME( . Bodies start at the definition line ending in `{` and end at
the next line that is exactly `}`."""
import re, sys
src, out, keep = sys.argv[1:4]
lines = open(src, encoding="utf8").read().split("\n")
res = []
i = 0
n = 0
while i < len(lines):
    l = lines[i]
    res.append(l)
    if re.match(r"//\s*0x[0-9a-fA-F]{8}", l) and i + 1 < len(lines):
        # skip comment lines between marker and definition
        j = i + 1
        while j < len(lines) and (lines[j].startswith("/*") or lines[j].startswith(" *") or lines[j].startswith("//")):
            j += 1
        d = lines[j] if j < len(lines) else ""
        if d.startswith("asm ") or (keep + "(") in d or not d.rstrip().endswith("{") or "(" not in d:
            i += 1
            continue
        res.extend(lines[i + 1:j + 1])
        k = j + 1
        while k < len(lines) and lines[k] != "}":
            k += 1
        ret = d.split("(")[0].split()
        body = ""
        if body:
            res.append(body)
        res.append("}")
        n += 1
        i = k + 1
        continue
    i += 1
open(out, "w", encoding="utf8", newline="\n").write("\n".join(res))
print("emptied", n)
