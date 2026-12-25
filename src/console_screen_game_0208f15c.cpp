// The four console mini games as ScreenGame objects of screen 0x40 (7-slot classes,
// game/ConsoleScreenGame.h) and their shared helpers: direction from atan2, BG screen text and
// number output, the ConsoleSprites reward sprites, BG character effects.

#include "game/ConsoleScreenGame.h"
#include "game/file_stream.h"
#include "game/GameData.h"
#include "stdarg.h"

/* OAM entry (GXOamAttr): attributes 0..2 and one parameter of an affine group. */
struct OamAttr {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    s16 affineParam;
};

/* 2x2 fx32 matrix (MtxFx22). */
struct MtxFx22 {
    fx32 _00, _01, _10, _11;
};

/* G2_SetOBJAffine: the 4 parameters of an affine group are spread over 4 OAM entries. */
static inline void SetObjAffine(OamAttr *oam, const MtxFx22 *m) {
    oam[0].affineParam = (s16)(m->_00 >> 4);
    oam[1].affineParam = (s16)(m->_01 >> 4);
    oam[2].affineParam = (s16)(m->_10 >> 4);
    oam[3].affineParam = (s16)(m->_11 >> 4);
}

extern "C" {

extern const u16 s_BackgroundState_Draw_0[];
extern const s16 s_ConsoleGameD_Init_0[];
extern u32 s_ConsoleScreenGameA_Start_0[];
extern u32 s_BackgroundState_Construct_0[];
extern const u32 s_BackgroundState_Construct_1[];
extern const u8 s_ConsoleScreenGameB_Start_0[];
extern u32 s_ConsoleScreenGameA_Start_1[];
extern const s16 s_ConsoleScreenGameA_Draw_0[];
extern const s16 s_ConsoleScreenGameB_Draw_0[];
extern const s16 s_ConsoleScreenGameC_Draw_0[];
extern const s16 s_ConsoleScreenGameD_Draw_0[];
extern const s16 s_TouchFx_ParticlesSpawn_0[];
extern const char *s_TouchAnimalPathByLang[];
extern char vtbl_ClosingFile[];
extern char data_0218899c[];
extern char vtbl_ConsoleScreenGameD[];
extern char vtbl_ConsoleScreenGameC[];
extern char vtbl_ConsoleScreenGameB[];
extern char vtbl_ConsoleScreenGameA[];
extern char s_Fmt_ConsoleScreenGameA_Start_0[];
extern char s_Fmt_ConsoleScreenGameA_Draw_0[];
extern char s_Fmt_ConsoleScreenGameA_Draw_1[];
extern char s_Fmt_ConsoleScreenGameB_Draw_0[];
extern char s_Txt_ConsoleScreenGameD_Draw_0[];
extern char s_Txt_ConsoleScreenGameD_Draw_1[];
extern u8 g_FileLanguage;
extern int g_ConsoleScreenGameA_Draw_1;
extern int g_ConsoleScreenGameA_Draw_2;
extern int g_ConsoleScreenGameB_Draw_1;
extern int g_ConsoleScreenGameB_Draw_2;
extern int g_ConsoleScreenGameC_Draw_1;
extern int g_ConsoleScreenGameC_Draw_2;
extern int g_ConsoleScreenGameD_Draw_1;
extern int g_ConsoleScreenGameD_Draw_2;
extern GameData *g_GameData;
extern char g_MainOamBuffer[];
extern char g_SubOamBuffer[];
extern char g_SpriteMgr[];
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void Console_GetDirection(u16 x0, u16 y0, u16 x1, u16 y1, s16 *outX, s16 *outY);
void Console_MoveByDirection(s16 dx, s16 dy, u16 *px, u16 *py, int *fracX, int *fracY, int speed);
void ConsoleScreenGameA_Intro(ConsoleScreenGameA *self);
void ConsoleScreenGameA_PenAt(ConsoleScreenGameA *self, int x, int y);
void ConsoleScreenGameA_PenLine(ConsoleScreenGameA *self, u16 x0, u16 y0, u16 x1, u16 y1);
void ConsoleScreenGameA_UpdateSprites(ConsoleScreenGameA *self);
void ConsoleScreenGameB_Intro(ConsoleScreenGameB *self);
void ConsoleScreenGameB_PenAt(ConsoleScreenGameB *self, u16 x, u16 y);
void ConsoleScreenGameB_PenLine(ConsoleScreenGameB *self, u16 x0, u16 y0, u16 x1, u16 y1);
void ConsoleScreenGameB_CountColours(ConsoleScreenGameB *self);
void ConsoleScreenGameB_UpdateProgress(ConsoleScreenGameB *self, int arg);
void ConsoleScreenGameC_Intro(ConsoleScreenGameC *self);
void ConsoleScreenGameC_PenAt(ConsoleScreenGameC *self, int x, int y);
void ConsoleScreenGameC_PenLine(ConsoleScreenGameC *self, u16 x0, u16 y0, u16 x1, u16 y1);
void ConsoleScreenGameC_UpdateScore(ConsoleScreenGameC *self);
void ConsoleScreenGameD_Intro(ConsoleScreenGameD *self);
void ConsoleScreenGameD_PenAt(ConsoleScreenGameD *self, int x, int y);
void ConsoleScreenGameD_PenLine(ConsoleScreenGameD *self, u16 x0, u16 y0, u16 x1, u16 y1);
void ConsoleScreenGameD_UpdateLifeIcons(ConsoleScreenGameD *self);
void Console_FillBgScreen(int bg, int palette, BOOL mainScreen);
void Console_FillScreenBuf(u16 *screen, int palette);
void Console_PrintDigits(u16 *screen, u16 pos, u8 len, u8 pal, const char *fmt, ...);
void Console_DrawFrame(u16 *screen, u16 pos, u8 w, u8 h, u8 pal);
void Console_PutTiles(u16 *screen, u16 pos, u16 tile, u8 w, u8 h, u8 pal);
void Console_PlayKindJingle(int kind);
void TouchFx_SpritesReset(ConsoleSprites *self);
void *TouchFx_ParticlesInit(void *self);
void *TouchFx_ParticlesDestroy(void *self);
void TouchFx_ParticlesClear(void *self);
void TouchFx_ParticlesUpdate(void *self);
void TouchFx_ParticlesSpawn(void *self, int x, int y, int type);
void *TouchFx_RisingInit(void *self);
void *TouchFx_RisingDestroy(void *self);
void TouchFx_RisingClear(void *self);
void TouchFx_RisingUpdate(void *self);
void TouchFx_RisingSpawn(void *self, int x, int y, int a3);
BOOL Fade_IsActive(int a0);
void *_Znwm(u32 size);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void Pal_LoadBg(void *src, int a1, int size, int a3);
void Pal_LoadObj(void *src, int a1, int size, int a3);
int Rand_UpTo(int n);
void Sound_PlaySeq(int se, int a1);
s16 FxSM_Make16(int whole, int frac);
int FxSM_Make32(int whole, int frac);
int FxSM_Widen(s16 v);
int FxSM_ToInt(int v);
int Fx_Distance(s16 x0, s16 y0, s16 x1, s16 y1);
void SpriteMgr_SetMargins(void *mgr, int a1, int a2, int a3, int a4);
void SpriteMgr_Begin(void *mgr, void *oam, int n, int a3);
void SpriteMgr_SetScroll(void *mgr, int a1, int a2);
void SpriteMgr_Add(void *mgr, int layer, int prio, void *pos, int flag);
void SpriteMgr_Flush(void *mgr);
void SpriteAnim_Init(void *anim, const void *data);
void SpriteAnim_Play(void *self, int value, int a2);
void SpriteAnim_TickOnce(void *anim);
void SpriteAnim_TickLoop(void *anim);
void MTX_Transpose22_(const MtxFx22 *src, MtxFx22 *dst);
void MTX_Scale22_(MtxFx22 *dst, fx32 x, fx32 y);
s16 FX_Atan2(int y, int x);
void *G2_GetBG0ScrPtr(void);
void *G2S_GetBG0ScrPtr(void);
void *G2_GetBG1ScrPtr(void);
void *G2S_GetBG1ScrPtr(void);
void *G2_GetBG2ScrPtr(void);
void *G2S_GetBG2ScrPtr(void);
void *G2_GetBG3ScrPtr(void);
void *G2S_GetBG3ScrPtr(void);
void *G2_GetBG1CharPtr(void);
void *G2S_GetBG1CharPtr(void);
void *G2_GetBG2CharPtr(void);
void GX_LoadOAM(const void *src, u32 offset, u32 size);
void GXS_LoadOAM(const void *src, u32 offset, u32 size);
void GX_LoadOBJ(const void *src, u32 offset, u32 size);
void GX_LoadBG0Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG0Char(const void *src, u32 offset, u32 size);
void GX_LoadBG1Char(const void *src, u32 offset, u32 size);
void GX_LoadBG2Char(const void *src, u32 offset, u32 size);
void GX_LoadBG3Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuClear16(u16 data, void *dest, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
int vsnprintf(char *buf, u32 n, const char *fmt, va_list args);

/* FileObj opened in its (inline) constructor: the path is loaded before the vptr store. */
struct PathFile : FileObj {
    PathFile(const char *path) { Open(path); }
};

/* NitroSDK 2D register inlines (GX.h / GX_bgcnt.h / GX_g2.h), main screen. */
#define REG_GX_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_G2_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_G2_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_G2_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_G2_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_G2_BG0OFS (*(volatile u32 *)0x04000010)
#define REG_G2_BG1OFS (*(volatile u32 *)0x04000014)
#define REG_G2_BG2OFS (*(volatile u32 *)0x04000018)
#define REG_G2_BG3OFS (*(volatile u32 *)0x0400001c)

static inline void GX_SetVisiblePlane(int plane) {
    REG_GX_DISPCNT = (u32)((REG_GX_DISPCNT & ~0x1f00) | (plane << 8));
}
static inline void GX_SetBGScrOffset(int offset) {
    REG_GX_DISPCNT = (u32)((REG_GX_DISPCNT & ~0x38000000) | (offset << 27));
}
static inline void GX_SetBGCharOffset(int offset) {
    REG_GX_DISPCNT = (u32)((REG_GX_DISPCNT & ~0x07000000) | (offset << 24));
}
static inline void GX_SetOBJVRamModeChar(int mode) {
    REG_GX_DISPCNT = (u32)(REG_GX_DISPCNT & ~(0x00300000 | 0x10) | mode);
}
static inline void G2_SetBG0Control(int screenSize, int colorMode, int screenBase, int charBase, int extPltt) {
    REG_G2_BG0CNT = (u16)((REG_G2_BG0CNT & (0x3 | 0x40)) | (screenSize << 14) | (colorMode << 7) |
                          (screenBase << 8) | (charBase << 2) | (extPltt << 13));
}
static inline void G2_SetBG1Control(int screenSize, int colorMode, int screenBase, int charBase, int extPltt) {
    REG_G2_BG1CNT = (u16)((REG_G2_BG1CNT & (0x3 | 0x40)) | (screenSize << 14) | (colorMode << 7) |
                          (screenBase << 8) | (charBase << 2) | (extPltt << 13));
}
static inline void G2_SetBG2ControlText(int screenSize, int colorMode, int screenBase, int charBase) {
    REG_G2_BG2CNT = (u16)((REG_G2_BG2CNT & ((0x3 | 0x40))) | (screenSize << 14) | (colorMode << 7) |
                          (screenBase << 8) | (charBase << 2));
}
static inline void G2_SetBG3ControlText(int screenSize, int colorMode, int screenBase, int charBase) {
    REG_G2_BG3CNT = (u16)((REG_G2_BG3CNT & ((0x3 | 0x40))) | (screenSize << 14) | (colorMode << 7) |
                          (screenBase << 8) | (charBase << 2));
}
static inline void G2_SetBG0Priority(int priority) {
    REG_G2_BG0CNT = (u16)((REG_G2_BG0CNT & ~0x3) | (priority << 0));
}
static inline void G2_SetBG1Priority(int priority) {
    REG_G2_BG1CNT = (u16)((REG_G2_BG1CNT & ~0x3) | (priority << 0));
}
static inline void G2_SetBG2Priority(int priority) {
    REG_G2_BG2CNT = (u16)((REG_G2_BG2CNT & ~0x3) | (priority << 0));
}
static inline void G2_SetBG3Priority(int priority) {
    REG_G2_BG3CNT = (u16)((REG_G2_BG3CNT & ~0x3) | (priority << 0));
}
static inline void G2_SetBG0Offset(int h, int v) {
    REG_G2_BG0OFS = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}
static inline void G2_SetBG1Offset(int h, int v) {
    REG_G2_BG1OFS = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}
static inline void G2_SetBG2Offset(int h, int v) {
    REG_G2_BG2OFS = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}
static inline void G2_SetBG3Offset(int h, int v) {
    REG_G2_BG3OFS = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}

/* Archive index of the game language (s_TouchAnimalPathByLang). */
static inline void CSG_SetLanguage() {
    u8 lang = g_GameData->language;
    if (lang == 3) {
        g_FileLanguage = 2;
    } else if (lang == 5) {
        g_FileLanguage = 1;
    } else if (lang == 4) {
        g_FileLanguage = 3;
    } else {
        g_FileLanguage = 0;
    }
}

/* NitroSDK FX_Mul (fx32 product with rounding). */
static inline int CSG_FxMul(int a, int b) {
    return (int)(((s64)a * b + 0x800) >> 12);
}
}  // extern "C"

/*
 * Data of the TU [DP2] in front of the path literal (data_02188a74): defined before the first
 * function, so it precedes the literal emitted with ConsoleScreenGameA_Start [MID]. Order rule of
 * objects before the first function (globals_data.md [DP]): the three 0x24 vtables as C, D, B.
 */
namespace dp_head {
extern "C" {
void ConsoleScreenGameD_Dtor(void);
void ConsoleScreenGameD_DeletingDtor(void);
void ConsoleScreenGameD_Start(void);
void ConsoleScreenGameD_Update(void);
void ConsoleScreenGameD_Draw(void);
void ConsoleScreenGameD_VBlank(void);
void ConsoleScreenGameD_IsBusy(void);
void ConsoleScreenGameC_Dtor(void);
void ConsoleScreenGameC_DeletingDtor(void);
void ConsoleScreenGameC_Start(void);
void ConsoleScreenGameC_Update(void);
void ConsoleScreenGameC_Draw(void);
void ConsoleScreenGameC_VBlank(void);
void ConsoleScreenGameC_IsBusy(void);
void ConsoleScreenGameB_Dtor(void);
void ConsoleScreenGameB_DeletingDtor(void);
void ConsoleScreenGameB_Start(void);
void ConsoleScreenGameB_Update(void);
void ConsoleScreenGameB_Draw(void);
void ConsoleScreenGameB_VBlank(void);
void ConsoleScreenGameB_IsBusy(void);
void ConsoleScreenGameA_Dtor(void);
void ConsoleScreenGameA_DeletingDtor(void);
void ConsoleScreenGameA_Start(void);
void ConsoleScreenGameA_Update(void);
void ConsoleScreenGameA_Draw(void);
void ConsoleScreenGameA_VBlank(void);
void ConsoleScreenGameA_IsBusy(void);
void Vt02188a48_Dtor(void);
void Vt02188a48_DeletingDtor(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
#pragma explicit_zero_data on
/* The TU's marker words; ConsoleScreenGameA_PenAt's `static s16 s_last` follows at +0x10, then the
   vtables (dp_def) [EX]. */
u32 data_0218899c[] = {
    0xffff0000, 0x00000004, 0x00000002, 0x00000000,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_head

extern "C" {
// 0x0208f15c
void Console_GetDirection(u16 x0, u16 y0, u16 x1, u16 y1, s16 *outX, s16 *outY) {
    int fx0 = FxSM_Make32(x0, 0);
    int fy0 = FxSM_Make32(y0, 0);
    int fx1 = FxSM_Make32(x1, 0);
    int fy1 = FxSM_Make32(y1, 0);
    if (fy0 == fy1 && fx0 == fx1) {
        *outX = 0;
        *outY = 0;
        return;
    }
    s16 angle = FX_Atan2(fy0 - fy1, fx0 - fx1);
    *outX = s_TouchFx_ParticlesSpawn_0[((angle >> 4) << 1) + 1];
    *outY = s_TouchFx_ParticlesSpawn_0[(angle >> 4) << 1];
    if (*outX < 0) {
        if (*outX & 0xfff) {
            *outX ^= 0xfff;
        }
    }
    if (*outY < 0) {
        if (*outY & 0xfff) {
            *outY ^= 0xfff;
        }
    }
}

// 0x0208f240
void Console_MoveByDirection(s16 dx, s16 dy, u16 *px, u16 *py, int *fracX, int *fracY, int speed) {
    int r;
    if ((dx & 0xf000) == 0xf000) {
        dx = dx & 0xfff;
        if (dx == 0) {
            dx = FxSM_Make16(1, 0);
        }
        r = FxSM_Widen(dx);
        r = CSG_FxMul(r, FxSM_Make32(speed, 0));
        r += *fracX;
        *px -= FxSM_ToInt(r);
        *fracX = r & 0xfff;
    } else {
        r = FxSM_Widen(dx);
        r = CSG_FxMul(r, FxSM_Make32(speed, 0));
        r += *fracX;
        *px += FxSM_ToInt(r);
        *fracX = r & 0xfff;
    }
    if ((dy & 0xf000) == 0xf000) {
        dy = dy & 0xfff;
        if (dy == 0) {
            dy = FxSM_Make16(1, 0);
        }
        r = FxSM_Widen(dy);
        r = CSG_FxMul(r, FxSM_Make32(speed, 0));
        r += *fracY;
        *py -= FxSM_ToInt(r);
        *fracY = r & 0xfff;
    } else {
        r = FxSM_Widen(dy);
        r = CSG_FxMul(r, FxSM_Make32(speed, 0));
        r += *fracY;
        *py += FxSM_ToInt(r);
        *fracY = r & 0xfff;
    }
}

// 0x0208f410
ConsoleScreenGameA *ConsoleScreenGameA_Construct(ConsoleScreenGameA *self) {
    self->vtable = vtbl_ConsoleScreenGameA;
    ConsoleSprite *p = self->sprites;
    do {
        CSG_INIT_SPRITE(p);
        p++;
    } while (p < self->sprites + 127);
    CSG_INIT_OBJ(&self->obj15D8);
    CSG_INIT_OBJ(&self->obj15F0);
    return self;
}

// 0x0208f47c
ConsoleScreenGameA *ConsoleScreenGameA_Dtor(ConsoleScreenGameA *self) {
    self->vtable = vtbl_ConsoleScreenGameA;
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->spriteSet;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
    return self;
}

// 0x0208f4d8
ConsoleScreenGameA *ConsoleScreenGameA_DeletingDtor(ConsoleScreenGameA *self) {
    self->vtable = vtbl_ConsoleScreenGameA;
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->spriteSet;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
    _ZdlPv(self);
    return self;
}

// 0x0208f53c
/*
 * Start (vtable slot 2): language, main-screen BGs, graphics from /console/background.bin and the
 * language archive (kind 10 entries of the tables), then the game state (as ConsoleGameA_Init).
 * The path literal and the first BG0 file use named path locals, the others the inline-constructor
 * form (where the 100-pcode block splits fall decides the schedule, scheduling.md [SH2]).
 */
void ConsoleScreenGameA_Start(ConsoleScreenGameA *self) {
    CSG_SetLanguage();
    GX_SetVisiblePlane(0x1d);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    G2_SetBG3ControlText(0, 0, 0xc, 0);
    G2_SetBG3Priority(3);
    G2_SetBG3Offset(0, 0);
    G2_SetBG2ControlText(0, 0, 0xd, 4);
    G2_SetBG2Priority(2);
    G2_SetBG2Offset(0, 0);
    G2_SetBG1Control(0, 0, 0xe, 2, 0);
    G2_SetBG1Priority(1);
    G2_SetBG1Offset(0x2f, -1);
    G2_SetBG0Control(2, 0, 0x1c, 6, 0);
    G2_SetBG0Priority(0);
    G2_SetBG0Offset(0, 0);

    u8 *buf = (u8 *)_Znwm(0x6620);
    const char *path_f1 = "/console/background.bin";
    FileObj f1;
    f1.Open(path_f1);
    FileObj_Seek(&f1, 0x79460, 0);
    f1.Read(0x6620, buf);
    GX_LoadBG3Char(buf + 0x620, 0, 0x6000);
    Console_FillBgScreen(3, 4, 1);
    _ZdlPv(buf);

    buf = (u8 *)_Znam(0x8000);
    PathFile f2(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f2, s_ConsoleScreenGameA_Start_0[10 * 2], 0);
    f2.Read(s_ConsoleScreenGameA_Start_0[10 * 2 + 1], buf);
    DC_FlushRange(buf, 0x8000);
    GX_LoadBG2Char(buf, 0, 0x8000);
    Console_FillBgScreen(2, 0xc, 1);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x8000);
    const char *path_f3 = s_TouchAnimalPathByLang[g_FileLanguage];
    FileObj f3;
    f3.Open(path_f3);
    FileObj_Seek(&f3, s_ConsoleScreenGameA_Start_1[g_GameData->language * 2 - 2], 0);
    f3.Read(s_ConsoleScreenGameA_Start_1[g_GameData->language * 2 - 1], buf);
    DC_FlushRange(buf, 0x6000);
    GX_LoadBG0Char(buf, 0, 0x6000);
    _ZdaPv(buf);

    GX_SetOBJVRamModeChar(0);
    buf = (u8 *)_Znam(0x8000);
    PathFile f4(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f4, 0x30000, 0);
    f4.Read(0x8000, buf);
    DC_FlushRange(buf, 0x8000);
    GX_LoadOBJ(buf, 0, 0x8000);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x800);
    PathFile f5(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f5, s_BackgroundState_Construct_0[10 * 2], 0);
    f5.Read(s_BackgroundState_Construct_0[10 * 2 + 1], buf);
    Pal_LoadBg(buf, 0, 0x200, 1);
    Pal_LoadObj(buf, 0, 0x200, 1);
    _ZdaPv(buf);

    ConsBg_Load(0x12, G2_GetBG1CharPtr(), 0, 0, 1);
    SpriteMgr_SetMargins(g_SpriteMgr, 0x20, 0x20, 0x20, 0x20);
    self->obj15F0.x = 0xf000;
    self->obj15F0.y = 0xaf00;
    self->obj15F0.unk12 = 0xf8;
    self->obj15F0.unk14 = 0x41f8;
    self->obj15F0.unk16 = 0x71de;
    self->obj15F0.unk0E = 1;
    self->obj15D8.x = -0x2000;
    self->obj15D8.y = 0;
    self->obj15D8.unk12 = 0x40f8;
    self->obj15D8.unk14 = 0x81f8;
    self->obj15D8.unk16 = 0x9098;
    self->obj15D8.unk0E = 1;
    PathFile f6(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f6, 0x18b9b0, 0);
    f6.Read(0x74, self->unk1608);
    self->count1A08 = 0;
    self->unk1D84 = 0;
    self->unk1D88 = 0;
    self->bgScroll = 0;
    self->unk1D8C = 600;
    self->unk1D90 = 0;
    self->unk1D94 = 0;
    self->unk1D98 = 0;
    self->unk1D9A = 0;
    self->unk1D9C = 0;
    self->unk1D9E = 0;
    self->unk1DA0 = 0xf0;
    self->unk1DA2 = 0xaf;
    self->unk1DA4 = 0xf0;
    self->unk1DA6 = 0xaf;
    self->unk1DA8 = 0;
    self->unk1DAA = 0xf0;
    self->unk1DAC = 0xaf;
    Rand_UpTo(3);
    self->unk1DB4 = 0;
    self->unk1DB6 = 0;
    self->unk1DB8 = self->unk1DB4;
    self->unk1DBA = self->unk1DB6;
    self->unk1DAE = 0;
    self->unk1DAF = 0;
    self->countdown = 0;
    self->unk93C0 = 0;
    self->unk93CC[0] = 0;
    self->unk93DC[0] = 0;
    MIi_CpuClear16(0x801f, self->screen1DBE, 0x1000);
    Console_PutTiles(self->screen1DBE, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen1DBE, 0x3b, 0x12, 4, 2, 8);
    Console_PrintDigits(self->screen1DBE, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, 0);
    Console_FillScreenBuf(self->screen2DBE, 0xc);
    MIi_CpuCopy32(G2_GetBG2CharPtr(), self->chr33C0, 0x6000);
    ConsoleSprites *p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = ConsoleSprites_Construct(p);
    }
    self->spriteSet = p;
    p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = TouchFx_SpritesInit(p);
    }
    self->touchFxSprites = p;
    TouchFx_SpritesReset(self->touchFxSprites);
    self->exitStep = 0;
    self->done = 0;
    self->waypoint = 0;
}

// 0x0208fca4
int ConsoleScreenGameA_Update(ConsoleScreenGameA *self) {
    return self->done;
}

// 0x0208fcb0
void ConsoleScreenGameA_Draw(ConsoleScreenGameA *self) {
    if (Fade_IsActive(1)) {
        return;
    }
    SpriteMgr_Begin(g_SpriteMgr, g_MainOamBuffer, 0x80, 1);
    SpriteMgr_SetScroll(g_SpriteMgr, 0, 0);
    if (self->done == 0) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj15F0, 1);
        ConsoleScreenGameA_UpdateSprites(self);
        SpriteMgr_Flush(g_SpriteMgr);
        return;
    }
    ConsoleScreenGameA_Intro(self);
    if (self->unk1D9A == 0) {
        SpriteMgr_Flush(g_SpriteMgr);
        return;
    }
    s16 dirX = 0;
    s16 dirY = 0;
    u16 px = self->obj15F0.x >> 8;
    u16 py = self->obj15F0.y >> 8;
    if (self->exitStep == 3) {
        Console_GetDirection(s_ConsoleScreenGameA_Draw_0[self->waypoint], s_ConsoleScreenGameA_Draw_0[self->waypoint + 1], px, py, &dirX, &dirY);
        int dist = FxSM_ToInt(Fx_Distance(s_ConsoleScreenGameA_Draw_0[self->waypoint], s_ConsoleScreenGameA_Draw_0[self->waypoint + 1], px, py));
        if (dist > 2) {
            dist = 2;
        }
        Console_MoveByDirection(dirX, dirY, &px, &py, &g_ConsoleScreenGameA_Draw_1, &g_ConsoleScreenGameA_Draw_2, dist);
        ConsoleScreenGameA_PenLine(self, self->unk1DA4, self->unk1DA6, px, py);
        self->obj15F0.x = px << 8;
        self->obj15F0.y = py << 8;
        self->unk1DA4 = px;
        self->unk1DA6 = py;
        if (FxSM_ToInt(Fx_Distance(s_ConsoleScreenGameA_Draw_0[self->waypoint], s_ConsoleScreenGameA_Draw_0[self->waypoint + 1], px, py)) <= 2) {
            if (self->waypoint == 4) {
                self->done = 0;
            } else {
                self->waypoint += 2;
            }
        }
    } else if (self->exitStep == 4 && self->unk1DAE == 0) {
        Console_GetDirection(100, 100, px, py, &dirX, &dirY);
        int dist = FxSM_ToInt(Fx_Distance(100, 100, px, py));
        if (dist > 2) {
            dist = 2;
        }
        Console_MoveByDirection(dirX, dirY, &px, &py, &g_ConsoleScreenGameA_Draw_1, &g_ConsoleScreenGameA_Draw_2, dist);
        ConsoleScreenGameA_PenLine(self, self->unk1DA4, self->unk1DA6, px, py);
        self->obj15F0.x = px << 8;
        self->obj15F0.y = py << 8;
        self->unk1DA4 = px;
        self->unk1DA6 = py;
        if (FxSM_ToInt(Fx_Distance(100, 100, px, py)) <= 2) {
            self->unk1DAE = 1;
            self->unk1DAF = 1;
            self->countdown = 0xb4;
            Sound_PlaySeq(0xcc, 2);
            self->unk1DB8 = 100;
            self->unk1DBA = 100;
        }
    } else if (self->exitStep == 5) {
        *(vu32 *)0x4000000 = (*(vu32 *)0x4000000 & ~0x1f00) | 0x1f00;
        ConsBg_Load(0x13, 0, G2_GetBG1ScrPtr(), 0, 0);
        self->done = 0;
    } else if (self->exitStep == 6) {
        self->done = 0;
    }
    Console_PrintDigits(self->screen1DBE, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, self->unk1D84);
    if (self->unk1DAE == 1) {
        Console_PutTiles(self->screen1DBE, 0x268, 0xa, 1, 2, 9);
        Console_PrintDigits(self->screen1DBE, 0x266, 2, 9, s_Fmt_ConsoleScreenGameA_Draw_0, self->unk1D90);
        Console_PrintDigits(self->screen1DBE, 0x269, 2, 9, s_Fmt_ConsoleScreenGameA_Draw_1, self->unk1D94);
        Console_PutTiles(self->screen2DBE, s_BackgroundState_Draw_0[10], 0x300, 8, 8, 0xc);
        self->countdown--;
        self->unk1D90 = self->countdown / 60;
        self->unk1D94 = self->countdown % 60;
        if (self->countdown - self->countdown / 4 * 4 == 0) {
            self->unk1DBA--;
        }
        self->obj15D8.x = (s16)self->unk1DB8 << 8;
        self->obj15D8.y = (s16)self->unk1DBA << 8;
        if (self->countdown == 0xb3) {
            Console_PutTiles(self->screen1DBE, 0x261, 0x16, 4, 2, 8);
        }
        if (self->countdown == 0x78) {
            Console_PlayKindJingle(10);
        } else if (self->countdown == 0x3c) {
            self->unk1DB8 = 0x200;
        } else if (self->countdown == 0) {
            self->unk1DAE = 0;
            self->unk1D90 = 0;
            self->unk1D94 = 0;
            self->obj15D8.x = -0x2000;
            self->obj15D8.y = 0;
            DC_FlushRange(self->screen1DBE, 0x1000);
            MIi_CpuClear16(0x801f, self->screen1DBE, 0x1000);
            Console_PutTiles(self->screen1DBE, 0x2a1, 0xe, 4, 2, 8);
            Console_PutTiles(self->screen1DBE, 0x3b, 0x12, 4, 2, 8);
            Console_PrintDigits(self->screen1DBE, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, self->unk1D84);
            Console_PutTiles(self->screen2DBE, s_BackgroundState_Draw_0[10], s_BackgroundState_Draw_0[10], 8, 8, 0xc);
            self->done = 0;
        }
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj15F0, 1);
    if (self->unk1DAE == 1) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj15D8, 1);
    }
    ConsoleScreenGameA_UpdateSprites(self);
    SpriteMgr_Flush(g_SpriteMgr);
}

