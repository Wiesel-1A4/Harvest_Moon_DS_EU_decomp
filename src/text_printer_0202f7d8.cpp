/*
 * TextPrinter: two-byte (Shift-JIS) characters (2 x 2 tiles) and the printf-like formatter
 * (%c/%C char, %s/%S string, %d decimal, %D fullwidth decimal, %x hex, %X fullwidth hex, with a
 * decimal width for %d/%D; '\n' starts a new line two tiles lower).
 */

#include "types.h"
#include "stdarg.h"
#include "game/StateMachine.h"
#include "game/Containers.h"
#include "game/TextPrinter.h"
#include "game/data_table.h"

extern "C" char vtbl_CharArray20[];  /* Array<char, 20> vtable */
extern "C" char vtbl_CharArray36[];  /* Array<char, 36> vtable */

/* Local Array<char, 20> / Array<char, 36> (inline constructor only sets the vptr). */
struct CharArray20 {
    void *vtable;  /* 0x0 */
    char m[20];    /* 0x4 */

    CharArray20() { vtable = vtbl_CharArray20; }
    Array<char, 20> *Arr() { return (Array<char, 20> *)this; }
};

struct CharArray36 {
    void *vtable;  /* 0x0 */
    char m[36];    /* 0x4 */

    CharArray36() { vtable = vtbl_CharArray36; }
    Array<char, 36> *Arr() { return (Array<char, 36> *)this; }
};

extern "C" {
extern char vtbl_LocalU16Buffer[];
extern char vtbl_RectObj[];  /* rectangle vtable */
/* min <= v <= max */
BOOL InRange_U32(const u32 *v, const u32 *min, const u32 *max);
void SizeBase_Construct(void *self, int w, int h);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
}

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

extern const u32 s_TextPrinter_DrawChar16_0;  /* glyph width in tiles (2) */
extern const u32 s_TextPrinter_DrawChar16_1;  /* glyph height in tiles (2) */
extern char vtbl_LocalU16Buffer[];
extern char vtbl_RectObj[];
extern char vtbl_ArrU16Buf4[];
extern char vtbl_ArrU16Buf4_Array[];
extern char vtbl_CharArray20[];
extern const u32 s_TextPrinter_DrawChar8_2[1];  /* screen origin x (0); y = [1] is read past the declared size (scheduling.md [HX]) */
extern char vtbl_CharArray36[];
void ScreenBuf_Blit(void *dst, void *src, int x, int y);
void IArrayChar_DtorBody(void *self);
void *ArrayU16x4_Construct(void *self);
void TextPrinter_PutChar8(TextPrinter *self, int c);
void TextPrinter_PutChar16(TextPrinter *self, int code);
void TextPrinter_DrawChar16(int x, int y, int code, ScreenBuf *screen, u32 chr, u8 *glyphs, const TextStyle *style);
int TextPrinter_Format(TextPrinter *self, const char *fmt, va_list va);
void TextPrinter_PadTo(TextPrinter *self, int width, const char *text);
void Num_ToDec(IArray<char> *buf, int value);
void Num_ToHex(IArray<char> *buf, u32 value);
void Num_ToDecWide(IArray<char> *buf, int value);
void Num_ToHexWide(IArray<char> *buf, u32 value);
BOOL Font_HasChar8(int c);
BOOL Font_HasChar16(int code);
BOOL Font_DrawChar16(u8 *glyphs, int code, const TextStyleColors *colors);

/* Prints one two-byte character at the current position. */
// 0x0202f7d8
void TextPrinter_PutChar16(TextPrinter *self, int code) {
    TextPrinter_DrawChar16(self->unk2C + self->x, self->unk30 + self->y, code, (ScreenBuf *)self->screen, self->chr,
                  self->glyphs, (const TextStyle *)self->style);
    self->chr += 4;
    self->glyphs += 0x80;
    self->unk2C += 2;
}

