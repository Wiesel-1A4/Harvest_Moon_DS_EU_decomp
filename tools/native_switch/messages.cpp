//@proto
/* Message object constructed out of line (func_020606f4 & co.), destroyed by func_020063c8. */
struct MsgBuf {
    u32 w[10];
};

/* Messages with one to three plain words after the type. */
struct StateMsgW1 {
    void *vtable;
    int type;
    int a;
    u8 pad[0x1c];
    StateMsgW1(int t, int a) : vtable(data_02174b3c), type(t), a(a) {}
};
struct StateMsgW2 {
    void *vtable;
    int type;
    int a;
    int b;
    u8 pad[0x18];
    StateMsgW2(int t, int a, int b) : vtable(data_02174b3c), type(t), a(a), b(b) {}
};
struct StateMsgW3 {
    void *vtable;
    int type;
    int a;
    int b;
    int c;
    u8 pad[0x14];
    StateMsgW3(int t, int a, int b, int c) : vtable(data_02174b3c), type(t), a(a), b(b), c(c) {}
};
inline int StateMachine_Post1(StateMachine *sm, int type, int a) {
    StateMsgW1 msg(type, a);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}
inline int StateMachine_Post2(StateMachine *sm, int type, int a, int b) {
    StateMsgW2 msg(type, a, b);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}
