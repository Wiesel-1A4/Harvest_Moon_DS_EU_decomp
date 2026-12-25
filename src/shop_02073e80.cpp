// Shop state 0x45 (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/data_table.h"

/*
 * State 0x45 (vtable vtbl_Shop45), reached from the telephone menu (Saibara): entries 0..5 and
 * 10..15 only run a script; the others are items with an icon, bought through Shop_Buy.
 */
struct Shop45 : TalkScreenState {
    u8 started;             /* 0x2510: first update done (script 0x402 started) */
    u8 active;              /* 0x2511: set by every update until leaving */
    u8 fading;              /* 0x2512: fade-out started (vfunc18) */
    u8 pad2513;
    ConsObj cells2514;  /* 0x2514: cons_obj entry 0 */
    UiButton button2520;    /* 0x2520 */
    u8 leaving;             /* 0x2560 */
    u8 pad2561[3];
    UiButton cursor;        /* 0x2564 */
    ShopStock stock;          /* 0x25A4 */
    Array<u8, 92> buf;      /* 0x25C8: item name text (_Z12Item_GetNamePK4ItemPc) */
    IconSpriteView icons[10];  /* 0x2628: item icons of the entries */
    TextWindow window;      /* 0x2740 */
    TextRenderer text;      /* 0x2D18 */
    int nextState;          /* 0x2D48 */
    int leaveState;         /* 0x2D4C: 0x41 (telephone menu) */
};

SHOP_ASSERT_OFFSET(Shop45, icons, 0x2628);
SHOP_ASSERT_OFFSET(Shop45, window, 0x2740);
SHOP_ASSERT_OFFSET(Shop45, text, 0x2D18);
SHOP_ASSERT_OFFSET(Shop45, leaveState, 0x2D4C);

/* Static data of this TU (.rodata at s_ShopState45_ShopState45_0): the item table at +0xF4. */
struct Shop45Data {
    u8 unk0[0xF4];
    ShopEntry items[1];  /* 0xF4 (s_Goods_Blacksmith) */
};

extern "C" {

extern Shop45Data s_ShopState45_ShopState45_0;
extern ShopEntry s_Goods_Blacksmith[];  /* = s_ShopState45_ShopState45_0.items (not const: entry fields are reloaded after calls) */
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_ArrayU8_92[];
extern char vtbl_Shop45[];
extern const char s_Txt_ShopState45_ShopState45_0[];  /* "%10dG" */
extern const char s_Txt_ShopState45_ShopState45_1[];  /* "%6dG" */
extern ShopEntry g_Shop45EntriesShown[];    /* the entries shown (.bss) */
void TextWindow_Update(TextWindow *self, int a1);
void Shop_CalcBuyLimits(ShopStock *self, int icon, int variant, u32 price, int a4);
int Shop45_Buy(Shop45 *self, ShopScene *scene, const ShopEntry *e);

/* Shows an icon sprite. */
static inline void Shop45_ShowIcon(IconSpriteView *icon) {
    UiPos_SetVisible(&icon->pos, 1);
}


}  // extern "C"
struct TalkArg45 : TalkArg {
    TalkArg45() {
        unk0 = 1;
        sub = TalkArgSub(0x2c, -1, 0x2c, -1, 0, 0, 0x30);
    }
};

struct ShopBase45 {
    void *vtable;
    u8 rest[0x250C];

    ShopBase45(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x45, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop45;
    }
};

struct ShopCells45 {
    ConsObj obj;
    ShopCells45() { ConsObj_Construct(&obj); }
};

