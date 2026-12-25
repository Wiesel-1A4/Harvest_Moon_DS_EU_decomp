// Shop state 0x42 (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/data_table.h"

/*
 * State 0x42 (vtable vtbl_Shop42), reached from the telephone menu (Poultry Farm): goods with
 * unkC set are bought with a quantity (ListCursor_UpdateQuantity), the others directly; entries with an
 * icon show it.
 */
struct Shop42 : TalkScreenState {
    u8 started;             /* 0x2510: first update done (script 0x3BE started) */
    u8 active;              /* 0x2511: set by every update until leaving */
    u8 fading;              /* 0x2512: fade-out started (vfunc18) */
    u8 pad2513;
    u8 unk2514[8];          /* 0x2514 */
    ConsObj cells251c;  /* 0x251C: cons_obj entry 0 */
    UiButton button2528;    /* 0x2528 */
    u8 leaving;             /* 0x2568 */
    u8 pad2569[3];
    UiButton cursor;        /* 0x256C */
    ShopStock stock;        /* 0x25AC */
    Array<u8, 92> buf;      /* 0x25D0: item name text (_Z12Item_GetNamePK4ItemPc) */
    IconSpriteView icons[3];   /* 0x2630: item icons of the entries */
    int nextState;          /* 0x2684: 0x5B..0x5E from the constructor, else 0x41 */
    int leaveState;         /* 0x2688 */
    TextWindow window;      /* 0x268C */
    TextRenderer text;      /* 0x2C64 */
};

SHOP_ASSERT_OFFSET(Shop42, cells251c, 0x251C);
SHOP_ASSERT_OFFSET(Shop42, stock, 0x25AC);
SHOP_ASSERT_OFFSET(Shop42, icons, 0x2630);
SHOP_ASSERT_OFFSET(Shop42, window, 0x268C);
SHOP_ASSERT_OFFSET(Shop42, text, 0x2C64);

/* Static data of this TU (.rodata at s_ShopState42_ShopState42_0): the goods table at +0xF4. */
struct Shop42Data {
    u8 unk0[0xF4];
    ShopEntry items[1];  /* 0xF4 (s_Goods_PoultryFarm) */
};

extern "C" {

extern const Shop42Data s_ShopState42_ShopState42_0;   /* .rodata of this TU */
extern ShopEntry s_Goods_PoultryFarm[];  /* = s_ShopState42_ShopState42_0.items */
extern char vtbl_ConsMsg[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_ArrayU8_92[];
extern char vtbl_Shop42[];        /* vtable */
extern const char s_Txt_ShopState42_ShopState42_0[];  /* "%10dG" */
extern const char s_Txt_ShopState42_ShopState42_1[];  /* "%6dG" */
extern ShopEntry g_Shop42EntriesShown[];   /* the entries shown (.bss) */
void TextWindow_Update(TextWindow *self, int a1);
void Shop_CalcBuyLimits(ShopStock *self, int icon, int variant, u32 price, BOOL medals);
int Shop42_Buy(Shop42 *self, ShopScene *scene, const ShopEntry *e);
int Building_Count(int x);
BOOL FarmAnimal_ListFindCoopPlace(void *obj, int *out);   /* obj = scene + 0x35C8 */
void FarmAnimal_ListBuy(void *obj, int a, int b);

/*
 * Constructor: talk window (faces 0x23), goods list of the entries whose condition holds (name
 * or icon and price), cursor, close button; `prev` 0x5B..0x5E / 0x5F come back to the telephone
 * menu (0x41) without the greeting script.
 */
}  // extern "C"

/*
 * The constructor as a real C++ class ([SC]/[SH], as 0x4B): base and members are stand-ins with
 * inline constructors; the icon-array member has a user-declared empty destructor; the goods
 * table is read as a non-const array.
 */
struct TalkArg42 : TalkArg {
    TalkArg42() {
        unk0 = 1;
        sub = TalkArgSub(0x23, -1, 0x23, -1, 0, 0, 0x30);
    }
};

struct ShopBase42 {
    void *vtable;
    u8 rest[0x250C];

    ShopBase42(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x42, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop42;
    }
};

struct ShopCells42 {
    ConsObj obj;
    ShopCells42() { ConsObj_Construct(&obj); }
};

struct ShopCloseButton42 {
    u8 raw[0x40];
    ShopCloseButton42() {
        UiButton *p = (UiButton *)this;
        p->InitBases();
        *(void **)this = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)this = (_ZTV13UiTouchButton + 0x8);
        p->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    }
};

