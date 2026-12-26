#include "types.h"
#include "stdarg.h"
#include "game/StateMachine.h"
#include "game/PlacementNew.h"
#include "game/TextPrinter.h"
#include "game/UiScreen.h"
#include "game/GameData.h"

extern "C" void *_Znam(u32 size);
extern "C" void _ZdaPv(void *p);
/* Item attached to a text window row: drawable; icon buttons have their touch area at +0x1C. */
struct TextWindowItem : public UiDrawable {
    u8 unk14[8];        /* 0x14 */
    UiTouchArea touch;  /* 0x1C: touch area (kind 1 items) */
};

/* Touch area state after the pen left it: released (1) if it was pressed, else idle. */
static inline void TouchArea_Release(UiTouchArea *t) {
    t->state = (t->state & 2) ? 1 : 0;
}

static inline UiButtonY *Button(TextWindowButton *b) { return (UiButtonY *)b; }

extern "C" char vtbl_RectObj[];
extern "C" BOOL InRange_U32(const u32 *v, const u32 *min, const u32 *max);

/* Polymorphic base part (vptr) with an empty inline destructor. */
struct VtBase {
    void *vtable;  /* 0x00 */
    VtBase(void *vt) : vtable(vt) {}
    ~VtBase() {}
};

/* Rectangle in tiles (local object, vtable vtbl_RectObj). */
struct TileRect : VtBase {
    u32 x;  /* 0x04 */
    u32 y;  /* 0x08 */
    u32 w;  /* 0x0C */
    u32 h;  /* 0x10 */

    TileRect(u32 x, u32 y, u32 w, u32 h) : VtBase(vtbl_RectObj), x(x), y(y), w(w), h(h) {}
    u32 Right() const { return x + w - 1; }
    u32 Bottom() const { return y + h - 1; }
    BOOL Contains(const u32 &px, const u32 &py) const {
        BOOL res = FALSE;
        u32 bottom;
        u32 right;
        if (InRange_U32(&px, &x, &(right = Right())) && InRange_U32(&py, &y, &(bottom = Bottom()))) {
            res = TRUE;
        }
        return res;
    }
};

/* HeapArray::Resize (inline): frees the old data, allocates n elements. */
template <class T> static inline void HeapArray_Resize(HeapArray<T> *a, int n) {
    if (!a->Offset()) {
        _ZdaPv(a->data);
        a->count = 0;
    }
    a->count = n;
    a->data = (T *)_Znam(n * sizeof(T));
}

/*
 * Local Array<char, 20> (vtable vtbl_CharArray20 = {D1 CharArray20_Dtor, D0 CharArray20_DeletingDtor, the
 * Array<char, 20> methods below}); destroyed with the IArray<char> destructor body IArrayChar_DtorBody.
 */
extern "C" char vtbl_CharArray20[];

struct CharArray20 {
    void *vtable;  /* 0x0 */
    char m[20];    /* 0x4 */

    CharArray20() { vtable = vtbl_CharArray20; }
    Array<char, 20> *Arr() { return (Array<char, 20> *)this; }
};

