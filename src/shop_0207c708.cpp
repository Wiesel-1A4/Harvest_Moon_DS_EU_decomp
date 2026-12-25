// Shop state 0x4B (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/data_table.h"

/*
 * State 0x4B (vtable vtbl_Shop4B): goods bought with medals (AddMedals); the recipe books
 * (goods 0x12) show a title per language.
 */
struct Shop4B : TalkScreenState {
    u8 started;             /* 0x2510: first update done */
    u8 active;              /* 0x2511: set by every update until leaving */
    u8 fading;              /* 0x2512: fade-out started (vfunc18) */
    u8 unk2513[4];          /* 0x2513 */
    u8 leaving;             /* 0x2517 */
    UiButton cursor;        /* 0x2518 */
    ShopStock stock;        /* 0x2558 */
    Array<u8, 92> buf;      /* 0x257C: item name text (_Z12Item_GetNamePK4ItemPc) */
    IconSpriteView icons[17];  /* 0x25DC: item icons of the entries */
    TextWindow window;      /* 0x27B8 */
    TextRenderer text;      /* 0x2D90 */
    int nextState;          /* 0x2DC0: constructor argument */
    int leaveState;         /* 0x2DC4 */
};

SHOP_ASSERT_OFFSET(Shop4B, cursor, 0x2518);
SHOP_ASSERT_OFFSET(Shop4B, stock, 0x2558);
SHOP_ASSERT_OFFSET(Shop4B, icons, 0x25DC);
SHOP_ASSERT_OFFSET(Shop4B, window, 0x27B8);
SHOP_ASSERT_OFFSET(Shop4B, nextState, 0x2DC0);

/* Static data of this TU (.rodata at s_ShopState4B_ShopState4B_0): the goods table at +0xF4. */
struct Shop4BData {
    u8 unk0[0xF4];
    ShopEntry items[1];  /* 0xF4 (s_Goods_Roller) */
};

u32 AddMedals(int amount);

extern "C" {

extern const Shop4BData s_ShopState4B_ShopState4B_0;   /* .rodata of this TU */
extern ShopEntry s_Goods_Roller[];  /* = s_ShopState4B_ShopState4B_0.items (not const: the constructor reloads entry fields after calls) */
extern char vtbl_ConsMsg[];
extern char vtbl_ArrayU8_92[];
extern char vtbl_Shop4B[];        /* vtable */
extern const char s_Fmt_ShopState4B_ShopState4B_0[];  /* "%10d" */
extern const char s_Txt_Shop4B_Update_FR[];
extern const char s_Txt_Shop4B_Update_1_FR[];
extern const char s_Txt_Shop4B_Update_2_FR[];
extern const char s_Txt_Shop4B_Update_3_FR[];
extern const char s_Txt_Shop4B_Update_4_FR[];
extern const char s_Txt_Shop4B_Update_5_FR[];
extern const char s_Txt_Shop4B_Update_6_FR[];
extern const char s_Txt_Shop4B_Update_DE[];
extern const char s_Txt_Shop4B_Update_1_DE[];
extern const char s_Txt_Shop4B_Update_2_DE[];
extern const char s_Txt_Shop4B_Update_3_DE[];
extern const char s_Txt_Shop4B_Update_4_DE[];
extern const char s_Txt_Shop4B_Update_5_DE[];
extern const char s_Txt_Shop4B_Update_6_DE[];
extern const char s_Txt_Shop4B_Update_IT[];
extern const char s_Txt_Shop4B_Update_1_IT[];
extern const char s_Txt_Shop4B_Update_2_IT[];
extern const char s_Txt_Shop4B_Update_3_IT[];
extern const char s_Txt_Shop4B_Update_4_IT[];
extern const char s_Txt_Shop4B_Update_5_IT[];
extern const char s_Txt_Shop4B_Update_6_IT[];
extern const char s_Txt_Shop4B_Update_ES[];
extern const char s_Txt_Shop4B_Update_1_ES[];
extern const char s_Txt_Shop4B_Update_2_ES[];
extern const char s_Txt_Shop4B_Update_3_ES[];
extern const char s_Txt_Shop4B_Update_4_ES[];
extern const char s_Txt_Shop4B_Update_5_ES[];
extern const char s_Txt_Shop4B_Update_6_ES[];
extern const char s_Txt_Shop4B_Update_EN[];
extern const char s_Txt_Shop4B_Update_1_EN[];
extern const char s_Txt_Shop4B_Update_2_EN[];
extern const char s_Txt_Shop4B_Update_3_EN[];
extern const char s_Txt_Shop4B_Update_4_EN[];
extern const char s_Txt_Shop4B_Update_5_EN[];
extern const char s_Txt_Shop4B_Update_6_EN[];
extern ShopEntry g_Shop4BEntriesShown[];   /* the entries shown (.bss) */
extern char data_021c0a14[];
extern char data_021c0a18[];
extern char data_021c0a1c[];
extern char data_021c0a20[];
void TextWindow_Update(TextWindow *self, int a1);
void Shop_CalcBuyLimits(ShopStock *self, int icon, int variant, u32 price, BOOL medals);
BOOL Shop_CanAffordMedals(ShopStock *self, u32 price);
int Shop4B_Buy(Shop4B *self, ShopScene *scene, const ShopEntry *e);

}  // extern "C"

