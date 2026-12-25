// Birthdays (setter) and the recipe book.

#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/item.h"

extern "C" {

extern char vtbl_BitRef[];
extern const RecipeItem s_RecipeTable[];
extern GameData *g_GameData;
void _ZN6BitRefC1EP8BitArrayj(BitRef *ref, IBitArray *array, u32 index);
u32 Item_GetStamina(Item *item);
u32 Item_GetFatigue(Item *item);

}  // extern "C"

/*
 * {vptr, u32} value whose temporary is dead in Entity_SetBirthDate (only its 8-byte stack slot
 * remains; real name/vtable unknown). A user-declared destructor keeps the slot without making
 * the struct polymorphic (no weak vtable/destructor copies).
 */
struct DayCount {
    void *vtable;
    u32 mDays;

    DayCount(u32 days) : mDays(days) {}
    ~DayCount() {}
};

// 0x0209df78
void Entity_SetBirthDate(int entity, u32 days) {  // set birthday (entity 0, 1, 0x37..0x52)
    GameData *gd = g_GameData;
    u8 dayOfYear = DayOfYear(DayCount(days).mDays);
    switch (entity) {
    case 0:
        gd->playerBirthday = dayOfYear;
        break;
    case 1:
        gd->npc[entity - 1].date = days;
        break;
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
        gd->animals[entity - 0x37].birthDay = days;
        break;
    }
}

int Recipe_GetDish(int recipe);

/*
 * The global read as a const pointer (mwcc may then reuse `&gd->recipes` across calls): the
 * recipe-book setters below compute the book address for the BitRef first and use it again after
 * the BitRef scope; only with that order (CSE of a const global, the `book` variable created after
 * the BitRef temporaries) are the callee-saved registers allocated like in the ROM. The other
 * functions of the file need the plain (reloaded) global. See "Cleanup W idioms" in
 * docs/MATCHING.md.
 */
namespace constgd {
extern "C" GameData *const g_GameData;
}

extern "C" {

/* Forgets all recipes and caches the dish values of each recipe (dishStats). */
// 0x0209e0c8
void Recipe_ResetAll() {
    int i;
    for (i = 0; i < NUM_RECIPES; i++) {
        {
            BitRef ref;
            _ZN6BitRefC1EP8BitArrayj(&ref, &constgd::g_GameData->recipes.known, i);
            ref = false;
            ref.Destroy();
        }
        RecipeBook *book = &constgd::g_GameData->recipes;
        Item dish;
        dish.id = Recipe_GetDish(i);
        book->dishStats[i][0] = Item_GetStamina(&dish);
        book->dishStats[i][1] = Item_GetFatigue(&dish);
    }
}

}  // extern "C"

// 0x0209e198
BOOL Recipe_IsKnown(u32 recipe) {
    const IBitArray &known = g_GameData->recipes.known;
    return known.Get(recipe);
}

// 0x0209e1dc
BOOL Recipe_KnowsAtLeast134() {
    int count = 0;
    for (int i = 0; i < NUM_RECIPES; i++) {
        if (Recipe_IsKnown(i)) {
            count++;
        }
    }
    return count >= 0x86;
}

extern "C" {

/* Marks `recipe` as known and stores its ingredients (terminated by id -1 when fewer than 8). */
// 0x0209e214
void Recipe_Learn(int recipe, const Item *ingredients, int count) {
    {
        BitRef ref;
        _ZN6BitRefC1EP8BitArrayj(&ref, &constgd::g_GameData->recipes.known, recipe);
        ref = true;
        ref.Destroy();
    }
    RecipeBook *book = &constgd::g_GameData->recipes;
    int i;
    for (i = 0; i < count; i++) {
        book->ingredients[recipe][i].id = ingredients[i].id;
        book->ingredients[recipe][i].variant = ingredients[i].variant;
        book->ingredients[recipe][i].unk3 = ingredients[i].unk3;
    }
    if (count < RECIPE_MAX_INGREDIENTS) {
        book->ingredients[recipe][count].id = -1;
    }
}

}  // extern "C"

// 0x0209e300
int Recipe_CountForUtensil(int i) {
    switch (i) {
    case 0:
        return 0x17;
    case 1:
        return 0x29;
    case 2:
        return 0x12;
    case 3:
        return 0x13;
    case 4:
        return 0xE;
    case 5:
        return 0x13;
    }
    return 0;
}

