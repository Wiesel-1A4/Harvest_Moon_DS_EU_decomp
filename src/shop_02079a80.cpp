// Shop state 0x4A (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/data_table.h"

/* State 0x4A (vtable vtbl_Shop4A): goods 0x21 is named by its variant (message block of msg). */
struct Shop4A : TalkScreenState {
    u8 started;              /* 0x2510: first update done */
    u8 active;               /* 0x2511: set by every update until leaving */
    u8 fading;               /* 0x2512: fade-out started (vfunc18) */
    u8 pad2513;
    ConsMsgObj msg;          /* 0x2514 */
    ConsObj cells251C;   /* 0x251C: cons_obj entry 0 */
    UiButton button2528;     /* 0x2528 */
    u8 leaving;              /* 0x2568 */
    u8 pad2569[3];
    UiButton cursor;         /* 0x256C */
    ShopStock stock;         /* 0x25AC */
    Array<u8, 92> buf;       /* 0x25D0: item name text (_Z12Item_GetNamePK4ItemPc) */
    IconSpriteView icons[0x28]; /* 0x2630: item icons of the entries */
    TextWindow window;       /* 0x2A90 */
    TextRenderer text;       /* 0x3068 */
    int nextState;           /* 0x3098 */
    int leaveState;          /* 0x309C */
};

SHOP_ASSERT_OFFSET(Shop4A, msg, 0x2514);
SHOP_ASSERT_OFFSET(Shop4A, stock, 0x25AC);
SHOP_ASSERT_OFFSET(Shop4A, icons, 0x2630);
SHOP_ASSERT_OFFSET(Shop4A, window, 0x2A90);
SHOP_ASSERT_OFFSET(Shop4A, leaveState, 0x309C);

/* Static data of this TU (.rodata at s_ShopState4A_ShopState4A_0): the goods table at +0xF4. */
struct Shop4AData {
    u8 unk0[0xF4];
    ShopEntry items[1];  /* 0xF4 (s_Goods_Jet) */
};

extern "C" {
extern char data_021c0654[];
extern char data_021c0658[];
extern char data_021c0660[];
extern char vtbl_ArrayU8_92[];
extern const Shop4AData s_ShopState4A_ShopState4A_0;   /* .rodata of this TU */
extern ShopEntry s_Goods_Jet[];  /* = s_ShopState4A_ShopState4A_0.items */
extern const char s_Txt_ShopState4A_ShopState4A_1[];  /* price format (entries with an icon) */
extern const char s_Txt_ShopState4A_ShopState4A_2[];  /* price format (entries without an icon) */

extern char vtbl_Shop4A[];        /* vtable */
extern const char s_Txt_ShopState4A_ShopState4A_0[];  /* "%10dG" */
extern ShopEntry g_Shop4AEntriesShown[];   /* the entries shown (.bss) */
void TextWindow_Update(TextWindow *self, int a1);
void Shop_CalcBuyLimits(ShopStock *self, int icon, int variant, u32 price, int a4);
int Shop4A_Buy(Shop4A *self, ShopScene *scene, const ShopEntry *e);

}  // extern "C"

/*
 * The constructor as a real C++ class ([SC]/[SH], as 0x4B): base and members are stand-ins with
 * inline constructors; the icon-array member has a user-declared empty destructor; the goods
 * table is read as a non-const array.
 */
struct TalkArg4A : TalkArg {
    TalkArg4A() {
        unk0 = 1;
        sub = TalkArgSub(0xac, -1, 0xac, -1, 0, 0, 0x29);
    }
};

struct ShopBase4A {
    void *vtable;
    u8 rest[0x250C];

    ShopBase4A(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x4a, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop4A;
    }
};

struct ShopMsg4A {
    void *vtable;
    void *data;
    ShopMsg4A() { ConsMsg_Init((ConsMsgObj *)this); }
};

struct ShopCells4A {
    ConsObj obj;
    ShopCells4A() { ConsObj_Construct(&obj); }
};

