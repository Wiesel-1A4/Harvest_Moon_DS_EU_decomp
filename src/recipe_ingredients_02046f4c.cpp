// State 0x7C (item picking screen, game/IngredientMenu.h): update and destructors.

#include "game/ItemPickMenu.h"

extern "C" {
IngredientMenu *IngredientMenu_DtorBody(IngredientMenu *self);

extern char s_EmptyString[];
extern volatile u8 g_TouchFlags;
extern u16 g_TouchY;
extern u16 g_TouchX;

}  // extern "C"

static inline IArray<u8> *Arr5D68(IngredientMenu *self) {
    return (IArray<u8> *)self->unk5D68;
}

/* Clears the message window (message 8 with the empty text s_EmptyString). Going through this
   helper puts its messages after the direct ones in the stack frame. */
static inline void ClearText(IngredientMenu *self) {
    StateMachine_Post(self->owner, 8, (u32)s_EmptyString, 0, 0, 0);
}

extern "C" {
int MenuState_Update(MenuState *self, void *scene);
void Cooking_SetIngredientList(const Item *items, int n);
void IngredientMenu_UpdateSlots(IngredientMenu *self);
void IngredientMenu_ShowEnoughText(MenuState *self);
void IngredientMenu_ShowUnusableText(MenuState *self);
int IngredientMenu_SlotAtPoint(u16 x, u16 y);
int IngredientMenu_SlotToPos(IngredientMenu *self, int slot);
int IngredientMenu_CountPicked(IngredientMenu *self);
void IngredientMenu_MarkItem(IngredientMenu *self, const Item *item, int mark);
void IngredientMenu_StorePicked(IngredientMenu *self);
int Item_GetKind(const Item *item);
BOOL _Z12Item_GetNamePK4ItemPc(const Item *item, const u8 *a1);
void Fade_Start(int a0, int a1, int a2);
void Sound_PlaySeq(int a0, int a1);

// 0x02046f4c
int RecipeIngredientMenu_Update(IngredientMenu *self, void *scene) {
    int handled = MenuState_Update(self, scene);
    handled = (handled | Fade_IsActive(0)) ? 1 : 0;
    self->btn23C4.VCall3();
    self->btn2408.VCall3();
    self->btn5EB0.VCall3();
    self->btn5EF0.VCall3();
    if (self->btn5EB0.touch.state == 1) {
        if (IngredientMenu_CountPicked(self) > 0) {
            if (self->nextState == self->id) {
                self->nextState = 0x7d;
                Sound_PlaySeq(0x6d, 2);
                if (self->nextState != self->id) {
                    IngredientMenu_StorePicked(self);
                    Fade_Start(6, 1, 0);
                }
            }
        } else {
            u32 text = (u32)"Select ingredients.";
            StateMachine_Post(self->owner, 8, text, 0, 0, 0);
        }
    } else if (self->btn5EF0.touch.state == 1 && self->nextState == self->id) {
        self->nextState = 0x7a;
        Sound_PlaySeq(0x6d, 2);
        if (self->nextState != self->id) {
            Cooking_SetIngredientList(0, 0);
            Fade_Start(6, 1, 0);
        }
    }
    if (!handled) {
        int page = self->page;
        if (self->btn23C4.touch.state == 2) {
            self->page = page <= 0 ? self->capacity : page - 1;
        }
        if (self->btn2408.touch.state == 2) {
            self->page = self->page >= self->capacity ? 0 : self->page + 1;
        }
        if (self->page != page) {
            IngredientMenu_UpdateSlots(self);
            self->redraw = 1;
            ClearText(self);
        }
        int up = self->btn23C4.touch.state & 2 ? 1 : 0;
        int down = self->btn2408.touch.state & 2 ? 1 : 0;
        handled = (up | down) ? 1 : 0;
    }
    if (!handled && (g_TouchFlags & 8)) {
        int slot = IngredientMenu_SlotAtPoint(g_TouchX, g_TouchY);
        if (slot != -1) {
            ItemSlotView *view = &self->slots[slot];
            if (view->item.id == -1 || self->marked[IngredientMenu_SlotToPos(self, slot)] != 0) {
                ClearText(self);
                IngredientMenu_MarkItem(self, &view->item, 0);
                IngredientMenu_UpdateSlots(self);
                self->redraw = 1;
            } else if (IngredientMenu_CountPicked(self) >= 8) {
                IngredientMenu_ShowEnoughText(self);
            } else if (Item_GetKind(&view->item) != 1) {
                IngredientMenu_ShowUnusableText(self);
            } else if (_Z12Item_GetNamePK4ItemPc(&view->item, &Arr5D68(self)->At(0))) {
                StateMachine_Post(self->owner, 8, (u32)&Arr5D68(self)->At(0), 0, 0, 0);
                IngredientMenu_MarkItem(self, &view->item, 1);
                IngredientMenu_UpdateSlots(self);
                self->redraw = 1;
            }
        }
    }
    return handled;
}

// 0x0204740c
IngredientMenu *RecipeIngredientMenu_Dtor(IngredientMenu *self) {
    IngredientMenu_DtorBody(self);
    return self;
}

// 0x02047420
IngredientMenu *RecipeIngredientMenu_DeletingDtor(IngredientMenu *self) {
    IngredientMenu_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"
