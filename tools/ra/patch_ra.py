"""Make a copy of mwccarm 2.0/sp1p5 whose register colouring appends a dump to ra_dump.bin.

usage (repo root): python tools/ra/patch_ra.py [--list] [--out=DIR]   -> build/ra/cc_dump/
  --list  also print the disassembly of the stub (capstone, x86-32)
  --out   output directory instead of build/ra/cc_dump (e.g. to test a new stub while cc_dump is in use)

Then: python tools/ra/probe.py FILE.cpp [FUNC...] --cc=<abs>/build/ra/cc_dump --dump
(or run the compiler yourself and read ./ra_dump.bin with tools/ra/dump.py; the file lands in the
compiler's current directory and is appended to, never truncated).

What is patched (only the copy in build/ra/cc_dump; the original compiler is untouched):
  * va 0x513d8c in the Coloring.c driver FUN_00513ca0: `call FUN_00513930` (colour the simplify
    stack) -> `call STUB`.
  * STUB is written over FUN_004f50a0, FUN_004f5300 and FUN_004f5380 (0x4f50a0..0x4f5460, rest
    filled with int3). They are part of the ARM11 scheduler (reached only through the scheduler
    descriptor at 0x5e75e4; no call/jmp from outside 0x4f50a0..0x4f5bd0 lands in them), which
    -proc arm946e never uses (a copy with int3 at all ARM11-scheduler entry points compiled the 12
    largest src files fine, and cc_dump produces objects identical to the original compiler's).
  STUB(head): result = FUN_00513930(head); then appends one record to ra_dump.bin
  (CreateFileA OPEN_ALWAYS, SetFilePointer FILE_END, WriteFile via a 2 KB stack buffer, CloseHandle)
  and returns result.

Record (little endian), one per colouring attempt (a spill makes the driver retry -> more records):
  u32 magic 0x41524144 ('DARA'), u32 result (1 ok, 0 spill needed), u32 node count n (DAT_0063d00c)
  char name[] NUL-terminated: linkage name of the function (FUN_0048b590(DAT_0063a7b0) + 10)
  per node in colouring order (head first, following node+0x00):
    u16 index (+0x28), u16 reg (+0x2A, 0xFFFF none), u16 flags (+0x2C), u16 has_object (+0x04 != 0),
    [only if has_object: char objname[] NUL-terminated = Object(+0x04)->name(+8) + 10; compiler
    temporaries have names like @123],
    u32 spill cost (+0x0C), u16 N, N x u16 neighbour index (adjacency list at +0x32)
  u16 0xFFFF
  n x (u16 reg, u16 flags) for every node 0..n-1 after colouring (real registers are 0..15)

Each DARA record is followed by a PCOD record: the function's PCode at that colouring attempt, before
FUN_00513b00 rewrites virtual registers to the colours (so register operands hold vreg numbers):
  u32 magic 0x444F4350 ('PCOD')
  per block (list at DAT_0063a828, block->next +0x00): u32 block index (+0x1c), then per PCode
  (block+0x14 first, pcode->next +0x00):
    u16 opcode (+0x28; index into the opcode table at 0x5e774c, 0x1c bytes per entry: name, operand
    format, ...), u16 bytes +0x2a/+0x2b (0x2b: addressing/shift mode), u32 flags (+0x0c; 8 call,
    0x10 copy), u16 operand count (+0x2c), then per operand the raw 14 bytes (+0x2e + 14*i):
      +0 u8 kind (0 reg, 1 special reg, 2 immediate u32 at +2, 3 8-byte constant at +2,
      4 memory/symbol: Object* at +6, offset at +2, 6 label: PCodeLabel* at +2), +1 u8 register class
      (0 GPR, 0xff not allocated), +2 u16 flags (1 use, 2 def, 0x20 pair: the next operand is reg+1),
      +4 s16 register / vreg number
    followed, for kind 4, by the Object's name NUL-terminated (Object+8 -> name +10; "" if none), and
    for kind 6 by u32 index of the label's block (label+4 -> block+0x1c; 0xFFFFFFFF if none)
    u16 0xFFFF ends the block's PCode
  u32 0xFFFFFFFF ends the record
"""
import os
import shutil
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import paths  # noqa: E402

