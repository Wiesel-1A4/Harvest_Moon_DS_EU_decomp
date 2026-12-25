// State 0x66: the staff credits. Two scrolling text columns (main screen upwards, sub screen
// downwards) built from the cons_msg strings 0x27E.. of group 0 / block 0xB; then it fades out.

#include "game/MenuTab.h"
#include "game/cons_msg.h"
#include "game/TextPrinter.h"
#include "game/data_table.h"

/*
 * The file owns its data [T3]. U16Buf<N>: game/U16Buf.h; instance here: 2048 entries (32 x 64).
 * Its vtable _ZTVN2vt10U16Buf2048E (0x0217A064, Array part at +0x2C) and the this-adjusting
 * thunks 0x0202ACA8 / 0x0202ACB8 are emitted by the shadow below (key function Ptr(int)). The
 * compiler vtable is the last object of the shared .data section (after data_0217a020 and the
 * State vtable vtbl_Credits), so the vtable copies after it (0x0217A0B8.., incl. the Array<u16,
 * 2048> vtable vtbl_ArrayU16x2048) are in a second section cr_data2 (cpp_classes.md [T2]).
 */
#pragma define_section cr_data2 ".data" ".bss" abs32 RW
typedef Array<u16, 2048> ShadowU16Buf2048Base;
namespace vt {
U16BUF_SHADOW(U16Buf2048, ShadowU16Buf2048Base)
}  // namespace vt

/* Text style (TextStyle in game/TextPrinter.h) of one colour, built for TextPrinter_Construct. */
struct PrintStyle {
    u32 w0;
    u32 w1;  /* colour? (1 main screen, 8 sub screen) */
    u32 w2;
    u32 w3;
    u32 w4;

    PrintStyle(u32 color) {
        w0 = 0;
        w1 = color;
        w2 = 0;
        w3 = 0;
        w4 = 0;
    }
};

/* TextPrinter constructor with a temporary style. */
static inline void TextPrinter_Init(TextPrinter *self, void *screen, u32 chr, u8 *glyphs,
                                    const PrintStyle &style) {
    TextPrinter_Construct(self, screen, chr, glyphs, &style);
}

/*
 * State 0x66 (ctor _ZN12CreditsStateC1EP12StateMachine, vtable vtbl_Credits = {D1 Credits_Dtor, D0 Credits_DeletingDtor,
 * Update Credits_Update, Credits_DrawSub, Credits_DrawMain, Credits_Load, Credits_PostVBlank, State
 * defaults, MenuState_OnMessage}), derived from the menu state base (MenuState_Construct).
 */
struct CreditsData : MenuState {
    u8 done;                  /* 0x23B4: faded out */
    u8 timer;                 /* 0x23B5: frames after the last line */
    u8 pad23B6[2];
    int chrMain;              /* 0x23B8: next free BG3 character (main screen) */
    int chrSub;               /* 0x23BC: (sub screen) */
    ConsMsgObj text;          /* 0x23C0 */
    U16Buf<2048> screenMain;  /* 0x23C8: BG3 screen (main) */
    U16Buf<2048> screenSub;   /* 0x33D8: BG3 screen (sub) */
    HeapArray<u8> glyphMain;  /* 0x43E8: 0x2000 bytes of characters */
    HeapArray<u8> glyphSub;   /* 0x43F4 */
    int lineMain;             /* 0x4400: next string (main screen) */
    int lineSub;              /* 0x4404 */
    int scrollMain;           /* 0x4408: BG3 vertical offset (decreasing) */
    int scrollSub;            /* 0x440C: (increasing) */
};

#define S_ASSERT_OFFSET(field, off) \
    typedef char __check_CreditsData_##field[((unsigned long)&((CreditsData *)0)->field == (off)) ? 1 : -1]
S_ASSERT_OFFSET(text, 0x23C0);
S_ASSERT_OFFSET(screenSub, 0x33D8);
S_ASSERT_OFFSET(glyphMain, 0x43E8);
S_ASSERT_OFFSET(scrollSub, 0x440C);

#define REG_BG3OFS (*(vu32 *)0x0400001c)
#define REG_DB_BG3OFS (*(vu32 *)0x0400101c)
#define REG_POWCNT1 (*(vu16 *)0x04000304)

