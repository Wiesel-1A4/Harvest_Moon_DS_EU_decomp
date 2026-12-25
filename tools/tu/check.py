"""Consistency checks of docs/tu_split_delinks.txt against the evidence."""
import re, sys
import tulib, evidence as ev
db = tulib.load()
tus = []
cur = None
for line in open(tulib.ROOT / "docs" / "tu_split_delinks.txt"):
    if line.strip().endswith(":") and not line.startswith(" "):
        cur = {"name": line.strip()[:-1], "r": {}}
        tus.append(cur)
    m = re.match(r"\s+(\.\w+)\s+start:0x(\w+) end:0x(\w+)", line)
    if m:
        cur["r"][m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
def tu_of(addr, sec):
    for i, t in enumerate(tus):
        r = t["r"].get(sec)
        if r and r[0] <= addr < r[1]:
            return i
starts = {t["r"][".data"][0] for t in tus if ".data" in t["r"]}
at_start = sum(1 for m in db.markers if m in starts)
inside = [m for m in db.markers if m not in starts]
print(f"markers: {len(db.markers)}, at a TU .data start: {at_start}, inside a TU: {len(inside)}")
for m in inside:
    i = tu_of(m, ".data"); t = tus[i]
    print(f"   {m:08x} in {t['name']} .data {t['r']['.data'][0]:08x}-{t['r']['.data'][1]:08x} (offset {m - t['r']['.data'][0]:x})")
# markers per TU
from collections import Counter
c = Counter(tu_of(m, ".data") for m in db.markers)
print("TUs with >1 marker:", [(tus[i]["name"], n) for i, n in c.items() if n > 1])
# duplicate literal copies in the same TU
bad = 0
for g in ev.dup_string_groups(db):
    idx = [tu_of(s.addr, ".data") for s in g]
    if len(set(idx)) < len(idx):
        bad += 1
        print("dup literal copies in same TU:", tulib.ascii_string(db, g[0]), [hex(s.addr) for s in g])
print("dup-literal violations:", bad)
# literal referrers in other TUs
viol = 0
for s in ev.literals(db):
    ts = tu_of(s.addr, ".data")
    for r in s.refs_in:
        tr = tu_of(r.addr, r.sec) if r.sec in (".text", ".init", ".rodata", ".data") else None
        if r.sec == ".text" and tr != ts:
            viol += 1
            if viol < 10: print(f"literal {s.addr:08x} in {tus[ts]['name']} referenced from {r.addr:08x} in {tus[tr]['name'] if tr is not None else None}")
print("literal-locality violations:", viol)
