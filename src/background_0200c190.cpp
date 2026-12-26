#include "game/TalkState.h"
#include "game/MinMax.h"
#include "game/ListState.h"
#include "game/GameData.h"
#include "game/npc.h"
#include "game/U16Buf.h"

/*
 * The file owns its data [T2]. Vtable shadows (U16BUF_SHADOW, game/U16Buf.h) of the two u16
 * buffers whose vtables sit in this TU's data, so that the compiler emits them together with the
 * this-adjusting thunks 0x0200ED28..0x0200ED68 (thunks in class definition order: HeapU16Buf
 * first). Key functions Ptr(int) 0x0200E890 / 0x0200E8B8.
 *
 * Data layout: compiler vtables always come after the other objects of their .data section, and
 * a class's vtable goes to the section that is current where the class is defined
 * (`#pragma section NAME begin/end`). The TU's .data is therefore split into three sections, each
 * created where its first object is defined (after the functions, address order):
 *   .data      s_TalkStatics (const-ref temporaries, path pointer) + _ZTVN2vt8U16Buf32E
 *   bg_data2   data_02175b84..0x02175c7c + _ZTVN2vt10HeapU16BufE (class defined in bg_data2)
 *   bg_data3   0x02175cd0..0x02175e0c (vtable copies, the {0, 0} origin, ...)
 * followed by the three strings (own sections).
 */
#pragma define_section bg_data2 ".data" ".bss" abs32 RW
#pragma define_section bg_data3 ".data" ".bss" abs32 RW

typedef HeapArray<u16> HeapArrayU16;
typedef Array<u16, 32> ArrayU16_32;
namespace vt {
#pragma section bg_data2 begin
U16BUF_SHADOW(HeapU16Buf, HeapArrayU16)
#pragma section bg_data2 end
U16BUF_SHADOW(U16Buf32, ArrayU16_32)
}  // namespace vt

extern "C" {

extern char vtbl_State[];
extern char vtbl_BottomWindow[];
extern char vtbl_WindowModeMsg[];
extern char vtbl_ConsObj[];
extern char vtbl_LocalU16Buffer[];
extern TalkStatics s_TalkStatics;
extern char _ZTVN2vt8U16Buf32E[];
extern char vtbl_TalkState[];
extern char _ZTVN2vt10HeapU16BufE[];
extern char vtbl_FieldStateBase[];
extern char s_SpeakerMarkerCells[];
extern char s_TalkObjPalette[];
extern char s_TalkCells[];
extern char s_HeartCells[];
extern char s_NamePlateBg1Screen[];
extern char s_TextBoxScreen[];
extern char g_SpriteMgr[];
void State_Dtor(void *self);
void UiPos_SetShown(void *self, bool b);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
SizeBase *SizeBase_Construct(void *self, int width, int height);
void HeapArrayU16_Dtor2(void *self);
void TalkState_Draw(TalkState *self, int arg);
void TalkState_SetBackground(TalkState *self, int mode);
void TalkState_SetNames(TalkState *self, int nameL, int nameR);
void TalkState_SetPortraits(TalkState *self, int charL, int exprL, int charR, int exprR);
void TalkState_UpdateHearts(TalkState *self);
void TalkWindow_LoadBackground(int mode, int, int mainScreen);
void ScreenBuf_Blit(SizeBase *self, SizeBase *src, int x, int y);
Array<u16, 32> *ArrayU16x32_Construct(Array<u16, 32> *self);
HeapArray<u16> *HeapArrayU16_Construct(HeapArray<u16> *self);
void UiButtonSprite_ConstructAt2(void *self, int id, int a, int b, int x, int y);
void CellSprite_SetAnimation(void *self, void *cells, int a2, int a3);
void BottomWindow_Construct(void *self);
void BottomWindow_DestroyMode(void *self);
int BottomWindow_GetMode(void *self);
int BottomWindow_Update(void *self);
void BottomWindow_Draw(void *self);
void BottomWindow_LoadScreen(void *self);
void BottomWindow_ModeVfunc14(void *self);
int FieldStateBase_OnMessage(void *self, void *msg);
void SubScreen_InitDisplay(void);
void MainScreen_InitDisplay(void);
void BgChar_LoadSolid(void (*load)(void), int, int, int);
void ScreenBuf_Load(void *buf, void (*load)(void), int offset);
void Fade_Start(int a0, int a1, int a2);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void Pal_LoadObj(const void *src, u32 offset, u32 size, int a3);
void SpriteMgr_Add(void *, int, int, void *, int);
void GX_LoadBG0Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG0Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG0Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG0Char(const void *src, u32 offset, u32 size);
void GX_LoadBG2Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Char(const void *src, u32 offset, u32 size);

/* Inlined destructor chain of TalkState (members, field-state base, State). */
static inline void TalkState_Destroy(TalkState *self) {
    self->faceR.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->faceR);
    self->faceL.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->faceL);
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_ChangeMode((BottomWindow *)self->unkC, 0, WindowNoneMsg());
    *(void **)self->unkC = vtbl_BottomWindow;
    BottomWindow_DestroyMode(self->unkC);
    IArrayU16_DtorBody(self->unk24);
    SizeBase_Dtor(self->unk18);
    State_Dtor(self);
}

/* vfunc18 of state 0x67 (vtable vtbl_BuildPlacement) and of the field-state base: forwards to the
   object at +0xC. */
// 0x0200c190
void BuildPlacement_PostVBlank(TalkState *self) {
    BottomWindow_ModeVfunc14(self->unkC);
}

}  // extern "C"

/* Local u16 buffers with their inline constructors/destructors (as cook_result's LocalHeapU16Buffer):
   a 32 x 24 HeapU16Buf screen and a U16Buf<32> (16 x 2 tiles). */
