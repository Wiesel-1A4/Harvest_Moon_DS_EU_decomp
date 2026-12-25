// The field scene (scene 2 of the scene manager, layout in game/FieldScene.h): constructor,
// destructors, per-frame update / VBlank / draw, day and year changes, the map and entity
// lookups by id and the scripted move list (the sprite helpers after the thunks are
// src/field_scene_sprites_02119194.cpp). The file owns its data: the five vtables come from the
// vtable shadows below, the five this-adjusting thunks of the ScriptRunner part
// (0x02119144..0x02119184) are compiler-generated at the end of the file [TH].

#include "game/GameClock.h"
#include "game/FieldScene.h"
#include "game/VtShadow.h"
#include "game/PlacementNew.h"

/*
 * Vtable shadows (game/VtShadow.h rules) [TH]: mwcc emits, after the TU's other .data and in
 * reverse definition order, FieldScene (+ ScriptRunner part at +8), FsMoveList, Mover,
 * vt::PureVirtualBase and vt::Scene. The code keeps using the views of game/FieldScene.h.
 * FieldScene's overriders of the ScriptRunner functions are appended to its primary vtable in
 * declaration order (slots 5..7); the thunks come out D0 first, then the other slots in reverse,
 * D1 last.
 */
namespace vt {

class Mover {
public:
    inline virtual ~Mover();
};

class FsMoveList {
public:
    inline virtual ~FsMoveList();
};

class FieldScene : public Scene, public ScriptRunner {
public:
    inline virtual ~FieldScene();
    inline virtual void vfunc08();
    inline virtual void vfunc0C();
    inline virtual void vfunc10();
    inline virtual void OnLoad();
    virtual void OnUpdate();             /* key function 0x02119120 */
    inline virtual int CallNative(int id);
};

/* Only constructed in EmitVtables: references the abstract vt::PureVirtualBase's vtable. */
class PureVirtualBaseRef : public PureVirtualBase {
public:
    virtual void vfunc08();
    virtual void vfunc0C();
};

}  // namespace vt

#define REG_DISPCNT (*(vu32 *)0x04000000)
#define REG_BG0CNT (*(vu16 *)0x04000008)
#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)
#define REG_DB_DISPCNT (*(vu32 *)0x04001000)
#define REG_POWCNT (*(vu16 *)0x04000304)
#define REG_BLDCNT (*(vu16 *)0x04000050)
#define REG_DB_BLDCNT (*(vu16 *)0x04001050)

/* NitroSDK register inlines (constant arguments folded into one value). */
static inline void GX_SetVisiblePlane(int plane) {
    REG_DISPCNT = (u32)((REG_DISPCNT & ~0x1f00) | (plane << 8));
}
static inline void GXS_SetVisiblePlane(int plane) {
    REG_DB_DISPCNT = (u32)((REG_DB_DISPCNT & ~0x1f00) | (plane << 8));
}
static inline void GXS_DispOn() {
    REG_DB_DISPCNT |= 0x10000;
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
static inline void G2_SetBG0Control(int v) {
    REG_BG0CNT = (u16)((REG_BG0CNT & 0x43) | v);
}
static inline void G2_SetBG1Control(int v) {
    REG_BG1CNT = (u16)((REG_BG1CNT & 0x43) | v);
}
static inline void G2_SetBG2Control(int v) {
    REG_BG2CNT = (u16)((REG_BG2CNT & 0x43) | v);
}
static inline void G2_SetBG0Priority(int p) {
    REG_BG0CNT = (u16)((REG_BG0CNT & ~3) | p);
}
static inline void G2_SetBG1Priority(int p) {
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | p);
}
static inline void G2_SetBG2Priority(int p) {
    REG_BG2CNT = (u16)((REG_BG2CNT & ~3) | p);
}

