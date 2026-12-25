#ifndef GAME_LISTMENU7D_H
#define GAME_LISTMENU7D_H

#include "types.h"
#include "game/StateMachine.h"
#include "game/ListMenu.h"

/*
 * State 0x7D (ctor UtensilMenu_Construct, vtable data_0217fafc = {D1 UtensilMenu_Dtor, D0 UtensilMenu_DeletingDtor,
 * Update UtensilMenu_Update, Draw UtensilMenu_Draw, State default, ListMenuBase_Load, ListMenuBase_PostVBlank, State
 * defaults, MenuState_OnMessage, InitWindow ListMenuBase_InitWindow, InitCommands UtensilMenu_InitCommands, DrawTitle
 * ListMenuBase_DrawTitle, Refresh UtensilMenu_Refresh, ListMenuBase_Vfunc3C}): a list of up to six cooking entries
 * (data_0214cda0) over the list menu base (ListMenuBase in game/ListMenu.h). Touching a row
 * stores its entry index in g_CookUtensil and leaves for state 0x7E.
 */
struct UtensilMenu : ListMenuBase {
    int phase;                 /* 0x3830 */
    int step;                  /* 0x3834 */
    int unk3838;               /* 0x3838 */
    int timer;                 /* 0x383C */
    u8 busy;                   /* 0x3840 */
    u8 pad3841[7];
    int numRows;               /* 0x3848 */
    int rowEntry[6];           /* 0x384C: entry index of each row */
};

#define LM7D_ASSERT_OFFSET(field, off) \
    typedef char __check_ListMenu7D_##field[((unsigned long)&((UtensilMenu *)0)->field == (off)) ? 1 : -1]
LM7D_ASSERT_OFFSET(phase, 0x3830);
LM7D_ASSERT_OFFSET(busy, 0x3840);
LM7D_ASSERT_OFFSET(rowEntry, 0x384C);

/* Entry of the list (data_0214cda0, 6 entries of 0x1C bytes). */
struct UtensilEntry {
    int flag;              /* 0x00: Building_GetOwnedBit index of the utensil that enables the entry; 0x18 = always */
    int icon;              /* 0x04: utensil item id, shown as an icon (ListMenuBase_AddGraphicIcon) */
    const char *text[5];   /* 0x08: by language - 1 */
};

#endif
