#ifndef GAME_MENUSTATE_H
#define GAME_MENUSTATE_H

#include "game/StateMachine.h"
#include "game/U16Buf.h"
#include "game/WindowModeMsg.h"

/*
 * Menu-like state base (src/menu_state_0201839c.cpp): a State over the field-state base (vtable
 * vtbl_FieldStateBase, object at +0xC built by BottomWindow_Construct, like TalkState) with a 32 x 24 BG0
 * screen on the sub engine copied from the screen table s_WindowFrameTemplates.
 * Constructor MenuState_Construct(self, owner, id, screen), vtable vtbl_MenuState = {D1 MenuState_Dtor,
 * D0 MenuState_DeletingDtor, Update MenuState_Update, Draw MenuState_Draw, State default State_DefaultDrawMain,
 * MenuState_Load, MenuState_PostVBlank, State defaults, OnMessage MenuState_OnMessage}; destructor body
 * MenuState_DtorBody. Derived: the list screens (ListState.h), the calendar (CalendarState.h), the
 * pause-menu tab base MenuTabState_Construct (MenuTabState, MenuTab.h), MusicPlayer / TutorialMenu
 * (UiScreen.h), the telephone menu (PhoneMenu.h), the credits, NameEntry_Construct,
 * _ZN11StoreMenu61C1EP12StateMachinei, ...
 */
/* The field-state base destructor closes the window with BottomWindow_ChangeMode(window, 0,
   WindowNoneMsg()) (game/WindowModeMsg.h). */

struct MenuState {
    void *vtable;           /* 0x0000 */
    int id;                 /* 0x0004: State::id */
    StateMachine *owner;    /* 0x0008: State::owner */
    u8 unkC[0xC];           /* 0x000C: field-state base object (ctor BottomWindow_Construct, vtable vtbl_BottomWindow) */
    u8 unk18[0xC];          /* 0x0018: its member (dtor body SizeBase_Dtor) */
    u8 unk24[0x1D80];       /* 0x0024: its member (dtor body IArrayU16_DtorBody) */
    U16Buf<768> screen;     /* 0x1DA4 */
};

#define MS_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
MS_ASSERT_OFFSET(MenuState, screen, 0x1DA4);
typedef char __check_MenuState_size[(sizeof(MenuState) == 0x23B4) ? 1 : -1];

#endif
