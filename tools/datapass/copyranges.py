"""copyranges.py src/file.cpp: copy the non-.text ranges of docs/tu_split_delinks.txt into delinks.txt."""
import sys
f = sys.argv[1]
tu = open("docs/tu_split_delinks.txt").read().split("\n")
ranges = []
i = tu.index(f + ":")
for line in tu[i + 1:]:
    if not line.strip():
        break
    if line.strip().startswith(".") and not line.strip().startswith(".text"):
        ranges.append(line)
path = "config/eur/arm9/delinks.txt"
lines = open(path).read().split("\n")
j = lines.index(f + ":")
k = j + 1
while k < len(lines) and lines[k].strip():
    if lines[k].strip().startswith(".") and not lines[k].strip().startswith(".text"):
        sys.exit("already has data ranges")
    k += 1
lines[k:k] = ranges
open(path, "w", newline="\n").write("\n".join(lines))
print("\n".join(lines[j:k + len(ranges)]))
