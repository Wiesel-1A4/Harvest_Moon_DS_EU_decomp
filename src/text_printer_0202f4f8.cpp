/*
 * TextPrinter: one single-byte character (1 x 2 tiles) - renders the glyph into the glyph buffer
 * and puts its two screen entries at the print position if they fit on the screen.
 */

#include "types.h"
#include "game/StateMachine.h"
#include "game/Containers.h"
#include "game/TextPrinter.h"

extern "C" {
extern char vtbl_LocalU16Buffer[];
extern char vtbl_RectObj[];  /* rectangle vtable */
/* min <= v <= max */
BOOL InRange_U32(const u32 *v, const u32 *min, const u32 *max);
void SizeBase_Construct(void *self, int w, int h);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
}

/* Rectangle {x, y, w, h} (vtable vtbl_RectObj, see RectObj in TalkState.h). */
struct PrintRect {
    void *vtable;  /* 0x00 */
    u32 x;         /* 0x04 */
    u32 y;         /* 0x08 */
    u32 w;         /* 0x0C */
    u32 h;         /* 0x10 */

    PrintRect(const u32 &x_, const u32 &y_, const u32 &w_, const u32 &h_)
        : vtable(vtbl_RectObj), x(x_), y(y_), w(w_), h(h_) {}

    BOOL Contains(const u32 &px, const u32 &py) const {
        BOOL r = FALSE;
        u32 bottom;
        u32 right = x + w - 1;
        if (InRange_U32(&px, &x, &right)) {
            bottom = y + h - 1;
            if (InRange_U32(&py, &y, &bottom)) {
                r = TRUE;
            }
        }
        return r;
    }
    /* Whether this rectangle lies completely inside `area`. */
    BOOL IsInside(const PrintRect &area) const {
        BOOL r = FALSE;
        if (area.Contains(x, y)) {
            u32 bottom = y + h - 1;
            u32 right = x + w - 1;
            if (area.Contains(right, bottom)) {
                r = TRUE;
            }
        }
        return r;
    }
    BOOL ContainsRect(const PrintRect &o) const {
        BOOL r = FALSE;
        if (Contains(o.x, o.y)) {
            u32 bottom = o.y + o.h - 1;
            u32 right = o.x + o.w - 1;
            if (Contains(right, bottom)) {
                r = TRUE;
            }
        }
        return r;
    }
};

static inline BOOL InsideA(const PrintRect &o, const PrintRect &area) {
    BOOL r = FALSE;
    if (area.Contains(o.x, o.y)) {
        u32 bottom = o.y + o.h - 1;
        u32 right = o.x + o.w - 1;
        if (area.Contains(right, bottom)) {
            r = TRUE;
        }
    }
    return r;
}

static inline BOOL InsideB(const PrintRect &area, const PrintRect &o) {
    BOOL r = FALSE;
    if (area.Contains(o.x, o.y)) {
        u32 bottom = o.y + o.h - 1;
        u32 right = o.x + o.w - 1;
        if (area.Contains(right, bottom)) {
            r = TRUE;
        }
    }
    return r;
}

/* Screen entries of consecutive characters with one palette. */
struct TileSeq {
    u32 palette;  /* 0x0 */
    u32 chr;      /* 0x4 */

    TileSeq(u32 p, u32 c) : palette(p), chr(c) {}
    ~TileSeq() {}

    template <int N> void Fill(Array<u16, N> *a) {
        u16 *end = a->End();
        for (u16 *p = a->Begin(); p != end; p++) {
            *p = (chr & 0x3FF) | ((palette << 28) >> 16);
            chr++;
        }
    }
    u16 Entry() const { return (chr & 0x3FF) | ((palette << 28) >> 16); }
    void Next() { chr++; }
};

template <class G> static inline void Generate(u16 *first, u16 *last, G gen) {
    for (; first != last; ++first) {
        *first = gen.Entry();
        gen.Next();
    }
}

template <class G> static inline void GenerateR(u16 *first, u16 *last, G &gen) {
    for (; first != last; ++first) {
        *first = gen.Entry();
        gen.Next();
    }
}

