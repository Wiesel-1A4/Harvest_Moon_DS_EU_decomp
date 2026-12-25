//@proto
extern "C" {
int func_02121030(void *p, int a);
int func_02121090(void *p, int a);
void func_020eacfc(int obj, void *a, void *b);
void *func_020ea090(void *p);
void func_020ea514(void *p, int a);
void func_020ea638(void *p, int a);
void func_0210b3a0(void *p);
void *func_020b026c(void);
void *func_020b0258(void);
void *func_020b0280(void);
int func_020a876c(void *p);
int func_020bc018(int a);
void func_020f7e34(int a, void *p, void *q);
int func_020f7594(int a);
int func_020f754c(void);
int func_020f7534(void);
void func_020af734(int a);
void func_020b7fa0(void *p, void *q, int a, void *r, int b);
void func_020ea6d8(void *p, int a);
void func_020ea6e8(void *p, int a);
void func_020ea374(void *p, int a, int b);
void func_020b02a8(const Item *item);
void func_020b031c(const Item *item);
void func_0211f640(void *self, int a, int b, int c);
void func_0210efc4(void *p, void *item, int a, int b);
void func_02113418(void *p);
void func_020f3460(void *p);
void func_020c9394(void *p);
void func_021231f0(void *p);
void func_020e2394(void *p);
void func_020d8978(void *p);
void func_020e03d8(void *p);
void func_0212078c(void *p);
void func_020f81e0(void *p);
void func_020fa89c(void *p);
void func_020fcb70(void *p);
void func_02119194(void *self);
void func_020f3470(void *p, void *self);
void func_020c93dc(void *p, void *self);
void func_021231fc(void *p, void *self);
void func_020e23a0(void *p, void *self);
void func_020d8984(void *p, void *self);
void func_020e03e4(void *p);
void func_021207a8(void *p, void *self);
void func_020f8290(void *p);
void func_02122194(void);
void func_021221d0(int a, int b);
void func_020c1570(int a, void *p);
void func_02124fa8(int a);
void func_02124b58(int a, int b, int c);
void func_02004bc4(void *p, int a);
void func_020ea694(void *p, int a);
void func_020ea24c(void *p, int a, int b, int c);
void func_020ea5a0(void *p, int a, int b);
void func_020f3440(void *p, int a, int b);
void func_021072e4(void *p, int a, int b, int c);
void func_021090f0(void *p, int a);
void func_02109100(void *p, int a);
void func_02114f30(void *p, int a, int b);
void func_0210b37c(void *p);
void *func_02118e2c(void *self, int a);
void func_02124f3c(int a, int b);
void func_0210c320(void *p);
void func_020ec988(void *p, int a, int b);
void func_0210c340(void *p);
void func_02126234(int a, int b, int c);
void func_02114ef4(void *p, int a);
void func_020f33d8(void *p, int a);
void func_020bfeb8(int a);
void func_021090d4(void *p);
void func_020f14a0(void *p);
void func_020f31c8(void *p, void *q, int a);
void func_020f8188(void *p, void *q, int a);
void func_020d7910(void *p, void *self, int a);
void func_020e02b4(void *p);
void func_020c72a4(void *p, void *q, int a, void *self);
void func_0211f97c(void *p, void *self, int a);
void func_02122988(void *p, void *self, int a);
void func_020e104c(void *p);
void func_020c17e8(int a);
void func_020afc7c(void);
void func_020a0810(void);
void func_0210c4b0(void *p);
void func_020f0b74(void *p, int a, int b);
void func_020c8f9c(void *p, void *self);
int func_02118c60(void *self);
int func_020c0aa8(void);
void func_020c0a40(int a);
void func_020c08b8(int a, int b);
void func_020c0920(void);
void func_020c0828(int a);
void func_020c0870(int a, int b);
void func_020c0a78(int a, int b);
void func_02109118(void *p, int a, int b);
void func_020ea1d4(void *p, int a);
}
extern const Item data_02154104;
static inline Item MakeItem(int id, int variant, int unk3) {
    Item i;
    i.id = id;
    i.variant = variant;
    i.unk3 = unk3;
    return i;
}
struct Rec4_7a {
    s16 a;
    u8 b;
    u8 c;
};
#include "game/GameClock.h"
#include "game/GameData.h"
/* drops the generator's _ZN8TimeBase10AddMinutesEi */
//@end