extern "C" {

extern u8 *s_WindowFrameTemplates[];  /* frame templates per kind */
extern char vtbl_HeapArrayU8[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char vtbl_LocalU16Buffer[];
extern char vtbl_SizeBase[];
extern char vtbl_RectObj[];
extern char _ZTVN2vt10HeapU16BufE[];
extern char _ZTV17UiTouchButtonDown[];
extern char _ZTV17UiTouchButtonDown[];
extern char _ZTV15UiTouchButtonUp[];
extern char _ZTV15UiTouchButtonUp[];
extern char vtbl_MenuButton[];
extern char vtbl_MenuButton_Touch[];
extern const u32 g_VramFreeOffset;
extern TextStyle g_TextStyle2;
extern char vtbl_CharArray20[];
extern char vtbl_TextPrinter[];
extern char s_CardListCells[];
extern char s_TabTiles[];
extern char s_TabTiles_FR[];
extern char s_TabPalette[];
extern GameData *g_GameData;
extern u8 g_TouchFlags;
extern u16 g_TouchY;
extern u16 g_TouchX;
BOOL InRange_U32(const u32 *v, const u32 *min, const u32 *max);
HeapArray<u16> *HeapArrayU16_Construct(HeapArray<u16> *self);
void IArrayChar_DtorBody(void *self);
BOOL TouchArea_IsPressedRepeat(UiTouchArea *self);
void *UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
void CellSprite_SetAnimation(void *self, void *cells, int a2, int a3);
u16 TextRenderer_VPrintAt(TextRenderer *self, u16 chr, ScreenBuf *screen, int x, int y, const char *fmt, va_list va);
void TextRenderer_PutTileChar(TextRenderer *self, ScreenBuf *screen, u32 x, u32 y, u32 c);
void ScreenBuf_SetPalette(ScreenBuf *screen, u32 x, u32 y, u32 w, u32 h, int palette);
void TextWindow_ScrollTo(TextWindow *self, int scrollY);
BOOL TextWindow_IsTouched(TextWindow *self);
void TextWindow_UpdateItemPositions(TextWindow *self);
void HeapU16Buf_Construct(HeapU16Buf *self);
void TextPrinter_VPrintf(TextPrinter *self, int x, int y, const char *fmt, va_list va);
void Num_ToDec(IArray<char> *buf, int value);
void *_Znam(u32 size);
void _ZdaPv(void *p);
int Sound_PlaySeq(int se, int a1);
void GX_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG0Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG0Char(const void *src, u32 offset, u32 size);
void GX_LoadBG1Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void GX_LoadBG2Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void MI_DmaCopy32(u32 dma, const void *src, void *dst, u32 size);
void MIi_CpuClear16(u16 data, void *dest, u32 size);
void MIi_CpuCopy32(const void *src, void *dest, u32 size);
void MIi_CpuClearFast(u32 data, void *dest, u32 size);

// 0x0202d548
TextRenderer *TextRenderer_Construct(TextRenderer *self, u8 mainEngine) {
    *(void **)&self->buf = vtbl_HeapArrayU8;
    self->buf.count = 0;
    self->buf.data = NULL;
    self->style.unk0 = g_TextStyle2.unk0;
    self->style.colors.w0 = g_TextStyle2.colors.w0;
    self->style.colors.w1 = g_TextStyle2.colors.w1;
    self->style.colors.w2 = g_TextStyle2.colors.w2;
    self->style.colors.w3 = g_TextStyle2.colors.w3;
    self->mainEngine = mainEngine;
    HeapArray<u8> *buf = &self->buf;
    if (!buf->Offset()) {
        _ZdaPv(buf->data);
        buf->count = 0;
    }
    buf->count = 0x800;
    buf->data = (u8 *)_Znam(0x800);
    u16 chr = g_VramFreeOffset / 32;
    self->areaChr[0] = chr;
    self->areaChr[1] = chr;
    self->chr = self->areaChr[1];
    self->vramOffset = 0x18000;
    self->area = 1;
    return self;
}

// 0x0202d60c
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr) {
    self->areaChr[0] = chr;
    if (self->area == 0) {
        self->chr = chr;
    }
}

// 0x0202d620
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr) {
    self->areaChr[1] = chr;
    if (self->area == 1) {
        self->chr = chr;
    }
}

// 0x0202d634
void TextRenderer_UseArea0(TextRenderer *self) {
    self->areaChr[self->area] = self->chr;
    self->area = 0;
    self->vramOffset = 0x4000;
    self->chr = self->areaChr[0];
}

// 0x0202d660
void TextRenderer_UseArea1(TextRenderer *self) {
    self->areaChr[self->area] = self->chr;
    self->area = 1;
    self->vramOffset = 0x18000;
    self->chr = self->areaChr[1];
}

// 0x0202d68c
u16 TextRenderer_Print(TextRenderer *self, ScreenBuf *screen, int x, int y, const char *fmt, ...) {
    u16 chr = self->chr;
    va_list va;
    va_start(va, fmt);
    self->chr += TextRenderer_VPrintAt(self, chr, screen, x, y, fmt, va);
    return chr;
}

// 0x0202d6f0
u16 TextRenderer_PrintAt(TextRenderer *self, u16 chr, ScreenBuf *screen, int x, int y, const char *fmt, ...) {
    va_list va;
    va_start(va, fmt);
    return TextRenderer_VPrintAt(self, chr, screen, x, y, fmt, va);
}

// 0x0202d730
u16 TextRenderer_VPrintAt(TextRenderer *self, u16 chr, ScreenBuf *screen, int x, int y, const char *fmt, va_list va) {
    TextPrinter printer;
    TextPrinter_Construct(&printer, screen, chr, &self->buf.At(0), &self->style);
    TextPrinter_VPrintf(&printer, x, y, fmt, va);
    int n = (u16)printer.chr - chr;
    u8 *p = &self->buf.At(0);
    u32 size = n * 32;
    DC_FlushRange(p, size);
    u32 base = self->mainEngine ? 0x06000000 : 0x06200000;
    base += self->vramOffset + chr * 32;
    MI_DmaCopy32(3, &self->buf.At(0), (void *)base, size);
    return n;
}

