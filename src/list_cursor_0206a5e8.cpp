// List cursor (include/game/ListCursor.h): redraws the two numbers next to the selected entry.

#include "game/ListCursor.h"

extern "C" {

void TextRenderer_PrintTiles(TextRenderer *self, TextWindow *window, int x, int y, const char *fmt, ...);

// 0x0206a5e8
void ListCursor_DrawQuantity(ListCursor *self, TextWindow *window, TextRenderer *renderer) {
    if (self->tensDrawn != self->tens) {
        TextRenderer_PrintTiles(renderer, window, self->qtyX + 1, self->selected * self->rowStep + self->qtyY + 1,
                      "&d", self->tens);
    }
    if (self->onesDrawn != self->ones) {
        TextRenderer_PrintTiles(renderer, window, self->qtyX + 2, self->selected * self->rowStep + self->qtyY + 1,
                      "&d", self->ones);
    }
    self->tensDrawn = self->tens;
    self->onesDrawn = self->ones;
}

}  // extern "C"
