#ifndef GAME_MOVER_H
#define GAME_MOVER_H

#include "types.h"

/* Linear movement towards a target (stepped by Mover_Step, which returns TRUE when done). */
struct Mover {
    int unk0;      /* 0x00 */
    s32 targetX;   /* 0x04 */
    s32 targetY;   /* 0x08 */
    s32 x;         /* 0x0C */
    s32 y;         /* 0x10 */
    s32 speed;     /* 0x14 */

    void Set(s32 tx, s32 ty, s32 cx, s32 cy, s32 sp) {
        targetX = tx;
        targetY = ty;
        x = cx;
        y = cy;
        speed = sp;
    }
};

extern "C" BOOL Mover_Step(Mover *mover);

#endif