// 0x0209e35c
int Recipe_GetUtensil(int recipe) {
    if (recipe <= 0x17) {
        return 0;
    }
    if (recipe <= 0x41) {
        return 1;
    }
    if (recipe <= 0x54) {
        return 2;
    }
    if (recipe <= 0x68) {
        return 3;
    }
    if (recipe <= 0x77) {
        return 4;
    }
    return 5;
}

// 0x0209e39c
int Recipe_GetDish(int recipe) {
    for (u32 i = 0; i < NUM_RECIPES; i++) {
        if (recipe == s_RecipeTable[i].recipe) {
            return s_RecipeTable[i].item;
        }
    }
    return -1;
}

// 0x0209e3d4
int Dish_GetRecipe(int item) {
    for (u32 i = 0; i < NUM_RECIPES; i++) {
        if (item == s_RecipeTable[i].item) {
            return s_RecipeTable[i].recipe;
        }
    }
    return -1;
}

// 0x0209e408
int Recipe_GetIngredients(Item *out, int recipe) {
    RecipeBook *book = &g_GameData->recipes;
    int i;
    for (i = 0; i < RECIPE_MAX_INGREDIENTS; i++) {
        if (book->ingredients[recipe][i].id == -1) {
            break;
        }
        out[i].id = book->ingredients[recipe][i].id;
        out[i].variant = book->ingredients[recipe][i].variant;
        out[i].unk3 = book->ingredients[recipe][i].unk3;
    }
    return i;
}

// 0x0209e46c
void Recipe_SetDishValues(int recipe, u32 a, u32 b) {
    RecipeBook *book = &g_GameData->recipes;
    book->dishStats[recipe][0] = a;
    book->dishStats[recipe][1] = b;
}

// 0x0209e494
void Recipe_GetDishValues(int recipe, u32 *a, u32 *b) {
    RecipeBook *book = &g_GameData->recipes;
    *a = book->dishStats[recipe][0];
    *b = book->dishStats[recipe][1];
}

// 0x0209e4c4
u32 Dish_GetRecordedStamina(int item) {
    RecipeBook *book = &g_GameData->recipes;
    return book->dishStats[Dish_GetRecipe(item)][0];
}