// 0x0202d80c
void TextRenderer_PutTileChar(TextRenderer *self, ScreenBuf *screen, u32 x, u32 y, u32 c) {
    if (c <= '9' && c >= '0') {
        c -= 0x1D;
    } else {
        switch (c) {
        case ' ':
            c = 1;
            break;
        case '%':
            c = 0x1F;
            break;
        case 'H':
            c = 0xF;
            break;
        case 'c':
            c = 0x1E;
            break;
        case '=':
            c = 0x20;
            break;
        case 'G':
            c = 0x22;
            break;
        case 'L':
            c = 0x21;
            break;
        case 'x':
            c = 0x1D;
            break;
        }
    }
    screen->Set(x, y, c);
}

// 0x0202d8dc
void TextRenderer_PrintTiles(TextRenderer *self, ScreenBuf *screen, u32 x, u32 y, const char *fmt, ...) {
    va_list va;
    va_start(va, fmt);
    while (*fmt != 0) {
        char c = *fmt++;
        if (c == '&') {
            int width = 0;
            int i;
            u32 d = *fmt++;
            while (d >= '0' && d <= '9') {
                width = width * 10 + (d - '0');
                d = *fmt++;
            }
            if (d == 'd') {
                int value = va_arg(va, int);
                CharArray20 buf;
                Num_ToDec(buf.Arr(), value);
                const char *s = &buf.Arr()->At(0);
                const char *p = s;
                while (*p != 0) {
                    p++;
                    width--;
                }
                for (i = 0; i < width; i++) {
                    TextRenderer_PutTileChar(self, screen, x, y, ' ');
                    x++;
                }
                while (*s != 0) {
                    TextRenderer_PutTileChar(self, screen, x++, y, *s++);
                }
                IArrayChar_DtorBody(&buf);
            } else if (d == 'H') {
                int k;
                int n = va_arg(va, int);
                for (k = 0; k < n; k++) {
                    TextRenderer_PutTileChar(self, screen, x++, y, 'H');
                }
                for (; n < width; n++) {
                    TextRenderer_PutTileChar(self, screen, x++, y, ' ');
                }
            }
        } else {
            TextRenderer_PutTileChar(self, screen, x, y, c);
            x++;
        }
    }
}

// 0x0202db20
void *CharArray20_Dtor(void *self) {
    IArrayChar_DtorBody(self);
    return self;
}

/*
 * Text window frame box. The counters are `int` while the coordinates are u32 [NX]: every u32 use of a
 * counter is a typcon(i) / typcon(j) CSE temp (loop 1's two registers = i and its u32 copy), `x + 1`
 * is a CSE temp, and i's later loops are split lifetimes, which gives the ROM's numbering. The bottom
 * edge starts at column 1, not x + 1 (as in the original).
 */
// 0x0202db34
void TextRenderer_DrawFrameBox(TextRenderer *self, ScreenBuf *screen, u32 x, u32 y, u32 w, u32 h) {
    int i, j;
    screen->Set(x, y, 2);
    for (i = x + 1; i < x + w - 1; i++) {
        screen->Set(i, y, 3);
    }
    screen->Set(i, y, 4);
    for (j = y + 1; j < y + h - 1; j++) {
        screen->Set(x, j, 8);
        for (i = x + 1; i < x + w - 1; i++) {
            screen->Set(i, j, 1);
        }
        screen->Set(i, j, 9);
    }
    screen->Set(x, j, 5);
    for (i = 1; i < x + w - 1; i++) {
        screen->Set(i, j, 6);
    }
    screen->Set(i, j, 7);
}

// 0x0202dd64
void TextRenderer_SetGaugeTiles(TextRenderer *self, u16 tile, u8 palette) {
    self->unk14 = tile;
    self->unk13 = palette;
}

// 0x0202dd70
void TextRenderer_DrawGauge(TextRenderer *self, ScreenBuf *screen, u32 x, u32 y, int cells, u32 value, int palette) {
    int pal = self->unk13 + palette;
    screen->SetTile(x, y, pal, self->unk14 + 9);
    x++;
    while (value >= 8) {
        value -= 8;
        screen->SetTile(x, y, pal, self->unk14 + 8);
        x++;
        cells--;
    }
    if (value != 0) {
        screen->SetTile(x, y, pal, self->unk14 + value);
        x++;
        cells--;
    }
    while (cells > 0) {
        value -= 8;
        screen->SetTile(x, y, pal, self->unk14);
        x++;
        cells--;
    }
    screen->SetTile(x, y, pal, self->unk14 + 9 + 0x400);
}

