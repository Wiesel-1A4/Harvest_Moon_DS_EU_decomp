#ifndef GAME_VTSHADOW_H
#define GAME_VTSHADOW_H

#include "types.h"

/*
 * Vtable shadows [TH]: declaration-only classes whose only job is to make mwcc emit a TU's vtables
 * (and the this-adjusting thunks of multiple-inheritance classes) when the TU owns its data.
 *
 * Rules (verified on mwcc 2.0/sp1p5 + mwld):
 *  - Every virtual function is `inline` and never defined (or a key function is defined in the
 *    owning file): including the header emits nothing, the slot functions stay extern "C"
 *    functions with the mangled names wherever the original has them.
 *  - A vtable is emitted strong by the TU defining its class's key function (first non-inline
 *    virtual), or weak by a TU that references it (a construction, e.g. in a never-called static
 *    function - dead-stripped at link, undefined references in it are fine).
 *  - mwld does NOT deduplicate weak (binding 13) data: a TU must emit exactly the vtable copies its
 *    original data range has (the original game has many identical copies), so real classes in
 *    shared headers must not get weak vtables by accident.
 *  - mwcc emits a TU's vtables after all its other shared .data objects, in reverse order of the
 *    class definitions, and the thunks (D0 thunk first) after all functions. So the classes must be
 *    defined in an order consistent with every TU using them. A class defined inside
 *    `#pragma section NAME begin/end` (a `#pragma define_section NAME ".data" ...` section) gets
 *    its vtable at the end of that section instead: data after a compiler vtable goes into
 *    further sections (docs/idioms/cpp_classes.md [T2]; U16Buf shadows: game/U16Buf.h).
 *  - Shadows of classes that have a real declaration elsewhere live in namespace vt.
 *
 * Copies of these vtables: vt::Scene (base of the scenes, D1 0x02001504, D0 0x02001554, two pure
 * slots, vfunc10 0x02001450; title_0212cb6c, field_scene_02117154, unk_020013a0), ClosingFile
 * (game/ClosingFile.h), vt::HeapArrayU32 (array of 4-byte elements, functions in main.cpp; title,
 * unk_020ac9a0), vt::ClosingFileB (a second self-closing file class, D1 0x02017578 / D0 0x02017638
 * in diary_0201072c.cpp; title).
 */
namespace vt {

class Scene {
public:
    inline virtual ~Scene();
    virtual void vfunc08() = 0;
    virtual void vfunc0C() = 0;
    inline virtual void vfunc10();
    int next;  /* 0x04 */
};

}  // namespace vt

#include "game/ClosingFile.h"

namespace vt {

class HeapArrayU32 {
public:
    inline virtual ~HeapArrayU32();
    inline virtual u32 *Begin();
    inline virtual const u32 *Begin() const;
    inline virtual u32 *End();
    inline virtual const u32 *End() const;
    inline virtual int Size() const;
    inline virtual u32 &At(int i);
    inline virtual const u32 &At(int i) const;
    inline virtual int Offset() const;  /* _ZNK2vt12HeapArrayU326OffsetEv: data == NULL */
    int count;  /* 0x4 */
    u32 *data;  /* 0x8 */
};

class ClosingFileB {
public:
    inline virtual ~ClosingFileB();
    u8 file[0x48];
};

/* Abstract class with vtable vtbl_PureVirtualBase (calendar_02009e54.cpp: empty D1, D0, two pure slots);
   copies in field_scene_02117154 and many DP2 files. */
class PureVirtualBase {
public:
    inline virtual ~PureVirtualBase();
    virtual void vfunc08() = 0;
    virtual void vfunc0C() = 0;
};

}  // namespace vt

#endif
