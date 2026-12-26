#include "game/GameData.h"
#include "game/ScriptVM.h"
#include "game/File.h"
#include "game/file_stream.h"
#include "game/ItemMsgArchive.h"
#include "game/VtShadow.h"
#include "game/PlacementNew.h"

/*
 * Title screen scene (constructed by the scene manager, SceneManager_CreateScene id 1): a Scene with a
 * ScriptRunner base at +8 that runs the title scripts. Vtables: _ZTVN2vt10TitleSceneE+0x8 = {D1 _ZN2vt10TitleSceneD1Ev,
 * D0 _ZN2vt10TitleSceneD0Ev, vfunc08 _ZN2vt10TitleScene7vfunc08Ev, vfunc0C _ZN2vt10TitleScene7vfunc0CEv, vfunc10 _ZN2vt5Scene7vfunc10Ev};
 * ScriptRunner part _ZTVN2vt10TitleSceneE+0x24 = {thunks _ZThn8_N2vt10TitleSceneD1Ev / _ZThn8_N2vt10TitleSceneD0Ev (this - 8), Run, natives
 * _ZN12ScriptRunner10CallNativeEi, OnLoad, OnUpdate}. Graphics come from /title/title.bin (s_Path_Title_LoadBgChar_0).
 */

extern "C" char _ZTVN2vt11TitleBufferE[];   /* TitleBuffer vtable */
extern "C" void _ZdaPv(void *p);

/* Heap buffer owned by the title scene (0xC bytes, vtable _ZTVN2vt11TitleBufferE+0x8 = {D1 _ZN2vt11TitleBufferD1Ev, D0 _ZN2vt11TitleBufferD0Ev}). */
struct TitleBuffer {
    void *vtable;  /* 0x0 */
    void *data;    /* 0x4 */
    u16 unk8;      /* 0x8 */
    u16 unkA;      /* 0xA */

    void Destroy() {
        vtable = (_ZTVN2vt11TitleBufferE + 0x8);
        _ZdaPv(data);
        data = NULL;
    }
};

/* Pending event of the title scene (0x14 bytes, three at +0x3424, TitleScene_AddScreenEvent). */
struct TitleEvent {
    s8 isFree;     /* 0x00 */
    s8 state;      /* 0x01: 0..9 (TitleScene_UpdateScreenEvents) */
    s8 counter;    /* 0x02: frames waited in state 5 */
    s8 channel;    /* 0x03 */
    u32 unk4;      /* 0x04: frames to wait in state 5 */
    int unk8;      /* 0x08 */
    int unkC;      /* 0x0C */
    int unk10;     /* 0x10 */
};

/* Sprite object of the title screen (0x2C bytes; constructed inline: flags = 1, unk8/unkC/unk10 = 0). */
struct TitleObj {
    fx32 x;          /* 0x00: 8 fraction bits */
    fx32 y;          /* 0x04 */
    u32 unk8;        /* 0x08 */
    u8 unkC;         /* 0x0C */
    u8 unkD;         /* 0x0D */
    u8 flags;        /* 0x0E: bit 0 = visible */
    u8 unkF;         /* 0x0F */
    u8 anim[0x1C];   /* 0x10: cell animation (SpriteAnim_Init, SpriteAnim_Play) */
};

struct TitleObj34 {
    TitleObj obj;    /* 0x00 */
    int vx;          /* 0x2C: x step per frame */
    int vy;          /* 0x30: y step per frame */
};

/* Pair of sprites (0x5C bytes). */
struct TitleSprite {
    TitleObj obj;    /* 0x00 */
    TitleObj obj2;   /* 0x2C */
    u8 unk58;        /* 0x58 */
    u8 visible;      /* 0x59 */
    s16 unk5A;       /* 0x5A: scroll speed */
};

struct TitleScene {
    void *vtable;                /* 0x0000: _ZTVN2vt10TitleSceneE+0x8 */
    int next;                    /* 0x0004: Scene::next */
    ScriptRunner runner;         /* 0x0008: vtable _ZTVN2vt10TitleSceneE+0x24 */
    TitleBuffer buf38C;          /* 0x038C */
    TitleBuffer buf398;          /* 0x0398 */
    TitleBuffer buf3A4;          /* 0x03A4 */
    TitleObj obj3B0;             /* 0x03B0 */
    int unk3DC;                  /* 0x03DC: obj3B0 y speed */
    int unk3E0;                  /* 0x03E0: obj3B0 y acceleration */
    TitleObj obj3E4;             /* 0x03E4 */
    TitleObj obj410;             /* 0x0410 */
    TitleObj obj43C;             /* 0x043C */
    TitleObj obj468;             /* 0x0468 */
    s16 language;                /* 0x0494: language button touched (-1: none) */
    u8 unk496[2];                /* 0x0496 */
    TitleObj34 objs498[64];      /* 0x0498 */
    TitleSprite sprites1198[32]; /* 0x1198 */
    TitleSprite sprites[64];     /* 0x1D18 */
    u16 unk3418;                 /* 0x3418 */
    u16 unk341A;                 /* 0x341A */
    s8 unk341C;                  /* 0x341C */
    s8 state;                    /* 0x341D */
    s16 timer;                   /* 0x341E */
    s8 unk3420;                  /* 0x3420 */
    s8 state2;                   /* 0x3421 */
    s16 timer2;                  /* 0x3422 */
    TitleEvent events[3];        /* 0x3424 */
    u8 unk3460;                  /* 0x3460: set when the title was skipped (events not run) */
};

/* NITRO-SDK OSOwnerInfo. */
struct OSOwnerInfo {
    u8 language;          /* 0x00 */
    u8 favoriteColor;     /* 0x01 */
    u8 birthMonth;        /* 0x02 */
    u8 birthDay;          /* 0x03 */
    u16 nickName[10];     /* 0x04 */
    u16 nickNameLength;   /* 0x18 */
    u16 comment[26];      /* 0x1A */
    u16 commentLength;    /* 0x4E */
};

/* Touch rectangle (exclusive bounds). */
struct TitleRect {
    u8 x0;  /* 0x0 */
    u8 y0;  /* 0x1 */
    u8 x1;  /* 0x2 */
    u8 y1;  /* 0x3 */
};

#define REG_DISPCNT (*(vu32 *)0x04000000)
#define REG_BG0CNT (*(vu16 *)0x04000008)
#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)
#define REG_BG3CNT (*(vu16 *)0x0400000e)
#define REG_BG0OFS (*(vu32 *)0x04000010)
#define REG_BG1OFS (*(vu32 *)0x04000014)
#define REG_BG2OFS (*(vu32 *)0x04000018)
#define REG_BG3OFS (*(vu32 *)0x0400001c)
#define REG_BLDCNT (*(vu16 *)0x04000050)
#define REG_DB_DISPCNT (*(vu32 *)0x04001000)
#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)
#define REG_DB_BG2CNT (*(vu16 *)0x0400100c)
#define REG_DB_BG3CNT (*(vu16 *)0x0400100e)
#define REG_DB_BG0OFS (*(vu32 *)0x04001010)
#define REG_DB_BG1OFS (*(vu32 *)0x04001014)
#define REG_DB_BG2OFS (*(vu32 *)0x04001018)
#define REG_DB_BG3OFS (*(vu32 *)0x0400101c)
#define REG_DB_BLDCNT (*(vu16 *)0x04001050)
#define REG_POWCNT (*(vu16 *)0x04000304)

/* NitroSDK register inlines (constant arguments folded into one value). */
static inline void GXS_DispOn() {
    REG_DB_DISPCNT |= 0x10000;
}
static inline void GX_SetVisibleWnd(int wnd) {
    REG_DISPCNT = (u32)((REG_DISPCNT & ~0xe000) | (wnd << 13));
}
static inline void GXS_SetVisibleWnd(int wnd) {
    REG_DB_DISPCNT = (u32)((REG_DB_DISPCNT & ~0xe000) | (wnd << 13));
}
static inline void GX_SetVisiblePlane(int plane) {
    REG_DISPCNT = (u32)((REG_DISPCNT & ~0x1f00) | (plane << 8));
}
static inline void GXS_SetVisiblePlane(int plane) {
    REG_DB_DISPCNT = (u32)((REG_DB_DISPCNT & ~0x1f00) | (plane << 8));
}
static inline void GX_SetBGScrOffset(int offset) {
    REG_DISPCNT = (u32)((REG_DISPCNT & ~0x38000000) | (offset << 27));
}
static inline void GX_SetBGCharOffset(int offset) {
    REG_DISPCNT = (u32)((REG_DISPCNT & ~0x07000000) | (offset << 24));
}
static inline void GX_SetOBJVRamModeChar(int mode) {
    REG_DISPCNT = (u32)((REG_DISPCNT & ~0x00300010) | mode);
}
static inline void GXS_SetOBJVRamModeChar(int mode) {
    REG_DB_DISPCNT = (u32)((REG_DB_DISPCNT & ~0x00300010) | mode);
}
static inline void GX_SetOBJVRamModeBmp(int mode) {
    REG_DISPCNT = (u32)((REG_DISPCNT & ~0x00400060) | mode);
}
static inline void GXS_SetOBJVRamModeBmp(int mode) {
    REG_DB_DISPCNT = (u32)((REG_DB_DISPCNT & ~0x00000060) | mode);
}
static inline void GX_SetDispSelect(int sel) {
    REG_POWCNT = (u16)((REG_POWCNT & ~0x8000) | (sel << 15));
}
#define BG_CONTROL(reg, v) ((reg) = (u16)(((reg) & 0x43) | (v)))
#define BG_PRIORITY(reg, p) ((reg) = (u16)(((reg) & ~3) | (p)))
#define BG_OFFSET(reg, x, y) ((reg) = (u32)(((x) & 0x1ff) | (((y) & 0x1ff) << 16)))

/* Inline construction of a title sprite object. */
static inline void TitleObj_Init(TitleObj *o) {
    o->unk8 = 0;
    o->unkC = 0;
    o->unkD = 0;
    o->flags = 1;
    o->unkF = 0;
    *(u32 *)o->anim = 0;
}
extern "C" void MIi_CpuClear16(u16 value, void *dest, u32 size);
/* NitroSDK MI_CpuClear16 (its parameter copies count for the 100-pcode block split, scheduling.md [SH2]). */
static inline void MI_CpuClear16(void *dest, u32 size) {
    MIi_CpuClear16(0, dest, size);
}
static inline void TitleBuffer_Init(TitleBuffer *b) {
    b->vtable = (_ZTVN2vt11TitleBufferE + 0x8);
    b->data = NULL;
    b->unk8 = 0;
    b->unkA = 0;
}
void SetEventFlag(u32 id, bool value);

extern "C" {
void *ItemMsgArchive_Construct(void *self, const char *name);  /* ItemMsgArchive constructor */
void *FontManager_Init(void *self, int arg);           /* FontManager constructor */
}

/* Heap objects created by the title update: FontManager (8 bytes) and the ItemMsgArchive singleton (0x1C bytes). */
struct TitleFontMgr {
    u8 raw[8];
    TitleFontMgr(int lang) { FontManager_Init(this, lang); }
};
struct TitleSingleton {
    u8 raw[0x1C];
    TitleSingleton(const char *name) { ItemMsgArchive_Construct(this, name); }
};

typedef char __check_TitleScene_events[((unsigned long)&((TitleScene *)0)->events == 0x3424) ? 1 : -1];
typedef char __check_TitleScene_sprites[((unsigned long)&((TitleScene *)0)->sprites == 0x1D18) ? 1 : -1];
typedef char __check_TitleScene_obj468[((unsigned long)&((TitleScene *)0)->obj468 == 0x468) ? 1 : -1];

