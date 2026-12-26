/*
 * Shop menu (state 0x48): a TalkScreenState (talk window with its own screen, ctor
 * TalkScreenMain_Construct) listing the goods of the shop table s_ShopState48_ShopState48_0.entries in a scrolling
 * text window with a list cursor; buying goes through the shop helpers of
 * src/shop_0206a694.cpp (called on ShopMenu::stock).
 */

#include "game/TalkScreenState.h"
#include "game/UiScreen.h"
#include "game/Shop.h"
#include "game/GameData.h"
#include "game/TalkArg.h"
#include "game/data_table.h"

/* Shop table entry: ShopEntry (game/Shop.h). */

/* The shop TU's .rodata (s_ShopState48_ShopState48_0): the goods table is at +0xF4. */
struct ShopRodata {
    u8 unk0[0xF4];          /* 0x00 */
    ShopEntry entries[1];   /* 0xF4: s_Goods_Van */
};

/* The in-game scene passed to the update (see src/rucksack_02026db8.cpp). */
struct ShopScene {
    u8 unk0[8];                 /* 0x0000 */
    u8 runner[0xC84];           /* 0x0008: ScriptRunner */
};

/*
 * State 0x48 (0x2DEC bytes, ctor ShopState48::ShopState48(owner, prevState), vtable vtbl_ShopMenu =
 * {D1 ShopMenu_Dtor, D0 ShopMenu_DeletingDtor, Update ShopMenu_Update, base TalkScreenMain_Draw, Draw ShopMenu_Draw,
 * VRAM load ShopMenu_LoadVram, ShopMenu_Leave (leaves to nextState after the fade), State defaults,
 * TalkState::OnMessage TalkState_OnMessage}). Helpers: buy ShopMenu_Buy, rebuild the list ShopMenu_RebuildList.
 */
struct ShopMenu : TalkScreenState {
    u8 started;                 /* 0x2510: first update done */
    u8 active;                  /* 0x2511 */
    u8 fading;                  /* 0x2512: fade-out started */
    u8 pad2513;
    ConsMsgObj msg;             /* 0x2514: cons_msg block 8 */
    u8 closing;                 /* 0x251C */
    u8 refresh;                 /* 0x251D: rebuild the list (ShopMenu_RebuildList) after a fade */
    u8 pad251E[2];
    UiButton cursorSprite;      /* 0x2520 */
    ShopStock stock;            /* 0x2560 */
    u8 arr2584[0x60];           /* 0x2584: Array<u8, 92> (vtable vtbl_ArrayU8_92) */
    IconSpriteView icons[0x12];    /* 0x25E4 */
    TextWindow window;          /* 0x27DC */
    TextRenderer renderer;      /* 0x2DB4 */
    int prevState;              /* 0x2DE4 */
    int nextState;              /* 0x2DE8 */

    IArray<u8> *Arr2584() { return (IArray<u8> *)arr2584; }
};

#define SHOP_ASSERT_OFFSET(field, off) \
    typedef char __check_ShopMenu_##field[((unsigned long)&((ShopMenu *)0)->field == (off)) ? 1 : -1]
SHOP_ASSERT_OFFSET(started, 0x2510);
SHOP_ASSERT_OFFSET(msg, 0x2514);
SHOP_ASSERT_OFFSET(cursorSprite, 0x2520);
SHOP_ASSERT_OFFSET(stock, 0x2560);
SHOP_ASSERT_OFFSET(arr2584, 0x2584);
SHOP_ASSERT_OFFSET(icons, 0x25E4);
SHOP_ASSERT_OFFSET(window, 0x27DC);
SHOP_ASSERT_OFFSET(renderer, 0x2DB4);
SHOP_ASSERT_OFFSET(nextState, 0x2DE8);
typedef char __check_ShopMenu_size[(sizeof(ShopMenu) == 0x2DEC) ? 1 : -1];