// 0x020903c4
void ConsoleScreenGameA_VBlank(ConsoleScreenGameA *self) {
    DC_FlushRange(g_MainOamBuffer, 0x400);
    GX_LoadOAM(g_MainOamBuffer, 0, 0x400);
    DC_FlushRange(g_SubOamBuffer, 0x400);
    GXS_LoadOAM(g_SubOamBuffer, 0, 0x400);
    if (self->unk1D88 == 1) {
        *(vu16 *)0x4000052 = 0x808;
    }
    *(vu32 *)0x4000010 = (self->bgScroll << 16) & 0x1ff0000;
    DC_FlushRange(self->screen1DBE, 0x1000);
    GX_LoadBG0Scr(self->screen1DBE, 0, 0x1000);
    DC_FlushRange(self->screen2DBE, 0x600);
    GX_LoadBG2Scr(self->screen2DBE, 0, 0x600);
    if (self->bgScroll != 0x40) {
        return;
    }
    const char *path = s_TouchAnimalPathByLang[g_FileLanguage];
    FileObj file;
    file.Open(path);
    FileObj_Seek(&file, s_BackgroundState_Construct_1[20], 0);
    file.Read(s_BackgroundState_Construct_1[21], G2_GetBG2CharPtr());
    Console_FillScreenBuf(self->screen2DBE, 5);
}

// 0x0209053c
BOOL ConsoleScreenGameA_IsBusy(ConsoleScreenGameA *self) {
    self->exitStep++;
    switch (self->exitStep) {
    case 1:
        self->done = 1;
        break;
    case 2:
        self->done = 1;
        break;
    case 3:
        self->done = 1;
        break;
    case 4:
        self->done = 1;
        break;
    case 5:
        self->done = 1;
        break;
    case 6:
        self->done = 1;
        break;
    case 7:
        return FALSE;
    }
    return TRUE;
}

// 0x020905ec
void ConsoleScreenGameA_Intro(ConsoleScreenGameA *self) {
    if (self->unk1D9A == 1) {
        return;
    }
    DC_FlushRange(self->screen1DBE, 0x1000);
    MIi_CpuClear16(0x801f, self->screen1DBE, 0x1000);
    Console_PutTiles(self->screen1DBE, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen1DBE, 0x3b, 0x12, 4, 2, 8);
    Console_PrintDigits(self->screen1DBE, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, 0);
    self->unk1D98++;
    if (self->unk1D98 >= 0x5a) {
        self->unk1D9A = 1;
    } else if (self->unk1D98 >= 0x3c) {
        Console_PutTiles(self->screen1DBE, 0x107, 0x40, 0x11, 5, 8);
        Sound_PlaySeq(0xd4, 2);
    } else if (self->unk1D98 >= 0x28) {
        Console_PutTiles(self->screen1DBE, 0x10d, 0xe0, 4, 6, 8);
    } else if (self->unk1D98 >= 0x14) {
        Console_PutTiles(self->screen1DBE, 0x10d, 0xe4, 4, 6, 8);
    } else {
        Console_PutTiles(self->screen1DBE, 0x10d, 0xe8, 4, 6, 8);
    }
    if (self->unk1D98 == 0x28) {
        self->done = 0;
    }
    if (self->unk1D98 == 0x5a) {
        self->done = 0;
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj15F0, 1);
}