/*
 * The constructor as a real C++ class ([SC]/[SH]): base and members are stand-ins with inline
 * constructors; the icon-array member has a user-declared empty destructor (without it mwcc
 * shares &icons[k] between the calls); the goods table is read as a non-const array.
 */
struct TalkArg4B : TalkArg {
    TalkArg4B() {
        unk0 = 1;
        sub = TalkArgSub(0xa8, -1, 0xa8, -1, 0, 0, 0x2b);
    }
};

struct ShopBase4B {
    void *vtable;
    u8 rest[0x250C];

    ShopBase4B(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x4b, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop4B;
    }
};

struct ShopCursorButton4B {
    u8 raw[0x40];
    ShopCursorButton4B() {
        UiButton *p = (UiButton *)this;
        UiButtonSprite_ConstructAt(p, 0, 0, 0, 0, 0);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = -16;
        p->touch.y = -4;
        p->touch.w = 16;
        p->touch.h = 16;
        p->touch.state = 0;
        *(void **)this = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
};

struct ShopNameBuf4B {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf4B() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw4B { u32 raw[7]; };
struct ShopIcons4B {
    IconRaw4B icons[17];
    ~ShopIcons4B() {}
    ShopIcons4B() { __cxa_vec_ctor(icons, 17, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow4B {
    u8 raw[0x5D8];
    ShopWindow4B() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText4B {
    u8 raw[0x30];
    ShopText4B() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState4B : public ShopBase4B {
public:
    u8 started;
    u8 active;
    u8 fading;
    u8 unk2513[4];
    u8 leaving;
    ShopCursorButton4B cursor;
    ShopStock stock;
    ShopNameBuf4B buf;
    ShopIcons4B icons;
    ShopWindow4B window;
    ShopText4B text;
    int nextState;
    int leaveState;

    ShopState4B(StateMachine *owner, int next);
};

SHOP_ASSERT_OFFSET(ShopState4B, icons, 0x25DC);
SHOP_ASSERT_OFFSET(ShopState4B, nextState, 0x2DC0);

#define S ((Shop4B *)this)
// 0x0207c708
ShopState4B::ShopState4B(StateMachine *owner, int next) : ShopBase4B(owner, TalkArg4B()), nextState(next) {
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&S->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&S->window, &S->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&S->window, 0x10, 0);
    u32 chr = g_VramFreeOffset >> 5;
    u32 chr2 = chr + 0x20;
    TextRenderer_SetArea0Chr(&S->text, chr2);
    TextRenderer_UseArea0(&S->text);
    if (g_GameData->language) {
        TextRenderer_Print(&S->text, &S->screen, 0x12, 1, s_Fmt_ShopState4B_ShopState4B_0, g_GameData->medals);
    }
    TextRenderer_SetArea1Chr(&S->text, chr2);
    TextRenderer_UseArea1(&S->text);
    u8 y = 0;
    u8 i = 0;
    u8 icon = 0;
    u8 n = 0;
    if (s_ShopState4B_ShopState4B_0.items[0].text != -1) {
        do {
            if (!Shop_IsGoodsAvailable(&S->stock, s_Goods_Roller[i].item)) {
                y -= 2;
            } else {
                if (s_Goods_Roller[i].icon.id != -1) {
                    TextRenderer_Print(&S->text, &S->window, 0x12, y, s_Fmt_ShopState4B_ShopState4B_0, s_Goods_Roller[i].price);
                    Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], s_Goods_Roller[i].icon.id, 0, icon * 4 + 0x20, icon, 1);
                    S->icons[icon].pos.x = 0x2000;
                    S->icons[icon].pos.y = (y * 8 + 8) << 8;
                    S->icons[icon].pos.unkC = 3;
                    ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                    TextWindow_AddItem(&S->window, (IconSpriteView *)&icons.icons[icon]);
                    icon++;
                }
                g_Shop4BEntriesShown[n] = s_Goods_Roller[i];
                n++;
            }
            y += 2;
            i++;
        } while (s_Goods_Roller[i].text != -1);
    }
    TextWindow_SetRows(&S->window, n * 2);
    ListCursor_Init(&S->stock.cursor, &S->cursor, 2, 5, n);
    leaving = 0;
    ListCursor_SetChr(&S->stock.cursor, chr);
    started = 0;
    Fade_Start(1, 1, 1);
    active = 0;
    fading = 0;
}
#undef S
extern "C" {

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop4B_Destroy(Shop4B *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 17, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    TalkScreenMain_DtorBody(self);
}

/* D1 */
// 0x0207cbe0
Shop4B *Shop4B_Dtor(Shop4B *self) {
    Shop4B_Destroy(self);
    return self;
}

/* D0 */
// 0x0207cc88
Shop4B *Shop4B_DeletingDtor(Shop4B *self) {
    Shop4B_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Redraws the player's medals (not in language 0). */
static inline void Shop4B_DrawMedals(Shop4B *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, (g_VramFreeOffset >> 5) + 0x20, &self->screen, 0x12, 1, s_Fmt_ShopState4B_ShopState4B_0,
                      g_GameData->medals);
    }
    TextRenderer_UseArea1(&self->text);
}

/* Posts text `t` (message 8). */
#define SHOP4B_TEXT(t)                                      \
    {                                                       \
        u32 text = (u32)(t);                                \
        StateMachine_Post(self->owner, 8, text, 0, 0, 0);   \
    }

/* Title of book `variant` (0: selling price book, 1..6: Cooking 101) in one language. */
#define SHOP4B_BOOKS(t0, t1, t2, t3, t4, t5, t6)            \
    switch (g_Shop4BEntriesShown[idx].icon.variant) {              \
    case 0:                                                 \
        SHOP4B_TEXT(t0)                                     \
        break;                                              \
    case 1:                                                 \
        SHOP4B_TEXT(t1)                                     \
        break;                                              \
    case 2:                                                 \
        SHOP4B_TEXT(t2)                                     \
        break;                                              \
    case 3:                                                 \
        SHOP4B_TEXT(t3)                                     \
        break;                                              \
    case 4:                                                 \
        SHOP4B_TEXT(t4)                                     \
        break;                                              \
    case 5:                                                 \
        SHOP4B_TEXT(t5)                                     \
        break;                                              \
    case 6:                                                 \
        SHOP4B_TEXT(t6)                                     \
        break;                                              \
    }

/*
 * Update: shows the name of the entry under the cursor once (the books, goods 0x12: a title per
 * language and variant) and computes its limits, leaves (script 0x3DB) when the list returns -1;
 * a chosen entry with unkC set needs the medals (else script 0x3DC) and room (else script 0x3DD)
 * and a quantity (script 0x3D5 when cancelled), the others are bought directly.
 */
// 0x0207cd38
int Shop4B_Update(Shop4B *self, ShopScene *scene) {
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
    TextWindow_Update(&self->window, 0);
    int idx;
    s8 sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        int item = g_Shop4BEntriesShown[idx].icon.id;
        if (item != -1) {
            if (item == 0x12) {
                if (g_GameData->language == 2) {
                    SHOP4B_BOOKS(s_Txt_Shop4B_Update_FR, s_Txt_Shop4B_Update_1_FR, s_Txt_Shop4B_Update_2_FR, s_Txt_Shop4B_Update_3_FR, s_Txt_Shop4B_Update_4_FR,
                                 s_Txt_Shop4B_Update_5_FR, s_Txt_Shop4B_Update_6_FR)
                } else if (g_GameData->language == 3) {
                    SHOP4B_BOOKS(s_Txt_Shop4B_Update_DE, s_Txt_Shop4B_Update_1_DE, s_Txt_Shop4B_Update_2_DE, s_Txt_Shop4B_Update_3_DE, s_Txt_Shop4B_Update_4_DE,
                                 s_Txt_Shop4B_Update_5_DE, s_Txt_Shop4B_Update_6_DE)
                } else if (g_GameData->language == 4) {
                    SHOP4B_BOOKS(s_Txt_Shop4B_Update_IT, s_Txt_Shop4B_Update_1_IT, s_Txt_Shop4B_Update_2_IT, s_Txt_Shop4B_Update_3_IT, s_Txt_Shop4B_Update_4_IT,
                                 s_Txt_Shop4B_Update_5_IT, s_Txt_Shop4B_Update_6_IT)
                } else if (g_GameData->language == 5) {
                    SHOP4B_BOOKS(s_Txt_Shop4B_Update_ES, s_Txt_Shop4B_Update_1_ES, s_Txt_Shop4B_Update_2_ES, s_Txt_Shop4B_Update_3_ES, s_Txt_Shop4B_Update_4_ES,
                                 s_Txt_Shop4B_Update_5_ES, s_Txt_Shop4B_Update_6_ES)
                } else if (g_GameData->language == 1) {
                    SHOP4B_BOOKS(s_Txt_Shop4B_Update_EN, s_Txt_Shop4B_Update_1_EN, s_Txt_Shop4B_Update_2_EN, s_Txt_Shop4B_Update_3_EN, s_Txt_Shop4B_Update_4_EN,
                                 s_Txt_Shop4B_Update_5_EN, s_Txt_Shop4B_Update_6_EN)
                }
            } else {
                Item it;
                it.id = item;
                it.variant = g_Shop4BEntriesShown[idx].icon.variant;
                it.unk3 = 1;
                if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                    StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
                }
            }
        }
        Shop_CalcBuyLimits(&self->stock, g_Shop4BEntriesShown[idx].icon.id, g_Shop4BEntriesShown[idx].icon.variant,
                      g_Shop4BEntriesShown[idx].price, 1);
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x3db);
        return 1;
    }
    if (sel != -1) {
        if (g_Shop4BEntriesShown[sel].unkC != 0) {
            if (!Shop_CanAffordMedals(&self->stock, g_Shop4BEntriesShown[sel].price)) {
                Shop_RunScript(scene, 0x3dc);
                self->stock.cursor.unk18 = 0;
                self->stock.cursor.selected = -1;
            } else if (self->stock.maxCount == 0) {
                Shop_RunScript(scene, 0x3dd);
                self->stock.cursor.unk18 = 0;
                self->stock.cursor.selected = -1;
            } else if (ListCursor_UpdateQuantity(&self->stock.cursor, &self->window, &self->text, g_Shop4BEntriesShown[sel].icon.id,
                                     self->stock.maxCount, 1)) {
                Shop4B_Buy(self, scene, &g_Shop4BEntriesShown[sel]);
                Shop4B_DrawMedals(self);
            } else if (self->stock.cursor.selected == -1) {
                Shop_RunScript(scene, 0x3d5);
            }
        } else {
            Shop4B_Buy(self, scene, &g_Shop4BEntriesShown[sel]);
            Shop4B_DrawMedals(self);
            self->stock.cursor.selected = -1;
        }
    }
    return 0;
}

/* Draw */
// 0x0207e078
void Shop4B_Draw(Shop4B *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x0207e0ac
void Shop4B_LoadVram(Shop4B *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x0207e0c8
void Shop4B_Leave(Shop4B *self, ShopScene *scene) {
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

/* Rebuilds the goods list (the entries whose condition holds; prices, icons) and the medals. */
#define SHOP4B_REBUILD()                                                                            \
    {                                                                                               \
        TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x40);                                       \
        TextWindow_FillFrame(&self->window, &self->screen.Arr()->At(0), 3);                                \
        TextWindow_SetScrollSpeed(&self->window, 0x10, 0);                                                      \
        u32 chr = (g_VramFreeOffset >> 5) + 0x20;                                                          \
        TextRenderer_SetArea0Chr(&self->text, chr);                                                            \
        TextRenderer_UseArea0(&self->text);                                                                 \
        if (g_GameData->language) {                                                              \
            TextRenderer_Print(&self->text, &self->screen, 0x12, 1, s_Fmt_ShopState4B_ShopState4B_0, g_GameData->medals); \
        }                                                                                           \
        TextRenderer_SetArea1Chr(&self->text, chr);                                                            \
        TextRenderer_UseArea1(&self->text);                                                                 \
        u8 y = 0;                                                                                   \
        u8 i = 0;                                                                                   \
        u8 icon = 0;                                                                                \
        u8 n = 0;                                                                                   \
        if (s_ShopState4B_ShopState4B_0.items[0].text != -1) {                                                    \
            do {                                                                                    \
                IconSpriteView *ic;                                                                    \
                const ShopEntry *p = &s_Goods_Roller[i];                                             \
                if (!Shop_IsGoodsAvailable(&self->stock, p->item)) {                                        \
                    y -= 2;                                                                         \
                } else {                                                                            \
                    if (p->icon.id != -1) {                                                         \
                        TextRenderer_Print(&self->text, &self->window, 0x12, y, s_Fmt_ShopState4B_ShopState4B_0, p->price); \
                        ic = &self->icons[icon];                                                    \
                        Icon_LoadGraphic(ic, p->icon.id, 0, icon * 4 + 0x20, icon, 1);                 \
                        self->icons[icon].pos.x = 0x2000;                                           \
                        self->icons[icon].pos.y = (y * 8 + 8) << 8;                                 \
                        self->icons[icon].pos.unkC = 3;                                             \
                        ic->SetVisible(1);                                                          \
                        TextWindow_AddItem(&self->window, ic);                                           \
                        icon++;                                                                     \
                    }                                                                               \
                    g_Shop4BEntriesShown[n] = *p;                                                          \
                    n++;                                                                            \
                }                                                                                   \
                y += 2;                                                                             \
                i++;                                                                                \
            } while (s_Goods_Roller[i].text != -1);                                                  \
        }                                                                                           \
        TextWindow_ScrollTo(&self->window, 0);                                                            \
        TextWindow_SetRows(&self->window, n * 2);                                                        \
        ListCursor_Init(&self->stock.cursor, &self->cursor, 2, 5, n);                                 \
    }

/*
 * Buys entry `e` with medals: entries 3..9 are paid and applied directly (Shop_ApplyPurchase, script
 * 0x3D6) and rebuild the list; the others are bought through Shop_Buy (result script; 9 =
 * no room ends there) and rebuild the list when Shop_ApplyPurchase says so.
 */
// 0x0207e174
int Shop4B_Buy(Shop4B *self, ShopScene *scene, const ShopEntry *e) {
    Item item;
    item.id = e->icon.id;
    item.variant = 0;
    item.unk3 = 0;
    if ((u16)(s16)(e->text - 3) <= 6) {
        if (e->price > g_GameData->medals) {
            Shop_RunScript(scene, 0x3dc);
            return 1;
        }
        AddMedals(e->price * -1);
        Shop_ApplyPurchase(&self->stock, e->item);
        Shop_RunScript(scene, 0x3d6);
        SHOP4B_REBUILD();
        return 1;
    }
    if (e->price > g_GameData->medals) {
        Shop_RunScript(scene, 0x3dc);
        return 1;
    }
    if (e->unkC == 0) {
        item.unk3 = 1;
    } else {
        item.unk3 = self->stock.cursor.tens * 10 + self->stock.cursor.ones;
    }
    switch (Shop_Buy(&self->stock, item, e->price, 1)) {
    case 0:
        break;
    case 1:
        Shop_RunScript(scene, 0x3da);
        break;
    case 2:
        Shop_RunScript(scene, 0x3da);
        break;
    case 3:
        Shop_RunScript(scene, 0x3da);
        break;
    case 4:
        Shop_RunScript(scene, 0x3da);
        break;
    case 5:
        Shop_RunScript(scene, 0x3da);
        break;
    case 6:
        Shop_RunScript(scene, 0x3d7);
        break;
    case 7:
        Shop_RunScript(scene, 0x3d9);
        break;
    case 8:
        Shop_RunScript(scene, 0x3d8);
        break;
    case 9:
        Shop_RunScript(scene, 0x3dd);
        return 1;
    }
    BOOL rebuild = Shop_ApplyPurchase(&self->stock, e->item);
    self->stock.cursor.unk18 = 0;
    if (rebuild) {
        SHOP4B_REBUILD();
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
void Shop4B_Dtor(void);
void Shop4B_DeletingDtor(void);
void Shop4B_Update(void);
void TalkScreenMain_Draw(void);
void Shop4B_Draw(void);
void Shop4B_LoadVram(void);
void Shop4B_Leave(void);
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
extern const MenuTemplates s_ShopState4B_ShopState4B_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_Roller[] = {
    {  0, { 203, 0 }, 1, 0x00001F4,  -1 },
    {  1, { 208, 0 }, 1, 0x00003E8,  -1 },
    {  2, { 213, 0 }, 1, 0x0000096,  -1 },
    { 10, { 385, 0 }, 1, 0x00003E8,  -1 },
    { 11, { 293, 0 }, 0, 0x00003E8, 104 },
    { 12, { 298, 0 }, 0, 0x00007D0, 105 },
    { 13, { 299, 0 }, 0, 0x0001388, 106 },
    { 14, { 296, 0 }, 0, 0x000FFFF, 107 },
    { 15, { 300, 0 }, 0, 0x5F5E100, 108 },
    { 16, { 301, 0 }, 0, 0x5F5E100, 109 },
    { -1, { -1, 0 },  0, 0x0000000,  -1 },
};
u32 data_02187a10[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Shop4B[] = {
    (void *)Shop4B_Dtor, (void *)Shop4B_DeletingDtor, (void *)Shop4B_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop4B_Draw, (void *)Shop4B_LoadVram,
    (void *)Shop4B_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, (void *)ArrayU8x92_Dtor, (void *)ArrayU8x92_DeletingDtor,
    (void *)_ZN5ArrayIhLi92EE5BeginEv, (void *)_ZNK5ArrayIhLi92EE5BeginEv, (void *)_ZN5ArrayIhLi92EE3EndEv,
    (void *)_ZNK5ArrayIhLi92EE3EndEv, (void *)_ZNK5ArrayIhLi92EE4SizeEv, (void *)_ZN5ArrayIhLi92EE2AtEi,
    (void *)_ZNK5ArrayIhLi92EE2AtEi, (void *)_ZNK5ArrayIhLi92EE6OffsetEv, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)_ZN12UiButtonBaseD1Ev,
    (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv,
    (void *)_ZN12UiButtonBase7VFunc10Ev, NULL, NULL,
    (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL,
    NULL, (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev,
    NULL, NULL, (void *)HeapArrayU8_Dtor,
    (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst,
    (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size,
    (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset,
    NULL, NULL, (void *)Vt02174868_Dtor,
    (void *)Vt02174868_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)HeapArrayU16_Dtor,
    (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv, (void *)_ZNK9HeapArrayItE5BeginEv,
    (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE4SizeEv,
    (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE6OffsetEv,
};
char s_Fmt_ShopState4B_ShopState4B_0[] = "%10d";
char s_Txt_Shop4B_Update_FR[] = "Livre des prix de vente\nTu peux regarder les prix de\nvente des diff\xc2rents objets.";
char s_Txt_Shop4B_Update_1_FR[] = "Cuisine 101 : 1\nRecettes po\xc3le";
char s_Txt_Shop4B_Update_2_FR[] = "Cuisine 101 : 2\nRecettes marmite";
char s_Txt_Shop4B_Update_3_FR[] = "Cuisine 101 : 3\nRecettes four";
char s_Txt_Shop4B_Update_4_FR[] = "Cuisine 101 : 4\nRecettes mixeur";
char s_Txt_Shop4B_Update_5_FR[] = "Cuisine 101 : 5\nRecettes cocotte-minute";
char s_Txt_Shop4B_Update_6_FR[] = "Cuisine 101 : 6\nRecettes sans ustensiles";
char s_Txt_Shop4B_Update_DE[] = "Preisliste\nDu kannst dir die Preise\nder Objekte ansehen.";
char s_Txt_Shop4B_Update_1_DE[] = "Kochen 101: 1\nBratpfannen-Gerichte";
char s_Txt_Shop4B_Update_2_DE[] = "Kochen 101: 2\nTopfgerichte";
char s_Txt_Shop4B_Update_3_DE[] = "Kochen 101: 3\nOfengerichte";
char s_Txt_Shop4B_Update_4_DE[] = "Kochen 101: 3\nGerichte f\xd0r K\xd0" "chenmaschine";
char s_Txt_Shop4B_Update_5_DE[] = "Kochen 101: 3\nD\xbfmpfer-Gerichte";
char s_Txt_Shop4B_Update_6_DE[] = "Kochen 101: 3\nGerichte ohne Hilfsmittel";
char s_Txt_Shop4B_Update_IT[] = "Registro dei prezzi\nPuoi controllare il prezzo\ndi vari oggetti.";
char s_Txt_Shop4B_Update_1_IT[] = "Lezioni di cucina: 1\nricette in padella";
char s_Txt_Shop4B_Update_2_IT[] = "Lezioni di cucina: 2\nricette in pentola";
char s_Txt_Shop4B_Update_3_IT[] = "Lezioni di cucina: 3\nricette al forno";
char s_Txt_Shop4B_Update_4_IT[] = "Lezioni di cucina: 4\nricette con il mixer";
char s_Txt_Shop4B_Update_5_IT[] = "Lezioni di cucina: 5\nricette al vapore";
char s_Txt_Shop4B_Update_6_IT[] = "Lezioni di cucina: 6\nricette senza utensili";
char s_Txt_Shop4B_Update_ES[] = "Libro de precios\nPuedes buscar los precios\nde varios art\xc5" "culos.";
char s_Txt_Shop4B_Update_1_ES[] = "Cocinando: 1\nRecetas para sart\xc2n";
char s_Txt_Shop4B_Update_2_ES[] = "Cocinando: 2\nRecetas para olla";
char s_Txt_Shop4B_Update_3_ES[] = "Cocinando: 3\nRecetas para horno";
char s_Txt_Shop4B_Update_4_ES[] = "Cocinando: 4\nRecetas para batidora";
char s_Txt_Shop4B_Update_5_ES[] = "Cocinando: 5\nRecetas para vaporera";
char s_Txt_Shop4B_Update_6_ES[] = "Cocinando: 6\nRecetas sin utensilios";
char s_Txt_Shop4B_Update_EN[] = "Selling Price Book\nYou can look up selling prices\nof various items.";
char s_Txt_Shop4B_Update_1_EN[] = "Cooking 101: 1\nFrying Pan Recipes";
char s_Txt_Shop4B_Update_2_EN[] = "Cooking 101: 2\nPot Recipes";
char s_Txt_Shop4B_Update_3_EN[] = "Cooking 101: 3\nOven Recipes";
char s_Txt_Shop4B_Update_4_EN[] = "Cooking 101: 4\nMixer Recipes";
char s_Txt_Shop4B_Update_5_EN[] = "Cooking 101: 5\nSteamer Recipes";
char s_Txt_Shop4B_Update_6_EN[] = "Cooking 101: 6\nNo Tool Recipes";
u32 g_Shop4BEntriesShown[1];
u32 data_021c0a14[1];
u32 data_021c0a18[1];
u32 data_021c0a1c[1];
u32 data_021c0a20[98];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
