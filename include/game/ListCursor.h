#ifndef GAME_LISTCURSOR_H
#define GAME_LISTCURSOR_H

#include "types.h"
#include "game/UiScreen.h"
#include "game/TextPrinter.h"

/*
 * Cursor of a scrolling item list in a TextWindow (0x1C bytes; shops and other list menus,
 * src/list_cursor_02069b88.cpp): init ListCursor_Init(self, sprite, x, y, count), input
 * ListCursor_Update(self, window, pageKeys) (D-pad up/down moves by `step` tile rows and scrolls
 * the window at the edges, L/R or the window's scroll buttons scroll by a page, A selects,
 * B cancels), sprite placement ListCursor_DrawSprite, sprite character ListCursor_SetChr. After a
 * selection, ListCursor_UpdateQuantity runs a two-digit quantity selector (1..max) next to the entry
 * (src/list_cursor_0206a03c.cpp, list_cursor_0206a5e8.cpp).
 */
struct ListCursor {
    u8 x;           /* 0x00: cursor sprite column (tiles) */
    u8 y;           /* 0x01: cursor sprite row (tiles) */
    u8 x0;          /* 0x02: initial column */
    u8 y0;          /* 0x03: first row of the list */
    s8 index;       /* 0x04: current entry */
    s8 count;       /* 0x05: number of entries */
    s8 selected;    /* 0x06: entry chosen with A, -1 = none */
    u8 scroll;      /* 0x07: entries scrolled out at the top */
    s8 ones;        /* 0x08: quantity selector (ListCursor_UpdateQuantity): units digit */
    s8 onesDrawn;   /* 0x09: `ones` as drawn (ListCursor_DrawQuantity), -1 = redraw */
    s8 tens;        /* 0x0A: tens digit */
    s8 tensDrawn;   /* 0x0B: `tens` as drawn, -1 = redraw */
    int unkC;       /* 0x0C */
    u8 step;        /* 0x10: tile rows per entry */
    u8 qtyShown;    /* 0x11: quantity selector drawn (ListCursor_ShowQuantity) */
    u16 chr;        /* 0x12: sprite character (ListCursor_SetChr) */
    u8 qtyX;        /* 0x14: quantity selector column (tiles; ListCursor_SetQtyLayout) */
    u8 unk15;       /* 0x15 */
    u8 rowStep;     /* 0x16: tile rows per entry for the quantity selector */
    u8 qtyY;        /* 0x17: tile row of entry 0 */
    int unk18;      /* 0x18: cleared on every move */

    void SetQtyLayout(u8 x, u8 b, u8 step, u8 y) {
        qtyX = x;
        unk15 = b;
        rowStep = step;
        qtyY = y;
    }
};

extern "C" {
void ListCursor_Init(ListCursor *self, UiDrawable *sprite, int x, int y, s8 count);
int ListCursor_Update(ListCursor *self, TextWindow *window, int pageKeys);
void ListCursor_DrawSprite(ListCursor *self, UiDrawable *sprite);
void ListCursor_SetQtyLayout(ListCursor *self, u8 a, u8 b, u8 c, u8 d);
void ListCursor_SetChr(ListCursor *self, u16 chr);
int ListCursor_UpdateQuantity(ListCursor *self, TextWindow *window, TextRenderer *renderer, int unused, u8 max, u8 redraw);
void ListCursor_ShowQuantity(ListCursor *self, TextWindow *window, TextRenderer *renderer);
void ListCursor_DrawQuantity(ListCursor *self, TextWindow *window, TextRenderer *renderer);
}

typedef char __check_ListCursor_size[(sizeof(ListCursor) == 0x1C) ? 1 : -1];

#endif