//@case 0x22
        int a1 = POP();
        int a2 = POP();
        void *t1 = func_02118e2c(self, a2);
        if (a2 == 0) {
            func_0210b3a0(P(0x5c4));
            int k = LD(s8, func_020ea090(t1), 5);
            func_021072e4(P(0x5c4), k, a1, 0);
            if (a1 == 7) {
                func_02114f30(P(0x5c4), 0x196, 0);
            }
        } else {
            func_020ea514(t1, a1);
        }
        return 1;
//@end

//@case 0x23
        u8 a1 = POP();
        int a2 = POP();
        int a3 = POP();
        if (a3 == 0) {
            func_0210b3a0(P(0x5c4));
            func_020ea514(P(0x5c4), a2);
            func_020ea638(P(0x5c4), a1);
        } else {
            void *t1 = func_02118e2c(self, a3);
            func_020ea514(t1, a2);
            func_020ea638(t1, a1);
            LD(u8, t1, 0x37) = 0;
        }
        return 1;
//@end

//@case 0x49
        if (func_020bc018(6) != 0) {
            F(s32, 0x8dc) = func_020f7594(func_020bc018(6));
        } else {
            F(s32, 0x8dc) = func_020f7594(func_020f754c() + 1);
        }
        func_020f7e34(F(s32, 0x8dc), P(0x5d4), P(0x5d8));
        SetEventFlag(0x456, 0);
        {
            GameClockObj clk;
            clk->AddMinutes(1);
        }
        func_020af734(func_020f7534());
        return 0;
//@end

//@case 0x4a
        func_020f7e34(F(s32, 0x8dc), P(0x5d4), P(0x5d8));
        SetEventFlag(0x456, 0);
        {
            GameClockObj clk;
            clk->AddMinutes(1);
        }
        func_020af734(func_020f7534());
        return 0;
//@end

//@case 0x69
        int a1 = POP();
        switch (a1) {
        case 0:
            PUSH(func_020a876c(func_020b026c()) == 0);
            break;
        case 1:
            PUSH(func_020a876c(func_020b0258()) == 0);
            break;
        case 2:
            PUSH(func_020a876c(func_020b0280()) == 0);
            break;
        default:
            PUSH(0);
            break;
        }
        return 0;
//@end

//@case 0x6a
        int a1 = POP();
        switch (a1) {
        case 0:
            PUSH(LD(s16, func_020b026c(), 0));
            break;
        case 1:
            PUSH(LD(s16, func_020b0258(), 0));
            break;
        case 2:
            PUSH(LD(s16, func_020b0280(), 0));
            break;
        default:
            PUSH(-1);
            break;
        }
        return 0;
//@end

//@case 0x6b
        int a1 = POP();
        switch (a1) {
        case 0:
            PUSH(LD(s8, func_020b026c(), 2));
            break;
        case 1:
            PUSH(LD(s8, func_020b0258(), 2));
            break;
        case 2:
            PUSH(LD(s8, func_020b0280(), 2));
            break;
        default:
            PUSH(-1);
            break;
        }
        return 0;
//@end

//@case 0x6c
        int a1 = POP();
        switch (a1) {
        case 0:
            PUSH(LD(s8, func_020b026c(), 3));
            break;
        case 1:
            PUSH(LD(s8, func_020b0258(), 3));
            break;
        case 2:
            PUSH(LD(s8, func_020b0280(), 3));
            break;
        default:
            PUSH(0);
            break;
        }
        return 0;
//@end

//@case 0x19
        int a1 = POP();
        void *t1 = func_02118e2c(self, a1);
        int v;
        if (LD(u8, t1, 0xa) != 0) {
            v = LD(s32, t1, 0x10) >> 8;
        } else {
            v = *(s16 *)func_020ea090(t1);
        }
        PUSH(v);
        return 0;
