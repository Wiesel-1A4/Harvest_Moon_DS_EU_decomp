// Cooking: matches the ingredients put into a utensil against the recipe records of that
// utensil (loaded from a ROM file) and computes the dish's stamina/fatigue values.

#include "game/Containers.h"
#include "game/item.h"
#include "game/File.h"

#define COOK_LIST_LEN 9
#define COOK_EXTRA_LEN 48

/* Optional ingredient of a recipe record: adds its values (scaled by the item's variant). */
struct CookExtra {
    int item;   /* 0x0: -1 ends the list */
    int valueA; /* 0x4: added to the stamina result */
    int valueB; /* 0x8: added to the fatigue result */
};

/* Recipe record as stored in the utensil's recipe file (0x2D4 bytes). */
struct CookRecipe {
    int recipe;                          /* 0x000 */
    int required[COOK_LIST_LEN];         /* 0x004: all of these; -1 ends the list */
    int anyOf[3][COOK_LIST_LEN];         /* 0x028: at least one of each group */
    CookExtra extras[COOK_EXTRA_LEN];    /* 0x094: every other ingredient must be one of these */
};

typedef char __check_CookRecipe_size[(sizeof(CookRecipe) == 0x2D4) ? 1 : -1];

/* Recipe file per utensil (s_RecipeFiles, 6 entries). */
struct CookFileDesc {
    const char *path;
    int count;
};

/* Result per utensil when no recipe matches (s_FailedDishes: a local array initializer). */
struct CookFailed {
    int dish[6];
};

struct Cooking {
    u8 unk0[0x1DB8];
    CookRecipe recipes[1]; /* 0x1DB8: CookFileDesc::count records */
};

