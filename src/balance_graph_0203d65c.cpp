#include "game/RecordPage.h"

extern "C" {

extern GameData *g_GameData;
void TextRenderer_DrawCenterGauge(TextRenderer *text, TextWindow *win, int x, int y, int w, u32 a, u32 b);

/* One day of the graph: "Day %2d", the full scale steps as sprites and the remainders as bars. */
// 0x0203d65c
void BalanceGraphMenu_AddDay(BalanceGraphMenu *self, int x, int y, int day, u32 income, u32 expense) {
    if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, x, y, "Jour %2d", day + 1);
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, x, y, "Tag %2d", day + 1);
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, x, y, "Giorno %2d", day + 1);
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, x, y, "D\xc5" "a %2d", day + 1);
    } else if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, x, y, "Day %2d", day + 1);
    }
    if ((int)(income / self->scale) > 0) {
        TextListMenu_AddListIcon(self, (x + 9) * 8 + 0x28, y * 8 + 8, 0x29, 1, 0, 0);
    }
    if ((int)(expense / self->scale) > 0) {
        TextListMenu_AddListIcon(self, (x + 0x18) * 8 + 0x28, y * 8 + 8, 0x29, 1, 0, 0);
    }
    int scale = self->scale;
    float a = (float)(income % scale) / (float)scale * 72.0f;
    float b = (float)(expense % scale) / (float)scale * 72.0f;
    TextRenderer_DrawCenterGauge(&self->text, &self->window, x + 10, y + 2, 0x12, (u32)a, (u32)b);
}

}  // extern "C"