extern "C" {

extern char data_02174714[];
extern const int s_NpcIdLast;  /* 0x33: last human NPC */
extern const int s_StaticEntityIdLast;  /* 0xAE: last entity of the 0x3474 list */
extern const int s_WorkerIdFirst;  /* 0x53: first helper sprite */
extern const int s_SpriteIdFirst;  /* 0x53: first helper sprite */
extern const int s_WorkerIdLast;  /* 0xA6: last helper sprite */
extern const int s_NpcIdFirst;  /* 1: first human NPC */
extern char _ZTVN2vt10FieldSceneE[];
extern char _ZTVN2vt10FsMoveListE[];
extern char _ZTVN2vt5MoverE[];
extern u8 g_TextLanguage;  /* language index (texts) */
extern u8 g_FileLanguage;  /* language index (files) */
extern GameData *g_GameData;
extern u16 g_KeysPressed;  /* keys pressed this frame */
extern char data_022b6cc8[];
extern FsHooks g_FsHooks;
extern u8 g_MainOamBuffer[0x400];  /* main OAM buffer */
extern u8 g_SubOamBuffer[0x400];  /* sub OAM buffer */
extern char g_SpriteGfxCache[];
extern char g_SpriteMgr[];
extern char g_ObjCharSlotsMain[];
extern char g_ObjCharSlotsSub[];
int Scene_Change(int scene);
StateMachine *StateMachine_Construct(StateMachine *self, void *scene);
StateMachine *StateMachine_Dtor(StateMachine *self);
int StateMachine_Update(StateMachine *self, void *scene);
void StateMachine_DrawSub(StateMachine *self, void *scene);
void StateMachine_DrawMain(StateMachine *self, void *scene);
void StateMachine_VBlank(StateMachine *self);
void StateMachine_PostVBlank(StateMachine *self, void *scene);
void StateMachine_OnNewDay(StateMachine *self, void *scene);
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void UiPos_SetVisible(void *pos, int show);
BOOL InRange_IntE(const int &v, const int &lo, const int &hi);
CartWatch *CartWatch_Init(CartWatch *self);
CartWatch *CartWatch_Dtor(CartWatch *self);
void CartWatch_Update(CartWatch *self);
void _Z17MoneyLog_OnNewDayv(void);
int GameVar_Add(int id, int delta);
void GameVars_OnNewDay(void);
void Marriage_GetSpouse(void);
void Building_DailyDamage(void);
void Building_RestoreMapLinks(void);
void Barn_DailyUpdate(void *self);
void Building_PlaceAll(void);
void Child_SetBirthDate(int year, int season, int day);
void Child_SetVariant(void);
void Field_InitScene(void);
void Field_AttachMap(Map *map, int a);
void Field_DailyUpdate(void);
BOOL Map_IsIndoors(int map);
void GameFlags_OnNewDay(void);
void GameFlags_UpdateConditionFlags(void);
BOOL GameFlag_Test(int flag);
int Weather_GetToday(void);
void Weather_AdvanceDay(void);
void Fade_Start(int a0, int a1, int a2);
BOOL Fade_IsActive(int a0);
void Input_Clear(void);
void _ZdlPv(void *p);
void Tint_InitMain(int map);
void Tint_SetSubEnabled(int a);
void Tint_Update(void);
void Pal_ApplyTimeTint(int a);
void Sound_SetMasterVolume(int a);
void Sound_LoadWaveArc(int bgm);
void Sound_LoadGroup(int a);
int Sound_PlaySeq(int se, int a1);
void Sound_StopSeq(int a0, int a1);
void Sound_StopAllSeqs(int a);
void Sound_SaveHeapState(void);
void Sound_RestoreHeapState(void);
void Sound_SetPlayableSeqCount(int a0, int a1);
void Sound_StopStream(int a);
void Sound_SetTrackPitch(int a, int pitch);
int Sound_GetBgm(void);
void DmaQueue_Flush(void);
void MapIcons_Init(void *self, Map *map);
void MapIcons_Update(void *self);
void MapIcons_Draw(void *self, void *map);
void FarmAnimal_ListInit(void *self);
void FarmAnimal_ListDestroy(void *self);
void FarmAnimal_ListLoad(void *self);
void FarmAnimal_ListUnload(void *self);
void FarmAnimal_ListUpdate(void *self, void *scene);
void FarmAnimal_ListAnimate(void *self, void *scene);
void FarmAnimal_ListDraw(void *self, void *map);
void FarmAnimal_ListNewDay(void *self, void *scene);
void FarmAnimal_ListLoadGfx(void *self, Map *map, int a, void *scene);
void FarmAnimal_ListSkipNextNewDay(void *self);
Entity *FarmAnimal_ListAt(void *animals, int index);
Entity *FarmAnimal_ListGet(void *animals, int index);
void SpriteWork_Reset(void *self);
void SpriteWork_Init(void *self);
void SpriteWork_SkipNextNewDay(void *self);
void SpriteWork_LoadGfx(void *self, void *scene, int a);
void SpriteWork_NewDay(void *self, void *scene);
void SpriteWork_RestartJobOnMap(void *self);
void SpriteWork_Animate(void *self, void *scene);
void SpriteWork_Update(void *self, void *scene);
void SpriteWork_Draw(void *self, void *map);
void StaticEntityList_Reset(void *self);
void StaticEntityList_Init(void *self);
void StaticEntityList_Refresh(void *self);
void StaticEntityList_NewDay(void *self);
void StaticEntityList_Animate(void *self, void *scene);
void StaticEntityList_Update(void *self, void *scene);
void StaticEntityList_Draw(void *self, void *map);
void MineCreatureList_Init(void *self);
void MineCreatureList_Dtor(void *self);
void MineCreatureList_Clear(void *self);
void MineCreatureList_Build(void *self);
void MineCreatureList_ResetAll(void *self);
void MineCreatureList_Animate(void *self, void *scene);
void MineCreatureList_Update(void *self, void *scene);
void MineCreatureList_ResetAtPos(void *self, void *scene);
void MineCreatureList_Draw(void *self, void *map);
void MineCreatureList_Empty(void *self);
Entity *MineCreatureList_Get(void *self, int id);
Entity *MineCreatureList_GetConst(void *self, int id);
void _ZN3MapC1Ev(void *self);
void _ZN3MapD1Ev(void *self);
void Map_Update(Map *map);
void Map_UploadBg(void *map);
void Map_Load(Map *map, int id, int a);
void Map_LoadGfx(Map *map);
void Map_LoadGround(Map *map);
void Map_StartWeather(Map *map);
void Map_DrawObjects(Map *map);
void MapShake_Update(MapShake *self, Map *map);
void Maker_DetachMap(void);
void Maker_AttachMap(Map *map);
void Maker_DailyUpdate(void);
void HumanNpcList_Init(void *self, void *scene);
void HumanNpcList_DailyUpdate(void *self);
void HumanNpcList_SelectSchedules(void *self);
void HumanNpcList_CheckOnMap(void *self, Map *map, int a);
void HumanNpcList_Update(void *self, void *scene);
void HumanNpcList_Animate(void *self, void *scene);
void HumanNpcList_Draw(void *self, void *map);
void HumanNpcList_PlaceAll(void *self, void *scene);
void HumanNpcList_PlaceAllNewDay(void *self, void *scene);
void HumanNpcList_RestoreAll(void *self);
void HumanNpcList_Reset(void *self, void *scene);
void Pets_Construct(void *self, void *scene);
void Pets_Dtor(void *self);
void Pets_Animate(void *self);
void Pets_Draw(void *self, void *map);
void Pets_CheckOnMap(void *self, Map *map, int a);
void Pets_DailyUpdate(void *self);
void Horse_Place(void *self);
void Pet35_Place(void *self);
void Pet36_Place(void *self);
void Player_Init(void *self, void *scene);
void Player_Destroy(void *self);
void Player_Reset(void *player);
void Player_OnNewDay(void *self, void *scene);
void Player_CenterCamera(void *player);
void Player_RefreshHeldAtPos(void *player);
void Letter_CheckDaily(void *scene);
BOOL FieldScene_IsWorkerId(int id);
void FieldScene_NopHook(void *scene);
FsMoveEntry *FsMoveEntry_Dtor(FsMoveEntry *self);
FsMoveEntry *FsMoveEntry_Construct(FsMoveEntry *self);
FieldScene *_ZN2vt10FieldSceneD1Ev(FieldScene *self);
FieldScene *_ZN2vt10FieldSceneD0Ev(FieldScene *self);
void FieldScene_DrawEntities(FieldScene *scene, void *map);
int FieldScene_GetBgm(FieldScene *scene);
void _ZN2vt10FieldScene8OnUpdateEv(FieldScene *scene);
void _ZN2vt10FieldScene6OnLoadEv(FieldScene *scene);
BOOL FsSprite_IsShown(OamSprite *s);
void FieldScene_HideSprite(FieldScene *scene, int i);
void FieldScene_DrawSprites(FieldScene *scene);
void Prowler_Init(void *self);
void Prowler_Dtor(void *self);
void Prowler_ResetOnReload(void *self);
void Prowler_ResetTimers(void *self);
void Prowler_LoadGfx(void *self, void *scene, int a);
void Prowler_NewDay(void *self, void *scene);
void FsMoveList_Reset(FsMoveList *self);
void FsMoveList_Update(FsMoveList *self, void *scene);
void ClockHud_ResetMode(void);
void ClockHud_Update(void *scene);
void ClockHud_ApplyScroll(void);
void ClockHud_Refresh(void);
void ClockHud_Init(int a);
void WildAnimalList_Init(void *self);
void WildAnimalList_Destroy(void *self);
void WildAnimalList_Unload(void *self);
void WildAnimalList_Load(void *self);
void WildAnimalList_ResetAll(void *self);
void WildAnimalList_Animate(void *self, void *scene);
void WildAnimalList_Update(void *self, void *scene);
void WildAnimalList_PlaceAll(void *self, void *scene);
void WildAnimalList_Draw(void *self, void *map);
void WildAnimalList_NewDay(void *self, void *scene);
Entity *WildAnimalList_GetEntityConst(void *self, int id);
Entity *WildAnimalList_GetEntity(void *self, int id);
void ObjCharSlots_Init(void *slots, int a1, int a2);
void SpriteGfxCache_FreeAll(void *p);
void SpriteMgr_SetMargins(void *mgr, int right, int left, int bottom, int top);
void SpriteMgr_Begin(void *mgr, void *oam, u32 count, BOOL mainScreen);
void SpriteMgr_SetScroll(void *mgr, int x, int y);
void SpriteMgr_Add(void *mgr, int layer, int prio, void *sprite, int flag);
void SpriteMgr_Flush(void *mgr);
void SpritePal_LoadPreset(int index, int slot, BOOL mainScreen);
void SpritePal_LoadFieldPalettes(BOOL mainScreen);
void SpritePal_LoadChildPalette(int a);
void ItemSprite_Load(int index, int variant, void *obj, BOOL mainScreen);
void ObjGfx_LoadCommon(BOOL mainScreen);
ScriptRunner *ScriptRunner_Construct(ScriptRunner *self);
ScriptRunner *ScriptRunner_BaseDtor(ScriptRunner *self);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
BOOL ScriptRunner_Update(ScriptRunner *self);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);
void ScriptRunner_Stop(ScriptRunner *self);
void GX_DispOn(void);
void GX_SetGraphicsMode(int dispMode, int bgMode, int bg0_2d3d);
void GXS_SetGraphicsMode(int bgMode);
void GX_SetBankForBG(int bank);
void GX_SetBankForOBJ(int bank);
void GX_SetBankForBGExtPltt(int bank);
void GX_SetBankForOBJExtPltt(int bank);
void GX_SetBankForSubBG(int bank);
void GX_SetBankForSubOBJ(int bank);
void GX_SetBankForSubBGExtPltt(int bank);
void GX_SetBankForSubOBJExtPltt(int bank);
void G2x_SetBlendBrightness_(vu16 *reg, int plane, int brightness);
void GX_LoadOAM(const void *src, u32 offset, u32 size);
void GXS_LoadOAM(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);
void MIi_CpuCopy16(const void *src, void *dest, u32 size);
void MIi_CpuClear32(u32 value, void *dest, u32 size);
void *__cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void *dtor);