//@end

//@case 0x1a
        int a1 = POP();
        void *t1 = func_02118e2c(self, a1);
        int v;
        if (LD(u8, t1, 0xa) != 0) {
            v = LD(s32, t1, 0x14) >> 8;
        } else {
            v = LD(s16, func_020ea090(t1), 2);
        }
        PUSH(v);
        return 0;
//@end

//@case 0x1b
        int a1 = POP();
        void *t1 = func_02118e2c(self, a1);
        int v;
        if (LD(u8, t1, 0xa) != 0) {
            v = LD(s32, t1, 0xc);
        } else {
            v = LD(s8, func_020ea090(t1), 4);
        }
        PUSH(v);
        return 0;
//@end

//@case 0x1f
        int v = data_021c0e20->entityPos[POP()].dir;
        PUSH(v);
        return 0;
//@end

//@case 0x25
        int a1 = POP();
        void *t1 = func_02118e2c(self, a1);
        int v;
        if (t1 != 0) {
            v = LD(u8, t1, 0x37) == 0;
        } else {
            v = 0;
        }
        PUSH(v);
        return 1;
//@end

//@case 0x28
        int a1 = POP();
        PUSH(func_02121090(P(0x36c0), a1) == 0);
        return 1;
//@end

//@case 0x2a
        s16 a1 = POP();
        int a2 = POP();
        int a3 = POP();
        void *t1 = func_02118e2c(self, a3);
        VC2(void, t1, 0x14, a2, a1);
        return 1;
//@end

//@case 0x2b
        int a1 = POP();
        void *t1 = func_02118e2c(self, a1);
        VC0(void, t1, 0x18);
        return 1;
//@end

//@case 0x47
        if (F(s32, 0x79c) != 0) {
            func_020eacfc(F(s32, 0x79c), P(0x5d4), P(0x5d8));
        }
        return 0;
//@end

//@case 0x51
        PUSH(func_02121030(P(0x36c0), 1) == 0);
        return 1;
//@end

//@case 0x53
        PUSH(LD(s8, P(0x3600), 0x7c) != 0);
        return 0;
//@end

//@case 0x6e
        if (F(u8, 0x679) != 0 || F(u8, 0x6c1) != 0) {
            PUSH(1);
        } else {
            PUSH(0);
        }
        return 1;
//@end

//@case 0x76
        int a1 = POP();
        u8 *g = GD;
        int v = g[0xd] + a1;
        if (v > g[0xe]) {
            v = g[0xe];
        }
        if (v < 0) {
            v = 0;
        }
        g[0xd] = v;
        return 1;
//@end

//@case 0x78
        int a1 = POP();
        u8 *g = GD;
        int v = g[0xf] - a1;
        if (v < 0) {
            v = 0;
        }
        g[0xf] = v;
        return 1;
//@end

//@case 0x18
        int a1 = POP();
        int a2 = POP();
        int a3 = POP();
        int a4 = POP();
        int a5 = POP();
        void *t1 = func_02118e2c(self, a5);
        func_020ea374(t1, a1, 1);
        func_020ea694(t1, (u8)(a1 == 0x34 ? 2 : 3));
        LD(u8, t1, 0x1d) = 2;
        func_02004bc4(PTR(t1, 0x10), 1);
        func_020ea24c(t1, a4, a3, F(s32, 0xc94));
        func_020ea5a0(t1, 0, a2);
        func_020f3440(P(0x3240), 1, a5);
        return 1;
//@end

//@case 0x7a
        int a1 = POP();
        int a2 = POP();
        int a3 = POP();
        int a4 = POP();
        Rec4_7a r;
        r.a = a4;
        r.b = a3;
        r.c = a2;
        func_020b7fa0(GD + 0xfd0, &r, a1, self, 0);
        return 1;
//@end