struct ShopCloseButton45 {
    u8 raw[0x40];
    ShopCloseButton45() {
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

struct ShopCursorButton45 {
    u8 raw[0x40];
    ShopCursorButton45() {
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

struct ShopNameBuf45 {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf45() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw45 { u32 raw[7]; };
struct ShopIcons45 {
    IconRaw45 icons[10];
    ~ShopIcons45() {}
    ShopIcons45() { __cxa_vec_ctor(icons, 10, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow45 {
    u8 raw[0x5D8];
    ShopWindow45() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText45 {
    u8 raw[0x30];
    ShopText45() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState45 : public ShopBase45 {
public:
    u8 started;
    u8 active;
    u8 fading;
    u8 pad2513;
    ShopCells45 cells2514;
    ShopCloseButton45 button2520;
    u8 leaving;
    u8 pad2561[3];
    ShopCursorButton45 cursor;
    ShopStock stock;
    ShopNameBuf45 buf;
    ShopIcons45 icons;
    ShopWindow45 window;
    ShopText45 text;
    int nextState;
    int leaveState;

    ShopState45(StateMachine *owner);
};

SHOP_ASSERT_OFFSET(ShopState45, icons, 0x2628);
SHOP_ASSERT_OFFSET(ShopState45, text, 0x2D18);
SHOP_ASSERT_OFFSET(ShopState45, leaveState, 0x2D4C);

#define S ((Shop45 *)this)
// 0x02073e80
ShopState45::ShopState45(StateMachine *owner) : ShopBase45(owner, TalkArg45()) {
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&S->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&S->window, &S->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&S->window, 0x10, 0);
    u32 chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&S->text, chr);
    TextRenderer_UseArea0(&S->text);
    TextRenderer_Print(&S->text, &S->screen, 0x12, 1, s_Txt_ShopState45_ShopState45_0, g_GameData->money);
    TextRenderer_SetArea1Chr(&S->text, chr);
    TextRenderer_UseArea1(&S->text);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    int y = 0;
    u8 i = 0;
    u8 icon = 0;
    u8 n = 0;
    if (s_ShopState45_ShopState45_0.items[0].text != -1) {
        do {
            if (!Shop_IsGoodsAvailable(&S->stock, s_Goods_Blacksmith[i].item)) {
                y = (u8)(y - 2);
            } else {
                if (s_Goods_Blacksmith[i].icon.id != -1) {
                    if (s_Goods_Blacksmith[i].icon.id != 0xc && s_Goods_Blacksmith[i].icon.id != 7 && s_Goods_Blacksmith[i].icon.id != 6 &&
                        s_Goods_Blacksmith[i].icon.id != 0xa) {
                        TextRenderer_Print(&S->text, &S->window, 6, y, ConsMsg_Get(&msg, s_Goods_Blacksmith[i].text + 0x1de));
                    } else {
                        TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState45_ShopState45_1, s_Goods_Blacksmith[i].price);
                    }
                    Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], s_Goods_Blacksmith[i].icon.id, 0, icon * 4 + 0x20, icon, 1);
                    S->icons[icon].pos.x = 0x2000;
                    S->icons[icon].pos.y = (y * 8 + 8) << 8;
                    S->icons[icon].pos.unkC = 3;
                    ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                    TextWindow_AddItem(&S->window, (IconSpriteView *)&icons.icons[icon]);
                    icon++;
                } else {
                    TextRenderer_Print(&S->text, &S->window, 3, y, ConsMsg_Get(&msg, s_Goods_Blacksmith[i].text + 0x1de));
                }
                g_Shop45EntriesShown[n] = s_Goods_Blacksmith[i];
                n++;
            }
            y = (u8)(y + 2);
            i++;
        } while (s_Goods_Blacksmith[i].text != -1);
    }
    TextWindow_SetRows(&S->window, n * 2);
    ListCursor_Init(&S->stock.cursor, &S->cursor, 2, 5, n);
    ConsObj_Load(&S->cells2514, 0, 1, 1, 1);
    CellSprite_LoadCells(&S->button2520, &S->cells2514, 4);
    S->button2520.pos.x = 0x1000;
    S->button2520.pos.y = 0x1000;
    S->button2520.touch.x = -16;
    S->button2520.touch.y = -12;
    S->button2520.touch.w = 0x20;
    S->button2520.touch.h = 0x18;
    leaving = 0;
    started = 0;
    Fade_Start(1, 1, 1);
    active = 0;
    fading = 0;
    leaveState = 0x41;
}
#undef S
extern "C" {

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop45_Destroy(Shop45 *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 10, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->cells2514.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* D1 */
// 0x0207446c
Shop45 *Shop45_Dtor(Shop45 *self) {
    Shop45_Destroy(self);
    return self;
}

/* D0 */
// 0x02074528
Shop45 *Shop45_DeletingDtor(Shop45 *self) {
    Shop45_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Redraws the player's money (not in language 0). */
static inline void Shop45_DrawMoney(Shop45 *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, (g_VramFreeOffset >> 5) + 0x20, &self->screen, 0x12, 1, s_Txt_ShopState45_ShopState45_0,
                      g_GameData->money);
    }
    TextRenderer_UseArea1(&self->text);
}

/*
 * Update: starts script 0x402 in the first frame, shows the name of the entry under the cursor
 * once, leaves (script 0x3FF) when the list returns -1, buys the chosen entry.
 */
// 0x020745ec
int Shop45_Update(Shop45 *self, ShopScene *scene) {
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
    Shop45_DrawMoney(self);
    if (!self->started) {
        Shop_RunScript(scene, 0x402);
        self->started = 1;
        return 0;
    }
    TextWindow_Update(&self->window, 0);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    int idx;
    s8 sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        int item = g_Shop45EntriesShown[idx].icon.id;
        if (item != -1) {
            if (item == 0xc || item == 7 || item == 6 || item == 0xa) {
                Item it;
                it.id = item;
                it.variant = g_Shop45EntriesShown[idx].icon.variant;
                it.unk3 = 1;
                if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                    StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
                }
            } else {
                StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&msg, g_Shop45EntriesShown[idx].text + 0x1de), 0, 0, 0);
            }
        } else {
            StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&msg, g_Shop45EntriesShown[idx].text + 0x1de), 0, 0, 0);
        }
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x3ff);
        return 1;
    }
    if (sel != -1) {
        Shop45_Buy(self, scene, &g_Shop45EntriesShown[sel]);
        Shop45_DrawMoney(self);
        self->stock.cursor.selected = -1;
    }
    return 0;
}