/* Hour / minute / season of the game clock (each call builds its own clock accessor on the stack). */
inline u32 FS_Hour() {
    return GameClockObj()->GetTime() / 1500 % 24;
}
inline u32 FS_Minute() {
    return GameClockObj()->GetTime() / 25 % 60;
}
inline u32 FS_Season() {
    return GameClockObj()->GetTime() / 1080000 % 4;
}

#define FS_PLAYER(scene) ((Player *)(scene)->player)
/* A word inside one of the embedded objects (links to the scene's other parts). */
#define FS_WORD(obj, off, T) (*(T *)((u8 *)(obj) + (off)))

/*
 * Inline constructor of the move list (vptr, then the array of entries). The ROM computes the
 * list address first and the entries from it: a pointer local (an inline function taking the
 * list folds the address into the stores).
 */
#define FS_MOVELIST_INIT(p)                                                                       \
    do {                                                                                          \
        FsMoveList *ml = (p);                                                                     \
        ml->vtable = (_ZTVN2vt10FsMoveListE + 0x8);                                                               \
        __cxa_vec_ctor(ml->entries, 10, sizeof(FsMoveEntry), (void *)FsMoveEntry_Construct,               \
                       (void *)FsMoveEntry_Dtor);                                                    \
    } while (0)

/* Game clock step of the field scene: every second frame, or unk38FA steps per frame. */
#define FS_TICK(scene, clock)                         \
    if ((scene)->clockStepsPerFrame == 0) {                      \
        (scene)->clockParity ^= 1;                        \
        if ((scene)->clockParity != 0) {                  \
            clock->Tick();                            \
        }                                             \
    } else {                                          \
        for (int i = 0; i < (scene)->clockStepsPerFrame; i++) {  \
            clock->Tick();                            \
        }                                             \
    }

/* Lowers the music pitch while the player is tired (fatigue >= 4/5 of the maximum). */
#define FS_TIRED_PITCH(scene)                                \
    do {                                                     \
        PlayerData *st = FS_PLAYER(scene)->data;         \
        if (st->maxFatigue / 5 * 4 <= st->fatigue) {         \
            Sound_SetTrackPitch(0, -0x20);                         \
        }                                                    \
    } while (0)

/* Entity id ranges (each inline keeps its own stack copy of the id for the references). */
inline BOOL FS_IsNpcId(int id) {
    return InRange_IntE(id, s_NpcIdFirst, s_NpcIdLast);
}
inline BOOL FS_IsSpriteId(int id) {
    return InRange_IntE(id, s_SpriteIdFirst, s_StaticEntityIdLast);
}

// 0x02117154
BOOL FieldScene_IsWorkerId(int id) {
    return InRange_IntE(id, s_WorkerIdFirst, s_WorkerIdLast);
}

// 0x02117180
void FieldScene_NopHook(void *scene) {
}

