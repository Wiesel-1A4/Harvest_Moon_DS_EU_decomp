// Item list buffer (g_CookSession / g_Cooking_SetIngredientList_0) and a D1/D0 pair over ListMenuBase_DtorBody.

#include "game/ItemPickMenu.h"

extern "C" {

extern CookSession g_CookSession;
extern Item g_Cooking_SetIngredientList_0[];
void *ListMenuBase_DtorBody(void *self);
void _ZdlPv(void *p);

/* Stores `n` items in the list buffer. */
// 0x020432f8
void Cooking_SetIngredientList(const Item *items, int n) {
    int i;
    for (i = 0; i < n; i++) {
        g_Cooking_SetIngredientList_0[i] = items[i];
    }
    g_CookSession.count = n;
}

/* Copies the buffered items to `out`; returns their number. */
// 0x02043350
int Cooking_GetIngredientList(Item *out) {
    int i;
    for (i = 0; i < g_CookSession.count; i++) {
        out[i] = g_Cooking_SetIngredientList_0[i];
    }
    return g_CookSession.count;
}

// 0x020433b0
void *DishListMenu_Dtor(void *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x020433c4
void *DishListMenu_DeletingDtor(void *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"
