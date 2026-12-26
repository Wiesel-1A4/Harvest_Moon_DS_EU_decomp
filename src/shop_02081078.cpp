// Shop state 0x49 (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/data_table.h"

/* State 0x49 (vtable vtbl_Shop49): meals (Stamina_Add / Fatigue_Add effects). */
struct Shop49 : TalkScreenState {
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
    IconSpriteView icons[3];   /* 0x2628: item icons of the entries */
    TextWindow window;      /* 0x267C */
    TextRenderer text;      /* 0x2C54 */
    int nextState;          /* 0x2C84: constructor argument */
    int leaveState;         /* 0x2C88 */
};

SHOP_ASSERT_OFFSET(Shop49, cells2514, 0x2514);
SHOP_ASSERT_OFFSET(Shop49, stock, 0x25A4);
SHOP_ASSERT_OFFSET(Shop49, icons, 0x2628);
SHOP_ASSERT_OFFSET(Shop49, window, 0x267C);
SHOP_ASSERT_OFFSET(Shop49, nextState, 0x2C84);

/* Static data of this TU (.rodata at s_Shop49_Construct_0): the goods table at +0xF4. */
struct Shop49Data {
    u8 unk0[0xF4];
    ShopEntry items[1];  /* 0xF4 (s_Goods_Thomas) */
};

extern "C" {
extern char data_021c0ccc[];
extern char data_021c0cd0[];
extern char data_021c0cd8[];

extern const Shop49Data s_Shop49_Construct_0;   /* .rodata of this TU */
extern ShopEntry s_Goods_Thomas[];  /* = s_Shop49_Construct_0.items (not const: the constructor reloads entry fields after calls) */
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_ArrayU8_92[];
extern char vtbl_Shop49[];        /* vtable */
extern const char s_Txt_Shop49_Construct_0[];  /* "%10dG" */
extern const char s_Txt_Shop49_Construct_1[];  /* "%6dG" */
extern ShopEntry g_Shop49EntriesShown[];   /* the entries shown (.bss) */
void TextWindow_Update(TextWindow *self, int a1);
void Shop49_Buy(Shop49 *self, ShopScene *scene, const ShopEntry *e);
void Fatigue_Add(int amount);
void Stamina_Add(int amount);

/*
 * Constructor: talk window (faces 0x2E), the meals of the goods table with their icons and
 * prices, cursor, close button; `next` is the state to change to when leaving.
 */
}  // extern "C"
struct TalkArg49 : TalkArg {
    TalkArg49() {
        unk0 = 1;
        sub = TalkArgSub(0x2e, -1, 0x2e, -1, 0, 0, 5);
    }
};

struct ShopBase49 {
    void *vtable;
    u8 rest[0x250C];

