#include "game/StateMachine.h"
#include "game/File.h"
#include "game/file_stream.h"

/*
 * State 0x6B ("/console/background.bin"), constructor BackgroundState_Construct, vtable vtbl_BackgroundState =
 * {D1 BackgroundState_Dtor, D0 BackgroundState_DeletingDtor, BackgroundState_Update, BackgroundState_Draw, State default,
 * BackgroundState_Load, BackgroundState_PostVBlank, State defaults...}.
 */
struct BackgroundState {
    void *vtable;          /* 0x00 */
    int id;                /* 0x04: 0x6B */
    StateMachine *owner;   /* 0x08 */
    int unkC;              /* 0x0C: from StateArg::sub.unk0 */
    s16 timer;             /* 0x10 */
    u8 done;               /* 0x12 */
    u8 pad13;
    u16 screen[0x600];     /* 0x14: sub BG2 screen */
};

/* FSFile with a virtual destructor that closes it (vtable vtbl_ClosingFile). */
struct File {
    void *vtable;
    u8 file[0x48];
};

#define REG_DB_DISPCNT (*(vu32 *)0x04001000)
#define REG_GX_DISPCNT (*(vu32 *)0x04000000)
#define REG_DB_BG2CNT (*(vu16 *)0x0400100c)
#define REG_DB_BG3CNT (*(vu16 *)0x0400100e)
#define REG_DB_BG2OFS (*(vu32 *)0x04001018)
#define REG_DB_BG3OFS (*(vu32 *)0x0400101c)

/* FileObj opened in its (inline) constructor. */
struct PathFile : FileObj {
    PathFile(const char *path) { Open(path); }
};

extern "C" {

extern const s8 s_Txt_BackgroundState_Construct_0[];
extern const u16 s_BackgroundState_Draw_0[];
extern u32 s_BackgroundState_Construct_0[];
extern u32 s_BackgroundState_Construct_1[];
extern const char *s_TouchAnimalPathByLang[];
extern char vtbl_State[];
extern char vtbl_BackgroundState[];
extern u8 g_FileLanguage[];
extern volatile u8 g_TouchFlags;
extern volatile u16 g_KeysPressed;
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void State_Dtor(void *self);
void Console_FillBgScreen(int bg, int a1, int a2);
void Console_FillScreenBuf(u16 *screen, int palette);
void Console_PutTiles(u16 *screen, int, int, int, int, int);
void Console_PlayKindJingle(int);
void Fade_Start(int, int, int);
int Fade_IsActive(int);
void *_Znwm(u32 size);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void Pal_LoadBg(void *src, int a1, int size, int a3);
void Pal_LoadObj(void *src, int a1, int size, int a3);
int Rand_UpTo(int);
void *G2S_GetBG2ScrPtr(void);
void GXS_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG3Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void MI_CpuFill8(void *dst, u8 v, u32 size);

static inline int BgArgWord0(StateArgSub s) { return s.unk0; }

}  // extern "C"

/*
 * Data of the TU [DP2] [MID]: the marker words are defined before the first function, which creates
 * the shared .data section in front of the path literal (data_02174a84, emitted with the
 * constructor); the other objects follow the functions but still land in that first section.
 */
namespace dp_head {
extern "C" {
void BackgroundState_Dtor(void);
void BackgroundState_DeletingDtor(void);
void BackgroundState_Update(void);
void BackgroundState_Draw(void);
void State_DefaultDrawMain(void);
void BackgroundState_Load(void);
void BackgroundState_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void State_DefaultOnMessage(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
#pragma explicit_zero_data on
u32 data_021749fc[] = {
    0xffff0000, 0x00000000, 0x00000004, 0x00000002, 0x00000000, 0x00000000,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_head

extern "C" {
// 0x02005454
/*
 * Constructor of state 0x6B: copies the kind from the argument, sets up the sub-screen BGs and
 * loads /console/background.bin (frame and animal per kind) and the kind's BG2 / palette from the
 * language archive.
 */
BackgroundState *BackgroundState_Construct(BackgroundState *self, StateMachine *owner, StateArg *arg) {
    int row;
    int frame;
    self->vtable = vtbl_State;
    self->id = 0x6b;
    self->owner = owner;
    self->vtable = vtbl_BackgroundState;
    self->timer = 0;
    self->done = 0;
    self->unkC = BgArgWord0(arg->sub);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (0xc << 8);
    REG_GX_DISPCNT = (u32)(REG_GX_DISPCNT & ~0x38000000);
    REG_GX_DISPCNT = (u32)(REG_GX_DISPCNT & ~0x07000000);
    REG_DB_BG3CNT = (u16)((REG_DB_BG3CNT & 0x43) | (0xc << 8));
    REG_DB_BG3CNT = (u16)((REG_DB_BG3CNT & ~3) | 3);
    REG_DB_BG3OFS = 0;
    REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & 0x43) | (0xd << 8) | (4 << 2));
    REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & ~3) | 2);
    MI_CpuFill8(G2S_GetBG2ScrPtr(), 0, 0x800);
    switch (self->unkC) {
    case 0:
        row = 0;
        frame = 0x19;
        break;
    case 2:
        row = 1;
        frame = 0x19;
        break;
    case 4:
        row = 2;
        frame = 0;
        break;
    case 8:
        row = 3;
        frame = 0;
        break;
    case 12:
        row = 4;
        frame = 0;
        break;
    case 16:
        row = 5;
        frame = 0;
        break;
    }
    REG_DB_BG2OFS = (u32)(((0 << 0) & 0x1ff) | ((s_Txt_BackgroundState_Construct_0[row] << 16) & 0x1ff0000));

    u8 *buf = (u8 *)_Znwm(0x6620);
    PathFile f1("/console/background.bin");
    FileObj_Seek(&f1, frame * 0x6620, 0);
    f1.Read(0x6620, buf);
    DC_FlushRange(buf, 0x6620);
    GXS_LoadBG3Char(buf + 0x620, 0, 0x6000);
    Console_FillBgScreen(3, 4, 0);
    _ZdlPv(buf);

    buf = (u8 *)_Znam(0x8000);
    PathFile f2(s_TouchAnimalPathByLang[g_FileLanguage[0]]);
    FileObj_Seek(&f2, s_BackgroundState_Construct_1[self->unkC * 2], 0);
    f2.Read(s_BackgroundState_Construct_1[self->unkC * 2 + 1], buf);
    DC_FlushRange(buf, 0x8000);
    GXS_LoadBG2Char(buf, 0, 0x8000);
    Console_FillBgScreen(2, 5, 0);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x800);
    const char *path_f3 = s_TouchAnimalPathByLang[g_FileLanguage[0]];
    FileObj f3;
    f3.Open(path_f3);
    FileObj_Seek(&f3, s_BackgroundState_Construct_0[self->unkC * 2], 0);
    f3.Read(s_BackgroundState_Construct_0[self->unkC * 2 + 1], buf);
    Pal_LoadBg(buf, 0, 0x200, 0);
    Pal_LoadObj(buf, 0, 0x200, 0);
    _ZdaPv(buf);

