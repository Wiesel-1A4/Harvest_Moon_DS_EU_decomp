#ifndef GAME_CONTESTENTRY_H
#define GAME_CONTESTENTRY_H

#include "types.h"
#include "game/UiScreen.h"
#include "game/ListMenu.h"
#include "game/TalkScreenState.h"
#include "game/ListCursor.h"
#include "game/TalkArg.h"

/*
 * Animal contest entry screen ("Pick a cow to enter."): a talk window with its own screen (the
 * main-engine TalkScreenState, ctor TalkScreenMain_Construct) listing the player's animals of one kind.
 * Constructor ContestEntry_Construct(self, owner, prevState, kind) (state 0x5A + kind), vtable vtbl_ContestEntry = {D1 ContestEntry_Dtor,
 * D0 ContestEntry_DeletingDtor, Update ContestEntry_Update, Draw TalkScreenMain_Draw (base), ContestEntry_DrawMain,
 * ContestEntry_VBlank, ContestEntry_PostVBlank, State defaults, OnMessage TalkState_OnMessage (TalkState)}.
 * `prevState` is the state to return to (0x42 / 0x43: the Poultry Farm / Yodel Ranch shops, which buy
 * the chosen animal; otherwise the contest events).
 */

struct ContestEntryState : TalkScreenState {
    ConsObj res2510;          /* 0x2510 */
    UiButton button251C;          /* 0x251C */
    u8 done;                      /* 0x255C: leave to state `type` */
    u8 unk255D;                   /* 0x255D */
    u8 askEnter;                  /* 0x255E: Yes/No menu "enter this animal?" (animal in `chosen`) */
    u8 askQuit;                   /* 0x255F: Yes/No menu after the list was cancelled */
    u8 fadeOut;                   /* 0x2560: wait for the text, then fade out */
    u8 runScript;                 /* 0x2561: run the closing script of `kind` */
    u8 waitScript;                /* 0x2562: wait for that script */
    u8 buying;                    /* 0x2563: prevState 0x42/0x43 (shop buys the animal): wait for the price script */
    u16 checkMoney;               /* 0x2564: rebuild the list if the money changed */
    int money;                    /* 0x2568: money before the price script */
    int bought;                   /* 0x256C: entity id of the animal offered */
    UiButton button2570;          /* 0x2570: ctor UiButtonSprite_ConstructAt */
    ListCursor cursor;            /* 0x25B0 */
    IconSpriteView icons[5][28];     /* 0x25CC */
    int iconTile;                  /* 0x351C */
    int iconPalette;                  /* 0x3520 */
    s8 entryCount;                   /* 0x3524: number of list entries */
    u8 unk3525[3];                /* 0x3525 */
    int ids[28];                  /* 0x3528: entity ids of the listed animals */
    int chosen;                   /* 0x3598: entity id of the animal to enter */
    int prevState;                /* 0x359C */
    int kind;                     /* 0x35A0: 1..4 (closing scripts 0x4EF / 0x4F5 / 0x4EC / 0x4E4) */
    TextWindow window;            /* 0x35A4 */
    TextRenderer text;            /* 0x3B7C */
};

#define CE_ASSERT_OFFSET(field, off) \
    typedef char __check_ContestEntryState_##field[((unsigned long)&((ContestEntryState *)0)->field == (off)) ? 1 : -1]
CE_ASSERT_OFFSET(res2510, 0x2510);
CE_ASSERT_OFFSET(button2570, 0x2570);
CE_ASSERT_OFFSET(icons, 0x25CC);
CE_ASSERT_OFFSET(askEnter, 0x255E);
CE_ASSERT_OFFSET(checkMoney, 0x2564);
CE_ASSERT_OFFSET(bought, 0x256C);
CE_ASSERT_OFFSET(ids, 0x3528);
CE_ASSERT_OFFSET(chosen, 0x3598);
CE_ASSERT_OFFSET(prevState, 0x359C);
CE_ASSERT_OFFSET(window, 0x35A4);
CE_ASSERT_OFFSET(text, 0x3B7C);

#endif
