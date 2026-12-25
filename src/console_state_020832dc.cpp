// States 0x2E..0x31: the four console mini games as full-screen states (game/ConsoleGame.h).
// Each state owns the 5-slot game object at +0xC (A: 0x2E, C: 0x2F, B: 0x30, D: 0x31), loads
// the backgrounds from /console/background.bin in its constructor and forwards the frame
// functions to the game; when the game is done it changes to the state given by its argument.

#include "game/ConsoleGame.h"
#include "game/GameData.h"
#include "game/ListMenu.h"
#include "game/ScriptVM.h"
#include "game/file_stream.h"

/* The argument of State::vfunc08 / vfunc0C / vfunc18: the game scene, script runner at +8. */
struct ConsoleScene {
    u8 unk0[8];
    ScriptRunner runner;  /* 0x8 */
};

/* Fields after the game object; the same in all four states (the argument block's words). */
struct ConsoleStateTail {
    int next;   /* +0x0: StateArg::sub.unkC; State_GetReturnState(next) is the next state */
    int kind;   /* +0x4: StateArg::sub.unk8 (0x11 = special) */
    int unk8;   /* +0x8: StateArg::sub.unk0 */
    int unkC;   /* +0xC: StateArg::sub.unk4 */
};

/* State 0x2E (vtable vtbl_ConsoleStateA). */
struct ConsoleStateA {
    void *vtable;           /* 0x0000 */
    int id;                 /* 0x0004 */
    StateMachine *owner;    /* 0x0008 */
    ConsoleGameA game;      /* 0x000C */
    ConsoleStateTail tail;  /* 0x93E4 */
};

/* State 0x30 (vtable vtbl_ConsoleStateB). */
struct ConsoleStateB {
    void *vtable;           /* 0x0000 */
    int id;                 /* 0x0004 */
    StateMachine *owner;    /* 0x0008 */
    ConsoleGameB game;      /* 0x000C */
    ConsoleStateTail tail;  /* 0xD534 */
};

/* State 0x2F (vtable vtbl_ConsoleStateC). */
struct ConsoleStateC {
    void *vtable;           /* 0x0000 */
    int id;                 /* 0x0004 */
    StateMachine *owner;    /* 0x0008 */
    ConsoleGameC game;      /* 0x000C */
    ConsoleStateTail tail;  /* 0x9520 */
};

/* State 0x31 (vtable vtbl_ConsoleStateD). */
struct ConsoleStateD {
    void *vtable;           /* 0x0000 */
    int id;                 /* 0x0004 */
    StateMachine *owner;    /* 0x0008 */
    ConsoleGameD game;      /* 0x000C */
    ConsoleStateTail tail;  /* 0x71A8 */
};

/* FileObj opened in its (inline) constructor: the path is loaded before the vptr store. */
struct PathFile : FileObj {
    PathFile(const char *path) { Open(path); }
};

/* Argument words, read through by-value copies of StateArgSub (four ldm/stm copies). */
static inline int ArgWord0(StateArgSub s) { return s.unk0; }
static inline int ArgWord4(StateArgSub s) { return s.unk4; }
static inline int ArgWord8(StateArgSub s) { return s.unk8; }
static inline int ArgWordC(StateArgSub s) { return s.unkC; }

/* NitroSDK 2D register inlines (GX.h / GX_bgcnt.h / GX_g2.h). */
#define REG_GX_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_GXS_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_G2S_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_G2S_BG1CNT (*(volatile u16 *)0x0400100a)
#define REG_G2S_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_G2S_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_G2S_BG0OFS (*(volatile u32 *)0x04001010)
#define REG_G2S_BG1OFS (*(volatile u32 *)0x04001014)
#define REG_G2S_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_G2S_BG3OFS (*(volatile u32 *)0x0400101c)