//@case 0x7b
        int a1 = POP();
        BOOL on = a1 != 0;
        if (LD(s16, F(void *, 0x7a0), 0x10) != -1) {
            if (on) {
                F(u8, 0x66e) |= 1;
            } else {
                F(u8, 0x66e) &= ~1;
            }
        }
        if (LD(s32, F(void *, 0x7a0), 0x18) != -1) {
            if (on) {
                func_020ea6d8(F(void *, 0x6bc), 1);
            } else {
                func_020ea6e8(F(void *, 0x6bc), 1);
            }
        }
        return 1;
//@end

//@case 0x70
        BOOL f = POP() != 0;
        int a2 = POP();
        if (f) {
            int k = LD(s8, func_020ea090(P(0x5c4)), 5);
            func_021072e4(P(0x5c4), k, 0x2b, 0);
        }
        switch (a2) {
        case 0:
            F(u8, 0x66e) &= ~1;
            F(s32, 0x65c) = 0;
            LD(s32, F(void *, 0x7a0), 0x18) = -1;
            LD(Item, F(void *, 0x7a0), 0x10) = data_02154104;
            func_021090f0(P(0x5c4), 0);
            break;
        case 1:
            func_020b02a8(&data_02154104);
            break;
        case 2:
            func_020b031c(&data_02154104);
            break;
        }
        StateMachine_Post((StateMachine *)P(0x3680), 0xb);
        return 1;
//@end

//@case 0x71
        int a1 = POP();
        int a2 = POP();
        int a3 = POP();
        int a4 = POP();
        Item it = MakeItem(a3, a2, a1);
        switch (a4) {
        case 0:
            func_0211f640(self, a3, a2, a1);
            break;
        case 1:
            func_020b02a8(&it);
            break;
        case 2:
            func_020b031c(&it);
            break;
        }
        return 1;
//@end

//@case 0x72
        if (F(u8, 0x679) != 0 || F(u8, 0x6c1) != 0) {
            func_021072e4(P(0x5c4), LD(s8, func_020ea090(P(0x5c4)), 5), 0x23, 0);
            func_021090f0(P(0x5c4), 1);
            func_02109100(P(0x5c4), 0x22);
            F(u8, 0x678) = 0;
            F(u8, 0x679) = 0;
            F(u8, 0x6c0) = 0;
            F(u8, 0x6c1) = 0;
            PUSH(1);
        } else {
            PUSH(0);
        }
        return 1;
//@end

//@case 0x74
        int a1 = POP();
        int a2 = POP();
        int a3 = POP();
        int a4 = POP();
        s16 id = a3;
        s8 var = a2;
        s8 u3 = a1;
        Item it = MakeItem(id, var, u3);
        if (a3 != -1 && a3 != 0x191 && a3 != 0x190) {
            switch (a4) {
            case 0: {
                int k = LD(s8, func_020ea090(P(0x5c4)), 5);
                func_021072e4(P(0x5c4), k, 0x23, 0);
                func_021090f0(P(0x5c4), 1);
                LD(s16, F(void *, 0x7a0), 0x10) = a3;
                LD(s8, F(void *, 0x7a0), 0x12) = a2;
                LD(s8, F(void *, 0x7a0), 0x13) = a1;
                func_0210efc4(P(0x65c), F(u8 *, 0x7a0) + 0x10, F(s32, 0x5d4), F(s32, 0x5d8));
                break;
            }
            case 1:
                LD(s16, F(void *, 0x7a0), 0xc) = id;
                LD(s8, F(void *, 0x7a0), 0xe) = var;
                LD(s8, F(void *, 0x7a0), 0xf) = u3;
                break;
            case 2:
                func_020b031c(&it);
                break;
            }
            StateMachine_Post((StateMachine *)P(0x3680), 0xb);
        }
        return 1;
//@end

