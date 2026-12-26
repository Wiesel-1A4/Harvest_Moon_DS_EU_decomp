#include "game/RecordPage.h"

extern "C" {

void TextRenderer_PrintTiles(TextRenderer *text, TextWindow *win, int x, int y, const char *fmt, ...);
void TextRenderer_DrawCenterGauge(TextRenderer *text, TextWindow *win, int x, int y, int w, u32 a, u32 b);
int Num_CountDigits(BalanceGraphMenu *self, int n);

/* One graph row: income and expense bars (remainders) with the counts of full scale steps. */
// 0x0203d9c4
void BalanceGraphMenu_AddGraphRow(BalanceGraphMenu *self, int x, int y, int day, u32 income, u32 expense) {
    int n = income / self->scale;
    if (n > 0) {
        TextRenderer_PrintTiles(&self->text, &self->window, x + 15, y + 2, "x&d", n);
    }
    n = expense / self->scale;
    if (n > 0) {
        int col = x + 0x17 - Num_CountDigits(self, n);
        TextRenderer_PrintTiles(&self->text, &self->window, col + 4, y + 2, "x&d", n);
    }
    int scale = self->scale;
    float a = (float)(income % scale) / (float)scale * 72.0f;
    float b = (float)(expense % scale) / (float)scale * 72.0f;
    TextRenderer_DrawCenterGauge(&self->text, &self->window, x + 10, y + 3, 0x12, (u32)a, (u32)b);
}

/* Number of decimal digits of n (1 for 0). */
// 0x0203db3c
int Num_CountDigits(BalanceGraphMenu *self, int n) {
    int digits = 0;
    if (n == 0) {
        return 1;
    }
    while (n > 0) {
        n /= 10;
        digits++;
    }
    return digits;
}

// 0x0203db7c
BalanceGraphMenu *BalanceGraphMenu_Dtor(BalanceGraphMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x0203db90
BalanceGraphMenu *BalanceGraphMenu_DeletingDtor(BalanceGraphMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"