struct ShopCursorButton42 {
    u8 raw[0x40];
    ShopCursorButton42() {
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

struct ShopNameBuf42 {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf42() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw42 { u32 raw[7]; };
struct ShopIcons42 {
    IconRaw42 icons[3];
    ~ShopIcons42() {}
    ShopIcons42() { __cxa_vec_ctor(icons, 3, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow42 {
    u8 raw[0x5D8];
    ShopWindow42() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText42 {
    u8 raw[0x30];
    ShopText42() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState42 : public ShopBase42 {
public:
    u8 started;
    u8 active;
    u8 fading;
    u8 pad2513;
    u8 unk2514[8];
    ShopCells42 cells251c;
    ShopCloseButton42 button2528;
    u8 leaving;
    u8 pad2569[3];
    ShopCursorButton42 cursor;
    ShopStock stock;
    ShopNameBuf42 buf;
    ShopIcons42 icons;
    int nextState;
    int leaveState;
    ShopWindow42 window;
    ShopText42 text;

    ShopState42(StateMachine *owner, int prev);
};

SHOP_ASSERT_OFFSET(ShopState42, cells251c, 0x251C);
SHOP_ASSERT_OFFSET(ShopState42, icons, 0x2630);
SHOP_ASSERT_OFFSET(ShopState42, nextState, 0x2684);
SHOP_ASSERT_OFFSET(ShopState42, text, 0x2C64);

#define S ((Shop42 *)this)
// 0x0207eaf0
ShopState42::ShopState42(StateMachine *owner, int prev) : ShopBase42(owner, TalkArg42()), started(0) {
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
        TextRenderer_Print(&S->text, &S->screen, 0x12, 1, s_Txt_ShopState42_ShopState42_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&S->text, chr2);
    TextRenderer_UseArea1(&S->text);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    y = 0;
    i = 0;
    icon = 0;
    n = 0;
    if (s_ShopState42_ShopState42_0.items[0].text != -1) {
        do {
            if (!Shop_IsGoodsAvailable(&S->stock, s_Goods_PoultryFarm[i].item)) {
                y -= 2;
            } else {
                if (s_Goods_PoultryFarm[i].icon.id != -1) {
                    TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState42_ShopState42_1, s_Goods_PoultryFarm[i].price);
                    Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], s_Goods_PoultryFarm[i].icon.id, 0, icon * 4 + 0x20, icon, 1);
                    S->icons[icon].pos.x = 0x2000;
                    S->icons[icon].pos.y = (y * 8 + 8) << 8;
                    S->icons[icon].pos.unkC = 3;
                    ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                    TextWindow_AddItem(&S->window, (IconSpriteView *)&icons.icons[icon]);
                    icon++;
                } else {
                    TextRenderer_Print(&S->text, &S->window, 3, y, ConsMsg_Get(&msg, s_Goods_PoultryFarm[i].text + 0x265));
                    if (s_Goods_PoultryFarm[i].price != 0) {
                        TextRenderer_Print(&S->text, &S->window, 0x16, y, s_Txt_ShopState42_ShopState42_1, s_Goods_PoultryFarm[i].price);
                    }
                }
                g_Shop42EntriesShown[n] = s_Goods_PoultryFarm[i];
                n++;
            }
            y += 2;
            i++;
        } while (s_Goods_PoultryFarm[i].text != -1);
    }
    TextWindow_SetRows(&S->window, n * 2);
    ListCursor_Init(&S->stock.cursor, &S->cursor, 2, 5, n);
    ConsObj_Load(&S->cells251c, 0, 1, 1, 1);
    CellSprite_LoadCells(&S->button2528, &S->cells251c, 4);
    S->button2528.pos.x = 0x1000;
    S->button2528.pos.y = 0x1000;
    S->button2528.touch.x = -16;
    S->button2528.touch.y = -12;
    S->button2528.touch.w = 0x20;
    S->button2528.touch.h = 0x18;
    leaving = 0;
    ListCursor_SetChr(&S->stock.cursor, chr);
    Fade_Start(1, 1, 1);
    active = 0;
    fading = 0;
}
#undef S
extern "C" {

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop42_Destroy(Shop42 *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 3, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->cells251c.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* Redraws the player's money (not in language 0). */
static inline void Shop42_DrawMoney(Shop42 *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, (g_VramFreeOffset >> 5) + 0x20, &self->screen, 0x12, 1, s_Txt_ShopState42_ShopState42_0,
                      g_GameData->money);
    }
    TextRenderer_UseArea1(&self->text);
}

/* D1 */
// 0x0207f170
Shop42 *Shop42_Dtor(Shop42 *self) {
    Shop42_Destroy(self);
    return self;
}

/* D0 */
// 0x0207f234
Shop42 *Shop42_DeletingDtor(Shop42 *self) {
    Shop42_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * Update: starts script 0x3BE in the first frame, shows the name of the entry under the cursor
 * once, leaves (script 0x3B4) when the list returns -1, buys the chosen entry (with a quantity
 * if unkC is set; scripts 0x3B5 / 0x3B6 when the money / room does not suffice).
 */
// 0x0207f300
int Shop42_Update(Shop42 *self, ShopScene *scene) {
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
        Shop_RunScript(scene, 0x3be);
        return 0;
    }
    TextWindow_Update(&self->window, 1);
    int idx;
    s8 sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        int item = g_Shop42EntriesShown[idx].icon.id;
        if (item != -1) {
            Item it;
            it.id = item;
            it.variant = g_Shop42EntriesShown[idx].icon.variant;
            it.unk3 = 1;
            if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
            }
        } else {
            ConsMsgObj msg;
            ConsMsg_LoadBlock(&msg, 0, 0xb);
            StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&msg, g_Shop42EntriesShown[idx].text + 0x265), 0, 0, 0);
        }
        Shop_CalcBuyLimits(&self->stock, g_Shop42EntriesShown[idx].icon.id, g_Shop42EntriesShown[idx].icon.variant,
                      g_Shop42EntriesShown[idx].price, 0);
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x3b4);
        return 1;
    }
    if (sel != -1) {
        if (g_Shop42EntriesShown[sel].unkC != 0) {
            if (!Shop_CanAfford(&self->stock, g_Shop42EntriesShown[sel].price)) {
                Shop_RunScript(scene, 0x3b5);
                self->stock.cursor.selected = -1;
            } else if (self->stock.maxCount == 0) {
                Shop_RunScript(scene, 0x3b6);
                self->stock.cursor.selected = -1;
            } else if (ListCursor_UpdateQuantity(&self->stock.cursor, &self->window, &self->text, g_Shop42EntriesShown[sel].icon.id,
                                     self->stock.maxCount, 1)) {
                Shop42_Buy(self, scene, &g_Shop42EntriesShown[sel]);
                Shop42_DrawMoney(self);
            } else if (self->stock.cursor.selected == -1) {
                Shop_RunScript(scene, 0x3a7);
            }
        } else {
            Shop42_Buy(self, scene, &g_Shop42EntriesShown[sel]);
            Shop42_DrawMoney(self);
            self->stock.cursor.selected = -1;
        }
    }
    return 0;
}

