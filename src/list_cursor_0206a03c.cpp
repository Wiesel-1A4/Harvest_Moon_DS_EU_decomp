// List cursor (include/game/ListCursor.h): two-digit quantity selector next to the selected
// entry (up/down: +-1, right/left: +-10, L: 1, R: max, A: accept, B: cancel).

#include "game/ListCursor.h"

extern "C" {

char s_Txt_ListCursor_UpdateQuantity_0[] = " ";  /* also used by shop_0206a694.cpp (same original TU) */
extern u16 g_KeysPressed;     /* keys pressed this frame */
extern u16 g_KeysRepeated;     /* keys repeated */
void TextRenderer_PrintTiles(TextRenderer *self, TextWindow *window, int x, int y, const char *fmt, ...);

// 0x0206a03c
int ListCursor_UpdateQuantity(ListCursor *self, TextWindow *window, TextRenderer *renderer, int unused, u8 max, u8 redraw) {
    u16 keys = g_KeysPressed | g_KeysRepeated;
    ListCursor_ShowQuantity(self, window, renderer);
    ListCursor_DrawQuantity(self, window, renderer);
    if (keys & 0x40) {
        self->ones++;
        if (self->ones > 9) {
            self->ones = 0;
            self->tens++;
        }
        if (self->tens * 10 + self->ones > max) {
            self->tens = max / 10;
            self->ones = max - self->tens * 10;
        }
        ListCursor_ShowQuantity(self, window, renderer);
        return 0;
    }
    if (keys & 0x80) {
        self->ones--;
        if (self->tens > 0) {
            if (self->ones < 0) {
                self->ones = 9;
                self->tens--;
            }
        } else if (self->ones < 1) {
            self->ones = 1;
            self->tens = 0;
        }
        ListCursor_ShowQuantity(self, window, renderer);
        return 0;
    }
    if (keys & 0x20) {
        if (max / 10 > self->tens && max - (max / 10) * 10 >= self->ones) {
            self->tens++;
        } else {
            self->tens = max / 10;
            self->ones = max - (max / 10) * 10;
        }
        ListCursor_ShowQuantity(self, window, renderer);
        return 0;
    }
    if (keys & 0x10) {
        self->tens--;
        if (self->tens < 0) {
            self->tens = 0;
            self->ones = 1;
        }
        ListCursor_ShowQuantity(self, window, renderer);
        return 0;
    }
    if (keys & 0x200) {
        self->tens = 0;
        self->ones = 1;
        ListCursor_ShowQuantity(self, window, renderer);
        return 0;
    }
    if (keys & 0x100) {
        self->tens = max / 10;
        self->ones = max - (s16)self->tens * (s16)10;
        ListCursor_ShowQuantity(self, window, renderer);
        return 0;
    }
    if (keys & 2) {
        self->selected = -1;
        TextRenderer_PrintTiles(renderer, window, self->qtyX, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
        TextRenderer_PrintTiles(renderer, window, self->qtyX + 3, self->index * self->rowStep + self->qtyY, s_Txt_ListCursor_UpdateQuantity_0);
        TextRenderer_PrintTiles(renderer, window, self->qtyX + 3, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
        TextRenderer_PrintTiles(renderer, window, self->qtyX + 1, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
        TextRenderer_PrintTiles(renderer, window, self->qtyX + 2, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
        return 0;
    }
    if (g_KeysPressed & 1) {
        self->selected = -1;
        if (redraw) {
            TextRenderer_PrintTiles(renderer, window, self->qtyX, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
            TextRenderer_PrintTiles(renderer, window, self->qtyX + 3, self->index * self->rowStep + self->qtyY, s_Txt_ListCursor_UpdateQuantity_0);
            TextRenderer_PrintTiles(renderer, window, self->qtyX + 3, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
            TextRenderer_PrintTiles(renderer, window, self->qtyX + 1, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
            TextRenderer_PrintTiles(renderer, window, self->qtyX + 2, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
        }
        return 1;
    }
    return 0;
}

// 0x0206a4e8
void ListCursor_ShowQuantity(ListCursor *self, TextWindow *window, TextRenderer *renderer) {
    if (self->qtyShown == 0) {
        ScreenBuf *screen = (ScreenBuf *)window;
        screen->SetTile(self->qtyX + 3, self->selected * self->rowStep + self->qtyY, 1, self->chr);
        screen->SetTile(self->qtyX + 3, self->selected * self->rowStep + self->qtyY + 1, 1, self->chr + 1);
        TextRenderer_PrintTiles(renderer, window, self->qtyX, self->selected * self->rowStep + self->qtyY + 1, "x");
        self->qtyShown = 1;
        self->ones = 1;
        self->tens = 0;
    }
}

}  // extern "C"
