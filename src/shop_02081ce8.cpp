// Shop state 0x43 (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/data_table.h"

/*
 * State 0x43 (vtable vtbl_Shop43), reached from the telephone menu (Yodel Ranch): goods with
 * unkC set are bought with a quantity (ListCursor_UpdateQuantity), the others directly; entries with an
 * icon show it.
 */
struct Shop43 : TalkScreenState {
    u8 unk2510[0xA];        /* 0x2510 */
    u8 started;             /* 0x251A: first update done (script 0x441 started) */
    u8 active;              /* 0x251B: set by every update until leaving */
    u8 fading;              /* 0x251C: fade-out started (vfunc18) */
    u8 unk251D[2];          /* 0x251D */
    u8 leaving;             /* 0x251F */
    UiButton cursor;        /* 0x2520 */
    ShopStock stock;        /* 0x2560 */
    Array<u8, 92> buf;      /* 0x2584: item name text (_Z12Item_GetNamePK4ItemPc) */
    IconSpriteView icons[6];   /* 0x25E4: item icons of the entries */
    int unk268C;            /* 0x268C */
    int nextState;          /* 0x2690: 0x5B..0x5E from the constructor, else 0x41 */
    int leaveState;         /* 0x2694 */
    TextWindow window;      /* 0x2698 */
    TextRenderer text;      /* 0x2C70 */
};

SHOP_ASSERT_OFFSET(Shop43, cursor, 0x2520);
SHOP_ASSERT_OFFSET(Shop43, stock, 0x2560);
SHOP_ASSERT_OFFSET(Shop43, icons, 0x25E4);
SHOP_ASSERT_OFFSET(Shop43, window, 0x2698);
SHOP_ASSERT_OFFSET(Shop43, text, 0x2C70);

/* Static data of this TU (.rodata at s_ShopState43_ShopState43_0): the goods table at +0xF4. */
struct Shop43Data {
    u8 unk0[0xF4];
    ShopEntry items[1];  /* 0xF4 (s_Goods_YodelRanch) */
};

extern "C" {
extern char data_021c0d14[];
extern char data_021c0d18[];
extern char data_021c0d20[];
extern char data_021c0d1c[];

extern const Shop43Data s_ShopState43_ShopState43_0;   /* .rodata of this TU */
extern ShopEntry s_Goods_YodelRanch[];  /* = s_ShopState43_ShopState43_0.items */
extern char vtbl_ConsMsg[];
extern char vtbl_ArrayU8_92[];
extern char vtbl_Shop43[];        /* vtable */
extern const char s_Txt_ShopState43_ShopState43_0[];  /* "%10dG" */
extern const char s_Txt_ShopState43_ShopState43_1[];  /* "%6dG" */
extern ShopEntry g_Shop43EntriesShown[];   /* the entries shown (.bss) */
void TextWindow_Update(TextWindow *self, int a1);
void Shop_CalcBuyLimits(ShopStock *self, int icon, int variant, u32 price, BOOL medals);
int Shop43_Buy(Shop43 *self, ShopScene *scene, const ShopEntry *e);
int Building_Count(int x);
BOOL FarmAnimal_ListFindBarnPlace(void *obj, int *out);   /* obj = scene + 0x35C8 */
void FarmAnimal_ListBuy(void *obj, int a, int b);

}  // extern "C"

/*
 * The constructor as a real C++ class ([SC]/[SH], as 0x4B): base and members are stand-ins with
 * inline constructors; the icon-array member has a user-declared empty destructor; the goods
 * table is read as a non-const array.
 */
struct TalkArg43 : TalkArg {
    TalkArg43() {
        unk0 = 1;
        sub = TalkArgSub(0x2a, -1, 0x2a, -1, 0, 0, 0x30);
    }
};

struct ShopBase43 {
    void *vtable;
    u8 rest[0x250C];

    ShopBase43(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x43, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop43;
    }
};