template <class G> static inline void GenerateC(u16 *first, u16 *last, const G &gen) {
    G &g = (G &)gen;
    for (; first != last; ++first) {
        *first = g.Entry();
        g.Next();
    }
}

/* Primary part {vptr, width, height} of the local tile buffer (SizeBase ctor SizeBase_Construct). */
struct TileBufBase {
    void *vtable;  /* 0x0 */
    int width;     /* 0x4 */
    int height;    /* 0x8 */

    TileBufBase(int w, int h) {
        SizeBase_Construct(this, w, h);
        vtable = vtbl_LocalU16Buffer;
    }
    ~TileBufBase() {}
};

/* Local u16 buffer of W x H screen entries over an Array<u16, W * H> (see U16Buf.h). */
template <int N> struct TileBuf : TileBufBase {
    void *arrVtable;   /* 0xC: Array<u16, N> */
    u16 m[N];          /* 0x10 */

    TileBuf(int w, int h, void *(*ctor)(void *), void *vt, void *avt) : TileBufBase(w, h) {
        ctor(&arrVtable);
        vtable = vt;
        arrVtable = avt;
    }
    ~TileBuf() {
        IArrayU16_DtorBody(&arrVtable);
        SizeBase_Dtor(this);
    }
    Array<u16, N> *Arr() { return (Array<u16, N> *)&arrVtable; }
};

extern "C" {

extern const u32 s_TextPrinter_DrawChar8_0;  /* glyph width in tiles (1) */
extern const u32 s_TextPrinter_DrawChar8_1;  /* glyph height in tiles (2) */
extern char _ZTVN2vt7U16Buf2E[];
extern char _ZTVN2vt7U16Buf2E[];
extern const u32 s_TextPrinter_DrawChar8_2[1];  /* screen origin x (0); y = [1] is read past the declared size (scheduling.md [HX]) */
void ScreenBuf_Blit(void *dst, void *src, int x, int y);
void *ArrayU16x2_Construct(void *self);
void TextPrinter_DrawChar8(int x, int y, int c, ScreenBuf *screen, u32 chr, u8 *glyphs, const TextStyle *style);
BOOL Font_DrawChar8(u8 *glyphs, int c, const TextStyleColors *colors);

/* Prints one single-byte character at the current position. */
// 0x0202f4f8
void TextPrinter_PutChar8(TextPrinter *self, int c) {
    TextPrinter_DrawChar8(self->unk2C + self->x, self->unk30 + self->y, c, (ScreenBuf *)self->screen, self->chr,
                  self->glyphs, (const TextStyle *)self->style);
    self->chr += 2;
    self->glyphs += 0x40;
    self->unk2C += 1;
}

/* Renders the glyph of c at glyphs (characters chr, chr + 1) and puts it on screen at (x, y). */
// 0x0202f56c
void TextPrinter_DrawChar8(int x, int y, int c, ScreenBuf *screen, u32 chr, u8 *glyphs, const TextStyle *style) {
    if (!Font_DrawChar8(glyphs, c, &style->colors)) {
        return;
    }
    TileBuf<2> buf(1, 2, ArrayU16x2_Construct, _ZTVN2vt7U16Buf2E + 0x8, _ZTVN2vt7U16Buf2E + 0x2c);
    u16 *end;
    TileSeq &seq = (TileSeq &)(const TileSeq &)TileSeq(style->unk0, chr);
    end = buf.Arr()->End();
    for (u16 *p = buf.Arr()->Begin(); p != end; p++) {
        *p = seq.Entry();
        seq.Next();
    }
    const PrintRect &o = PrintRect(x, y, s_TextPrinter_DrawChar8_0, s_TextPrinter_DrawChar8_1);
    const PrintRect &area = PrintRect(s_TextPrinter_DrawChar8_2[0], s_TextPrinter_DrawChar8_2[1], (const u32 &)screen->width,
                                      (const u32 &)screen->height);
    if (area.ContainsRect(o)) {
        ScreenBuf_Blit(screen, &buf, x, y);
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const u32 s_TextPrinter_DrawChar8_0 = 1;
extern const u32 s_TextPrinter_DrawChar8_1 = 2;
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