// 0x02117184
FieldScene *FieldScene_Construct(FieldScene *self) {
    self->vtable = data_02174714;
    self->next = 2;
    ScriptRunner_Construct(&self->runner);
    self->vtable = (_ZTVN2vt10FieldSceneE + 0x8);
    *(void **)&self->runner = (_ZTVN2vt10FieldSceneE + 0x30);
    Pets_Construct(self->ent34, self);
    Player_Init(self->player, self);
    _ZN3MapC1Ev(&self->map);
    self->workers.job = g_GameData->unk5A34;
    FarmAnimal_ListInit(self->animals);
    WildAnimalList_Init(self->ents35EC);
    Prowler_Init(self->ent35F4);
    MineCreatureList_Init(self->ents3674);
    self->shake.amount = 0;
    self->shake.timer = 0;
    self->shake.active = 0;
    StateMachine_Construct(&self->sm, self);
    CartWatch_Init(&self->cartWatch);
    FS_MOVELIST_INIT(&self->moves);
    OamSprite *p = self->sprites;
    OamSprite *end = self->sprites + 10;
    do {
        p->height = 0;
        p->priority = 0;
        p->unkD = 0;
        p->flags = 1;
        p++;
    } while (p < end);
    self->nextScene = 3;
    u8 lang = g_GameData->language;
    if (lang == 3) {
        g_TextLanguage = 2;
        g_FileLanguage = 2;
    } else if (lang == 5) {
        g_TextLanguage = 1;
        g_FileLanguage = 1;
    } else if (lang == 4) {
        g_TextLanguage = 3;
        g_FileLanguage = 3;
    } else {
        g_TextLanguage = g_FileLanguage = 0;
    }
    MIi_CpuClear32(0, self->sprites, sizeof(self->sprites));
    DC_FlushRange(self->sprites, sizeof(self->sprites));
    Input_Clear();
    g_FsHooks.hook4 = FieldScene_NopHook;
    g_FsHooks.hook8 = FieldScene_NopHook;
    g_FsHooks.hookC = FieldScene_NopHook;
    GX_DispOn();
    GXS_DispOn();
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetBankForOBJExtPltt(0x20);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    REG_POWCNT |= 0x8000;
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);
    GX_SetVisiblePlane(0x1f);
    GXS_SetVisiblePlane(0x1f);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    G2_SetBG1Control(0x4008);
    G2_SetBG1Priority(3);
    G2_SetBG0Control(0x6290);
    G2_SetBG0Priority(3);
    G2_SetBG2Control(0x4490);
    G2_SetBG2Priority(1);
    GX_SetOBJVRamModeChar(0x200010);
    GXS_SetOBJVRamModeChar(0x200010);
    GX_SetOBJVRamModeBmp(0x40);
    GXS_SetOBJVRamModeBmp(0x40);
    SpriteGfxCache_FreeAll(g_SpriteGfxCache);
    ObjCharSlots_Init(g_ObjCharSlotsMain, 0x138, 0x3ff);
    ObjGfx_LoadCommon(1);
    SpritePal_LoadFieldPalettes(1);
    SpriteMgr_SetMargins(g_SpriteMgr, 0x14, 0x14, 0x20, 0xc);
    ClockHud_ResetMode();
    Field_InitScene();
    Field_AttachMap(&self->map, 1);
    Maker_DetachMap();
    Maker_AttachMap(&self->map);
    Building_RestoreMapLinks();
    Building_PlaceAll();
    Map_Load(&self->map, g_GameData->unk5238[0], 1);
    FS_WORD(self->player, 0x204, Map *) = &self->map;
    FS_WORD(self->player, 0x208, int) = 0;
    FS_WORD(self->player, 0x20c, StateMachine *) = &self->sm;
    FS_WORD(self->player, 0x1ec, void *) = self->animals;
    FS_WORD(self->player, 0x1f0, void *) = self->ent35F4;
    FS_WORD(self->player, 0x1f4, void *) = self->ents3674;
    FS_WORD(self->player, 0x1fc, void *) = &self->npcs;
    FS_WORD(self->player, 0x1f8, void *) = &self->workers;
    FS_WORD(self->player, 0x200, void *) = self->ent34;
    Player_Reset(self->player);
    Player_CenterCamera(self->player);
    Map_StartWeather(&self->map);
    HumanNpcList_Init(&self->npcs, self);
    HumanNpcList_SelectSchedules(&self->npcs);
    HumanNpcList_PlaceAll(&self->npcs, self);
    HumanNpcList_CheckOnMap(&self->npcs, &self->map, 1);
    HumanNpcList_Reset(&self->npcs, self);
    Horse_Place(self->ent34);
    Pet35_Place(self->ent35);
    Pet36_Place(self->ent36);
    FS_WORD(self->ent34, 0x74, StateMachine *) = &self->sm;
    FS_WORD(self->ent35, 0x74, StateMachine *) = &self->sm;
    FS_WORD(self->ent36, 0x74, StateMachine *) = &self->sm;
    FS_WORD(self->ent35, 0x78, void *) = self->ent35F4;
    Pets_CheckOnMap(self->ent34, &self->map, 1);
    self->workers.animals = self->animals;
    self->workers.sm = &self->sm;
    SpriteWork_Init(&self->workers);
    SpriteWork_LoadGfx(&self->workers, self, 1);
    StaticEntityList_Init(&self->ents3474);
    StaticEntityList_Refresh(&self->ents3474);
    FarmAnimal_ListLoad(self->animals);
    FarmAnimal_ListLoadGfx(self->animals, &self->map, 1, self);
    WildAnimalList_Load(self->ents35EC);
    WildAnimalList_ResetAll(self->ents35EC);
    FS_WORD(self->ent35F4, 0x70, void *) = self->animals;
    Prowler_ResetTimers(self->ent35F4);
    Prowler_LoadGfx(self->ent35F4, self, 1);
    MineCreatureList_Build(self->ents3674);
    MineCreatureList_ResetAll(self->ents3674);
    MapIcons_Init(data_022b6cc8, &self->map);
    Tint_InitMain(self->map.id);
    Tint_SetSubEnabled(0);
    Sound_SetPlayableSeqCount(1, 8);
    Sound_SaveHeapState();
    Sound_LoadGroup(0);
    Sound_SaveHeapState();
    self->paused = 0;
    self->noPause = 0;
    self->playerFrozen = 0;
    self->playerFrozen2 = 0;
    self->script446Running = 0;
    self->freezeAll = 0;
    self->unkC8C = 0;
    self->unkC8E = 0;
    if (GameFlag_Test(0xf65)) {
        ScriptMgr_RunScript(&self->runner, 0x367, 0, 0, 0, 0, 0, 0, 0);
    } else {
        GameFlag_Test(0xf66);
        Sound_LoadWaveArc(1);
        Sound_PlaySeq(1, 0);
        StateArg arg;
        arg.unk0 = 0;
        StateMachine_ChangeState(&self->sm, 1, &arg, 0);
    }
    return self;
}

// 0x0211788c
FsMoveList *_ZN2vt10FsMoveListD1Ev(FsMoveList *self) {
    __cxa_vec_cleanup(self->entries, 10, sizeof(FsMoveEntry), (void *)FsMoveEntry_Dtor);
    return self;
}

// 0x021178b4
FsMoveEntry *FsMoveEntry_Dtor(FsMoveEntry *self) {
    return self;
}