extern "C" {

extern char s_Txt_CreditsState_CreditsState_0[];
extern char vtbl_HeapArrayU8[];
extern char vtbl_LocalU16Buffer[];
extern char vtbl_ConsMsg[];
extern char vtbl_Credits[];
extern char _ZTVN2vt10U16Buf2048E[];
extern char vtbl_ArrayU16x2048[];
extern const char s_Fmt_CreditsState_CreditsState_0[];  /* "%s" */
extern char g_SubOamBuffer[];
void StateMachine_RestoreFieldDisplay(StateMachine *self);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void ScreenBuf_CopyFrom(void *buf, const void *src);
void SizeBase_Construct(void *self, int width, int height);
int MenuState_Update(MenuState *self, int arg);
void MenuState_Draw(MenuState *self);
void MenuState_Load(MenuState *self);
void MenuState_PostVBlank(MenuState *self, int arg);
void SubScreen_InitDisplay(void);
void MainScreen_InitDisplay(void);
void Oam_SetDefaultAffine(void *oam);
void BgChar_LoadSolid(void (*load)(const void *src, u32 offset, u32 size), int slot, int blocks, int color);
void ScreenBuf_Load(void *buf, void (*load)(const void *src, u32 offset, u32 size), int offset);
void Fade_Start(int a0, int a1, int a2);
void Fade_StartReverse(int a0, int a1);
BOOL Fade_IsActive(int a0);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void Sound_LoadWaveArc(int bgm);
int Sound_PlaySeq(int bgm, int a1);
int Sound_StopSeq(int a0, int bgm);
void Sound_RestoreHeapState(void);
void Sound_StopStream(int a0);
int Sound_GetBgm(void);
void GX_SetGraphicsMode(int dispMode, int bgMode, int bg0_2d3d);
void GXS_SetGraphicsMode(int bgMode);
void G2x_SetBlendBrightness_(vu16 *reg, int plane, int brightness);
void GX_LoadBG3Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG3Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG3Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG3Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void *ArrayU16x2048_Construct(void *self);

}  // extern "C"

/* Inline destructor of a U16Buf member: Array part, then the size base (empty bodies). */
#define U16BUF_DESTROY(member)          \
    do {                                \
        IArrayU16_DtorBody(&(member).arr);   \
        SizeBase_Dtor(&(member));       \
    } while (0)

/* Flushes `count` 32-byte characters of a glyph buffer. */
static inline void FlushChars(const void *p, int count) {
    DC_FlushRange(p, count * 32);
}

extern "C" {

U16Buf<2048> *_ZN2vt10U16Buf2048D1Ev(U16Buf<2048> *self);
U16Buf<2048> *_ZN2vt10U16Buf2048D0Ev(U16Buf<2048> *self);

}  // extern "C"

/* Inline member constructors (the member address is folded into the vptr stores, the other
   fields go through a pointer, as the original's inline constructors did). */
/* Calls seen as returning their object (result-copy pcodes place the 100-pcode block splits,
   scheduling.md [SH2]/[MID2]; the four BG-setup views move the splits before the two PrintStyle
   temporaries [CR]). */
namespace crret {
extern "C" ScreenBuf *ScreenBuf_CopyFrom(void *buf, const void *src);
extern "C" ScreenBuf *BgChar_LoadSolid(void (*load)(const void *src, u32 offset, u32 size), int slot, int blocks, int color);
extern "C" ScreenBuf *SizeBase_Construct(void *self, int width, int height);
extern "C" ConsMsgObj *ConsMsg_Init(ConsMsgObj *msg);
extern "C" ScreenBuf *ArrayU16x2048_Construct(void *self);
}

static inline void CR_InitU16Buf(void *m) {
    U16Buf<2048> *p = (U16Buf<2048> *)m;
    crret::SizeBase_Construct(p, 0x20, 0x40);
    *(void **)m = vtbl_LocalU16Buffer;
    Array<u16, 2048> *a = &p->arr;
    crret::ArrayU16x2048_Construct(a);
    *(void **)m = (_ZTVN2vt10U16Buf2048E + 0x8);
    *(void **)a = (_ZTVN2vt10U16Buf2048E + 0x2c);
}

#define REG_BG0CNT (*(vu16 *)0x04000008)
#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG3CNT (*(vu16 *)0x0400000e)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)
#define REG_DB_BG3CNT (*(vu16 *)0x0400100e)