// 0x0202df00
void TextRenderer_DrawCenterGauge(TextRenderer *self, ScreenBuf *screen, u32 x, u32 y, int cells, u32 left, u32 right) {
    int n;
    x += cells >> 1;
    int half = cells >> 1;
    u32 start = x + 1;
    n = half;
    while (left >= 8) {
        left -= 8;
        screen->SetTile(x, y, self->unk13, self->unk14 + 8 + 0x400);
        x--;
        n--;
    }
    if (left != 0) {
        screen->SetTile(x, y, self->unk13, self->unk14 + 0x400 + left);
        x--;
        n--;
    }
    while (n > 0) {
        screen->SetTile(x, y, self->unk13, self->unk14 + 0x400);
        x--;
        n--;
    }
    screen->SetTile(x, y, self->unk13, self->unk14 + 9);
    x = start;
    while (right >= 8) {
        right -= 8;
        screen->SetTile(x, y, self->unk13 + 1, self->unk14 + 8);
        x++;
        half--;
    }
    if (right != 0) {
        screen->SetTile(x, y, self->unk13 + 1, self->unk14 + right);
        x++;
        half--;
    }
    while (half > 0) {
        screen->SetTile(x, y, self->unk13 + 1, self->unk14);
        x++;
        half--;
    }
    screen->SetTile(x, y, self->unk13, self->unk14 + 9 + 0x400);
}

// 0x0202e1d0
void *CharArray20_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

// 0x0202e1e4
template <> int Array<char, 20>::Offset() const { return 0; }

// 0x0202e1ec
template <> const char &Array<char, 20>::At(int i) const { return m[i]; }

// 0x0202e1f8
template <> char &Array<char, 20>::At(int i) { return m[i]; }

// 0x0202e204
template <> int Array<char, 20>::Size() const { return 20; }

// 0x0202e20c
template <> const char *Array<char, 20>::End() const { return m + 20; }

// 0x0202e214
template <> char *Array<char, 20>::End() { return m + 20; }

// 0x0202e21c
template <> const char *Array<char, 20>::Begin() const { return m; }

// 0x0202e224
template <> char *Array<char, 20>::Begin() { return m; }

extern "C" {

// 0x0202e22c
void ScreenBuf_Load(ScreenBuf *buf, void (*load)(const void *src, u32 offset, u32 size), u32 offset) {
    DC_FlushRange(buf->Data(), buf->ByteSize());
    load(buf->Data(), offset, buf->ByteSize());
}

// 0x0202e2a0
void ScreenBuf_SetPalette(ScreenBuf *screen, u32 x, u32 y, u32 w, u32 h, int palette) {
    palette <<= 12;
    u16 *p = &(screen->Data() + y * screen->Width())[x];
    for (u32 j = 0; j < h; j++) {
        for (u32 i = 0; i < w; i++) {
            *p = (*p & 0xFFF) + palette;
            p++;
        }
        p += screen->width - w;
    }
}

}  // extern "C"

/* HeapU16Buf inline constructor. */
static inline void TextWinScreen_Construct(HeapU16Buf *p) {
    HeapU16Buf_Construct(p);
    p->vtable = vtbl_LocalU16Buffer;
    HeapArrayU16_Construct(&p->arr);
    p->vtable = (_ZTVN2vt10HeapU16BufE + 0x8);
    *(void **)&p->arr = (_ZTVN2vt10HeapU16BufE + 0x2c);
}

extern "C" {

/* Inline constructor of a scroll button (UiButtonY): id, y, touch rectangle (-16, ty, 24, 20). */
#define TW_BUTTON_CONSTRUCT(member, id, py, ty, vt0, vt30)       \
    do {                                                         \
        UiButtonY *ptr = Button(&(member));                      \
        UiButtonSprite_ConstructAt(ptr, id, 0, 1, 0xf8, py);     \
        ptr->touch.vtable = (_ZTV11UiTouchBase + 0x8);           \
        ptr->touch.x = -0x10;                                    \
        ptr->touch.y = ty;                                       \
        ptr->touch.w = 0x18;                                     \
        ptr->touch.h = 0x14;                                     \
        ptr->touch.state = 0;                                    \
        *(void **)ptr = (_ZTV12UiButtonBase + 0x8);              \
        ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24);         \
        *(void **)ptr = vtbl_MenuButton;                           \
        ptr->touch.vtable = vtbl_MenuButton_Touch;                       \
        ptr->baseY = py;                                         \
        *(void **)ptr = (vt0);                                   \
        ptr->touch.vtable = (vt30);                              \
    } while (0)

