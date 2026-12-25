#ifndef GAME_U16BUF_H
#define GAME_U16BUF_H

#include "types.h"
#include "game/Containers.h"
#include "game/StateMachine.h"

/*
 * u16 buffers (BG screen / palette data) of width x height entries: a SizeBase-like primary
 * part {vptr, width, height} (SizeBase constructor SizeBase_Construct(self, width, height),
 * intermediate vtable vtbl_LocalU16Buffer) with the ScreenBuf interface, and the entries in an array
 * object at +0xC (a secondary base in the original, whose methods are called through its
 * vtable). Loaded to VRAM by ScreenBuf_Load(buffer, loader, offset) / ScreenBuf_Blit.
 */

/*
 * Interface of the u16 buffers (abstract vtable vtbl_LocalU16Buffer = {D1 ScreenBuf_Dtor,
 * D0 ScreenBuf_DeletingDtor, 5 pure slots}). Declared polymorphic for the virtual calls only: never
 * constructed by the compiler.
 */
class ScreenBuf {
public:
    virtual ~ScreenBuf();
    virtual u16 &At(int i);              /* slot 2 (0x08) */
    virtual const u16 &At(int i) const;  /* slot 3 (0x0C) */
    virtual u16 *Data();                 /* slot 4 (0x10) */
    virtual const u16 *Data() const;     /* slot 5 (0x14) */
    virtual u32 ByteSize() const;        /* slot 6 (0x18) */

    int width;   /* 0x4 */
    int height;  /* 0x8 */

    int Width() const { return width; }
    u16 &At(int x, int y) { return At(x + y * width); }
    void Set(u32 x, u32 y, u16 v) {
        int w = Width();
        (Data() + y * w)[x] = v;
    }
    /* Screen entry: character + palette << 12. */
    void SetTile(u32 x, u32 y, int palette, int chr) {
        (Data() + y * Width())[x] = chr + (palette << 12);
    }
};

/*
 * u16 buffer over an embedded Array<u16, N> (N = width * height), constructed inline: SizeBase
 * ctor, vptr vtbl_LocalU16Buffer, the array's ctor, then the final vptrs (U16BUF_CONSTRUCT_).
 * Instances: the 32 x 24 BG screen (N = 768, vtable _ZTVN2vt9U16Buf768E, Array<u16,
 * 768> ctor ArrayU16x768_Construct); Array<u16, 32> (vtable _ZTVN2vt8U16Buf32E, D1
 * _ZN2vt8U16Buf32D1Ev, D0 _ZN2vt8U16Buf32D0Ev); Array<u16, 4> (2x2 tiles, vtables vtbl_ArrU16Buf4 /
 * vtbl_ArrU16Buf4_Array, D1 _ZN2vt7U16Buf4D1Ev, D0 _ZN2vt7U16Buf4D0Ev); ... (see the files that use them).
 */
template <int N> struct U16Buf {
    void *vtable;       /* 0x0 */
    int width;          /* 0x4 */
    int height;         /* 0x8 */
    Array<u16, N> arr;  /* 0xC */

    ScreenBuf *Buf() { return (ScreenBuf *)this; }
    IArray<u16> *Arr() { return (IArray<u16> *)&arr; }
};

/*
 * u16 buffer over a HeapArray<u16> (vtable _ZTVN2vt10HeapU16BufE, D1 _ZN2vt10HeapU16BufD1Ev,
 * D0 _ZN2vt10HeapU16BufD0Ev), e.g. the screens of a TextWindow (game/TextPrinter.h).
 */
struct HeapU16Buf {
    void *vtable;          /* 0x00 */
    int width;             /* 0x04 */
    int height;            /* 0x08 */
    HeapArray<u16> arr;    /* 0x0C */

    ScreenBuf *Buf() { return (ScreenBuf *)this; }
};

/*
 * Vtable shadows of the u16 buffers [T2] (game/VtShadow.h rules), for the files that own their
 * vtables and this-adjusting thunks: vt::U16BufBase is the primary part (ScreenBuf slots, named
 * Ptr/Data/ByteSize here because At(int) would also override the array's At), the array is a
 * secondary base at +0xC. `namespace vt { U16BUF_SHADOW(U16Buf22, Array<u16, 22>) }` declares a
 * class whose key function Ptr(int) the owning file defines (emits the vtable and the thunks
 * _ZThn12_N2vt8U16Buf22D1Ev / D0Ev, D1 thunk first: the array is a template); the other slots are
 * extern "C" functions with the mangled names. Used in diary_0201072c (N = 8..22) and
 * background_0200c190 (U16Buf32, HeapU16Buf).
 */
namespace vt {

class U16BufBase {
public:
    inline virtual ~U16BufBase();
    virtual u16 *Ptr(int i) = 0;
    virtual const u16 *Ptr(int i) const = 0;
    virtual u16 *Data() = 0;
    virtual const u16 *Data() const = 0;
    virtual u32 ByteSize() const = 0;
    int width;   /* 0x4 */
    int height;  /* 0x8 */
};

}  // namespace vt

#define U16BUF_SHADOW(NAME, BASE)                       \
    class NAME : public U16BufBase, public BASE {       \
    public:                                             \
        inline virtual ~NAME();                         \
        virtual u16 *Ptr(int i);                        \
        inline virtual const u16 *Ptr(int i) const;     \
        inline virtual u16 *Data();                     \
        inline virtual const u16 *Data() const;         \
        inline virtual u32 ByteSize() const;            \
    };

extern "C" char vtbl_LocalU16Buffer[];
extern "C" char _ZTVN2vt9U16Buf768E[];

/*
 * Inline constructor of a U16Buf member, everything through a pointer to the member (needs
 * SizeBase_Construct and the Array constructor declared).
 */
#define U16BUF_CONSTRUCT_(member, N, w, h, ctor, vt, avt) \
    do {                                                   \
        U16Buf<N> *p_ = &(member);                         \
        SizeBase_Construct(p_, w, h);                           \
        p_->vtable = vtbl_LocalU16Buffer;                        \
        ctor(&p_->arr);                                    \
        p_->vtable = vt;                                   \
        *(void **)&p_->arr = avt;                          \
    } while (0)
#define SCREEN_CONSTRUCT(member) \
    U16BUF_CONSTRUCT_(member, 768, 0x20, 0x18, ArrayU16x768_Construct, (_ZTVN2vt9U16Buf768E + 0x8), (_ZTVN2vt9U16Buf768E + 0x2c))
/* Inline destructor: Array part, then SizeBase (empty out-of-line bodies IArrayU16_DtorBody / SizeBase_Dtor). */
#define U16BUF_DESTROY(member)          \
    do {                                \
        IArrayU16_DtorBody(&(member).arr);   \
        SizeBase_Dtor(&(member));       \
    } while (0)

/* Copies screen data into the array of a U16Buf (size from the array's virtual Size()). */
#define U16BUF_COPY(src, buf)                            \
    do {                                                 \
        u32 size_ = (buf).arr.Size() * 2;                \
        MIi_CpuCopyFast((src), &(buf).arr.At(0), size_); \
    } while (0)
/* Flushes the array of a U16Buf from the data cache. */
#define U16BUF_FLUSH(buf)                         \
    do {                                          \
        u32 size_ = (buf).arr.Size() * 2;         \
        DC_FlushRange(&(buf).arr.At(0), size_);   \
    } while (0)

#endif