extern "C" {
extern char vtbl_ConsMsg[];
extern char vtbl_StateMsg[];

extern const ShopRodata s_ShopState48_ShopState48_0;
extern const ShopEntry s_Goods_Van[];  /* = s_ShopState48_ShopState48_0.entries */
extern char vtbl_ArrayU8_92[];
extern const u32 g_VramFreeOffset;
extern char vtbl_ShopMenu[];
extern const char s_Txt_ShopState48_ShopState48_0[];  /* money format */
extern char s_Txt_ShopState48_ShopState48_1[];
extern const char s_Txt_ShopMenu_Update_0[];
extern ShopEntry g_ShopEntriesShown[];
extern char data_021bf9dc[];
extern char data_021bf9e0[];
extern char data_021bf9e4[];
extern char data_021bf9e8[];
extern char data_021bf9ec[];
extern GameData *g_GameData;
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
TalkScreenState *TalkScreenMain_Construct(TalkScreenState *self, StateMachine *owner, int id, StateArg *arg, int screen);
TalkScreenState *TalkScreenMain_DtorBody(TalkScreenState *self);
int TalkScreenMain_Update(TalkScreenState *self, ShopScene *scene);
void TalkScreenMain_DrawMain(TalkScreenState *self);
void TalkScreenMain_VBlank(TalkScreenState *self);
void TalkScreenMain_PostVBlank(TalkScreenState *self, int arg);
void *UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
void *_ZN12UiIconSpriteD1Ev(void *self);
void TextRenderer_Construct(TextRenderer *self, int main);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
int TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
void TextRenderer_PrintAt(TextRenderer *self, u16 chr, void *screen, int x, int y, const char *fmt, ...);
void TextWindow_Construct(TextWindow *self, int main);
void TextWindow_Setup(TextWindow *self, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(TextWindow *self, u16 *screen, int a2);
void TextWindow_SetScrollSpeed(TextWindow *self, u16 step, u16 slowStep);
void TextWindow_SetRows(TextWindow *self, int rows);
void TextWindow_ScrollTo(TextWindow *self, int a1);
void TextWindow_Update(TextWindow *self, int a1);
void TextWindow_Draw(TextWindow *self, int a1);
void TextWindow_LoadVram(TextWindow *self);
void TextWindow_AddItem(TextWindow *self, IconSpriteView *sprite);
BOOL Shop_IsGoodsAvailable(ShopStock *self, int item);
BOOL Shop_ApplyPurchase(ShopStock *self, int item);
void Shop_CalcBuyLimits(ShopStock *self, int icon, int variant, u32 price, int a4);
int Shop_Buy(ShopStock *self, Item item, u32 price, bool medals);
BOOL Shop_CanAfford(ShopStock *self, u32 price);
int Shop_IsSpecialGoodsAvailable(ShopStock *self, int item);
BOOL ShopMenu_Buy(ShopMenu *self, ShopScene *scene, const ShopEntry *e);
void ShopMenu_RebuildList(ShopMenu *self);
BOOL _Z12Item_GetNamePK4ItemPc(const Item *item, const u8 *a1);
void _Z8AddMoneyi(void);
void Fade_Start(int a0, int a1, int a2);
void ScriptMgr_RunScript(void *runner, int index, int a0, int a1, int a2, int a3, int a4, int a5,
                         int a6);
BOOL ScriptRunner_IsRunning(void *runner);
void *__cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void *dtor);

}  // extern "C"

u32 AddMoney(int amount);

/* This TU passes the tile number to Icon_LoadGraphic's u16 parameter without narrowing. */
typedef void (*LoadIconFn)(IconSpriteView *self, int icon, int variant, int tile, int palette, int mainScreen);
static inline int RbIconId(const int &id) { return id; }