/*
 * The constructor is a real C++ constructor (members glyphMain/glyphSub built by the compiler):
 * HeapArray<u8> is derived from IArray<u8>, whose virtual destructor makes the member
 * constructor keep its `this` in a register (count/data through r5) while the vptr store goes
 * through the object (`add r1, self, #0x4000; ... str r2, [r1, #0x3e8]`); the base class's own
 * vptr store is dropped but its address computation stays in front of the vtable load, so the
 * 0x2000 count is materialised before the vptr store [CR]. Shadows without data: the key
 * functions (the destructors) are not defined here, the vtable is _ZTVN2vt11HeapArrayU8E
 * (= vtbl_HeapArrayU8 - 8, state_machine_02001fe4.cpp).
 */
namespace vt {
class IArrayU8 {
public:
    virtual ~IArrayU8();
};
class HeapArrayU8 : public IArrayU8 {
public:
    virtual ~HeapArrayU8();
    int count;  /* 0x4 */
    u8 *data;   /* 0x8 */
    HeapArrayU8(int n) : count(n), data(NULL) { data = (u8 *)_Znam(n); }
};
}  // namespace vt

/* Everything in front of the glyph buffers, built by its inline constructor (raw stand-in: the
   real members' classes have vtables, cpp_classes.md [CT]). */
struct CreditsHead {
    u8 raw[0x43E8];
    CreditsHead(StateMachine *owner) {
        CreditsData *self = (CreditsData *)this;
        MenuState_Construct(self, owner, 0x66, 0);
        self->vtable = vtbl_Credits;
        self->done = 0;
        self->timer = 0;
        self->chrMain = 0;
        self->chrSub = 0;
        crret::ConsMsg_Init(&self->text);
        CR_InitU16Buf(&self->screenMain);
        CR_InitU16Buf(&self->screenSub);
    }
};

/* The state object as the constructor sees it (layout: CreditsData). */
struct CreditsState : CreditsHead {
    vt::HeapArrayU8 glyphMain;  /* 0x43E8 */
    vt::HeapArrayU8 glyphSub;   /* 0x43F4 */
    int lineMain;               /* 0x4400 */
    int lineSub;
    int scrollMain;
    int scrollSub;
    CreditsState(StateMachine *owner);
};

// 0x02029fa8
CreditsState::CreditsState(StateMachine *owner) : CreditsHead(owner), glyphMain(0x2000), glyphSub(0x2000) {
    CreditsData *self = (CreditsData *)this;
    MainScreen_InitDisplay();
    REG_BG0CNT = (u16)((REG_BG0CNT & 0x43) | 0x204);
    REG_BG1CNT = (u16)((REG_BG1CNT & 0x43) | 0x8);
    REG_BG3CNT = (u16)((REG_BG3CNT & 0x43) | 0x610);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 1);
    REG_BG3CNT = (u16)((REG_BG3CNT & ~3) | 0);
    REG_BG3OFS = 0;
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & 0x43) | 0x204);
    REG_DB_BG3CNT = (u16)((REG_DB_BG3CNT & 0x43) | 0x610);
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 2);
    REG_DB_BG3CNT = (u16)((REG_DB_BG3CNT & ~3) | 0);
    REG_DB_BG3OFS = 0;
    crret::ScreenBuf_CopyFrom(&self->screenMain, s_Txt_CreditsState_CreditsState_0);
    crret::BgChar_LoadSolid(GX_LoadBG3Char, 0, 1, 0);
    crret::ScreenBuf_CopyFrom(&self->screenSub, s_Txt_CreditsState_CreditsState_0);
    crret::BgChar_LoadSolid(GXS_LoadBG3Char, 0, 1, 0);
    ConsMsg_LoadBlock(&self->text, 0, 0xb);
    self->lineMain = 0;
    self->lineSub = 0;
    {
        TextPrinter printer;
        TextPrinter_Init(&printer, &self->screenMain, self->chrMain, &self->glyphMain.At(0), PrintStyle(1));
        int line = self->lineMain;
        TextPrinter_Printf(&printer, 0, (line * 16 % 256) >> 3, s_Fmt_CreditsState_CreditsState_0, ConsMsg_Get(&self->text, line + 0x27e));
        u16 chr = printer.chr;
        int n = chr - self->chrMain;
        FlushChars(&self->glyphMain.At(0), n);
        GX_LoadBG3Char(&self->glyphMain.At(0), self->chrMain * 32, n * 32);
        self->chrMain = chr;
        self->lineMain++;
    }
    {
        TextPrinter printer;
        TextPrinter_Init(&printer, &self->screenSub, self->chrSub, &self->glyphSub.At(0), PrintStyle(8));
        int line = self->lineSub;
        TextPrinter_Printf(&printer, 0, (line * 16 % 256) >> 3, s_Fmt_CreditsState_CreditsState_0, ConsMsg_Get(&self->text, line + 0x27e));
        u16 chr = printer.chr;
        int n = chr - self->chrSub;
        FlushChars(&self->glyphSub.At(0), n);
        GXS_LoadBG3Char(&self->glyphSub.At(0), self->chrSub * 32, n * 32);
        self->chrSub = chr;
        self->lineSub++;
    }
    self->scrollMain = 0x30;
    REG_BG3OFS = (self->scrollMain << 16) & 0x1ff0000;
    self->scrollSub = 0x20;
    REG_DB_BG3OFS = (self->scrollSub << 16) & 0x1ff0000;
    G2x_SetBlendBrightness_((vu16 *)0x04000050, 0x37, 0x10);
    G2x_SetBlendBrightness_((vu16 *)0x04001050, 0x37, -0x10);
    if (Sound_GetBgm() == 0x21) {
        Sound_StopStream(0);
    } else {
        Sound_StopSeq(0, 0);
    }
    Sound_RestoreHeapState();
    Sound_LoadWaveArc(0x2d);
    Sound_PlaySeq(0x2d, 0);
    self->owner->unk28 = 1;
    Fade_StartReverse(0, 1);
    Fade_StartReverse(0, 0);
}

