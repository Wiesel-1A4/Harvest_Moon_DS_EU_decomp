#ifndef GAME_STATEMACHINE_H
#define GAME_STATEMACHINE_H

#include "types.h"
#include "game/PlacementNew.h"
#include "game/Containers.h"

/*
 * Heap-allocated array with the IArray<T> vtable layout (slot 9, IArray::Offset, returns
 * data == NULL here). u8 instance: vtable vtbl_HeapArrayU8 = {D1 HeapArrayU8_Dtor, D0 HeapArrayU8_DeletingDtor,
 * Begin HeapArrayU8_Begin/HeapArrayU8_BeginConst, End HeapArrayU8_End/HeapArrayU8_EndConst, Size HeapArrayU8_Size,
 * At HeapArrayU8_At/HeapArrayU8_AtConst, HeapArrayU8_Offset}.
 */
template <class T> class HeapArray : public IArray<T> {
public:
    virtual T *Begin();
    virtual const T *Begin() const;
    virtual T *End();
    virtual const T *End() const;
    virtual int Size() const;
    virtual T &At(int i);
    virtual const T &At(int i) const;
    virtual int Offset() const;

    int count;  /* 0x4 */
    T *data;    /* 0x8 */
};

class StateMachine;

extern "C" char vtbl_StateMsg[];  /* StateMsg vtable {D1 StateMsg_Dtor (empty), D0 StateMsg_DeletingDtor} */

/*
 * Argument block of a StateMsg (8 bytes). The constructor zeroes it word-wise through a pointer
 * and then fills in the fields; StateMsg copies it member-wise from a temporary (value taken from
 * the original variable, so a text local has two uses, see StateMachine_PostText).
 */
struct StateMsgArg {
    u32 value;  /* 0x0: message 8: text; message 0xC: new state id */
    s8 b4;      /* 0x4: signed (the copy reloads it with ldrsb) */
    u8 b5;      /* 0x5 */
    u8 b6;      /* 0x6 */
    u8 b7;      /* 0x7: never set (copied from the zeroed temporary) */

    StateMsgArg() {}
    StateMsgArg(u32 v, int a, int b, int c) {
        u32 *p = (u32 *)this;
        p[1] = 0;
        p[0] = 0;
        value = v;
        b4 = a;
        b5 = b;
        b6 = c;
    }
    /* Member-wise copy of `tmp`, except that the value is taken from `v` itself. */
    StateMsgArg(const StateMsgArg &tmp, u32 v) : value(v), b4(tmp.b4), b5(tmp.b5), b6(tmp.b6), b7(tmp.b7) {}
};

/*
 * Message passed to StateMachine_Message and State::OnMessage (0x28 bytes, vtable vtbl_StateMsg),
 * built on the stack by the sender. See "State messages" in docs/MATCHING.md: send them with
 * StateMachine_Post, which takes the state machine first (the original loads it before building
 * the message) and constructs the argument block as a temporary inside the constructor (after
 * the vptr/type stores).
 */
struct StateMsg {
    void *vtable;     /* 0x00: vtbl_StateMsg */
    int type;         /* 0x04: 0xC = change state to `arg.value` */
    StateMsgArg arg;  /* 0x08 */
    u8 unk10[0x18];   /* 0x10 */

    StateMsg(int t) : vtable(vtbl_StateMsg), type(t) {}
    /* The argument block is built in a temporary and copied, its value taken from `v` again. */
    StateMsg(int t, u32 v, int a, int b, int c)
        : vtable(vtbl_StateMsg), type(t), arg(StateMsgArg(v, a, b, c), v) {}
};

extern "C" int StateMachine_Message(StateMachine *self, StateMsg *msg);

/* Posts message `type` without arguments. */
inline int StateMachine_Post(StateMachine *sm, int type) {
    StateMsg msg(type);
    return StateMachine_Message(sm, &msg);
}

/* Posts message `type` with the argument block {v, a, b, c} (message 8: show text v). */
inline int StateMachine_Post(StateMachine *sm, int type, u32 v, int a, int b, int c) {
    StateMsg msg(type, v, a, b, c);
    return StateMachine_Message(sm, &msg);
}

/*
 * Posts message 8 with a constant text address (`if (language == 2) StateMachine_PostText(sm,
 * s_Txt_FarmKingChannel_Construct_FR, 2, 1, 1); else ...`). The text goes through a local that StateMsg uses twice
 * (temporary and copy), so mwcc keeps it as a variable created before the message: the ROM loads
 * it before the vptr and allocates it first. A constant passed straight to StateMachine_Post is
 * folded into its uses inside the constructor instead (vptr first; that form exists too, e.g.
 * 0x02011A58). `u32 text = (u32)data_X; StateMachine_Post(sm, 8, text, ...)` is the same one
 * inline level shallower (stack slot order next to other StateMachine_Post messages, 0x0206ED60).
 */
inline int StateMachine_PostText(StateMachine *sm, const char *text, int a, int b, int c) {
    u32 v = (u32)text;
    return StateMachine_Post(sm, 8, v, a, b, c);
}

struct StateArgSub {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};

/* Argument block passed to the state constructors (StateMachine::arg). */
struct StateArg {
    int unk0;         /* 0x0 */
    StateArgSub sub;  /* 0x4 */
};

/*
 * One state of the state machine, constructed in place in StateMachine::buf by
 * StateMachine_CreateState (StateMachine_CreateState). Abstract base vtable vtbl_State (pure D1,
 * D0 State_DeletingDtor, then the defaults below); the default state (vtable data_021747c0) only
 * overrides the destructor (DefaultState_Dtor/DefaultState_DeletingDtor).
 */
class State {
public:
    State(StateMachine *owner, int id) : id(id), owner(owner) {}
    virtual ~State() = 0;
    virtual int vfunc08(int);       /* 0x0200219c: returns 0 */
    virtual void vfunc0C(int);      /* 0x020021e8 */
    virtual void vfunc10(int);      /* 0x02002230 */
    virtual void vfunc14();         /* 0x02002258 */
    virtual void vfunc18(int);      /* 0x020022b4 */
    virtual void vfunc1C(int);      /* 0x020022e4 */
    virtual int vfunc20();          /* 0x02004068: returns 0 */
    virtual int vfunc24();          /* 0x02004060: returns 0 */
    virtual int OnMessage(StateMsg *msg);  /* 0x02002378: returns -1 */

    int id;                /* 0x4: the state id; copied to StateMachine::unk8 when replaced */
    StateMachine *owner;   /* 0x8 */
};

class DefaultState : public State {
public:
    DefaultState(StateMachine *owner) : State(owner, 0) {}
    virtual ~DefaultState();
};

/*
 * The in-game state machine (0x38 bytes, created by FieldScene_Construct), vtable vtbl_StateMachine =
 * {D1 StateMachine_Dtor, D0 StateMachine_DeletingDtor}; constructor StateMachine_Construct.
 */
struct StateMachine {
    void *vtable;        /* 0x00 */
    int nextState;       /* 0x04: requested by message 0xC, applied by StateMachine_PostVBlank */
    int prevState;       /* 0x08: id of the previous state */
    u8 unkC;             /* 0x0C */
    u8 changing;         /* 0x0D: set while a state is being replaced */
    u8 unkE[2];
    StateArg arg;        /* 0x10 */
    int unk24;           /* 0x24 */
    u8 unk28;            /* 0x28 */
    u8 unk29[3];
    HeapArray<u8> buf;   /* 0x2C: 0xD544 bytes holding the current state */
};

#endif
