// Shop state 0x46 (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/inventory.h"
#include "game/data_table.h"

/*
 * State 0x46 (vtable vtbl_Shop46), reached from the telephone menu (Gotz): goods with a
 * price are bought with a quantity (ListCursor_UpdateQuantity), the others directly.
 */
struct Shop46 : TalkScreenState {
    u8 started;             /* 0x2510: first update done (script 0x428 started) */
    u8 active;              /* 0x2511: set by every update until leaving */
    u8 fading;              /* 0x2512: fade-out started (vfunc18) */
    u8 pad2513[0xD];
    ConsObj cells2520;  /* 0x2520: cons_obj entry 0 */
    UiButton button252C;    /* 0x252C */
    u8 leaving;             /* 0x256C */
    u8 pad256D[3];
    UiButton cursor;        /* 0x2570 */
    ShopStock stock;        /* 0x25B0 */
    Array<u8, 92> buf;      /* 0x25D4: item name text (_Z12Item_GetNamePK4ItemPc) */
    IconSpriteView icons[3];   /* 0x2634: item icons of the entries */
    TextWindow window;      /* 0x2688 */
    TextRenderer text;      /* 0x2C60 */
    int nextState;          /* 0x2C90 */
    int leaveState;         /* 0x2C94: 0x41 (telephone menu) */
};

SHOP_ASSERT_OFFSET(Shop46, cells2520, 0x2520);
SHOP_ASSERT_OFFSET(Shop46, stock, 0x25B0);
SHOP_ASSERT_OFFSET(Shop46, icons, 0x2634);
SHOP_ASSERT_OFFSET(Shop46, window, 0x2688);
SHOP_ASSERT_OFFSET(Shop46, leaveState, 0x2C94);

extern "C" {
extern char vtbl_ArrayU8_92[];
struct Shop46Data { u8 unk0[0xF4]; ShopEntry items[1]; };
extern const Shop46Data s_ShopState46_ShopState46_0;
extern ShopEntry s_Goods_Carpenter[];
extern const char s_Txt_ShopState46_ShopState46_0[];
void RucksackView_Construct(RucksackViewObj *self);  /* rucksack view constructor */
void ToolBoxView_Construct(ItemViewObj *self);      /* storage1 view constructor */
void _ZN17ScopedStorageViewD1Ev(ItemViewObj *self);      /* storage view destructor */
void _ZN18ScopedRucksackViewD1Ev(RucksackViewObj *self);  /* rucksack view destructor */

extern char vtbl_Shop46[];  /* vtable */
extern const char s_Txt_Shop46_DrawMoney_0[];  /* "%10dG" */
extern ShopEntry g_Shop46EntriesShown[];   /* the entries shown (.bss) */
void TextWindow_Update(TextWindow *self, int a1);
void Shop_CalcBuyLimits(ShopStock *self, int icon, int variant, u32 price, int a4);
int ListCursor_UpdateQuantity(ListCursor *self, TextWindow *window, TextRenderer *renderer, int unused, u8 max, u8 redraw);
int GameVar_Get(int id);
void WorkOrder_Place(int a0, u16 a1);
int Shop46_Buy(Shop46 *self, ShopScene *scene, const ShopEntry *e);

/* Redraws the player's money (not in language 0). */
static inline void Shop46_DrawMoney(Shop46 *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, (g_VramFreeOffset >> 5) + 0x40, &self->screen, 0x12, 1, s_Txt_Shop46_DrawMoney_0,
                      g_GameData->money);
    }
    TextRenderer_UseArea1(&self->text);
}


}  // extern "C"
struct TalkArg46 : TalkArg {
    TalkArg46() {
        unk0 = 1;
        sub = TalkArgSub(0x2f, -1, 0x2f, -1, 0, 0, 0x30);
    }
};

struct ShopBase46 {
    void *vtable;
    u8 rest[0x250C];

    ShopBase46(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x46, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop46;
    }
};

struct ShopCells46 {
    ConsObj obj;
    ShopCells46() { ConsObj_Construct(&obj); }
};

