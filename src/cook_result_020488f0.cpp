// State 0x7F (ctor CookResult_Construct, vtable vtbl_CookResult): a field state with the bottom-screen
// window (FieldStateBase, game/BottomWindow.h).

#include "game/BottomWindow.h"
#include "game/GameData.h"

/* State 0x7F (cooking, see src/fryingpan_0204abdc.cpp; only the fields used here). */
struct CookResultState : FieldStateBase {
    int phase;                  /* 0x1DA4: 0..8 (CookResult_Draw) */
    int step;                   /* 0x1DA8: 0 start, 1 wait, 2 done */
    u8 unk1DAC[4];              /* 0x1DAC */
    int timer;                  /* 0x1DB0 */
    u8 busy;                    /* 0x1DB4: 1 while ... (Update returns 0) */
    u8 idle;                    /* 0x1DB5: set while the window has nothing to do */
    u8 unk1DB6[0x9A28 - 0x1DB6];
    int recipe;                 /* 0x9A28: result of Cooking_MatchRecipe */
    char name[0x20];            /* 0x9A2C: name of the dish */
    int valueA;                 /* 0x9A4C */
    int valueB;                 /* 0x9A50 */
    int nextState;              /* 0x9A54: own id until changed */
};

typedef char __check_State7F_nextState[((unsigned long)&((CookResultState *)0)->nextState == 0x9A54) ? 1 : -1];

#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100A)

extern "C" void SizeBase_Construct(void *self, int width, int height);
extern "C" void HeapArrayU16_Construct(void *self);
extern "C" void HeapArrayU16_Dtor2(void *self);
extern "C" void *_Znam(u32 size);
extern "C" char vtbl_LocalU16Buffer[];
extern "C" char _ZTVN2vt10HeapU16BufE[];

/* Polymorphic base part with an empty inline destructor (keeps the object address in a register). */
struct VtBase {
    void *vtable;  /* 0x0 */
    ~VtBase() {}
};

/* SizeBase + U16Buffer part (inline constructors; SizeBase_Construct = SizeBase ctor). */
struct LocalSizeBase : VtBase {
    int width;     /* 0x4 */
    int height;    /* 0x8 */

    LocalSizeBase(int w, int h) { SizeBase_Construct(this, w, h); }
};

struct LocalU16Buffer : LocalSizeBase {
    LocalU16Buffer(int w, int h) : LocalSizeBase(w, h) { vtable = vtbl_LocalU16Buffer; }
};

/* Local HeapU16Buffer (TalkState.h; vtable _ZTVN2vt10HeapU16BufE). */
struct LocalHeapU16Buffer : LocalU16Buffer {
    u8 arr[0xC];   /* 0xC: HeapArray<u16> */

    HeapArray<u16> *Arr() { return (HeapArray<u16> *)arr; }
    LocalHeapU16Buffer(int w, int h) : LocalU16Buffer(w, h) {
        HeapArrayU16_Construct(arr);
        vtable = (_ZTVN2vt10HeapU16BufE + 0x8);
        *(void **)arr = (_ZTVN2vt10HeapU16BufE + 0x2c);
        HeapArray<u16> *a = Arr();
        if (!a->Offset()) {
            _ZdaPv(a->data);
            a->count = 0;
        }
        a->count = w * h;
        a->data = (u16 *)_Znam(w * h * 2);
    }
    ~LocalHeapU16Buffer() {
        HeapArrayU16_Dtor2(arr);
        SizeBase_Dtor(this);
    }
};

int Recipe_GetDish(int recipe);
bool Recipe_IsKnown(u32 recipe);
void Recipe_SetDishValues(int recipe, u32 a, u32 b);

/* Message 9 with two row texts (StateMenuMsg in game/UiScreenMsg.h fills three). */
struct StateMenuMsg2 {
    void *vtable;
    int type;
    u32 unk0;
    U32x6 unk4;
    u32 unk1C;

    StateMenuMsg2(const WindowMode3Data &tmpl, const char *t1, const char *t2) {
        WindowMode3Data d = tmpl;
        u32 w1 = (u32)t2;
        d.unk4.w[0] = (u32)t1;
        vtable = vtbl_StateMsg;
        type = 9;
        d.unk4.w[1] = w1;
        d.unk4.w[1] = (int)w1;
        d.unk1C = 0;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk1C = 0;
    }
};
inline int PostText1(StateMachine *sm, const char *text, int a, int b, int c) {
    u32 v = (u32)text;
    StateMsg msg(8, v, a, b, c);
    return StateMachine_Message(sm, &msg);
}