struct SbVtBase {
    void *vtable;
    ~SbVtBase() {}
};
struct SbSizeBase : SbVtBase {
    int width;
    int height;
    SbSizeBase(int w, int h) { SizeBase_Construct(this, w, h); }
};
struct SbU16Buffer : SbSizeBase {
    SbU16Buffer(int w, int h) : SbSizeBase(w, h) { vtable = vtbl_LocalU16Buffer; }
    ScreenBuf *Buf() { return (ScreenBuf *)this; }
};
struct SbHeapU16Buf : SbU16Buffer {
    u8 arr[0xC];
    HeapArray<u16> *Arr() { return (HeapArray<u16> *)arr; }
    SbHeapU16Buf(int w, int h) : SbU16Buffer(w, h) {
        HeapArrayU16_Construct((HeapArray<u16> *)arr);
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
    ~SbHeapU16Buf() {
        HeapArrayU16_Dtor2(arr);
        SizeBase_Dtor(this);
    }
};
struct SbU16Buf32 : SbU16Buffer {
    u8 arr[0x44];
    SbU16Buf32() : SbU16Buffer(0x10, 2) {
        ArrayU16x32_Construct((Array<u16, 32> *)arr);
        vtable = _ZTVN2vt8U16Buf32E + 0x8;
        *(void **)arr = _ZTVN2vt8U16Buf32E + 0x2c;
    }
    ~SbU16Buf32() {
        IArrayU16_DtorBody(arr);
        SizeBase_Dtor(this);
    }
};

#define TS_REG_BG0CNT (*(vu16 *)0x04000008)
#define TS_REG_BG1CNT (*(vu16 *)0x0400000A)
#define TS_REG_BG2CNT (*(vu16 *)0x0400000C)
#define TS_REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define TS_REG_DB_BG1CNT (*(vu16 *)0x0400100A)
#define TS_REG_DB_BG2CNT (*(vu16 *)0x0400100C)

typedef void (*TsLoadFn)(void);

/* Class-pointer views (one result-copy pcode each, moves the 100-pcode block split, scheduling.md [SH2]). */
namespace tsview {
extern "C" ButtonSpriteRaw *BottomWindow_Construct(void *self);
extern "C" ButtonSpriteRaw *UiButtonSprite_ConstructAt2(void *self, int id, int a, int b, int x, int y);
extern "C" ButtonSpriteRaw *CellSprite_SetAnimation(void *self, void *cells, int a2, int a3);
}

/*
 * POD view of the talk-window argument (TalkArg / TalkArgSub layout, game/TalkArg.h, without its
 * constructors): the original reads every field through a by-value accessor of `TsSub(arg)`; the
 * four (two) `TsSub(arg)` copies of one call are CSE'd into one, which is why the copy sits at the
 * bottom of the frame (below the accessors' parameter copies), and no copy is elided [MID2].
 */
struct TsArgSub {
    s16 charL;   /* 0x0 */
    s16 charR;   /* 0x2 */
    s16 nameL;   /* 0x4 */
    s16 nameR;   /* 0x6 */
    s8 exprL;    /* 0x8 */
    s8 exprR;    /* 0x9 */
    s8 bg;       /* 0xA */
    s8 unkB;     /* 0xB: unused */
    int unkC;    /* 0xC */
};
struct TsArg {
    int unk0;
    TsArgSub sub;
};
static inline TsArgSub TsSub(const TsArgSub &s) { return s; }
static inline int TsBackground(TsArgSub s) { return s.bg; }
static inline int TsCharL(TsArgSub s) { return s.charL; }
static inline int TsExprL(TsArgSub s) { return s.exprL; }
static inline int TsCharR(TsArgSub s) { return s.charR; }
static inline int TsExprR(TsArgSub s) { return s.exprR; }
static inline int TsNameL(TsArgSub s) { return s.nameL; }
static inline int TsNameR(TsArgSub s) { return s.nameR; }

extern "C" {
// 0x0200c1a0
TalkState *TalkState_Construct(TalkState *self, StateMachine *owner, int id, int mainScreen, TsArg *arg) {
    self->vtable = vtbl_State;
    self->id = id;
    self->owner = owner;
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_Construct(self->unkC);
    self->vtable = vtbl_TalkState;
    self->portraitL = 0xc4;
    self->portraitR = 0xc4;
    self->nameL = 0xc4;
    self->nameR = 0xc4;
    self->exprL = -1;
    self->exprR = -1;
    self->background = -1;
    self->activeL = 0;
    self->activeR = 0;
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[0], 1, 0, 0, 100, 0x3e);
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[1], 2, 0, 0, 0x8c, 0x3e);
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[2], 0, 0, 2, 0x80, 0x46);
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[3], 0, 0, 2, 0x80, 0x46);
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[4], 3, 0, 0, 0x18, 0xaa);
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[5], 0xf, 0, 0, 0xe8, 0xaa);
    ConsObj_Construct(&self->faceL);
    ConsObj_Construct(&self->faceR);
    self->mainScreen = mainScreen;
    if (self->mainScreen) {
        MainScreen_InitDisplay();
        TS_REG_BG0CNT = (TS_REG_BG0CNT & 0x43) | 8;
        TS_REG_BG1CNT = (TS_REG_BG1CNT & 0x43) | 0x204;
        TS_REG_BG2CNT = (TS_REG_BG2CNT & 0x43) | 0x410;
        TS_REG_BG1CNT = (TS_REG_BG1CNT & ~3) | 1;
        TS_REG_BG2CNT = (TS_REG_BG2CNT & ~3);
        self->unkC[0x1D94] = 1;  /* window.mainScreen */
    } else {
        SubScreen_InitDisplay();
        TS_REG_DB_BG0CNT = (TS_REG_DB_BG0CNT & 0x43) | 8;
        TS_REG_DB_BG1CNT = (TS_REG_DB_BG1CNT & 0x43) | 0x204;
        TS_REG_DB_BG2CNT = (TS_REG_DB_BG2CNT & 0x43) | 0x410;
        TS_REG_DB_BG1CNT = (TS_REG_DB_BG1CNT & ~3) | 1;
        TS_REG_DB_BG2CNT = (TS_REG_DB_BG2CNT & ~3);
    }
    Pal_LoadObj(s_TalkObjPalette, 0xe0, s_TalkCells - s_TalkObjPalette, self->mainScreen);
    {
        SbHeapU16Buf buf(0x20, 0x18);
        int n = buf.Arr()->Size();
        u16 *p = buf.Arr()->Begin();
        for (; n != 0; n--) {
            *p++ = 0;
        }
        if (self->mainScreen) {
            ScreenBuf_Load(&buf, (TsLoadFn)GX_LoadBG1Scr, 0);
            GX_LoadBG1Scr(s_NamePlateBg1Screen, 0x580, s_TextBoxScreen - s_NamePlateBg1Screen);
        } else {
            ScreenBuf_Load(&buf, (TsLoadFn)GXS_LoadBG1Scr, 0);
            GXS_LoadBG1Scr(s_NamePlateBg1Screen, 0x580, s_TextBoxScreen - s_NamePlateBg1Screen);
        }
    }
    {
        SbHeapU16Buf screen(0x20, 0x18);
        int n = screen.Arr()->Size();
        u16 *p = screen.Arr()->Begin();
        for (; n != 0; n--) {
            *p++ = 0;
        }
        SbU16Buf32 plateL;
        SbU16Buf32 plateR;
        int y;
        int c;
        int x;
        for (x = 0, c = 0; x < 0x10; x++, c += 2) {
            for (y = 0; y < 2; y++) {
                plateL.Buf()->At(x, y) = (y + c + 1) & 0x3ff;
                plateR.Buf()->At(x, y) = (y + c + 0x21) & 0x3ff;
            }
        }
        ScreenBuf_Blit((SizeBase *)&screen, (SizeBase *)&plateL, 1, 0x16);
        ScreenBuf_Blit((SizeBase *)&screen, (SizeBase *)&plateR, 0x11, 0x16);
        if (self->mainScreen) {
            ScreenBuf_Load(&screen, (TsLoadFn)GX_LoadBG2Scr, 0);
            BgChar_LoadSolid((TsLoadFn)GX_LoadBG2Char, 0, 1, 0);
        } else {
            ScreenBuf_Load(&screen, (TsLoadFn)GXS_LoadBG2Scr, 0);
            BgChar_LoadSolid((TsLoadFn)GXS_LoadBG2Char, 0, 1, 0);
        }
    }
    tsview::CellSprite_SetAnimation(&self->buttons[1], s_SpeakerMarkerCells, 0, 0);
    tsview::CellSprite_SetAnimation(&self->buttons[0], s_SpeakerMarkerCells, 1, 0);
    UiPos_SetShown(self->buttons[1].sprite, true);
    UiPos_SetShown(self->buttons[0].sprite, true);
    tsview::CellSprite_SetAnimation(&self->buttons[4], s_HeartCells, 0, 0);
    tsview::CellSprite_SetAnimation(&self->buttons[5], s_HeartCells, 0, 0);
    TalkState_SetBackground(self, TsBackground(TsSub(arg->sub)));
    TalkState_SetPortraits(self, TsCharL(TsSub(arg->sub)), TsExprL(TsSub(arg->sub)), TsCharR(TsSub(arg->sub)), TsExprR(TsSub(arg->sub)));
    TalkState_SetNames(self, TsNameL(TsSub(arg->sub)), TsNameR(TsSub(arg->sub)));
    TalkState_UpdateHearts(self);
    Fade_Start(1, 1, self->mainScreen);
    return self;
}