// 0x021178b8
FsMoveEntry *FsMoveEntry_Construct(FsMoveEntry *self) {
    self->type = 0;
    self->which = 0;
    self->mover.unk0 = (int)(_ZTVN2vt5MoverE + 0x8);
    self->mover.targetX = 0;
    self->mover.targetY = 0;
    self->mover.x = 0;
    self->mover.y = 0;
    self->mover.speed = 0;
    return self;
}

// 0x021178e8
Mover *_ZN2vt5MoverD1Ev(Mover *self) {
    return self;
}

// 0x021178ec
FieldScene *_ZN2vt10FieldSceneD1Ev(FieldScene *self) {
    self->vtable = (_ZTVN2vt10FieldSceneE + 0x8);
    *(void **)&self->runner = (_ZTVN2vt10FieldSceneE + 0x30);
    Sound_StopAllSeqs(0);
    Sound_RestoreHeapState();
    Sound_RestoreHeapState();
    SpriteGfxCache_FreeAll(g_SpriteGfxCache);
    __cxa_vec_cleanup(self->moves.entries, 10, sizeof(FsMoveEntry), (void *)FsMoveEntry_Dtor);
    CartWatch_Dtor(&self->cartWatch);
    StateMachine_Dtor(&self->sm);
    MineCreatureList_Dtor(self->ents3674);
    Prowler_Dtor(self->ent35F4);
    WildAnimalList_Destroy(self->ents35EC);
    FarmAnimal_ListDestroy(self->animals);
    _ZN3MapD1Ev(&self->map);
    Player_Destroy(self->player);
    Pets_Dtor(self->ent34);
    ScriptRunner_BaseDtor(&self->runner);
    return self;
}

// 0x021179b4
FieldScene *_ZN2vt10FieldSceneD0Ev(FieldScene *self) {
    self->vtable = (_ZTVN2vt10FieldSceneE + 0x8);
    *(void **)&self->runner = (_ZTVN2vt10FieldSceneE + 0x30);
    Sound_StopAllSeqs(0);
    Sound_RestoreHeapState();
    Sound_RestoreHeapState();
    SpriteGfxCache_FreeAll(g_SpriteGfxCache);
    __cxa_vec_cleanup(self->moves.entries, 10, sizeof(FsMoveEntry), (void *)FsMoveEntry_Dtor);
    CartWatch_Dtor(&self->cartWatch);
    StateMachine_Dtor(&self->sm);
    MineCreatureList_Dtor(self->ents3674);
    Prowler_Dtor(self->ent35F4);
    WildAnimalList_Destroy(self->ents35EC);
    FarmAnimal_ListDestroy(self->animals);
    _ZN3MapD1Ev(&self->map);
    Player_Destroy(self->player);
    Pets_Dtor(self->ent34);
    ScriptRunner_BaseDtor(&self->runner);
    _ZdlPv(self);
    return self;
}