/*
 * The last touched sprite is a function-local `static s16 s_last = -1;` (the ROM loads state[i] before
 * the s_last store: a static aliases nothing, scheduling.md [DR]); it is emitted at +0x10 of the TU's
 * .data, after the marker words of dp_head and before the vtables of dp_def [MID]/[EX]. The sprite
 * base `ConsoleSprite *spr` is declared before n/py/px (ROM r4/r5/r6/r7), `x >= a - 2` operand order in
 * the bonus test [MID]. Pixel test: as in ConsoleScreenGameD_PenAt [EX].
 */
// 0x020907f0
void ConsoleScreenGameA_PenAt(ConsoleScreenGameA *self, int x, int y) {
    static s16 s_last = -1;
    if (!self->unk1DAF && x >= self->unk1DB4 - 2 && x <= self->unk1DB4 + 2 && y >= self->unk1DB6 - 2 &&
        y <= self->unk1DB6 + 2) {
        self->unk1DAE = 1;
        self->unk1DAF = 1;
        self->countdown = 0xb4;
        Sound_PlaySeq(0xcc, 2);
    }
    if (self->unk1DAA - 2 < x && self->unk1DAA + 2 > x && self->unk1DAC - 2 < y && self->unk1DAC + 2 > y) {
        return;
    }
    s16 bit = x - (x & ~7);
    bit = bit << 2;
    s16 row = (y >> 3) << 8;
    s16 col = x & ~7;
    s16 line = y - (y & ~7);
    if (!((self->chr33C0[col + row + line] >> bit) & 0xf)) {
        return;
    }
    ConsoleSprite *spr = self->sprites;
    u16 n;
    s16 py;
    s16 px;
    s16 sx[128];
    s16 sy[128];
    u16 i;
    px = x;
    py = y;
    self->unk1DAA = px;
    self->unk1DAC = py;
    n = self->count1A08;
    if (n >= 1) {
        for (i = 0; i < n; i++) {
            sx[i] = spr[i].x >> 8;
            sy[i] = spr[i].y >> 8;
        }
        for (i = 0; i < n; i++) {
            if (FxSM_ToInt(Fx_Distance(px, py, sx[i], sy[i])) < 8) {
                u8 st = self->state1C06[i];
                if (st == 6) {
                    self->timer1C86[i] = 0x78;
                } else if (st >= 4) {
                    self->timer1C86[i] = 0xb4;
                } else if (st >= 2) {
                    self->timer1C86[i] = 300;
                }
                if (self->state1C06[i] != 6) {
                    if (i != s_last) {
                        u8 *state = self->state1C06;
                        s_last = i;
                        state[i]++;
                        if (self->unk1DAE == 1) {
                            state[i]++;
                        }
                        Sound_PlaySeq(0x9f, 2);
                        if (state[i] == 6) {
                            SpriteAnim_Play(&spr[i].unk10, 3, 0);
                            self->timer1C86[i] = 0x78;
                        } else if (state[i] >= 4) {
                            SpriteAnim_Play(&spr[i].unk10, 2, 0);
                            self->timer1C86[i] = 0xb4;
                        } else if (state[i] >= 2) {
                            SpriteAnim_Play(&spr[i].unk10, 1, 0);
                            self->timer1C86[i] = 300;
                        }
                    }
                    break;
                }
            }
        }
        if (i == n) {
            s_last = -1;
        }
        for (i = 0; i < n; i++) {
            if (FxSM_ToInt(Fx_Distance(px, py, sx[i], sy[i])) < 0x10) {
                return;
            }
        }
    }
    s_last = -1;
    if (n == 0x7d) {
        return;
    }
    SpriteAnim_Init(&self->sprites[n].unk10, self->unk1608);
    self->sprites[n].unk14[9] = 0;
    SpriteAnim_Play(&self->sprites[n].unk10, 0, 0);
    self->sprites[n].unk14[8] = 0;
    self->sprites[n].x = x << 8;
    self->sprites[n].y = y << 8;
    self->sprites[n].unk0C = 1;
    self->sprites[n].unk0E = 1;
    self->unk1A0A[n] = 0;
    self->timer1B08[n] = 0x78;
    self->state1C06[n] = 0;
    self->timer1C86[n] = 0;
    if (self->unk1DAE == 1) {
        self->state1C06[n] = 2;
        self->timer1C86[n] = 300;
    }
    self->count1A08++;
    Sound_PlaySeq(0x9f, 2);
}


// 0x02090c90
void ConsoleScreenGameA_PenLine(ConsoleScreenGameA *self, u16 x0, u16 y0, u16 x1, u16 y1) {
    int err;
    int dx;
    int dy;
    int sx;
    int sy;
    sx = 1;
    sy = 1;
    dx = x1 - x0;
    dy = y1 - y0;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    }
    if (dx > dy) {
        int i;
        err = dx >> 1;
        for (i = 0; i < dx; i++) {
            ConsoleScreenGameA_PenAt(self, x0, y0);
            x0 += sx;
            err -= dy;
            if (err < 0) {
                y0 += sy;
                err += dx;
            }
        }
    } else {
        int i;
        err = dy >> 1;
        for (i = 0; i < dy; i++) {
            ConsoleScreenGameA_PenAt(self, x0, y0);
            y0 += sy;
            err -= dx;
            if (err < 0) {
                x0 += sx;
                err += dy;
            }
        }
    }
}

// 0x02090da0
void ConsoleScreenGameA_UpdateSprites(ConsoleScreenGameA *self) {
    ConsoleSprite *spr;
    u8 *state;
    u16 *timer;
    u16 *prio;
    u16 *timer2;
    u16 sum;
    u16 i;
    u16 count;
    count = self->count1A08;
    sum = 0;
    i = 0;
    spr = self->sprites;
    state = self->state1C06;
    timer = self->timer1C86;
    prio = self->unk1A0A;
    timer2 = self->timer1B08;
    for (; i < count; i++) {
        if (*timer != 0) {
            (*timer)--;
        }
        if (*timer == 1) {
            u8 s = *state;
            if (s == 6) {
                SpriteAnim_Play(&spr->unk10, 2, 0);
                *state = 4;
                *timer = 0x78;
            } else if (s >= 4) {
                SpriteAnim_Play(&spr->unk10, 1, 0);
                *state = 2;
                *timer = 0xb4;
            } else if (s >= 2) {
                SpriteAnim_Play(&spr->unk10, 0, 0);
                *state = 0;
            }
        }
        SpriteAnim_TickLoop(&spr->unk10);
        u8 s = *state;
        if (s == 6) {
            sum += 0x96;
        } else if (s >= 4) {
            sum += 0x1e;
        } else if (s >= 2) {
            sum += 0x14;
        } else {
            sum += 10;
        }
        if ((*timer2)-- == 0) {
            *prio = Rand_UpTo(100);
            *timer2 = 0x78;
        }
        SpriteMgr_Add(g_SpriteMgr, 0, *prio, spr, 0);
        prio++;
        spr++;
        timer++;
        state++;
        timer2++;
    }
    self->unk1D84 = sum;
}

// 0x02090f60
ConsoleScreenGameB *ConsoleScreenGameB_Construct(ConsoleScreenGameB *self) {
    self->vtable = vtbl_ConsoleScreenGameB;
    CSG_INIT_SPRITE(&self->spr04);
    CSG_INIT_SPRITE(&self->spr30);
    CSG_INIT_OBJ(&self->obj5C);
    CSG_INIT_OBJ(&self->obj74);
    CSG_INIT_OBJ(&self->obj8C);
    return self;
}

// 0x02090fd8
ConsoleScreenGameB *ConsoleScreenGameB_Dtor(ConsoleScreenGameB *self) {
    self->vtable = vtbl_ConsoleScreenGameB;
    void *c = self->touchFxParticles;
    if (c != NULL) {
        TouchFx_ParticlesDestroy(c);
        _ZdlPv(c);
    }
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->sprites;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
    return self;
}

// 0x02091054
ConsoleScreenGameB *ConsoleScreenGameB_DeletingDtor(ConsoleScreenGameB *self) {
    self->vtable = vtbl_ConsoleScreenGameB;
    void *c = self->touchFxParticles;
    if (c != NULL) {
        TouchFx_ParticlesDestroy(c);
        _ZdlPv(c);
    }
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->sprites;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
    _ZdlPv(self);
    return self;
}

// 0x020910d8
/*
 * Start (vtable slot 2): main-screen BGs, graphics from /console/background.bin, then one FileObj
 * reopened on the language archive for the kind 0x11 entries and the game data (as ConsoleGameB_Init,
 * including its `ConsoleObj *o` form for obj5C).
 */
void ConsoleScreenGameB_Start(ConsoleScreenGameB *self) {
    GX_SetVisiblePlane(0x1f);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    G2_SetBG3ControlText(0, 0, 0xc, 0);
    G2_SetBG3Priority(3);
    G2_SetBG3Offset(0, 0);
    G2_SetBG2ControlText(0, 0, 0xd, 4);
    G2_SetBG2Priority(2);
    G2_SetBG2Offset(0, 0);
    G2_SetBG1Control(0, 0, 0xe, 2, 0);
    G2_SetBG1Priority(1);
    G2_SetBG1Offset(0, 0);
    G2_SetBG0Control(2, 0, 0x1c, 6, 0);
    G2_SetBG0Priority(0);
    G2_SetBG0Offset(0, 0);

    u8 *buf = (u8 *)_Znwm(0x6620);
    const char *path_f = "/console/background.bin";
    FileObj f;
    f.Open(path_f);
    FileObj_Seek(&f, 0x79460, 0);
    f.Read(0x6620, buf);
    GX_LoadBG3Char(buf + 0x620, 0, 0x6000);
    Console_FillBgScreen(3, 4, 1);
    _ZdlPv(buf);
    FileObj_Close(&f);

    f.Open(s_TouchAnimalPathByLang[g_FileLanguage]);
    buf = (u8 *)_Znam(0x8000);
    FileObj_Seek(&f, s_BackgroundState_Construct_1[0x11 * 2], 0);
    f.Read(s_BackgroundState_Construct_1[0x11 * 2 + 1], buf);
    DC_FlushRange(buf, 0x8000);
    GX_LoadBG2Char(buf, 0, 0x8000);
    Console_FillBgScreen(2, 5, 1);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x8000);
    FileObj_Seek(&f, 0x138000, 0);
    f.Read(0x8000, buf);
    DC_FlushRange(buf, 0x6000);
    GX_LoadBG1Char(buf, 0, 0x6000);
    Console_FillBgScreen(1, 5, 1);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x8000);
    FileObj_Seek(&f, s_ConsoleScreenGameA_Start_1[g_GameData->language * 2 - 2], 0);
    f.Read(s_ConsoleScreenGameA_Start_1[g_GameData->language * 2 - 1], buf);
    DC_FlushRange(buf, 0x6000);
    GX_LoadBG0Char(buf, 0, 0x6000);
    _ZdaPv(buf);

    GX_SetOBJVRamModeChar(0);
    buf = (u8 *)_Znam(0x8000);
    FileObj_Seek(&f, 0x30000, 0);
    f.Read(0x8000, buf);
    FileObj_Seek(&f, 0x188000, 0);
    f.Read(0x2000, buf + 0x1800);
    DC_FlushRange(buf, 0x8000);
    GX_LoadOBJ(buf, 0, 0x8000);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x800);
    FileObj_Seek(&f, s_BackgroundState_Construct_0[0x11 * 2], 0);
    f.Read(s_BackgroundState_Construct_0[0x11 * 2 + 1], buf);
    FileObj_Seek(&f, 0x18b600, 0);
    f.Read(0x20, buf);
    Pal_LoadBg(buf, 0, 0x200, 1);
    Pal_LoadObj(buf, 0, 0x200, 1);
    _ZdaPv(buf);

    SpriteMgr_SetMargins(g_SpriteMgr, 8, 8, 8, 8);
    FileObj_Seek(&f, 0x18b8e8, 0);
    f.Read(0xc6, self->cellData);
    SpriteAnim_Init(&self->spr04.unk10, self->cellData);
    self->spr04.unk14[9] = 0;
    SpriteAnim_Play(&self->spr04.unk10, 0, 0);
    self->spr04.unk14[8] = 0;
    self->spr04.x = 0xf000;
    self->spr04.y = 0xaf00;
    FileObj_Seek(&f, 0x18c068, 0);
    f.Read(0x4e, self->cellData + 0x800);
    SpriteAnim_Init(&self->spr30.unk10, self->cellData + 0x800);
    self->spr30.unk14[9] = 0;
    SpriteAnim_Play(&self->spr30.unk10, 0, 0);
    self->spr30.unk14[8] = 0;
    self->spr30.x = 0x8000;
    self->spr30.y = 0x6000;
    FileObj_Seek(&f, 0x18b9b0, 0);
    f.Read(0x74, self->cellData + 0x400);
    ConsoleObj *o = &self->obj5C;
    o->x = 0x800;
    o->y = 0x6400;
    self->obj5C.unk12 = 0x3f8;
    self->obj5C.unk14 = 0x1f8;
    self->obj5C.unk16 = 0x60a0;
    self->obj74.x = -0x2000;
    self->obj74.y = 0;
    self->obj74.unk12 = 0x40f8;
    self->obj74.unk14 = 0x81f8;
    self->obj74.unk16 = 0x9094;
    self->obj8C.x = 0x2000;
    self->obj8C.y = 0x8300;
    self->obj8C.unk12 = 0xf8;
    self->obj8C.unk14 = 0x1f8;
    self->obj8C.unk16 = 0xa0a0;
    self->timer8F4 = 600;
    self->timer8F4Secs = 0;
    self->timer8F4Rem = 0;
    self->introFrames = 0;
    self->introDone = 0;
    self->unk904 = 0;
    self->unk906 = 0;
    self->unk908 = 0xf0;
    self->unk90A = 0xaf;
    self->lineX = 0xf0;
    self->lineY = 0xaf;
    self->unk910 = 0;
    self->score = 0;
    u8 idx = Rand_UpTo(3) * 2;
    self->unk91C = s_ConsoleScreenGameB_Start_0[idx];
    self->unk91E = s_ConsoleScreenGameB_Start_0[idx + 1];
    self->unk920 = self->unk91C;
    self->unk922 = self->unk91E;
    self->bonusTimeRunning = 0;
    self->unk915 = 0;
    self->timer918 = 0;
    self->unkD598[0] = 0;
    self->unkD5A9[0] = 0;
    self->unkD544 = 0x18;
    self->unkD548 = 1;
    self->unkD53C = 0;
    self->counters[0] = 0;
    self->counters[1] = 0;
    self->counters[2] = 0;
    self->counters[3] = 0;
    self->counters[4] = 0;
    self->counters[5] = 0;
    self->unkD53D = 0;
    self->scale = 0x800;
    self->state = 0;
    self->unkD542 = 0;
    self->unkD543 = 0;
    MIi_CpuClear16(0x801f, self->screen92E, 0x600);
    Console_PutTiles(self->screen92E, 0x261, 0x16, 4, 2, 8);
    Console_PutTiles(self->screen92E, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen92E, 0x3b, 0x12, 4, 2, 8);
    Console_PutTiles(self->screen92E, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen92E, 0x266, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_0, 10);
    Console_PrintDigits(self->screen92E, 0x269, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_1, 0);
    Console_PrintDigits(self->screen92E, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, 0);
    Console_DrawFrame(self->screen92E, 0x1a1, 6, 6, 7);
    Console_FillScreenBuf(self->screenF2E, 5);
    FileObj_Seek(&f, 0x40000, 0);
    f.Read(0x6000, self->chr7530);
    MIi_CpuCopy32(G2_GetBG1CharPtr(), self->chr1530, 0x6000);
    self->animal = 0;
    self->exitStep = 0;
    self->done = 0;
    self->waypoint = 0;
    self->unkD5A8 = 0;
    ConsoleScreenGameB_CountColours(self);
    ConsoleSprites *p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = ConsoleSprites_Construct(p);
    }
    self->sprites = p;
    p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = TouchFx_SpritesInit(p);
    }
    self->touchFxSprites = p;
    TouchFx_SpritesReset(self->touchFxSprites);
    void *q = _Znwm(0x1bd0);
    if (q != NULL) {
        q = TouchFx_ParticlesInit(q);
    }
    self->touchFxParticles = q;
    TouchFx_ParticlesClear(self->touchFxParticles);
}

// 0x02091974
int ConsoleScreenGameB_Update(ConsoleScreenGameB *self) {
    return self->done;
}

