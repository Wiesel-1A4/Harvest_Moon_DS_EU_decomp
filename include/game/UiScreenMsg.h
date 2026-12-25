#ifndef GAME_UISCREENMSG_H
#define GAME_UISCREENMSG_H

#include "types.h"
#include "game/StateMachine.h"
#include "game/BottomWindow.h"

/*
 * More state messages sent by the menu screens (see "State messages" in docs/MATCHING.md).
 * Message 9 opens a menu window (WindowMode3, BottomWindow_OpenMode3): the WindowMode3Data is a copy of
 * a per-screen template with the row texts filled in, built inside the message constructor
 * (after the vptr/type) and copied member-wise into the message (as WindowMode3Msg does).
 * Message 2 returns the selected row.
 */
struct StateMenuMsg {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 9 */
    u32 unk0;      /* 0x08: WindowMode3Data */
    U32x6 unk4;    /* 0x0C: unk4.w[0..2] = row texts */
    u32 unk1C;     /* 0x24 */

    StateMenuMsg(const WindowMode3Data &tmpl, const char *t1, const char *t2, const char *t3)
        : vtable(vtbl_StateMsg), type(9) {
        WindowMode3Data d = tmpl;
        d.unk4.w[0] = (u32)t1;
        d.unk4.w[1] = (u32)t2;
        d.unk4.w[2] = (u32)t3;
        d.unk1C = 0;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk1C = d.unk1C;
    }
};

/* Posts message 9: opens the menu `tmpl` with the rows t1..t3. */
inline int StateMachine_PostMenu(StateMachine *sm, const WindowMode3Data &tmpl, const char *t1,
                                 const char *t2, const char *t3) {
    StateMenuMsg msg(tmpl, t1, t2, t3);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

/*
 * Message 10 opens a WindowMode4 menu (BottomWindow_OpenMode4): like message 9, the WindowMode4Data
 * template is copied inside the constructor (after the vptr/type), filled in (t1 -> unk0, t2/t3 ->
 * unk8.w[0..1], `flag` -> unk18) and copied member-wise into the message (0x020059F4, 0x02055ADC
 * draft). Some screens build it with another store order (local StateMenu4Msg variants in
 * name_entry_020191c8.cpp / build_placement_0200a52c.cpp).
 */
struct StateMenu4Msg {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 10 */
    u32 unk0;      /* 0x08: WindowMode4Data */
    u32 unk4;      /* 0x0C */
    U32x4 unk8;    /* 0x10 */
    u32 unk18;     /* 0x20 */
    u8 pad24[4];

    StateMenu4Msg(const WindowMode4Data &tmpl, const char *t1, const char *t2, const char *t3, u32 flag)
        : vtable(vtbl_StateMsg), type(10) {
        WindowMode4Data d = tmpl;
        d.unk0 = (u32)t1;
        d.unk8.w[0] = (u32)t2;
        d.unk8.w[1] = (u32)t3;
        d.unk18 = flag;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk8 = d.unk8;
        unk18 = d.unk18;
    }
};

typedef char __check_StateMenu4Msg_unk18[((unsigned long)&((StateMenu4Msg *)0)->unk18 == 0x20) ? 1 : -1];
typedef char __check_StateMenu4Msg_size[(sizeof(StateMenu4Msg) == 0x28) ? 1 : -1];

/* Posts message 10: opens the menu `tmpl` with the texts t1..t3. */
inline int StateMachine_PostMenu4(StateMachine *sm, const WindowMode4Data &tmpl, const char *t1,
                                  const char *t2, const char *t3, u32 flag) {
    StateMenu4Msg msg(tmpl, t1, t2, t3, flag);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

/*
 * StateArg::sub passed by the menu screens to the next state: the screen number (zeroed through
 * a pointer first, then set from the referenced field inside the constructor).
 */
struct ScreenArg {
    int screen;
    int unk4[3];

    void Clear() {
        u32 *p = (u32 *)this;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
    }
    ScreenArg(const u16 &v) {
        Clear();
        screen = v;
    }
    ScreenArg(const int &v) {
        Clear();
        screen = v;
    }
};

/* StateArg layout with a ScreenArg (copied member-wise). */
struct ScreenStateArg {
    int unk0;
    ScreenArg sub;

    ScreenStateArg(int a, const ScreenArg &s) : unk0(a), sub(s) {}
};

#endif
