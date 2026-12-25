#ifndef GAME_WINDOWMODEMSG_H
#define GAME_WINDOWMODEMSG_H

#include "types.h"
#include "game/StateMachine.h"

/*
 * Messages that switch the mode of the bottom-screen window (BottomWindow, game/BottomWindow.h):
 * built on the stack and passed to BottomWindow_ChangeMode / BottomWindow_CreateMode.
 */

struct BottomWindow;

extern "C" char vtbl_WindowModeMsg[];  /* WindowModeMsg vtable {D1 WindowModeMsg_Dtor, D0 WindowModeMsg_DeletingDtor} */

/*
 * Message passed to BottomWindow_ChangeMode / BottomWindow_CreateMode (0x2C bytes on the stack, vtable vtbl_WindowModeMsg):
 * the mode to build, a kind, and mode-specific data at +0xC (mode 2: text, modes 3/4: blocks of
 * 0x20 / 0x1C bytes).
 */
struct WindowModeMsg {
    void *vtable;  /* 0x00: vtbl_WindowModeMsg */
    int mode;      /* 0x04: requested mode (-1 = none) */
    int kind;      /* 0x08: 0 text, 1 mode 3, 2 mode 4, 3 none */

    WindowModeMsg(int m, int k) : vtable(vtbl_WindowModeMsg), mode(m), kind(k) {}
};

struct U32x6 {
    u32 w[6];
};

struct U32x4 {
    u32 w[4];
};

/* Mode 3 parameters (0x20 bytes, passed by value). */
struct WindowMode3Data {
    u32 unk0;
    U32x6 unk4;
    u32 unk1C;
};

/* Mode 4 parameters (0x1C bytes, passed by value). */
struct WindowMode4Data {
    u32 unk0;
    u32 unk4;
    U32x4 unk8;
    u32 unk18;
};

struct WindowTextMsg : WindowModeMsg {
    StateMsgArg text;  /* 0x0C */
    u8 pad14[0x18];

    WindowTextMsg(const StateMsgArg &t) : WindowModeMsg(2, 0), text(t) {}
};

struct WindowMode3Msg : WindowModeMsg {
    u32 unk0;     /* 0x0C: WindowMode3Data */
    U32x6 unk4;   /* 0x10 */
    u32 unk1C;    /* 0x28 */

    WindowMode3Msg(const WindowMode3Data &d)
        : WindowModeMsg(3, 1), unk0(d.unk0), unk4(d.unk4), unk1C(d.unk1C) {}
};

struct WindowMode4Msg : WindowModeMsg {
    u32 unk0;     /* 0x0C: WindowMode4Data */
    u32 unk4;     /* 0x10 */
    U32x4 unk8;   /* 0x14 */
    u32 unk18;    /* 0x24 */
    u8 pad28[4];

    WindowMode4Msg(const WindowMode4Data &d)
        : WindowModeMsg(4, 2), unk0(d.unk0), unk4(d.unk4), unk8(d.unk8), unk18(d.unk18) {}
};

/*
 * No mode (mode -1, kind 3): closes the window when passed with mode 0, e.g. by the inlined
 * destructor of the field-state base (FieldStateBase_Destroy in game/BottomWindow.h).
 */
struct WindowNoneMsg : WindowModeMsg {
    u8 data[0x20];  /* 0x0C */

    WindowNoneMsg() : WindowModeMsg(-1, 3) {}
};

/* Storage for any of the messages above. */
struct WindowAnyMsg : WindowModeMsg {
    u8 data[0x20];  /* 0x0C */
};


extern "C" {
/* Destroys the window's current mode and builds mode `mode` from `msg`. */
void BottomWindow_ChangeMode(BottomWindow *self, int mode, const WindowModeMsg &msg);
}

#endif
