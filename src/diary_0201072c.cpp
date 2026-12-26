/*
 * State 1: the diary (save / load) screen ("Load", "Save", "Diary 1", "Diary 2", "Do you want to
 * overwrite?", ... in five languages, s_Txt_Diary_PostCancel_DE..s_Txt_Diary_PostCancel_6_EN).
 *
 * The file owns its data [T2]: .rodata and .data are written out after the functions (autoall,
 * namespace dp_def) except the eight U16Buf vtables, which the compiler emits from the shadows
 * below together with their thunks. Compiler vtables come after all other objects of the shared
 * .data section, so the vtable copies that follow them in the original (0x021765B8..0x02176948)
 * are defined in a second .data section (`#pragma define_section dp_tail ".data" ...`,
 * `__declspec(dp_tail)`), which mwcc creates where its first object is defined: after the shared
 * section, before the string sections. The tail section is declared `abs32 RWX` [GI]: with the
 * same attributes as the shared section, mwcc emits one `.data` section symbol (the tail's) and the
 * section-relative touch-rectangle addresses of Diary_Update would point into the tail.
 */

#include "game/StateMachine.h"
#include "game/Containers.h"
#include "game/GameClock.h"
#include "game/GameData.h"
#include "game/File.h"
#include "game/TextPrinter.h"
#include "game/U16Buf.h"
#include "game/TouchRect.h"
#include "game/UiScreenMsg.h"

/*
 * U16Buf<N>: game/U16Buf.h. Vtables of the eight instances here: _ZTVN2vt8U16Buf22E (0x02176564)
 * etc., primary part at +0x8, Array part at +0x2C (U16BUF_VT_N / U16BUF_AVT_N below).
 */

/*
 * Vtable shadows of the eight U16Buf<N> instances [T2] (U16BUF_SHADOW, game/U16Buf.h): the
 * compiler emits their vtables and the this-adjusting thunks of the Array part
 * (0x02017E48..0x02017F48); key function Ptr(int) (0x020179DC ...). Defined in reverse vtable
 * order (the typedefs only name the bases for the macro).
 */
typedef Array<u16, 22> ArrayU16_22;
typedef Array<u16, 8> ArrayU16_8;
typedef Array<u16, 14> ArrayU16_14;
typedef Array<u16, 18> ArrayU16_18;
typedef Array<u16, 10> ArrayU16_10;
typedef Array<u16, 20> ArrayU16_20;
typedef Array<u16, 12> ArrayU16_12;
typedef Array<u16, 16> ArrayU16_16;
namespace vt {
U16BUF_SHADOW(U16Buf22, ArrayU16_22)
U16BUF_SHADOW(U16Buf8, ArrayU16_8)
U16BUF_SHADOW(U16Buf14, ArrayU16_14)
U16BUF_SHADOW(U16Buf18, ArrayU16_18)
U16BUF_SHADOW(U16Buf10, ArrayU16_10)
U16BUF_SHADOW(U16Buf20, ArrayU16_20)
U16BUF_SHADOW(U16Buf12, ArrayU16_12)
U16BUF_SHADOW(U16Buf16, ArrayU16_16)
}  // namespace vt

/* Header of a save file (two of them, filled by Save_ReadSlotInfos; SaveSlotInfo in main.cpp). */
struct SaveHeader {
    u32 time;           /* 0x00: game time of the save */
    u8 language;        /* 0x04 */
    char name5[16];     /* 0x05: text variable 1 (2 in Italian / Spanish) */
    char name15[16];    /* 0x15: text variable 2 (1 in Italian / Spanish) */
    u8 unk25[3];        /* 0x25 */
};

/*
 * State 1: the diary (constructor Diary_Construct, vtable vtbl_Diary = {D1 Diary_Dtor,
 * D0 Diary_DeletingDtor, Diary_Update, Diary_Draw, State default, Diary_Load, Diary_PostVBlank,
 * State defaults, MenuState_OnMessage}); derived from the menu state base of MenuTabState_Construct (dtor body
 * MenuTabState_DtorBody, itself derived from MenuState_Construct). Only used fields are named.
 */
struct DiaryState {
    void *vtable;               /* 0x0000 */
    int id;                     /* 0x0004 */
    StateMachine *owner;        /* 0x0008 */
    u8 base[0x1D98];            /* 0x000C: base class of MenuTabState_Construct */
    U16Buf<768> baseScreen;     /* 0x1DA4: (base) BG screen, see ListState.h */
    u8 base23B4[0x1CC];         /* 0x23B4 */
    u8 unk2580;                 /* 0x2580: (base) */
    u8 unk2581;                 /* 0x2581: (base) 1 at construction */
    u8 pad2582[2];
    int unk2584;                /* 0x2584 */
    int unk2588;                /* 0x2588 */
    int unk258C;                /* 0x258C */
    int unk2590;                /* 0x2590 */
    int unk2594;                /* 0x2594 */
    SaveHeader slots[2];        /* 0x2598 */
    U16Buf<768> screen;         /* 0x25E8: 32 x 24 (vtable _ZTVN2vt9U16Buf768E) */
    U16Buf<22> buf2BF8;         /* 0x2BF8: 11 x 2 */
    U16Buf<22> buf2C34;         /* 0x2C34: 11 x 2 */
    U16Buf<8> buf2C70[4];       /* 0x2C70: 4 x 2 */
    U16Buf<14> buf2CF0;         /* 0x2CF0: 7 x 2 */
    U16Buf<14> buf2D1C;         /* 0x2D1C: 7 x 2 */
    U16Buf<22> buf2D48;         /* 0x2D48: 11 x 2 */
    U16Buf<22> buf2D84;         /* 0x2D84: 11 x 2 */
    U16Buf<14> buf2DC0;         /* 0x2DC0: 7 x 2 */
    U16Buf<14> buf2DEC;         /* 0x2DEC: 7 x 2 */
    U16Buf<18> buf2E18[4];      /* 0x2E18: 9 x 2 */
    U16Buf<10> buf2EE8;         /* 0x2EE8: 5 x 2 */
    U16Buf<10> buf2F0C;         /* 0x2F0C: 5 x 2 */
    U16Buf<20> buf2F30;         /* 0x2F30: 10 x 2 */
    U16Buf<20> buf2F68;         /* 0x2F68: 10 x 2 */
    U16Buf<10> buf2FA0;         /* 0x2FA0: 5 x 2 */
    U16Buf<10> buf2FC4;         /* 0x2FC4: 5 x 2 */
    U16Buf<12> buf2FE8;         /* 0x2FE8: 6 x 2 */
    U16Buf<12> buf3010;         /* 0x3010: 6 x 2 */
    U16Buf<16> buf3038;         /* 0x3038: 8 x 2 */
    U16Buf<16> buf3068;         /* 0x3068: 8 x 2 */
    U16Buf<14> buf3098;         /* 0x3098: 7 x 2 */
    U16Buf<14> buf30C4;         /* 0x30C4: 7 x 2 */
    U16Buf<12> buf30F0;         /* 0x30F0: 6 x 2 */
    U16Buf<12> buf3118;         /* 0x3118: 6 x 2 */
    U16Buf<16> buf3140;         /* 0x3140: 8 x 2 */
    U16Buf<16> buf3170;         /* 0x3170: 8 x 2 */
    U16Buf<12> buf31A0;         /* 0x31A0: 6 x 2 */
    U16Buf<12> buf31C8;         /* 0x31C8: 6 x 2 */
};

/* The in-game scene (Scene 2, constructor FieldScene_Construct) passed to the state's frame functions. */
struct GameScene {
    u8 unk0[8];                 /* 0x0000 */
    u8 runner[0x360];           /* 0x0008: ScriptRunner */
    int runnerContext;          /* 0x0368: runner.context */
    u8 unk36C[0x5C4 - 0x36C];   /* 0x036C */
    u8 player[0x6C4];           /* 0x05C4: the player (DiaryPlayer) */
    u8 unkC88;                  /* 0x0C88 */
    u8 unkC89;                  /* 0x0C89 */
    u8 unkC8A;                  /* 0x0C8A */
    u8 unkC8B;                  /* 0x0C8B */
    u8 unkC8C;                  /* 0x0C8C */
    u8 unkC8D[0x3240 - 0xC8D];  /* 0x0C8D */
    u8 unk3240[0x6B5];          /* 0x3240: object (HumanNpcList_RefreshScheduleTables) */
    u8 unk38F5;                 /* 0x38F5 */
};

#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100A)
#define REG_DB_BLDCNT_ADDR ((u32 *)0x04001050)

static inline BOOL IsTrue(BOOL x) { return x ? TRUE : FALSE; }

/* Copies a label buffer into the screen buffer at tile (x, y): x 8 for value 1, 20 for value 2. */
#define BLIT_AT(buf, x, y) ScreenBuf_Blit(&self->screen, &(buf), x, y)
#define BLIT(buf, sel, y) BLIT_AT(buf, ((sel) & 2) ? 0x14 : 8, y)

#define DS_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
DS_ASSERT_OFFSET(DiaryState, unk2584, 0x2584);
DS_ASSERT_OFFSET(DiaryState, screen, 0x25E8);
DS_ASSERT_OFFSET(DiaryState, buf2BF8, 0x2BF8);
DS_ASSERT_OFFSET(DiaryState, buf2CF0, 0x2CF0);
DS_ASSERT_OFFSET(DiaryState, buf2E18, 0x2E18);
DS_ASSERT_OFFSET(DiaryState, buf2EE8, 0x2EE8);
DS_ASSERT_OFFSET(DiaryState, buf2F30, 0x2F30);
DS_ASSERT_OFFSET(DiaryState, buf3038, 0x3038);
DS_ASSERT_OFFSET(DiaryState, buf3140, 0x3140);
DS_ASSERT_OFFSET(DiaryState, buf31C8, 0x31C8);

/* Constants of this file (s_Diary_SetSaveHeaderText_0, 0x100 bytes). */
struct DiaryData {
    u8 unk0;            /* 0x0 */
    u8 fillYear;        /* 0x1: fill bytes of the date text buffers */
    u8 fillDay;         /* 0x2 */
    u8 fillText;        /* 0x3 */
    u8 unk4[0xFC];      /* 0x4 */
};

