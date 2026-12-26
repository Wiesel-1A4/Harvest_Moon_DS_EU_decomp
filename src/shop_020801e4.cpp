// Shop state 0x4E (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/data_table.h"

/*
 * State 0x4E (vtable vtbl_Shop4E): meals (Stamina_Add / Fatigue_Add effects); goods 0xB3
 * shows a text per language.
 */
struct Shop4E : TalkScreenState {
    u8 started;             /* 0x2510: first update done */
    u8 active;              /* 0x2511: set by every update until leaving */
    u8 fading;              /* 0x2512: fade-out started (vfunc18) */
    u8 pad2513;
    ConsObj cells2514;  /* 0x2514: cons_obj entry 0 */
    UiButton button2520;    /* 0x2520 */
    u8 leaving;             /* 0x2560 */
    u8 pad2561[3];
    UiButton cursor;        /* 0x2564 */
    ShopStock stock;        /* 0x25A4 */
    Array<u8, 92> buf;      /* 0x25C8: item name text (_Z12Item_GetNamePK4ItemPc) */
    IconSpriteView icons[5];   /* 0x2628: item icons of the entries */
    TextWindow window;      /* 0x26B4 */
    TextRenderer text;      /* 0x2C8C */
    int nextState;          /* 0x2CBC: constructor argument */
    int leaveState;         /* 0x2CC0 */
};

SHOP_ASSERT_OFFSET(Shop4E, cells2514, 0x2514);
SHOP_ASSERT_OFFSET(Shop4E, stock, 0x25A4);
SHOP_ASSERT_OFFSET(Shop4E, icons, 0x2628);
SHOP_ASSERT_OFFSET(Shop4E, window, 0x26B4);
SHOP_ASSERT_OFFSET(Shop4E, nextState, 0x2CBC);

/* Static data of this TU (.rodata at s_Shop4E_Construct_0): the goods table at +0xF4. */
struct Shop4EData {
    u8 unk0[0xF4];
    ShopEntry items[1];  /* 0xF4 (s_Goods_BeachCafe) */
};

extern "C" {

extern const Shop4EData s_Shop4E_Construct_0;   /* .rodata of this TU */
extern ShopEntry s_Goods_BeachCafe[];  /* = s_Shop4E_Construct_0.items (not const: the constructor reloads entry fields after calls) */
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_ArrayU8_92[];
extern char vtbl_Shop4E[];        /* vtable */
extern const char s_Txt_Shop4E_Construct_0[];  /* "%10dG" */
extern const char s_Txt_Shop4E_Construct_1[];  /* "%6dG" */
extern const char s_Txt_Shop4E_Update_FR[];
extern const char s_Txt_Shop4E_Update_DE[];
extern const char s_Txt_Shop4E_Update_IT[];
extern const char s_Txt_Shop4E_Update_ES[];
extern const char s_Txt_Shop4E_Update_EN[];
extern ShopEntry g_Shop4EEntriesShown[];   /* the entries shown (.bss) */
extern char data_021c0c54[];
extern char data_021c0c58[];
extern char data_021c0c60[];
void TextWindow_Update(TextWindow *self, int a1);
void Shop4E_Buy(Shop4E *self, ShopScene *scene, const ShopEntry *e);
void Fatigue_Add(int amount);
void Stamina_Add(int amount);

}  // extern "C"
struct TalkArg4E : TalkArg {
    TalkArg4E() {
        unk0 = 1;
        sub = TalkArgSub(0x28, -1, 0x28, -1, 0, 0, 0x34);
    }
};

struct ShopBase4E {
    void *vtable;
    u8 rest[0x250C];

    ShopBase4E(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x4e, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop4E;
    }
};

struct ShopCells {
    ConsObj obj;
    ShopCells() { ConsObj_Construct(&obj); }
};

