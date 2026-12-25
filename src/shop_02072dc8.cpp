// Shop state 0x4D (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/npc.h"
#include "game/data_table.h"

/* State 0x4D (vtable vtbl_Shop4D): meals; buying one may raise NPC 3's affection. */
struct Shop4D : TalkScreenState {
    u8 started;             /* 0x2510: first update done */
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
    TextWindow window;      /* 0x2628 */
    TextRenderer text;      /* 0x2C00 */
    int nextState;          /* 0x2C30: constructor argument */
    int leaveState;         /* 0x2C34 */
};

SHOP_ASSERT_OFFSET(Shop4D, cells2514, 0x2514);
SHOP_ASSERT_OFFSET(Shop4D, stock, 0x25A4);
SHOP_ASSERT_OFFSET(Shop4D, window, 0x2628);
SHOP_ASSERT_OFFSET(Shop4D, nextState, 0x2C30);

/* Static data of this TU (.rodata at s_Shop4D_Construct_0): the item table at +0xF4. */
struct Shop4DData {
    u8 unk0[0xF4];
    ShopEntry items[1];  /* 0xF4 (s_Goods_BlueBar) */
};

extern "C" {
extern char data_021bfcf4[];
extern char data_021bfcf8[];
extern char data_021bfd00[];

extern const Shop4DData s_Shop4D_Construct_0;
extern const ShopEntry s_Goods_BlueBar[];  /* = s_Shop4D_Construct_0.items */
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_ArrayU8_92[];
extern char vtbl_Shop4D[];
extern const char s_Txt_Shop4D_Construct_0[];  /* "%10dG" */
extern const char s_Txt_Shop4D_Construct_1[];  /* "%6dG" */
extern ShopEntry g_Shop4DEntriesShown[];    /* the entries shown (.bss) */
void TextWindow_Update(TextWindow *self, int a1);
void Fatigue_Add(int amount);
void Stamina_Add(int amount);
void Shop4D_Buy(Shop4D *self, ShopScene *scene, const ShopEntry *item);


/*
 * Four calls of the constructor seen as returning their object ([SH2], docs/idioms/cpp_classes.md):
 * a call with a class-pointer result costs one more pcode at generation time, and these four put
 * mwcc's second 100-pcode block split right before TextRenderer_SetArea1Chr, which gives the ROM's
 * `lsl r1; add r0; lsr r1` argument schedule. (The callees return nothing; what the original source
 * had there instead is not known.)
 */
}  // extern "C"
namespace shop4dret {
extern "C" TextWindow *TextWindow_Setup(TextWindow *self, int x, int y, int w, int h, int rows);
extern "C" TextWindow *TextWindow_FillFrame(TextWindow *self, u16 *screen, int a2);
extern "C" TextWindow *TextWindow_SetScrollSpeed(TextWindow *self, int a1, int a2);
extern "C" TextRenderer *TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
}
extern "C" {

/*
 * Constructor: talk window (faces 0x19), the available meals of the goods table with their prices
 * and names, cursor, close button; `next` is the state to change to when leaving.
 */
// 0x02072dc8
Shop4D *Shop4D_Construct(Shop4D *self, StateMachine *owner, int next) {
    TalkArg arg;
    arg.unk0 = 1;
    arg.sub = TalkArgSub(0x19, -1, 0x19, -1, 0, 0, 2);
    TalkScreenMain_Construct(self, owner, 0x4d, &arg, 3);
    self->vtable = vtbl_Shop4D;
    ConsObj_Construct(&self->cells2514);
    do {
        UiButton *b = &self->button2520;
        shopctor::UiButtonSprite_Construct(b);
        b->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        b->touch.x = 0;
        b->touch.y = 0;
        b->touch.w = 0;
        b->touch.h = 0;
        b->touch.state = 0;
        *(void **)&self->button2520 = (_ZTV12UiButtonBase + 0x8);
        b->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)&self->button2520 = (_ZTV13UiTouchButton + 0x8);
        b->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    } while (0);
    {
        UiButton *c = &self->cursor;
        shopctor::UiButtonSprite_ConstructAt(c, 0, 0, 0, 0, 0);
        c->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        c->touch.x = -16;
        c->touch.y = -4;
        c->touch.w = 16;
        c->touch.h = 16;
        c->touch.state = 0;
        *(void **)c = (_ZTV12UiButtonBase + 0x8);
        c->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    *(void **)&self->buf = vtbl_ArrayU8_92;
    TextWindow_Construct(&self->window, 1);
    TextRenderer_Construct(&self->text, 1);
    self->nextState = next;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    shop4dret::TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x40);
    shop4dret::TextWindow_FillFrame(&self->window, &self->screen.Arr()->At(0), 3);
    shop4dret::TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    u32 chr = g_VramFreeOffset >> 5;
    shop4dret::TextRenderer_SetArea0Chr(&self->text, chr);
    TextRenderer_UseArea0(&self->text);
    TextRenderer_Print(&self->text, &self->screen, 0x12, 1, s_Txt_Shop4D_Construct_0, g_GameData->money);
    TextRenderer_SetArea1Chr(&self->text, chr);
    TextRenderer_UseArea1(&self->text);
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xb);
    u8 y = 0;
    u8 i = 0;
    u8 n = 0;
    if (s_Shop4D_Construct_0.items[0].text != -1) {
        do {
            const ShopEntry *e = &s_Goods_BlueBar[i];
            if (!Shop_IsGoodsAvailable(&self->stock, e->item)) {
                y -= 2;
            } else {
                TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_Shop4D_Construct_1, e->price);
                TextRenderer_Print(&self->text, &self->window, 3, y, ConsMsg_Get(&msg, e->text + 0x1cf));
                g_Shop4DEntriesShown[n] = *e;
                n++;
            }
            y += 2;
            i++;
        } while (s_Goods_BlueBar[i].text != -1);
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
    return self;
}

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop4D_Destroy(Shop4D *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    self->cells2514.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* D1 */
// 0x02073290
Shop4D *Shop4D_Dtor(Shop4D *self) {
    Shop4D_Destroy(self);
    return self;
}

/* D0 */
// 0x02073334
Shop4D *Shop4D_DeletingDtor(Shop4D *self) {
    Shop4D_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Redraws the player's money. */
static inline void Shop4D_DrawMoney(Shop4D *self) {
    TextRenderer_UseArea0(&self->text);
    TextRenderer_PrintAt(&self->text, g_VramFreeOffset >> 5, &self->screen, 0x12, 1, s_Txt_Shop4D_Construct_0, g_GameData->money);
    TextRenderer_UseArea1(&self->text);
}

/*
 * Update: shows the name of the entry under the cursor once, leaves (script 0x3A3) when the
 * list returns -1, buys the chosen entry if the money suffices (else script 0x3A4).
 */
/*
 * Update: shows the name of the entry under the cursor once, leaves (script 0x3A3) when the
 * list returns -1, buys the chosen entry if the money suffices (else script 0x3A4).
 */
// 0x020733e0
int Shop4D_Update(Shop4D *self, ShopScene *scene) {
    int idx;
    s8 sel;
    u32 chr;
    if (TalkScreenMain_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (ScriptRunner_IsRunning(&scene->runner)) {
        return 0;
    }
    TextRenderer_UseArea0(&self->text);
    chr = g_VramFreeOffset >> 5;
    TextRenderer_PrintAt(&self->text, chr, &self->screen, 0x12, 1, s_Txt_Shop4D_Construct_0, g_GameData->money);
    TextRenderer_UseArea1(&self->text);
    self->active = 1;
    if (!self->started) {
        self->started = 1;
        return 0;
    }
    TextWindow_Update(&self->window, 1);
    sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        int item = g_Shop4DEntriesShown[idx].icon.id;
        if (item != -1) {
            Item it;
            it.id = item;
            it.variant = g_Shop4DEntriesShown[idx].icon.variant;
            it.unk3 = 1;
            if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
            }
        } else {
            ConsMsgObj msg;
            ConsMsg_LoadBlock(&msg, 0, 0xb);
            StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&msg, g_Shop4DEntriesShown[idx].text + 0x1cf), 0, 0, 0);
        }
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x3a3);
        return 1;
    }
    if (sel != -1) {
        if (!Shop_CanAfford(&self->stock, g_Shop4DEntriesShown[sel].price)) {
            Shop_RunScript(scene, 0x3a4);
            self->stock.cursor.selected = -1;
        } else {
            Shop4D_Buy(self, scene, &g_Shop4DEntriesShown[sel]);
            TextRenderer_UseArea0(&self->text);
            TextRenderer_PrintAt(&self->text, chr, &self->screen, 0x12, 1, s_Txt_Shop4D_Construct_0, g_GameData->money);
            TextRenderer_UseArea1(&self->text);
            self->stock.cursor.selected = -1;
        }
    }
    return 0;
}

