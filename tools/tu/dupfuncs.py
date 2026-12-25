"""Find functions with identical bytes (relocation targets masked) - candidates for per-TU inline copies."""
import tulib
from collections import defaultdict
db = tulib.load()
relfrom = defaultdict(list)
for frm, kind, to, mod in db.relocs:
    relfrom[frm].append((kind, to))
groups = defaultdict(list)
for it in db.items:
    if it.kind != "function" or it.sec != ".text" or it.addr < 0x02000800: continue
    b = bytearray(db.bytes(it.addr, it.size))
    key_extra = []
    for off in range(0, it.size, 4):
        r = relfrom.get(it.addr + off)
        if r:
            kind, to = r[0]
            if kind in ("arm_call", "arm_branch", "arm_call_thumb"):
                b[off:off+3] = b"\0\0\0"
            else:
                b[off:off+4] = b"\0\0\0\0"
            key_extra.append((off, kind, to if kind != "load" or True else None))
    groups[(bytes(b), tuple(key_extra))].append(it)
dups = [v for v in groups.values() if len(v) > 1]
dups.sort(key=lambda v: -v[0].size)
print(len(dups), "groups of identical functions (incl. identical reloc targets)")
for v in dups[:60]:
    print(f"size {v[0].size:4x} x{len(v)}: " + " ".join(f"{x.addr:08x}" for x in v))
