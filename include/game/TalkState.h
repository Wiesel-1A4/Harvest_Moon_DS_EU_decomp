#ifndef GAME_TALKSTATE_H
#define GAME_TALKSTATE_H

#include "game/StateMachine.h"
#include "game/Containers.h"
#include "game/File.h"
#include "game/cons_msg.h"
#include "game/ConsObj.h"
#include "game/TextPrinter.h"
#include "game/U16Buf.h"
#include "game/WindowModeMsg.h"

/*
 * Shared small objects of the batch-D states.
 */

/* Rectangle size base (vtable vtbl_SizeBase, ctor SizeBase_Construct(self, width, height)). */
struct SizeBase {
    void *vtable;  /* 0x0 */
    int width;     /* 0x4 */
    int height;    /* 0x8 */
};

/* u16 buffers: game/U16Buf.h (U16Buf<32>: vtable _ZTVN2vt8U16Buf32E, D1 _ZN2vt8U16Buf32D1Ev,
   D0 _ZN2vt8U16Buf32D0Ev; HeapU16Buf: D1 _ZN2vt10HeapU16BufD1Ev, D0 _ZN2vt10HeapU16BufD0Ev). */
typedef U16Buf<32> ArrU16Buffer;    // deprecated alias, see game/U16Buf.h
typedef HeapU16Buf HeapU16Buffer;   // deprecated alias, see game/U16Buf.h

/* Static data of the talk window code (the original TU's data section starts at s_TalkStatics). */
struct TalkStatics {
    u8 unk0[0x18];
    const char *path;  /* 0x018: talk-window background file */
    u16 clearTile;     /* 0x01C: screen entry used to clear BG0 */
    u8 unk1E[0x1D6];
    int originX;       /* 0x1F4: (0, 0) */
    int originY;       /* 0x1F8 */
};

/* Rectangle {x, y, w, h} (vtable vtbl_RectObj). */
struct RectObj {
    void *vtable;  /* 0x00 */
    int x;         /* 0x04 */
    int y;         /* 0x08 */
    u32 w;         /* 0x0C */
    u32 h;         /* 0x10 */
};

/*
 * Rectangle of a u16 buffer with an iteration index: built by the copy constructor
 * BufRect_Copy (vtable vtbl_BufRect, index 0), then given the buffer; destination vtable
 * vtbl_BufRectDst, source vtable vtbl_BufRectSrc. BufRect_Blit copies src into dst.
 */
struct BufRect {
    void *vtable;  /* 0x00 */
    int x;         /* 0x04 */
    int y;         /* 0x08 */
    u32 w;         /* 0x0C */
    u32 h;         /* 0x10 */
    u32 index;     /* 0x14 */
    SizeBase *buf; /* 0x18 */
};

/* Two ints copied by value out of a message. */
struct IntPair {
    int a;
    int b;
};

/* TextStyle, TextWindow, TextRenderer: game/TextPrinter.h */

/* The StateMsg object (StateMachine.h) as seen by the talk window: two int arguments at +8. */
struct StateMsg2 {
    int unk0;     /* 0x0 */
    int type;     /* 0x4 */
    IntPair arg;  /* 0x8 */
};

/* 0x30-byte drawable (UiDrawable family in UiScreen.h; ctor UiButtonSprite_ConstructAt2(self, id, ?, ?, x, y)); +4 is the
   sprite part used by UiPos_SetShown (show/hide) and SpriteMgr_Add. */
struct ButtonSpriteRaw {
    void *vtable;     /* 0x00 */
    u8 sprite[0x2C];  /* 0x04 */
};

class ButtonSpriteRawV {
public:
    virtual ~ButtonSpriteRawV();
    virtual void vfunc08();
};

/*
 * 12-byte cell-data holder ConsObj (game/ConsObj.h), filled by the portrait loader
 * ConsObj_LoadFace(self, face, expression, tile slot, palette slot, main screen).
 */

/* The state base destructor closes the window with BottomWindow_ChangeMode(window, 0, WindowNoneMsg())
   (game/WindowModeMsg.h). */

/*
 * State 0x2B: the talk (dialogue) window opened by the script native talk_open
 * (constructor TalkState_Construct, vtable vtbl_TalkState = {D1 TalkState_Dtor, D0 TalkState_DeletingDtor,
 * TalkState_Update, TalkState_DrawSub, TalkState_DrawMain, TalkState_Load, TalkState_PostVBlank, State defaults,
 * OnMessage TalkState_OnMessage}). Derived from the field-state base (vtable vtbl_FieldStateBase,
 * object at +0xC built by BottomWindow_Construct). Only used fields are named.
 */
struct TalkState {
    void *vtable;            /* 0x0000 */
    int id;                  /* 0x0004 */
    StateMachine *owner;     /* 0x0008 */
    u8 unkC[0xC];            /* 0x000C: object (ctor BottomWindow_Construct, vtable vtbl_BottomWindow) */
    u8 unk18[0xC];           /* 0x0018: its member (dtor body SizeBase_Dtor) */
    u8 unk24[0x1D80];        /* 0x0024: its member (dtor body IArrayU16_DtorBody) */
    int portraitL;           /* 0x1DA4: character ids (0xC4 = none) */
    int portraitR;           /* 0x1DA8 */
    int nameL;               /* 0x1DAC */
    int nameR;               /* 0x1DB0 */
    int exprL;               /* 0x1DB4: expressions (-1 = none) */
    int exprR;               /* 0x1DB8 */
    int background;          /* 0x1DBC: background picture shown (TalkState_SetBackground; -1 none) */
    u8 activeL;              /* 0x1DC0: left side is speaking */
    u8 activeR;              /* 0x1DC1 */
    u8 pad1DC2[2];
    ButtonSpriteRaw buttons[6];  /* 0x1DC4 */
    ConsObj faceL;     /* 0x1EE4 */
    ConsObj faceR;     /* 0x1EF0 */
    u8 mainScreen;           /* 0x1EFC: 1 = on the main (top) screen, 0 = sub screen */
};

#define TS_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
TS_ASSERT_OFFSET(TalkState, portraitL, 0x1DA4);
TS_ASSERT_OFFSET(TalkState, activeL, 0x1DC0);
TS_ASSERT_OFFSET(TalkState, buttons, 0x1DC4);
TS_ASSERT_OFFSET(TalkState, faceL, 0x1EE4);
TS_ASSERT_OFFSET(TalkState, mainScreen, 0x1EFC);

#endif