    Console_FillScreenBuf(self->screen, 5);
    Fade_Start(1, 1, 0);
    return self;
}

// 0x02005820
File *_ZN11ClosingFileD1Ev(File *self) {
    self->vtable = vtbl_ClosingFile;
    FileObj_Close((FileObj *)self);
    return self;
}

// 0x02005840
BackgroundState *BackgroundState_Dtor(BackgroundState *self) {
    State_Dtor(self);
    return self;
}

// 0x02005854
BackgroundState *BackgroundState_DeletingDtor(BackgroundState *self) {
    State_Dtor(self);
    _ZdlPv(self);
    return self;
}

// 0x02005870
void BackgroundState_Draw(BackgroundState *self, int a) {
    u16 keys = g_KeysPressed;
    if (keys != 0 && (keys & 0x2fff) != 8) {
        Fade_Start(6, 1, 0);
        self->done = TRUE;
    }
    if (g_TouchFlags & 8) {
        Console_PutTiles(self->screen, s_BackgroundState_Draw_0[self->unkC], 0x310, 8, 8, 5);
    }
    if (self->timer != 0) {
        self->timer--;
        return;
    }
    Console_PlayKindJingle(self->unkC);
    self->timer = Rand_UpTo(0xb4) + 0x12c;
}

// 0x02005934
void BackgroundState_Load(BackgroundState *self) {
    DC_FlushRange(self->screen, 0xc00);
    GXS_LoadBG2Scr(self->screen, 0, 0x600);
}

// 0x0200595c
void BackgroundState_PostVBlank(BackgroundState *self) {
    if (Fade_IsActive(0) != 0) {
        return;
    }
    if (!self->done) {
        return;
    }
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x1f00;
    StateArg arg;
    arg.unk0 = 0;
    StateMachine_ChangeState(self->owner, 0x2c, &arg, 0);
}

// 0x020059c4
File *_ZN11ClosingFileD0Ev(File *self) {
    self->vtable = vtbl_ClosingFile;
    FileObj_Close((FileObj *)self);
    _ZdlPv(self);
    return self;
}

// 0x020059ec
int BackgroundState_Update(BackgroundState *self, int a) {
    return 1;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void BackgroundState_Dtor(void);
void BackgroundState_DeletingDtor(void);
void BackgroundState_Update(void);
void BackgroundState_Draw(void);
void State_DefaultDrawMain(void);
void BackgroundState_Load(void);
void BackgroundState_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void State_DefaultOnMessage(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
#pragma explicit_zero_data on
extern const char s_Txt_BackgroundState_Construct_0[] = "\xe0\xe8\xf8\xf8\xf8\xf4";
void *vtbl_BackgroundState[] = {
    (void *)BackgroundState_Dtor, (void *)BackgroundState_DeletingDtor, (void *)BackgroundState_Update,
    (void *)BackgroundState_Draw, (void *)State_DefaultDrawMain, (void *)BackgroundState_Load,
    (void *)BackgroundState_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage, NULL,
    NULL, NULL, (void *)State_DeletingDtor,
    (void *)State_DefaultUpdate, (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain,
    (void *)State_DefaultVBlank, (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay,
    (void *)State_DefaultVfunc20, (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage,
    NULL, NULL,
};
void *vtbl_ClosingFile[] = {
    (void *)_ZN11ClosingFileD1Ev, (void *)_ZN11ClosingFileD0Ev,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