/* Constructor: screen, the up/down scroll buttons, frame screen, scroll steps 4/4. */
// 0x0202e334
TextWindow *TextWindow_Construct(TextWindow *self, int main) {
    TextWinScreen_Construct(&self->screen);
    TW_BUTTON_CONSTRUCT(self->up, 0x3e8, 0, -0x10, (_ZTV15UiTouchButtonUp + 0x8), (_ZTV15UiTouchButtonUp + 0x24));
    TW_BUTTON_CONSTRUCT(self->down, 0x3e9, 0xb0, -4, (_ZTV17UiTouchButtonDown + 0x8),
                        (_ZTV17UiTouchButtonDown + 0x24));
    HeapU16Buf *f = &self->frame;
    HeapU16Buf_Construct(f);
    HeapArray<u16> *a = &f->arr;
    f->vtable = vtbl_LocalU16Buffer;
    HeapArrayU16_Construct(a);
    f->vtable = (_ZTVN2vt10HeapU16BufE + 0x8);
    *(void **)a = (_ZTVN2vt10HeapU16BufE + 0x2c);
    self->mainEngine = main;
    self->step = 4;
    self->slowStep = 4;
    return self;
}
/*
 * Sets the window up: a 32 x `rows` screen, shown at tile (x, y), w x h tiles; loads the window font
 * (language 2 has its own) to BG0 and BG1 characters and places the scroll buttons. The font size
 * comes from an end symbol at 0x021928CC that is another relocation than s_TabTiles_FR (two pool
 * words): written as `s_TabPalette - 0x460` (same address).
 */
// 0x0202e4ec
void TextWindow_Setup(TextWindow *self, int x, int y, int w, int h, int rows) {
    self->screen.width = 0x20;
    self->screen.height = rows;
    HeapArray_Resize(&self->screen.arr, rows * 0x20);
    self->height = rows;
    self->rows = rows;
    self->x = x;
    self->y = y;
    self->w = w;
    self->visibleRows = h;
    self->scrollY = 0;
    self->maxScroll = (self->rows - h) * 8;
    self->count = 0;
    if (self->mainEngine) {
        if (g_GameData->language == 2) {
            u32 size = (s_TabPalette - 0x460) - s_TabTiles;
            GX_LoadBG1Char(s_TabTiles_FR, 0, size);
            GX_LoadBG0Char(s_TabTiles_FR, 0, size);
        } else {
            u32 size = (s_TabPalette - 0x460) - s_TabTiles;
            GX_LoadBG1Char(s_TabTiles, 0, size);
            GX_LoadBG0Char(s_TabTiles, 0, size);
        }
    } else {
        if (g_GameData->language == 2) {
            u32 size = (s_TabPalette - 0x460) - s_TabTiles;
            GXS_LoadBG1Char(s_TabTiles_FR, 0, size);
            GXS_LoadBG0Char(s_TabTiles_FR, 0, size);
        } else {
            u32 size = (s_TabPalette - 0x460) - s_TabTiles;
            GXS_LoadBG1Char(s_TabTiles, 0, size);
            GXS_LoadBG0Char(s_TabTiles, 0, size);
        }
    }
    CellSprite_SetAnimation(&self->up, s_CardListCells, 0, 0);
    int upY = self->y * 8 + 0x10;
    self->up.y = upY << 8;
    self->up.baseY = upY;
    CellSprite_SetAnimation(&self->down, s_CardListCells, 1, 0);
    int downY = (self->y + self->visibleRows) * 8 - 0x10;
    self->down.y = downY << 8;
    self->down.baseY = downY;
    TextWindow_ScrollTo(self, self->scrollY);
    self->hasFrame = 0;
}
/* Enables the BG2 frame screen (all rows, or the visible rows + 4) and loads the font to BG0/BG2. */
// 0x0202e6f4
void TextWindow_InitFrame(TextWindow *self, int full) {
    if (full) {
        self->frameRows = self->rows;
    } else {
        self->frameRows = self->visibleRows + 4;
    }
    int rows = self->frameRows;
    self->frame.width = 0x20;
    self->frame.height = rows;
    HeapArray_Resize(&self->frame.arr, rows * 0x20);
    self->hasFrame = 1;
    self->fullFrame = full;
    if (self->mainEngine) {
        if (g_GameData->language == 2) {
            u32 size = (s_TabPalette - 0x460) - s_TabTiles;
            GX_LoadBG2Char(s_TabTiles_FR, 0, size);
            GX_LoadBG0Char(s_TabTiles_FR, 0, size);
        } else {
            u32 size = (s_TabPalette - 0x460) - s_TabTiles;
            GX_LoadBG2Char(s_TabTiles, 0, size);
            GX_LoadBG0Char(s_TabTiles, 0, size);
        }
    } else {
        if (g_GameData->language == 2) {
            u32 size = (s_TabPalette - 0x460) - s_TabTiles;
            GXS_LoadBG2Char(s_TabTiles_FR, 0, size);
            GXS_LoadBG0Char(s_TabTiles_FR, 0, size);
        } else {
            u32 size = (s_TabPalette - 0x460) - s_TabTiles;
            GXS_LoadBG2Char(s_TabTiles, 0, size);
            GXS_LoadBG0Char(s_TabTiles, 0, size);
        }
    }
}
/*
 * Draws the frame of kind `kind` (frame templates s_WindowFrameTemplates[kind]: top row +0x100, middle rows
 * +0x140 / +0x180 (alternating for kinds 6/8), bottom row +0x5C0; kind 2 uses +0x200 / +0x240) into the
 * window's screen (or into the frame screen when the window has one) after clearing `dst`.
 */