    ShopBase49(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x49, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop49;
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

struct IconRaw49 { u32 raw[7]; };
struct ShopIcons3 {
    IconRaw49 icons[3];
    ~ShopIcons3() {}
    ShopIcons3() { __cxa_vec_ctor(icons, 3, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow {
    u8 raw[0x5D8];
    ShopWindow() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText {
    u8 raw[0x30];
    ShopText() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState49 : public ShopBase49 {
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
    ShopIcons3 icons;
    ShopWindow window;
    ShopText text;
    int nextState;
    int leaveState;

    ShopState49(StateMachine *owner, int next);
};

SHOP_ASSERT_OFFSET(ShopState49, nextState, 0x2C84);
SHOP_ASSERT_OFFSET(ShopState49, icons, 0x2628);

/*
 * The goods loop is meant as `do { ...; y += 2; i++; } while (s_Goods_Thomas[i].text != -1);`. Everything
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
// 0x02081078
ShopState49::ShopState49(StateMachine *owner, int next) : ShopBase49(owner, TalkArg49()), nextState(next) {
    Shop49 *self = (Shop49 *)this;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&self->window, &self->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    u32 chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&self->text, chr);
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_Print(&self->text, &self->screen, 0x12, 1, s_Txt_Shop49_Construct_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&self->text, chr);
    TextRenderer_UseArea1(&self->text);
    u8 y = 0;
    u8 i = 0;
    u8 icon = 0;
    u8 n = 0;
    if (s_Shop49_Construct_0.items[0].text != -1) {
        if (i > 255) {
            goto test;
        }
        do {
            do {
                if (s_Goods_Thomas[i].icon.id != -1) {
                    TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_Shop49_Construct_1, s_Goods_Thomas[i].price);
                    Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], s_Goods_Thomas[i].icon.id, 0, icon * 4 + 0x20, icon, 1);
                    self->icons[icon].pos.x = 0x2000;
                    self->icons[icon].pos.y = (y * 8 + 8) << 8;
                    self->icons[icon].pos.unkC = 3;
                    ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                    TextWindow_AddItem(&self->window, (IconSpriteView *)&icons.icons[icon]);
                    icon++;
                }
                g_Shop49EntriesShown[n] = s_Goods_Thomas[i];
                n++;
                y += 2;
                i++;
            } while (i > 255);
            {
                double z0 = 0, z1 = 0, z2 = 0, z3 = 0, z4 = 0, z5 = 0, z6 = 0, z7 = 0, z8 = 0, z9 = 0;
                double z10 = 0, z11 = 0, z12 = 0, z13 = 0, z14 = 0, z15 = 0, z16 = 0, z17 = 0, z18 = 0;
            }
        test:;
        } while (s_Goods_Thomas[i].text != -1);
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
static inline void Shop49_Destroy(Shop49 *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 3, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->cells2514.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* Redraws the player's money (not in language 0). */
static inline void Shop49_DrawMoney(Shop49 *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, g_VramFreeOffset >> 5, &self->screen, 0x12, 1, s_Txt_Shop49_Construct_0,
                      g_GameData->money);
    }
    TextRenderer_UseArea1(&self->text);
}

/* D1 */
// 0x020815d0
Shop49 *Shop49_Dtor(Shop49 *self) {
    Shop49_Destroy(self);
    return self;
}

/* D0 */
// 0x02081694
Shop49 *Shop49_DeletingDtor(Shop49 *self) {
    Shop49_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * Update: shows the name of the entry under the cursor once, leaves (script 0x40D) when the
 * list returns -1, buys the chosen entry if the money suffices (else script 0x40E).
 */
// 0x02081760
int Shop49_Update(Shop49 *self, ShopScene *scene) {
    if (TalkScreenMain_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (ScriptRunner_IsRunning(&scene->runner)) {
        return 0;
    }
    Shop49_DrawMoney(self);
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
        int item = g_Shop49EntriesShown[idx].icon.id;
        if (item != -1) {
            Item it;
            it.id = item;
            it.variant = g_Shop49EntriesShown[idx].icon.variant;
            it.unk3 = 1;
            if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
            }
        }
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x40d);
        return 1;
    }
    if (sel != -1) {
        if (!Shop_CanAfford(&self->stock, g_Shop49EntriesShown[sel].price)) {
            Shop_RunScript(scene, 0x40e);
            self->stock.cursor.selected = -1;
        } else {
            Shop49_Buy(self, scene, &g_Shop49EntriesShown[sel]);
            Shop49_DrawMoney(self);
            self->stock.cursor.selected = -1;
        }
    }
    return 0;
}

/* Draw */
// 0x02081ad4
void Shop49_Draw(Shop49 *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x02081b08
void Shop49_LoadVram(Shop49 *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x02081b24
void Shop49_Leave(Shop49 *self, ShopScene *scene) {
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

/* Effect of eating meal `n`: (Stamina_Add amount, Fatigue_Add amount), script. */
#define SHOP49_MEAL(n, a, b, script)                                         \
    if (e->text == (n)) {                                                   \
        Stamina_Add(a);                                                   \
        Fatigue_Add(b);                                                   \
        Shop_RunScript(scene, script);                                      \
    }

/* Buys meal `e`: its effect, then pays and marks it bought. */
// 0x02081bd0
void Shop49_Buy(Shop49 *self, ShopScene *scene, const ShopEntry *e) {
    SHOP49_MEAL(0, 1, 0, 0x40b)
    SHOP49_MEAL(1, 5, -3, 0x40c)
    SHOP49_MEAL(2, 5, -20, 0x40b)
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
void Shop49_Dtor(void);
void Shop49_DeletingDtor(void);
void Shop49_Update(void);
void TalkScreenMain_Draw(void);
void Shop49_Draw(void);
void Shop49_LoadVram(void);
void Shop49_Leave(void);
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
extern const MenuTemplates s_Shop49_Construct_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_Thomas[] = {
    {  0, { 345, 0 }, 0,   100, -1 },
    {  1, { 92, 0 },  0,  1000, -1 },
    {  2, { 338, 0 }, 0, 10000, -1 },
    { -1, { -1, 0 },  0,     0, -1 },
};
u32 data_02188488[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Shop49[] = {
    (void *)Shop49_Dtor, (void *)Shop49_DeletingDtor, (void *)Shop49_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop49_Draw, (void *)Shop49_LoadVram,
    (void *)Shop49_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_Shop49_Construct_0[] = "%10dG";
char s_Txt_Shop49_Construct_1[] = "%6dG";
u32 g_Shop49EntriesShown[1];
u32 data_021c0ccc[1];
u32 data_021c0cd0[2];
u32 data_021c0cd8[14];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
