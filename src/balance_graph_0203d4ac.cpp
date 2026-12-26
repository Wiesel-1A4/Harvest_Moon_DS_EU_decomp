#include "game/RecordPage.h"
#include "game/GameClock.h"

extern "C" {

extern GameData *g_GameData;
void BalanceGraphMenu_AddDay(BalanceGraphMenu *self, int x, int y, int day, u32 income, u32 expense);

/* "Income Expenditure" header and one row per day of the season so far (newest first). */
// 0x0203d4ac
void BalanceGraphMenu_AddDayRows(BalanceGraphMenu *self, int x, int y) {
    TextListMenu_AddListIcon(self, x * 8 + 0x28, y * 8 + 8, 0x29, 1, 0, 0);
    if (g_GameData->language == 2) {
        y += 2;
        TextListMenu_AddLine(self, x + 8, y, "Recettes  D\xc2penses");
    } else if (g_GameData->language == 3) {
        y += 2;
        TextListMenu_AddLine(self, x + 6, y, "Einnahmen   Ausgaben");
    } else if (g_GameData->language == 4) {
        y += 2;
        TextListMenu_AddLine(self, x + 9, y, "Entrate   Uscite");
    } else if (g_GameData->language == 5) {
        y += 2;
        TextListMenu_AddLine(self, x + 9, y, "Ingresos   Gastos");
    } else if (g_GameData->language == 1) {
        y += 2;
        TextListMenu_AddLine(self, x + 6, y, "Income  Expenditure");
    }
    y += 2;
    for (int day = GameClockObj()->GetDay(); day >= 0; day--, y += 3) {
        BalanceGraphMenu_AddDay(self, x, y, day, MoneyLog_GetIncome(day), MoneyLog_GetExpense(day));
    }
}

}  // extern "C"
