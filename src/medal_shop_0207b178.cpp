// State 0x4C: the medal exchange. A number entry (1 .. min(money / 10, 99999), digits on the
// sub screen; up/down +-1, left/right +-10, L/R min/max) confirmed with A through a window-mode
// message and a text per language: pays 10 G per medal (AddMoney(-10 * n)), AddMedals(n).

#include "game/MenuState.h"
#include "game/TextPrinter.h"
#include "game/UiScreen.h"
#include "game/GameData.h"

#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

/* U16Buf<N>: game/U16Buf.h. Instance here: 1536 entries (32 x 48), vtable _ZTVN2vt10U16Buf1536E
   (0x021876B0; primary part at +0x8, Array part at +0x2C), Array<u16, 1536> vtable vtbl_ArrayU16x1536. */

/*
 * The file owns its data [T2]: .rodata and .data are written out after the functions (autoall,
 * namespace dp_def) except the U16Buf<1536> vtable, which the compiler emits from the shadow below
 * (U16BUF_SHADOW, game/U16Buf.h; key function Ptr(int) 0x0207C6BC) together with the
 * this-adjusting thunks 0x0207C6E8 / 0x0207C6F8 (D1 thunk first). The compiler vtable comes after
 * the other objects of the shared .data section, so the objects that follow it in the original
 * (0x02187704..0x02187840: vtable copies) are defined in a second .data section (ms_data2), which
 * mwcc creates where its first object is defined: after the shared section, before the strings.
 */
#pragma define_section ms_data2 ".data" ".bss" abs32 RW
typedef Array<u16, 1536> ArrayU16_1536;
namespace vt {
U16BUF_SHADOW(U16Buf1536, ArrayU16_1536)
}  // namespace vt

/*
 * State 0x4C (ctor MedalShop_Construct, vtable vtbl_MedalShop = {D1 MedalShop_Dtor, D0 MedalShop_DeletingDtor,
 * Update MedalShop_Update, MedalShop_Draw, State default State_DefaultDrawMain, MedalShop_Load,
 * MedalShop_Leave, State defaults, MenuState_OnMessage}), derived from the menu state base
 * (MenuState_Construct).
 */
struct State4C : MenuState {
    u8 done;                 /* 0x23B4: bought; the next key press leaves */
    u8 leaving;              /* 0x23B5: vfunc18 changes to state 1 */
    u8 pad23B6[2];
    U16Buf<1536> screen2;    /* 0x23B8: 32 x 48 */
    HeapArray<u8> glyphs;    /* 0x2FC8 */
    TextWindow window;       /* 0x2FD4 */
    TextRenderer text;       /* 0x35AC */
    u32 max;                 /* 0x35DC: min(money / 10, 99999) */
    u32 count;               /* 0x35E0: 1 .. max */
    u8 digits[10];           /* 0x35E4: decimal digits of count */
    u8 confirming;           /* 0x35EE: confirmation window open */
};

#define S4C_ASSERT_OFFSET(field, off) \
    typedef char __check_State4C_##field[((unsigned long)&((State4C *)0)->field == (off)) ? 1 : -1]
S4C_ASSERT_OFFSET(screen2, 0x23B8);
S4C_ASSERT_OFFSET(glyphs, 0x2FC8);
S4C_ASSERT_OFFSET(window, 0x2FD4);
S4C_ASSERT_OFFSET(text, 0x35AC);
S4C_ASSERT_OFFSET(confirming, 0x35EE);

u32 AddMoney(int amount);
u32 AddMedals(int amount);
#define SUB_BG0CNT (*(volatile u16 *)0x04001008)