/*
 * Vtable shadows of this file (game/VtShadow.h rules) [TH]: mwcc emits the seven vtables of the
 * TU's .data (reverse definition order: TitleScene + its ScriptRunner part, TitleBuffer,
 * vt::ClosingFileB, vt::HeapArrayU32, ClosingFile, vt::Scene) and the two TitleScene thunks.
 * The code keeps using the TitleScene / TitleBuffer views above.
 */
namespace vt {

class TitleBuffer {
public:
    inline virtual ~TitleBuffer();
    void *data;
    u16 unk8, unkA;
};

class TitleScene : public Scene, public ScriptRunner {
public:
    inline virtual ~TitleScene();
    inline virtual void vfunc08();
    virtual void vfunc0C();  /* key function 0x0212E7D8 */
};

}  // namespace vt

extern "C" {

extern void *s_HeadSignCells[];
extern const TitleRect s_ZN2vt10TitleScene7vfunc08Ev_0[];  /* touch rectangles (TU .rodata) */
extern const TitleRect s_ZN2vt10TitleScene7vfunc08Ev_1[];  /* = s_ZN2vt10TitleScene7vfunc08Ev_0[21]: the five language buttons */
extern char vtbl_Scene[];
extern char vtbl_ClosingFile[];
extern char vtbl_ClosingFileB[];
extern char _ZTVN2vt10TitleSceneE[];        /* TitleScene vtable */
extern char _ZTVN2vt11TitleBufferE[];
extern char s_Path_ZN2vt10TitleScene7vfunc08Ev_0[];
extern char s_Path_ZN2vt10TitleScene7vfunc08Ev_1[];
extern char s_Path_ZN2vt10TitleScene7vfunc08Ev_2[];
extern char s_Path_ZN2vt10TitleScene7vfunc08Ev_3[];
extern char s_Path_ZN2vt10TitleScene7vfunc08Ev_4[];
extern char s_Path_ZN2vt10TitleScene7vfunc08Ev_5[];
extern const char s_Path_Title_LoadBgChar_0[];  /* "/title/title.bin" */
extern char s_Path_TitleScene_UpdateSequence_0[];
extern GameData *g_GameData;
extern ItemMsgArchive *g_ItemMsgArchive;
extern void *g_FontManager;        /* FontManager singleton */
extern u8 g_TouchFlags;           /* touch flags (bit 3: new touch) */
extern u16 g_KeysPressed;          /* keys pressed this frame */
extern u16 g_TouchY;          /* touch y */
extern u16 g_TouchX;          /* touch x */
extern void (*g_SconMap_Init_0)(int);
extern void (*g_SconMap_Init_1)(int);
extern void (*g_SconMap_Init_2)(int);
extern u8 g_MainOamBuffer[0x400];     /* main OAM buffer */
extern u8 g_SubOamBuffer[0x400];     /* sub OAM buffer */
extern char g_SpriteGfxCache[];
extern char g_SpriteMgr[];
extern char g_ObjCharSlotsMain[];
extern char g_ObjCharSlotsSub[];
void Scene_Change(int scene);
void UiPos_SetShown(void *obj, int a1);
void GameData_InitNewGame(GameData *self);
BOOL Save_ReadSlotInfos(void *slots);
BOOL Save_ReadHeader(void);
int Save_ClearStaleSlotFlags(void);
void GameFlag_Set(int flag);
void GameFlag_Clear(int flag);
void Fade_Start(int a0, int a1, int a2);
BOOL Fade_IsActive(int a0);
void _Znwm(void);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
u8 *Pal_GetBg(u8 screen);
u8 *Pal_GetObj(BOOL mainScreen);
u8 *Pal_GetBgExt(BOOL mainScreen);
void Pal_MarkBgDirty(u8 screen);
void Pal_MarkObjDirty(BOOL mainScreen);
void Pal_MarkBgExtDirty(BOOL mainScreen);
u8 *Pal_GetBgBase(u8 screen);
u8 *Pal_GetObjBase(BOOL mainScreen);
u8 *Pal_GetBgExtBase(BOOL mainScreen);
void Pal_SetObjBlend(u8 amount, u16 color, BOOL mainScreen);
void Pal_ApplyObjBlend(BOOL mainScreen);
void Pal_ApplyObjExtBlend(BOOL mainScreen);
int Rand_UpTo(int n);
int Rand_Range(int lo, int hi);
void Sound_LoadGroup(int a);
void Sound_PlaySeq(int a0, int a1);
void Sound_StopAllSeqs(int a0);
void Sound_SaveHeapState(void);
void Sound_LoadHeapState(int a0);
void Sound_SetPlayableSeqCount(int a0, int a1);
void DmaQueue_Flush(void);
void SconMap_Init(void);
void SconMap_Close(void);
BOOL SconMap_IsBusy(int a0);
void SconMap_Stop(void);
void SconMap_LoadStrip(int ch, int a1, int a2, int a3);
void SconMap_WipeIn(int ch, int a1, int a2);
void SconMap_Grow(int ch);
void SconMap_Slide(int ch, int a1, int a2);
void SconMap_Shrink(int ch);
void SconMap_WipeOut(int ch);
int Map_ReadLZFlush(FileObj *file, u32 offset, u32 size, void *dst);
BOOL Map_ReadAt(FileObj *file, u32 offset, u32 size, void *buf);
void FieldScene_NopHook(int a);
void ObjCharSlots_Init(void *slots, int a1, int a2);
void SpriteGfxCache_FreeAll(void *p);
void SpriteGfx_Release(void *self, int a1, int index, int a3);
void SpriteMgr_SetMargins(void *mgr, int right, int left, int bottom, int top);
void SpriteMgr_Begin(void *mgr, void *oam, u32 count, BOOL mainScreen);
void SpriteMgr_SetScroll(void *mgr, int x, int y);
void SpriteMgr_Add(void *mgr, int list, u16 prio, void *spr, u8 mode);
void SpriteMgr_Flush(void *mgr);
void SpritePal_LoadFieldPalettes(BOOL mainScreen);
void SpriteAnim_Init(void *anim, void *data);
void SpriteAnim_Play(void *anim, int a1, int a2);
void SpriteAnim_Change(void *anim, int a1);
void SpriteAnim_LoadFrame(void *anim);
void SpriteAnim_TickOnce(void *anim);
void CharaAnim_InitFixedTile(void *anim, int a1, int dir, int a3);
void SpritePal_LoadCharaPreset(int id, BOOL mainScreen);
void SpriteAnim_InitFromData(void *data, void *anim);
void SpriteAnim_InitCharacter(int index, void *anim, int a2);
void SpriteAnim_InitAnimal(int index, void *anim, int a2);
void ObjGfx_LoadCommon(BOOL mainScreen);
void Cells_ApplyTileOffset(void *cells, int x, int y);
void SpriteAnim_InitExtractedCharacter(int index, void *obj, int arg, int unused);
void SpriteAnim_InitExtractedAnimal(int index, void *obj, int arg, int unused);
void CharaGfx_Init(void);
void CharaGfx_FreeAll(void);
void CharaGfx_StreamStep(void);
void *CharaGfx_Get(int id);
ScriptRunner *ScriptRunner_Construct(ScriptRunner *self);
void ScriptRunner_OpenArchive(ScriptRunner *self);
ScriptRunner *ScriptRunner_BaseDtor(ScriptRunner *self);
TitleScene *_ZN2vt10TitleSceneD1Ev(TitleScene *self);
TitleScene *_ZN2vt10TitleSceneD0Ev(TitleScene *self);
void Title_LoadBgChar(TitleScene *self, int index, void *dst, int palette, u8 screen);
void Title_LoadBgScreen(TitleScene *self, int index, void *dst);
void TitleScene_LoadSpriteGfx(TitleBuffer *self, int index, int tile, int palette, u8 mainScreen);
void TitleScene_UpdateSequence(TitleScene *self);
BOOL TitleScene_UpdateLeave(TitleScene *self);
int TitleScene_GetCharaId(TitleScene *self, int index);
int TitleScene_GetAnimalId(TitleScene *self, int index);
int TitleScene_GetSubCharaId(TitleScene *self, int index);
void TitleScene_AddScreenEvent(TitleScene *self, int a1, int a2, int a3, u8 a4, u32 a5);
void TitleScene_UpdateScreenEvents(TitleScene *self);
void TitleScene_UpdateLogo(TitleScene *self);
void TitleScene_UpdateSlotScreen(TitleScene *self);
void GX_DispOn(void);
void GX_SetGraphicsMode(int dispMode, int bgMode, int bg0_2d3d);
void GXS_SetGraphicsMode(int bgMode);
void GXx_SetMasterBrightness_(vu16 *reg, int brightness);
void GX_SetBankForBG(int bank);
void GX_SetBankForOBJ(int bank);
void GX_SetBankForBGExtPltt(int bank);
void GX_SetBankForOBJExtPltt(int bank);
void GX_SetBankForSubBG(int bank);
void GX_SetBankForSubOBJ(int bank);
void GX_SetBankForSubBGExtPltt(int bank);
void GX_SetBankForSubOBJExtPltt(int bank);
void *G2_GetBG0ScrPtr(void);
void *G2S_GetBG0ScrPtr(void);
void *G2_GetBG1ScrPtr(void);
void *G2S_GetBG1ScrPtr(void);
void *G2_GetBG2ScrPtr(void);
void *G2S_GetBG2ScrPtr(void);
void *G2S_GetBG3ScrPtr(void);
void *G2_GetBG0CharPtr(void);
void *G2S_GetBG0CharPtr(void);
void *G2_GetBG1CharPtr(void);
void *G2S_GetBG1CharPtr(void);
void *G2_GetBG2CharPtr(void);
void *G2S_GetBG2CharPtr(void);
void *G2S_GetBG3CharPtr(void);
void G2x_SetBlendAlpha_(u32 *reg, int plane1, int plane2, int ev1, int ev2);
void G2x_SetBlendBrightness_(vu16 *reg, int plane, int brightness);
void GX_LoadOAM(const void *src, u32 offset, u32 size);
void GXS_LoadOAM(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void OS_GetOwnerInfo(OSOwnerInfo *info);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);
void MIi_CpuClear16(u16 value, void *dest, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
BOOL CTRDG_IsAgbCartridge(void);

/*
 * Title scene constructor (SceneManager_CreateScene id 1). Compiled without common-subexpression
 * elimination and strength reduction (the star loop keeps a byte offset `off` next to `i` and
 * recomputes `self + off` for every field; j * 8 of the sprite layout is a named local).
 */
#pragma opt_common_subs off
#pragma opt_strength_reduction off
/* Star i of objs498 addressed through the byte offset off = i * sizeof(TitleObj34). */
#define TITLE_STAR(self, off) (((TitleScene *)((u8 *)(self) + (off)))->objs498[0])
// 0x0212cb6c
TitleScene *TitleScene_Construct(TitleScene *self) {
    int i;
    u8 j;
    self->vtable = vtbl_Scene;
    self->next = 1;
    ScriptRunner_Construct(&self->runner);
    self->vtable = (_ZTVN2vt10TitleSceneE + 0x8);
    *(void **)&self->runner = (_ZTVN2vt10TitleSceneE + 0x24);
    TitleBuffer_Init(&self->buf38C);
    TitleBuffer_Init(&self->buf398);
    TitleBuffer_Init(&self->buf3A4);
    TitleObj_Init(&self->obj3B0);
    TitleObj_Init(&self->obj3E4);
    TitleObj_Init(&self->obj410);
    TitleObj_Init(&self->obj43C);
    TitleObj_Init(&self->obj468);
    {
        TitleObj34 *p = self->objs498;
        do {
            TitleObj_Init(&p->obj);
            p++;
        } while (p < self->objs498 + 64);
    }
    {
        TitleSprite *p = self->sprites1198;
        do {
            TitleObj_Init(&p->obj);
            TitleObj_Init(&p->obj2);
            p++;
        } while (p < self->sprites1198 + 32);
    }
    {
        TitleSprite *p = self->sprites;
        do {
            TitleObj_Init(&p->obj);
            TitleObj_Init(&p->obj2);
            p++;
        } while (p < self->sprites + 64);
    }
    GX_DispOn();
    GXS_DispOn();
    GX_SetVisibleWnd(0);
    GXS_SetVisibleWnd(0);
    REG_BLDCNT = 0;
    REG_DB_BLDCNT = 0;
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetBankForOBJExtPltt(0x20);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    MI_DmaFill32(3, (void *)0x06000000, 0, 0x20000);
    MI_DmaFill32(3, (void *)0x06400000, 0, 0x20000);
    MI_DmaFill32(3, (void *)0x06200000, 0, 0x20000);
    MI_DmaFill32(3, (void *)0x06600000, 0, 0x20000);
    GX_SetDispSelect(0);
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);
    GX_SetVisiblePlane(8);
    GXS_SetVisiblePlane(0x1f);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    BG_CONTROL(REG_BG0CNT, 0x8);
    BG_CONTROL(REG_BG1CNT, 0x210);
    BG_CONTROL(REG_BG2CNT, 0x418);
    BG_CONTROL(REG_BG3CNT, 0x620);
    BG_PRIORITY(REG_BG0CNT, 2);
    BG_PRIORITY(REG_BG1CNT, 1);
    BG_PRIORITY(REG_BG2CNT, 0);
    BG_PRIORITY(REG_BG3CNT, 0);
    BG_OFFSET(REG_BG0OFS, 0, 0);
    BG_OFFSET(REG_BG1OFS, 0, 0x1e0);
    BG_OFFSET(REG_BG2OFS, 0x1c0, 0x1c8);
    BG_OFFSET(REG_BG3OFS, 0, 0);
    BG_CONTROL(REG_DB_BG0CNT, 0x8);
    BG_CONTROL(REG_DB_BG1CNT, 0x210);
    BG_CONTROL(REG_DB_BG2CNT, 0x414);
    BG_CONTROL(REG_DB_BG3CNT, 0x61c);
    BG_PRIORITY(REG_DB_BG0CNT, 3);
    BG_PRIORITY(REG_DB_BG1CNT, 0);
    BG_PRIORITY(REG_DB_BG2CNT, 1);
    BG_PRIORITY(REG_DB_BG3CNT, 2);
    BG_OFFSET(REG_DB_BG0OFS, 0, 0);
    BG_OFFSET(REG_DB_BG1OFS, 0, 0);
    BG_OFFSET(REG_DB_BG2OFS, 0, 0);
    BG_OFFSET(REG_DB_BG3OFS, 0, 0);
    GX_SetOBJVRamModeChar(0x200010);
    GXS_SetOBJVRamModeChar(0x200010);
    GX_SetOBJVRamModeBmp(0x40);
    GXS_SetOBJVRamModeBmp(0x40);
    if (!Save_ReadHeader()) {
        OSOwnerInfo info;
        OS_GetOwnerInfo(&info);
        switch (info.language) {
        case 1:
            Title_LoadBgChar(self, 0, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 2, G2S_GetBG1ScrPtr());
            self->unk3418 = 1;
            break;
        case 2:
            Title_LoadBgChar(self, 6, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 8, G2S_GetBG1ScrPtr());
            self->unk3418 = 1;
            break;
        case 3:
            Title_LoadBgChar(self, 0xc, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 0xe, G2S_GetBG1ScrPtr());
            self->unk3418 = 1;
            break;
        case 4:
            Title_LoadBgChar(self, 0x12, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 0x14, G2S_GetBG1ScrPtr());
            self->unk3418 = 1;
            break;
        case 5:
            Title_LoadBgChar(self, 0x18, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 0x1a, G2S_GetBG1ScrPtr());
            self->unk3418 = 1;
            break;
        default:
            Title_LoadBgChar(self, 0, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 2, G2S_GetBG1ScrPtr());
            self->unk3418 = 1;
            break;
        }
    } else if (Save_ClearStaleSlotFlags() == 2) {
        OSOwnerInfo info;
        OS_GetOwnerInfo(&info);
        switch (info.language) {
        case 1:
            Title_LoadBgChar(self, 3, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 5, G2S_GetBG1ScrPtr());
            self->unk3418 = 2;
            break;
        case 2:
            Title_LoadBgChar(self, 9, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 0xb, G2S_GetBG1ScrPtr());
            self->unk3418 = 2;
            break;
        case 3:
            Title_LoadBgChar(self, 0xf, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 0x11, G2S_GetBG1ScrPtr());
            self->unk3418 = 2;
            break;
        case 4:
            Title_LoadBgChar(self, 0x15, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 0x17, G2S_GetBG1ScrPtr());
            self->unk3418 = 2;
            break;
        case 5:
            Title_LoadBgChar(self, 0x1b, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 0x1d, G2S_GetBG1ScrPtr());
            self->unk3418 = 2;
            break;
        default:
            Title_LoadBgChar(self, 3, G2S_GetBG1CharPtr(), 0, 0);
            Title_LoadBgScreen(self, 5, G2S_GetBG1ScrPtr());
            self->unk3418 = 2;
            break;
        }
    } else {
        Title_LoadBgChar(self, 0x1e, G2S_GetBG3CharPtr(), 0, 0);
        Title_LoadBgScreen(self, 0x20, G2S_GetBG3ScrPtr());
        Title_LoadBgChar(self, 0x21, G2S_GetBG1CharPtr(), 0, 0);
        Title_LoadBgScreen(self, 0x23, G2S_GetBG1ScrPtr());
        Title_LoadBgChar(self, 0x24, G2S_GetBG2CharPtr(), 0, 0);
        Title_LoadBgScreen(self, 0x26, G2S_GetBG2ScrPtr());
        self->unk3418 = 3;
    }
    Title_LoadBgChar(self, 0x34, G2_GetBG1CharPtr(), 0, 1);
    Title_LoadBgScreen(self, 0x36, G2_GetBG1ScrPtr());
    Title_LoadBgChar(self, 0x37, G2_GetBG2CharPtr(), 2, 1);
    SpriteGfxCache_FreeAll(g_SpriteGfxCache);
    ObjCharSlots_Init(g_ObjCharSlotsMain, 0x138, 0x3ff);
    ObjCharSlots_Init(g_ObjCharSlotsSub, 0x138, 0x3ff);
    SpriteMgr_SetMargins(g_SpriteMgr, 0x14, 0x14, 0x20, 0xc);
    ObjGfx_LoadCommon(1);
    ObjGfx_LoadCommon(0);
    SpritePal_LoadFieldPalettes(1);
    SpritePal_LoadFieldPalettes(0);
    G2x_SetBlendAlpha_((u32 *)0x04000050, 0, 0x23, 0, 0);
    G2x_SetBlendAlpha_((u32 *)0x04001050, 0, 0x23, 0, 0);
    CharaGfx_Init();
    TitleScene_LoadSpriteGfx(&self->buf38C, 0x2b, 0x352, 0, 0);
    TitleScene_LoadSpriteGfx(&self->buf3A4, 0x31, (u16)(self->buf38C.unk8 + self->buf38C.unkA), 0xc, 1);
    TitleScene_LoadSpriteGfx(&self->buf398, 0x2e, 0, 0, 1);
    SpriteAnim_InitFromData(self->buf38C.data, self->obj3B0.anim);
    SpriteAnim_Play(self->obj3B0.anim, 0, 0);
    self->obj3B0.x = 0x8000;
    self->obj3B0.y = g_GameData->language == 0 ? -0x2000 : -0x3800;
    self->obj3B0.flags &= ~1;
    if (g_GameData->language == 0) {
        SpriteAnim_InitFromData(self->buf38C.data, self->obj3E4.anim);
        SpriteAnim_Play(self->obj3E4.anim, 1, 0);
        self->obj3E4.x = 0x8000;
        self->obj3E4.y = 0x7000;
        self->obj3E4.flags &= ~1;
    }
    SpriteAnim_InitFromData(self->buf398.data, self->obj410.anim);
    SpriteAnim_Play(self->obj410.anim, 2, 0);
    self->obj410.x = 0x8000;
    self->obj410.y = 0x9800;
    self->obj410.flags &= ~1;
    SpriteAnim_InitFromData(self->buf398.data, self->obj43C.anim);
    SpriteAnim_Play(self->obj43C.anim, 3, 0);
    self->obj43C.x = 0xb000;
    self->obj43C.y = 0x9800;
    self->obj43C.flags &= ~1;
    SpriteAnim_InitFromData(self->buf398.data, self->obj468.anim);
    SpriteAnim_Play(self->obj468.anim, 1, 0);
    self->obj468.x = 0x8000;
    self->obj468.y = 0xb000;
    self->obj468.flags &= ~1;
    self->language = -1;
    int off;
    for (i = 0, off = 0; i < 64; off += sizeof(TitleObj34), i++) {
        SpriteAnim_InitFromData(self->buf3A4.data, self->objs498[0].obj.anim + off);
        SpriteAnim_Play(self->objs498[0].obj.anim + off, 0, 0);
        TITLE_STAR(self, off).obj.unkC = 1;
        TITLE_STAR(self, off).obj.x = (Rand_Range(0, 0x120) - 0x80) << 8;
        TITLE_STAR(self, off).obj.y = (Rand_UpTo(0x20) - 0x40) << 8;
        TITLE_STAR(self, off).obj.anim[0xc] = i % 4;
        TITLE_STAR(self, off).vx = Rand_Range(0x100, 0x180);
        TITLE_STAR(self, off).vy = Rand_Range(0x80, 0x180);
    }
    TitleSprite *s0 = self->sprites1198;
    s0->visible = 1;
    s0->unk58 = 0;
    CharaAnim_InitFixedTile(s0->obj.anim, 1, 2, 0);
    void *cells = s_HeadSignCells[0];
    SpriteAnim_InitFromData(cells, s0->obj2.anim);
    s0->obj.unkD = 2;
    s0->obj.unkC = 2;
    self->sprites1198[0].obj.x = 0x14000;
    s0->obj.y = 0x8000;
    for (j = 1; j < 25; j++) {
        TitleSprite *s = &self->sprites1198[j];
        s->visible = 0;
        s->unk58 = 0;
    }
    for (j = 1; j < 9; j++) {
        TitleSprite *s = &self->sprites1198[j];
        s->visible = 1;
        s->unk58 = 0;
        if (j == 9 || j == 10 || j == 11 || j == 12 || j == 13 || j == 14 || j == 15 || j == 16 ||
            j == 17 || (u8)(j + 0xec) <= 3) {
            s->visible = 0;
            if (TitleScene_GetAnimalId(self, j) == 0x28) {
                continue;
            }
            SpriteAnim_InitAnimal(TitleScene_GetAnimalId(self, j), s->obj.anim, 0);
            SpriteAnim_InitExtractedAnimal(TitleScene_GetAnimalId(self, j), s->obj.anim, 7, 0);
        } else {
            if (TitleScene_GetCharaId(self, j) == -1) {
                s->visible = 0;
                continue;
            }
            SpriteAnim_InitCharacter(TitleScene_GetCharaId(self, j), s->obj.anim, 0);
            if (j == 0x12) {
                SpriteAnim_InitExtractedCharacter(TitleScene_GetCharaId(self, j), s->obj.anim, 0xb, 0);
            } else if (j == 0x13) {
                SpriteAnim_InitExtractedCharacter(TitleScene_GetCharaId(self, j), s->obj.anim, 7, 0);
            } else if (j == 0x18) {
                SpriteAnim_InitExtractedCharacter(TitleScene_GetCharaId(self, j), s->obj.anim, 0xb, 0);
            }
        }
        SpriteAnim_InitFromData(cells, s->obj2.anim);
        s->obj.unkC = 2;
        s->obj.unkD = 0;
        s->obj.x = -0x8000;
        s->obj.y = -0x6000;
        s->obj.unk8 = 0;
        if (j <= 8) {
            SpriteAnim_Play(s->obj.anim, 0x10, 0);
        }
    }
    s0 = self->sprites;
    s0->visible = 0;
    CharaAnim_InitFixedTile(s0->obj.anim, 0, 2, 1);
    s0->obj.unkC = 1;
    self->sprites[0].obj.x = 0x2800;
    s0->obj.y = 0x2800;
    for (j = 1; j < 39; j++) {
        TitleSprite *s = &self->sprites[j];
        s->visible = 1;
        if (TitleScene_GetSubCharaId(self, j) == -1) {
            s->visible = 0;
            continue;
        }
        SpriteAnim_InitCharacter(TitleScene_GetSubCharaId(self, j), s->obj.anim, 1);
        s->obj.unkC = 2;
        s->obj.unkD = 2;
        if (j >= 24) {
            s->obj.x = (((j % 3) * 16 + 0xc0) << 8) + 0x8000;
            s->obj.y = (((j - 24) / 3) * 32 + 0x28) << 8;
            SpriteAnim_InitExtractedCharacter(TitleScene_GetSubCharaId(self, j), s->obj.anim, 7, 1);
            SpriteAnim_Play(s->obj.anim, 7, 0);
        } else if (j >= 9) {
            s->obj.x = (((j % 3) * 16 + 0x20) << 8) - 0x8000;
            s->obj.y = (((j - 9) / 3) * 32 + 0x28) << 8;
            SpriteAnim_InitExtractedCharacter(TitleScene_GetSubCharaId(self, j), s->obj.anim, 5, 1);
            SpriteAnim_Play(s->obj.anim, 5, 0);
        } else {
            int t = j * 8;
            s->obj.x = (t + 0x80) << 8;
            s->obj.y = (t + 0x60) << 8;
            SpriteAnim_Play(s->obj.anim, 2, 0);
        }
    }
    for (j = 1; j < 9; j++) {
        self->sprites[j].visible = 0;
    }
    SpritePal_LoadCharaPreset(0, 1);
    SpritePal_LoadCharaPreset(0, 0);
    MI_CpuClear16(Pal_GetBg(1), 2);
    MI_CpuClear16(Pal_GetBgExt(1), 2);
    MI_CpuClear16(Pal_GetBgBase(1), 2);
    MI_CpuClear16(Pal_GetBgExtBase(1), 2);
    Pal_MarkBgDirty(1);
    Pal_MarkBgExtDirty(1);
    Pal_SetObjBlend(0, 0, 1);
    Pal_SetObjBlend(0, 0, 0);
    Pal_ApplyObjBlend(1);
    Pal_ApplyObjBlend(0);
    Pal_ApplyObjExtBlend(1);
    Pal_ApplyObjExtBlend(0);
    self->unk341A = 10;
    self->unk341C = -1;
    self->timer = 0;
    self->state = 0;
    self->unk3420 = -1;
    self->timer2 = 0;
    self->state2 = 0;
    Sound_SetPlayableSeqCount(1, 8);
    Sound_SaveHeapState();
    Sound_LoadGroup(0x2f);
    Sound_SaveHeapState();
    g_SconMap_Init_0 = FieldScene_NopHook;
    g_SconMap_Init_1 = FieldScene_NopHook;
    g_SconMap_Init_2 = FieldScene_NopHook;
    self->events[0].isFree = 1;
    self->events[1].isFree = 1;
    self->events[2].isFree = 1;
    Fade_Start(1, 1, 1);
    Fade_Start(1, 1, 0);
    G2x_SetBlendBrightness_((vu16 *)0x04000050, 1, -16);
    GameFlag_Clear(0xf65);
    GameFlag_Clear(0xf66);
    GameFlag_Clear(0x76a);
    self->unk3460 = 0;
    return self;
}
#undef TITLE_STAR
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset

// 0x0212dda4
TitleBuffer *_ZN2vt11TitleBufferD1Ev(TitleBuffer *self) {
    self->Destroy();
    return self;
}

// 0x0212ddd0
TitleScene *_ZN2vt10TitleSceneD1Ev(TitleScene *self) {
    self->vtable = (_ZTVN2vt10TitleSceneE + 0x8);
    *(void **)&self->runner = (_ZTVN2vt10TitleSceneE + 0x24);
    Sound_StopAllSeqs(0);
    Sound_LoadHeapState(1);
    SpriteGfxCache_FreeAll(g_SpriteGfxCache);
    CharaGfx_FreeAll();
    self->buf3A4.Destroy();
    self->buf398.Destroy();
    self->buf38C.Destroy();
    ScriptRunner_BaseDtor(&self->runner);
    return self;
}

// 0x0212de6c
TitleScene *_ZN2vt10TitleSceneD0Ev(TitleScene *self) {
    self->vtable = (_ZTVN2vt10TitleSceneE + 0x8);
    *(void **)&self->runner = (_ZTVN2vt10TitleSceneE + 0x24);
    Sound_StopAllSeqs(0);
    Sound_LoadHeapState(1);
    SpriteGfxCache_FreeAll(g_SpriteGfxCache);
    CharaGfx_FreeAll();
    self->buf3A4.Destroy();
    self->buf398.Destroy();
    self->buf38C.Destroy();
    ScriptRunner_BaseDtor(&self->runner);
    _ZdlPv(self);
    return self;
}

// 0x0212df10
void _ZN2vt10TitleScene7vfunc08Ev(TitleScene *self) {
    int i;
    DC_FlushRange(g_MainOamBuffer, sizeof(g_MainOamBuffer));
    MI_DmaFill32(3, g_MainOamBuffer, 0xC0, sizeof(g_MainOamBuffer));
    DC_FlushRange(g_SubOamBuffer, sizeof(g_SubOamBuffer));
    MI_DmaFill32(3, g_SubOamBuffer, 0xC0, sizeof(g_SubOamBuffer));
    if ((g_KeysPressed & 1) && self->unk3418 == 2) {
        GXx_SetMasterBrightness_((vu16 *)0x0400106C, -16);
        Title_LoadBgChar(self, 0x1E, G2S_GetBG3CharPtr(), 0, 0);
        Title_LoadBgScreen(self, 0x20, G2S_GetBG3ScrPtr());
        Title_LoadBgChar(self, 0x21, G2S_GetBG1CharPtr(), 0, 0);
        Title_LoadBgScreen(self, 0x23, G2S_GetBG1ScrPtr());
        Title_LoadBgChar(self, 0x24, G2S_GetBG2CharPtr(), 0, 0);
        Title_LoadBgScreen(self, 0x26, G2S_GetBG2ScrPtr());
        self->unk3418 = 3;
        GXx_SetMasterBrightness_((vu16 *)0x0400106C, 0);
        self->unk341C = -1;
        self->timer = 0;
        self->state = 0;
        self->unk3420 = -1;
        self->timer2 = 0;
        self->state2 = 0;
    }
    if (g_TouchFlags & 8) {
        if (self->unk3418 < 13 && self->unk3418 > 5 && self->unk341A >= 1 && self->unk341A < 13 &&
            !Fade_IsActive(0)) {
            self->unk3418 = 15;
            self->unk341A = 8;
            Fade_Start(7, 1, 0);
            Fade_Start(7, 1, 1);
            self->timer = 0;
            self->state = 0;
            self->timer2 = 0;
            self->state2 = 0;
            for (i = 0; i < 9; i++) {
                self->sprites1198[i].visible = 0;
            }
            SconMap_Stop();
            self->unk3460 = 1;
        }
        if (self->unk341A == 0) {
            if (self->language < 0) {
                for (i = 0; i < 5; i++) {
                    if (g_TouchX > s_ZN2vt10TitleScene7vfunc08Ev_1[i].x0 && g_TouchY > s_ZN2vt10TitleScene7vfunc08Ev_1[i].y0 &&
                        g_TouchX < s_ZN2vt10TitleScene7vfunc08Ev_1[i].x1 && g_TouchY < s_ZN2vt10TitleScene7vfunc08Ev_1[i].y1) {
                        self->language = i;
                        *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1F00) | (0x1F << 8);
                        Title_LoadBgScreen(self, i + 0x39, G2_GetBG2ScrPtr());
                    }
                }
            } else if (self->language < 6) {
                if (g_TouchX > s_ZN2vt10TitleScene7vfunc08Ev_0[27].x0 && g_TouchY > s_ZN2vt10TitleScene7vfunc08Ev_0[27].y0 &&
                    g_TouchX < s_ZN2vt10TitleScene7vfunc08Ev_0[27].x1 && g_TouchY < s_ZN2vt10TitleScene7vfunc08Ev_0[27].y1) {
                    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1F00) | (0x1B << 8);
                    self->language = -1;
                } else if (g_TouchX > s_ZN2vt10TitleScene7vfunc08Ev_0[26].x0 && g_TouchY > s_ZN2vt10TitleScene7vfunc08Ev_0[26].y0 &&
                           g_TouchX < s_ZN2vt10TitleScene7vfunc08Ev_0[26].x1 && g_TouchY < s_ZN2vt10TitleScene7vfunc08Ev_0[26].y1) {
                    g_GameData->language = self->language + 1;
                    self->unk341C = -1;
                    self->timer = 0;
                    self->state = 0;
                    self->unk3418 = 7;
                    MI_DmaFill32(3, (void *)0x06002000, 0, 0x1000);
                    SpriteAnim_Play(self->obj410.anim, (g_GameData->language - 1) * 2 + 2, 0);
                    SpriteAnim_Play(self->obj43C.anim, (g_GameData->language - 1) * 2 + 3, 0);
                    if (g_FontManager == NULL) {
                        new TitleFontMgr(g_GameData->language);
                    }
                    delete g_ItemMsgArchive;
                    ScriptRunner_OpenArchive(&self->runner);
                    switch (g_GameData->language) {
                    case 1:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_0);
                        break;
                    case 2:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_1);
                        break;
                    case 3:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_2);
                        break;
                    case 4:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_3);
                        break;
                    case 5:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_4);
                        break;
                    default:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_5);
                        break;
                    }
                }
            }
        }
    }
    TitleScene_UpdateSequence(self);
    if (TitleScene_UpdateLeave(self)) {
        return;
    }
    if (self->unk3460 == 0) {
        TitleScene_UpdateScreenEvents(self);
    }
    g_SconMap_Init_0(0);
    SpriteMgr_Begin(g_SpriteMgr, g_MainOamBuffer, 0x80, 1);
    SpriteMgr_SetScroll(g_SpriteMgr, 0, 0);
    for (i = 0; i < 39; i++) {
        if (self->sprites[i].visible) {
            SpriteAnim_TickOnce(self->sprites[i].obj.anim);
            if (self->sprites[i].obj.anim[0x17] == 0) {
                self->sprites[i].obj.anim[0x14] = 0;
                SpriteAnim_LoadFrame(self->sprites[i].obj.anim);
            }
            SpriteMgr_Add(g_SpriteMgr, 3, self->sprites[i].obj.y >> 8, &self->sprites[i].obj, 0);
        }
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->obj410, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->obj43C, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->obj468, 0);
    for (i = 0; i < 64; i++) {
        SpriteAnim_TickOnce(self->objs498[i].obj.anim);
        if (self->objs498[i].obj.anim[0x17] == 0) {
            self->objs498[i].obj.anim[0x14] = 0;
            SpriteAnim_LoadFrame(self->objs498[i].obj.anim);
        }
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->objs498[i].obj, 0);
    }
    g_SconMap_Init_2(0);
    SpriteMgr_Flush(g_SpriteMgr);
    SpriteMgr_Begin(g_SpriteMgr, g_SubOamBuffer, 0x80, 0);
    SpriteMgr_SetScroll(g_SpriteMgr, 0, 0);
    for (i = 0; i < 25; i++) {
        if (self->sprites1198[i].visible) {
            SpriteAnim_TickOnce(self->sprites1198[i].obj.anim);
            if (self->sprites1198[i].obj.anim[0x17] == 0) {
                self->sprites1198[i].obj.anim[0x14] = 0;
                SpriteAnim_LoadFrame(self->sprites1198[i].obj.anim);
            }
            if (i == 24) {
                SpriteMgr_Add(g_SpriteMgr, 0, self->sprites1198[i].obj.y >> 8, &self->sprites1198[i].obj, 0);
            } else {
                SpriteMgr_Add(g_SpriteMgr, 3, self->sprites1198[i].obj.y >> 8, &self->sprites1198[i].obj, 0);
            }
            if (self->sprites1198[i].unk58) {
                SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->sprites1198[i].obj2, 0);
            }
        }
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->obj3B0, 0);
    if (g_GameData->language == 0) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->obj3E4, 0);
    }
    SpriteMgr_Flush(g_SpriteMgr);
    CharaGfx_StreamStep();
}

}  // extern "C"