#pragma opt_strength_reduction off
// 0x0202e87c
void TextWindow_FillFrame(TextWindow *self, u8 *dst, int kind) {
    u8 *frame = s_WindowFrameTemplates[kind];
    int i;
    int n;
    u8 *p;
    switch (kind) {
    case 1:
    case 3:
        MIi_CpuClearFast(0, dst + 0x100, 0x500);
        if (self->hasFrame == 0) {
            MIi_CpuCopy32(frame + 0x100, &self->screen.arr.At(0), 0x40);
            for (i = 1; i < (n = self->rows - 1); i++) {
                MIi_CpuCopy32(frame + 0x140, (u8 *)&self->screen.arr.At(0) + i * 0x40, 0x40);
            }
            MIi_CpuCopy32(frame + 0x5c0, (u8 *)&self->screen.arr.At(0) + n * 0x40, 0x40);
        } else {
            int bytes = self->screen.arr.Size() * 2;
            MIi_CpuClearFast(0, &self->screen.arr.At(0), bytes);
            p = (u8 *)&self->frame.arr.At(0);
            MIi_CpuCopy32(frame + 0x100, p, 0x40);
            p += 0x40;
            for (i = 0; i < self->frameRows - 2; i++) {
                MIi_CpuCopy32(frame + 0x140, p, 0x40);
                p += 0x40;
            }
            MIi_CpuCopy32(frame + 0x5c0, p, 0x40);
        }
        break;
    case 6:
    case 8:
        MIi_CpuClearFast(0, dst + 0x100, 0x500);
        if (self->hasFrame == 0) {
            MIi_CpuCopy32(frame + 0x100, &self->screen.arr.At(0), 0x40);
            for (i = 1; i < (n = self->rows - 1); i += 2) {
                MIi_CpuCopy32(frame + 0x140, (u8 *)&self->screen.arr.At(0) + i * 0x40, 0x40);
                MIi_CpuCopy32(frame + 0x180, (u8 *)&self->screen.arr.At(0) + (i + 1) * 0x40, 0x40);
            }
            MIi_CpuCopy32(frame + 0x5c0, (u8 *)&self->screen.arr.At(0) + n * 0x40, 0x40);
        } else {
            int bytes = self->screen.arr.Size() * 2;
            MIi_CpuClearFast(0, &self->screen.arr.At(0), bytes);
            u8 *q = (u8 *)&self->frame.arr.At(0);
            int j;
            MIi_CpuCopy32(frame + 0x100, q, 0x40);
            q += 0x40;
            for (j = 0; j < self->frameRows - 2; j += 2) {
                MIi_CpuCopy32(frame + 0x140, q, 0x40);
                MIi_CpuCopy32(frame + 0x180, q + 0x40, 0x40);
                q += 0x80;
            }
            MIi_CpuCopy32(frame + 0x5c0, q, 0x40);
        }
        break;
    case 7:
        for (i = 4, n = 0x10e; i < 0x18; i++, n += 0x40) {
            MIi_CpuClear16(0, dst + n, 0x32);
        }
        MIi_CpuCopy32(frame + 0x100, &self->screen.arr.At(0), 0x40);
        for (i = 1; i < (n = self->rows - 1); i++) {
            MIi_CpuCopy32(frame + 0x140, (u8 *)&self->screen.arr.At(0) + i * 0x40, 0x40);
        }
        MIi_CpuCopy32(frame + 0x5c0, (u8 *)&self->screen.arr.At(0) + n * 0x40, 0x40);
        break;
    case 2:
        for (i = 8, n = 0x200; i < 0x18; i++, n += 0x40) {
            MIi_CpuClear16(0, dst + n, 0x40);
        }
        MIi_CpuCopy32(frame + 0x200, &self->screen.arr.At(0), 0x40);
        for (i = 1; i < (n = self->rows - 1); i++) {
            MIi_CpuCopy32(frame + 0x240, (u8 *)&self->screen.arr.At(0) + i * 0x40, 0x40);
        }
        MIi_CpuCopy32(frame + 0x5c0, (u8 *)&self->screen.arr.At(0) + n * 0x40, 0x40);
        break;
    }
}
#pragma opt_strength_reduction reset

// 0x0202edc0
void TextWindow_SetScrollSpeed(TextWindow *self, u16 step, u16 slowStep) {
    self->step = step;
    self->slowStep = slowStep;
}

// 0x0202edcc
void TextWindow_SetRows(TextWindow *self, u16 rows) {
    if (rows < self->visibleRows) {
        rows = self->visibleRows;
    }
    self->rows = rows;
    self->maxScroll = (self->rows - self->visibleRows) * 8;
    if (self->scrollY > self->maxScroll) {
        self->scrollY = self->maxScroll;
    }
    TextWindow_ScrollTo(self, self->scrollY);
}

