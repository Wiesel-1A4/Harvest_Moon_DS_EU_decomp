// Shop state 0x44 (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/data_table.h"

/*
 * State 0x44 (vtable vtbl_Shop44), reached from the telephone menu (Supermarket): goods with
 * unkC set are bought with a quantity (ListCursor_UpdateQuantity), the others directly; goods 0x188 shows
 * a text per language.
 */
struct Shop44 : TalkScreenState {
    u8 started;              /* 0x2510: first update done (script 0x3D3 started) */
    u8 active;               /* 0x2511: set by every update until leaving */
    u8 fading;               /* 0x2512: fade-out started (vfunc18) */
    u8 leaving;              /* 0x2513 */
    ConsObj cells2514;   /* 0x2514: cons_obj entry 0 */
    UiButton button2520;     /* 0x2520 */
    UiButton cursor;         /* 0x2560 */
    ShopStock stock;         /* 0x25A0 */
    Array<u8, 92> buf;       /* 0x25C4: item name text (_Z12Item_GetNamePK4ItemPc) */
    IconSpriteView icons[0x1A]; /* 0x2624: item icons of the entries */
    TextWindow window;       /* 0x28FC */
    TextRenderer text;       /* 0x2ED4 */
    int nextState;           /* 0x2F04 */
    int leaveState;          /* 0x2F08 */
};

SHOP_ASSERT_OFFSET(Shop44, cells2514, 0x2514);
SHOP_ASSERT_OFFSET(Shop44, stock, 0x25A0);
SHOP_ASSERT_OFFSET(Shop44, icons, 0x2624);
SHOP_ASSERT_OFFSET(Shop44, window, 0x28FC);
SHOP_ASSERT_OFFSET(Shop44, leaveState, 0x2F08);

/* Static data of this TU (.rodata at s_ShopState44_ShopState44_0): the goods table at +0xF4. */
struct Shop44Data {
    u8 unk0[0xF4];
    ShopEntry items[1];  /* 0xF4 (s_Goods_Supermarket) */
};

extern "C" {
extern char vtbl_ArrayU8_92[];
extern const char s_Txt_ShopState44_ShopState44_0[];
extern const Shop44Data s_ShopState44_ShopState44_0;   /* .rodata of this TU */
extern const ShopEntry s_Goods_Supermarket[];  /* = s_ShopState44_ShopState44_0.items */
extern ShopEntry g_Shop44EntriesShown[];   /* the entries shown (.bss) */
extern const char s_Txt_ShopState44_ShopState44_1[];  /* "%6dG" */
int Shop44_Buy(Shop44 *self, ShopScene *scene, const ShopEntry *e);
extern char data_021c03e4[];
extern const char s_Txt_Shop44_Update_FR[];
extern const char s_Txt_Shop44_Update_DE[];
extern const char s_Txt_Shop44_Update_IT[];
extern const char s_Txt_Shop44_Update_ES[];
extern const char s_Txt_Shop44_Update_EN[];
extern char data_021c03e8[];
extern char data_021c03f0[];
extern char data_021c03ec[];

extern char vtbl_Shop44[];        /* vtable */
void Shop_CalcBuyLimits(ShopStock *self, int icon, int variant, u32 price, int a4);
void TextWindow_Update(TextWindow *self, int a1);
int ListCursor_UpdateQuantity(ListCursor *self, TextWindow *window, TextRenderer *renderer, int unused, u8 max, u8 redraw);

}  // extern "C"
struct TalkArg44 : TalkArg {
    TalkArg44() {
        unk0 = 1;
        sub = TalkArgSub(0x25, -1, 0x25, -1, 0, 0, 0x30);
    }
};

struct ShopBase44 {
    void *vtable;
    u8 rest[0x250C];

    ShopBase44(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x44, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop44;
    }
};

struct ShopCells44 {
    ConsObj obj;
    ShopCells44() { ConsObj_Construct(&obj); }
};