/* Inlined destructor chain: text renderer, text window, icons, message block, base. */
static inline void ShopMenu_Destroy(ShopMenu *self) {
    HeapArrayU8_Destroy(&self->renderer.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 0x12, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->msg.Destroy();
    TalkScreenMain_DtorBody(self);
}

extern "C" {

}  // extern "C"

/* Talk window argument of the shop menu (as TalkArg45 in src/shop_02073e80.cpp). */
struct TalkArg48 : TalkArg {
    TalkArg48() {
        unk0 = 1;
        sub = TalkArgSub(0x1a, -1, 0x1a, -1, 0, 0, 0x22);
    }
};
#define SM_REG_BG0CNT (*(vu16 *)0x04000008)
void ListCursor_SetChr(ListCursor *self, u16 chr);


/* The constructor's view of the state (members as constructible objects, as ShopState45 in
 * src/shop_02073e80.cpp). A real constructor of a class with a destructible member (ShopIcons48): mwcc
 * then neither hoists nor CSEs `this`-based addresses in the front end, so the icon loop recomputes
 * `icons + icon * 0x1c` per use like the ROM (idioms [HX]). */
struct ShopBase48 {
    void *vtable;
    u8 rest[0x250C];

    ShopBase48(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x48, (StateArg *)&arg, 3);
        vtable = vtbl_ShopMenu;
    }
};

struct ShopMsg48 {
    ConsMsgObj m;
    ShopMsg48() { ConsMsg_Init(&m); }
    ~ShopMsg48() {}
};

