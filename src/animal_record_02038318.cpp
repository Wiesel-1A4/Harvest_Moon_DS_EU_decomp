/* List menu: one farm animal (AnimalRecordMenu) - title, refresh. */

#include "game/ListMenu.h"
#include "game/GameData.h"

extern "C" {

extern const char *const s_AnimalRecordMenu_DrawTitle_FR[4];  /* kind names (French) */
extern const char *const s_AnimalRecordMenu_DrawTitle_DE[4];  /* German */
extern const char *const s_AnimalRecordMenu_DrawTitle_IT[4];  /* Italian */
extern const char *const s_AnimalRecordMenu_DrawTitle_ES[4];  /* Spanish */
extern const char *const s_AnimalRecordMenu_DrawTitle_EN[4];  /* English */
extern const char s_Txt_AnimalRecordMenu_DrawTitle_FR[];  /* "Liste %s" */
extern const char s_Txt_AnimalRecordMenu_DrawTitle_DE[];  /* "%s Liste" */
extern const char s_Txt_AnimalRecordMenu_DrawTitle_IT[];  /* "Elenco %s" */
extern const char s_Txt_AnimalRecordMenu_DrawTitle_ES[];  /* "Lista de %s" */
extern const char s_Txt_AnimalRecordMenu_DrawTitle_EN[];  /* "%s List" */
extern GameData *g_GameData;
void AnimalRecordMenu_BuildPage(AnimalRecordMenu *self);

// 0x02038318
void AnimalRecordMenu_DrawTitle(AnimalRecordMenu *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_AnimalRecordMenu_DrawTitle_FR, s_AnimalRecordMenu_DrawTitle_FR[self->kind - 1]);
    } else if (lang == 3) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_AnimalRecordMenu_DrawTitle_DE, s_AnimalRecordMenu_DrawTitle_DE[self->kind - 1]);
    } else if (lang == 4) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_AnimalRecordMenu_DrawTitle_IT, s_AnimalRecordMenu_DrawTitle_IT[self->kind - 1]);
    } else if (lang == 5) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_AnimalRecordMenu_DrawTitle_ES, s_AnimalRecordMenu_DrawTitle_ES[self->kind - 1]);
    } else if (lang == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_AnimalRecordMenu_DrawTitle_EN, s_AnimalRecordMenu_DrawTitle_EN[self->kind - 1]);
    }
}

