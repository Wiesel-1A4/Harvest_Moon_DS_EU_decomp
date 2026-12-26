#include "game/RecordPage.h"
#include "game/GameClock.h"

extern "C" {

extern GameData *g_GameData;
void TextRenderer_PrintTiles(TextRenderer *text, TextWindow *win, int x, int y, const char *fmt, ...);
void BalanceGraphMenu_AddGraphRow(BalanceGraphMenu *self, int x, int y, int day, u32 income, u32 expense);

/* Graph legend ("=10000G" / "=100000 G") and one graph row per day of the season so far. */
// 0x0203d880
void BalanceGraphMenu_AddGraph(BalanceGraphMenu *self, int x, int y) {
    if (g_GameData->language != 3) {
        TextRenderer_PrintTiles(&self->text, &self->window, x + 6, y + 1, self->scale == 10000 ? "=10 000 G" : "=100 000 G");
    } else {
        TextRenderer_PrintTiles(&self->text, &self->window, x + 6, y + 1, self->scale == 10000 ? "=10000G" : "=100000 G");
    }
    y += 3;
    for (int day = GameClockObj()->GetDay(); day >= 0; day--, y += 3) {
        BalanceGraphMenu_AddGraphRow(self, x, y, day, MoneyLog_GetIncome(day), MoneyLog_GetExpense(day));
    }
}

}  // extern "C"