struct ShopCloseButton46 {
    u8 raw[0x40];
    ShopCloseButton46() {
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

struct ShopCursorButton46 {
    u8 raw[0x40];
    ShopCursorButton46() {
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

struct ShopNameBuf46 {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf46() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw46 { u32 raw[7]; };
struct ShopIcons46 {
    IconRaw46 icons[3];
    ~ShopIcons46() {}
    ShopIcons46() { __cxa_vec_ctor(icons, 3, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow46 {
    u8 raw[0x5D8];
    ShopWindow46() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText46 {
    u8 raw[0x30];
    ShopText46() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState46 : public ShopBase46 {
public:
    u8 started;
    u8 active;
    u8 fading;
    u8 pad2513[0xD];
    ShopCells46 cells2520;
    ShopCloseButton46 button252C;
    u8 leaving;
    u8 pad256D[3];
    ShopCursorButton46 cursor;
    ShopStock stock;
    ShopNameBuf46 buf;
    ShopIcons46 icons;
    ShopWindow46 window;
    ShopText46 text;
    int nextState;
    int leaveState;

    ShopState46(StateMachine *owner);
};

SHOP_ASSERT_OFFSET(ShopState46, icons, 0x2634);
SHOP_ASSERT_OFFSET(ShopState46, text, 0x2C60);
SHOP_ASSERT_OFFSET(ShopState46, leaveState, 0x2C94);

#define S ((Shop46 *)this)
// 0x02075478
ShopState46::ShopState46(StateMachine *owner) : ShopBase46(owner, TalkArg46()) {
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&S->window, 4, 4, 0x1c, 0x14, 0x24);
    TextWindow_FillFrame(&S->window, &S->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&S->window, 0x10, 0);
    TextRenderer_SetArea0Chr(&S->text, g_VramFreeOffset >> 5);
    TextRenderer_UseArea0(&S->text);
    if (g_GameData->language) {
        TextRenderer_Print(&S->text, &S->screen, 0x12, 1, s_Txt_Shop46_DrawMoney_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&S->text, (g_VramFreeOffset >> 5) + 0x40);
    TextRenderer_UseArea1(&S->text);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    int y = 0;
    u8 i = 0;
    u8 icon = 0;
    u8 n = 0;
    if (s_ShopState46_ShopState46_0.items[0].text != -1) {
        do {
            if (!Shop_IsGoodsAvailable(&S->stock, s_Goods_Carpenter[i].item)) {
                y = (u8)(y - 2);
            } else {
                if (s_Goods_Carpenter[i].icon.id != -1) {
                    if (s_Goods_Carpenter[i].price != 0) {
                        TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState46_ShopState46_0, s_Goods_Carpenter[i].price);
                    }
                    Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], s_Goods_Carpenter[i].icon.id, 0, icon * 4 + 0x20, icon, 1);
                    S->icons[icon].pos.x = 0x2000;
                    S->icons[icon].pos.y = (y * 8 + 8) << 8;
                    S->icons[icon].pos.unkC = 3;
                    ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                    TextWindow_AddItem(&S->window, (IconSpriteView *)&icons.icons[icon]);
                    icon++;
                } else {
                    TextRenderer_Print(&S->text, &S->window, 3, y, ConsMsg_Get(&msg, s_Goods_Carpenter[i].text + 0x1ee));
                }
                g_Shop46EntriesShown[n] = s_Goods_Carpenter[i];
                n++;
            }
            y = (u8)(y + 2);
            i++;
        } while (s_Goods_Carpenter[i].text != -1);
    }
    TextWindow_SetRows(&S->window, n * 2);
    ListCursor_Init(&S->stock.cursor, &S->cursor, 2, 5, n);
    ConsObj_Load(&S->cells2520, 0, 1, 1, 1);
    CellSprite_LoadCells(&S->button252C, &S->cells2520, 4);
    S->button252C.pos.x = 0x1000;
    S->button252C.pos.y = 0x1000;
    S->button252C.touch.x = -16;
    S->button252C.touch.y = -12;
    S->button252C.touch.w = 0x20;
    S->button252C.touch.h = 0x18;
    leaving = 0;
    ListCursor_SetChr(&S->stock.cursor, g_VramFreeOffset >> 5);
    started = 0;
    Fade_Start(1, 1, 1);
    active = 0;
    fading = 0;
    S->stock.cursor.unk18 = 0;
    leaveState = 0x41;
}
#undef S
extern "C" {

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop46_Destroy(Shop46 *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 3, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->cells2520.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* D1 */
// 0x02075a88
Shop46 *Shop46_Dtor(Shop46 *self) {
    Shop46_Destroy(self);
    return self;
}

/* D0 */
// 0x02075b4c
Shop46 *Shop46_DeletingDtor(Shop46 *self) {
    Shop46_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * Update: starts script 0x428 in the first frame, shows the name of the entry under the cursor
 * once (and computes its limits), leaves (script 0x424) when the list returns -1; a chosen
 * entry with unkC set needs the money (else script 0x425) and room (else script 0x427) and a
 * quantity, the others are bought directly.
 */
// 0x02075c18
int Shop46_Update(Shop46 *self, ShopScene *scene) {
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
    Shop46_DrawMoney(self);
    if (!self->started) {
        Shop_RunScript(scene, 0x428);
        self->started = 1;
        return 0;
    }
    TextWindow_Update(&self->window, 0);
    int idx;
    s8 sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        if (g_Shop46EntriesShown[idx].icon.id != -1) {
            Item it;
            it.id = g_Shop46EntriesShown[idx].icon.id;
            it.variant = g_Shop46EntriesShown[idx].icon.variant;
            it.unk3 = 1;
            if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
            }
        } else {
            ConsMsgObj msg;
            ConsMsg_LoadBlock(&msg, 0, 0xb);
            StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&msg, g_Shop46EntriesShown[idx].text + 0x1ee), 0, 0, 0);
        }
        Shop_CalcBuyLimits(&self->stock, g_Shop46EntriesShown[idx].icon.id, g_Shop46EntriesShown[idx].icon.variant,
                      g_Shop46EntriesShown[idx].price, 0);
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x424);
        return 1;
    }
    if (sel != -1) {
        if (g_Shop46EntriesShown[sel].unkC != 0) {
            if (!Shop_CanAfford(&self->stock, g_Shop46EntriesShown[sel].price)) {
                Shop_RunScript(scene, 0x425);
                self->stock.cursor.selected = -1;
            } else if (self->stock.maxCount == 0) {
                Shop_RunScript(scene, 0x427);
                self->stock.cursor.selected = -1;
            } else if (ListCursor_UpdateQuantity(&self->stock.cursor, &self->window, &self->text, g_Shop46EntriesShown[sel].icon.id,
                                     self->stock.maxCount, 1)) {
                Shop46_Buy(self, scene, &g_Shop46EntriesShown[sel]);
                Shop46_DrawMoney(self);
            } else if (self->stock.cursor.selected == -1) {
                Shop_RunScript(scene, 0x41f);
            }
        } else {
            Shop46_Buy(self, scene, &g_Shop46EntriesShown[sel]);
            Shop46_DrawMoney(self);
            self->stock.cursor.selected = -1;
        }
    }
    return 0;
}

/* Draw */
// 0x0207620c
void Shop46_Draw(Shop46 *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x02076240
void Shop46_LoadVram(Shop46 *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: while leaving, calls WorkOrder_Place with the game variables 0x81 / 0x82. */
// 0x0207625c
void Shop46_Leave(Shop46 *self, ShopScene *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->leaving) {
        WorkOrder_Place(GameVar_Get(0x81), GameVar_Get(0x82));
    }
    TalkScreenMain_PostVBlank(self, scene);
}

/* Stack views of the rucksack and storage 1 (built and destroyed around the purchase). */
struct Shop46RucksackView : RucksackViewObj {
    Shop46RucksackView() { RucksackView_Construct(this); }
    ~Shop46RucksackView() { _ZN18ScopedRucksackViewD1Ev(this); }
};
struct Shop46StorageView : ItemViewObj {
    Shop46StorageView() { ToolBoxView_Construct(this); }
    ~Shop46StorageView() { _ZN17ScopedStorageViewD1Ev(this); }
};

/*
 * Buys entry `e`: entries 3..17 apply their effect (Shop_ApplyPurchase) and run their script; the
 * others need the money (else script 0x425) and are bought through Shop_Buy (result script).
 */
// 0x020762bc
int Shop46_Buy(Shop46 *self, ShopScene *scene, const ShopEntry *e) {
    Item item;
    item.id = e->icon.id;
    item.variant = 0;
    item.unk3 = 0;
    Shop46RucksackView rucksack;
    Shop46StorageView storage;
    if (e->text == 3) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x418);
        return 1;
    }
    if (e->text == 4) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x41a);
        return 1;
    }
    if (e->text == 5) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x41b);
        return 1;
    }
    if (e->text == 6) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x419);
        return 1;
    }
    if (e->text == 7) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x412);
        return 1;
    }
    if (e->text == 8) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x411);
        return 1;
    }
    if (e->text == 9) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x41d);
        return 1;
    }
    if (e->text == 10) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x417);
        return 1;
    }
    if (e->text == 11) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x413);
        return 1;
    }
    if (e->text == 12) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x414);
        return 1;
    }
    if (e->text == 13) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x416);
        return 1;
    }
    if (e->text == 14) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x415);
        return 1;
    }
    if (e->text == 15) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x41e);
        return 1;
    }
    if (e->text == 16) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x41c);
        return 1;
    }
    if (e->text == 17) {
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x426);
        return 1;
    }
    if (e->price > g_GameData->money) {
        Shop_RunScript(scene, 0x425);
        return 1;
    }
    item.unk3 = self->stock.cursor.tens * 10 + self->stock.cursor.ones;
    Shop_ApplyPurchase(&self->stock, e->item);
    switch (Shop_Buy(&self->stock, item, e->price, 0)) {
    case 0:
        Shop_RunScript(scene, 0x420);
        break;
    case 1:
        Shop_RunScript(scene, 0x420);
        break;
    case 2:
        Shop_RunScript(scene, 0x420);
        break;
    case 3:
        Shop_RunScript(scene, 0x423);
        break;
    case 4:
        Shop_RunScript(scene, 0x423);
        break;
    case 5:
        Shop_RunScript(scene, 0x423);
        break;
    case 6:
        Shop_RunScript(scene, 0x423);
        break;
    case 7:
        Shop_RunScript(scene, 0x422);
        break;
    case 8:
        Shop_RunScript(scene, 0x421);
        break;
    case 9:
        Shop_RunScript(scene, 0x427);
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
void Shop46_Dtor(void);
void Shop46_DeletingDtor(void);
void Shop46_Update(void);
void TalkScreenMain_Draw(void);
void Shop46_Draw(void);
void Shop46_LoadVram(void);
void Shop46_Leave(void);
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
extern const MenuTemplates s_ShopState46_ShopState46_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_Carpenter[] = {
    {  0, { 397, 0 }, 1,     50, 120 },
    {  1, { 398, 0 }, 1,    200, 120 },
    {  2, { 399, 0 }, 1, 100000, 120 },
    {  3, { -1, 0 },  0,      0,  33 },
    {  4, { -1, 0 },  0,      0,  34 },
    {  5, { -1, 0 },  0,      0,  35 },
    {  6, { -1, 0 },  0,      0,  36 },
    {  7, { -1, 0 },  0,      0,  37 },
    {  8, { -1, 0 },  0,      0,  38 },
    {  9, { -1, 0 },  0,      0,  39 },
    { 10, { -1, 0 },  0,      0,  40 },
    { 11, { -1, 0 },  0,      0,  41 },
    { 12, { -1, 0 },  0,      0,  42 },
    { 13, { -1, 0 },  0,      0,  43 },
    { 14, { -1, 0 },  0,      0,  44 },
    { 15, { -1, 0 },  0,      0,  45 },
    { 16, { -1, 0 },  0,      0,  46 },
    { 17, { -1, 0 },  0,      0,  -1 },
    { -1, { -1, 0 },  0,      0,  -1 },
};
u32 data_02186f80[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Shop46[] = {
    (void *)Shop46_Dtor, (void *)Shop46_DeletingDtor, (void *)Shop46_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop46_Draw, (void *)Shop46_LoadVram,
    (void *)Shop46_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_Shop46_DrawMoney_0[] = "%10dG";
char s_Txt_ShopState46_ShopState46_0[] = "%6dG";
u32 g_Shop46EntriesShown[1];
u32 data_021bffc4[1];
u32 data_021bffc8[1];
u32 data_021bffcc[1];
u32 data_021bffd0[104];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
