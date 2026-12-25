// H2 manual cases

//@proto
extern "C" {
extern char data_02174838[];
int Animal_FindNext(int kind, int a, int b, int start);
int func_020c7e34(void *p);
int func_020b92c4(Item *item);
void func_020ed06c(void *map);
int func_020c7db4(void *p, s8 *out);
int func_020a7280(s8 *out);
int func_020c0aa8(void);
int func_02118c60(void *self);
int func_020a0f58(int id);
int func_020c7ec0(void *p, int *out);
int func_020c9574(void *p, void *self, int n, int kind, int x, int y);
void func_020a7368(int *n, s8 *flag);
int func_020b9bc8(Item *item, int n);
void func_020b7fa0(void *p, void *item, int a, void *self, int b);
void *func_020bc0bc(int id);
}
/* 0x117: 0x18-byte position records at self+0x3804. */
struct H2Pos18 {
    s32 x;
    s32 y;
    u8 pad[0x10];
};
/* 0xd4, 0x12f: 1-bit flag in the low bit of a halfword (records of 4 bytes at GameData+0x61EC). */
struct H2Bit16 {
    u16 bit0 : 1;
    u16 rest : 15;
};
struct H2Rec4 {
    H2Bit16 f;
    u16 pad;
};
/* 0x9e: StateMachine::arg written as {4, {a1, 0, 0, 0}} (the payload's tail must be an array). */
struct H2S16 {
    int a;
    int b[3];
};
struct H2T20 {
    int kind;
    H2S16 s;
};
struct H2Self3690 {
    u8 pad[0x3690];
    H2T20 x;
};
/* 0xf3: 8-byte records at GameData+0x6170 indexed by id - 0x41 (7-bit field at +4, bits 4..10). */
struct H2Bits4_7 {
    u16 lo : 4;
    u16 val : 7;
    u16 hi : 5;
};
struct H2Rec8 {
    u32 w0;
    H2Bits4_7 f;
    u16 pad;
};
struct H2GD6170 {
    u8 pad[0x6170];
    H2Rec8 recs[1];
    H2Rec8 *Rec(int n) { return &recs[n - 0x41]; }
};
/* 0xf0: local HeapArray<u8> (vtable data_02174838), as ByteBuf in src/diary_0201072c.cpp. */
struct H2VtBase {
    void *vtable;
    ~H2VtBase() {}
};
struct H2ByteBuf : H2VtBase {
    int count;
    u8 *data;
    HeapArray<u8> *Arr() { return (HeapArray<u8> *)this; }
    H2ByteBuf(int n) {
        vtable = data_02174838;
        count = n;
        data = NULL;
        data = (u8 *)operator new[](n);
    }
    void Destroy() {
        vtable = data_02174838;
        if (!Arr()->Offset()) {
            operator delete[](data);
            count = 0;
        }
    }
};
/* 0x105: Item table; the declared size (6 items) steers the copy's scheduling. */
namespace h2v6 { extern "C" const Item data_02157c60[6]; }
/* 0x9a, 0x9e: element of the IArray at self+0x36AC (const At, vtable +0x20). */
struct H2Pair {
    s32 a;
    s32 b;
};
/* 0x10c: 6-byte record returned by func_020bc0bc. */
struct H2Rec6 {
    u16 h[3];
};
//@end

//@case 0x9f
        BOOL b = POP() != 0;
        func_020a5f3c(POP(), b);
        return 1;
//@end

//@case 0xb3
        void *p = F(void *, 0x79c);
        if (p != NULL) {
            PUSH(LD(u8, p, 6));
        } else {
            PUSH(0x55);
        }
        return 1;
//@end

//@case 0xd4
        u8 *gd = GD;
        PUSH(((H2Bit16 *)(gd + 0x61f0))->bit0 || ((H2Bit16 *)(gd + 0x61f4))->bit0);
        return 0;
//@end

//@case 0xe7
        PUSH(func_020c7e34(P(0x35c8)) || func_020a7300());
        return 0;
//@end

//@case 0xf2
        s8 v1;
        s8 v2;
        if (func_020c7db4(P(0x35c8), &v1)) {
            PUSH(v1);
            return 1;
        }
        if (func_020a7280(&v2)) {
            PUSH(v2);
            return 1;
        }
        PUSH(0);
        return 1;
//@end

