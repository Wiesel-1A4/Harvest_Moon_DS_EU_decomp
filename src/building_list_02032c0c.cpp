/*
 * Building information screen (BuildingListMenu, vtable vtbl_BuildingListMenu): the building lines and
 * its destructors.
 */

#include "game/ListMenu.h"
#include "game/GameData.h"

/* Building record at GameData+0x61EC (Unk61ECRec in GameData.h, 4 bytes, 13 buildings). */
struct ScrBuilding {
    u16 built : 1;   /* 0x0 bit 0 */
    u16 level : 2;   /* 0x0 bits 1-2: icon (s_MaterialIcons) */
    u16 unk0_3 : 13;
    u16 unk2;        /* 0x2 */
};

extern "C" {

extern const int s_MaterialIcons[];          /* icon per level */
extern const char *const s_BuildingNames_FR[];  /* building names (French) */
extern const char *const s_BuildingNames_DE[];  /* (German) */
extern const char *const s_BuildingNames_IT[];  /* (Italian) */
extern const char *const s_BuildingNames_ES[];  /* (Spanish) */
extern const char *const s_BuildingNames_EN[];  /* (English) */
extern char s_Txt_BuildingListMenu_AddBuildingLines_0[];  /* "???" */
extern char s_Fmt_BuildingListMenu_AddBuildingLines_FR[];  /* "%s" */
extern GameData *g_GameData;
void _ZdlPv(void *p);

/* Building lines (buildings 3..15 of GameData+0x61EC). */
// 0x02032c0c
void BuildingListMenu_AddBuildingLines(BuildingListMenu *self, int x, int y) {
    y += 4;
    for (int i = 3; i < 16; i++, y += 2) {
        GameData *gd = g_GameData;
        ScrBuilding b = *(ScrBuilding *)&gd->unk61EC[i - 3];
        if (b.built) {
            if (gd->language == 2) {
                TextListMenu_AddLine(self, x - 2, y, s_Fmt_BuildingListMenu_AddBuildingLines_FR, s_BuildingNames_FR[i - 3]);
            } else if (gd->language == 3) {
                TextListMenu_AddLine(self, x - 2, y, s_Fmt_BuildingListMenu_AddBuildingLines_FR, s_BuildingNames_DE[i - 3]);
            } else if (gd->language == 4) {
                TextListMenu_AddLine(self, x - 2, y, s_Fmt_BuildingListMenu_AddBuildingLines_FR, s_BuildingNames_IT[i - 3]);
            } else if (gd->language == 5) {
                TextListMenu_AddLine(self, x - 2, y, s_Fmt_BuildingListMenu_AddBuildingLines_FR, s_BuildingNames_ES[i - 3]);
            } else if (gd->language == 1) {
                TextListMenu_AddLine(self, x - 2, y, s_Fmt_BuildingListMenu_AddBuildingLines_FR, s_BuildingNames_EN[i - 3]);
            }
            if (i != 15) {
                TextListMenu_AddListIcon(self, (x + 24) * 8 + 0x28, y * 8 + 8, s_MaterialIcons[b.level], 0, 0, 0);
            }
        } else {
            TextListMenu_AddLine(self, x - 2, y, s_Txt_BuildingListMenu_AddBuildingLines_0);
        }
    }
}

// 0x02032df4
BuildingListMenu *BuildingListMenu_Dtor(BuildingListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02032e08
BuildingListMenu *BuildingListMenu_DeletingDtor(BuildingListMenu *self) {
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
extern char s_Txt_BuildingNames_FR_0[];
extern char s_Txt_BuildingNames_FR_1[];
extern char s_Txt_BuildingNames_FR_2[];
extern char s_Txt_BuildingNames_FR_3[];
extern char s_Txt_BuildingNames_FR_4[];
extern char s_Txt_BuildingNames_FR_5[];
extern char s_Txt_BuildingNames_FR_6[];
extern char s_Txt_BuildingNames_FR_7[];
extern char s_Txt_BuildingNames_FR_8[];
extern char s_Txt_BuildingNames_FR_9[];
extern char s_Txt_BuildingNames_FR_10[];
extern char s_Txt_BuildingNames_FR_11[];
extern char s_Txt_BuildingNames_FR_12[];
extern char s_Txt_BuildingNames_DE_1[];
extern char s_Txt_BuildingNames_DE_2[];
extern char s_Txt_BuildingNames_DE_3[];
extern char s_Txt_BuildingNames_DE_4[];
extern char s_Txt_BuildingNames_DE_5[];
extern char s_Txt_BuildingNames_DE_6[];
extern char s_Txt_BuildingNames_DE_7[];
extern char s_Txt_BuildingNames_DE_8[];
extern char s_Txt_BuildingNames_DE_9[];
extern char s_Txt_BuildingNames_DE_10[];
extern char s_Txt_BuildingNames_DE_11[];
extern char s_Txt_BuildingNames_DE_12[];
extern char s_Txt_BuildingNames_IT_1[];
extern char s_Txt_BuildingNames_IT_2[];
extern char s_Txt_BuildingNames_IT_3[];
extern char s_Txt_BuildingNames_IT_4[];
extern char s_Txt_BuildingNames_IT_5[];
extern char s_Txt_BuildingNames_IT_6[];
extern char s_Txt_BuildingNames_IT_7[];
extern char s_Txt_BuildingNames_IT_8[];
extern char s_Txt_BuildingNames_IT_12[];
extern char s_Txt_BuildingNames_ES_1[];
extern char s_Txt_BuildingNames_ES_2[];
extern char s_Txt_BuildingNames_ES_3[];
extern char s_Txt_BuildingNames_ES_4[];
extern char s_Txt_BuildingNames_ES_5[];
extern char s_Txt_BuildingNames_ES_6[];
extern char s_Txt_BuildingNames_ES_7[];
extern char s_Txt_BuildingNames_ES_8[];
extern char s_Txt_BuildingNames_ES_9[];
extern char s_Txt_BuildingNames_ES_10[];
extern char s_Txt_BuildingNames_ES_11[];
extern char s_Txt_BuildingNames_ES_12[];
extern char s_Txt_BuildingNames_EN_1[];
extern char s_Txt_BuildingNames_EN_2[];
extern char s_Txt_BuildingNames_EN_3[];
extern char s_Txt_BuildingNames_EN_4[];
extern char s_Txt_BuildingNames_EN_5[];
extern char s_Txt_BuildingNames_EN_7[];
extern char s_Txt_BuildingNames_EN_8[];
extern char s_Txt_BuildingNames_EN_12[];
#pragma explicit_zero_data on
extern void *const s_BuildingNames_FR[] = {
    (void *)s_Txt_BuildingNames_FR_0, (void *)s_Txt_BuildingNames_FR_1, (void *)s_Txt_BuildingNames_FR_2,
    (void *)s_Txt_BuildingNames_FR_3, (void *)s_Txt_BuildingNames_FR_4, (void *)s_Txt_BuildingNames_FR_5,
    (void *)s_Txt_BuildingNames_FR_6, (void *)s_Txt_BuildingNames_FR_7, (void *)s_Txt_BuildingNames_FR_8,
    (void *)s_Txt_BuildingNames_FR_9, (void *)s_Txt_BuildingNames_FR_10, (void *)s_Txt_BuildingNames_FR_11,
    (void *)s_Txt_BuildingNames_FR_12,
};
extern void *const s_BuildingNames_DE[] = {
    (void *)s_Txt_BuildingNames_FR_0, (void *)s_Txt_BuildingNames_DE_1, (void *)s_Txt_BuildingNames_DE_2,
    (void *)s_Txt_BuildingNames_DE_3, (void *)s_Txt_BuildingNames_DE_4, (void *)s_Txt_BuildingNames_DE_5,
    (void *)s_Txt_BuildingNames_DE_6, (void *)s_Txt_BuildingNames_DE_7, (void *)s_Txt_BuildingNames_DE_8,
    (void *)s_Txt_BuildingNames_DE_9, (void *)s_Txt_BuildingNames_DE_10, (void *)s_Txt_BuildingNames_DE_11,
    (void *)s_Txt_BuildingNames_DE_12,
};
extern void *const s_BuildingNames_IT[] = {
    (void *)s_Txt_BuildingNames_FR_0, (void *)s_Txt_BuildingNames_IT_1, (void *)s_Txt_BuildingNames_IT_2,
    (void *)s_Txt_BuildingNames_IT_3, (void *)s_Txt_BuildingNames_IT_4, (void *)s_Txt_BuildingNames_IT_5,
    (void *)s_Txt_BuildingNames_IT_6, (void *)s_Txt_BuildingNames_IT_7, (void *)s_Txt_BuildingNames_IT_8,
    (void *)s_Txt_BuildingNames_FR_9, (void *)s_Txt_BuildingNames_FR_10, (void *)s_Txt_BuildingNames_FR_11,
    (void *)s_Txt_BuildingNames_IT_12,
};
extern void *const s_BuildingNames_ES[] = {
    (void *)s_Txt_BuildingNames_FR_0, (void *)s_Txt_BuildingNames_ES_1, (void *)s_Txt_BuildingNames_ES_2,
    (void *)s_Txt_BuildingNames_ES_3, (void *)s_Txt_BuildingNames_ES_4, (void *)s_Txt_BuildingNames_ES_5,
    (void *)s_Txt_BuildingNames_ES_6, (void *)s_Txt_BuildingNames_ES_7, (void *)s_Txt_BuildingNames_ES_8,
    (void *)s_Txt_BuildingNames_ES_9, (void *)s_Txt_BuildingNames_ES_10, (void *)s_Txt_BuildingNames_ES_11,
    (void *)s_Txt_BuildingNames_ES_12,
};
extern void *const s_BuildingNames_EN[] = {
    (void *)s_Txt_BuildingNames_FR_0, (void *)s_Txt_BuildingNames_EN_1, (void *)s_Txt_BuildingNames_EN_2,
    (void *)s_Txt_BuildingNames_EN_3, (void *)s_Txt_BuildingNames_EN_4, (void *)s_Txt_BuildingNames_EN_5,
    (void *)s_Txt_BuildingNames_IT_6, (void *)s_Txt_BuildingNames_EN_7, (void *)s_Txt_BuildingNames_EN_8,
    (void *)s_Txt_BuildingNames_FR_9, (void *)s_Txt_BuildingNames_FR_10, (void *)s_Txt_BuildingNames_FR_11,
    (void *)s_Txt_BuildingNames_EN_12, NULL, (void *)0x4,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x3, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x2, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x5, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x4, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x3,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x6, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x2, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL,
};
char s_Txt_BuildingNames_FR_0[] = "Silo";
char s_Txt_BuildingNames_FR_1[] = "Cabane \xbc bois";
char s_Txt_BuildingNames_FR_2[] = "Cabane \xbc pierres";
char s_Txt_BuildingNames_FR_3[] = "Cabane \xbc bois dor\xc2";
char s_Txt_BuildingNames_FR_4[] = "Champignonni\xc1re";
char s_Txt_BuildingNames_FR_5[] = "Cabane \xbc machines";
char s_Txt_BuildingNames_FR_6[] = "Chaumi\xc1re";
char s_Txt_BuildingNames_FR_7[] = "Salle de bain";
char s_Txt_BuildingNames_FR_8[] = "Toilettes";
char s_Txt_BuildingNames_FR_9[] = "B1";
char s_Txt_BuildingNames_FR_10[] = "B2";
char s_Txt_BuildingNames_FR_11[] = "B3";
char s_Txt_BuildingNames_FR_12[] = "Etang";
char s_Txt_BuildingNames_DE_1[] = "Holzschuppen";
char s_Txt_BuildingNames_DE_2[] = "Steinschuppen";
char s_Txt_BuildingNames_DE_3[] = "Goldholzschuppen";
char s_Txt_BuildingNames_DE_4[] = "Pilzschuppen";
char s_Txt_BuildingNames_DE_5[] = "Maschinenschuppen";
char s_Txt_BuildingNames_DE_6[] = "Landhaus";
char s_Txt_BuildingNames_DE_7[] = "Badezimmer";
char s_Txt_BuildingNames_DE_8[] = "Toilette";
char s_Txt_BuildingNames_DE_9[] = "Keller 1";
char s_Txt_BuildingNames_DE_10[] = "Keller 2";
char s_Txt_BuildingNames_DE_11[] = "Keller 3";
char s_Txt_BuildingNames_DE_12[] = "Teich";
char s_Txt_BuildingNames_IT_1[] = "Capanno per il legname";
char s_Txt_BuildingNames_IT_2[] = "Capanno per le pietre";
char s_Txt_BuildingNames_IT_3[] = "Capanno per legname aureo";
char s_Txt_BuildingNames_IT_4[] = "Capanno per i funghi";
char s_Txt_BuildingNames_IT_5[] = "Capanno per le macchine";
char s_Txt_BuildingNames_IT_6[] = "Cottage";
char s_Txt_BuildingNames_IT_7[] = "Bagno";
char s_Txt_BuildingNames_IT_8[] = "WC";
char s_Txt_BuildingNames_IT_12[] = "Laghetto";
char s_Txt_BuildingNames_ES_1[] = "Cobertizo de madera";
char s_Txt_BuildingNames_ES_2[] = "Cobertizo de piedra";
char s_Txt_BuildingNames_ES_3[] = "Cobertizo de madera dorada";
char s_Txt_BuildingNames_ES_4[] = "Cobertizo de setas";
char s_Txt_BuildingNames_ES_5[] = "Cobertizo de m\xbdquinas";
char s_Txt_BuildingNames_ES_6[] = "Caba\xc8" "a";
char s_Txt_BuildingNames_ES_7[] = "Ba\xc8o";
char s_Txt_BuildingNames_ES_8[] = "Aseo";
char s_Txt_BuildingNames_ES_9[] = "S\xcat. 1";
char s_Txt_BuildingNames_ES_10[] = "S\xcat. 2";
char s_Txt_BuildingNames_ES_11[] = "S\xcat. 3";
char s_Txt_BuildingNames_ES_12[] = "Estanque";
char s_Txt_BuildingNames_EN_1[] = "Lumber Shed";
char s_Txt_BuildingNames_EN_2[] = "Stone Shed";
char s_Txt_BuildingNames_EN_3[] = "Gold Lumber Shed";
char s_Txt_BuildingNames_EN_4[] = "Mushroom Shed";
char s_Txt_BuildingNames_EN_5[] = "Maker Shed";
char s_Txt_BuildingNames_EN_7[] = "Bathroom";
char s_Txt_BuildingNames_EN_8[] = "Toilet";
char s_Txt_BuildingNames_EN_12[] = "Pond";
char s_Fmt_BuildingListMenu_AddBuildingLines_FR[] = "%s";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