/* U16Buf<32> D1 */
// 0x0200c90c
U16Buf<32> *_ZN2vt8U16Buf32D1Ev(U16Buf<32> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* HeapU16Buf D1 */
// 0x0200c92c
HeapU16Buf *_ZN2vt10HeapU16BufD1Ev(HeapU16Buf *self) {
    HeapArrayU16_Dtor2(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

// 0x0200c94c
TalkState *TalkState_ConstructBase(TalkState *self, StateMachine *owner, int id, int mainScreen, TsArg *arg) {
    self->vtable = vtbl_State;
    self->id = id;
    self->owner = owner;
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_Construct(self->unkC);
    self->vtable = vtbl_TalkState;
    self->portraitL = 0xc4;
    self->portraitR = 0xc4;
    self->nameL = 0xc4;
    self->nameR = 0xc4;
    self->exprL = -1;
    self->exprR = -1;
    self->background = -1;
    self->activeL = 0;
    self->activeR = 0;
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[0], 1, 0, 0, 100, 0x3e);
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[1], 2, 0, 0, 0x8c, 0x3e);
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[2], 0, 0, 2, 0x80, 0x46);
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[3], 0, 0, 2, 0x80, 0x46);
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[4], 3, 0, 0, 0x18, 0xaa);
    tsview::UiButtonSprite_ConstructAt2(&self->buttons[5], 0xf, 0, 0, 0xe8, 0xaa);
    ConsObj_Construct(&self->faceL);
    ConsObj_Construct(&self->faceR);
    self->mainScreen = mainScreen;
    if (self->mainScreen) {
        MainScreen_InitDisplay();
        TS_REG_BG0CNT = (TS_REG_BG0CNT & 0x43) | 8;
        TS_REG_BG1CNT = (TS_REG_BG1CNT & 0x43) | 0x204;
        TS_REG_BG2CNT = (TS_REG_BG2CNT & 0x43) | 0x410;
        TS_REG_BG1CNT = (TS_REG_BG1CNT & ~3) | 1;
        TS_REG_BG2CNT = (TS_REG_BG2CNT & ~3);
        self->unkC[0x1D94] = 1;  /* window.mainScreen */
    } else {
        SubScreen_InitDisplay();
        TS_REG_DB_BG0CNT = (TS_REG_DB_BG0CNT & 0x43) | 8;
        TS_REG_DB_BG1CNT = (TS_REG_DB_BG1CNT & 0x43) | 0x204;
        TS_REG_DB_BG2CNT = (TS_REG_DB_BG2CNT & 0x43) | 0x410;
        TS_REG_DB_BG1CNT = (TS_REG_DB_BG1CNT & ~3) | 1;
        TS_REG_DB_BG2CNT = (TS_REG_DB_BG2CNT & ~3);
    }
    Pal_LoadObj(s_TalkObjPalette, 0xe0, s_TalkCells - s_TalkObjPalette, self->mainScreen);
    {
        SbHeapU16Buf buf(0x20, 0x18);
        int n = buf.Arr()->Size();
        u16 *p = buf.Arr()->Begin();
        for (; n != 0; n--) {
            *p++ = 0;
        }
        if (self->mainScreen) {
            ScreenBuf_Load(&buf, (TsLoadFn)GX_LoadBG1Scr, 0);
            GX_LoadBG1Scr(s_NamePlateBg1Screen, 0x580, s_TextBoxScreen - s_NamePlateBg1Screen);
        } else {
            ScreenBuf_Load(&buf, (TsLoadFn)GXS_LoadBG1Scr, 0);
            GXS_LoadBG1Scr(s_NamePlateBg1Screen, 0x580, s_TextBoxScreen - s_NamePlateBg1Screen);
        }
    }
    {
        SbHeapU16Buf screen(0x20, 0x18);
        int n = screen.Arr()->Size();
        u16 *p = screen.Arr()->Begin();
        for (; n != 0; n--) {
            *p++ = 0;
        }
        SbU16Buf32 plateL;
        SbU16Buf32 plateR;
        int y;
        int c;
        int x;
        for (x = 0, c = 0; x < 0x10; x++, c += 2) {
            for (y = 0; y < 2; y++) {
                plateL.Buf()->At(x, y) = (y + c + 1) & 0x3ff;
                plateR.Buf()->At(x, y) = (y + c + 0x21) & 0x3ff;
            }
        }
        ScreenBuf_Blit((SizeBase *)&screen, (SizeBase *)&plateL, 1, 0x16);
        ScreenBuf_Blit((SizeBase *)&screen, (SizeBase *)&plateR, 0x11, 0x16);
        if (self->mainScreen) {
            ScreenBuf_Load(&screen, (TsLoadFn)GX_LoadBG2Scr, 0);
            BgChar_LoadSolid((TsLoadFn)GX_LoadBG2Char, 0, 1, 0);
        } else {
            ScreenBuf_Load(&screen, (TsLoadFn)GXS_LoadBG2Scr, 0);
            BgChar_LoadSolid((TsLoadFn)GXS_LoadBG2Char, 0, 1, 0);
        }
    }
    tsview::CellSprite_SetAnimation(&self->buttons[1], s_SpeakerMarkerCells, 0, 0);
    tsview::CellSprite_SetAnimation(&self->buttons[0], s_SpeakerMarkerCells, 1, 0);
    UiPos_SetShown(self->buttons[1].sprite, true);
    UiPos_SetShown(self->buttons[0].sprite, true);
    tsview::CellSprite_SetAnimation(&self->buttons[4], s_HeartCells, 0, 0);
    tsview::CellSprite_SetAnimation(&self->buttons[5], s_HeartCells, 0, 0);
    TalkState_SetBackground(self, TsBackground(TsSub(arg->sub)));
    TalkState_SetPortraits(self, TsCharL(TsSub(arg->sub)), TsExprL(TsSub(arg->sub)), TsCharR(TsSub(arg->sub)), TsExprR(TsSub(arg->sub)));
    TalkState_SetNames(self, TsNameL(TsSub(arg->sub)), TsNameR(TsSub(arg->sub)));
    TalkState_UpdateHearts(self);
    Fade_Start(1, 1, self->mainScreen);
    return self;
}

/* TalkState D1 */
// 0x0200d0b8
TalkState *TalkState_Dtor(TalkState *self) {
    TalkState_Destroy(self);
    return self;
}

/* TalkState D0 */
// 0x0200d168
TalkState *TalkState_DeletingDtor(TalkState *self) {
    TalkState_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* TalkState destructor (second copy) */
// 0x0200d220
TalkState *TalkState_BaseDtor(TalkState *self) {
    TalkState_Destroy(self);
    return self;
}

// 0x0200d2d0
int TalkState_Update(TalkState *self) {
    return BottomWindow_Update(self->unkC);
}

// 0x0200d2e0
void TalkState_DrawSub(TalkState *self, int arg) {
    if (self->mainScreen) {
        return;
    }
    TalkState_Draw(self, arg);
}

// 0x0200d2fc
void TalkState_DrawMain(TalkState *self, int arg) {
    if (!self->mainScreen) {
        return;
    }
    TalkState_Draw(self, arg);
}

/* Per-frame update of the window: name plates / portraits of the speaking sides. */
// 0x0200d318
void TalkState_Draw(TalkState *self, int arg) {
    BottomWindow_Draw(self->unkC);
    UiPos_SetShown(self->buttons[0].sprite, ((u32)(BottomWindow_GetMode(self->unkC) - 2) <= 2) & self->activeL);
    UiPos_SetShown(self->buttons[1].sprite, ((u32)(BottomWindow_GetMode(self->unkC) - 2) <= 2) & self->activeR);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, self->buttons[0].sprite, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, self->buttons[1].sprite, 0);
    ((ButtonSpriteRawV *)&self->buttons[4])->vfunc08();
    ((ButtonSpriteRawV *)&self->buttons[5])->vfunc08();
    SpriteMgr_Add(g_SpriteMgr, 0, 0, self->buttons[2].sprite, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, self->buttons[3].sprite, 0);
}