extern "C" {

/* U16Buf<2048> D1 */
// 0x0202a4d4
U16Buf<2048> *_ZN2vt10U16Buf2048D1Ev(U16Buf<2048> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* Inline destructor body. */
static inline void CreditsData_Destroy(CreditsData *self) {
    self->vtable = vtbl_Credits;
    REG_POWCNT1 = REG_POWCNT1 | 0x8000;
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);
    StateMachine_RestoreFieldDisplay(self->owner);
    SubScreen_InitDisplay();
    HeapArrayU8_Destroy(&self->glyphSub);
    HeapArrayU8_Destroy(&self->glyphMain);
    U16BUF_DESTROY(self->screenSub);
    U16BUF_DESTROY(self->screenMain);
    self->text.Destroy();
    MenuState_DtorBody(self);
}

/* D1 */
// 0x0202a4f4
CreditsData *Credits_Dtor(CreditsData *self) {
    CreditsData_Destroy(self);
    return self;
}

/* D0 */
// 0x0202a61c
CreditsData *Credits_DeletingDtor(CreditsData *self) {
    CreditsData_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Update: scrolls both screens by one pixel and draws the next string every 16 pixels. */
// 0x0202a74c
BOOL Credits_Update(CreditsData *self, int arg) {
    BOOL drawMain = FALSE;
    BOOL drawSub = FALSE;
    if (MenuState_Update(self, arg)) {
        return TRUE;
    }
    if (Fade_IsActive(0)) {
        return TRUE;
    }
    if (self->done) {
        return FALSE;
    }
    if (self->scrollMain < -0x71c) {
        if (++self->timer > 60) {
            Fade_Start(6, -4, 1);
            Fade_Start(6, -4, 0);
            self->done = 1;
        }
        return TRUE;
    }
    self->scrollMain--;
    REG_BG3OFS = (self->scrollMain << 16) & 0x1ff0000;
    if (self->scrollMain % 16 == 0) {
        if (self->scrollMain % 240 == 0 && self->scrollMain < 0) {
            self->chrMain = 0;
        }
        drawMain = TRUE;
    }
    self->scrollSub++;
    REG_DB_BG3OFS = (self->scrollSub << 16) & 0x1ff0000;
    if (self->scrollSub % 16 == 0) {
        if (self->scrollSub % 272 == 0) {
            self->chrSub = 0;
        }
        drawSub = TRUE;
    }
    if (drawMain) {
        TextPrinter printer;
        TextPrinter_Init(&printer, &self->screenMain, self->chrMain, &self->glyphMain.At(0), PrintStyle(1));
        int line = self->lineMain;
        s16 y = line * 16 % 256;
        if (y != 0) {
            y = (0x100 - y) >> 3;
        } else {
            y = 0;
        }
        TextPrinter_Printf(&printer, 0, y, s_Fmt_CreditsState_CreditsState_0, ConsMsg_Get(&self->text, line + 0x27e), y);
        u16 chr = printer.chr;
        int n = chr - self->chrMain;
        FlushChars(&self->glyphMain.At(0), n);
        GX_LoadBG3Char(&self->glyphMain.At(0), self->chrMain * 32, n * 32);
        self->chrMain = chr;
        self->lineMain++;
    }
    if (drawSub) {
        TextPrinter printer;
        TextPrinter_Init(&printer, &self->screenSub, self->chrSub, &self->glyphSub.At(0), PrintStyle(8));
        int line = self->lineSub;
        TextPrinter_Printf(&printer, 0, (line * 16 % 256) >> 3, s_Fmt_CreditsState_CreditsState_0, ConsMsg_Get(&self->text, line + 0x27e));
        u16 chr = printer.chr;
        int n = chr - self->chrSub;
        FlushChars(&self->glyphSub.At(0), n);
        GXS_LoadBG3Char(&self->glyphSub.At(0), self->chrSub * 32, n * 32);
        self->chrSub = chr;
        self->lineSub++;
    }
    return TRUE;
}

// 0x0202ab40
void Credits_DrawSub(CreditsData *self) {
    Oam_SetDefaultAffine(g_SubOamBuffer);
}

// 0x0202ab54
void Credits_DrawMain(CreditsData *self) {
    MenuState_Draw(self);
}

/* Loads both BG3 screens. */
// 0x0202ab60
void Credits_Load(CreditsData *self) {
    MenuState_Load(self);
    ScreenBuf_Load(&self->screenMain, GX_LoadBG3Scr, 0);
    ScreenBuf_Load(&self->screenSub, GXS_LoadBG3Scr, 0);
}

// 0x0202aba0
void Credits_PostVBlank(CreditsData *self, int arg) {
    MenuState_PostVBlank(self, arg);
}

/* U16Buf<2048> D0 */
// 0x0202abac
U16Buf<2048> *_ZN2vt10U16Buf2048D0Ev(U16Buf<2048> *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

// 0x0202abc0
template <> int Array<u16, 2048>::Offset() const { return 0; }

// 0x0202abc8
template <> const u16 &Array<u16, 2048>::At(int i) const { return m[i]; }

// 0x0202abd4
template <> u16 &Array<u16, 2048>::At(int i) { return m[i]; }

// 0x0202abe0
template <> int Array<u16, 2048>::Size() const { return 2048; }

// 0x0202abe8
template <> const u16 *Array<u16, 2048>::End() const { return m + 2048; }

// 0x0202abf4
template <> u16 *Array<u16, 2048>::End() { return m + 2048; }

// 0x0202ac00
template <> const u16 *Array<u16, 2048>::Begin() const { return m; }

// 0x0202ac08
template <> u16 *Array<u16, 2048>::Begin() { return m; }

extern "C" {

/* Array<u16, 2048> constructor */
// 0x0202ac10
void *ArrayU16x2048_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x2048;
    return self;
}

/* U16Buf<2048>: ByteSize, Data() const, Data(), At(i) const, At(i) */
// 0x0202ac20
int _ZNK2vt10U16Buf20488ByteSizeEv(U16Buf<2048> *self) {
    return self->arr.Size() * 2;
}

// 0x0202ac38
const u16 *_ZNK2vt10U16Buf20484DataEv(const U16Buf<2048> *self) {
    return &self->arr.At(0);
}

// 0x0202ac50
u16 *_ZN2vt10U16Buf20484DataEv(U16Buf<2048> *self) {
    return &self->arr.At(0);
}

// 0x0202ac68
const u16 *_ZNK2vt10U16Buf20483PtrEi(const U16Buf<2048> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x0202ac7c
u16 *vt::U16Buf2048::Ptr(int i) {
    U16Buf<2048> *self = (U16Buf<2048> *)this;
    return &self->arr.At(i);
}

extern "C" {

/* Array<u16, 2048> D1 (empty) */
// 0x0202ac90
void *ArrayU16x2048_Dtor(void *self) {
    return self;
}

/* Array<u16, 2048> D0 */
// 0x0202ac94
void *ArrayU16x2048_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* this-adjusting thunks (-0xC) of the Array part of U16Buf<2048>: compiler-generated */
}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Credits_Dtor(void);
void Credits_DeletingDtor(void);
void Credits_Update(void);
void Credits_DrawSub(void);
void Credits_DrawMain(void);
void Credits_Load(void);
void Credits_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void _ZN2vt10U16Buf2048D1Ev(void);
void _ZN2vt10U16Buf2048D0Ev(void);
void _ZN2vt10U16Buf20483PtrEi(void);
void _ZNK2vt10U16Buf20483PtrEi(void);
void _ZN2vt10U16Buf20484DataEv(void);
void _ZNK2vt10U16Buf20484DataEv(void);
void _ZNK2vt10U16Buf20488ByteSizeEv(void);
void _ZThn12_N2vt10U16Buf2048D1Ev(void);
void _ZThn12_N2vt10U16Buf2048D0Ev(void);
void _ZN5ArrayItLi2048EE5BeginEv(void);
void _ZNK5ArrayItLi2048EE5BeginEv(void);
void _ZN5ArrayItLi2048EE3EndEv(void);
void _ZNK5ArrayItLi2048EE3EndEv(void);
void _ZNK5ArrayItLi2048EE4SizeEv(void);
void _ZN5ArrayItLi2048EE2AtEi(void);
void _ZNK5ArrayItLi2048EE2AtEi(void);
void _ZNK5ArrayItLi2048EE6OffsetEv(void);
void ConsMsg_Dtor(void);
void ConsMsg_DeletingDtor(void);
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
void BufRectDst_Dtor(void);
void BufRectDst_DeletingDtor(void);
void BufRect_Index(void);
void ArrayU16x2048_Dtor(void);
void ArrayU16x2048_DeletingDtor(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
void RectObj_Dtor(void);
void RectObj_DeletingDtor(void);
void BufRect_Dtor(void);
void BufRect_DeletingDtor(void);
#pragma explicit_zero_data on
extern const U8Table<4> s_Txt_CreditsState_CreditsState_0 = { {
    0, 0, 0, 0,
} };
u32 data_0217a020[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Credits[] = {
    (void *)Credits_Dtor, (void *)Credits_DeletingDtor, (void *)Credits_Update,
    (void *)Credits_DrawSub, (void *)Credits_DrawMain, (void *)Credits_Load,
    (void *)Credits_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage,
};
/* (compiler-emitted vtable here) */
#pragma section cr_data2 begin
void *data_0217a0b8[] = {
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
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
    NULL, NULL, (void *)BufRectDst_Dtor,
    (void *)BufRectDst_DeletingDtor, (void *)BufRect_Index, NULL,
    NULL,
};
void *vtbl_ArrayU16x2048[] = {
    (void *)ArrayU16x2048_Dtor, (void *)ArrayU16x2048_DeletingDtor, (void *)_ZN5ArrayItLi2048EE5BeginEv,
    (void *)_ZNK5ArrayItLi2048EE5BeginEv, (void *)_ZN5ArrayItLi2048EE3EndEv, (void *)_ZNK5ArrayItLi2048EE3EndEv,
    (void *)_ZNK5ArrayItLi2048EE4SizeEv, (void *)_ZN5ArrayItLi2048EE2AtEi, (void *)_ZNK5ArrayItLi2048EE2AtEi,
    (void *)_ZNK5ArrayItLi2048EE6OffsetEv, NULL, NULL,
    (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor, NULL,
    NULL, NULL, NULL,
    (void *)RectObj_Dtor, (void *)RectObj_DeletingDtor, (void *)0x1,
    NULL, NULL, NULL,
    NULL, (void *)BufRect_Dtor, (void *)BufRect_DeletingDtor,
    (void *)BufRect_Index,
};
CharTable<4> s_Fmt_CreditsState_CreditsState_0 = { "%s\0" };
#pragma section cr_data2 end
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
