// State 0x7D (game/UtensilMenu.h): row selection, list contents, destructors.

#include "game/GameData.h"
#include "game/ListMenu7D.h"
#include "game/data_table.h"

extern "C" {
extern const UtensilEntry s_Utensils[];
extern u8 g_CookSession;
extern int g_CookUtensil;
extern GameData *g_GameData;
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchY;
extern volatile u16 g_TouchX;
void ScreenBuf_SetPalette(void *self, int a1, int a2, int a3, int a4, int a5);
void UtensilMenu_HighlightRow(UtensilMenu *self, int row);
BOOL House_HasFurniture(int id);
void Fade_Start(int a0, int a1, int a2);
int Sound_PlaySeq(int se, int a1);
void _ZdlPv(void *p);


// 0x020476f0
void UtensilMenu_Draw(UtensilMenu *self, int arg) {
    ListMenuBase_Draw(self, arg);
    switch (self->phase) {
    case 0:
        if (self->step == 0) {
            self->step = 1;
        }
        if (self->step == 1 && (g_TouchFlags & 8)) {
            int x = g_TouchX >> 3;
            if (x >= 8 && x < 0x1a) {
                int row = ((g_TouchY >> 3) - 10) >> 1;
                if (row >= 0 && row < self->numRows) {
                    Sound_PlaySeq(0x6d, 2);
                    int top = (self->window.scrollY >> 4) + 3;
                    UtensilMenu_HighlightRow(self, top + row);
                    g_CookUtensil = self->rowEntry[row];
                    self->step = 2;
                }
            }
        }
        if (self->step == 2) {
            self->phase = 1;
            self->step = 0;
        }
        break;
    case 1:
        if (self->step == 0) {
            self->busy = 1;
            self->timer = 0;
            self->step = 1;
        }
        if (self->step == 1) {
            if (self->timer == 0x1e) {
                self->step = 2;
            }
            self->timer++;
        }
        if (self->step == 2) {
            self->phase = 2;
            self->step = 0;
        }
        break;
    case 2:
        if (self->step == 0) {
            self->step = 1;
        }
        if (self->step == 1) {
            self->step = 2;
        }
        if (self->step == 2) {
            Fade_Start(6, 1, 0);
            self->nextState = 0x7e;
            self->step = 0;
        }
        break;
    }
}

// 0x020478dc
void UtensilMenu_InitCommands(UtensilMenu *self) {
    ListMenuBase_LoadCommandCells(self, 0xc);
    ListMenuBase_AddCommand(self, 2, g_CookSession ? 0x7b : 0x7c);
}

/* Fills the list with the enabled entries. */

// 0x02047914
void UtensilMenu_Refresh(UtensilMenu *self) {
    int y = 6;
    u32 i;
    const UtensilEntry *e = s_Utensils;
    for (i = 0; i < 6; e++, i++) {
        if (e->flag != 0x18) {
            if (House_HasFurniture(e->flag)) {
                ListMenuBase_AddGraphicIcon(self, 0x48, y * 8 + 8, &self->icons[self->iconCount++], e->icon, 0, 1);
                TextRenderer_Print(&self->text, &self->window, 8, y, e->text[g_GameData->language - 1]);
                self->rowEntry[self->numRows++] = i;
                y += 2;
            }
        } else {
            TextRenderer_Print(&self->text, &self->window, 8, y, e->text[g_GameData->language - 1]);
            self->rowEntry[self->numRows++] = i;
            y += 2;
        }
    }
}

/* Highlights text row `row`. */

// 0x02047a84
void UtensilMenu_HighlightRow(UtensilMenu *self, int row) {
    ScreenBuf_SetPalette(&self->window, 8, row * 2, 0x12, 2, 1);
}

// 0x02047abc
UtensilMenu *UtensilMenu_Dtor(UtensilMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02047ad0
UtensilMenu *UtensilMenu_DeletingDtor(UtensilMenu *self) {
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
extern char s_Txt_Utensils_0_2_0[];
extern char s_Txt_Utensils_0_2_1[];
extern char s_Txt_Utensils_0_2_2[];
extern char s_Txt_Utensils_0_2_3[];
extern char s_Txt_Utensils_0_2_4[];
extern char s_Txt_Utensils_1_2_0[];
extern char s_Txt_Utensils_1_2_1[];
extern char s_Txt_Utensils_1_2_2[];
extern char s_Txt_Utensils_1_2_3[];
extern char s_Txt_Utensils_1_2_4[];
extern char s_Txt_Utensils_2_2_0[];
extern char s_Txt_Utensils_2_2_1[];
extern char s_Txt_Utensils_2_2_2[];
extern char s_Txt_Utensils_2_2_3[];
extern char s_Txt_Utensils_2_2_4[];
extern char s_Txt_Utensils_3_2_0[];
extern char s_Txt_Utensils_3_2_1[];
extern char s_Txt_Utensils_3_2_2[];
extern char s_Txt_Utensils_3_2_4[];
extern char s_Txt_Utensils_4_2_0[];
extern char s_Txt_Utensils_4_2_1[];
extern char s_Txt_Utensils_4_2_2[];
extern char s_Txt_Utensils_4_2_3[];
extern char s_Txt_Utensils_4_2_4[];
extern char s_Txt_Utensils_5_2_0[];
extern char s_Txt_Utensils_5_2_1[];
extern char s_Txt_Utensils_5_2_2[];
extern char s_Txt_Utensils_5_2_3[];
#pragma explicit_zero_data on
extern const U8Table<4> s_PickIsValidPos_0 = { {
    0, 0, 0, 0,
} };
extern const MenuTemplates s_MenuTemplates_0214ccac = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 5 }, { 4 }, { 3 }, { 6 }, { 2 } } };
extern void *const s_Utensils[] = {
    (void *)0xc, (void *)0xc3, (void *)s_Txt_Utensils_0_2_0,
    (void *)s_Txt_Utensils_0_2_1, (void *)s_Txt_Utensils_0_2_2, (void *)s_Txt_Utensils_0_2_3,
    (void *)s_Txt_Utensils_0_2_4, (void *)0xa, (void *)0xc5,
    (void *)s_Txt_Utensils_1_2_0, (void *)s_Txt_Utensils_1_2_1, (void *)s_Txt_Utensils_1_2_2,
    (void *)s_Txt_Utensils_1_2_3, (void *)s_Txt_Utensils_1_2_4, (void *)0xe,
    (void *)0xc4, (void *)s_Txt_Utensils_2_2_0, (void *)s_Txt_Utensils_2_2_1,
    (void *)s_Txt_Utensils_2_2_2, (void *)s_Txt_Utensils_2_2_3, (void *)s_Txt_Utensils_2_2_4,
    (void *)0xb, (void *)0xc2, (void *)s_Txt_Utensils_3_2_0,
    (void *)s_Txt_Utensils_3_2_1, (void *)s_Txt_Utensils_3_2_2, (void *)s_Txt_Utensils_3_2_0,
    (void *)s_Txt_Utensils_3_2_4, (void *)0xd, (void *)0xc6,
    (void *)s_Txt_Utensils_4_2_0, (void *)s_Txt_Utensils_4_2_1, (void *)s_Txt_Utensils_4_2_2,
    (void *)s_Txt_Utensils_4_2_3, (void *)s_Txt_Utensils_4_2_4, (void *)0x18,
    (void *)0xffffffff, (void *)s_Txt_Utensils_5_2_0, (void *)s_Txt_Utensils_5_2_1,
    (void *)s_Txt_Utensils_5_2_2, (void *)s_Txt_Utensils_5_2_3, (void *)s_Txt_Utensils_5_2_0,
    NULL, (void *)0x4, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x3,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x2, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x5, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x4,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x3, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x6, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x2,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL,
};
char s_Txt_Utensils_0_2_0[] = "\x81@Frying Pan";
char s_Txt_Utensils_0_2_1[] = "\x81@Po\xc3le \xbc frire";
char s_Txt_Utensils_0_2_2[] = "\x81@Bratpfanne";
char s_Txt_Utensils_0_2_3[] = "\x81@Padella";
char s_Txt_Utensils_0_2_4[] = "\x81@Sart\xc2n";
char s_Txt_Utensils_1_2_0[] = "\x81@Pot";
char s_Txt_Utensils_1_2_1[] = "\x81@Marmite";
char s_Txt_Utensils_1_2_2[] = "\x81@Topf";
char s_Txt_Utensils_1_2_3[] = "\x81@Pentola";
char s_Txt_Utensils_1_2_4[] = "\x81@Olla";
char s_Txt_Utensils_2_2_0[] = "\x81@Oven";
char s_Txt_Utensils_2_2_1[] = "\x81@Four";
char s_Txt_Utensils_2_2_2[] = "\x81@Ofen";
char s_Txt_Utensils_2_2_3[] = "\x81@Forno";
char s_Txt_Utensils_2_2_4[] = "\x81@Horno";
char s_Txt_Utensils_3_2_0[] = "\x81@Mixer";
char s_Txt_Utensils_3_2_1[] = "\x81@Mixeur";
char s_Txt_Utensils_3_2_2[] = "\x81@K\xd0" "chenmaschine";
char s_Txt_Utensils_3_2_4[] = "\x81@Batidora";
char s_Txt_Utensils_4_2_0[] = "\x81@Steamer";
char s_Txt_Utensils_4_2_1[] = "\x81@Cocotte-minute";
char s_Txt_Utensils_4_2_2[] = "\x81@D\xbfmpfer";
char s_Txt_Utensils_4_2_3[] = "\x81@Pentola a vapore";
char s_Txt_Utensils_4_2_4[] = "\x81@Vaporera";
char s_Txt_Utensils_5_2_0[] = "N/A";
char s_Txt_Utensils_5_2_1[] = "Sans ustensile";
char s_Txt_Utensils_5_2_2[] = "  Ohne Ger\xbft";
char s_Txt_Utensils_5_2_3[] = "Nessuno";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