//@case 0x13
        if (func_020a876c(func_020b026c()) == 0 && F(u8, 0xc09) != 0x12) {
            func_0210efc4(P(0x65c), F(u8 *, 0x7a0) + 0x10, F(s32, 0x5d4), F(s32, 0x5d8));
            StateMachine_Post(F(StateMachine *, 0x7d0), 0xb);
            int k = LD(s8, func_020ea090(P(0x5c4)), 5);
            func_021072e4(P(0x5c4), k, 0x23, 0);
            func_021090f0(P(0x5c4), 1);
            func_02109100(P(0x5c4), 0x22);
        }
        func_02124fa8((u32)data_022bcb88);
        func_02124b58((u32)data_022bd5dc, 0x138, 0x3ff);
        func_020c1570((u32)data_022b6cc8, P(0xc90));
        func_02113418(P(0x5c4));
        func_02114f30(P(0x5c4), LD(s16, F(s32, 0x7a0), 0x10), LD(s8, F(s32, 0x7a0), 0x12));
        func_0210b37c(P(0x5c4));
        ((VObj *)P(0x5c4))->v18();
        func_020f3460(P(0x3240));
        func_020c9394(P(0x35c8));
        func_021231f0(P(0x35ec));
        func_020e2394(P(0x3674));
        func_020d8978(P(0x3314));
        func_020e03d8(P(0x3474));
        func_0212078c(P(0x35f4));
        func_020f81e0(P(0x38c));
        func_020fa89c(P(0x438));
        func_020fcb70(P(0x514));
        ((VObj *)P(0x38c))->v18();
        return 1;
//@end

//@case 0x15
        func_02124fa8((u32)data_022bcb88);
        func_02124b58((u32)data_022bd5dc, 0x138, 0x3ff);
        func_020c1570((u32)data_022b6cc8, P(0xc90));
        func_02004bc4(P(0x5d4), 1);
        LD(u8, F(void *, 0x7a0), 0x1c) &= ~1;
        LD(u8, F(void *, 0x7a0), 0x1c) &= ~2;
        LD(u8, F(void *, 0x7a0), 0x1c) &= ~4;
        func_020f3470(P(0x3240), self);
        func_020c93dc(P(0x35c8), self);
        func_021231fc(P(0x35ec), self);
        func_020e23a0(P(0x3674), self);
        func_020d8984(P(0x3314), self);
        func_020e03e4(P(0x3474));
        func_021207a8(P(0x35f4), self);
        func_020f8290(P(0x38c));
        if (LD(s16, func_020b0280(), 0) == 0x12b) {
            func_02122194();
            func_021221d0(4, 0);
        }
        func_02119194(self);
        if (func_020a876c(func_020b026c()) != 0) {
            void *t1 = func_020ea090(P(0x5c4));
            func_021072e4(P(0x5c4), LD(s8, t1, 5), 0, 0);
            func_021090f0(P(0x5c4), 0);
        }
        return 1;
//@end

//@case 0x2c
        int a1 = POP();
        int a2 = POP();
        int a3 = POP();
        int a4 = POP();
        void *t1 = func_02118e2c(self, a4);
        switch (a1) {
        case 0:
            func_020ea374(t1, 0x54, 1);
            break;
        case 1:
            func_020ea374(t1, 0x60, 1);
            break;
        default:
        case 2:
            func_020ea374(t1, 0x6c, 1);
            break;
        case 3:
            func_020ea374(t1, 0x78, 1);
            break;
        case 4:
            func_020ea374(t1, 0x84, 1);
            break;
        case 5:
            func_020ea374(t1, 0x90, 1);
            break;
        case 6:
            func_020ea374(t1, 0x9c, 1);
            break;
        }
        func_020ea694(t1, 3);
        LD(u8, t1, 0x1d) = 0;
        func_02004bc4(PTR(t1, 0x10), 1);
        func_020ea24c(t1, a3, a2, F(s32, 0xc94));
        func_020ea5a0(t1, 4, 0);
        func_020f3440(P(0x3240), 1, a4);
        return 1;
//@end

