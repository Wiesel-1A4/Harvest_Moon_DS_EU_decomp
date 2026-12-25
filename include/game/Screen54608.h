#ifndef GAME_SCREEN54608_H
#define GAME_SCREEN54608_H

#include "types.h"
#include "game/TalkState.h"
#include "game/UiScreen.h"
#include "game/CardGame.h"

/*
 * States 0x68..0x6A (ctor CardTable_Construct(self, owner, parent state, variant 0..2), vtable
 * vtbl_CardTable = {D1 CardTable_Dtor, D0 CardTable_DeletingDtor, Update CardTable_Update, Draw
 * CardTable_Draw, CardTable_DrawMain, CardTable_Load, CardTable_PostVBlank, State defaults, OnMessage
 * FieldStateBase_OnMessage}) over the screen base with ctor CardScreenBase_Construct / dtor body CardScreenBase_DtorBody
 * (src/card_game_0205a558.cpp, layout of MenuState). Only the fields used here are named.
 * The matching game deals 14 cards (6 pairs + 2 single cards, cards[]); the computer opponent
 * remembers the last five turned slots (history[], marked by the arr3190 sprites) with a chance
 * per level from s_CardMatch_UpdateCard_0 (src/card_game_020594ac.cpp).
 */
struct CardTable {
    void *vtable;                 /* 0x0000 */
    int id;                       /* 0x0004: State::id */
    StateMachine *owner;          /* 0x0008: State::owner */
    u8 base[0x23B4 - 0xC];        /* 0x000C: screen base (CardScreenBase_Construct) */
    int nextState;                /* 0x23B4: the parent state (ctor argument) */
    u8 closing;                   /* 0x23B8 */
    u8 pad23B9[3];
    TextWindow window;            /* 0x23BC: ctor TextWindow_Construct (game/TextPrinter.h) */
    TextRenderer text;            /* 0x2994: ctor TextRenderer_Construct */
    PickCardGame pick;            /* 0x29C4: ctor PickCardGame_Construct, dtor PickCardGame_Dtor */
    HighLowGame highLow;          /* 0x2B78: ctor HighLowGame_Construct, dtor HighLowGame_Dtor */
    ConsObj cells2CEC;        /* 0x2CEC */
    ButtonSpriteView obj2CF8;          /* 0x2CF8 */
    ConsObj arr2D28[0xE];     /* 0x2D28: card graphics per slot (dtor ConsObj_Dtor) */
    ButtonSpriteView arr2DD0[0xE];     /* 0x2DD0: card sprites (dtor _ZN14UiButtonSpriteD1Ev) */
    ConsObj cells3070;        /* 0x3070 */
    ButtonSpriteView cursor;           /* 0x307C: cursor on the touched card */
    ConsObj cells30AC;        /* 0x30AC */
    ButtonSpriteRaw arr30B8[2];       /* 0x30B8 */
    ConsObj cells3118;        /* 0x3118 */
    ButtonSpriteRaw arr3124[2];       /* 0x3124 */
    ConsObj cells3184;        /* 0x3184 */
    ButtonSpriteView arr3190[5];       /* 0x3190: marks of the remembered slots (history[]) */
    ConsObj cells3280;        /* 0x3280 */
    ButtonSpriteRaw arr328C[5];       /* 0x328C */
    u8 obj337C[0x1C];             /* 0x337C: drawable (UiDrawable, ctor UiIconSprite_Construct) */
    int showMarks;                /* 0x3398 */
    int medals;                   /* 0x339C: clamped to 1000000000, saved with SetMedals */
    int winnings;                 /* 0x33A0: medals of the current round (x2 / x6 on a win) */
    s8 state[0xE];                /* 0x33A4: per card: 0 face down, 1 face up, > 10 gone */
    s8 cards[0xE];                /* 0x33B2: card per position (0..51: rank = card % 13) */
    s8 unk33C0;                   /* 0x33C0 */
    s8 touched;                   /* 0x33C1: card touched last (CardMatch_HitTest) */
    s8 unk33C2;                   /* 0x33C2 */
    s8 numOpen;                   /* 0x33C3: cards turned this round (0..2) */
    s8 open[2];                   /* 0x33C4: the turned cards */
    s8 unk33C6;                   /* 0x33C6 */
    s8 checking;                  /* 0x33C7: two cards turned */
    s8 matched;                   /* 0x33C8: the two cards have the same rank */
    s8 unk33C9;                   /* 0x33C9 */
    s8 unk33CA;                   /* 0x33CA */
    u8 pad33CB;
    u16 winningsChr;              /* 0x33CC: first character of the winnings text */
    u16 medalsChr;                /* 0x33CE: first character of the medals text */
    s8 betState;                   /* 0x33D0: 1 = bet menu shown, 2 = bet placed */
    s8 rnd[5];                    /* 0x33D1: per sprite of arr328C: frames until it animates again */
    s8 level;                     /* 0x33D6: opponent level (s_CardMatch_UpdateCard_0) */
    s8 unk33D7;                   /* 0x33D7 */
    s8 history[5];                /* 0x33D8: last turned slots (-1 = forgotten) */
    s8 opponentScript[0xA];              /* 0x33DD: opponent script (card slots, 0x78 turn, 0x79 compare, 0x7A done) */
    s8 opponentScriptPos;                   /* 0x33E7: position in opponentScript (-1 = none) */
    s8 delay;                   /* 0x33E8: delay */
    s8 game;                      /* 0x33E9: 1 or 2 (which sub-game is running, 0 = none) */
    s8 step;                      /* 0x33EA: 0..4 */
    s8 unk33EB;                   /* 0x33EB */
    s8 unk33EC;                   /* 0x33EC */
    s8 unk33ED;                   /* 0x33ED */
    s8 unk33EE;                   /* 0x33EE */

    UiDrawable *Obj337C() { return (UiDrawable *)obj337C; }
};

#define S54608_ASSERT_OFFSET(field, off) \
    typedef char __check_Screen54608_##field[((unsigned long)&((CardTable *)0)->field == (off)) ? 1 : -1]
S54608_ASSERT_OFFSET(window, 0x23BC);
S54608_ASSERT_OFFSET(text, 0x2994);
S54608_ASSERT_OFFSET(pick, 0x29C4);
S54608_ASSERT_OFFSET(cells2CEC, 0x2CEC);
S54608_ASSERT_OFFSET(arr2DD0, 0x2DD0);
S54608_ASSERT_OFFSET(cells3070, 0x3070);
S54608_ASSERT_OFFSET(arr30B8, 0x30B8);
S54608_ASSERT_OFFSET(cells3280, 0x3280);
S54608_ASSERT_OFFSET(obj337C, 0x337C);
S54608_ASSERT_OFFSET(touched, 0x33C1);
S54608_ASSERT_OFFSET(matched, 0x33C8);
S54608_ASSERT_OFFSET(rnd, 0x33D1);
S54608_ASSERT_OFFSET(showMarks, 0x3398);
S54608_ASSERT_OFFSET(history, 0x33D8);
S54608_ASSERT_OFFSET(medals, 0x339C);
S54608_ASSERT_OFFSET(winningsChr, 0x33CC);
S54608_ASSERT_OFFSET(game, 0x33E9);
S54608_ASSERT_OFFSET(unk33EC, 0x33EC);

#endif