TEXT_VA, TEXT_RAW = 0x401000, 0x400
CALL_SITE = 0x513d8c          # e8 9f fb ff ff  call FUN_00513930
COLOUR = 0x513930
GET_NAME = 0x48b590           # Object -> HashNameNode* (linkage name, cached); name at +10
CUR_FUNC = 0x63a7b0           # Object* of the function being compiled (set by CodeGen FUN_00471850)
NODES = 0x63ba40              # IG node array pointer, node size 0x36
COUNT = 0x63d00c              # used virtual registers, class 0
STUB, STUB_END = 0x4f50a0, 0x4f5460
BLOCKS = 0x63a828             # first PCodeBlock (block->next +0x00, first PCode +0x14, index +0x1c)
PCOD_MAGIC = 0x444F4350       # 'PCOD'
IAT = {"SetFilePointer": 0x6012f4, "WriteFile": 0x6012f8, "CreateFileA": 0x601300, "CloseHandle": 0x6012c4}
BUF = 0x800                   # stack buffer [ebp-0x818, ebp-0x18)


class Asm:
    """Tiny x86-32 emitter: raw bytes plus rel32 jumps/calls to labels or absolute addresses."""

    def __init__(self, base):
        self.base, self.code, self.labels, self.fix = base, bytearray(), {}, []

    def b(self, *parts):
        for p in parts:
            self.code += bytes.fromhex(p) if isinstance(p, str) else p

    def d32(self, v):
        self.code += struct.pack("<I", v & 0xFFFFFFFF)

    def label(self, name):
        self.labels[name] = len(self.code)

    def rel(self, opcode, target):
        self.b(opcode)
        self.fix.append((len(self.code), target))
        self.code += b"\0\0\0\0"

    def call(self, t):
        self.rel("e8", t)

    def jmp(self, t):
        self.rel("e9", t)

    def jcc(self, cc, t):  # cc: 84 je/jz, 85 jne, 82 jb, 83 jae, 8e jle, 8f jg
        self.rel("0f" + cc, t)

    def calli(self, iat):  # call dword ptr [iat]
        self.b("ff15")
        self.d32(iat)

    def link(self):
        for pos, t in self.fix:
            dst = self.base + self.labels[t] if isinstance(t, str) else t
            struct.pack_into("<i", self.code, pos, dst - (self.base + pos + 4))
        return bytes(self.code)