inline int StateMachine_PostMenu2(StateMachine *sm, const WindowMode3Data &tmpl, const char *t1,
                                  const char *t2) {
    StateMenuMsg2 msg(tmpl, t1, t2);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

extern "C" {
void _Z14Recipe_GetDishi(void);
void _Z14Recipe_IsKnownj(void);
void _Z20Recipe_SetDishValuesijj(void);
int BottomWindow_Update(BottomWindow *self);
void BottomWindow_ModeVfunc14(BottomWindow *self);

extern const WindowMode3Data s_CookResult_Draw_FR;
extern char vtbl_State[];
extern char vtbl_StateMsg[];
extern char vtbl_LocalU16Buffer[];
extern char _ZTVN2vt10HeapU16BufE[];
extern char _ZTVN2vt10HeapU16BufE[];
extern char s_EmptyString[];
extern char vtbl_FieldStateBase[];
extern char vtbl_CookResult[];
extern char s_Txt_CookResult_Draw_FR[];
extern char s_Txt_CookResult_Draw_DE[];
extern char s_Txt_CookResult_Draw_IT[];
extern char s_Txt_CookResult_Draw_ES[];
extern char s_Txt_CookResult_Draw_EN[];
extern char s_Txt_CookResult_Draw_1_FR[];
extern char s_Txt_CookResult_Draw_1_DE[];
extern char s_Txt_CookResult_Draw_1_IT[];
extern char s_Txt_CookResult_Draw_1_ES[];
extern char s_Txt_CookResult_Draw_1_EN[];
extern char s_Txt_CookResult_Draw_2_FR[];
extern char s_Txt_CookResult_Draw_2_DE[];
extern char s_Txt_CookResult_Draw_2_IT[];
extern char s_Txt_CookResult_Draw_2_ES[];
extern char s_Txt_CookResult_Draw_2_EN[];
extern char s_Txt_CookResult_Draw_3_FR[];
extern char s_Txt_CookResult_Draw_3_DE[];
extern char s_Txt_CookResult_Draw_3_IT[];
extern char s_Txt_CookResult_Draw_3_ES[];
extern char s_Txt_CookResult_Draw_3_EN[];
extern char s_Txt_CookResult_Draw_4_FR[];
extern char s_Txt_CookResult_Draw_5_FR[];
extern char s_Txt_CookResult_Draw_4_DE[];
extern char s_Txt_CookResult_Draw_5_DE[];
extern char s_Txt_CookResult_Draw_4_IT[];
extern char s_Txt_CookResult_Draw_5_IT[];
extern char s_Txt_CookResult_Draw_4_ES[];
extern char s_Txt_CookResult_Draw_5_ES[];
extern char s_Txt_CookResult_Draw_4_EN[];
extern char s_Txt_CookResult_Draw_5_EN[];
extern char s_Txt_CookResult_Draw_6_EN[];
extern char s_Txt_CookResult_Draw_7_EN[];
extern char s_Txt_CookResult_Draw_6_FR[];
extern char s_Txt_CookResult_Draw_6_DE[];
extern char s_Txt_CookResult_Draw_6_IT[];
extern char s_Txt_CookResult_Draw_6_ES[];
extern char s_Txt_CookResult_Draw_8_EN[];
extern char s_Txt_CookResult_Draw_9_EN[];
extern char s_TalkObjPalette[];
extern char s_TalkCells[];
extern char s_NamePlateBg1Screen[];
extern char s_TextBoxScreen[];
extern int g_CookUtensil;
extern GameData *g_GameData;
extern u16 g_KeysPressed;
void TalkWindow_LoadBackground(int index, int palette, int mainScreen);
void BottomWindow_Construct(BottomWindow *self);
void BottomWindow_Draw(BottomWindow *self);
void SubScreen_InitDisplay(void);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
void Cooking_SetIngredientList(const Item *items, int n);
int Cooking_GetIngredientList(Item *out);
void CookResult_GetCompareTexts(CookResultState *self, int *a, int *b);
int Cooking_MatchRecipe(CookResultState *self, int utensil, const Item *in, int count, int *valueA, int *valueB);
void Recipe_Learn(int recipe, const Item *items, int n, int valueA, int valueB);
void Cooking_AddDish(int recipe);
void Cooking_RemoveIngredients(Item *items, int n);
const char *Item_GetNameStr(const Item *item);
void Fade_Start(int a0, int a1, int a2);
void Pal_LoadObj(const void *src, u32 offset, u32 size, int a3);
int Sound_PlaySeq(int se, int a1);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
int sprintf(char *buf, const char *fmt, ...);
char *strcpy(char *dst, const char *src);

// 0x020488f0
CookResultState *CookResult_Construct(CookResultState *self, StateMachine *owner, int id) {
    self->vtable = vtbl_State;
    self->id = id;
    self->owner = owner;
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_Construct(&self->window);
    self->vtable = vtbl_CookResult;
    self->phase = 0;
    self->step = 0;
    self->busy = 1;
    self->idle = 0;
    self->nextState = id;
    SubScreen_InitDisplay();
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 8;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x204;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 1;
    Pal_LoadObj(s_TalkObjPalette, 0xe0, s_TalkCells - s_TalkObjPalette, 0);
    {
        LocalHeapU16Buffer buf(0x20, 0x18);
        int n = buf.Arr()->Size();
        u16 *p = buf.Arr()->Begin();
        for (; n != 0; n--) {
            *p++ = 0;
        }
        ScreenBuf_Load(&buf, GXS_LoadBG1Scr, 0);
        GXS_LoadBG1Scr(s_NamePlateBg1Screen, 0x580, s_TextBoxScreen - s_NamePlateBg1Screen);
    }
    TalkWindow_LoadBackground(0x30, 4, 0);
    StateMachine_Post(self->owner, 8, (u32)s_EmptyString, 0, 0, 0);
    return self;
}

// 0x02048b24
void CookResult_PostVBlank(CookResultState *self) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->nextState != self->id) {
        StateArg arg;
        arg.unk0 = 0;
        StateMachine_ChangeState(self->owner, self->nextState, &arg, 0);
    }
    BottomWindow_ModeVfunc14(&self->window);
}