//@case 0x4c
        func_02124f3c((u32)data_022bcb88, 1);
        func_02124b58((u32)data_022bd5dc, 0x138, 0x3ff);
        u8 *g = GD;
        g[0x5238] = F(s32, 0x8dc);
        u8 *rec = g + 0x5238;
        rec[1] = F(u8 *, 0x79c) != 0 ? F(u8 *, 0x79c)[5] : 0xff;
        rec[2] = F(s32, 0xc94);
        func_0210c320(P(0x5c4));
        func_020ec988(P(0xc90), F(s32, 0x8dc), 1);
        func_0210c340(P(0x5c4));
        func_02126234(0, 4, 1);
        func_0210b37c(P(0x5c4));
        func_02114ef4(P(0x5c4), F(s32, 0x600));
        func_021090f0(P(0x5c4), 0x1d);
        func_020f33d8(P(0x3240), 4);
        func_020bfeb8(F(s32, 0xc94));
        func_021090d4(P(0x5c4));
        func_020f14a0(P(0xc90));
        func_020f31c8(P(0x3240), P(0xc90), 1);
        func_020f8188(P(0x38c), P(0xc90), 1);
        func_020d7910(P(0x3314), self, 1);
        func_020e02b4(P(0x3474));
        func_020c72a4(P(0x35c8), P(0xc90), 1, self);
        func_0211f97c(P(0x35f4), self, 1);
        func_02122988(P(0x35ec), self, 1);
        func_020e104c(P(0x3674));
        func_020c17e8((u32)data_022b6cc8);
        func_020afc7c();
        func_020a0810();
        func_0210c4b0(P(0x5c4));
        if (F(u8 *, 0x79c) != 0) {
            func_020f0b74(F(void *, 0x7c8), F(u8 *, 0x79c)[6] ^ 1, 0);
        }
        func_020c8f9c(&((u8 *)self)[0x35c8], self);
        int bgm = func_02118c60(self);
        int cur = func_020c0aa8();
        if (cur != 0x14 && cur != 0x15 && cur != 0x16 && cur != 0x17 && cur != 0x18 && cur != 0x19 &&
            cur != 0x1a && cur != 0x1b && cur != 0x1c && cur != 0x1d && cur != 0x1e && cur != 0x1f &&
            cur != 0x20 && cur != 0x21 && cur != 0x22 && cur != 0x23 && cur != 0x24 && cur != 0x25 &&
            cur != 0x2e && cur != 0x2f && cur != 0x26 && cur != 0x27 && cur != 0x28 && cur != 0x29 &&
            cur != 0x30 && bgm != cur) {
            if (cur == 0x21) {
                func_020c0a40(0);
            } else {
                func_020c08b8(0, 0);
            }
            func_020c0920();
            func_020c0828(bgm);
            func_020c0870(bgm, 0);
        }
        u8 *p = F(u8 *, 0x7a0);
        if (p[0x1d] / 5 * 4 <= p[3]) {
            func_020c0a78(0, -0x20);
        }
        return 0;
//@end

//@case 0x16
        int a1 = POP();
        int a2 = POP();
        int a3 = POP();
        int a4 = POP();
        switch (a4) {
        case 0:
            func_02109118(P(0x5c4), a3, a2);
            func_021072e4(P(0x5c4), a1, 0, 0);
            func_020ea1d4(P(0x5c4), F(s32, 0xc94));
            func_02004bc4(P(0x5d4), 1);
            break;
        case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07: case 0x08:
        case 0x09: case 0x0a: case 0x0b: case 0x0c: case 0x0d: case 0x0e: case 0x0f: case 0x10:
        case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
        case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d: case 0x1e: case 0x1f: case 0x20:
        case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
        case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30:
        case 0x31: case 0x32: case 0x33: {
            void *t1 = func_02118e2c(self, a4);
            func_020ea374(t1, a4, 1);
            func_020ea694(t1, 3);
            LD(u8, t1, 0x1d) = 2;
            func_02004bc4(PTR(t1, 0x10), 1);
            func_020ea24c(t1, a3, a2, F(s32, 0xc94));
            func_020ea5a0(t1, 0, a1);
            func_020f3440(P(0x3240), 1, a4);
            break;
        }
        }
        return 1;
//@end
