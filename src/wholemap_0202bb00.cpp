/*
 * State 3: the whole map (pause-menu tab screen, see game/WholeMap.h). Shows the season's
 * map picture (/console/wholemap..., s_WholeMap_Construct_0) with event-dependent marks, a marker at
 * the player's position, and warps to a touched area.
 */

#include "game/WholeMap.h"
#include "game/File.h"
#include "game/file_stream.h"
#include "game/GameClock.h"
#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/TouchRect.h"
#include "game/ScriptVM.h"
#include "game/U16Buf.h"

/*
 * The file owns its data [T2]. Vtable shadows (U16BUF_SHADOW, game/U16Buf.h) of the two mark
 * buffers U16Buf<9> (3x3) and U16Buf<6> (2x3), so that the compiler emits their vtables and the
 * this-adjusting thunks 0x0202D508..0x0202D538 (thunks in class definition order: U16Buf9
 * first; vtables in reverse order: U16Buf6 first). Key functions Ptr(int) 0x0202D454 /
 * 0x0202D4C4. Data layout: .data = s_WholeMap_Construct_0 + the two compiler vtables; wm_data2 =
 * 0x0217A638..0x0217A854 (vtable copies); then the strings (own sections).
 */
#pragma define_section wm_data2 ".data" ".bss" abs32 RW

typedef Array<u16, 9> ArrayU16_9;
typedef Array<u16, 6> ArrayU16_6;
namespace vt {
U16BUF_SHADOW(U16Buf9, ArrayU16_9)
U16BUF_SHADOW(U16Buf6, ArrayU16_6)
}  // namespace vt

/* Static data of this file (s_WholeMap_Construct_0). */
struct WholeMapData {
    u8 unk0[8];
    const char *path;  /* 0x08: map graphics (four seasons of 0x66C0 bytes) */
    u8 unkC[8];
    u16 rectX;         /* 0x14: touch rectangle outside the areas */
    u16 rectY;         /* 0x16 */
    u16 rectW;         /* 0x18 */
    u16 rectH;         /* 0x1A */
    /*
     * Not data of this object (a vtable follows at 0x1C), but the declared size steers mwcc's
     * scheduling of the field-wise rectangle copy in WholeMap_Update: only 2 * 0x14 + 4 = 0x2C
     * gives the ROM's order (see "Cleanup W idioms" in docs/MATCHING.md).
     */
    u8 unk1C[0x10];
};

#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100A)
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100C)

/* NitroSDK G2S_* inlines (sub-screen BG control). */
static inline void G2S_SetBG1Control(int screenSize, int colorMode, int screenBase, int charBase, int bgExtPltt) {
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) |
                          (charBase << 2) | (bgExtPltt << 13));
}
static inline void G2S_SetBG2ControlText(int screenSize, int colorMode, int screenBase, int charBase) {
    REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) |
                          (charBase << 2));
}
static inline void G2S_SetBG1Priority(int priority) {
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | (priority << 0));
}
static inline void G2S_SetBG2Priority(int priority) {
    REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & ~3) | (priority << 0));
}

/*
 * FileObj (game/File.h) opened by its constructor: one inline constructor (vptr, Init, Open by
 * path) - a FileObj-derived class with an Open in its own constructor schedules differently.
 */
struct PathFile {
    void *vtable;    /* 0x00: vtbl_ClosingFile */
    u8 fsFile[0x48]; /* 0x04 */

    PathFile(const char *path) {
        vtable = vtbl_ClosingFile;
        FileObj_Init(File());
        FileObj_Open(File(), path);
    }
    ~PathFile() {
        vtable = vtbl_ClosingFile;
        FileObj_Close(File());
    }
    FileObj *File() { return (FileObj *)this; }
};

/*
 * Inline constructor of a 32x24 screen member (SizeBase ctor, intermediate vptr, Array<u16, 768>
 * ctor, final vptrs; primary vptr stores through the owner as in MENU_BUTTON_CONSTRUCT).
 */
#undef SCREEN_CONSTRUCT  /* game/U16Buf.h has the U16Buf<768> version */
#define SCREEN_CONSTRUCT(member)                   \
    do {                                           \
        ArrU16Buf<768> *p_ = &(member);            \
        SizeBase_Construct(p_, 0x20, 0x18);             \
        *(void **)&(member) = vtbl_LocalU16Buffer;       \
        ArrayU16x768_Construct(p_->arr);                    \
        *(void **)&(member) = (_ZTVN2vt9U16Buf768E + 0x8);       \
        *(void **)p_->arr = (_ZTVN2vt9U16Buf768E + 0x2c);         \
    } while (0)

/* Entry (x, y) of a u16 buffer member (width read through the owner). */
#define BUF_AT(buf, x, y) ((buf).Buf()->At((x) + (y) * ((int *)(buf).base)[1]))

/* Inline constructor of a local ArrU16Buf<N> (w x h). */
#define LOCAL_BUF_CONSTRUCT(obj, w, h, ctor, vt, avt) \
    do {                                              \
        void *p_ = &(obj);                            \
        SizeBase_Construct(p_, w, h);                      \
        *(void **)(obj).base = vtbl_LocalU16Buffer;         \
        ctor((obj).arr);                              \
        *(void **)p_ = vt;                            \
        *(void **)((u8 *)p_ + 0xC) = avt;             \
    } while (0)

