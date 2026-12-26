#include "game/RecordPage.h"
#include "game/GameClock.h"

DayStampObj MoneyLog_GetBestDayIncomeDate();
DayStampObj MoneyLog_GetBestSeasonIncomeDate();
DayStampObj MoneyLog_GetBestDayExpenseDate();
DayStampObj MoneyLog_GetBestSeasonExpenseDate();

extern "C" {

extern GameData *g_GameData;
void _Z18MoneyLog_GetIncomei(void);
void _Z19MoneyLog_GetExpensei(void);
void _Z32MoneyLog_GetBestSeasonIncomeDatev(void);
void _Z33MoneyLog_GetBestSeasonExpenseDatev(void);

// 0x0203c0a8
/* Best day: income and expense (with the date of the best income day for both). */
void BalanceSheetMenu_AddBestDay(TextListMenu *self) {
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 0, 0, " Daily Maximum Income");
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 0, 0, "Revenu quotidien maximum");
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 0, 0, "Maximales Einkommen pro Tag");
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, 0, 0, "Entrate massime giornaliere");
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, 0, 0, "Ingreso diario m\xbdximo");
    }
    DayStampObj date = MoneyLog_GetBestDayIncomeDate();
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 2, 2, "%s %2d Year %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 2, 2, "%s %2d, ann\xc2" "e %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 2, 2, "%s %2d, Jahr %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, 2, 2, "%s %2d, anno %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, 2, 2, "%s %2d a\xc8o %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    }
    TextListMenu_AddLine(self, 2, 4, "+%21d G", MoneyLog_GetIncome(30));
    DayStampObj date2 = MoneyLog_GetBestDayExpenseDate();
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 2, 6, "%s %2d Year %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 2, 6, "%s %2d, ann\xc2" "e %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 2, 6, "%s %2d, Jahr %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, 2, 6, "%s %2d, anno %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, 2, 6, "%s %2d a\xc8o %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    }
    TextListMenu_AddLine(self, 2, 8, "-%21d G", MoneyLog_GetExpense(30));
}

// 0x0203c6e0
/* Best season: income and expense with their dates. */
void BalanceSheetMenu_AddBestSeason(TextListMenu *self) {
    int y = 10;
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 0, y, " Monthly Maximum Income");
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 0, y, "Revenu mensuel maximum");
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 0, y, "Maximales Einkommen pro ");
        TextListMenu_AddLine(self, 0, y + 2, "Monat");
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, 0, y, "Entrate massime mensili");
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, 0, y, "Ingreso m\xbdximo mensual");
    }
    DayStampObj date = MoneyLog_GetBestSeasonIncomeDate();
    if (g_GameData->language == 3) {
        y += 2;
    }
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 2, y + 2, "%s Year %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 2, y + 2, "%s, ann\xc2" "e %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 2, y + 2, "%s, Jahr %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, 2, y + 2, "%s, anno %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, 2, y + 2, "%s A\xc8o %3d", ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days / 120 + 1);
    }
    TextListMenu_AddLine(self, 2, y + 4, "+%21d G", MoneyLog_GetIncome(31));
    DayStampObj date2 = MoneyLog_GetBestSeasonExpenseDate();
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 2, y + 6, "%s Year %3d", ListMenuBase_GetSeasonName(self, (u32)date2.days % 120 / 30), (u32)date2.days / 120 + 1);
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 2, y + 6, "%s, ann\xc2" "e %3d", ListMenuBase_GetSeasonName(self, (u32)date2.days % 120 / 30), (u32)date2.days / 120 + 1);
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 2, y + 6, "%s, Jahr %3d", ListMenuBase_GetSeasonName(self, (u32)date2.days % 120 / 30), (u32)date2.days / 120 + 1);
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, 2, y + 6, "%s, anno %3d", ListMenuBase_GetSeasonName(self, (u32)date2.days % 120 / 30), (u32)date2.days / 120 + 1);
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, 2, y + 6, "%s A\xc8o %3d", ListMenuBase_GetSeasonName(self, (u32)date2.days % 120 / 30), (u32)date2.days / 120 + 1);
    }
    TextListMenu_AddLine(self, 2, y + 8, "-%21d G", MoneyLog_GetExpense(31));
}

// 0x0203cc38
TextListMenu *BalanceSheetMenu_Dtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x0203cc4c
TextListMenu *BalanceSheetMenu_DeletingDtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"