struct ShopCloseButton4A {
    u8 raw[0x40];
    ShopCloseButton4A() {
        UiButton *p = (UiButton *)this;
        p->InitBases();
        *(void **)this = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)this = (_ZTV13UiTouchButton + 0x8);
        p->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    }
};

struct ShopCursorButton4A {
    u8 raw[0x40];
    ShopCursorButton4A() {
        UiButton *p = (UiButton *)this;
        UiButtonSprite_ConstructAt(p, 0, 0, 0, 0, 0);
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

struct ShopNameBuf4A {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf4A() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw4A { u32 raw[7]; };
struct ShopIcons4A {
    IconRaw4A icons[0x28];
    ~ShopIcons4A() {}
    ShopIcons4A() { __cxa_vec_ctor(icons, 0x28, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow4A {
    u8 raw[0x5D8];
    ShopWindow4A() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText4A {
    u8 raw[0x30];
    ShopText4A() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState4A : public ShopBase4A {
public:
    u8 started;
    u8 active;
    u8 fading;
    u8 pad2513;
    ShopMsg4A msg;
    ShopCells4A cells251C;
    ShopCloseButton4A button2528;
    u8 leaving;
    u8 pad2569[3];
    ShopCursorButton4A cursor;
    ShopStock stock;
    ShopNameBuf4A buf;
    ShopIcons4A icons;
    ShopWindow4A window;
    ShopText4A text;
    int nextState;
    int leaveState;

    ShopState4A(StateMachine *owner, int next);
};

SHOP_ASSERT_OFFSET(ShopState4A, msg, 0x2514);
SHOP_ASSERT_OFFSET(ShopState4A, icons, 0x2630);
SHOP_ASSERT_OFFSET(ShopState4A, nextState, 0x3098);

#define S ((Shop4A *)this)
// 0x02079a80
ShopState4A::ShopState4A(StateMachine *owner, int next) : ShopBase4A(owner, TalkArg4A()), nextState(next) {
    u8 y, i, icon, n;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&S->window, 4, 4, 0x1c, 0x14, 0x80);
    TextWindow_FillFrame(&S->window, &S->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&S->window, 0x10, 0x10);
    u32 chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&S->text, chr);
    TextRenderer_UseArea0(&S->text);
    if (g_GameData->language) {
        TextRenderer_Print(&S->text, &S->screen, 0x12, 1, s_Txt_ShopState4A_ShopState4A_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&S->text, chr);
    TextRenderer_UseArea1(&S->text);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    y = 0;
    i = 0;
    icon = 0;
    n = 0;
    if (s_ShopState4A_ShopState4A_0.items[0].text != -1) {
        do {
            if (!Shop_IsGoodsAvailable(&S->stock, s_Goods_Jet[i].item)) {
                y -= 2;
            } else {
                if (s_Goods_Jet[i].icon.id != -1) {
                    TextRenderer_Print(&S->text, &S->window, 0x15, y, s_Txt_ShopState4A_ShopState4A_1, s_Goods_Jet[i].price);
                    Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], s_Goods_Jet[i].icon.id, s_Goods_Jet[i].icon.variant,
                                     icon * 4 + 0x20, icon, 1);
                    S->icons[icon].pos.x = 0x2000;
                    S->icons[icon].pos.y = (y * 8 + 8) << 8;
                    S->icons[icon].pos.unkC = 3;
                    ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                    TextWindow_AddItem(&S->window, (IconSpriteView *)&icons.icons[icon]);
                    icon++;
                } else {
                    TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState4A_ShopState4A_2, s_Goods_Jet[i].price);
                    TextRenderer_Print(&S->text, &S->window, 3, y, ConsMsg_Get(&msg, s_Goods_Jet[i].text + 0x22c));
                }
                g_Shop4AEntriesShown[n] = s_Goods_Jet[i];
                n++;
            }
            y += 2;
            i++;
        } while (s_Goods_Jet[i].text != -1);
    }
    TextWindow_SetRows(&S->window, n * 2);
    ListCursor_Init(&S->stock.cursor, &S->cursor, 2, 5, n);
    ConsObj_Load(&S->cells251C, 0, 1, 1, 1);
    CellSprite_LoadCells(&S->button2528, &S->cells251C, 4);
    S->button2528.pos.x = 0x1000;
    S->button2528.pos.y = 0x1000;
    S->button2528.touch.x = -16;
    S->button2528.touch.y = -12;
    S->button2528.touch.w = 0x20;
    S->button2528.touch.h = 0x18;
    leaving = 0;
    started = 0;
    ConsMsg_LoadBlock(&S->msg, 3, 4);
    Fade_Start(1, 1, 1);
    active = 0;
    fading = 0;
}
#undef S
extern "C" {

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop4A_Destroy(Shop4A *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 0x28, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->cells251C.Destroy();
    self->msg.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* D1 */
// 0x0207a0a8
Shop4A *Shop4A_Dtor(Shop4A *self) {
    Shop4A_Destroy(self);
    return self;
}

/* D0 */
// 0x0207a188
Shop4A *Shop4A_DeletingDtor(Shop4A *self) {
    Shop4A_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Redraws the player's money (not in language 0). */
static inline void Shop4A_DrawMoney(Shop4A *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, g_VramFreeOffset >> 5, &self->screen, 0x12, 1, s_Txt_ShopState4A_ShopState4A_0,
                      g_GameData->money);
    }
    TextRenderer_UseArea1(&self->text);
}

/*
 * Update: shows the name of the entry under the cursor once (and computes its limits), leaves
 * (script 0x3E5) when the list returns -1, buys the chosen entry.
 */
// 0x0207a270
int Shop4A_Update(Shop4A *self, ShopScene *scene) {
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
    if (!self->started) {
        self->started = 1;
        return 0;
    }
    TextWindow_Update(&self->window, 1);
    int idx;
    s8 sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        int item = g_Shop4AEntriesShown[idx].icon.id;
        if (item != -1) {
            if (item == 0x21) {
                StateMachine_Post(self->owner, 8,
                                  (u32)ConsMsg_Get(&self->msg, g_Shop4AEntriesShown[idx].icon.variant + 0x1c), 0, 0, 0);
            } else {
                Item it;
                it.id = item;
                it.variant = g_Shop4AEntriesShown[idx].icon.variant;
                it.unk3 = 1;
                if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                    StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
                }
            }
        } else {
            ConsMsgObj msg;
            ConsMsg_LoadBlock(&msg, 0, 0xb);
            StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&msg, g_Shop4AEntriesShown[idx].text + 0x22c), 0, 0, 0);
        }
        Shop_CalcBuyLimits(&self->stock, g_Shop4AEntriesShown[idx].icon.id, g_Shop4AEntriesShown[idx].icon.variant,
                      g_Shop4AEntriesShown[idx].price, 0);
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x3e5);
        return 1;
    }
    if (sel != -1) {
        Shop4A_Buy(self, scene, &g_Shop4AEntriesShown[sel]);
        Shop4A_DrawMoney(self);
        self->stock.cursor.selected = -1;
    }
    return 0;
}