extern "C" {
void _ZNK8TimeBase16GetFestivalTodayEv(void);

extern const WholeMapArea s_WholeMapAreas[WHOLEMAP_NUM_AREAS];
extern const WholeMapPoint s_WholeMapPoints[WHOLEMAP_NUM_POINTS];
extern char vtbl_TouchRect[];
extern char vtbl_ClosingFile[];
extern char vtbl_StateMsg[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_LocalU16Buffer[];
extern WholeMapData s_WholeMap_Construct_0;
extern char _ZTVN2vt7U16Buf6E[];
extern char _ZTVN2vt7U16Buf9E[];
extern char vtbl_WholeMap[];
extern char vtbl_ArrayU16x6[];
extern char vtbl_ArrayU16x9[];
extern char s_Txt_WholeMap_Update_0[];
extern char s_Txt_WholeMap_Update_1[];
extern char s_Txt_WholeMap_Update_2[];
extern char s_Txt_WholeMap_Update_3[];
extern char s_Txt_WholeMap_Update_4[];
extern char s_Txt_WholeMap_Update_5[];
extern char s_Txt_WholeMap_Update_6[];
extern char s_Txt_WholeMap_Update_7[];
extern char s_Txt_WholeMap_Update_8[];
extern char s_Txt_WholeMap_Update_9[];
extern char s_Txt_WholeMap_Update_10[];
extern char s_Txt_WholeMap_Update_11[];
extern char s_Txt_WholeMap_Update_12[];
extern char s_Txt_WholeMap_Update_13[];
extern char s_Txt_WholeMap_Update_14[];
extern char s_Txt_WholeMap_Update_15[];
extern char s_Txt_WholeMap_Update_16[];
extern char s_Txt_WholeMap_Update_17[];
extern char s_Txt_WholeMap_Update_18[];
extern char s_Txt_WholeMap_Update_19[];
extern char s_Txt_WholeMap_Update_20[];
extern char s_Txt_WholeMap_Update_21[];
extern char s_Txt_WholeMap_Update_22[];
extern char s_Txt_WholeMap_Update_23[];
extern char s_Txt_WholeMap_Update_24[];
extern char vtbl_ClockVar[];
extern u16 s_BuildPlacement_Construct_FR[0x300];   /* BG1 screen of the map */
extern u16 s_WholeMap_Construct_1[0x300];   /* BG2 screen */
extern u16 s_WholeMap_Construct_2;          /* empty BG2 entry (hides a mark) */
extern u16 s_WholeMap_Construct_3[9];       /* 3x3 mark */
extern u16 s_WholeMap_Construct_4;          /* BG2 entry */
extern u16 s_WholeMap_Construct_5[6];       /* 2x3 mark */
extern GameData *g_GameData;
extern volatile u8 g_TouchFlags;   /* touch flags (bit 3: new touch) */
extern u16 g_TouchY;           /* touch y */
extern u16 g_TouchX;           /* touch x */
extern char g_SpriteMgr[];
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void *SizeBase_Construct(void *self, int width, int height);
void *ArrayU16x768_Construct(void *self);
void ScreenBuf_Blit(void *dst, void *src, int x, int y);
int MenuTabState_Update(MenuTabState *self, void *scene);
void MenuTabState_Draw(MenuTabState *self, void *scene);
void MenuTabState_Load(MenuTabState *self);
void MenuTabState_PostVBlank(MenuTabState *self, void *scene);
void *_ZN2vt7U16Buf6D1Ev(void *self);
void *_ZN2vt7U16Buf9D1Ev(void *self);
void WholeMap_PlaceMarker(WholeMapState *self, void *scene);
void *_ZN2vt7U16Buf6D0Ev(void *self);
void *_ZN2vt7U16Buf9D0Ev(void *self);
void *ArrayU16x9_Construct(void *self);
void *ArrayU16x6_Construct(void *self);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
BOOL _Z12GetEventFlagj(u32 flag);
BOOL Child_Exists(void);
Item *Player_GetAccessory(void);
BOOL Map_IsIndoors(int map);
BOOL Weather_IsTodayCalm(void);
void Fade_Start(int a0, int a1, int a2);
void *_Znwm(u32 size);
void Pal_LoadBg(const void *src, u32 a1, u32 a2, u32 a3);
int Sound_PlaySeq(int se, int a1);
void Sound_SetTrackPitch(int a0, int a1);
void FarmAnimal_ListClearFlag82(void *a0);
Entity *FieldScene_GetEntity(void *scene, int which);
void SpriteMgr_Add(void *, int, int, void *, int);
void ScriptMgr_RunScript(void *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
BOOL ScriptRunner_IsRunning(void *self);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

/* Constructor: loads the season's map graphics and builds the BG1/BG2 screens. */
// 0x0202bb00
WholeMapState *WholeMap_Construct(WholeMapState *self, StateMachine *owner) {
    MenuTabState_Construct(self, owner, 3, 0);
    self->vtable = vtbl_WholeMap;
    self->selected = -1;
    UiIconSprite_Construct(&self->marker);
    SCREEN_CONSTRUCT(self->bg1);
    SCREEN_CONSTRUCT(self->bg2);
    G2S_SetBG1Control(0, 0, 2, 2, 0);
    G2S_SetBG2ControlText(0, 0, 4, 2);
    G2S_SetBG1Priority(2);
    G2S_SetBG2Priority(1);
    PathFile file(s_WholeMap_Construct_0.path);
    /* the four seasons' graphics (0x6600 bytes characters + 0xC0 bytes palette each) */
    u8 *buf = (u8 *)_Znwm(0x66C0);
    FileObj_Seek(file.File(), GameClockObj()->GetSeason() * 0x66C0, 0);
    file.File()->Read(0x66C0, buf);
    DC_FlushRange(buf, 0x6600);
    GXS_LoadBG1Char(buf, 0, 0x6600);
    DC_FlushRange(buf + 0x6600, 0xC0);
    Pal_LoadBg(buf + 0x6600, 0x80, 0xC0, 0);
    _ZdlPv(buf);
    u32 size = self->bg1.Arr()->Size() * 2;
    MIi_CpuCopyFast(s_BuildPlacement_Construct_FR, &self->bg1.Arr()->At(0), size);
    size = self->bg2.Arr()->Size() * 2;
    MIi_CpuCopyFast(s_WholeMap_Construct_1, &self->bg2.Arr()->At(0), size);
    if (!_Z12GetEventFlagj(0x283)) {
        BUF_AT(self->bg2, 0x17, 1) = s_WholeMap_Construct_2;
    }
    if (!_Z12GetEventFlagj(0x284)) {
        BUF_AT(self->bg2, 0x1A, 1) = s_WholeMap_Construct_2;
    }
    if (Child_Exists()) {
        ArrU16Buf<9> mark;
        LOCAL_BUF_CONSTRUCT(mark, 3, 3, ArrayU16x9_Construct, (_ZTVN2vt7U16Buf9E + 0x8), (_ZTVN2vt7U16Buf9E + 0x2c));
        size = mark.Arr()->Size() * 2;
        MI_CpuCopy8(s_WholeMap_Construct_3, &mark.Arr()->At(0), size);
        ScreenBuf_Blit(&self->bg2, &mark, 0x1C, 0xF);
        IArrayU16_DtorBody(mark.arr);
        SizeBase_Dtor(mark.base);
    }
    BUF_AT(self->bg2, 0x19, 0xF) = s_WholeMap_Construct_4;
    if (_Z12GetEventFlagj(0x282)) {
        ArrU16Buf<6> mark;
        LOCAL_BUF_CONSTRUCT(mark, 2, 3, ArrayU16x6_Construct, (_ZTVN2vt7U16Buf6E + 0x8), (_ZTVN2vt7U16Buf6E + 0x2c));
        size = mark.Arr()->Size() * 2;
        MI_CpuCopy8(s_WholeMap_Construct_5, &mark.Arr()->At(0), size);
        ScreenBuf_Blit(&self->bg2, &mark, 0x14, 1);
        IArrayU16_DtorBody(mark.arr);
        SizeBase_Dtor(mark.base);
    }
    if (_Z12GetEventFlagj(0xDB)) {
        ArrU16Buf<6> mark;
        LOCAL_BUF_CONSTRUCT(mark, 2, 3, ArrayU16x6_Construct, (_ZTVN2vt7U16Buf6E + 0x8), (_ZTVN2vt7U16Buf6E + 0x2c));
        size = mark.Arr()->Size() * 2;
        MI_CpuCopy8(s_WholeMap_Construct_5, &mark.Arr()->At(0), size);
        ScreenBuf_Blit(&self->bg2, &mark, 0x1D, 0xC);
        IArrayU16_DtorBody(mark.arr);
        SizeBase_Dtor(mark.base);
    }
    ScreenBuf_Load(&self->bg1, GXS_LoadBG1Scr, 0);
    ScreenBuf_Load(&self->bg2, GXS_LoadBG2Scr, 0);
    Icon_Load256(&self->marker, 0, 0x18, 0, 0);
    self->marker.pos.unkC = 1;
    self->marker.SetPos(0x8000, 0x6000);
    UiPos_SetVisible(&self->marker.pos, 0);
    Fade_Start(1, 1, 0);
    return self;
}

/* ArrU16Buf<6> D1 (vtable _ZTVN2vt7U16Buf6E) */
// 0x0202c0c4
void *_ZN2vt7U16Buf6D1Ev(void *self) {
    ArrU16Buf<6> *buf = (ArrU16Buf<6> *)self;
    IArrayU16_DtorBody(buf->arr);
    SizeBase_Dtor(buf->base);
    return self;
}

/* ArrU16Buf<9> D1 (vtable _ZTVN2vt7U16Buf9E) */
// 0x0202c0e4
void *_ZN2vt7U16Buf9D1Ev(void *self) {
    ArrU16Buf<9> *buf = (ArrU16Buf<9> *)self;
    IArrayU16_DtorBody(buf->arr);
    SizeBase_Dtor(buf->base);
    return self;
}

/* D1 */
// 0x0202c104
WholeMapState *WholeMap_Dtor(WholeMapState *self) {
    IArrayU16_DtorBody(self->bg2.arr);
    SizeBase_Dtor(self->bg2.base);
    IArrayU16_DtorBody(self->bg1.arr);
    SizeBase_Dtor(self->bg1.base);
    MenuTabState_DtorBody(self);
    return self;
}

/* D0 */
// 0x0202c148
WholeMapState *WholeMap_Delete(WholeMapState *self) {
    IArrayU16_DtorBody(self->bg2.arr);
    SizeBase_Dtor(self->bg2.base);
    IArrayU16_DtorBody(self->bg1.arr);
    SizeBase_Dtor(self->bg1.base);
    MenuTabState_DtorBody(self);
    _ZdlPv(self);
    return self;
}

struct WholeMapStats {
    u8 unk0[3];
    u8 unk3;       /* 0x03 */
    u8 unk4[0x19];
    u8 unk1D;      /* 0x1D */
};

/* The player entity of the scene (scene+0x5C4, FieldScene_GetEntity(scene, 0)). */
class WholeMapPlayer : public Entity {
public:
    u8 unk40[0x1DC - 0x40];        /* 0x040 (Entity is 0x40 bytes) */
    WholeMapStats *stats;          /* 0x1DC (scene+0x7A0) */
    u8 unk1E0[0xC];
    void *unk1EC;                  /* 0x1EC (scene+0x7B0) */
    u8 unk1F0[0x645 - 0x1F0];
    u8 unk645;                     /* 0x645 (scene+0xC09) */
};

struct WholeMapScene {
    u8 unk0[8];
    ScriptRunner runner;           /* 0x008: context (0x368) != 0 = busy */
    u8 unk38C[0x5C4 - 0x38C];
    WholeMapPlayer player;         /* 0x5C4 */
};

/* SE 0xD9 and a message in the current language (2 F, 3 G, 4 I, 5 S, 1 E). */
#define WM_REFUSE(t2, t3, t4, t5, t1)                                \
    do {                                                             \
        Sound_PlaySeq(0xd9, 2);                                      \
        if (g_GameData->language == 2) {                          \
            StateMachine_PostText(self->owner, t2, 2, 1, 1);         \
        } else if (g_GameData->language == 3) {                   \
            StateMachine_PostText(self->owner, t3, 2, 1, 1);         \
        } else if (g_GameData->language == 4) {                   \
            StateMachine_PostText(self->owner, t4, 2, 1, 1);         \
        } else if (g_GameData->language == 5) {                   \
            StateMachine_PostText(self->owner, t5, 2, 1, 1);         \
        } else if (g_GameData->language == 1) {                   \
            StateMachine_PostText(self->owner, t1, 2, 1, 1);         \
        }                                                            \
    } while (0)

/*
 * Update: touching an area (s_WholeMapAreas) with accessory 0x125 equipped warps there
 * (ScriptMgr_RunScript 0x442) unless one of the checks fails (scene busy, inside, posture,
 * weather, festival day on map 4: SE 0xD9 + message in 5 languages); without it the area is
 * selected (SE 0x6D, state change in WholeMap_ChangeState). The touch rectangle after the loop only
 * schedules like the ROM with WholeMapData declared 0x2C bytes long (see its definition).
 */
// 0x0202c194
int WholeMap_Update(WholeMapState *self, WholeMapScene *scene) {
    int ret = MenuTabState_Update(self, scene);
    if (ret == 0 && !Fade_IsActive(0) && !ScriptRunner_IsRunning(&scene->runner) && (g_TouchFlags & 8)) {
        for (u32 i = 0; i < WHOLEMAP_NUM_AREAS; i++) {
            const WholeMapArea *a = &s_WholeMapAreas[i];
            if (TouchRect(a->x + 0x20, a->y, a->w, a->h).Contains(g_TouchX, g_TouchY)) {
                if (Player_GetAccessory()->id == 0x125) {
                    if (scene->runner.context == 0) {
                        WholeMapPlayer *p = &scene->player;
                        if (!Map_IsIndoors(p->GetMap())) {
                            if (!p->unk645) {
                                if (Weather_IsTodayCalm()) {
                                    if (a->map == 4) {
                                        int f = GameClockObj()->GetFestivalToday();
                                        if (f == 0 || f == 2 || f == 3 || f == 4 || f == 5 || f == 6 || f == 7 ||
                                            f == 8 || f == 9 || f == 0xd) {
                                            WM_REFUSE(s_Txt_WholeMap_Update_0, s_Txt_WholeMap_Update_1, s_Txt_WholeMap_Update_2, s_Txt_WholeMap_Update_3,
                                                      s_Txt_WholeMap_Update_4);
                                            return 1;
                                        }
                                    }
                                    FarmAnimal_ListClearFlag82(p->unk1EC);
                                    ScriptMgr_RunScript(&scene->runner, 0x442, a->map, a->warpX, a->warpY, 0, 0, 0, 0);
                                    WholeMapStats *s = scene->player.stats;
                                    if (s->unk1D / 5 * 4 <= s->unk3) {
                                        Sound_SetTrackPitch(0, -0x20);
                                    }
                                    return 1;
                                } else {
                                    WM_REFUSE(s_Txt_WholeMap_Update_5, s_Txt_WholeMap_Update_6, s_Txt_WholeMap_Update_7, s_Txt_WholeMap_Update_8,
                                              s_Txt_WholeMap_Update_9);
                                    return 1;
                                }
                            } else {
                                WM_REFUSE(s_Txt_WholeMap_Update_10, s_Txt_WholeMap_Update_11, s_Txt_WholeMap_Update_12, s_Txt_WholeMap_Update_13, s_Txt_WholeMap_Update_14);
                                return 1;
                            }
                        } else {
                            WM_REFUSE(s_Txt_WholeMap_Update_15, s_Txt_WholeMap_Update_16, s_Txt_WholeMap_Update_17, s_Txt_WholeMap_Update_18, s_Txt_WholeMap_Update_19);
                            return 1;
                        }
                    } else {
                        WM_REFUSE(s_Txt_WholeMap_Update_20, s_Txt_WholeMap_Update_21, s_Txt_WholeMap_Update_22, s_Txt_WholeMap_Update_23, s_Txt_WholeMap_Update_24);
                        return 1;
                    }
                } else if (scene->runner.context == 0) {
                    Sound_PlaySeq(0x6d, 2);
                    self->selected = i;
                    Fade_Start(6, 1, 0);
                    return 1;
                }
            }
        }
        if (TouchRect(s_WholeMap_Construct_0.rectX, s_WholeMap_Construct_0.rectY, s_WholeMap_Construct_0.rectW, s_WholeMap_Construct_0.rectH)
                .Contains(g_TouchX, g_TouchY)) {
            Sound_PlaySeq(0x66, 2);
            return 1;
        }
    }
    return ret;
}

/*
 * Places the marker at the player's position: the map's point (s_WholeMapPoints), else the
 * centre of the area containing the player (s_WholeMapAreas); hidden if there is none.
 * The ROM keeps `mapX * 8` in a register for the subtraction only with the bound written first
 * (`a->mapX * 8 <= x`; `x >= a->mapX * 8` folds the shift into both uses). y is a named variable (an
 * if/else with two statements in one arm instead of the GetTileY ternary) and the area counter is
 * declared before it, which gives the colouring order i r0 / y r1 / record r2 (regalloc.md [RA], [VX]).
 * The centre uses an unsigned shift (`lsr #1`).
 */
// 0x0202d0c8
void WholeMap_PlaceMarker(WholeMapState *self, void *scene) {
    WholeMapPlayer *p = (WholeMapPlayer *)FieldScene_GetEntity(scene, 0);
    int map = p->GetMap();
    for (u32 i = 0; i < WHOLEMAP_NUM_POINTS; i++) {
        const WholeMapPoint *pt = &s_WholeMapPoints[i];
        if (map == pt->map) {
            self->marker.SetPos(pt->x << 8, pt->y << 8);
            self->marker.SetVisible(1);
            return;
        }
    }
    int x = p->GetTileX();
    u32 i;
    int y;
    if (p->hasOwnPos) {
        y = p->y;
        y >>= 8;
    } else {
        y = Entity_GetPosConst(p)->y;
    }
    for (i = 0; i < WHOLEMAP_NUM_AREAS; i++) {
        const WholeMapArea *a = &s_WholeMapAreas[i];
        if (a->map == map && a->mapX * 8 <= x && x - a->mapX * 8 < a->mapW * 8 && a->mapY * 8 <= y &&
            y - a->mapY * 8 < a->mapH * 8) {
            self->marker.SetPos((a->x + ((u32)a->w >> 1) + 0x20) << 8, (a->y + ((u32)a->h >> 1)) << 8);
            self->marker.SetVisible(1);
            return;
        }
    }
    self->marker.SetVisible(0);
}
/* Draw: base screen, then the player marker. */
// 0x0202d250
void WholeMap_Draw(WholeMapState *self, void *scene) {
    MenuTabState_Draw(self, scene);
    WholeMap_PlaceMarker(self, scene);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->marker.pos, 1);
}

// 0x0202d294
void WholeMap_Load(WholeMapState *self) {
    MenuTabState_Load(self);
}

/* Warps to the touched area (state 4 with the area's map), else the base behaviour. */
// 0x0202d2a0
void WholeMap_ChangeState(WholeMapState *self, void *scene) {
    if (!Fade_IsActive(0)) {
        int sel = self->selected;
        if (sel != -1) {
            const WholeMapArea *a = &s_WholeMapAreas[sel];
            StateArg arg;
            arg.unk0 = 3;
            arg.sub.unk0 = a->map;
            StateMachine_ChangeState(self->owner, 4, &arg, (int)scene);
            return;
        }
    }
    MenuTabState_PostVBlank(self, scene);
}

/* ArrU16Buf<6> D0 */
// 0x0202d320
void *_ZN2vt7U16Buf6D0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

/* ArrU16Buf<9> D0 */
// 0x0202d334
void *_ZN2vt7U16Buf9D0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

// 0x0202d348
template <> int Array<u16, 9>::Offset() const { return 0; }

// 0x0202d350
template <> const u16 &Array<u16, 9>::At(int i) const { return m[i]; }

// 0x0202d35c
template <> u16 &Array<u16, 9>::At(int i) { return m[i]; }

// 0x0202d368
template <> int Array<u16, 9>::Size() const { return 9; }

// 0x0202d370
template <> const u16 *Array<u16, 9>::End() const { return m + 9; }

// 0x0202d378
template <> u16 *Array<u16, 9>::End() { return m + 9; }

// 0x0202d380
template <> const u16 *Array<u16, 9>::Begin() const { return m; }

// 0x0202d388
template <> u16 *Array<u16, 9>::Begin() { return m; }

extern "C" {

/* Array<u16, 9> constructor */
// 0x0202d390
void *ArrayU16x9_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x9;
    return self;
}

}  // extern "C"

// 0x0202d3a0
template <> int Array<u16, 6>::Offset() const { return 0; }

// 0x0202d3a8
template <> const u16 &Array<u16, 6>::At(int i) const { return m[i]; }

// 0x0202d3b4
template <> u16 &Array<u16, 6>::At(int i) { return m[i]; }

// 0x0202d3c0
template <> int Array<u16, 6>::Size() const { return 6; }

// 0x0202d3c8
template <> const u16 *Array<u16, 6>::End() const { return m + 6; }

// 0x0202d3d0
template <> u16 *Array<u16, 6>::End() { return m + 6; }

// 0x0202d3d8
template <> const u16 *Array<u16, 6>::Begin() const { return m; }

// 0x0202d3e0
template <> u16 *Array<u16, 6>::Begin() { return m; }

extern "C" {

/* Array<u16, 6> constructor */
// 0x0202d3e8
void *ArrayU16x6_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x6;
    return self;
}

/* ArrU16Buf<9> (vtable _ZTVN2vt7U16Buf9E): ByteSize */
// 0x0202d3f8
int _ZNK2vt7U16Buf98ByteSizeEv(ArrU16Buf<9> *self) {
    return self->Arr()->Size() * 2;
}

/* ArrU16Buf<9>: Data() const */
// 0x0202d410
const u16 *_ZNK2vt7U16Buf94DataEv(ArrU16Buf<9> *self) {
    return &((const IArray<u16> *)self->Arr())->At(0);
}

/* ArrU16Buf<9>: Data() */
// 0x0202d428
u16 *_ZN2vt7U16Buf94DataEv(ArrU16Buf<9> *self) {
    return &self->Arr()->At(0);
}

/* ArrU16Buf<9>: At(i) const */
// 0x0202d440
const u16 *_ZNK2vt7U16Buf93PtrEi(ArrU16Buf<9> *self, int i) {
    return &((const IArray<u16> *)self->Arr())->At(i);
}

}  // extern "C"

