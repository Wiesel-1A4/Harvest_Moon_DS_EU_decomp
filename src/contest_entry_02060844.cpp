// Animal contest entry screen (ContestEntry.h): the list of the player's animals.

#include "game/ContestEntry.h"
#include "game/GameData.h"

extern "C" {

extern const char s_Txt_ContestEntry_BuildList_0[];  /* "%d"-like product count format */
extern const char s_Fmt_ContestEntry_BuildList_0[];
extern const char s_Txt_ContestEntry_BuildList_1[];
void TextRenderer_PrintTiles(TextRenderer *text, TextWindow *win, int x, int y, const char *fmt, ...);
void TextWindow_SetRows(TextWindow *self, int rows);
const char *_Z14Entity_GetNamei(int entity);
extern GameData *g_GameData;
int Sprite_GetEndTile(IconSpriteView *self);
void TextWindow_AddItem(TextWindow *self, IconSpriteView *icon);
int Animal_GetKindTextId(AnimalRefView *animal);
void ContestEntry_SetRowIcons(ContestEntryState *self, u8 i, int row, AnimalRefView *animal);

}  // extern "C"
namespace cerret {
extern "C" IconSpriteView *Icon_Load256(IconSpriteView *self, int index, int tile, int palette, int mainScreen);
extern "C" IconSpriteView *TextWindow_AddItem(TextWindow *self, IconSpriteView *icon);
}
extern "C" {
// 0x02060844
/* The cerret:: return views move the 100-pcode block split behind the kind-text argument copy (scheduling.md [DR3]). */
void ContestEntry_SetRowIcons(ContestEntryState *self, u8 i, int row, AnimalRefView *animal) {
    int y;
    cerret::Icon_Load256(&self->icons[0][i], 0x10, self->iconTile, 1, 1);
    y = (row + 1) << 11;
    self->icons[0][i].pos.x = 0x3000;
    self->icons[0][i].pos.y = y;
    self->icons[0][i].pos.unkC = 3;
    cerret::TextWindow_AddItem(&self->window, &self->icons[0][i]);
    self->iconTile = Sprite_GetEndTile(&self->icons[0][i]);
    Icon_Load256(&self->icons[1][i], 0x11, self->iconTile, 2, 1);
    self->icons[1][i].pos.x = 0x6000;
    self->icons[1][i].pos.y = y;
    self->icons[1][i].pos.unkC = 3;
    TextWindow_AddItem(&self->window, &self->icons[1][i]);
    self->iconTile = Sprite_GetEndTile(&self->icons[1][i]);
    Icon_Load256(&self->icons[2][i], 0x12, self->iconTile, 3, 1);
    self->icons[2][i].pos.x = 0x9000;
    self->icons[2][i].pos.y = y;
    self->icons[2][i].pos.unkC = 3;
    TextWindow_AddItem(&self->window, &self->icons[2][i]);
    self->iconTile = Sprite_GetEndTile(&self->icons[2][i]);
    int kindText = Animal_GetKindTextId(animal);
    Icon_Load256(&self->icons[3][i], kindText, self->iconTile, self->iconPalette, 1);
    y = (row + 3) << 11;
    self->icons[3][i].pos.x = 0x3000;
    self->icons[3][i].pos.y = y;
    self->icons[3][i].pos.unkC = 3;
    TextWindow_AddItem(&self->window, &self->icons[3][i]);
    self->iconTile = Sprite_GetEndTile(&self->icons[3][i]);
    self->iconPalette++;
    if ((u32)(self->kind - 3) <= 1) {
        Icon_Load256(&self->icons[4][i], 0x25, self->iconTile, 4, 1);
    } else {
        Icon_Load256(&self->icons[4][i], 0x22, self->iconTile, 4, 1);
    }
    if (g_GameData->language == 0) {
        self->icons[4][i].pos.x = 0xe800;
        self->icons[4][i].pos.y = y;
    } else if (g_GameData->language == 0) {
        self->icons[4][i].pos.x = 0xe800;
        self->icons[4][i].pos.y = y;
    } else {
        self->icons[4][i].pos.x = 0xe800;
        self->icons[4][i].pos.y = y;
    }
    self->icons[4][i].pos.unkC = 3;
    TextWindow_AddItem(&self->window, &self->icons[4][i]);
    self->iconTile = Sprite_GetEndTile(&self->icons[4][i]);
}

}  // extern "C"

/* Five texts by age class (vfunc10), one table per language (.rodata, copied to the stack). */
struct CeAgeTexts {
    const char *v[5];
};

