"""Occurrences of the per-TU header statics marker word 0xffff0000 in .data, with context."""
import tulib
db = tulib.load()
b = db.bin
def hits(db):
    b = db.bin
    return [a for a in range(0x02174680, 0x021bf900, 4) if b[a-0x02000000:a-0x02000000+4] == bytes([0,0,0xff,0xff])]
if __name__ == "__main__":
    pos = {id(x): i for i, x in enumerate(db.items)}
    for a in hits(db):
        it = db.item_at(a)
        o = a - 0x02000000
        words = " ".join(f"{int.from_bytes(b[o+k:o+k+4],'little'):x}" for k in range(-8, 24, 4))
        if it is None:
            print(f"{a:08x}: (no item) | words {words}"); continue
        i = pos[id(it)]
        prevs = db.items[i-2:i]
        def d(x):
            s = tulib.ascii_string(db, x)
            tag = ("S:"+repr(s[:14])) if s is not None else ("T" if tulib.text_like(db, x) else "N")
            return f"{x.addr:08x}+{x.size:x}[{tag}]"
        print(f"{a:08x}: item {it.addr:08x}+{it.size:x} off {a-it.addr:x} | prev " + " ".join(d(p) for p in prevs) + " | words " + words)
