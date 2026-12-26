// State 0x7A (item list screen, game/ItemListMenu.h): update, draw, destructors.

#include "game/ItemListMenu.h"
#include "game/StorageMenu.h"
#include "game/GameData.h"
#include "game/data_table.h"

/* State per cooking tool (s_CookRecipeToolStates, 6 ints). */
struct StateTable6 {
    int v[6];
};

extern "C" char s_EmptyString[];

static inline int PostMsg8(StateMachine *sm, u32 v) {
    return StateMachine_Post(sm, 8, v, 0, 0, 0);
}

/* Message 8 with the empty text s_EmptyString. */
static inline int ClearText(StateMachine *sm) {
    return PostMsg8(sm, (u32)s_EmptyString);
}

/* Fields of the recipe screen in Screen02035fcc::unk5B78. */
struct ItemListFields {
    u8 base[0x5B78];
    ItemSlotView views[10];  /* 0x5B78: dish, tool, ingredients */
    u8 unk5BC8[0xC];         /* 0x5BC8 */
    u8 text[0x60];           /* 0x5BD4: Array<u8, 92> */
};

static inline ItemListFields *Fields(ItemListMenu *self) {
    return (ItemListFields *)self;
}

static inline ItemSlotView *Slots(ItemListMenu *self) {
    return Fields(self)->views;
}

static inline IArray<u8> *TextArr(ItemListMenu *self) {
    return (IArray<u8> *)Fields(self)->text;
}

/* The same text as a message argument. The original computes the address twice: written as a
   different expression than TextArr (the same one twice makes mwcc keep self + 0x3D4 in a
   register across the call). */
static inline const char *TextPtr(ItemListMenu *self) {
    return (const char *)&((IArray<u8> *)((u8 *)self + 0x5BD4))->At(0);
}

extern "C" {
extern char g_SpriteMgr[];
void MenuState_Draw(void *self, int arg);
void SpriteMgr_AddDefault(UiPos *pos);
void RecipeScreen_DrawSlotFrames(ItemListMenu *self);
BOOL RecipeScreen_LoadIcon(ItemListMenu *self, int slot);
void Pal_MarkObjExtDirty(int a0);
void Pal_ApplyObjExtBlend(BOOL mainScreen);
void SpriteMgr_Add(void *a0, int a1, int a2, UiPos *pos, int a4);

extern const StateTable6 s_CookRecipeToolStates;
extern char vtbl_ConsObj[];
extern char vtbl_StateMsg[];
extern char s_EmptyString[];
extern char s_Txt_CookRecipe_Update_FR[];
extern char s_Txt_CookRecipe_Update_DE[];
extern char s_Txt_CookRecipe_Update_IT[];
extern char s_Txt_CookRecipe_Update_ES[];
extern char s_Txt_CookRecipe_Update_EN[];
extern GameData *g_GameData;
extern u8 g_TouchFlags;
extern u16 g_KeysPressed;
extern u16 g_TouchY;
extern u16 g_TouchX;
extern char g_SpriteMgr[];
int MenuState_Update(MenuState *self);
int RecipeScreen_SlotAtPoint(int x, int y);
void Cooking_SetIngredientList(const Item *items, int n);
BOOL _Z12Item_GetNamePK4ItemPc(const Item *item, const u8 *text);
void Fade_Start(int a0, int a1, int a2);
int Sound_PlaySeq(int se, int a1);

// 0x02043b14
int CookRecipe_Update(CookRecipeScreen *self) {
    if (MenuState_Update(self)) {
        self->unk5C6A = 0;
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if ((self->unk5C69 && self->unk5C6A && (g_KeysPressed & 1)) || (g_KeysPressed & 2) ||
        (g_KeysPressed & 0x400) || (g_KeysPressed & 0x800) || (g_KeysPressed & 0x100) ||
        (g_KeysPressed & 0x200)) {
        self->unk5C69 = 0;
        ClearText(self->owner);
        return 1;
    }
    self->unk5C6A = 1;
    if (self->unk5C69) {
        return 1;
    }
    self->btn5C78.VCall3();
    self->btn5CB8.VCall3();
    self->btn5CF8.VCall3();
    if (self->btn5C78.touch.state == 1) {
        if (self->nextState == self->id && self->unk5C68) {
            self->nextState = 0x7f;
            Sound_PlaySeq(0x6d, 2);
            Fade_Start(6, 1, 0);
        } else {
            int shown = 1;  /* not folded: the copy of b5 is an `and #0xff` of the register */
            self->unk5C69 = shown;
            if (g_GameData->language == 2) {
                StateMachine_PostText(self->owner, s_Txt_CookRecipe_Update_FR, 3, shown, 0);
            } else if (g_GameData->language == 3) {
                StateMachine_PostText(self->owner, s_Txt_CookRecipe_Update_DE, 3, shown, 0);
            } else if (g_GameData->language == 4) {
                StateMachine_PostText(self->owner, s_Txt_CookRecipe_Update_IT, 3, shown, 0);
            } else if (g_GameData->language == 5) {
                StateMachine_PostText(self->owner, s_Txt_CookRecipe_Update_ES, 3, shown, 0);
            } else if (g_GameData->language == 1) {
                StateMachine_PostText(self->owner, s_Txt_CookRecipe_Update_EN, 3, shown, 0);
            }
        }
    } else if (self->btn5CB8.touch.state == 1) {
        if (self->nextState == self->id) {
            self->nextState = 0x7c;
            Sound_PlaySeq(0x6d, 2);
            Fade_Start(6, 1, 0);
        }
    } else if (self->btn5CF8.touch.state == 1 && self->nextState == self->id) {
        Cooking_SetIngredientList(NULL, 0);
        StateTable6 states = s_CookRecipeToolStates;
        self->nextState = states.v[self->tool];
        Sound_PlaySeq(0x6d, 2);
        Fade_Start(6, 1, 0);
    }
    if (g_TouchFlags & 8) {
        int pos = RecipeScreen_SlotAtPoint(g_TouchX, g_TouchY);
        if (pos != -1) {
            ItemSlotView *view = &Slots(self)[pos];
            if (view->item.id == -1) {
                ClearText(self->owner);
            } else if (_Z12Item_GetNamePK4ItemPc(&view->item, &TextArr(self)->At(0))) {
                StateMachine_PostText(self->owner, TextPtr(self), 0, 0, 0);
            }
        }
    }
    return 0;
}

static inline void DrawIcon(IconSpriteView *icon) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &icon->pos, 1);
}