// 0x02091980
void ConsoleScreenGameB_Draw(ConsoleScreenGameB *self) {
    if (Fade_IsActive(1)) {
        return;
    }
    SpriteMgr_Begin(g_SpriteMgr, g_MainOamBuffer, 0x80, 1);
    SpriteMgr_SetScroll(g_SpriteMgr, 0, 0);
    if (self->done == 0) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
        if (self->unkD5A8) {
            SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr30, 0);
        }
        TouchFx_ParticlesUpdate(self->touchFxParticles);
        SpriteMgr_Flush(g_SpriteMgr);
        return;
    }
    ConsoleScreenGameB_Intro(self);
    if (self->introDone == 0) {
        SpriteMgr_Flush(g_SpriteMgr);
        return;
    }
    s16 dirX = 0;
    s16 dirY = 0;
    u16 px = self->spr04.x >> 8;
    u16 py = self->spr04.y >> 8;
    if (self->exitStep == 3) {
        Console_GetDirection(s_ConsoleScreenGameB_Draw_0[self->waypoint], s_ConsoleScreenGameB_Draw_0[self->waypoint + 1], px, py, &dirX, &dirY);
        int dist = FxSM_ToInt(Fx_Distance(s_ConsoleScreenGameB_Draw_0[self->waypoint], s_ConsoleScreenGameB_Draw_0[self->waypoint + 1], px, py));
        if (dist > 2) {
            dist = 2;
        }
        Console_MoveByDirection(dirX, dirY, &px, &py, &g_ConsoleScreenGameB_Draw_1, &g_ConsoleScreenGameB_Draw_2, dist);
        ConsoleScreenGameB_PenLine(self, self->lineX, self->lineY, px, py);
        self->spr04.x = px << 8;
        self->spr04.y = py << 8;
        self->lineX = px;
        self->lineY = py;
        if (FxSM_ToInt(Fx_Distance(s_ConsoleScreenGameB_Draw_0[self->waypoint], s_ConsoleScreenGameB_Draw_0[self->waypoint + 1], px, py)) <= 2) {
            if (self->waypoint == 4) {
                self->done = 0;
            } else {
                self->waypoint += 2;
            }
        }
    }
    if (self->exitStep == 4) {
        self->done = 0;
    }
    if (self->spr04.unk14[0x13] == 0) {
        SpriteAnim_Play(&self->spr04.unk10, 0, 0);
    }
    if (self->bonusTimeRunning == 1) {
        self->timer918--;
        self->timer918Secs = self->timer918 / 60;
        self->timer918Rem = self->timer918 % 60;
        if (self->timer918Rem == 0) {
            ConsoleScreenGameB_UpdateProgress(self, 1);
        }
        Console_PutTiles(self->screen92E, 0x26c, 0xc, 2, 2, 9);
        Console_PutTiles(self->screen92E, 0x26f, 0xa, 1, 2, 9);
        Console_PrintDigits(self->screen92E, 0x26e, 2, 9, s_Fmt_ConsoleScreenGameB_Draw_0, self->timer918Secs);
        Console_PrintDigits(self->screen92E, 0x270, 2, 9, s_Fmt_ConsoleScreenGameA_Draw_1, self->timer918Rem);
        Console_DrawFrame(self->screen92E, 0x1a1, 6, 6, 7);
        Console_PutTiles(self->screenF2E, s_BackgroundState_Draw_0[0x11], 0x308, 8, 8, 5);
        if (self->timer918 - self->timer918 / 4 * 4 == 0) {
            self->unk922--;
        }
        self->obj74.x = (s16)self->unk920 << 8;
        self->obj74.y = (s16)self->unk922 << 8;
        if (self->timer918 == 0) {
            MIi_CpuClear16(0x801f, self->screen92E, 0x600);
            Console_PutTiles(self->screen92E, 0x261, 0x16, 4, 2, 8);
            Console_PutTiles(self->screen92E, 0x2a1, 0xe, 4, 2, 8);
            Console_PutTiles(self->screen92E, 0x3b, 0x12, 4, 2, 8);
            Console_DrawFrame(self->screen92E, 0x1a1, 6, 6, 7);
            self->bonusTimeRunning = 0;
            Console_PutTiles(self->screenF2E, s_BackgroundState_Draw_0[0x11], s_BackgroundState_Draw_0[0x11], 8, 8, 5);
        } else if (self->timer918 == 0x3c) {
            self->unk920 = 0x200;
        } else if (self->timer918 == 0x78) {
            Console_PlayKindJingle(0x11);
        }
    } else {
        if (self->timer8F4 != 0) {
            self->timer8F4--;
        }
        self->timer8F4Secs = self->timer8F4 / 60;
        self->timer8F4Rem = self->timer8F4 % 60;
    }
    Console_PutTiles(self->screen92E, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen92E, 0x266, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_0, self->timer8F4Secs);
    Console_PrintDigits(self->screen92E, 0x269, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_1, self->timer8F4Rem);
    Console_PrintDigits(self->screen92E, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, self->score);
    ConsoleScreenGameB_UpdateProgress(self, 0);
    MtxFx22 m;
    fx32 sy = FxSM_Make32(1, (u16)self->scale);
    fx32 sx = FxSM_Make32(1, (u16)self->scale);
    MTX_Scale22_(&m, sx, sy);
    MTX_Transpose22_(&m, &m);
    SetObjAffine((OamAttr *)g_MainOamBuffer, &m);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj74, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj8C, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj5C, 1);
    if (self->unkD5A8) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr30, 0);
    }
    TouchFx_ParticlesUpdate(self->touchFxParticles);
    SpriteMgr_Flush(g_SpriteMgr);
}

// 0x020920d0
void ConsoleScreenGameB_VBlank(ConsoleScreenGameB *self) {
    DC_FlushRange(g_MainOamBuffer, 0x400);
    GX_LoadOAM(g_MainOamBuffer, 0, 0x400);
    DC_FlushRange(g_SubOamBuffer, 0x400);
    GXS_LoadOAM(g_SubOamBuffer, 0, 0x400);
    DC_FlushRange(self->screen92E, 0x600);
    GX_LoadBG0Scr(self->screen92E, 0, 0x600);
    DC_FlushRange(self->screenF2E, 0x600);
    GX_LoadBG2Scr(self->screenF2E, 0, 0x600);
    DC_FlushRange(self->chr1530, 0x6000);
    GX_LoadBG1Char(self->chr1530, 0, 0x6000);
}

// 0x02092188
BOOL ConsoleScreenGameB_IsBusy(ConsoleScreenGameB *self) {
    self->exitStep++;
    switch (self->exitStep) {
    case 1:
        self->done = 1;
        break;
    case 2:
        self->done = 1;
        break;
    case 3:
        self->done = 1;
        break;
    case 4:
        SpriteAnim_Play(&self->spr30.unk10, 1, 0);
        self->spr30.x = 0xe900;
        self->spr30.y = 0x1100;
        self->done = 1;
        break;
    case 5:
        return FALSE;
    }
    return TRUE;
}

// 0x02092238
void ConsoleScreenGameB_Intro(ConsoleScreenGameB *self) {
    if (self->introDone == 1) {
        return;
    }
    DC_FlushRange(self->screen92E, 0x600);
    MIi_CpuClear16(0x801f, self->screen92E, 0x600);
    Console_PutTiles(self->screen92E, 0x261, 0x16, 4, 2, 8);
    Console_PutTiles(self->screen92E, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen92E, 0x3b, 0x12, 4, 2, 8);
    Console_PutTiles(self->screen92E, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen92E, 0x266, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_0, 10);
    Console_PrintDigits(self->screen92E, 0x269, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_1, 0);
    Console_PrintDigits(self->screen92E, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, 0);
    Console_DrawFrame(self->screen92E, 0x1a1, 6, 6, 7);
    self->introFrames++;
    if (self->introFrames >= 0x5a) {
        self->introDone = 1;
    } else if (self->introFrames >= 0x3c) {
        Console_PutTiles(self->screen92E, 0x107, 0x40, 0x11, 5, 8);
        Sound_PlaySeq(0xd4, 2);
    } else if (self->introFrames >= 0x28) {
        Console_PutTiles(self->screen92E, 0x10d, 0xe0, 4, 6, 8);
    } else if (self->introFrames >= 0x14) {
        Console_PutTiles(self->screen92E, 0x10d, 0xe4, 4, 6, 8);
    } else {
        Console_PutTiles(self->screen92E, 0x10d, 0xe8, 4, 6, 8);
    }
    if (self->introFrames == 0x28) {
        self->done = 0;
    }
    if (self->introFrames == 0x5a) {
        self->done = 0;
        self->unkD5A8 = 1;
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
}

/* u32 view of the two character buffers of ConsoleScreenGameB (declared u8[0x6000] in the header) [EX]. */
struct CSGBChr {
    u8 pad[0x1530];
    u32 chr1530[0x1800];
    u32 chr7530[0x1800];
};
// 0x02092510
void ConsoleScreenGameB_PenAt(ConsoleScreenGameB *self, u16 x, u16 y) {
    s16 bit = x - (x & ~7);
    bit = bit << 2;
    s16 row = (y >> 3) << 8;
    s16 col = x & ~7;
    s16 line = y - (y & ~7);
    if ((((CSGBChr *)self)->chr7530[col + row + line] >> bit) & 0xf) {
        SpriteAnim_TickOnce(&self->spr04.unk10);
    } else {
        SpriteAnim_Play(&self->spr04.unk10, 0, 0);
    }
    u8 i;
    for (i = 0; i < 21; i++) {
        s16 c = x & ~7;
        s16 b = x - (x & ~7);
        b = b << 2;
        s16 r = (y >> 3) << 8;
        s16 l = y - (y & ~7);
        u32 v = (((CSGBChr *)self)->chr1530[c + r + l] >> b) & 0xf;
        if (v) {
            self->score++;
            ((CSGBChr *)self)->chr1530[c + r + l] -= v << b;
            u32 color = (((CSGBChr *)self)->chr7530[c + r + l] >> b) & 0xf;
            if (color == 3) {
                color = 4;
            } else if (color == 4) {
                color = 8;
            } else if (color == 5) {
                color = 0x10;
            } else if (color == 6) {
                color = 0x20;
            } else if (color == 7) {
                color = 0x40;
            } else if (color == 8) {
                color = 0x80;
            } else if (color == 9) {
                color = 0x100;
            } else if (color == 10) {
                color = 0x200;
            } else if (color == 11) {
                color = 0x400;
            } else if (color == 12) {
                color = 0x800;
            } else if (color == 13) {
                color = 0x1000;
            } else if (color == 14) {
                color = 0x2000;
            } else if (color == 15) {
                color = 0x4000;
            }
            if (color == (color & self->colorFlags[0])) {
                self->counters[0]++;
            }
            if (color == (color & self->colorFlags[1])) {
                self->counters[1]++;
            }
            if (color == (color & self->colorFlags[2])) {
                self->counters[2]++;
            }
            if (color == (color & self->colorFlags[3])) {
                self->counters[3]++;
            }
            if (color == (color & self->colorFlags[4])) {
                self->counters[4]++;
            }
            if (color == (color & self->colorFlags[5])) {
                self->counters[5]++;
            }
        }
        if (i == 0) {
            y--;
        } else if (i == 1) {
            x++;
        } else if (i == 2) {
            y++;
        } else if (i == 3) {
            y++;
        } else if (i == 4) {
            x--;
        } else if (i == 5) {
            x--;
        } else if (i == 6) {
            y--;
        } else if (i == 7) {
            y--;
        } else if (i == 8) {
            x--;
        } else if (i == 9) {
            y++;
        } else if (i == 10) {
            y++;
        } else if (i == 11) {
            x++;
            y++;
        } else if (i == 12) {
            x++;
        } else if (i == 13) {
            x++;
        } else if (i == 14) {
            x++;
            y--;
        } else if (i == 15) {
            y--;
        } else if (i == 16) {
            y--;
        } else if (i == 17) {
            x--;
            y--;
        } else if (i == 18) {
            x--;
        } else if (i == 19) {
            x--;
        }
    }
    for (;;) {
        if (self->score < (u32)self->unkD544) {
            return;
        }
        TouchFx_ParticlesSpawn(self->touchFxParticles, x, y, (s16)self->unkD548);
        self->unkD548 = Rand_UpTo(2) + 1;
        self->unkD544 += self->unkD548 << 8;
        Sound_PlaySeq(0x9e, 2);
    }
}

// 0x02092a48
void ConsoleScreenGameB_PenLine(ConsoleScreenGameB *self, u16 x0, u16 y0, u16 x1, u16 y1) {
    int err;
    int dx;
    int dy;
    int sx;
    int sy;
    sx = 1;
    sy = 1;
    dx = x1 - x0;
    dy = y1 - y0;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    }
    if (dx > dy) {
        int i;
        err = dx >> 1;
        for (i = 0; i < dx; i++) {
            ConsoleScreenGameB_PenAt(self, x0, y0);
            x0 += sx;
            err -= dy;
            if (err < 0) {
                y0 += sy;
                err += dx;
            }
        }
    } else {
        int i;
        err = dy >> 1;
        for (i = 0; i < dy; i++) {
            ConsoleScreenGameB_PenAt(self, x0, y0);
            y0 += sy;
            err -= dx;
            if (err < 0) {
                x0 += sx;
                err += dy;
            }
        }
    }
}

/*
 * Colour counters [BG, CD] (generated code): the
 * ConsoleScreenGameB copy of ConsoleGameB_CountColours (src/console_game_02085714.cpp).
 */