// 0x02117a84
void _ZN2vt10FieldScene7vfunc08Ev(FieldScene *scene) {
    BOOL dawn = FS_Hour() == 5 ? TRUE : FALSE;
    if (dawn) {
        dawn = FS_Minute() == 58 ? TRUE : FALSE;
    }
    if (dawn) {
        scene->unkC8C = 1;
        scene->unkC8E = 0;
    }
    if (scene->unkC8C == 1) {
        scene->unkC8E++;
        if (scene->unkC8E >= 60) {
            scene->unkC8C = 0;
            scene->unkC8E = 0;
        }
    }
    if (scene->freezeAll) {
        Input_Clear();
    }
    if ((g_KeysPressed & 8) && ((const FsStateBuf *)&scene->sm.buf)->At(0).id != 0x66 && !Fade_IsActive(1) &&
        !Fade_IsActive(0) && scene->noPause == 0) {
        u8 &p = scene->paused;
        p = (p ^ 1) ? 1 : 0;
        Sound_StopSeq(0, 5);
        Sound_PlaySeq(0x6c, 4);
        if (scene->paused) {
            MIi_CpuCopy16((void *)&REG_BLDCNT, &scene->blend[0], 2);
            MIi_CpuCopy16((void *)&REG_DB_BLDCNT, &scene->blend[1], 2);
            G2x_SetBlendBrightness_(&REG_BLDCNT, 0x1f, -4);
            G2x_SetBlendBrightness_(&REG_DB_BLDCNT, 0x1f, -4);
            Sound_SetMasterVolume(0x20);
        } else {
            MIi_CpuCopy16(&scene->blend[0], (void *)&REG_BLDCNT, 2);
            MIi_CpuCopy16(&scene->blend[1], (void *)&REG_DB_BLDCNT, 2);
            Sound_SetMasterVolume(0x7f);
        }
    }
    if (scene->paused) {
        return;
    }
    DC_FlushRange(g_MainOamBuffer, sizeof(g_MainOamBuffer));
    MI_DmaFill32(3, g_MainOamBuffer, 0xc0, sizeof(g_MainOamBuffer));
    DC_FlushRange(g_SubOamBuffer, sizeof(g_SubOamBuffer));
    MI_DmaFill32(3, g_SubOamBuffer, 0xc0, sizeof(g_SubOamBuffer));
    if (GameFlag_Test(0x76a)) {
        StateMachine_Update(&scene->sm, scene);
        SpriteMgr_Begin(g_SpriteMgr, g_SubOamBuffer, 0x80, 0);
        SpriteMgr_SetScroll(g_SpriteMgr, 0, 0);
        StateMachine_DrawSub(&scene->sm, scene);
        SpriteMgr_Flush(g_SpriteMgr);
        return;
    }
    CartWatch_Update(&scene->cartWatch);
    if (scene->sm.unk28) {
        int busy = StateMachine_Update(&scene->sm, scene);
        SpriteMgr_Begin(g_SpriteMgr, g_MainOamBuffer, 0x80, 1);
        SpriteMgr_SetScroll(g_SpriteMgr, 0, 0);
        StateMachine_DrawMain(&scene->sm, scene);
        SpriteMgr_Flush(g_SpriteMgr);
        SpriteMgr_Begin(g_SpriteMgr, g_SubOamBuffer, 0x80, 0);
        SpriteMgr_SetScroll(g_SpriteMgr, 0, 0);
        StateMachine_DrawSub(&scene->sm, scene);
        SpriteMgr_Flush(g_SpriteMgr);
        if (busy) {
            return;
        }
        ScriptRunner_Update(&scene->runner);
        return;
    }
    if (StateMachine_Update(&scene->sm, scene) == 0) {
        if (ScriptRunner_IsRunning(&scene->runner) == 0 && scene->freezeAll == 0) {
            g_FsHooks.unk0 = 0;
            if (scene->playerFrozen == 0 && scene->playerFrozen2 == 0) {
                ((FsEntity *)scene->player)->Update(scene);
            }
            HumanNpcList_Update(&scene->npcs, scene);
            FarmAnimal_ListUpdate(scene->animals, scene);
            ((FsEntity *)scene->ent35F4)->Update(scene);
            WildAnimalList_Update(scene->ents35EC, scene);
            SpriteWork_Update(&scene->workers, scene);
            StaticEntityList_Update(&scene->ents3474, scene);
            MineCreatureList_Update(scene->ents3674, scene);
            GameClockObj clock;
            int minute = clock->GetTime() / 25 % 60;
            if (scene->runner.context == 0) {
                if (!Map_IsIndoors(FS_PLAYER(scene)->GetMap())) {
                    FS_TICK(scene, clock);
                } else if ((u8)(FS_PLAYER(scene)->action + 0xea) <= 3) {
                    FS_TICK(scene, clock);
                }
            }
            int minute2 = clock->GetTime() / 25 % 60;
            if (minute != minute2 && clock->GetTime() / 1500 % 24 == 20 && minute2 == 0) {
                if (Weather_GetToday() != 1 && Weather_GetToday() != 3 && Weather_GetToday() != 4) {
                    int bgm = Sound_GetBgm();
                    if (bgm != 0x14 && bgm != 0x15 && bgm != 0x16 && bgm != 0x17 && bgm != 0x18 && bgm != 0x19 &&
                        bgm != 0x1a && bgm != 0x1b && bgm != 0x1c && bgm != 0x1d && bgm != 0x1e && bgm != 0x1f &&
                        bgm != 0x20 && bgm != 0x21 && bgm != 0x22 && bgm != 0x23 && bgm != 0x24 && bgm != 0x25 &&
                        bgm != 0x2e && bgm != 0x2f && bgm != 0x26 && bgm != 0x27 && bgm != 0x28 && bgm != 0x29 &&
                        bgm != 0x30 && bgm != 8) {
                        if (bgm == 0x21) {
                            Sound_StopStream(0);
                        } else {
                            Sound_StopSeq(0, 0);
                        }
                        Sound_RestoreHeapState();
                        Sound_LoadWaveArc(8);
                        Sound_PlaySeq(8, 0);
                    }
                    FS_TIRED_PITCH(scene);
                }
            } else {
                FS_TIRED_PITCH(scene);
            }
            if ((minute != minute2 && clock->GetTime() / 1500 % 24 == 6 && minute2 == 0) || scene->script446Running) {
                ScriptMgr_RunScript(&scene->runner, 0x446, 0, 0, 0, 0, 0, 0, 0);
            }
        } else {
            g_FsHooks.unk0 = 1;
        }
        ScriptRunner_Update(&scene->runner);
        if (scene->playerFrozen == 0 && scene->playerFrozen2 == 0) {
            ((FsEntity *)scene->player)->Animate(scene);
        }
    }
    if (ScriptRunner_IsRunning(&scene->runner) == 0) {
        Player_CenterCamera(scene->player);
    }
    FarmAnimal_ListAnimate(scene->animals, scene);
    HumanNpcList_Animate(&scene->npcs, scene);
    Pets_Animate(scene->ent34);
    ((FsEntity *)scene->ent35F4)->Animate(scene);
    WildAnimalList_Animate(scene->ents35EC, scene);
    SpriteWork_Animate(&scene->workers, scene);
    StaticEntityList_Animate(&scene->ents3474, scene);
    MineCreatureList_Animate(scene->ents3674, scene);
    Map_Update(&scene->map);
    MapShake_Update(&scene->shake, &scene->map);
    MapIcons_Update(data_022b6cc8);
    ClockHud_Update(scene);
    g_FsHooks.hook4(scene);
    SpriteMgr_Begin(g_SpriteMgr, g_MainOamBuffer, 0x80, 1);
    SpriteMgr_SetScroll(g_SpriteMgr, scene->map.scrollX >> 8, scene->map.scrollY >> 8);
    FieldScene_DrawEntities(scene, &scene->map);
    FieldScene_DrawSprites(scene);
    Map_DrawObjects(&scene->map);
    g_FsHooks.hookC(scene);
    SpriteMgr_Flush(g_SpriteMgr);
    SpriteMgr_Begin(g_SpriteMgr, g_SubOamBuffer, 0x80, 0);
    SpriteMgr_SetScroll(g_SpriteMgr, 0, 0);
    StateMachine_DrawSub(&scene->sm, scene);
    SpriteMgr_Flush(g_SpriteMgr);
    Tint_Update();
}

// 0x02118440
void FieldScene_DrawEntities(FieldScene *scene, void *map) {
    ((FsEntity *)scene->player)->Draw(map);
    Pets_Draw(scene->ent34, map);
    SpriteWork_Draw(&scene->workers, map);
    StaticEntityList_Draw(&scene->ents3474, map);
    FarmAnimal_ListDraw(scene->animals, map);
    WildAnimalList_Draw(scene->ents35EC, map);
    ((FsEntity *)scene->ent35F4)->Draw(map);
    MineCreatureList_Draw(scene->ents3674, map);
    MapIcons_Draw(data_022b6cc8, map);
    HumanNpcList_Draw(&scene->npcs, map);
}

// 0x021184f4
void _ZN2vt10FieldScene7vfunc0CEv(FieldScene *scene) {
    DC_FlushRange(g_MainOamBuffer, sizeof(g_MainOamBuffer));
    GX_LoadOAM(g_MainOamBuffer, 0, sizeof(g_MainOamBuffer));
    DC_FlushRange(g_SubOamBuffer, sizeof(g_SubOamBuffer));
    GXS_LoadOAM(g_SubOamBuffer, 0, sizeof(g_SubOamBuffer));
    if (scene->sm.unk28 == 0) {
        Map_UploadBg(&scene->map);
        ClockHud_ApplyScroll();
        g_FsHooks.hook8(scene);
    }
    StateMachine_VBlank(&scene->sm);
    DmaQueue_Flush();
}

// 0x0211857c
void _ZN2vt10FieldScene7vfunc10Ev(FieldScene *scene) {
    StateMachine_PostVBlank(&scene->sm, scene);
    if (scene->nextScene != 3) {
        Scene_Change(scene->nextScene);
        scene->nextScene = 3;
    }
}

