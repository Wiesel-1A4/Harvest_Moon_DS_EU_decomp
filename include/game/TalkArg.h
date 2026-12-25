#ifndef GAME_TALKARG_H
#define GAME_TALKARG_H

#include "types.h"

/*
 * StateArg passed by the screens over TalkScreenState to its constructor (TalkScreenMain_Construct /
 * TalkScreenSub_Construct -> TalkState ctor TalkState_ConstructBase): same layout as StateArg (StateMachine.h).
 */
/* Talk-window part of the StateArg passed to the TalkState constructor (16 bytes; built as a
   temporary zeroed word-wise, then copied member-wise). */
/*
 * Same order as the arguments of the script native 0x3E talk_open(charL, charR, nameL, nameR,
 * exprL, exprR, background) (src/script_native_game.cpp) and the TsArgSub view read by
 * TalkState_Construct (src/background_0200c190.cpp). A character is an entity id (portrait via
 * Talk_GetFaceIndex, -1 / unknown = no portrait); a name is an entity id for Entity_GetName (-1 = no
 * name plate); an expression is the face.bin expression 0..5 (-1 = 0); background is the
 * /console/background.bin picture (0x3A / 0x3B = plain colour, see TalkState_SetBackground).
 */
struct TalkArgSub {
    s16 charL;      /* 0x0: left portrait (entity id) */
    s16 charR;      /* 0x2: right portrait */
    s16 nameL;      /* 0x4: left name plate (entity id) */
    s16 nameR;      /* 0x6: right name plate */
    u8 exprL;       /* 0x8: left expression */
    u8 exprR;       /* 0x9: right expression */
    u8 background;  /* 0xA: talk-window background picture */
    s8 unkB;        /* 0xB: not read by TalkState */
    int unkC;       /* 0xC: not read by TalkState */

    TalkArgSub() {}
    TalkArgSub(int cl, int cr, int nl, int nr, int el, int er, int bg) {
        u32 *p = (u32 *)this;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        charL = cl;
        charR = cr;
        nameL = nl;
        nameR = nr;
        exprL = el;
        exprR = er;
        background = bg;
    }
};

struct TalkArg {
    int unk0;         /* 0x0 */
    TalkArgSub sub;   /* 0x4 */
};

typedef char __check_TalkArg_size[(sizeof(TalkArg) == 0x14) ? 1 : -1];

#endif
