/* List menu: fishing list (FishListMenu, vtable s_FishListMenu_Construct_0) - methods. */

#include "game/ListMenu.h"
#include "game/GameData.h"

extern "C" {

extern const int s_FishListMenu_BuildLines_0[];   /* icon text id per fish 0x34..0x39 */
extern const char s_Txt_FishListMenu_DrawTitle_FR[];  /* "Liste de pêche" */
extern const char s_Txt_FishListMenu_DrawTitle_DE[];  /* "Angelliste" */
extern const char s_Txt_FishListMenu_DrawTitle_IT[];  /* "Elenco pesca" */
extern const char s_Txt_FishListMenu_DrawTitle_ES[];  /* "Lista de pesca" */
extern const char s_Txt_FishListMenu_DrawTitle_EN[];  /* "Fishing List" */
extern const char s_Fmt_FishListMenu_BuildLines_0[];  /* "%s" */
extern const char s_Txt_FishListMenu_BuildLines_FR[];  /* "%2d cm maximum" */
extern const char s_Txt_FishListMenu_BuildLines_DE[];  /* "Maximal %2d cm" */
extern const char s_Txt_FishListMenu_BuildLines_IT[];  /* "Lunghezza massima: %2dcm" */
extern const char s_Txt_FishListMenu_BuildLines_ES[];  /* "Máximo %2dcm" */
extern const char s_Txt_FishListMenu_BuildLines_EN[];  /* "Maximum  %2dcm" */
extern const char s_Txt_FishListMenu_BuildLines_1_FR[];  /* "%2d m %2d cm maximum" */
extern const char s_Txt_FishListMenu_BuildLines_1_DE[];  /* "Maximal %2d m %2d cm" */
extern const char s_Txt_FishListMenu_BuildLines_1_IT[];  /* "Lunghezza massima: %2dm%2dcm" */
extern const char s_Txt_FishListMenu_BuildLines_1_ES[];  /* "Longitud máx: %2dm %2dcm" */
extern const char s_Txt_FishListMenu_BuildLines_1_EN[];  /* "Maximum %2dm %2dcm" */
extern const char s_Txt_FishListMenu_BuildLines_2_FR[];  /* "%2d m%2d cm maximum" */
extern const char s_Txt_FishListMenu_BuildLines_2_DE[];  /* "Maximal %2d m%2d cm" */
extern const char s_Txt_FishListMenu_BuildLines_2_ES[];  /* "Longitud máx: %2dm%2dcm" */
extern const char s_Txt_FishListMenu_BuildLines_2_EN[];  /* "Maximum  %2dm%2dcm" */
extern const char s_Txt_FishListMenu_BuildLines_0[];  /* "???" */
extern const char s_Txt_FishListMenu_BuildLines_3_FR[];  /* "%5d résultat(s) de pêche" */
extern const char s_Txt_FishListMenu_BuildLines_3_DE[];  /* "Angelerfolg %13d" */
extern const char s_Txt_FishListMenu_BuildLines_2_IT[];  /* "Esemplari pescati: %6d" */
extern const char s_Txt_FishListMenu_BuildLines_3_ES[];  /* "N.º capturas: %5d" */
extern const char s_Txt_FishListMenu_BuildLines_3_EN[];  /* "Fishing Result %10d" */
extern GameData *g_GameData;
void FishListMenu_BuildLines(FishListMenu *self);
int FishRecord_GetBestSize(int id);
int FishRecord_GetCount(int id);
const char *FishRecord_GetName(int id);
void _ZdlPv(void *p);

// 0x0203943c
int FishListMenu_OnMessage(FishListMenu *self, StateMsg *msg) {
    if (msg->type == 0x15) {
        FishListMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x02039460
void FishListMenu_InitWindow(FishListMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x187);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), self->screenId);
}

// 0x020394d0
void FishListMenu_DrawTitle(FishListMenu *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_FishListMenu_DrawTitle_FR);
    } else if (lang == 3) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_FishListMenu_DrawTitle_DE);
    } else if (lang == 4) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_FishListMenu_DrawTitle_IT);
    } else if (lang == 5) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_FishListMenu_DrawTitle_ES);
    } else if (lang == 1) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_FishListMenu_DrawTitle_EN);
    }
}

// 0x020395ec
void FishListMenu_Refresh(FishListMenu *self) {
    TextListMenu_AttachIcons(self);
    FishListMenu_BuildLines(self);
}

