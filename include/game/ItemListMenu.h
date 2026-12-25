#ifndef GAME_ITEMLISTMENU_H
#define GAME_ITEMLISTMENU_H

#include "types.h"
#include "game/MenuState.h"
#include "game/UiScreen.h"
#include "game/Containers.h"
#include "game/ListMenu.h"

/*
 * The recipe screen (Screen02035fcc in game/ListMenu.h, base ctor RecipeScreen C2 0x020362C4) is also the base of
 * the states 0x7A (ctor CookRecipe_Construct, vtable vtbl_CookRecipe) and 0x7E (ctor CookConfirm_Construct,
 * vtable vtbl_CookConfirm): ten item slots (0 dish, 1 cooking tool, 2.. ingredients). Their
 * vtables extend the State interface with slot 11 (0x2C, GetSlotItem: RecipeScreen_GetSlotItem for 0x7A,
 * CookConfirm_GetSlotItem for 0x7E) and slot 12 (0x30, Redraw: CookRecipe_Redraw / CookConfirm_Redraw).
 */
typedef Screen02035fcc ItemListMenu;

/* State 0x7A (ctor CookRecipe_Construct, vtable vtbl_CookRecipe). */
struct CookRecipeScreen : ItemListMenu {
    u8 unk5C68;              /* 0x5C68: 1 */
    u8 unk5C69;              /* 0x5C69 */
    u8 unk5C6A;              /* 0x5C6A */
    u8 pad5C6B;
    ConsObj cells5C6C;   /* 0x5C6C */
    UiButton btn5C78;   /* 0x5C78 */
    UiButton btn5CB8;   /* 0x5CB8 */
    UiButton btn5CF8;   /* 0x5CF8 */
};

/* State 0x7E (ctor CookConfirm_Construct, vtable vtbl_CookConfirm). */
struct CookConfirmScreen : ItemListMenu {
    int timer;               /* 0x5C68: frames, up to 0x1E */
    ConsObj cells5C6C;   /* 0x5C6C */
    UiButton btns[4];        /* 0x5C78 */
};

/* The virtual interface of the item list states (for the virtual calls only). */
class ItemListState : public State {
public:
    virtual BOOL GetSlotItem(int index, Item *out);  /* slot 11 (0x2C) */
    virtual void Redraw();                           /* slot 12 (0x30) */
};

static inline ItemListState *ItemListVt(ItemListMenu *self) {
    return (ItemListState *)self;
}

extern "C" void _ZN12UiIconSpriteD1Ev(void *self);
extern "C" void MenuState_DtorBody(void *self);
extern "C" void __cxa_vec_cleanup(void *arr, u32 n, u32 size, void (*dtor)(void *));

/* Inline destructor body of the derived states (their member, then the base). */
template <class T> static inline void ItemListMenu_Destroy(T *self) {
    self->cells5C6C.Destroy();
    __cxa_vec_cleanup(self->icons, 10, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->res53C0.Destroy();
    MenuState_DtorBody(self);
}

extern "C" ButtonSpriteView *UiButtonSprite_ConstructAt(ButtonSpriteView *self, int a1, int a2, int a3, int x, int y);

/* Inline constructor of a button member with sprite `id` at (px, py) and the touch rectangle
   (-0x10, -0xC, 0x20, 0x18) (cf. MENU_BUTTON_CONSTRUCT in game/MenuTab.h); _P: the vptr
   stores through the member pointer. */
#define LIST_BUTTON_CONSTRUCT(ptr, member, id, px, py) \
    do { \
        UiButton *ptr = &(member); \
        UiButtonSprite_ConstructAt(ptr, id, 0, 0, px, py); \
        ptr->touch.vtable = (_ZTV11UiTouchBase + 0x8); \
        ptr->touch.x = -0x10; \
        ptr->touch.y = -0xc; \
        ptr->touch.w = 0x20; \
        ptr->touch.h = 0x18; \
        ptr->touch.state = 0; \
        *(void **)&(member) = (_ZTV12UiButtonBase + 0x8); \
        ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24); \
        *(void **)&(member) = (_ZTV13UiTouchButton + 0x8); \
        ptr->touch.vtable = (_ZTV13UiTouchButton + 0x24); \
    } while (0)
#define LIST_BUTTON_CONSTRUCT_P(ptr, member, id, px, py)     do {         UiButton *ptr = &(member);         UiButtonSprite_ConstructAt(ptr, id, 0, 0, px, py);         UiTouchArea *ptr##_t = &ptr->touch;         ptr##_t->vtable = (_ZTV11UiTouchBase + 0x8);         ptr##_t->x = -0x10;         ptr##_t->y = -0xc;         ptr##_t->w = 0x20;         ptr##_t->h = 0x18;         ptr##_t->state = 0;         *(void **)ptr = (_ZTV12UiButtonBase + 0x8);         ptr##_t->vtable = (_ZTV12UiButtonBase + 0x24);         *(void **)ptr = (_ZTV13UiTouchButton + 0x8);         ptr##_t->vtable = (_ZTV13UiTouchButton + 0x24);     } while (0)

#endif