extern "C" {
extern CeAgeTexts s_ContestEntry_BuildList_0;  /* French */
extern CeAgeTexts s_ContestEntry_BuildList_1;  /* German */
extern CeAgeTexts s_ContestEntry_BuildList_2;  /* Italian */
extern CeAgeTexts s_ContestEntry_BuildList_3;  /* Spanish */
extern CeAgeTexts s_ContestEntry_BuildList_4;  /* English */

/* Lists the player's animals of `kind`: icons, the three product counts, name, age class, fed mark, value bar. */
// 0x02060abc
void ContestEntry_BuildList(ContestEntryState *self) {
    u16 i = 0;
    u16 row = 0;
    for (u16 id = 0x37; id < 0x53; id++) {
        AnimalRefView a;
        AnimalRef_Init(&a, id);
        if (self->kind != AnimalRef_GetKind(&a)) {
            AnimalRef_Destroy(&a);
            continue;
        }
        ContestEntry_SetRowIcons(self, i, row, &a);
        TextRenderer_PrintTiles(&self->text, &self->window, 7, row + 1, s_Txt_ContestEntry_BuildList_0, a.Data()->vfunc4C(0));
        TextRenderer_PrintTiles(&self->text, &self->window, 0xd, row + 1, s_Txt_ContestEntry_BuildList_0, a.Data()->vfunc4C(1));
        TextRenderer_PrintTiles(&self->text, &self->window, 0x13, row + 1, s_Txt_ContestEntry_BuildList_0, a.Data()->vfunc4C(2));
        TextRenderer_Print(&self->text, &self->window, 7, row + 2, s_Fmt_ContestEntry_BuildList_0, _Z14Entity_GetNamei(id));
        CeAgeTexts fr = s_ContestEntry_BuildList_0;
        CeAgeTexts de = s_ContestEntry_BuildList_1;
        CeAgeTexts it = s_ContestEntry_BuildList_2;
        CeAgeTexts es = s_ContestEntry_BuildList_3;
        CeAgeTexts en = s_ContestEntry_BuildList_4;
        u8 lang = g_GameData->language;
        if (lang == 2) {
            TextRenderer_Print(&self->text, &self->window, 0xe, row + 2, s_Fmt_ContestEntry_BuildList_0, fr.v[a.Data()->vfunc10()]);
        } else if (lang == 3) {
            TextRenderer_Print(&self->text, &self->window, 0xe, row + 2, s_Fmt_ContestEntry_BuildList_0, de.v[a.Data()->vfunc10()]);
        } else if (lang == 4) {
            TextRenderer_Print(&self->text, &self->window, 0xe, row + 2, s_Fmt_ContestEntry_BuildList_0, it.v[a.Data()->vfunc10()]);
        } else if (lang == 5) {
            TextRenderer_Print(&self->text, &self->window, 0xe, row + 2, s_Fmt_ContestEntry_BuildList_0, es.v[a.Data()->vfunc10()]);
        } else if (lang == 1) {
            TextRenderer_Print(&self->text, &self->window, 0xe, row + 2, s_Fmt_ContestEntry_BuildList_0, en.v[a.Data()->vfunc10()]);
        }
        if (a.Data()->vfunc44()) {
            UiPos_SetVisible((UiPos *)((u8 *)&self->icons[4][i] + 4), 1);
        } else {
            UiPos_SetVisible((UiPos *)((u8 *)&self->icons[4][i] + 4), 0);
        }
        TextRenderer_PrintTiles(&self->text, &self->window, 7, row + 4, s_Txt_ContestEntry_BuildList_1, a.Data()->vfunc24() * 10 / 1000);
        row += 6;
        i++;
        self->ids[*(u8 *)&self->entryCount] = id;
        (*(u8 *)&self->entryCount)++;
        AnimalRef_Destroy(&a);
    }
    TextWindow_SetRows(&self->window, (*(u8 *)&self->entryCount + 1) * 6 - 4);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
extern char s_Txt_ContestEntry_BuildList_0_0_0[];
extern char s_Txt_ContestEntry_BuildList_0_0_1[];
extern char s_Txt_ContestEntry_BuildList_0_0_2[];
extern char s_Txt_ContestEntry_BuildList_0_0_3[];
extern char s_Txt_ContestEntry_BuildList_0_0_4[];
extern char s_Txt_ContestEntry_BuildList_1_0_0[];
extern char s_Txt_ContestEntry_BuildList_1_0_1[];
extern char s_Txt_ContestEntry_BuildList_1_0_2[];
extern char s_Txt_ContestEntry_BuildList_1_0_3[];
extern char s_Txt_ContestEntry_BuildList_1_0_4[];
extern char s_Txt_ContestEntry_BuildList_2_0_0[];
extern char s_Txt_ContestEntry_BuildList_2_0_1[];
extern char s_Txt_ContestEntry_BuildList_2_0_2[];
extern char s_Txt_ContestEntry_BuildList_2_0_3[];
extern char s_Txt_ContestEntry_BuildList_2_0_4[];
extern char s_Txt_ContestEntry_BuildList_3_0_0[];
extern char s_Txt_ContestEntry_BuildList_3_0_1[];
extern char s_Txt_ContestEntry_BuildList_3_0_2[];
extern char s_Txt_ContestEntry_BuildList_3_0_3[];
extern char s_Txt_ContestEntry_BuildList_3_0_4[];
extern char s_Txt_ContestEntry_BuildList_4_0_0[];
extern char s_Txt_ContestEntry_BuildList_4_0_1[];
extern char s_Txt_ContestEntry_BuildList_4_0_2[];
extern char s_Txt_ContestEntry_BuildList_4_0_3[];
extern char s_Txt_ContestEntry_BuildList_4_0_4[];
#pragma explicit_zero_data on
extern const CeAgeTexts s_ContestEntry_BuildList_0 = {
    { s_Txt_ContestEntry_BuildList_0_0_0, s_Txt_ContestEntry_BuildList_0_0_1, s_Txt_ContestEntry_BuildList_0_0_2, s_Txt_ContestEntry_BuildList_0_0_3, s_Txt_ContestEntry_BuildList_0_0_4 },
};
extern const CeAgeTexts s_ContestEntry_BuildList_1 = {
    { s_Txt_ContestEntry_BuildList_1_0_0, s_Txt_ContestEntry_BuildList_1_0_1, s_Txt_ContestEntry_BuildList_1_0_2, s_Txt_ContestEntry_BuildList_1_0_3, s_Txt_ContestEntry_BuildList_1_0_4 },
};
extern const CeAgeTexts s_ContestEntry_BuildList_2 = {
    { s_Txt_ContestEntry_BuildList_2_0_0, s_Txt_ContestEntry_BuildList_2_0_1, s_Txt_ContestEntry_BuildList_2_0_2, s_Txt_ContestEntry_BuildList_2_0_3, s_Txt_ContestEntry_BuildList_2_0_4 },
};
extern const CeAgeTexts s_ContestEntry_BuildList_3 = {
    { s_Txt_ContestEntry_BuildList_3_0_0, s_Txt_ContestEntry_BuildList_3_0_1, s_Txt_ContestEntry_BuildList_3_0_2, s_Txt_ContestEntry_BuildList_3_0_3, s_Txt_ContestEntry_BuildList_3_0_4 },
};
extern const CeAgeTexts s_ContestEntry_BuildList_4 = {
    { s_Txt_ContestEntry_BuildList_4_0_0, s_Txt_ContestEntry_BuildList_4_0_1, s_Txt_ContestEntry_BuildList_4_0_2, s_Txt_ContestEntry_BuildList_4_0_3, s_Txt_ContestEntry_BuildList_4_0_4 },
};
char s_Txt_ContestEntry_BuildList_0_0_0[] = "En bonne sant\xc2";
char s_Txt_ContestEntry_BuildList_0_0_1[] = "Pitoyable";
char s_Txt_ContestEntry_BuildList_0_0_2[] = "Malade";
char s_Txt_ContestEntry_BuildList_0_0_3[] = "Morte (Maladie)";
char s_Txt_ContestEntry_BuildList_0_0_4[] = "Morte (Vieillesse)";
char s_Txt_ContestEntry_BuildList_1_0_0[] = "Gesund";
char s_Txt_ContestEntry_BuildList_1_0_1[] = "Unzufr.";
char s_Txt_ContestEntry_BuildList_1_0_2[] = "Krank";
char s_Txt_ContestEntry_BuildList_1_0_3[] = "Tot (Kr.)";
char s_Txt_ContestEntry_BuildList_1_0_4[] = "Tot (Alt)";
char s_Txt_ContestEntry_BuildList_2_0_0[] = "Buona salute";
char s_Txt_ContestEntry_BuildList_2_0_1[] = "Infelice";
char s_Txt_ContestEntry_BuildList_2_0_2[] = "Malato/a";
char s_Txt_ContestEntry_BuildList_2_0_3[] = "Morte (malattia)";
char s_Txt_ContestEntry_BuildList_2_0_4[] = "Morte (et\xbc)";
char s_Txt_ContestEntry_BuildList_3_0_0[] = "Sano(a)";
char s_Txt_ContestEntry_BuildList_3_0_1[] = "Triste";
char s_Txt_ContestEntry_BuildList_3_0_2[] = "Enfermo(a)";
char s_Txt_ContestEntry_BuildList_3_0_3[] = "Muerto(a) (enfermedad)";
char s_Txt_ContestEntry_BuildList_3_0_4[] = "Muerto(a) (vejez)";
char s_Txt_ContestEntry_BuildList_4_0_0[] = "Healthy";
char s_Txt_ContestEntry_BuildList_4_0_1[] = "Unhappy";
char s_Txt_ContestEntry_BuildList_4_0_2[] = "Sick";
char s_Txt_ContestEntry_BuildList_4_0_3[] = "Passed (Illness)";
char s_Txt_ContestEntry_BuildList_4_0_4[] = "Passed (Old Age)";
char s_Txt_ContestEntry_BuildList_0[] = "x&d";
char s_Fmt_ContestEntry_BuildList_0[] = "%s";
char s_Txt_ContestEntry_BuildList_1[] = "&10H";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
