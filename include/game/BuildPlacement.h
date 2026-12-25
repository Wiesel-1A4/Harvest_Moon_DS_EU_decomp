#ifndef GAME_UNK02009F88_H
#define GAME_UNK02009F88_H

#include "game/TalkState.h"

/*
 * State 0x67 (constructor BuildPlacement_Construct, vtable vtbl_BuildPlacement = {D1 BuildPlacement_Dtor,
 * D0 BuildPlacement_DeletingDtor, BuildPlacement_Update, BuildPlacement_Draw, State default, BuildPlacement_Load, BuildPlacement_PostVBlank,
 * State defaults, FieldStateBase_OnMessage}): a scrollable view of a map object (+0x1EB4, update
 * Map_Update, draw Map_CenterOn(map, x, y)) with four scroll arrows. Derived from the
 * field-state base. Only used fields are named.
 */
struct BuildPlacement {
    void *vtable;            /* 0x0000 */
    int id;                  /* 0x0004 */
    StateMachine *owner;     /* 0x0008 */
    u8 unkC[0xC];            /* 0x000C: field-state base object (vtable vtbl_BottomWindow) */
    u8 unk18[0xC];           /* 0x0018 */
    u8 unk24[0x1D80];        /* 0x0024 */
    ConsObj cells;       /* 0x1DA4 */
    ButtonSpriteRaw marker;      /* 0x1DB0: sprite at a map position */
    ButtonSpriteRaw arrows[4];   /* 0x1DE0: up, down, right, left */
    int scrollX;             /* 0x1EA0: 24.8 */
    int scrollY;             /* 0x1EA4 */
    int phase;               /* 0x1EA8: update step (BuildPlacement_Update) */
    int markerId;             /* 0x1EAC: 0xFF = no marker */
    u8 unk1EB0[4];           /* 0x1EB0 */
    u8 map[8];               /* 0x1EB4: map object (dtor _ZN3MapD1Ev) */
    int unk1EBC;             /* 0x1EBC: 24.8 */
    int unk1EC0;             /* 0x1EC0 */
    u8 unk1EC4[4];           /* 0x1EC4 */
    u16 width;               /* 0x1EC8: map size in 8-pixel units */
    u16 height;              /* 0x1ECA */
};

#define U67_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
U67_ASSERT_OFFSET(BuildPlacement, cells, 0x1DA4);
U67_ASSERT_OFFSET(BuildPlacement, arrows, 0x1DE0);
U67_ASSERT_OFFSET(BuildPlacement, scrollX, 0x1EA0);
U67_ASSERT_OFFSET(BuildPlacement, map, 0x1EB4);
U67_ASSERT_OFFSET(BuildPlacement, width, 0x1EC8);

#endif