// 0x0200d440
void TalkState_Load(TalkState *self) {
    BottomWindow_LoadScreen(self->unkC);
}

// 0x0200d450
void TalkState_PostVBlank(TalkState *self) {
    BottomWindow_ModeVfunc14(self->unkC);
}

/*
 * TalkState::OnMessage (script natives 0x40, 0x3F, 0x41, 0x42, 0x43): 3 = set_background(picture),
 * 4 = set_names(l, r), 5 = set_active_side(l, r),
 * 6 = set_faces(exprL, exprR), 7 = set_portraits(l, r); others go to the field-state base.
 */
// 0x0200d460
int TalkState_OnMessage(TalkState *self, StateMsg2 *msg) {
    switch (msg->type) {
    case 3:
        TalkState_SetBackground(self, msg->arg.a);
        return 0;
    case 4: {
        IntPair p = msg->arg;
        TalkState_SetNames(self, p.a, p.b);
        TalkState_UpdateHearts(self);
        return 0;
    }
    case 5: {
        IntPair p = msg->arg;
        self->activeL = p.a != 0;
        self->activeR = p.b != 0;
        return 0;
    }
    case 6: {
        IntPair p = msg->arg;
        TalkState_SetPortraits(self, self->portraitL, p.a, self->portraitR, p.b);
        TalkState_UpdateHearts(self);
        return 0;
    }
    case 7: {
        IntPair p = msg->arg;
        TalkState_SetPortraits(self, p.a, self->exprL, p.b, self->exprR);
        TalkState_SetNames(self, self->nameL, self->nameR);
        TalkState_UpdateHearts(self);
        return 0;
    }
    }
    return FieldStateBase_OnMessage(self, msg);
}

/* Background picture `mode` of /console/background.bin (script native 0x40): 0x3A/0x3B clear the BG0 screen (stack HeapU16Buf) and load their character data, others TalkWindow_LoadBackground. C attempt: the inlined buffer constructor addresses the object through a register in the original. */
// 0x0200d5bc
void TalkState_SetBackground(TalkState *self, int mode) {
    if (mode == self->background) {
        return;
    }
    switch (mode) {
    case 0x3a:
    case 0x3b: {
        SbHeapU16Buf buf(0x20, 0x18);
        BgChar_LoadSolid(self->mainScreen ? (void (*)(void))GX_LoadBG0Char : (void (*)(void))GXS_LoadBG0Char, 0, 1,
                         mode == 0x3a ? 1 : 9);
        int n = buf.Arr()->Size();
        u16 *p = buf.Arr()->Begin();
        for (; n != 0; n--) {
            *p++ = s_TalkStatics.clearTile;
        }
        ScreenBuf_Load(&buf, self->mainScreen ? (void (*)(void))GX_LoadBG0Scr : (void (*)(void))GXS_LoadBG0Scr, 0);
        break;
    }
    default:
        TalkWindow_LoadBackground(mode, 4, self->mainScreen);
        break;
    }
    self->background = mode;
}

}  // extern "C"

/*
 * 0x0200D73C..0x0200ED68: formerly src/unk/unk_0200d73c.cpp (uses this TU's s_TalkStatics) and
 * the front of src/unk/unk_0200dbb4.cpp [T2]: the original TU goes on up to the this-adjusting
 * thunks at 0x0200ED28..0x0200ED68 of its vtables (the next TU starts with the state 0x71
 * constructor 0x0200ED68).
 */

/* Heart level 0..6 for an affection value (one heart per 10000 points). */
static inline int HeartLevel(int affection) {
    int level;
    if (affection >= 10000) {
        if (affection >= 20000) {
            if (affection >= 30000) {
                if (affection >= 40000) {
                    if (affection >= 50000) {
                        if (affection >= 60000) {
                            level = 6;
                        } else {
                            level = 5;
                        }
                    } else {
                        level = 4;
                    }
                } else {
                    level = 3;
                }
            } else {
                level = 2;
            }
        } else {
            level = 1;
        }
    } else {
        level = 0;
    }
    return level;
}

extern "C" char vtbl_RectObj[];

/* RectObj temporary with its inline constructor. */
struct RectTmp {
    void *vtable;
    int x;
    int y;
    u32 w;
    u32 h;
    RectTmp(int x_, int y_, u32 w_, u32 h_) : vtable(vtbl_RectObj), x(x_), y(y_), w(w_), h(h_) {}
};

/* View of s_TalkStatics for the origin {x, y} at 0x1F4: declared 2 * offset + 4 bytes long so
   that the copy is scheduled like the ROM (globals_data.md, "declared size"). */
struct TalkStaticsView1F4 {
    u8 pre[0x1F4];
    int x;
    int y;
    u8 post[0x1F4 - 4];
};
namespace view1f4 { extern "C" TalkStaticsView1F4 s_TalkStatics; }