/* Draw */
// 0x0207a65c
void Shop4A_Draw(Shop4A *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x0207a690
void Shop4A_LoadVram(Shop4A *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x0207a6ac
void Shop4A_Leave(Shop4A *self, ShopScene *scene) {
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

/* Rebuilds the goods list (the entries whose condition holds: icon or name, price). */
#define SHOP4A_REBUILD()                                                                            \
    {                                                                                               \
        TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x80);                                       \
        TextWindow_FillFrame(&self->window, &self->screen.Arr()->At(0), 3);                                \
        TextRenderer_SetArea1Chr(&self->text, g_VramFreeOffset >> 5);                                             \
        TextRenderer_UseArea1(&self->text);                                                                 \
        u8 y = 0;                                                                                   \
        u8 i = 0;                                                                                   \
        u8 icon = 0;                                                                                \
        u8 n = 0;                                                                                   \
        if (s_ShopState4A_ShopState4A_0.items[0].text != -1) {                                                    \
            do {                                                                                    \
                const ShopEntry *p = &s_Goods_Jet[i];                                             \
                if (!Shop_IsGoodsAvailable(&self->stock, p->item)) {                                        \
                    y -= 2;                                                                         \
                } else {                                                                            \
                    if (p->icon.id != -1) {                                                         \
                        TextRenderer_Print(&self->text, &self->window, 0x15, y, s_Txt_ShopState4A_ShopState4A_1, p->price); \
                        Icon_LoadGraphic(&self->icons[icon], p->icon.id, p->icon.variant, icon * 4 + 0x20, icon, 1); \
                        self->icons[icon].pos.x = 0x2000;                                           \
                        self->icons[icon].pos.y = (y * 8 + 8) << 8;                                 \
                        self->icons[icon].pos.unkC = 3;                                             \
                        self->icons[icon].SetVisible(1);                                            \
                        TextWindow_AddItem(&self->window, &self->icons[icon]);                           \
                        icon++;                                                                     \
                    } else {                                                                        \
                        TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_ShopState4A_ShopState4A_2, p->price); \
                        TextRenderer_Print(&self->text, &self->window, 3, y, ConsMsg_Get(&msg, p->text + 0x22c)); \
                    }                                                                               \
                    g_Shop4AEntriesShown[n] = *p;                                                          \
                    n++;                                                                            \
                }                                                                                   \
                y += 2;                                                                             \
                i++;                                                                                \
            } while (s_Goods_Jet[i].text != -1);                                                  \
        }                                                                                           \
        TextWindow_ScrollTo(&self->window, 0);                                                            \
        TextWindow_SetRows(&self->window, n * 2);                                                        \
        ListCursor_Init(&self->stock.cursor, &self->cursor, 2, 5, n);                                 \
    }

/*
 * Buys entry `e`: entry 0x27 and goods icon 0x21 are paid and applied directly (scripts 0x3DF /
 * 0x3E0; 0x21 also counts 0x21 and rebuilds the list); the others are bought through
 * Shop_Buy (result script; 9 = no room ends there) and rebuild the list when Shop_ApplyPurchase
 * says so. No money: script 0x3E6.
 */
// 0x0207a75c
int Shop4A_Buy(Shop4A *self, ShopScene *scene, const ShopEntry *e) {
    Item item;
    item.id = e->icon.id;
    item.variant = e->icon.variant;
    item.unk3 = 0;
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    if (e->text == 0x27) {
        if (e->price > g_GameData->money) {
            Shop_RunScript(scene, 0x3e6);
            return 1;
        }
        AddMoney(-e->price);
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x3df);
        return 1;
    }
    if (e->icon.id == 0x21) {
        if (e->price > g_GameData->money) {
            Shop_RunScript(scene, 0x3e6);
            return 1;
        }
        AddMoney(-e->price);
        Shop_ApplyPurchase(&self->stock, e->item);
        GameCounter_Add(0x21, 1);
        Shop_RunScript(scene, 0x3e0);
        SHOP4A_REBUILD();
        return 1;
    }
    if (e->price > g_GameData->money) {
        Shop_RunScript(scene, 0x3e6);
        return 1;
    }
    item.unk3 = self->stock.cursor.tens * 10 + self->stock.cursor.ones;
    switch (Shop_Buy(&self->stock, item, e->price, 0)) {
    case 0:
        break;
    case 1:
        Shop_RunScript(scene, 0x3e4);
        break;
    case 2:
        Shop_RunScript(scene, 0x3e4);
        break;
    case 3:
        Shop_RunScript(scene, 0x3e4);
        break;
    case 4:
        Shop_RunScript(scene, 0x3e4);
        break;
    case 5:
        Shop_RunScript(scene, 0x3e4);
        break;
    case 6:
        Shop_RunScript(scene, 0x3e1);
        break;
    case 7:
        Shop_RunScript(scene, 0x3e3);
        break;
    case 8:
        Shop_RunScript(scene, 0x3e2);
        break;
    case 9:
        Shop_RunScript(scene, 0x3e7);
        return 1;
    }
    BOOL rebuild = Shop_ApplyPurchase(&self->stock, e->item);
    self->stock.cursor.unk18 = 0;
    if (rebuild) {
        SHOP4A_REBUILD();
    }
    return 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Shop4A_Dtor(void);
void Shop4A_DeletingDtor(void);
void Shop4A_Update(void);
void TalkScreenMain_Draw(void);
void Shop4A_Draw(void);
void Shop4A_LoadVram(void);
void Shop4A_Leave(void);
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
extern const MenuTemplates s_ShopState4A_ShopState4A_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_Jet[] = {
    {  0, { 303, 1 }, 0,    1000, 52 },
    {  1, { 303, 2 }, 0,    2000, 53 },
    {  2, { 303, 3 }, 0,    3000, 54 },
    {  3, { 303, 4 }, 0,    5000, 55 },
    {  4, { 303, 5 }, 0,   10000, 56 },
    {  5, { 303, 6 }, 0,   50000, 57 },
    {  6, { 304, 1 }, 0,  400000, 58 },
    {  7, { 304, 2 }, 0,  700000, 59 },
    {  8, { 305, 1 }, 0,  500000, 60 },
    {  9, { 305, 2 }, 0,  900000, 61 },
    { 10, { 307, 1 }, 0,  300000, 62 },
    { 11, { 307, 2 }, 0,  500000, 63 },
    { 12, { 33, 0 },  0,     500, 64 },
    { 13, { 33, 1 },  0,     500, 65 },
    { 14, { 33, 2 },  0,     500, 66 },
    { 15, { 33, 3 },  0,     500, 67 },
    { 16, { 33, 4 },  0,     500, 68 },
    { 17, { 33, 5 },  0,    1000, 69 },
    { 18, { 33, 6 },  0,    1000, 70 },
    { 19, { 33, 7 },  0,    1000, 71 },
    { 20, { 33, 8 },  0,    1000, 72 },
    { 21, { 33, 9 },  0,    1000, 73 },
    { 22, { 33, 10 }, 0,    2000, 74 },
    { 23, { 33, 11 }, 0,    2000, 75 },
    { 24, { 33, 12 }, 0,    2000, 76 },
    { 25, { 33, 13 }, 0,    2000, 77 },
    { 26, { 33, 14 }, 0,    2000, 78 },
    { 27, { 33, 15 }, 0,    5000, 79 },
    { 28, { 33, 16 }, 0,    5000, 80 },
    { 29, { 33, 17 }, 0,    5000, 81 },
    { 30, { 33, 18 }, 0,    5000, 82 },
    { 31, { 33, 19 }, 0,    5000, 83 },
    { 32, { 33, 20 }, 0,   10000, 84 },
    { 33, { 33, 21 }, 0,   10000, 85 },
    { 34, { 33, 22 }, 0,   10000, 86 },
    { 35, { 33, 23 }, 0,   10000, 87 },
    { 36, { 33, 24 }, 0,   10000, 88 },
    { 37, { 31, 0 },  0,   10000, -1 },
    { 38, { 32, 0 },  0, 1000000, -1 },
    { 39, { -1, 0 },  0,     150, -1 },
    { -1, { -1, 0 },  0,       0, -1 },
};
u32 data_021874a8[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Shop4A[] = {
    (void *)Shop4A_Dtor, (void *)Shop4A_DeletingDtor, (void *)Shop4A_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop4A_Draw, (void *)Shop4A_LoadVram,
    (void *)Shop4A_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_ShopState4A_ShopState4A_0[] = "%10dG";
char s_Txt_ShopState4A_ShopState4A_1[] = "%7dG";
char s_Txt_ShopState4A_ShopState4A_2[] = "%6dG";
u32 g_Shop4AEntriesShown[1];
u32 data_021c0654[1];
u32 data_021c0658[2];
u32 data_021c0660[236];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
