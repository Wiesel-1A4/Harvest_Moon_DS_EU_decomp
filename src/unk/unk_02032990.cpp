/*
 * Building information screen (BuildingListMenu, include/game/ListMenu.h): the barn and
 * chicken coop lines ("%s x%d" with one icon per animal).
 */

#include "game/ListMenu.h"
#include "game/GameData.h"

/* Animal record at GameData+0x6170 (8 bytes, ids 0x41..0x47). */
struct ScrAnimal {
    u8 unk0_0 : 6;
    u8 kind : 2;   /* 0x0 bits 6-7: icon (s_MaterialIcons) */
    u8 building;   /* 0x1: 1 = chicken coop, 0xFF = none */
    u8 unk2[6];    /* 0x2 */
};

extern "C" {

extern const int s_MaterialIcons[];          /* icon per animal kind */
extern const char *const data_0214a87c[];  /* building names (English) */
extern const char *const data_0217b1b0[];  /* (French) */
extern const char *const data_0217b1b8[];  /* (German) */
extern const char *const data_0217b1c8[];  /* (Spanish) */
extern char data_0217b2e4[];  /* "%s x%d" */
extern char data_0217b2ec[];
extern char data_0217b2f8[];
extern char data_0217b308[];  /* "%s Shed x %d" */
extern char s_Txt_BuildingListMenu_AddBuildingLines_0[];  /* "???" */
extern GameData *g_GameData;

}  // extern "C"
// 0x02032990
extern "C" void BuildingListMenu_DrawAnimals(TextListMenu *self, int x, int y) {
    int kinds[2][7];
    int count[2] = {0, 0};
    int id;
    long i;
    int j;
    int c;
    int *row;
    ScrAnimal *base = (ScrAnimal *)g_GameData->farmBuildings;
    for (id = 0x41; id < 0x48; id++) {
        ScrAnimal *a = &base[id - 0x41];
        if (a->building != 0xff) {
            int b = a->building == 1 ? 0 : 1;
            kinds[b][count[b]] = a->kind;
            count[b]++;
        }
    }
    row = kinds[0];
    for (i = 0; i <= 1; i++) {
        int n = count[i];
        if (n > 0) {
            int lang = g_GameData->language;
            if (lang == 2) {
                TextListMenu_AddLine(self, x - 2, y, data_0217b2e4, data_0217b1b0[i], n);
            } else if (lang == 3) {
                TextListMenu_AddLine(self, x - 2, y, data_0217b2e4, data_0217b1b8[i], n);
            } else if (lang == 4) {
                TextListMenu_AddLine(self, x - 2, y, data_0217b2ec, n);
            } else if (lang == 5) {
                TextListMenu_AddLine(self, x - 2, y, data_0217b2f8, data_0217b1c8[i], n);
            } else if (lang == 1) {
                TextListMenu_AddLine(self, x - 2, y, data_0217b308, data_0214a87c[i], n);
            }
            for (j = 0, c = 12; j < count[i]; j++, c += 2) {
                TextListMenu_AddListIcon(self, (x + c) * 8 + 0x28, (y + 2) * 8 + 8, s_MaterialIcons[row[j]], 0, 0, 0);
            }
        } else {
            TextListMenu_AddLine(self, x - 2, y + 2, s_Txt_BuildingListMenu_AddBuildingLines_0);
            TextListMenu_AddLine(self, x - 2, y, s_Txt_BuildingListMenu_AddBuildingLines_0);
        }
        row += 7;
        y += 4;
    }
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
char data_0217b2e4[] = "%s x%d";
char data_0217b2ec[] = "Pollaiox%d";
char data_0217b2f8[] = "Caba\xc8" "a %s x%d";
char data_0217b308[] = "%s Shed x %d";
char s_Txt_BuildingListMenu_AddBuildingLines_0[] = "???";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