// 0x0202ee10
void TextWindow_ScrollTo(TextWindow *self, int scrollY) {
    self->scrollY = scrollY;
    self->bgOffset = (s16)(scrollY & 7) - self->y * 8;
    TextWindow_UpdateItemPositions(self);
}

// 0x0202ee38
void TextWindow_Update(TextWindow *self, BOOL active) {
    if (!active) {
        return;
    }
    if (self->scrollY != 0) {
        UiDrawable *up = Button(&self->up);
        up->VCall3();
        if (self->up.touch.state & 2) {
            TextWindow_ScrollTo(self, self->scrollY - (TouchArea_IsPressedRepeat(&Button(&self->up)->touch) ? self->step : self->slowStep));
            if (self->up.touch.state == 2) {
                Sound_PlaySeq(0x6D, 2);
            }
        }
    } else {
        self->up.touch.state = (self->up.touch.state & 2) ? 1 : 0;
    }
    if (self->scrollY < self->maxScroll) {
        UiDrawable *down = Button(&self->down);
        down->VCall3();
        if (self->down.touch.state & 2) {
            TextWindow_ScrollTo(self, self->scrollY + (TouchArea_IsPressedRepeat(&Button(&self->down)->touch) ? self->step : self->slowStep));
            if (self->down.touch.state == 2) {
                Sound_PlaySeq(0x6D, 2);
            }
        }
    } else {
        self->down.touch.state = (self->down.touch.state & 2) ? 1 : 0;
    }
    if (TextWindow_IsTouched(self)) {
        TextWindowEntry *e = self->entries;
        for (int i = 0; i < self->count; i++) {
            if (e->kind == 1) {
                e->item->VCall3();
            }
            e++;
        }
    } else {
        TextWindowEntry *e = self->entries;
        int i = 0;
        for (; i < self->count; i++, e++) {
            if (e->kind == 1) {
                TextWindowItem *item = e->item;
                TouchArea_Release(&item->touch);
            }
        }
    }
}

// 0x0202eff0
void TextWindow_Draw(TextWindow *self, BOOL visible) {
    TextWindowEntry *e = self->entries;
    if (!visible) {
        return;
    }
    for (int i = 0; i < self->count; i++) {
        if (i >= 0xA0) {
            break;
        }
        e->item->VCall2();
        e++;
    }
    if (self->scrollY != 0) {
        UiDrawable *up = Button(&self->up);
        up->VCall2();
    }
    if (self->scrollY < self->maxScroll) {
        UiDrawable *down = Button(&self->down);
        down->VCall2();
    }
}

// 0x0202f07c
void TextWindow_LoadVram(TextWindow *self) {
    HeapArray<u16> *arr = &self->screen.arr;
    int row = self->scrollY >> 3;
    u16 *src = &arr->At(0) + row * 32;
    u32 size = (self->visibleRows + 1) * 64;
    DC_FlushRange(src, size);
    if (self->mainEngine) {
        GX_LoadBG1Scr(src, 0, size);
        *(vu32 *)0x04000014 = (self->bgOffset << 16) & 0x1FF0000;
    } else {
        GXS_LoadBG1Scr(src, 0, size);
        *(vu32 *)0x04001014 = (self->bgOffset << 16) & 0x1FF0000;
    }
    if (!self->hasFrame) {
        return;
    }
    row = self->scrollY >> 3;
    if (!self->fullFrame) {
        if (self->scrollY < 8) {
            row = 0;
        } else if (self->scrollY + 8 <= self->maxScroll) {
            row = ((row - 1) & 1) + 1;
        } else {
            row = self->frameRows - self->visibleRows;
        }
    }
    HeapArray<u16> *farr = &self->frame.arr;
    src = &farr->At(0) + row * 32;
    size = (self->visibleRows + 1) * 64;
    DC_FlushRange(src, size);
    if (self->mainEngine) {
        GX_LoadBG2Scr(src, 0, size);
        *(vu32 *)0x04000018 = (self->bgOffset << 16) & 0x1FF0000;
    } else {
        GXS_LoadBG2Scr(src, 0, size);
        *(vu32 *)0x04001018 = (self->bgOffset << 16) & 0x1FF0000;
    }
}

// 0x0202f1fc
BOOL TextWindow_IsTouched(TextWindow *self) {
    if ((g_TouchFlags & 0x13) != 0x10) {
        return FALSE;
    }
    u32 tx = g_TouchX >> 3;
    u32 ty = g_TouchY >> 3;
    BOOL result = FALSE;
    if (g_TouchFlags & 0x10) {
        if (TileRect(self->x, self->y, self->w, self->visibleRows).Contains(tx, ty)) {
            result = TRUE;
        }
    }
    return result;
}