// 0x021185b4
void FieldScene_OnNewDay(FieldScene *scene) {
    SpriteGfxCache_FreeAll(g_SpriteGfxCache);
    ObjCharSlots_Init(g_ObjCharSlotsMain, 0x138, 0x3ff);
    ObjCharSlots_Init(g_ObjCharSlotsSub, 0x138, 0x3ff);
    MapIcons_Init(data_022b6cc8, &scene->map);
    _Z17MoneyLog_OnNewDayv();
    GameVars_OnNewDay();
    GameFlags_OnNewDay();
    Prowler_NewDay(scene->ent35F4, scene);
    Weather_AdvanceDay();
    ClockHud_Refresh();
    Player_OnNewDay(scene->player, scene);
    HumanNpcList_DailyUpdate(&scene->npcs);
    HumanNpcList_SelectSchedules(&scene->npcs);
    HumanNpcList_PlaceAllNewDay(&scene->npcs, scene);
    Pets_DailyUpdate(scene->ent34);
    SpriteWork_NewDay(&scene->workers, scene);
    StaticEntityList_NewDay(&scene->ents3474);
    Barn_DailyUpdate(scene->animals);
    Building_DailyDamage();
    FarmAnimal_ListNewDay(scene->animals, scene);
    WildAnimalList_NewDay(scene->ents35EC, scene);
    MineCreatureList_Empty(scene->ents3674);
    Tint_InitMain(scene->map.id);
    Field_DailyUpdate();
    Maker_DailyUpdate();
    GameFlags_UpdateConditionFlags();
    Letter_CheckDaily(scene);
    StateMachine_OnNewDay(&scene->sm, scene);
    SpritePal_LoadChildPalette(1);
}

// 0x021186e8
void FieldScene_SkipThreeYears(FieldScene *scene) {
    GameClockObj clock;
    int day = clock->GetDay();
    int season = clock->GetSeason();
    int year = clock->GetYear();
    Child_SetBirthDate(year, season, day);
    Marriage_GetSpouse();
    Child_SetVariant();
    clock->AddYears(3);
    FarmAnimal_ListSkipNextNewDay(scene->animals);
    SpriteWork_SkipNextNewDay(&scene->workers);
    SpritePal_LoadChildPalette(1);
    GameVar_Add(0x88, 3);
}

// 0x021187d4
void FieldScene_RestoreDisplay(FieldScene *scene) {
    GX_SetVisiblePlane(0x1f);
    GX_SetOBJVRamModeChar(0x200010);
    GX_SetOBJVRamModeBmp(0x40);
    G2_SetBG1Control(0x4008);
    G2_SetBG1Priority(3);
    G2_SetBG0Control(0x6290);
    G2_SetBG0Priority(3);
    G2_SetBG2Control(0x4490);
    G2_SetBG2Priority(1);
    Map_LoadGfx(&scene->map);
    Map_LoadGround(&scene->map);
    ClockHud_Init(0);
    SpriteMgr_SetMargins(g_SpriteMgr, 0x14, 0x14, 0x20, 0xc);
    ObjGfx_LoadCommon(1);
    SpritePal_LoadPreset(0, 4, 1);
    SpritePal_LoadFieldPalettes(1);
    Player_RefreshHeldAtPos(scene->player);
    Pal_ApplyTimeTint(1);
}

// 0x02118910
void FieldScene_Reload(FieldScene *scene) {
    MIi_CpuClear32(0, scene->sprites, sizeof(scene->sprites));
    DC_FlushRange(scene->sprites, sizeof(scene->sprites));
    SpriteGfxCache_FreeAll(g_SpriteGfxCache);
    ObjCharSlots_Init(g_ObjCharSlotsMain, 0x138, 0x3ff);
    ObjGfx_LoadCommon(1);
    SpritePal_LoadFieldPalettes(1);
    ClockHud_ResetMode();
    GameClockObj clock;
    clock->Set(g_GameData->time);
    Field_InitScene();
    Field_AttachMap(&scene->map, 1);
    Maker_DetachMap();
    Maker_AttachMap(&scene->map);
    Building_RestoreMapLinks();
    Building_PlaceAll();
    g_GameData->unk5238[0] = g_GameData->entityPos[0].map;
    Map_Load(&scene->map, g_GameData->unk5238[0], 1);
    Map_StartWeather(&scene->map);
    Player_Reset(scene->player);
    Player_CenterCamera(scene->player);
    HumanNpcList_Reset(&scene->npcs, scene);
    HumanNpcList_RestoreAll(&scene->npcs);
    Horse_Place(scene->ent34);
    Pet35_Place(scene->ent35);
    Pet36_Place(scene->ent36);
    Pets_CheckOnMap(scene->ent34, &scene->map, 1);
    FarmAnimal_ListUnload(scene->animals);
    FarmAnimal_ListLoad(scene->animals);
    FarmAnimal_ListLoadGfx(scene->animals, &scene->map, 1, scene);
    WildAnimalList_Unload(scene->ents35EC);
    WildAnimalList_Load(scene->ents35EC);
    WildAnimalList_PlaceAll(scene->ents35EC, scene);
    MineCreatureList_Clear(scene->ents3674);
    MineCreatureList_Build(scene->ents3674);
    MineCreatureList_ResetAtPos(scene->ents3674, scene);
    Prowler_ResetOnReload(scene->ent35F4);
    Prowler_LoadGfx(scene->ent35F4, scene, 1);
    SpriteWork_Reset(&scene->workers);
    SpriteWork_LoadGfx(&scene->workers, scene, 1);
    SpriteWork_RestartJobOnMap(&scene->workers);
    StaticEntityList_Reset(&scene->ents3474);
    StaticEntityList_Refresh(&scene->ents3474);
    MapIcons_Init(data_022b6cc8, &scene->map);
    Tint_InitMain(scene->map.id);
    Tint_SetSubEnabled(0);
    MIi_CpuCopy16(&scene->blend[0], (void *)&REG_BLDCNT, 2);
    MIi_CpuCopy16(&scene->blend[1], (void *)&REG_DB_BLDCNT, 2);
    Sound_StopSeq(0, 0);
    Sound_RestoreHeapState();
    Sound_LoadWaveArc(FieldScene_GetBgm(scene));
    Sound_PlaySeq(FieldScene_GetBgm(scene), 0);
    ScriptRunner_Stop(&scene->runner);
    scene->runner.context = 0;
    Fade_Start(1, 1, 1);
}

// 0x02118bdc
Map *FieldScene_GetMap(FieldScene *scene, int which) {
    if (which != 0) {
        return &scene->map;
    }
    return ((FsStateBuf *)&scene->sm.buf)->At(0).GetMap0();
}

// 0x02118c14
Map *FieldScene_GetMapConst(FieldScene *scene, int which) {
    if (which != 0) {
        return &scene->map;
    }
    return ((const FsStateBuf *)&scene->sm.buf)->At(0).GetMap1();
}

// 0x02118c4c
void *FieldScene_GetNpcs(FieldScene *scene) {
    return &scene->npcs;
}

