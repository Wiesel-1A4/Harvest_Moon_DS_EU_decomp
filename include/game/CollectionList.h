#ifndef GAME_UNK020330D4_H
#define GAME_UNK020330D4_H

#include "types.h"
#include "game/MenuState.h"
#include "game/UiScreen.h"
#include "game/TextPrinter.h"
#include "game/ListMenu.h"
#include "game/PictureIcon.h"

/*
 * Collection list screens (src/unk/unk_020330d4.cpp, src/flag_list_02033fb0.cpp) over the list
 * menu base (ListMenuBase, game/ListMenu.h); the flag list of src/flag_list_02033fb0.cpp is
 * FlagListMenu (game/ListMenu.h). Only the fields used there are named.
 */

#define U330_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

/* One card of Screen02032e24 (0x908 bytes, ctor CardElem_Construct, dtor CardElem_Dtor). */
struct CardElem {
    int id;                 /* 0x000: entry id (category base + index) */
    u8 enabled;             /* 0x004 */
    u8 unk5[3];             /* 0x005 */
    ButtonSpriteView frame;      /* 0x008 */
    ButtonSpriteView icon;       /* 0x038 */
    ButtonSpriteView digits[3];  /* 0x068: number (index + 1) */
    PictureIcon gfx;        /* 0x0F8 */
};

/*
 * Card list screen (ctor CardListMenu_Construct(self, owner, id, category), vtable data_0217b62c =
 * {D1 CardListMenu_Dtor, D0 CardListMenu_DeletingDtor, Update CardListMenu_Update, Draw CardListMenu_Draw, ...,
 * ListMenuBase_InitWindow, CardListMenu_InitCommands, CardListMenu_DrawTitle, CardListMenu_Refresh, ListMenuBase_Vfunc3C}): pages of 6 cards
 * of one category, page buttons, touch a card to show its name.
 */
struct Screen02032e24 : ListMenuBase {
    UiButtonY prevButton;   /* 0x3830 */
    UiButtonY nextButton;   /* 0x3874 */
    u8 sePlayed;            /* 0x38B8 */
    u8 unk38B9[3];          /* 0x38B9 */
    StateMachine *sm;       /* 0x38BC */
    int category;           /* 0x38C0 */
    int page;               /* 0x38C4 */
    int lastPage;           /* 0x38C8 */
    ConsObj digitRes;   /* 0x38CC */
    ConsObj frameRes;   /* 0x38D8 */
    CardElem elems[6];      /* 0x38E4 */
    ButtonSpriteView cursor;     /* 0x6F14 */
    int selCol;             /* 0x6F44: -1 = none */
    int selRow;             /* 0x6F48 */
    u8 showing;             /* 0x6F4C: name message shown */
};

U330_ASSERT_OFFSET(Screen02032e24, prevButton, 0x3830);
U330_ASSERT_OFFSET(Screen02032e24, elems, 0x38E4);
U330_ASSERT_OFFSET(Screen02032e24, cursor, 0x6F14);
U330_ASSERT_OFFSET(Screen02032e24, showing, 0x6F4C);

#endif
