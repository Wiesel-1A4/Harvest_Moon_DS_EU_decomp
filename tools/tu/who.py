"""who.py ADDR... : show item at address, its incoming/outgoing references (2 levels)."""
import sys, tulib
db = tulib.load()
for a in sys.argv[1:]:
    it = db.item_at(int(a, 16))
    print(f"== {it} sec={it.sec} str={tulib.ascii_string(db, it)!r}")
    for r in sorted(it.refs_in, key=lambda x: x.addr):
        print(f"   <- {r} {r.sec}")
        if r.kind != "function":
            for r2 in sorted(r.refs_in, key=lambda x: x.addr):
                print(f"        <- {r2} {r2.sec}")
    outs = sorted(it.refs_out, key=lambda x: x.addr)
    if outs:
        print("   -> " + " ".join(f"{o.name}" for o in outs[:30]) + (" ..." if len(outs) > 30 else ""))