extern "C" {


extern char vtbl_HeapArrayU8[];
extern char s_NameFmtL[];
extern char s_NameFmtR[];
extern char g_TextStyle[];
void DC_FlushRange(const void *p, u32 size);


extern const u16 s_DvdCategoryTitles[];
extern char data_021487a2[];
extern char s_DvdCategoryTvIds[];
extern char s_WindowFrameTemplates[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char vtbl_StateMsg[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_BufRectDst[];
extern char vtbl_RectObj[];
extern char vtbl_HeapArrayU16[];
extern char vtbl_BufRectSrc[];
extern char vtbl_ArrayU16x32[];
extern char s_BufRect_Blit_0[];
extern char vtbl_DvdList[];
extern char vtbl_ArrayU8xF00[];
extern char s_Txt_DvdList_ShowCategories_FR[];
extern char s_Txt_DvdList_ShowCategories_DE[];
extern char s_Txt_DvdList_ShowCategories_IT[];
extern char s_Txt_DvdList_ShowCategories_ES[];
extern char s_Txt_DvdList_ShowCategories_EN[];
extern char _ZTV13UiTouchButton[];
extern u32 g_VramFreeOffset;
extern TextStyle g_TextStyle2;
extern GameData *g_GameData;
extern volatile u8 g_TouchFlags;
extern volatile u16 g_KeysPressed;
extern volatile u16 g_TouchY;
extern volatile u16 g_KeysRepeated;
extern volatile u16 g_TouchX;
extern char g_SubOamBuffer[];
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void *ArrayU16x768_Construct(void *self);
void BufRect_DtorBody(void *self);
BufRect *BufRect_Copy(BufRect *self, const RectObj *src);
int Talk_GetFaceIndex(int entity);
void *_ZN2vt8U16Buf32D0Ev(void *self);
HeapU16Buf *_ZN2vt10HeapU16BufD0Ev(HeapU16Buf *self);
void BufRect_Blit(BufRect *dst, BufRect *src);
void DvdList_ResetSubBg0(void);
void TouchArea_IsPressedRepeat(void);
void *UiButtonSprite_Construct(void *self);
int State_GetReturnState(int);
void CellSprite_LoadCells(void *self, void *cells, int);
void Oam_SetDefaultAffine(void *);
void TextRenderer_Construct(void *self, int a1);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
void TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *text);
void TextRenderer_PrintAt(void *self, u16 chr, void *win, int x, int y, const char *text);
void ScreenBuf_SetPalette(void *win, int x, int y, int w, int h, int pal);
void TextWindow_Construct(void *self, int a1);
void TextWindow_Setup(void *win, int x, int y, int w, int h, int rows);
void TextWindow_InitFrame(void *win, int);
void TextWindow_FillFrame(void *win, u16 *screen, int);
void TextWindow_SetScrollSpeed(void *win, int, int);
void TextWindow_ScrollTo(void *win, int y);
void TextWindow_Update(void);
void TextWindow_Draw(void *self, int);
void TextWindow_LoadVram(void *self);
void TextWindow_SetFramePalette(void *win, int x, int y, int w, int h, int pal);
BOOL Child_Exists(void);
int Child_GetVariant(void);
int Child_GetStage(void);
BOOL Npc_ShowsAffectionHearts(int entity);
BOOL GameFlag_Test(int flag);
int Fade_IsActive(int);
BOOL FileObj_Seek(FileObj *file, u32 offset, int whence);
void *_Znwm(u32 size);
void Pal_LoadBg(const void *src, u32 offset, u32 size, int mainScreen);
void Sound_PlaySeq(void);
void MapTv_Load(void);
void MapTv_Release(void);
void FieldScene_GetMap(void);
void SpriteAnim_Play(void *self, int, int);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void _u32_div_f(void);


// 0x0200d73c
}  // extern "C"

/* Local U16Buf<32> (16 x 2 name tiles) and HeapArray<u8> glyph buffer with inline ctors/dtors. */
struct SnVtBase {
    void *vtable;
    ~SnVtBase() {}
};
struct SnSizeBase : SnVtBase {
    int width;
    int height;
    SnSizeBase(int w, int h) { SizeBase_Construct(this, w, h); }
};
struct SnU16Buffer : SnSizeBase {
    SnU16Buffer(int w, int h) : SnSizeBase(w, h) { vtable = vtbl_LocalU16Buffer; }
};
struct SnU16Buf32 : SnU16Buffer {
    u8 arr[0x44];
    SnU16Buf32() : SnU16Buffer(0x10, 2) {
        ArrayU16x32_Construct((Array<u16, 32> *)arr);
        vtable = _ZTVN2vt8U16Buf32E + 0x8;
        *(void **)arr = _ZTVN2vt8U16Buf32E + 0x2c;
    }
    ~SnU16Buf32() {
        IArrayU16_DtorBody(arr);
        SizeBase_Dtor(this);
    }
};
struct SnHeapBuf : SnVtBase {
    u32 count;
    u8 *data;
    SnHeapBuf(u32 n) {
        vtable = vtbl_HeapArrayU8;
        count = n;
        data = 0;
        data = new u8[n];
    }
    ~SnHeapBuf() {
        vtable = vtbl_HeapArrayU8;
        if (Arr()->Offset() == 0) {
            delete[] data;
            count = 0;
        }
    }
    IArray<u8> *Arr() { return (IArray<u8> *)this; }
};

namespace snview {
extern "C" void GX_LoadBG2Char(const void *src, u32 offset, u32 size);
extern "C" void GXS_LoadBG2Char(const void *src, u32 offset, u32 size);
extern "C" void *memset(void *p, int c, u32 n);
extern "C" u32 strlen(const char *s);
}

static inline void SnPrintName(SnU16Buf32 *buf, SnHeapBuf *glyphs, u32 chr, int name, const char *fmt) {
    TextPrinter q;
    TextPrinter p;
    if (snview::strlen(Entity_GetName(name)) < 0xb) {
        TextPrinter_Construct(&p, buf, chr, glyphs->data, g_TextStyle);
        TextPrinter_Printf(&p, 0, 0, fmt, Entity_GetName(name));
    } else {
        TextPrinter_Construct(&q, buf, chr, glyphs->data, g_TextStyle);
        TextPrinter_Printf(&q, 0, 0, Entity_GetName(name));
    }
}

extern "C" {
// 0x0200d73c
void TalkState_SetNames(TalkState *self, int nameL, int nameR) {
    SnU16Buf32 buf;
    if (self->nameL != nameL || self->portraitL == -1) {
        SnHeapBuf glyphs(0x400);
        u32 size = glyphs.Arr()->Size();
        snview::memset(glyphs.Arr()->Begin(), ((u8 *)&s_TalkStatics)[0x1e], size);
        if (self->portraitL != -1 || (self->portraitL == -1 && nameL != -1)) {
            SnPrintName(&buf, &glyphs, 1, nameL, s_NameFmtL);
        }
        self->nameL = nameL;
        {
            u32 n = glyphs.Arr()->Size();
            DC_FlushRange(&glyphs.Arr()->At(0), n);
        }
        if (self->mainScreen) {
            u32 n = glyphs.Arr()->Size();
            snview::GX_LoadBG2Char(&glyphs.Arr()->At(0), 0x20, n);
        } else {
            u32 n = glyphs.Arr()->Size();
            snview::GXS_LoadBG2Char(&glyphs.Arr()->At(0), 0x20, n);
        }
    }
    if (self->nameR != nameR || self->portraitR == -1) {
        SnHeapBuf glyphs(0x400);
        u32 size = glyphs.Arr()->Size();
        snview::memset(glyphs.Arr()->Begin(), ((u8 *)&s_TalkStatics)[0x1f], size);
        if (self->portraitR != -1 || (self->portraitR == -1 && nameR != -1)) {
            SnPrintName(&buf, &glyphs, 0x21, nameR, s_NameFmtR);
        }
        self->nameR = nameR;
        {
            u32 n = glyphs.Arr()->Size();
            DC_FlushRange(&glyphs.Arr()->At(0), n);
        }
        if (self->mainScreen) {
            u32 n = glyphs.Arr()->Size();
            snview::GX_LoadBG2Char(&glyphs.Arr()->At(0), 0x420, n);
        } else {
            u32 n = glyphs.Arr()->Size();
            snview::GXS_LoadBG2Char(&glyphs.Arr()->At(0), 0x420, n);
        }
    }
}

/* D1 of the class with vtable vtbl_TextPrinter (empty) */
// 0x0200dbb4
void *TextPrinter_Dtor(void *self) {
    return self;
}

/*
 * Portrait (console/face.bin record 0..89) of a character id, -1 if none: the player (0),
 * villagers 2..0x33 (Kate 0xB / Hugh 0xC young or grown by Child_Exists), the child 1 (5 looks x
 * 3 growth stages, records 0x32..0x40), Harvest Sprites (the seven leaders 0x53/0x5F/../0x9B and
 * one shared record per team), and the other characters 0xA7..0xAE.
 */
// 0x0200dbb8
int Talk_GetFaceIndex(int entity) {
    switch (entity) {
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    case 7:
        return 6;
    case 8:
        return 7;
    case 9:
        return 8;
    case 10:
        return 9;
    case 13:
        return 14;
    case 14:
        return 15;
    case 15:
        return 16;
    case 16:
        return 17;
    case 17:
        return 18;
    case 18:
        return 19;
    case 19:
        return 20;
    case 20:
        return 21;
    case 21:
        return 22;
    case 22:
        return 23;
    case 23:
        return 24;
    case 24:
        return 25;
    case 25:
        return 26;
    case 26:
        return 27;
    case 27:
        return 28;
    case 28:
        return 29;
    case 29:
        return 30;
    case 30:
        return 31;
    case 31:
        return 32;
    case 32:
        return 33;
    case 33:
        return 34;
    case 34:
        return 35;
    case 35:
        return 36;
    case 36:
        return 37;
    case 37:
        return 38;
    case 38:
        return 39;
    case 39:
        return 40;
    case 40:
        return 41;
    case 41:
        return 42;
    case 42:
        return 43;
    case 43:
        return 44;
    case 44:
        return 45;
    case 45:
        return 46;
    case 46:
        return 47;
    case 47:
        return 48;
    case 48:
        return 49;
    case 49:
        return 0x41;
    case 50:
        return 0x42;
    case 51:
        return 0x43;
    case 0:
        return 0;
    case 1: {
        int stage = Child_GetStage();
        switch (Child_GetVariant()) {
        case 0:
            if (stage != 2) {
                return stage != 1 ? 0x32 : 0x33;
            }
            return 0x34;
        case 1:
            if (stage != 2) {
                return stage != 1 ? 0x35 : 0x36;
            }
            return 0x37;
        case 2:
            if (stage != 2) {
                return stage != 1 ? 0x38 : 0x39;
            }
            return 0x3a;
        case 3:
            if (stage != 2) {
                return stage != 1 ? 0x3b : 0x3c;
            }
            return 0x3d;
        case 4:
            if (stage != 2) {
                return stage != 1 ? 0x3e : 0x3f;
            }
            return 0x40;
        }
        return 0x32;
    }
    case 11:
        return Child_Exists() ? 11 : 10;
    case 12:
        return Child_Exists() ? 13 : 12;
    case 0x53:
        return 0x44;
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x5a:
    case 0x5b:
    case 0x5c:
    case 0x5d:
    case 0x5e:
        return 0x4b;
    case 0x5f:
        return 0x45;
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6a:
        return 0x4c;
    case 0x6b:
        return 0x46;
    case 0x6c:
    case 0x6d:
    case 0x6e:
    case 0x6f:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
        return 0x4d;
    case 0x77:
        return 0x47;
    case 0x78:
    case 0x79:
    case 0x7a:
    case 0x7b:
    case 0x7c:
    case 0x7d:
    case 0x7e:
    case 0x7f:
    case 0x80:
    case 0x81:
    case 0x82:
        return 0x4e;
    case 0x83:
        return 0x48;
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x89:
    case 0x8a:
    case 0x8b:
    case 0x8c:
    case 0x8d:
    case 0x8e:
        return 0x4f;
    case 0x8f:
        return 0x49;
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x94:
    case 0x95:
    case 0x96:
    case 0x97:
    case 0x98:
    case 0x99:
    case 0x9a:
        return 0x50;
    case 0x9b:
        return 0x4a;
    case 0x9c:
    case 0x9d:
    case 0x9e:
    case 0x9f:
    case 0xa0:
    case 0xa1:
    case 0xa2:
    case 0xa3:
    case 0xa4:
    case 0xa5:
    case 0xa6:
        return 0x51;
    case 0xa7:
        return 0x52;
    case 0xa8:
        return 0x53;
    case 0xa9:
        return 0x56;
    case 0xaa:
        return 0x54;
    case 0xab:
        return 0x55;
    case 0xac:
        return 0x58;
    case 0xad:
        return 0x57;
    case 0xae:
        return 0x59;
    }
    return -1;
}

/*
 * Shows the portraits (character, expression) on the left and right, loading a changed one into
 * the other half of its double-buffered tile slots (left 0x28/0x78, palette 5; right 0xC8/0x118,
 * palette 8). Unknown characters hide the portrait; expression -1 becomes 0.
 */
// 0x0200e1c0
void TalkState_SetPortraits(TalkState *self, int charL, int exprL, int charR, int exprR) {
    if (self->portraitL != charL || self->exprL != exprL) {
        int face = Talk_GetFaceIndex(charL);
        if (face != -1) {
            if (exprL == -1) {
                exprL = 0;
            }
            ConsObj_LoadFace(&self->faceL, face, exprL, self->faceL.tileSlot != 0x28 ? 0x28 : 0x78, 5, self->mainScreen);
            CellSprite_LoadCells(&self->buttons[2], &self->faceL, 1);
            UiPos_SetShown(self->buttons[2].sprite, true);
        } else {
            UiPos_SetShown(self->buttons[2].sprite, false);
        }
        self->portraitL = charL;
        self->exprL = exprL;
    }
    if (self->portraitR != charR || self->exprR != exprR) {
        int face = Talk_GetFaceIndex(charR);
        if (face != -1) {
            if (exprR == -1) {
                exprR = 0;
            }
            ConsObj_LoadFace(&self->faceR, face, exprR, self->faceR.tileSlot != 0xc8 ? 0xc8 : 0x118, 8, self->mainScreen);
            CellSprite_LoadCells(&self->buttons[3], &self->faceR, 0);
            UiPos_SetShown(self->buttons[3].sprite, true);
        } else {
            UiPos_SetShown(self->buttons[3].sprite, false);
        }
        self->portraitR = charR;
        self->exprR = exprR;
    }
}

/* Heart (affection level) icons next to the name plates of marriage candidates. */
// 0x0200e358
void TalkState_UpdateHearts(TalkState *self) {
    UiPos_SetShown(self->buttons[4].sprite, false);
    if (self->portraitL != -1 && self->nameL != -1 && self->portraitL == self->nameL &&
        Npc_ShowsAffectionHearts(self->portraitL)) {
        NpcRef ref(self->portraitL);
        SpriteAnim_Play(self->buttons[4].sprite + 0x10, HeartLevel(ref.GetAffection()), 0);
        UiPos_SetShown(self->buttons[4].sprite, true);
    }
    UiPos_SetShown(self->buttons[5].sprite, false);
    if (self->portraitR != -1 && self->nameR != -1 && self->portraitR == self->nameR &&
        Npc_ShowsAffectionHearts(self->portraitR)) {
        NpcRef ref(self->portraitR);
        SpriteAnim_Play(self->buttons[5].sprite + 0x10, HeartLevel(ref.GetAffection()), 0);
        UiPos_SetShown(self->buttons[5].sprite, true);
    }
}

/* Loads talk-window background r0 (0x6620 bytes: screen, palette r1, characters) to BG0 of the main (r2 != 0) or sub screen. C attempt 95.1%: the File vptr load is scheduled differently. */
// 0x0200e544
void TalkWindow_LoadBackground(int index, int palette, int mainScreen) {
    const char *path = s_TalkStatics.path;
    FileObj file;
    file.Open(path);
    u8 *buf = (u8 *)_Znwm(0x6620);
    FileObj_Seek(&file, index * 0x6620, 0);
    file.Read(0x6620, buf);
    DC_FlushRange(buf, 0x6620);
    Pal_LoadBg(buf + 0x600, palette << 5, 0x20, mainScreen);
    if (mainScreen) {
        GX_LoadBG0Scr(buf, 0, 0x600);
        GX_LoadBG0Char(buf + 0x620, 0, 0x6000);
    } else {
        GXS_LoadBG0Scr(buf, 0, 0x600);
        GXS_LoadBG0Char(buf + 0x620, 0, 0x6000);
    }
    _ZdlPv(buf);
}

/* U16Buffer<Array<u16, 32>> D0 */
// 0x0200e638
void *_ZN2vt8U16Buf32D0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

/* U16Buffer<HeapArray<u16>> D0 */
// 0x0200e64c
HeapU16Buf *_ZN2vt10HeapU16BufD0Ev(HeapU16Buf *self) {
    *(void **)&self->arr = vtbl_HeapArrayU16;
    if (!self->arr.Offset()) {
        _ZdaPv(self->arr.data);
        self->arr.count = 0;
    }
    _ZdlPv(self);
    return self;
}

/* Copies src (clipped) into the u16 buffer dst at (x, y) through two BufRects and BufRect_Blit.. */
// 0x0200e698
void ScreenBuf_Blit(SizeBase *self, SizeBase *src, int x, int y) {
    BufRect to;
    BufRect from;
    u32 w = Min<u32>(src->width, self->width - x);
    u32 h = Min<u32>(src->height, self->height - y);
    BufRect_Copy(&to, (const RectObj *)&RectTmp(x, y, w, h));
    to.vtable = vtbl_BufRectDst;
    to.buf = self;
    BufRect_Copy(&from, (const RectObj *)&RectTmp(view1f4::s_TalkStatics.x, view1f4::s_TalkStatics.y, w, h));
    from.vtable = vtbl_BufRectSrc;
    from.buf = src;
    BufRect_Blit(&to, &from);
    BufRect_DtorBody(&from);
    BufRect_DtorBody(&to);
}

/* Min<u32> */
// 0x0200e798
}  // extern "C"

template <> const u32 &Min<u32>(const u32 &a, const u32 &b) {
    return (a < b) ? a : b;
}

extern "C" {

/* D1 of the class with vtable vtbl_BufRectSrc */
// 0x0200e7ac
void *BufRectSrc_Dtor(void *self) {
    BufRect_DtorBody(self);
    return self;
}

/* Array<u16, 32>::Offset */
// 0x0200e7c0
int _ZNK5ArrayItLi32EE6OffsetEv(const Array<u16, 32> *self) {
    return 0;
}

/* Array<u16, 32>::At const */
// 0x0200e7c8
const u16 *_ZNK5ArrayItLi32EE2AtEi(const Array<u16, 32> *self, int i) {
    return &self->m[i];
}

/* Array<u16, 32>::At */
// 0x0200e7d4
u16 *_ZN5ArrayItLi32EE2AtEi(Array<u16, 32> *self, int i) {
    return &self->m[i];
}

/* Array<u16, 32>::Size */
// 0x0200e7e0
int _ZNK5ArrayItLi32EE4SizeEv(const Array<u16, 32> *self) {
    return 32;
}

/* Array<u16, 32>::End const */
// 0x0200e7e8
const u16 *_ZNK5ArrayItLi32EE3EndEv(const Array<u16, 32> *self) {
    return self->m + 32;
}

/* Array<u16, 32>::End */
// 0x0200e7f0
u16 *_ZN5ArrayItLi32EE3EndEv(Array<u16, 32> *self) {
    return self->m + 32;
}

/* Array<u16, 32>::Begin const */
// 0x0200e7f8
const u16 *_ZNK5ArrayItLi32EE5BeginEv(const Array<u16, 32> *self) {
    return self->m;
}

/* Array<u16, 32>::Begin */
// 0x0200e800
u16 *_ZN5ArrayItLi32EE5BeginEv(Array<u16, 32> *self) {
    return self->m;
}

/* Array<u16, 32> constructor (vtable vtbl_ArrayU16x32) */
// 0x0200e808
Array<u16, 32> *ArrayU16x32_Construct(Array<u16, 32> *self) {
    *(void **)self = vtbl_ArrayU16x32;
    return self;
}

/* HeapArray<u16> constructor (empty) */
// 0x0200e818
HeapArray<u16> *HeapArrayU16_Construct(HeapArray<u16> *self) {
    *(void **)self = vtbl_HeapArrayU16;
    self->count = 0;
    self->data = NULL;
    return self;
}

/* U16Buffer<HeapArray<u16>>: size in bytes */
// 0x0200e834
int _ZNK2vt8U16Buf328ByteSizeEv(const U16Buf<32> *self) {
    return self->arr.Size() * 2;
}

// 0x0200e84c
const u16 *_ZNK2vt8U16Buf324DataEv(const U16Buf<32> *self) {
    return &self->arr.At(0);
}

// 0x0200e864
u16 *_ZN2vt8U16Buf324DataEv(U16Buf<32> *self) {
    return &self->arr.At(0);
}

// 0x0200e87c
const u16 *_ZNK2vt8U16Buf323PtrEi(const U16Buf<32> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x0200e890
u16 *vt::U16Buf32::Ptr(int i) {
    ::U16Buf<32> *self = (::U16Buf<32> *)this;
    return &self->arr.At(i);
}

extern "C" {

// 0x0200e8a4
const u16 *_ZNK2vt10HeapU16Buf3PtrEi(const HeapU16Buf *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x0200e8b8
u16 *vt::HeapU16Buf::Ptr(int i) {
    ::HeapU16Buf *self = (::HeapU16Buf *)this;
    return &self->arr.At(i);
}

extern "C" {

// 0x0200e8cc
const u16 *_ZNK2vt10HeapU16Buf4DataEv(const HeapU16Buf *self) {
    return &self->arr.At(0);
}

// 0x0200e8e4
u16 *_ZN2vt10HeapU16Buf4DataEv(HeapU16Buf *self) {
    return &self->arr.At(0);
}

// 0x0200e8fc
int _ZNK2vt10HeapU16Buf8ByteSizeEv(const HeapU16Buf *self) {
    return self->arr.Size() * 2;
}

/* D0 of the class with vtable vtbl_BufRectSrc */
// 0x0200e914
void *BufRectSrc_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 32> D1 (empty) */
// 0x0200e928
void *ArrayU16x32_Dtor(void *self) {
    return self;
}

/* Array<u16, 32> D0 */
// 0x0200e92c
void *ArrayU16x32_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x0200e940
}  // extern "C"

/* The u16 buffer as the BufRect iterators see it (ScreenBuf slots 2 / 3). */
class BbBuf {
public:
    virtual ~BbBuf();
    virtual u16 &At(int i);
    virtual const u16 &At(int i) const;
    int width;   /* 0x4 */
    int height;  /* 0x8 */
    u16 &At(int x, int y) { return At(x + y * width); }
    const u16 &At(int x, int y) const { return At(x + y * width); }
};

namespace bbref { extern "C" BOOL InRange_U32(const u32 &v, const u32 &min, const u32 &max); }
/* Rectangle iterator value (vptr, x, y, w, h, index: 0x18 bytes) returned by the post-increment. */
struct BbPos {
    void *vtable;
    int x;
    int y;
    u32 w;
    u32 h;
    u32 index;
};
extern "C" void BufRect_InitCursor(BbPos *self, BufRect *src, const int *step);

struct BbPoint {
    int x;
    int y;
};
/* View of s_TalkStatics for the buffer origin {x, y} at 0x2E0, declared 2 * 0x2E0 + 4 bytes long
   (globals_data.md "declared size": x loaded early, y after the rectangle's first stores). */
struct TalkStaticsView2E0 {
    u8 pre[0x2E0];
    BbPoint origin;
    u8 tail[0x2DC];
};
namespace view2e0 { extern "C" TalkStaticsView2E0 s_TalkStatics; }

/* Bounds of a buffer at the origin (RectObj, vtable vtbl_RectObj), built as a temporary. */
struct BbRect {
    void *vtable;
    int x;
    int y;
    u32 w;
    u32 h;
    BbRect(const BbPoint &p, const BbBuf &s) : vtable(vtbl_RectObj), x(p.x), y(p.y), w(s.width), h(s.height) {}
    BOOL Contains(const u32 &px, const u32 &py) const {
        BOOL in = FALSE;
        u32 maxY;
        u32 maxX = x + w - 1;
        if (bbref::InRange_U32(px, (const u32 &)x, maxX)) {
            maxY = y + h - 1;
            if (bbref::InRange_U32(py, (const u32 &)y, maxY)) {
                in = TRUE;
            }
        }
        return in;
    }
};

static inline BOOL BbContains(const RectObj *r, const u32 &px, const u32 &py) {
    BOOL in = FALSE;
    u32 maxY;
    u32 maxX = r->x + r->w - 1;
    if (bbref::InRange_U32(px, (const u32 &)r->x, maxX)) {
        maxY = r->y + r->h - 1;
        if (bbref::InRange_U32(py, (const u32 &)r->y, maxY)) {
            in = TRUE;
        }
    }
    return in;
}

static inline BOOL BbInBufAt(BufRect *it, const u32 &px, const u32 &py) {
    return BbRect(view2e0::s_TalkStatics.origin, *(BbBuf *)it->buf).Contains(px, py);
}

/* End test of a rectangle iterator: the cell at `index` lies outside the rectangle or outside its
   buffer. Stack slots: `y`, `x` declared first (later = higher address inside an inline), maxY
   before maxX; x is kept in a register until y is computed (`cx`). */
static inline BOOL BbAtEnd(BufRect *it) {
    u32 y;
    u32 x;
    u32 px = it->x + it->index % it->w;
    u32 py = it->y + it->index / it->w;
    BOOL end = !BbContains((const RectObj *)it, px, py);
    if (!end) {
        u32 w = it->w;
        u32 idx = it->index;
        u32 cx = it->x + idx % w;
        y = it->y + idx / w;
        x = cx;
        end = !BbInBufAt(it, x, y);
    }
    return end;
}

static inline const u16 &BbCellC(const BufRect *it) {
    return ((const BbBuf *)it->buf)->At(it->x + it->index % it->w, it->y + it->index / it->w);
}
static inline u16 &BbCell(BufRect *it) {
    u32 idx = it->index;
    u32 w = it->w;
    BbBuf *b = (BbBuf *)it->buf;
    return b->At(it->x + idx % w, it->y + idx / w);
}

extern "C" {
/* Copies src into dst cell by cell until either iterator leaves its rectangle or its buffer. */
// 0x0200e940
void BufRect_Blit(BufRect *dst, BufRect *src) {
    while (!BbAtEnd(src) && !BbAtEnd(dst)) {
        *&BbCell(dst) = BbCellC(src);
        BbPos t1;
        BufRect_InitCursor(&t1, src, (const int *)s_BufRect_Blit_0);
        BbPos t2;
        BufRect_InitCursor(&t2, dst, (const int *)s_BufRect_Blit_0);
    }
}

/* 0x0200ED28..0x0200ED68: the this-adjusting thunks of the shadows (compiler-generated). */

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt8U16Buf32D1Ev(void);
void _ZN2vt8U16Buf32D0Ev(void);
void _ZN2vt8U16Buf323PtrEi(void);
void _ZNK2vt8U16Buf323PtrEi(void);
void _ZN2vt8U16Buf324DataEv(void);
void _ZNK2vt8U16Buf324DataEv(void);
void _ZNK2vt8U16Buf328ByteSizeEv(void);
void _ZThn12_N2vt8U16Buf32D1Ev(void);
void _ZThn12_N2vt8U16Buf32D0Ev(void);
void _ZN5ArrayItLi32EE5BeginEv(void);
void _ZNK5ArrayItLi32EE5BeginEv(void);
void _ZN5ArrayItLi32EE3EndEv(void);
void _ZNK5ArrayItLi32EE3EndEv(void);
void _ZNK5ArrayItLi32EE4SizeEv(void);
void _ZN5ArrayItLi32EE2AtEi(void);
void _ZNK5ArrayItLi32EE2AtEi(void);
void _ZNK5ArrayItLi32EE6OffsetEv(void);
void TalkState_Dtor(void);
void TalkState_DeletingDtor(void);
void TalkState_Update(void);
void TalkState_DrawSub(void);
void TalkState_DrawMain(void);
void TalkState_Load(void);
void TalkState_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void TalkState_OnMessage(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultDrawMain(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void State_DefaultOnMessage(void);
void BottomWindow_Dtor(void);
void BottomWindow_DeletingDtor(void);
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
void WindowModeMsg_Dtor(void);
void WindowModeMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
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
void BufRectSrc_Dtor(void);
void BufRectSrc_DeletingDtor(void);
void BufRect_Index(void);
void BufRectDst_Dtor(void);
void BufRectDst_DeletingDtor(void);
void ArrayU16x32_Dtor(void);
void ArrayU16x32_DeletingDtor(void);
void HeapArrayU16_Dtor(void);
void HeapArrayU16_DeletingDtor(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
void RectObj_Dtor(void);
void RectObj_DeletingDtor(void);
void BufRect_Dtor(void);
void BufRect_DeletingDtor(void);
extern char s_Path_BufRect_Blit_0[];
#pragma explicit_zero_data on
void *s_TalkStatics[] = {
    (void *)0xffff0000, (void *)0x1, (void *)0x4,
    NULL, (void *)0x2, (void *)0x33,
    (void *)s_Path_BufRect_Blit_0, NULL,
};
/* (_ZTVN2vt8U16Buf32E: compiler-emitted, last object of the shared .data) */
#pragma section bg_data2 begin
u32 data_02175b84[] = {
    0x00000000, 0x00000000,
};
void *vtbl_TalkState[] = {
    (void *)TalkState_Dtor, (void *)TalkState_DeletingDtor, (void *)TalkState_Update,
    (void *)TalkState_DrawSub, (void *)TalkState_DrawMain, (void *)TalkState_Load,
    (void *)TalkState_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, NULL, (void *)State_DeletingDtor,
    (void *)State_DefaultUpdate, (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain,
    (void *)State_DefaultVBlank, (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay,
    (void *)State_DefaultVfunc20, (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage,
    NULL, NULL, (void *)BottomWindow_Dtor,
    (void *)BottomWindow_DeletingDtor, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)WindowModeMsg_Dtor, (void *)WindowModeMsg_DeletingDtor, NULL,
    NULL, (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
#pragma section bg_data2 end
/* (_ZTVN2vt10HeapU16BufE: compiler-emitted, last object of bg_data2) */
#pragma section bg_data3 begin
void *data_02175cd0[] = {
    NULL, NULL, (void *)ScreenBuf_Dtor,
    (void *)ScreenBuf_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)_ZN11ClosingFileD1Ev,
    (void *)_ZN11ClosingFileD0Ev, NULL, NULL,
    NULL, NULL,
};
void *vtbl_BufRectSrc[] = {
    (void *)BufRectSrc_Dtor, (void *)BufRectSrc_DeletingDtor, (void *)BufRect_Index,
    NULL, NULL, (void *)BufRectDst_Dtor,
    (void *)BufRectDst_DeletingDtor, (void *)BufRect_Index, NULL,
    NULL,
};
void *vtbl_ArrayU16x32[] = {
    (void *)ArrayU16x32_Dtor, (void *)ArrayU16x32_DeletingDtor, (void *)_ZN5ArrayItLi32EE5BeginEv,
    (void *)_ZNK5ArrayItLi32EE5BeginEv, (void *)_ZN5ArrayItLi32EE3EndEv, (void *)_ZNK5ArrayItLi32EE3EndEv,
    (void *)_ZNK5ArrayItLi32EE4SizeEv, (void *)_ZN5ArrayItLi32EE2AtEi, (void *)_ZNK5ArrayItLi32EE2AtEi,
    (void *)_ZNK5ArrayItLi32EE6OffsetEv, NULL, NULL,
    (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv,
    (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE6OffsetEv, NULL, NULL,
    (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor, NULL,
    NULL, NULL, NULL,
    (void *)RectObj_Dtor, (void *)RectObj_DeletingDtor,
};
/* Five words read as the cursor start of BufRect_InitCursor, then BufRect's two destructors and BufRect_Index. */
int s_BufRect_Blit_0[] = {
    0x0000001, 0x0000000, 0x0000000, 0x0000000, 0x0000000, (int)BufRect_Dtor, (int)BufRect_DeletingDtor, (int)BufRect_Index,
};
#pragma section bg_data3 end
char s_Path_BufRect_Blit_0[] = "/console/background.bin";
char s_NameFmtL[] = "  %s";
char s_NameFmtR[] = "    %s";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