static inline void GXS_SetVisiblePlane(int plane) {
    REG_GXS_DISPCNT = (u32)((REG_GXS_DISPCNT & ~0x1f00) | (plane << 8));
}
static inline void GX_SetBGScrOffset(int offset) {
    REG_GX_DISPCNT = (u32)((REG_GX_DISPCNT & ~0x38000000) | (offset << 27));
}
static inline void GX_SetBGCharOffset(int offset) {
    REG_GX_DISPCNT = (u32)((REG_GX_DISPCNT & ~0x07000000) | (offset << 24));
}
static inline void GXS_SetOBJVRamModeChar(int mode) {
    REG_GXS_DISPCNT = (u32)(REG_GXS_DISPCNT & ~(0x00300000 | 0x10) | mode);
}
static inline void G2S_SetBG0Control(int screenSize, int colorMode, int screenBase, int charBase, int extPltt) {
    REG_G2S_BG0CNT = (u16)((REG_G2S_BG0CNT & (0x3 | 0x40)) | (screenSize << 14) | (colorMode << 7) |
                           (screenBase << 8) | (charBase << 2) | (extPltt << 13));
}
static inline void G2S_SetBG1Control(int screenSize, int colorMode, int screenBase, int charBase, int extPltt) {
    REG_G2S_BG1CNT = (u16)((REG_G2S_BG1CNT & (0x3 | 0x40)) | (screenSize << 14) | (colorMode << 7) |
                           (screenBase << 8) | (charBase << 2) | (extPltt << 13));
}
static inline void G2S_SetBG2ControlText(int screenSize, int colorMode, int screenBase, int charBase) {
    REG_G2S_BG2CNT = (u16)((REG_G2S_BG2CNT & ((0x3 | 0x40))) | (screenSize << 14) | (colorMode << 7) |
                           (screenBase << 8) | (charBase << 2));
}
static inline void G2S_SetBG3ControlText(int screenSize, int colorMode, int screenBase, int charBase) {
    REG_G2S_BG3CNT = (u16)((REG_G2S_BG3CNT & ((0x3 | 0x40))) | (screenSize << 14) | (colorMode << 7) |
                           (screenBase << 8) | (charBase << 2));
}
static inline void G2S_SetBG0Priority(int priority) {
    REG_G2S_BG0CNT = (u16)((REG_G2S_BG0CNT & ~0x3) | (priority << 0));
}
static inline void G2S_SetBG1Priority(int priority) {
    REG_G2S_BG1CNT = (u16)((REG_G2S_BG1CNT & ~0x3) | (priority << 0));
}
static inline void G2S_SetBG2Priority(int priority) {
    REG_G2S_BG2CNT = (u16)((REG_G2S_BG2CNT & ~0x3) | (priority << 0));
}
static inline void G2S_SetBG3Priority(int priority) {
    REG_G2S_BG3CNT = (u16)((REG_G2S_BG3CNT & ~0x3) | (priority << 0));
}
static inline void G2S_SetBG0Offset(int h, int v) {
    REG_G2S_BG0OFS = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}
static inline void G2S_SetBG1Offset(int h, int v) {
    REG_G2S_BG1OFS = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}
static inline void G2S_SetBG2Offset(int h, int v) {
    REG_G2S_BG2OFS = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}
static inline void G2S_SetBG3Offset(int h, int v) {
    REG_G2S_BG3OFS = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}

/* Sub screen BGs of the console states: BG3 frame, BG2 game BG, BG1 animal, BG0 text. */
static inline void ConsoleSetupBGs() {
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    G2S_SetBG3ControlText(0, 0, 0xc, 0);
    G2S_SetBG3Priority(3);
    G2S_SetBG2ControlText(0, 0, 0xd, 4);
    G2S_SetBG2Priority(2);
    G2S_SetBG1Control(0, 0, 0xe, 2, 0);
    G2S_SetBG1Priority(1);
    G2S_SetBG0Control(2, 0, 0x1c, 6, 0);
    G2S_SetBG0Priority(0);
}

static inline void ConsoleResetOffsets() {
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG1Offset(0, 0);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG3Offset(0, 0);
}

CG_ASSERT_OFFSET(ConsoleStateA, tail, 0x93E4);
CG_ASSERT_OFFSET(ConsoleStateB, tail, 0xD534);
CG_ASSERT_OFFSET(ConsoleStateC, tail, 0x9520);
CG_ASSERT_OFFSET(ConsoleStateD, tail, 0x71A8);

extern "C" {

extern u32 s_ConsoleStateA_Construct_0[];
extern u32 s_ConsoleScreenGameA_Start_0[];
extern u32 s_BackgroundState_Construct_0[];
extern u32 s_BackgroundState_Construct_1[];
extern const char *s_ConsoleGamePathByLang[];
extern char vtbl_State[];
extern char vtbl_ClosingFile[];
extern char vtbl_ConsoleStateD[];
extern char vtbl_ConsoleStateC[];
extern char vtbl_ConsoleStateB[];
extern char vtbl_ConsoleStateA[];
extern char vtbl_ConsoleGameA[];
extern u8 g_TextLanguage;
extern GameData *g_GameData;
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void State_Dtor(void *self);
int State_GetReturnState(int);
ConsoleGameA *ConsoleGameA_Construct(ConsoleGameA *self);
ConsoleGameA *ConsoleGameA_Dtor(ConsoleGameA *self);
ConsoleGameB *ConsoleGameB_Construct(ConsoleGameB *self);
ConsoleGameB *ConsoleGameB_Dtor(ConsoleGameB *self);
ConsoleGameC *ConsoleGameC_Construct(ConsoleGameC *self);
ConsoleGameC *ConsoleGameC_Dtor(ConsoleGameC *self);
ConsoleGameD *ConsoleGameD_Construct(ConsoleGameD *self);
ConsoleGameD *ConsoleGameD_Dtor(ConsoleGameD *self);
void Console_FillBgScreen(int bg, int a1, int a2);
void Console_ApplyColourMask(int kind, void *buf);


BOOL _Z12GetEventFlagj(u32 id);
int GameVar_Get(int id);
void Fade_Start(int a0, int a1, int a2);
BOOL Fade_IsActive(int a0);
void *_Znwm(u32 size);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void Pal_LoadBg(void *src, int a1, int size, int a3);
void Pal_LoadObj(void *src, int a1, int size, int a3);
void Sound_LoadWaveArc(int bgm);
void Sound_PlaySeq(int se, int a1);
void Sound_StopSeq(int a0, int a1);
void Sound_RestoreHeapState(void);
void Sound_StopStream(int a0);
int Sound_GetBgm(void);
void Entity_LoadAnimalGfx(void *entity, int a1, int a2);
int FieldScene_GetBgm(ConsoleScene *scene);
void *FieldScene_GetEntity(ConsoleScene *scene, int which);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
void GXS_LoadOBJ(const void *src, u32 offset, u32 size);
void GXS_LoadBG0Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG3Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);

