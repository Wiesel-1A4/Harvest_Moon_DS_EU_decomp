import tulib
from collections import defaultdict
db = tulib.load()
strs = []
for sec in (".data", ".rodata"):
    for it in db.sec_items(sec):
        s = tulib.ascii_string(db, it)
        if s is not None and it.refs_in:
            strs.append(it)
print("strings referenced:", len(strs), "in .rodata:", sum(1 for s in strs if s.sec == ".rodata"))
# span of referrers (resolve data referrers to themselves)
wide = []
for s in strs:
    fr = [r.addr for r in s.refs_in if r.kind == "function"]
    dr = [r for r in s.refs_in if r.kind != "function"]
    if fr and max(fr) - min(fr) > 0x3000:
        wide.append((max(fr) - min(fr), s, sorted(fr)))
wide.sort(key=lambda x: -x[0])
print("strings with direct referrers spread >0x3000:", len(wide))
for w, s, fr in wide[:40]:
    print(f"  {s.addr:08x} {tulib.ascii_string(db, s)[:30]!r:34} span {w:6x} refs " + " ".join(f"{a:08x}" for a in fr[:8]))
# duplicates
by = defaultdict(list)
for s in strs: by[db.bytes(s.addr, s.size).split(b"\0")[0]].append(s)
d = {k: v for k, v in by.items() if len(v) > 1}
print("distinct strings with >1 copy:", len(d), "copies total:", sum(len(v) for v in d.values()))