def build_stub():
    a = Asm(STUB)
    # prologue: ebp frame; [ebp-0x10] result, [ebp-0x14] handle, [ebp-0x18] written, buffer below
    a.b("55", "89e5", "53", "56", "57", "81ec")
    a.d32(0x81c)
    a.b("ff7508")                       # push dword [ebp+8]   (head)
    a.call(COLOUR)
    a.b("83c404", "8945f0", "31ff")     # add esp,4; mov [ebp-0x10],eax; xor edi,edi
    # h = CreateFileA("ra_dump.bin", GENERIC_WRITE, FILE_SHARE_READ, 0, OPEN_ALWAYS, NORMAL, 0)
    a.b("6a00", "6880000000", "6a04", "6a00", "6a01", "6800000040", "68")
    a.fix.append((len(a.code), "fname_abs"))
    a.b("00000000")
    a.calli(IAT["CreateFileA"])
    a.b("8945ec", "83f8ff")             # mov [ebp-0x14],eax; cmp eax,-1
    a.jcc("84", "out")
    a.b("6a02", "6a00", "6a00", "50")   # SetFilePointer(h, 0, 0, FILE_END)
    a.calli(IAT["SetFilePointer"])
    a.b("b8")
    a.d32(0x41524144)
    a.call("put32")
    a.b("8b45f0")
    a.call("put32")                     # result
    a.b("a1")
    a.d32(COUNT)
    a.call("put32")                     # node count
    # function name
    a.b("a1")
    a.d32(CUR_FUNC)
    a.b("85c0")
    a.jcc("84", "noname")
    a.b("50")
    a.call(GET_NAME)
    a.b("83c404", "85c0")
    a.jcc("84", "noname")
    a.b("8d580a")                       # lea ebx,[eax+10]
    a.label("nl")
    a.b("0fb603")                       # movzx eax, byte [ebx]
    a.call("put8")
    a.b("84c0")
    a.jcc("84", "named")
    a.b("43")
    a.jmp("nl")
    a.label("noname")
    a.b("31c0")
    a.call("put8")
    a.label("named")
    # stack nodes
    a.b("8b7508")                       # mov esi,[ebp+8]
    a.label("node")
    a.b("85f6")
    a.jcc("84", "nodes_done")
    a.b("0fb74628")
    a.call("put16")                     # index
    a.b("0fb7462a")
    a.call("put16")                     # reg
    a.b("0fb7462c")
    a.call("put16")                     # flags
    a.b("8b4604", "f7d8", "19c0", "f7d8")   # eax = [esi+4] != 0
    a.call("put16")
    # Object name: HashNameNode *(obj+8), chars at +10 (written only when the node has an Object)
    a.b("8b4604", "85c0")
    a.jcc("84", "oname_done")
    a.b("8b5808", "85db")               # mov ebx,[eax+8]; test ebx,ebx
    a.jcc("84", "oname_empty")
    a.b("83c30a")                       # add ebx,10
    a.label("oname")
    a.b("0fb603")
    a.call("put8")
    a.b("84c0")
    a.jcc("84", "oname_done")
    a.b("43")
    a.jmp("oname")
    a.label("oname_empty")
    a.b("31c0")
    a.call("put8")
    a.label("oname_done")
    a.b("8b460c")
    a.call("put32")                     # spill cost
    a.b("31d2", "8b5e32")               # edx = 0; ebx = first edge
    a.label("cnt")
    a.b("85db")
    a.jcc("84", "cnt_done")
    a.b("42")
    a.call("edge")
    a.jmp("cnt")
    a.label("cnt_done")
    a.b("89d0")
    a.call("put16")                     # N
    a.b("8b5e32")
    a.label("nbr")
    a.b("85db")
    a.jcc("84", "nbr_done")
    a.call("edge")
    a.call("put16")
    a.jmp("nbr")
    a.label("nbr_done")
    a.b("8b36")                         # esi = esi->next
    a.jmp("node")
    a.label("nodes_done")
    a.b("b8ffff0000")
    a.call("put16")
    # all nodes: reg, flags
    a.b("8b35")
    a.d32(NODES)
    a.b("8b1d")
    a.d32(COUNT)
    a.label("all")
    a.b("85db")
    a.jcc("8e", "all_done")
    a.b("0fb7462a")
    a.call("put16")
    a.b("0fb7462c")
    a.call("put16")
    a.b("83c636", "4b")
    a.jmp("all")
    a.label("all_done")
    a.call("pcode")
    a.call("flush")
    a.b("ff75ec")
    a.calli(IAT["CloseHandle"])
    a.label("out")
    a.b("8b45f0", "81c4")
    a.d32(0x81c)
    a.b("5f", "5e", "5b", "5d", "c3")
    # edge(ebx = edge, esi = node) -> eax = other endpoint, ebx = next edge; clobbers ecx
    a.label("edge")
    a.b("0fbf4e28", "0fbf430e", "39c8")  # ecx = node idx; eax = e->b; cmp eax,ecx
    a.jcc("8f", "edge_b")
    a.b("0fbf430c", "8b5b08", "c3")     # other = e->a; next = [e+8]
    a.label("edge_b")
    a.b("8b5b04", "c3")                 # other = e->b; next = [e+4]
    # put8(al): buffer[edi++] = al; flush when full. Preserves all registers but edi.
    a.label("put8")
    a.b("88843d")
    a.d32(-0x818)
    a.b("47", "81ff")
    a.d32(BUF)
    a.jcc("83", "flush")
    a.b("c3")
    a.label("put16")
    a.call("put8")
    a.b("c1e808")
    a.jmp("put8")
    a.label("put32")
    a.b("50")
    a.call("put16")
    a.b("58", "c1e810")
    a.jmp("put16")
    # flush: WriteFile(h, buffer, edi, &written, 0); edi = 0
    a.label("flush")
    a.b("85ff")
    a.jcc("84", "flush_ret")
    a.b("60", "6a00", "8d45e8", "50", "57", "8d85")
    a.d32(-0x818)
    a.b("50", "ff75ec")
    a.calli(IAT["WriteFile"])
    a.b("61", "31ff")
    a.label("flush_ret")
    a.b("c3")
    # pcode: the PCOD record (see the docstring). edx = block, esi = PCode, ebx = operand, ecx = left
    a.label("pcode")
    a.b("b8")
    a.d32(PCOD_MAGIC)
    a.call("put32")
    a.b("8b15")
    a.d32(BLOCKS)                       # mov edx,[first block]
    a.label("blk")
    a.b("85d2")
    a.jcc("84", "blk_done")
    a.b("8b421c")                       # mov eax,[edx+0x1c]  block index
    a.call("put32")
    a.b("8b7214")                       # mov esi,[edx+0x14]  first PCode
    a.label("pc")
    a.b("85f6")
    a.jcc("84", "pc_done")
    a.b("0fb74628")
    a.call("put16")                     # opcode
    a.b("0fb7462a")
    a.call("put16")                     # bytes +0x2a, +0x2b
    a.b("8b460c")
    a.call("put32")                     # flags
    a.b("0fbf4e2c", "89c8")             # movsx ecx,word [esi+0x2c]; mov eax,ecx
    a.call("put16")                     # operand count
    a.b("8d5e2e")                       # lea ebx,[esi+0x2e]
    a.label("op")
    a.b("85c9")
    a.jcc("8e", "op_done")
    a.b("51", "31c9")                   # push ecx; xor ecx,ecx
    a.label("raw")
    a.b("0fb6040b")                     # movzx eax, byte [ebx+ecx]
    a.call("put8")
    a.b("41", "83f90e")                 # inc ecx; cmp ecx,14
    a.jcc("82", "raw")
    a.b("59", "8a03", "3c04")           # pop ecx; mov al,[ebx]; cmp al,4
    a.jcc("84", "op_obj")
    a.b("3c06")
    a.jcc("84", "op_lab")
    a.label("op_next")
    a.b("83c30e", "49")                 # add ebx,14; dec ecx
    a.jmp("op")
    a.label("op_obj")                   # kind 4: name of Object(+6)
    a.b("53", "8b5b06", "85db")         # push ebx; mov ebx,[ebx+6]; test ebx,ebx
    a.jcc("84", "obj_empty")
    a.b("8b5b08", "85db")               # mov ebx,[ebx+8]; test ebx,ebx
    a.jcc("84", "obj_empty")
    a.b("83c30a")
    a.label("obj_l")
    a.b("0fb603")
    a.call("put8")
    a.b("84c0")
    a.jcc("84", "obj_done")
    a.b("43")
    a.jmp("obj_l")
    a.label("obj_empty")
    a.b("31c0")
    a.call("put8")
    a.label("obj_done")
    a.b("5b")
    a.jmp("op_next")
    a.label("op_lab")                   # kind 6: Label(+2)->block(+4)->index(+0x1c)
    a.b("8b4302", "85c0")
    a.jcc("84", "lab_none")
    a.b("8b4004", "85c0")
    a.jcc("84", "lab_none")
    a.b("8b401c")
    a.jmp("lab_put")
    a.label("lab_none")
    a.b("83c8ff")                       # or eax,-1
    a.label("lab_put")
    a.call("put32")
    a.jmp("op_next")
    a.label("op_done")
    a.b("8b36")                         # esi = esi->next
    a.jmp("pc")
    a.label("pc_done")
    a.b("b8ffff0000")
    a.call("put16")
    a.b("8b12")                         # edx = edx->next
    a.jmp("blk")
    a.label("blk_done")
    a.b("83c8ff")
    a.call("put32")
    a.b("c3")
    a.label("fname")
    a.b(b"ra_dump.bin\0")
    # absolute address of the file name (not a rel32 fixup)
    fixes = a.fix
    a.fix = [f for f in fixes if f[1] != "fname_abs"]
    code = bytearray(a.link())
    for pos, t in fixes:
        if t == "fname_abs":
            struct.pack_into("<I", code, pos, STUB + a.labels["fname"])
    return bytes(code), a.labels["fname"]