/* vfunc0C: key function of the vtable shadow (emits the vtables and thunks). */
// 0x0212e7d8
void vt::TitleScene::vfunc0C() {
    DC_FlushRange(g_MainOamBuffer, sizeof(g_MainOamBuffer));
    GX_LoadOAM(g_MainOamBuffer, 0, sizeof(g_MainOamBuffer));
    DC_FlushRange(g_SubOamBuffer, sizeof(g_SubOamBuffer));
    GXS_LoadOAM(g_SubOamBuffer, 0, sizeof(g_SubOamBuffer));
    g_SconMap_Init_1(0);
    DmaQueue_Flush();
}

extern "C" {

// 0x0212e838
void Title_LoadBgChar(TitleScene *self, int index, void *dst, int palette, u8 screen) {
    u32 offsets[3];
    FileStreamObj file(s_Path_Title_LoadBgChar_0);
    Map_ReadAt(&file, index * 4 + 4, sizeof(offsets), offsets);
    u32 size = offsets[1] - offsets[0];
    u8 *pltt = Pal_GetBg(screen) + palette * 32;
    u8 *copy = Pal_GetBgBase(screen) + palette * 32;
    Map_ReadAt(&file, offsets[0], size, pltt);
    MIi_CpuCopy32(pltt, copy, size);
    Pal_MarkBgDirty(screen);
    Map_ReadLZFlush(&file, offsets[1], offsets[2] - offsets[1], dst);
}

// 0x0212e914
void Title_LoadBgScreen(TitleScene *self, int index, void *dst) {
    u32 offsets[2];
    FileStreamObj file(s_Path_Title_LoadBgChar_0);
    Map_ReadAt(&file, index * 4 + 4, sizeof(offsets), offsets);
    Map_ReadLZFlush(&file, offsets[0], offsets[1] - offsets[0], dst);
}

/* mainScreen: a byte parameter read as a word, as in Icon_Load (the load past the 1-byte stack object keeps
   its place at the top in pass 1, scheduling.md [HX]). */
// 0x0212e99c
void TitleScene_LoadSpriteGfx(TitleBuffer *self, int index, int tile, int palette, u8 mainScreen) {
    int ms = *(int *)&mainScreen;
    _ZdaPv(self->data);
    self->data = NULL;
    u32 offsets[4];
    FileStreamObj file(s_Path_Title_LoadBgChar_0);
    Map_ReadAt(&file, 4 + index * 4, sizeof(offsets), offsets);
    u32 size = offsets[1] - offsets[0];
    u8 *pltt = Pal_GetObj(ms) + palette * 32;
    u8 *copy = Pal_GetObjBase(ms) + palette * 32;
    Map_ReadAt(&file, offsets[0], size, pltt);
    MIi_CpuCopy32(pltt, copy, size);
    Pal_MarkObjDirty(ms);
    u32 chr = Map_ReadLZFlush(&file, offsets[1], offsets[2] - offsets[1], (ms ? (u8 *)0x6400000 : (u8 *)0x6600000) + tile * 0x80);
    u32 scrSize = offsets[3] - offsets[2];
    self->data = _Znam(scrSize);
    Map_ReadAt(&file, offsets[2], scrSize, self->data);
    DC_FlushRange(self->data, scrSize);
    Cells_ApplyTileOffset(self->data, tile, palette);
    self->unk8 = tile;
    self->unkA = chr >> 7;
}

/* Title scene update. (The case-9 scratch-register rotation of the old draft was a wrong call
   argument: CharaGfx_Get(2) reuses the 2 just stored to unk341A in r0.) */
// 0x0212eaf4
void TitleScene_UpdateSequence(TitleScene *self) {
    u8 i;
    switch (self->unk3418) {
    case 1:
        if (self->unk341C == -1) {
            Fade_Start(1, 1, 0);
            self->unk341C = 0;
        } else if (self->unk341C == 0) {
            Fade_IsActive(0);
        }
        break;
    case 2:
        if (self->unk341C == -1) {
            Fade_Start(1, 1, 0);
            self->unk341C = 0;
        } else if (self->unk341C == 0) {
            Fade_IsActive(0);
        }
        break;
    case 3:
        if (self->unk341C == -1) {
            Fade_Start(1, 1, 0);
            self->unk341C = 0;
        } else if (self->unk341C == 0) {
            if (!Fade_IsActive(0)) {
                self->timer++;
                if (self->timer > 90) {
                    Fade_Start(6, 1, 0);
                    self->unk341C = 1;
                }
            }
        } else if (self->unk341C == 1) {
            if (!Fade_IsActive(0)) {
                *(vu16 *)0x0400100A = (*(vu16 *)0x0400100A & ~3) | 3;
                self->unk341C = -1;
                self->timer = 0;
                self->state = 0;
                self->unk3418 = 4;
            }
        }
        break;
    case 4:
        if (self->unk341C == -1) {
            Fade_Start(1, 1, 0);
            self->unk341C = 0;
        } else if (self->unk341C == 0) {
            if (!Fade_IsActive(0)) {
                self->timer++;
                if (self->timer > 90) {
                    Fade_Start(6, 1, 0);
                    self->unk341C = 1;
                }
            }
        } else if (self->unk341C == 1) {
            if (!Fade_IsActive(0)) {
                *(vu16 *)0x0400100C = (*(vu16 *)0x0400100C & ~3) | 3;
                self->unk341C = -1;
                self->timer = 0;
                self->state = 0;
                self->unk3418 = 5;
                Title_LoadBgChar(self, 0x27, G2S_GetBG0CharPtr(), 4, 0);
                Title_LoadBgChar(self, 0x27, G2_GetBG0CharPtr(), 4, 1);
                Title_LoadBgScreen(self, 0x29, G2S_GetBG0ScrPtr());
                Title_LoadBgScreen(self, 0x2A, G2_GetBG0ScrPtr());
                TitleScene_LoadSpriteGfx(&self->buf38C, 0x2B, 0x352, 0, 0);
            }
        }
        break;
    case 5:
        if (self->unk341C == -1) {
            Fade_Start(1, 1, 0);
            self->unk341C = 0;
        } else if (self->unk341C == 0) {
            if (!Fade_IsActive(0)) {
                self->timer++;
                if (self->timer > 90) {
                    Fade_Start(6, 1, 0);
                    self->unk341C = 1;
                }
            }
        } else if (self->unk341C == 1) {
            if (!Fade_IsActive(0)) {
                BOOL ok;
                OSOwnerInfo info;
                u8 slots[0x50];
                *(vu16 *)0x0400100E = (*(vu16 *)0x0400100E & ~3) | 3;
                self->unk341C = -1;
                self->timer = 0;
                self->state = 0;
                OS_GetOwnerInfo(&info);
                if (info.language != 0 && info.language < 6) {
                    g_GameData->language = info.language;
                    ScriptRunner_OpenArchive(&self->runner);
                    ok = TRUE;
                } else if (Save_ReadSlotInfos(slots)) {
                    ok = TRUE;
                    ScriptRunner_OpenArchive(&self->runner);
                } else {
                    g_GameData->language = 1;
                    ok = FALSE;
                }
                if (ok) {
                    self->unk3418 = 7;
                    SpriteAnim_Play(self->obj410.anim, (g_GameData->language - 1) * 2 + 2, 0);
                    SpriteAnim_Play(self->obj43C.anim, (g_GameData->language - 1) * 2 + 3, 0);
                    if (g_FontManager == NULL) {
                        new TitleFontMgr(g_GameData->language);
                    }
                    delete g_ItemMsgArchive;
                    switch (g_GameData->language) {
                    case 0:
                        new TitleSingleton(s_Path_TitleScene_UpdateSequence_0);
                        break;
                    case 1:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_0);
                        break;
                    case 2:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_1);
                        break;
                    case 3:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_2);
                        break;
                    case 4:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_3);
                        break;
                    case 5:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_4);
                        break;
                    default:
                        new TitleSingleton(s_Path_ZN2vt10TitleScene7vfunc08Ev_0);
                        break;
                    }
                } else {
                    self->unk3418 = 6;
                    self->unk341A = 0;
                    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1F00) | (0x17 << 8);
                    G2x_SetBlendBrightness_((vu16 *)0x04000050, 0x17, 0);
                }
            }
        }
        break;
    case 7:
        if (self->unk341C == -1) {
            Fade_Start(1, 1, 0);
            self->unk341C = 0;
            SpriteAnim_Change(self->sprites1198[0].obj.anim, 3);
            Sound_PlaySeq(0x2C, 0);
            *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1F00) | (0x1D << 8);
        } else if (self->unk341C == 0) {
            if (!Fade_IsActive(0)) {
                self->unk341A = 1;
                self->sprites1198[0].obj.x -= 0xC0;
                if (self->sprites1198[0].obj.x < 0x8000) {
                    self->sprites1198[0].obj.x = 0x8000;
                    SpriteAnim_Init(self->sprites1198[0].obj.anim, CharaGfx_Get(0));
                    SpriteAnim_Play(self->sprites1198[0].obj.anim, 2, 0);
                    self->unk341C = -1;
                    self->timer = 0;
                    self->state = 0;
                    self->unk3418 = 8;
                    self->sprites1198[1].obj.x = 0x8000;
                    self->sprites1198[1].obj.y = 0x4000;
                    self->sprites1198[2].obj.x = 0x7000;
                    self->sprites1198[2].obj.y = 0x6000;
                    self->sprites1198[3].obj.x = 0x9000;
                    self->sprites1198[3].obj.y = 0x6000;
                    self->sprites1198[4].obj.x = 0x8000;
                    self->sprites1198[4].obj.y = 0x6000;
                    self->sprites1198[5].obj.x = 0x6000;
                    self->sprites1198[5].obj.y = 0x8000;
                    self->sprites1198[6].obj.x = 0x7000;
                    self->sprites1198[6].obj.y = 0x8000;
                    self->sprites1198[7].obj.x = 0x9000;
                    self->sprites1198[7].obj.y = 0x8000;
                    self->sprites1198[8].obj.x = 0xA000;
                    self->sprites1198[8].obj.y = 0x8000;
                    self->sprites[1].obj.x = 0x8000;
                    self->sprites[1].obj.y = -0x1000;
                    self->sprites[2].obj.x = 0x7000;
                    self->sprites[2].obj.y = -0x1000;
                    self->sprites[3].obj.x = 0x9000;
                    self->sprites[3].obj.y = -0x1000;
                    self->sprites[4].obj.x = 0x8000;
                    self->sprites[4].obj.y = -0x1000;
                    self->sprites[5].obj.x = 0x6000;
                    self->sprites[5].obj.y = -0x1000;
                    self->sprites[6].obj.x = 0x7000;
                    self->sprites[6].obj.y = -0x1000;
                    self->sprites[7].obj.x = 0x9000;
                    self->sprites[7].obj.y = -0x1000;
                    self->sprites[8].obj.x = 0xA000;
                    self->sprites[8].obj.y = -0x1000;
                }
            }
        }
        break;
    case 8:
        self->timer++;
        if (self->timer == 30) {
            for (i = 1; i < 9; i++) {
                SpriteAnim_Play(self->sprites1198[i].obj.anim, 0xE, 0);
                self->sprites1198[i].obj.unkD = 1;
            }
            self->unk341C = 2;
        } else if (self->timer == 180) {
            self->unk341C = -1;
            self->timer = 0;
            self->state = 0;
            self->unk3418 = 9;
            for (i = 1; i < 9; i++) {
                SpriteAnim_Play(self->sprites1198[i].obj.anim, 0, 0);
            }
            SpriteAnim_Play(self->sprites1198[0].obj.anim, 0, 0);
        }
        break;
    case 9:
        if (self->timer == 0) {
            TitleSprite *s;
            s = &self->sprites1198[0];
            SpriteAnim_Play(s->obj2.anim, 2, 0);
            UiPos_SetShown(&s->obj2, 1);
            s->obj2.x = s->obj.x - 0x800;
            s->obj2.y = s->obj.y - 0x2800;
            s->unk58 = 1;
            s = &self->sprites1198[1];
            SpriteAnim_Play(s->obj2.anim, 2, 0);
            UiPos_SetShown(&s->obj2, 1);
            s->obj2.x = s->obj.x - 0x800;
            s->obj2.y = s->obj.y - 0x2800;
            s->unk58 = 1;
            s = &self->sprites1198[5];
            SpriteAnim_Play(s->obj2.anim, 2, 0);
            UiPos_SetShown(&s->obj2, 1);
            s->obj2.x = s->obj.x - 0x800;
            s->obj2.y = s->obj.y - 0x2800;
            s->unk58 = 1;
            s = &self->sprites1198[8];
            SpriteAnim_Play(s->obj2.anim, 2, 0);
            UiPos_SetShown(&s->obj2, 1);
            s->obj2.x = s->obj.x - 0x800;
            s->obj2.y = s->obj.y - 0x2800;
            s->unk58 = 1;
        }
        SpriteAnim_TickOnce(self->sprites1198[0].obj2.anim);
        if (self->sprites1198[0].obj2.anim[0x17] == 0) {
            self->sprites1198[0].obj2.anim[0x14] = 0;
            SpriteAnim_LoadFrame(self->sprites1198[0].obj2.anim);
        }
        SpriteAnim_TickOnce(self->sprites1198[1].obj2.anim);
        if (self->sprites1198[1].obj2.anim[0x17] == 0) {
            self->sprites1198[1].obj2.anim[0x14] = 0;
            SpriteAnim_LoadFrame(self->sprites1198[1].obj2.anim);
        }
        SpriteAnim_TickOnce(self->sprites1198[5].obj2.anim);
        if (self->sprites1198[5].obj2.anim[0x17] == 0) {
            self->sprites1198[5].obj2.anim[0x14] = 0;
            SpriteAnim_LoadFrame(self->sprites1198[5].obj2.anim);
        }
        SpriteAnim_TickOnce(self->sprites1198[8].obj2.anim);
        if (self->sprites1198[8].obj2.anim[0x17] == 0) {
            self->sprites1198[8].obj2.anim[0x14] = 0;
            SpriteAnim_LoadFrame(self->sprites1198[8].obj2.anim);
        }
        self->timer++;
        if (self->timer == 60) {
            *(u32 *)self->sprites1198[0].obj2.anim = 0;
            *(u32 *)self->sprites1198[1].obj2.anim = 0;
            *(u32 *)self->sprites1198[5].obj2.anim = 0;
            *(u32 *)self->sprites1198[8].obj2.anim = 0;
            self->sprites1198[0].unk58 = 0;
            self->sprites1198[1].unk58 = 0;
            self->sprites1198[5].unk58 = 0;
            self->sprites1198[8].unk58 = 0;
            self->unk341C = -1;
            self->timer = 0;
            self->state = 0;
            self->unk3418 = 10;
            self->unk341A = 2;
            SpriteAnim_Init(self->sprites1198[0].obj.anim, CharaGfx_Get(2));
            SpriteAnim_Play(self->sprites1198[0].obj.anim, 2, 0);
            for (i = 1; i < 9; i++) {
                SpriteAnim_Play(self->sprites1198[i].obj.anim, 6, 0);
            }
            self->obj3B0.flags |= 1;
        }
        break;
    case 10:
        for (u8 i = 0; i < 9; i++) {
            self->sprites1198[i].obj.y += 0x200;
            if (self->sprites1198[i].obj.y >= 0xC800 && self->sprites[i].visible == 0) {
                TitleSprite *s = &self->sprites[i];
                s->visible = 1;
                if (i == 0) {
                    s->obj.x = 0x8000;
                    s->obj.y = -0x1000;
                    SpriteAnim_Init(s->obj.anim, CharaGfx_Get(2));
                    SpriteAnim_Play(s->obj.anim, 2, 0);
                } else {
                    s->obj.unkC = 2;
                    s->obj.unkD = 2;
                    SpriteAnim_Play(s->obj.anim, 6, 0);
                }
            }
        }
        self->obj3B0.y += 0x300;
        if (g_GameData->language == 0) {
            if (self->obj3B0.y > 0xC000) {
                self->unk3418 = 11;
                self->unk3DC = -0x800;
                self->unk3E0 = 0x40;
            }
        } else {
            if (self->obj3B0.y > 0xB800) {
                self->unk3418 = 11;
                self->unk3DC = -0x600;
                self->unk3E0 = 0x32;
            }
        }
        break;
    case 11:
        self->obj3B0.y += self->unk3DC;
        self->unk3DC += self->unk3E0;
        break;
    case 12:
        if (g_GameData->language == 0) {
            self->obj3E4.flags |= 1;
        }
        self->obj468.flags |= 1;
        for (i = 9; i < 25; i++) {
            TitleSprite *s = &self->sprites1198[i];
            s->visible = 1;
            s->unk58 = 0;
            if (i == 18) {
                if (TitleScene_GetCharaId(self, i) == -1) {
                    s->visible = 0;
                    continue;
                }
                SpriteAnim_InitCharacter(TitleScene_GetCharaId(self, i), s->obj.anim, 0);
                SpriteAnim_InitExtractedCharacter(TitleScene_GetCharaId(self, i), s->obj.anim, 0xB, 0);
                SpriteAnim_Play(s->obj.anim, 0xB, 0);
                s->unk5A = Rand_Range(0x1C0, 0x240);
                s->obj.x = (Rand_UpTo(0x100) + 0x100) << 8;
                s->obj.y = Rand_Range(0x96, 0xB4) << 8;
            } else if (i == 19) {
                if (TitleScene_GetCharaId(self, i) == -1) {
                    s->visible = 0;
                    continue;
                }
                SpriteAnim_InitCharacter(TitleScene_GetCharaId(self, i), s->obj.anim, 0);
                SpriteAnim_InitExtractedCharacter(TitleScene_GetCharaId(self, i), s->obj.anim, 7, 0);
                SpriteAnim_Play(s->obj.anim, 7, 0);
                s->unk5A = Rand_Range(0x1C0, 0x240);
                s->obj.x = (Rand_UpTo(0x100) + 0x100) << 8;
                s->obj.y = Rand_Range(0x96, 0xB4) << 8;
            } else if (i == 24) {
                if (TitleScene_GetCharaId(self, i) == -1) {
                    s->visible = 0;
                    continue;
                }
                SpriteAnim_InitCharacter(TitleScene_GetCharaId(self, i), s->obj.anim, 0);
                SpriteAnim_InitExtractedCharacter(TitleScene_GetCharaId(self, i), s->obj.anim, 0xB, 0);
                SpriteAnim_Play(s->obj.anim, 0xB, 0);
                s->unk5A = Rand_Range(0x1C0, 0x240);
                s->obj.x = (Rand_UpTo(0x100) + 0x100) << 8;
                s->obj.y = 0xB800;
                s->obj.unkC = 0;
                s->obj.flags |= 2;
            } else {
                if (TitleScene_GetAnimalId(self, i) == 40) {
                    continue;
                }
                SpriteAnim_InitAnimal(TitleScene_GetAnimalId(self, i), s->obj.anim, 0);
                SpriteAnim_InitExtractedAnimal(TitleScene_GetAnimalId(self, i), s->obj.anim, 7, 0);
                SpriteAnim_Play(s->obj.anim, 7, 0);
                s->unk5A = Rand_Range(0xC0, 0x180);
                s->obj.x = (Rand_UpTo(0x100) + 0x100) << 8;
                s->obj.y = Rand_Range(0x96, 0xB4) << 8;
            }
            s->visible = 1;
        }
        self->unk3418 = 13;
        break;
    case 13:
        for (u8 i = 9; i < 25; i++) {
            TitleSprite *s = &self->sprites1198[i];
            s->visible = 1;
            self->sprites1198[i].obj.x -= s->unk5A;
            if (self->sprites1198[i].obj.x < -0x60) {
                s->obj.x = (Rand_UpTo(0x100) + 0x100) << 8;
                if (i == 18 || i == 19 || i == 24) {
                    s->unk5A = Rand_Range(0x1C0, 0x240);
                } else {
                    s->unk5A = Rand_Range(0xC0, 0x180);
                }
            }
        }
        break;
    case 14:
        if (!Fade_IsActive(0)) {
            Fade_Start(1, 1, 0);
            *(vu16 *)0x0400100E = (*(vu16 *)0x0400100E & ~3) | 1;
            self->unk3418 = 3;
        }
        break;
    case 15:
        if (!Fade_IsActive(0)) {
            TitleScene_UpdateLogo(self);
        }
        break;
    case 16:
        if (!Fade_IsActive(0)) {
            self->unk3418 = 12;
        }
        break;
    }
}

