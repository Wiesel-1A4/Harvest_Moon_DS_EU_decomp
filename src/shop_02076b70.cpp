// Shop state 0x47 (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/data_table.h"

/*
 * State 0x47 (vtable vtbl_Shop47): goods with unkC set are bought with a quantity
 * (ListCursor_UpdateQuantity), the others directly.
 */
struct Shop47 : TalkScreenState {
    u8 started;              /* 0x2510 */
    u8 active;               /* 0x2511: set by every update until leaving */
    u8 fading;               /* 0x2512: fade-out started (vfunc18) */
    u8 pad2513[5];
    ConsObj cells2518;   /* 0x2518: cons_obj entry 0 */
    UiButton button2524;     /* 0x2524 */
    u8 leaving;              /* 0x2564 */
    u8 pad2565[3];
    UiButton cursor;         /* 0x2568 */
    ShopStock stock;         /* 0x25A8 */
    Array<u8, 92> buf;       /* 0x25CC: item name text (_Z12Item_GetNamePK4ItemPc) */
    IconSpriteView icons[0x12]; /* 0x262C: item icons of the entries */
    TextWindow window;       /* 0x2824 */
    TextRenderer text;       /* 0x2DFC */
    int nextState;           /* 0x2E2C */
    int leaveState;          /* 0x2E30 */
};

SHOP_ASSERT_OFFSET(Shop47, cells2518, 0x2518);
SHOP_ASSERT_OFFSET(Shop47, stock, 0x25A8);
SHOP_ASSERT_OFFSET(Shop47, icons, 0x262C);
SHOP_ASSERT_OFFSET(Shop47, window, 0x2824);
SHOP_ASSERT_OFFSET(Shop47, leaveState, 0x2E30);

extern "C" {
extern char vtbl_ArrayU8_92[];
struct Shop47Data { u8 unk0[0xF4]; ShopEntry items[1]; };
extern const Shop47Data s_ShopState47_ShopState47_0;
extern const ShopEntry s_Goods_VestaFarm[];
extern const char s_Txt_ShopState47_ShopState47_0[];

extern char vtbl_Shop47[];        /* vtable */
extern const char s_Txt_Shop47_DrawMoney_0[];  /* "%10dG" */
extern ShopEntry g_Shop47EntriesShown[];   /* the entries shown (.bss) */
void TextWindow_Update(TextWindow *self, int a1);
void Shop_CalcBuyLimits(ShopStock *self, int icon, int variant, u32 price, int a4);
int ListCursor_UpdateQuantity(ListCursor *self, TextWindow *window, TextRenderer *renderer, int unused, u8 max, u8 redraw);
int Shop47_Buy(Shop47 *self, ShopScene *scene, const ShopEntry *e);

/* Redraws the player's money (not in language 0). */
static inline void Shop47_DrawMoney(Shop47 *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, (g_VramFreeOffset >> 5) + 0x20, &self->screen, 0x12, 1, s_Txt_Shop47_DrawMoney_0,
                      g_GameData->money);
    }
    TextRenderer_UseArea1(&self->text);
}


}  // extern "C"
struct TalkArg47 : TalkArg {
    TalkArg47() {
        unk0 = 1;
        sub = TalkArgSub(0xf, -1, 0xf, -1, 0, 0, 0x11);
    }
};

struct ShopBase47 {
    void *vtable;
    u8 rest[0x250C];

    ShopBase47(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x47, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop47;
    }
};

struct ShopCells47 {
    ConsObj obj;
    ShopCells47() { ConsObj_Construct(&obj); }
};

struct ShopCloseButton47 {
    u8 raw[0x40];
    ShopCloseButton47() {
        UiButton *p = (UiButton *)this;
        shopctor::UiButtonSprite_Construct(p);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = 0;
        p->touch.y = 0;
        p->touch.w = 0;
        p->touch.h = 0;
        p->touch.state = 0;
        *(void **)this = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)this = (_ZTV13UiTouchButton + 0x8);
        p->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    }
};

