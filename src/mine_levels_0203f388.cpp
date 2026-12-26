#include "game/RecordPage.h"
#include "game/data_table.h"

extern "C" {

extern const int s_MineLevelsMenu_AddAchievement_0[];
extern const char *const s_MineLevelsMenu_AddAchievement_DE[];
extern const char *const s_MineLevelsMenu_AddAchievement_IT[];
extern const char *const s_MineLevelsMenu_AddAchievement_ES[];
extern const char *const s_MineLevelsMenu_AddAchievement_EN[];
extern char s_Txt_MineLevelsMenu_AddAchievement_FR[];
extern char s_Txt_MineLevelsMenu_AddAchievement_1_FR[];
extern char s_Txt_MineLevelsMenu_AddAchievement_0[];
extern char s_Txt_MineLevelsMenu_AddAchievement_DE[];
extern char s_Txt_MineLevelsMenu_AddAchievement_1_DE[];
extern char s_Txt_MineLevelsMenu_AddAchievement_IT[];
extern char s_Txt_MineLevelsMenu_AddAchievement_1_IT[];
extern char s_Txt_MineLevelsMenu_AddAchievement_ES[];
extern char s_Txt_MineLevelsMenu_AddAchievement_1_ES[];
extern char s_Txt_MineLevelsMenu_AddAchievement_EN[];
extern GameData *g_GameData;

/* Achievement `i`: "<name> Level" and "Mine Achievement Lv %5d" (GameStats::maxima), "???" while 0. */
// 0x0203f388
void MineLevelsMenu_AddAchievement(TextListMenu *self, int x, int y, int i) {
    int level = g_GameData->stats.maxima[s_MineLevelsMenu_AddAchievement_0[i]];
    if (g_GameData->language == 2) {
        if (level > 0) {
            TextListMenu_AddLine(self, x, y, s_Txt_MineLevelsMenu_AddAchievement_FR);
            TextListMenu_AddLine(self, x, y + 2, s_Txt_MineLevelsMenu_AddAchievement_1_FR, level);
        } else {
            for (int j = 0; j < 2; j++) {
                TextListMenu_AddLine(self, x, y, s_Txt_MineLevelsMenu_AddAchievement_0);
                y += 2;
            }
        }
    } else if (g_GameData->language == 3) {
        if (level > 0) {
            TextListMenu_AddLine(self, x, y, s_Txt_MineLevelsMenu_AddAchievement_DE, s_MineLevelsMenu_AddAchievement_DE[i]);
            TextListMenu_AddLine(self, x, y + 2, s_Txt_MineLevelsMenu_AddAchievement_1_DE, level);
        } else {
            for (int j = 0; j < 2; j++) {
                TextListMenu_AddLine(self, x, y, s_Txt_MineLevelsMenu_AddAchievement_0);
                y += 2;
            }
        }
    } else if (g_GameData->language == 4) {
        if (level > 0) {
            TextListMenu_AddLine(self, x, y, s_Txt_MineLevelsMenu_AddAchievement_IT);
            TextListMenu_AddLine(self, x, y + 2, s_Txt_MineLevelsMenu_AddAchievement_1_IT, s_MineLevelsMenu_AddAchievement_IT[i], level);
        } else {
            for (int j = 0; j < 2; j++) {
                TextListMenu_AddLine(self, x, y, s_Txt_MineLevelsMenu_AddAchievement_0);
                y += 2;
            }
        }
    } else if (g_GameData->language == 5) {
        if (level > 0) {
            TextListMenu_AddLine(self, x, y, s_Txt_MineLevelsMenu_AddAchievement_ES, s_MineLevelsMenu_AddAchievement_ES[i]);
            TextListMenu_AddLine(self, x, y + 2, s_Txt_MineLevelsMenu_AddAchievement_1_ES, level);
        } else {
            for (int j = 0; j < 2; j++) {
                TextListMenu_AddLine(self, x, y, s_Txt_MineLevelsMenu_AddAchievement_0);
                y += 2;
            }
        }
    } else if (g_GameData->language == 1) {
        if (level > 0) {
            TextListMenu_AddLine(self, x, y, s_Txt_MineLevelsMenu_AddAchievement_DE, s_MineLevelsMenu_AddAchievement_EN[i]);
            TextListMenu_AddLine(self, x, y + 2, s_Txt_MineLevelsMenu_AddAchievement_EN, level);
        } else {
            for (int j = 0; j < 2; j++) {
                TextListMenu_AddLine(self, x, y, s_Txt_MineLevelsMenu_AddAchievement_0);
                y += 2;
            }
        }
    }
}

// 0x0203f654
TextListMenu *MineLevelsMenu_Dtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x0203f668
TextListMenu *MineLevelsMenu_DeletingDtor(TextListMenu *self) {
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
extern const int s_MineLevelsMenu_AddAchievement_0[] = {
    0, 1, 2, 3, 0, 4, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0,
    0, 0, 0, 2, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0,
    0, 4, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0,
    0, 6, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0,
};
char s_Txt_MineLevelsMenu_AddAchievement_FR[] = "Niveau de progression";
CharTable<12> s_Txt_MineLevelsMenu_AddAchievement_1_FR = { "mini\xc1re %5d" };
char s_Txt_MineLevelsMenu_AddAchievement_0[] = "???";
char s_Txt_MineLevelsMenu_AddAchievement_DE[] = "%s Level";
char s_Txt_MineLevelsMenu_AddAchievement_1_DE[] = "Minenerfolg Lv %5d";
char s_Txt_MineLevelsMenu_AddAchievement_IT[] = "Risultato miniera livello";
char s_Txt_MineLevelsMenu_AddAchievement_1_IT[] = "%s Liv %5d";
char s_Txt_MineLevelsMenu_AddAchievement_ES[] = "Nivel %s";
char s_Txt_MineLevelsMenu_AddAchievement_1_ES[] = "Nv alcanzado: %5d";
char s_Txt_MineLevelsMenu_AddAchievement_EN[] = "Mine Achievement Lv %5d";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