struct ShopCursorButton43 {
    u8 raw[0x40];
    ShopCursorButton43() {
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

struct ShopNameBuf43 {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf43() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw43 { u32 raw[7]; };
struct ShopIcons43 {
    IconRaw43 icons[6];
    ~ShopIcons43() {}
    ShopIcons43() { __cxa_vec_ctor(icons, 6, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow43 {
    u8 raw[0x5D8];
    ShopWindow43() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText43 {
    u8 raw[0x30];
    ShopText43() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState43 : public ShopBase43 {
public:
    u8 unk2510[0xA];
    u8 started;
    u8 active;
    u8 fading;
    u8 unk251D[2];
    u8 leaving;
    ShopCursorButton43 cursor;
    ShopStock stock;
    ShopNameBuf43 buf;
    ShopIcons43 icons;
    int unk268C;
    int nextState;
    int leaveState;
    ShopWindow43 window;
    ShopText43 text;

    ShopState43(StateMachine *owner, int prev);
};

SHOP_ASSERT_OFFSET(ShopState43, started, 0x251A);
SHOP_ASSERT_OFFSET(ShopState43, icons, 0x25E4);
SHOP_ASSERT_OFFSET(ShopState43, nextState, 0x2690);
SHOP_ASSERT_OFFSET(ShopState43, text, 0x2C70);

#define S ((Shop43 *)this)
// 0x02081ce8
ShopState43::ShopState43(StateMachine *owner, int prev) : ShopBase43(owner, TalkArg43()), started(0) {
    u8 y, i, icon, n;
    u32 chr;
    if (prev == 0x5f) {
        started = 1;
        nextState = 0x41;
    } else if (prev < 0x5b || prev > 0x5e) {
        nextState = prev;
    } else {
        started = 1;
        nextState = 0x41;
    }
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&S->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&S->window, &S->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&S->window, 0x10, 0);
    chr = g_VramFreeOffset >> 5;
    u32 chr2 = chr + 0x20;
    TextRenderer_SetArea0Chr(&S->text, chr2);
    TextRenderer_UseArea0(&S->text);
    if (g_GameData->language) {
        TextRenderer_Print(&S->text, &S->screen, 0x12, 1, s_Txt_ShopState43_ShopState43_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&S->text, chr2);
    TextRenderer_UseArea1(&S->text);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    y = 0;
    i = 0;
    icon = 0;
    n = 0;
    if (s_ShopState43_ShopState43_0.items[0].text != -1) {
        do {
            if (!Shop_IsGoodsAvailable(&S->stock, s_Goods_YodelRanch[i].item)) {
                y -= 2;
            } else {
                if (s_Goods_YodelRanch[i].icon.id != -1) {
                    TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState43_ShopState43_1, s_Goods_YodelRanch[i].price);
                    Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], s_Goods_YodelRanch[i].icon.id, 0, icon * 4 + 0x20, icon, 1);
                    S->icons[icon].pos.x = 0x2000;
                    S->icons[icon].pos.y = (y * 8 + 8) << 8;
                    S->icons[icon].pos.unkC = 3;
                    ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                    TextWindow_AddItem(&S->window, (IconSpriteView *)&icons.icons[icon]);
                    icon++;
                } else {
                    TextRenderer_Print(&S->text, &S->window, 3, y, ConsMsg_Get(&msg, s_Goods_YodelRanch[i].text + 0x274));
                    if (s_Goods_YodelRanch[i].price != 0) {
                        TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState43_ShopState43_1, s_Goods_YodelRanch[i].price);
                    }
                }
                g_Shop43EntriesShown[n] = s_Goods_YodelRanch[i];
                n++;
            }
            y += 2;
            i++;
        } while (s_Goods_YodelRanch[i].text != -1);
    }
    TextWindow_SetRows(&S->window, n * 2);
    ListCursor_Init(&S->stock.cursor, &S->cursor, 2, 5, n);
    leaving = 0;
    ListCursor_SetChr(&S->stock.cursor, chr);
    Fade_Start(1, 1, 1);
    active = 0;
    fading = 0;
}
#undef S
extern "C" {

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop43_Destroy(Shop43 *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 6, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    TalkScreenMain_DtorBody(self);
}

/* Redraws the player's money (not in language 0). */
static inline void Shop43_DrawMoney(Shop43 *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, (g_VramFreeOffset >> 5) + 0x20, &self->screen, 0x12, 1, s_Txt_ShopState43_ShopState43_0,
                      g_GameData->money);
    }
    TextRenderer_UseArea1(&self->text);
}

/* D1 */
// 0x02082298
Shop43 *Shop43_Dtor(Shop43 *self) {
    Shop43_Destroy(self);
    return self;
}

/* D0 */
// 0x02082340
Shop43 *Shop43_DeletingDtor(Shop43 *self) {
    Shop43_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * Update: starts script 0x441 in the first frame, shows the name of the entry under the cursor
 * once (and computes its limits), leaves (script 0x437) when the list returns -1; a chosen
 * entry with unkC set needs the money (else script 0x438) and room (else script 0x439) and a
 * quantity (script 0x42A when cancelled), the others are bought directly.
 */
// 0x020823f0
int Shop43_Update(Shop43 *self, ShopScene *scene) {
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
        Shop_RunScript(scene, 0x441);
        self->started = 1;
        return 0;
    }
    TextWindow_Update(&self->window, 1);
    int idx;
    s8 sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        int item = g_Shop43EntriesShown[idx].icon.id;
        if (item != -1) {
            Item it;
            it.id = item;
            it.variant = g_Shop43EntriesShown[idx].icon.variant;
            it.unk3 = 1;
            if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
            }
        } else {
            ConsMsgObj msg;
            ConsMsg_LoadBlock(&msg, 0, 0xb);
            StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&msg, g_Shop43EntriesShown[idx].text + 0x274), 0, 0, 0);
        }
        Shop_CalcBuyLimits(&self->stock, g_Shop43EntriesShown[idx].icon.id, g_Shop43EntriesShown[idx].icon.variant,
                      g_Shop43EntriesShown[idx].price, 0);
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x437);
        return 1;
    }
    if (sel != -1) {
        if (g_Shop43EntriesShown[sel].unkC != 0) {
            if (!Shop_CanAfford(&self->stock, g_Shop43EntriesShown[sel].price)) {
                Shop_RunScript(scene, 0x438);
                self->stock.cursor.selected = -1;
            } else if (self->stock.maxCount == 0) {
                Shop_RunScript(scene, 0x439);
                self->stock.cursor.selected = -1;
            } else if (ListCursor_UpdateQuantity(&self->stock.cursor, &self->window, &self->text, g_Shop43EntriesShown[sel].icon.id,
                                     self->stock.maxCount, 1)) {
                Shop43_Buy(self, scene, &g_Shop43EntriesShown[sel]);
                Shop43_DrawMoney(self);
            } else if (self->stock.cursor.selected == -1) {
                Shop_RunScript(scene, 0x42a);
            }
        } else {
            Shop43_Buy(self, scene, &g_Shop43EntriesShown[sel]);
            Shop43_DrawMoney(self);
            self->stock.cursor.selected = -1;
        }
    }
    return 0;
}