/* Draw */
// 0x02074a80
void Shop45_Draw(Shop45 *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x02074ab0
void Shop45_LoadVram(Shop45 *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x02074ac8
void Shop45_Leave(Shop45 *self, ShopScene *scene) {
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

/*
 * Buys entry `e`: entries 0..5 and 10..15 only run their script; otherwise checks the money,
 * buys the item (Shop_Buy, result script) and rebuilds the list.
 */
// 0x02074b74
int Shop45_Buy(Shop45 *self, ShopScene *scene, const ShopEntry *e) {
    Item item;
    item.id = e->icon.id;
    item.variant = 0;
    item.unk3 = 0;
    if (e->text == 0) {
        Shop_RunScript(scene, 0x3fc);
        return 1;
    }
    if (e->text == 1) {
        Shop_RunScript(scene, 0x3fd);
        return 1;
    }
    if (e->text == 2) {
        Shop_RunScript(scene, 0x3f9);
        return 1;
    }
    if (e->text == 3) {
        Shop_RunScript(scene, 0x3fb);
        return 1;
    }
    if (e->text == 4) {
        Shop_RunScript(scene, 0x3fe);
        return 1;
    }
    if (e->text == 5) {
        Shop_RunScript(scene, 0x3fa);
        return 1;
    }
    if (e->text == 10) {
        Shop_RunScript(scene, 0x3f5);
        return 1;
    }
    if (e->text == 11) {
        Shop_RunScript(scene, 0x3f1);
        return 1;
    }
    if (e->text == 12) {
        Shop_RunScript(scene, 0x3f8);
        return 1;
    }
    if (e->text == 13) {
        Shop_RunScript(scene, 0x3f7);
        return 1;
    }
    if (e->text == 14) {
        Shop_RunScript(scene, 0x3f6);
        return 1;
    }
    if (e->text == 15) {
        Shop_RunScript(scene, 0x3f0);
        return 1;
    }
    if (e->price > g_GameData->money) {
        Shop_RunScript(scene, 0x400);
        return 1;
    }
    Shop_CalcBuyLimits(&self->stock, item.id, item.variant, e->price, 0);
    item.unk3 = self->stock.cursor.tens * 10 + self->stock.cursor.ones;
    Shop_ApplyPurchase(&self->stock, e->item);
    switch (Shop_Buy(&self->stock, item, e->price, 0)) {
    case 0:
        break;
    case 1:
        Shop_RunScript(scene, 0x3f2);
        break;
    case 2:
        Shop_RunScript(scene, 0x3f2);
        break;
    case 3:
        Shop_RunScript(scene, 0x3f4);
        break;
    case 4:
        Shop_RunScript(scene, 0x3f2);
        break;
    case 5:
        Shop_RunScript(scene, 0x3f2);
        break;
    case 6:
        Shop_RunScript(scene, 0x3f2);
        break;
    case 7:
        Shop_RunScript(scene, 0x3f3);
        break;
    case 8:
        Shop_RunScript(scene, 0x3f2);
        break;
    case 9:
        Shop_RunScript(scene, 0x401);
        break;
    }
    self->stock.cursor.unk18 = 0;
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&self->window, &self->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    u32 chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&self->text, chr);
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language != 1) {
        TextRenderer_Print(&self->text, &self->screen, 0x12, 1, s_Txt_ShopState45_ShopState45_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&self->text, chr);
    TextRenderer_UseArea1(&self->text);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    int y = 0;  /* int with u8 updates: a u8 y is merged into the CSE temp of its (int) conversion */
    u8 i = 0;
    u8 icon = 0;
    u8 n = 0;
    if (s_ShopState45_ShopState45_0.items[0].text != -1) {
        do {
            IconSpriteView *ic;
            if (!Shop_IsGoodsAvailable(&self->stock, s_Goods_Blacksmith[i].item)) {
                y = (u8)(y - 2);
            } else {
                if (s_Goods_Blacksmith[i].icon.id != -1) {
                    if (s_Goods_Blacksmith[i].icon.id != 0xc && s_Goods_Blacksmith[i].icon.id != 7 && s_Goods_Blacksmith[i].icon.id != 6 && s_Goods_Blacksmith[i].icon.id != 0xa) {
                        TextRenderer_Print(&self->text, &self->window, 6, y, ConsMsg_Get(&msg, s_Goods_Blacksmith[i].text + 0x1de));
                    } else {
                        TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_ShopState45_ShopState45_1, s_Goods_Blacksmith[i].price);
                    }
                    ic = &self->icons[icon];
                    Icon_LoadGraphic(ic, s_Goods_Blacksmith[i].icon.id, 0, icon * 4 + 0x20, icon, 1);
                    self->icons[icon].pos.x = 0x2000;
                    self->icons[icon].pos.y = (y * 8 + 8) << 8;
                    self->icons[icon].pos.unkC = 3;
                    ic->SetVisible(1);
                    TextWindow_AddItem(&self->window, ic);
                    icon++;
                } else {
                    TextRenderer_Print(&self->text, &self->window, 3, y, ConsMsg_Get(&msg, s_Goods_Blacksmith[i].text + 0x1de));
                }
                g_Shop45EntriesShown[n] = s_Goods_Blacksmith[i];
                n++;
            }
            y = (u8)(y + 2);
            i++;
        } while (s_Goods_Blacksmith[i].text != -1);
    }
    TextWindow_ScrollTo(&self->window, 0);
    TextWindow_SetRows(&self->window, n * 2);
    ListCursor_Init(&self->stock.cursor, &self->cursor, 2, 5, n);
    return 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Shop45_Dtor(void);
void Shop45_DeletingDtor(void);
void Shop45_Update(void);
void TalkScreenMain_Draw(void);
void Shop45_Draw(void);
void Shop45_LoadVram(void);
void Shop45_Leave(void);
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
extern const MenuTemplates s_ShopState45_ShopState45_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_Blacksmith[] = {
    {  0, { 3, 0 },  0,    0,  -1 },
    {  1, { 4, 0 },  0,    0,  -1 },
    {  2, { 0, 0 },  0,    0,  -1 },
    {  3, { 2, 0 },  0,    0,  -1 },
    {  4, { 5, 0 },  0,    0,  -1 },
    {  5, { 1, 0 },  0,    0, 121 },
    {  6, { 12, 0 }, 0,  800,   7 },
    {  7, { 7, 0 },  0, 2000,   8 },
    {  8, { 6, 0 },  0, 1800,   9 },
    {  9, { 10, 0 }, 0,  500,   6 },
    { 10, { -1, 0 }, 0,    0,  27 },
    { 11, { -1, 0 }, 0,    0,  28 },
    { 12, { -1, 0 }, 0,    0,  29 },
    { 13, { -1, 0 }, 0,    0,  30 },
    { 14, { -1, 0 }, 0,    0,  31 },
    { 15, { -1, 0 }, 0,    0,  32 },
    { -1, { -1, 0 }, 0,    0,  -1 },
};
u32 data_02186e00[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Shop45[] = {
    (void *)Shop45_Dtor, (void *)Shop45_DeletingDtor, (void *)Shop45_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop45_Draw, (void *)Shop45_LoadVram,
    (void *)Shop45_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_ShopState45_ShopState45_0[] = "%10dG";
char s_Txt_ShopState45_ShopState45_1[] = "%6dG";
u32 g_Shop45EntriesShown[1];
u32 data_021bfe44[1];
u32 data_021bfe48[94];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
