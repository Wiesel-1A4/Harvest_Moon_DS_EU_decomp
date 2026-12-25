import re
p = "src/background_0200c190.cpp"
s = open(p, encoding="utf8").read()

hdr = '''#include "game/U16Buf.h"

/*
 * The file owns its data [T2]. Vtable shadows (U16BUF_SHADOW, game/U16Buf.h) of the two u16
 * buffers whose vtables sit in this TU's data, so that the compiler emits them together with the
 * this-adjusting thunks 0x0200ED28..0x0200ED68 (thunks in class definition order: HeapU16Buf
 * first). Key functions Ptr(int) 0x0200E890 / 0x0200E8B8.
 *
 * Data layout: compiler vtables always come after the other objects of their .data section, and
 * a class's vtable goes to the section that is current where the class is defined
 * (`#pragma section NAME begin/end`). The TU's .data is therefore split into three sections, each
 * created where its first object is defined (after the functions, address order):
 *   .data      data_02175b10 (const-ref temporaries, path pointer) + _ZTVN2vt8U16Buf32E
 *   bg_data2   data_02175b84..0x02175c7c + _ZTVN2vt10HeapU16BufE (class defined in bg_data2)
 *   bg_data3   0x02175cd0..0x02175e0c (vtable copies, the {0, 0} origin, ...)
 * followed by the three strings (own sections).
 */
#pragma define_section bg_data2 ".data" ".bss" abs32 RW
#pragma define_section bg_data3 ".data" ".bss" abs32 RW

typedef HeapArray<u16> HeapArrayU16;
typedef Array<u16, 32> ArrayU16_32;
namespace vt {
#pragma section bg_data2 begin
U16BUF_SHADOW(HeapU16Buf, HeapArrayU16)
#pragma section bg_data2 end
U16BUF_SHADOW(U16Buf32, ArrayU16_32)
}  // namespace vt
'''
s = s.replace('#include "game/U16Buf.h"\n', hdr, 1)

for cls, st in (("U16Buf32", "U16Buf<32>"), ("HeapU16Buf", "HeapU16Buf")):
    name = "_ZN2vt%d%s3PtrEi" % (len(cls), cls)
    pat = re.compile(r"(// 0x[0-9a-f]+\n)u16 \*%s\(%s \*self, int i\) \{\n    return &self->arr.At\(i\);\n\}\n" % (name, re.escape(st)))
    m = pat.search(s)
    assert m, cls
    rep = ('}  // extern "C"\n\n/* Key function: emits the vtable and the thunks [T2]. */\n' + m.group(1) +
           "u16 *vt::%s::Ptr(int i) {\n    ::%s *self = (::%s *)this;\n    return &self->arr.At(i);\n}\n\nextern \"C\" {\n" % (cls, st, st))
    s = s[:m.start()] + rep + s[m.end():]

# drop the asm thunks
a = s.index("// 0x0200ed28\nasm void _ZThn12_N2vt10HeapU16BufD1Ev(void) {")
b = s.index("}\n", s.index("asm void _ZThn12_N2vt8U16Buf32D0Ev(void) {")) + 2
s = s[:a] + "/* 0x0200ED28..0x0200ED68: the this-adjusting thunks of the shadows (compiler-generated). */\n" + s[b:]
open(p, "w", newline="\n").write(s)