/* Draw */
// 0x02082964
void Shop43_Draw(Shop43 *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x02082998
void Shop43_LoadVram(Shop43 *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x020829b4
void Shop43_Leave(Shop43 *self, ShopScene *scene) {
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
 * Buys entry `e`: entries 2 / 4 take a free place (FarmAnimal_ListFindBarnPlace on the scene's object at +0x35C8,
 * scripts 0x42B / 0x434 with its number) and pay; 3 / 5 leave to state 0x5B / 0x5C; the others
 * are bought through Shop_Buy (result script). Buying goods icon 0x12E or 0xA rebuilds the
 * list. (The two scene+0x35C8 addresses are written differently: the ROM does not reuse the first.)
 */
// 0x02082a60
int Shop43_Buy(Shop43 *self, ShopScene *scene, const ShopEntry *e) {
    Item item;
    item.id = e->icon.id;
    item.variant = 0;
    item.unk3 = 0;
    if (e->text == 2) {
        if (e->price > g_GameData->money) {
            Shop_RunScript(scene, 0x438);
            return 1;
        }
        int v;
        if (FarmAnimal_ListFindBarnPlace((u8 *)scene + 0x35c8, &v)) {
            ScriptMgr_RunScript(&scene->runner, 0x42b, v, 0, 0, 0, 0, 0, 0);
            FarmAnimal_ListBuy(&((u8 *)scene)[0x35c8], 1, Rand_UpTo(2));
            AddMoney(-e->price);
        } else if (Building_Count(1)) {
            Shop_RunScript(scene, 0x42d);
        } else {
            Shop_RunScript(scene, 0x42c);
        }
        return 1;
    }
    if (e->text == 3) {
        self->leaveState = 0x5b;
        self->leaving = 1;
        self->active = 1;
        return 1;
    }
    if (e->text == 4) {
        if (e->price > g_GameData->money) {
            Shop_RunScript(scene, 0x438);
            return 1;
        }
        int v;
        if (FarmAnimal_ListFindBarnPlace((u8 *)scene + 0x35c8, &v)) {
            ScriptMgr_RunScript(&scene->runner, 0x434, v, 0, 0, 0, 0, 0, 0);
            FarmAnimal_ListBuy(&((u8 *)scene)[0x35c8], 2, -1);
            AddMoney(-e->price);
        } else if (Building_Count(1)) {
            Shop_RunScript(scene, 0x436);
        } else {
            Shop_RunScript(scene, 0x435);
        }
        return 1;
    }
    if (e->text == 5) {
        self->leaveState = 0x5c;
        self->leaving = 1;
        self->active = 1;
        return 1;
    }
    if (e->price > g_GameData->money) {
        Shop_RunScript(scene, 0x438);
        return 1;
    }
    if (e->unkC == 0) {
        item.unk3 = 1;
    } else {
        item.unk3 = self->stock.cursor.tens * 10 + self->stock.cursor.ones;
    }
    switch (Shop_Buy(&self->stock, item, e->price, 0)) {
    case 0:
        break;
    case 1:
        Shop_RunScript(scene, 0x432);
        break;
    case 2:
        Shop_RunScript(scene, 0x432);
        break;
    case 3:
        Shop_RunScript(scene, 0x433);
        break;
    case 4:
        Shop_RunScript(scene, 0x431);
        break;
    case 5:
        Shop_RunScript(scene, 0x431);
        break;
    case 6:
        Shop_RunScript(scene, 0x42e);
        break;
    case 7:
        Shop_RunScript(scene, 0x430);
        break;
    case 8:
        Shop_RunScript(scene, 0x42f);
        break;
    case 9:
        Shop_RunScript(scene, 0x439);
        break;
    }
    self->stock.cursor.unk18 = 0;
    if (e->icon.id == 0x12e || e->icon.id == 0xa) {
        TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x40);
        TextWindow_FillFrame(&self->window, &self->screen.Arr()->At(0), 3);
        TextRenderer_SetArea1Chr(&self->text, (g_VramFreeOffset >> 5) + 0x20);
        TextRenderer_UseArea1(&self->text);
        ConsMsgObj msg;
        ConsMsg_LoadBlock(&msg, 0, 0xb);
        u8 y = 0;
        u8 i = 0;
        u8 icon = 0;
        u8 n = 0;
        if (s_ShopState43_ShopState43_0.items[0].text != -1) {
            do {
                const ShopEntry *p = &s_Goods_YodelRanch[i];
                if (!Shop_IsGoodsAvailable(&self->stock, p->item)) {
                    y -= 2;
                } else {
                    if (p->icon.id != -1) {
                        TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_ShopState43_ShopState43_1, p->price);
                        Icon_LoadGraphic(&self->icons[icon], p->icon.id, 0, icon * 4 + 0x20, icon, 1);
                        self->icons[icon].pos.x = 0x2000;
                        self->icons[icon].pos.y = (y * 8 + 8) << 8;
                        self->icons[icon].pos.unkC = 3;
                        self->icons[icon].SetVisible(1);
                        TextWindow_AddItem(&self->window, &self->icons[icon]);
                        icon++;
                    } else {
                        TextRenderer_Print(&self->text, &self->window, 3, y, ConsMsg_Get(&msg, p->text + 0x274));
                        if (p->price != 0) {
                            TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_ShopState43_ShopState43_1, p->price);
                        }
                    }
                    g_Shop43EntriesShown[n] = *p;
                    n++;
                }
                y += 2;
                i++;
            } while (s_Goods_YodelRanch[i].text != -1);
        }
        TextWindow_ScrollTo(&self->window, 0);
        TextWindow_SetRows(&self->window, n * 2);
        ListCursor_Init(&self->stock.cursor, &self->cursor, 2, 5, n);
    }
    return 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
struct DpBytes101 { u8 b[101]; };  /* byte table outside a char-array section */
struct DpBytes407 { u8 b[407]; };  /* byte table outside a char-array section */
extern "C" {
void Shop43_Dtor(void);
void Shop43_DeletingDtor(void);
void Shop43_Update(void);
void TalkScreenMain_Draw(void);
void Shop43_Draw(void);
void Shop43_LoadVram(void);
void Shop43_Leave(void);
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
extern const MenuTemplates s_ShopState43_ShopState43_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 4 }, { 3 }, { 2 }, { 6 }, { 5 } } };
extern const DpBytes101 s_Goods_YodelRanch = {{
    0x00, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x14, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xe8, 0x03, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
    0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x88, 0x13, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0xff,
}};
extern const DpBytes407 data_02150fdd = {{
    0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa0, 0x0f, 0x00, 0x00, 0xff,
    0xff, 0xff, 0xff, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x1d,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xac, 0x0d, 0x00, 0x00, 0xff,
    0xff, 0xff, 0xff, 0x07, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
    0x00, 0x00, 0x00, 0xb8, 0x0b, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x08, 0x00, 0x00, 0x00, 0x0a,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf4, 0x01, 0x00, 0x00, 0x06,
    0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x2e, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0xe8, 0x03, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0xff,
    0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff,
    0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
}};
u32 data_021885f8[] = {
    0xffff0000, 0x00000052, 0x00000002, 0x00000037, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_Shop43[] = {
    (void *)Shop43_Dtor, (void *)Shop43_DeletingDtor, (void *)Shop43_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop43_Draw, (void *)Shop43_LoadVram,
    (void *)Shop43_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_ShopState43_ShopState43_0[] = "%10dG";
char s_Txt_ShopState43_ShopState43_1[] = "%6dG";
u32 g_Shop43EntriesShown[1];
u32 data_021c0d14[1];
u32 data_021c0d18[1];
u32 data_021c0d1c[1];
u32 data_021c0d20[56];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
