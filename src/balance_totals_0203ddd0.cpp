#include "game/RecordPage.h"
#include "game/GameClock.h"
#include "game/data_table.h"

/* Four ints (copied with ldm/stm). */
struct IntQuad {
    int v[4];
};

extern "C" {

extern IntQuad s_BalanceTotalsMenu_BuildLines_ES;  /* money log entries {36, 32, 33, 34} */
extern char s_Txt_BalanceTotalsMenu_BuildLines_EN[];
extern char s_Txt_BalanceTotalsMenu_BuildLines_FR[];
extern char s_Txt_BalanceTotalsMenu_BuildLines_DE[];
extern char s_Txt_BalanceTotalsMenu_BuildLines_IT[];
extern char s_Txt_BalanceTotalsMenu_BuildLines_ES[];
extern char s_Txt_BalanceTotalsMenu_BuildLines_1_EN[];
extern char s_Txt_BalanceTotalsMenu_BuildLines_2_EN[];
extern GameData *g_GameData;
void BalanceTotalsMenu_BuildLines(TextListMenu *self);

// 0x0203ddd0
void BalanceTotalsMenu_Refresh(TextListMenu *self) {
    BalanceTotalsMenu_BuildLines(self);
}

/* Income and expense of the current and the last three seasons. */
// 0x0203dddc
void BalanceTotalsMenu_BuildLines(TextListMenu *self) {
    int y = 0;
    self->lineCount = y;
    int count;
    if (GameClockObj()->GetYear() != 0) {
        count = 4;
    } else {
        count = GameClockObj()->GetSeason() + 1;
    }
    int s = GameClockObj()->GetSeason();
    for (int i = 0; i < count; s += 3, i++, y += 4) {
        int season = s % 4;
        if (i == 0) {
            if (g_GameData->language == 1) {
                TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_EN, GameClockObj()->GetYear() + 1);
            } else if (g_GameData->language == 2) {
                TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_FR, GameClockObj()->GetYear() + 1);
            } else if (g_GameData->language == 3) {
                TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_DE, GameClockObj()->GetYear() + 1);
            } else if (g_GameData->language == 4) {
                TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_IT, GameClockObj()->GetYear() + 1);
            } else if (g_GameData->language == 5) {
                TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_ES, GameClockObj()->GetYear() + 1);
            }
            y += 2;
        } else if (season == 3) {
            if (g_GameData->language == 1) {
                TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_EN, GameClockObj()->GetYear());
            } else if (g_GameData->language == 2) {
                TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_FR, GameClockObj()->GetYear());
            } else if (g_GameData->language == 3) {
                TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_DE, GameClockObj()->GetYear());
            } else if (g_GameData->language == 4) {
                TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_IT, GameClockObj()->GetYear());
            } else if (g_GameData->language == 5) {
                TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_ES, GameClockObj()->GetYear());
            }
            y += 2;
        }
        IntQuad entries = s_BalanceTotalsMenu_BuildLines_ES;
        if (g_GameData->language == 1) {
            TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_1_EN, ListMenuBase_GetSeasonName(self, season), MoneyLog_GetIncome(entries.v[i]));
        } else if (g_GameData->language == 2) {
            TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_1_EN, ListMenuBase_GetSeasonName(self, season), MoneyLog_GetIncome(entries.v[i]));
        } else if (g_GameData->language == 3) {
            TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_1_EN, ListMenuBase_GetSeasonName(self, season), MoneyLog_GetIncome(entries.v[i]));
        } else if (g_GameData->language == 4) {
            TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_1_EN, ListMenuBase_GetSeasonName(self, season), MoneyLog_GetIncome(entries.v[i]));
        } else if (g_GameData->language == 5) {
            TextListMenu_AddLine(self, 0, y, s_Txt_BalanceTotalsMenu_BuildLines_1_EN, ListMenuBase_GetSeasonName(self, season), MoneyLog_GetIncome(entries.v[i]));
        }
        if (g_GameData->language == 1) {
            TextListMenu_AddLine(self, 9, y + 2, s_Txt_BalanceTotalsMenu_BuildLines_2_EN, MoneyLog_GetExpense(entries.v[i]));
        } else if (g_GameData->language == 2) {
            TextListMenu_AddLine(self, 9, y + 2, s_Txt_BalanceTotalsMenu_BuildLines_2_EN, MoneyLog_GetExpense(entries.v[i]));
        } else if (g_GameData->language == 3) {
            TextListMenu_AddLine(self, 9, y + 2, s_Txt_BalanceTotalsMenu_BuildLines_2_EN, MoneyLog_GetExpense(entries.v[i]));
        } else if (g_GameData->language == 4) {
            TextListMenu_AddLine(self, 9, y + 2, s_Txt_BalanceTotalsMenu_BuildLines_2_EN, MoneyLog_GetExpense(entries.v[i]));
        } else if (g_GameData->language == 5) {
            TextListMenu_AddLine(self, 9, y + 2, s_Txt_BalanceTotalsMenu_BuildLines_2_EN, MoneyLog_GetExpense(entries.v[i]));
        }
    }
    TextListMenu_DrawLines(self);
}

// 0x0203e3fc
TextListMenu *BalanceTotalsMenu_Dtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x0203e410
TextListMenu *BalanceTotalsMenu_DeletingDtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const IntQuad s_BalanceTotalsMenu_BuildLines_ES = {
    { 36, 32, 33, 34 },
};
extern const MenuTemplates s_MenuTemplates_0214b614 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 5 }, { 4 }, { 3 }, { 6 }, { 2 } } };
char s_Txt_BalanceTotalsMenu_BuildLines_EN[] = " Year %3d";
char s_Txt_BalanceTotalsMenu_BuildLines_FR[] = "Ann\xc2" "e %3d";
char s_Txt_BalanceTotalsMenu_BuildLines_DE[] = "Jahr %3d";
char s_Txt_BalanceTotalsMenu_BuildLines_IT[] = "Anno %3d";
char s_Txt_BalanceTotalsMenu_BuildLines_ES[] = "A\xc8o %3d";
char s_Txt_BalanceTotalsMenu_BuildLines_1_EN[] = " %s +%12d G";
char s_Txt_BalanceTotalsMenu_BuildLines_2_EN[] = "  -%12d G";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
