"""Debug: list unassigned data runs (between fixed items) with size and neighbour TUs."""
import sys, tulib, tusplit, assemble
db = tulib.load()
sp = tusplit.run_pipeline(db)
tus = assemble.build_text_tus(db, sp)
find = sp.cl.find
root_tu = {}
for i, t in enumerate(tus):
    for it in t.text:
        root_tu[id(find(it))] = i
for sec in [".rodata", ".data", ".bss"]:
    items = [it for it in db.items if it.sec == sec]
    fixed = [root_tu.get(id(find(it))) for it in items]
    i = 0; n = len(items); tot = 0; cnt = 0
    while i < n:
        if fixed[i] is not None: i += 1; continue
        j = i
        while j < n and fixed[j] is None: j += 1
        a = fixed[i-1] if i > 0 else None
        b = fixed[j] if j < n else None
        size = items[j-1].end - items[i].addr
        tot += size; cnt += 1
        if size >= int(sys.argv[1], 16):
            fa = f"{tus[a].text[0].addr:08x}" if a is not None else "-"
            fb = f"{tus[b].text[0].addr:08x}" if b is not None else "-"
            nref = sum(1 for it in items[i:j] if it.refs_in)
            print(f"{sec} {items[i].addr:08x}-{items[j-1].end:08x} size {size:6x} n={j-i} refd={nref} between TU{a}({fa}) and TU{b}({fb})")
        i = j
    print(sec, "unassigned runs", cnt, "bytes %x" % tot)