/* ArrU16Buf<9>: At(i). Key function: emits the vtable and the thunks [T2]. */
// 0x0202d454
u16 *vt::U16Buf9::Ptr(int i) {
    ::ArrU16Buf<9> *self = (::ArrU16Buf<9> *)this;
    return &self->Arr()->At(i);
}

extern "C" {

/* ArrU16Buf<6> (vtable _ZTVN2vt7U16Buf6E): ByteSize */
// 0x0202d468
int _ZNK2vt7U16Buf68ByteSizeEv(ArrU16Buf<6> *self) {
    return self->Arr()->Size() * 2;
}

/* ArrU16Buf<6>: Data() const */
// 0x0202d480
const u16 *_ZNK2vt7U16Buf64DataEv(ArrU16Buf<6> *self) {
    return &((const IArray<u16> *)self->Arr())->At(0);
}

/* ArrU16Buf<6>: Data() */
// 0x0202d498
u16 *_ZN2vt7U16Buf64DataEv(ArrU16Buf<6> *self) {
    return &self->Arr()->At(0);
}

/* ArrU16Buf<6>: At(i) const */
// 0x0202d4b0
const u16 *_ZNK2vt7U16Buf63PtrEi(ArrU16Buf<6> *self, int i) {
    return &((const IArray<u16> *)self->Arr())->At(i);
}

}  // extern "C"