/* Renders the glyph of code at glyphs (characters chr .. chr + 3) and puts it on screen at (x, y) (2 x 2 tiles). */
// 0x0202f84c
void TextPrinter_DrawChar16(int x, int y, int code, ScreenBuf *screen, u32 chr, u8 *glyphs, const TextStyle *style) {
    if (!Font_DrawChar16(glyphs, code, &style->colors)) {
        return;
    }
    TileBuf<4> buf(2, 2, ArrayU16x4_Construct, vtbl_ArrU16Buf4, vtbl_ArrU16Buf4_Array);
    u16 *end;
    TileSeq &seq = (TileSeq &)(const TileSeq &)TileSeq(style->unk0, chr);
    end = buf.Arr()->End();
    for (u16 *p = buf.Arr()->Begin(); p != end; p++) {
        *p = seq.Entry();
        seq.Next();
    }
    const PrintRect &o = PrintRect(x, y, s_TextPrinter_DrawChar16_0, s_TextPrinter_DrawChar16_1);
    const PrintRect &area = PrintRect(s_TextPrinter_DrawChar8_2[0], s_TextPrinter_DrawChar8_2[1], (const u32 &)screen->width,
                                      (const u32 &)screen->height);
    if (area.ContainsRect(o)) {
        ScreenBuf_Blit(screen, &buf, x, y);
    }
}

/* Prints `fmt` at tile position (x, y). */
// 0x0202fab8
void TextPrinter_Printf(TextPrinter *self, int x, int y, const char *fmt, ...) {
    va_list va;
    self->x = x;
    self->y = y;
    self->unk2C = 0;
    self->unk30 = 0;
    va_start(va, fmt);
    TextPrinter_Format(self, fmt, va);
}

// 0x0202faf4
void TextPrinter_VPrintf(TextPrinter *self, int x, int y, const char *fmt, va_list va) {
    self->x = x;
    self->y = y;
    self->unk2C = 0;
    self->unk30 = 0;
    TextPrinter_Format(self, fmt, va);
}

/* The formatter (unknown conversions and unprintable characters are retried forever). */
// 0x0202fb1c
int TextPrinter_Format(TextPrinter *self, const char *fmt, va_list va) {
    int i = 0;
    while (fmt[i] != 0) {
        int c = (u8)fmt[i];
        int next = (u8)fmt[i + 1];
        u16 code = (c << 8) | next;
        if (Font_HasChar16(code)) {
            TextPrinter_PutChar16(self, code);
            i += 2;
            continue;
        }
        switch (c) {
        case '\n':
            self->unk2C = 0;
            self->unk30 += 2;
            i++;
            break;
        case '%': {
            int width = 0;
            while (next >= '0' && next <= '9') {
                width = width * 10 + (next - '0');
                i++;
                next = (u8)fmt[i + 1];
            }
            switch (next) {
            case 'c':
            case 'C':
                TextPrinter_PutChar8(self, va_arg(va, u8));
                i += 2;
                break;
            case 's':
            case 'S':
                TextPrinter_Format(self, va_arg(va, const char *), va);
                i += 2;
                break;
            case 'd': {
                int v = va_arg(va, int);
                CharArray20 buf;
                Num_ToDec(buf.Arr(), v);
                TextPrinter_PadTo(self, width, &buf.Arr()->At(0));
                TextPrinter_Format(self, &buf.Arr()->At(0), va);
                i += 2;
                IArrayChar_DtorBody(&buf);
                break;
            }
            case 'D': {
                int v = va_arg(va, int);
                CharArray36 buf;
                Num_ToDecWide(buf.Arr(), v);
                TextPrinter_PadTo(self, width * 2, &buf.Arr()->At(0));
                TextPrinter_Format(self, &buf.Arr()->At(0), va);
                i += 2;
                IArrayChar_DtorBody(&buf);
                break;
            }
            case 'x': {
                u32 v = va_arg(va, u32);
                CharArray20 buf;
                Num_ToHex(buf.Arr(), v);
                TextPrinter_Format(self, &buf.Arr()->At(0), va);
                i += 2;
                IArrayChar_DtorBody(&buf);
                break;
            }
            case 'X': {
                u32 v = va_arg(va, u32);
                CharArray36 buf;
                Num_ToHexWide(buf.Arr(), v);
                TextPrinter_Format(self, &buf.Arr()->At(0), va);
                i += 2;
                IArrayChar_DtorBody(&buf);
                break;
            }
            }
            break;
        }
        default:
            if (Font_HasChar8(c)) {
                TextPrinter_PutChar8(self, c);
                i++;
            }
            break;
        }
    }
    return 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const u32 s_TextPrinter_DrawChar16_0 = 2;
extern const u32 s_TextPrinter_DrawChar16_1 = 2;
extern const MenuTemplates s_MenuTemplates_0214a668 = { { { 0, 3 }, { 0, 2 }, { 0, 4 } }, { { 4 }, { 6 }, { 5 }, { 3 }, { 2 } } };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