struct ShopCloseButton {
    u8 raw[0x40];
    ShopCloseButton() {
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

struct ShopCursorButton {
    u8 raw[0x40];
    ShopCursorButton() {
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

struct ShopNameBuf {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw4E { u32 raw[7]; };
struct ShopIcons5 {
    IconRaw4E icons[5];
    ~ShopIcons5() {}
    ShopIcons5() { __cxa_vec_ctor(icons, 5, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow {
    u8 raw[0x5D8];
    ShopWindow() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText {
    u8 raw[0x30];
    ShopText() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState4E : public ShopBase4E {
public:
    u8 started;
    u8 active;
    u8 fading;
    u8 pad2513;
    ShopCells cells2514;
    ShopCloseButton button2520;
    u8 leaving;
    u8 pad2561[3];
    ShopCursorButton cursor;
    ShopStock stock;
    ShopNameBuf buf;
    ShopIcons5 icons;
    ShopWindow window;
    ShopText text;
    int nextState;
    int leaveState;

    ShopState4E(StateMachine *owner, int next);
};

SHOP_ASSERT_OFFSET(ShopState4E, nextState, 0x2CBC);
SHOP_ASSERT_OFFSET(ShopState4E, icons, 0x2628);

/*
 * The goods loop is meant as `do { ...; y += 2; i++; } while (s_Goods_BeachCafe[i].text != -1);`. Everything
 * else in it is there to make the compiler produce the original bytes, has no effect and leaves no
 * instruction behind (the original source surely looked different):
 *  - i is a byte, so `i > 255` is never true. With opt_optimizecontrolflow off mwcc drops these branches
 *    only at the very end and until then takes the loop test for code outside the loop. That gives i the
 *    lowest spill cost and with it the original registers.
 *  - the unused doubles (19 are enough) make the block longer than 100 compiler steps, so mwcc splits it in
 *    front of the test and uses `mul` instead of `smulbb` there.
 * See docs/idioms/loops_arith.md [FM].
 */
#pragma opt_optimizecontrolflow off
// 0x020801e4
ShopState4E::ShopState4E(StateMachine *owner, int next) : ShopBase4E(owner, TalkArg4E()), nextState(next) {
    Shop4E *self = (Shop4E *)this;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&self->window, &self->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    u32 chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&self->text, chr);
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_Print(&self->text, &self->screen, 0x12, 1, s_Txt_Shop4E_Construct_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&self->text, chr);
    TextRenderer_UseArea1(&self->text);
    u8 y = 0;
    u8 i = 0;
    u8 icon = 0;
    u8 n = 0;
    if (s_Shop4E_Construct_0.items[0].text != -1) {
        if (i > 255) {
            goto test;
        }
        do {
            do {
                if (s_Goods_BeachCafe[i].icon.id != -1) {
                    TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_Shop4E_Construct_1, s_Goods_BeachCafe[i].price);
                    Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], s_Goods_BeachCafe[i].icon.id, 0, icon * 4 + 0x20, icon, 1);
                    self->icons[icon].pos.x = 0x2000;
                    self->icons[icon].pos.y = (y * 8 + 8) << 8;
                    self->icons[icon].pos.unkC = 3;
                    ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                    TextWindow_AddItem(&self->window, (IconSpriteView *)&icons.icons[icon]);
                    icon++;
                }
                g_Shop4EEntriesShown[n] = s_Goods_BeachCafe[i];
                n++;
                y += 2;
                i++;
            } while (i > 255);
            {
                double z0 = 0, z1 = 0, z2 = 0, z3 = 0, z4 = 0, z5 = 0, z6 = 0, z7 = 0, z8 = 0, z9 = 0;
                double z10 = 0, z11 = 0, z12 = 0, z13 = 0, z14 = 0, z15 = 0, z16 = 0, z17 = 0, z18 = 0;
            }
        test:;
        } while (s_Goods_BeachCafe[i].text != -1);
    }
    TextWindow_SetRows(&self->window, n * 2);
    ListCursor_Init(&self->stock.cursor, &self->cursor, 2, 5, n);
    ConsObj_Load(&self->cells2514, 0, 1, 1, 1);
    CellSprite_LoadCells(&self->button2520, &self->cells2514, 4);
    self->button2520.pos.x = 0x1000;
    self->button2520.pos.y = 0x1000;
    self->button2520.touch.x = -16;
    self->button2520.touch.y = -12;
    self->button2520.touch.w = 0x20;
    self->button2520.touch.h = 0x18;
    self->leaving = 0;
    self->started = 0;
    Fade_Start(1, 1, 1);
    self->active = 0;
    self->fading = 0;
}
#pragma opt_optimizecontrolflow reset

extern "C" {

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop4E_Destroy(Shop4E *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 5, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->cells2514.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* D1 */
// 0x0208073c
Shop4E *Shop4E_Dtor(Shop4E *self) {
    Shop4E_Destroy(self);
    return self;
}

/* D0 */
// 0x020807f8
Shop4E *Shop4E_DeletingDtor(Shop4E *self) {
    Shop4E_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Redraws the player's money (not in language 0). */
static inline void Shop4E_DrawMoney(Shop4E *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, g_VramFreeOffset >> 5, &self->screen, 0x12, 1, s_Txt_Shop4E_Construct_0,
                      g_GameData->money);
    }
    TextRenderer_UseArea1(&self->text);
}

/*
 * Update: shows the name of the entry under the cursor once (goods 0xB3, the spaghetti: a text
 * per language), leaves (script 0x3EB) when the list returns -1, buys the chosen entry if the
 * money suffices (else script 0x3EC).
 */
// 0x020808bc
int Shop4E_Update(Shop4E *self, ShopScene *scene) {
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
        int item = g_Shop4EEntriesShown[idx].icon.id;
        if (item != -1) {
            if (item == 0xb3) {
                if (g_GameData->language == 2) {
                    u32 text = (u32)s_Txt_Shop4E_Update_FR;
                    StateMachine_Post(self->owner, 8, text, 0, 0, 0);
                } else if (g_GameData->language == 3) {
                    u32 text = (u32)s_Txt_Shop4E_Update_DE;
                    StateMachine_Post(self->owner, 8, text, 0, 0, 0);
                } else if (g_GameData->language == 4) {
                    u32 text = (u32)s_Txt_Shop4E_Update_IT;
                    StateMachine_Post(self->owner, 8, text, 0, 0, 0);
                } else if (g_GameData->language == 5) {
                    u32 text = (u32)s_Txt_Shop4E_Update_ES;
                    StateMachine_Post(self->owner, 8, text, 0, 0, 0);
                } else if (g_GameData->language == 1) {
                    u32 text = (u32)s_Txt_Shop4E_Update_EN;
                    StateMachine_Post(self->owner, 8, text, 0, 0, 0);
                }
            } else {
                Item it;
                it.id = item;
                it.variant = g_Shop4EEntriesShown[idx].icon.variant;
                it.unk3 = 1;
                if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                    StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
                }
            }
        }
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x3eb);
        return 1;
    }
    if (sel != -1) {
        if (!Shop_CanAfford(&self->stock, g_Shop4EEntriesShown[sel].price)) {
            Shop_RunScript(scene, 0x3ec);
            self->stock.cursor.selected = -1;
        } else {
            Shop4E_Buy(self, scene, &g_Shop4EEntriesShown[sel]);
            Shop4E_DrawMoney(self);
            self->stock.cursor.selected = -1;
        }
    }
    return 0;
}

/* Draw */
// 0x02080ddc
void Shop4E_Draw(Shop4E *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x02080e10
void Shop4E_LoadVram(Shop4E *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x02080e2c
void Shop4E_Leave(Shop4E *self, ShopScene *scene) {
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

/* Effect of eating meal `n`: (Stamina_Add amount, Fatigue_Add amount), script with argument. */
#define SHOP4E_MEAL(n, a, b, script, arg)                                    \
    if (e->text == (n)) {                                                   \
        Stamina_Add(a);                                                   \
        Fatigue_Add(b);                                                   \
        ScriptMgr_RunScript(&scene->runner, script, arg, 0, 0, 0, 0, 0, 0); \
    }

/* Buys meal `e`: its effect, then pays and marks it bought. */
// 0x02080ed8
void Shop4E_Buy(Shop4E *self, ShopScene *scene, const ShopEntry *e) {
    SHOP4E_MEAL(0, 1, 0, 0x3e9, 0)
    SHOP4E_MEAL(1, 0x14, -3, 0x3ea, 0x71)
    SHOP4E_MEAL(2, 0x28, -5, 0x3ea, 0xb3)
    SHOP4E_MEAL(3, 0x1e, -3, 0x3ea, 0xb4)
    SHOP4E_MEAL(4, 1, -20, 0x3ea, 0x76)
    AddMoney(-e->price);
    Shop_ApplyPurchase(&self->stock, e->item);
    self->stock.cursor.unk18 = 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Shop4E_Dtor(void);
void Shop4E_DeletingDtor(void);
void Shop4E_Update(void);
void TalkScreenMain_Draw(void);
void Shop4E_Draw(void);
void Shop4E_LoadVram(void);
void Shop4E_Leave(void);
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
extern const MenuTemplates s_Shop4E_Construct_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_BeachCafe[] = {
    {  0, { 345, 0 }, 0,   0, -1 },
    {  1, { 113, 0 }, 0, 250, -1 },
    {  2, { 179, 0 }, 0, 300, -1 },
    {  3, { 180, 0 }, 0, 250, -1 },
    {  4, { 118, 0 }, 0, 300, -1 },
    { -1, { -1, 0 },  0,   0, -1 },
};
u32 data_02188268[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Shop4E[] = {
    (void *)Shop4E_Dtor, (void *)Shop4E_DeletingDtor, (void *)Shop4E_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop4E_Draw, (void *)Shop4E_LoadVram,
    (void *)Shop4E_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, (void *)ArrayU8x92_Dtor, (void *)ArrayU8x92_DeletingDtor,
    (void *)_ZN5ArrayIhLi92EE5BeginEv, (void *)_ZNK5ArrayIhLi92EE5BeginEv, (void *)_ZN5ArrayIhLi92EE3EndEv,
    (void *)_ZNK5ArrayIhLi92EE3EndEv, (void *)_ZNK5ArrayIhLi92EE4SizeEv, (void *)_ZN5ArrayIhLi92EE2AtEi,
    (void *)_ZNK5ArrayIhLi92EE2AtEi, (void *)_ZNK5ArrayIhLi92EE6OffsetEv, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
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
char s_Txt_Shop4E_Construct_0[] = "%10dG";
char s_Txt_Shop4E_Construct_1[] = "%6dG";
char s_Txt_Shop4E_Update_FR[] = "Spaghettis\nPlat de p\xbetes italien.";
char s_Txt_Shop4E_Update_DE[] = "Spaghetti\nItalienisches Nudelgericht.";
char s_Txt_Shop4E_Update_IT[] = "Spaghetti\nUn piatto di pasta.";
char s_Txt_Shop4E_Update_ES[] = "Espagueti\nPlato de pasta italiano.";
char s_Txt_Shop4E_Update_EN[] = "Spaghetti\nItalian pasta dish.";
u32 g_Shop4EEntriesShown[1];
u32 data_021c0c54[1];
u32 data_021c0c58[2];
u32 data_021c0c60[26];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