/* Draw */
// 0x020737b0
void Shop4D_Draw(Shop4D *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x020737e4
void Shop4D_LoadVram(Shop4D *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x02073800
void Shop4D_Leave(Shop4D *self, ShopScene *scene) {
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

/* Effect of eating meal `id`: (Stamina_Add amount, Fatigue_Add amount). */
#define SHOP4D_MEAL(n, a, b)                                                 \
    if (item->text == (n)) {                                                   \
        Stamina_Add(a);                                                    \
        Fatigue_Add(b);                                                    \
        Shop_RunScript(scene, 0x3a2);     \
    }

/* Raises NPC 3's affection once the meal counter reaches `count` (flag `flag` not yet set). */
#define SHOP4D_BONUS(flag, count)                       \
    if (GameCounter_Get(0xd) >= (count)) {                \
        GameFlag_Set(flag);                            \
        NpcRef ref(3);                                  \
        ref.AddAffection(0x9c4);                        \
    }

/* Buys `item`: pays, marks it bought, counts the meal, applies its effect. */
// 0x020738ac
void Shop4D_Buy(Shop4D *self, ShopScene *scene, const ShopEntry *item) {
    BOOL counted = TRUE;
    if (item->text == 0) {
        counted = FALSE;
    }
    AddMoney(-item->price);
    Shop_ApplyPurchase(&self->stock, item->item);
    if (counted) {
        GameCounter_Add(0xd, 1);
        if (!GameFlag_Test(0x759)) {
            SHOP4D_BONUS(0x759, 10)
        } else if (!GameFlag_Test(0x75a)) {
            SHOP4D_BONUS(0x75a, 20)
        } else if (!GameFlag_Test(0x75b)) {
            SHOP4D_BONUS(0x75b, 30)
        } else if (!GameFlag_Test(0x75c)) {
            SHOP4D_BONUS(0x75c, 40)
        } else if (!GameFlag_Test(0x75d)) {
            SHOP4D_BONUS(0x75d, 50)
        }
    }
    self->stock.cursor.unk18 = 0;
    SHOP4D_MEAL(0, 1, 0)
    SHOP4D_MEAL(1, 1, -30)
    SHOP4D_MEAL(2, 0, -30)
    SHOP4D_MEAL(3, 1, -20)
    SHOP4D_MEAL(4, 1, -22)
    SHOP4D_MEAL(5, 1, -25)
    SHOP4D_MEAL(6, 2, -20)
    SHOP4D_MEAL(7, 1, -15)
    SHOP4D_MEAL(8, 3, -25)
    SHOP4D_MEAL(9, 1, -21)
    SHOP4D_MEAL(10, 2, -20)
    SHOP4D_MEAL(11, 1, -20)
    SHOP4D_MEAL(12, 1, -20)
    SHOP4D_MEAL(13, 1, -20)
    SHOP4D_MEAL(14, 1, -20)
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Shop4D_Dtor(void);
void Shop4D_DeletingDtor(void);
void Shop4D_Update(void);
void TalkScreenMain_Draw(void);
void Shop4D_Draw(void);
void Shop4D_LoadVram(void);
void Shop4D_Leave(void);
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
extern const MenuTemplates s_Shop4D_Construct_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 4 }, { 3 }, { 2 }, { 6 }, { 5 } } };
extern const ShopEntry s_Goods_BlueBar[] = {
    {  0, { 345, 0 }, 0,   0, -1 },
    {  1, { -1, 0 },  0, 400, -1 },
    {  2, { -1, 0 },  0, 400, -1 },
    {  3, { -1, 0 },  0, 300, -1 },
    {  4, { -1, 0 },  0, 300, -1 },
    {  5, { -1, 0 },  0, 350, -1 },
    {  6, { -1, 0 },  0, 300, -1 },
    {  7, { -1, 0 },  0, 250, -1 },
    {  8, { -1, 0 },  0, 350, -1 },
    {  9, { -1, 0 },  0, 300, -1 },
    { 10, { -1, 0 },  0, 300, 47 },
    { 11, { -1, 0 },  0, 300, 48 },
    { 12, { -1, 0 },  0, 300, 49 },
    { 13, { -1, 0 },  0, 300, 50 },
    { 14, { -1, 0 },  0, 300, 51 },
    { -1, { -1, 0 },  0,   0, -1 },
};
u32 data_02186c78[] = {
    0xffff0000, 0x00000033, 0x00000002, 0x00000001, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_Shop4D[] = {
    (void *)Shop4D_Dtor, (void *)Shop4D_DeletingDtor, (void *)Shop4D_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop4D_Draw, (void *)Shop4D_LoadVram,
    (void *)Shop4D_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_Shop4D_Construct_0[] = "%10dG";
char s_Txt_Shop4D_Construct_1[] = "%6dG";
u32 data_021bfc40[6];
u32 data_021bfc58[38];
u32 g_Shop4DEntriesShown[1];
u32 data_021bfcf4[1];
u32 data_021bfcf8[2];
u32 data_021bfd00[80];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
