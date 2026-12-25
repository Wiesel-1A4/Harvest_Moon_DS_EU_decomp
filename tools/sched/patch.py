"""Make patched copies of mwccarm 2.0/sp1p5 that expose its two instruction-scheduling passes.

usage (repo root): python tools/sched/patch.py        -> build/sched/cc_{none,nopre,nopost,nopress}

  cc_nopost   pass 1 only (pre-RA scheduling + RA, no post-RA pass): the order pass 2 starts from
  cc_nopre    pass 2 only (post-RA pass on the unscheduled code)
  cc_none     no scheduling: instruction-selection order (after RA; constants may be rematerialised)
  cc_nopress  both passes, register-pressure mode of pass 1 disabled (FUN_004fea00 returns 0)

Compile with them through fmatch: python tools/fmatch.py FILE ADDR --cc=<abs path>/build/sched/cc_nopost
(fmatch joins the --cc value to tools/mwccarm/, an absolute path replaces it). Only the copies in
build/ are patched; the original compiler is untouched.

Patch sites (mwccarm.exe 2.0/sp1p5, CodeGen.c driver FUN_00471850): the call of the scheduler
driver FUN_004ff8c0 before the stack-relative expansion/RA (va 0x471c4f, pass 1) and after the
final peephole (va 0x471d51, pass 2) are replaced by NOPs. See docs/idioms/scheduling.md [M9].
"""
import os
import shutil
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import paths  # noqa: E402

TEXT_VA, TEXT_RAW = 0x401000, 0x400
CALL_PASS1, CALL_PASS2 = 0x471c4f, 0x471d51
PRESSURE_TEST = 0x4fea00
NOP5 = b"\x90" * 5


def make(name, patches):
    src = str(paths.mwcc_dir("2.0/sp1p5"))
    d = os.path.join(ROOT, "build", "sched", name)
    os.makedirs(d, exist_ok=True)
    for f in os.listdir(src):
        p = os.path.join(src, f)
        if os.path.isfile(p):
            shutil.copy2(p, os.path.join(d, f))
    exe = os.path.join(d, "mwccarm.exe")
    data = bytearray(open(exe, "rb").read())
    for va, expect, new in patches:
        o = va - TEXT_VA + TEXT_RAW
        if expect is not None and data[o] != expect:
            sys.exit("unexpected byte at %#x: %02x" % (va, data[o]))
        data[o:o + len(new)] = new
    open(exe, "wb").write(bytes(data))
    print(d)


if __name__ == "__main__":
    make("cc_nopost", [(CALL_PASS2, 0xE8, NOP5)])
    make("cc_nopre", [(CALL_PASS1, 0xE8, NOP5)])
    make("cc_none", [(CALL_PASS1, 0xE8, NOP5), (CALL_PASS2, 0xE8, NOP5)])
    make("cc_nopress", [(PRESSURE_TEST, None, b"\x31\xc0\xc3")])