struct ShopCloseButton44 {
    u8 raw[0x40];
    ShopCloseButton44() {
        UiButton *p = (UiButton *)this;
        p->InitBases();
        *(void **)this = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)this = (_ZTV13UiTouchButton + 0x8);
        p->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    }
};

struct ShopCursorButton44 {
    u8 raw[0x40];
    ShopCursorButton44() {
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

struct ShopNameBuf44 {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf44() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw44 { u32 raw[7]; };
struct ShopIcons44 {
    IconRaw44 icons[0x1a];
    ~ShopIcons44() {}
    ShopIcons44() { __cxa_vec_ctor(icons, 0x1a, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow44 {
    u8 raw[0x5D8];
    ShopWindow44() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText44 {
    u8 raw[0x30];
    ShopText44() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState44 : public ShopBase44 {
public:
    u8 started;
    u8 active;
    u8 fading;
    u8 leaving;
    ShopCells44 cells2514;
    ShopCloseButton44 button2520;
    ShopCursorButton44 cursor;
    ShopStock stock;
    ShopNameBuf44 buf;
    ShopIcons44 icons;
    ShopWindow44 window;
    ShopText44 text;
    int nextState;
    int leaveState;

    ShopState44(StateMachine *owner, int next);
};

SHOP_ASSERT_OFFSET(ShopState44, icons, 0x2624);
SHOP_ASSERT_OFFSET(ShopState44, nextState, 0x2F04);

#define S ((Shop44 *)this)
// 0x02077b48
ShopState44::ShopState44(StateMachine *owner, int next)
    : ShopBase44(owner, TalkArg44()), started(0), active(0), fading(0), leaving(0), nextState(next) {
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&S->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&S->window, &S->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&S->window, 0x10, 0);
    u32 chr2 = (g_VramFreeOffset >> 5) + 0x20;
    TextRenderer_SetArea0Chr(&S->text, chr2);
    TextRenderer_UseArea0(&S->text);
    if (g_GameData->language) {
        TextRenderer_Print(&S->text, &S->screen, 0x12, 1, s_Txt_ShopState44_ShopState44_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&S->text, chr2);
    TextRenderer_UseArea1(&S->text);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    s8 y = 0;
    const ShopEntry *p;
    s8 icon = 0;
    s8 n = 0;
    if (s_ShopState44_ShopState44_0.items[0].text != -1) {
        p = s_Goods_Supermarket;
        do {
            if (!Shop_IsGoodsAvailable(&S->stock, p->item)) {
                y -= 2;
            } else {
                if (p->icon.id != -1) {
                    TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState44_ShopState44_1, p->price);
                    Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], p->icon.id, 0, icon * 4 + 0x20, icon, 1);
                    S->icons[icon].pos.x = 0x2000;
                    S->icons[icon].pos.y = (y * 8 + 8) << 8;
                    S->icons[icon].pos.unkC = 3;
                    ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                    TextWindow_AddItem(&S->window, (IconSpriteView *)&icons.icons[icon]);
                    icon++;
                } else {
                    TextRenderer_Print(&S->text, &S->window, 3, y, ConsMsg_Get(&msg, p->text + 0x212));
                    TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState44_ShopState44_1, p->price);
                }
                g_Shop44EntriesShown[n] = *p;
                n++;
            }
            y += 2;
            p++;
        } while (p->text != -1);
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
    ListCursor_SetChr(&S->stock.cursor, g_VramFreeOffset >> 5);
    Fade_Start(1, 1, 1);
    leaveState = 0x41;
}
#undef S
extern "C" {

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop44_Destroy(Shop44 *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 0x1a, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->cells2514.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* D1 */
// 0x02078168
Shop44 *Shop44_Dtor(Shop44 *self) {
    Shop44_Destroy(self);
    return self;
}

/* D0 */
// 0x0207822c
Shop44 *Shop44_DeletingDtor(Shop44 *self) {
    Shop44_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Redraws the player's money (not in language 0). */
static inline void Shop44_DrawMoney(Shop44 *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, (g_VramFreeOffset >> 5) + 0x20, &self->screen, 0x12, 1, s_Txt_ShopState44_ShopState44_0,
                      g_GameData->money);
    }
    TextRenderer_UseArea1(&self->text);
}

/* Posts text `t` (message 8). */
#define SHOP44_TEXT(t)                                      \
    {                                                       \
        u32 text = (u32)(t);                                \
        StateMachine_Post(self->owner, 8, text, 0, 0, 0);   \
    }

/*
 * Update: starts script 0x3D3 in the first frame, shows the name of the entry under the cursor
 * once (goods 0x188: a text per language) and computes its limits, leaves (script 0x3D0) when the
 * list returns -1; a chosen entry with unkC set needs the money (else script 0x3D1) and room (else
 * script 0x3D2) and a quantity (script 0x3C9 when cancelled), the others are bought directly.
 */
// 0x020782f8
int Shop44_Update(Shop44 *self, ShopScene *scene) {
    if (TalkScreenMain_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (ScriptRunner_IsRunning(&scene->runner)) {
        if (!self->started) {
            self->started = 1;
        }
        return 0;
    }
    self->active = 1;
    if (!self->started) {
        Shop_RunScript(scene, 0x3d3);
        return 0;
    }
    TextWindow_Update(&self->window, 0);
    int idx;
    s8 sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        int item = g_Shop44EntriesShown[idx].icon.id;
        if (item != -1) {
            if (item == 0x188) {
                if (g_GameData->language == 2) {
                    SHOP44_TEXT(s_Txt_Shop44_Update_FR)
                } else if (g_GameData->language == 3) {
                    SHOP44_TEXT(s_Txt_Shop44_Update_DE)
                } else if (g_GameData->language == 4) {
                    SHOP44_TEXT(s_Txt_Shop44_Update_IT)
                } else if (g_GameData->language == 5) {
                    SHOP44_TEXT(s_Txt_Shop44_Update_ES)
                } else if (g_GameData->language == 1) {
                    SHOP44_TEXT(s_Txt_Shop44_Update_EN)
                }
            } else {
                Item it;
                it.id = item;
                it.variant = g_Shop44EntriesShown[idx].icon.variant;
                it.unk3 = 1;
                if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                    StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
                }
            }
        }
        Shop_CalcBuyLimits(&self->stock, g_Shop44EntriesShown[idx].icon.id, g_Shop44EntriesShown[idx].icon.variant,
                      g_Shop44EntriesShown[idx].price, 0);
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x3d0);
        return 1;
    }
    if (sel != -1) {
        if (g_Shop44EntriesShown[sel].unkC != 0) {
            if (!Shop_CanAfford(&self->stock, g_Shop44EntriesShown[sel].price)) {
                Shop_RunScript(scene, 0x3d1);
                self->stock.cursor.selected = -1;
            } else if (self->stock.maxCount == 0) {
                Shop_RunScript(scene, 0x3d2);
                self->stock.cursor.selected = -1;
            } else if (ListCursor_UpdateQuantity(&self->stock.cursor, &self->window, &self->text, g_Shop44EntriesShown[sel].icon.id,
                                     self->stock.maxCount, 1)) {
                Shop44_Buy(self, scene, &g_Shop44EntriesShown[sel]);
                Shop44_DrawMoney(self);
            } else if (self->stock.cursor.selected == -1) {
                Shop_RunScript(scene, 0x3c9);
            }
        } else {
            Shop44_Buy(self, scene, &g_Shop44EntriesShown[sel]);
            Shop44_DrawMoney(self);
            self->stock.cursor.selected = -1;
        }
    }
    return 0;
}

/* Draw */
// 0x020789f4
void Shop44_Draw(Shop44 *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x02078a28
void Shop44_LoadVram(Shop44 *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x02078a44
void Shop44_Leave(Shop44 *self, ShopScene *scene) {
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

/* Rebuilds the goods list (the entries whose condition holds: name or icon, price). */
#define SHOP44_REBUILD()                                                                            \
    {                                                                                               \
        TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x40);                                       \
        TextWindow_FillFrame(&self->window, &self->screen.Arr()->At(0), 3);                                \
        TextRenderer_SetArea1Chr(&self->text, (g_VramFreeOffset >> 5) + 0x20);                                    \
        TextRenderer_UseArea1(&self->text);                                                                 \
        u8 y = 0;                                                                                   \
        u8 i = 0;                                                                                   \
        u8 icon = 0;                                                                                \
        u8 n = 0;                                                                                   \
        if (s_ShopState44_ShopState44_0.items[0].text != -1) {                                                    \
            do {                                                                                    \
                const ShopEntry *p = &s_Goods_Supermarket[i];                                             \
                if (!Shop_IsGoodsAvailable(&self->stock, p->item)) {                                        \
                    y -= 2;                                                                         \
                } else {                                                                            \
                    if (p->icon.id != -1) {                                                         \
                        TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_ShopState44_ShopState44_1, p->price); \
                        Icon_LoadGraphic(&self->icons[icon], p->icon.id, 0, icon * 4 + 0x20, icon, 1); \
                        self->icons[icon].pos.x = 0x2000;                                           \
                        self->icons[icon].pos.y = (y * 8 + 8) << 8;                                 \
                        self->icons[icon].pos.unkC = 3;                                             \
                        self->icons[icon].SetVisible(1);                                            \
                        TextWindow_AddItem(&self->window, &self->icons[icon]);                           \
                        icon++;                                                                     \
                    } else {                                                                        \
                        TextRenderer_Print(&self->text, &self->window, 3, y, ConsMsg_Get(&msg, p->text + 0x212)); \
                        TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_ShopState44_ShopState44_1, p->price); \
                    }                                                                               \
                    g_Shop44EntriesShown[n] = *p;                                                          \
                    n++;                                                                            \
                }                                                                                   \
                y += 2;                                                                             \
                i++;                                                                                \
            } while (s_Goods_Supermarket[i].text != -1);                                                  \
        }                                                                                           \
        TextWindow_ScrollTo(&self->window, 0);                                                            \
        TextWindow_SetRows(&self->window, n * 2);                                                        \
        ListCursor_Init(&self->stock.cursor, &self->cursor, 2, 5, n);                                 \
    }

/*
 * Buys entry `e`: needs the money (else script 0x3D1); entries 0x17..0x19 are paid and applied
 * directly (scripts 0x3C8 / 0x3CF; 0x17 also sets GameData+0xFC0) and rebuild the list; the
 * others are bought through Shop_Buy (result script), set flag 0x793 once (counter 0x22)
 * and rebuild the list when Shop_ApplyPurchase says so.
 */
// 0x02078af0
int Shop44_Buy(Shop44 *self, ShopScene *scene, const ShopEntry *e) {
    Item item;
    item.id = e->icon.id;
    item.variant = 0;
    item.unk3 = 0;
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    if (e->price > g_GameData->money) {
        Shop_RunScript(scene, 0x3d1);
        return 1;
    }
    if (e->text == 0x17) {
        Shop_RunScript(scene, 0x3c8);
        AddMoney(-e->price);
        Shop_ApplyPurchase(&self->stock, e->item);
        *(u32 *)&g_GameData->unkFBC[4] = 1;
        SHOP44_REBUILD();
        return 1;
    }
    if (e->text == 0x18) {
        Shop_RunScript(scene, 0x3cf);
        AddMoney(-e->price);
        Shop_ApplyPurchase(&self->stock, e->item);
        SHOP44_REBUILD();
        return 1;
    }
    if (e->text == 0x19) {
        Shop_RunScript(scene, 0x3cf);
        AddMoney(-e->price);
        Shop_ApplyPurchase(&self->stock, e->item);
        SHOP44_REBUILD();
        return 1;
    }
    if (e->unkC == 0) {
        item.unk3 = 1;
    } else {
        item.unk3 = self->stock.cursor.tens * 10 + self->stock.cursor.ones;
    }
    BOOL rebuild = Shop_ApplyPurchase(&self->stock, e->item);
    switch (Shop_Buy(&self->stock, item, e->price, 0)) {
    case 0:
        break;
    case 1:
        Shop_RunScript(scene, 0x3cd);
        break;
    case 2:
        Shop_RunScript(scene, 0x3cd);
        break;
    case 3:
        Shop_RunScript(scene, 0x3ce);
        break;
    case 4:
        Shop_RunScript(scene, 0x3cd);
        break;
    case 5:
        Shop_RunScript(scene, 0x3cd);
        break;
    case 6:
        Shop_RunScript(scene, 0x3ca);
        break;
    case 7:
        Shop_RunScript(scene, 0x3cc);
        break;
    case 8:
        Shop_RunScript(scene, 0x3cb);
        break;
    case 9:
        Shop_RunScript(scene, 0x3d2);
        break;
    }
    if (!GameFlag_Test(0x793)) {
        GameCounter_Add(0x22, 1);
        GameFlag_Set(0x793);
    }
    if (rebuild) {
        SHOP44_REBUILD();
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
void Shop44_Dtor(void);
void Shop44_DeletingDtor(void);
void Shop44_Update(void);
void TalkScreenMain_Draw(void);
void Shop44_Draw(void);
void Shop44_LoadVram(void);
void Shop44_Leave(void);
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
extern const MenuTemplates s_ShopState44_ShopState44_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_Supermarket[] = {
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
    { 12, { 218, 0 }, 1,  500, -1 },
    { 13, { 11, 0 },  0, 1000, 23 },
    { 14, { 181, 0 }, 1,  100, -1 },
    { 15, { 92, 0 },  1,  100, -1 },
    { 16, { 384, 0 }, 1,   50, -1 },
    { 17, { 382, 0 }, 1,   50, -1 },
    { 18, { 380, 0 }, 1,   50, -1 },
    { 19, { 381, 0 }, 1,  100, -1 },
    { 20, { 379, 0 }, 1,  100, -1 },
    { 21, { 353, 0 }, 1,  300, -1 },
    { 22, { 336, 0 }, 1,  200, -1 },
    { 23, { 392, 0 }, 0, 5000, 24 },
    { 24, { 13, 0 },  0, 2000, 25 },
    { 25, { 14, 0 },  0, 3000, 26 },
    { -1, { -1, 0 },  0,    0, -1 },
};
u32 data_02187280[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Shop44[] = {
    (void *)Shop44_Dtor, (void *)Shop44_DeletingDtor, (void *)Shop44_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop44_Draw, (void *)Shop44_LoadVram,
    (void *)Shop44_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_ShopState44_ShopState44_0[] = "%10dG";
char s_Txt_ShopState44_ShopState44_1[] = "%6dG";
char s_Txt_Shop44_Update_FR[] = "Panier\nIl peut contenir des objets.";
char s_Txt_Shop44_Update_DE[] = "Korb\nBietet Platz f\xd0r einige\nObjekte.";
char s_Txt_Shop44_Update_IT[] = "Cesto\nPu\xc9 contenere oggetti.";
char s_Txt_Shop44_Update_ES[] = "Cesta\nGuarda algunos art\xc5" "culos.";
char s_Txt_Shop44_Update_EN[] = "Basket\nIt holds some items.";
u32 g_Shop44EntriesShown[1];
u32 data_021c03e4[1];
u32 data_021c03e8[1];
u32 data_021c03ec[1];
u32 data_021c03f0[152];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
