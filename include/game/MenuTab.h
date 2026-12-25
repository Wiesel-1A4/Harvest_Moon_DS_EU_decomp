#ifndef GAME_MENUTAB_H
#define GAME_MENUTAB_H

#include "types.h"
#include "game/StateMachine.h"
#include "game/UiScreen.h"
#include "game/BottomWindow.h"
#include "game/MenuState.h"

/* The field-state window at +0xC of a MenuState (game/MenuState.h, base of the menu screens). */
static inline BottomWindow *MenuWindow(MenuState *self) {
    return (BottomWindow *)self->unkC;
}

/*
 * Pause-menu screen base with the five tab buttons on the left (0x2584 bytes, ctor
 * MenuTabState_Construct(self, owner, id, bg), vtable vtbl_MenuTabState = {D1 MenuTabState_Dtor, D0
 * MenuTabState_DeletingDtor, Update MenuTabState_Update, Draw MenuTabState_Draw, State_DefaultDrawMain, MenuTabState_Load,
 * MenuTabState_PostVBlank, State defaults, MenuState_OnMessage}; base-object dtor MenuTabState_DtorBody).
 * Tabs switch to the states 1 (diary), 2 (rucksack), 3 (whole map), 5 (farm assets) and 0x32 (Harvest Sprite Station) - see MenuTabState_Update.
 * Derived: rucksack screen (ctor _ZN7RkMenu2C1EP12StateMachine), whole map (WholeMap_Construct), diary
 * (Diary_Construct), FarmAssetsMenu_Construct, SpriteStation_Construct.
 */
struct MenuTabState : MenuState {
    ConsObj tabCells;    /* 0x23B4: cons_obj entry 0 (tab button graphics) */
    UiButton tabs[5];        /* 0x23C0 */
    int nextState;           /* 0x2500: state chosen with the tabs (initially the own id) */
    ConsObj toggleCells; /* 0x2504: cons_obj entry 0x31 */
    UiButton toggle;         /* 0x2510: on/off button (states 2 and 0x32 only) */
    ButtonSpriteView toggleIcon;  /* 0x2550 */
    u8 hasToggle;            /* 0x2580: state 2 or 0x32 */
    u8 tabsEnabled;          /* 0x2581 */
    u8 pad2582[2];
};

#define MENUTAB_ASSERT_OFFSET(field, off) \
    typedef char __check_MenuTabState_##field[((unsigned long)&((MenuTabState *)0)->field == (off)) ? 1 : -1]
MENUTAB_ASSERT_OFFSET(tabCells, 0x23B4);
MENUTAB_ASSERT_OFFSET(tabs, 0x23C0);
MENUTAB_ASSERT_OFFSET(nextState, 0x2500);
MENUTAB_ASSERT_OFFSET(toggle, 0x2510);
MENUTAB_ASSERT_OFFSET(toggleIcon, 0x2550);
MENUTAB_ASSERT_OFFSET(hasToggle, 0x2580);
typedef char __check_MenuTabState_size[(sizeof(MenuTabState) == 0x2584) ? 1 : -1];

extern "C" {
extern char vtbl_MenuTabState[];  /* MenuTabState vtable */
extern u8 g_MenuTabState_Construct_0;      /* toggle state (saved to StateMachine::unkC by states 2 / 0x32) */
MenuState *MenuState_Construct(MenuState *self, StateMachine *owner, int id, int screen);
MenuState *MenuState_DtorBody(MenuState *self);
ButtonSpriteView *UiButtonSprite_ConstructAt(ButtonSpriteView *self, int a1, int a2, int a3, int x, int y);
MenuTabState *MenuTabState_Construct(MenuTabState *self, StateMachine *owner, int id, int bg);
MenuTabState *MenuTabState_DtorBody(MenuTabState *self);
}

/* Inline destructor body of MenuTabState (D1 MenuTabState_Dtor, D0 MenuTabState_DeletingDtor, D2 MenuTabState_DtorBody). */
static inline void MenuTabState_Destroy(MenuTabState *self) {
    self->vtable = vtbl_MenuTabState;
    if (self->hasToggle) {
        self->owner->unkC = g_MenuTabState_Construct_0;
    }
    g_MenuTabState_Construct_0 = 0;
    self->toggleCells.Destroy();
    self->tabCells.Destroy();
    MenuState_DtorBody(self);
}

/*
 * Inline constructor of a button member built with UiButtonSprite_ConstructAt (position x, y) and touch
 * rectangle (tx, ty, tw, th): base parts through a pointer to the member, the vptr stores through
 * the owner (cf. UI_BUTTON_CONSTRUCT in UiScreen.h); final vtables vt0 / vt30.
 */
#define MENU_BUTTON_CONSTRUCT(ptr, member, px, py, tx, ty, tw, th, vt0, vt30) \
    do { \
        UiButton *ptr = &(member); \
        UiButtonSprite_ConstructAt(ptr, 0, 0, 0, px, py); \
        ptr->touch.vtable = (_ZTV11UiTouchBase + 0x8); \
        ptr->touch.x = tx; \
        ptr->touch.y = ty; \
        ptr->touch.w = tw; \
        ptr->touch.h = th; \
        ptr->touch.state = 0; \
        *(void **)&(member) = (_ZTV12UiButtonBase + 0x8); \
        ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24); \
        *(void **)&(member) = (vt0); \
        ptr->touch.vtable = (vt30); \
    } while (0)

/*
 * The same with every store through the member pointer and a pointer to the touch part (as the
 * original does for some members: the vptr stores use the member's register).
 */
#define MENU_BUTTON_CONSTRUCT_P(ptr, member, px, py, tx, ty, tw, th, vt0, vt30) \
    do { \
        UiButton *ptr = &(member); \
        UiButtonSprite_ConstructAt(ptr, 0, 0, 0, px, py); \
        UiTouchArea *ptr##_t = &ptr->touch; \
        ptr##_t->vtable = (_ZTV11UiTouchBase + 0x8); \
        ptr##_t->x = tx; \
        ptr##_t->y = ty; \
        ptr##_t->w = tw; \
        ptr##_t->h = th; \
        ptr##_t->state = 0; \
        *(void **)ptr = (_ZTV12UiButtonBase + 0x8); \
        ptr##_t->vtable = (_ZTV12UiButtonBase + 0x24); \
        *(void **)ptr = (vt0); \
        ptr##_t->vtable = (vt30); \
    } while (0)

#endif