// 0x02048b80
int CookResult_Update(CookResultState *self) {
    if (self->busy) {
        return 0;
    }
    if (BottomWindow_Update(&self->window)) {
        self->idle = 0;
        return 1;
    }
    self->idle = 1;
    return 0;
}

// 0x02048bcc
/*
 * Draft of CookResult_Draw (vtable slot 3, Draw: runs the cooking phases 0..8), 99.0% (fmatch): everything matches
 * except, in each of the six message-9 menus of phase 6, `str type` and the `add r6, sp, #d+4`
 * (source of the d.unk4 block copy) come out swapped. Needs StateMenuMsg2 / PostText1 /
 * StateMachine_PostMenu2 above. Stack layout notes: mwcc orders the stack objects of inlined
 * helpers by inline depth (all StateMsg objects must come from one-level helpers, hence PostText1
 * instead of StateMachine_PostText), the WindowMode3Data copies are ctor locals (one level deeper).
 * [M9]: the swap is decided by mwcc's pre-RA scheduling pass (register-pressure mode, see
 * docs/idioms/scheduling.md "How mwcc schedules"): the ROM's pass-1 order has the type store
 * before the add; ours puts the add between the vptr and type stores (tools/sched).
 */
void CookResult_Draw(CookResultState *self) {
    BottomWindow_Draw(&self->window);
    switch (self->phase) {
    case 0:
        if (self->step == 0) {
            int utensil = g_CookUtensil;
            Item items[8];
            int n = Cooking_GetIngredientList(items);
            Cooking_RemoveIngredients(items, n);
            self->recipe = Cooking_MatchRecipe(self, utensil, items, n, &self->valueA, &self->valueB);
            Cooking_AddDish(self->recipe);
            Item dish;
            dish.id = Recipe_GetDish(self->recipe);
            strcpy(self->name, Item_GetNameStr(&dish));
            self->timer = 0;
            self->step = 1;
        }
        if (self->step == 1) {
            if (self->timer == 0x19) {
                Sound_PlaySeq(0xca, 2);
            } else if (self->timer == 0xbe) {
                Fade_Start(1, 1, 0);
                self->step = 2;
            }
            self->timer++;
        }
        if (self->step == 2) {
            self->phase = 1;
            self->step = 0;
        }
        break;
    case 1:
        if (self->step == 0) {
            self->timer = 0;
            self->step = 1;
        }
        if (self->step == 1) {
            if (self->timer == 0x14) {
                self->step = 2;
            }
            self->timer++;
        }
        if (self->step == 2) {
            int recipe = self->recipe;
            if (recipe == 0x17 || recipe == 0x41 || recipe == 0x54 || recipe == 0x68 || recipe == 0x77 ||
                recipe == 0x8b) {
                self->phase = 2;
            } else if (!Recipe_IsKnown(recipe)) {
                self->phase = 3;
            } else {
                self->phase = 4;
            }
            self->busy = 0;
            self->step = 0;
        }
        break;
    case 2:
        if (self->step == 0) {
            int lang = g_GameData->language;
            if (lang == 2) {
                PostText1(self->owner, s_Txt_CookResult_Draw_FR, 2, 1, 0);
            } else if (lang == 3) {
                PostText1(self->owner, s_Txt_CookResult_Draw_DE, 2, 1, 0);
            } else if (lang == 4) {
                PostText1(self->owner, s_Txt_CookResult_Draw_IT, 2, 1, 0);
            } else if (lang == 5) {
                PostText1(self->owner, s_Txt_CookResult_Draw_ES, 2, 1, 0);
            } else if (lang == 1) {
                PostText1(self->owner, s_Txt_CookResult_Draw_EN, 2, 1, 0);
            }
            self->step = 1;
        }
        if (self->step == 1 && self->idle && (g_KeysPressed & 1)) {
            self->step = 2;
        }
        if (self->step == 2) {
            self->phase = 8;
            self->step = 0;
        }
        break;
    case 3:
        if (self->step == 0) {
            char text[71];
            int lang = g_GameData->language;
            if (lang == 2) {
                sprintf(text, s_Txt_CookResult_Draw_1_FR, self->name);
            } else if (lang == 3) {
                sprintf(text, s_Txt_CookResult_Draw_1_DE, self->name);
            } else if (lang == 4) {
                sprintf(text, s_Txt_CookResult_Draw_1_IT, self->name);
            } else if (lang == 5) {
                sprintf(text, s_Txt_CookResult_Draw_1_ES, self->name);
            } else if (lang == 1) {
                sprintf(text, s_Txt_CookResult_Draw_1_EN, self->name);
            }
            StateMachine_Post(self->owner, 8, (u32)text, 2, 1, 0);
            self->step = 1;
        }
        if (self->step == 1 && self->idle && (g_KeysPressed & 1)) {
            self->step = 2;
        }
        if (self->step == 2) {
            Item items[8];
            int n = Cooking_GetIngredientList(items);
            Recipe_Learn(self->recipe, items, n, self->valueA, self->valueB);
            Recipe_SetDishValues(self->recipe, self->valueA, self->valueB);
            self->phase = 8;
            self->step = 0;
        }
        break;
    case 4:
        if (self->step == 0) {
            char text[71];
            int lang = g_GameData->language;
            if (lang == 2) {
                sprintf(text, s_Txt_CookResult_Draw_2_FR, self->name);
            } else if (lang == 3) {
                sprintf(text, s_Txt_CookResult_Draw_2_DE, self->name);
            } else if (lang == 4) {
                sprintf(text, s_Txt_CookResult_Draw_2_IT, self->name);
            } else if (lang == 5) {
                sprintf(text, s_Txt_CookResult_Draw_2_ES, self->name);
            } else if (lang == 1) {
                sprintf(text, s_Txt_CookResult_Draw_2_EN, self->name);
            }
            StateMachine_Post(self->owner, 8, (u32)text, 2, 1, 0);
            self->step = 1;
        }
        if (self->step == 1 && self->idle && (g_KeysPressed & 1)) {
            self->step = 2;
        }
        if (self->step == 2) {
            self->phase = 5;
            self->step = 0;
        }
        break;
    case 5:
        if (self->step == 0) {
            char text[71];
            int a;
            int b;
            CookResult_GetCompareTexts(self, &a, &b);
            int lang = g_GameData->language;
            if (lang == 2) {
                sprintf(text, s_Txt_CookResult_Draw_3_FR, a, b);
            } else if (lang == 3) {
                sprintf(text, s_Txt_CookResult_Draw_3_DE, a, b);
            } else if (lang == 4) {
                sprintf(text, s_Txt_CookResult_Draw_3_IT, a, b);
            } else if (lang == 5) {
                sprintf(text, s_Txt_CookResult_Draw_3_ES, a, b);
            } else if (lang == 1) {
                sprintf(text, s_Txt_CookResult_Draw_3_EN, a, b);
            }
            StateMachine_Post(self->owner, 8, (u32)text, 2, 1, 0);
            self->step = 1;
        }
        if (self->step == 1 && self->idle && (g_KeysPressed & 1)) {
            self->step = 2;
        }
        if (self->step == 2) {
            self->phase = 6;
            self->step = 0;
        }
        break;
    case 6:
        if (self->step == 0) {
            int lang = g_GameData->language;
            if (lang == 2) {
                StateMachine_PostMenu2(self->owner, s_CookResult_Draw_FR, s_Txt_CookResult_Draw_5_FR, s_Txt_CookResult_Draw_4_FR);
            } else if (lang == 3) {
                StateMachine_PostMenu2(self->owner, s_CookResult_Draw_FR, s_Txt_CookResult_Draw_5_DE, s_Txt_CookResult_Draw_4_DE);
            } else if (lang == 4) {
                StateMachine_PostMenu2(self->owner, s_CookResult_Draw_FR, s_Txt_CookResult_Draw_5_IT, s_Txt_CookResult_Draw_4_IT);
            } else if (lang == 5) {
                StateMachine_PostMenu2(self->owner, s_CookResult_Draw_FR, s_Txt_CookResult_Draw_5_ES, s_Txt_CookResult_Draw_4_ES);
            } else if (lang == 1) {
                StateMachine_PostMenu2(self->owner, s_CookResult_Draw_FR, s_Txt_CookResult_Draw_5_EN, s_Txt_CookResult_Draw_4_EN);
            } else {
                StateMachine_PostMenu2(self->owner, s_CookResult_Draw_FR, s_Txt_CookResult_Draw_7_EN, s_Txt_CookResult_Draw_6_EN);
            }
            self->step = 1;
        }
        if (self->step == 1 && self->idle) {
            if (StateMachine_Post(self->owner, 2) == 0) {
                self->phase = 7;
                self->step = 2;
            } else if (StateMachine_Post(self->owner, 2) == 1) {
                self->phase = 8;
                self->step = 2;
            }
        }
        if (self->step == 2) {
            self->step = 0;
        }
        break;
    case 7:
        if (self->step == 0) {
            int lang = g_GameData->language;
            if (lang == 2) {
                PostText1(self->owner, s_Txt_CookResult_Draw_6_FR, 2, 1, 0);
            } else if (lang == 3) {
                PostText1(self->owner, s_Txt_CookResult_Draw_6_DE, 2, 1, 0);
            } else if (lang == 4) {
                PostText1(self->owner, s_Txt_CookResult_Draw_6_IT, 2, 1, 0);
            } else if (lang == 5) {
                PostText1(self->owner, s_Txt_CookResult_Draw_6_ES, 2, 1, 0);
            } else if (lang == 1) {
                PostText1(self->owner, s_Txt_CookResult_Draw_8_EN, 2, 1, 0);
            } else {
                PostText1(self->owner, s_Txt_CookResult_Draw_9_EN, 2, 1, 0);
            }
            self->step = 1;
        }
        if (self->step == 1 && self->idle && (g_KeysPressed & 1)) {
            self->step = 2;
        }
        if (self->step == 2) {
            Item items[8];
            int n = Cooking_GetIngredientList(items);
            Recipe_Learn(self->recipe, items, n, self->valueA, self->valueB);
            Recipe_SetDishValues(self->recipe, self->valueA, self->valueB);
            self->phase = 8;
            self->step = 0;
        }
        break;
    case 8:
        if (self->step == 0) {
            self->step = 1;
        }
        if (self->step == 1) {
            self->step = 2;
        }
        if (self->step == 2) {
            Cooking_SetIngredientList(0, 0);
            self->nextState = 1;
            Fade_Start(6, 1, 0);
            self->step = 0;
        }
        break;
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void CookResult_Dtor(void);
void CookResult_DeletingDtor(void);
void CookResult_Update(void);
void CookResult_Draw(void);
void State_DefaultDrawMain(void);
void FieldStateBase_Load(void);
void CookResult_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void FieldStateBase_OnMessage(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void State_DefaultOnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void BottomWindow_Dtor(void);
void BottomWindow_DeletingDtor(void);
void WindowModeMsg_Dtor(void);
void WindowModeMsg_DeletingDtor(void);
void _ZN2vt10HeapU16BufD1Ev(void);
void _ZN2vt10HeapU16BufD0Ev(void);
void _ZN2vt10HeapU16Buf3PtrEi(void);
void _ZNK2vt10HeapU16Buf3PtrEi(void);
void _ZN2vt10HeapU16Buf4DataEv(void);
void _ZNK2vt10HeapU16Buf4DataEv(void);
void _ZNK2vt10HeapU16Buf8ByteSizeEv(void);
void _ZThn12_N2vt10HeapU16BufD1Ev(void);
void _ZThn12_N2vt10HeapU16BufD0Ev(void);
void _ZN9HeapArrayItE5BeginEv(void);
void _ZNK9HeapArrayItE5BeginEv(void);
void _ZN9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE4SizeEv(void);
void _ZN9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE6OffsetEv(void);
void ScreenBuf_Dtor(void);
void ScreenBuf_DeletingDtor(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
void HeapArrayU16_Dtor(void);
void HeapArrayU16_DeletingDtor(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
#pragma explicit_zero_data on
extern const WindowMode3Data s_CookResult_Draw_FR = {
    {                    2 },
    { { 0, 0, 0, 0, 0, 0 } },
    {                    0 },
};
u32 data_02180100[] = {
    0xffff0000, 0x00000000, 0x00000002,
};
u32 data_0218010c[] = {
    0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_CookResult[] = {
    (void *)CookResult_Dtor, (void *)CookResult_DeletingDtor, (void *)CookResult_Update,
    (void *)CookResult_Draw, (void *)State_DefaultDrawMain, (void *)FieldStateBase_Load,
    (void *)CookResult_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)FieldStateBase_OnMessage, NULL,
    NULL, NULL, (void *)State_DeletingDtor,
    (void *)State_DefaultUpdate, (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain,
    (void *)State_DefaultVBlank, (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay,
    (void *)State_DefaultVfunc20, (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage,
};
void *s_ArrayU16x9_DeletingDtor_0[] = {
    NULL, NULL, (void *)StateMsg_Dtor,
    (void *)StateMsg_DeletingDtor, NULL, NULL,
};
void *s_ArrayU16x9_DeletingDtor_1[] = {
    (void *)BottomWindow_Dtor, (void *)BottomWindow_DeletingDtor, NULL,
    NULL, (void *)WindowModeMsg_Dtor, (void *)WindowModeMsg_DeletingDtor,
    NULL, NULL, (void *)_ZN2vt10HeapU16BufD1Ev,
    (void *)_ZN2vt10HeapU16BufD0Ev, (void *)_ZN2vt10HeapU16Buf3PtrEi, (void *)_ZNK2vt10HeapU16Buf3PtrEi,
    (void *)_ZN2vt10HeapU16Buf4DataEv, (void *)_ZNK2vt10HeapU16Buf4DataEv, (void *)_ZNK2vt10HeapU16Buf8ByteSizeEv,
    NULL, NULL, (void *)_ZThn12_N2vt10HeapU16BufD1Ev,
    (void *)_ZThn12_N2vt10HeapU16BufD0Ev, (void *)_ZN9HeapArrayItE5BeginEv, (void *)_ZNK9HeapArrayItE5BeginEv,
    (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE4SizeEv,
    (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE6OffsetEv,
    NULL, NULL, (void *)ScreenBuf_Dtor,
    (void *)ScreenBuf_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)_ZN11ClosingFileD1Ev,
    (void *)_ZN11ClosingFileD0Ev, NULL, NULL,
    (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv,
    (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE6OffsetEv, NULL, NULL,
};
void *s_ArrayU16x9_DeletingDtor_2[] = {
    (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor, NULL,
    NULL,
};
char s_Txt_CookResult_Draw_FR[] = "\xaa" "a n'a pas march\xc2 comme\npr\xc2vu\x81" "c";
char s_Txt_CookResult_Draw_DE[] = "Das war nicht richtig\x81" "c";
char s_Txt_CookResult_Draw_IT[] = "Non \xc1 venuto bene...";
char s_Txt_CookResult_Draw_ES[] = "No result\xca bien\x81" "c";
char s_Txt_CookResult_Draw_EN[] = "It didn't come out right\x81" "c";
char s_Txt_CookResult_Draw_1_FR[] = "Plat pr\xc2par\xc2 :\n%s.\nNote la recette.";
char s_Txt_CookResult_Draw_1_DE[] = "%s\nfertig!\nNotiere das Rezept!";
char s_Txt_CookResult_Draw_1_IT[] = "Ricetta preparata:\n%s.\nScrivi la ricetta.";
char s_Txt_CookResult_Draw_1_ES[] = "Has preparado:\n%s.\nEscribe la receta.";
char s_Txt_CookResult_Draw_1_EN[] = "%s\nis done.\nWrite down the recipe.";
char s_Txt_CookResult_Draw_2_FR[] = "Plat pr\xc2par\xc2 :\n%s.";
char s_Txt_CookResult_Draw_2_DE[] = "%s\nfertig.";
char s_Txt_CookResult_Draw_2_IT[] = "Ricetta preparata:\n%s.";
char s_Txt_CookResult_Draw_2_ES[] = "Has preparado:\n%s.";
char s_Txt_CookResult_Draw_2_EN[] = "%s\nis done.";
char s_Txt_CookResult_Draw_3_FR[] = "Compar\xc2 \xbc la derni\xc1re fois...\n%s\n%s";
char s_Txt_CookResult_Draw_3_DE[] = "Im Vergleich zum letzten\nMal... %s\n%s";
char s_Txt_CookResult_Draw_3_IT[] = "Rispetto all'ultima volta...\n%s\n%s";
char s_Txt_CookResult_Draw_3_ES[] = "Comparaci\xcan con anterior.\n%s\n%s";
char s_Txt_CookResult_Draw_3_EN[] = "Compared to the last time...\n%s\n%s";
char s_Txt_CookResult_Draw_4_FR[] = "Conserver l'ancienne recette.";
char s_Txt_CookResult_Draw_5_FR[] = "Effacer la recette.";
char s_Txt_CookResult_Draw_4_DE[] = "Altes Rezept behalten.";
char s_Txt_CookResult_Draw_5_DE[] = "Rezept \xd0" "berschreiben.";
char s_Txt_CookResult_Draw_4_IT[] = "Tieni la ricetta vecchia.";
char s_Txt_CookResult_Draw_5_IT[] = "Sovrascrivi la ricetta.";
char s_Txt_CookResult_Draw_4_ES[] = "Guardar la receta anterior.";
char s_Txt_CookResult_Draw_5_ES[] = "Sobreescribir la receta.";
char s_Txt_CookResult_Draw_4_EN[] = "Keep the old recipe.";
char s_Txt_CookResult_Draw_5_EN[] = "Overwrite the recipe.";
char s_Txt_CookResult_Draw_6_EN[] = "\x83\x8c\x83V\x83s\x82\xcd\x91O\x82\xcc\x82\xdc\x82\xdc\x82\xc9\x82\xb5\x82\xc6\x82\xad";
char s_Txt_CookResult_Draw_7_EN[] = "\x83\x8c\x83V\x83s\x82\xf0\x90V\x82\xb5\x82\xad\x8f\x91\x82\xab\x82\xa9\x82\xa6\x82\xe9";
char s_Txt_CookResult_Draw_6_FR[] = "Recette mise \xbc jour.";
char s_Txt_CookResult_Draw_6_DE[] = "Rezept aktualisiert!";
char s_Txt_CookResult_Draw_6_IT[] = "Ricetta aggiornata.";
char s_Txt_CookResult_Draw_6_ES[] = "Receta actualizada.";
char s_Txt_CookResult_Draw_8_EN[] = "Updated the recipe.";
char s_Txt_CookResult_Draw_9_EN[] = "\x83\x8c\x83V\x83s\x82\xf0\x90V\x82\xb5\x82\xad\x8f\x91\x82\xab\x82\xa9\x82\xa6\x82\xbd\x81" "B";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