// 0x02092b58
void ConsoleScreenGameB_CountColours(ConsoleScreenGameB *self) {
    int v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15;
    s16 x, k, y;
    u32 *dst = (u32 *)self->chr1530;
    u32 *src = (u32 *)self->chr7530;
    int f = self->animal;
    v1 = 0;
    self->targets[0] = v1;
    self->targets[1] = v1;
    self->targets[2] = v1;
    self->targets[3] = v1;
    self->targets[4] = v1;
    self->targets[5] = v1;
    v1 = (f & 1) ? 1 : v1;
    v2 = (f & 2) ? 2 : 0;
    v3 = (f & 4) ? 3 : 0;
    v4 = (f & 8) ? 4 : 0;
    v5 = (f & 0x10) ? 5 : 0;
    v6 = (f & 0x20) ? 6 : 0;
    v7 = (f & 1) && (f & 8) ? 7 : 0;
    v8 = (f & 1) && (f & 2) ? 8 : 0;
    v9 = (f & 8) && (f & 0x10) ? 9 : 0;
    v10 = (f & 2) && (f & 0x10) ? 10 : 0;
    v11 = (f & 2) && (f & 4) ? 11 : 0;
    v12 = (f & 0x10) && (f & 0x20) ? 12 : 0;
    v13 = (f & 4) && (f & 0x20) ? 13 : 0;
    v14 = (f & 1) && (f & 2) && (f & 8) && (f & 0x10) ? 14 : 0;
    v15 = (f & 2) && (f & 4) && (f & 0x10) && (f & 0x20) ? 15 : 0;
    self->colorFlags[0] = !(f & 1);
    self->colorFlags[1] = (f & 2) ? 0 : 0x2;
    self->colorFlags[2] = (f & 4) ? 0 : 0x4;
    self->colorFlags[3] = (f & 8) ? 0 : 0x8;
    self->colorFlags[4] = (f & 0x10) ? 0 : 0x10;
    self->colorFlags[5] = (f & 0x20) ? 0 : 0x20;
    if (!((f & 1) && (f & 8))) {
        if (f & 1) {
            self->colorFlags[3] |= 0x40;
        } else if (f & 8) {
            self->colorFlags[0] |= 0x40;
        } else {
            self->colorFlags[3] |= 0x40;
        }
    }
    if (!((f & 1) && (f & 2))) {
        if (f & 1) {
            self->colorFlags[1] |= 0x80;
        } else {
            self->colorFlags[0] |= 0x80;
        }
    }
    if (!((f & 8) && (f & 0x10))) {
        if (f & 8) {
            self->colorFlags[4] |= 0x100;
        } else if (f & 0x10) {
            self->colorFlags[3] |= 0x100;
        } else {
            self->colorFlags[4] |= 0x100;
        }
    }
    if (!((f & 2) && (f & 4))) {
        if (f & 2) {
            self->colorFlags[2] |= 0x400;
        } else {
            self->colorFlags[1] |= 0x400;
        }
    }
    if (!((f & 0x10) && (f & 0x20))) {
        if (f & 0x10) {
            self->colorFlags[5] |= 0x800;
        } else if (f & 0x20) {
            self->colorFlags[4] |= 0x800;
        } else {
            self->colorFlags[5] |= 0x800;
        }
    }
    if (!((f & 4) && (f & 0x20))) {
        if (f & 4) {
            self->colorFlags[5] |= 0x1000;
        } else {
            self->colorFlags[2] |= 0x1000;
        }
    }
    if (!((f & 2) && (f & 0x10))) {
        if (f & 2) {
            self->colorFlags[4] |= 0x200;
        } else if (f & 0x10) {
            self->colorFlags[1] |= 0x200;
        } else if ((f & 1) && (f & 0x20)) {
            self->colorFlags[1] |= 0x200;
        } else if (f & 1) {
            self->colorFlags[4] |= 0x200;
        } else {
            self->colorFlags[1] |= 0x200;
        }
    }
    if (!((f & 1) && (f & 2) && (f & 8) && (f & 0x10))) {
        if ((f & 2) && (f & 8) && (f & 0x10)) {
            self->colorFlags[0] |= 0x2000;
        } else if ((f & 1) && (f & 8) && (f & 0x10)) {
            self->colorFlags[1] |= 0x2000;
        } else if ((f & 1) && (f & 2) && (f & 0x10)) {
            self->colorFlags[3] |= 0x2000;
        } else if ((f & 1) && (f & 2) && (f & 8)) {
            self->colorFlags[4] |= 0x2000;
        } else if ((f & 1) && (f & 2)) {
            self->colorFlags[3] |= 0x2000;
        } else if ((f & 2) && (f & 0x10)) {
            self->colorFlags[0] |= 0x2000;
        } else if ((f & 8) && (f & 0x10)) {
            self->colorFlags[0] |= 0x2000;
        } else if ((f & 1) && (f & 4)) {
            self->colorFlags[4] |= 0x2000;
        } else if ((f & 1) && (f & 0x10)) {
            self->colorFlags[3] |= 0x2000;
        } else if ((f & 2) && (f & 8)) {
            self->colorFlags[0] |= 0x2000;
        } else if (f & 1) {
            self->colorFlags[4] |= 0x2000;
        } else if (f & 2) {
            self->colorFlags[3] |= 0x2000;
        } else if (f & 8) {
            self->colorFlags[4] |= 0x2000;
        } else if (f & 0x10) {
            self->colorFlags[0] |= 0x2000;
        } else {
            self->colorFlags[3] |= 0x2000;
        }
    }
    if (!((f & 2) && (f & 4) && (f & 0x10) && (f & 0x20))) {
        if ((f & 4) && (f & 0x10) && (f & 0x20)) {
            self->colorFlags[1] |= 0x4000;
        } else if ((f & 2) && (f & 0x10) && (f & 0x20)) {
            self->colorFlags[2] |= 0x4000;
        } else if ((f & 2) && (f & 4) && (f & 0x20)) {
            self->colorFlags[4] |= 0x4000;
        } else if ((f & 2) && (f & 4) && (f & 0x10)) {
            self->colorFlags[5] |= 0x4000;
        } else if ((f & 2) && (f & 4)) {
            self->colorFlags[5] |= 0x4000;
        } else if ((f & 4) && (f & 0x20)) {
            self->colorFlags[1] |= 0x4000;
        } else if ((f & 0x10) && (f & 0x20)) {
            self->colorFlags[2] |= 0x4000;
        } else if ((f & 2) && (f & 0x10)) {
            self->colorFlags[5] |= 0x4000;
        } else if ((f & 2) && (f & 0x20)) {
            self->colorFlags[2] |= 0x4000;
        } else if ((f & 4) && (f & 0x10)) {
            self->colorFlags[5] |= 0x4000;
        } else if (f & 2) {
            self->colorFlags[5] |= 0x4000;
        } else if (f & 4) {
            self->colorFlags[1] |= 0x4000;
        } else {
            self->colorFlags[2] |= 0x4000;
        }
    }
    for (k = 0; k < 0x300; k++) {
        for (y = 0; y < 8; y++) {
            for (x = 0; x < 8; x++) {
                int v = (src[k * 8 + y] >> (x * 4)) & 0xf;
                if (v == v1) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v2) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v3) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v4) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v5) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v6) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v7) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v8) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v9) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v10) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v11) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v12) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v13) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v14) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v15) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                }
                if (v == 1) {
                    if ((self->colorFlags[0] & 0x1) == 0x1) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x1) == 0x1) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x1) == 0x1) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x1) == 0x1) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x1) == 0x1) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x1) == 0x1) {
                        self->targets[5]++;
                    }
                } else if (v == 2) {
                    if ((self->colorFlags[0] & 0x2) == 0x2) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x2) == 0x2) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x2) == 0x2) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x2) == 0x2) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x2) == 0x2) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x2) == 0x2) {
                        self->targets[5]++;
                    }
                } else if (v == 3) {
                    if ((self->colorFlags[0] & 0x4) == 0x4) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x4) == 0x4) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x4) == 0x4) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x4) == 0x4) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x4) == 0x4) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x4) == 0x4) {
                        self->targets[5]++;
                    }
                } else if (v == 4) {
                    if ((self->colorFlags[0] & 0x8) == 0x8) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x8) == 0x8) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x8) == 0x8) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x8) == 0x8) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x8) == 0x8) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x8) == 0x8) {
                        self->targets[5]++;
                    }
                } else if (v == 5) {
                    if ((self->colorFlags[0] & 0x10) == 0x10) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x10) == 0x10) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x10) == 0x10) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x10) == 0x10) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x10) == 0x10) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x10) == 0x10) {
                        self->targets[5]++;
                    }
                } else if (v == 6) {
                    if ((self->colorFlags[0] & 0x20) == 0x20) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x20) == 0x20) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x20) == 0x20) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x20) == 0x20) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x20) == 0x20) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x20) == 0x20) {
                        self->targets[5]++;
                    }
                } else if (v == 7) {
                    if ((self->colorFlags[0] & 0x40) == 0x40) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x40) == 0x40) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x40) == 0x40) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x40) == 0x40) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x40) == 0x40) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x40) == 0x40) {
                        self->targets[5]++;
                    }
                } else if (v == 8) {
                    if ((self->colorFlags[0] & 0x80) == 0x80) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x80) == 0x80) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x80) == 0x80) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x80) == 0x80) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x80) == 0x80) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x80) == 0x80) {
                        self->targets[5]++;
                    }
                } else if (v == 9) {
                    if ((self->colorFlags[0] & 0x100) == 0x100) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x100) == 0x100) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x100) == 0x100) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x100) == 0x100) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x100) == 0x100) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x100) == 0x100) {
                        self->targets[5]++;
                    }
                } else if (v == 10) {
                    if ((self->colorFlags[0] & 0x200) == 0x200) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x200) == 0x200) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x200) == 0x200) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x200) == 0x200) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x200) == 0x200) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x200) == 0x200) {
                        self->targets[5]++;
                    }
                } else if (v == 11) {
                    if ((self->colorFlags[0] & 0x400) == 0x400) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x400) == 0x400) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x400) == 0x400) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x400) == 0x400) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x400) == 0x400) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x400) == 0x400) {
                        self->targets[5]++;
                    }
                } else if (v == 12) {
                    if ((self->colorFlags[0] & 0x800) == 0x800) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x800) == 0x800) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x800) == 0x800) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x800) == 0x800) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x800) == 0x800) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x800) == 0x800) {
                        self->targets[5]++;
                    }
                } else if (v == 13) {
                    if ((self->colorFlags[0] & 0x1000) == 0x1000) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x1000) == 0x1000) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x1000) == 0x1000) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x1000) == 0x1000) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x1000) == 0x1000) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x1000) == 0x1000) {
                        self->targets[5]++;
                    }
                } else if (v == 14) {
                    if ((self->colorFlags[0] & 0x2000) == 0x2000) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x2000) == 0x2000) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x2000) == 0x2000) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x2000) == 0x2000) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x2000) == 0x2000) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x2000) == 0x2000) {
                        self->targets[5]++;
                    }
                } else if (v == 15) {
                    if ((self->colorFlags[0] & 0x4000) == 0x4000) {
                        self->targets[0]++;
                    }
                    if ((self->colorFlags[1] & 0x4000) == 0x4000) {
                        self->targets[1]++;
                    }
                    if ((self->colorFlags[2] & 0x4000) == 0x4000) {
                        self->targets[2]++;
                    }
                    if ((self->colorFlags[3] & 0x4000) == 0x4000) {
                        self->targets[3]++;
                    }
                    if ((self->colorFlags[4] & 0x4000) == 0x4000) {
                        self->targets[4]++;
                    }
                    if ((self->colorFlags[5] & 0x4000) == 0x4000) {
                        self->targets[5]++;
                    }
                }
            }
        }
    }
}

// 0x02094048
void ConsoleScreenGameB_UpdateProgress(ConsoleScreenGameB *self, int arg) {
    self->unkD53D = 0;
    if (self->counters[0] > self->targets[0] * 80 / 100) {
        self->unkD53D++;
    }
    if (self->counters[1] > self->targets[1] * 80 / 100) {
        self->unkD53D++;
    }
    if (self->counters[2] > self->targets[2] * 80 / 100) {
        self->unkD53D++;
    }
    if (self->counters[3] > self->targets[3] * 80 / 100) {
        self->unkD53D++;
    }
    if (self->counters[4] > self->targets[4] * 80 / 100) {
        self->unkD53D++;
    }
    if (self->counters[5] > self->targets[5] * 80 / 100) {
        self->unkD53D++;
    }
    if (self->unkD53D >= 5) {
        if (self->state == 1) {
            self->obj5C.unk12 = 0x3f8;
            self->obj5C.unk14 = 0x81f8;
            self->obj5C.unk16 = 0x6306;
            self->obj8C.unk12 = 0xf8;
            self->obj8C.unk14 = 0x41f8;
            self->obj8C.unk16 = 0xa340;
            self->scale -= 300;
            if (self->scale < 0) {
                self->scale = 0x800;
                self->state = 2;
            }
        } else if (self->state == 2) {
            self->obj5C.y = 0x6500;
            self->obj5C.unk12 = 0x3f8;
            self->obj5C.unk14 = 0x81f8;
            self->obj5C.unk16 = 0x630a;
            self->obj8C.unk12 = 0xf8;
            self->obj8C.unk14 = 0x41f8;
            self->obj8C.unk16 = 0xa342;
            self->scale -= 300;
            if (self->scale < 0 && self->scale == 0) {
                self->scale = 0x800;
                self->state = 3;
            }
        } else if (self->state == 3) {
            self->obj5C.y = 0x6800;
            if (!self->unkD543) {
                self->unkD543 = 1;
                self->scale = 0x800;
            }
            self->obj5C.unk12 = 0x3f8;
            self->obj5C.unk14 = 0x81f8;
            self->obj5C.unk16 = 0x630e;
            self->obj8C.unk12 = 0xf8;
            self->obj8C.unk14 = 0x41f8;
            self->obj8C.unk16 = 0xa344;
            self->scale -= 300;
            if (self->scale < 0) {
                self->scale = 0;
                self->state = 4;
            }
        }
    } else if (self->unkD53D >= 3) {
        if (self->state == 1) {
            self->obj5C.unk12 = 0x3f8;
            self->obj5C.unk14 = 0x81f8;
            self->obj5C.unk16 = 0x6306;
            self->obj8C.unk12 = 0xf8;
            self->obj8C.unk14 = 0x41f8;
            self->obj8C.unk16 = 0xa340;
            self->scale -= 300;
            if (self->scale < 0) {
                self->scale = 0x800;
                self->state = 2;
            }
        } else if (self->state == 2) {
            self->obj5C.y = 0x6500;
            if (!self->unkD542) {
                self->unkD542 = 1;
                self->scale = 0x800;
            }
            self->obj5C.unk12 = 0x3f8;
            self->obj5C.unk14 = 0x81f8;
            self->obj5C.unk16 = 0x630a;
            self->obj8C.unk12 = 0xf8;
            self->obj8C.unk14 = 0x41f8;
            self->obj8C.unk16 = 0xa342;
            self->scale -= 300;
            if (self->scale < 0) {
                self->scale = 0;
                self->state = 3;
            }
        }
    } else if (self->unkD53D >= 1) {
        self->state = 1;
        self->obj5C.unk12 = 0x3f8;
        self->obj5C.unk14 = 0x81f8;
        self->obj5C.unk16 = 0x6306;
        self->obj8C.unk12 = 0xf8;
        self->obj8C.unk14 = 0x41f8;
        self->obj8C.unk16 = 0xa340;
        if (self->state == 1) {
            self->scale -= 300;
            if (self->scale < 0) {
                self->scale = 0;
                self->state = 2;
            }
        }
    }
}

// 0x0209446c
ConsoleScreenGameC *ConsoleScreenGameC_Construct(ConsoleScreenGameC *self) {
    self->vtable = vtbl_ConsoleScreenGameC;
    CSG_INIT_SPRITE(&self->spr04);
    CSG_INIT_SPRITE(&self->spr30);
    CSG_INIT_SPRITE(&self->spr5C);
    CSG_INIT_SPRITE(&self->spr88);
    CSG_INIT_OBJ(&self->objB4);
    return self;
}

// 0x020944f4
ConsoleScreenGameC *ConsoleScreenGameC_Dtor(ConsoleScreenGameC *self) {
    self->vtable = vtbl_ConsoleScreenGameC;
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->sprites;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
    return self;
}

// 0x02094550
ConsoleScreenGameC *ConsoleScreenGameC_DeletingDtor(ConsoleScreenGameC *self) {
    self->vtable = vtbl_ConsoleScreenGameC;
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->sprites;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
    _ZdlPv(self);
    return self;
}

// 0x020945b4
/*
 * Start (vtable slot 2): main-screen BGs, graphics from /console/background.bin and the language
 * archive (kind 0xE entries), then the game state (as ConsoleGameC_Init).
 */
void ConsoleScreenGameC_Start(ConsoleScreenGameC *self) {
    GX_SetVisiblePlane(0x1d);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    G2_SetBG3ControlText(0, 0, 0xc, 0);
    G2_SetBG3Priority(3);
    G2_SetBG3Offset(0, 0);
    G2_SetBG2ControlText(0, 0, 0xd, 4);
    G2_SetBG2Priority(2);
    G2_SetBG2Offset(0, 0);
    G2_SetBG1Control(0, 0, 0xe, 2, 0);
    G2_SetBG1Priority(0);
    G2_SetBG1Offset(0x8c, 0x96);
    G2_SetBG0Control(2, 0, 0x1c, 6, 0);
    G2_SetBG0Priority(1);
    G2_SetBG0Offset(0, 0);

    u8 *buf = (u8 *)_Znwm(0x6620);
    const char *path_f1 = "/console/background.bin";
    FileObj f1;
    f1.Open(path_f1);
    FileObj_Seek(&f1, 0x79460, 0);
    f1.Read(0x6620, buf);
    GX_LoadBG3Char(buf + 0x620, 0, 0x6000);
    Console_FillBgScreen(3, 4, 1);
    _ZdlPv(buf);

    buf = (u8 *)_Znam(0x8000);
    PathFile f2(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f2, s_BackgroundState_Construct_1[0xe * 2], 0);
    f2.Read(s_BackgroundState_Construct_1[0xe * 2 + 1], buf);
    DC_FlushRange(buf, 0x8000);
    GX_LoadBG2Char(buf, 0, 0x8000);
    Console_FillBgScreen(2, 5, 1);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x8000);
    const char *path_f3 = s_TouchAnimalPathByLang[g_FileLanguage];
    FileObj f3;
    f3.Open(path_f3);
    FileObj_Seek(&f3, s_ConsoleScreenGameA_Start_1[g_GameData->language * 2 - 2], 0);
    f3.Read(s_ConsoleScreenGameA_Start_1[g_GameData->language * 2 - 1], buf);
    DC_FlushRange(buf, 0x6000);
    GX_LoadBG0Char(buf, 0, 0x6000);
    _ZdaPv(buf);

    GX_SetOBJVRamModeChar(0);
    buf = (u8 *)_Znam(0x8000);
    PathFile f4(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f4, 0x30000, 0);
    f4.Read(0x8000, buf);
    DC_FlushRange(buf, 0x8000);
    GX_LoadOBJ(buf, 0, 0x8000);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x800);
    PathFile f5(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f5, s_BackgroundState_Construct_0[0xe * 2], 0);
    f5.Read(s_BackgroundState_Construct_0[0xe * 2 + 1], buf);
    Pal_LoadBg(buf, 0, 0x200, 1);
    Pal_LoadObj(buf, 0, 0x200, 1);
    _ZdaPv(buf);

    ConsBg_Load(0x12, G2_GetBG1CharPtr(), 0, 0, 1);
    SpriteMgr_SetMargins(g_SpriteMgr, 8, 8, 8, 8);

    PathFile f6(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f6, 0x18b620, 0);
    f6.Read(0x30, self->cellData);
    SpriteAnim_Init(&self->spr04.unk10, self->cellData);
    self->spr04.unk14[9] = 0;
    SpriteAnim_Play(&self->spr04.unk10, 0, 0);
    self->spr04.unk14[8] = 0;
    self->spr04.x = 0xf000;
    self->spr04.y = 0xaf00;
    self->spr04.unk0E = 1;

    PathFile f7(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f7, 0x18b768, 0);
    f7.Read(0x17e, self->cellData + 0x400);
    SpriteAnim_Init(&self->spr30.unk10, self->cellData + 0x400);
    self->spr30.unk14[9] = 0;
    SpriteAnim_Play(&self->spr30.unk10, 0, 0);
    self->spr30.unk14[8] = 0;
    self->spr30.x = 0x7a00;
    self->spr30.y = 0xba00;
    self->spr30.unk0E = 1;
    SpriteAnim_Init(&self->spr5C.unk10, self->cellData + 0x400);
    self->spr5C.unk14[9] = 0;
    SpriteAnim_Play(&self->spr5C.unk10, 2, 0);
    self->spr5C.unk14[8] = 0;
    self->spr5C.x = 0x7a00;
    self->spr5C.y = 0xba00;
    self->spr5C.unk0E = 0;

    const char *path_f8 = s_TouchAnimalPathByLang[g_FileLanguage];
    FileObj f8;
    f8.Open(path_f8);
    FileObj_Seek(&f8, 0x18ba24, 0);
    f8.Read(0x644, self->cellData + 0x800);
    SpriteAnim_Init(&self->spr88.unk10, self->cellData + 0x800);
    self->spr88.unk14[9] = 0;
    SpriteAnim_Play(&self->spr88.unk10, 0, 0);
    self->spr88.unk14[8] = 0;
    self->spr88.unk14[0x11] = 0;
    self->spr88.x = 0xc00;
    self->spr88.y = 0x6800;
    self->spr88.unk0C = 0;

    self->objB4.x = 0x2400;
    self->objB4.y = 0x8500;
    self->objB4.unk12 = 0xf8;
    self->objB4.unk14 = 0x1f8;
    self->objB4.unk16 = 0xa0a0;
    self->timer28D0 = 600;
    self->minutes28D4 = 0;
    self->seconds28D8 = 0;
    self->introTimer = 0;
    self->introDone = 0;
    *(u16 *)&self->unk28E0[0] = 0;
    *(u16 *)&self->unk28E0[2] = 0;
    *(u16 *)&self->unk28E0[4] = 0xf0;
    *(u16 *)&self->unk28E0[6] = 0xaf;
    self->lineX = 0xf0;
    self->lineY = 0xaf;
    self->unk28EC[0] = 0;
    self->penX = 0xf0;
    self->penY = 0xaf;
    self->penCount = 0;
    self->nextHits = 0x96;
    self->score = 0;
    self->unk9508[0] = 0;
    self->unk9518[0] = 0;
    MIi_CpuClear16(0x801f, self->screen28FA, 0x600);
    Console_PutTiles(self->screen28FA, 0x261, 0x16, 4, 2, 8);
    Console_PutTiles(self->screen28FA, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen28FA, 0x3b, 0x12, 4, 2, 8);
    Console_PutTiles(self->screen28FA, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen28FA, 0x266, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_0, 10);
    Console_PrintDigits(self->screen28FA, 0x269, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_1, 0);
    Console_PrintDigits(self->screen28FA, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, 0);
    Console_DrawFrame(self->screen28FA, 0x181, 7, 7, 7);
    Console_FillScreenBuf(self->screen2EFA, 5);

    PathFile f9(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f9, 0x38000, 0);
    f9.Read(0x6000, self->chr34FC);
    self->unk28CC = 0;
    self->unk28CE = 0;
    self->exitStep = 0;
    self->done = 0;
    self->waypoint = 0;
    ConsoleSprites *p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = ConsoleSprites_Construct(p);
    }
    self->sprites = p;
    p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = TouchFx_SpritesInit(p);
    }
    self->touchFxSprites = p;
    TouchFx_SpritesReset(self->touchFxSprites);
    self->unk9504[0] = 0;
    self->level = 0;
}

