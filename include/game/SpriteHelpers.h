#ifndef GAME_SPRITEHELPERS_H
#define GAME_SPRITEHELPERS_H

#include "types.h"
#include "game/UiScreen.h"
#include "game/ListMenu.h"
#include "game/TalkScreenState.h"
#include "game/ListCursor.h"
#include "game/TalkArg.h"

/*
 * Harvest Sprite helper screens (0x02060F7C..0x0206928C): talk windows with their own screen
 * (TalkScreenState) and a TextWindow/TextRenderer pair. Names follow the strings in their data:
 *  - SpriteTeamScreen: the helper teams (ctor HSprite_TeamScreenInit(self, owner, prevState), state 0x4F,
 *    vtable s_HSprite_TeamScreenInit_1 = {D1 HSprite_TeamScreenDestroy, D0 HSprite_TeamScreenDelete, Update HSprite_TeamScreenUpdate, Draw
 *    TalkScreenMain_Draw, HSprite_TeamScreenDrawMain, HSprite_TeamScreenLoad, HSprite_TeamScreenPostVBlank, State defaults, OnMessage
 *    TalkState_OnMessage});
 *  - SpriteRulesScreen: "Helpers' Rules" (ctor HSprite_RulesScreenInit, vtable s_HSprite_RulesScreenInit_0 = {D1
 *    HSprite_RulesScreenDestroy, D0 HSprite_RulesScreenDelete, Update HSprite_RulesScreenUpdate, TalkScreenMain_Draw, HSprite_RulesScreenDrawMain,
 *    HSprite_RulesScreenLoad, HSprite_RulesScreenPostVBlank, ...});
 *  - SpriteDaysScreen: hiring for 1 / 3 / 7 days (ctor HSprite_DaysScreenInit, vtable s_HSprite_DaysScreenInit_1 = {D1
 *    HSprite_DaysScreenDestroy, D0 HSprite_DaysScreenDelete, Update HSprite_DaysScreenUpdate, TalkScreenMain_Draw, SpriteDaysScreen_DrawMain,
 *    SpriteDaysScreen_VBlank, SpriteDaysScreen_PostVBlank, ...});
 *  - SpriteMapScreen: picks the map the sprites work on (/console/wholemap.bin; sub-engine
 *    TalkScreenState, ctor SpriteMapScreen_Init, vtable vtbl_SpriteMapScreen = {D1 SpriteMapScreen_Dtor, D0
 *    SpriteMapScreen_Delete, Update SpriteMapScreen_Update, SpriteMapScreen_Draw, SpriteMapScreen_DrawMain, SpriteMapScreen_Load,
 *    SpriteMapScreen_ChangeState, ...}).
 * When `done` is set, the screens change to `nextState` with StateArg {3, value}.
 */

struct SpriteTeamScreen : TalkScreenState {
    int prevState;                /* 0x2510 */
    u8 unk2514;                   /* 0x2514 */
    u8 enabled[7];                /* 0x2515: per team */
    s16 value;                    /* 0x251C: passed to nextState */
    s16 unk251E;                  /* 0x251E */
    int nextState;                /* 0x2520 */
    ConsObj res2524;          /* 0x2524 */
    UiButton button2530;          /* 0x2530 */
    u8 done;                      /* 0x2570 */
    u8 unk2571[3];                /* 0x2571 */
    UiButton button2574;          /* 0x2574 */
    ListCursor cursor;            /* 0x25B4 */
    IconSpriteView icon25D0;         /* 0x25D0 */
    TextWindow window;            /* 0x25EC */
    TextRenderer text;            /* 0x2BC4 */
};

struct SpriteRulesScreen : TalkScreenState {
    ConsObj res2510;          /* 0x2510 */
    UiButton button251C;          /* 0x251C */
    u8 done;                      /* 0x255C */
    u8 unk255D[3];                /* 0x255D */
    UiButton button2560;          /* 0x2560 */
    ListCursor cursor;            /* 0x25A0 */
    TextWindow window;            /* 0x25BC */
    TextRenderer text;            /* 0x2B94 */
};

