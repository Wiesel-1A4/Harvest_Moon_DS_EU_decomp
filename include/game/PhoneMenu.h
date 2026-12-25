#ifndef GAME_PHONEMENU_H
#define GAME_PHONEMENU_H

#include "types.h"
#include "game/MenuTab.h"
#include "game/TalkState.h"
#include "game/ScriptVM.h"

/*
 * State 0x41: the telephone menu ("Make a phone call?" with seven numbers: Poultry Farm, Yodel
 * Ranch, Supermarket, Saibara, Gotz, Temple, TV Shopping), constructor PhoneMenu_Construct, vtable
 * vtbl_PhoneMenu = {D1 PhoneMenu_Dtor, D0 PhoneMenu_DeletingDtor, Update PhoneMenu_Update, Draw PhoneMenu_Draw,
 * State default, PhoneMenu_Load, PhoneMenu_PostVBlank, PhoneMenu_OnNewDay (empty), State defaults, OnMessage
 * MenuState_OnMessage}. Derived from the menu-like state base (MenuState, game/MenuTab.h).
 * Choosing an entry runs its script s_PhoneMenu_PostVBlank_0[entry]; leaving goes to state 1 (B, or the
 * Temple / TV Shopping scripts) or to state 0x42 + entry. Only used fields are named.
 */
struct PhoneMenuState : MenuState {
    UiButton cursor;         /* 0x23B4: cursor sprite (cells s_TalkState_Construct_0) */
    u8 cursorX;              /* 0x23F4: tile column of the cursor (6) */
    u8 cursorY;              /* 0x23F5: tile row of the cursor (6 + 2 * selected) */
    s8 selected;             /* 0x23F6: entry 0..6 */
    u8 pad23F7;
    s8 leaving;              /* 0x23F8: A or B was pressed */
    s8 scriptIdle;           /* 0x23F9: set by Update while no script runs, cleared by A/B */
    s8 waited;               /* 0x23FA: one frame waited before leaving */
    s8 cancelled;            /* 0x23FB: left with B */
    s16 scroll;              /* 0x23FC: text window scroll position (0) */
    u8 pad23FE[2];
    TextWindow window;       /* 0x2400: entry names (ctor TextWindow_Construct) */
    TextRenderer text;       /* 0x29D8 */
    u8 pressed;              /* 0x2A08: A or B was pressed (input is ignored afterwards) */
};

#define PHONE_ASSERT_OFFSET(field, off) \
    typedef char __check_PhoneMenuState_##field[((unsigned long)&((PhoneMenuState *)0)->field == (off)) ? 1 : -1]
PHONE_ASSERT_OFFSET(cursor, 0x23B4);
PHONE_ASSERT_OFFSET(cursorX, 0x23F4);
PHONE_ASSERT_OFFSET(scroll, 0x23FC);
PHONE_ASSERT_OFFSET(window, 0x2400);
PHONE_ASSERT_OFFSET(text, 0x29D8);
PHONE_ASSERT_OFFSET(pressed, 0x2A08);

/* Touch rectangle of an entry in tiles (s_PhoneMenu_Update_0). */
struct PhoneMenuRect {
    u8 x;  /* 0x0 */
    u8 y;  /* 0x1 */
    u8 w;  /* 0x2 */
    u8 h;  /* 0x3 */
};

/* The argument of State::vfunc08 / vfunc18 here: the game scene, with its script runner at +8. */
struct PhoneMenuScene {
    u8 unk0[8];
    ScriptRunner runner;  /* 0x8 */
};

#endif