// 0x02094f3c
int ConsoleScreenGameC_Update(ConsoleScreenGameC *self) {
    return self->done;
}

// 0x02094f48
void ConsoleScreenGameC_Draw(ConsoleScreenGameC *self) {
    if (Fade_IsActive(1)) {
        return;
    }
    SpriteMgr_Begin(g_SpriteMgr, g_MainOamBuffer, 0x80, 1);
    SpriteMgr_SetScroll(g_SpriteMgr, 0, 0);
    if (self->done == 0) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr30, 0);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr88, 0);
        ConsoleScreenGameC_UpdateScore(self);
        SpriteMgr_Flush(g_SpriteMgr);
        return;
    }
    ConsoleScreenGameC_Intro(self);
    if (self->introDone == 0) {
        SpriteMgr_Flush(g_SpriteMgr);
        return;
    }
    s16 dirX = 0;
    s16 dirY = 0;
    u16 px = self->spr04.x >> 8;
    u16 py = self->spr04.y >> 8;
    if (self->exitStep == 3) {
        Console_GetDirection(s_ConsoleScreenGameC_Draw_0[self->waypoint], s_ConsoleScreenGameC_Draw_0[self->waypoint + 1], px, py, &dirX, &dirY);
        int dist = FxSM_ToInt(Fx_Distance(s_ConsoleScreenGameC_Draw_0[self->waypoint], s_ConsoleScreenGameC_Draw_0[self->waypoint + 1], px, py));
        if (dist > 2) {
            dist = 2;
        }
        Console_MoveByDirection(dirX, dirY, &px, &py, &g_ConsoleScreenGameC_Draw_1, &g_ConsoleScreenGameC_Draw_2, dist);
        ConsoleScreenGameC_PenLine(self, self->lineX, self->lineY, px, py);
        self->spr04.x = px << 8;
        self->spr04.y = py << 8;
        self->lineX = px;
        self->lineY = py;
        if (FxSM_ToInt(Fx_Distance(s_ConsoleScreenGameC_Draw_0[self->waypoint], s_ConsoleScreenGameC_Draw_0[self->waypoint + 1], px, py)) <= 2) {
            if (self->waypoint == 8) {
                self->done = 0;
            } else {
                self->waypoint += 2;
            }
        }
    }
    if (self->exitStep == 4) {
        *(vu32 *)0x4000014 = 0x1ff002f;
        ConsBg_Load(0x13, 0, G2_GetBG1ScrPtr(), 0, 0);
        self->done = 0;
    }
    if (self->spr04.unk14[0x13] == 0) {
        SpriteAnim_Play(&self->spr04.unk10, 0, 0);
    }
    ConsoleScreenGameC_UpdateScore(self);
    if (self->timer28D0 != 0) {
        self->timer28D0--;
    }
    self->minutes28D4 = self->timer28D0 / 60;
    self->seconds28D8 = self->timer28D0 % 60;
    Console_PutTiles(self->screen28FA, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen28FA, 0x266, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_0, self->minutes28D4);
    Console_PrintDigits(self->screen28FA, 0x269, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_1, self->seconds28D8);
    Console_PrintDigits(self->screen28FA, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, self->score);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7e, &self->spr30, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr5C, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objB4, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr88, 0);
    SpriteMgr_Flush(g_SpriteMgr);
}

// 0x020953b8
void ConsoleScreenGameC_VBlank(ConsoleScreenGameC *self) {
    DC_FlushRange(g_MainOamBuffer, 0x400);
    GX_LoadOAM(g_MainOamBuffer, 0, 0x400);
    DC_FlushRange(g_SubOamBuffer, 0x400);
    GXS_LoadOAM(g_SubOamBuffer, 0, 0x400);
    DC_FlushRange(self->screen28FA, 0x600);
    GX_LoadBG0Scr(self->screen28FA, 0, 0x600);
    DC_FlushRange(self->screen2EFA, 0x600);
    GX_LoadBG2Scr(self->screen2EFA, 0, 0x600);
}

// 0x0209544c
BOOL ConsoleScreenGameC_IsBusy(ConsoleScreenGameC *self) {
    self->exitStep++;
    switch (self->exitStep) {
    case 1:
        self->done = 1;
        break;
    case 2:
        self->done = 1;
        break;
    case 3:
        self->done = 1;
        break;
    case 4:
        self->done = 1;
        break;
    case 5:
        return FALSE;
    }
    return TRUE;
}

// 0x020954d4
void ConsoleScreenGameC_Intro(ConsoleScreenGameC *self) {
    if (self->introDone == 1) {
        return;
    }
    DC_FlushRange(self->screen28FA, 0x600);
    MIi_CpuClear16(0x801f, self->screen28FA, 0x600);
    Console_PutTiles(self->screen28FA, 0x261, 0x16, 4, 2, 8);
    Console_PutTiles(self->screen28FA, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen28FA, 0x3b, 0x12, 4, 2, 8);
    Console_PutTiles(self->screen28FA, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen28FA, 0x266, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_0, 10);
    Console_PrintDigits(self->screen28FA, 0x269, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_1, 0);
    Console_PrintDigits(self->screen28FA, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, 0);
    Console_DrawFrame(self->screen28FA, 0x181, 7, 7, 7);
    self->introTimer++;
    if (self->introTimer >= 0x5a) {
        self->introDone = 1;
    } else if (self->introTimer >= 0x3c) {
        Console_PutTiles(self->screen28FA, 0x107, 0x40, 0x11, 5, 8);
        Sound_PlaySeq(0xd4, 2);
    } else if (self->introTimer >= 0x28) {
        Console_PutTiles(self->screen28FA, 0x10d, 0xe0, 4, 6, 8);
    } else if (self->introTimer >= 0x14) {
        Console_PutTiles(self->screen28FA, 0x10d, 0xe4, 4, 6, 8);
    } else {
        Console_PutTiles(self->screen28FA, 0x10d, 0xe8, 4, 6, 8);
    }
    if (self->introTimer == 0x28) {
        self->done = 0;
    }
    if (self->introTimer == 0x5a) {
        self->done = 0;
        *(vu32 *)0x4000000 = (*(vu32 *)0x4000000 & ~0x1f00) | 0x1f00;
        ConsBg_Load(0x14, 0, G2_GetBG1ScrPtr(), 0, 0);
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr30, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr88, 0);
}

// 0x02095800
void ConsoleScreenGameC_PenAt(ConsoleScreenGameC *self, int x, int y) {
    SpriteAnim_TickOnce(&self->spr04.unk10);
    if (self->penX - 2 < x && self->penX + 2 > x && self->penY - 2 < y && self->penY + 2 > y) {
        return;
    }
    /* Pixel test as in ConsoleScreenGameD_PenAt [EX]. */
    s16 bit = x - (x & ~7);
    bit = bit << 2;
    s16 row = (y >> 3) << 8;
    s16 col = x & ~7;
    s16 line = y - (y & ~7);
    if ((self->chr34FC[col + row + line] >> bit) & 0xf) {
        self->penCount++;
        self->penX = x;
        self->penY = y;
    }
}

// 0x020958c4
void ConsoleScreenGameC_PenLine(ConsoleScreenGameC *self, u16 x0, u16 y0, u16 x1, u16 y1) {
    int err;
    int dx;
    int dy;
    int sx;
    int sy;
    sx = 1;
    sy = 1;
    dx = x1 - x0;
    dy = y1 - y0;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    }
    if (dx > dy) {
        int i;
        err = dx >> 1;
        for (i = 0; i < dx; i++) {
            ConsoleScreenGameC_PenAt(self, x0, y0);
            x0 += sx;
            err -= dy;
            if (err < 0) {
                y0 += sy;
                err += dx;
            }
        }
    } else {
        int i;
        err = dy >> 1;
        for (i = 0; i < dy; i++) {
            ConsoleScreenGameC_PenAt(self, x0, y0);
            y0 += sy;
            err -= dx;
            if (err < 0) {
                x0 += sx;
                err += dy;
            }
        }
    }
}

// 0x020959d4
void ConsoleScreenGameC_UpdateScore(ConsoleScreenGameC *self) {
    if (self->penCount >= self->nextHits) {
        self->nextHits += 100;
        self->score += 500;
        self->level = self->score / 500;
        if (self->level > 31) {
            self->level = 31;
        }
        self->spr88.unk14[0x11] = self->level;
        if (!self->spr30.unk14[0x13] && self->unk28CE == 0) {
            SpriteAnim_Play(&self->spr30.unk10, 1, 0);
            self->unk28CE = 1;
        }
    }
    if (self->unk28CE == 1 && !self->spr30.unk14[0x13] && self->unk28CC == 0) {
        self->unk28CC = 1;
    }
    SpriteAnim_TickOnce(&self->spr30.unk10);
    if (self->unk28CC == 1) {
        self->spr5C.unk0E = 1;
        if (!self->spr5C.unk14[0x13]) {
            if (self->score >= 6000) {
                SpriteAnim_Play(&self->spr5C.unk10, 3, 0);
            } else {
                SpriteAnim_Play(&self->spr5C.unk10, 2, 0);
            }
            self->unk28CC = 0;
            self->unk28CE = 0;
            self->spr5C.unk0E = 0;
            Sound_PlaySeq(0x9d, 2);
        }
        SpriteAnim_TickOnce(&self->spr5C.unk10);
    }
    if (self->score >= 12000) {
        self->objB4.unk12 = 0xf8;
        self->objB4.unk14 = 0x41f8;
        self->objB4.unk16 = 0xa344;
    } else if (self->score >= 7000) {
        self->objB4.unk12 = 0xf8;
        self->objB4.unk14 = 0x41f8;
        self->objB4.unk16 = 0xa342;
    } else if (self->score >= 4000) {
        self->objB4.unk12 = 0xf8;
        self->objB4.unk14 = 0x41f8;
        self->objB4.unk16 = 0xa340;
    }
}

// 0x02095bac
ConsoleScreenGameD *ConsoleScreenGameD_Construct(ConsoleScreenGameD *self) {
    self->vtable = vtbl_ConsoleScreenGameD;
    CSG_INIT_OBJ(&self->obj04);
    CSG_INIT_OBJ(&self->obj1C);
    CSG_INIT_SPRITE(&self->spr34);
    CSG_INIT_OBJ(&self->obj60);
    ConsoleObj *p = self->objs78;
    do {
        CSG_INIT_OBJ(p);
        p++;
    } while (p < self->objs78 + 3);
    return self;
}

// 0x02095c38
ConsoleScreenGameD *ConsoleScreenGameD_Dtor(ConsoleScreenGameD *self) {
    self->vtable = vtbl_ConsoleScreenGameD;
    void *c = self->touchFxRising;
    if (c != NULL) {
        TouchFx_RisingDestroy(c);
        _ZdlPv(c);
    }
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->sprites;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
    return self;
}

// 0x02095cb4
ConsoleScreenGameD *ConsoleScreenGameD_DeletingDtor(ConsoleScreenGameD *self) {
    self->vtable = vtbl_ConsoleScreenGameD;
    void *c = self->touchFxRising;
    if (c != NULL) {
        TouchFx_RisingDestroy(c);
        _ZdlPv(c);
    }
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->sprites;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
    _ZdlPv(self);
    return self;
}

// 0x02095d38
/*
 * Start (vtable slot 2): main-screen BGs, graphics from /console/background.bin and the language
 * archive (kind 6 entries), then the game state (as ConsoleGameD_Init).
 */