//@case 0x105
        int a1 = POP();
        int a2 = POP();
        Item item = h2v6::data_02157c60[5];
        item.id = a2;
        item.variant = a1;
        PUSH(func_020b92c4(&item));
        return 1;
//@end

//@case 0x109
        int a1 = POP();
        int a2 = POP();
        int a3 = POP();
        Item item = {0};
        item.id = a3;
        item.variant = a2;
        PUSH(func_020b9bc8(&item, a1));
        return 1;
//@end

//@case 0x10c
        H2Rec6 rec = *(H2Rec6 *)func_020bc0bc(F(s32, 0xc94));
        if (rec.h[1] != 0) {
            Item item;
            item.id = rec.h[1];
            item.variant = rec.h[2];
            item.unk3 = 1;
            func_020b7fa0(PTR(GD, 0xfd0), &item, 0, self, 0);
            func_020b2af0(F(s32, 0xc94));
        }
        return 1;
//@end

//@case 0x112
        PUSH(F(u8, 0xc03) != 0);
        return 0;
//@end

//@case 0x117
        int a1 = POP();
        int a2 = POP();
        int a3 = POP();
        H2Pos18 *e = (H2Pos18 *)(P(4) + 0x3800) + a3;
        e->x = a2 << 8;
        e->y = a1 << 8;
        return 1;
//@end

//@case 0x118
        int a1 = POP();
        int a2 = POP();
        P(0x3810)[a2 * 0x18] = a1;
        return 1;
//@end

//@case 0x11c
        int a1 = POP();
        func_020a612c(POP(), a1);
        if (a1 != -1) {
            int s = F(s32, 0xc94);
            if (s >= 0x31 || s <= 0x33) {
                func_020ed06c(P(0xc90));
            }
        }
        return 0;
//@end

//@case 0x125
        u32 sum = 0;
        int i;
        for (i = 0; i < 0x3a; i++) {
            sum += func_020a2428(i);
            if (sum > 1000000000) {
                sum = 1000000000;
                break;
            }
        }
        PUSH(sum);
        return 1;
//@end

//@case 0x126
        u32 sum = 0;
        int i;
        for (i = 0; i < 0x112; i++) {
            sum += func_020997c8(i);
            if (sum > 1000000000) {
                sum = 1000000000;
                break;
            }
        }
        PUSH(sum);
        return 1;
//@end

//@case 0x58
        func_02118c60(self);
        int t = func_020c0aa8();
        if (t == 0x14 || t == 0x15 || t == 0x16 || t == 0x17 || t == 0x18 || t == 0x19 || t == 0x1a ||
            t == 0x1b || t == 0x1c || t == 0x1d || t == 0x1e || t == 0x1f || t == 0x20 || t == 0x21 ||
            t == 0x22 || t == 0x23 || t == 0x24 || t == 0x25 || t == 0x2e || t == 0x2f || t == 0x26 ||
            t == 0x27 || t == 0x28 || t == 0x29 || t == 0x30) {
            PUSH(t);
        } else {
            PUSH(func_02118c60(self));
        }
        return 0;
//@end

//@case 0x131
        u8 *rec = GD + 0x8e40;
        u8 v = LD(u16, rec, 6);
        LD(u16, rec, 6) = 0;
        if (LD(s32, rec, 0x10) == -1 && LD(s32, rec, 0x14) == -1) {
            PUSH(v);
        } else {
            PUSH(1);
        }
        return 1;
//@end

//@case 0x133
        int a1 = POP();
        if (F(s32, 0x368) == 0) {
            if (*(s16 *)func_020b0280() == 0x12b) {
                func_021221d0(2, a1);
            }
        }
        return 1;
//@end

//@case 0x136
        if (F(u8, 0xc09) == 1) {
            func_021090f0(P(0x5c4), 0x17);
        } else {
            func_021090f0(P(0x5c4), 0x16);
        }
        return 1;
//@end

//@case 0x137
        if (F(u8, 0xc09) == 1) {
            func_021090f0(P(0x5c4), 0x19);
        } else {
            func_021090f0(P(0x5c4), 0x18);
        }
        return 1;
//@end

//@case 0x9a
        PUSH(((const IArray<H2Pair> *)P(0x36ac))->At(0).b);
        return 0;
//@end

