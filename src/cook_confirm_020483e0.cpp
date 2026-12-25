// State 0x7E (game/ItemListMenu.h): item of a list slot (vtable slot 11).

#include "game/ItemListMenu.h"

extern "C" {

extern const int data_0214cf3c[];

/* Slot 0: empty, 1: the cooking tool `tool`, 2..: the list items; -1: none. */
// 0x020483e0
BOOL CookConfirm_GetSlotItem(ItemListMenu *self, int index, Item *out) {
    switch (index) {
    case -1:
        break;
    case 0:
        out->id = -1;
        return TRUE;
    case 1:
        out->id = data_0214cf3c[self->tool];
        return TRUE;
    default:
        index -= 2;
        if (index >= self->ingredientCount) {
            out->id = -1;
        } else {
            *out = self->ingredients[index];
        }
        return TRUE;
    }
    return FALSE;
}

}  // extern "C"

extern "C" const int data_0214cf3c[] = {0xc3, 0xc5, 0xc4, 0xc2, 0xc6, -1};  /* defined after its user */