/* Per fish: name, maximum size and number caught; "???" lines while none was caught. */
// 0x02039604
void FishListMenu_BuildLines(FishListMenu *self) {
    int y = 0;
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    for (int fish = 0; fish < 0x3a; fish++) {
        int caught = FishRecord_GetCount(fish);
        if (caught > 0) {
            int x;
            BOOL hasSize;
            if (fish < 0x2d || fish > 0x33) {
                hasSize = TRUE;
            } else {
                hasSize = FALSE;
            }
            BOOL hasIcon = fish >= 0x34 && fish < 0x3a;
            x = 1;
            if (hasIcon) {
                TextListMenu_AddListIcon(self, 0x30, y * 8 + 8, s_FishListMenu_BuildLines_0[fish - 0x34], 0, 0, 0);
                x += 2;
            }
            TextListMenu_AddLine(self, x, y, s_Fmt_FishListMenu_BuildLines_0, FishRecord_GetName(fish));
            if (hasSize) {
                y += 2;
                int size = FishRecord_GetBestSize(fish);
                if (size > 0) {
                    if (size < 100) {
                        u8 lang = g_GameData->language;
                        if (lang == 2) {
                            TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_FR, size);
                        } else if (lang == 3) {
                            TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_DE, size);
                        } else if (lang == 4) {
                            TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_IT, size);
                        } else if (lang == 5) {
                            TextListMenu_AddLine(self, 0, y, s_Txt_FishListMenu_BuildLines_ES, size);
                        } else if (lang == 1) {
                            TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_EN, size);
                        }
                    } else {
                        int cm = size % 100;
                        if (cm > 9) {
                            u8 lang = g_GameData->language;
                            if (lang == 2) {
                                TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_1_FR, size / 100, cm);
                            } else if (lang == 3) {
                                TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_1_DE, size / 100, cm);
                            } else if (lang == 4) {
                                TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_1_IT, size / 100, cm);
                            } else if (lang == 5) {
                                TextListMenu_AddLine(self, 0, y, s_Txt_FishListMenu_BuildLines_1_ES, size / 100, cm);
                            } else if (lang == 1) {
                                TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_1_EN, size / 100, cm);
                            }
                        } else {
                            u8 lang = g_GameData->language;
                            if (lang == 2) {
                                TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_2_FR, size / 100, cm);
                            } else if (lang == 3) {
                                TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_2_DE, size / 100, cm);
                            } else if (lang == 4) {
                                TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_1_IT, size / 100, cm);
                            } else if (lang == 5) {
                                TextListMenu_AddLine(self, 0, y, s_Txt_FishListMenu_BuildLines_2_ES, size / 100, cm);
                            } else if (lang == 1) {
                                TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_2_EN, size / 100, cm);
                            }
                        }
                    }
                } else {
                    TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_0);
                }
            }
            u8 lang = g_GameData->language;
            if (lang == 2) {
                TextListMenu_AddLine(self, 1, y + 2, s_Txt_FishListMenu_BuildLines_3_FR, caught);
            } else if (lang == 3) {
                TextListMenu_AddLine(self, 1, y + 2, s_Txt_FishListMenu_BuildLines_3_DE, caught);
            } else if (lang == 4) {
                TextListMenu_AddLine(self, 1, y + 2, s_Txt_FishListMenu_BuildLines_2_IT, caught);
            } else if (lang == 5) {
                TextListMenu_AddLine(self, 1, y + 2, s_Txt_FishListMenu_BuildLines_3_ES, caught);
            } else if (lang == 1) {
                TextListMenu_AddLine(self, 1, y + 2, s_Txt_FishListMenu_BuildLines_3_EN, caught);
            }
            y += 5;
        } else {
            int n = fish >= 0x2d && fish <= 0x33 ? 2 : 3;
            for (int i = 0; i < n; i++) {
                TextListMenu_AddLine(self, 1, y, s_Txt_FishListMenu_BuildLines_0);
                y += 2;
            }
            y += 1;
        }
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

// 0x02039b8c
FishListMenu *FishListMenu_Dtor(FishListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02039ba0
FishListMenu *FishListMenu_DeletingDtor(FishListMenu *self) {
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
extern const u32 s_FishListMenu_BuildLines_0[] = {
    0x00000145, 0x00000142, 0x00000147, 0x00000146, 0x00000143, 0x00000144, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000006, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000005, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000,
};
char s_Txt_FishListMenu_DrawTitle_FR[] = "Liste de p\xc3" "che";
char s_Txt_FishListMenu_DrawTitle_DE[] = "Angelliste";
char s_Txt_FishListMenu_DrawTitle_IT[] = "Elenco pesca";
char s_Txt_FishListMenu_DrawTitle_ES[] = "Lista de pesca";
char s_Txt_FishListMenu_DrawTitle_EN[] = "Fishing List";
char s_Fmt_FishListMenu_BuildLines_0[] = "%s";
char s_Txt_FishListMenu_BuildLines_FR[] = "%2d cm maximum";
char s_Txt_FishListMenu_BuildLines_DE[] = "Maximal %2d cm";
char s_Txt_FishListMenu_BuildLines_IT[] = "Lunghezza massima: %2dcm";
char s_Txt_FishListMenu_BuildLines_ES[] = "M\xbdximo %2dcm";
char s_Txt_FishListMenu_BuildLines_EN[] = "Maximum  %2dcm";
char s_Txt_FishListMenu_BuildLines_1_FR[] = "%2d m %2d cm maximum";
char s_Txt_FishListMenu_BuildLines_1_DE[] = "Maximal %2d m %2d cm";
char s_Txt_FishListMenu_BuildLines_1_IT[] = "Lunghezza massima: %2dm%2dcm";
char s_Txt_FishListMenu_BuildLines_1_ES[] = "Longitud m\xbdx: %2dm %2dcm";
char s_Txt_FishListMenu_BuildLines_1_EN[] = "Maximum %2dm %2dcm";
char s_Txt_FishListMenu_BuildLines_2_FR[] = "%2d m%2d cm maximum";
char s_Txt_FishListMenu_BuildLines_2_DE[] = "Maximal %2d m%2d cm";
char s_Txt_FishListMenu_BuildLines_2_ES[] = "Longitud m\xbdx: %2dm%2dcm";
char s_Txt_FishListMenu_BuildLines_2_EN[] = "Maximum  %2dm%2dcm";
char s_Txt_FishListMenu_BuildLines_0[] = "???";
char s_Txt_FishListMenu_BuildLines_3_FR[] = "%5d r\xc2sultat(s) de p\xc3" "che";
char s_Txt_FishListMenu_BuildLines_3_DE[] = "Angelerfolg %13d";
char s_Txt_FishListMenu_BuildLines_2_IT[] = "Esemplari pescati: %6d";
char s_Txt_FishListMenu_BuildLines_3_ES[] = "N.\xd6 capturas: %5d";
char s_Txt_FishListMenu_BuildLines_3_EN[] = "Fishing Result %10d";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