/* Draw */
// 0x0207f87c
void Shop42_Draw(Shop42 *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x0207f8b0
void Shop42_LoadVram(Shop42 *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x0207f8cc
void Shop42_Leave(Shop42 *self, ShopScene *scene) {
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
 * Buys entry `e`: entries 2 / 4 take a free place (FarmAnimal_ListFindCoopPlace on the scene's object at +0x35C8,
 * scripts 0x3AB / 0x3A8 with its number) and pay; 3 / 5 leave to state 0x5D / 0x5E; the others
 * are bought through Shop_Buy (result script). Buying goods icon 0x12E rebuilds the list.
 * (The two scene+0x35C8 addresses are written differently: the ROM does not reuse the first.)
 */
// 0x0207f978
int Shop42_Buy(Shop42 *self, ShopScene *scene, const ShopEntry *e) {
    Item item;
    item.id = e->icon.id;
    item.variant = 0;
    item.unk3 = 0;
    if (e->text == 2) {
        if (e->price > g_GameData->money) {
            Shop_RunScript(scene, 0x3b5);
            return 1;
        }
        int v;
        if (FarmAnimal_ListFindCoopPlace((u8 *)scene + 0x35c8, &v)) {
            ScriptMgr_RunScript(&scene->runner, 0x3ab, v, 0, 0, 0, 0, 0, 0);
            FarmAnimal_ListBuy(&((u8 *)scene)[0x35c8], 3, -1);
            AddMoney(-e->price);
        } else if (Building_Count(1)) {
            Shop_RunScript(scene, 0x3ad);
        } else {
            Shop_RunScript(scene, 0x3ac);
        }
        return 1;
    }
    if (e->text == 3) {
        self->leaveState = 0x5d;
        self->leaving = 1;
        self->active = 1;
        return 1;
    }
    if (e->text == 4) {
        if (e->price > g_GameData->money) {
            Shop_RunScript(scene, 0x3b5);
            return 1;
        }
        int v;
        if (FarmAnimal_ListFindCoopPlace((u8 *)scene + 0x35c8, &v)) {
            ScriptMgr_RunScript(&scene->runner, 0x3a8, v, 0, 0, 0, 0, 0, 0);
            FarmAnimal_ListBuy(&((u8 *)scene)[0x35c8], 4, -1);
            AddMoney(-e->price);
        } else if (Building_Count(1)) {
            Shop_RunScript(scene, 0x3aa);
        } else {
            Shop_RunScript(scene, 0x3a9);
        }
        return 1;
    }
    if (e->text == 5) {
        self->leaveState = 0x5e;
        self->leaving = 1;
        self->active = 1;
        return 1;
    }
    if (e->price > g_GameData->money) {
        Shop_RunScript(scene, 0x3b5);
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
        Shop_RunScript(scene, 0x3b2);
        break;
    case 2:
        Shop_RunScript(scene, 0x3ae);
        break;
    case 3:
        Shop_RunScript(scene, 0x3b3);
        break;
    case 4:
        Shop_RunScript(scene, 0x3b2);
        break;
    case 5:
        Shop_RunScript(scene, 0x3b2);
        break;
    case 6:
        Shop_RunScript(scene, 0x3af);
        break;
    case 7:
        Shop_RunScript(scene, 0x3b1);
        break;
    case 8:
        Shop_RunScript(scene, 0x3b0);
        break;
    case 9:
        Shop_RunScript(scene, 0x3b6);
        break;
    }
    self->stock.cursor.unk18 = 0;
    if (e->icon.id == 0x12e) {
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
        if (s_ShopState42_ShopState42_0.items[0].text != -1) {
            do {
                const ShopEntry *p = &s_Goods_PoultryFarm[i];
                if (!Shop_IsGoodsAvailable(&self->stock, p->item)) {
                    y -= 2;
                } else {
                    if (p->icon.id != -1) {
                        TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_ShopState42_ShopState42_1, p->price);
                        Icon_LoadGraphic(&self->icons[icon], p->icon.id, 0, icon * 4 + 0x20, icon, 1);
                        self->icons[icon].pos.x = 0x2000;
                        self->icons[icon].pos.y = (y * 8 + 8) << 8;
                        self->icons[icon].pos.unkC = 3;
                        self->icons[icon].SetVisible(1);
                        TextWindow_AddItem(&self->window, &self->icons[icon]);
                        icon++;
                    } else {
                        TextRenderer_Print(&self->text, &self->window, 3, y, ConsMsg_Get(&msg, p->text + 0x265));
                        if (p->price != 0) {
                            TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_ShopState42_ShopState42_1, p->price);
                        }
                    }
                    g_Shop42EntriesShown[n] = *p;
                    n++;
                }
                y += 2;
                i++;
            } while (s_Goods_PoultryFarm[i].text != -1);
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
extern "C" {
void Shop42_Dtor(void);
void Shop42_DeletingDtor(void);
void Shop42_Update(void);
void TalkScreenMain_Draw(void);
void Shop42_Draw(void);
void Shop42_LoadVram(void);
void Shop42_Leave(void);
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
extern const MenuTemplates s_ShopState42_ShopState42_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_PoultryFarm[] = {
    {  0, { 28, 0 },  1,   10, -1 },
    {  1, { 9, 0 },   1, 1000, -1 },
    {  2, { -1, 0 },  0, 1500, -1 },
    {  3, { -1, 0 },  0,    0,  0 },
    {  4, { -1, 0 },  0, 2000,  1 },
    {  5, { -1, 0 },  0,    0,  2 },
    {  6, { 302, 0 }, 0, 1000,  3 },
    { -1, { -1, 0 },  0,    0, -1 },
};
u32 data_021880e8[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Shop42[] = {
    (void *)Shop42_Dtor, (void *)Shop42_DeletingDtor, (void *)Shop42_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop42_Draw, (void *)Shop42_LoadVram,
    (void *)Shop42_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_ShopState42_ShopState42_0[] = "%10dG";
char s_Txt_ShopState42_ShopState42_1[] = "%6dG";
u32 g_Shop42EntriesShown[1];
u32 data_021c0bac[1];
u32 data_021c0bb0[1];
u32 data_021c0bb4[1];
u32 data_021c0bb8[38];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