inline int StateMachine_Post3(StateMachine *sm, int type, int a, int b, int c) {
    StateMsgW3 msg(type, a, b, c);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

extern "C" {
void func_020606f4(MsgBuf *msg, const char *text, int a, int b, int c);
}

/* Inner object of the sprite/entity status accessor (SpriteRef_Init). */
class SpriteData {
public:
    virtual ~SpriteData();
    virtual int v08();
    virtual int v0C();
    virtual int v10();
    virtual int v14();
    virtual int v18(int);
    virtual int v1C(int);
    virtual int v20();
    virtual int v24();
    virtual int v28();
    virtual int v2C();
};
/* SpriteRef accessor with its constructor/destructor (built on the stack). */
struct SpriteRefT {
    void *vtable;
    void *dataVtable;
    int id;
    SpriteRefT(int id) { SpriteRef_Init((RefObj *)this, id); }
    ~SpriteRefT() { SpriteRef_Destroy((RefObj *)this); }
    SpriteData *Data() { return (SpriteData *)&dataVtable; }
};
/* Inner object of the farm animal accessor (AnimalRef_Init). */
class AnimalData {
public:
    virtual ~AnimalData();
    virtual int v08();
    virtual int v0C();
    virtual int v10();
    virtual int v14();
    virtual int v18();
    virtual int v1C();
    virtual int v20();
    virtual int v24();       /* value 0..1000 */
    virtual int v28(int v);  /* sets the slot 9 value */
    virtual int v2C();
    virtual int v30();
    virtual int v34();
    virtual int v38();
    virtual int v3C();
    virtual int v40();
    virtual int v44();
    virtual int v48();
    virtual int v4C();
    virtual int v50();
    virtual int v54();
    virtual int v58();
    virtual int v5C();
    virtual int v60();
    virtual int v64();
    virtual int v68();
    virtual int v6C(int v);
};
/* AnimalRef accessor with its constructor/destructor (built on the stack). */
struct AnimalRefT {
    void *vtable;
    void *dataVtable;
    int id;
    AnimalRefT(int id) { AnimalRef_Init((RefObj *)this, id); }
    ~AnimalRefT() { AnimalRef_Destroy((RefObj *)this); }
    AnimalData *Data() { return (AnimalData *)&dataVtable; }
};
extern "C" BOOL func_02034d38(const int &v, const int &lo, const int &hi);  /* v in [lo, hi] */
extern "C" const int data_0218c3f0, data_0218c3e8, data_0218c3ec, data_0218c400, data_0218c3fc, data_0218c3e0;
/* Entity id classes (as in src/scriptvm_021280a0.cpp). */
static inline BOOL IsVillager(int id) { return func_02034d38(id, data_0218c3f0, data_0218c3e8); }
static inline BOOL IsStatusEntity(int id) { return func_02034d38(id, data_0218c3ec, data_0218c400); }
static inline BOOL IsFarmAnimal(int id) { return func_02034d38(id, data_0218c3fc, data_0218c3e0); }

/* Player state argument (0x10 bytes; zeroed word-wise, then filled; copied by func_02106b50). */
struct PlayerArg {
    s16 x, y, z, w;
    s8 b8, b9, bA, bB;
    int unkC;
    PlayerArg() {}
    PlayerArg(int x_, int y_, int z_, int w_, int b8_, int b9_, int bA_) {
        u32 *p = (u32 *)this;
        p[2] = 0;
        p[0] = 0;
        p[1] = 0;
        p[3] = 0;
        x = x_;
        y = y_;
        z = z_;
        w = w_;
        b8 = b8_;
        b9 = b9_;
        bA = bA_;
    }
};
struct PlayerStateArg {
    int unk0;
    PlayerArg sub;
};
extern "C" void func_02106b50(PlayerArg *dst, const PlayerArg &src);

/* StateArg with a screen number (as ScreenArg in game/UiScreenMsg.h). */
struct NScreenArg {
    int screen;
    int unk4[3];
    NScreenArg() {}
    NScreenArg(const int &v) {
        u32 *p = (u32 *)this;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        screen = v;
    }
};
struct NScreenStateArg {
    int unk0;
    NScreenArg sub;
};
extern "C" void func_020d9044(void *p, int id);

/* Same layouts as game/WindowModeMsg.h (not included: its headers declare callees with other types). */
struct NU32x6 { u32 w[6]; };
struct NU32x4 { u32 w[4]; };
struct NWindowMode3Data { u32 unk0; NU32x6 unk4; u32 unk1C; };
struct NWindowMode4Data { u32 unk0; u32 unk4; NU32x4 unk8; u32 unk18; };
#define WindowMode3Data NWindowMode3Data
#define WindowMode4Data NWindowMode4Data
#define U32x6 NU32x6
#define U32x4 NU32x4
extern "C" const WindowMode3Data data_02157c34, data_02157c14, data_02157bf4, data_02157bd4;
extern "C" const WindowMode4Data data_02157b7c, data_02157b60;

/* Message 9 (menu window, WindowMode3) with n rows and the flag in unk1C. */
struct MenuRowsMsg {
    void *vtable;  /* 0x00 */
    int type;      /* 0x04: 9 */
    u32 unk0;      /* 0x08 */
    U32x6 unk4;    /* 0x0C */
    u32 unk1C;     /* 0x24 */

    MenuRowsMsg(const WindowMode3Data &tmpl, int n, const char *t1, const char *t2, const char *t3,
                const char *t4, const char *t5, int flag)
        : vtable(data_02174b3c), type(9) {
        WindowMode3Data d = tmpl;
        d.unk4.w[0] = (u32)t1;
        d.unk4.w[1] = (u32)t2;
        if (n > 2) d.unk4.w[2] = (u32)t3;
        if (n > 3) d.unk4.w[3] = (u32)t4;
        if (n > 4) d.unk4.w[4] = (u32)t5;
        d.unk1C = flag;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk1C = d.unk1C;
    }
};
inline int PostMenuRows(EventScript *self, const WindowMode3Data &tmpl, int n, const char *t1, const char *t2,
                        const char *t3, const char *t4, const char *t5, int flag) {
    MenuRowsMsg msg(tmpl, n, t1, t2, t3, t4, t5, flag);
    return StateMachine_Message((StateMachine *)((u8 *)self + 0x3680), (StateMsg *)&msg);
}

/* Message 10 (WindowMode4) with up to three entries in unk8 and the flag in unk18. */
struct Menu4RowsMsg {
    void *vtable;  /* 0x00 */
    int type;      /* 0x04: 10 */
    u32 unk0;      /* 0x08 */
    u32 unk4;      /* 0x0C */
    U32x4 unk8;    /* 0x10 */
    u32 unk18;     /* 0x20 */
    u8 pad24[4];

    Menu4RowsMsg(const WindowMode4Data &tmpl, int n, const char *t1, const char *t2, const char *t3,
                 const char *t4, u32 flag)
        : vtable(data_02174b3c), type(10) {
        WindowMode4Data d = tmpl;
        d.unk0 = (u32)t1;
        d.unk8.w[0] = (u32)t2;
        d.unk8.w[1] = (u32)t3;
        if (n > 3) d.unk8.w[2] = (u32)t4;
        d.unk18 = flag;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk8 = d.unk8;
        unk18 = d.unk18;
    }
};
inline int PostMenu4Rows(EventScript *self, const WindowMode4Data &tmpl, int n, const char *t1, const char *t2,
                         const char *t3, const char *t4, u32 flag) {
    Menu4RowsMsg msg(tmpl, n, t1, t2, t3, t4, flag);
    return StateMachine_Message((StateMachine *)((u8 *)self + 0x3680), (StateMsg *)&msg);
}
/* Text message (constructor func_020606f4, StateMsg destructor func_020063c8). */
struct TextMsg : MsgBuf {
    TextMsg(const char *text, int a, int b, int c) { func_020606f4(this, text, a, b, c); }
    ~TextMsg() { func_020063c8(this); }
};
extern "C" {
void func_0211f4f4(MsgBuf *msg, int a, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5);
void func_0211f590(MsgBuf *msg, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5, const char *s6, int a);
}
struct TextMsgS5 : MsgBuf {
    TextMsgS5(int a, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5) {
        func_0211f4f4(this, a, s1, s2, s3, s4, s5);
    }
    ~TextMsgS5() { func_020063c8(this); }
};
struct TextMsgS6 : MsgBuf {
    TextMsgS6(const char *s1, const char *s2, const char *s3, const char *s4, const char *s5, const char *s6, int a) {
        func_0211f590(this, s1, s2, s3, s4, s5, s6, a);
    }
    ~TextMsgS6() { func_020063c8(this); }
};
inline int SendMsg(StateMachine *sm, const MsgBuf &msg) {
    return StateMachine_Message(sm, (StateMsg *)&msg);
}
inline int PostTextMsg2(StateMachine *sm, const char *text, int a, int b, int c) {
    TextMsg msg(text, a, b, c);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}
inline int PostTextMsg(StateMachine *sm, const char *text, int a, int b, int c) {
    return PostTextMsg2(sm, text, a, b, c);
}
inline int PostTextMsgS5(StateMachine *sm, int a, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5) {
    return SendMsg(sm, TextMsgS5(a, s1, s2, s3, s4, s5));
}
inline int PostTextMsgS6(StateMachine *sm, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5, const char *s6, int a) {
    return SendMsg(sm, TextMsgS6(s1, s2, s3, s4, s5, s6, a));
}
extern "C" {
void func_0211f4f4(MsgBuf *msg, int a, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5);
void func_0211f590(MsgBuf *msg, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5, const char *s6, int a);
}
//@end
//@case 0x31
        int flag = POP();
        const char *t2 = POPSTR();
        const char *t1 = POPSTR();
        PostMenuRows(self, data_02157c34, 2, t1, t2, NULL, NULL, NULL, flag);
        return 1;
//@end
//@case 0x32
        int flag = POP();
        const char *t3 = POPSTR();
        const char *t2 = POPSTR();
        const char *t1 = POPSTR();
        PostMenuRows(self, data_02157c14, 3, t1, t2, t3, NULL, NULL, flag);
        return 1;
//@end
//@case 0x33
        int flag = POP();
        const char *t4 = POPSTR();
        const char *t3 = POPSTR();
        const char *t2 = POPSTR();
        const char *t1 = POPSTR();
        PostMenuRows(self, data_02157bf4, 4, t1, t2, t3, t4, NULL, flag);
        return 1;
//@end
//@case 0x34
        int flag = POP();
        const char *t5 = POPSTR();
        const char *t4 = POPSTR();
        const char *t3 = POPSTR();
        const char *t2 = POPSTR();
        const char *t1 = POPSTR();
        PostMenuRows(self, data_02157bd4, 5, t1, t2, t3, t4, t5, flag);
        return 1;
//@end
//@case 0x36
        int flag = POP();
        const char *t3 = POPSTR();
        const char *t2 = POPSTR();
        const char *t1 = POPSTR();
        PostMenu4Rows(self, data_02157b7c, 3, t1, t2, t3, NULL, flag);
        return 1;
//@end
//@case 0x37
        int flag = POP();
        const char *t4 = POPSTR();
        const char *t3 = POPSTR();
        const char *t2 = POPSTR();
        const char *t1 = POPSTR();
        PostMenu4Rows(self, data_02157b60, 4, t1, t2, t3, t4, flag);
        return 1;
//@end
//@case 0x8e
        int a1 = POP();
        if (IsVillager(a1)) {
            NpcRef(a1).SetFlags(F(int, 0xc94), 0);
        } else if (IsStatusEntity(a1)) {
            SpriteRefT ref(a1);
            ref.Data()->v18(0);
        }
        return 1;
//@end
//@case 0x8f
        BOOL flag = POP() ? TRUE : FALSE;
        int a2 = POP();
        if (IsVillager(a2)) {
            NpcRef(a2).SetFlag2(flag);
        } else if (IsStatusEntity(a2)) {
            SpriteRefT ref(a2);
            ref.Data()->v1C(flag);
        }
        return 1;
//@end
//@case 0x95
        int a1 = POP();
        if (IsVillager(a1)) {
            NpcRef(a1).SetFlags(F(int, 0xc94), 1);
        } else if (IsStatusEntity(a1)) {
            SpriteRefT ref(a1);
            ref.Data()->v18(1);
        }
        return 1;
//@end
//@case 0x97
        int a1 = POP();
        if (IsVillager(a1)) {
            PUSH(NpcRef(a1).GetDailyFlag());
        } else if (IsStatusEntity(a1)) {
            SpriteRefT ref(a1);
            PUSH(ref.Data()->v2C());
        } else {
            PUSH(0);
        }
        return 0;
//@end
//@case 0xdb
        int a1 = POP();
        PUSH(IsStatusEntity(a1) ? SpriteRefT(a1).Data()->v10() : 0);
        return 0;
//@end
//@case 0xdf
        int a1 = POP();
        if (a1 >= 0x53 && a1 <= 0xa6) {
            func_020d9044(P(0x3314), a1);
        } else if (a1 >= 0xa7 && a1 <= 0xae) {
            SpriteRefT ref(a1);
            ref.Data()->v1C(1);
        }
        return 1;
//@end
//@case 0xa8
        for (int id = 0x37; id < 0x53; id++) {
            AnimalRefT ref(id);
            ((RefData *)ref.Data())->v108(0);
        }
        return 1;
//@end
//@case 0xe9
        int a1 = POP();
        int v;
        {
            AnimalRefT ref(a1);
            v = ref.Data()->v58() + 1;
        }
        if (v > 100) {
            v = 100;
        }
        {
            AnimalRefT ref(a1);
            ref.Data()->v6C(v);
        }
        return 1;
//@end
//@case 0x8b
        int amount = POP();
        int a2 = POP();
        if (IsVillager(a2)) {
            NpcRef(a2).AddAffection(amount);
        } else if (IsFarmAnimal(a2)) {
            AnimalRefT ref(a2);
            ref.Data()->v28(amount + ref.Data()->v24());
            ref.Data()->v24();
        }
        StateMachine_Post((StateMachine *)P(0x3680), 0xf);
        return 1;
//@end
//@case 0x8c
        int value = POP();
        int a2 = POP();
        if (IsVillager(a2)) {
            NpcRef(a2).SetAffection(value);
        } else if (IsFarmAnimal(a2)) {
            AnimalRefT ref(a2);
            ref.Data()->v28(value);
        }
        StateMachine_Post((StateMachine *)P(0x3680), 0xf);
        return 1;
//@end
//@case 0x3e
        int a1 = POP();
        int a2 = POP();
        int a3 = POP();
        int a4 = POP();
        int a5 = POP();
        int a6 = POP();
        int a7 = POP();
        PlayerStateArg arg;
        arg.unk0 = 1;
        func_02106b50(&arg.sub, PlayerArg(a7, a6, a5, a4, a3, a2, a1));
        PUSH(StateMachine_ChangeState((StateMachine *)P(0x3680), 0x2b, (StateArg *)&arg, 0));
        return 1;
//@end
//@case 0xfb
        int a1 = POP();
        NScreenStateArg arg;
        arg.unk0 = 5;
        arg.sub = NScreenArg(a1);
        F(NScreenStateArg, 0x3690) = arg;
        StateMsgW1 m(0xc, 0x6b);
        StateMachine_Message((StateMachine *)P(0x3680), (StateMsg *)&m);
        return 1;
//@end
//@case 0x9c
        StateArg arg;
        int a1 = POP();
        int v = LD(s32, ((VObj *)P(0x36ac))->v20(0), 4);
        arg.unk0 = 3;
        arg.sub.unk0 = a1;
        StateMachine_ChangeState((StateMachine *)P(0x3680), 0x5f, &arg, 0);
        PUSH(v);
        return 1;
//@end
//@case 0xce
        StateArg arg;
        arg.sub.unk0 = LD(s32, data_0218c3d8, 0x30);
        arg.unk0 = 3;
        StateMachine_ChangeState((StateMachine *)P(0x3680), 0x67, &arg, 0);
        return 1;
//@end