/* Archive index of the game language (E/F/G/I/S -> 0/1/2/3/0... see s_ConsoleGamePathByLang). */
static inline void ConsoleSetLanguage() {
    u8 lang = g_GameData->language;
    if (lang == 3) {
        g_TextLanguage = 2;
    } else if (lang == 5) {
        g_TextLanguage = 1;
    } else if (lang == 4) {
        g_TextLanguage = 3;
    } else {
        g_TextLanguage = 0;
    }
}

static inline int AnimalKind(int id) { return g_GameData->animals[id - 0x37].a.k2.mask; }

/* Console BGM 0x2A. */
static inline void ConsoleStartBgm() {
    if (Sound_GetBgm() == 0x21) {
        Sound_StopStream(0);
    } else {
        Sound_StopSeq(0, 0);
    }
    Sound_RestoreHeapState();
    Sound_LoadWaveArc(0x2a);
    Sound_PlaySeq(0x2a, 0);
}

}  // extern "C"

/*
 * Data of the TU [DP2] (tools/datapass/autoall.py objects), defined *before the first function*
 * [MID]: the path literal of the four constructors (data_0218889c, the last .data object) is emitted
 * when the first constructor is compiled, so everything in front of it must precede the functions.
 * Objects before the first function are reordered (globals_data.md [DP]: equal sizes x0..x(n-1) come
 * out as x(n-2)..x0, x(n-1); smaller first), hence the order C, D, B of the three 0x34 vtables.
 * A namespace view: the code keeps its own declarations of these names.
 */
