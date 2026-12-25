/* List menu: recipes of a category (RecipeListMenu) - first recipe of a category, destructors. */

#include "game/ListMenu.h"

extern "C" {

extern const int s_Recipe_GetCategoryStart_0[];  /* first recipe index per category */
void _ZdlPv(void *p);

// 0x02035f8c
int Recipe_GetCategoryStart(int category) {
    return s_Recipe_GetCategoryStart_0[category];
}

// 0x02035f9c
RecipeListMenu *RecipeListMenu_Dtor(RecipeListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02035fb0
RecipeListMenu *RecipeListMenu_DeletingDtor(RecipeListMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/* .rodata of the TU, defined after the functions (an initialiser seen before a use is folded). */
extern "C" const int s_Recipe_GetCategoryStart_0[] = {
    0, 0x18, 0x42, 0x55, 0x69, 0x78, 0, 4, 0, 0, 0, 0,
    0, 0, 3, 0, 0, 0, 0, 0, 0, 2, 0, 0,
    0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 4,
    0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0,
    0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 2,
    0, 0, 0, 0, 0, 0, 0,
};