extern "C" {

extern const CookFileDesc s_RecipeFiles[];
extern const struct CookFailed s_FailedDishes;
int Cooking_TakeRequired(Cooking *self, Item *out, const Item *in, int count, const int *list);
int Cooking_TakeAnyOf(Cooking *self, Item *out, const Item *in, int count, const int *list);
BOOL Cooking_OnlyExtrasLeft(Cooking *self, const Item *in, int count, const CookExtra *list);
void Cooking_AddExtraValues(Cooking *self, const CookExtra *list, const Item *in, int count, int *valueA, int *valueB);
int Item_GetStamina(const Item *item);
int Item_GetFatigue(const Item *item);

// 0x0204abdc
int Cooking_MatchRecipe(Cooking *self, int utensil, const Item *in, int count, int *valueA, int *valueB) {
    FileObj file;
    file.Open(s_RecipeFiles[utensil].path);
    file.Read(s_RecipeFiles[utensil].count * sizeof(CookRecipe), self->recipes);
    for (int i = 0; i < s_RecipeFiles[utensil].count; i++) {
        Item dish;
        Item left[8];
        dish.id = Recipe_GetDish(self->recipes[i].recipe);
        int n = Cooking_TakeRequired(self, left, in, count, self->recipes[i].required);
        if (n < 0) {
            continue;
        }
        n = Cooking_TakeAnyOf(self, left, left, n, self->recipes[i].anyOf[0]);
        if (n < 0) {
            continue;
        }
        n = Cooking_TakeAnyOf(self, left, left, n, self->recipes[i].anyOf[1]);
        if (n < 0) {
            continue;
        }
        n = Cooking_TakeAnyOf(self, left, left, n, self->recipes[i].anyOf[2]);
        if (n < 0) {
            continue;
        }
        if (!Cooking_OnlyExtrasLeft(self, left, n, self->recipes[i].extras)) {
            continue;
        }
        *valueA = Item_GetStamina(&dish);
        *valueB = Item_GetFatigue(&dish);
        Cooking_AddExtraValues(self, self->recipes[i].extras, left, n, valueA, valueB);
        return self->recipes[i].recipe;
    }
    CookFailed failed = s_FailedDishes;
    return failed.dish[utensil];
}

// 0x0204ae28
int Cooking_TakeRequired(Cooking *self, Item *out, const Item *in, int count, const int *list) {
    int n = 0;
    for (int i = 0; i < COOK_LIST_LEN; i++) {
        if (list[i] < 0) {
            break;
        }
        n++;
    }
    for (int j = 0; j < n; j++) {
        bool found = false;
        for (int k = 0; k < count; k++) {
            if (list[j] == in[k].id) {
                found = true;
                break;
            }
        }
        if (!found) {
            return -1;
        }
    }
    Item tmp[8];
    int m = 0;
    for (int k = 0; k < count; k++) {
        bool found = false;
        for (int j = 0; j < n; j++) {
            if (in[k].id == list[j]) {
                found = true;
                break;
            }
        }
        if (!found) {
            tmp[m++] = in[k];
        }
    }
    for (int i = 0; i < m; i++) {
        out[i] = tmp[i];
    }
    return m;
}

// 0x0204af98
int Cooking_TakeAnyOf(Cooking *self, Item *out, const Item *in, int count, const int *list) {
    int n = 0;
    for (int i = 0; i < COOK_LIST_LEN; i++) {
        if (list[i] < 0) {
            break;
        }
        n++;
    }
    bool found = false;
    for (int j = 0; j < n; j++) {
        for (int k = 0; k < count; k++) {
            if (list[j] == in[k].id) {
                found = true;
                goto done;
            }
        }
    }
done:
    if (n > 0 && !found) {
        return -1;
    }
    int m = 0;
    for (int k = 0; k < count; k++) {
        bool found2 = false;
        for (int j = 0; j < n; j++) {
            if (in[k].id == list[j]) {
                found2 = true;
                break;
            }
        }
        if (!found2) {
            out[m++] = in[k];
        }
    }
    return m;
}

// 0x0204b0b8
BOOL Cooking_OnlyExtrasLeft(Cooking *self, const Item *in, int count, const CookExtra *list) {
    int n = 0;
    for (int i = 0; i < COOK_EXTRA_LEN; i++) {
        if (list[i].item < 0) {
            break;
        }
        n++;
    }
    for (int k = 0; k < count; k++) {
        bool found = false;
        for (int j = 0; j < n; j++) {
            if (in[k].id == list[j].item) {
                found = true;
                break;
            }
        }
        if (!found) {
            return FALSE;
        }
    }
    return TRUE;
}

void _fadd(void);
void _fdiv(void);
void _ffix(void);
void _fflt(void);
void _fmul(void);

// 0x0204b158
void Cooking_AddExtraValues(Cooking *self, const CookExtra *list, const Item *in, int count, int *valueA, int *valueB) {
    int i, j, k;
    int n = 0;
    for (i = 0; i < COOK_EXTRA_LEN; i++) {
        if (list[i].item < 0) {
            break;
        }
        n++;
    }
    for (k = 0; k < count; k++) {
        for (j = 0; j < n; j++) {
            if (in[k].id == list[j].item) {
                i = list[j].valueA;
                *valueA += i + (float)i * in[k].variant / 10.0f;
                i = list[j].valueB;
                *valueB += i + (float)i * in[k].variant / 10.0f;
                break;
            }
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
extern char s_Txt_RecipeFiles_0_0[];
extern char s_Txt_RecipeFiles_1_0[];
extern char s_Txt_RecipeFiles_2_0[];
extern char s_Txt_RecipeFiles_3_0[];
extern char s_Txt_RecipeFiles_4_0[];
extern char s_Txt_RecipeFiles_5_0[];
#pragma explicit_zero_data on
extern void *const s_RecipeFiles[] = {
    (void *)s_Txt_RecipeFiles_0_0,
};
extern void *const data_0214d064[] = {
    (void *)0x17, (void *)s_Txt_RecipeFiles_1_0, (void *)0x2c,
    (void *)s_Txt_RecipeFiles_2_0, (void *)0x13, (void *)s_Txt_RecipeFiles_3_0,
    (void *)0x16, (void *)s_Txt_RecipeFiles_4_0, (void *)0xe,
    (void *)s_Txt_RecipeFiles_5_0, (void *)0x14,
};
/* Dish made per utensil when no recipe matches. */
extern const int s_FailedDishes[] = {
     23,  65,  84, 104, 119, 139,   0,
};
char s_Txt_RecipeFiles_0_0[] = "/console/fryingpan.bin";
char s_Txt_RecipeFiles_1_0[] = "/console/pan.bin";
char s_Txt_RecipeFiles_2_0[] = "/console/oven.bin";
char s_Txt_RecipeFiles_3_0[] = "/console/mixer.bin";
char s_Txt_RecipeFiles_4_0[] = "/console/steamer.bin";
char s_Txt_RecipeFiles_5_0[] = "/console/notuse.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