namespace dp_head {
extern "C" {
void ConsoleStateD_Dtor(void);
void ConsoleStateD_DeletingDtor(void);
void ConsoleStateD_Update(void);
void ConsoleStateD_DrawSub(void);
void State_DefaultDrawMain(void);
void ConsoleStateD_VBlank(void);
void ConsoleStateD_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void State_DefaultOnMessage(void);
void ConsoleStateC_Dtor(void);
void ConsoleStateC_DeletingDtor(void);
void ConsoleStateC_Update(void);
void ConsoleStateC_DrawSub(void);
void ConsoleStateC_VBlank(void);
void ConsoleStateC_PostVBlank(void);
void ConsoleStateB_Dtor(void);
void ConsoleStateB_DeletingDtor(void);
void ConsoleStateB_Update(void);
void ConsoleStateB_DrawSub(void);
void ConsoleStateB_VBlank(void);
void ConsoleStateB_PostVBlank(void);
void ConsoleStateA_Dtor(void);
void ConsoleStateA_DeletingDtor(void);
void ConsoleStateA_Update(void);
void ConsoleStateA_DrawSub(void);
void ConsoleStateA_VBlank(void);
void ConsoleStateA_PostVBlank(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
#pragma explicit_zero_data on
extern const u32 s_ConsoleStateA_Construct_0[] = {
    0x00008000, 0x00008000, 0x00010000, 0x00008000, 0x00018000, 0x00008000, 0x00020000, 0x00008000,
    0x00028000, 0x00008000,
};
u32 data_02188770[] = {
    0xffff0000, 0x00000004, 0x00000052, 0x00000037, 0x00000002, 0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_ConsoleStateC[] = {
    (void *)ConsoleStateC_Dtor, (void *)ConsoleStateC_DeletingDtor, (void *)ConsoleStateC_Update,
    (void *)ConsoleStateC_DrawSub, (void *)State_DefaultDrawMain, (void *)ConsoleStateC_VBlank,
    (void *)ConsoleStateC_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage, NULL,
    NULL,
};
void *vtbl_ConsoleStateD[] = {
    (void *)ConsoleStateD_Dtor, (void *)ConsoleStateD_DeletingDtor, (void *)ConsoleStateD_Update,
    (void *)ConsoleStateD_DrawSub, (void *)State_DefaultDrawMain, (void *)ConsoleStateD_VBlank,
    (void *)ConsoleStateD_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage, NULL,
    NULL,
};
void *vtbl_ConsoleStateB[] = {
    (void *)ConsoleStateB_Dtor, (void *)ConsoleStateB_DeletingDtor, (void *)ConsoleStateB_Update,
    (void *)ConsoleStateB_DrawSub, (void *)State_DefaultDrawMain, (void *)ConsoleStateB_VBlank,
    (void *)ConsoleStateB_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage, NULL,
    NULL,
};
void *vtbl_ConsoleStateA[] = {
    (void *)ConsoleStateA_Dtor, (void *)ConsoleStateA_DeletingDtor, (void *)ConsoleStateA_Update,
    (void *)ConsoleStateA_DrawSub, (void *)State_DefaultDrawMain, (void *)ConsoleStateA_VBlank,
    (void *)ConsoleStateA_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage, NULL,
    NULL, NULL, (void *)State_DeletingDtor,
    (void *)State_DefaultUpdate, (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain,
    (void *)State_DefaultVBlank, (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay,
    (void *)State_DefaultVfunc20, (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage,
    NULL, NULL, (void *)_ZN11ClosingFileD1Ev,
    (void *)_ZN11ClosingFileD0Ev,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_head

extern "C" {
// 0x020832dc
/*
 * Constructor of state 0x2E: copies the argument words, sets up the sub-screen BGs, loads the
 * graphics from /console/background.bin and the per-language archive, starts game A. The path is a
 * string literal (loaded into a callee-saved register before FileObj_Init; the literal is
 * data_0218889c, emitted after the dp_head objects).
 */
ConsoleStateA *ConsoleStateA_Construct(ConsoleStateA *self, StateMachine *owner, StateArg *arg) {
    self->vtable = vtbl_State;
    self->id = 0x2e;
    self->owner = owner;
    self->vtable = vtbl_ConsoleStateA;
    ConsoleGameA_Construct(&self->game);
    self->tail.kind = ArgWord8(arg->sub);
    self->tail.unk8 = ArgWord0(arg->sub);
    self->tail.unkC = ArgWord4(arg->sub);
    self->tail.next = ArgWordC(arg->sub);
    if (self->tail.kind == 0x11) {
        GXS_SetVisiblePlane(0x1f);
    } else {
        GXS_SetVisiblePlane(0x1d);
    }
    ConsoleSetLanguage();
    ConsoleSetupBGs();

    u8 *buf = (u8 *)_Znwm(0x6620);
    PathFile f1("/console/background.bin");
    FileObj_Seek(&f1, self->tail.unk8 * 0x6620, 0);
    f1.Read(0x6620, buf);
    DC_FlushRange(buf, 0x6620);
    GXS_LoadBG3Char(buf + 0x620, 0, 0x6000);
    Console_FillBgScreen(3, 4, 0);
    _ZdlPv(buf);

    buf = (u8 *)_Znam(0x8000);
    PathFile f2(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f2, s_ConsoleScreenGameA_Start_0[self->tail.kind * 2], 0);
    f2.Read(s_ConsoleScreenGameA_Start_0[self->tail.kind * 2 + 1], buf);
    DC_FlushRange(buf, 0x8000);
    GXS_LoadBG2Char(buf, 0, 0x8000);
    Console_FillBgScreen(2, 0xc, 0);
    _ZdaPv(buf);

    if (self->tail.kind == 0x11) {
        buf = (u8 *)_Znam(0x8000);
        PathFile f3(s_ConsoleGamePathByLang[g_TextLanguage]);
        FileObj_Seek(&f3, 0x158000, 0);
        f3.Read(0x8000, buf);
        Console_ApplyColourMask(AnimalKind(*(volatile int *)&self->tail.unkC), buf);
        DC_FlushRange(buf, 0x6000);
        GXS_LoadBG1Char(buf, 0, 0x6000);
        Console_FillBgScreen(1, 0xc, 0);
        _ZdaPv(buf);
    }

    buf = (u8 *)_Znam(0x8000);
    PathFile f4(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f4, s_ConsoleStateA_Construct_0[g_GameData->language * 2 - 2], 0);
    f4.Read(s_ConsoleStateA_Construct_0[g_GameData->language * 2 - 1], buf);
    DC_FlushRange(buf, 0x6000);
    GXS_LoadBG0Char(buf, 0, 0x6000);
    _ZdaPv(buf);

    GXS_SetOBJVRamModeChar(0);
    buf = (u8 *)_Znam(0x8000);
    PathFile f5(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f5, 0x30000, 0);
    f5.Read(0x8000, buf);
    DC_FlushRange(buf, 0x8000);
    GXS_LoadOBJ(buf, 0, 0x8000);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x800);
    PathFile f6(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f6, s_BackgroundState_Construct_0[self->tail.kind * 2], 0);
    f6.Read(s_BackgroundState_Construct_0[self->tail.kind * 2 + 1], buf);
    Pal_LoadBg(buf, 0, 0x200, 0);
    Pal_LoadObj(buf, 0, 0x200, 0);
    _ZdaPv(buf);

    self->game.V()->Init(self->tail.kind, self->tail.unkC);
    Fade_Start(1, 1, 0);
    ConsoleResetOffsets();
    ConsoleStartBgm();
    return self;
}



// 0x020839c8
ConsoleStateA *ConsoleStateA_Dtor(ConsoleStateA *self) {
    ConsoleGameA_Dtor(&self->game);
    State_Dtor(self);
    return self;
}

// 0x020839e8
ConsoleStateA *ConsoleStateA_DeletingDtor(ConsoleStateA *self) {
    ConsoleGameA_Dtor(&self->game);
    State_Dtor(self);
    _ZdlPv(self);
    return self;
}

// 0x02083a10
void ConsoleStateA_DrawSub(ConsoleStateA *self, void *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    self->game.V()->Update(scene);
}

// 0x02083a44
void ConsoleStateA_VBlank(ConsoleStateA *self) {
    self->game.V()->Draw();
}

// 0x02083a58
/* vfunc18: when the game is done, maybe starts the score scripts, leaves and restores the BGM. */
void ConsoleStateA_PostVBlank(ConsoleStateA *self, ConsoleScene *scene) {
    if (self->game.done != 1) {
        return;
    }
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->game.scriptsAllowed) {
        if (GameVar_Get(0xb7) >= 50 && !_Z12GetEventFlagj(0x74)) {
            ScriptMgr_RunScript(&scene->runner, 0x74, 0, 0, 0, 0, 0, 0, 0);
        }
        if (GameVar_Get(0xb7) >= 100 && !_Z12GetEventFlagj(0x75)) {
            ScriptMgr_RunScript(&scene->runner, 0x75, 0, 0, 0, 0, 0, 0, 0);
        }
        if (GameVar_Get(0xb7) >= 300 && !_Z12GetEventFlagj(0x76)) {
            ScriptMgr_RunScript(&scene->runner, 0x76, 0, 0, 0, 0, 0, 0, 0);
        }
        if (GameVar_Get(0xb7) >= 500 && !_Z12GetEventFlagj(0x77)) {
            ScriptMgr_RunScript(&scene->runner, 0x77, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    StateArg arg;
    arg.unk0 = 0;
    StateMachine_ChangeState(self->owner, State_GetReturnState(self->tail.next), &arg, 0);
    int bgm = FieldScene_GetBgm(scene);
    Sound_StopSeq(0, 0);
    Sound_RestoreHeapState();
    Sound_LoadWaveArc(bgm);
    Sound_PlaySeq(bgm, 0);
}

// 0x02083c20
ConsoleStateB *ConsoleStateB_Construct(ConsoleStateB *self, StateMachine *owner, StateArg *arg) {
    self->vtable = vtbl_State;
    self->id = 0x30;
    self->owner = owner;
    self->vtable = vtbl_ConsoleStateB;
    ConsoleGameB_Construct(&self->game);
    self->tail.kind = ArgWord8(arg->sub);
    self->tail.unk8 = ArgWord0(arg->sub);
    self->tail.unkC = ArgWord4(arg->sub);
    self->tail.next = ArgWordC(arg->sub);
    if (self->tail.kind == 0x11) {
        GXS_SetVisiblePlane(0x1f);
    } else {
        GXS_SetVisiblePlane(0x1d);
    }
    ConsoleSetupBGs();

    u8 *buf = (u8 *)_Znwm(0x6620);
    PathFile f1("/console/background.bin");
    FileObj_Seek(&f1, self->tail.unk8 * 0x6620, 0);
    f1.Read(0x6620, buf);
    DC_FlushRange(buf, 0x6620);
    GXS_LoadBG3Char(buf + 0x620, 0, 0x6000);
    Console_FillBgScreen(3, 4, 0);
    _ZdlPv(buf);

    buf = (u8 *)_Znam(0x8000);
    PathFile f2(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f2, s_BackgroundState_Construct_1[self->tail.kind * 2], 0);
    f2.Read(s_BackgroundState_Construct_1[self->tail.kind * 2 + 1], buf);
    DC_FlushRange(buf, 0x8000);
    GXS_LoadBG2Char(buf, 0, 0x8000);
    Console_FillBgScreen(2, 5, 0);
    _ZdaPv(buf);

    if (self->tail.kind == 0x11) {
        buf = (u8 *)_Znam(0x8000);
        PathFile f3(s_ConsoleGamePathByLang[g_TextLanguage]);
        FileObj_Seek(&f3, 0x138000, 0);
        f3.Read(0x8000, buf);
        DC_FlushRange(buf, 0x6000);
        GXS_LoadBG1Char(buf, 0, 0x6000);
        Console_FillBgScreen(1, 5, 0);
        _ZdaPv(buf);
    }

    buf = (u8 *)_Znam(0x8000);
    PathFile f4(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f4, s_ConsoleStateA_Construct_0[g_GameData->language * 2 - 2], 0);
    f4.Read(s_ConsoleStateA_Construct_0[g_GameData->language * 2 - 1], buf);
    DC_FlushRange(buf, 0x6000);
    GXS_LoadBG0Char(buf, 0, 0x6000);
    _ZdaPv(buf);

    GXS_SetOBJVRamModeChar(0);
    buf = (u8 *)_Znam(0x8000);
    PathFile f5(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f5, 0x30000, 0);
    f5.Read(0x8000, buf);
    DC_FlushRange(buf, 0x8000);
    GXS_LoadOBJ(buf, 0, 0x8000);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x800);
    PathFile f6(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f6, s_BackgroundState_Construct_0[self->tail.kind * 2], 0);
    f6.Read(s_BackgroundState_Construct_0[self->tail.kind * 2 + 1], buf);
    Pal_LoadBg(buf, 0, 0x200, 0);
    Pal_LoadObj(buf, 0, 0x200, 0);
    _ZdaPv(buf);

    self->game.V()->Init(self->tail.kind, self->tail.unkC);
    Fade_Start(1, 1, 0);
    ConsoleResetOffsets();
    ConsoleStartBgm();
    return self;
}

// 0x02084278
ConsoleStateB *ConsoleStateB_Dtor(ConsoleStateB *self) {
    ConsoleGameB_Dtor(&self->game);
    State_Dtor(self);
    return self;
}

// 0x02084298
ConsoleStateB *ConsoleStateB_DeletingDtor(ConsoleStateB *self) {
    ConsoleGameB_Dtor(&self->game);
    State_Dtor(self);
    _ZdlPv(self);
    return self;
}

// 0x020842c0
void ConsoleStateB_DrawSub(ConsoleStateB *self, void *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    self->game.V()->Update(scene);
}

// 0x020842f4
void ConsoleStateB_VBlank(ConsoleStateB *self) {
    self->game.V()->Draw();
}

// 0x02084308
void ConsoleStateB_PostVBlank(ConsoleStateB *self, ConsoleScene *scene) {
    if (self->game.done != 1) {
        return;
    }
    if (Fade_IsActive(0)) {
        return;
    }
    AnimalRefView animal;
    AnimalRef_Init(&animal, self->tail.unkC);
    int mood = 0;
    if (!animal.Data()->vfunc0C()) {
        if (animal.Data()->vfunc14()) {
            mood = 4;
        } else if (animal.Data()->vfunc34()) {
            mood = 1;
        } else if (animal.Data()->vfunc38()) {
            mood = 3;
        } else {
            mood = 2;
        }
    }
    Entity_LoadAnimalGfx(FieldScene_GetEntity(scene, self->tail.unkC), mood + 0xc, 1);
    if (self->game.scriptsAllowed) {
        if (GameVar_Get(0xb9) >= 100 && !_Z12GetEventFlagj(0x7b)) {
            ScriptMgr_RunScript(&scene->runner, 0x7b, 0, 0, 0, 0, 0, 0, 0);
        }
        if (GameVar_Get(0xb9) >= 300 && !_Z12GetEventFlagj(0x7c)) {
            ScriptMgr_RunScript(&scene->runner, 0x7c, 0, 0, 0, 0, 0, 0, 0);
        }
        if (GameVar_Get(0xb9) >= 700 && !_Z12GetEventFlagj(0x7d)) {
            ScriptMgr_RunScript(&scene->runner, 0x7d, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    StateArg arg;
    arg.unk0 = 0;
    StateMachine_ChangeState(self->owner, State_GetReturnState(self->tail.next), &arg, 0);
    int bgm = FieldScene_GetBgm(scene);
    Sound_StopSeq(0, 0);
    Sound_RestoreHeapState();
    Sound_LoadWaveArc(bgm);
    Sound_PlaySeq(bgm, 0);
    AnimalRef_Destroy(&animal);
}

// 0x0208452c
/* Animal accessor slots returning 0 (vtables at 0x021890A4 ...). */
int AnimalCommon_SheepIsFullyShorn(void *self) {
    return 0;
}

// 0x02084534
int AnimalCommon_IsPregnant(void *self) {
    return 0;
}

// 0x0208453c
ConsoleStateC *ConsoleStateC_Construct(ConsoleStateC *self, StateMachine *owner, StateArg *arg) {
    self->vtable = vtbl_State;
    self->id = 0x2f;
    self->owner = owner;
    self->vtable = vtbl_ConsoleStateC;
    ConsoleGameC_Construct(&self->game);
    self->tail.kind = ArgWord8(arg->sub);
    self->tail.unk8 = ArgWord0(arg->sub);
    self->tail.unkC = ArgWord4(arg->sub);
    self->tail.next = ArgWordC(arg->sub);
    if (self->tail.kind == 0x11) {
        GXS_SetVisiblePlane(0x1f);
    } else {
        GXS_SetVisiblePlane(0x1d);
    }
    ConsoleSetupBGs();

    u8 *buf = (u8 *)_Znwm(0x6620);
    PathFile f1("/console/background.bin");
    FileObj_Seek(&f1, self->tail.unk8 * 0x6620, 0);
    f1.Read(0x6620, buf);
    DC_FlushRange(buf, 0x6620);
    GXS_LoadBG3Char(buf + 0x620, 0, 0x6000);
    Console_FillBgScreen(3, 4, 0);
    _ZdlPv(buf);

    buf = (u8 *)_Znam(0x8000);
    PathFile f2(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f2, s_BackgroundState_Construct_1[self->tail.kind * 2], 0);
    f2.Read(s_BackgroundState_Construct_1[self->tail.kind * 2 + 1], buf);
    DC_FlushRange(buf, 0x8000);
    GXS_LoadBG2Char(buf, 0, 0x8000);
    Console_FillBgScreen(2, 5, 0);
    _ZdaPv(buf);

    if (self->tail.kind == 0x11) {
        buf = (u8 *)_Znam(0x8000);
        PathFile f3(s_ConsoleGamePathByLang[g_TextLanguage]);
        FileObj_Seek(&f3, 0x138000, 0);
        f3.Read(0x8000, buf);
        DC_FlushRange(buf, 0x6000);
        GXS_LoadBG1Char(buf, 0, 0x6000);
        Console_FillBgScreen(1, 5, 0);
        _ZdaPv(buf);
    }

    buf = (u8 *)_Znam(0x8000);
    PathFile f4(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f4, s_ConsoleStateA_Construct_0[g_GameData->language * 2 - 2], 0);
    f4.Read(s_ConsoleStateA_Construct_0[g_GameData->language * 2 - 1], buf);
    DC_FlushRange(buf, 0x6000);
    GXS_LoadBG0Char(buf, 0, 0x6000);
    _ZdaPv(buf);

    GXS_SetOBJVRamModeChar(0);
    buf = (u8 *)_Znam(0x8000);
    PathFile f5(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f5, 0x30000, 0);
    f5.Read(0x8000, buf);
    DC_FlushRange(buf, 0x8000);
    GXS_LoadOBJ(buf, 0, 0x8000);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x800);
    PathFile f6(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f6, s_BackgroundState_Construct_0[self->tail.kind * 2], 0);
    f6.Read(s_BackgroundState_Construct_0[self->tail.kind * 2 + 1], buf);
    Pal_LoadBg(buf, 0, 0x200, 0);
    Pal_LoadObj(buf, 0, 0x200, 0);
    _ZdaPv(buf);

    self->game.V()->Init(self->tail.kind, self->tail.unkC);
    Fade_Start(1, 1, 0);
    ConsoleResetOffsets();
    ConsoleStartBgm();
    return self;
}

// 0x02084b94
ConsoleStateC *ConsoleStateC_Dtor(ConsoleStateC *self) {
    ConsoleGameC_Dtor(&self->game);
    State_Dtor(self);
    return self;
}

// 0x02084bb4
ConsoleStateC *ConsoleStateC_DeletingDtor(ConsoleStateC *self) {
    ConsoleGameC_Dtor(&self->game);
    State_Dtor(self);
    _ZdlPv(self);
    return self;
}

// 0x02084bdc
void ConsoleStateC_DrawSub(ConsoleStateC *self, void *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    self->game.V()->Update(scene);
}

// 0x02084c10
void ConsoleStateC_VBlank(ConsoleStateC *self) {
    self->game.V()->Draw();
}

// 0x02084c24
void ConsoleStateC_PostVBlank(ConsoleStateC *self, ConsoleScene *scene) {
    if (self->game.done != 1) {
        return;
    }
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->game.scriptsAllowed) {
        if (GameVar_Get(0xb8) >= 100 && !_Z12GetEventFlagj(0x7e)) {
            ScriptMgr_RunScript(&scene->runner, 0x7e, 0, 0, 0, 0, 0, 0, 0);
        }
        if (GameVar_Get(0xb8) >= 300 && !_Z12GetEventFlagj(0x7f)) {
            ScriptMgr_RunScript(&scene->runner, 0x7f, 0, 0, 0, 0, 0, 0, 0);
        }
        if (GameVar_Get(0xb8) >= 700 && !_Z12GetEventFlagj(0x80)) {
            ScriptMgr_RunScript(&scene->runner, 0x80, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    StateArg arg;
    arg.unk0 = 0;
    StateMachine_ChangeState(self->owner, State_GetReturnState(self->tail.next), &arg, 0);
    int bgm = FieldScene_GetBgm(scene);
    Sound_StopSeq(0, 0);
    Sound_RestoreHeapState();
    Sound_LoadWaveArc(bgm);
    Sound_PlaySeq(bgm, 0);
}

// 0x02084da4
ConsoleStateD *ConsoleStateD_Construct(ConsoleStateD *self, StateMachine *owner, StateArg *arg) {
    self->vtable = vtbl_State;
    self->id = 0x31;
    self->owner = owner;
    self->vtable = vtbl_ConsoleStateD;
    ConsoleGameD_Construct(&self->game);
    self->tail.kind = ArgWord8(arg->sub);
    self->tail.unk8 = ArgWord0(arg->sub);
    self->tail.unkC = ArgWord4(arg->sub);
    self->tail.next = ArgWordC(arg->sub);
    if (self->tail.kind == 0x11) {
        GXS_SetVisiblePlane(0x1f);
    } else {
        GXS_SetVisiblePlane(0x1d);
    }
    ConsoleSetupBGs();

    u8 *buf = (u8 *)_Znwm(0x6620);
    PathFile f1("/console/background.bin");
    FileObj_Seek(&f1, self->tail.unk8 * 0x6620, 0);
    f1.Read(0x6620, buf);
    DC_FlushRange(buf, 0x6620);
    GXS_LoadBG3Char(buf + 0x620, 0, 0x6000);
    Console_FillBgScreen(3, 4, 0);
    _ZdlPv(buf);

    buf = (u8 *)_Znam(0x8000);
    PathFile f2(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f2, s_BackgroundState_Construct_1[self->tail.kind * 2], 0);
    f2.Read(s_BackgroundState_Construct_1[self->tail.kind * 2 + 1], buf);
    DC_FlushRange(buf, 0x8000);
    GXS_LoadBG2Char(buf, 0, 0x8000);
    Console_FillBgScreen(2, 5, 0);
    _ZdaPv(buf);

    if (self->tail.kind == 0x11) {
        buf = (u8 *)_Znam(0x8000);
        PathFile f3(s_ConsoleGamePathByLang[g_TextLanguage]);
        FileObj_Seek(&f3, 0x138000, 0);
        f3.Read(0x8000, buf);
        Console_ApplyColourMask(AnimalKind(*(volatile int *)&self->tail.unkC), buf);
        DC_FlushRange(buf, 0x6000);
        GXS_LoadBG1Char(buf, 0, 0x6000);
        Console_FillBgScreen(1, 5, 0);
        _ZdaPv(buf);
    }

    buf = (u8 *)_Znam(0x8000);
    PathFile f4(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f4, s_ConsoleStateA_Construct_0[g_GameData->language * 2 - 2], 0);
    f4.Read(s_ConsoleStateA_Construct_0[g_GameData->language * 2 - 1], buf);
    DC_FlushRange(buf, 0x6000);
    GXS_LoadBG0Char(buf, 0, 0x6000);
    _ZdaPv(buf);

    GXS_SetOBJVRamModeChar(0);
    buf = (u8 *)_Znam(0x8000);
    PathFile f5(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f5, 0x30000, 0);
    f5.Read(0x8000, buf);
    DC_FlushRange(buf, 0x8000);
    GXS_LoadOBJ(buf, 0, 0x8000);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x800);
    PathFile f6(s_ConsoleGamePathByLang[g_TextLanguage]);
    FileObj_Seek(&f6, s_BackgroundState_Construct_0[self->tail.kind * 2], 0);
    f6.Read(s_BackgroundState_Construct_0[self->tail.kind * 2 + 1], buf);
    Pal_LoadBg(buf, 0, 0x200, 0);
    Pal_LoadObj(buf, 0, 0x200, 0);
    _ZdaPv(buf);

    self->game.V()->Init(self->tail.kind, self->tail.unkC);
    Fade_Start(1, 1, 0);
    ConsoleResetOffsets();
    ConsoleStartBgm();
    return self;
}

// 0x02085430
ConsoleStateD *ConsoleStateD_Dtor(ConsoleStateD *self) {
    ConsoleGameD_Dtor(&self->game);
    State_Dtor(self);
    return self;
}

// 0x02085450
ConsoleStateD *ConsoleStateD_DeletingDtor(ConsoleStateD *self) {
    ConsoleGameD_Dtor(&self->game);
    State_Dtor(self);
    _ZdlPv(self);
    return self;
}

// 0x02085478
void ConsoleStateD_DrawSub(ConsoleStateD *self, void *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    self->game.V()->Update(scene);
}

// 0x020854ac
void ConsoleStateD_VBlank(ConsoleStateD *self) {
    self->game.V()->Draw();
}

// 0x020854c0
void ConsoleStateD_PostVBlank(ConsoleStateD *self, ConsoleScene *scene) {
    if (self->game.done != 1) {
        return;
    }
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->game.unk719A) {
        if (GameVar_Get(0xb5) >= 50 && !_Z12GetEventFlagj(0x70)) {
            ScriptMgr_RunScript(&scene->runner, 0x70, 0, 0, 0, 0, 0, 0, 0);
        }
        if (GameVar_Get(0xb5) >= 100 && !_Z12GetEventFlagj(0x71)) {
            ScriptMgr_RunScript(&scene->runner, 0x71, 0, 0, 0, 0, 0, 0, 0);
        }
        if (GameVar_Get(0xb5) >= 300 && !_Z12GetEventFlagj(0x72)) {
            ScriptMgr_RunScript(&scene->runner, 0x72, 0, 0, 0, 0, 0, 0, 0);
        }
        if (GameVar_Get(0xb5) >= 500 && !_Z12GetEventFlagj(0x73)) {
            ScriptMgr_RunScript(&scene->runner, 0x73, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    StateArg arg;
    arg.unk0 = 0;
    StateMachine_ChangeState(self->owner, State_GetReturnState(self->tail.next), &arg, 0);
    int bgm = FieldScene_GetBgm(scene);
    Sound_StopSeq(0, 0);
    Sound_RestoreHeapState();
    Sound_LoadWaveArc(bgm);
    Sound_PlaySeq(bgm, 0);
}

// 0x02085688
/* vfunc08 of the four states: always 1. */
int ConsoleStateA_Update(ConsoleStateA *self, void *scene) {
    return 1;
}

// 0x02085690
int ConsoleStateB_Update(ConsoleStateB *self, void *scene) {
    return 1;
}

// 0x02085698
int ConsoleStateC_Update(ConsoleStateC *self, void *scene) {
    return 1;
}

// 0x020856a0
int ConsoleStateD_Update(ConsoleStateD *self, void *scene) {
    return 1;
}

// 0x020856a8
/* ConsoleGameA constructor. */
ConsoleGameA *ConsoleGameA_Construct(ConsoleGameA *self) {
    self->vtable = vtbl_ConsoleGameA;
    ConsoleSprite *p = self->sprites;
    do {
        p->unk08 = 0;
        p->unk0C = 0;
        p->unk0D = 0;
        p->unk0E = 1;
        p->unk0F = 0;
        p->unk10 = 0;
        p++;
    } while (p < self->sprites + 127);
    self->obj15D8.unk08 = 0;
    self->obj15D8.unk0C = 0;
    self->obj15D8.unk0D = 0;
    self->obj15D8.unk0E = 1;
    self->obj15F0.unk08 = 0;
    self->obj15F0.unk0C = 0;
    self->obj15F0.unk0D = 0;
    self->obj15F0.unk0E = 1;
    return self;
}

}  // extern "C"