//@case 0x13c
        func_021090f0(P(0x5c4), F(u8, 0xc0b));
        func_0210910c(P(0x5c4), 0x22);
        if (F(u8, 0xc09) == 10 || F(u8, 0xc09) == 11) {
            func_02125de4(1, 0, 5, 1);
            func_02125de4(1, 0, 5, 0);
            int v = LD(s8, func_020ea090(P(0x5c4)), 5);
            func_021072e4(P(0x5c4), v, 0xb, 0);
        }
        return 1;
//@end

//@case 0x13d
        u8 x = F(u8, 0xc09);
        if (x == 0x10 || x == 0x13 || x == 0x11 || x == 0x14) {
            PUSH(1);
        } else {
            PUSH(0);
        }
        return 1;
//@end

//@case 0x12f
        BOOL r = TRUE;
        if (func_020a84a0(0)) {
            r = FALSE;
        }
        H2Rec4 *a = (H2Rec4 *)(GD + 0x61ec);
        if (a[0].f.bit0) {
            r = FALSE;
        }
        if (a[1].f.bit0) {
            r = FALSE;
        }
        if (a[2].f.bit0) {
            r = FALSE;
        }
        if (a[3].f.bit0) {
            r = FALSE;
        }
        if (a[4].f.bit0) {
            r = FALSE;
        }
        if (a[5].f.bit0) {
            r = FALSE;
        }
        if (a[12].f.bit0) {
            r = FALSE;
        }
        PUSH(r);
        return 1;
//@end

//@case 0xdd
        func_020d89bc(P(0x3314));
        int n = func_020a0f58(0xbf);
        if (n >= 100 && !GetEventFlag(0x62)) {
            ScriptMgr_RunScript(&self->vm, 0x62, 0, 0, 0, 0, 0, 0, 0);
        } else if (n >= 500 && !GetEventFlag(0x63)) {
            ScriptMgr_RunScript(&self->vm, 0x63, 0, 0, 0, 0, 0, 0, 0);
        } else if (n >= 750 && !GetEventFlag(0x64)) {
            ScriptMgr_RunScript(&self->vm, 0x64, 0, 0, 0, 0, 0, 0, 0);
        } else if (n >= 1000 && !GetEventFlag(0x65)) {
            ScriptMgr_RunScript(&self->vm, 0x65, 0, 0, 0, 0, 0, 0, 0);
        }
        return 1;
//@end

//@case 0x9e
        int a1 = POP();
        int v = ((const IArray<H2Pair> *)P(0x36ac))->At(0).b;
        H2S16 s = {0};
        s.a = a1;
        H2T20 t;
        t.kind = 4;
        t.s = s;
        ((H2Self3690 *)self)->x = t;
        StateMachine_Post1((StateMachine *)P(0x3680), 0xc, 0x40);
        PUSH(v);
        return 1;
//@end

//@case 0xf3
        int n;
        s8 flag;
        RefObj ref;
        int a1 = POP();
        if (a1 != 0) {
            AnimalRef_Init(&ref, func_020c7ec0(P(0x35c8), &n));
            int kind = AnimalRef_GetKind(&ref);
            int x = ref.Data()->v58();
            int y;
            if (kind == 1) {
                y = ref.Data()->v48();
            } else {
                y = 0;
            }
            PUSH(func_020c9574(&((u8 *)self)[0x35c8], self, n, kind, x, y));
            AnimalRef_Destroy(&ref);
        } else {
            func_020a7368(&n, &flag);
            PUSH(func_020c9574(P(0x35c8), self, n, flag != 0 ? 3 : 4, ((H2GD6170 *)GD)->Rec(n)->f.val, 0));
        }
        return 1;
//@end

//@case 0xf0
        H2ByteBuf buf(0x100);
        int pos = 0;
        int n = buf.Arr()->Size();
        memset(buf.Arr()->Begin(), LD(u8, data_0218c3d8, 0x99), n);
        int id = Animal_FindNext(5, -1, 2, 0x37);
        while (id != -1) {
            buf.data[pos] = 0xff;
            buf.data[pos + 1] = id - 12;
            pos += 2;
            buf.data[pos++] = 10;
            id = Animal_FindNext(5, -1, 2, id + 1);
        }
        sprintf((char *)buf.data + pos, (const char *)data_0218c654);
        SendMsg((StateMachine *)P(0x3680), TextMsg((const char *)&buf.Arr()->At(0), 2, 1, 1));
        buf.Destroy();
        return 1;
//@end
