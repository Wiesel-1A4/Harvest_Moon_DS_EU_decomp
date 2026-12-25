"""N-runs in .data: maximal runs of non-string items (each TU has one 4-aligned .data block)."""
import sys
import tulib

def classify(db):
    """.data items -> 'S' (string literal / char array) or 'N' (other data)"""
    items = db.sec_items(".data")
    cls = []
    for it in items:
        data = db.bytes(it.addr, it.size)
        nul = data.find(bytes(1))
        if tulib.text_like(db, it, minlen=2):
            cls.append("S")
        elif tulib.text_like(db, it) and it.size <= 4:
            cls.append("?")   # "", 1-char string or small int
        else:
            cls.append("N")
    # ambiguous: string if both neighbours are strings
    for i, c in enumerate(cls):
        if c == "?":
            prev = next((cls[j] for j in range(i - 1, -1, -1) if cls[j] != "?"), "N")
            nxt = next((cls[j] for j in range(i + 1, len(cls)) if cls[j] != "?"), "N")
            cls[i] = "S" if prev == "S" and nxt == "S" else "N"
    return items, cls

def runs(db):
    items, cls = classify(db)
    out, cur = [], None
    for it, c in zip(items, cls):
        if c == "S":
            if cur: out.append(cur); cur = None
        else:
            cur = [it] if cur is None else cur + [it]
    if cur: out.append(cur)
    return out

if __name__ == "__main__":
    db = tulib.load()
    rs = runs(db)
    print("N-runs in .data:", len(rs))
    out = open(sys.argv[1], "w") if len(sys.argv) > 1 else sys.stdout
    for r in rs:
        out.write(f"{r[0].addr:08x}-{r[-1].end:08x} n={len(r)}\n")