def listing(code, n_code):
    from capstone import CS_ARCH_X86, CS_MODE_32, Cs
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    out = []
    for i in md.disasm(code[:n_code], STUB):
        out.append("%08x  %-20s %s %s" % (i.address, i.bytes.hex(), i.mnemonic, i.op_str))
    return out


def main():
    stub, n_code = build_stub()
    assert STUB + len(stub) <= STUB_END, hex(len(stub))
    lst = listing(stub, n_code)
    if sum(len(bytes.fromhex(l.split()[1])) for l in lst) != n_code:
        sys.exit("capstone could not decode the whole stub")
    if "--list" in sys.argv:
        print("\n".join(lst))

    src = str(paths.mwcc_dir("2.0/sp1p5"))
    d = os.path.join(ROOT, "build", "ra", "cc_dump")
    for arg in sys.argv[1:]:
        if arg.startswith("--out="):
            d = os.path.abspath(arg[6:])
    os.makedirs(d, exist_ok=True)
    for f in os.listdir(src):
        p = os.path.join(src, f)
        if os.path.isfile(p):
            shutil.copy2(p, os.path.join(d, f))
    exe = os.path.join(d, "mwccarm.exe")
    data = bytearray(open(exe, "rb").read())
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if struct.unpack_from("<H", data, pe + 24 + 70)[0] & 0x40:
        sys.exit("DYNAMICBASE set: unexpected image")

    def raw(va):
        return va - TEXT_VA + TEXT_RAW

    o = raw(CALL_SITE)
    if data[o:o + 5] != b"\xe8" + struct.pack("<i", COLOUR - CALL_SITE - 5):
        sys.exit("unexpected bytes at call site %#x: %s" % (CALL_SITE, data[o:o + 5].hex()))
    data[o:o + 5] = b"\xe8" + struct.pack("<i", STUB - CALL_SITE - 5)
    data[raw(STUB):raw(STUB_END)] = stub + b"\xcc" * (STUB_END - STUB - len(stub))
    open(exe, "wb").write(bytes(data))
    print("%s  (stub %d bytes at %#x)" % (d, len(stub), STUB))


if __name__ == "__main__":
    main()