// 0x0212fd18
BOOL TitleScene_UpdateLeave(TitleScene *self) {
    u8 i;
    switch (self->unk341A) {
    case 1:
        if (self->state2 == 0) {
            SconMap_Init();
            G2x_SetBlendBrightness_((vu16 *)0x04000050, 0x11, -16);
            self->state2 = 1;
        } else if (self->state2 == 1) {
            G2x_SetBlendBrightness_((vu16 *)0x04000050, 0x11, -16);
            TitleScene_AddScreenEvent(self, 0x6B, 1, 0, 0, 0x50);
            self->state2 = 2;
        } else if (self->state2 == 2) {
            self->timer2++;
            if (self->timer2 > 30) {
                TitleScene_AddScreenEvent(self, 0xA7, 0, 1, 1, 0x32);
                self->timer2 = 0;
                self->state2 = 3;
            }
        } else if (self->state2 == 3) {
            self->timer2++;
            if (self->timer2 > 30) {
                TitleScene_AddScreenEvent(self, 0x60, 1, 0, 2, 0x14);
                self->timer2 = 0;
                self->state2 = 4;
            }
        } else if (self->state2 == 4) {
            if (self->events[0].isFree == 1 && self->events[1].isFree == 1 && self->events[2].isFree == 1) {
                self->state2 = 5;
            }
        } else if (self->state2 == 5) {
            TitleScene_AddScreenEvent(self, 0x54, 1, 0, 0, 0x50);
            self->state2 = 6;
        } else if (self->state2 == 6) {
            self->timer2++;
            if (self->timer2 > 30) {
                TitleScene_AddScreenEvent(self, 0xA8, 0, 1, 1, 0x32);
                self->timer2 = 0;
                self->state2 = 7;
            }
        } else if (self->state2 == 7) {
            self->timer2++;
            if (self->timer2 > 30) {
                TitleScene_AddScreenEvent(self, 0x9C, 1, 0, 2, 0x14);
                self->timer2 = 0;
                self->state2 = 8;
            }
        } else if (self->state2 == 8) {
            self->timer2++;
            if (self->events[0].isFree == 1 && self->events[1].isFree == 1 && self->events[2].isFree == 1) {
                SconMap_Close();
            }
        }
        break;
    case 2: {
        TitleSprite *s;
        for (i = 0; i < 9; i++) {
            s = &self->sprites[i];
            if (s->visible) {
                s->obj.y += 0x200;
                if (s->obj.y > 0x8000) {
                    self->state2 = 1;
                    break;
                }
            }
        }
        if (self->state2 == 1) {
            u8 slots[0x50];
            self->unk3420 = -1;
            self->timer2 = 0;
            self->state2 = 0;
            self->unk3418 = 12;
            self->unk341A = 3;
            for (i = 0; i < 9; i++) {
                s = &self->sprites[i];
                if (i == 0) {
                    SpriteAnim_Init(s->obj.anim, CharaGfx_Get(0));
                    SpriteAnim_Play(s->obj.anim, 2, 0);
                } else {
                    SpriteAnim_Play(s->obj.anim, 2, 0);
                }
            }
            if (Save_ReadSlotInfos(slots)) {
                self->obj410.flags |= 1;
                self->obj43C.flags |= 1;
                self->obj410.x = 0x5000;
                self->obj410.y = 0x9800;
                self->obj43C.x = 0xA800;
                self->obj43C.y = 0x9800;
            } else {
                self->obj410.flags |= 1;
                self->obj410.x = 0x8000;
                self->obj410.y = 0x9800;
            }
            for (i = 9; i < 39; i++) {
                s = &self->sprites[i];
                if (TitleScene_GetSubCharaId(self, i) == -1) {
                    s->visible = 0;
                    continue;
                }
                SpriteGfx_Release(g_SpriteGfxCache, 1, TitleScene_GetSubCharaId(self, i), 1);
                SpriteAnim_InitCharacter(TitleScene_GetSubCharaId(self, i), s->obj.anim, 1);
                if (i >= 24) {
                    s->obj.y = (((i - 24) / 3) * 32 + 0x28) << 8;
                    SpriteAnim_InitExtractedCharacter(TitleScene_GetSubCharaId(self, i), s->obj.anim, 2, 1);
                    SpriteAnim_Play(s->obj.anim, 2, 0);
                } else if (i >= 9) {
                    s->obj.y = (((i - 9) / 3) * 32 + 0x28) << 8;
                    SpriteAnim_InitExtractedCharacter(TitleScene_GetSubCharaId(self, i), s->obj.anim, 2, 1);
                    SpriteAnim_Play(s->obj.anim, 2, 0);
                }
            }
        }

        for (i = 9; i < 39; i++) {
            s = &self->sprites[i];
            if (i >= 24) {
                s->obj.x -= 0x110;
            } else if (i >= 9) {
                s->obj.x += 0x110;
            }
        }
        break;
    }
    case 3: {
        for (i = 0; i < 64; i++) {
            self->objs498[i].obj.x += self->objs498[i].vx;
            self->objs498[i].obj.y += self->objs498[i].vy;
            if (self->objs498[i].obj.y > 0xC800) {
                self->objs498[i].obj.x = (Rand_Range(0, 0x120) - 0xA0) << 8;
                self->objs498[i].obj.y = (Rand_UpTo(0x20) - 0x40) << 8;
                self->objs498[i].vx = Rand_Range(0x100, 0x180);
                self->objs498[i].vy = Rand_Range(0x80, 0x180);
            }
        }
        if (g_TouchFlags & 8) {
            if (!Save_ReadHeader()) {
                OSOwnerInfo info;
                OS_GetOwnerInfo(&info);
                switch (info.language) {
                case 1:
                    Title_LoadBgChar(self, 0, G2S_GetBG1CharPtr(), 0, 0);
                    Title_LoadBgScreen(self, 2, G2S_GetBG1ScrPtr());
                    break;
                case 2:
                    Title_LoadBgChar(self, 6, G2S_GetBG1CharPtr(), 0, 0);
                    Title_LoadBgScreen(self, 8, G2S_GetBG1ScrPtr());
                    break;
                case 3:
                    Title_LoadBgChar(self, 0xC, G2S_GetBG1CharPtr(), 0, 0);
                    Title_LoadBgScreen(self, 0xE, G2S_GetBG1ScrPtr());
                    break;
                case 4:
                    Title_LoadBgChar(self, 0x12, G2S_GetBG1CharPtr(), 0, 0);
                    Title_LoadBgScreen(self, 0x14, G2S_GetBG1ScrPtr());
                    break;
                case 5:
                    Title_LoadBgChar(self, 0x18, G2S_GetBG1CharPtr(), 0, 0);
                    Title_LoadBgScreen(self, 0x1A, G2S_GetBG1ScrPtr());
                    break;
                default:
                    Title_LoadBgChar(self, 0, G2S_GetBG1CharPtr(), 0, 0);
                    Title_LoadBgScreen(self, 2, G2S_GetBG1ScrPtr());
                    break;
                }
                *(vu16 *)0x0400100A &= ~3;
                self->unk3418 = 0;
                self->unk341A = 10;
                *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1F00) | (0x02 << 8);
                GXx_SetMasterBrightness_((vu16 *)0x0400006C, -16);
                Sound_StopAllSeqs(0);
            } else {
                Fade_Start(6, 1, 1);
                Fade_Start(6, 1, 0);
                if (self->obj43C.flags & 1) {
                    if (g_TouchX > 0x80) {
                        self->unk341A = 6;
                    } else {
                        self->unk341A = 5;
                    }
                } else {
                    self->unk341A = 5;
                }
            }
        }
        break;
    }
    case 4:
        if (!Fade_IsActive(1)) {
            Fade_Start(1, 1, 1);
            self->unk341A = 1;
        }
        break;
    case 5:
        if (!Fade_IsActive(1)) {
            GameData_InitNewGame(g_GameData);
            GameFlag_Set(0xF65);
            Scene_Change(2);
            return TRUE;
        }
        break;
    case 8:
        if (!Fade_IsActive(1)) {
            TitleScene_UpdateSlotScreen(self);
        }
        break;
    case 9:
        if (!Fade_IsActive(1)) {
            self->unk341A = 3;
        }
        break;
    case 6:
        if (!Fade_IsActive(1)) {
            SetEventFlag(0x367, true);
            self->unk341A = 7;
            GameFlag_Set(0xF66);
            GameFlag_Set(0x76A);
            Scene_Change(2);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x021306ac
int TitleScene_GetCharaId(TitleScene *self, int index) {
    switch (index) {
    case 0:
        return 0;
    case 1:
        return 0x60;
    case 2:
        return 0xA8;
    case 3:
        return 0xA7;
    case 4:
        return 0x6B;
    case 5:
        return 0xAD;
    case 6:
        return 0x54;
    case 7:
        return 0x9C;
    case 8:
        return 0xAC;
    case 18:
        return 0x35;
    case 19:
        return 0x36;
    case 24:
        return 0x34;
    }
    return -1;
}

// 0x02130784
int TitleScene_GetAnimalId(TitleScene *self, int index) {
    switch (index) {
    case 9:
        return 2;
    case 10:
        return 0;
    case 11:
        return 10;
    case 12:
        return 8;
    case 13:
        return 6;
    case 14:
        return 4;
    case 15:
        return 13;
    case 16:
        return 14;
    case 17:
        return 12;
    case 20:
        return 20;
    case 21:
        return 19;
    case 22:
        return 18;
    case 23:
        return 17;
    }
    return 40;
}

// 0x02130840
int TitleScene_GetSubCharaId(TitleScene *self, int index) {
    switch (index) {
    case 0:
        return 0;
    case 1:
        return 0x60;
    case 2:
        return 0xA8;
    case 3:
        return 0xA7;
    case 4:
        return 0x6B;
    case 5:
        return 0xAD;
    case 6:
        return 0x54;
    case 7:
        return 0x9C;
    case 8:
        return 0xAC;
    case 9:
        return CTRDG_IsAgbCartridge() ? 0x28 : 0x6;
    case 10:
        return CTRDG_IsAgbCartridge() ? 0x11 : 0x5;
    case 11:
        return 7;
    case 12:
        return CTRDG_IsAgbCartridge() ? 0x29 : 0x18;
    case 13:
        return CTRDG_IsAgbCartridge() ? 0x15 : 0x17;
    case 14:
        return 0x23;
    case 15:
        return CTRDG_IsAgbCartridge() ? 0x1A : 0xF;
    case 16:
        return CTRDG_IsAgbCartridge() ? 0x1F : 0x10;
    case 17:
        return 2;
    case 18:
        return CTRDG_IsAgbCartridge() ? 0x2A : 0xD;
    case 19:
        return 3;
    case 20:
        return 0x24;
    case 21:
        return CTRDG_IsAgbCartridge() ? 0x2C : 0x14;
    case 22:
        return CTRDG_IsAgbCartridge() ? 0x2B : 0x19;
    case 23:
        return 0x2D;
    case 24:
        return 0x27;
    case 25:
        return CTRDG_IsAgbCartridge() ? 0x21 : 0x1E;
    case 26:
        return 0x31;
    case 27:
        return 4;
    case 28:
        return CTRDG_IsAgbCartridge() ? 0x22 : 0x1B;
    case 29:
        return CTRDG_IsAgbCartridge() ? 0xC : 0x1C;
    case 30:
        return 0x26;
    case 31:
        return CTRDG_IsAgbCartridge() ? 0xB : 0x13;
    case 32:
        return 0x25;
    case 33:
        return 0xE;
    case 34:
        return CTRDG_IsAgbCartridge() ? 0x30 : 0x12;
    case 35:
        return 0x32;
    case 36:
        return 0x33;
    case 37:
        return CTRDG_IsAgbCartridge() ? 0x2E : 0x1D;
    case 38:
        return 0x16;
    }
    return -1;
}

// 0x02130ae0
void TitleScene_AddScreenEvent(TitleScene *self, int a1, int a2, int a3, u8 a4, u32 a5) {
    for (u8 i = 0; i < 3; i++) {
        if (self->events[i].isFree != 0) {
            self->events[i].isFree = 0;
            self->events[i].state = 0;
            self->events[i].counter = 0;
            self->events[i].channel = a4;
            self->events[i].unk4 = a5;
            self->events[i].unk10 = a1;
            self->events[i].unk8 = a2;
            self->events[i].unkC = a3;
            return;
        }
    }
}

// 0x02130b50
void TitleScene_UpdateScreenEvents(TitleScene *self) {
    for (u8 i = 0; i < 3; i++) {
        if (self->events[i].isFree != 0) {
            continue;
        }
        if (self->events[i].state == 0) {
            self->events[i].state = 1;
        } else if (self->events[i].state == 1) {
            if (SconMap_IsBusy(0xF) == 0) {
                SconMap_LoadStrip(self->events[i].channel, self->events[i].unk10, self->events[i].unkC, 3000);
                SconMap_WipeIn(self->events[i].channel, self->events[i].unk8, 0x40);
                self->events[i].state = 2;
            }
        } else if (self->events[i].state == 2) {
            if (SconMap_IsBusy(self->events[i].channel + 0x10) == 0) {
                SconMap_Grow(self->events[i].channel);
                self->events[i].state = 3;
            }
        } else if (self->events[i].state == 3) {
            if (SconMap_IsBusy(self->events[i].channel + 0x20) == 0) {
                SconMap_Slide(self->events[i].channel, 0xB8, 0x10);
                self->events[i].state = 4;
            }
        } else if (self->events[i].state == 4) {
            if (SconMap_IsBusy(self->events[i].channel + 0x30) == 0) {
                self->events[i].state = 5;
            }
        } else if (self->events[i].state == 5) {
            self->events[i].counter++;
            if (self->events[i].counter >= self->events[i].unk4) {
                SconMap_Slide(self->events[i].channel, 0xB8, 0x20);
                self->events[i].state = 6;
            }
        } else if (self->events[i].state == 6) {
            if (SconMap_IsBusy(self->events[i].channel + 0x30) == 0) {
                SconMap_Shrink(self->events[i].channel);
                self->events[i].state = 7;
            }
        } else if (self->events[i].state == 7) {
            if (SconMap_IsBusy(self->events[i].channel + 0x40) == 0) {
                SconMap_WipeOut(self->events[i].channel);
                self->events[i].state = 8;
            }
        } else if (self->events[i].state == 8) {
            if (SconMap_IsBusy(self->events[i].channel + 0x50) == 0) {
                self->events[i].state = 9;
            }
        } else if (self->events[i].state == 9) {
            self->events[i].isFree = 1;
        }
    }
}

// 0x02130d88
void TitleScene_UpdateLogo(TitleScene *self) {
    self->timer++;
    if (self->state == 0) {
        self->obj3B0.flags |= 1;
        if (g_GameData->language == 0) {
            self->obj3E4.flags |= 1;
        }
        self->obj468.flags |= 1;
        self->obj3B0.y = g_GameData->language == 0 ? 0x3D00 : 0x5600;
        self->state = 1;
    }
    if (self->timer > 60 && self->state == 1) {
        self->unk3418 = 0x10;
        Fade_Start(2, 1, 0);
    }
}

// 0x02130e48
void TitleScene_UpdateSlotScreen(TitleScene *self) {
    self->timer2++;
    if (self->state2 == 0) {
        u8 slots[0x50];
        G2x_SetBlendBrightness_((vu16 *)0x04000050, 0x11, 0);
        *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1F00) | (0x1D << 8);
        int i;
        TitleSprite *sprite = self->sprites;
        for (i = 0; i < 9; i++, sprite++) {
            sprite->visible = 1;
            if (i == 0) {
                SpriteAnim_Init(sprite->obj.anim, CharaGfx_Get(0));
                SpriteAnim_Play(sprite->obj.anim, 2, 0);
                sprite->obj.x = 0x8000;
                sprite->obj.y = 0x8200;
            } else {
                SpriteAnim_Play(sprite->obj.anim, 2, 0);
            }
        }
        self->sprites[1].obj.x = 0x8000;
        self->sprites[1].obj.y = 0x4000;
        self->sprites[2].obj.x = 0x7000;
        self->sprites[2].obj.y = 0x6000;
        self->sprites[3].obj.x = 0x9000;
        self->sprites[3].obj.y = 0x6000;
        self->sprites[4].obj.x = 0x8000;
        self->sprites[4].obj.y = 0x6000;
        self->sprites[5].obj.x = 0x6000;
        self->sprites[5].obj.y = 0x8000;
        self->sprites[6].obj.x = 0x7000;
        self->sprites[6].obj.y = 0x8000;
        self->sprites[7].obj.x = 0x9000;
        self->sprites[7].obj.y = 0x8000;
        self->sprites[8].obj.x = 0xA000;
        self->sprites[8].obj.y = 0x8000;
        TitleSprite *sprite2 = (TitleSprite *)self->sprites + 9;
        for (int j = 9; j < 39; sprite2++, j++) {
            if (TitleScene_GetSubCharaId(self, j) == -1) {
                sprite2->visible = 0;
                continue;
            }
            SpriteGfx_Release(g_SpriteGfxCache, 1, TitleScene_GetSubCharaId(self, j), 1);
            SpriteAnim_InitCharacter(TitleScene_GetSubCharaId(self, j), sprite2->obj.anim, 1);
            if (j >= 24) {
                sprite2->obj.x = ((j % 3) * 16 + 0xC0) << 8;
                sprite2->obj.y = (((j - 24) / 3) * 32 + 0x28) << 8;
                SpriteAnim_InitExtractedCharacter(TitleScene_GetSubCharaId(self, j), sprite2->obj.anim, 2, 1);
                SpriteAnim_Play(sprite2->obj.anim, 2, 0);
            } else if (j >= 9) {
                sprite2->obj.x = ((j % 3) * 16 + 0x20) << 8;
                sprite2->obj.y = (((j - 9) / 3) * 32 + 0x28) << 8;
                SpriteAnim_InitExtractedCharacter(TitleScene_GetSubCharaId(self, j), sprite2->obj.anim, 2, 1);
                SpriteAnim_Play(sprite2->obj.anim, 2, 0);
            }
        }
        if (Save_ReadSlotInfos(slots)) {
            self->obj410.flags |= 1;
            self->obj43C.flags |= 1;
            self->obj410.x = 0x5000;
            self->obj410.y = 0x9800;
            self->obj43C.x = 0xA800;
            self->obj43C.y = 0x9800;
        } else {
            self->obj410.flags |= 1;
            self->obj410.x = 0x8000;
            self->obj410.y = 0x9800;
        }
        self->state2 = 1;
    }
    if (self->timer2 > 60 && self->state2 == 1) {
        self->unk341A = 9;
        Fade_Start(2, 1, 1);
    }
}

// 0x02131194
TitleBuffer *_ZN2vt11TitleBufferD0Ev(TitleBuffer *self) {
    self->Destroy();
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Never called (dead-stripped at link): its constructions make mwcc emit the vtables without a
 * key function in this file [TH]. The TitleScene thunks (0x021311C8 D0, 0x021311D8 D1) are
 * compiler-generated at the end of the file.
 */
static void EmitVtables(void *p) {
    new (p) vt::TitleScene;
    new (p) ClosingFile;
    new (p) vt::HeapArrayU32;
    new (p) vt::ClosingFileB;
    new (p) vt::TitleBuffer;
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt10TitleSceneD1Ev(void);
void _ZN2vt10TitleSceneD0Ev(void);
void _ZN2vt10TitleScene7vfunc08Ev(void);
void _ZN2vt10TitleScene7vfunc0CEv(void);
void _ZN2vt5Scene7vfunc10Ev(void);
void _ZThn8_N2vt10TitleSceneD1Ev(void);
void _ZThn8_N2vt10TitleSceneD0Ev(void);
void _ZN8ScriptVM3RunEv(void);
void _ZN12ScriptRunner10CallNativeEi(void);
void _ZN12ScriptRunner6OnLoadEv(void);
void _ZN12ScriptRunner8OnUpdateEv(void);
void _ZN2vt11TitleBufferD1Ev(void);
void _ZN2vt11TitleBufferD0Ev(void);
void _ZN2vt12ClosingFileBD1Ev(void);
void _ZN2vt12ClosingFileBD0Ev(void);
void _ZN2vt12HeapArrayU32D1Ev(void);
void _ZN2vt12HeapArrayU32D0Ev(void);
void _ZN2vt12HeapArrayU325BeginEv(void);
void _ZNK2vt12HeapArrayU325BeginEv(void);
void _ZN2vt12HeapArrayU323EndEv(void);
void _ZNK2vt12HeapArrayU323EndEv(void);
void _ZNK2vt12HeapArrayU324SizeEv(void);
void _ZN2vt12HeapArrayU322AtEi(void);
void _ZNK2vt12HeapArrayU322AtEi(void);
void _ZNK2vt12HeapArrayU326OffsetEv(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
void _ZN2vt5SceneD1Ev(void);
void _ZN2vt5SceneD0Ev(void);
#pragma explicit_zero_data on
extern const TitleRect s_ZN2vt10TitleScene7vfunc08Ev_0[] = {
    { 0, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 4, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 3, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};
extern const TitleRect s_ZN2vt10TitleScene7vfunc08Ev_1[] = {
    {  24,  46, 123,  86 },
    { 138,  35, 232,  70 },
    { 138,  78, 232, 110 },
    {  16, 102, 123, 140 },
    { 138, 118, 240, 154 },
    { 100, 100, 123, 120 },
    { 128, 100, 158, 120 },
    {   6,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   3,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   5,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   4,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   2,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
};
u32 data_0218cbb8[] = {
    0xffff0000, 0x00000002, 0x00000004, 0x00000000,
};
/* then the compiler vtables (_ZTVN2vt10TitleSceneE .. _ZTVN2vt5SceneE, 0x0218CBC8..0x0218CC80) */
char s_Path_ZN2vt10TitleScene7vfunc08Ev_0[] = "/message/itemmsgE.bin";
char s_Path_ZN2vt10TitleScene7vfunc08Ev_1[] = "/message/itemmsgF.bin";
char s_Path_ZN2vt10TitleScene7vfunc08Ev_2[] = "/message/itemmsgG.bin";
char s_Path_ZN2vt10TitleScene7vfunc08Ev_3[] = "/message/itemmsgI.bin";
char s_Path_ZN2vt10TitleScene7vfunc08Ev_4[] = "/message/itemmsgS.bin";
char s_Path_ZN2vt10TitleScene7vfunc08Ev_5[] = "/message/itemmsgeE.bin";
char s_Path_Title_LoadBgChar_0[] = "/title/title.bin";
char s_Path_TitleScene_UpdateSequence_0[] = "/message/itemmsg.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
