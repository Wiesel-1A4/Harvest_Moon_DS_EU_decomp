import tulib
db = tulib.load()
its = db.sec_items(".data")
prev = None; inc = dec = 0; ex = []
for it in its:
    s = tulib.ascii_string(db, it)
    fr = [r for r in it.refs_in if r.kind == "function"]
    if s is not None and len(fr) == 1 and not [r for r in it.refs_in if r.kind != "function"]:
        f = fr[0].addr
        if prev is not None and prev[1] != f and abs(prev[1]-f) < 0x2000:
            if f > prev[1]: inc += 1
            else: dec += 1; ex.append((prev[0], prev[1], it.addr, f))
        prev = (it.addr, f)
    else:
        pass
print("increasing", inc, "decreasing", dec)
for e in ex[:40]: print("%08x(f %08x) -> %08x(f %08x)" % e)
