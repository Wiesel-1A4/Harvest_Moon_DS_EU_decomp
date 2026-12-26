// State 0x7B item picking screen (game/IngredientMenu.h): item at a position, slot geometry.

#include "game/ItemPickMenu.h"
#include "game/inventory.h"
#include "game/GameData.h"

extern "C" {
void _ZN18ScopedRucksackViewD1Ev(void *self);
void _ZN17ScopedStorageViewD1Ev(void *self);
Item *Player_GetTool(void);
Item *Player_GetHeldItem(void);
Item *Player_GetAccessory(void);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
ItemViewObj *FridgeView_Construct(ItemViewObj *self);

extern GameData *g_GameData;

// 0x0204662c
void IngredientMenu_ShowUnusableText(MenuState *self) {
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, "Tu ne peux pas utiliser \xc0" "a.", 0, 0, 0);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, "Das kannst du nicht verwenden!", 0, 0, 0);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, "Non puoi usarlo.", 0, 0, 0);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, "No puedes utilizar eso.", 0, 0, 0);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, "You can't use that.", 0, 0, 0);
    }
}

// 0x0204686c
BOOL IngredientMenu_GetItemAt(IngredientMenu *self, int pos, Item *out) {
    switch (pos) {
    case -1:
        break;
    case 0:
        *out = *Player_GetTool();
        return TRUE;
    case 1:
        *out = *Player_GetHeldItem();
        return TRUE;
    case 2:
        *out = *Player_GetAccessory();
        return TRUE;
    default: {
        BOOL inRucksack;
        {
            RucksackViewObj tmp;
            RucksackView_Construct(&tmp);
            inRucksack = (u32)pos < tmp.View()->Size() + 3;
            _ZN18ScopedRucksackViewD1Ev(&tmp);
        }
        if (inRucksack) {
            RucksackViewObj view;
            RucksackView_Construct(&view);
            *out = view.items->At(pos - 3);
            _ZN18ScopedRucksackViewD1Ev(&view);
        } else {
            ItemViewObj storage;
            FridgeView_Construct(&storage);
            RucksackViewObj view;
            RucksackView_Construct(&view);
            int i = pos - 3 - view.View()->Size();
            *out = storage.items->At(i);
            _ZN18ScopedRucksackViewD1Ev(&view);
            _ZN17ScopedStorageViewD1Ev(&storage);
        }
        return TRUE;
    }
    }
    return FALSE;
}

/* D1 of the storage0 view (vtable s_FridgeView_Construct_0). */

// 0x02046a04
void *FridgeView_Dtor(void *self) {
    _ZN17ScopedStorageViewD1Ev(self);
    return self;
}

/* x position of a slot (pixels). */

// 0x02046a18
int IngredientMenu_GetSlotX(int slot) {
    if (slot < 3) {
        return 0x38;
    }
    return (slot - 3) / 3 * 0x18 + 0x60;
}

/* y position of a slot (pixels). */

// 0x02046a48
int IngredientMenu_GetSlotY(int slot) {
    return slot % 3 * 0x20 + 0x60;
}

/* OBJ tile of the icon of a slot (two banks). */

// 0x02046a70
u16 IngredientMenu_GetIconTile(int slot, BOOL second) {
    return slot * 2 + 0x1b + (second ? 0 : 0x2a);
}

/* OBJ palette of the icon of a slot (two banks). */

// 0x02046a94
u16 IngredientMenu_GetIconPalette(int slot, BOOL second) {
    return slot + (second ? 0 : 0x15);
}

}  // extern "C"