void ConsoleScreenGameD_Start(ConsoleScreenGameD *self) {
    GX_SetVisiblePlane(0x1d);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    G2_SetBG3ControlText(0, 0, 0xc, 0);
    G2_SetBG3Priority(3);
    G2_SetBG3Offset(0, 0);
    G2_SetBG2ControlText(0, 0, 0xd, 4);
    G2_SetBG2Priority(2);
    G2_SetBG2Offset(0, 0);
    G2_SetBG1Control(0, 0, 0xe, 2, 0);
    G2_SetBG1Priority(1);
    G2_SetBG1Offset(0x2f, -1);
    G2_SetBG0Control(2, 0, 0x1c, 6, 0);
    G2_SetBG0Priority(0);
    G2_SetBG0Offset(0, 0);

    u8 *buf = (u8 *)_Znwm(0x6620);
    const char *path_f1 = "/console/background.bin";
    FileObj f1;
    f1.Open(path_f1);
    FileObj_Seek(&f1, 0x79460, 0);
    f1.Read(0x6620, buf);
    GX_LoadBG3Char(buf + 0x620, 0, 0x6000);
    Console_FillBgScreen(3, 4, 1);
    _ZdlPv(buf);

    buf = (u8 *)_Znam(0x8000);
    PathFile f2(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f2, s_BackgroundState_Construct_1[6 * 2], 0);
    f2.Read(s_BackgroundState_Construct_1[6 * 2 + 1], buf);
    DC_FlushRange(buf, 0x8000);
    GX_LoadBG2Char(buf, 0, 0x8000);
    Console_FillBgScreen(2, 5, 1);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x8000);
    const char *path_f3 = s_TouchAnimalPathByLang[g_FileLanguage];
    FileObj f3;
    f3.Open(path_f3);
    FileObj_Seek(&f3, s_ConsoleScreenGameA_Start_1[g_GameData->language * 2 - 2], 0);
    f3.Read(s_ConsoleScreenGameA_Start_1[g_GameData->language * 2 - 1], buf);
    DC_FlushRange(buf, 0x6000);
    GX_LoadBG0Char(buf, 0, 0x6000);
    _ZdaPv(buf);

    GX_SetOBJVRamModeChar(0);
    buf = (u8 *)_Znam(0x8000);
    PathFile f4(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f4, 0x30000, 0);
    f4.Read(0x8000, buf);
    DC_FlushRange(buf, 0x8000);
    GX_LoadOBJ(buf, 0, 0x8000);
    _ZdaPv(buf);

    buf = (u8 *)_Znam(0x800);
    PathFile f5(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f5, s_BackgroundState_Construct_0[6 * 2], 0);
    f5.Read(s_BackgroundState_Construct_0[6 * 2 + 1], buf);
    Pal_LoadBg(buf, 0, 0x200, 1);
    Pal_LoadObj(buf, 0, 0x200, 1);
    _ZdaPv(buf);

    ConsBg_Load(0x12, G2_GetBG1CharPtr(), 0, 0, 1);
    SpriteMgr_SetMargins(g_SpriteMgr, 8, 8, 8, 8);
    self->obj04.x = 0xf000;
    self->obj04.y = 0xaf00;
    self->obj04.unk12 = 0xf8;
    self->obj04.unk14 = 0x41f8;
    self->obj04.unk16 = 0x7240;
    self->obj04.unk0E = 1;
    self->obj04.unk0C = 0;
    self->obj1C.x = -0x2000;
    self->obj1C.y = 0;
    self->obj1C.unk12 = 0x40f8;
    self->obj1C.unk14 = 0x81f8;
    self->obj1C.unk16 = 0x909c;
    self->obj1C.unk0E = 1;
    self->obj1C.unk0C = 0;
    self->obj60.unk12 = 0xf8;
    self->obj60.unk14 = 0x41f8;
    self->obj60.unk16 = 0xb258;
    self->obj60.x = s_ConsoleGameD_Init_0[6 * 2] << 8;
    self->obj60.y = s_ConsoleGameD_Init_0[6 * 2 + 1] << 8;
    self->obj60.unk0C = 1;
    self->obj60.unk0E = 0;

    PathFile f6(s_TouchAnimalPathByLang[g_FileLanguage]);
    FileObj_Seek(&f6, 0x18b650, 0);
    f6.Read(0x58, self->anim0C0);
    SpriteAnim_Init(&self->spr34.unk10, self->anim0C0);
    self->spr34.unk14[9] = 0;
    SpriteAnim_Play(&self->spr34.unk10, 0, 0);
    self->spr34.unk14[8] = 0;
    self->spr34.x = 0x1a00;
    self->spr34.y = 0x7900;
    self->spr34.unk0C = 0;
    self->spr34.unk0E = 0;
    self->spr34.unk0F = 0xc0;
    ConsoleIcon_Show(&self->objs78[0], 0xc800, 0xb21e);
    ConsoleIcon_Show(&self->objs78[1], 0xb800, 0xb21e);
    ConsoleIcon_Show(&self->objs78[2], 0xa800, 0x725a);
    self->timer = 600;
    self->timerSecs = 0;
    self->timerRem = 0;
    self->introTimer = 0;
    self->introDone = 0;
    self->unk04D0 = 0;
    self->unk04D2 = 0;
    self->unk04D4 = 0xf0;
    self->unk04D6 = 0xaf;
    self->lineX = 0xf0;
    self->lineY = 0xaf;
    self->unk04DC = 0;
    self->penX = 0xf0;
    self->penY = 0xaf;
    self->penCount = 0;
    self->unk04E4[0] = 0;
    self->unk04E4[1] = 0;
    *(int *)&self->unk04E4[4] = 0xb4;
    self->unk719C[0] = 0;
    self->unk7104[1] = 0;
    self->lifeIcons = 3;
    self->obj60HideTimer = 0;
    self->unk7198 = 0;
    self->unk719A = 0;
    ((int *)self->unk7118)[0] = 2;
    ((int *)self->unk7118)[2] = 2;
    ((int *)self->unk7118)[4] = 2;
    ((int *)self->unk7118)[6] = 2;
    ((int *)self->unk7118)[8] = 2;
    ((int *)self->unk7118)[10] = 2;
    ((int *)self->unk7118)[12] = 2;
    ((int *)self->unk7118)[14] = 2;
    ((int *)self->unk7118)[16] = 2;
    ((int *)self->unk7118)[18] = 2;
    ((int *)self->unk7118)[20] = 2;
    ((int *)self->unk7118)[22] = 2;
    self->spr34Anim = 0;
    self->nextJingleScore = 0x40;
    self->unk7104[0] = 0;
    ConsoleScreenGameD_UpdateLifeIcons(self);
    MIi_CpuClear16(0x801f, self->screen4F4, 0x600);
    Console_PutTiles(self->screen4F4, 0x261, 0x16, 4, 2, 8);
    Console_PutTiles(self->screen4F4, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen4F4, 0x3b, 0x12, 4, 2, 8);
    Console_PutTiles(self->screen4F4, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen4F4, 0x266, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_0, 10);
    Console_PrintDigits(self->screen4F4, 0x269, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_1, 0);
    Console_PrintDigits(self->screen4F4, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, 0);
    Console_DrawFrame(self->screen4F4, 0x1a1, 6, 6, 7);
    Console_FillScreenBuf(self->screenAF4, 5);
    MIi_CpuCopy32(G2_GetBG2CharPtr(), self->chr10F4, 0x6000);
    self->exitStep = 0;
    self->done = 0;
    self->waypoint = 0;
    ConsoleSprites *p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = ConsoleSprites_Construct(p);
    }
    self->sprites = p;
    p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = TouchFx_SpritesInit(p);
    }
    self->touchFxSprites = p;
    TouchFx_SpritesReset(self->touchFxSprites);
    void *q = _Znwm(0x13e0);
    if (q != NULL) {
        q = TouchFx_RisingInit(q);
    }
    self->touchFxRising = q;
    TouchFx_RisingClear(self->touchFxRising);
}

// 0x02096644
int ConsoleScreenGameD_Update(ConsoleScreenGameD *self) {
    return self->done;
}

// 0x02096650
void ConsoleScreenGameD_Draw(ConsoleScreenGameD *self) {
    if (Fade_IsActive(1)) {
        return;
    }
    SpriteMgr_Begin(g_SpriteMgr, g_MainOamBuffer, 0x80, 1);
    SpriteMgr_SetScroll(g_SpriteMgr, 0, 0);
    if (self->done == 0) {
        SpriteAnim_TickOnce(&self->spr34.unk10);
        if (!self->spr34.unk14[0x13] && self->exitStep >= 3) {
            SpriteAnim_Play(&self->spr34.unk10, 0, 0);
            self->spr34Anim = 1;
        }
        MtxFx22 m;
        fx32 sy = FxSM_Make32(0, 0x800);
        fx32 sx = FxSM_Make32(0, 0x800);
        MTX_Scale22_(&m, sx, sy);
        SetObjAffine((OamAttr *)g_MainOamBuffer, &m);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj04, 1);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj1C, 1);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj60, 1);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr34, 0);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[0], 1);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[1], 1);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[2], 1);
        TouchFx_RisingUpdate(self->touchFxRising);
        SpriteMgr_Flush(g_SpriteMgr);
        return;
    }
    ConsoleScreenGameD_Intro(self);
    if (self->introDone == 0) {
        SpriteMgr_Flush(g_SpriteMgr);
        return;
    }
    s16 dirX = 0;
    s16 dirY = 0;
    u16 px = self->obj04.x >> 8;
    u16 py = self->obj04.y >> 8;
    if (self->exitStep == 3) {
        Console_GetDirection(s_ConsoleScreenGameD_Draw_0[self->waypoint], s_ConsoleScreenGameD_Draw_0[self->waypoint + 1], px, py, &dirX, &dirY);
        int dist = FxSM_ToInt(Fx_Distance(s_ConsoleScreenGameD_Draw_0[self->waypoint], s_ConsoleScreenGameD_Draw_0[self->waypoint + 1], px, py));
        if (dist > 2) {
            dist = 2;
        }
        Console_MoveByDirection(dirX, dirY, &px, &py, &g_ConsoleScreenGameD_Draw_1, &g_ConsoleScreenGameD_Draw_2, dist);
        ConsoleScreenGameD_PenLine(self, self->lineX, self->lineY, px, py);
        self->obj04.x = px << 8;
        self->obj04.y = py << 8;
        self->lineX = px;
        self->lineY = py;
        if (FxSM_ToInt(Fx_Distance(s_ConsoleScreenGameD_Draw_0[self->waypoint], s_ConsoleScreenGameD_Draw_0[self->waypoint + 1], px, py)) <= 2) {
            if (self->waypoint == 4) {
                self->done = 0;
                self->spr34.unk0E = 1;
            } else {
                self->waypoint += 2;
            }
        }
    } else if (self->exitStep == 4 && self->unk719A == 0) {
        Console_GetDirection(0x8c, 0x60, px, py, &dirX, &dirY);
        int dist = FxSM_ToInt(Fx_Distance(0x8c, 0x60, px, py));
        if (dist > 2) {
            dist = 2;
        }
        Console_MoveByDirection(dirX, dirY, &px, &py, &g_ConsoleScreenGameD_Draw_1, &g_ConsoleScreenGameD_Draw_2, dist);
        ConsoleScreenGameD_PenLine(self, self->lineX, self->lineY, px, py);
        self->obj04.x = px << 8;
        self->obj04.y = py << 8;
        self->lineX = px;
        self->lineY = py;
        if (FxSM_ToInt(Fx_Distance(0x8c, 0x60, px, py)) <= 2) {
            TouchFx_RisingSpawn(self->touchFxRising, 0x8c00, 0x6000, 1);
            self->lifeIcons++;
            self->penCount += 500;
            self->unk7198 += 500;
            self->unk719A = 0x78;
            Console_PutTiles(self->screenAF4, s_BackgroundState_Draw_0[6], 0x308, 8, 8, 5);
            self->obj60HideTimer = 0x78;
            Console_PlayKindJingle(6);
            self->obj60.unk0E = 0;
        }
    } else if (self->exitStep == 5 && self->obj60HideTimer == 0) {
        Console_GetDirection(0x3a, 0x44, px, py, &dirX, &dirY);
        int dist = FxSM_ToInt(Fx_Distance(0x3a, 0x44, px, py));
        if (dist > 2) {
            dist = 2;
        }
        Console_MoveByDirection(dirX, dirY, &px, &py, &g_ConsoleScreenGameD_Draw_1, &g_ConsoleScreenGameD_Draw_2, dist);
        ConsoleScreenGameD_PenLine(self, self->lineX, self->lineY, px, py);
        self->obj04.x = px << 8;
        self->obj04.y = py << 8;
        self->lineX = px;
        self->lineY = py;
        if (FxSM_ToInt(Fx_Distance(0x3a, 0x44, px, py)) <= 2) {
            self->spr34.unk0E = 0;
            TouchFx_RisingSpawn(self->touchFxRising, 0x3a00, 0x4400, 0);
            self->lifeIcons--;
            self->unk7198 -= 300;
            if (self->unk7198 < 0) {
                self->unk7198 = 0;
                self->unk719A = 0;
            }
            Console_PrintDigits(self->screen4F4, 0x2ac, 1, 8, s_Txt_ConsoleScreenGameD_Draw_0);
            Console_PrintDigits(self->screen4F4, 0x2ad, 5, 8, s_Txt_ConsoleScreenGameD_Draw_1);
            self->penCount -= 300;
            if (self->penCount < 0) {
                self->penCount = 0;
            }
            if (self->obj60HideTimer == 0) {
                self->obj60.unk0E = 1;
                Console_PutTiles(self->screenAF4, s_BackgroundState_Draw_0[6], 0x300, 8, 8, 5);
                self->obj60HideTimer = 0x78;
                Sound_PlaySeq(0xad, 2);
            }
        }
    } else if (self->exitStep == 6) {
        *(vu32 *)0x4000000 = (*(vu32 *)0x4000000 & ~0x1f00) | 0x1f00;
        ConsBg_Load(0x13, 0, G2_GetBG1ScrPtr(), 0, 0);
        self->done = 0;
    }
    SpriteAnim_TickOnce(&self->spr34.unk10);
    if (!self->spr34.unk14[0x13] && self->exitStep >= 3) {
        SpriteAnim_Play(&self->spr34.unk10, 0, 0);
        self->spr34Anim = 1;
    }
    if (self->penCount > self->nextJingleScore) {
        Sound_PlaySeq(0xbe, 2);
        self->nextJingleScore += 0x40;
    }
    ConsoleScreenGameD_UpdateLifeIcons(self);
    if (self->timer != 0) {
        self->timer--;
    }
    self->timerSecs = (u32)self->timer / 60;
    self->timerRem = (u32)self->timer % 60;
    Console_PutTiles(self->screen4F4, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen4F4, 0x266, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_0, self->timerSecs);
    Console_PrintDigits(self->screen4F4, 0x269, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_1, self->timerRem);
    Console_PrintDigits(self->screen4F4, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, self->penCount);
    if (self->unk719A != 0) {
        self->unk719A--;
        Console_PutTiles(self->screen4F4, 0x2ac, 0xb, 1, 2, 9);
        Console_PrintDigits(self->screen4F4, 0x2ad, 5, 8, s_Fmt_ConsoleScreenGameB_Draw_0, self->unk7198);
        if (self->unk719A == 0) {
            self->done = 0;
        }
    } else {
        self->unk7198 = 0;
        Console_PrintDigits(self->screen4F4, 0x2ac, 1, 8, s_Txt_ConsoleScreenGameD_Draw_0);
        Console_PrintDigits(self->screen4F4, 0x2ad, 5, 8, s_Txt_ConsoleScreenGameD_Draw_1);
    }
    if (self->obj60HideTimer != 0) {
        self->obj60HideTimer--;
        if (self->obj60HideTimer == 0) {
            Console_PutTiles(self->screenAF4, s_BackgroundState_Draw_0[6], s_BackgroundState_Draw_0[6], 8, 8, 5);
            self->obj60.unk0E = 0;
            self->done = 0;
        }
    }
    MtxFx22 m;
    fx32 sy = FxSM_Make32(0, 0x800);
    fx32 sx = FxSM_Make32(0, 0x800);
    MTX_Scale22_(&m, sx, sy);
    SetObjAffine((OamAttr *)g_MainOamBuffer, &m);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj04, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj1C, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj60, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr34, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[0], 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[1], 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[2], 1);
    TouchFx_RisingUpdate(self->touchFxRising);
    SpriteMgr_Flush(g_SpriteMgr);
}

// 0x02097184
void ConsoleScreenGameD_VBlank(ConsoleScreenGameD *self) {
    DC_FlushRange(g_MainOamBuffer, 0x400);
    GX_LoadOAM(g_MainOamBuffer, 0, 0x400);
    DC_FlushRange(g_SubOamBuffer, 0x400);
    GXS_LoadOAM(g_SubOamBuffer, 0, 0x400);
    DC_FlushRange(self->screen4F4, 0x600);
    GX_LoadBG0Scr(self->screen4F4, 0, 0x600);
    DC_FlushRange(self->screenAF4, 0x600);
    GX_LoadBG2Scr(self->screenAF4, 0, 0x600);
}

// 0x02097218
BOOL ConsoleScreenGameD_IsBusy(ConsoleScreenGameD *self) {
    self->exitStep++;
    switch (self->exitStep) {
    case 1:
        self->done = 1;
        break;
    case 2:
        self->done = 1;
        break;
    case 3:
        self->done = 1;
        break;
    case 4:
        self->done = 1;
        break;
    case 5:
        self->done = 1;
        break;
    case 6:
        self->done = 1;
        break;
    case 7:
        return FALSE;
    }
    return TRUE;
}

// 0x020972c8
void ConsoleScreenGameD_Intro(ConsoleScreenGameD *self) {
    if (self->introDone == 1) {
        return;
    }
    DC_FlushRange(self->screen4F4, 0x600);
    MIi_CpuClear16(0x801f, self->screen4F4, 0x600);
    Console_PutTiles(self->screen4F4, 0x261, 0x16, 4, 2, 8);
    Console_PutTiles(self->screen4F4, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen4F4, 0x3b, 0x12, 4, 2, 8);
    Console_PutTiles(self->screen4F4, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen4F4, 0x266, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_0, 10);
    Console_PrintDigits(self->screen4F4, 0x269, 2, 8, s_Fmt_ConsoleScreenGameA_Draw_1, 0);
    Console_PrintDigits(self->screen4F4, 0x2a6, 5, 8, s_Fmt_ConsoleScreenGameA_Start_0, 0);
    Console_DrawFrame(self->screen4F4, 0x1a1, 6, 6, 7);
    self->introTimer++;
    if (self->introTimer >= 0x5a) {
        self->introDone = 1;
    } else if (self->introTimer >= 0x3c) {
        Console_PutTiles(self->screen4F4, 0x107, 0x40, 0x11, 5, 8);
        Sound_PlaySeq(0xd4, 2);
    } else if (self->introTimer >= 0x28) {
        Console_PutTiles(self->screen4F4, 0x10d, 0xe0, 4, 6, 8);
    } else if (self->introTimer >= 0x14) {
        Console_PutTiles(self->screen4F4, 0x10d, 0xe4, 4, 6, 8);
    } else {
        Console_PutTiles(self->screen4F4, 0x10d, 0xe8, 4, 6, 8);
    }
    if (self->introTimer == 0x28) {
        self->done = 0;
    }
    if (self->introTimer == 0x5a) {
        self->done = 0;
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj04, 1);
}

// 0x02097598
void ConsoleScreenGameD_PenAt(ConsoleScreenGameD *self, int x, int y) {
    if (self->penX - 2 < x && self->penX + 2 > x && self->penY - 2 < y && self->penY + 2 > y) {
        return;
    }
    /* The nibble shift is computed first, in a reassigned s16 local (`bit = bit << 2`, not `<<=`), and
       the three index terms are s16 locals (scheduling.md / regalloc.md [EX]). */
    s16 bit = x - (x & ~7);
    bit = bit << 2;
    s16 row = (y >> 3) << 8;
    s16 col = x & ~7;
    s16 line = y - (y & ~7);
    if ((self->chr10F4[col + row + line] >> bit) & 0xf) {
        self->penCount++;
        self->penX = x;
        self->penY = y;
    }
}