// 0x02044134
void CookRecipe_Draw(CookRecipeScreen *self, int arg) {
    if (self->redraw) {
        self->redraw = 0;
        ItemListVt(self)->Redraw();
    }
    MenuState_Draw(self, arg);
    if (self->refreshSlots) {
        RecipeScreen_DrawSlotFrames(self);
        self->refreshSlots = 0;
    }
    BOOL any = FALSE;
    for (int i = 0; i < self->ingredientCount + 2; i++) {
        any = (any | RecipeScreen_LoadIcon(self, i)) ? TRUE : FALSE;
        if (i == 1 && self->tool == 5) {
            continue;
        }
        DrawIcon((IconSpriteView *)self->icons[i]);
    }
    if (any) {
        Pal_ApplyObjExtBlend(0);
        Pal_MarkObjExtDirty(0);
    }
    self->btn5C78.VCall2();
    SpriteMgr_AddDefault(&self->btn5C78.pos);
    self->btn5CB8.VCall2();
    SpriteMgr_AddDefault(&self->btn5CB8.pos);
    self->btn5CF8.VCall2();
    SpriteMgr_AddDefault(&self->btn5CF8.pos);
}

// 0x0204429c
CookRecipeScreen *CookRecipe_Dtor(CookRecipeScreen *self) {
    ItemListMenu_Destroy(self);
    return self;
}

// 0x02044304
CookRecipeScreen *CookRecipe_DeletingDtor(CookRecipeScreen *self) {
    ItemListMenu_Destroy(self);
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
/* Per cooking tool: the state to change to. */
extern const StateTable6 s_CookRecipeToolStates = {
    { 116, 117, 118, 119, 120, 121 },
};
extern const MenuTemplates s_MenuTemplates_0214cb40 = { { { 0, 3 }, { 0, 2 }, { 0, 4 } }, { { 4 }, { 6 }, { 5 }, { 3 }, { 2 } } };
CharTable<28> s_Txt_CookRecipe_Update_FR = { "Pas assez d'ingr\xc2" "dients.\0\0\0" };
char s_Txt_CookRecipe_Update_DE[] = "Nicht genug Zutaten!";
char s_Txt_CookRecipe_Update_IT[] = "Ingredienti insufficienti.";
char s_Txt_CookRecipe_Update_ES[] = "Ingredientes insuficientes.";
char s_Txt_CookRecipe_Update_EN[] = "Not enough ingredients.";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
