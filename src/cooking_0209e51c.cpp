// Cooking: puts the dish of a recipe into the inventory.

#include "game/Containers.h"
#include "game/item.h"

extern "C" {

extern const Item s_EmptyItems_Cooking[];
void GameVar_Set(int id, int value);
void Inventory_AddItem(const Item *item, int count);

/*
 * Copies a table Item high halfword first, as the ROM does (here the plain copy and the
 * CopyItem idiom of src/shop_0206a694.cpp load the low halfword first; volatile reads keep
 * the order).
 */
static inline void CopyItemHiFirst(Item *dst, const Item *src) {
    ((u16 *)dst)[1] = *(const volatile u16 *)&((const u16 *)src)[1];
    ((u16 *)dst)[0] = *(const volatile u16 *)&((const u16 *)src)[0];
}

// 0x0209e51c
void Cooking_AddDish(int recipe) {
    if (Recipe_GetDish(recipe) == 0x10E) {
        GameVar_Set(0x60, 1);
    }
    Item item;
    CopyItemHiFirst(&item, &s_EmptyItems_Cooking[61]);
    item.id = Recipe_GetDish(recipe);
    Inventory_AddItem(&item, 1);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const Item s_EmptyItems_Cooking[] = {
    { 0, 0, 0 },
    { 3, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 2, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 4, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 4, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 6, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 5, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 3, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 2, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 1 },
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