/* Inline constructor of a U16Buf member of this file (U16BUF_CONSTRUCT_ in game/U16Buf.h). */
#define U16BUF_CONSTRUCT(member, N, w, h) \
    U16BUF_CONSTRUCT_(member, N, w, h, U16BUF_CTOR_##N, U16BUF_VT_##N, U16BUF_AVT_##N)

#define U16BUF_CTOR_22 ArrayU16x22_Construct
#define U16BUF_VT_22 (_ZTVN2vt8U16Buf22E + 0x8)
#define U16BUF_AVT_22 (_ZTVN2vt8U16Buf22E + 0x2c)
#define U16BUF_CTOR_8 ArrayU16x8_Construct
#define U16BUF_VT_8 (_ZTVN2vt7U16Buf8E + 0x8)
#define U16BUF_AVT_8 (_ZTVN2vt7U16Buf8E + 0x2c)
#define U16BUF_CTOR_14 ArrayU16x14_Construct
#define U16BUF_VT_14 (_ZTVN2vt8U16Buf14E + 0x8)
#define U16BUF_AVT_14 (_ZTVN2vt8U16Buf14E + 0x2c)
#define U16BUF_CTOR_18 ArrayU16x18_Construct
#define U16BUF_VT_18 (_ZTVN2vt8U16Buf18E + 0x8)
#define U16BUF_AVT_18 (_ZTVN2vt8U16Buf18E + 0x2c)
#define U16BUF_CTOR_10 ArrayU16x10_Construct
#define U16BUF_VT_10 (_ZTVN2vt8U16Buf10E + 0x8)
#define U16BUF_AVT_10 (_ZTVN2vt8U16Buf10E + 0x2c)
#define U16BUF_CTOR_20 ArrayU16x20_Construct
#define U16BUF_VT_20 (_ZTVN2vt8U16Buf20E + 0x8)
#define U16BUF_AVT_20 (_ZTVN2vt8U16Buf20E + 0x2c)
#define U16BUF_CTOR_12 ArrayU16x12_Construct
#define U16BUF_VT_12 (_ZTVN2vt8U16Buf12E + 0x8)
#define U16BUF_AVT_12 (_ZTVN2vt8U16Buf12E + 0x2c)
#define U16BUF_CTOR_16 ArrayU16x16_Construct
#define U16BUF_VT_16 (_ZTVN2vt8U16Buf16E + 0x8)
#define U16BUF_AVT_16 (_ZTVN2vt8U16Buf16E + 0x2c)

extern "C" char vtbl_HeapArrayChar[];
extern "C" void *_Znam(u32 size);

extern "C" void _ZdaPv(void *p);
extern "C" void IArrayChar_DtorBody(void *self);
extern "C" void *memset(void *dst, int c, u32 n);

/* Name of season 0..3 (the original selection compiles to this nesting). */
#define SEASON_NAME(season, s0, s1, s2, s3) \
    ((season) != 3 ? ((season) != 2 ? ((season) != 1 ? (s0) : (s1)) : (s2)) : (s3))

/* Local Date (vtable vtbl_Date, see GameClock.h) constructed from a time value. */
struct DateVal {
    void *vtable;  /* 0x0 */
    u32 time;      /* 0x4 */

    DateVal(u32 t) : time(t) { vtable = vtbl_Date; }
    TimeBase *operator->() { return (TimeBase *)this; }
};

/*
 * Stand-in for the polymorphic base part of a local HeapArray: a base class with a non-trivial
 * (empty, inline) destructor makes mwcc keep the object address in a register across the
 * allocation in the constructor, as in the original.
 */
struct VtBase {
    void *vtable;  /* 0x0 */
    ~VtBase() {}
};

/* Local HeapArray<char> (vtable vtbl_HeapArrayChar) with its inline constructor; Destroy() = dtor. */
struct CharBuf : VtBase {
    int count;     /* 0x4 */
    char *data;    /* 0x8 */

    HeapArray<char> *Arr() { return (HeapArray<char> *)this; }
    CharBuf(int n) {
        vtable = vtbl_HeapArrayChar;
        count = n;
        data = NULL;
        data = (char *)_Znam(n);
    }
    void Destroy() {
        vtable = vtbl_HeapArrayChar;
        if (!Arr()->Offset()) {
            _ZdaPv(data);
            count = 0;
        }
        IArrayChar_DtorBody(this);
    }
    void Fill(u8 c) {
        int n = Arr()->Size();
        memset(Arr()->Begin(), c, n);
    }
};

extern "C" char vtbl_HeapArrayU8[];

/* Local HeapArray<u8> (vtable vtbl_HeapArrayU8, see StateMachine.h); Destroy() = dtor. */
struct ByteBuf : VtBase {
    int count;     /* 0x4 */
    u8 *data;      /* 0x8 */

    HeapArray<u8> *Arr() { return (HeapArray<u8> *)this; }
    ByteBuf(int n) {
        vtable = vtbl_HeapArrayU8;
        count = n;
        data = NULL;
        data = (u8 *)_Znam(n);
    }
    void Destroy() {
        vtable = vtbl_HeapArrayU8;
        if (!Arr()->Offset()) {
            _ZdaPv(data);
            count = 0;
        }
    }
};

/* TextPrinter: game/TextPrinter.h */


extern "C" const u16 s_IsTrue_0;  /* screen entry of an empty tile */

/* Fills an Array<u16, N> with a value (0 / the empty tile). */
template <int N> static inline void Fill(Array<u16, N> &a, u16 v) {
    int n = a.Size();
    u16 *p = a.Begin();
    for (; n != 0; n--) {
        *p++ = v;
    }
}

#define FillZero(a) Fill(a, 0)
#define FillBlank(a) Fill(a, s_IsTrue_0)


extern "C" {

extern const char *const s_Diary_PostCancel_0[];
extern const WindowMode4Data s_Diary_PostCancel_1;
extern const char *const s_Diary_PostCancel_2[];
extern const char *const s_Diary_PostCancel_3[];
extern const char *const s_Diary_PostCancel_4[];
extern const char *const s_Diary_PostCancel_5[];
extern const void *const s_WindowFrameTemplates;
extern char vtbl_StateMsg[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_LocalU16Buffer[];
extern const DiaryData s_Diary_SetSaveHeaderText_0;
extern char s_Diary_DeletingDtor_0[];
extern char vtbl_Diary[];
extern char _ZTVN2vt8U16Buf16E[];
extern char _ZTVN2vt8U16Buf12E[];
extern char _ZTVN2vt8U16Buf20E[];
extern char _ZTVN2vt8U16Buf10E[];
extern char _ZTVN2vt8U16Buf18E[];
extern char _ZTVN2vt8U16Buf14E[];
extern char _ZTVN2vt7U16Buf8E[];
extern char _ZTVN2vt8U16Buf22E[];
extern char vtbl_Date[];
extern char vtbl_ArrayU16x16[];
extern char vtbl_ArrayU16x12[];
extern char vtbl_ArrayU16x20[];
extern char vtbl_ArrayU16x10[];
extern char vtbl_ArrayU16x18[];
extern char vtbl_ArrayU16x14[];
extern char vtbl_ArrayU16x8[];
extern char vtbl_ArrayU16x22[];
extern char s_Txt_Diary_PostCancel_DE[];
extern char s_Txt_Diary_PostCancel_ES[];
extern char s_Txt_Diary_PostCancel_IT[];
extern char s_Txt_Diary_PostCancel_1_IT[];
extern char s_Txt_Diary_PostCancel_FR[];
extern char s_Txt_Diary_PostCancel_1_FR[];
extern char s_Txt_Diary_PostCancel_EN[];
extern char s_Txt_Diary_PostCancel_1_DE[];
extern char s_Txt_Diary_PostCancel_1_EN[];
extern char s_Txt_Diary_PostCancel_1_ES[];
extern char s_Txt_Diary_PostCancel_2_IT[];
extern char s_Txt_Diary_SetSaveHeaderText_FR[];
extern char s_Txt_Diary_SetSaveHeaderText_1_FR[];
extern char s_Txt_Diary_SetSaveHeaderText_2_FR[];
extern char s_Txt_Diary_SetSaveHeaderText_3_FR[];
extern char s_Txt_Diary_SetSaveHeaderText_4_FR[];
extern char s_Txt_Diary_SetSaveHeaderText_DE[];
extern char s_Txt_Diary_SetSaveHeaderText_1_DE[];
extern char s_Txt_Diary_SetSaveHeaderText_2_DE[];
extern char s_Txt_Diary_SetSaveHeaderText_3_DE[];
extern char s_Txt_Diary_SetSaveHeaderText_4_DE[];
extern char s_Txt_Diary_SetSaveHeaderText_IT[];
extern char s_Txt_Diary_SetSaveHeaderText_1_IT[];
extern char s_Txt_Diary_SetSaveHeaderText_2_IT[];
extern char s_Txt_Diary_SetSaveHeaderText_3_IT[];
extern char s_Txt_Diary_SetSaveHeaderText_4_IT[];
extern char s_Txt_Diary_SetSaveHeaderText_ES[];
extern char s_Txt_Diary_SetSaveHeaderText_1_ES[];
extern char s_Txt_Diary_SetSaveHeaderText_2_ES[];
extern char s_Txt_Diary_SetSaveHeaderText_3_ES[];
extern char s_Txt_Diary_SetSaveHeaderText_EN[];
extern char s_Txt_Diary_SetSaveHeaderText_1_EN[];
extern char s_Txt_Diary_SetSaveHeaderText_2_EN[];
extern char s_Txt_Diary_SetSaveHeaderText_3_EN[];
extern char s_Txt_Diary_InitGraphics_FR[];
extern char s_Txt_Diary_InitGraphics_1_FR[];
extern char s_Txt_Diary_InitGraphics_0[];
extern char s_Txt_Diary_InitGraphics_1[];
extern char s_Txt_Diary_InitGraphics_DE[];
extern char s_Txt_Diary_InitGraphics_1_DE[];
extern char s_Txt_Diary_InitGraphics_2[];
extern char s_Txt_Diary_InitGraphics_3[];
extern char s_Txt_Diary_InitGraphics_IT[];
extern char s_Txt_Diary_InitGraphics_1_IT[];
extern char s_Txt_Diary_InitGraphics_4[];
extern char s_Txt_Diary_InitGraphics_5[];
extern char s_Txt_Diary_InitGraphics_ES[];
extern char s_Txt_Diary_InitGraphics_1_ES[];
extern char s_Txt_Diary_InitGraphics_EN[];
extern char s_Txt_Diary_InitGraphics_1_EN[];
extern char s_Txt_Diary_InitGraphics_6[];
extern char s_Txt_Diary_InitGraphics_7[];
extern char s_Txt_Diary_PostCancel_2_FR[];
extern char s_Txt_Diary_PostCancel_3_FR[];
extern char s_Txt_Diary_PostCancel_4_FR[];
extern char s_Txt_Diary_PostCancel_2_DE[];
extern char s_Txt_Diary_PostCancel_3_DE[];
extern char s_Txt_Diary_PostCancel_4_DE[];
extern char s_Txt_Diary_PostCancel_3_IT[];
extern char s_Txt_Diary_PostCancel_4_IT[];
extern char s_Txt_Diary_PostCancel_5_IT[];
extern char s_Txt_Diary_PostCancel_2_ES[];
extern char s_Txt_Diary_PostCancel_3_ES[];
extern char s_Txt_Diary_PostCancel_4_ES[];
extern char s_Txt_Diary_PostCancel_2_EN[];
extern char s_Txt_Diary_PostCancel_3_EN[];
extern char s_Txt_Diary_PostCancel_4_EN[];
extern char s_Txt_Diary_PostCancel_5_FR[];
extern char s_Txt_Diary_PostCancel_5_DE[];
extern char s_Txt_Diary_PostCancel_6_IT[];
extern char s_Txt_Diary_PostCancel_5_ES[];
extern char s_Txt_Diary_PostCancel_5_EN[];
extern char s_Txt_Diary_PostCancel_6_FR[];
extern char s_Txt_Diary_PostCancel_7_FR[];
extern char s_Txt_Diary_PostCancel_6_DE[];
extern char s_Txt_Diary_PostCancel_7_DE[];
extern char s_Txt_Diary_PostCancel_7_IT[];
extern char s_Txt_Diary_PostCancel_6_ES[];
extern char s_Txt_Diary_PostCancel_6_EN[];
extern char s_EmptyString[];
extern const u32 s_Diary_InitGraphics_0;  /* first BG0 character of the labels */
extern u32 s_Diary_InitGraphics_1;
extern char g_TextStyle2[];
extern GameData *g_GameData;
extern volatile u8 g_TouchFlags;  /* touch flags (bit 3: new touch) */
extern u16 g_TouchY;  /* touch y */
extern u16 g_TouchX;  /* touch x */
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void *SizeBase_Construct(void *self, int width, int height);
void *ArrayU16x768_Construct(void *self);
void ScreenBuf_Blit(void *dst, void *src, int x, int y);
void Diary_SetSaveHeaderText(SaveHeader *info);
void Diary_InitGraphics(DiaryState *self);
void IArrayChar_DtorBody(void *self);
void *ArrayU16x22_Construct(void *self);
void *ArrayU16x8_Construct(void *self);
void *ArrayU16x14_Construct(void *self);
void *ArrayU16x18_Construct(void *self);
void *ArrayU16x10_Construct(void *self);
void *ArrayU16x20_Construct(void *self);
void *ArrayU16x12_Construct(void *self);
void *ArrayU16x16_Construct(void *self);
BOOL BottomWindow_GetMode(void *obj);
void BgChar_LoadSolid(void (*load)(const void *, u32, u32), u32 a1, int a2, int a3);
void MenuTabState_Construct(DiaryState *self, StateMachine *owner, int id, int a3);
void MenuTabState_DtorBody(DiaryState *self);
int MenuTabState_Update(DiaryState *self, GameScene *scene);
void MenuTabState_Draw(DiaryState *self);
void MenuTabState_Load(DiaryState *self);
void MenuTabState_PostVBlank(DiaryState *self, GameScene *scene);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
void Num_ToDec(HeapArray<char> *buf, int value);
BOOL Save_IsSlotEmpty(SaveHeader *slot);
BOOL Save_WriteSlot(int slot);
BOOL Save_LoadSlot(int slot);
BOOL Save_ReadSlotInfos(SaveHeader *slots);
BOOL Save_ReadHeader(void);
void TextSlot_Set(int index, const char *text);
BOOL GameFlag_Test(int flag);
void GameFlag_Clear(int flag);
void Fade_Start(int a0, int a1, int a2);
BOOL Fade_IsActive(int a0);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void Sound_PlaySeq(int se, int a1);
void HumanNpcList_RefreshScheduleTables(void *obj);
void FieldScene_Reload(GameScene *scene);
BOOL ScriptRunner_IsRunning(void *runner);
void G2x_SetBlendAlpha_(u32 *ptr, int plane1, int plane2, int ev1, int ev2);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG0Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void OS_GetOwnerInfo(struct DiaryOwnerInfo *info);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void *memset(void *dst, int c, u32 n);
int sprintf(char *buf, const char *fmt, ...);

/*
 * Sets the text variables of a save file's header: 0 = date ("Spring 3 Year 1" in the current
 * language), 1/2 = the two names (order by language).
 */
// 0x0201072c
void Diary_SetSaveHeaderText(SaveHeader *info) {
    CharBuf year(0x10);
    CharBuf day(0x10);
    CharBuf text(0x28);
    int season;

    year.Fill(s_Diary_SetSaveHeaderText_0.fillYear);
    day.Fill(s_Diary_SetSaveHeaderText_0.fillDay);
    text.Fill(s_Diary_SetSaveHeaderText_0.fillText);
    DateVal date(info->time);
    Num_ToDec(year.Arr(), date->GetYear() + 1);
    Num_ToDec(day.Arr(), date->GetDay() + 1);
    season = date->GetSeason();
    if (g_GameData->language == 2) {
        /* "Le %s %s, annee %s," */
        char *y = year.data;
        sprintf(text.data, s_Txt_Diary_SetSaveHeaderText_4_FR, day.data,
                SEASON_NAME(season, s_Txt_Diary_SetSaveHeaderText_FR, s_Txt_Diary_SetSaveHeaderText_1_FR, s_Txt_Diary_SetSaveHeaderText_2_FR, s_Txt_Diary_SetSaveHeaderText_3_FR), y);
    } else if (g_GameData->language == 3) {
        /* "%s. %s, Jahr %s" */
        char *y = year.data;
        sprintf(text.data, s_Txt_Diary_SetSaveHeaderText_4_DE, day.data,
                SEASON_NAME(season, s_Txt_Diary_SetSaveHeaderText_DE, s_Txt_Diary_SetSaveHeaderText_1_DE, s_Txt_Diary_SetSaveHeaderText_2_DE, s_Txt_Diary_SetSaveHeaderText_3_DE), y);
    } else if (g_GameData->language == 4) {
        /* "%s %s, anno %s" */
        char *y = year.data;
        sprintf(text.data, s_Txt_Diary_SetSaveHeaderText_4_IT, day.data,
                SEASON_NAME(season, s_Txt_Diary_SetSaveHeaderText_IT, s_Txt_Diary_SetSaveHeaderText_1_IT, s_Txt_Diary_SetSaveHeaderText_2_IT, s_Txt_Diary_SetSaveHeaderText_3_IT), y);
    } else if (g_GameData->language == 5) {
        /* "%s de %s, ano %s" ("Primavera" shared with Italian) */
        char *y = year.data;
        sprintf(text.data, s_Txt_Diary_SetSaveHeaderText_3_ES, day.data,
                SEASON_NAME(season, s_Txt_Diary_SetSaveHeaderText_IT, s_Txt_Diary_SetSaveHeaderText_ES, s_Txt_Diary_SetSaveHeaderText_1_ES, s_Txt_Diary_SetSaveHeaderText_2_ES), y);
    } else if (g_GameData->language == 1) {
        /* "%s %s Year %s" ("Winter" shared with German) */
        char *y = year.data;
        char *d = day.data;
        sprintf(text.data, s_Txt_Diary_SetSaveHeaderText_3_EN,
                SEASON_NAME(season, s_Txt_Diary_SetSaveHeaderText_EN, s_Txt_Diary_SetSaveHeaderText_1_EN, s_Txt_Diary_SetSaveHeaderText_2_EN, s_Txt_Diary_SetSaveHeaderText_3_DE), d, y);
    }
    TextSlot_Set(0, text.data);
    if (g_GameData->language == 5) {
        TextSlot_Set(1, info->name15);
        TextSlot_Set(2, info->name5);
    } else if (g_GameData->language == 4) {
        TextSlot_Set(1, info->name15);
        TextSlot_Set(2, info->name5);
    } else {
        TextSlot_Set(1, info->name5);
        TextSlot_Set(2, info->name15);
    }
    text.Destroy();
    day.Destroy();
    year.Destroy();
}

/* HeapArray<char> D1 */
// 0x02010c14
HeapArray<char> *HeapArrayChar_Dtor(HeapArray<char> *self) {
    *(void **)self = vtbl_HeapArrayChar;
    if (!self->Offset()) {
        _ZdaPv(self->data);
        self->count = 0;
    }
    IArrayChar_DtorBody(self);
    return self;
}

/* HeapArray<char>::Offset: data == NULL */
// 0x02010c5c
BOOL HeapArrayChar_Offset(const HeapArray<char> *self) {
    return self->data == NULL;
}

/*
 * Sets up the graphics: copies the frame screen, draws the "Save" / "Load" / "Diary 1" /
 * "Diary 2" labels (only "Load" when flag 0x76A is set) into BG0 characters, loads the BG1
 * characters and fills the label buffers of the current language.
 */
// 0x02010c70
void Diary_InitGraphics(DiaryState *self) {
    u32 size = self->baseScreen.arr.Size() * 2;
    MIi_CpuCopyFast(s_WindowFrameTemplates, &self->baseScreen.arr.At(0), size);
    size = self->baseScreen.arr.Size() * 2;
    DC_FlushRange(&self->baseScreen.arr.At(0), size);
    ByteBuf glyphs(0xC00);
    TextPrinter printer;
    TextPrinter_Construct(&printer, &self->baseScreen, s_Diary_InitGraphics_0, glyphs.data, &g_TextStyle2);
    if (g_GameData->language == 2) {
        if (GameFlag_Test(0x76A)) {
            printer.Draw(0xE, 0xC, s_Txt_Diary_InitGraphics_FR);
        } else {
            printer.Draw(8, 0xC, s_Txt_Diary_InitGraphics_1_FR);
            printer.Draw(0x14, 0xC, s_Txt_Diary_InitGraphics_FR);
        }
        printer.Draw(8, 0x12, s_Txt_Diary_InitGraphics_0);
        printer.Draw(0x14, 0x12, s_Txt_Diary_InitGraphics_1);
    } else if (g_GameData->language == 3) {
        if (GameFlag_Test(0x76A)) {
            printer.Draw(0xE, 0xC, s_Txt_Diary_InitGraphics_DE);
        } else {
            printer.Draw(8, 0xC, s_Txt_Diary_InitGraphics_1_DE);
            printer.Draw(0x14, 0xC, s_Txt_Diary_InitGraphics_DE);
        }
        printer.Draw(8, 0x12, s_Txt_Diary_InitGraphics_2);
        printer.Draw(0x14, 0x12, s_Txt_Diary_InitGraphics_3);
    } else if (g_GameData->language == 4) {
        if (GameFlag_Test(0x76A)) {
            printer.Draw(0xE, 0xC, s_Txt_Diary_InitGraphics_IT);
        } else {
            printer.Draw(8, 0xC, s_Txt_Diary_InitGraphics_1_IT);
            printer.Draw(0x14, 0xC, s_Txt_Diary_InitGraphics_IT);
        }
        printer.Draw(8, 0x12, s_Txt_Diary_InitGraphics_4);
        printer.Draw(0x14, 0x12, s_Txt_Diary_InitGraphics_5);
    } else if (g_GameData->language == 5) {
        if (GameFlag_Test(0x76A)) {
            printer.Draw(0xE, 0xC, s_Txt_Diary_InitGraphics_ES);
        } else {
            printer.Draw(8, 0xC, s_Txt_Diary_InitGraphics_1_ES);
            printer.Draw(0x14, 0xC, s_Txt_Diary_InitGraphics_ES);
        }
        printer.Draw(8, 0x12, s_Txt_Diary_InitGraphics_4);
        printer.Draw(0x14, 0x12, s_Txt_Diary_InitGraphics_5);
    } else if (g_GameData->language == 1) {
        if (GameFlag_Test(0x76A)) {
            printer.Draw(0xE, 0xC, s_Txt_Diary_InitGraphics_EN);
        } else {
            printer.Draw(8, 0xC, s_Txt_Diary_InitGraphics_1_EN);
            printer.Draw(0x14, 0xC, s_Txt_Diary_InitGraphics_EN);
        }
        printer.Draw(8, 0x12, s_Txt_Diary_InitGraphics_6);
        printer.Draw(0x14, 0x12, s_Txt_Diary_InitGraphics_7);
    }
    size = glyphs.Arr()->Size();
    DC_FlushRange(&glyphs.Arr()->At(0), size);
    size = glyphs.Arr()->Size();
    GXS_LoadBG0Char(&glyphs.Arr()->At(0), s_Diary_InitGraphics_0 << 5, size);
    glyphs.Destroy();
    BgChar_LoadSolid(GXS_LoadBG1Char, s_Diary_InitGraphics_1, 1, 0xB);
    FillZero(self->screen.arr);
    if (g_GameData->language == 1) {
        FillBlank(self->buf2CF0.arr);
        FillZero(self->buf2D1C.arr);
        FillBlank(self->buf2C70[0].arr);
        FillZero(self->buf2C70[1].arr);
        FillBlank(self->buf2C70[2].arr);
        FillZero(self->buf2C70[3].arr);
    } else if (g_GameData->language == 2) {
        FillBlank(self->buf2E18[0].arr);
        FillZero(self->buf2E18[1].arr);
        FillBlank(self->buf2D48.arr);
        FillZero(self->buf2D84.arr);
        FillBlank(self->buf2DC0.arr);
        FillZero(self->buf2DEC.arr);
    } else if (g_GameData->language == 3) {
        FillBlank(self->buf2F30.arr);
        FillZero(self->buf2F68.arr);
        FillBlank(self->buf2E18[2].arr);
        FillZero(self->buf2E18[3].arr);
        FillBlank(self->buf2EE8.arr);
        FillZero(self->buf2F0C.arr);
    } else if (g_GameData->language == 4) {
        FillBlank(self->buf3038.arr);
        FillZero(self->buf3068.arr);
        FillBlank(self->buf2FA0.arr);
        FillZero(self->buf2FC4.arr);
        FillBlank(self->buf2FE8.arr);
        FillZero(self->buf3010.arr);
    } else if (g_GameData->language == 5) {
        FillBlank(self->buf3140.arr);
        FillZero(self->buf3170.arr);
        FillBlank(self->buf3098.arr);
        FillZero(self->buf30C4.arr);
        FillBlank(self->buf30F0.arr);
        FillZero(self->buf3118.arr);
    } else {
        FillBlank(self->buf31A0.arr);
        FillZero(self->buf31C8.arr);
    }
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 2;
    G2x_SetBlendAlpha_(REG_DB_BLDCNT_ADDR, 2, 1, 10, 5);
}

/* Constructor */
// 0x02011a58
DiaryState *Diary_Construct(DiaryState *self, StateMachine *owner) {
    MenuTabState_Construct(self, owner, 1, 0);
    self->vtable = vtbl_Diary;
    self->unk2584 = 0;
    self->unk2588 = 0;
    self->unk258C = 2;
    self->unk2590 = 0;
    self->unk2594 = 2;
    SCREEN_CONSTRUCT(self->screen);
    U16BUF_CONSTRUCT(self->buf2BF8, 22, 11, 2);
    U16BUF_CONSTRUCT(self->buf2C34, 22, 11, 2);
    U16BUF_CONSTRUCT(self->buf2C70[0], 8, 4, 2);
    U16BUF_CONSTRUCT(self->buf2C70[1], 8, 4, 2);
    U16BUF_CONSTRUCT(self->buf2C70[2], 8, 4, 2);
    U16BUF_CONSTRUCT(self->buf2C70[3], 8, 4, 2);
    U16BUF_CONSTRUCT(self->buf2CF0, 14, 7, 2);
    U16BUF_CONSTRUCT(self->buf2D1C, 14, 7, 2);
    U16BUF_CONSTRUCT(self->buf2D48, 22, 11, 2);
    U16BUF_CONSTRUCT(self->buf2D84, 22, 11, 2);
    U16BUF_CONSTRUCT(self->buf2DC0, 14, 7, 2);
    U16BUF_CONSTRUCT(self->buf2DEC, 14, 7, 2);
    U16BUF_CONSTRUCT(self->buf2E18[0], 18, 9, 2);
    U16BUF_CONSTRUCT(self->buf2E18[1], 18, 9, 2);
    U16BUF_CONSTRUCT(self->buf2E18[2], 18, 9, 2);
    U16BUF_CONSTRUCT(self->buf2E18[3], 18, 9, 2);
    U16BUF_CONSTRUCT(self->buf2EE8, 10, 5, 2);
    U16BUF_CONSTRUCT(self->buf2F0C, 10, 5, 2);
    U16BUF_CONSTRUCT(self->buf2F30, 20, 10, 2);
    U16BUF_CONSTRUCT(self->buf2F68, 20, 10, 2);
    U16BUF_CONSTRUCT(self->buf2FA0, 10, 5, 2);
    U16BUF_CONSTRUCT(self->buf2FC4, 10, 5, 2);
    U16BUF_CONSTRUCT(self->buf2FE8, 12, 6, 2);
    U16BUF_CONSTRUCT(self->buf3010, 12, 6, 2);
    U16BUF_CONSTRUCT(self->buf3038, 16, 8, 2);
    U16BUF_CONSTRUCT(self->buf3068, 16, 8, 2);
    U16BUF_CONSTRUCT(self->buf3098, 14, 7, 2);
    U16BUF_CONSTRUCT(self->buf30C4, 14, 7, 2);
    U16BUF_CONSTRUCT(self->buf30F0, 12, 6, 2);
    U16BUF_CONSTRUCT(self->buf3118, 12, 6, 2);
    U16BUF_CONSTRUCT(self->buf3140, 16, 8, 2);
    U16BUF_CONSTRUCT(self->buf3170, 16, 8, 2);
    U16BUF_CONSTRUCT(self->buf31A0, 12, 6, 2);
    U16BUF_CONSTRUCT(self->buf31C8, 12, 6, 2);
    Diary_InitGraphics(self);
    StateMachine_Post(self->owner, 8, (u32)s_EmptyString, 0, 0, 0);
    Save_ReadSlotInfos(self->slots);
    Fade_Start(1, 1, 0);
    return self;
}

/* U16Buf<16> D1 */
// 0x02012408
U16Buf<16> *_ZN2vt8U16Buf16D1Ev(U16Buf<16> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* U16Buf<12> D1 */
// 0x02012428
U16Buf<12> *_ZN2vt8U16Buf12D1Ev(U16Buf<12> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* U16Buf<20> D1 */
// 0x02012448
U16Buf<20> *_ZN2vt8U16Buf20D1Ev(U16Buf<20> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* U16Buf<10> D1 */
// 0x02012468
U16Buf<10> *_ZN2vt8U16Buf10D1Ev(U16Buf<10> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* U16Buf<18> D1 */
// 0x02012488
U16Buf<18> *_ZN2vt8U16Buf18D1Ev(U16Buf<18> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* U16Buf<14> D1 */
// 0x020124a8
U16Buf<14> *_ZN2vt8U16Buf14D1Ev(U16Buf<14> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* U16Buf<8> D1 */
// 0x020124c8
U16Buf<8> *_ZN2vt7U16Buf8D1Ev(U16Buf<8> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* U16Buf<22> D1 */
// 0x020124e8
U16Buf<22> *_ZN2vt8U16Buf22D1Ev(U16Buf<22> *self) {
    IArrayU16_DtorBody(&self->arr);
    SizeBase_Dtor(self);
    return self;
}

/* D1 */
// 0x02012508
DiaryState *Diary_Dtor(DiaryState *self) {
    U16BUF_DESTROY(self->buf31C8);
    U16BUF_DESTROY(self->buf31A0);
    U16BUF_DESTROY(self->buf3170);
    U16BUF_DESTROY(self->buf3140);
    U16BUF_DESTROY(self->buf3118);
    U16BUF_DESTROY(self->buf30F0);
    U16BUF_DESTROY(self->buf30C4);
    U16BUF_DESTROY(self->buf3098);
    U16BUF_DESTROY(self->buf3068);
    U16BUF_DESTROY(self->buf3038);
    U16BUF_DESTROY(self->buf3010);
    U16BUF_DESTROY(self->buf2FE8);
    U16BUF_DESTROY(self->buf2FC4);
    U16BUF_DESTROY(self->buf2FA0);
    U16BUF_DESTROY(self->buf2F68);
    U16BUF_DESTROY(self->buf2F30);
    U16BUF_DESTROY(self->buf2F0C);
    U16BUF_DESTROY(self->buf2EE8);
    U16BUF_DESTROY(self->buf2E18[3]);
    U16BUF_DESTROY(self->buf2E18[2]);
    U16BUF_DESTROY(self->buf2E18[1]);
    U16BUF_DESTROY(self->buf2E18[0]);
    U16BUF_DESTROY(self->buf2DEC);
    U16BUF_DESTROY(self->buf2DC0);
    U16BUF_DESTROY(self->buf2D84);
    U16BUF_DESTROY(self->buf2D48);
    U16BUF_DESTROY(self->buf2D1C);
    U16BUF_DESTROY(self->buf2CF0);
    U16BUF_DESTROY(self->buf2C70[3]);
    U16BUF_DESTROY(self->buf2C70[2]);
    U16BUF_DESTROY(self->buf2C70[1]);
    U16BUF_DESTROY(self->buf2C70[0]);
    U16BUF_DESTROY(self->buf2C34);
    U16BUF_DESTROY(self->buf2BF8);
    U16BUF_DESTROY(self->screen);
    MenuTabState_DtorBody(self);
    return self;
}

/* D0 */
// 0x02012854
DiaryState *Diary_DeletingDtor(DiaryState *self) {
    U16BUF_DESTROY(self->buf31C8);
    U16BUF_DESTROY(self->buf31A0);
    U16BUF_DESTROY(self->buf3170);
    U16BUF_DESTROY(self->buf3140);
    U16BUF_DESTROY(self->buf3118);
    U16BUF_DESTROY(self->buf30F0);
    U16BUF_DESTROY(self->buf30C4);
    U16BUF_DESTROY(self->buf3098);
    U16BUF_DESTROY(self->buf3068);
    U16BUF_DESTROY(self->buf3038);
    U16BUF_DESTROY(self->buf3010);
    U16BUF_DESTROY(self->buf2FE8);
    U16BUF_DESTROY(self->buf2FC4);
    U16BUF_DESTROY(self->buf2FA0);
    U16BUF_DESTROY(self->buf2F68);
    U16BUF_DESTROY(self->buf2F30);
    U16BUF_DESTROY(self->buf2F0C);
    U16BUF_DESTROY(self->buf2EE8);
    U16BUF_DESTROY(self->buf2E18[3]);
    U16BUF_DESTROY(self->buf2E18[2]);
    U16BUF_DESTROY(self->buf2E18[1]);
    U16BUF_DESTROY(self->buf2E18[0]);
    U16BUF_DESTROY(self->buf2DEC);
    U16BUF_DESTROY(self->buf2DC0);
    U16BUF_DESTROY(self->buf2D84);
    U16BUF_DESTROY(self->buf2D48);
    U16BUF_DESTROY(self->buf2D1C);
    U16BUF_DESTROY(self->buf2CF0);
    U16BUF_DESTROY(self->buf2C70[3]);
    U16BUF_DESTROY(self->buf2C70[2]);
    U16BUF_DESTROY(self->buf2C70[1]);
    U16BUF_DESTROY(self->buf2C70[0]);
    U16BUF_DESTROY(self->buf2C34);
    U16BUF_DESTROY(self->buf2BF8);
    U16BUF_DESTROY(self->screen);
    MenuTabState_DtorBody(self);
    _ZdlPv(self);
    return self;
}


}  // extern "C"
/*
 * Diary_Update (0x02012BA8) - MATCH (helper GD). Needs typed declarations of MenuTabState_Update / Save_IsSlotEmpty / Sound_PlaySeq /
 * ScriptRunner_IsRunning / OS_GetOwnerInfo / s_Diary_PostCancel_0 / s_Diary_PostCancel_1 / s_Diary_PostCancel_2 /
 * s_Diary_PostCancel_5 / the touch globals g_TouchFlags / 9c / a0, the GameScene fields runner /
 * runnerContext / player / unkC8C, #include "game/TouchRect.h" + "game/UiScreenMsg.h", drop the
 * `void InRange_U16(void);` and `extern char vtbl_TouchRect[];` baseline lines; the .data objects
 * 0x02176170 .. 0x0217628C are defined below (before this function, so that they are addressed
 * section-relative) instead of dp_def's `u32 s_Diary_SetSaveHeaderText_0[]` and `void *s_Diary_DeletingDtor_0[]`
 * (s_Diary_DeletingDtor_0 is now the 4-byte object at 0x02176270, the TouchRect vtable copy at 0x02176274
 * a separate static); dmatch: .data and .rodata MATCH.
 */

/* NitroSDK OSOwnerInfo (0x50 bytes). */
struct DiaryOwnerInfo {
    u8 language;   /* 0x00 */
    u8 unk1[0x4F];
};

/* The player at scene+0x5C4 (vtable slot 6: MovingEntity_HideIcon). */
class DiaryPlayer {
public:
    virtual ~DiaryPlayer();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
    virtual void vfunc14();
    virtual void vfunc18();

    u8 unk4[0x38];      /* 0x004 */
    int unk3C;          /* 0x03C */
    u8 unk40[0x2FD];    /* 0x040 */
    u8 unk33D;          /* 0x33D */
    u8 unk33E[0x307];   /* 0x33E */
    u8 unk645;          /* 0x645: action */
};

#define DIARY_PLAYER(scene) ((DiaryPlayer *)(scene)->player)
#define DIARY_FREE(scene) (DIARY_PLAYER(scene)->unk33D == 0 ? TRUE : FALSE)

/*
 * Touch rectangles of the labels {x, y, w, h} (u16), per language 1..5 / other: Save, Load
 * (centred, only Load shown while flag 0x76A is set), Load, Diary 1, Diary 2; .data + 0x14 ..
 * 0x104, read as TouchRect(x, y, w, h) temporaries.
 * They are defined here, before Diary_Update, as TU objects: mwcc then addresses all of them from
 * the section start (one pool word `.data` = s_Diary_SetSaveHeaderText_0, `.data+0x100` = s_Diary_DeletingDtor_0 for the
 * offsets >= 0x100), and each access keeps its own object for the scheduler's alias test. That test
 * (Alias.c FUN_00559450) treats a load at in-object offset o of an object of declared size S as
 * "may alias everything" when about S < 2 * o + 2..5 (the [W] `2 * offset + 4` rule): the ROM loads
 * x before the vptr store (x in bounds) and y, w, h after the preceding stores (out of bounds), which
 * only objects of 4 bytes with x at 0 or 12 bytes with x at 4 give - hence the alternating 4 / 12
 * byte objects (w, h read past the end of their object); the last rectangle's w, h come from the
 * 4-byte object at .data + 0x100 (w in bounds: the ROM loads it before the y store).
 */
struct DiaryRectA { u16 v[2]; };  /* 4 bytes: x, y (w, h read past its end) */
struct DiaryRectB { u16 v[6]; };  /* 12 bytes: w, h of the previous rect, then x, y, w, h */
/* .data + 0x00: the DiaryData words (first object of the section; the other functions see
   it as `extern const DiaryData s_Diary_SetSaveHeaderText_0`). */
namespace dr_def {
extern "C" u32 s_Diary_SetSaveHeaderText_0[] = {0x0, 0xffff, 0x0, 0x2};
}
static DiaryRectB dr_b0 = {{0x4, 0x0, 0x40, 0x60, 0x20, 0x10}};
static DiaryRectA dr_a1 = {{0x74, 0x60}};
static DiaryRectB dr_b1 = {{0x20, 0x10, 0xa0, 0x60, 0x20, 0x10}};
static DiaryRectA dr_a2 = {{0x40, 0x90}};
static DiaryRectB dr_b2 = {{0x38, 0x10, 0xa0, 0x90, 0x38, 0x10}};
static DiaryRectA dr_a3 = {{0x40, 0x60}};
static DiaryRectB dr_b3 = {{0x58, 0x10, 0x74, 0x60, 0x38, 0x10}};
static DiaryRectA dr_a4 = {{0xa0, 0x60}};
static DiaryRectB dr_b4 = {{0x38, 0x10, 0x40, 0x90, 0x48, 0x10}};
static DiaryRectA dr_a5 = {{0xa0, 0x90}};
static DiaryRectB dr_b5 = {{0x48, 0x10, 0x40, 0x60, 0x48, 0x10}};
static DiaryRectA dr_a6 = {{0x74, 0x60}};
static DiaryRectB dr_b6 = {{0x28, 0x10, 0xa0, 0x60, 0x28, 0x10}};
static DiaryRectA dr_a7 = {{0x40, 0x90}};
static DiaryRectB dr_b7 = {{0x50, 0x10, 0xa0, 0x90, 0x50, 0x10}};
static DiaryRectA dr_a8 = {{0x40, 0x60}};
static DiaryRectB dr_b8 = {{0x28, 0x10, 0x74, 0x60, 0x30, 0x10}};
static DiaryRectA dr_a9 = {{0xa0, 0x60}};
static DiaryRectB dr_b9 = {{0x30, 0x10, 0x40, 0x90, 0x40, 0x10}};
static DiaryRectA dr_a10 = {{0xa0, 0x90}};
static DiaryRectB dr_b10 = {{0x40, 0x10, 0x40, 0x60, 0x38, 0x10}};
static DiaryRectA dr_a11 = {{0x74, 0x60}};
static DiaryRectB dr_b11 = {{0x30, 0x10, 0xa0, 0x60, 0x30, 0x10}};
static DiaryRectA dr_a12 = {{0x40, 0x90}};
static DiaryRectB dr_b12 = {{0x40, 0x10, 0xa0, 0x90, 0x40, 0x10}};
static DiaryRectA dr_a13 = {{0x40, 0x60}};
static DiaryRectB dr_b13 = {{0x30, 0x10, 0x74, 0x60, 0x30, 0x10}};
static DiaryRectA dr_a14 = {{0xa0, 0x60}};
static DiaryRectB dr_b14 = {{0x30, 0x10, 0x40, 0x90, 0x30, 0x10}};
static DiaryRectA dr_a15 = {{0xa0, 0x90}};
/* .data + 0x100: the next object (w, h of the last rectangle, then the TouchRect vtable copy). */
namespace dr_def {
extern "C" {
void TouchRect_Dtor(void);
void TouchRect_DeletingDtor(void);
DiaryRectA s_Diary_DeletingDtor_0[] = {{{0x30, 0x10}}};
static void *dr_vt274[] = {NULL, NULL, (void *)TouchRect_Dtor, (void *)TouchRect_DeletingDtor, NULL, NULL};
}
}
#define DIARY_RECT(li, k) DIARY_RECT_##li##_##k
#define DIARY_RECT_0_0 TouchRect(dr_b0.v[2], dr_b0.v[3], dr_b0.v[4], dr_b0.v[5])
#define DIARY_RECT_0_1 TouchRect(dr_a1.v[0], dr_a1.v[1], dr_a1.v[2], dr_a1.v[3])
#define DIARY_RECT_0_2 TouchRect(dr_b1.v[2], dr_b1.v[3], dr_b1.v[4], dr_b1.v[5])
#define DIARY_RECT_0_3 TouchRect(dr_a2.v[0], dr_a2.v[1], dr_a2.v[2], dr_a2.v[3])
#define DIARY_RECT_0_4 TouchRect(dr_b2.v[2], dr_b2.v[3], dr_b2.v[4], dr_b2.v[5])
#define DIARY_RECT_1_0 TouchRect(dr_a3.v[0], dr_a3.v[1], dr_a3.v[2], dr_a3.v[3])
#define DIARY_RECT_1_1 TouchRect(dr_b3.v[2], dr_b3.v[3], dr_b3.v[4], dr_b3.v[5])
#define DIARY_RECT_1_2 TouchRect(dr_a4.v[0], dr_a4.v[1], dr_a4.v[2], dr_a4.v[3])
#define DIARY_RECT_1_3 TouchRect(dr_b4.v[2], dr_b4.v[3], dr_b4.v[4], dr_b4.v[5])
#define DIARY_RECT_1_4 TouchRect(dr_a5.v[0], dr_a5.v[1], dr_a5.v[2], dr_a5.v[3])
#define DIARY_RECT_2_0 TouchRect(dr_b5.v[2], dr_b5.v[3], dr_b5.v[4], dr_b5.v[5])
#define DIARY_RECT_2_1 TouchRect(dr_a6.v[0], dr_a6.v[1], dr_a6.v[2], dr_a6.v[3])
#define DIARY_RECT_2_2 TouchRect(dr_b6.v[2], dr_b6.v[3], dr_b6.v[4], dr_b6.v[5])
#define DIARY_RECT_2_3 TouchRect(dr_a7.v[0], dr_a7.v[1], dr_a7.v[2], dr_a7.v[3])
#define DIARY_RECT_2_4 TouchRect(dr_b7.v[2], dr_b7.v[3], dr_b7.v[4], dr_b7.v[5])
#define DIARY_RECT_3_0 TouchRect(dr_a8.v[0], dr_a8.v[1], dr_a8.v[2], dr_a8.v[3])
#define DIARY_RECT_3_1 TouchRect(dr_b8.v[2], dr_b8.v[3], dr_b8.v[4], dr_b8.v[5])
#define DIARY_RECT_3_2 TouchRect(dr_a9.v[0], dr_a9.v[1], dr_a9.v[2], dr_a9.v[3])
#define DIARY_RECT_3_3 TouchRect(dr_b9.v[2], dr_b9.v[3], dr_b9.v[4], dr_b9.v[5])
#define DIARY_RECT_3_4 TouchRect(dr_a10.v[0], dr_a10.v[1], dr_a10.v[2], dr_a10.v[3])
#define DIARY_RECT_4_0 TouchRect(dr_b10.v[2], dr_b10.v[3], dr_b10.v[4], dr_b10.v[5])
#define DIARY_RECT_4_1 TouchRect(dr_a11.v[0], dr_a11.v[1], dr_a11.v[2], dr_a11.v[3])
#define DIARY_RECT_4_2 TouchRect(dr_b11.v[2], dr_b11.v[3], dr_b11.v[4], dr_b11.v[5])
#define DIARY_RECT_4_3 TouchRect(dr_a12.v[0], dr_a12.v[1], dr_a12.v[2], dr_a12.v[3])
#define DIARY_RECT_4_4 TouchRect(dr_b12.v[2], dr_b12.v[3], dr_b12.v[4], dr_b12.v[5])
#define DIARY_RECT_5_0 TouchRect(dr_a13.v[0], dr_a13.v[1], dr_a13.v[2], dr_a13.v[3])
#define DIARY_RECT_5_1 TouchRect(dr_b13.v[2], dr_b13.v[3], dr_b13.v[4], dr_b13.v[5])
#define DIARY_RECT_5_2 TouchRect(dr_a14.v[0], dr_a14.v[1], dr_a14.v[2], dr_a14.v[3])
#define DIARY_RECT_5_3 TouchRect(dr_b14.v[2], dr_b14.v[3], dr_b14.v[4], dr_b14.v[5])
#define DIARY_RECT_5_4 TouchRect(dr_a15.v[0], dr_a15.v[1], dr_def::s_Diary_DeletingDtor_0[0].v[0], dr_def::s_Diary_DeletingDtor_0[0].v[1])
#define DIARY_HIT(li, k) DIARY_RECT(li, k).Contains(g_TouchX, g_TouchY)

/* Touch test of one language: selects Save / Load (unk2590) or Diary 1 / 2 (unk2588). `sel` is a
   block local of each language (one function-level `sel` puts it in r5 before scene/self: its
   node then interferes with all six language blocks and is coloured before the parameters). */
#define DIARY_TOUCH(li)                                                            \
    BOOL sel = FALSE;                                                              \
    if (!GameFlag_Test(0x76A)) {                                                   \
        if (DIARY_HIT(li, 0)) {                                                    \
            sel = TRUE;                                                            \
        }                                                                          \
    }                                                                              \
    if (sel) {                                                                     \
        self->unk2590 = 1;                                                         \
    } else {                                                                       \
        BOOL hit;                                                                  \
        if (GameFlag_Test(0x76A)) {                                                \
            hit = DIARY_HIT(li, 1);                                                \
        } else {                                                                   \
            hit = DIARY_HIT(li, 2);                                                \
        }                                                                          \
        if (hit) {                                                                 \
            self->unk2590 = 2;                                                     \
        } else if (DIARY_HIT(li, 3)) {                                             \
            self->unk2588 = 1;                                                     \
        } else if (DIARY_HIT(li, 4)) {                                             \
            self->unk2588 = 2;                                                     \
        } else {                                                                   \
            self->unk2588 = 0;                                                     \
            self->unk2590 = 0;                                                     \
            Diary_PostCancel(self);        \
            return ret;                                                            \
        }                                                                          \
    }

#define DIARY_LANG() (g_GameData->language)

/* Message 10 of the load path (constant texts): the state_messages.md [N2] form (t3 in an early
   2-use local stored after the vptr/type); the save path's table-texts menu (DIARY_MENU) uses the
   plain game/UiScreenMsg.h StateMachine_PostMenu4. */
struct DiaryMenuMsg {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 10 */
    u32 unk0;      /* 0x08: WindowMode4Data */
    u32 unk4;      /* 0x0C */
    U32x4 unk8;    /* 0x10 */
    u32 unk18;     /* 0x20 */
    u8 pad24[4];

    DiaryMenuMsg(const WindowMode4Data &tmpl, const char *t1, const char *t2, const char *t3, u32 flag) {
        WindowMode4Data d = tmpl;
        u32 x = (u32)t3;
        d.unk8.w[0] = (u32)t2;
        d.unk0 = (u32)t1;
        vtable = vtbl_StateMsg;
        type = 10;
        d.unk8.w[1] = x;
        d.unk8.w[1] = (int)x;
        d.unk18 = flag;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk8 = d.unk8;
        unk18 = d.unk18;
    }
};

static inline int Diary_PostMenu4(StateMachine *sm, const WindowMode4Data &tmpl, const char *t1,
                                  const char *t2, const char *t3, u32 flag) {
    DiaryMenuMsg msg(tmpl, t1, t2, t3, flag);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

/* Text post at the depth of the plain posts (explicit 2-use local, state_messages.md). */
#define POST_TEXT(t)                                                               \
    do {                                                                           \
        u32 text_ = (u32)(t);                                                      \
        StateMachine_Post(self->owner, 8, text_, 0, 0, 0);                         \
    } while (0)

/* The "cancelled" text (one inline level deeper than the other posts: its slots are below them). */
static inline void Diary_PostCancel(DiaryState *self) {
    StateMachine_Post(self->owner, 8, (u32)s_EmptyString, 0, 0, 0);
}

/* Loads the slot (Save_LoadSlot) and shows the result. */
#define DIARY_DO_LOAD(s)                                                           \
    StateMachine_Post(self->owner, 8,                                              \
                      (u32)(Save_LoadSlot(s) ? s_Diary_PostCancel_3[DIARY_LANG() * 2 - 2]  \
                                             : s_Diary_PostCancel_3[DIARY_LANG() * 2 - 1]), \
                      0, 0, 0)

/* The confirmation menu (message 10, texts of the language). */
#define DIARY_MENU() \
    StateMachine_PostMenu4(self->owner, s_Diary_PostCancel_1, s_Diary_PostCancel_5[DIARY_LANG() * 3 - 3], \
                    s_Diary_PostCancel_5[DIARY_LANG() * 3 - 2], s_Diary_PostCancel_5[DIARY_LANG() * 3 - 1], 1)

/* Load (unk2590 == 2) of one language. */
#define DIARY_LOAD(busy, other, m1, m2, m3)                                        \
    if (Save_IsSlotEmpty(slot)) {                                                     \
        BOOL s = self->unk2588 != 1;                                               \
        if (!Save_ReadHeader()) {                                                    \
            scene->unkC8A = 1;                                                     \
            DIARY_DO_LOAD(s);                                                      \
        } else {                                                                   \
            POST_TEXT(busy);                     \
        }                                                                          \
    } else if (((self->unk2588 == 1 && self->slots[0].language != info.language) || \
                (self->unk2588 == 2 && self->slots[1].language != info.language)) && \
               info.language != 0) {                                               \
        POST_TEXT(other);                        \
    } else {                                                                       \
        BOOL s = self->unk2588 != 1;                                               \
        if (!Save_ReadHeader()) {                                                    \
            scene->unkC8A = 1;                                                     \
            DIARY_DO_LOAD(s);                                                      \
        } else {                                                                   \
            Diary_PostMenu4(self->owner, s_Diary_PostCancel_1, m1, m2, m3, 1);     \
            self->unk2584 = 1;                                                     \
        }                                                                          \
    }

/* Save / load from the save path, results with separate posts. */
#define DIARY_SAVE_DO(s, fn, tbl)                                                  \
    if (fn(s)) {                                                                   \
        StateMachine_Post(self->owner, 8, (u32)tbl[DIARY_LANG() * 2 - 2], 0, 0, 0); \
    } else {                                                                       \
        StateMachine_Post(self->owner, 8, (u32)tbl[DIARY_LANG() * 2 - 1], 0, 0, 0); \
        scene->unkC8A = 1;                                                         \
    }

#define DIARY_SAVE()                                                               \
    if (scene->runnerContext == 0 && !ScriptRunner_IsRunning(scene->runner) &&              \
        (DIARY_PLAYER(scene)->unk645 == 0 || DIARY_PLAYER(scene)->unk3C == 0x19 ||  \
         DIARY_PLAYER(scene)->unk3C == 0x29 || DIARY_PLAYER(scene)->unk645 == 0x20) && \
        scene->unkC8C != 1) {                                                      \
        if (Save_IsSlotEmpty(slot)) {                                                 \
            BOOL s = self->unk2588 != 1;                                           \
            if (self->unk2590 == 2) {                                              \
                if (!Save_ReadHeader()) {                                            \
                    scene->unkC8A = 1;                                             \
                    DIARY_SAVE_DO(s, Save_LoadSlot, s_Diary_PostCancel_3);                \
                } else {                                                           \
                    StateMachine_Post(self->owner, 8, (u32)s_Diary_PostCancel_0[DIARY_LANG() - 1], 0, 1, 0); \
                }                                                                  \
            } else if (self->unk2590 == 1) {                                       \
                if (!Save_ReadHeader()) {                                            \
                    scene->unkC8A = 1;                                             \
                    DIARY_SAVE_DO(s, Save_WriteSlot, s_Diary_PostCancel_4);                \
                } else {                                                           \
                    StateMachine_Post(self->owner, 8, (u32)s_Diary_PostCancel_0[DIARY_LANG() - 1], 0, 1, 0); \
                }                                                                  \
            } else {                                                               \
                StateMachine_Post(self->owner, 8, (u32)s_Diary_PostCancel_0[DIARY_LANG() - 1], 0, 1, 0); \
            }                                                                      \
            self->unk2584 = 2;                                                     \
            scene->unk38F5 = 1;                                                    \
        } else {                                                                   \
            BOOL s = self->unk2588 != 1;                                           \
            if (self->unk2590 == 2) {                                              \
                if (!Save_ReadHeader()) {                                            \
                    scene->unkC8A = 1;                                             \
                    DIARY_SAVE_DO(s, Save_LoadSlot, s_Diary_PostCancel_3);                \
                } else {                                                           \
                    DIARY_MENU();                                                  \
                    self->unk2584 = 1;                                             \
                }                                                                  \
            } else if (self->unk2590 == 1) {                                       \
                if (!Save_ReadHeader()) {                                            \
                    scene->unkC8A = 1;                                             \
                    DIARY_SAVE_DO(s, Save_WriteSlot, s_Diary_PostCancel_4);                \
                } else {                                                           \
                    DIARY_MENU();                                                  \
                    self->unk2584 = 1;                                             \
                }                                                                  \
            } else {                                                               \
                DIARY_MENU();                                                      \
                self->unk2584 = 1;                                                 \
            }                                                                      \
        }                                                                          \
    } else {                                                                       \
        StateMachine_Post(self->owner, 8,                                          \
                          (u32)(scene->runnerContext != 0 ? s_Diary_PostCancel_2[DIARY_LANG() * 2 - 2] \
                                                          : s_Diary_PostCancel_2[DIARY_LANG() * 2 - 1]), \
                          0, 0, 0);                                                \
    }

/*
 * Update: touching Save / Load / Diary 1 / Diary 2 (per-language rectangles) selects them; with
 * both chosen, a load asks for confirmation (message 10) or loads at once, a save checks that the
 * player is free and saves / asks for confirmation; an empty slot gets a new diary. State 1
 * waits for the menu answer, states 2..5 count up to the save / load of Diary_PostVBlank (6).
 */

// 0x02012ba8
extern "C" int Diary_Update(DiaryState *self, GameScene *scene) {
    int ret = MenuTabState_Update(self, scene);
    if (!Fade_IsActive(0) && !Fade_IsActive(1) && !ScriptRunner_IsRunning(scene->runner) &&
        DIARY_FREE(scene) == TRUE && scene->unkC8A == 0) {
        GameFlag_Test(0x76A);
        if (ret == 0) {
            switch (self->unk2584) {
            case 0:
                if (g_TouchFlags & 8) {
                    if (g_GameData->language == 1) {
                        DIARY_TOUCH(0);
                    } else if (g_GameData->language == 2) {
                        DIARY_TOUCH(1);
                    } else if (g_GameData->language == 3) {
                        DIARY_TOUCH(2);
                    } else if (g_GameData->language == 4) {
                        DIARY_TOUCH(3);
                    } else if (g_GameData->language == 5) {
                        DIARY_TOUCH(4);
                    } else {
                        DIARY_TOUCH(5);
                    }
                    if (self->unk2590 != self->unk2594 || self->unk2588 != self->unk258C) {
                        Sound_PlaySeq(0x6d, 2);
                        if (self->unk2588 == 0) {
                            return ret;
                        }
                        SaveHeader *slot = self->unk2588 == 1 ? &self->slots[0] : &self->slots[1];
                        switch (self->unk2590) {
                        case 2: {
                            DiaryOwnerInfo info;
                            OS_GetOwnerInfo(&info);
                            DIARY_PLAYER(scene)->vfunc18();
                            if (scene->unkC8C != 1) {
                                if (g_GameData->language == 2) {
                                    DIARY_LOAD(s_Txt_Diary_PostCancel_2_FR, s_Txt_Diary_PostCancel_3_FR, s_Txt_Diary_PostCancel_4_FR, s_Txt_Diary_PostCancel_FR, s_Txt_Diary_PostCancel_1_FR);
                                } else if (g_GameData->language == 3) {
                                    DIARY_LOAD(s_Txt_Diary_PostCancel_2_DE, s_Txt_Diary_PostCancel_3_DE, s_Txt_Diary_PostCancel_4_DE, s_Txt_Diary_PostCancel_DE, s_Txt_Diary_PostCancel_1_DE);
                                } else if (g_GameData->language == 4) {
                                    DIARY_LOAD(s_Txt_Diary_PostCancel_3_IT, s_Txt_Diary_PostCancel_4_IT, s_Txt_Diary_PostCancel_5_IT, s_Txt_Diary_PostCancel_1_IT, s_Txt_Diary_PostCancel_IT);
                                } else if (g_GameData->language == 5) {
                                    DIARY_LOAD(s_Txt_Diary_PostCancel_2_ES, s_Txt_Diary_PostCancel_3_ES, s_Txt_Diary_PostCancel_4_ES, s_Txt_Diary_PostCancel_ES, s_Txt_Diary_PostCancel_IT);
                                } else if (g_GameData->language == 1) {
                                    DIARY_LOAD(s_Txt_Diary_PostCancel_2_EN, s_Txt_Diary_PostCancel_3_EN, s_Txt_Diary_PostCancel_4_EN, s_Txt_Diary_PostCancel_EN, s_Txt_Diary_PostCancel_IT);
                                }
                                return 1;
                            }
                            break;
                        }
                        case 1:
                            DIARY_SAVE();
                            return 1;
                        default:
                            if (Save_IsSlotEmpty(slot)) {
                                Diary_PostCancel(self);
                            } else {
                                Diary_SetSaveHeaderText(slot);
                                if (g_GameData->language == 2) {
                                    POST_TEXT(s_Txt_Diary_PostCancel_5_FR);
                                } else if (g_GameData->language == 3) {
                                    POST_TEXT(s_Txt_Diary_PostCancel_5_DE);
                                } else if (g_GameData->language == 4) {
                                    POST_TEXT(s_Txt_Diary_PostCancel_6_IT);
                                } else if (g_GameData->language == 5) {
                                    POST_TEXT(s_Txt_Diary_PostCancel_5_ES);
                                } else if (g_GameData->language == 1) {
                                    POST_TEXT(s_Txt_Diary_PostCancel_5_EN);
                                }
                            }
                            break;
                        }
                    }
                }
                break;
            case 1:
                if (StateMachine_Post(self->owner, 2) == 0) {
                    self->unk2581 = 0;
                    if (g_GameData->language == 2) {
                        StateMachine_Post(self->owner, 8, (u32)(self->unk2590 == 2 ? s_Txt_Diary_PostCancel_6_FR : s_Txt_Diary_PostCancel_7_FR), 0, 1, 0);
                    } else if (g_GameData->language == 3) {
                        StateMachine_Post(self->owner, 8, (u32)(self->unk2590 == 2 ? s_Txt_Diary_PostCancel_6_DE : s_Txt_Diary_PostCancel_7_DE), 0, 1, 0);
                    } else if (g_GameData->language == 4) {
                        StateMachine_Post(self->owner, 8, (u32)(self->unk2590 == 2 ? s_Txt_Diary_PostCancel_7_IT : s_Txt_Diary_PostCancel_2_IT), 0, 1, 0);
                    } else if (g_GameData->language == 5) {
                        StateMachine_Post(self->owner, 8, (u32)(self->unk2590 == 2 ? s_Txt_Diary_PostCancel_6_ES : s_Txt_Diary_PostCancel_1_ES), 0, 1, 0);
                    } else if (g_GameData->language == 1) {
                        StateMachine_Post(self->owner, 8, (u32)(self->unk2590 == 2 ? s_Txt_Diary_PostCancel_6_EN : s_Txt_Diary_PostCancel_1_EN), 0, 1, 0);
                    }
                    self->unk2584 = 2;
                    scene->unk38F5 = 1;
                    if (self->unk2590 == 2 && !GameFlag_Test(0x76A)) {
                        scene->unkC88 = 1;
                        Fade_Start(6, 1, 1);
                    }
                    if (self->unk2590 == 1) {
                        scene->unkC89 = 1;
                    }
                } else {
                    self->unk2584 = 0;
                    self->unk2588 = 0;
                    self->unk2590 = 0;
                    Diary_PostCancel(self);
                }
                return 1;
            case 2:
                self->unk2584 = 3;
                break;
            case 3:
                self->unk2584 = 4;
                break;
            case 4:
                self->unk2584 = 5;
                break;
            case 5:
                self->unk2584 = 6;
                break;
            }
        }
    }
    return ret;
}

extern "C" {

/*
 * Draw: updates the Save / Load labels (unk2590 = selected, unk2594 = drawn; 1 = Save at x 8,
 * 2 = Load at x 20; only Load at x 14 while flag 0x76A is set) and the Diary 1 / 2 labels
 * (unk2588 / unk258C) in the screen buffer.
 */
// 0x02016478
void Diary_Draw(DiaryState *self) {
    MenuTabState_Draw(self);
    if (!IsTrue(BottomWindow_GetMode(self->base))) {
        StateMachine_Post(self->owner, 8, (u32)s_EmptyString, 0, 0, 0);
    }
    if (!GameFlag_Test(0x76A)) {
        if (self->unk2590 != self->unk2594) {
            if (self->unk2590 != 0) {
                if (self->unk2590 == 1) {
                    if (g_GameData->language == 1) {
                        BLIT(self->buf2C70[0], self->unk2590, 0xC);
                    } else if (g_GameData->language == 2) {
                        BLIT(self->buf2D48, self->unk2590, 0xC);
                    } else if (g_GameData->language == 3) {
                        BLIT(self->buf2E18[2], self->unk2590, 0xC);
                    } else if (g_GameData->language == 4) {
                        BLIT(self->buf2FA0, self->unk2590, 0xC);
                    } else if (g_GameData->language == 5) {
                        BLIT(self->buf3098, self->unk2590, 0xC);
                    } else {
                        BLIT(self->buf31A0, self->unk2590, 0xC);
                    }
                }
                if (self->unk2590 == 2) {
                    if (g_GameData->language == 1) {
                        BLIT(self->buf2C70[2], self->unk2590, 0xC);
                    } else if (g_GameData->language == 2) {
                        BLIT(self->buf2DC0, self->unk2590, 0xC);
                    } else if (g_GameData->language == 3) {
                        BLIT(self->buf2EE8, self->unk2590, 0xC);
                    } else if (g_GameData->language == 4) {
                        BLIT(self->buf2FE8, self->unk2590, 0xC);
                    } else if (g_GameData->language == 5) {
                        BLIT(self->buf30F0, self->unk2590, 0xC);
                    } else {
                        BLIT(self->buf31A0, self->unk2590, 0xC);
                    }
                }
            }
            if (self->unk2594 != 0) {
                if (self->unk2594 == 1) {
                    if (g_GameData->language == 1) {
                        BLIT(self->buf2C70[1], self->unk2594, 0xC);
                    } else if (g_GameData->language == 2) {
                        BLIT(self->buf2D84, self->unk2594, 0xC);
                    } else if (g_GameData->language == 3) {
                        BLIT(self->buf2E18[3], self->unk2594, 0xC);
                    } else if (g_GameData->language == 4) {
                        BLIT(self->buf2FC4, self->unk2594, 0xC);
                    } else if (g_GameData->language == 5) {
                        BLIT(self->buf30C4, self->unk2594, 0xC);
                    } else {
                        BLIT(self->buf31C8, self->unk2594, 0xC);
                    }
                }
                if (self->unk2594 == 2) {
                    if (g_GameData->language == 1) {
                        BLIT(self->buf2C70[3], self->unk2594, 0xC);
                    } else if (g_GameData->language == 2) {
                        BLIT(self->buf2DEC, self->unk2594, 0xC);
                    } else if (g_GameData->language == 3) {
                        BLIT(self->buf2F0C, self->unk2594, 0xC);
                    } else if (g_GameData->language == 4) {
                        BLIT(self->buf3010, self->unk2594, 0xC);
                    } else if (g_GameData->language == 5) {
                        BLIT(self->buf3118, self->unk2594, 0xC);
                    } else {
                        BLIT(self->buf31C8, self->unk2594, 0xC);
                    }
                }
            }
        }
        if (self->unk2588 == self->unk258C) {
            return;
        }
        if (self->unk2588 != 0) {
            if (g_GameData->language == 1) {
                BLIT(self->buf2CF0, self->unk2588, 0x12);
            } else if (g_GameData->language == 2) {
                BLIT(self->buf2E18[0], self->unk2588, 0x12);
            } else if (g_GameData->language == 3) {
                BLIT(self->buf2F30, self->unk2588, 0x12);
            } else if (g_GameData->language == 4) {
                BLIT(self->buf3038, self->unk2588, 0x12);
            } else if (g_GameData->language == 5) {
                BLIT(self->buf3140, self->unk2588, 0x12);
            } else {
                BLIT(self->buf31A0, self->unk2588, 0x12);
            }
        }
        if (self->unk258C == 0) {
            return;
        }
        if (g_GameData->language == 1) {
            BLIT(self->buf2D1C, self->unk258C, 0x12);
        } else if (g_GameData->language == 2) {
            BLIT(self->buf2E18[1], self->unk258C, 0x12);
        } else if (g_GameData->language == 3) {
            BLIT(self->buf2F68, self->unk258C, 0x12);
        } else if (g_GameData->language == 4) {
            BLIT(self->buf3068, self->unk258C, 0x12);
        } else if (g_GameData->language == 5) {
            BLIT(self->buf3170, self->unk258C, 0x12);
        } else {
            BLIT(self->buf31C8, self->unk258C, 0x12);
        }
    } else {
        if (g_GameData->language == 1) {
            if (self->unk2590 != self->unk2594) {
                if (self->unk2590 != 0) {
                    BLIT_AT(self->buf2C70[2], 0xE, 0xC);
                }
                if (self->unk2594 != 0) {
                    BLIT_AT(self->buf2C70[3], 0xE, 0xC);
                }
            }
        } else if (g_GameData->language == 2) {
            if (self->unk2590 != self->unk2594) {
                if (self->unk2590 != 0) {
                    BLIT_AT(self->buf2DC0, 0xE, 0xC);
                }
                if (self->unk2594 != 0) {
                    BLIT_AT(self->buf2DEC, 0xE, 0xC);
                }
            }
        } else if (g_GameData->language == 3) {
            if (self->unk2590 != self->unk2594) {
                if (self->unk2590 != 0) {
                    BLIT_AT(self->buf2EE8, 0xE, 0xC);
                }
                if (self->unk2594 != 0) {
                    BLIT_AT(self->buf2F0C, 0xE, 0xC);
                }
            }
        } else if (g_GameData->language == 4) {
            if (self->unk2590 != self->unk2594) {
                if (self->unk2590 != 0) {
                    BLIT_AT(self->buf2FE8, 0xE, 0xC);
                }
                if (self->unk2594 != 0) {
                    BLIT_AT(self->buf3010, 0xE, 0xC);
                }
            }
        } else if (g_GameData->language == 5) {
            if (self->unk2590 != self->unk2594) {
                if (self->unk2590 != 0) {
                    BLIT_AT(self->buf30F0, 0xE, 0xC);
                }
                if (self->unk2594 != 0) {
                    BLIT_AT(self->buf3118, 0xE, 0xC);
                }
            }
        } else {
            if (self->unk2590 != self->unk2594) {
                if (self->unk2590 != 0) {
                    BLIT_AT(self->buf31A0, 0xE, 0xC);
                }
                if (self->unk2594 != 0) {
                    BLIT_AT(self->buf31C8, 0xE, 0xC);
                }
            }
        }
        if (self->unk2588 == self->unk258C) {
            return;
        }
        if (self->unk2588 != 0) {
            if (g_GameData->language == 1) {
                BLIT(self->buf2CF0, self->unk2588, 0x12);
            } else if (g_GameData->language == 2) {
                BLIT(self->buf2E18[0], self->unk2588, 0x12);
            } else if (g_GameData->language == 3) {
                BLIT(self->buf2F30, self->unk2588, 0x12);
            } else if (g_GameData->language == 4) {
                BLIT(self->buf3038, self->unk2588, 0x12);
            } else if (g_GameData->language == 5) {
                BLIT(self->buf3140, self->unk2588, 0x12);
            } else {
                BLIT(self->buf31A0, self->unk2588, 0x12);
            }
        }
        if (self->unk258C == 0) {
            return;
        }
        if (g_GameData->language == 1) {
            BLIT(self->buf2D1C, self->unk258C, 0x12);
        } else if (g_GameData->language == 2) {
            BLIT(self->buf2E18[1], self->unk258C, 0x12);
        } else if (g_GameData->language == 3) {
            BLIT(self->buf2F68, self->unk258C, 0x12);
        } else if (g_GameData->language == 4) {
            BLIT(self->buf3068, self->unk258C, 0x12);
        } else if (g_GameData->language == 5) {
            BLIT(self->buf3170, self->unk258C, 0x12);
        } else {
            BLIT(self->buf31C8, self->unk258C, 0x12);
        }
    }
}

/* Reloads the BG1 screen when the cursor / page changed. */
// 0x02017120
void Diary_Load(DiaryState *self) {
    MenuTabState_Load(self);
    if (self->unk2594 == self->unk2590 && self->unk258C == self->unk2588) {
        return;
    }
    ScreenBuf_Load(&self->screen, GXS_LoadBG1Scr, 0);
    self->unk2594 = self->unk2590;
    self->unk258C = self->unk2588;
}

/* Runs a requested save (unk2590 != 2) or load (2) when unk2584 == 6 and shows the result. */
// 0x0201717c
void Diary_PostVBlank(DiaryState *self, GameScene *scene) {
    if (self->unk2584 == 6) {
        BOOL slot = self->unk2588 != 1;
        if (self->unk2590 == 2) {
            if (!GameFlag_Test(0x76A)) {
                if (!Fade_IsActive(1)) {
                    if (!Save_ReadHeader()) {
                        scene->unkC8A = 1;
                    }
                    StateMachine_Post(self->owner, 8,
                                      (u32)(Save_LoadSlot(slot)
                                                ? s_Diary_PostCancel_3[g_GameData->language * 2 - 2]
                                                : s_Diary_PostCancel_3[g_GameData->language * 2 - 1]),
                                      0, 0, 0);
                    FieldScene_Reload(scene);
                    scene->unkC88 = 0;
                    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 2;
                    G2x_SetBlendAlpha_(REG_DB_BLDCNT_ADDR, 2, 1, 10, 5);
                }
            } else if (Save_LoadSlot(slot)) {
                StateMachine_Post(self->owner, 8, (u32)s_Diary_PostCancel_3[g_GameData->language * 2 - 2], 0, 0, 0);
                FieldScene_Reload(scene);
                GameFlag_Clear(0x76A);
                Diary_InitGraphics(self);
            } else {
                scene->unkC8A = 1;
                StateMachine_Post(self->owner, 8, (u32)s_Diary_PostCancel_3[g_GameData->language * 2 - 1], 0, 0, 0);
            }
            HumanNpcList_RefreshScheduleTables(scene->unk3240);
        } else {
            if (!Save_ReadHeader()) {
                scene->unkC8A = 1;
            }
            if (Save_WriteSlot(slot)) {
                StateMachine_Post(self->owner, 8, (u32)s_Diary_PostCancel_4[g_GameData->language * 2 - 2], 0, 0, 0);
            } else {
                StateMachine_Post(self->owner, 8, (u32)s_Diary_PostCancel_4[g_GameData->language * 2 - 1], 0, 0, 0);
                scene->unkC8A = 1;
            }
            Save_ReadSlotInfos(self->slots);
            scene->unkC89 = 0;
        }
        self->unk2584 = 0;
        self->unk2588 = 0;
        self->unk2590 = 0;
        scene->unk38F5 = 0;
        self->unk2581 = 1;
    } else {
        Fade_IsActive(0);
    }
    MenuTabState_PostVBlank(self, scene);
}

/* D1 of the file class with vtable vtbl_ClosingFileB (base FileObj) */
// 0x02017578
FileObj *_ZN2vt12ClosingFileBD1Ev(FileObj *self) {
    self->vtable = vtbl_ClosingFile;
    FileObj_Close(self);
    return self;
}

/* U16Buf<16> D0 */
// 0x02017598
U16Buf<16> *_ZN2vt8U16Buf16D0Ev(U16Buf<16> *self) {
    _ZdlPv(self);
    return self;
}

/* U16Buf<12> D0 */
// 0x020175ac
U16Buf<12> *_ZN2vt8U16Buf12D0Ev(U16Buf<12> *self) {
    _ZdlPv(self);
    return self;
}

/* U16Buf<20> D0 */
// 0x020175c0
U16Buf<20> *_ZN2vt8U16Buf20D0Ev(U16Buf<20> *self) {
    _ZdlPv(self);
    return self;
}

/* U16Buf<10> D0 */
// 0x020175d4
U16Buf<10> *_ZN2vt8U16Buf10D0Ev(U16Buf<10> *self) {
    _ZdlPv(self);
    return self;
}

/* U16Buf<18> D0 */
// 0x020175e8
U16Buf<18> *_ZN2vt8U16Buf18D0Ev(U16Buf<18> *self) {
    _ZdlPv(self);
    return self;
}

/* U16Buf<14> D0 */
// 0x020175fc
U16Buf<14> *_ZN2vt8U16Buf14D0Ev(U16Buf<14> *self) {
    _ZdlPv(self);
    return self;
}

/* U16Buf<8> D0 */
// 0x02017610
U16Buf<8> *_ZN2vt7U16Buf8D0Ev(U16Buf<8> *self) {
    _ZdlPv(self);
    return self;
}

/* U16Buf<22> D0 */
// 0x02017624
U16Buf<22> *_ZN2vt8U16Buf22D0Ev(U16Buf<22> *self) {
    _ZdlPv(self);
    return self;
}

/* D0 of the file class with vtable vtbl_ClosingFileB */
// 0x02017638
FileObj *_ZN2vt12ClosingFileBD0Ev(FileObj *self) {
    self->vtable = vtbl_ClosingFile;
    FileObj_Close(self);
    _ZdlPv(self);
    return self;
}

/* IArray<char> destructor body (empty) */
// 0x02017660
void IArrayChar_DtorBody(void *self) {
}

/* IArray<char> D0 (vtable at vtbl_HeapArrayChar + 0x30) */
// 0x02017664
void *IArrayChar_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* IArray<char> D1 (empty) */
// 0x02017678
void *IArrayChar_Dtor(void *self) {
    return self;
}

}  // extern "C"

// 0x0201767c
template <> int Array<u16, 22>::Offset() const { return 0; }

// 0x02017684
template <> const u16 &Array<u16, 22>::At(int i) const { return m[i]; }

// 0x02017690
template <> u16 &Array<u16, 22>::At(int i) { return m[i]; }

// 0x0201769c
template <> int Array<u16, 22>::Size() const { return 22; }

// 0x020176a4
template <> const u16 *Array<u16, 22>::End() const { return m + 22; }

// 0x020176ac
template <> u16 *Array<u16, 22>::End() { return m + 22; }

// 0x020176b4
template <> const u16 *Array<u16, 22>::Begin() const { return m; }

// 0x020176bc
template <> u16 *Array<u16, 22>::Begin() { return m; }

extern "C" {

/* Array<u16, 22> constructor */
// 0x020176c4
void *ArrayU16x22_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x22;
    return self;
}

}  // extern "C"

// 0x020176d4
template <> int Array<u16, 8>::Offset() const { return 0; }

// 0x020176dc
template <> const u16 &Array<u16, 8>::At(int i) const { return m[i]; }

// 0x020176e8
template <> u16 &Array<u16, 8>::At(int i) { return m[i]; }

// 0x020176f4
template <> int Array<u16, 8>::Size() const { return 8; }

// 0x020176fc
template <> const u16 *Array<u16, 8>::End() const { return m + 8; }

// 0x02017704
template <> u16 *Array<u16, 8>::End() { return m + 8; }

// 0x0201770c
template <> const u16 *Array<u16, 8>::Begin() const { return m; }

// 0x02017714
template <> u16 *Array<u16, 8>::Begin() { return m; }

extern "C" {

/* Array<u16, 8> constructor */
// 0x0201771c
void *ArrayU16x8_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x8;
    return self;
}

}  // extern "C"

// 0x0201772c
template <> int Array<u16, 14>::Offset() const { return 0; }

// 0x02017734
template <> const u16 &Array<u16, 14>::At(int i) const { return m[i]; }

// 0x02017740
template <> u16 &Array<u16, 14>::At(int i) { return m[i]; }

// 0x0201774c
template <> int Array<u16, 14>::Size() const { return 14; }

// 0x02017754
template <> const u16 *Array<u16, 14>::End() const { return m + 14; }

// 0x0201775c
template <> u16 *Array<u16, 14>::End() { return m + 14; }

// 0x02017764
template <> const u16 *Array<u16, 14>::Begin() const { return m; }

// 0x0201776c
template <> u16 *Array<u16, 14>::Begin() { return m; }

extern "C" {

/* Array<u16, 14> constructor */
// 0x02017774
void *ArrayU16x14_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x14;
    return self;
}

}  // extern "C"

// 0x02017784
template <> int Array<u16, 18>::Offset() const { return 0; }

// 0x0201778c
template <> const u16 &Array<u16, 18>::At(int i) const { return m[i]; }

// 0x02017798
template <> u16 &Array<u16, 18>::At(int i) { return m[i]; }

// 0x020177a4
template <> int Array<u16, 18>::Size() const { return 18; }

// 0x020177ac
template <> const u16 *Array<u16, 18>::End() const { return m + 18; }

// 0x020177b4
template <> u16 *Array<u16, 18>::End() { return m + 18; }

// 0x020177bc
template <> const u16 *Array<u16, 18>::Begin() const { return m; }

// 0x020177c4
template <> u16 *Array<u16, 18>::Begin() { return m; }

extern "C" {

/* Array<u16, 18> constructor */
// 0x020177cc
void *ArrayU16x18_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x18;
    return self;
}

}  // extern "C"

// 0x020177dc
template <> int Array<u16, 10>::Offset() const { return 0; }

// 0x020177e4
template <> const u16 &Array<u16, 10>::At(int i) const { return m[i]; }

// 0x020177f0
template <> u16 &Array<u16, 10>::At(int i) { return m[i]; }

// 0x020177fc
template <> int Array<u16, 10>::Size() const { return 10; }

// 0x02017804
template <> const u16 *Array<u16, 10>::End() const { return m + 10; }

// 0x0201780c
template <> u16 *Array<u16, 10>::End() { return m + 10; }

// 0x02017814
template <> const u16 *Array<u16, 10>::Begin() const { return m; }

// 0x0201781c
template <> u16 *Array<u16, 10>::Begin() { return m; }

extern "C" {

/* Array<u16, 10> constructor */
// 0x02017824
void *ArrayU16x10_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x10;
    return self;
}

}  // extern "C"

// 0x02017834
template <> int Array<u16, 20>::Offset() const { return 0; }

// 0x0201783c
template <> const u16 &Array<u16, 20>::At(int i) const { return m[i]; }

// 0x02017848
template <> u16 &Array<u16, 20>::At(int i) { return m[i]; }

// 0x02017854
template <> int Array<u16, 20>::Size() const { return 20; }

// 0x0201785c
template <> const u16 *Array<u16, 20>::End() const { return m + 20; }

// 0x02017864
template <> u16 *Array<u16, 20>::End() { return m + 20; }

// 0x0201786c
template <> const u16 *Array<u16, 20>::Begin() const { return m; }

// 0x02017874
template <> u16 *Array<u16, 20>::Begin() { return m; }

extern "C" {

/* Array<u16, 20> constructor */
// 0x0201787c
void *ArrayU16x20_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x20;
    return self;
}

}  // extern "C"

// 0x0201788c
template <> int Array<u16, 12>::Offset() const { return 0; }

// 0x02017894
template <> const u16 &Array<u16, 12>::At(int i) const { return m[i]; }

// 0x020178a0
template <> u16 &Array<u16, 12>::At(int i) { return m[i]; }

// 0x020178ac
template <> int Array<u16, 12>::Size() const { return 12; }

// 0x020178b4
template <> const u16 *Array<u16, 12>::End() const { return m + 12; }

// 0x020178bc
template <> u16 *Array<u16, 12>::End() { return m + 12; }

// 0x020178c4
template <> const u16 *Array<u16, 12>::Begin() const { return m; }

// 0x020178cc
template <> u16 *Array<u16, 12>::Begin() { return m; }

extern "C" {

/* Array<u16, 12> constructor */
// 0x020178d4
void *ArrayU16x12_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x12;
    return self;
}

}  // extern "C"

// 0x020178e4
template <> int Array<u16, 16>::Offset() const { return 0; }

// 0x020178ec
template <> const u16 &Array<u16, 16>::At(int i) const { return m[i]; }

// 0x020178f8
template <> u16 &Array<u16, 16>::At(int i) { return m[i]; }

// 0x02017904
template <> int Array<u16, 16>::Size() const { return 16; }

// 0x0201790c
template <> const u16 *Array<u16, 16>::End() const { return m + 16; }

// 0x02017914
template <> u16 *Array<u16, 16>::End() { return m + 16; }

// 0x0201791c
template <> const u16 *Array<u16, 16>::Begin() const { return m; }

// 0x02017924
template <> u16 *Array<u16, 16>::Begin() { return m; }

extern "C" {

/* Array<u16, 16> constructor */
// 0x0201792c
void *ArrayU16x16_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x16;
    return self;
}

/* HeapArray<char> (vtable vtbl_HeapArrayChar) At const */
// 0x0201793c
const char *HeapArrayChar_AtConst(const HeapArray<char> *self, int i) {
    return self->data + i;
}

/* Size */
// 0x02017948
int HeapArrayChar_Size(const HeapArray<char> *self) {
    return self->count;
}

/* End const */
// 0x02017950
const char *HeapArrayChar_EndConst(const HeapArray<char> *self) {
    return self->data + self->count;
}

/* End */
// 0x02017960
char *HeapArrayChar_End(HeapArray<char> *self) {
    return self->data + self->count;
}

/* Begin const */
// 0x02017970
const char *HeapArrayChar_BeginConst(const HeapArray<char> *self) {
    return self->data;
}

/* Begin */
// 0x02017978
char *HeapArrayChar_Begin(HeapArray<char> *self) {
    return self->data;
}

/* U16Buf<22>: ByteSize, Data() const, Data(), At(i) const, At(i) */
// 0x02017980
int _ZNK2vt8U16Buf228ByteSizeEv(U16Buf<22> *self) {
    return self->arr.Size() * 2;
}

// 0x02017998
const u16 *_ZNK2vt8U16Buf224DataEv(const U16Buf<22> *self) {
    return &self->arr.At(0);
}

// 0x020179b0
u16 *_ZN2vt8U16Buf224DataEv(U16Buf<22> *self) {
    return &self->arr.At(0);
}

// 0x020179c8
const u16 *_ZNK2vt8U16Buf223PtrEi(const U16Buf<22> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x020179dc
u16 *vt::U16Buf22::Ptr(int i) {
    ::U16Buf<22> *self = (::U16Buf<22> *)this;
    return &self->arr.At(i);
}

extern "C" {

/* U16Buf<8>: ByteSize, Data() const, Data(), At(i) const, At(i) */
// 0x020179f0
int _ZNK2vt7U16Buf88ByteSizeEv(U16Buf<8> *self) {
    return self->arr.Size() * 2;
}

// 0x02017a08
const u16 *_ZNK2vt7U16Buf84DataEv(const U16Buf<8> *self) {
    return &self->arr.At(0);
}

// 0x02017a20
u16 *_ZN2vt7U16Buf84DataEv(U16Buf<8> *self) {
    return &self->arr.At(0);
}

// 0x02017a38
const u16 *_ZNK2vt7U16Buf83PtrEi(const U16Buf<8> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x02017a4c
u16 *vt::U16Buf8::Ptr(int i) {
    ::U16Buf<8> *self = (::U16Buf<8> *)this;
    return &self->arr.At(i);
}

extern "C" {

/* U16Buf<14>: ByteSize, Data() const, Data(), At(i) const, At(i) */
// 0x02017a60
int _ZNK2vt8U16Buf148ByteSizeEv(U16Buf<14> *self) {
    return self->arr.Size() * 2;
}

// 0x02017a78
const u16 *_ZNK2vt8U16Buf144DataEv(const U16Buf<14> *self) {
    return &self->arr.At(0);
}

// 0x02017a90
u16 *_ZN2vt8U16Buf144DataEv(U16Buf<14> *self) {
    return &self->arr.At(0);
}

// 0x02017aa8
const u16 *_ZNK2vt8U16Buf143PtrEi(const U16Buf<14> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x02017abc
u16 *vt::U16Buf14::Ptr(int i) {
    ::U16Buf<14> *self = (::U16Buf<14> *)this;
    return &self->arr.At(i);
}

extern "C" {

/* U16Buf<18>: ByteSize, Data() const, Data(), At(i) const, At(i) */
// 0x02017ad0
int _ZNK2vt8U16Buf188ByteSizeEv(U16Buf<18> *self) {
    return self->arr.Size() * 2;
}

// 0x02017ae8
const u16 *_ZNK2vt8U16Buf184DataEv(const U16Buf<18> *self) {
    return &self->arr.At(0);
}

// 0x02017b00
u16 *_ZN2vt8U16Buf184DataEv(U16Buf<18> *self) {
    return &self->arr.At(0);
}

// 0x02017b18
const u16 *_ZNK2vt8U16Buf183PtrEi(const U16Buf<18> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x02017b2c
u16 *vt::U16Buf18::Ptr(int i) {
    ::U16Buf<18> *self = (::U16Buf<18> *)this;
    return &self->arr.At(i);
}

extern "C" {

/* U16Buf<10>: ByteSize, Data() const, Data(), At(i) const, At(i) */
// 0x02017b40
int _ZNK2vt8U16Buf108ByteSizeEv(U16Buf<10> *self) {
    return self->arr.Size() * 2;
}

// 0x02017b58
const u16 *_ZNK2vt8U16Buf104DataEv(const U16Buf<10> *self) {
    return &self->arr.At(0);
}

// 0x02017b70
u16 *_ZN2vt8U16Buf104DataEv(U16Buf<10> *self) {
    return &self->arr.At(0);
}

// 0x02017b88
const u16 *_ZNK2vt8U16Buf103PtrEi(const U16Buf<10> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x02017b9c
u16 *vt::U16Buf10::Ptr(int i) {
    ::U16Buf<10> *self = (::U16Buf<10> *)this;
    return &self->arr.At(i);
}

extern "C" {

/* U16Buf<20>: ByteSize, Data() const, Data(), At(i) const, At(i) */
// 0x02017bb0
int _ZNK2vt8U16Buf208ByteSizeEv(U16Buf<20> *self) {
    return self->arr.Size() * 2;
}

// 0x02017bc8
const u16 *_ZNK2vt8U16Buf204DataEv(const U16Buf<20> *self) {
    return &self->arr.At(0);
}

// 0x02017be0
u16 *_ZN2vt8U16Buf204DataEv(U16Buf<20> *self) {
    return &self->arr.At(0);
}

// 0x02017bf8
const u16 *_ZNK2vt8U16Buf203PtrEi(const U16Buf<20> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x02017c0c
u16 *vt::U16Buf20::Ptr(int i) {
    ::U16Buf<20> *self = (::U16Buf<20> *)this;
    return &self->arr.At(i);
}

extern "C" {

/* U16Buf<12>: ByteSize, Data() const, Data(), At(i) const, At(i) */
// 0x02017c20
int _ZNK2vt8U16Buf128ByteSizeEv(U16Buf<12> *self) {
    return self->arr.Size() * 2;
}

// 0x02017c38
const u16 *_ZNK2vt8U16Buf124DataEv(const U16Buf<12> *self) {
    return &self->arr.At(0);
}

// 0x02017c50
u16 *_ZN2vt8U16Buf124DataEv(U16Buf<12> *self) {
    return &self->arr.At(0);
}

// 0x02017c68
const u16 *_ZNK2vt8U16Buf123PtrEi(const U16Buf<12> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x02017c7c
u16 *vt::U16Buf12::Ptr(int i) {
    ::U16Buf<12> *self = (::U16Buf<12> *)this;
    return &self->arr.At(i);
}

extern "C" {

/* U16Buf<16>: ByteSize, Data() const, Data(), At(i) const, At(i) */
// 0x02017c90
int _ZNK2vt8U16Buf168ByteSizeEv(U16Buf<16> *self) {
    return self->arr.Size() * 2;
}

// 0x02017ca8
const u16 *_ZNK2vt8U16Buf164DataEv(const U16Buf<16> *self) {
    return &self->arr.At(0);
}

// 0x02017cc0
u16 *_ZN2vt8U16Buf164DataEv(U16Buf<16> *self) {
    return &self->arr.At(0);
}

// 0x02017cd8
const u16 *_ZNK2vt8U16Buf163PtrEi(const U16Buf<16> *self, int i) {
    return &self->arr.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x02017cec
u16 *vt::U16Buf16::Ptr(int i) {
    ::U16Buf<16> *self = (::U16Buf<16> *)this;
    return &self->arr.At(i);
}

extern "C" {

// 0x02017d00
u32 _ZNK4Date7GetTimeEv(const Date *self) {  // Date::GetTime() const
    return self->time;
}

// 0x02017d08
void _ZN4Date7SetTimeEj(Date *self, u32 time) {  // Date::SetTime(u32)
    self->time = time;
    self->GetTime();
}

// 0x02017d20
Date *_ZN4DateD0Ev(Date *self) {  // Date::~Date() (deleting)
    _ZdlPv(self);
    return self;
}

/* HeapArray<char> D0 */
// 0x02017d34
HeapArray<char> *HeapArrayChar_DeletingDtor(HeapArray<char> *self) {
    *(void **)self = vtbl_HeapArrayChar;
    if (!self->Offset()) {
        _ZdaPv(self->data);
        self->count = 0;
    }
    _ZdlPv(self);
    return self;
}

/* HeapArray<char> At */
// 0x02017d7c
char *HeapArrayChar_At(HeapArray<char> *self, int i) {
    return self->data + i;
}

/* Array<u16, 16> D1 (vtable vtbl_ArrayU16x16) */
// 0x02017d88
void *ArrayU16x16_Dtor(void *self) {
    return self;
}

/* Array<u16, 16> D0 */
// 0x02017d8c
void *ArrayU16x16_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 12> D1 (vtable vtbl_ArrayU16x12) */
// 0x02017da0
void *ArrayU16x12_Dtor(void *self) {
    return self;
}

/* Array<u16, 12> D0 */
// 0x02017da4
void *ArrayU16x12_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 20> D1 (vtable vtbl_ArrayU16x20) */
// 0x02017db8
void *ArrayU16x20_Dtor(void *self) {
    return self;
}

/* Array<u16, 20> D0 */
// 0x02017dbc
void *ArrayU16x20_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 10> D1 (vtable vtbl_ArrayU16x10) */
// 0x02017dd0
void *ArrayU16x10_Dtor(void *self) {
    return self;
}

/* Array<u16, 10> D0 */
// 0x02017dd4
void *ArrayU16x10_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 18> D1 (vtable vtbl_ArrayU16x18) */
// 0x02017de8
void *ArrayU16x18_Dtor(void *self) {
    return self;
}

/* Array<u16, 18> D0 */
// 0x02017dec
void *ArrayU16x18_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 14> D1 (vtable vtbl_ArrayU16x14) */
// 0x02017e00
void *ArrayU16x14_Dtor(void *self) {
    return self;
}

/* Array<u16, 14> D0 */
// 0x02017e04
void *ArrayU16x14_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 8> D1 (vtable vtbl_ArrayU16x8) */
// 0x02017e18
void *ArrayU16x8_Dtor(void *self) {
    return self;
}

/* Array<u16, 8> D0 */
// 0x02017e1c
void *ArrayU16x8_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 22> D1 (vtable vtbl_ArrayU16x22) */
// 0x02017e30
void *ArrayU16x22_Dtor(void *self) {
    return self;
}

/* Array<u16, 22> D0 */
// 0x02017e34
void *ArrayU16x22_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* 0x02017E48..0x02017F48: the this-adjusting thunks of the U16Buf shadows (compiler-generated). */

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void TouchRect_Dtor(void);
void TouchRect_DeletingDtor(void);
void HeapArrayChar_Dtor(void);
void HeapArrayChar_DeletingDtor(void);
void HeapArrayChar_Begin(void);
void HeapArrayChar_BeginConst(void);
void HeapArrayChar_End(void);
void HeapArrayChar_EndConst(void);
void HeapArrayChar_Size(void);
void HeapArrayChar_At(void);
void HeapArrayChar_AtConst(void);
void HeapArrayChar_Offset(void);
void IArrayChar_Dtor(void);
void IArrayChar_DeletingDtor(void);
void Diary_Dtor(void);
void Diary_DeletingDtor(void);
void Diary_Update(void);
void Diary_Draw(void);
void State_DefaultDrawMain(void);
void Diary_Load(void);
void Diary_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void _ZN2vt8U16Buf16D1Ev(void);
void _ZN2vt8U16Buf16D0Ev(void);
void _ZN2vt8U16Buf163PtrEi(void);
void _ZNK2vt8U16Buf163PtrEi(void);
void _ZN2vt8U16Buf164DataEv(void);
void _ZNK2vt8U16Buf164DataEv(void);
void _ZNK2vt8U16Buf168ByteSizeEv(void);
void _ZThn12_N2vt8U16Buf16D1Ev(void);
void _ZThn12_N2vt8U16Buf16D0Ev(void);
void _ZN5ArrayItLi16EE5BeginEv(void);
void _ZNK5ArrayItLi16EE5BeginEv(void);
void _ZN5ArrayItLi16EE3EndEv(void);
void _ZNK5ArrayItLi16EE3EndEv(void);
void _ZNK5ArrayItLi16EE4SizeEv(void);
void _ZN5ArrayItLi16EE2AtEi(void);
void _ZNK5ArrayItLi16EE2AtEi(void);
void _ZNK5ArrayItLi16EE6OffsetEv(void);
void _ZN2vt8U16Buf12D1Ev(void);
void _ZN2vt8U16Buf12D0Ev(void);
void _ZN2vt8U16Buf123PtrEi(void);
void _ZNK2vt8U16Buf123PtrEi(void);
void _ZN2vt8U16Buf124DataEv(void);
void _ZNK2vt8U16Buf124DataEv(void);
void _ZNK2vt8U16Buf128ByteSizeEv(void);
void _ZThn12_N2vt8U16Buf12D1Ev(void);
void _ZThn12_N2vt8U16Buf12D0Ev(void);
void _ZN5ArrayItLi12EE5BeginEv(void);
void _ZNK5ArrayItLi12EE5BeginEv(void);
void _ZN5ArrayItLi12EE3EndEv(void);
void _ZNK5ArrayItLi12EE3EndEv(void);
void _ZNK5ArrayItLi12EE4SizeEv(void);
void _ZN5ArrayItLi12EE2AtEi(void);
void _ZNK5ArrayItLi12EE2AtEi(void);
void _ZNK5ArrayItLi12EE6OffsetEv(void);
void _ZN2vt8U16Buf20D1Ev(void);
void _ZN2vt8U16Buf20D0Ev(void);
void _ZN2vt8U16Buf203PtrEi(void);
void _ZNK2vt8U16Buf203PtrEi(void);
void _ZN2vt8U16Buf204DataEv(void);
void _ZNK2vt8U16Buf204DataEv(void);
void _ZNK2vt8U16Buf208ByteSizeEv(void);
void _ZThn12_N2vt8U16Buf20D1Ev(void);
void _ZThn12_N2vt8U16Buf20D0Ev(void);
void _ZN5ArrayItLi20EE5BeginEv(void);
void _ZNK5ArrayItLi20EE5BeginEv(void);
void _ZN5ArrayItLi20EE3EndEv(void);
void _ZNK5ArrayItLi20EE3EndEv(void);
void _ZNK5ArrayItLi20EE4SizeEv(void);
void _ZN5ArrayItLi20EE2AtEi(void);
void _ZNK5ArrayItLi20EE2AtEi(void);
void _ZNK5ArrayItLi20EE6OffsetEv(void);
void _ZN2vt8U16Buf10D1Ev(void);
void _ZN2vt8U16Buf10D0Ev(void);
void _ZN2vt8U16Buf103PtrEi(void);
void _ZNK2vt8U16Buf103PtrEi(void);
void _ZN2vt8U16Buf104DataEv(void);
void _ZNK2vt8U16Buf104DataEv(void);
void _ZNK2vt8U16Buf108ByteSizeEv(void);
void _ZThn12_N2vt8U16Buf10D1Ev(void);
void _ZThn12_N2vt8U16Buf10D0Ev(void);
void _ZN5ArrayItLi10EE5BeginEv(void);
void _ZNK5ArrayItLi10EE5BeginEv(void);
void _ZN5ArrayItLi10EE3EndEv(void);
void _ZNK5ArrayItLi10EE3EndEv(void);
void _ZNK5ArrayItLi10EE4SizeEv(void);
void _ZN5ArrayItLi10EE2AtEi(void);
void _ZNK5ArrayItLi10EE2AtEi(void);
void _ZNK5ArrayItLi10EE6OffsetEv(void);
void _ZN2vt8U16Buf18D1Ev(void);
void _ZN2vt8U16Buf18D0Ev(void);
void _ZN2vt8U16Buf183PtrEi(void);
void _ZNK2vt8U16Buf183PtrEi(void);
void _ZN2vt8U16Buf184DataEv(void);
void _ZNK2vt8U16Buf184DataEv(void);
void _ZNK2vt8U16Buf188ByteSizeEv(void);
void _ZThn12_N2vt8U16Buf18D1Ev(void);
void _ZThn12_N2vt8U16Buf18D0Ev(void);
void _ZN5ArrayItLi18EE5BeginEv(void);
void _ZNK5ArrayItLi18EE5BeginEv(void);
void _ZN5ArrayItLi18EE3EndEv(void);
void _ZNK5ArrayItLi18EE3EndEv(void);
void _ZNK5ArrayItLi18EE4SizeEv(void);
void _ZN5ArrayItLi18EE2AtEi(void);
void _ZNK5ArrayItLi18EE2AtEi(void);
void _ZNK5ArrayItLi18EE6OffsetEv(void);
void _ZN2vt8U16Buf14D1Ev(void);
void _ZN2vt8U16Buf14D0Ev(void);
void _ZN2vt8U16Buf143PtrEi(void);
void _ZNK2vt8U16Buf143PtrEi(void);
void _ZN2vt8U16Buf144DataEv(void);
void _ZNK2vt8U16Buf144DataEv(void);
void _ZNK2vt8U16Buf148ByteSizeEv(void);
void _ZThn12_N2vt8U16Buf14D1Ev(void);
void _ZThn12_N2vt8U16Buf14D0Ev(void);
void _ZN5ArrayItLi14EE5BeginEv(void);
void _ZNK5ArrayItLi14EE5BeginEv(void);
void _ZN5ArrayItLi14EE3EndEv(void);
void _ZNK5ArrayItLi14EE3EndEv(void);
void _ZNK5ArrayItLi14EE4SizeEv(void);
void _ZN5ArrayItLi14EE2AtEi(void);
void _ZNK5ArrayItLi14EE2AtEi(void);
void _ZNK5ArrayItLi14EE6OffsetEv(void);
void _ZN2vt7U16Buf8D1Ev(void);
void _ZN2vt7U16Buf8D0Ev(void);
void _ZN2vt7U16Buf83PtrEi(void);
void _ZNK2vt7U16Buf83PtrEi(void);
void _ZN2vt7U16Buf84DataEv(void);
void _ZNK2vt7U16Buf84DataEv(void);
void _ZNK2vt7U16Buf88ByteSizeEv(void);
void _ZThn12_N2vt7U16Buf8D1Ev(void);
void _ZThn12_N2vt7U16Buf8D0Ev(void);
void _ZN5ArrayItLi8EE5BeginEv(void);
void _ZNK5ArrayItLi8EE5BeginEv(void);
void _ZN5ArrayItLi8EE3EndEv(void);
void _ZNK5ArrayItLi8EE3EndEv(void);
void _ZNK5ArrayItLi8EE4SizeEv(void);
void _ZN5ArrayItLi8EE2AtEi(void);
void _ZNK5ArrayItLi8EE2AtEi(void);
void _ZNK5ArrayItLi8EE6OffsetEv(void);
void _ZN2vt8U16Buf22D1Ev(void);
void _ZN2vt8U16Buf22D0Ev(void);
void _ZN2vt8U16Buf223PtrEi(void);
void _ZNK2vt8U16Buf223PtrEi(void);
void _ZN2vt8U16Buf224DataEv(void);
void _ZNK2vt8U16Buf224DataEv(void);
void _ZNK2vt8U16Buf228ByteSizeEv(void);
void _ZThn12_N2vt8U16Buf22D1Ev(void);
void _ZThn12_N2vt8U16Buf22D0Ev(void);
void _ZN5ArrayItLi22EE5BeginEv(void);
void _ZNK5ArrayItLi22EE5BeginEv(void);
void _ZN5ArrayItLi22EE3EndEv(void);
void _ZNK5ArrayItLi22EE3EndEv(void);
void _ZNK5ArrayItLi22EE4SizeEv(void);
void _ZN5ArrayItLi22EE2AtEi(void);
void _ZNK5ArrayItLi22EE2AtEi(void);
void _ZNK5ArrayItLi22EE6OffsetEv(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void _ZN2vt9U16Buf768D1Ev(void);
void _ZN2vt9U16Buf768D0Ev(void);
void _ZN2vt9U16Buf7683PtrEi(void);
void _ZNK2vt9U16Buf7683PtrEi(void);
void _ZN2vt9U16Buf7684DataEv(void);
void _ZNK2vt9U16Buf7684DataEv(void);
void _ZNK2vt9U16Buf7688ByteSizeEv(void);
void _ZThn12_N2vt9U16Buf768D1Ev(void);
void _ZThn12_N2vt9U16Buf768D0Ev(void);
void _ZN5ArrayItLi768EE5BeginEv(void);
void _ZNK5ArrayItLi768EE5BeginEv(void);
void _ZN5ArrayItLi768EE3EndEv(void);
void _ZNK5ArrayItLi768EE3EndEv(void);
void _ZNK5ArrayItLi768EE4SizeEv(void);
void _ZN5ArrayItLi768EE2AtEi(void);
void _ZNK5ArrayItLi768EE2AtEi(void);
void _ZNK5ArrayItLi768EE6OffsetEv(void);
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
void _ZN2vt12ClosingFileBD1Ev(void);
void _ZN2vt12ClosingFileBD0Ev(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
void Date_EmptyDtor(void);
void _ZN4DateD0Ev(void);
void _ZNK4Date7GetTimeEv(void);
void _ZN4Date7SetTimeEj(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void BufRectSrc_Dtor(void);
void BufRectSrc_DeletingDtor(void);
void BufRect_Index(void);
void BufRectDst_Dtor(void);
void BufRectDst_DeletingDtor(void);
void ArrayU16x16_Dtor(void);
void ArrayU16x16_DeletingDtor(void);
void ArrayU16x12_Dtor(void);
void ArrayU16x12_DeletingDtor(void);
void ArrayU16x20_Dtor(void);
void ArrayU16x20_DeletingDtor(void);
void ArrayU16x10_Dtor(void);
void ArrayU16x10_DeletingDtor(void);
void ArrayU16x18_Dtor(void);
void ArrayU16x18_DeletingDtor(void);
void ArrayU16x14_Dtor(void);
void ArrayU16x14_DeletingDtor(void);
void ArrayU16x8_Dtor(void);
void ArrayU16x8_DeletingDtor(void);
void ArrayU16x22_Dtor(void);
void ArrayU16x22_DeletingDtor(void);
void ArrayU16x768_Dtor(void);
void ArrayU16x768_DeletingDtor(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
void RectObj_Dtor(void);
void RectObj_DeletingDtor(void);
void BufRect_Dtor(void);
void BufRect_DeletingDtor(void);
extern char s_Txt_Diary_PostCancel_DE[];
extern char s_Txt_Diary_PostCancel_ES[];
extern char s_Txt_Diary_PostCancel_IT[];
extern char s_Txt_Diary_PostCancel_1_IT[];
extern char s_Txt_Diary_PostCancel_FR[];
extern char s_Txt_Diary_PostCancel_1_FR[];
extern char s_Txt_Diary_PostCancel_EN[];
extern char s_Txt_Diary_PostCancel_1_DE[];
extern char s_Txt_ArrayU16x22_DeletingDtor_0[];
extern char s_Txt_ArrayU16x22_DeletingDtor_1[];
extern char s_Txt_ArrayU16x22_DeletingDtor_2[];
extern char s_Txt_ArrayU16x22_DeletingDtor_3[];
extern char s_Txt_ArrayU16x22_DeletingDtor_4[];
extern char s_Txt_ArrayU16x22_DeletingDtor_5[];
extern char s_Txt_ArrayU16x22_DeletingDtor_6[];
extern char s_Txt_ArrayU16x22_DeletingDtor_7[];
extern char s_Txt_ArrayU16x22_DeletingDtor_8[];
extern char s_Txt_ArrayU16x22_DeletingDtor_9[];
extern char s_Txt_ArrayU16x22_DeletingDtor_10[];
extern char s_Txt_ArrayU16x22_DeletingDtor_11[];
extern char s_Txt_ArrayU16x22_DeletingDtor_12[];
extern char s_Txt_ArrayU16x22_DeletingDtor_13[];
extern char s_Txt_ArrayU16x22_DeletingDtor_14[];
extern char s_Txt_ArrayU16x22_DeletingDtor_15[];
extern char s_Txt_ArrayU16x22_DeletingDtor_16[];
extern char s_Txt_ArrayU16x22_DeletingDtor_17[];
extern char s_Txt_Diary_PostCancel_1_EN[];
extern char s_Txt_ArrayU16x22_DeletingDtor_18[];
extern char s_Txt_ArrayU16x22_DeletingDtor_19[];
extern char s_Txt_ArrayU16x22_DeletingDtor_20[];
extern char s_Txt_ArrayU16x22_DeletingDtor_21[];
extern char s_Txt_ArrayU16x22_DeletingDtor_22[];
extern char s_Txt_Diary_PostCancel_1_ES[];
extern char s_Txt_ArrayU16x22_DeletingDtor_23[];
extern char s_Txt_ArrayU16x22_DeletingDtor_24[];
extern char s_Txt_Diary_PostCancel_2_IT[];
extern char s_Txt_ArrayU16x22_DeletingDtor_25[];
extern char s_Txt_ArrayU16x22_DeletingDtor_26[];
extern char s_Txt_ArrayU16x22_DeletingDtor_27[];
extern char s_Txt_ArrayU16x22_DeletingDtor_28[];
extern char s_Txt_ArrayU16x22_DeletingDtor_29[];
extern char s_Txt_ArrayU16x22_DeletingDtor_30[];
extern char s_Txt_ArrayU16x22_DeletingDtor_31[];
#pragma define_section dp_tail ".data" ".bss" abs32 RWX
#pragma explicit_zero_data on
extern const char *const s_Diary_PostCancel_0[] = {
          s_Txt_Diary_PostCancel_1_EN, s_Txt_ArrayU16x22_DeletingDtor_25,
    s_Txt_ArrayU16x22_DeletingDtor_18,       s_Txt_Diary_PostCancel_2_IT,
          s_Txt_Diary_PostCancel_1_ES,                              NULL,
                    (const char *)0x3,                              NULL,
                                 NULL,                              NULL,
                                 NULL,                              NULL,
};
extern const u32 s_Diary_PostCancel_1[] = {
    0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
extern const char *const s_Diary_PostCancel_2[] = {
     s_Txt_ArrayU16x22_DeletingDtor_6, s_Txt_ArrayU16x22_DeletingDtor_21,
    s_Txt_ArrayU16x22_DeletingDtor_22, s_Txt_ArrayU16x22_DeletingDtor_14,
    s_Txt_ArrayU16x22_DeletingDtor_24, s_Txt_ArrayU16x22_DeletingDtor_26,
    s_Txt_ArrayU16x22_DeletingDtor_10, s_Txt_ArrayU16x22_DeletingDtor_12,
    s_Txt_ArrayU16x22_DeletingDtor_19, s_Txt_ArrayU16x22_DeletingDtor_13,
};
extern const char *const s_Diary_PostCancel_3[] = {
     s_Txt_ArrayU16x22_DeletingDtor_1, s_Txt_ArrayU16x22_DeletingDtor_27,
     s_Txt_ArrayU16x22_DeletingDtor_5, s_Txt_ArrayU16x22_DeletingDtor_29,
     s_Txt_ArrayU16x22_DeletingDtor_9, s_Txt_ArrayU16x22_DeletingDtor_30,
    s_Txt_ArrayU16x22_DeletingDtor_16, s_Txt_ArrayU16x22_DeletingDtor_31,
     s_Txt_ArrayU16x22_DeletingDtor_4, s_Txt_ArrayU16x22_DeletingDtor_28,
};
extern const char *const s_Diary_PostCancel_4[] = {
     s_Txt_ArrayU16x22_DeletingDtor_2, s_Txt_ArrayU16x22_DeletingDtor_27,
     s_Txt_ArrayU16x22_DeletingDtor_8, s_Txt_ArrayU16x22_DeletingDtor_29,
    s_Txt_ArrayU16x22_DeletingDtor_23, s_Txt_ArrayU16x22_DeletingDtor_30,
    s_Txt_ArrayU16x22_DeletingDtor_15, s_Txt_ArrayU16x22_DeletingDtor_31,
     s_Txt_ArrayU16x22_DeletingDtor_3, s_Txt_ArrayU16x22_DeletingDtor_28,
};
extern const char *const s_Diary_PostCancel_5[] = {
    s_Txt_ArrayU16x22_DeletingDtor_20,         s_Txt_Diary_PostCancel_EN,
            s_Txt_Diary_PostCancel_IT, s_Txt_ArrayU16x22_DeletingDtor_11,
            s_Txt_Diary_PostCancel_FR,       s_Txt_Diary_PostCancel_1_FR,
     s_Txt_ArrayU16x22_DeletingDtor_7,         s_Txt_Diary_PostCancel_DE,
          s_Txt_Diary_PostCancel_1_DE,  s_Txt_ArrayU16x22_DeletingDtor_0,
          s_Txt_Diary_PostCancel_1_IT,         s_Txt_Diary_PostCancel_IT,
    s_Txt_ArrayU16x22_DeletingDtor_17,         s_Txt_Diary_PostCancel_ES,
            s_Txt_Diary_PostCancel_IT,                              NULL,
};
void *vtbl_HeapArrayChar[] = {
    (void *)HeapArrayChar_Dtor, (void *)HeapArrayChar_DeletingDtor, (void *)HeapArrayChar_Begin,
    (void *)HeapArrayChar_BeginConst, (void *)HeapArrayChar_End, (void *)HeapArrayChar_EndConst,
    (void *)HeapArrayChar_Size, (void *)HeapArrayChar_At, (void *)HeapArrayChar_AtConst,
    (void *)HeapArrayChar_Offset, NULL, NULL,
    (void *)IArrayChar_Dtor, (void *)IArrayChar_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
};
void *vtbl_Diary[] = {
    (void *)Diary_Dtor, (void *)Diary_DeletingDtor, (void *)Diary_Update,
    (void *)Diary_Draw, (void *)State_DefaultDrawMain, (void *)Diary_Load,
    (void *)Diary_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage,
};
/* the vtable copies after the compiler-emitted U16Buf vtables: a second .data section [T2] */
__declspec(dp_tail) void *s_ArrayU16x22_DeletingDtor_0[] = {
    NULL, NULL, (void *)StateMsg_Dtor,
    (void *)StateMsg_DeletingDtor, NULL, NULL,
    (void *)_ZN2vt9U16Buf768D1Ev, (void *)_ZN2vt9U16Buf768D0Ev, (void *)_ZN2vt9U16Buf7683PtrEi,
    (void *)_ZNK2vt9U16Buf7683PtrEi, (void *)_ZN2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7684DataEv,
    (void *)_ZNK2vt9U16Buf7688ByteSizeEv, NULL, NULL,
    (void *)_ZThn12_N2vt9U16Buf768D1Ev, (void *)_ZThn12_N2vt9U16Buf768D0Ev, (void *)_ZN5ArrayItLi768EE5BeginEv,
    (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL, NULL,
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
__declspec(dp_tail) void *vtbl_ClosingFileB[] = {
    (void *)_ZN2vt12ClosingFileBD1Ev, (void *)_ZN2vt12ClosingFileBD0Ev, NULL,
    NULL, (void *)_ZN11ClosingFileD1Ev, (void *)_ZN11ClosingFileD0Ev,
};
__declspec(dp_tail) u32 _ZTV4Date[] = {
    0x00000000, 0x00000000,
};
__declspec(dp_tail) void *vtbl_Date[] = {
    (void *)Date_EmptyDtor, (void *)_ZN4DateD0Ev, (void *)_ZNK4Date7GetTimeEv,
    (void *)_ZN4Date7SetTimeEj, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)BufRectSrc_Dtor,
    (void *)BufRectSrc_DeletingDtor, (void *)BufRect_Index, NULL,
    NULL, (void *)BufRectDst_Dtor, (void *)BufRectDst_DeletingDtor,
    (void *)BufRect_Index, NULL, NULL,
};
__declspec(dp_tail) void *vtbl_ArrayU16x16[] = {
    (void *)ArrayU16x16_Dtor, (void *)ArrayU16x16_DeletingDtor, (void *)_ZN5ArrayItLi16EE5BeginEv,
    (void *)_ZNK5ArrayItLi16EE5BeginEv, (void *)_ZN5ArrayItLi16EE3EndEv, (void *)_ZNK5ArrayItLi16EE3EndEv,
    (void *)_ZNK5ArrayItLi16EE4SizeEv, (void *)_ZN5ArrayItLi16EE2AtEi, (void *)_ZNK5ArrayItLi16EE2AtEi,
    (void *)_ZNK5ArrayItLi16EE6OffsetEv, NULL, NULL,
};
__declspec(dp_tail) void *vtbl_ArrayU16x12[] = {
    (void *)ArrayU16x12_Dtor, (void *)ArrayU16x12_DeletingDtor, (void *)_ZN5ArrayItLi12EE5BeginEv,
    (void *)_ZNK5ArrayItLi12EE5BeginEv, (void *)_ZN5ArrayItLi12EE3EndEv, (void *)_ZNK5ArrayItLi12EE3EndEv,
    (void *)_ZNK5ArrayItLi12EE4SizeEv, (void *)_ZN5ArrayItLi12EE2AtEi, (void *)_ZNK5ArrayItLi12EE2AtEi,
    (void *)_ZNK5ArrayItLi12EE6OffsetEv, NULL, NULL,
};
__declspec(dp_tail) void *vtbl_ArrayU16x20[] = {
    (void *)ArrayU16x20_Dtor, (void *)ArrayU16x20_DeletingDtor, (void *)_ZN5ArrayItLi20EE5BeginEv,
    (void *)_ZNK5ArrayItLi20EE5BeginEv, (void *)_ZN5ArrayItLi20EE3EndEv, (void *)_ZNK5ArrayItLi20EE3EndEv,
    (void *)_ZNK5ArrayItLi20EE4SizeEv, (void *)_ZN5ArrayItLi20EE2AtEi, (void *)_ZNK5ArrayItLi20EE2AtEi,
    (void *)_ZNK5ArrayItLi20EE6OffsetEv, NULL, NULL,
};
__declspec(dp_tail) void *vtbl_ArrayU16x10[] = {
    (void *)ArrayU16x10_Dtor, (void *)ArrayU16x10_DeletingDtor, (void *)_ZN5ArrayItLi10EE5BeginEv,
    (void *)_ZNK5ArrayItLi10EE5BeginEv, (void *)_ZN5ArrayItLi10EE3EndEv, (void *)_ZNK5ArrayItLi10EE3EndEv,
    (void *)_ZNK5ArrayItLi10EE4SizeEv, (void *)_ZN5ArrayItLi10EE2AtEi, (void *)_ZNK5ArrayItLi10EE2AtEi,
    (void *)_ZNK5ArrayItLi10EE6OffsetEv, NULL, NULL,
};
__declspec(dp_tail) void *vtbl_ArrayU16x18[] = {
    (void *)ArrayU16x18_Dtor, (void *)ArrayU16x18_DeletingDtor, (void *)_ZN5ArrayItLi18EE5BeginEv,
    (void *)_ZNK5ArrayItLi18EE5BeginEv, (void *)_ZN5ArrayItLi18EE3EndEv, (void *)_ZNK5ArrayItLi18EE3EndEv,
    (void *)_ZNK5ArrayItLi18EE4SizeEv, (void *)_ZN5ArrayItLi18EE2AtEi, (void *)_ZNK5ArrayItLi18EE2AtEi,
    (void *)_ZNK5ArrayItLi18EE6OffsetEv, NULL, NULL,
};
__declspec(dp_tail) void *vtbl_ArrayU16x14[] = {
    (void *)ArrayU16x14_Dtor, (void *)ArrayU16x14_DeletingDtor, (void *)_ZN5ArrayItLi14EE5BeginEv,
    (void *)_ZNK5ArrayItLi14EE5BeginEv, (void *)_ZN5ArrayItLi14EE3EndEv, (void *)_ZNK5ArrayItLi14EE3EndEv,
    (void *)_ZNK5ArrayItLi14EE4SizeEv, (void *)_ZN5ArrayItLi14EE2AtEi, (void *)_ZNK5ArrayItLi14EE2AtEi,
    (void *)_ZNK5ArrayItLi14EE6OffsetEv, NULL, NULL,
};
__declspec(dp_tail) void *vtbl_ArrayU16x8[] = {
    (void *)ArrayU16x8_Dtor, (void *)ArrayU16x8_DeletingDtor, (void *)_ZN5ArrayItLi8EE5BeginEv,
    (void *)_ZNK5ArrayItLi8EE5BeginEv, (void *)_ZN5ArrayItLi8EE3EndEv, (void *)_ZNK5ArrayItLi8EE3EndEv,
    (void *)_ZNK5ArrayItLi8EE4SizeEv, (void *)_ZN5ArrayItLi8EE2AtEi, (void *)_ZNK5ArrayItLi8EE2AtEi,
    (void *)_ZNK5ArrayItLi8EE6OffsetEv, NULL, NULL,
};
__declspec(dp_tail) void *vtbl_ArrayU16x22[] = {
    (void *)ArrayU16x22_Dtor, (void *)ArrayU16x22_DeletingDtor, (void *)_ZN5ArrayItLi22EE5BeginEv,
    (void *)_ZNK5ArrayItLi22EE5BeginEv, (void *)_ZN5ArrayItLi22EE3EndEv, (void *)_ZNK5ArrayItLi22EE3EndEv,
    (void *)_ZNK5ArrayItLi22EE4SizeEv, (void *)_ZN5ArrayItLi22EE2AtEi, (void *)_ZNK5ArrayItLi22EE2AtEi,
    (void *)_ZNK5ArrayItLi22EE6OffsetEv, NULL, NULL,
    (void *)ArrayU16x768_Dtor, (void *)ArrayU16x768_DeletingDtor, (void *)_ZN5ArrayItLi768EE5BeginEv,
    (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL, NULL,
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
char s_Txt_Diary_PostCancel_DE[] = "Ja";
char s_Txt_Diary_PostCancel_ES[] = "S\xc5";
char s_Txt_Diary_PostCancel_IT[] = "No";
char s_Txt_Diary_PostCancel_1_IT[] = "S\xc4";
char s_Txt_Diary_PostCancel_FR[] = "Oui";
char s_Txt_Diary_PostCancel_1_FR[] = "Non";
char s_Txt_Diary_PostCancel_EN[] = "Yes";
char s_Txt_Diary_PostCancel_1_DE[] = "Nein";
char s_Txt_ArrayU16x22_DeletingDtor_0[] = "Sovrascrivere?";
char s_Txt_ArrayU16x22_DeletingDtor_1[] = "Load complete.";
char s_Txt_ArrayU16x22_DeletingDtor_2[] = "Save complete.";
char s_Txt_ArrayU16x22_DeletingDtor_3[] = "Datos guardados.";
char s_Txt_ArrayU16x22_DeletingDtor_4[] = "Carga completada.";
char s_Txt_ArrayU16x22_DeletingDtor_5[] = "Chargement termin\xc2.";
char s_Txt_ArrayU16x22_DeletingDtor_6[] = "You cannot save now.";
char s_Txt_ArrayU16x22_DeletingDtor_7[] = "Datei \xd0" "berschreiben?";
char s_Txt_ArrayU16x22_DeletingDtor_8[] = "Sauvegarde termin\xc2" "e.";
char s_Txt_ArrayU16x22_DeletingDtor_9[] = "Erfolgreich geladen.";
char s_Txt_ArrayU16x22_DeletingDtor_10[] = "Ora non puoi salvare.";
char s_Txt_ArrayU16x22_DeletingDtor_11[] = "Veux-tu sauvegarder ?";
char s_Txt_ArrayU16x22_DeletingDtor_12[] = "Non puoi salvare cos\xc4.";
char s_Txt_ArrayU16x22_DeletingDtor_13[] = "No puedes guardar as\xc5.";
char s_Txt_ArrayU16x22_DeletingDtor_14[] = "Sauvegarde impossible.";
char s_Txt_ArrayU16x22_DeletingDtor_15[] = "Salvataggio completato.";
char s_Txt_ArrayU16x22_DeletingDtor_16[] = "Caricamento completato.";
char s_Txt_ArrayU16x22_DeletingDtor_17[] = "\xd3Quieres sobreescribir?";
char s_Txt_Diary_PostCancel_1_EN[] = "Now saving.\nPlease wait.";
char s_Txt_ArrayU16x22_DeletingDtor_18[] = "Speichert.\nBitte warten!";
char s_Txt_ArrayU16x22_DeletingDtor_19[] = "Ahora no puedes guardar.";
char s_Txt_ArrayU16x22_DeletingDtor_20[] = "Do you want to overwrite?";
char s_Txt_ArrayU16x22_DeletingDtor_21[] = "You cannot save like this.";
char s_Txt_ArrayU16x22_DeletingDtor_22[] = "Pas de sauvegarde maintenant.";
char s_Txt_Diary_PostCancel_1_ES[] = "Guardando.\nPor favor, espera.";
char s_Txt_ArrayU16x22_DeletingDtor_23[] = "Spiel erfolgreich gespeichert.";
char s_Txt_ArrayU16x22_DeletingDtor_24[] = "Speichern jetzt nicht m\xccglich.";
char s_Txt_Diary_PostCancel_2_IT[] = "Salvataggio in corso.\nAttendere.";
char s_Txt_ArrayU16x22_DeletingDtor_25[] = "Sauvegarde en cours.\nVeuillez patienter.";
char s_Txt_ArrayU16x22_DeletingDtor_26[] = "Speichern mit vollen H\xbfnden\nnicht m\xccglich.";
char s_Txt_ArrayU16x22_DeletingDtor_27[] = "Could not access data.\nTurn the power off and \nreinsert the Game Card.";
char s_Txt_ArrayU16x22_DeletingDtor_28[] = "No se puede acceder a los\ndatos. Apaga la consola y\nreinserta la tarjeta DS.";
char s_Txt_ArrayU16x22_DeletingDtor_29[] = "Donn\xc2" "es inaccessibles.\nVeuillez \xc2teindre la console\net r\xc2ins\xc2rer la carte DS.";
char s_Txt_ArrayU16x22_DeletingDtor_30[] = "Zugriff auf Daten nicht\nm\xccglich. System ausschalten -\nDS-Karte erneut einstecken.";
char s_Txt_ArrayU16x22_DeletingDtor_31[] = "Impossibile accedere ai dati.\nSpegnere la console e inserire\nnuovamente la scheda DS.";
char s_Txt_Diary_SetSaveHeaderText_FR[] = "Printemps";
char s_Txt_Diary_SetSaveHeaderText_1_FR[] = "Et\xc2";
char s_Txt_Diary_SetSaveHeaderText_2_FR[] = "Automne";
char s_Txt_Diary_SetSaveHeaderText_3_FR[] = "Hiver";
char s_Txt_Diary_SetSaveHeaderText_4_FR[] = "Le %s %s, ann\xc2" "e %s,";
char s_Txt_Diary_SetSaveHeaderText_DE[] = "Fr\xd0hling";
char s_Txt_Diary_SetSaveHeaderText_1_DE[] = "Sommer";
char s_Txt_Diary_SetSaveHeaderText_2_DE[] = "Herbst";
char s_Txt_Diary_SetSaveHeaderText_3_DE[] = "Winter";
char s_Txt_Diary_SetSaveHeaderText_4_DE[] = "%s. %s, Jahr %s";
char s_Txt_Diary_SetSaveHeaderText_IT[] = "Primavera";
char s_Txt_Diary_SetSaveHeaderText_1_IT[] = "Estate";
char s_Txt_Diary_SetSaveHeaderText_2_IT[] = "Autunno";
char s_Txt_Diary_SetSaveHeaderText_3_IT[] = "Inverno";
char s_Txt_Diary_SetSaveHeaderText_4_IT[] = "%s %s, anno %s";
char s_Txt_Diary_SetSaveHeaderText_ES[] = "Verano";
char s_Txt_Diary_SetSaveHeaderText_1_ES[] = "Oto\xc8o";
char s_Txt_Diary_SetSaveHeaderText_2_ES[] = "Invierno";
char s_Txt_Diary_SetSaveHeaderText_3_ES[] = "%s de %s, a\xc8o %s";
char s_Txt_Diary_SetSaveHeaderText_EN[] = "Spring";
char s_Txt_Diary_SetSaveHeaderText_1_EN[] = "Summer";
char s_Txt_Diary_SetSaveHeaderText_2_EN[] = "Autumn";
char s_Txt_Diary_SetSaveHeaderText_3_EN[] = "%s %s Year %s";
char s_Txt_Diary_InitGraphics_FR[] = "Charger";
char s_Txt_Diary_InitGraphics_1_FR[] = "Sauvegarder";
char s_Txt_Diary_InitGraphics_0[] = "Journal 1";
char s_Txt_Diary_InitGraphics_1[] = "Journal 2";
char s_Txt_Diary_InitGraphics_DE[] = "Laden";
char s_Txt_Diary_InitGraphics_1_DE[] = "Speichern";
char s_Txt_Diary_InitGraphics_2[] = "Tagebuch 1";
char s_Txt_Diary_InitGraphics_3[] = "Tagebuch 2";
char s_Txt_Diary_InitGraphics_IT[] = "Carica";
char s_Txt_Diary_InitGraphics_1_IT[] = "Salva";
char s_Txt_Diary_InitGraphics_4[] = "Diario 1";
char s_Txt_Diary_InitGraphics_5[] = "Diario 2";
char s_Txt_Diary_InitGraphics_ES[] = "Cargar";
char s_Txt_Diary_InitGraphics_1_ES[] = "Guardar";
char s_Txt_Diary_InitGraphics_EN[] = "Load";
char s_Txt_Diary_InitGraphics_1_EN[] = "Save";
char s_Txt_Diary_InitGraphics_6[] = "Diary 1";
char s_Txt_Diary_InitGraphics_7[] = "Diary 2";
char s_Txt_Diary_PostCancel_2_FR[] = "Pas de sauvegarde de donn\xc2" "es.";
char s_Txt_Diary_PostCancel_3_FR[] = "Pour charger cette sauvegarde,\nveuillez changer la langue\nde votre Nintendo DS.";
char s_Txt_Diary_PostCancel_4_FR[] = "Veux-tu charger ce fichier ?";
char s_Txt_Diary_PostCancel_2_DE[] = "Es gibt keine Speicherdaten.";
char s_Txt_Diary_PostCancel_3_DE[] = "Um diesen Spielstand zu laden,\n\xbfndere bitte die Sprach-\neinstellung deines Systems.";
char s_Txt_Diary_PostCancel_4_DE[] = "Diese Datei laden?";
char s_Txt_Diary_PostCancel_3_IT[] = "Nessun dato salvato.";
char s_Txt_Diary_PostCancel_4_IT[] = "Per caricare questa partita\ndevi cambiare la lingua nelle\nimpostazioni del Nintendo DS.";
char s_Txt_Diary_PostCancel_5_IT[] = "Caricare questo file?";
char s_Txt_Diary_PostCancel_2_ES[] = "No hay datos guardados.";
char s_Txt_Diary_PostCancel_3_ES[] = "Para cargar la partida\nguardada, cambia el idioma\ndel sistema Nintendo DS.";
char s_Txt_Diary_PostCancel_4_ES[] = "\xd3Quieres cargar este archivo?";
char s_Txt_Diary_PostCancel_2_EN[] = "There is no save data.";
char s_Txt_Diary_PostCancel_3_EN[] = "To load this save game file,\nplease change the language\nsetting of Nintendo DS system.";
char s_Txt_Diary_PostCancel_4_EN[] = "Do you want to load this file?";
char s_Txt_Diary_PostCancel_5_FR[] = "\xff \n\xff! Ferme \xff\"";
char s_Txt_Diary_PostCancel_5_DE[] = "\xff \n\"\xff!\" Bauernhof, \xff\"";
char s_Txt_Diary_PostCancel_6_IT[] = "\xff \n\xff! Fattoria \xff\"";
char s_Txt_Diary_PostCancel_5_ES[] = "\xff \n\xff! Granja \xff\"";
char s_Txt_Diary_PostCancel_5_EN[] = "\xff \n\xff! Farm \xff\"";
char s_Txt_Diary_PostCancel_6_FR[] = "Chargement en cours...";
char s_Txt_Diary_PostCancel_7_FR[] = "Sauvegarde en cours.\nMerci de patienter.";
char s_Txt_Diary_PostCancel_6_DE[] = "Diese Daten laden.";
char s_Txt_Diary_PostCancel_7_DE[] = "Speichervorgang... Bitte\nKonsole nicht ausschalten\noder Spiel entfernen.";
char s_Txt_Diary_PostCancel_7_IT[] = "Caricamento dati in corso.";
char s_Txt_Diary_PostCancel_6_ES[] = "Cargar estos datos.";
char s_Txt_Diary_PostCancel_6_EN[] = "Load this data.";
/* "" and two unreferenced words after the strings: a char array (own section) */
char s_EmptyString[12] = {0, 0, 0, 0, 4, 0, 0, 0, 2, 0, 0, 0};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