struct ShopCursorButton48 {
    u8 raw[0x40];
    ShopCursorButton48() {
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

struct ShopNameBuf48 {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf48() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw48 { u32 raw[7]; };
struct ShopIcons48 {
    IconRaw48 icons[0x12];
    ~ShopIcons48() {}
    ShopIcons48() { __cxa_vec_ctor(icons, 0x12, 0x1c, (void *)UiIconSprite_Construct, (void *)_ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow48 {
    u8 raw[0x5D8];
    ShopWindow48() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText48 {
    u8 raw[0x30];
    ShopText48() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState48 : public ShopBase48 {
public:
    u8 started;
    u8 active;
    u8 fading;
    u8 pad2513;
    ConsMsgObj msg;
    u8 closing;
    u8 refresh;
    u8 pad251E[2];
    ShopCursorButton48 cursor;
    ShopStock stock;
    ShopNameBuf48 buf;
    ShopIcons48 icons;
    ShopWindow48 window;
    ShopText48 text;
    int prevState;
    int nextState;

    ShopState48(StateMachine *owner, int prevState);
};
typedef char __check_ShopState48_size[(sizeof(ShopState48) == 0x2DEC) ? 1 : -1];

#define S ((ShopMenu *)this)
/* 1 dead double: 4 pcodes at instruction selection, deleted before scheduling, so they
 * only move mwcc's 100-pcode block split (scheduling.md [GY], [FX]). */
static inline void ShopMenu_SplitBlock(void) {
    double d0 = 0.0;
}
// 0x0206e630
ShopState48::ShopState48(StateMachine *owner, int prev) : ShopBase48(owner, TalkArg48()) {
    ShopMenu_SplitBlock();
    S->prevState = prev;
    SM_REG_BG0CNT = (SM_REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&S->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&S->window, &S->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&S->window, 0x10, 0);
    u8 i;
    u8 n;
    u32 chr = g_VramFreeOffset >> 5;
    u32 chr1 = chr + 0x20;
    TextRenderer_SetArea0Chr(&S->renderer, chr1);
    TextRenderer_UseArea0(&S->renderer);
    TextRenderer_Print(&S->renderer, &S->screen, 0x12, 1, s_Txt_ShopState48_ShopState48_0, g_GameData->money);
    TextRenderer_SetArea1Chr(&S->renderer, chr1);
    TextRenderer_UseArea1(&S->renderer);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    int y = 0;
    u8 icon = 0;
    i = 0;
    n = 0;
    if (s_ShopState48_ShopState48_0.entries[0].text != -1) {
        do {
            int item = s_Goods_Van[i].item;
            if ((u32)(item - 0x7a) <= 0x11) {
                if (Shop_IsSpecialGoodsAvailable(&S->stock, item) == -1) {
                    y = (u8)(y - 2);
                    goto next;
                }
            } else if (!Shop_IsGoodsAvailable(&S->stock, item)) {
                y = (u8)(y - 2);
                goto next;
            }
            if (RbIconId(s_Goods_Van[i].icon.id) != -1) {
                Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], s_Goods_Van[i].icon.id, s_Goods_Van[i].icon.variant, icon * 4 + 0x20, icon, 1);
                S->icons[icon].pos.x = 0x2000;
                S->icons[icon].pos.y = (y * 8 + 8) << 8;
                S->icons[icon].pos.unkC = 3;
                ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                TextWindow_AddItem(&S->window, (IconSpriteView *)&icons.icons[icon]);
                icon++;
            } else {
                TextRenderer_Print(&S->renderer, &S->window, 3, y, ConsMsg_Get(&msg, s_Goods_Van[i].text + 0x1bf));
            }
            if (item != 0x77) {
                TextRenderer_Print(&S->renderer, &S->window, 0x16, y, s_Txt_ShopState48_ShopState48_1, s_Goods_Van[i].price);
            }
            g_ShopEntriesShown[n] = s_Goods_Van[i];
            n++;
        next:
            y = (u8)(y + 2);
            i++;
        } while (s_Goods_Van[i].text != -1);
    }
    TextWindow_SetRows(&S->window, n * 2);
    ListCursor_Init(&S->stock.cursor, &S->cursorSprite, 2, 5, n);
    S->closing = 0;
    ListCursor_SetChr(&S->stock.cursor, chr);
    S->started = 0;
    S->refresh = 0;
    ConsMsg_LoadBlock(&S->msg, 0, 8);
    Fade_Start(1, 1, 1);
    S->active = 0;
    S->fading = 0;
}
#undef S
extern "C" {

// 0x0206ebd0
ShopMenu *ShopMenu_Dtor(ShopMenu *self) {
    ShopMenu_Destroy(self);
    return self;
}

// 0x0206ec94
ShopMenu *ShopMenu_DeletingDtor(ShopMenu *self) {
    ShopMenu_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * Update: list rebuild after a fade, talk window, then the goods list. Moving the cursor
 * (cursor.unk18 cleared) posts the text of the new entry (special goods 0x7A..0x8B: text slots
 * from self->msg, then s_Txt_ShopMenu_Update_0; items: the buffer arr2584 filled by _Z12Item_GetNamePK4ItemPc;
 * icon -1: the goods name) and recomputes the limits; cancel (-1) leaves to prevState, a
 * selection buys (through the quantity selector when unkC != 0).
 */
// 0x0206ed60
BOOL ShopMenu_Update(ShopMenu *self, ShopScene *scene) {
    if (self->refresh) {
        if (Fade_IsActive(1)) {
            return FALSE;
        }
        ShopMenu_RebuildList(self);
        Fade_Start(1, 1, 1);
        self->refresh = 0;
    }
    if (TalkScreenMain_Update(self, scene)) {
        return TRUE;
    }
    if (Fade_IsActive(0)) {
        return FALSE;
    }
    if (ScriptRunner_IsRunning(scene->runner)) {
        return FALSE;
    }
    self->active = 1;
    if (!self->started) {
        self->started = 1;
        return FALSE;
    }
    TextWindow_Update(&self->window, 1);
    int idx;
    s8 sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        if ((u32)(g_ShopEntriesShown[idx].item - 0x7a) <= 0x11) {
            TextSlot_Set(0, ConsMsg_Get(&self->msg, g_ShopEntriesShown[idx].item - 0x7a));
            int n = Shop_IsSpecialGoodsAvailable(&self->stock, g_ShopEntriesShown[idx].item) + 0x12;
            if (n >= 0x28e) {
                n -= 0xf0;
            } else if (n >= 0x216) {
                n -= 0x78;
            }
            if (g_GameData->language == 0) {
                TextSlot_Set(1, ConsMsg_Get(&self->msg, n));
            }
            /*
             * StateMachine_PostText inlined here would create its message after the two
             * StateMachine_Post messages below (one inline level deeper), swapping the stack
             * slots: same idiom, written out.
             */
            u32 text = (u32)s_Txt_ShopMenu_Update_0;
            StateMachine_Post(self->owner, 8, text, 0, 0, 0);
        } else {
            if (g_ShopEntriesShown[idx].icon.id != -1) {
                Item item;
                item.unk3 = 1;
                item.id = g_ShopEntriesShown[idx].icon.id;
                item.variant = g_ShopEntriesShown[idx].icon.variant;
                if (_Z12Item_GetNamePK4ItemPc(&item, &self->Arr2584()->At(0))) {
                    StateMachine_Post(self->owner, 8, (u32)&self->Arr2584()->At(0), 0, 0, 0);
                }
            } else {
                ConsMsgObj msg;
                ConsMsg_LoadBlock(&msg, 0, 0xb);
                StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&msg, g_ShopEntriesShown[idx].text + 0x1bf),
                                  0, 0, 0);
            }
            Shop_CalcBuyLimits(&self->stock, g_ShopEntriesShown[idx].icon.id, g_ShopEntriesShown[idx].icon.variant,
                          g_ShopEntriesShown[idx].price, 0);
        }
    }
    if (idx == -1) {
        self->nextState = self->prevState;
        self->closing = 1;
        self->active = 0;
        ScriptMgr_RunScript(scene->runner, 0x397, 0, 0, 0, 0, 0, 0, 0);
        return TRUE;
    }
    if (sel != -1) {
        if (g_ShopEntriesShown[sel].unkC != 0) {
            if (!Shop_CanAfford(&self->stock, g_ShopEntriesShown[sel].price)) {
                ScriptMgr_RunScript(scene->runner, 0x399, 0, 0, 0, 0, 0, 0, 0);
                self->stock.cursor.selected = -1;
            } else if (self->stock.maxCount == 0) {
                ScriptMgr_RunScript(scene->runner, 0x39a, 0, 0, 0, 0, 0, 0, 0);
                self->stock.cursor.selected = -1;
            } else if (ListCursor_UpdateQuantity(&self->stock.cursor, &self->window, &self->renderer,
                                     g_ShopEntriesShown[sel].icon.id, self->stock.maxCount, 1)) {
                ShopMenu_Buy(self, scene, &g_ShopEntriesShown[sel]);
                TextRenderer_UseArea0(&self->renderer);
                TextRenderer_PrintAt(&self->renderer, (g_VramFreeOffset >> 5) + 0x20, &self->screen, 0x12, 1,
                              s_Txt_ShopState48_ShopState48_0, g_GameData->money);
                TextRenderer_UseArea1(&self->renderer);
            } else if (self->stock.cursor.selected == -1) {
                ScriptMgr_RunScript(scene->runner, 0x390, 0, 0, 0, 0, 0, 0, 0);
            }
        } else {
            ShopMenu_Buy(self, scene, &g_ShopEntriesShown[sel]);
            TextRenderer_UseArea0(&self->renderer);
            TextRenderer_PrintAt(&self->renderer, (g_VramFreeOffset >> 5) + 0x20, &self->screen, 0x12, 1,
                          s_Txt_ShopState48_ShopState48_0, g_GameData->money);
            TextRenderer_UseArea1(&self->renderer);
            self->stock.cursor.selected = -1;
        }
    }
    return FALSE;
}

// 0x0206f3c8
void ShopMenu_Draw(ShopMenu *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursorSprite);
    TextWindow_Draw(&self->window, 1);
}

// 0x0206f3fc
void ShopMenu_LoadVram(ShopMenu *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

// 0x0206f418
void ShopMenu_Leave(ShopMenu *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->closing && self->active) {
        if (!self->fading) {
            Fade_Start(6, 1, 1);
            Fade_Start(6, 1, 0);
            self->fading = 1;
        } else {
            StateArg sarg;
            sarg.unk0 = 0;
            StateMachine_ChangeState(self->owner, self->nextState, &sarg, 0);
            return;
        }
    }
    TalkScreenMain_PostVBlank(self, arg);
}

// 0x0206f4c4
BOOL ShopMenu_Buy(ShopMenu *self, ShopScene *scene, const ShopEntry *e) {
    Item item;
    item.id = e->icon.id;
    item.variant = e->icon.variant;
    item.unk3 = 0;
    if (e->item == 0x77) {
        self->nextState = 0x65;
        self->closing = 1;
        self->active = 1;
        return TRUE;
    }
    if (item.id == -1) {
        if (e->price > g_GameData->money) {
            ScriptMgr_RunScript(scene->runner, 0x399, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        BOOL refresh = Shop_ApplyPurchase(&self->stock, e->item);
        AddMoney(-e->price);
        ScriptMgr_RunScript(scene->runner, 0x398, 0, 0, 0, 0, 0, 0, 0);
        if (refresh) {
            Fade_Start(6, 1, 1);
            self->refresh = 1;
        }
        return TRUE;
    }
    if (e->price > g_GameData->money) {
        ScriptMgr_RunScript(scene->runner, 0x399, 0, 0, 0, 0, 0, 0, 0);
        return TRUE;
    }
    if (e->unkC == 0) {
        item.unk3 = 1;
    } else {
        item.unk3 = self->stock.cursor.ones + self->stock.cursor.tens * 10;
    }
    switch (Shop_Buy(&self->stock, item, e->price, 0)) {
    case 1:
        ScriptMgr_RunScript(scene->runner, 0x395, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 2:
        ScriptMgr_RunScript(scene->runner, 0x395, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 3:
        ScriptMgr_RunScript(scene->runner, 0x395, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 4:
        ScriptMgr_RunScript(scene->runner, 0x395, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 5:
        ScriptMgr_RunScript(scene->runner, 0x392, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 6:
        ScriptMgr_RunScript(scene->runner, 0x391, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 7:
        ScriptMgr_RunScript(scene->runner, 0x394, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 8:
        ScriptMgr_RunScript(scene->runner, 0x393, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 9:
        ScriptMgr_RunScript(scene->runner, 0x39A, 0, 0, 0, 0, 0, 0, 0);
        return TRUE;
    }
    BOOL refresh = Shop_ApplyPurchase(&self->stock, e->item);
    self->stock.cursor.unk18 = 0;
    if (refresh) {
        Fade_Start(6, 1, 1);
        self->refresh = 1;
    }
    return FALSE;
}

// 0x0206f8b8
void ShopMenu_RebuildList(ShopMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&self->window, &self->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    TextRenderer_SetArea1Chr(&self->renderer, (g_VramFreeOffset >> 5) + 0x20);
    TextRenderer_UseArea1(&self->renderer);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    int y = 0;
    u8 i = 0;
    u8 icon = 0;
    u8 n = 0;
    if (s_ShopState48_ShopState48_0.entries[0].text != -1) {
        do {
            int item = s_Goods_Van[i].item;
            if ((u32)(item - 0x7a) <= 0x11) {
                if (Shop_IsSpecialGoodsAvailable(&self->stock, item) == -1) {
                    y = (u8)(y - 2);
                    goto next;
                }
            } else if (!Shop_IsGoodsAvailable(&self->stock, item)) {
                y = (u8)(y - 2);
                goto next;
            }
            if (RbIconId(s_Goods_Van[i].icon.id) != -1) {
                Icon_LoadGraphic(&self->icons[icon], s_Goods_Van[i].icon.id, s_Goods_Van[i].icon.variant, icon * 4 + 0x20, icon, 1);
                self->icons[icon].pos.x = 0x2000;
                self->icons[icon].pos.y = (y * 8 + 8) << 8;
                self->icons[icon].pos.unkC = 3;
                self->icons[icon].SetVisible(1);
                TextWindow_AddItem(&self->window, &self->icons[icon]);
                icon++;
            } else {
                TextRenderer_Print(&self->renderer, &self->window, 3, y, ConsMsg_Get(&msg, s_Goods_Van[i].text + 0x1bf));
            }
            if (item != 0x77) {
                TextRenderer_Print(&self->renderer, &self->window, 0x16, y, s_Txt_ShopState48_ShopState48_1, s_Goods_Van[i].price);
            }
            g_ShopEntriesShown[n] = s_Goods_Van[i];
            n++;
        next:
            y = (u8)(y + 2);
            i++;
        } while (s_Goods_Van[i].text != -1);
    }
    TextWindow_ScrollTo(&self->window, 0);
    TextWindow_SetRows(&self->window, n * 2);
    ListCursor_Init(&self->stock.cursor, &self->cursorSprite, 2, 5, n);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void ShopMenu_Dtor(void);
void ShopMenu_DeletingDtor(void);
void ShopMenu_Update(void);
void TalkScreenMain_Draw(void);
void ShopMenu_Draw(void);
void ShopMenu_LoadVram(void);
void ShopMenu_Leave(void);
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
extern const MenuTemplates s_ShopState48_ShopState48_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_Van[] = {
    {  0, { 333, 0 }, 1,    500,  -1 },
    {  1, { 351, 0 }, 1,   1000,  -1 },
    {  2, { 332, 0 }, 1,   1000,  -1 },
    {  3, { 350, 0 }, 1,   2000,  -1 },
    {  4, { 308, 1 }, 0,  50000,  96 },
    {  5, { 308, 2 }, 0, 100000,  97 },
    {  6, { 309, 1 }, 0,  50000,  98 },
    {  7, { 309, 2 }, 0, 100000,  99 },
    {  8, { 311, 1 }, 0, 200000, 100 },
    {  9, { 311, 2 }, 0, 500000, 101 },
    { 10, { 312, 1 }, 0, 200000, 102 },
    { 11, { 312, 2 }, 0, 500000, 103 },
    { 12, { -1, 0 },  0,   5000, 117 },
    { 13, { -1, 0 },  0,  10000, 118 },
    { 14, { -1, 0 },  0,    100, 122 },
    { 14, { -1, 0 },  0,    100, 123 },
    { 14, { -1, 0 },  0,    100, 124 },
    { 14, { -1, 0 },  0,    100, 125 },
    { 14, { -1, 0 },  0,    100, 126 },
    { 14, { -1, 0 },  0,    100, 127 },
    { 14, { -1, 0 },  0,    100, 128 },
    { 14, { -1, 0 },  0,    100, 129 },
    { 14, { -1, 0 },  0,    100, 130 },
    { 14, { -1, 0 },  0,    100, 131 },
    { 14, { -1, 0 },  0,    100, 132 },
    { 14, { -1, 0 },  0,    100, 133 },
    { 14, { -1, 0 },  0,    100, 134 },
    { 14, { -1, 0 },  0,    100, 135 },
    { 14, { -1, 0 },  0,    100, 136 },
    { 14, { -1, 0 },  0,    100, 137 },
    { 14, { -1, 0 },  0,    100, 138 },
    { 14, { -1, 0 },  0,    100, 139 },
    { 15, { -1, 0 },  0,      0, 119 },
    { -1, { -1, 0 },  0,      0,  -1 },
};
extern const MenuTemplates s_MenuTemplates_0214f220 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 4 }, { 3 }, { 2 } } };
u32 data_021865b4[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_ShopMenu[] = {
    (void *)ShopMenu_Dtor, (void *)ShopMenu_DeletingDtor, (void *)ShopMenu_Update,
    (void *)TalkScreenMain_Draw, (void *)ShopMenu_Draw, (void *)ShopMenu_LoadVram,
    (void *)ShopMenu_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, (void *)ArrayU8x92_Dtor, (void *)ArrayU8x92_DeletingDtor,
    (void *)_ZN5ArrayIhLi92EE5BeginEv, (void *)_ZNK5ArrayIhLi92EE5BeginEv, (void *)_ZN5ArrayIhLi92EE3EndEv,
    (void *)_ZNK5ArrayIhLi92EE3EndEv, (void *)_ZNK5ArrayIhLi92EE4SizeEv, (void *)_ZN5ArrayIhLi92EE2AtEi,
    (void *)_ZNK5ArrayIhLi92EE2AtEi, (void *)_ZNK5ArrayIhLi92EE6OffsetEv, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv,
    (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev, NULL,
    NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev,
    NULL, NULL, (void *)_ZN11UiTouchBaseD1Ev,
    (void *)_ZN11UiTouchBaseD0Ev, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv,
    (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE6OffsetEv,
};
char s_Txt_ShopState48_ShopState48_0[] = "%10dG";
char s_Txt_ShopState48_ShopState48_1[] = "%6dG";
char s_Txt_ShopMenu_Update_0[] = "\xff \n\xff!";
u32 g_ShopEntriesShown[1];
u32 data_021bf9dc[1];
u32 data_021bf9e0[1];
u32 data_021bf9e4[1];
u32 data_021bf9e8[1];
u32 data_021bf9ec[149];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
