"""draft.py SRC ADDR OUT [--name NAME]: write a copy of SRC to OUT with the `#if 0` draft of the
function at ADDR switched on and its asm block removed (for fmatch --as SRC).

The draft is the `#if 0` block whose body defines the function named by the `// 0xADDR` asm block
(or NAME). Only the first such draft is enabled. Used by the RA experiments (tools/ra/).
"""
import re
import sys


def main():
    a = sys.argv[1:]
    name = None
    if "--name" in a:
        i = a.index("--name")
        name = a[i + 1]
        del a[i:i + 2]
    src, addr, out = a
    addr = int(addr, 16)
    lines = open(src, encoding="utf8").read().split("\n")
    # asm block
    start = None
    for i, l in enumerate(lines):
        m = re.match(r"\s*//\s*0x([0-9a-fA-F]{8})\b", l)
        if m and int(m.group(1), 16) == addr and i + 1 < len(lines) and lines[i + 1].lstrip().startswith("asm "):
            start = i
            break
    if start is None:
        sys.exit("no asm block for %#x" % addr)
    hdr = lines[start + 1]
    if name is None:
        m = re.search(r"(\w+)\s*\(", hdr[hdr.index("asm ") + 4:])
        name = m.group(1)
    end = start + 1
    while lines[end].rstrip() != "}":  # asm blocks end with a bare `}` (comments contain braces)
        end += 1
    # draft
    d0 = None
    i = 0
    while i < len(lines):
        if lines[i].strip().startswith("#if 0"):
            j = i + 1
            nest = 0
            while True:
                s = lines[j].strip()
                if s.startswith("#if"):
                    nest += 1
                elif s == "#endif":
                    if nest == 0:
                        break
                    nest -= 1
                j += 1
            body = "\n".join(lines[i + 1:j])
            if re.search(r"\b%s\s*\(" % re.escape(name), body) and re.search(r"\b%s\s*\([^;]*\)\s*\{" % re.escape(name), body):
                d0 = (i, j)
                break
            i = j
        i += 1
    if d0 is None:
        sys.exit("no #if 0 draft defining " + name)
    i, j = d0
    # place the draft where the asm block is, keeping the address comment
    draft = lines[i + 1:j]
    defs = [k for k, l in enumerate(draft) if re.match(r"[A-Za-z_].*\b\w+\s*\([^;]*\)\s*\{\s*$", l)]
    drop = set(range(i, j + 1))
    if len(defs) > 1:  # several drafts in one block: take (and remove) only this function's definition
        k0 = next(k for k in defs if re.search(r"\b%s\s*\(" % re.escape(name), draft[k]))
        k1 = k0
        while draft[k1].rstrip() != "}":
            k1 += 1
        draft = draft[k0:k1 + 1]
        drop = set(range(i + 1 + k0, i + 2 + k1))
    new = []
    for k, l in enumerate(lines):
        if k in drop:
            continue
        if start < k <= end:
            if k == start + 1:
                new.extend(draft)
            continue
        new.append(l)
    open(out, "w", encoding="utf8", newline="\n").write("\n".join(new))
    print("%s: draft of %s at lines %d-%d enabled" % (out, name, i + 1, j + 1))


if __name__ == "__main__":
    main()