// 0x02118c54
void *FieldScene_GetPlayer(FieldScene *scene) {
    return scene->player;
}

// 0x02118c60
int FieldScene_GetBgm(FieldScene *scene) {
    if ((u32)(((const FsStateBuf *)&scene->sm.buf)->At(0).id - 0x2e) <= 3) {
        return 0x2a;
    }
    switch (Weather_GetToday()) {
    case 1:
        return 5;
    case 3:
        return 6;
    case 4:
        return 6;
    }
    BOOL night = FS_Hour() >= 20 ? TRUE : FALSE;
    if (!night) {
        night = FS_Hour() < 6 ? TRUE : FALSE;
    }
    if (night) {
        return 8;
    }
    if (g_GameData->entityPos[0].map == 2) {
        return 9;
    }
    switch (FS_Season()) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    }
}

// 0x02118e2c
Entity *FieldScene_GetEntity(FieldScene *scene, int id) {
    if (id == 0) {
        return (Entity *)scene->player;
    }
    if (FS_IsNpcId(id)) {
        return scene->npcs.list[id];
    }
    if (id < 0x37) {
        if (id == 0x34) {
            return (Entity *)scene->ent34;
        }
        if (id == 0x35) {
            return (Entity *)scene->ent35;
        }
        if (id == 0x36) {
            return (Entity *)scene->ent36;
        }
    } else if (id < 0x53) {
        return FarmAnimal_ListGet(scene->animals, id - 0x37);
    } else if (FS_IsSpriteId(id)) {
        if (FieldScene_IsWorkerId(id)) {
            return scene->workers.list[id - 0x53];
        }
        return scene->ents3474.list[id - 0xa7];
    } else if (id < 0xb3) {
        if (id == 0xaf) {
            return (Entity *)scene->ent35F4;
        }
        return WildAnimalList_GetEntity(scene->ents35EC, id);
    } else if (id < 0xc3) {
        return MineCreatureList_GetConst(scene->ents3674, id);
    }
    return NULL;
}

// 0x02118fac
Entity *FieldScene_GetEntityConst(FieldScene *scene, int id) {
    if (id == 0) {
        return (Entity *)scene->player;
    }
    if (id < 0x34) {
        return scene->npcs.list[id];
    }
    if (id < 0x37) {
        if (id == 0x34) {
            return (Entity *)scene->ent34;
        }
        if (id == 0x35) {
            return (Entity *)scene->ent35;
        }
        if (id == 0x36) {
            return (Entity *)scene->ent36;
        }
    } else if (id < 0x53) {
        return FarmAnimal_ListAt(scene->animals, id - 0x37);
    } else if (FS_IsSpriteId(id)) {
        if (FieldScene_IsWorkerId(id)) {
            return scene->workers.list[id - 0x53];
        }
        return scene->ents3474.list[id - 0xa7];
    } else if (id < 0xb3) {
        if (id == 0xaf) {
            return (Entity *)scene->ent35F4;
        }
        return WildAnimalList_GetEntityConst(scene->ents35EC, id);
    } else if (id < 0xc3) {
        return MineCreatureList_Get(scene->ents3674, id);
    }
    return NULL;
}

// 0x021190dc
Mover *_ZN2vt5MoverD0Ev(Mover *self) {
    _ZdlPv(self);
    return self;
}

// 0x021190f0
FsMoveList *_ZN2vt10FsMoveListD0Ev(FsMoveList *self) {
    __cxa_vec_cleanup(self->entries, 10, sizeof(FsMoveEntry), (void *)FsMoveEntry_Dtor);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/* FieldScene::OnUpdate: key function of the vtable shadow (emits the vtables and thunks). */
// 0x02119120
void vt::FieldScene::OnUpdate() {
    ::FieldScene *scene = (::FieldScene *)this;
    FsMoveList_Update(&scene->moves, scene);
}

extern "C" {

// 0x02119134
void _ZN2vt10FieldScene6OnLoadEv(FieldScene *scene) {
    FsMoveList_Reset(&scene->moves);
}

}  // extern "C"

/*
 * Never called (dead-stripped at link): emits the vtable copies without a key function in this
 * file [TH].
 */
static void EmitVtables(void *p) {
    new (p) vt::FieldScene;
    new (p) vt::FsMoveList;
    new (p) vt::Mover;
    new (p) vt::PureVirtualBaseRef;
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt10FieldSceneD1Ev(void);
void _ZN2vt10FieldSceneD0Ev(void);
void _ZN2vt10FieldScene7vfunc08Ev(void);
void _ZN2vt10FieldScene7vfunc0CEv(void);
void _ZN2vt10FieldScene7vfunc10Ev(void);
void _ZN2vt10FieldScene6OnLoadEv(void);
void _ZN2vt10FieldScene8OnUpdateEv(void);
void _ZN2vt10FieldScene10CallNativeEi(void);
void _ZThn8_N2vt10FieldSceneD1Ev(void);
void _ZThn8_N2vt10FieldSceneD0Ev(void);
void _ZN8ScriptVM3RunEv(void);
void _ZThn8_N2vt10FieldScene10CallNativeEi(void);
void _ZThn8_N2vt10FieldScene6OnLoadEv(void);
void _ZThn8_N2vt10FieldScene8OnUpdateEv(void);
void _ZN2vt10FsMoveListD1Ev(void);
void _ZN2vt10FsMoveListD0Ev(void);
void _ZN2vt5MoverD1Ev(void);
void _ZN2vt5MoverD0Ev(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void _ZN2vt5SceneD1Ev(void);
void _ZN2vt5SceneD0Ev(void);
void _ZN2vt5Scene7vfunc10Ev(void);
#pragma explicit_zero_data on
u32 data_0218c314[] = {
    0xffff0000, 0x00000002,
};
u32 s_NpcIdLast[] = {
    0x00000033, 0x00000004,
};
u32 s_StaticEntityIdLast[] = {
    0x000000ae,
};
u32 s_WorkerIdFirst[] = {
    0x00000053,
};
u32 s_SpriteIdFirst[] = {
    0x00000053,
};
u32 s_WorkerIdLast[] = {
    0x000000a6, 0x00000000,
};
u32 s_NpcIdFirst[] = {
    0x00000001,
};
/* then the compiler vtables (_ZTVN2vt10FieldSceneE .. _ZTVN2vt5SceneE, 0x0218C33C..0x0218C3D8) */
u32 g_FsHooks[1];
u32 data_022bc134[1];
u32 data_022bc138[1];
u32 data_022bc13c[1];
u32 g_ClockHud[3];
u32 g_MainOamBuffer[256];
u32 g_SubOamBuffer[256];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
