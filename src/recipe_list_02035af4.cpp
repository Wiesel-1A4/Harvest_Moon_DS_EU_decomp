/* List menu: recipes of a category (RecipeListMenu) - title. */

#include "game/ListMenu.h"
#include "game/GameData.h"

/* Category names of one language (copied to the stack). */
struct CategoryNames {
    const char *names[5];
};

extern "C" {

extern const CategoryNames s_RecipeKinds_FR;  /* French */
extern const CategoryNames s_RecipeKinds_DE;  /* German */
extern const CategoryNames s_RecipeKinds_IT;  /* Italian */
extern const CategoryNames s_RecipeKinds_ES;  /* Spanish */
extern const CategoryNames s_RecipeKinds_EN;  /* English */
extern const char s_Txt_RecipeListMenu_DrawTitle_FR[];  /* "Menu %s" */
extern const char s_Txt_RecipeListMenu_DrawTitle_1_FR[];  /* "Liste plats sans ustensiles" */
extern const char s_Txt_RecipeListMenu_DrawTitle_DE[];  /* "%s-Rezepte" */
extern const char s_Txt_RecipeListMenu_DrawTitle_1_DE[];  /* "Rezepte ohne Utensilien" */
extern const char s_Txt_RecipeListMenu_DrawTitle_IT[];  /* "Elenco piatti %s" */
extern const char s_Txt_RecipeListMenu_DrawTitle_1_IT[];  /* "Lista piatti senza utensili" */
extern const char s_Txt_RecipeListMenu_DrawTitle_ES[];  /* "Menú para %s" */
extern const char s_Txt_RecipeListMenu_DrawTitle_1_ES[];  /* "Lista platos sin utensilios" */
extern const char s_Txt_RecipeListMenu_DrawTitle_EN[];  /* "%s Dish List" */
extern const char s_Txt_RecipeListMenu_DrawTitle_1_EN[];  /* "No Tool Dish List" */
extern GameData *g_GameData;

// 0x02035af4
void RecipeListMenu_DrawTitle(RecipeListMenu *self) {
    CategoryNames fr = s_RecipeKinds_FR;
    CategoryNames de = s_RecipeKinds_DE;
    CategoryNames it = s_RecipeKinds_IT;
    CategoryNames es = s_RecipeKinds_ES;
    CategoryNames en = s_RecipeKinds_EN;
    u8 lang = g_GameData->language;
    if (lang == 2) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_RecipeListMenu_DrawTitle_FR, fr.names[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_RecipeListMenu_DrawTitle_1_FR);
        }
    } else if (lang == 3) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_RecipeListMenu_DrawTitle_DE, de.names[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_RecipeListMenu_DrawTitle_1_DE);
        }
    } else if (lang == 4) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_RecipeListMenu_DrawTitle_IT, it.names[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_RecipeListMenu_DrawTitle_1_IT);
        }
    } else if (lang == 5) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_RecipeListMenu_DrawTitle_ES, es.names[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_RecipeListMenu_DrawTitle_1_ES);
        }
    } else if (lang == 1) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_RecipeListMenu_DrawTitle_EN, en.names[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_RecipeListMenu_DrawTitle_1_EN);
        }
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
extern char s_Txt_RecipeKinds_FR_0_0[];
extern char s_Txt_RecipeKinds_FR_0_1[];
extern char s_Txt_RecipeKinds_FR_0_2[];
extern char s_Txt_RecipeKinds_FR_0_3[];
extern char s_Txt_RecipeKinds_FR_0_4[];
extern char s_Txt_RecipeKinds_DE_0_0[];
extern char s_Txt_RecipeKinds_DE_0_1[];
extern char s_Txt_RecipeKinds_DE_0_2[];
extern char s_Txt_RecipeKinds_DE_0_3[];
extern char s_Txt_RecipeKinds_DE_0_4[];
extern char s_Txt_RecipeKinds_IT_0_0[];
extern char s_Txt_RecipeKinds_IT_0_1[];
extern char s_Txt_RecipeKinds_IT_0_2[];
extern char s_Txt_RecipeKinds_IT_0_3[];
extern char s_Txt_RecipeKinds_IT_0_4[];
extern char s_Txt_RecipeKinds_ES_0_0[];
extern char s_Txt_RecipeKinds_ES_0_1[];
extern char s_Txt_RecipeKinds_ES_0_2[];
extern char s_Txt_RecipeKinds_ES_0_3[];
extern char s_Txt_RecipeKinds_ES_0_4[];
extern char s_Txt_RecipeKinds_EN_0_0[];
extern char s_Txt_RecipeKinds_EN_0_1[];
extern char s_Txt_RecipeKinds_EN_0_2[];
extern char s_Txt_RecipeKinds_EN_0_4[];
#pragma explicit_zero_data on
extern void *const s_RecipeKinds_FR[] = {
    (void *)s_Txt_RecipeKinds_FR_0_0, (void *)s_Txt_RecipeKinds_FR_0_1, (void *)s_Txt_RecipeKinds_FR_0_2,
    (void *)s_Txt_RecipeKinds_FR_0_3, (void *)s_Txt_RecipeKinds_FR_0_4,
};
extern void *const s_RecipeKinds_DE[] = {
    (void *)s_Txt_RecipeKinds_DE_0_0, (void *)s_Txt_RecipeKinds_DE_0_1, (void *)s_Txt_RecipeKinds_DE_0_2,
    (void *)s_Txt_RecipeKinds_DE_0_3, (void *)s_Txt_RecipeKinds_DE_0_4,
};
extern void *const s_RecipeKinds_IT[] = {
    (void *)s_Txt_RecipeKinds_IT_0_0, (void *)s_Txt_RecipeKinds_IT_0_1, (void *)s_Txt_RecipeKinds_IT_0_2,
    (void *)s_Txt_RecipeKinds_IT_0_3, (void *)s_Txt_RecipeKinds_IT_0_4,
};
extern void *const s_RecipeKinds_ES[] = {
    (void *)s_Txt_RecipeKinds_ES_0_0, (void *)s_Txt_RecipeKinds_ES_0_1, (void *)s_Txt_RecipeKinds_ES_0_2,
    (void *)s_Txt_RecipeKinds_ES_0_3, (void *)s_Txt_RecipeKinds_ES_0_4,
};
extern void *const s_RecipeKinds_EN[] = {
    (void *)s_Txt_RecipeKinds_EN_0_0, (void *)s_Txt_RecipeKinds_EN_0_1, (void *)s_Txt_RecipeKinds_EN_0_2,
    (void *)s_Txt_RecipeKinds_IT_0_3, (void *)s_Txt_RecipeKinds_EN_0_4,
};
char s_Txt_RecipeKinds_FR_0_0[] = "Po\xc3le \xbc frire";
char s_Txt_RecipeKinds_FR_0_1[] = "Marmite";
char s_Txt_RecipeKinds_FR_0_2[] = "Four";
char s_Txt_RecipeKinds_FR_0_3[] = "Mixeur";
char s_Txt_RecipeKinds_FR_0_4[] = "Cocotte-minute";
char s_Txt_RecipeKinds_DE_0_0[] = "Bratpfanne";
char s_Txt_RecipeKinds_DE_0_1[] = "Topf";
char s_Txt_RecipeKinds_DE_0_2[] = "Ofen";
char s_Txt_RecipeKinds_DE_0_3[] = "K\xd0" "chenmaschine";
char s_Txt_RecipeKinds_DE_0_4[] = "D\xbfmpfer";
char s_Txt_RecipeKinds_IT_0_0[] = "Padella";
char s_Txt_RecipeKinds_IT_0_1[] = "Pentola";
char s_Txt_RecipeKinds_IT_0_2[] = "Forno";
char s_Txt_RecipeKinds_IT_0_3[] = "Mixer";
char s_Txt_RecipeKinds_IT_0_4[] = "Pent. a vap.";
char s_Txt_RecipeKinds_ES_0_0[] = "Sart\xc2n";
char s_Txt_RecipeKinds_ES_0_1[] = "Olla";
char s_Txt_RecipeKinds_ES_0_2[] = "Horno";
char s_Txt_RecipeKinds_ES_0_3[] = "Batidora";
char s_Txt_RecipeKinds_ES_0_4[] = "Vaporera";
char s_Txt_RecipeKinds_EN_0_0[] = "Frying Pan";
char s_Txt_RecipeKinds_EN_0_1[] = "Pot";
char s_Txt_RecipeKinds_EN_0_2[] = "Oven";
char s_Txt_RecipeKinds_EN_0_4[] = "Steamer";
char s_Txt_RecipeListMenu_DrawTitle_FR[] = "Menu %s";
char s_Txt_RecipeListMenu_DrawTitle_1_FR[] = "Liste plats sans ustensiles";
char s_Txt_RecipeListMenu_DrawTitle_DE[] = "%s-Rezepte";
char s_Txt_RecipeListMenu_DrawTitle_1_DE[] = "Rezepte ohne Utensilien";
char s_Txt_RecipeListMenu_DrawTitle_IT[] = "Elenco piatti %s";
char s_Txt_RecipeListMenu_DrawTitle_1_IT[] = "Lista piatti senza utensili";
char s_Txt_RecipeListMenu_DrawTitle_ES[] = "Men\xce para %s";
char s_Txt_RecipeListMenu_DrawTitle_1_ES[] = "Lista platos sin utensilios";
char s_Txt_RecipeListMenu_DrawTitle_EN[] = "%s Dish List";
char s_Txt_RecipeListMenu_DrawTitle_1_EN[] = "No Tool Dish List";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