struct ShopCursorButton47 {
    u8 raw[0x40];
    ShopCursorButton47() {
        UiButton *p = (UiButton *)this;
        shopctor::UiButtonSprite_ConstructAt(p, 0, 0, 0, 0, 0);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = -16;
        p->touch.y = -4;
        p->touch.w = 16;
        p->touch.h = 16;
        p->touch.state = 0;
        *(void **)p = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
};

struct ShopNameBuf47 {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf47() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw47 { u32 raw[7]; };
struct ShopIcons47 {
    IconRaw47 icons[0x12];
    ~ShopIcons47() {}
    ShopIcons47() { __cxa_vec_ctor(icons, 0x12, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow47 {
    u8 raw[0x5D8];
    ShopWindow47() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText47 {
    u8 raw[0x30];
    ShopText47() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState47 : public ShopBase47 {
public:
    u8 started;
    u8 active;
    u8 fading;
    u8 pad2513[5];
    ShopCells47 cells2518;
    ShopCloseButton47 button2524;
    u8 leaving;
    u8 pad2565[3];
    ShopCursorButton47 cursor;
    ShopStock stock;
    ShopNameBuf47 buf;
    ShopIcons47 icons;
    ShopWindow47 window;
    ShopText47 text;
    int nextState;
    int leaveState;

    ShopState47(StateMachine *owner, int next);
};

SHOP_ASSERT_OFFSET(ShopState47, icons, 0x262C);
SHOP_ASSERT_OFFSET(ShopState47, nextState, 0x2E2C);

#define S ((Shop47 *)this)
// 0x02076b70
ShopState47::ShopState47(StateMachine *owner, int next)
    : ShopBase47(owner, TalkArg47()), nextState(next) {
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&S->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&S->window, &S->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&S->window, 0x10, 0);
    u32 chr2 = (g_VramFreeOffset >> 5) + 0x20;
    TextRenderer_SetArea0Chr(&S->text, chr2);
    TextRenderer_UseArea0(&S->text);
    if (g_GameData->language) {
        TextRenderer_Print(&S->text, &S->screen, 0x12, 1, s_Txt_Shop47_DrawMoney_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&S->text, chr2);
    TextRenderer_UseArea1(&S->text);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    s8 y = 0;
    const ShopEntry *p;
    s8 icon = 0;
    s8 n = 0;
    if (s_ShopState47_ShopState47_0.items[0].text != -1) {
        p = s_Goods_VestaFarm;
        do {
            if (!Shop_IsGoodsAvailable(&S->stock, p->item)) {
                y -= 2;
            } else {
                if (p->icon.id != -1) {
                    TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState47_ShopState47_0, p->price);
                    Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], p->icon.id, 0, icon * 4 + 0x20, icon, 1);
                    S->icons[icon].pos.x = 0x2000;
                    S->icons[icon].pos.y = (y * 8 + 8) << 8;
                    S->icons[icon].pos.unkC = 3;
                    ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                    TextWindow_AddItem(&S->window, (IconSpriteView *)&icons.icons[icon]);
                    icon++;
                } else {
                    TextRenderer_Print(&S->text, &S->window, 3, y, ConsMsg_Get(&msg, p->text + 0x200));
                    TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState47_ShopState47_0, p->price);
                }
                g_Shop47EntriesShown[n] = *p;
                n++;
            }
            y += 2;
            p++;
        } while (p->text != -1);
    }
    TextWindow_SetRows(&S->window, n * 2);
    ListCursor_Init(&S->stock.cursor, &S->cursor, 2, 5, n);
    ConsObj_Load(&S->cells2518, 0, 1, 1, 1);
    CellSprite_LoadCells(&S->button2524, &S->cells2518, 4);
    S->button2524.pos.x = 0x1000;
    S->button2524.pos.y = 0x1000;
    S->button2524.touch.x = -16;
    S->button2524.touch.y = -12;
    S->button2524.touch.w = 0x20;
    S->button2524.touch.h = 0x18;
    S->leaving = 0;
    ListCursor_SetChr(&S->stock.cursor, g_VramFreeOffset >> 5);
    S->started = 0;
    Fade_Start(1, 1, 1);
    S->active = 0;
    S->fading = 0;
}
#undef S
extern "C" {

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop47_Destroy(Shop47 *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 0x12, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->cells2518.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* D1 */
// 0x0207718c
Shop47 *Shop47_Dtor(Shop47 *self) {
    Shop47_Destroy(self);
    return self;
}

/* D0 */
// 0x02077250
Shop47 *Shop47_DeletingDtor(Shop47 *self) {
    Shop47_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * Update: shows the name of the entry under the cursor once (and computes its limits), leaves
 * (script 0x3C4) when the list returns -1; a chosen entry with unkC set needs the money (else
 * script 0x3C5) and room (else script 0x3C6) and a quantity, the others are bought directly.
 */
// 0x0207731c
int Shop47_Update(Shop47 *self, ShopScene *scene) {
    if (TalkScreenMain_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (ScriptRunner_IsRunning(&scene->runner)) {
        return 0;
    }
    self->active = 1;
    TextWindow_Update(&self->window, 1);
    int idx;
    s8 sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        if (g_Shop47EntriesShown[idx].icon.id != -1) {
            Item it;
            it.id = g_Shop47EntriesShown[idx].icon.id;
            it.variant = g_Shop47EntriesShown[idx].icon.variant;
            it.unk3 = 1;
            if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
            }
        }
        Shop_CalcBuyLimits(&self->stock, g_Shop47EntriesShown[idx].icon.id, g_Shop47EntriesShown[idx].icon.variant,
                      g_Shop47EntriesShown[idx].price, 0);
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x3c4);
        return 1;
    }
    if (sel != -1) {
        if (g_Shop47EntriesShown[sel].unkC != 0) {
            if (!Shop_CanAfford(&self->stock, g_Shop47EntriesShown[sel].price)) {
                Shop_RunScript(scene, 0x3c5);
                self->stock.cursor.selected = -1;
            } else if (self->stock.maxCount == 0) {
                Shop_RunScript(scene, 0x3c6);
                self->stock.cursor.selected = -1;
            } else if (ListCursor_UpdateQuantity(&self->stock.cursor, &self->window, &self->text, g_Shop47EntriesShown[sel].icon.id,
                                     self->stock.maxCount, 1)) {
                Shop47_Buy(self, scene, &g_Shop47EntriesShown[sel]);
                Shop47_DrawMoney(self);
            } else if (self->stock.cursor.selected == -1) {
                Shop_RunScript(scene, 0x3c0);
            }
        } else {
            Shop47_Buy(self, scene, &g_Shop47EntriesShown[sel]);
            Shop47_DrawMoney(self);
            self->stock.cursor.selected = -1;
        }
    }
    return 0;
}

/* Draw */
// 0x020777a0
void Shop47_Draw(Shop47 *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x020777d4
void Shop47_LoadVram(Shop47 *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x020777f0
void Shop47_Leave(Shop47 *self, ShopScene *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->leaving && self->active) {
        if (!self->fading) {
            Fade_Start(6, 1, 1);
            Fade_Start(6, 1, 0);
            self->fading = 1;
        } else {
            StateArg arg;
            arg.unk0 = 0;
            StateMachine_ChangeState(self->owner, self->leaveState, &arg, 0);
            return;
        }
    }
    TalkScreenMain_PostVBlank(self, scene);
}

/* Buys entry `e`: needs the money (else script 0x3C5), buys through Shop_Buy (result script). */
// 0x0207789c
int Shop47_Buy(Shop47 *self, ShopScene *scene, const ShopEntry *e) {
    Item item;
    item.id = e->icon.id;
    item.variant = 0;
    item.unk3 = 0;
    if (e->price > g_GameData->money) {
        Shop_RunScript(scene, 0x3c5);
        return 1;
    }
    item.unk3 = self->stock.cursor.tens * 10 + self->stock.cursor.ones;
    Shop_ApplyPurchase(&self->stock, e->item);
    switch (Shop_Buy(&self->stock, item, e->price, 0)) {
    case 0:
        break;
    case 1:
        Shop_RunScript(scene, 0x3c3);
        break;
    case 2:
        Shop_RunScript(scene, 0x3c3);
        break;
    case 3:
        Shop_RunScript(scene, 0x3c3);
        break;
    case 4:
        Shop_RunScript(scene, 0x3c3);
        break;
    case 5:
        Shop_RunScript(scene, 0x3c3);
        break;
    case 6:
        Shop_RunScript(scene, 0x3c3);
        break;
    case 7:
        Shop_RunScript(scene, 0x3c2);
        break;
    case 8:
        Shop_RunScript(scene, 0x3c1);
        break;
    case 9:
        Shop_RunScript(scene, 0x3c6);
        break;
    }
    self->stock.cursor.unk18 = 0;
    return 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Shop47_Dtor(void);
void Shop47_DeletingDtor(void);
void Shop47_Update(void);
void TalkScreenMain_Draw(void);
void Shop47_Draw(void);
void Shop47_LoadVram(void);
void Shop47_Leave(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void TalkState_OnMessage(void);
void ArrayU8x92_Dtor(void);
void ArrayU8x92_DeletingDtor(void);
void _ZN5ArrayIhLi92EE5BeginEv(void);
void _ZNK5ArrayIhLi92EE5BeginEv(void);
void _ZN5ArrayIhLi92EE3EndEv(void);
void _ZNK5ArrayIhLi92EE3EndEv(void);
void _ZNK5ArrayIhLi92EE4SizeEv(void);
void _ZN5ArrayIhLi92EE2AtEi(void);
void _ZNK5ArrayIhLi92EE2AtEi(void);
void _ZNK5ArrayIhLi92EE6OffsetEv(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void ConsMsg_Dtor(void);
void ConsMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
void HeapArrayU8_Dtor(void);
void HeapArrayU8_DeletingDtor(void);
void HeapArrayU8_Begin(void);
void HeapArrayU8_BeginConst(void);
void HeapArrayU8_End(void);
void HeapArrayU8_EndConst(void);
void HeapArrayU8_Size(void);
void HeapArrayU8_At(void);
void HeapArrayU8_AtConst(void);
void HeapArrayU8_Offset(void);
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
void HeapArrayU16_Dtor(void);
void HeapArrayU16_DeletingDtor(void);
void _ZN9HeapArrayItE5BeginEv(void);
void _ZNK9HeapArrayItE5BeginEv(void);
void _ZN9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE4SizeEv(void);
void _ZN9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE6OffsetEv(void);
#pragma explicit_zero_data on
extern const MenuTemplates s_ShopState47_ShopState47_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_VestaFarm[] = {
    {  0, { 199, 0 }, 1,  120, 10 },
    {  1, { 200, 0 }, 1,  150, 11 },
    {  2, { 201, 0 }, 1,  200, 12 },
    {  3, { 202, 0 }, 1,  150, 13 },
    {  4, { 204, 0 }, 1,  200, 14 },
    {  5, { 205, 0 }, 1,  300, 15 },
    {  6, { 206, 0 }, 1,  150, 16 },
    {  7, { 207, 0 }, 1,  500, 17 },
    {  8, { 209, 0 }, 1,  120, 18 },
    {  9, { 210, 0 }, 1,  300, 19 },
    { 10, { 211, 0 }, 1,  300, 20 },
    { 11, { 212, 0 }, 1,  200, 21 },
    { 12, { 219, 0 }, 1, 3000, -1 },
    { 13, { 220, 0 }, 1, 2500, -1 },
    { 14, { 221, 0 }, 1, 2800, -1 },
    { 15, { 222, 0 }, 1, 1500, -1 },
    { 16, { 223, 0 }, 1, 2700, -1 },
    { 17, { 224, 0 }, 1, 3000, 22 },
    { -1, { -1, 0 },  0,    0, -1 },
};
u32 data_02187100[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Shop47[] = {
    (void *)Shop47_Dtor, (void *)Shop47_DeletingDtor, (void *)Shop47_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop47_Draw, (void *)Shop47_LoadVram,
    (void *)Shop47_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, (void *)ArrayU8x92_Dtor, (void *)ArrayU8x92_DeletingDtor,
    (void *)_ZN5ArrayIhLi92EE5BeginEv, (void *)_ZNK5ArrayIhLi92EE5BeginEv, (void *)_ZN5ArrayIhLi92EE3EndEv,
    (void *)_ZNK5ArrayIhLi92EE3EndEv, (void *)_ZNK5ArrayIhLi92EE4SizeEv, (void *)_ZN5ArrayIhLi92EE2AtEi,
    (void *)_ZNK5ArrayIhLi92EE2AtEi, (void *)_ZNK5ArrayIhLi92EE6OffsetEv, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor, NULL,
    NULL, (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev,
    (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev,
    NULL, NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev,
    (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL, NULL,
    (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev, NULL,
    NULL, (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor,
    (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End,
    (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At,
    (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset, NULL,
    NULL, (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor,
    (void *)_ZN9HeapArrayItE5BeginEv, (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE6OffsetEv,
};
char s_Txt_Shop47_DrawMoney_0[] = "%10dG";
char s_Txt_ShopState47_ShopState47_0[] = "%6dG";
u32 g_Shop47EntriesShown[1];
u32 data_021c0174[1];
u32 data_021c0178[1];
u32 data_021c017c[1];
u32 data_021c0180[152];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
