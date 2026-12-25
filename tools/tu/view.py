"""view.py START END : per-function view of data references (data addr / #referrers) for a text range."""
import sys, tulib
db = tulib.load()
A, B = int(sys.argv[1], 16), int(sys.argv[2], 16)
for it in db.items:
    if it.kind != "function" or not (A <= it.addr < B): continue
    refs = []
    for r in sorted(it.refs_out, key=lambda x: x.addr):
        if r.kind == "function": continue
        nf = len([x for x in r.refs_in])
        tag = {".rodata": "R", ".data": "D", ".bss": "B"}.get(r.sec, "?")
        s = tulib.ascii_string(db, r) if r.sec == ".data" else None
        refs.append(f"{tag}{r.addr & 0xfffff:05x}/{nf}" + ("s" if s is not None else ""))
    callers = [x for x in it.refs_in if x.kind == "function"]
    near = sum(1 for x in callers if abs(x.addr - it.addr) < 0x2000)
    dref = [x for x in it.refs_in if x.kind != "function"]
    print(f"{it.addr:08x} {it.size:5x} in:{len(callers):3d}({near:2d}) d:{len(dref)} " + " ".join(refs[:14]))
