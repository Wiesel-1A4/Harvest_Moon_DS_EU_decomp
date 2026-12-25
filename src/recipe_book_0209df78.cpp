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
// { recipe, dish item id }
RecipeItem s_RecipeTable[] = {
    {   0, 0x0A1 },
    {   1, 0x0AC },
    {   2, 0x0AF },
    {   3, 0x072 },
    {   4, 0x0AE },
    {   5, 0x073 },
    {   6, 0x07D },
    {   7, 0x09B },
    {   8, 0x0B2 },
    {   9, 0x0B0 },
    {  10, 0x0B1 },
    {  11, 0x070 },
    {  12, 0x05E },
    {  13, 0x060 },
    {  14, 0x074 },
    {  15, 0x09C },
    {  16, 0x091 },
    {  17, 0x092 },
    {  18, 0x08E },
    {  19, 0x067 },
    {  20, 0x0BB },
    {  21, 0x097 },
    {  22, 0x0BC },
    {  23, 0x05B },
    {  24, 0x149 },
    {  25, 0x14A },
    {  26, 0x160 },
    {  27, 0x07F },
    {  28, 0x0C0 },
    {  29, 0x081 },
    {  30, 0x099 },
    {  31, 0x069 },
    {  32, 0x093 },
    {  33, 0x164 },
    {  34, 0x162 },
    {  35, 0x163 },
    {  36, 0x165 },
    {  37, 0x07C },
    {  38, 0x08A },
    {  39, 0x08B },
    {  40, 0x08C },
    {  41, 0x08F },
    {  42, 0x08D },
    {  43, 0x080 },
    {  44, 0x089 },
    {  45, 0x096 },
    {  46, 0x083 },
    {  47, 0x082 },
    {  48, 0x07E },
    {  49, 0x0AB },
    {  50, 0x0A4 },
    {  51, 0x0A5 },
    {  52, 0x0A8 },
    {  53, 0x0A2 },
    {  54, 0x0A3 },
    {  55, 0x0A7 },
    {  56, 0x0A6 },
    {  57, 0x0AA },
    {  58, 0x0A9 },
    {  59, 0x0BD },
    {  60, 0x0BE },
    {  61, 0x0BF },
    {  62, 0x14B },
    {  63, 0x14D },
    {  64, 0x14C },
    {  65, 0x07B },
    {  66, 0x071 },
    {  67, 0x0B6 },
    {  68, 0x0B8 },
    {  69, 0x06A },
    {  70, 0x05F },
    {  71, 0x062 },
    {  72, 0x05D },
    {  73, 0x0B4 },
    {  74, 0x094 },
    {  75, 0x095 },
    {  76, 0x075 },
    {  77, 0x06B },
    {  78, 0x06D },
    {  79, 0x06C },
    {  80, 0x064 },
    {  81, 0x066 },
    {  82, 0x065 },
    {  83, 0x063 },
    {  84, 0x068 },
    {  85, 0x154 },
    {  86, 0x156 },
    {  87, 0x150 },
    {  88, 0x15A },
    {  89, 0x15B },
    {  90, 0x15C },
    {  91, 0x15D },
    {  92, 0x155 },
    {  93, 0x14E },
    {  94, 0x14F },
    {  95, 0x157 },
    {  96, 0x158 },
    {  97, 0x152 },
    {  98, 0x153 },
    {  99, 0x17F },
    { 100, 0x17A },
    { 101, 0x09A },
    { 102, 0x15F },
    { 103, 0x15E },
    { 104, 0x148 },
    { 105, 0x06E },
    { 106, 0x06F },
    { 107, 0x053 },
    { 108, 0x056 },
    { 109, 0x052 },
    { 110, 0x059 },
    { 111, 0x051 },
    { 112, 0x05A },
    { 113, 0x054 },
    { 114, 0x058 },
    { 115, 0x055 },
    { 116, 0x057 },
    { 117, 0x078 },
    { 118, 0x079 },
    { 119, 0x098 },
    { 120, 0x16C },
    { 121, 0x16D },
    { 122, 0x16E },
    { 123, 0x0B9 },
    { 124, 0x0BA },
    { 125, 0x0C1 },
    { 126, 0x09D },
    { 127, 0x09E },
    { 128, 0x086 },
    { 129, 0x084 },
    { 130, 0x085 },
    { 131, 0x0A0 },
    { 132, 0x061 },
    { 133, 0x09F },
    { 134, 0x090 },
    { 135, 0x087 },
    { 136, 0x077 },
    { 137, 0x181 },
    { 138, 0x10E },
    { 139, 0x07A },
};
// BitRef vtable copy, not referenced
u8 *data_02189064[] = {
                    NULL,                 NULL, (u8 *)_ZN6BitRefD1Ev, (u8 *)_ZN6BitRefD0Ev,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
