#ifndef GAME_TEXTPRINTER_H
#define GAME_TEXTPRINTER_H

#include "types.h"
#include "game/StateMachine.h"
#include "game/U16Buf.h"

/*
 * Text drawing into BG character/screen data (src/unk/unk_0202d548.cpp .. text_printer_0202fe30.cpp).
 */

/* ScreenBuf (interface of the u16 buffers), U16Buf<N>, HeapU16Buf: game/U16Buf.h */

/* Text drawing style (globals g_TextStyle / g_TextStyle2, set up at run time; 0x14 bytes). */
/* Glyph colours (palette indices, game/Font.h): w0 text, w1 background, w2 shadow next to the
   text (right/below), w3 outer shadow. */
struct TextStyleColors {
    u32 w0, w1, w2, w3;

    TextStyleColors(const TextStyleColors &o) : w0(o.w0), w1(o.w1), w2(o.w2), w3(o.w3) {}
};

struct TextStyle {
    u32 unk0;               /* 0x0 */
    TextStyleColors colors; /* 0x4 */

};

typedef HeapU16Buf TextWindowScreen;  // deprecated alias, see game/U16Buf.h

/* Touch area of a scroll button (UiTouchArea in UiScreen.h). */
struct TextWindowTouch {
    void *vtable;  /* 0x0 */
    s16 x;         /* 0x4 */
    s16 y;         /* 0x6 */
    s16 w;         /* 0x8 */
    s16 h;         /* 0xA */
    int state;     /* 0xC: 2 = just touched, 3 = held, 1 = released */
};

/* Scroll button (UiButtonY in UiScreen.h, 0x44 bytes). */
struct TextWindowButton {
    void *vtable;           /* 0x00 */
    s32 x;                  /* 0x04: UiPos, 24.8 fixed point */
    s32 y;                  /* 0x08 */
    u8 unkC[0x24];          /* 0x0C */
    TextWindowTouch touch;  /* 0x30 */
    int baseY;              /* 0x40 */
};

/* Drawable attached to a text window row (UiDrawable; icon buttons have their touch area at +0x1C). */
struct TextWindowItem;

/* Object attached to a text window row (8 bytes); its y position follows the scrolling. */
struct TextWindowEntry {
    TextWindowItem *item;  /* 0x0 */
    u8 kind;               /* 0x4: 0 = positioned, 1 = also updated (touch) */
    u8 pad5;
    s16 y;                 /* 0x6: pixels from the top of the window's BG */
};

/*
 * Scrolling text window (0x5D8 bytes, ctor TextWindow_Construct(self, main)) in src/unk/unk_0202d548.cpp:
 * a BG1 screen of `rows` text rows of which `visibleRows` are shown at tile row `y` (set up by
 * TextWindow_Setup, scrolled by TextWindow_ScrollTo), up/down scroll buttons, up to 0xA0 attached objects
 * (TextWindow_AddItem / TextWindow_AddTouchItem) and an optional BG2 frame screen at +0x5C0 (TextWindow_InitFrame,
 * filled by TextWindow_FillFrame). Update TextWindow_Update, draw TextWindow_Draw, VRAM load TextWindow_LoadVram.
 */
struct TextWindow {
    HeapU16Buf screen;               /* 0x000 */
    u16 height;                      /* 0x018 */
    u16 rows;                        /* 0x01A */
    u16 scrollY;                     /* 0x01C: pixels */
    u16 maxScroll;                   /* 0x01E: pixels */
    u16 x;                           /* 0x020: tiles */
    u16 y;                           /* 0x022: tiles */
    u16 w;                           /* 0x024: tiles */
    u16 visibleRows;                 /* 0x026 */
    s16 bgOffset;                    /* 0x028: BG vertical offset */
    u8 pad2A[2];
    TextWindowButton up;             /* 0x02C */
    TextWindowButton down;           /* 0x070 */
    u16 step;                        /* 0x0B4: scroll step while L/R is held */
    u16 slowStep;                    /* 0x0B6: scroll step */
    TextWindowEntry entries[0xA0];   /* 0x0B8 */
    u8 count;                        /* 0x5B8 */
    u8 unk5B9;
    u8 mainEngine;                   /* 0x5BA */
    u8 hasFrame;                     /* 0x5BB */
    u8 fullFrame;                    /* 0x5BC */
    u8 pad5BD;
    u16 frameRows;                   /* 0x5BE */
    HeapU16Buf frame;                /* 0x5C0 */
};

#define TP_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
TP_ASSERT_OFFSET(TextWindowButton, touch, 0x30);
TP_ASSERT_OFFSET(TextWindow, up, 0x2C);
TP_ASSERT_OFFSET(TextWindow, entries, 0xB8);
TP_ASSERT_OFFSET(TextWindow, frame, 0x5C0);
typedef char __check_TextWindow_size[(sizeof(TextWindow) == 0x5D8) ? 1 : -1];

/*
 * Text renderer drawing into a u16 screen buffer (0x30 bytes, ctor TextRenderer_Construct(self, main)):
 * a glyph buffer of 0x800 bytes (HeapArray<u8>) that is DMA'd to BG character VRAM of the main
 * (main != 0, 0x06000000) or sub engine (0x06200000). Two character areas: area 0 at VRAM offset
 * 0x4000, area 1 at 0x18000 (the default); TextRenderer_SetArea0Chr/TextRenderer_SetArea1Chr set their first
 * character, TextRenderer_UseArea0/TextRenderer_UseArea1 switch to area 0/1 (saving the current position),
 * TextRenderer_Print draws a string at the next free character, TextRenderer_PrintAt draws a string at a
 * given character.
 */
struct TextRenderer {
    HeapArray<u8> buf;   /* 0x00: glyph buffer */
    u32 vramOffset;      /* 0x0C: character VRAM offset of the current area */
    u16 chr;             /* 0x10: next free character slot */
    u8 mainEngine;       /* 0x12 */
    u8 unk13;            /* 0x13 */
    u16 unk14;           /* 0x14 */
    u16 areaChr[2];      /* 0x16: next free character of area 0 / 1 */
    u16 area;            /* 0x1A: current area */
    TextStyle style;     /* 0x1C */

    void SetStyle(TextStyle s) { style = s; }
};

/*
 * Draws strings into a glyph buffer and a u16 screen (0x34 bytes, vtable vtbl_TextPrinter):
 * constructor TextPrinter_Construct(screen, first character, glyph buffer, style), printf-like draw at
 * a tile position TextPrinter_Printf(x, y, format, ...). Destroyed without code.
 */
struct TextPrinter {
    void *vtable;      /* 0x00 */
    void *screen;      /* 0x04 */
    u32 chr;           /* 0x08: next character slot */
    u8 *glyphs;        /* 0x0C */
    u32 style[5];      /* 0x10: TextStyle */
    int x;             /* 0x24 */
    int y;             /* 0x28 */
    int unk2C;         /* 0x2C */
    int unk30;         /* 0x30 */

    inline void Draw(int px, int py, const char *text);
};

extern "C" void TextPrinter_Construct(TextPrinter *self, void *screen, u32 chr, u8 *glyphs, const void *style);
extern "C" void TextPrinter_Printf(TextPrinter *self, int x, int y, const char *text, ...);

inline void TextPrinter::Draw(int px, int py, const char *text) { TextPrinter_Printf(this, px, py, text); }

#endif