extern "C" {

extern const int s_MedalShop_Construct_0[];          /* x of the third label per language */
extern WindowMode4Data s_MedalShop_Update_FR;
extern char vtbl_StateMsg[];
extern u32 g_VramFreeOffset;  /* first free BG character * 32 (TextRenderer) */
extern const char *const s_MedalShop_Construct_1[];  /* 3 labels per language */
extern char vtbl_MedalShop[];
extern char _ZTVN2vt10U16Buf1536E[];
extern char vtbl_ArrayU16x1536[];
extern const char s_Txt_MedalShop_Construct_0[];  /* "%10d G" */
extern const char s_Txt_MedalShop_Construct_1[];  /* "x" */
extern const char s_Txt_MedalShop_Construct_2[];  /* "1" */
extern const char s_Txt_MedalShop_Construct_FR[];
extern const char s_Txt_MedalShop_Construct_DE[];
extern const char s_Txt_MedalShop_Construct_IT[];
extern const char s_Txt_MedalShop_Construct_ES[];
extern const char s_Txt_MedalShop_Construct_EN[];
extern char s_Txt_MedalShop_Update_FR[];
extern char s_Txt_MedalShop_Update_DE[];
extern char s_Txt_MedalShop_Update_IT[];
extern char s_Txt_MedalShop_Update_ES[];
extern char s_Txt_MedalShop_Update_EN[];
extern char s_Txt_MedalShop_Update_0[];
extern char s_Txt_MedalShop_Update_1[];
extern char s_Txt_MedalShop_Update_1_FR[];
extern char s_Txt_MedalShop_Update_2_FR[];
extern char s_Txt_MedalShop_Update_3_FR[];
extern char s_Txt_MedalShop_Update_1_DE[];
extern char s_Txt_MedalShop_Update_2_DE[];
extern char s_Txt_MedalShop_Update_3_DE[];
extern char s_Txt_MedalShop_Update_1_IT[];
extern char s_Txt_MedalShop_Update_2_IT[];
extern char s_Txt_MedalShop_Update_3_IT[];
extern char s_Txt_MedalShop_Update_1_ES[];
extern char s_Txt_MedalShop_Update_2_ES[];
extern char s_Txt_MedalShop_Update_1_EN[];
extern char s_Txt_MedalShop_Update_2_EN[];
extern GameData *g_GameData;
extern u16 g_KeysPressed;
extern u16 g_KeysRepeated;
void SizeBase_Construct(void *self, int width, int height);
MenuState *MenuState_Construct(MenuState *self, StateMachine *owner, int id, int screen);
int MenuState_Update(MenuState *self, int arg);
void SubScreen_InitDisplay(void);
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
TextRenderer *TextRenderer_Construct(TextRenderer *self, int main);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
/* printf-like (variadic) */
int TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
void TextRenderer_PrintTiles(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
TextWindow *TextWindow_Construct(TextWindow *self, int main);
void Fade_Start(int a0, int a1, int a2);
void *G2S_GetBG1ScrPtr(void);
void *G2S_GetBG1CharPtr(void);
void MIi_CpuClearFast(u32 data, void *dst, u32 size);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
void MenuState_DtorBody(MenuState *self);
void MenuState_Draw(MenuState *self);
void MenuState_Load(MenuState *self);
void MenuState_PostVBlank(MenuState *self, int arg);
U16Buf<1536> *_ZN2vt10U16Buf1536D1Ev(U16Buf<1536> *self);
U16Buf<1536> *_ZN2vt10U16Buf1536D0Ev(U16Buf<1536> *self);
void *ArrayU16x1536_Construct(void *self);

/*
 * Constructor: menu state 0x4C with the 32 x 48 digit screen, the money and the labels of the
 * player's language on the sub screen, the digit cells (count = 1), then a text per language.
 */
// 0x0207b178
State4C *MedalShop_Construct(State4C *self, StateMachine *owner) {
    int w;  /* screen width, read before each Data() call (declared before chr: chr r5, w r4) */
    u32 chr;
    MenuState_Construct(self, owner, 0x4c, 1);
    self->vtable = vtbl_MedalShop;
    self->done = 0;
    {
        U16Buf<1536> *p = &self->screen2;
        SizeBase_Construct(p, 0x20, 0x30);
        self->screen2.vtable = vtbl_LocalU16Buffer;
        ArrayU16x1536_Construct(&p->arr);
        self->screen2.vtable = _ZTVN2vt10U16Buf1536E + 0x8;
        *(void **)&p->arr = _ZTVN2vt10U16Buf1536E + 0x2c;
    }
    {
        HeapArray<u8> *g = &self->glyphs;
        *(void **)&self->glyphs = vtbl_HeapArrayU8;
        g->count = 0;
        g->data = 0;
    }
    TextWindow_Construct(&self->window, 0);
    TextRenderer_Construct(&self->text, 0);
    u32 max = g_GameData->money / 10;
    if (max > 99999) {
        max = 99999;
    }
    self->max = max;
    self->count = 1;
    self->confirming = 0;
    SubScreen_InitDisplay();
    for (int i = 0; i < 10; i++) {
        self->digits[i] = 0;
    }
    REG_DB_BG0CNT = REG_DB_BG0CNT & ~3;
    u32 size = self->screen.Arr()->Size() * 2;
    MIi_CpuClearFast(0, &self->screen.Arr()->At(0), size);
    chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&self->text, chr + 0x20);
    TextRenderer_UseArea0(&self->text);
    TextRenderer_Print(&self->text, &self->screen, 1, 3, s_MedalShop_Construct_1[(1 - g_GameData->language) * -3]);
    TextRenderer_Print(&self->text, &self->screen, 0x12, 3, s_Txt_MedalShop_Construct_0, g_GameData->money);
    TextRenderer_Print(&self->text, &self->screen, 1, 5, s_MedalShop_Construct_1[g_GameData->language * 3 - 2]);
    TextRenderer_Print(&self->text, &self->screen, s_MedalShop_Construct_0[g_GameData->language - 1], 5,
                  s_MedalShop_Construct_1[g_GameData->language * 3 - 1]);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 2;
    ConsBg_Load(0xc, G2S_GetBG1CharPtr(), 0, 4, 0);
    ConsBg_Load(0xb, G2S_GetBG1CharPtr(), G2S_GetBG1ScrPtr(), 0, 0);
    ConsBg_Load(0x1b, (void *)((g_VramFreeOffset & ~0x1f) + 0x06204000), 0, 1, 0);
    /* tiles (11, 5) = chr and (11, 6) = chr + 1, palette 1: byte offsets (y * w + x) * 2 */
    w = self->screen.width;
    *(u16 *)((u8 *)self->screen.Buf()->Data() + w * 10 + 0x16) = chr + 0x1000;
    w = self->screen.width;
    *(u16 *)((u8 *)self->screen.Buf()->Data() + w * 12 + 0x16) = chr + 1 + 0x1000;
    TextRenderer_PrintTiles(&self->text, &self->screen, 0xc, 6, s_Txt_MedalShop_Construct_1);
    TextRenderer_PrintTiles(&self->text, &self->screen, 0xd, 6, s_Txt_MedalShop_Construct_2);
    int z = 0;
    self->leaving = z;
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, s_Txt_MedalShop_Construct_FR, z, z, z);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, s_Txt_MedalShop_Construct_DE, z, z, z);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, s_Txt_MedalShop_Construct_IT, z, z, z);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, s_Txt_MedalShop_Construct_ES, z, z, z);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, s_Txt_MedalShop_Construct_EN, z, z, z);
    }
    Fade_Start(1, 1, 0);
    return self;
}