// 0x020384dc
void AnimalRecordMenu_Refresh(AnimalRecordMenu *self) {
    TextListMenu_AttachIcons(self);
    AnimalRecordMenu_BuildPage(self);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void AnimalRecordMenu_Dtor(void);
void AnimalRecordMenu_DeletingDtor(void);
void AnimalRecordMenu_Update(void);
void ListMenuBase_Draw(void);
void State_DefaultDrawMain(void);
void ListMenuBase_Load(void);
void ListMenuBase_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void AnimalRecordMenu_OnMessage(void);
void ListMenuBase_InitWindow(void);
void AnimalRecordMenu_InitCommands(void);
void AnimalRecordMenu_DrawTitle(void);
void AnimalRecordMenu_Refresh(void);
void ListMenuBase_Vfunc3C(void);
extern char s_Txt_AnimalRecordMenu_Refresh_0[];
extern char s_Txt_AnimalRecordMenu_Refresh_1[];
extern char s_Txt_AnimalRecordMenu_Refresh_2[];
extern char s_Txt_AnimalRecordMenu_Refresh_3[];
extern char s_Txt_AnimalRecordMenu_Refresh_4[];
extern char s_Txt_AnimalRecordMenu_Refresh_5[];
extern char s_Txt_AnimalRecordMenu_Refresh_6[];
extern char s_Txt_AnimalRecordMenu_Refresh_7[];
extern char s_Txt_AnimalRecordMenu_Refresh_8[];
extern char s_Txt_AnimalRecordMenu_Refresh_9[];
extern char s_Txt_AnimalRecordMenu_Refresh_10[];
extern char s_Txt_AnimalRecordMenu_Refresh_11[];
extern char s_Txt_AnimalRecordMenu_Refresh_12[];
extern char s_Txt_AnimalRecordMenu_Refresh_13[];
extern char s_Txt_AnimalRecordMenu_Refresh_14[];
extern char s_Txt_AnimalRecordMenu_Refresh_15[];
extern char s_Txt_AnimalRecordMenu_Refresh_16[];
extern char s_Txt_AnimalRecordMenu_Refresh_17[];
extern char s_Txt_AnimalRecordMenu_Refresh_18[];
extern char s_Txt_AnimalRecordMenu_Refresh_19[];
extern char s_Txt_AnimalRecordMenu_Refresh_20[];
extern char s_Txt_AnimalRecordMenu_Refresh_21[];
extern char s_Txt_AnimalRecordMenu_Refresh_22[];
extern char s_Txt_AnimalRecordMenu_Refresh_23[];
extern char s_Txt_AnimalRecordMenu_Refresh_24[];
extern char s_Txt_AnimalRecordMenu_Refresh_25[];
extern char s_Txt_AnimalRecordMenu_Refresh_26[];
extern char s_Txt_AnimalRecordMenu_Refresh_27[];
extern char s_Txt_AnimalRecordMenu_Refresh_28[];
extern char s_Txt_AnimalRecordMenu_Refresh_29[];
extern char s_Txt_AnimalRecordMenu_Refresh_30[];
extern char s_Txt_AnimalRecordMenu_Refresh_31[];
extern char s_Txt_AnimalRecordMenu_Refresh_32[];
extern char s_Txt_AnimalRecordMenu_Refresh_33[];
extern char s_Txt_AnimalRecordMenu_Refresh_34[];
extern char s_Txt_AnimalRecordMenu_Refresh_35[];
extern char s_Txt_AnimalRecordMenu_Refresh_36[];
extern char s_Txt_AnimalRecordMenu_Refresh_37[];
extern char s_Txt_AnimalRecordMenu_Refresh_38[];
extern char s_Txt_AnimalRecordMenu_Refresh_39[];
extern char s_Txt_AnimalRecordMenu_Refresh_40[];
extern char s_Txt_AnimalRecordMenu_Refresh_41[];
extern char s_Txt_AnimalRecordMenu_Refresh_42[];
extern char s_Txt_AnimalRecordMenu_Refresh_43[];
extern char s_Txt_AnimalRecordMenu_Refresh_44[];
extern char s_Txt_AnimalRecordMenu_Refresh_45[];
extern char s_Txt_AnimalRecordMenu_Refresh_46[];
extern char s_Txt_AnimalRecordMenu_Refresh_47[];
extern char s_Txt_AnimalRecordMenu_Refresh_48[];
extern char s_Txt_AnimalRecordMenu_Refresh_49[];
extern char s_Txt_AnimalRecordMenu_Refresh_50[];
extern char s_Txt_AnimalRecordMenu_Refresh_51[];
extern char s_Txt_AnimalRecordMenu_Refresh_52[];
extern char s_Txt_AnimalRecordMenu_Refresh_53[];
extern char s_Txt_AnimalRecordMenu_Refresh_54[];
#pragma explicit_zero_data on
u32 data_0217c644[] = {
    0xffff0000, 0x00000037, 0x00000004, 0x00000000, 0x00000002, 0x00000052,
};
void *s_AnimalRecordMenu_DrawTitle_FR[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_0, (void *)s_Txt_AnimalRecordMenu_Refresh_1, (void *)s_Txt_AnimalRecordMenu_Refresh_2,
    (void *)s_Txt_AnimalRecordMenu_Refresh_3,
};
void *s_AnimalRecordMenu_DrawTitle_DE[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_4, (void *)s_Txt_AnimalRecordMenu_Refresh_5, (void *)s_Txt_AnimalRecordMenu_Refresh_6,
    (void *)s_Txt_AnimalRecordMenu_Refresh_7,
};
void *s_AnimalRecordMenu_DrawTitle_IT[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_8, (void *)s_Txt_AnimalRecordMenu_Refresh_9, (void *)s_Txt_AnimalRecordMenu_Refresh_10,
    (void *)s_Txt_AnimalRecordMenu_Refresh_11,
};
void *s_AnimalRecordMenu_DrawTitle_ES[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_12, (void *)s_Txt_AnimalRecordMenu_Refresh_13, (void *)s_Txt_AnimalRecordMenu_Refresh_14,
    (void *)s_Txt_AnimalRecordMenu_Refresh_15,
};
void *s_AnimalRecordMenu_DrawTitle_EN[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_16, (void *)s_Txt_AnimalRecordMenu_Refresh_17, (void *)s_Txt_AnimalRecordMenu_Refresh_18,
    (void *)s_Txt_AnimalRecordMenu_Refresh_19,
};
void *s_AnimalRecordMenu_BuildPage_0[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_20, (void *)s_Txt_AnimalRecordMenu_Refresh_21,
};
void *s_AnimalRecordMenu_BuildPage_1[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_22, (void *)s_Txt_AnimalRecordMenu_Refresh_23,
};
void *s_AnimalRecordMenu_BuildPage_2[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_24, (void *)s_Txt_AnimalRecordMenu_Refresh_25,
};
void *s_AnimalRecordMenu_BuildPage_3[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_26, (void *)s_Txt_AnimalRecordMenu_Refresh_27,
};
void *s_AnimalRecordMenu_BuildPage_4[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_28, (void *)s_Txt_AnimalRecordMenu_Refresh_29,
};
void *s_AnimalRecordMenu_BuildPage_FR[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_30, (void *)s_Txt_AnimalRecordMenu_Refresh_31, (void *)s_Txt_AnimalRecordMenu_Refresh_32,
    (void *)s_Txt_AnimalRecordMenu_Refresh_33, (void *)s_Txt_AnimalRecordMenu_Refresh_34,
};
void *s_AnimalRecordMenu_BuildPage_DE[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_35, (void *)s_Txt_AnimalRecordMenu_Refresh_36, (void *)s_Txt_AnimalRecordMenu_Refresh_37,
    (void *)s_Txt_AnimalRecordMenu_Refresh_38, (void *)s_Txt_AnimalRecordMenu_Refresh_39,
};
void *s_AnimalRecordMenu_BuildPage_IT[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_40, (void *)s_Txt_AnimalRecordMenu_Refresh_41, (void *)s_Txt_AnimalRecordMenu_Refresh_42,
    (void *)s_Txt_AnimalRecordMenu_Refresh_43, (void *)s_Txt_AnimalRecordMenu_Refresh_44,
};
void *s_AnimalRecordMenu_BuildPage_ES[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_45, (void *)s_Txt_AnimalRecordMenu_Refresh_46, (void *)s_Txt_AnimalRecordMenu_Refresh_47,
    (void *)s_Txt_AnimalRecordMenu_Refresh_48, (void *)s_Txt_AnimalRecordMenu_Refresh_49,
};
void *s_AnimalRecordMenu_BuildPage_EN[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_50, (void *)s_Txt_AnimalRecordMenu_Refresh_51, (void *)s_Txt_AnimalRecordMenu_Refresh_52,
    (void *)s_Txt_AnimalRecordMenu_Refresh_53, (void *)s_Txt_AnimalRecordMenu_Refresh_54,
};
void *s_AnimalRecordMenu_BuildPage_1_FR[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_0, (void *)s_Txt_AnimalRecordMenu_Refresh_1, (void *)s_Txt_AnimalRecordMenu_Refresh_2,
    (void *)s_Txt_AnimalRecordMenu_Refresh_3,
};
void *s_AnimalRecordMenu_BuildPage_1_DE[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_4, (void *)s_Txt_AnimalRecordMenu_Refresh_5, (void *)s_Txt_AnimalRecordMenu_Refresh_6,
    (void *)s_Txt_AnimalRecordMenu_Refresh_7,
};
void *s_AnimalRecordMenu_BuildPage_1_IT[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_8, (void *)s_Txt_AnimalRecordMenu_Refresh_9, (void *)s_Txt_AnimalRecordMenu_Refresh_10,
    (void *)s_Txt_AnimalRecordMenu_Refresh_11,
};
void *s_AnimalRecordMenu_BuildPage_1_ES[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_12, (void *)s_Txt_AnimalRecordMenu_Refresh_13, (void *)s_Txt_AnimalRecordMenu_Refresh_14,
    (void *)s_Txt_AnimalRecordMenu_Refresh_15,
};
void *s_AnimalRecordMenu_BuildPage_1_EN[] = {
    (void *)s_Txt_AnimalRecordMenu_Refresh_16, (void *)s_Txt_AnimalRecordMenu_Refresh_17, (void *)s_Txt_AnimalRecordMenu_Refresh_18,
    (void *)s_Txt_AnimalRecordMenu_Refresh_19, NULL, NULL,
};
void *vtbl_AnimalRecordMenu[] = {
    (void *)AnimalRecordMenu_Dtor, (void *)AnimalRecordMenu_DeletingDtor, (void *)AnimalRecordMenu_Update,
    (void *)ListMenuBase_Draw, (void *)State_DefaultDrawMain, (void *)ListMenuBase_Load,
    (void *)ListMenuBase_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)AnimalRecordMenu_OnMessage, (void *)ListMenuBase_InitWindow,
    (void *)AnimalRecordMenu_InitCommands, (void *)AnimalRecordMenu_DrawTitle, (void *)AnimalRecordMenu_Refresh,
    (void *)ListMenuBase_Vfunc3C,
};
char s_Txt_AnimalRecordMenu_Refresh_0[] = "Vache";
char s_Txt_AnimalRecordMenu_Refresh_1[] = "Brebis";
char s_Txt_AnimalRecordMenu_Refresh_2[] = "Poule";
char s_Txt_AnimalRecordMenu_Refresh_3[] = "Cane";
char s_Txt_AnimalRecordMenu_Refresh_4[] = "Kuh";
char s_Txt_AnimalRecordMenu_Refresh_5[] = "Schaf";
char s_Txt_AnimalRecordMenu_Refresh_6[] = "Huhn";
char s_Txt_AnimalRecordMenu_Refresh_7[] = "Ente";
char s_Txt_AnimalRecordMenu_Refresh_8[] = "Mucca";
char s_Txt_AnimalRecordMenu_Refresh_9[] = "Pecora";
char s_Txt_AnimalRecordMenu_Refresh_10[] = "Pollo";
char s_Txt_AnimalRecordMenu_Refresh_11[] = "Anatra";
char s_Txt_AnimalRecordMenu_Refresh_12[] = "Vaca";
char s_Txt_AnimalRecordMenu_Refresh_13[] = "Oveja";
char s_Txt_AnimalRecordMenu_Refresh_14[] = "Gallina";
char s_Txt_AnimalRecordMenu_Refresh_15[] = "Pato";
char s_Txt_AnimalRecordMenu_Refresh_16[] = "Cow";
char s_Txt_AnimalRecordMenu_Refresh_17[] = "Sheep";
char s_Txt_AnimalRecordMenu_Refresh_18[] = "Chicken";
char s_Txt_AnimalRecordMenu_Refresh_19[] = "Duck";
char s_Txt_AnimalRecordMenu_DrawTitle_FR[] = "Liste %s";
char s_Txt_AnimalRecordMenu_DrawTitle_DE[] = "%s Liste";
char s_Txt_AnimalRecordMenu_DrawTitle_IT[] = "Elenco %s";
char s_Txt_AnimalRecordMenu_DrawTitle_ES[] = "Lista de %s";
char s_Txt_AnimalRecordMenu_DrawTitle_EN[] = "%s List";
char s_Txt_AnimalRecordMenu_Refresh_20[] = "N\xc2" "e";
char s_Txt_AnimalRecordMenu_Refresh_21[] = "Achet\xc2" "e";
char s_Txt_AnimalRecordMenu_Refresh_22[] = "Gez\xd0" "chtet";
char s_Txt_AnimalRecordMenu_Refresh_23[] = "Gekauft";
char s_Txt_AnimalRecordMenu_Refresh_24[] = "Data di nascita";
char s_Txt_AnimalRecordMenu_Refresh_25[] = "Data dell'acquisto";
char s_Txt_AnimalRecordMenu_Refresh_26[] = "Nacido";
char s_Txt_AnimalRecordMenu_Refresh_27[] = "Compr.";
char s_Txt_AnimalRecordMenu_Refresh_28[] = "Born";
char s_Txt_AnimalRecordMenu_Refresh_29[] = "Purchased";
char s_Txt_AnimalRecordMenu_Refresh_30[] = "En bonne sant\xc2";
char s_Txt_AnimalRecordMenu_Refresh_31[] = "Pitoyable";
char s_Txt_AnimalRecordMenu_Refresh_32[] = "Malade";
char s_Txt_AnimalRecordMenu_Refresh_33[] = "Morte (Maladie)";
char s_Txt_AnimalRecordMenu_Refresh_34[] = "Morte (Vieillesse)";
char s_Txt_AnimalRecordMenu_Refresh_35[] = "Gesund";
char s_Txt_AnimalRecordMenu_Refresh_36[] = "Unzufr.";
char s_Txt_AnimalRecordMenu_Refresh_37[] = "Krank";
char s_Txt_AnimalRecordMenu_Refresh_38[] = "Tot (Kr.)";
char s_Txt_AnimalRecordMenu_Refresh_39[] = "Tot (Alt)";
char s_Txt_AnimalRecordMenu_Refresh_40[] = "Buona salute";
char s_Txt_AnimalRecordMenu_Refresh_41[] = "Infelice";
char s_Txt_AnimalRecordMenu_Refresh_42[] = "Malato/a";
char s_Txt_AnimalRecordMenu_Refresh_43[] = "Morte (malattia)";
char s_Txt_AnimalRecordMenu_Refresh_44[] = "Morte (et\xbc)";
char s_Txt_AnimalRecordMenu_Refresh_45[] = "Saludable";
char s_Txt_AnimalRecordMenu_Refresh_46[] = "Triste";
char s_Txt_AnimalRecordMenu_Refresh_47[] = "Enfermo(a)";
char s_Txt_AnimalRecordMenu_Refresh_48[] = "Muerto(a) (enfermedad)";
char s_Txt_AnimalRecordMenu_Refresh_49[] = "Muerto(a) (vejez)";
char s_Txt_AnimalRecordMenu_Refresh_50[] = "Healthy";
char s_Txt_AnimalRecordMenu_Refresh_51[] = "Unhappy";
char s_Txt_AnimalRecordMenu_Refresh_52[] = "Sick";
char s_Txt_AnimalRecordMenu_Refresh_53[] = "Passed (Illness)";
char s_Txt_AnimalRecordMenu_Refresh_54[] = "Passed (Old Age)";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
