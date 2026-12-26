// State 0x7B item picking screen (game/IngredientMenu.h): touch hit test, item list helpers.

#include "game/ItemPickMenu.h"
#include "game/inventory.h"
#include "game/TouchRect.h"

/* Slot position {x, y} in pixels (s_IngredientMenu_SlotAtPoint_0, 21 entries). */
struct U16Point {
    u16 x;
    u16 y;
};

extern "C" {
extern const U16Point s_IngredientMenu_SlotAtPoint_0[];
void _ZN18ScopedRucksackViewD1Ev(void *self);
void Cooking_SetIngredientList(const Item *items, int n);
BOOL IngredientMenu_GetItemAt(IngredientMenu *self, int pos, Item *out);
BOOL Item_Equals(const Item *a, const Item *b);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);

extern char vtbl_TouchRect[];

// 0x02046ab0
int IngredientMenu_SlotAtPoint(u16 x, u16 y) {
    for (u32 i = 0; i < 0x15; i++) {
        if (TouchRect(s_IngredientMenu_SlotAtPoint_0[i].x, s_IngredientMenu_SlotAtPoint_0[i].y, 0x18, 0x18).Contains(x, y)) {
            return i;
        }
    }
    return -1;
}

/* Position (IngredientMenu_GetItemAt) of a slot: slots 3.. are on the current rucksack page. */

// 0x02046b94
int IngredientMenu_SlotToPos(IngredientMenu *self, int slot) {
    if (slot >= 3) {
        slot = self->page * 0x12 + slot;
    }
    return slot;
}

/* pos < number of positions (3 equipment slots, the rucksack, the storage) */
static inline BOOL IsValidPos(u32 pos) {
    RucksackViewObj view;
    RucksackView_Construct(&view);
    BOOL valid = pos < view.View()->Size() + 0xa5;
    _ZN18ScopedRucksackViewD1Ev(&view);
    return valid;
}

/* Number of different item ids among the marked positions. */

// 0x02046bb4
int IngredientMenu_CountPicked(IngredientMenu *self) {
    int n = 0;
    int count = 0;
    int ids[8];
    for (int pos = 3; IsValidPos(pos); pos++) {
        if (self->marked[pos]) {
            Item item;
            BOOL found = FALSE;
            IngredientMenu_GetItemAt(self, pos, &item);
            for (int i = 0; i < n; i++) {
                if (item.id == ids[i]) {
                    found = TRUE;
                    break;
                }
            }
            if (!found) {
                count++;
                ids[n++] = item.id;
            }
        }
    }
    return count;
}

/* Sets the mark of every position holding `item` (same id and variant) to `mark`. */

// 0x02046cc4
void IngredientMenu_MarkItem(IngredientMenu *self, const Item *item, int mark) {
    if (item->id == -1) {
        return;
    }
    for (int pos = 3; IsValidPos(pos); pos++) {
        Item it;
        IngredientMenu_GetItemAt(self, pos, &it);
        if (it.id == item->id && it.variant == item->variant) {
            self->marked[pos] = (s8)mark;
        }
    }
}

/* Stores the different marked items in the item list buffer (Cooking_SetIngredientList). */

// 0x02046db8
void IngredientMenu_StorePicked(IngredientMenu *self) {
    int n = 0;
    int count = 0;
    Item list[8];
    for (int pos = 3; IsValidPos(pos); pos++) {
        if (self->marked[pos]) {
            Item item;
            BOOL found = FALSE;
            IngredientMenu_GetItemAt(self, pos, &item);
            for (int i = 0; i < n; i++) {
                if (Item_Equals(&list[i], &item)) {
                    found = TRUE;
                    break;
                }
            }
            if (!found) {
                count++;
                list[n++] = item;
            }
        }
    }
    Cooking_SetIngredientList(list, count);
}

/* Destructor body of the storage views (empty). */

// 0x02046ef0
void _ZN17ScopedStorageViewD1Ev(void *self) {
}

// 0x02046ef4
void *Vt0217f5a4_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02046f08
void *Vt0217f594_DeletingDtor(void *self) {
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
extern const U16Point s_IngredientMenu_SlotAtPoint_0[] = {
    {  52,  92 },
    {  52, 124 },
    {  52, 156 },
    {  92,  92 },
    {  92, 124 },
    {  92, 156 },
    { 116,  92 },
    { 116, 124 },
    { 116, 156 },
    { 140,  92 },
    { 140, 124 },
    { 140, 156 },
    { 164,  92 },
    { 164, 124 },
    { 164, 156 },
    { 188,  92 },
    { 188, 124 },
    { 188, 156 },
    { 212,  92 },
    { 212, 124 },
    { 212, 156 },
    {  32,  24 },
    {  24,  24 },
    {  92,  92 },
    {  52,  16 },
    {   8,  16 },
    {  16,  96 },
    {  96,  56 },
    {   4,   4 },
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