/* U16Buf<1536> D1 (Array part, then the size base) */
// 0x0207b7c0
U16Buf<1536> *_ZN2vt10U16Buf1536D1Ev(U16Buf<1536> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* Inline destructor body (members in reverse order, then the menu state base). */
static inline void State4C_Destroy(State4C *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    HeapArrayU8_Destroy(&self->glyphs);
    U16BUF_DESTROY(self->screen2);
    MenuState_DtorBody(self);
}

/* D1 */
// 0x0207b7e0
State4C *MedalShop_Dtor(State4C *self) {
    State4C_Destroy(self);
    return self;
}

/* D0 */
// 0x0207b8c4
State4C *MedalShop_DeletingDtor(State4C *self) {
    State4C_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * Message 10 (WindowMode4 confirmation window, template s_MedalShop_Update_FR, texts t1 -> unk0, t2/t3 ->
 * unk8.w[0..1], flag 1). [SH2]: the texts are u32 locals defined at the call site (t3 first) and each
 * used twice inside the constructor (doubled stores with another cast, dropped by the front end), so
 * their values are created before the owner load: the owner's interference degree drops below 14 and
 * it is coloured after one/&d/template (r7), as in the ROM.
 */
struct M10 {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 10 */
    u32 unk0;      /* 0x08: WindowMode4Data */
    u32 unk4;      /* 0x0C */
    U32x4 unk8;    /* 0x10 */
    u32 unk18;     /* 0x20 */
    u8 pad24[4];

    M10(const WindowMode4Data &tmpl, u32 t1, u32 t2, u32 t3) {
        WindowMode4Data d = tmpl;
        d.unk8.w[0] = t2;
        d.unk8.w[0] = (int)t2;
        d.unk0 = t1;
        vtable = vtbl_StateMsg;
        type = 10;
        d.unk8.w[1] = t3;
        d.unk8.w[1] = (int)t3;
        d.unk18 = 1;
        unk0 = d.unk0;
        unk0 = (int)t1;
        unk4 = d.unk4;
        unk8 = d.unk8;
        unk18 = d.unk18;
    }
};

inline int PostM10(StateMachine *sm, const WindowMode4Data &tmpl, u32 t1, u32 t2, u32 t3) {
    M10 msg(tmpl, t1, t2, t3);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

// 0x0207b9b0
int MedalShop_Update(State4C *self, int arg) {
    u16 keys = g_KeysPressed | g_KeysRepeated;
    BOOL changed = FALSE;

    if (MenuState_Update(self, arg)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 1;
    }
    if (self->leaving) {
        return 0;
    }
    if (self->confirming) {
        if (StateMachine_Post(self->owner, 2) == 0) {
            if (g_GameData->language == 2) {
                u32 text = (u32)s_Txt_MedalShop_Update_FR;
                StateMachine_Post(self->owner, 8, text, 0, 0, 0);
            } else if (g_GameData->language == 3) {
                u32 text = (u32)s_Txt_MedalShop_Update_DE;
                StateMachine_Post(self->owner, 8, text, 0, 0, 0);
            } else if (g_GameData->language == 4) {
                u32 text = (u32)s_Txt_MedalShop_Update_IT;
                StateMachine_Post(self->owner, 8, text, 0, 0, 0);
            } else if (g_GameData->language == 5) {
                u32 text = (u32)s_Txt_MedalShop_Update_ES;
                StateMachine_Post(self->owner, 8, text, 0, 0, 0);
            } else if (g_GameData->language == 1) {
                u32 text = (u32)s_Txt_MedalShop_Update_EN;
                StateMachine_Post(self->owner, 8, text, 0, 0, 0);
            }
            AddMoney(-(int)(self->count * 10));
            AddMedals(self->count);
            self->done = 1;
            self->confirming = 0;
        } else {
            if (g_GameData->language == 2) {
                u32 text = (u32)s_Txt_MedalShop_Construct_FR;
                StateMachine_Post(self->owner, 8, text, 0, 0, 0);
            } else if (g_GameData->language == 3) {
                u32 text = (u32)s_Txt_MedalShop_Construct_DE;
                StateMachine_Post(self->owner, 8, text, 0, 0, 0);
            } else if (g_GameData->language == 4) {
                u32 text = (u32)s_Txt_MedalShop_Construct_IT;
                StateMachine_Post(self->owner, 8, text, 0, 0, 0);
            } else if (g_GameData->language == 5) {
                u32 text = (u32)s_Txt_MedalShop_Construct_ES;
                StateMachine_Post(self->owner, 8, text, 0, 0, 0);
            } else if (g_GameData->language == 1) {
                u32 text = (u32)s_Txt_MedalShop_Construct_EN;
                StateMachine_Post(self->owner, 8, text, 0, 0, 0);
            }
            SUB_BG0CNT &= ~3;
            self->confirming = 0;
        }
        return 1;
    }
    if (self->done) {
        if (keys) {
            self->leaving = 1;
            Fade_Start(6, 1, 0);
        }
        return 1;
    }
    if (keys & 0x40) {
        self->count++;
        if (self->count > self->max) {
            self->count = self->max;
        }
        changed = TRUE;
    }
    if (keys & 0x80) {
        self->count--;
        if ((int)self->count < 1) {
            self->count = 1;
        }
        changed = TRUE;
    }
    if (keys & 0x20) {
        self->count += 10;
        if (self->count > self->max) {
            self->count = self->max;
        }
        changed = TRUE;
    }
    if (keys & 0x10) {
        self->count -= 10;
        if ((int)self->count < 1) {
            self->count = 1;
        }
        changed = TRUE;
    }
    if (keys & 0x200) {
        changed = TRUE;
        self->count = 1;
    }
    if (keys & 0x100) {
        changed = TRUE;
        self->count = self->max;
    }
    if (changed) {
        u32 n = self->count;
        BOOL started = FALSE;
        u8 x;
        int i;
        int j;
        self->digits[0] = n / 1000000000;
        n -= self->digits[0] * 1000000000;
        self->digits[1] = n / 100000000;
        n -= self->digits[1] * 100000000;
        self->digits[2] = n / 10000000;
        n -= self->digits[2] * 10000000;
        self->digits[3] = n / 1000000;
        n -= self->digits[3] * 1000000;
        self->digits[4] = n / 100000;
        n -= self->digits[4] * 100000;
        self->digits[5] = n / 10000;
        n -= self->digits[5] * 10000;
        self->digits[6] = n / 1000;
        n -= (s16)(int)self->digits[6] * 1000;
        self->digits[7] = n / 100;
        n -= self->digits[7] * 100;
        self->digits[8] = n / 10;
        n -= self->digits[8] * 10;
        self->digits[9] = n;
        x = 0;
        for (i = 0; i < 5; i++) {
            TextRenderer_PrintTiles(&self->text, &self->screen, i + 13, 6, s_Txt_MedalShop_Update_0);
        }
        for (j = 0; j < 10; j++) {
            if (!started) {
                if (self->digits[j] != 0) {
                    started = TRUE;
                    TextRenderer_PrintTiles(&self->text, &self->screen, x + 13, 6, s_Txt_MedalShop_Update_1, self->digits[j]);
                    x++;
                }
            } else {
                TextRenderer_PrintTiles(&self->text, &self->screen, x + 13, 6, s_Txt_MedalShop_Update_1, self->digits[j]);
                x++;
            }
        }
    }
    if (keys & 2) {
        self->leaving = 1;
        Fade_Start(6, 1, 0);
        return 0;
    }
    if (keys & 1) {
        self->confirming = 1;
        SUB_BG0CNT = (SUB_BG0CNT & ~3) | 3;
        if (g_GameData->language == 2) {
            u32 c = (u32)s_Txt_MedalShop_Update_1_FR;
            u32 b = (u32)s_Txt_MedalShop_Update_2_FR;
            u32 a = (u32)s_Txt_MedalShop_Update_3_FR;
            PostM10(self->owner, s_MedalShop_Update_FR, a, b, c);
        } else if (g_GameData->language == 3) {
            u32 c = (u32)s_Txt_MedalShop_Update_1_DE;
            u32 b = (u32)s_Txt_MedalShop_Update_2_DE;
            u32 a = (u32)s_Txt_MedalShop_Update_3_DE;
            PostM10(self->owner, s_MedalShop_Update_FR, a, b, c);
        } else if (g_GameData->language == 4) {
            u32 c = (u32)s_Txt_MedalShop_Update_1_IT;
            u32 b = (u32)s_Txt_MedalShop_Update_2_IT;
            u32 a = (u32)s_Txt_MedalShop_Update_3_IT;
            PostM10(self->owner, s_MedalShop_Update_FR, a, b, c);
        } else if (g_GameData->language == 5) {
            u32 c = (u32)s_Txt_MedalShop_Update_1_IT;
            u32 b = (u32)s_Txt_MedalShop_Update_1_ES;
            u32 a = (u32)s_Txt_MedalShop_Update_2_ES;
            PostM10(self->owner, s_MedalShop_Update_FR, a, b, c);
        } else if (g_GameData->language == 1) {
            u32 c = (u32)s_Txt_MedalShop_Update_1_IT;
            u32 b = (u32)s_Txt_MedalShop_Update_1_EN;
            u32 a = (u32)s_Txt_MedalShop_Update_2_EN;
            PostM10(self->owner, s_MedalShop_Update_FR, a, b, c);
        }
        return 1;
    }
    return 1;
}



// 0x0207c56c
void MedalShop_Draw(State4C *self) {
    MenuState_Draw(self);
}

// 0x0207c578
void MedalShop_Load(State4C *self) {
    MenuState_Load(self);
}

/* vfunc18: once leaving, changes to state 1. */
// 0x0207c584
void MedalShop_Leave(State4C *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->leaving) {
        StateArg sa;
        sa.unk0 = 0;
        StateMachine_ChangeState(self->owner, 1, &sa, 0);
        return;
    }
    MenuState_PostVBlank(self, arg);
}

/* U16Buf<1536> D0 */
// 0x0207c5ec
U16Buf<1536> *_ZN2vt10U16Buf1536D0Ev(U16Buf<1536> *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

// 0x0207c600
template <> int Array<u16, 1536>::Offset() const { return 0; }

// 0x0207c608
template <> const u16 &Array<u16, 1536>::At(int i) const { return m[i]; }

// 0x0207c614
template <> u16 &Array<u16, 1536>::At(int i) { return m[i]; }

// 0x0207c620
template <> int Array<u16, 1536>::Size() const { return 1536; }

// 0x0207c628
template <> const u16 *Array<u16, 1536>::End() const { return m + 1536; }

// 0x0207c634
template <> u16 *Array<u16, 1536>::End() { return m + 1536; }

// 0x0207c640
template <> const u16 *Array<u16, 1536>::Begin() const { return m; }

// 0x0207c648
template <> u16 *Array<u16, 1536>::Begin() { return m; }

extern "C" {

/* Array<u16, 1536> constructor */
// 0x0207c650
void *ArrayU16x1536_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x1536;
    return self;
}

/* U16Buf<1536>: ByteSize, Data() const, Data(), At(i) const, At(i) */
// 0x0207c660
int _ZNK2vt10U16Buf15368ByteSizeEv(U16Buf<1536> *self) {
    return self->arr.Size() * 2;
}

// 0x0207c678
const u16 *_ZNK2vt10U16Buf15364DataEv(const U16Buf<1536> *self) {
    return &self->arr.At(0);
}

// 0x0207c690
u16 *_ZN2vt10U16Buf15364DataEv(U16Buf<1536> *self) {
    return &self->arr.At(0);
}

// 0x0207c6a8
const u16 *_ZNK2vt10U16Buf15363PtrEi(const U16Buf<1536> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x0207c6bc
u16 *vt::U16Buf1536::Ptr(int i) {
    ::U16Buf<1536> *self = (::U16Buf<1536> *)this;
    return &self->arr.At(i);
}

extern "C" {

/* Array<u16, 1536> D1 (empty) */
// 0x0207c6d0
void *ArrayU16x1536_Dtor(void *self) {
    return self;
}

/* Array<u16, 1536> D0 */
// 0x0207c6d4
void *ArrayU16x1536_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* 0x0207C6E8 / 0x0207C6F8: the this-adjusting thunks of the shadow (compiler-generated). */

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void MedalShop_Dtor(void);
void MedalShop_DeletingDtor(void);
void MedalShop_Update(void);
void MedalShop_Draw(void);
void State_DefaultDrawMain(void);
void MedalShop_Load(void);
void MedalShop_Leave(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void _ZN5ArrayItLi1536EE5BeginEv(void);
void _ZNK5ArrayItLi1536EE5BeginEv(void);
void _ZN5ArrayItLi1536EE3EndEv(void);
void _ZNK5ArrayItLi1536EE3EndEv(void);
void _ZNK5ArrayItLi1536EE4SizeEv(void);
void _ZN5ArrayItLi1536EE2AtEi(void);
void _ZNK5ArrayItLi1536EE2AtEi(void);
void _ZNK5ArrayItLi1536EE6OffsetEv(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void ScreenBuf_Dtor(void);
void ScreenBuf_DeletingDtor(void);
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
void ArrayU16x1536_Dtor(void);
void ArrayU16x1536_DeletingDtor(void);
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
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
extern char s_Txt_ArrayU16x1536_DeletingDtor_0[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_1[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_2[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_3[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_4[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_5[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_6[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_7[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_8[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_9[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_10[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_11[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_12[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_13[];
extern char s_Txt_ArrayU16x1536_DeletingDtor_14[];
#pragma explicit_zero_data on
extern const u32 s_MedalShop_Construct_0[] = {
    0x00000016, 0x00000015, 0x00000011, 0x00000016, 0x00000012, 0x00000000, 0x00000004, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000,
};
extern const u32 s_MedalShop_Update_FR[] = {
    0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
u32 data_02187630[] = {
    0xffff0000, 0x00000004, 0x00000002, 0x00000000,
};
void *s_MedalShop_Construct_1[] = {
    (void *)s_Txt_ArrayU16x1536_DeletingDtor_1, (void *)s_Txt_ArrayU16x1536_DeletingDtor_4, (void *)s_Txt_ArrayU16x1536_DeletingDtor_6,
    (void *)s_Txt_ArrayU16x1536_DeletingDtor_2, (void *)s_Txt_ArrayU16x1536_DeletingDtor_9, (void *)s_Txt_ArrayU16x1536_DeletingDtor_10,
    (void *)s_Txt_ArrayU16x1536_DeletingDtor_0, (void *)s_Txt_ArrayU16x1536_DeletingDtor_11, (void *)s_Txt_ArrayU16x1536_DeletingDtor_14,
    (void *)s_Txt_ArrayU16x1536_DeletingDtor_5, (void *)s_Txt_ArrayU16x1536_DeletingDtor_7, (void *)s_Txt_ArrayU16x1536_DeletingDtor_12,
    (void *)s_Txt_ArrayU16x1536_DeletingDtor_3, (void *)s_Txt_ArrayU16x1536_DeletingDtor_8, (void *)s_Txt_ArrayU16x1536_DeletingDtor_13,
    NULL, NULL,
};
void *vtbl_MedalShop[] = {
    (void *)MedalShop_Dtor, (void *)MedalShop_DeletingDtor, (void *)MedalShop_Update,
    (void *)MedalShop_Draw, (void *)State_DefaultDrawMain, (void *)MedalShop_Load,
    (void *)MedalShop_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage,
};
/* (0x021876B0: _ZTVN2vt10U16Buf1536E, compiler-emitted from the shadow) */
#pragma section ms_data2 begin
void *data_02187704[] = {
    NULL, NULL, (void *)StateMsg_Dtor,
    (void *)StateMsg_DeletingDtor, NULL, NULL,
    (void *)ScreenBuf_Dtor, (void *)ScreenBuf_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
};
void *vtbl_ArrayU16x1536[] = {
    (void *)ArrayU16x1536_Dtor, (void *)ArrayU16x1536_DeletingDtor, (void *)_ZN5ArrayItLi1536EE5BeginEv,
    (void *)_ZNK5ArrayItLi1536EE5BeginEv, (void *)_ZN5ArrayItLi1536EE3EndEv, (void *)_ZNK5ArrayItLi1536EE3EndEv,
    (void *)_ZNK5ArrayItLi1536EE4SizeEv, (void *)_ZN5ArrayItLi1536EE2AtEi, (void *)_ZNK5ArrayItLi1536EE2AtEi,
    (void *)_ZNK5ArrayItLi1536EE6OffsetEv, NULL, NULL,
    (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv,
    (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE6OffsetEv, NULL, NULL,
    (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor, NULL,
    NULL,
};
#pragma section ms_data2 end
char s_Txt_ArrayU16x1536_DeletingDtor_0[] = "Geld";
char s_Txt_ArrayU16x1536_DeletingDtor_1[] = "Money";
char s_Txt_ArrayU16x1536_DeletingDtor_2[] = "Argent";
char s_Txt_ArrayU16x1536_DeletingDtor_3[] = "Dinero";
char s_Txt_ArrayU16x1536_DeletingDtor_4[] = "Medals";
char s_Txt_ArrayU16x1536_DeletingDtor_5[] = "Denaro";
char s_Txt_ArrayU16x1536_DeletingDtor_6[] = "10G Each";
char s_Txt_ArrayU16x1536_DeletingDtor_7[] = "Medaglie";
char s_Txt_ArrayU16x1536_DeletingDtor_8[] = "Medallas";
char s_Txt_ArrayU16x1536_DeletingDtor_9[] = "M\xc2" "dailles";
char s_Txt_ArrayU16x1536_DeletingDtor_10[] = "10G pi\xc1" "ce";
char s_Txt_ArrayU16x1536_DeletingDtor_11[] = "Medaillen";
char s_Txt_ArrayU16x1536_DeletingDtor_12[] = "10G l'una";
char s_Txt_ArrayU16x1536_DeletingDtor_13[] = "10G cada una";
char s_Txt_ArrayU16x1536_DeletingDtor_14[] = "10G pro St\xd0" "ck";
char s_Txt_MedalShop_Construct_0[] = "%10d G";
char s_Txt_MedalShop_Construct_1[] = "x";
char s_Txt_MedalShop_Construct_2[] = "1";
char s_Txt_MedalShop_Construct_FR[] = "Combien ? \x81\x99";
char s_Txt_MedalShop_Construct_DE[] = "Wie viele? \x81\x99";
char s_Txt_MedalShop_Construct_IT[] = "Quante? \x81\x99";
char s_Txt_MedalShop_Construct_ES[] = "\xd3" "Cu\xbdntas? \x81\x99";
char s_Txt_MedalShop_Construct_EN[] = "How many? \x81\x99";
char s_Txt_MedalShop_Update_FR[] = "Merci beaucoup. \x81\x99";
char s_Txt_MedalShop_Update_DE[] = "Vielen Dank! \x81\x99";
char s_Txt_MedalShop_Update_IT[] = "Grazie mille.";
char s_Txt_MedalShop_Update_ES[] = "Muchas gracias. \x81\x99";
char s_Txt_MedalShop_Update_EN[] = "Thank you very much\x81\x99";
char s_Txt_MedalShop_Update_0[] = " ";
char s_Txt_MedalShop_Update_1[] = "&d";
char s_Txt_MedalShop_Update_1_FR[] = "Non";
char s_Txt_MedalShop_Update_2_FR[] = "Oui";
char s_Txt_MedalShop_Update_3_FR[] = "Ok ?";
char s_Txt_MedalShop_Update_1_DE[] = "Nein";
char s_Txt_MedalShop_Update_2_DE[] = "Ja";
char s_Txt_MedalShop_Update_3_DE[] = "Ist das in Ordnung?";
char s_Txt_MedalShop_Update_1_IT[] = "No";
char s_Txt_MedalShop_Update_2_IT[] = "S\xc4";
char s_Txt_MedalShop_Update_3_IT[] = "Va bene?";
char s_Txt_MedalShop_Update_1_ES[] = "S\xc5";
char s_Txt_MedalShop_Update_2_ES[] = "\xd3" "Est\xbd bien?";
char s_Txt_MedalShop_Update_1_EN[] = "Yes";
char s_Txt_MedalShop_Update_2_EN[] = "Is this okay?";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