struct SpriteDaysScreen : TalkScreenState {
    int prevState;                /* 0x2510: ctor argument (as SpriteTeamScreen) */
    s16 value;                    /* 0x2514: passed to nextState */
    s16 unk2516;                  /* 0x2516 */
    int nextState;                /* 0x2518 */
    int days;                     /* 0x251C: 1, 3 or 7 (chosen option) */
    ConsObj res2520;          /* 0x2520 */
    UiButton button252C;          /* 0x252C */
    u8 done;                      /* 0x256C */
    u8 unk256D[3];                /* 0x256D */
    UiButton button2570;          /* 0x2570 */
    ListCursor cursor;            /* 0x25B0 */
    u8 unk25CC[0x1C];             /* 0x25CC */
    TextWindow window;            /* 0x25E8 */
    TextRenderer text;            /* 0x2BC0 */
};

struct SpriteMapScreen : TalkScreenState {
    u8 unk2510[4];                /* 0x2510 */
    U16Buf<768> screen2514;       /* 0x2514 */
    U16Buf<768> screen2B24;       /* 0x2B24 */
    u8 unk3134[0xC];              /* 0x3134 */
    s16 value;                    /* 0x3140: passed to nextState */
    s16 unk3142;                  /* 0x3142 */
    int nextState;                /* 0x3144 */
    ConsObj res3148;          /* 0x3148 */
    UiButton button3154;          /* 0x3154 */
    u8 done;                      /* 0x3194 */
    u8 unk3195[0x31F4 - 0x3195];  /* 0x3195 */
    ConsObj res31F4;          /* 0x31F4 */
    ButtonSpriteView spr3200;          /* 0x3200 */
    ButtonSpriteView marks[10];        /* 0x3230: pos.flagsE bit 0 = selected */
    ButtonSpriteView spr3410;          /* 0x3410 */
    u16 unk3440;                  /* 0x3440: cursor (map 1..10, 9 = confirm) */
    u16 unk3442;                  /* 0x3442 */
    u16 unk3444;                  /* 0x3444 */
    u16 lastMoveKeys;                  /* 0x3446: keys of the last move */
    TextWindow window;            /* 0x3448 */
    TextRenderer text;            /* 0x3A20 */
};

#define SH_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
SH_ASSERT_OFFSET(SpriteTeamScreen, res2524, 0x2524);
SH_ASSERT_OFFSET(SpriteTeamScreen, done, 0x2570);
SH_ASSERT_OFFSET(SpriteTeamScreen, icon25D0, 0x25D0);
SH_ASSERT_OFFSET(SpriteTeamScreen, window, 0x25EC);
SH_ASSERT_OFFSET(SpriteTeamScreen, text, 0x2BC4);
SH_ASSERT_OFFSET(SpriteRulesScreen, button2560, 0x2560);
SH_ASSERT_OFFSET(SpriteRulesScreen, window, 0x25BC);
SH_ASSERT_OFFSET(SpriteRulesScreen, text, 0x2B94);
SH_ASSERT_OFFSET(SpriteDaysScreen, res2520, 0x2520);
SH_ASSERT_OFFSET(SpriteDaysScreen, done, 0x256C);
SH_ASSERT_OFFSET(SpriteDaysScreen, window, 0x25E8);
SH_ASSERT_OFFSET(SpriteDaysScreen, text, 0x2BC0);
SH_ASSERT_OFFSET(SpriteMapScreen, screen2B24, 0x2B24);
SH_ASSERT_OFFSET(SpriteMapScreen, value, 0x3140);
SH_ASSERT_OFFSET(SpriteMapScreen, done, 0x3194);
SH_ASSERT_OFFSET(SpriteMapScreen, marks, 0x3230);
SH_ASSERT_OFFSET(SpriteMapScreen, window, 0x3448);
SH_ASSERT_OFFSET(SpriteMapScreen, text, 0x3A20);

extern "C" {
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
}

/* Inline destructors of the text layer and the window (members in reverse order). */
#define SPRITE_TEXT_DESTROY(self)                      do {                                                   HeapArrayU8_Destroy(&(self)->text.buf);            HeapArrayU16_Dtor2(&(self)->window.frame.arr);              SizeBase_Dtor(&(self)->window.frame);              HeapArrayU16_Dtor2(&(self)->window.screen.arr);                SizeBase_Dtor(&(self)->window.screen);            } while (0)

#endif