// 0x0209e4f0
u32 Dish_GetRecordedFatigue(int item) {
    RecipeBook *book = &g_GameData->recipes;
    return book->dishStats[Dish_GetRecipe(item)][1];
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN6BitRefD1Ev(void);
void _ZN6BitRefD0Ev(void);
#pragma explicit_zero_data on
u32 data_02188bf4[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004,
};
u32 s_RecipeTable[] = {
    0x00000000,
};
void *data_02188c08[] = {
    (void *)0xa1, (void *)0x1, (void *)0xac,
    (void *)0x2, (void *)0xaf, (void *)0x3,
    (void *)0x72, (void *)0x4, (void *)0xae,
    (void *)0x5, (void *)0x73, (void *)0x6,
    (void *)0x7d, (void *)0x7, (void *)0x9b,
    (void *)0x8, (void *)0xb2, (void *)0x9,
    (void *)0xb0, (void *)0xa, (void *)0xb1,
    (void *)0xb, (void *)0x70, (void *)0xc,
    (void *)0x5e, (void *)0xd, (void *)0x60,
    (void *)0xe, (void *)0x74, (void *)0xf,
    (void *)0x9c, (void *)0x10, (void *)0x91,
    (void *)0x11, (void *)0x92, (void *)0x12,
    (void *)0x8e, (void *)0x13, (void *)0x67,
    (void *)0x14, (void *)0xbb, (void *)0x15,
    (void *)0x97, (void *)0x16, (void *)0xbc,
    (void *)0x17, (void *)0x5b, (void *)0x18,
    (void *)0x149, (void *)0x19, (void *)0x14a,
    (void *)0x1a, (void *)0x160, (void *)0x1b,
    (void *)0x7f, (void *)0x1c, (void *)0xc0,
    (void *)0x1d, (void *)0x81, (void *)0x1e,
    (void *)0x99, (void *)0x1f, (void *)0x69,
    (void *)0x20, (void *)0x93, (void *)0x21,
    (void *)0x164, (void *)0x22, (void *)0x162,
    (void *)0x23, (void *)0x163, (void *)0x24,
    (void *)0x165, (void *)0x25, (void *)0x7c,
    (void *)0x26, (void *)0x8a, (void *)0x27,
    (void *)0x8b, (void *)0x28, (void *)0x8c,
    (void *)0x29, (void *)0x8f, (void *)0x2a,
    (void *)0x8d, (void *)0x2b, (void *)0x80,
    (void *)0x2c, (void *)0x89, (void *)0x2d,
    (void *)0x96, (void *)0x2e, (void *)0x83,
    (void *)0x2f, (void *)0x82, (void *)0x30,
    (void *)0x7e, (void *)0x31, (void *)0xab,
    (void *)0x32, (void *)0xa4, (void *)0x33,
    (void *)0xa5, (void *)0x34, (void *)0xa8,
    (void *)0x35, (void *)0xa2, (void *)0x36,
    (void *)0xa3, (void *)0x37, (void *)0xa7,
    (void *)0x38, (void *)0xa6, (void *)0x39,
    (void *)0xaa, (void *)0x3a, (void *)0xa9,
    (void *)0x3b, (void *)0xbd, (void *)0x3c,
    (void *)0xbe, (void *)0x3d, (void *)0xbf,
    (void *)0x3e, (void *)0x14b, (void *)0x3f,
    (void *)0x14d, (void *)0x40, (void *)0x14c,
    (void *)0x41, (void *)0x7b, (void *)0x42,
    (void *)0x71, (void *)0x43, (void *)0xb6,
    (void *)0x44, (void *)0xb8, (void *)0x45,
    (void *)0x6a, (void *)0x46, (void *)0x5f,
    (void *)0x47, (void *)0x62, (void *)0x48,
    (void *)0x5d, (void *)0x49, (void *)0xb4,
    (void *)0x4a, (void *)0x94, (void *)0x4b,
    (void *)0x95, (void *)0x4c, (void *)0x75,
    (void *)0x4d, (void *)0x6b, (void *)0x4e,
    (void *)0x6d, (void *)0x4f, (void *)0x6c,
    (void *)0x50, (void *)0x64, (void *)0x51,
    (void *)0x66, (void *)0x52, (void *)0x65,
    (void *)0x53, (void *)0x63, (void *)0x54,
    (void *)0x68, (void *)0x55, (void *)0x154,
    (void *)0x56, (void *)0x156, (void *)0x57,
    (void *)0x150, (void *)0x58, (void *)0x15a,
    (void *)0x59, (void *)0x15b, (void *)0x5a,
    (void *)0x15c, (void *)0x5b, (void *)0x15d,
    (void *)0x5c, (void *)0x155, (void *)0x5d,
    (void *)0x14e, (void *)0x5e, (void *)0x14f,
    (void *)0x5f, (void *)0x157, (void *)0x60,
    (void *)0x158, (void *)0x61, (void *)0x152,
    (void *)0x62, (void *)0x153, (void *)0x63,
    (void *)0x17f, (void *)0x64, (void *)0x17a,
    (void *)0x65, (void *)0x9a, (void *)0x66,
    (void *)0x15f, (void *)0x67, (void *)0x15e,
    (void *)0x68, (void *)0x148, (void *)0x69,
    (void *)0x6e, (void *)0x6a, (void *)0x6f,
    (void *)0x6b, (void *)0x53, (void *)0x6c,
    (void *)0x56, (void *)0x6d, (void *)0x52,
    (void *)0x6e, (void *)0x59, (void *)0x6f,
    (void *)0x51, (void *)0x70, (void *)0x5a,
    (void *)0x71, (void *)0x54, (void *)0x72,
    (void *)0x58, (void *)0x73, (void *)0x55,
    (void *)0x74, (void *)0x57, (void *)0x75,
    (void *)0x78, (void *)0x76, (void *)0x79,
    (void *)0x77, (void *)0x98, (void *)0x78,
    (void *)0x16c, (void *)0x79, (void *)0x16d,
    (void *)0x7a, (void *)0x16e, (void *)0x7b,
    (void *)0xb9, (void *)0x7c, (void *)0xba,
    (void *)0x7d, (void *)0xc1, (void *)0x7e,
    (void *)0x9d, (void *)0x7f, (void *)0x9e,
    (void *)0x80, (void *)0x86, (void *)0x81,
    (void *)0x84, (void *)0x82, (void *)0x85,
    (void *)0x83, (void *)0xa0, (void *)0x84,
    (void *)0x61, (void *)0x85, (void *)0x9f,
    (void *)0x86, (void *)0x90, (void *)0x87,
    (void *)0x87, (void *)0x88, (void *)0x77,
    (void *)0x89, (void *)0x181, (void *)0x8a,
    (void *)0x10e, (void *)0x8b, (void *)0x7a,
    NULL, NULL, (void *)_ZN6BitRefD1Ev,
    (void *)_ZN6BitRefD0Ev,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