// 0x02097648
void ConsoleScreenGameD_PenLine(ConsoleScreenGameD *self, u16 x0, u16 y0, u16 x1, u16 y1) {
    int err;
    int dx;
    int dy;
    int sx;
    int sy;
    sx = 1;
    sy = 1;
    dx = x1 - x0;
    dy = y1 - y0;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    }
    if (dx > dy) {
        int i;
        err = dx >> 1;
        for (i = 0; i < dx; i++) {
            ConsoleScreenGameD_PenAt(self, x0, y0);
            x0 += sx;
            err -= dy;
            if (err < 0) {
                y0 += sy;
                err += dx;
            }
        }
    } else {
        int i;
        err = dy >> 1;
        for (i = 0; i < dy; i++) {
            ConsoleScreenGameD_PenAt(self, x0, y0);
            y0 += sy;
            err -= dx;
            if (err < 0) {
                x0 += sx;
                err += dy;
            }
        }
    }
}

// 0x02097758
void ConsoleScreenGameD_UpdateLifeIcons(ConsoleScreenGameD *self) {
    switch (self->lifeIcons) {
    case 0:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0x725a);
        ConsoleIcon_Show(&self->objs78[1], 0xb800, 0x725a);
        ConsoleIcon_Show(&self->objs78[2], 0xa800, 0x725a);
        break;
    case 1:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0x725a);
        ConsoleIcon_Show(&self->objs78[1], 0xb800, 0x725a);
        self->objs78[2].unk0E = 0;
        break;
    case 2:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0x725a);
        self->objs78[1].unk0E = 0;
        self->objs78[2].unk0E = 0;
        break;
    case 3:
        self->objs78[0].unk0E = 0;
        self->objs78[1].unk0E = 0;
        self->objs78[2].unk0E = 0;
        break;
    case 4:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0xb21e);
        self->objs78[1].unk0E = 0;
        self->objs78[2].unk0E = 0;
        break;
    case 5:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0xb21e);
        ConsoleIcon_Show(&self->objs78[1], 0xb800, 0xb21e);
        self->objs78[2].unk0E = 0;
        break;
    case 6:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0xb21e);
        ConsoleIcon_Show(&self->objs78[1], 0xb800, 0xb21e);
        ConsoleIcon_Show(&self->objs78[2], 0xa800, 0xb21e);
        break;
    }
}

// 0x020979e0
void *Vt02188a48_Dtor(void *self) {
    return self;
}

// 0x020979e4
void Console_FillBgScreen(int bg, int palette, BOOL mainScreen) {
    u16 *scr;
    if (mainScreen) {
        if (bg == 3) {
            scr = (u16 *)G2_GetBG3ScrPtr();
        } else if (bg == 2) {
            scr = (u16 *)G2_GetBG2ScrPtr();
        } else if (bg == 1) {
            scr = (u16 *)G2_GetBG1ScrPtr();
        } else if (bg == 0) {
            scr = (u16 *)G2_GetBG0ScrPtr();
        }
    } else {
        if (bg == 3) {
            scr = (u16 *)G2S_GetBG3ScrPtr();
        } else if (bg == 2) {
            scr = (u16 *)G2S_GetBG2ScrPtr();
        } else if (bg == 1) {
            scr = (u16 *)G2S_GetBG1ScrPtr();
        } else if (bg == 0) {
            scr = (u16 *)G2S_GetBG0ScrPtr();
        }
    }
    DC_FlushRange(scr, 0x300);
    u16 palbits = palette << 12;
    u16 i;
    for (i = 0; i < 0x300; i++) {
        *scr++ = i + palbits;
    }
}

// 0x02097ac4
void Console_FillScreenBuf(u16 *screen, int palette) {
    u16 palbits = palette << 12;
    u16 i;
    for (i = 0; i < 0x300; i++) {
        *screen++ = i + palbits;
    }
}

// 0x02097aec
void Console_PrintDigits(u16 *screen, u16 pos, u8 len, u8 pal, const char *fmt, ...) {
    char buf[10];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, 10, fmt, args);
    u16 palbits = pal << 12;
    char *p = buf;
    for (; len != 0; len--) {
        if (*p >= '0' && *p <= '9') {
            screen[pos] = *p - '0' + palbits;
            screen[pos + 0x20] = *p - 0x10 + palbits;
        } else {
            if (*p == 0) {
                return;
            }
            screen[pos] = palbits + 0x1a0;
            screen[pos + 0x20] = palbits + 0x1a0;
        }
        pos++;
        p++;
    }
}

// 0x02097bdc
void Console_DrawFrame(u16 *screen, u16 pos, u8 w, u8 h, u8 pal) {
    u16 stride = 0x20 - w;
    u16 palbits = pal << 12;
    int tile;
    u8 y;
    u8 x;
    for (y = h; y != 0; y--) {
        for (x = w; x != 0; x--) {
            if (h == y) {
                if (x == w) {
                    tile = 0x14d;
                } else if (x == 1) {
                    tile = 0x14f;
                } else {
                    tile = 0x14e;
                }
            } else if (y == 1) {
                if (x == w) {
                    tile = 0x151;
                } else if (x == 1) {
                    tile = 0x153;
                } else {
                    tile = 0x152;
                }
            } else {
                if (x == w) {
                    tile = 0x150;
                } else if (x == 1) {
                    tile = 0x154;
                } else {
                    tile = 0x14c;
                }
            }
            screen[pos] = tile + palbits;
            pos++;
        }
        tile += stride;
        pos += stride;
    }
}

// 0x02097cdc
void Console_PutTiles(u16 *screen, u16 pos, u16 tile, u8 w, u8 h, u8 pal) {
    u16 palbits = pal << 12;
    u16 stride = 0x20 - w;
    u8 y;
    u8 x;
    for (y = h; y != 0; y--) {
        for (x = w; x != 0; x--) {
            screen[pos] = tile + palbits;
            tile++;
            pos++;
        }
        tile += stride;
        pos += stride;
    }
}

// 0x02097d60
void Console_PlayKindJingle(int kind) {
    switch (kind) {
    case 0:
        Sound_PlaySeq(0xb0, 2);
        break;
    case 1:
        Sound_PlaySeq(0xb1, 2);
        break;
    case 2:
        Sound_PlaySeq(0xb0, 2);
        break;
    case 3:
        Sound_PlaySeq(0xb3, 2);
        break;
    case 19:
        Sound_PlaySeq(0xb7, 2);
        break;
    case 20:
        Sound_PlaySeq(0xb9, 2);
        break;
    case 21:
        Sound_PlaySeq(0xb5, 2);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        Sound_PlaySeq(0xac, 2);
        break;
    case 16:
    case 17:
    case 18:
        Sound_PlaySeq(0xae, 2);
        break;
    }
}

// 0x02097e58
void Console_ApplyColourMask(int kind, u32 *dst) {
    u32 *mask = (u32 *)_Znam(0x8000);
    const char *path = s_TouchAnimalPathByLang[g_FileLanguage];
    FileObj file;
    file.Open(path);
    FileObj_Seek(&file, 0x40000, 0);
    file.Read(0x6000, mask);
    int c1 = (kind & 1) ? 1 : 0;
    int c2 = (kind & 2) ? 2 : 0;
    int c3 = (kind & 4) ? 3 : 0;
    int c4 = (kind & 8) ? 4 : 0;
    int c5 = (kind & 0x10) ? 5 : 0;
    int c6 = (kind & 0x20) ? 6 : 0;
    int c7 = ((kind & 1) && (kind & 8)) ? 7 : 0;
    int c8 = ((kind & 1) && (kind & 2)) ? 8 : 0;
    int c9 = ((kind & 8) && (kind & 0x10)) ? 9 : 0;
    int c10 = ((kind & 2) && (kind & 0x10)) ? 10 : 0;
    int c11 = ((kind & 2) && (kind & 4)) ? 11 : 0;
    int c12 = ((kind & 0x10) && (kind & 0x20)) ? 12 : 0;
    int c13 = ((kind & 4) && (kind & 0x20)) ? 13 : 0;
    int c14 = ((kind & 1) && (kind & 2) && (kind & 8) && (kind & 0x10)) ? 14 : 0;
    int c15 = ((kind & 2) && (kind & 4) && (kind & 0x10) && (kind & 0x20)) ? 15 : 0;
    s16 t;
    s16 px;
    s16 row;
    for (t = 0; t < 0x300; t++) {
        for (row = 0; row < 8; row++) {
            for (px = 0; px < 8; px++) {
                u32 v = (mask[t * 8 + row] >> (px * 4)) & 0xf;
                if (v == c1) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c2) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c3) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c4) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c5) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c6) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c7) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c8) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c9) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c10) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c11) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c12) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c13) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c14) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                } else if (v == c15) {
                    dst[t * 8 + row] -= ((dst[t * 8 + row] >> (px * 4)) & 0xf) << (px * 4);
                }
            }
        }
    }
    _ZdaPv(mask);
}

// 0x020982e8
void Console_MergeBg1Chars(u32 *dst) {
    u32 *src = (u32 *)G2S_GetBG1CharPtr();
    int i;
    for (i = 0; i < 0x1800; i++) {
        *dst = *dst | *src++;
        dst++;
    }
}

// 0x02098318
ConsoleSprites *ConsoleSprites_Construct(ConsoleSprites *self) {
    ConsoleSprite *p = self->sprites;
    do {
        CSG_INIT_SPRITE(p);
        p++;
    } while (p < self->sprites + 127);
    const char *path = s_TouchAnimalPathByLang[g_FileLanguage];
    FileObj file;
    file.Open(path);
    FileObj_Seek(&file, 0x18b6a8, 0);
    file.Read(0xbe, self->data);
    return self;
}

// 0x020983d8
ConsoleSprites *ConsoleSprites_Dtor(ConsoleSprites *self) {
    return self;
}

// 0x020983dc
void ConsoleSprites_Start(ConsoleSprites *self, const ConsoleSpriteDef *defs, s16 count) {
    self->count = count;
    self->defs = defs;
    if (self->count == 0) {
        return;
    }
    s16 i;
    for (i = 0; i < count; i++) {
        ConsoleSprite *spr = &self->sprites[i];
        SpriteAnim_Init(&spr->unk10, self->data);
        spr->unk14[9] = 0;
        SpriteAnim_Play(&spr->unk10, defs->anim, 0);
        spr->unk14[8] = 0;
        spr->x = defs->x << 8;
        spr->y = defs->y << 8;
        spr->unk0C = 1;
        self->timers[i] = Rand_UpTo(0x3c);
        defs++;
    }
}

// 0x0209849c
void ConsoleSprites_Update(ConsoleSprites *self) {
    s16 i;
    ConsoleSprite *spr;
    const ConsoleSpriteDef *def;
    s16 *timer;
    if (self->count == 0) {
        return;
    }
    def = self->defs;
    timer = self->timers;
    spr = self->sprites;
    for (i = 0; i < self->count; i++) {
        if (*timer == 0) {
            SpriteAnim_TickOnce(&spr->unk10);
            if (spr->unk14[0x13] == 0) {
                SpriteAnim_Play(&spr->unk10, def->anim, 0);
                *timer = Rand_UpTo(0x3c);
            }
        } else {
            (*timer)--;
        }
        spr++;
        def++;
        timer++;
    }
    ConsoleSprite *p = self->sprites;
    s16 n;
    for (n = self->count; n != 0; n--) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0, p, 0);
        p++;
    }
}

// 0x02098588
ConsoleSprites *TouchFx_SpritesInit(ConsoleSprites *self) {
    ConsoleSprite *p = self->sprites;
    do {
        CSG_INIT_SPRITE(p);
        p++;
    } while (p < self->sprites + 127);
    const char *path = s_TouchAnimalPathByLang[g_FileLanguage];
    FileObj file;
    file.Open(path);
    FileObj_Seek(&file, 0x18b6a8, 0);
    file.Read(0xbe, self->pad15D4);
    return self;
}

// 0x02098648
ConsoleSprites *HighScoreFx_Dtor(ConsoleSprites *self) {
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void ConsoleScreenGameD_Dtor(void);
void ConsoleScreenGameD_DeletingDtor(void);
void ConsoleScreenGameD_Start(void);
void ConsoleScreenGameD_Update(void);
void ConsoleScreenGameD_Draw(void);
void ConsoleScreenGameD_VBlank(void);
void ConsoleScreenGameD_IsBusy(void);
void ConsoleScreenGameC_Dtor(void);
void ConsoleScreenGameC_DeletingDtor(void);
void ConsoleScreenGameC_Start(void);
void ConsoleScreenGameC_Update(void);
void ConsoleScreenGameC_Draw(void);
void ConsoleScreenGameC_VBlank(void);
void ConsoleScreenGameC_IsBusy(void);
void ConsoleScreenGameB_Dtor(void);
void ConsoleScreenGameB_DeletingDtor(void);
void ConsoleScreenGameB_Start(void);
void ConsoleScreenGameB_Update(void);
void ConsoleScreenGameB_Draw(void);
void ConsoleScreenGameB_VBlank(void);
void ConsoleScreenGameB_IsBusy(void);
void ConsoleScreenGameA_Dtor(void);
void ConsoleScreenGameA_DeletingDtor(void);
void ConsoleScreenGameA_Start(void);
void ConsoleScreenGameA_Update(void);
void ConsoleScreenGameA_Draw(void);
void ConsoleScreenGameA_VBlank(void);
void ConsoleScreenGameA_IsBusy(void);
void Vt02188a48_Dtor(void);
void Vt02188a48_DeletingDtor(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
#pragma explicit_zero_data on
/* .data after ConsoleScreenGameA_PenAt's static (+0x14): the {0, 0} header of the D vtable, then the
   vtables in address order [EX]. */
static u32 s_vtHeadD[2] = {0, 0};
void *vtbl_ConsoleScreenGameD[] = {
    (void *)ConsoleScreenGameD_Dtor, (void *)ConsoleScreenGameD_DeletingDtor, (void *)ConsoleScreenGameD_Start,
    (void *)ConsoleScreenGameD_Update, (void *)ConsoleScreenGameD_Draw, (void *)ConsoleScreenGameD_VBlank,
    (void *)ConsoleScreenGameD_IsBusy, NULL, NULL,
};
void *vtbl_ConsoleScreenGameC[] = {
    (void *)ConsoleScreenGameC_Dtor, (void *)ConsoleScreenGameC_DeletingDtor, (void *)ConsoleScreenGameC_Start,
    (void *)ConsoleScreenGameC_Update, (void *)ConsoleScreenGameC_Draw, (void *)ConsoleScreenGameC_VBlank,
    (void *)ConsoleScreenGameC_IsBusy, NULL, NULL,
};
void *vtbl_ConsoleScreenGameB[] = {
    (void *)ConsoleScreenGameB_Dtor, (void *)ConsoleScreenGameB_DeletingDtor, (void *)ConsoleScreenGameB_Start,
    (void *)ConsoleScreenGameB_Update, (void *)ConsoleScreenGameB_Draw, (void *)ConsoleScreenGameB_VBlank,
    (void *)ConsoleScreenGameB_IsBusy, NULL, NULL,
};
void *vtbl_ConsoleScreenGameA[] = {
    (void *)ConsoleScreenGameA_Dtor, (void *)ConsoleScreenGameA_DeletingDtor, (void *)ConsoleScreenGameA_Start,
    (void *)ConsoleScreenGameA_Update, (void *)ConsoleScreenGameA_Draw, (void *)ConsoleScreenGameA_VBlank,
    (void *)ConsoleScreenGameA_IsBusy, NULL, NULL,
    (void *)Vt02188a48_Dtor, (void *)Vt02188a48_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)_ZN11ClosingFileD1Ev, (void *)_ZN11ClosingFileD0Ev,
};
extern const u32 s_ConsoleScreenGameB_Start_0[] = {
    0x78102810, 0xaadcaa8c, 0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
extern const u32 s_ConsoleScreenGameA_Start_1[] = {
    0x00008000, 0x00008000, 0x00010000, 0x00008000, 0x00018000, 0x00008000, 0x00020000, 0x00008000,
    0x00028000, 0x00008000,
};
extern const u32 s_ConsoleScreenGameA_Draw_0[] = {
    0x004000a8, 0x00800094, 0x00280080,
};
extern const u32 s_ConsoleScreenGameB_Draw_0[] = {
    0x006c006c, 0x004000d0, 0x00200078,
};
extern const u32 s_ConsoleScreenGameC_Draw_0[] = {
    0x006c0080, 0x007800c4, 0x00940080, 0x007800c4, 0x006c0080,
};
extern const u32 s_ConsoleScreenGameD_Draw_0[] = {
    0x0080006c, 0x005000dc, 0x00280080, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000006, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000005, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
char s_Fmt_ConsoleScreenGameA_Start_0[] = "%5d";
char s_Fmt_ConsoleScreenGameA_Draw_0[] = "%2d";
char s_Fmt_ConsoleScreenGameA_Draw_1[] = "%02d";
char s_Fmt_ConsoleScreenGameB_Draw_0[] = "%d";
char s_Txt_ConsoleScreenGameD_Draw_0[] = " ";
char s_Txt_ConsoleScreenGameD_Draw_1[] = "     ";
u32 g_ConsoleScreenGameA_Draw_1[1];
u32 g_ConsoleScreenGameA_Draw_2[1];
u32 g_ConsoleScreenGameB_Draw_1[1];
u32 g_ConsoleScreenGameB_Draw_2[1];
u32 g_ConsoleScreenGameC_Draw_1[1];
u32 g_ConsoleScreenGameC_Draw_2[1];
u32 g_ConsoleScreenGameD_Draw_1[1];
u32 g_ConsoleScreenGameD_Draw_2[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
