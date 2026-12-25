#ifndef GAME_HSPRITEGIVE_H
#define GAME_HSPRITEGIVE_H

/* Harvest Sprite "give" screen (src/sprite_give_02020820.cpp, src/sprite_give_020220c0.cpp). */

#include "game/UiScreen.h"
#include "game/TextPrinter.h"
#include "game/GameData.h"

/* The list cursor of game/ListCursor.h (that header's prototypes clash with this file's). */
struct Cursor02020820 {
    u8 x;           /* 0x00 */
    u8 y;           /* 0x01 */
    u8 x0;          /* 0x02 */
    u8 y0;          /* 0x03 */
    s8 index;       /* 0x04 */
    s8 count;       /* 0x05 */
    s8 selected;    /* 0x06: entry chosen with A, -1 = none */
    u8 scroll;      /* 0x07 */
    s8 ones;        /* 0x08: quantity selector units digit */
    s8 onesDrawn;   /* 0x09 */
    s8 tens;        /* 0x0A: tens digit */
    s8 tensDrawn;   /* 0x0B */
    u8 unkC[0x10];  /* 0x0C */
};

/*
 * States 0x54..0x5A (base id 0x53, no case in StateMachine_CreateState; constructor HSprite_GiveScreenInit, vtable s_HSprite_GiveScreenInit_0 = {D1 HSprite_GiveScreenDestroy,
 * D0 HSprite_GiveScreenDelete, HSprite_GiveScreenUpdate, base TalkScreenMain_Draw, HSprite_GiveScreenDrawMain, HSprite_GiveScreenLoad,
 * HSprite_GiveScreenPostVBlank, State defaults}); derived from the screen base with ctor TalkScreenMain_Construct
 * (TalkScreenState: screen at 0x1F00). Only the fields used by the decompiled functions are named.
 */
struct HSpriteGiveScreen {
    void *vtable;               /* 0x0000 */
    int id;                     /* 0x0004 */
    StateMachine *owner;        /* 0x0008 */
    u8 unkC[0x1F00 - 0xC];      /* 0x000C */
    u8 screen[0x610];           /* 0x1F00: U16Buf<768> */
    int unk2510;                /* 0x2510: ctor argument */
    u8 unk2514[0xC];            /* 0x2514 */
    u8 gaugePalette;            /* 0x2520: palette of the list's gauges, set per type */
    u8 unk2521;                 /* 0x2521 */
    u8 unk2522;                 /* 0x2522 */
    s8 count;                   /* 0x2523 */
    s16 sel;                    /* 0x2524: highlighted icon, -1 = none */
    u16 redraw;                 /* 0x2526 */
    int scripts[12];            /* 0x2528: script argument per entry */
    int type;                   /* 0x2558: 0x54..0x5A */
    u8 unk255C[4];              /* 0x255C */
    ConsObj res2560;        /* 0x2560 */
    UiButton button;            /* 0x256C */
    u8 done;                    /* 0x25AC: leave to state 1 */
    u8 pad25AD[3];
    IconSpriteView sprite25B0;     /* 0x25B0: (ctor UiIconSprite_Construct) */
    IconSpriteView icons[16];      /* 0x25CC */
    IconSpriteView icons2[16];     /* 0x278C */
    int iconTile;                /* 0x294C */
    int iconPalette;                /* 0x2950 */
    UiButton button2954;        /* 0x2954: (ctor UiButtonSprite_ConstructAt) */
    union {
        u8 obj2994[0x1C];       /* 0x2994 */
        Cursor02020820 cursor;  /* 0x2994 */
    };
    IconSpriteView sprite29B0;     /* 0x29B0 */
    TextWindow window;          /* 0x29CC: (ctor TextWindow_Construct) */
    TextRenderer renderer;      /* 0x2FA4 */

    UiDrawable *Obj25B0() { return &sprite25B0; }
};

typedef char __check_Unk02020820_window[((unsigned long)&((HSpriteGiveScreen *)0)->window == 0x29CC) ? 1 : -1];
typedef char __check_Unk02020820_button[((unsigned long)&((HSpriteGiveScreen *)0)->button == 0x256C) ? 1 : -1];
typedef char __check_Unk02020820_renderer[((unsigned long)&((HSpriteGiveScreen *)0)->renderer == 0x2FA4) ? 1 : -1];


#endif
