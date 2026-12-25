#ifndef GAME_UNK0202258C_H
#define GAME_UNK0202258C_H

#include "types.h"
#include "game/Containers.h"
#include "game/StateMachine.h"
#include "game/UiScreen.h"
#include "game/WindowModeMsg.h"

/*
 * Bottom-screen (BG3) window object embedded in many states (0x1D98 bytes, ctor BottomWindow_Construct,
 * vtable vtbl_BottomWindow = {D1 BottomWindow_Dtor, D0 BottomWindow_DeletingDtor}, dtor body BottomWindow_DestroyMode), e.g.
 * TalkState+0xC, the field-state base (vtable vtbl_FieldStateBase) and StorageMenu+0x23B4.
 * It owns a 32x24 BG screen buffer and a polymorphic "mode" object constructed in place at
 * +0x61C by BottomWindow_CreateMode (mode 0..5); BottomWindow_ChangeMode destroys the current mode and builds
 * another from a WindowModeMsg (game/WindowModeMsg.h). Only the fields used by the decompiled
 * functions are named.
 */

struct BottomWindow;

/*
 * Interface of the window modes (vtable slots after D1/D0). Base mode vtable vtbl_WindowMode =
 * {D1 WindowMode_Dtor, D0 WindowMode_DeletingDtor, WindowMode_DefaultVfunc08 (returns 0), WindowMode_DefaultVfunc0C, WindowMode_DefaultVfunc10,
 * WindowMode_DefaultVfunc14}.
 */
class WindowMode {
public:
    virtual ~WindowMode();
    virtual int vfunc08();   /* slot 2: BottomWindow_Update */
    virtual void vfunc0C();  /* slot 3: BottomWindow_Draw */
    virtual void vfunc10();  /* slot 4: after the screen was flushed (BottomWindow_LoadScreen) */
    virtual void vfunc14();  /* slot 5: BottomWindow_ModeVfunc14 */

    int id;                  /* 0x4: mode number (0..5) */
    BottomWindow *owner;      /* 0x8 */
};

/* Modes 2..4 show a message or menu (they replace each other without the opening mode 1). */
static inline bool IsMessageMode(int mode) {
    return mode == 2 || mode == 3 || mode == 4;
}

/* Mode 1 (vtable vtbl_WindowMode1): opening animation, then switches to `msg` (WindowMode1_SwitchToNext). */
class WindowMode1 : public WindowMode {
public:
    u8 unkC[0x220 - 0xC];
    WindowAnyMsg msg;  /* 0x220 */
};

/* Mode 2 (text message, vtable vtbl_WindowMode2; base vtable vtbl_WindowMode2Base). */
class WindowMode2 : public WindowMode {
public:
    u8 unkC[6];
    u8 unk12;               /* 0x12 */
    u8 pad13;
    u8 tiles[0x1680];       /* 0x14: BG3 character data of the text (loaded at 0x2980) */
    u8 button1694[0x16D4 - 0x1694];
    int state;              /* 0x16D4: 5 = finished */
    u32 delayCounter;            /* 0x16D8: delay counter */
    int textPos;            /* 0x16DC: index into the text (+0x16F4) */
    u32 tileCol;            /* 0x16E0: tile column */
    u32 tileY;            /* 0x16E4: tile y (2 per line) */
    u32 tileRow;            /* 0x16E8: tile row (mod 3) */
    u32 delay;            /* 0x16EC: delay */
    u32 charsPerFrame;            /* 0x16F0: characters per frame */
};

/* Mode 3 (menu, vtable vtbl_WindowMode3 / vtbl_WindowMode3Menu; base vtable vtbl_WindowMode3Base). */
class WindowMode3 : public WindowMode {
public:
    u8 unkC[0x2C - 0xC];
    u8 tiles[0x1680];       /* 0x2C */
    u32 selected;           /* 0x16AC: 3 rows per column */
    u8 confirmed;           /* 0x16B0 */
    u8 pad16B1[3];
    u8 cursor[0x30];        /* 0x16B4: cursor sprite (UiDrawable) */

    UiDrawable *Cursor() { return (UiDrawable *)cursor; }
};

/* Mode 4 (menu, vtable vtbl_WindowMode4 / vtbl_WindowMode4Menu; base vtable vtbl_WindowMode4Base). */
class WindowMode4 : public WindowMode {
public:
    u8 unkC[0x28 - 0xC];
    u8 tiles[0x1680];       /* 0x28 */
    u32 selected;           /* 0x16A8: 2 rows per column */
    u8 confirmed;           /* 0x16AC */
    u8 pad16AD[3];
    u8 cursor[0x30];        /* 0x16B0: cursor sprite (UiDrawable) */

    UiDrawable *Cursor() { return (UiDrawable *)cursor; }
};

struct BottomWindow {
    void *vtable;             /* 0x0000: vtbl_BottomWindow */
    int unk4;                 /* 0x0004: -1 */
    int unk8;                 /* 0x0008: -1 */
    u8 screen[0xC];           /* 0x000C: u16 buffer (32x24, vtable _ZTVN2vt9U16Buf768E) */
    u8 screenArr[0x604];      /* 0x0018: its Array<u16, 768> */
    u8 mode[0x1778];          /* 0x061C: current WindowMode (placement new) */
    u8 mainScreen;            /* 0x1D94: 1 = main (top) screen, 0 = sub screen */
    u8 pad1D95[3];

    WindowMode *Mode() { return (WindowMode *)mode; }
    IArray<u16> *ScreenArr() { return (IArray<u16> *)screenArr; }
};

#define UNK0202258C_ASSERT_OFFSET(field, off) \
    typedef char __check_Unk0202258c_##field[((unsigned long)&((BottomWindow *)0)->field == (off)) ? 1 : -1]
UNK0202258C_ASSERT_OFFSET(mode, 0x61C);
UNK0202258C_ASSERT_OFFSET(mainScreen, 0x1D94);
typedef char __check_Unk0202258c_size[(sizeof(BottomWindow) == 0x1D98) ? 1 : -1];

/*
 * Base class of the field states with a bottom-screen window (vtable vtbl_FieldStateBase = {D1
 * FieldStateBase_Dtor, D0 FieldStateBase_DeletingDtor, FieldStateBase_Update, FieldStateBase_Draw, State default, FieldStateBase_Load,
 * BuildPlacement_PostVBlank, State defaults, OnMessage FieldStateBase_OnMessage}): a State with the window at +0xC.
 */
struct FieldStateBase {
    void *vtable;          /* 0x0000: vtbl_FieldStateBase */
    int id;                /* 0x0004: State::id */
    StateMachine *owner;   /* 0x0008: State::owner */
    BottomWindow window;    /* 0x000C */
};

typedef char __check_FieldStateBase_size[(sizeof(FieldStateBase) == 0x1DA4) ? 1 : -1];

extern "C" {
extern char vtbl_BottomWindow[];
extern char vtbl_FieldStateBase[];
void State_Dtor(void *self);  /* State destructor body */
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void BottomWindow_DestroyMode(BottomWindow *self);
}

/* Inline destructor chain of FieldStateBase (closes the window first). */
static inline void FieldStateBase_Destroy(FieldStateBase *self) {
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_ChangeMode(&self->window, 0, WindowNoneMsg());
    self->window.vtable = vtbl_BottomWindow;
    BottomWindow_DestroyMode(&self->window);
    IArrayU16_DtorBody(self->window.screenArr);
    SizeBase_Dtor(self->window.screen);
    State_Dtor(self);
}

#endif
