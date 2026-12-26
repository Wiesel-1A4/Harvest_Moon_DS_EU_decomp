#include "game/RecordPage.h"
#include "game/GameClock.h"

extern "C" {

extern GameData *g_GameData;

/* Current season and year with the season's income and expense. */
// 0x0203d048
void BalanceGraphMenu_AddSeasonTotal(TextListMenu *self, int x, int y) {
    if (g_GameData->language == 1) {
        GameClockObj clock1;
        GameClockObj clock2;
        TextListMenu_AddLine(self, x, y, "%s Year %3d", ListMenuBase_GetSeasonName(self, clock1->GetSeason()), clock2->GetYear() + 1);
    } else if (g_GameData->language == 2) {
        GameClockObj clock1;
        GameClockObj clock2;
        TextListMenu_AddLine(self, x, y, "%s, ann\xc2" "e %3d", ListMenuBase_GetSeasonName(self, clock1->GetSeason()), clock2->GetYear() + 1);
    } else if (g_GameData->language == 3) {
        GameClockObj clock1;
        GameClockObj clock2;
        TextListMenu_AddLine(self, x, y, "%s, Jahr %3d", ListMenuBase_GetSeasonName(self, clock1->GetSeason()), clock2->GetYear() + 1);
    } else if (g_GameData->language == 4) {
        GameClockObj clock1;
        GameClockObj clock2;
        TextListMenu_AddLine(self, x, y, "%s, anno %3d", ListMenuBase_GetSeasonName(self, clock1->GetSeason()), clock2->GetYear() + 1);
    } else if (g_GameData->language == 5) {
        GameClockObj clock1;
        GameClockObj clock2;
        TextListMenu_AddLine(self, x, y, "%s, a\xc8o %3d", ListMenuBase_GetSeasonName(self, clock1->GetSeason()), clock2->GetYear() + 1);
    }
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, x, y + 2, "+%21d G", MoneyLog_GetSeasonIncome());
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, x, y + 2, "+%21d G", MoneyLog_GetSeasonIncome());
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, x, y + 2, "+%21d G", MoneyLog_GetSeasonIncome());
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, x, y + 2, "+%21d G", MoneyLog_GetSeasonIncome());
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, x, y + 2, "+%21d G", MoneyLog_GetSeasonIncome());
    }
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, x, y + 4, "-%21d G", MoneyLog_GetSeasonExpense());
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, x, y + 4, "-%21d G", MoneyLog_GetSeasonExpense());
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, x, y + 4, "-%21d G", MoneyLog_GetSeasonExpense());
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, x, y + 4, "-%21d G", MoneyLog_GetSeasonExpense());
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, x, y + 4, "-%21d G", MoneyLog_GetSeasonExpense());
    }
}

}  // extern "C"
