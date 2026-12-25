/* List menu: recipes of a category (RecipeListMenu) - title. */

#include "game/ListMenu.h"
#include "game/GameData.h"

/* Category names of one language (copied to the stack). */
struct CategoryNames {
    const char *names[5];
};

extern "C" {

extern const CategoryNames data_0214aeb0;  /* French */
extern const CategoryNames data_0214aec4;  /* German */
extern const CategoryNames data_0214aed8;  /* Italian */
extern const CategoryNames data_0214aeec;  /* Spanish */
extern const CategoryNames data_0214af00;  /* English */
extern const char data_0217bc94[];  /* "Menu %s" */
extern const char data_0217bc9c[];  /* "Liste plats sans ustensiles" */
extern const char data_0217bcb8[];  /* "%s-Rezepte" */
extern const char data_0217bcc4[];  /* "Rezepte ohne Utensilien" */
extern const char data_0217bcdc[];  /* "Elenco piatti %s" */
extern const char data_0217bcf0[];  /* "Lista piatti senza utensili" */
extern const char data_0217bd0c[];  /* "Menú para %s" */
extern const char data_0217bd1c[];  /* "Lista platos sin utensilios" */
extern const char data_0217bd38[];  /* "%s Dish List" */
extern const char data_0217bd48[];  /* "No Tool Dish List" */
extern GameData *g_GameData;

// 0x02035af4
void RecipeListMenu_DrawTitle(RecipeListMenu *self) {
    CategoryNames fr = data_0214aeb0;
    CategoryNames de = data_0214aec4;
    CategoryNames it = data_0214aed8;
    CategoryNames es = data_0214aeec;
    CategoryNames en = data_0214af00;
    u8 lang = g_GameData->language;
    if (lang == 2) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, data_0217bc94, fr.names[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, data_0217bc9c);
        }
    } else if (lang == 3) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, data_0217bcb8, de.names[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, data_0217bcc4);
        }
    } else if (lang == 4) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, data_0217bcdc, it.names[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, data_0217bcf0);
        }
    } else if (lang == 5) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, data_0217bd0c, es.names[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, data_0217bd1c);
        }
    } else if (lang == 1) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, data_0217bd38, en.names[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, data_0217bd48);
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
extern char data_0217bba8[];
extern char data_0217bbb8[];
extern char data_0217bbc0[];
extern char data_0217bbc8[];
extern char data_0217bbd0[];
extern char data_0217bbe0[];
extern char data_0217bbec[];
extern char data_0217bbf4[];
extern char data_0217bbfc[];
extern char data_0217bc0c[];
extern char data_0217bc14[];
extern char data_0217bc1c[];
extern char data_0217bc24[];
extern char data_0217bc2c[];
extern char data_0217bc34[];
extern char data_0217bc44[];
extern char data_0217bc4c[];
extern char data_0217bc54[];
extern char data_0217bc5c[];
extern char data_0217bc68[];
extern char data_0217bc74[];
extern char data_0217bc80[];
extern char data_0217bc84[];
extern char data_0217bc8c[];
#pragma explicit_zero_data on
extern void *const data_0214aeb0[] = {
    (void *)data_0217bba8, (void *)data_0217bbb8, (void *)data_0217bbc0,
    (void *)data_0217bbc8, (void *)data_0217bbd0,
};
extern void *const data_0214aec4[] = {
    (void *)data_0217bbe0, (void *)data_0217bbec, (void *)data_0217bbf4,
    (void *)data_0217bbfc, (void *)data_0217bc0c,
};
extern void *const data_0214aed8[] = {
    (void *)data_0217bc14, (void *)data_0217bc1c, (void *)data_0217bc24,
    (void *)data_0217bc2c, (void *)data_0217bc34,
};
extern void *const data_0214aeec[] = {
    (void *)data_0217bc44, (void *)data_0217bc4c, (void *)data_0217bc54,
    (void *)data_0217bc5c, (void *)data_0217bc68,
};
extern void *const data_0214af00[] = {
    (void *)data_0217bc74, (void *)data_0217bc80, (void *)data_0217bc84,
    (void *)data_0217bc2c, (void *)data_0217bc8c,
};
char data_0217bba8[] = "Po\xc3le \xbc frire";
char data_0217bbb8[] = "Marmite";
char data_0217bbc0[] = "Four";
char data_0217bbc8[] = "Mixeur";
char data_0217bbd0[] = "Cocotte-minute";
char data_0217bbe0[] = "Bratpfanne";
char data_0217bbec[] = "Topf";
char data_0217bbf4[] = "Ofen";
char data_0217bbfc[] = "K\xd0" "chenmaschine";
char data_0217bc0c[] = "D\xbfmpfer";
char data_0217bc14[] = "Padella";
char data_0217bc1c[] = "Pentola";
char data_0217bc24[] = "Forno";
char data_0217bc2c[] = "Mixer";
char data_0217bc34[] = "Pent. a vap.";
char data_0217bc44[] = "Sart\xc2n";
char data_0217bc4c[] = "Olla";
char data_0217bc54[] = "Horno";
char data_0217bc5c[] = "Batidora";
char data_0217bc68[] = "Vaporera";
char data_0217bc74[] = "Frying Pan";
char data_0217bc80[] = "Pot";
char data_0217bc84[] = "Oven";
char data_0217bc8c[] = "Steamer";
char data_0217bc94[] = "Menu %s";
char data_0217bc9c[] = "Liste plats sans ustensiles";
char data_0217bcb8[] = "%s-Rezepte";
char data_0217bcc4[] = "Rezepte ohne Utensilien";
char data_0217bcdc[] = "Elenco piatti %s";
char data_0217bcf0[] = "Lista piatti senza utensili";
char data_0217bd0c[] = "Men\xce para %s";
char data_0217bd1c[] = "Lista platos sin utensilios";
char data_0217bd38[] = "%s Dish List";
char data_0217bd48[] = "No Tool Dish List";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