/* ArrU16Buf<6>: At(i). Key function: emits the vtable and the thunks [T2]. */
// 0x0202d4c4
u16 *vt::U16Buf6::Ptr(int i) {
    ::ArrU16Buf<6> *self = (::ArrU16Buf<6> *)this;
    return &self->Arr()->At(i);
}

extern "C" {

/* Array<u16, 6> D1 (vtable vtbl_ArrayU16x6) */
// 0x0202d4d8
void *ArrayU16x6_Dtor(void *self) {
    return self;
}

/* Array<u16, 6> D0 */
// 0x0202d4dc
void *ArrayU16x6_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 9> D1 (vtable vtbl_ArrayU16x9) */
// 0x0202d4f0
void *ArrayU16x9_Dtor(void *self) {
    return self;
}

/* Array<u16, 9> D0 */
// 0x0202d4f4
void *ArrayU16x9_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* 0x0202D508..0x0202D548: the this-adjusting thunks of the shadows (compiler-generated). */

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void TouchRect_Dtor(void);
void TouchRect_DeletingDtor(void);
void _ZN5ArrayItLi6EE5BeginEv(void);
void _ZNK5ArrayItLi6EE5BeginEv(void);
void _ZN5ArrayItLi6EE3EndEv(void);
void _ZNK5ArrayItLi6EE3EndEv(void);
void _ZNK5ArrayItLi6EE4SizeEv(void);
void _ZN5ArrayItLi6EE2AtEi(void);
void _ZNK5ArrayItLi6EE2AtEi(void);
void _ZNK5ArrayItLi6EE6OffsetEv(void);
void _ZN5ArrayItLi9EE5BeginEv(void);
void _ZNK5ArrayItLi9EE5BeginEv(void);
void _ZN5ArrayItLi9EE3EndEv(void);
void _ZNK5ArrayItLi9EE3EndEv(void);
void _ZNK5ArrayItLi9EE4SizeEv(void);
void _ZN5ArrayItLi9EE2AtEi(void);
void _ZNK5ArrayItLi9EE2AtEi(void);
void _ZNK5ArrayItLi9EE6OffsetEv(void);
void WholeMap_Dtor(void);
void WholeMap_Delete(void);
void WholeMap_Update(void);
void WholeMap_Draw(void);
void State_DefaultDrawMain(void);
void WholeMap_Load(void);
void WholeMap_ChangeState(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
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
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void BufRectSrc_Dtor(void);
void BufRectSrc_DeletingDtor(void);
void BufRect_Index(void);
void BufRectDst_Dtor(void);
void BufRectDst_DeletingDtor(void);
void ArrayU16x6_Dtor(void);
void ArrayU16x6_DeletingDtor(void);
void ArrayU16x9_Dtor(void);
void ArrayU16x9_DeletingDtor(void);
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
extern char vtbl_CookResult[];
extern char s_ArrayU16x9_DeletingDtor_1[];
extern char s_ArrayU16x9_DeletingDtor_2[];
extern char s_ArrayU16x9_DeletingDtor_0[];
extern char s_Path_ArrayU16x9_DeletingDtor_0[];
#pragma explicit_zero_data on
extern void *const s_WholeMapAreas[] = {
    (void *)0x150b0000, (void *)0x1f1b0000, (void *)0x880048,
    NULL, (void *)0x1520000c, (void *)0x1f33001c,
    (void *)0xc80100, NULL, (void *)0x172c1600,
    (void *)0x324e1f00, (void *)0x1880100, NULL,
    (void *)0x171d002c, (void *)0x28310000, (void *)0x400130,
    (void *)0x1, (void *)0x171c0049, (void *)0x282f0031,
    (void *)0x400210, (void *)0x1, (void *)0x150d172c,
    (void *)0x26152800, (void *)0x24000c0, (void *)0x1,
    (void *)0x15091739, (void *)0x26102815, (void *)vtbl_CookResult,
    (void *)0x1, (void *)0x15121742, (void *)0x261e2825,
    (void *)s_ArrayU16x9_DeletingDtor_1, (void *)0x1, (void *)0x15111754,
    (void *)0x261d2843, (void *)s_ArrayU16x9_DeletingDtor_2, (void *)0x1,
    (void *)0x19202d00, (void *)0x24310000, (void *)0x780100,
    (void *)0x2, (void *)0x193b2d20, (void *)0x24570031,
    (void *)0xe80290, (void *)0x2, (void *)0x19214600,
    (void *)0x24321f00, (void *)0x1d00108, (void *)0x2,
    (void *)0x191c4621, (void *)0x282c1f32, (void *)0x1c00290,
    (void *)0x2, (void *)0x191e463d, (void *)0x242e1f5e,
    (void *)0x1e803e8, (void *)0x2, (void *)0x32202d5b,
    (void *)0x483c0088, (void *)0x138050c, (void *)0x2,
    (void *)0x1e345f00, (void *)0x2b500000, (void *)0x9000dc,
    (void *)0x3, (void *)0x1d2a5f34, (void *)0x2a400050,
    (void *)0x880358, (void *)0x3, (void *)0x19217d00,
    (void *)0x21302b00, (void *)0x17000b8, (void *)0x3,
    (void *)0x19137d21, (void *)0x21202b30, (void *)0x1f80220,
    (void *)0x3, (void *)0x1a2a7c34, (void *)0x1e402a50,
    (void *)0x1d8035c, (void *)0x3, (void *)0x371d5f5e,
    (void *)0x4c300090, (void *)0xf80550, (void *)0x3,
    (void *)0x1a179635, (void *)0x2b1e0000, (void *)0x900070,
    (void *)0x4, (void *)0x1a1a964c, (void *)0x2b22001e,
    (void *)0xa801b0, (void *)0x4, (void *)0x1117b035,
    (void *)0x1d1e2b00, (void *)0x2000030, (void *)0x4,
    (void *)0x111ab04c, (void *)0x1d222b1e, (void *)0x1d001b0,
    (void *)0x4, (void *)0x37115f7a, (void *)0x4c200000,
    (void *)0xc000d8, (void *)0x6, (void *)0x37305f8b,
    (void *)0x4c490020, (void *)0x1000208, (void *)0x6,
    (void *)0x18245fbb, (void *)0x1a570069, (void *)0x80044c,
    (void *)0x6, (void *)0x1f2477bb, (void *)0x32571a69,
    (void *)0x1c00430, (void *)0x6, (void *)0x121500a4,
    (void *)0x20200000, (void *)0x9000f8, (void *)0x7,
    (void *)0x121700b9, (void *)0x20250020, (void *)0xd001a8,
    (void *)0x7, (void *)0x121100d0, (void *)0x201b0045,
    (void *)0x900280, (void *)0x7, (void *)0x1b2012a4,
    (void *)0x2e322000, (void *)0x1c80128, (void *)0x7,
    (void *)0x1b1d12c4, (void *)0x2e2e2032, (void *)0x1880270,
    (void *)0x7, (void *)0x193e2d7c, (void *)0x24620000,
    (void *)0xe80228, (void *)0x8, (void *)0x190d467c,
    (void *)0x24142400, (void *)0x1200068, (void *)0x8,
    (void *)0x19314689, (void *)0x244e2414, (void *)0x1c001b0,
    (void *)0x8, (void *)0x32272dba, (void *)0x48270062,
    (void *)0xf00360, (void *)0x8, (void *)0xf260065,
    (void *)0x1b3a0000, (void *)0xb800d8, (void *)0x9,
    (void *)0x14150f65, (void *)0x23201b00, (void *)0x1780090,
    (void *)0x9, (void *)0x14110f7a, (void *)0x231a1b20,
    (void *)0x1780178, (void *)0x9, (void *)0x2319008b,
    (void *)0x3e26003a, (void *)0xb002b0, (void *)0x9,
    (void *)0x93f2365, (void *)0x10603e00, (void *)s_ArrayU16x9_DeletingDtor_0,
    (void *)0x9,
};
extern const u32 s_WholeMapPoints[] = {
    0x000a0c2c, 0x000b0c2c, 0x000c0c2c, 0x000d0c2c, 0x000e0c2c, 0x000f0c2c, 0x00100c25, 0x00113048,
    0x00123048, 0x00133058, 0x00143058, 0x00153868, 0x00165050, 0x00175050, 0x00185050, 0x00195070,
    0x001a5070, 0x001b5070, 0x001c5070, 0x001d5070, 0x001e5070, 0x001f5070, 0x00205070, 0x00215070,
    0x00226834, 0x00238048, 0x00246864, 0x00256864, 0x00267088, 0x002738ca, 0x002838ca, 0x002938bc,
    0x002a78c4, 0x002b88e4, 0x002c10e4, 0x002d1890, 0x002e1890, 0x002f0cc0, 0x00302068, 0x00312068,
    0x00322068, 0x00332068, 0x00342078, 0x00351068, 0x00361068, 0x0037205c, 0x003908f4, 0x003a08f4,
    0x003b08f4, 0x003c08f4, 0x003d08f4, 0x003e08f4, 0x003f08f4, 0x004008f4, 0x00411068, 0x00421068,
    0x00431068, 0x00441068, 0x00451068, 0x00461068, 0x00471068,
};
void *s_WholeMap_Construct_0[] = {
    (void *)0xffff0000, (void *)0x2, (void *)s_Path_ArrayU16x9_DeletingDtor_0,
    (void *)0x4, NULL, (void *)0x20,
    (void *)0xc000e0, NULL, NULL,
    (void *)TouchRect_Dtor, (void *)TouchRect_DeletingDtor,
};
/* (_ZTVN2vt7U16Buf6E, _ZTVN2vt7U16Buf9E: compiler-emitted, last objects of the shared .data) */
#pragma section wm_data2 begin
u32 data_0217a638[] = {
    0x00000000, 0x00000000,
};
void *vtbl_WholeMap[] = {
    (void *)WholeMap_Dtor, (void *)WholeMap_Delete, (void *)WholeMap_Update,
    (void *)WholeMap_Draw, (void *)State_DefaultDrawMain, (void *)WholeMap_Load,
    (void *)WholeMap_ChangeState, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)_ZN2vt9U16Buf768D1Ev,
    (void *)_ZN2vt9U16Buf768D0Ev, (void *)_ZN2vt9U16Buf7683PtrEi, (void *)_ZNK2vt9U16Buf7683PtrEi,
    (void *)_ZN2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7688ByteSizeEv,
    NULL, NULL, (void *)_ZThn12_N2vt9U16Buf768D1Ev,
    (void *)_ZThn12_N2vt9U16Buf768D0Ev, (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv,
    (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv,
    (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv,
    NULL, NULL, (void *)ScreenBuf_Dtor,
    (void *)ScreenBuf_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)_ZN11ClosingFileD1Ev,
    (void *)_ZN11ClosingFileD0Ev, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)BufRectSrc_Dtor,
    (void *)BufRectSrc_DeletingDtor, (void *)BufRect_Index, NULL,
    NULL, (void *)BufRectDst_Dtor, (void *)BufRectDst_DeletingDtor,
    (void *)BufRect_Index, NULL, NULL,
};
void *vtbl_ArrayU16x6[] = {
    (void *)ArrayU16x6_Dtor, (void *)ArrayU16x6_DeletingDtor, (void *)_ZN5ArrayItLi6EE5BeginEv,
    (void *)_ZNK5ArrayItLi6EE5BeginEv, (void *)_ZN5ArrayItLi6EE3EndEv, (void *)_ZNK5ArrayItLi6EE3EndEv,
    (void *)_ZNK5ArrayItLi6EE4SizeEv, (void *)_ZN5ArrayItLi6EE2AtEi, (void *)_ZNK5ArrayItLi6EE2AtEi,
    (void *)_ZNK5ArrayItLi6EE6OffsetEv, NULL, NULL,
};
void *vtbl_ArrayU16x9[] = {
    (void *)ArrayU16x9_Dtor, (void *)ArrayU16x9_DeletingDtor, (void *)_ZN5ArrayItLi9EE5BeginEv,
    (void *)_ZNK5ArrayItLi9EE5BeginEv, (void *)_ZN5ArrayItLi9EE3EndEv, (void *)_ZNK5ArrayItLi9EE3EndEv,
    (void *)_ZNK5ArrayItLi9EE4SizeEv, (void *)_ZN5ArrayItLi9EE2AtEi, (void *)_ZNK5ArrayItLi9EE2AtEi,
    (void *)_ZNK5ArrayItLi9EE6OffsetEv, NULL, NULL,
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
#pragma section wm_data2 end
char s_Path_ArrayU16x9_DeletingDtor_0[] = "/console/wholemap.bin";
char s_Txt_WholeMap_Update_0[] = "Tu ne peux pas y aller.\x05";
char s_Txt_WholeMap_Update_1[] = "Du kannst dich nicht\ndorthin teleportieren.\x05";
char s_Txt_WholeMap_Update_2[] = "Non puoi andarci.\x05";
char s_Txt_WholeMap_Update_3[] = "No puedes ir all\xc5.\x05";
char s_Txt_WholeMap_Update_4[] = "You can't go there.\x05";
char s_Txt_WholeMap_Update_5[] = "Le temps n'est pas appropri\xc2.\x05";
char s_Txt_WholeMap_Update_6[] = "Ung\xd0nstiges Wetter.\x05";
char s_Txt_WholeMap_Update_7[] = "Clima inadatto.\x05";
char s_Txt_WholeMap_Update_8[] = "El tiempo es inadecuado.\x05";
char s_Txt_WholeMap_Update_9[] = "Unsuitable weather.\x05";
char s_Txt_WholeMap_Update_10[] = "Position non appropri\xc2" "e.\x05";
char s_Txt_WholeMap_Update_11[] = "Teleport im Moment\nnicht m\xccglich.\x05";
char s_Txt_WholeMap_Update_12[] = "Impossibile teletrasportarsi\nse stai dormendo o se hai\nle mani occupate.\x05";
char s_Txt_WholeMap_Update_13[] = "Postura inadecuada.\x05";
char s_Txt_WholeMap_Update_14[] = "Unsuitable posture.\x05";
char s_Txt_WholeMap_Update_15[] = "Pas \xbc l'int\xc2rieur.\x05";
char s_Txt_WholeMap_Update_16[] = "Das kannst du hier drin nicht\nmachen.\x05";
char s_Txt_WholeMap_Update_17[] = "Non puoi teletrasportarti se\nti trovi in un luogo chiuso.\x05";
char s_Txt_WholeMap_Update_18[] = "No puedes usarlo dentro.\x05";
char s_Txt_WholeMap_Update_19[] = "You can't use that inside.\x05";
char s_Txt_WholeMap_Update_20[] = "Pas maintenant.\x05";
char s_Txt_WholeMap_Update_21[] = "Das ist jetzt ungeeignet.\x05";
char s_Txt_WholeMap_Update_22[] = "Non puoi usarlo adesso.\x05";
char s_Txt_WholeMap_Update_23[] = "Ahora no puedes utilizar eso.\x05";
char s_Txt_WholeMap_Update_24[] = "You can't use that now.\x05";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