// 0x0202f2f0
void TextWindow_AddItem(TextWindow *self, TextWindowItem *item) {
    if (self->count >= 0xA0) {
        return;
    }
    TextWindowEntry *e = &self->entries[self->count];
    e->item = item;
    e->kind = 0;
    e->y = self->y * 8 + (item->pos.y >> 8);
    self->count++;
    item->pos.y = (e->y - self->scrollY) << 8;
}

// 0x0202f348
void TextWindow_AddTouchItem(TextWindow *self, TextWindowItem *item) {
    if (self->count >= 0xA0) {
        return;
    }
    TextWindowEntry *e = &self->entries[self->count];
    e->item = item;
    e->kind = 1;
    e->y = self->y * 8 + (item->pos.y >> 8);
    self->count++;
    item->pos.y = (e->y - self->scrollY) << 8;
}

// 0x0202f3a0
void TextWindow_UpdateItemPositions(TextWindow *self) {
    TextWindowEntry *e = self->entries;
    for (int i = 0; i < self->count; i++, e++) {
        switch (e->kind) {
        case 0:
        case 1:
            e->item->pos.y = (e->y - self->scrollY) << 8;
            break;
        }
    }
}

// 0x0202f3f8
void TextWindow_SetItemPos(TextWindow *self, TextWindowItem *item, int x, int y) {
    TextWindowEntry *e = self->entries;
    for (int i = 0; i < self->count; i++, e++) {
        if (e->item == item) {
            e->y = y + self->y * 8;
            item->SetPos(x << 8, (e->y - self->scrollY) << 8);
            return;
        }
    }
}

// 0x0202f45c
void TextWindow_SetFramePalette(TextWindow *self, u32 x, u32 y, u32 w, u32 h, int palette) {
    ScreenBuf_SetPalette((ScreenBuf *)&self->frame, x, y, w, h, palette);
}

// 0x0202f484
void HeapU16Buf_Construct(HeapU16Buf *self) {
    self->vtable = vtbl_SizeBase;
    self->width = 0;
    self->height = 0;
}

// 0x0202f4a0
void TextPrinter_Construct(TextPrinter *self, void *screen, u32 chr, u8 *glyphs, const void *style) {
    const u32 *s = (const u32 *)style;
    self->vtable = vtbl_TextPrinter;
    self->screen = screen;
    self->chr = chr;
    self->glyphs = glyphs;
    self->style[0] = s[0];
    self->style[1] = s[1];
    self->style[2] = s[2];
    self->style[3] = s[3];
    self->style[4] = s[4];
    self->x = 0;
    self->y = 0;
    self->unk2C = 0;
    self->unk30 = 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void CharArray20_Dtor(void);
void CharArray20_DeletingDtor(void);
void _ZN5ArrayIcLi20EE5BeginEv(void);
void _ZNK5ArrayIcLi20EE5BeginEv(void);
void _ZN5ArrayIcLi20EE3EndEv(void);
void _ZNK5ArrayIcLi20EE3EndEv(void);
void _ZNK5ArrayIcLi20EE4SizeEv(void);
void _ZN5ArrayIcLi20EE2AtEi(void);
void _ZNK5ArrayIcLi20EE2AtEi(void);
void _ZNK5ArrayIcLi20EE6OffsetEv(void);
void IArrayChar_Dtor(void);
void IArrayChar_DeletingDtor(void);
void HeapArrayU8_Dtor(void);
void HeapArrayU8_DeletingDtor(void);
void HeapArrayU8_Begin(void);
void HeapArrayU8_BeginConst(void);
void HeapArrayU8_End(void);
void HeapArrayU8_EndConst(void);
void HeapArrayU8_Size(void);
void HeapArrayU8_At(void);
void HeapArrayU8_AtConst(void);
void HeapArrayU8_Offset(void);
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
#pragma explicit_zero_data on
u32 data_0217ab6c[] = {
    0x00000000, 0x00000000,
};
void *vtbl_CharArray20[] = {
    (void *)CharArray20_Dtor, (void *)CharArray20_DeletingDtor, (void *)_ZN5ArrayIcLi20EE5BeginEv,
    (void *)_ZNK5ArrayIcLi20EE5BeginEv, (void *)_ZN5ArrayIcLi20EE3EndEv, (void *)_ZNK5ArrayIcLi20EE3EndEv,
    (void *)_ZNK5ArrayIcLi20EE4SizeEv, (void *)_ZN5ArrayIcLi20EE2AtEi, (void *)_ZNK5ArrayIcLi20EE2AtEi,
    (void *)_ZNK5ArrayIcLi20EE6OffsetEv, NULL, NULL,
    (void *)IArrayChar_Dtor, (void *)IArrayChar_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
