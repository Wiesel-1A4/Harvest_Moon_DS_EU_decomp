// The player character (class Player, include/game/Player.h): construction and reset, the
// per-frame update (vfunc08 Player_Update), animation (vfunc0C Player_Animate, Player_UpdateAction)
// and drawing (vfunc10 Player_Draw), stamina/fatigue reactions and the tool/action handlers.

#include "game/StateMachine.h"
#include "game/Player.h"
#include "game/inventory.h"
#include "game/map_tile.h"
#include "game/GameClock.h"
#include "game/MapWarp.h"
#include "game/AnimalRef.h"

BOOL GetEventFlag(u32 id);
u32 AddMoney(int amount);
u32 Item_GetSellPrice(int item);

/* Draw priority of a sprite: its tile row plus its height. */
#define SPRITE_PRIO(s) (u16)((u16)((s)->y >> 8) + (u16)((s)->height >> 8))
#define OAM_PRIO(s) (u16)((u16)((s)->y >> 8) + (u16)((s)->height >> 8))

/* Item picked up from a tile (Field_PickUp / Maker_TakeProduct): id and variant. */
struct PickUpPos {
    s16 x;
    u16 y;
};

/* The file's .bss (0x022bc0cc, 0x64 bytes) seen from g_Player_Reset_0. mwcc addresses this TU's
   statics from the section start, so every user loads g_Player_Reset_0 and an offset; each offset is
   used by one function only, in function order (Reset +0x00, Player_Update +0x18, Mount +0x1A,
   Dismount +0x1C, UpdateWalk +0x1D, UpdateRun +0x1E, LiftHeldItem +0x1F..+0x2B, LiftCarriedEntity
   +0x2C, ThrowHeldItem +0x34, ThrowCarriedEntity +0x50), i.e. they are most likely the functions'
   local statics. +0x1A..+0x63 are defined as such (Mount, Dismount, UpdateWalk, UpdateRun,
   LiftHeldItem, LiftCarriedEntity, ThrowHeldItem, ThrowCarriedEntity); Reset and
   Player_Update use the g_Player_Reset_0 symbol, so +0x00..+0x19 is the object g_Player_Reset_0 (defined before the
   first function: emitted ahead of the local statics). */
struct PlayerBss {
    u8 unk0;      /* 0x00: cleared by the reset Player_Reset */
    u8 unk1[0x19];
    u8 unk1A;     /* 0x1A: static counter of Player_MountHorse */
    u8 unk1B;
    u8 unk1C;     /* 0x1C: static counter of Player_DismountHorse */
    u8 unk1D[2];  /* 0x1D/0x1E: static step counters of Player_UpdateWalk / Player_UpdateRun */
    s8 unk1F;     /* 0x1F */
    s32 unk20;    /* 0x20: start position of the lifted item (Player_LiftHeldItem) */
    s32 unk24;    /* 0x24 */
    int unk28;    /* 0x28: frames of the lift */
    s32 unk2C;    /* 0x2C: start position of the lifted entity (Player_LiftCarriedEntity) */
    s32 unk30;    /* 0x30 */
    u8 unk34[0x30]; /* 0x34: flights of Player_ThrowHeldItem (+0x34..+0x4C) and
                       Player_ThrowCarriedEntity (+0x50..+0x60) */
};

/* 0x10-byte record copied member-wise by PlayerArg10_Copy (built on the stack in Player_Update). */
struct PlayerArg10 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    s8 unkB;
    int unkC;
};

/* g_PlayerSpeed (.data, 0x3C bytes) as Player_UpdateAction uses it: the walk/run speed of the last step
   (+0x34) and of the one before (+0x38); the words in front are not used by any code. */
struct PlSpeed {
    u8 unk0[0x34];
    int cur;    /* 0x34 */
    int prev;   /* 0x38 */
};

/* The .bss in front of the local statics (+0x00..+0x19, see PlayerBss); the code uses PlayerBss. */
struct PlayerBssHead { u8 b[0x18]; };
namespace dp_bss { extern "C" { PlayerBssHead g_Player_Reset_0; } }

extern "C" {

extern const Item s_EmptyItem;
extern const u16 s_Player_OnToolUse_0;
extern const u16 s_Player_OnToolUse_1;
extern const u16 s_ToolExp_Set_0;
extern Item s_Player_OnNewDay_0[];
extern u8 s_Player_UpdateAction_0[];
extern char vtbl_StateMsg[];
extern char vtbl_PureVirtualBase[];
extern char vtbl_ItemArray30[];
extern char vtbl_ClockVar[];
extern PlSpeed g_PlayerSpeed;
extern const char *s_Player_CanThrowHeldItem_0[];
extern char vtbl_Player[];
extern GameData *g_GameData;
extern u8 g_TouchFlags;
extern u16 g_KeysHeld;
extern u16 g_KeysPressed;
extern PlayerBss g_Player_Reset_0;
extern char g_SpriteMgr[];
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void UiPos_SetShown(void *pos, int show);
void StateMsg_Dtor(void *msg);
void ReadingList_ReturnSelf(void *clock);
void _ZN18ScopedRucksackViewD1Ev(void *view);
BOOL ItemView54_HasRoom(RucksackViewObj *view, const Item *item, int count);
int ItemView54_Add(RucksackViewObj *view, const Item *item, int amount);
AnimalObj *AnimalRef_Init(AnimalObj *self, int id);
AnimalObj *AnimalRef_Destroy(AnimalObj *self);
int AnimalRef_GetKind(AnimalObj *self);
void _Z12GetEventFlagj(void);
int GameVar_Get(int id);
int GameVar_Add(int id, int delta);
void GameVar_Set(int a, int b);
BOOL EventFlag_Is26ESet(void);
u32 FishRecord_GetCount(int fish);
void IArrayItem_DtorBody(void *self);
void ArrayItem30_Construct(void *self);
int Building_GetHouseLevel(void);
void Barn_DrawInterior(Map *map);
int Barn_GetTroughSlotAt(int id, int item, int x, int y);
void Barn_SetTroughFilled(int id, int n);
BOOL Item_FitsRucksack(const Item *item);
int Item_GetGiftReaction(Item *item, int a);
void _Z17Item_GetSellPricei(void);
void _Z8AddMoneyi(void);
MapTile Field_ReadTile(int mapId, int x, int y);
BOOL Field_PickUp(int a0, int x, int y, PickUpPos *out);
BOOL Field_PutDownItem(int map, int x, int y, int item);
int Shipment_ShipItem(UnkFD0 *bin, Item *item, int a, void *scene, int b);
void Money_PayPendingIncome(void);
void *RucksackView_Construct(void *self);
BOOL Inventory_SwapEquipSlot(int slot, int *idx);
BOOL Inventory_CountItem(const Item *item);
DateObj *_ZN8TimeBase7AddDaysEi(DateObj *self, int days);
BOOL _ZNK8TimeBasegeERKS_(const void *self, const void *other);
DateObj *_ZN4DateC1Eiiiii(DateObj *self, int year, int season, int day, int hour, int minute);
void _ZN8TimeBase3SetERKS_(void *self, const void *other);
BOOL Map_IsIndoors(int map);
int Tool7Level_Get(void);
void Tool7Level_Add(int n);
int Tool6Level_Get(void);
void Tool6Level_Add(int n);
u16 ToolExp_Get(int i);
u16 ToolExp_Add(int i, int amount);
void ToolExp_Set(int i, int value);
BOOL GameFlag_Test(int flag);
void GameFlag_Set(int flag);
void GameFlag_Clear(int flag);
u8 GameCounter_Get(int id);
int GameCounter_Add(int id, int amount);
void GameCounter16_Add(int a, int b);
int Weather_GetToday(void);
void Fade_Start(int a0, int a1, int a2);
BOOL Fade_IsActive(int a0);
void _ZdlPv(void *p);
int Rand_Range(int lo, int hi);
void Sound_LoadWaveArc(int bgm);
void Sound_PlaySeq(int a, int b);
void Sound_StopSeq(int a0, int bgm);
void Sound_RestoreHeapState(void);
void Sound_StopStream(int a0);
void Sound_SetTrackPitch(int a, int b);
int Sound_GetBgm(void);
void FarmAnimal_ListReturnToFarm(void *obj, int id);
int FarmAnimal_ListFindFacing(void *list);
void FarmAnimal_ListPet(void *list, void *scene, int i);
BOOL FarmAnimal_ListPickUpEgg(void *obj, Item *item, s32 *x, s32 *y);
void FarmAnimal_ListHoldStill(void *list, int id);
BOOL FarmAnimal_ListCanMilkFacing(void *list, int *id);
BOOL FarmAnimal_ListCanMilkAt(void *list, int *id, int x, int y, int map);
BOOL FarmAnimal_ListCanShearFacing(void *list, int *id);
BOOL FarmAnimal_ListCanShearAt(void *list, int *id, int x, int y, int map);
BOOL FarmAnimal_ListCanBrushFacing(void *list, int *id);
BOOL FarmAnimal_ListCanBrushAt(void *list, int *id, int x, int y, int map);
BOOL FarmAnimal_ListCanPickUpFacing(void *list, int *id);
void FarmAnimal_ListMilk(void *list, int id);
void FarmAnimal_ListBrush(void *list, void *scene, int id);
int FarmAnimal_ListGetFacingId(void *list);
int FarmAnimal_ListGetIdAt(void *list, int x, int y, int map);
BOOL FarmAnimal_ListBumpLivestock(void *self, int id);
void FarmAnimal_ListHearBell(void *list, void *scene);
void FarmAnimal_ListHearBellAt(void *list, void *scene, int x, int y, int map);
void FarmAnimal_ListToolUsed(void *list, void *scene);
void FarmAnimal_ListSetPlayerRiding(void *self, int a);
void FarmAnimal_ListDropCarried(void *obj, PlayerScene *scene);
void FarmAnimal_ListShear(void *list, int id, void *scene);
int MapSprite_GetBaseY(void *sprite);
BOOL SpriteWork_TryTalkTo(void *list, int id);
BOOL UiPos_IsShown(MapSprite *sprite);
void MineCreatureList_ToolHit(void *list);
BOOL MineCreature_NoneLeft(void *list);
void ToolUse_Start(void *obj, int tool);
BOOL ToolUse_Update(void *obj, Map *map);
void WateringCan_Fill(void *can, int level);
void WateringCan_ClampWater(void *can);
void Fatigue_AddByKind(int index);
void Fatigue_AddFood(int item);
void Fatigue_Add(s16 a0);
void Fishing_Init(Fishing *self, Map *map);
void Fishing_Cast(Fishing *self, int power, s32 x, s32 y);
BOOL Fishing_UpdateCast(Fishing *self);
void Fishing_TickBiteTimer(Fishing *self);
BOOL Fishing_UpdateBite(Fishing *self);
void Fishing_Animate(Fishing *self);
void Fishing_Draw(Fishing *self);
u8 Fishing_Resolve(Fishing *self);
BOOL Fishing_CheckBite(Fishing *self);
int Fishing_DetectArea(Fishing *self);
int Fishing_GetCatchItem(Fishing *self);
u8 Fishing_GetFish(Fishing *self);
int Fishing_GetSize(Fishing *self);
void Entity_DtorBase(Entity *self);
EntityPos *Entity_GetPos(Entity *self);
void Entity_SetPixelX(Entity *self, int x);
void Entity_SetPixelY(Entity *self, int y);
void Entity_SetFineX(Entity *self, s32 x);
void Entity_SetFineY(Entity *self, s32 y);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSet(Entity *self, int set);
void Entity_SetAnimKeepFrame(Entity *self, int set);
void Entity_SetObjPriority(Entity *self, int value);
void Entity_SetSpriteFlags(Entity *self, int flags);
void Entity_ClearSpriteFlags(Entity *self, int flags);
void Entity_SetHeight(Entity *self, int value);
BOOL Entity_Animate(Entity *self, int force);
void Entity_Draw(Entity *self, MapObj *map, int prio, int layer);
MovingEntity *MovingEntity_Init(MovingEntity *self, int id);
void MovingEntity_DrawIcon(MovingEntity *self, MapObj *map, int prio, int layer);
void MovingEntity_UpdateIcon(MovingEntity *self);
MapWarp *Warp_Find(int map, s32 x, s32 y, int *outIndex);
int MapArea_GetId(int x, int y, int map);
s8 MapArea_FindIndex(int x, int y, int map);
int MapArea_FindIndex35(int x, int y);
void Map_Load(Map *map, int id, int a2);
void Map_CenterOn(void *map, int x, int y);
u8 Map_GetAttr(Map *map, int x, int y);
void Map_AddAnim(Map *self, int index);
void MapShake_Update(MapShake *self, Map *map);
BOOL Maker_IsFree(int id);
void Maker_Place(int id);
BOOL Maker_TakeProduct(int id, PickUpPos *out);
void HumanNpcList_HaltNpc(void *list, int id);
void HumanNpcList_ReactToPlayer(void *list, int id);
u8 Mine_GetId(void);
u16 Mine_GetFloor(void);
void Mine_SetId(int id);
void Mine_SetFloor(int floor);
int Mine_EnterFloor(int a);
void MineGrid_DrawFieldTile(int x, int y);
void Horse_HitByTool(void *p);
void Horse_Bump(void *self);
void Horse_NoticePlayer(void *p);
void Pet35_HitByTool(void *p);
void Pet35_NoticePlayer(void *p);
void Pet36_HitByTool(void *p);
void Pet36_NoticePlayer(void *p);
BOOL Pet_GainDailyAffection(int id, void *sm);
void PlayerArg10_Copy(PlayerArg10 *dst, const PlayerArg10 *src);
Unk7420 *GameData_GetSub7420(GameData *gd);
GameData *Player_GetGameData(void);
void Player_InitStateMsg(StateMsg *msg, int type);
int Player_PosToCell(int x);
int Player_EntityPosDir(EntityPos *pos);
int Player_EntityPosMap(EntityPos *pos);
void VtPureVirtualBase_SetVtable(void **obj);
const u8 *IArrayU8_Front(const IArray<u8> *buf);
void Player_SetAnim(Player *self, int dir, int anim, int flag);
void Player_UpdateAction(Player *self, int dir, int anim);
u8 Player_SetAction(Player *self, u8 action);
u8 Player_SetNextAction(Player *self, int v);
void Player_AddStaminaByKind(Player *self, u8 a);
void Player_CheckStaminaLevel(Player *self);
void Player_AddFatigueByKind(Player *self, int a);
void Player_CheckFatigueLevel(Player *self);
BOOL Player_OnToolUse(Player *self);
BOOL Player_IsBlockedByEntity(Player *self, s32 x, s32 y);
BOOL Player_IsFacingEntity(Player *self, int which);
int Player_FindTalkTarget(Player *self);
BOOL Player_IsEntityNearTile(Player *self, int which, int x, int y, int map);
int Player_GetHorseSide(Player *self);
BOOL Player_MountHorse(Player *self);
BOOL Player_DismountHorse(Player *self);
void Player_UpdateWalk(Player *self, int anim);
void Player_UpdateRun(Player *self, int anim);
void Player_LoadToolPalette(Player *self);
BOOL Player_PickUpFrontTileItem(Player *self);
BOOL Player_PickUpTileItem(Player *self, int a0, int x, int y);
BOOL Player_IsFacingMapMarker(Player *self);
BOOL Player_CanThrowHeldItem(Player *self);
BOOL Player_ResolveThrowTarget(Player *self);
void Player_SyncEntityMap(Player *self);
BOOL Player_LiftHeldItem(Player *self);
BOOL Player_LiftCarriedEntity(Player *self);
void Player_MoveHeldTo(Player *self, s32 x, s32 y);
s8 Player_GetHoldState(Player *self);
BOOL Player_ThrowHeldItem(Player *self);
BOOL Player_ThrowCarriedEntity(Player *self);
BOOL PlayerHeld_IsFood(Player *self);
void Player_CheckCreatureHit(Player *self);
BOOL Player_StartPutDown(Player *self);
void Player_ShowToolIcon(void *self, Item *item, s32 x, s32 y);
void Player_InitHeldItem(Item **self);
void Player_HoldItem(void *self, void *pos, int x, int y);
void Player_ShowHeldItemAt(Item **self, s32 x, s32 y);
void Player_BobHeldItem(Item **self, int anim);
void Player_InitCarry(void *self, PlayerScene *scene);
void Player_StartCarry(void *self, int id);
void Player_PlaceCarriedAt(void *self, s32 x, s32 y);
void Player_BobCarried(void *self, int anim);
void Player_InitBasket(MapSprite *self);
BOOL Player_IsBasketInReach(MapSprite *self, int x, int y, int n, int map);
void Player_PickUpBasket(MapSprite *self, Item *item, Item **held);
void Player_PutBasketAt(MapSprite *self, s32 x, s32 y, int a3);
BOOL Player_IsBasketInFront(MapSprite *self, int dir, s32 x, s32 y);
void Player_BasketAddItem(MapSprite *self, Item *item);
BOOL Player_BasketHasRoom(MapSprite *self);
void Player_StartBasketBounce(MapSprite *self);
BOOL Player_UpdateBasket(MapSprite *self);
void Player_EmptyBasket(MapSprite *self);
void Player340_InitSprite(MapSprite *self);
BOOL Player340_PutDown(Player340 *self, PlayerScene *scene, void *map, s32 x, s32 y);
void Player340_Draw(MapSprite *self);
BOOL Player340_IsInReach(MapSprite *self, int x, int y, int n, int map);
void Player_InitEffects(MapSprite *self);
void Player_SpawnEffect(MapSprite *self, int dir, s32 x, s32 y, int flag);
void Player_UpdateEffects(MapSprite *self);
void Player_DrawEffects(MapSprite *self);
void Player_ApplyAccessory(Player *self);
void Player_ShowAccessoryPanel(Player *self);
void Player_LoadToolAnims(Player *self);
void Player_RunArrivalEvent(Player *self, int map, MapWarp *warp);
void Player_RunScript(Player *self, int script);
int Player_GetTalkScript(Player *self, int who);
void Player_ApplyLitterPenalty(Player *self);
void Player_CheckStepMilestone(Player *self);
BOOL Mine_RunFloorEvent(Player *self);
BOOL PlayerEvent_CheckPending(Player *self);
void Player_LoadAnimPalette(Player *self, int anim);
void Player_LoadItemPalette(Player *self, int id, int variant);
void Player_FinishThrow(Player *self);
int FieldScene_GetBgm(void *scene);
Entity *FieldScene_GetEntity(void *scene, int which);
void Prowler_HitByTool(void *p);
void Stamina_AddByKind(int a);
void Stamina_AddFood(int item);
void Stamina_Add(s16 a0);
void Stamina_UseTool(int id, int a, int b);
void SpriteMgr_Add(void *mgr, int layer, int prio, void *sprite, int flag);
void SpriteAnim_Play(MapSpriteAnim *anim, int index, int a2);
void SpriteAnim_LoadFrame(MapSpriteAnim *anim);
void SpriteAnim_TickOnce(MapSpriteAnim *anim);
void CharaAnim_InitFixedTile(MapSpriteAnim *anim, int a1, int dir, int a3);
void CharaGfx_FreeLoaded(void);
void CharaGfx_FreeStreamed(void);
void CharaGfx_FreeAll(void);
void CharaGfx_Load(int id);
void CharaGfx_Stream(int id);
void CharaGfx_StreamSlot14(int id);
void CharaGfx_StreamSlot2C(int id);
void CharaGfx_StreamStep(void);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);
void _s32_div_f(void);

/* A game clock accessor that is never used (the ROM keeps its vptr store). */
struct DeadClock {
    void *vtable;
    DeadClock() : vtable(vtbl_ClockVar) {}
    ~DeadClock() {}
};

/* Map ids >= 10 are inside buildings (Map_IsIndoors). */
inline BOOL PL_IsOutside(Entity *e) {
    DeadClock clock;
    return Map_IsIndoors(e->GetMap()) ? FALSE : TRUE;
}

/* Cell animation of the player's sprite (Entity+0x20). */
inline MapSpriteAnim *PL_Anim(Player *self) {
    return (MapSpriteAnim *)&self->cellAnim;
}

/* Animations 0x22 / 0x24: carrying something over the head. */
inline BOOL PL_IsCarryAnim(int anim) {
    return anim == 0x24 || anim == 0x22;
}

/* Hour of the game clock. */
inline u32 PL_Hour() {
    return GameClockObj()->GetTime() / 1500 % 24;
}

/* Inline constructor body of ItemArray<30> (as in src/game_data_020a0f58.cpp). */
inline void ConstructItems(ItemArray<30> *a) {
    ItemArray<30> *p = a;
    ArrayItem30_Construct(p);
    *(void **)p = vtbl_ItemArray30;
    IArray<Item> *items = p;
    int n = items->Size();
    Item *it = items->Begin();
    for (; n != 0; n--) {
        *it = s_EmptyItem;
        it++;
    }
}

/* Hides the held-item sprite (animations 0x22 / 0x24). */
inline void Player_ResetHeldSprite(Player *self) {
    self->held.bob.timerA = 0;
    self->held.bob.timerB = 0;
    self->held.bob.dirA = -1;
    self->held.bob.dirB = -1;
    self->held.icon.height = 0x1400;
    if (self->data->unk18 != -1) {
        self->carry.bob.timerA = 0;
        self->carry.bob.timerB = 0;
        self->carry.bob.dirA = -1;
        self->carry.bob.dirB = -1;
        Entity_SetHeight(self->carry.entity, 0x1400);
    }
}

/* Actions during which the animation always advances (Entity_Animate(self, force)). */
inline BOOL Player_ActionForcesAnim(u8 a) {
    return a == 5 || a == 6 || a == 8 || a == 9 || a == 10 || a == 16 || a == 19;
}

/* Loads boy.bin animation `id` into the slot at CharaGfx+0x14 / +0x2C. */
inline void Player_LoadAnim14(Player *self, int id) {
    self->loadedAnim = id;
    CharaGfx_StreamSlot14(self->loadedAnim);
    self->unk646 = 4;
}
inline void Player_LoadAnim2C(Player *self, int id) {
    self->loadedAnim = id;
    CharaGfx_StreamSlot2C(self->loadedAnim);
    self->unk646 = 4;
}

/* (needs `#include "game/map_tile.h"` and `#include "game/inventory.h"` next to the other
   includes at the top: MapTile for Field_ReadTile, RucksackViewObj for Player_OnNewDay) */

/* Winter and outside: footsteps leave snow prints. */
inline BOOL PL_Snow(Player *self) {
    BOOL snow = GameClockObj()->GetSeason() == 3;
    if (snow) {
        DeadClock clock;
        snow = Map_IsIndoors(self->GetMap()) ? FALSE : TRUE;
    }
    return snow;
}

/* GameData+0x8E40 (GameData::unk8E40, 0x18 bytes). */
struct PlGd8E40 {
    s32 map;      /* 0x00 */
    u8 unk4;      /* 0x04 */
    u8 unk5;      /* 0x05: counter (reset above 5) */
    u16 unk6;     /* 0x06 */
    u8 unk8[4];
    int unkC;     /* 0x0C */
    int unk10;    /* 0x10 */
    int unk14;    /* 0x14 */
};

inline PlGd8E40 *PL_Gd8E40() { return (PlGd8E40 *)g_GameData->unk8E40; }

/* TRUE while i is a slot of the view. */
inline BOOL PL_InView(RucksackViewObj *view, u32 i) {
    return i < view->View()->Size() ? TRUE : FALSE;
}

/* Item copy, high halfword first. */
inline void PL_CopyItem(Item *dst, const Item *src) {
    ((u16 *)dst)[1] = ((const u16 *)src)[1];
    ((u16 *)dst)[0] = ((const u16 *)src)[0];
}

/* needs #include "game/inventory.h" at the top of the file (after game/Player.h) */
/* GameData+0xFBC (layout as used by the player). */
struct PL_UnkFBC {
    int unk0;   /* 0x0 */
    int map;    /* 0x4 */
    u16 unk8;   /* 0x8: compared with Mine_GetId() */
    u16 unkA;   /* 0xA: compared with Mine_GetFloor() */
};

inline PL_UnkFBC *PL_FBC() { return (PL_UnkFBC *)g_GameData->unkFBC; }

/* Position record of entity `id`; read the id volatile to get the ROM's index/base registers. */
inline EntityPos *PL_EntityPos(int id) { return &g_GameData->entityPos[id]; }


/* TRUE while i is a valid rucksack index (as IndexValid in src/rucksack_02026db8.cpp). */
inline BOOL PL_RucksackIndexValid(RucksackViewObj *view, u32 i) {
    return i < view->View()->Size();
}

/* Pet_GainDailyAffection(id, sm) and then the entity's vfunc14(1, 60). */
inline BOOL PL_NotifyEntity(MovingEntity *e, void *sm) {
    if (!Pet_GainDailyAffection(e->id, sm)) {
        return FALSE;
    }
    e->vfunc14(1, 0x3c);
    return TRUE;
}

// 0x020fe49c
Player *Player_Init(Player *self, PlayerScene *scene) {
    MovingEntity_Init(self, 0);
    *(void **)self = vtbl_Player;
    self->itemIcon.icon.height = 0;
    self->itemIcon.icon.priority = 0;
    self->itemIcon.icon.unkD = 0;
    self->itemIcon.icon.flags = 1;
    self->itemIcon.owner = self;
    self->held.icon.height = 0;
    self->held.icon.priority = 0;
    self->held.icon.unkD = 0;
    self->held.icon.flags = 1;
    self->held.sprite.height = 0;
    self->held.sprite.objPriority = 0;
    self->held.sprite.shadow = 0;
    self->held.sprite.visFlags = 1;
    self->held.sprite.unkF = 0;
    self->held.sprite.anim.cells = NULL;
    self->held.owner = self;
    self->unk108.sprite.height = 0;
    self->unk108.sprite.objPriority = 0;
    self->unk108.sprite.shadow = 0;
    self->unk108.sprite.visFlags = 1;
    self->unk108.sprite.unkF = 0;
    self->unk108.sprite.anim.cells = NULL;
    ConstructItems(&self->unk108.items);
    self->data = (PlayerData *)&g_GameData->playerBirthday;
    self->scene = scene;
    self->fishing.line.bobber.height = 0;
    self->fishing.line.bobber.objPriority = 0;
    self->fishing.line.bobber.shadow = 0;
    self->fishing.line.bobber.visFlags = 1;
    self->fishing.line.bobber.unkF = 0;
    self->fishing.line.bobber.anim.cells = NULL;
    self->fishing.line.splash.height = 0;
    self->fishing.line.splash.objPriority = 0;
    self->fishing.line.splash.shadow = 0;
    self->fishing.line.splash.visFlags = 1;
    self->fishing.line.splash.unkF = 0;
    self->fishing.line.splash.anim.cells = NULL;
    RucksackView_Construct(self->rucksackView);
    self->shake30C.amount = 0;
    self->shake30C.timer = 0;
    self->shake30C.active = 0;
    self->shake314.amount = 0;
    self->shake314.timer = 0;
    self->shake314.active = 0;
    self->unk340.sprite.height = 0;
    self->unk340.sprite.objPriority = 0;
    self->unk340.sprite.shadow = 0;
    self->unk340.sprite.visFlags = 1;
    self->unk340.sprite.unkF = 0;
    self->unk340.sprite.anim.cells = NULL;
    MapSprite *p = self->sprites370;
    do {
        p->height = 0;
        p->objPriority = 0;
        p->shadow = 0;
        p->visFlags = 1;
        p->unkF = 0;
        p->anim.cells = NULL;
        p++;
    } while (p < self->sprites370 + 16);
    self->unk664 = 0x26c00;
    self->unk668 = 0x26700;
    self->unk66C = 0;
    self->unk33D = 0;
    self->unk65C = 2;
    self->unk65E = 0;
    self->unk660 = 0;
    self->unk6C0 = 0;
    return self;
}

// 0x020fe688
Player *Player_Destroy(Player *self) {
    *(void **)self = vtbl_Player;
    CharaGfx_FreeAll();
    _ZN18ScopedRucksackViewD1Ev(self->rucksackView);
    IArrayItem_DtorBody(&self->unk108.items);
    Entity_DtorBase(self);
    return self;
}

// 0x020fe6c0
Player *Player_Delete(Player *self) {
    *(void **)self = vtbl_Player;
    CharaGfx_FreeAll();
    _ZN18ScopedRucksackViewD1Ev(self->rucksackView);
    IArrayItem_DtorBody(&self->unk108.items);
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x020fe700
void Player_Reset(Player *self) {
    Player_SetAnim(self, 2, 0, 0);
    Entity_SetPixelX(self, self->GetPixelX());
    Entity_SetPixelY(self, self->GetPixelY());
    self->unk1C = 2;
    self->unk1D = 2;
    CharaAnim_InitFixedTile((MapSpriteAnim *)&self->cellAnim, 0, Entity_GetPos(self)->dir, 1);
    self->warpMap = -1;
    self->action = 0;
    self->unk646 = 0;
    self->prevAction = 0x22;
    self->loadedAnim = 0x4c;
    self->unk655 = 0;
    self->unk656 = 0;
    self->unk657 = 0;
    self->unk658 = 0;
    self->unk65A = 0;
    self->lastKeys = 0;
    for (u32 i = 0; i < 0x20; i++) {
        self->flags31D[i] = 0;
    }
    self->unk69C = 0;
    self->unk6A0 = 0;
    self->unk6A4 = 0;
    self->unk31C = 0;
    self->animalId = -1;
    self->drawLayer = 3;
    Player_InitBasket(&self->unk108.sprite);
    Fishing_Init(&self->fishing, self->map);
    self->unk638 = 0;
    self->unk639 = 0;
    self->troughSlot = -1;
    self->unk63B = 0;
    self->unk63C = -1;
    self->litterPenaltyDue = 0;
    Player_InitHeldItem(&self->held.item);
    Player_InitCarry(&self->carry, self->scene);
    self->riding = 0;
    if (self->data->held.id != -1) {
        self->action = 1;
        Player_HoldItem(&self->held.item, &self->data->held, self->x, self->y - 0x1400);
    }
    Entity_GetPos(self)->map = self->map->id;
    g_Player_Reset_0.unk0 = 0;
    Player_LoadToolPalette(self);
    Player_LoadAnimPalette(self, self->animSet);
    CharaGfx_FreeAll();
    self->data->item18Set = 0;
    self->data->heldSet = 0;
    self->data->accessorySet = 0;
    switch (Entity_GetPos(self)->map) {
    case 0x30:
    case 0x38:
        CharaGfx_Load(0x28);
        CharaGfx_Load(0x46);
        break;
    case 6:
    case 9:
        CharaGfx_Load(0x1b);
        CharaGfx_Load(0x15);
        CharaGfx_Load(0x16);
        break;
    }
    Player_LoadToolAnims(self);
    self->idleFrames = 0;
    Player340_InitSprite(&self->unk340.sprite);
    Player_InitEffects(self->sprites370);
    self->unk63F = 0;
    self->script365Due = 0;
    Player_ApplyAccessory(self);
    Player_ShowAccessoryPanel(self);
    self->lastStamina = self->data->stamina;
    self->lastFatigue = self->data->fatigue;
    self->unk6B8 = 0;
    self->unk6BC = 0;
    self->warp = 0;
}

// 0x020fe9d4
void Player_Animate(Player *self) {
    MapShake_Update(&self->shake314, self->map);
    int anim = self->animSet;
    int dir = Entity_GetPosConst(self)->dir;
    Player_UpdateAction(self, dir, anim);
    if (Entity_Animate(self, Player_ActionForcesAnim(self->action))) {
        Player_CheckStepMilestone(self);
    }
    MovingEntity_UpdateIcon(self);
    CharaGfx_StreamStep();
    if (Player_UpdateBasket(&self->unk108.sprite) && self->scene->runner.context == 0 && !GetEventFlag(0x51)) {
        ScriptMgr_RunScript(&self->scene->runner, 0x51, 0, 0, 0, 0, 0, 0, 0);
    }
    if (self->unk660 == 1) {
        switch (self->unk65C) {
        case 0:
            if (!GetEventFlag(0x51)) {
                if (self->unk65E > 60) {
                    self->unk65C = 1;
                }
            } else {
                if (self->unk65E > 30) {
                    self->unk65C = 1;
                }
            }
            self->unk65E++;
            break;
        case 1:
            self->unk33D = 0;
            self->unk65C = 2;
            self->unk660 = 0;
            self->unk65E = 0;
            break;
        }
    }
    SpriteAnim_TickOnce(&self->held.sprite.anim);
    if (self->held.sprite.anim.timer == 0) {
        self->held.sprite.visFlags &= ~1;
    }
    Fishing_Animate(&self->fishing);
    Player_UpdateEffects(self->sprites370);
}


/* Player_Update (0x020FEB68) Blocks of the function's source: `//@decls` ... `//@end` (helper
   types / inlines placed before the function, concatenated), `//@case N` ... `//@end` (the body of
   `case N:` of the action switch; override files replace the master's block of the same N). */

/* The game clock accessor as mwcc compiled it in this function: the inline base constructor
   (TimeBase, vtable vtbl_PureVirtualBase) is emitted out of line (VtPureVirtualBase_SetVtable), the destructor is the
   empty out-of-line ReadingList_ReturnSelf. */
struct PuClock {
    void *vtable;
    PuClock() { VtPureVirtualBase_SetVtable(&vtable); vtable = vtbl_ClockVar; }
    ~PuClock() { ReadingList_ReturnSelf(this); }
    TimeBase *operator->() { return (TimeBase *)this; }
};

/* Entity::GetMap with its inner accessor left out of line. */
#define PU_MAP(e) ((e)->hasOwnPos ? (e)->ownMap : Player_EntityPosMap(Entity_GetPosConst(e)))

/* Map ids >= 10 are inside buildings (Map_IsIndoors). */
/* [PU2] a clock temporary of the function itself (its slot lies above the hour tests' clocks). */
#define PU_IS_OUTSIDE(self) (PuClock(), Map_IsIndoors(PU_MAP(self)) ? FALSE : TRUE)

#define PU_HOUR() (PuClock()->GetTime() / 1500 % 24)
#define PU_MINUTE() (PuClock()->GetTime() / 25 % 60)

/* [PU2] the whole function exceeds mwcc's default inline budget (PuMsg / PuClock went out of line). */
#pragma inline_max_total_size(100000)
/* State message as built in Player_Update: constructor and destructor out of line. */
struct PuMsg {
    u8 b[0x28];
    PuMsg(int type) { Player_InitStateMsg((StateMsg *)this, type); }
    ~PuMsg() { StateMsg_Dtor(this); }
};
inline void PU_Post(StateMachine *sm, int type) {
    PuMsg msg(type);
    StateMachine_Message(sm, (StateMsg *)&msg);
}

/* s8 at +9 of the GameData+0x5E64 record of entity 0x34 + i. */
#define PU_PET9(i) (*(s8 *)&g_GameData->sub5E64.recs[i].unk8[1])

struct Pu1EC {
    u8 unk0[0xc];
    int unkC;
};

inline u8 PU_Attr(Map *map, s32 x, s32 y) {
    return Map_GetAttr(map, Player_PosToCell(x), Player_PosToCell(y));
}

/* Id of the field state machine's current state (State::id). */
#define PU_STATE(self) (((const State *)IArrayU8_Front(&(self)->sm->buf))->id)

inline BOOL PU_200Busy(Player *self) {
    return *(u16 *)(self->unk200 + 0x9c) != 0;
}

/* [GY] Code-neutral pass-1 block boundary: the front end keeps dead floating-point assignments, the
   back end deletes them before register allocation, but each double costs 4 pcodes at instruction
   selection, so 21 of them push the arm past mwcc's 100-pcode block limit (scheduling.md [SH2], [GY])
   and the ShowToolIcon arguments are scheduled in a fresh block as in the ROM. No code is emitted. */
static inline void PU_SplitBlock(void) {
    double d0 = 0.0, d1 = 0.0, d2 = 0.0, d3 = 0.0, d4 = 0.0, d5 = 0.0, d6 = 0.0, d7 = 0.0, d8 = 0.0,
           d9 = 0.0, d10 = 0.0, d11 = 0.0, d12 = 0.0, d13 = 0.0, d14 = 0.0, d15 = 0.0, d16 = 0.0,
           d17 = 0.0, d18 = 0.0, d19 = 0.0, d20 = 0.0;
}
/* After an action: the queued next action (unk646, 0x22 = none) and animation (loadedAnim, 0x4C = none). */
#define PU_NEXT_ACTION(self, dir, ELSE)                         \
    Player_SetAnim(self, dir, 0, 0);                            \
    if ((self)->unk646 != 0x22) {                               \
        Player_SetAction(self, (self)->unk646);                 \
        if ((self)->loadedAnim != 0x4c) {                           \
            Player_SetAnim(self, dir, (self)->loadedAnim, 0);       \
            (self)->loadedAnim = 0x4c;                              \
        }                                                       \
        (self)->unk646 = 0x22;                                  \
    } else {                                                    \
        ELSE                                                    \
    }

/* Player+0x2E4 (watering can?): position of the item put down. */
struct PuCan {
    u8 unk0[0x1c];
    s32 x;   /* 0x1C (Player+0x300) */
    s32 y;   /* 0x20 (Player+0x304) */
};
#define PU_CAN(self) ((PuCan *)(self)->toolState)
/* ---- PU-A helpers (cases 1, 17, 18, 20, 5..9) ---- */

/* Stack image of a StateMsg as Player_Update builds it: the constructor (Player_InitStateMsg) and
   the destructor (StateMsg_Dtor) are out of line here. */
struct PA_Msg {
    u8 b[0x28];
};

/* Message `type_` to the field state machine (loaded first). */
#define PA_POST(sm_, type_) \
    do { \
        StateMachine *pa_sm = (sm_); \
        PA_Msg pa_msg; \
        Player_InitStateMsg((StateMsg *)&pa_msg, type_); \
        StateMachine_Message(pa_sm, (StateMsg *)&pa_msg); \
        StateMsg_Dtor((StateMsg *)&pa_msg); \
    } while (0)

/* Switch to the queued action (unk646) and play the queued boy.bin animation (loadedAnim). */
#define PA_NEXT_ACTION() \
    Player_SetAction(self, self->unk646); \
    if (self->loadedAnim != 0x4c) { \
        Player_SetAnim(self, dir, self->loadedAnim, 0); \
        self->loadedAnim = 0x4c; \
    } \
    self->unk646 = 0x22;

/* Watering-can object at Player+0x2E4 (ToolUse_Update): target position at +0x1C / +0x20. */
struct PA_Tool2E4 {
    u8 unk0[0x1c];
    s32 x;      /* 0x1C (Player+0x300) */
    s32 y;      /* 0x20 (Player+0x304) */
};
#define PA_TOOL(self) ((PA_Tool2E4 *)(self)->toolState)

/* End of a tool action (after Player_OnToolUse): the queued action, else hold the item again. */
#define PA_TOOL_DONE_REST() \
    Player_SetAnim(self, dir, 0, 0); \
    if (self->unk646 != 0x22) { \
        PA_NEXT_ACTION(); \
    } else { \
        Player_SetAction(self, 0); \
    }

static inline u8 PA_AttrAt(Map *m, s32 x, s32 y) { return Map_GetAttr(m, Player_PosToCell(x), Player_PosToCell(y)); }
#define PA_ATTR(x_, y_) PA_AttrAt(self->map, x_, y_)
#define PA_6B4(self) ((self)->unk6B4)  /* int since the shared Player.h edit */

/* Argument of state 0x2B (fishing screen?): copied into StateArg::sub by PlayerArg10_Copy. */
struct PA_Arg10 {
    PlayerArg10 a;
    PA_Arg10(int k) {
        u32 *p = (u32 *)this;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        a.unk0 = -1;
        a.unk2 = -1;
        a.unk4 = -1;
        a.unk6 = -1;
        a.unk8 = 0;
        a.unk9 = 0;
        a.unkA = k;
    }
};

/* [PU2] the 0x10-byte argument is a local of an inline (its slot lies among the depth-1 messages). */
inline void PA_SetArg10(StateArg *sa, int k) {
    PlayerArg10_Copy((PlayerArg10 *)&sa->sub, &PA_Arg10(k).a);
}

/* The fish bites: state of the state machine saved, the fishing screen is entered. */
#define PA_FISH_BITE() \
    Sound_PlaySeq(0xa8, 3); \
    GameFlag_Set(0x76b); \
    PA_6B4(self) = ((const State *)IArrayU8_Front(&self->sm->buf))->id; \
    if (self->unk337[2]) { \
        Player_SetAction(self, 0xa); \
    } else { \
        Player_SetAction(self, 9); \
        self->unk6AC[0] = 1; \
        Fade_Start(6, 1, 0); \
    }
#define PA_RUN(script_) ScriptMgr_RunScript(&self->scene->runner, script_, 0, 0, 0, 0, 0, 0, 0)

/* A pressed, not blocked (unk33D) */
#define PA_PRESSED(bits_) ((g_KeysPressed & (bits_)) && !self->unk33D)

/* Case 1 (holding an item): use the tile in front (maker on map 0x35, map areas 0x40, map 1 spots).
   Written twice in the ROM (maps 0x30/0x25/4, and every map while no script context is set). */
#define PA_FRONT_TILE() \
    switch (dir) { \
    case 0: \
        fx = self->x; \
        fy = self->y - 0x1000; \
        break; \
    case 1: \
        fx = self->x + 0x1000; \
        fy = self->y; \
        break; \
    case 2: \
        fx = self->x; \
        fy = self->y + 0x1000; \
        break; \
    case 3: \
        fx = self->x - 0x1000; \
        fy = self->y; \
        break; \
    } \
    attr = PA_AttrAt(self->map, fx, fy); \
    if (PU_MAP(self) == 0x35) { \
        int idx = MapArea_FindIndex35(fx, fy); \
        if (idx != -1 && idx != -2 && (attr & 0xf0) == 0x40) { \
            if (self->data->held.id != 0x18d) { \
                return; \
            } \
            self->unk638 = 0; \
            self->unk639 = 0; \
            self->troughSlot = -1; \
            self->unk63B = 0; \
            self->unk63C = -1; \
            self->unk634 = 0; \
            if (!Maker_IsFree(idx)) { \
                return; \
            } \
            Player_SetAnim(self, dir, 0x2b, 0); \
            Player_SetAction(self, 0xd); \
            Player_SetNextAction(self, 0x22); \
            self->unk63C = idx; \
            return; \
        } \
    } \
    kind = attr & 0xf0; \
    if (kind == 0x40) { \
        int area = MapArea_GetId(fx, fy, Entity_GetPos(self)->map); \
        if (area == 0x1cf) { Player_StartPutDown(self); return; } \
        if (area == 0x20b) { PA_RUN(0x20b); self->unk31D_0[5] = 1; return; } \
        if (area == 0x1bf) { PA_RUN(0x1bf); self->unk31D_0[5] = 1; return; } \
        if (area != 0x1ca && area != 0x1cb && area != -1) { \
            PA_RUN(MapArea_GetId(fx, fy, Entity_GetPos(self)->map)); \
            Player_SetAnim(self, dir, 0x23, 0); \
            return; \
        } \
    } \
    if (Entity_GetPos(self)->map == 1) { \
        switch (kind) { \
        case 0x60: \
            if (!GetEventFlag(0x49)) { \
                PA_RUN(0x49); \
                return; \
            } \
            break; \
        case 0x70: \
            PA_RUN(0x1cb); \
            return; \
        case 0x80: \
        case 0x90: \
            break; \
        } \
    }
/* State message as built in Player_Update (constructor/destructor out of line). */
struct PB_Msg {
    u8 b[0x28];
};
#define PB_POST(type)                                       \
    {                                                       \
        StateMachine *sm_ = self->sm;                       \
        PB_Msg msg_;                                        \
        Player_InitStateMsg((StateMsg *)&msg_, type);       \
        StateMachine_Message(sm_, (StateMsg *)&msg_);       \
        StateMsg_Dtor(&msg_);                               \
    }
/* Shared by the fishing cases 10/11: the held item is set (catch shown over the head). */
#define PB_FISH_HELD()                                                                   \
    if (self->data->held.id == -1) {                                                     \
        break;                                                                           \
    }                                                                                    \
    Fishing_Resolve(&self->fishing);                                                     \
    Player_SetAnim(self, dir, 10, 0);                                                    \
    self->vfunc18();                                                                     \
    Player_LoadItemPalette(self, self->data->held.id, self->data->held.variant);         \
    Player_HoldItem(&self->held, &self->data->held, self->x, self->y);                   \
    self->held.icon.flags &= ~1;                                                         \
    Player_SetAnim(self, dir, 0x23, 0);                                                  \
    Player_SetAction(self, 1);
/* Fishing ended without a catch. */
#define PB_FISH_END()                                \
    Player_SetAnim(self, dir, 10, 0);                \
    if (self->unk337[2]) {                           \
        Player_SetAction(self, 4);                   \
    } else {                                         \
        Player_SetAction(self, 9);                   \
        self->unk646 = 4;                            \
        Fade_Start(6, 1, 0);                         \
        self->unk6AC[0] = 1;                         \
    }
/* Cases 12/13: the lifted object has landed. */
#define PB_LANDED()                                          \
    if (self->held.bob.unk1 == 0 && self->carry.bob.unk1 == 0) { \
        break;                                               \
    }                                                        \
    Player_SetAnim(self, dir, 0, 0);                         \
    self->unk200[0xa0] = 0;                                  \
    if (self->unk646 != 0x22) {                              \
        Player_SetAction(self, self->unk646);                \
        if (self->loadedAnim != 0x4c) {                          \
            Player_SetAnim(self, dir, self->loadedAnim, 0);      \
            self->loadedAnim = 0x4c;                             \
        }                                                    \
        self->unk646 = 0x22;                                 \
    } else {                                                 \
        Player_SetAction(self, 0);                           \
    }                                                        \
    self->held.bob.unk1 = 0;                                 \
    self->carry.bob.unk1 = 0;
/* Case 3 (tool use: charge while held, use on release) helpers. Player+0x2E4: the tool target
   record (ToolUse_Start(rec, tool id)). */
struct PB3_ToolTarget {
    u8 unk0;        /* 0x00 (Player+0x2E4) */
    u8 level;       /* 0x01: charge level (Player::unk656) */
    u8 unk2;
    s8 dir;         /* 0x03: facing direction */
    int x;          /* 0x04: tile x */
    int y;          /* 0x08: tile y */
    int x2;         /* 0x0C */
    int y2;         /* 0x10 */
    s16 tx;         /* 0x14 (Player+0x2F8) */
    s16 ty;         /* 0x16 */
    int map;        /* 0x18 (Player+0x2FC) */
};
/* StateMsg as built by the out-of-line constructor Player_InitStateMsg. */
struct PB3_Msg {
    void *vtable;
    int type;
    u8 rest[0x20];
};
#define PB3_TGT(s)((PB3_ToolTarget *)(s)->toolState)
#define PB3_RUN(s, id) ScriptMgr_RunScript(&(s)->scene->runner, (id), 0, 0, 0, 0, 0, 0, 0)
/* Brushing count events 0x6D / 0x6E / 0x6F (50 / 350 / 900 animals brushed). */
#define PB3_BRUSH_EVENTS(s, n) \
    GameVar_Add(0xb6, 1); \
    n = GameVar_Get(0xb4) + GameVar_Get(0xb6); \
    if (n >= 50 && !GetEventFlag(0x6d)) { \
        PB3_RUN(s, 0x6d); \
    } else if (n >= 0x15e && !GetEventFlag(0x6e)) { \
        PB3_RUN(s, 0x6e); \
    } else if (n >= 900 && !GetEventFlag(0x6f)) { \
        PB3_RUN(s, 0x6f); \
    }
/* One use of the held item is spent; the last one empties the slot. */
#define PB3_USE_ITEM(s) \
    (s)->data->item18.unk3--; \
    if ((s)->data->item18.unk3 == 0) { \
        (s)->data->item18 = s_EmptyItem; \
    }
static inline int PU_Action(Player *p) { return p->action; }
// 0x020feb68
void Player_Update(Player *self) {
    static s8 wait;
    static u8 unused;
    s16 tid;
    s8 tvar;
    s8 tu3;
    int dir = Entity_GetPos(self)->dir;
    s8 side;
    int action = PU_Action(self);
    int anim = self->animSet;
    s32 x;
    s32 y;
    BOOL t;
    self->flags31D[0x1D] = 1;
    if (((const State *)IArrayU8_Front(&self->sm->buf))->id >= 0x41) {
        return;
    }
    if (self->map->id != Entity_GetPos(self)->map) {
        return;
    }
    if (self->unk690 != -1) {
        if (PU_IS_OUTSIDE(self)) {
            self->unk694++;
            if (self->unk694 >= self->unk690) {
                Player_AddStaminaByKind(self, (u8)self->staminaKind);
                self->unk694 = 0;
            }
        }
    }
    if (self->unk692 != -1) {
        if (PU_IS_OUTSIDE(self)) {
            self->unk696++;
            if (self->unk696 >= self->unk692) {
                Player_AddFatigueByKind(self, (u8)self->fatigueKind);
                self->unk696 = 0;
            }
        }
    }
    (t = PU_HOUR() == 0) && (t = PU_MINUTE() == 0);
    if (t && !self->flags31D[1]) {
        Player_AddFatigueByKind(self, 3);
        self->flags31D[1] = 1;
    }
    (t = PU_HOUR() == 2) && (t = PU_MINUTE() == 0);
    if (t && !self->flags31D[2]) {
        Player_AddFatigueByKind(self, 4);
        self->flags31D[2] = 1;
    }
    (t = PU_HOUR() == 4) && (t = PU_MINUTE() == 0);
    if (t && !self->flags31D[3]) {
        Player_AddFatigueByKind(self, 5);
        self->flags31D[3] = 1;
    }
    (t = PU_HOUR() == 5) && (t = PU_MINUTE() == 59);
    if (t && !self->flags31D[4]) {
        Player_AddFatigueByKind(self, 6);
        self->flags31D[4] = 1;
    }
    if (Entity_GetPos(self)->map == 0x3b && MineCreature_NoneLeft(self->mineCreatures) && !GetEventFlag(0x456)) {
        ScriptMgr_RunScript(&self->scene->runner, 0x456, 0, 0, 0, 0, 0, 0, 0);
    }
    if (Entity_GetPos(self)->map > 0x39 && Entity_GetPos(self)->map < 0x41) {
        if (self->data->maxFatigue == self->data->fatigue) {
            if (!GameFlag_Test(0x796)) {
                GameFlag_Set(0x796);
                Money_PayPendingIncome();
            }
            ScriptMgr_RunScript(&self->scene->runner, 0x270, 0, 0, 0, 0, 0, 0, 0);
            return;
        }
        if (self->unk325 == 0) {
            Player_CheckCreatureHit(self);
            if (self->action == 0x1f) {
                return;
            }
        } else if (self->unk325) {
            self->unk325--;
        }
        if (Mine_RunFloorEvent(self)) {
            return;
        }
    }
    switch (action) {
    case 0:
        if (self->riding == 1 && self->ridingEntity == 0x34) {
            self->riding = 0;
            self->unk200[0xa0] = 0;
        }
        if (self->data->item18Set == 1) {
            if (self->data->item18.id == -1) {
                self->itemIcon.item = NULL;
            } else {
                Player_SetAnim(self, dir, 6, 0);
                Player_SetAction(self, 4);
                Player_SetNextAction(self, 0);
                PU_SplitBlock();
                Player_LoadToolPalette(self);
                Player_ShowToolIcon(&self->itemIcon, &self->data->item18, self->x, self->y);
                self->data->item18Set = 0;
                Player_LoadToolAnims(self);
            }
            self->data->item18Set = 0;
            break;
        }
        if (self->itemIcon.icon.flags & 1) {
            self->itemIcon.icon.flags &= ~1;
        }
        if (self->data->heldSet == 1) {
            if (self->data->held.id != -1) {
                Player_SetAnim(self, dir, 0x1f, 0);
                Player_SetAction(self, 4);
                Player_SetNextAction(self, 1);
                Player_HoldItem(&self->held, &self->data->held, self->x, self->y);
                self->held.icon.flags &= ~1;
            }
            self->data->heldSet = 0;
            break;
        }
        if (self->data->accessorySet == 1) {
            Player_ShowAccessoryPanel(self);
            Player_ApplyAccessory(self);
            self->data->accessorySet = 0;
            break;
        }
        if (PlayerEvent_CheckPending(self)) {
            return;
        }
        if ((g_KeysHeld & 2) && !self->unk33D) {
            if ((s8)((Pu1EC *)self->unk1EC)->unkC == 0 && !PU_200Busy(self)) {
                Player_UpdateRun(self, 2);
                dir = Entity_GetPos(self)->dir;
                self->unk65A = 1;
            } else {
                Player_UpdateWalk(self, 0x1c);
                dir = Entity_GetPos(self)->dir;
            }
        } else {
            if ((s8)((Pu1EC *)self->unk1EC)->unkC == 0 && !PU_200Busy(self)) {
                Player_UpdateWalk(self, 1);
                dir = Entity_GetPos(self)->dir;
            } else {
                Player_UpdateWalk(self, 0x1c);
                dir = Entity_GetPos(self)->dir;
            }
        }
        if ((g_KeysPressed & 1) && !self->unk33D) {
            side = Player_GetHorseSide(self);
            u8 pdir = Player_EntityPosDir(Entity_GetPosConst(self));
            if (self->data->accessory.id != 0x12e) {
                if (side != 0 && EventFlag_Is26ESet()) {
                    u8 hdir;
                    CharaGfx_FreeStreamed();
                    CharaGfx_Stream(0x11);
                    CharaGfx_Stream(0x12);
                    CharaGfx_Stream(0x14);
                    CharaGfx_Stream(0xd);
                    CharaGfx_Stream(0x13);
                    side--;
                    if (side == 0) {
                        hdir = pdir + 1;
                    } else if (side == 1) {
                        hdir = pdir + 3;
                    }
                    Player_SetAnim(self, dir, 0x25, (u8)side);
                    Entity_SetDir(FieldScene_GetEntity(self->scene, 0x34), hdir & 3);
                    Player_SetAction(self, 0x10);
                    break;
                }
            } else if (PU_PET9(0) == 0 && side != 0 && EventFlag_Is26ESet()) {
                self->riding = 1;
                self->ridingEntity = 0x34;
                Player_SetAnim(self, dir, 0, 0);
                ScriptMgr_RunScript(&self->scene->runner, 0x44c, 0x34, Entity_GetPos(self)->map, -1, 0, 0, 0, 0);
                self->unk200[0xa0] = 1;
                return;
            }
        }
        self->unk32C[0] = 0;
        if ((g_KeysPressed & 1) && !self->unk33D && dir == 0) {
            if ((PU_Attr(self->map, self->x, self->y - 0x800) & 0xf0) == 0x20) {
                self->unk32C[0] = 1;
                Player_SetAnim(self, dir, 1, 0);
                return;
            }
        }
        if ((g_KeysPressed & 1) && !self->unk33D && !Fade_IsActive(1) && !Fade_IsActive(0)) {
            self->unk63F = 0;
            if (Player_IsFacingEntity(self, 0x35)) {
                if (self->data->accessory.id == 0x12e && PU_PET9(1) == 0) {
                    Player_SetAnim(self, Player_EntityPosDir(Entity_GetPosConst(self)), 0x20, 0);
                    Player_SetAction(self, 0xc);
                    Player_SetNextAction(self, 1);
                    Player_StartCarry(&self->carry, 0x35);
                    self->data->unk18 = 0x35;
                    self->data->held.id = 0x191;
                    self->data->held.variant = 1;
                    self->data->held.unk3 = 1;
                    PU_Post(self->sm, 0xb);
                    self->riding = 1;
                    self->ridingEntity = 0x35;
                    return;
                }
            } else if (Player_IsFacingEntity(self, 0x36) && self->data->accessory.id == 0x12e && PU_PET9(2) == 0) {
                Player_SetAnim(self, Player_EntityPosDir(Entity_GetPosConst(self)), 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
                Player_StartCarry(&self->carry, 0x36);
                self->data->unk18 = 0x36;
                self->data->held.id = 0x190;
                self->data->held.variant = 1;
                self->data->held.unk3 = 1;
                PU_Post(self->sm, 0xb);
                self->riding = 1;
                self->ridingEntity = 0x36;
                return;
            }
            int who = Player_FindTalkTarget(self);
            if (who != -1) {
                int script = Player_GetTalkScript(self, who);
                if (script != -1) {
                    if (who < 0x34) {
                        Player_SetAnim(self, dir, 0, 0);
                        ScriptMgr_RunScript(&self->scene->runner, script, 0, 0, 0, 0, 0, 0, 0);
                        HumanNpcList_HaltNpc(self->humanNpcList, who);
                        return;
                    }
                    if (!SpriteWork_TryTalkTo(self->spriteWork, who)) {
                        break;
                    }
                    Player_SetAnim(self, dir, 0, 0);
                    ScriptMgr_RunScript(&self->scene->runner, script, 0, 0, 0, 0, 0, 0, 0);
                    return;
                }
            }
            int id;
            if (self->data->accessory.id == 0x12e && FarmAnimal_ListCanPickUpFacing(self->unk1EC, &id)) {
                u32 kind = g_GameData->animals[id - 0x37].kind;
                if ((u8)(s8)(kind - 1) <= 1) {
                    Player_SetAnim(self, dir, 0, 0);
                    ScriptMgr_RunScript(&self->scene->runner, 0x44c, id, Entity_GetPos(self)->map, -1, 0, 0, 0, 0);
                    break;
                }
                Player_SetAnim(self, dir, 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
                Player_StartCarry(&self->carry, id);
                self->data->unk18 = id;
                switch (kind) {
                case 3:
                    if (g_GameData->animals[id - 0x37].growthDays < 7) {
                        self->data->held.id = 0x192;
                    } else {
                        self->data->held.id = 0x193;
                    }
                    break;
                case 4:
                    if (g_GameData->animals[id - 0x37].growthDays < 7) {
                        self->data->held.id = 0x194;
                    } else {
                        self->data->held.id = 0x195;
                    }
                    break;
                }
                self->data->held.variant = 1;
                self->data->held.unk3 = 1;
                self->riding = 1;
                self->ridingEntity = id;
                break;
            }
            int aid = FarmAnimal_ListFindFacing(self->unk1EC);
            if (aid != -1) {
                int ent = aid + 0x37;
                Player_SetAnim(self, dir, 0, 0);
                if (PU_STATE(self) < 0x32 || PU_STATE(self) > 0x3d) {
                    FarmAnimal_ListPet(self->unk1EC, self->scene, aid);
                }
                u32 kind = g_GameData->animals[ent - 0x37].kind;
                if (kind == 1 || kind == 2) {
                    break;
                }
                Player_SetAnim(self, dir, 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
                Player_StartCarry(&self->carry, ent);
                self->data->unk18 = ent;
                switch (kind) {
                case 3:
                    if (g_GameData->animals[ent - 0x37].growthDays < 7) {
                        self->data->held.id = 0x192;
                    } else {
                        self->data->held.id = 0x193;
                    }
                    break;
                case 4:
                    if (g_GameData->animals[ent - 0x37].growthDays < 7) {
                        self->data->held.id = 0x194;
                    } else {
                        self->data->held.id = 0x195;
                    }
                    break;
                }
                self->data->held.variant = 1;
                self->data->held.unk3 = 1;
                PU_Post(self->sm, 0xb);
                return;
            }
        }
        if ((g_KeysPressed & 1) && !self->unk33D) {
            Entity_GetPos(self);
            if (Entity_GetPos(self)->map == 0x30 || Entity_GetPos(self)->map == 0x25 || Entity_GetPos(self)->map == 4) {
                switch (dir) {
                case 0:
                    x = self->x;
                    y = self->y - 0x1000;
                    break;
                case 1:
                    x = self->x + 0x1000;
                    y = self->y;
                    break;
                case 2:
                    x = self->x;
                    y = self->y + 0x1000;
                    break;
                case 3:
                    x = self->x - 0x1000;
                    y = self->y;
                    break;
                }
                int attr = PU_Attr(self->map, x, y) & 0xf0;
                if (attr == 0x40) {
                    int area = MapArea_GetId(x, y, Entity_GetPos(self)->map);
                    if (area == 0x20b) {
                        ScriptMgr_RunScript(&self->scene->runner, 0x20b, 0, 0, 0, 0, 0, 0, 0);
                        self->flags31D[5] = 1;
                        return;
                    }
                    if (area == 0x1bf) {
                        ScriptMgr_RunScript(&self->scene->runner, 0x1bf, 0, 0, 0, 0, 0, 0, 0);
                        self->flags31D[5] = 1;
                        return;
                    }
                    if (area != 0x1ca && area != 0x1cb && area != -1 && !Fade_IsActive(1) && !Fade_IsActive(0)) {
                        Player_RunScript(self, area);
                        return;
                    }
                    Player_SetAnim(self, dir, 0, 0);
                }
                if (Entity_GetPos(self)->map == 1) {
                    switch (attr) {
                    case 0x60:
                        if (!GetEventFlag(0x49)) {
                            ScriptMgr_RunScript(&self->scene->runner, 0x49, 0, 0, 0, 0, 0, 0, 0);
                            return;
                        }
                        break;
                    case 0x70:
                        ScriptMgr_RunScript(&self->scene->runner, 0x1cb, 0, 0, 0, 0, 0, 0, 0);
                        return;
                    case 0x80:
                    case 0x90:
                        break;
                    }
                }
            } else if (self->scene->runner.context == 0) {
                switch (dir) {
                case 0:
                    x = self->x;
                    y = self->y - 0x1000;
                    break;
                case 1:
                    x = self->x + 0x1000;
                    y = self->y;
                    break;
                case 2:
                    x = self->x;
                    y = self->y + 0x1000;
                    break;
                case 3:
                    x = self->x - 0x1000;
                    y = self->y;
                    break;
                }
                int attr = PU_Attr(self->map, x, y) & 0xf0;
                if (attr == 0x40) {
                    int area = MapArea_GetId(x, y, Entity_GetPos(self)->map);
                    if (area == 0x20b) {
                        ScriptMgr_RunScript(&self->scene->runner, 0x20b, 0, 0, 0, 0, 0, 0, 0);
                        self->flags31D[5] = 1;
                        return;
                    }
                    if (area == 0x1bf) {
                        ScriptMgr_RunScript(&self->scene->runner, 0x1bf, 0, 0, 0, 0, 0, 0, 0);
                        self->flags31D[5] = 1;
                        return;
                    }
                    if (area != 0x1ca && area != 0x1cb && area != -1) {
                        Player_RunScript(self, area);
                        return;
                    }
                    Player_SetAnim(self, dir, 0, 0);
                }
                if (Entity_GetPos(self)->map == 1) {
                    switch (attr) {
                    case 0x60:
                        if (!GetEventFlag(0x49)) {
                            ScriptMgr_RunScript(&self->scene->runner, 0x49, 0, 0, 0, 0, 0, 0, 0);
                            return;
                        }
                        break;
                    case 0x70:
                        ScriptMgr_RunScript(&self->scene->runner, 0x1cb, 0, 0, 0, 0, 0, 0, 0);
                        return;
                    case 0x80:
                    case 0x90:
                        break;
                    }
                }
            }
        }
        if ((g_KeysPressed & 1) && !self->unk33D) {
            int pdir = Player_EntityPosDir(Entity_GetPosConst(self));
            s32 y = self->y;
            s32 x = self->x;
            if (Player_IsBasketInReach(&self->unk108.sprite, x, y, pdir, Entity_GetPos(self)->map)) {
                Player_SetAnim(self, Player_EntityPosDir(Entity_GetPosConst(self)), 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
                Player_PickUpBasket(&self->unk108.sprite, &self->data->held, &self->held.item);
                self->data->held.id = 0x188;
                self->data->held.variant = 1;
                self->data->held.unk3 = 1;
                PU_Post(self->sm, 0xb);
                return;
            }
            if (Player340_IsInReach(&self->unk340.sprite, self->x, self->y, Player_EntityPosDir(Entity_GetPosConst(self)), -1)) {
                Player_SetAnim(self, Player_EntityPosDir(Entity_GetPosConst(self)), 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
                self->data->held.id = 0x187;
                self->data->held.variant = 0;
                self->data->held.unk3 = 1;
                Player_HoldItem(&self->held, &self->data->held, GameData_8E40()->x, GameData_8E40()->y);
                GameData_8E40()->x = -1;
                GameData_8E40()->y = -1;
                g_GameData->unk8E40[4] = 1;
                GameData_8E40()->state = 0;
                self->unk340.sprite.visFlags &= ~1;
                self->unk200[0x186] = 1;
                PU_Post(self->sm, 0xb);
                return;
            }
            if (Player_IsFacingEntity(self, 0x35)) {
                Player_SetAnim(self, Player_EntityPosDir(Entity_GetPosConst(self)), 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
                Player_StartCarry(&self->carry, 0x35);
                self->data->unk18 = 0x35;
                self->data->held.id = 0x191;
                self->data->held.variant = 1;
                self->data->held.unk3 = 1;
                PU_Post(self->sm, 0xb);
                return;
            }
            if (Player_IsFacingEntity(self, 0x36)) {
                Player_SetAnim(self, Player_EntityPosDir(Entity_GetPosConst(self)), 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
                Player_StartCarry(&self->carry, 0x36);
                self->data->unk18 = 0x36;
                self->data->held.id = 0x190;
                self->data->held.variant = 1;
                self->data->held.unk3 = 1;
                PU_Post(self->sm, 0xb);
                return;
            }
            if (FarmAnimal_ListPickUpEgg(self->unk1EC, &self->data->held, &self->held.icon.x, &self->held.icon.y)) {
                Player_SetAnim(self, Player_EntityPosDir(Entity_GetPosConst(self)), 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
                Player_HoldItem(&self->held, &self->data->held, self->held.icon.x, self->held.icon.y);
                PU_Post(self->sm, 0xb);
                return;
            }
            if (Player_IsFacingMapMarker(self)) {
                ScriptMgr_RunScript(&self->scene->runner, 0x27d, 0, 0, 0, 0, 0, 0, 0);
                return;
            }
            if (Player_PickUpFrontTileItem(self)) {
                Player_SetAnim(self, Player_EntityPosDir(Entity_GetPosConst(self)), 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
                return;
            }
        }
        if (self->data->accessory.id == 0x12f && (g_TouchFlags & 0x10)) {
            if (PU_STATE(self) == 4 && self->unk31C) {
                self->unk337[0] = 1;
            }
            self->unk31C = 0;
        }
        if (((g_KeysPressed & 0x800) || self->unk337[0]) && !self->unk33D) {
            if (self->scene->runner.context != 0) {
                return;
            }
            self->unk336 = 0;
            if (self->data->accessory.id == 0x12f) {
                self->unk337[0] = 0;
            }
            if (self->data->item18.id == -1) {
                break;
            }
            Player_LoadToolPalette(self);
            Player_SetAction(self, 3);
            self->unk656 = 0;
            switch (self->data->item18.id) {
            case 0:
                Player_SetAnim(self, dir, 0x37, self->unk656);
                break;
            case 1:
                Player_SetAnim(self, dir, 0x38, self->unk656);
                break;
            case 2:
                Player_SetAnim(self, dir, 0x39, self->unk656);
                break;
            case 3:
                Player_SetAnim(self, dir, 0x3a, self->unk656);
                break;
            case 4:
                Player_SetAnim(self, dir, 0x3b, self->unk656);
                break;
            case 5: {
                u8 attr;
                switch (dir) {
                case 0:
                    attr = PU_Attr(self->map, self->x, self->y - 0x1000);
                    break;
                case 1:
                    attr = PU_Attr(self->map, self->x + 0x1000, self->y);
                    break;
                case 2:
                    attr = PU_Attr(self->map, self->x, self->y + 0x1000);
                    break;
                case 3:
                    attr = PU_Attr(self->map, self->x - 0x1000, self->y);
                    break;
                }
                switch (attr & 0xf0) {
                case 0x60:
                case 0x70:
                case 0x80:
                case 0x90:
                    Player_SetAnim(self, dir, 0x31, 0);
                    WateringCan_Fill(self->toolState, self->data->item18.variant);
                    GameFlag_Set(0x76b);
                    ToolExp_Add(self->data->item18.id, GameFlag_Test(0x76b) * 100 + 100);
                    Player_SetAction(self, 4);
                    Sound_PlaySeq(0x92, 3);
                    PU_Post(self->sm, 0xb);
                    break;
                default:
                    if (self->data->item18.variant <= 4) {
                        if (GameData_GetSub7420(Player_GetGameData())->unk2) {
                            Player_SetAnim(self, dir, 0x3d, self->unk656);
                        } else {
                            Player_SetAction(self, 0);
                        }
                    } else {
                        if (GameData_GetSub7420(Player_GetGameData())->unk3) {
                            Player_SetAnim(self, dir, 0x3d, self->unk656);
                        } else {
                            Player_SetAction(self, 0);
                        }
                    }
                    break;
                }
                break;
            }
            case 6:
                Player_SetAnim(self, dir, 0, 0);
                break;
            case 7:
                Player_SetAnim(self, dir, 0, 0);
                break;
            case 8:
                Player_SetAnim(self, dir, 0x3c, self->unk656);
                break;
            case 9:
                Player_SetAnim(self, dir, 0, 0);
                break;
            case 10:
                Player_SetAnim(self, dir, 0, 0);
                break;
            case 11:
                Player_SetAnim(self, dir, 0, 0);
                break;
            case 12:
                Player_SetAnim(self, dir, 0, 0);
                break;
            case 0xc7: case 0xc8: case 0xc9: case 0xca: case 0xcb: case 0xcc: case 0xcd: case 0xce:
            case 0xcf: case 0xd0: case 0xd1: case 0xd2: case 0xd3: case 0xd4: case 0xd5: case 0xd6:
            case 0xd7: case 0xd8: case 0xd9: case 0xda: case 0xdb: case 0xdc: case 0xdd: case 0xde:
            case 0xdf: case 0xe0: case 0xe1: case 0xe2:
                Player_SetAnim(self, dir, 0, 0);
                break;
            }
        }
        if ((g_KeysHeld & 0x100) && !self->unk33D) {
            Player_SetAnim(self, dir, 0, 0);
            Player_SetAction(self, 2);
            self->unk324 = 0;
        }
        if ((g_KeysPressed & 0x200) && !self->unk33D) {
            if (anim == 0x1c) {
                Player_SetAnim(self, dir, 1, 0);
                *(u16 *)(self->unk200 + 0x9c) = 0;
                *(u16 *)(self->unk200 + 0x9e) = 0;
            }
            Player_SetAnim(self, dir, 0x35, 0);
            Player_SetAction(self, 4);
            Player_SetNextAction(self, 0);
            if (self->scene->runner.context == 0) {
                if (EventFlag_Is26ESet()) {
                    Horse_NoticePlayer(self->unk200);
                }
                Pet35_NoticePlayer(self->unk200 + 0xac);
                Pet36_NoticePlayer(self->unk200 + 0x188);
                for (int i = 1; i < 0x34; i++) {
                    int dx = (self->x >> 8) - (FieldScene_GetEntity(self->scene, i)->x >> 8);
                    int dy = (self->y >> 8) - (FieldScene_GetEntity(self->scene, i)->y >> 8);
                    if (dx <= 0x80 && dx >= -0x80 && dy <= 0x60 && dy >= -0x60) {
                        HumanNpcList_ReactToPlayer(self->humanNpcList, i);
                    }
                }
            }
            Sound_PlaySeq(0xa2, 3);
        }
        break;
    case 1:
#define fx x
#define fy y
        if (self->riding) {
            self->riding = 0;
            Player_SetAnim(self, dir, 0x23, 0);
            ScriptMgr_RunScript(&self->scene->runner, 0x44c, self->ridingEntity, Entity_GetPos(self)->map, -1, 0, 0, 0, 0);
            break;
        }
        if (self->data->item18Set == 1) {
            self->data->item18Set = 0;
            Player_LoadToolAnims(self);
            break;
        }
        if (self->data->heldSet == 1) {
            if (self->data->held.id == -1) {
                if (self->animSet != 0x2b) {
                    Player_SetAnim(self, dir, 0x1d, 0);
                }
                Player_SetAction(self, 4);
                Player_SetNextAction(self, 0);
                self->held.icon.flags &= ~1;
                self->held.item = NULL;
            } else {
                Player_SetAnim(self, dir, 0x1e, 0);
                Player_SetAction(self, 4);
                Player_SetNextAction(self, 1);
                Player_HoldItem(&self->held, &self->data->held, self->x, self->y);
                self->held.icon.flags &= ~1;
            }
            self->data->heldSet = 0;
            break;
        }
        if (self->data->accessorySet == 1) {
            Player_ShowAccessoryPanel(self);
            Player_ApplyAccessory(self);
            self->data->accessorySet = 0;
            break;
        }
        if (self->data->held.id != -1) {
            self->held.icon.flags |= 1;
        }
        if (PlayerEvent_CheckPending(self)) {
            return;
        }
        if ((g_KeysHeld & 2) && !self->unk33D) {
            Player_UpdateRun(self, 0x22);
            dir = Entity_GetPos(self)->dir;
            self->unk65A = 1;
        } else {
            Player_UpdateWalk(self, 0x24);
            dir = Entity_GetPos(self)->dir;
        }
        if (PA_PRESSED(1)) {
            self->unk63F = 0;
            int who = Player_FindTalkTarget(self);
            if (who != -1) {
                int script = Player_GetTalkScript(self, who);
                if (script != -1) {
                    if (who < 0x34) {
                        Player_SetAnim(self, dir, 0x23, 0);
                        PA_RUN(script);
                        HumanNpcList_HaltNpc(self->humanNpcList, who);
                        return;
                    }
                    if (!SpriteWork_TryTalkTo(self->spriteWork, who)) {
                        break;
                    }
                    Player_SetAnim(self, dir, 0, 0);
                    PA_RUN(script);
                    return;
                }
            }
        }
        if (PA_PRESSED(1)) {
            u8 attr;
            int kind;
            Entity_GetPos(self);
            if (Entity_GetPos(self)->map == 0x30 || Entity_GetPos(self)->map == 0x25 || Entity_GetPos(self)->map == 4) {
                PA_FRONT_TILE();
            } else if (self->scene->runner.context == 0) {
                PA_FRONT_TILE();
            }
        }
        self->unk32C[0] = 0;
        if (PA_PRESSED(1) && dir == 0) {
            if ((PA_AttrAt(self->map, self->x, self->y - 0x800) & 0xf0) == 0x20) {
                self->unk32C[0] = 1;
                Player_SetAnim(self, dir, 0x24, 0);
                return;
            }
        }
        if (PA_PRESSED(1)) {
            s8 side = Player_GetHorseSide(self);
            Player_EntityPosDir(Entity_GetPosConst(self));
            if (side && EventFlag_Is26ESet() && Player_StartPutDown(self)) {
                self->unk63D = 1;
                self->unk200[0xa0] = 1;
                return;
            }
        }
        if (self->data->accessory.id == 0x12d && self->scene->runner.context == 0 && PA_PRESSED(1) &&
            self->data->unk18 == -1 && Item_GetSellPrice(self->held.item->id) && Item_FitsRucksack(self->held.item)) {
            Shipment_ShipItem(&g_GameData->shipment, self->held.item, 0, self->scene, 0);
            PU_Post(self->sm, 0x14);
            PU_Post(self->sm, 0xb);
            Player_SetAnim(self, dir, 0x2b, 0);
            Player_SetAction(self, 4);
            Player_SetNextAction(self, 0);
            Sound_PlaySeq(0xa9, 2);
            self->data->held = s_EmptyItem;
            self->held.icon.flags &= ~1;
            self->held.item = NULL;
            Player_LoadToolPalette(self);
            PU_Post(self->sm, 0xb);
            Fatigue_Add(1);
            return;
        }
        if (PA_PRESSED(1)) {
            u8 attr3;
            switch (dir) {
            case 0:
                attr3 = PA_AttrAt(self->map, self->x, self->y - 0xa00);
                break;
            case 1:
                attr3 = PA_AttrAt(self->map, self->x + 0x800, self->y);
                break;
            case 2:
                attr3 = PA_AttrAt(self->map, self->x, self->y + 0x800);
                break;
            case 3:
                attr3 = PA_AttrAt(self->map, self->x - 0xa00, self->y);
                break;
            }
            if ((attr3 & 0xf0) != 0x50 && Player_CanThrowHeldItem(self)) {
                self->unk6C0 = 1;
                Player_SetAnim(self, dir, 0x2b, 0);
                Player_SetAction(self, 0xd);
                Player_SetNextAction(self, 0x22);
            }
        }
        if (PA_PRESSED(0x800)) {
            RucksackViewObj view;
            RucksackView_Construct(&view);
            if (ItemView54_HasRoom(&view, &self->data->held, self->data->held.unk3) &&
                Item_FitsRucksack(&self->data->held)) {
                ItemView54_Add(&view, &self->data->held, self->data->held.unk3);
                self->data->held = s_EmptyItem;
                Player_SetAnim(self, dir, 0x1d, 0);
                self->loadedAnim = 0;
                Player_SetAction(self, 4);
                Player_SetNextAction(self, 0);
                self->held.icon.flags &= ~1;
                self->held.item = NULL;
                self->unk324 = 0;
                PU_Post(self->sm, 0xb);
            }
            _ZN18ScopedRucksackViewD1Ev(&view);
        }
        if (PA_PRESSED(0x400) && PlayerHeld_IsFood(self)) {
            int id = self->held.item->id;
            if ((u32)(id - 0x16f) <= 2) {
                Player_LoadItemPalette(self, 0x196, 0);
                Player_SetAnim(self, dir, 7, 0);
                Sound_PlaySeq(0xa1, 3);
            } else if (id >= 0x148 && id <= 0x161) {
                Player_LoadItemPalette(self, 0x196, 0);
                Player_SetAnim(self, dir, 7, 0);
                Sound_PlaySeq(0xa1, 3);
            } else {
                Player_SetAnim(self, dir, 8, 0);
                if (self->held.item->id >= 0x105 && self->held.item->id <= 0x10e) {
                    GameCounter_Add(0x13, 1);
                }
                Sound_PlaySeq(0xa0, 3);
            }
            Player_SetAction(self, 4);
            Sound_PlaySeq(0xa0, 3);
            self->lastStamina = self->data->stamina;
            self->lastFatigue = self->data->fatigue;
            Stamina_AddFood(self->held.item->id);
            Fatigue_AddFood(self->held.item->id);
            self->held.icon.flags &= ~1;
            PlayerData *d = self->data;
            if (d->held.unk3 > 1) {
                d->held.unk3 -= 1;
                Player_SetNextAction(self, 1);
            } else {
                d->held = s_EmptyItem;
                self->held.item = NULL;
                self->loadedAnim = 0x4c;
                Player_SetNextAction(self, 0);
            }
            if (GameCounter_Get(0x13) >= 0x96) {
                if (!GetEventFlag(0x68)) {
                    PA_RUN(0x68);
                    return;
                }
            } else if (GameCounter_Get(0x13) >= 0x50) {
                if (!GetEventFlag(0x67)) {
                    PA_RUN(0x67);
                    return;
                }
            } else if (GameCounter_Get(0x13) >= 0x1e && !GetEventFlag(0x66)) {
                PA_RUN(0x66);
                return;
            }
            PU_Post(self->sm, 0xb);
            break;
        }
        if (PA_PRESSED(0x100)) {
            Player_SetAnim(self, dir, 0x23, 0);
            Player_SetAction(self, 2);
            self->unk324 = 1;
        }
#undef fx
#undef fy
        break;
    case 2:
        if ((g_KeysHeld & 0x100) && !self->unk33D) {
            if ((g_KeysPressed & 1) && wait == 0 && !self->unk33D && Item_FitsRucksack(&self->data->held)) {
                Inventory_SwapEquipSlot(1, &self->unk69C);
                self->unk69C++;
            }
            if ((g_KeysPressed & 0x400) && wait == 0 && !self->unk324 && !self->unk33D) {
                Inventory_SwapEquipSlot(2, &self->unk6A0);
                WateringCan_ClampWater(self->toolState);
                self->unk6A0++;
            }
            if ((g_KeysPressed & 0x800) && wait == 0 && !self->unk324 && !self->unk33D) {
                Inventory_SwapEquipSlot(0, &self->unk6A4);
                self->unk6A4++;
            }
            if ((g_KeysPressed & 2) && wait == 0 && !self->unk324 && !self->unk33D) {
                self->unk6A4--;
                Inventory_SwapEquipSlot(0, &self->unk6A4);
            }
            if (self->data->item18Set == 1) {
                PU_Post(self->sm, 0xb);
                if (!self->unk324) {
                    wait = 0x14;
                    Player_SetAnim(self, dir, 6, 0);
                    Player_SetNextAction(self, 2);
                    Player_LoadToolPalette(self);
                    Player_LoadToolAnims(self);
                    Player_ShowToolIcon(&self->itemIcon, &self->data->item18, self->x, self->y);
                }
                self->data->item18Set = 0;
            } else if (self->data->heldSet == 1) {
                PU_Post(self->sm, 0xb);
                wait = 0x14;
                if (self->data->held.id == -1) {
                    Player_SetAnim(self, dir, 0x1d, 0);
                    self->loadedAnim = 0;
                    Player_SetNextAction(self, 2);
                    self->held.icon.flags &= ~1;
                    self->unk324 = 0;
                } else if (self->unk324) {
                    Player_SetAnim(self, dir, 0x1e, 0);
                    self->loadedAnim = 0x23;
                    Player_SetNextAction(self, 2);
                    Player_HoldItem(&self->held, &self->data->held, self->x, self->y);
                    self->held.icon.flags &= ~1;
                } else {
                    Player_SetAnim(self, dir, 0x1f, 0);
                    self->loadedAnim = 0x23;
                    Player_SetNextAction(self, 1);
                    Player_HoldItem(&self->held, &self->data->held, self->x, self->y);
                    self->held.icon.flags &= ~1;
                    self->unk324 = 1;
                }
                self->data->heldSet = 0;
                break;
            } else if (self->data->accessorySet == 1) {
                Player_ShowAccessoryPanel(self);
                Player_ApplyAccessory(self);
                PU_Post(self->sm, 0xb);
                wait = 0x14;
                self->data->accessorySet = 0;
                break;
            }
            wait--;
            if (wait < 0) {
                wait = 0;
                if (!self->unk324) {
                    Player_SetAnim(self, dir, 0, 0);
                } else {
                    Player_SetAnim(self, dir, 0x23, 0);
                    self->held.icon.height = 0x1400;
                    self->held.icon.flags |= 1;
                }
                self->itemIcon.icon.flags &= ~1;
                self->data->accessorySet = 0;
            }
            break;
        }
        wait--;
        if (wait < 0) {
            wait = 0;
            if (!self->unk324) {
                Player_SetAction(self, 0);
            } else {
                Player_SetAction(self, 1);
                self->held.icon.height = 0x1400;
                self->held.icon.flags |= 1;
            }
            self->itemIcon.icon.flags &= ~1;
            self->data->item18Set = 0;
            self->data->heldSet = 0;
            self->data->accessorySet = 0;
        }
        break;
    case 3:
/* [PU2] the local x is the function-scope x (RA helper). */
        if (self->data->accessory.id == 0x12f && (g_TouchFlags & 0x10)) {
            if (((const State *)IArrayU8_Front(&self->sm->buf))->id == 4) {
                self->unk337[1] = 1;
                self->unk336 = 1;
            } else {
                self->unk337[1] = 0;
                self->unk336 = 0;
            }
        } else {
            self->unk337[1] = 0;
        }
        if ((g_KeysPressed & 2) && !self->unk33D) {
            Player_SetAction(self, 0);
            self->unk656 = 0;
            self->unk657 = 0;
            break;
        }
        if (self->data->item18Set || self->data->heldSet || self->data->accessorySet) {
            Player_SetAction(self, 0);
            self->unk656 = 0;
            self->unk657 = 0;
            break;
        }
        if (((g_KeysHeld & 0x800) || self->unk337[1]) && !self->unk33D) {
            if ((g_KeysPressed & 0x40) && !self->unk33D) {
                Player_SetAnim(self, 0, anim, 0);
                dir = 0;
            }
            if ((g_KeysPressed & 0x10) && !self->unk33D) {
                Player_SetAnim(self, 1, anim, 0);
                dir = 1;
            }
            if ((g_KeysPressed & 0x80) && !self->unk33D) {
                Player_SetAnim(self, 2, anim, 0);
                dir = 2;
            }
            if ((g_KeysPressed & 0x20) && !self->unk33D) {
                Player_SetAnim(self, 3, anim, 0);
                dir = 3;
            }
            if (++self->unk657 == 20) {
                if (self->unk337[1]) {
                    int acc = self->data->accessory.variant;
                    int lim = self->data->item18.variant;
                    if (acc <= lim) {
                        lim = acc;
                    }
                    if (self->unk656 < lim) {
                        self->unk656++;
                        self->unk657 = 0;
                    }
                } else {
                    int lim = self->data->item18.variant > 5 ? self->data->item18.variant - 1 :
                        self->data->item18.variant;
                    if (self->unk656 < lim && self->unk656 < 6) {
                        self->unk656++;
                        self->unk657 = 0;
                    }
                }
            }
            switch (self->data->item18.id) {
            case 0:
                Player_SetAnim(self, dir, 0x37, self->unk656);
                break;
            case 1:
                Player_SetAnim(self, dir, 0x38, self->unk656);
                break;
            case 2:
                Player_SetAnim(self, dir, 0x39, self->unk656);
                break;
            case 3:
                Player_SetAnim(self, dir, 0x3a, self->unk656);
                break;
            case 4:
                Player_SetAnim(self, dir, 0x3b, self->unk656);
                break;
            case 5:
                Player_SetAnim(self, dir, 0x3d, self->unk656);
                break;
            case 6:
            case 7:
                self->unk656 = 0;
                break;
            case 8:
                Player_SetAnim(self, dir, 0x3c, self->unk656);
                break;
            case 9:
            case 10:
            case 11:
            case 12:
            case 29:
            case 30:
            case 0xc7:
            case 0xc8:
            case 0xc9:
            case 0xca:
            case 0xcb:
            case 0xcc:
            case 0xcd:
            case 0xce:
            case 0xcf:
            case 0xd0:
            case 0xd1:
            case 0xd2:
            case 0xd3:
            case 0xd4:
            case 0xd5:
            case 0xd6:
            case 0xd7:
            case 0xd8:
            case 0xd9:
            case 0xda:
            case 0xdb:
            case 0xdc:
            case 0xdd:
            case 0xde:
            case 0xdf:
            case 0xe0:
            case 0xe1:
            case 0xe2:
                self->unk656 = 0;
                break;
            }
        } else {
            if (Entity_GetPos(self)->map >= 0x39 && Entity_GetPos(self)->map < 0x41) {
                Player_SetAction(self, 6);
            } else {
                Player_SetAction(self, 5);
            }
            Player_SetNextAction(self, 0x22);
            switch (self->data->item18.id) {
            case 0:
                if (self->unk656 < 3) {
                    Player_SetAnim(self, dir, 3, 0);
                } else {
                    Player_SetAnim(self, dir, 4, 0);
                }
                break;
            case 2:
                if (self->unk656 < 3) {
                    Player_SetAnim(self, dir, 0xe, 0);
                } else {
                    Player_SetAnim(self, dir, 0xf, 0);
                }
                break;
            case 3:
                Player_SetAnim(self, dir, 0x10, 0);
                break;
            case 1:
                Player_SetAnim(self, dir, 0xc, 0);
                if (self->unk336) {
                    self->unk337[2] = 1;
                } else {
                    self->fishing.map = self->map;
                    *(int *)self->fishing.unk4 = self->map->id;
                }
                Fishing_Cast(&self->fishing, self->unk656, self->x, self->y);
                Player_SetAction(self, 8);
                Player_SetNextAction(self, 0x22);
                break;
            case 4:
                if (self->unk656 < 3) {
                    Player_SetAnim(self, dir, 0x27, 0);
                } else {
                    Player_SetAnim(self, dir, 0x26, 0);
                }
                break;
            case 5:
                if (self->unk656 < 1) {
                    Player_SetAnim(self, dir, 0x32, 0);
                } else if (self->unk656 < 5) {
                    Player_SetAnim(self, dir, 0x34, 0);
                } else {
                    Player_SetAnim(self, dir, 0x33, 0);
                }
                Sound_PlaySeq(self->unk656 + 0x8b, 5);
                break;
            case 12: {
                int n;
                int id;
                Player_SetAction(self, 4);
                Player_SetAnim(self, dir, 0x2d, 0);
                id = -1;
                if (Player_IsFacingEntity(self, 0x34)) {
                    Player_SetAction(self, 7);
                    if (self->data->accessory.id == 0x12e) {
                        if (*(s8 *)&g_GameData->sub5E64.recs[0].unkE[7] == 0) {
                            self->unk200[0xa0] = 1;
                            ScriptMgr_RunScript(&self->scene->runner, 0x44c, 0x34, Entity_GetPos(self)->map,
                                                0xc, 0, 0, 0, 0);
                        }
                    } else if (*(s8 *)&g_GameData->sub5E64.recs[0].unkE[7] == 0) {
                        self->unk200[0xa0] = 1;
                        FieldScene_GetEntity(self->scene, 0x34)->vfunc14(1, 0x3c);
                        Sound_PlaySeq(0xb5, 2);
                        *(s8 *)&g_GameData->sub5E64.recs[0].unkE[7] = 1;
                        PB3_BRUSH_EVENTS(self, n)
                    }
                    break;
                }
                if (!FarmAnimal_ListCanBrushFacing(self->unk1EC, &id)) {
                    if (!self->unk336) {
                        break;
                    }
                    if (!FarmAnimal_ListCanBrushAt(self->unk1EC, &id, PB3_TGT(self)->tx, PB3_TGT(self)->ty,
                                                   PB3_TGT(self)->map)) {
                        break;
                    }
                }
                Player_SetAction(self, 7);
                if (self->data->accessory.id == 0x12e) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x44c, id, Entity_GetPos(self)->map, 0xc, 0, 0, 0,
                                        0);
                    break;
                }
                FieldScene_GetEntity(self->scene, id)->vfunc14(1, 0x3c);
                {
                    BOOL kind1;
                    AnimalObj ref;
                    AnimalRef_Init(&ref, id);
                    kind1 = AnimalRef_GetKind(&ref) == 1 ? TRUE : FALSE;
                    AnimalRef_Destroy(&ref);
                    if (kind1) {
                        Sound_PlaySeq(0xac, 2);
                    } else {
                        Sound_PlaySeq(0xae, 2);
                    }
                }
                FarmAnimal_ListBrush(self->unk1EC, self->scene, id);
                PB3_BRUSH_EVENTS(self, n)
                break;
            }
            case 6: {
                int id;
                Player_SetAction(self, 4);
                Player_SetAnim(self, dir, 0x2e, 0);
                id = -1;
                if (!FarmAnimal_ListCanShearFacing(self->unk1EC, &id)) {
                    if (!self->unk336) {
                        break;
                    }
                    if (!FarmAnimal_ListCanShearAt(self->unk1EC, &id, PB3_TGT(self)->tx, PB3_TGT(self)->ty,
                                                   PB3_TGT(self)->map)) {
                        break;
                    }
                }
                self->animalId = id;
                if (self->data->accessory.id == 0x12e) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x44c, id, Entity_GetPos(self)->map, 6, 0, 0, 0, 0);
                    break;
                }
                Player_SetAction(self, 7);
                FieldScene_GetEntity(self->scene, id)->vfunc14(5, 0x3c);
                Sound_PlaySeq(0xae, 2);
                FarmAnimal_ListShear(self->unk1EC, id, self->scene);
                *(int *)&self->unk66D[0x13] = id;
                break;
            }
            case 7: {
                int id;
                Player_SetAction(self, 4);
                Player_SetAnim(self, dir, 0x2f, 0);
                id = -1;
                if (!FarmAnimal_ListCanMilkFacing(self->unk1EC, &id)) {
                    if (!self->unk336) {
                        break;
                    }
                    if (!FarmAnimal_ListCanMilkAt(self->unk1EC, &id, PB3_TGT(self)->tx, PB3_TGT(self)->ty,
                                                  PB3_TGT(self)->map)) {
                        break;
                    }
                }
                self->animalId = id;
                if (self->data->accessory.id == 0x12e) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x44c, id, Entity_GetPos(self)->map, 7, 0, 0, 0, 0);
                    break;
                }
                Player_SetAction(self, 7);
                FieldScene_GetEntity(self->scene, id)->vfunc14(5, 0x3c);
                Sound_PlaySeq(0xac, 2);
                FarmAnimal_ListMilk(self->unk1EC, id);
                *(int *)&self->unk66D[0x13] = id;
                break;
            }
            case 8:
                Player_SetAnim(self, dir, 0x2a, 0);
                Sound_PlaySeq(0xcc, 3);
                break;
            case 10:
                Player_SetAnim(self, dir, 0x2c, 0);
                Sound_PlaySeq(0x9c, 2);
                if (self->unk336) {
                    FarmAnimal_ListHearBellAt(self->unk1EC, self->scene, PB3_TGT(self)->tx, PB3_TGT(self)->ty,
                                  PB3_TGT(self)->map);
                } else {
                    FarmAnimal_ListHearBell(self->unk1EC, self->scene);
                }
                break;
            case 11: {
                u8 i;
                int attr;
                Map *m;
                s32 tx;
                Player_SetAction(self, 4);
                Player_SetAnim(self, dir, 6, 0);
                self->unk63F = 1;
                self->anim6Frames = 0;
                for (i = 1; i < 0xaf; i++) {
                    int script;
                    if (!Player_IsFacingEntity(self, i)) {
                        continue;
                    }
                    if (i >= 0x37 && i <= 0x52) {
                        continue;
                    }
                    script = Player_GetTalkScript(self, i);
                    if (script == -1) {
                        continue;
                    }
                    Player_SetAnim(self, dir, 0, 0);
                    if (i < 0x34) {
                        PB3_RUN(self, script);
                        HumanNpcList_HaltNpc(self->humanNpcList, i);
                        return;
                    }
                    if (!SpriteWork_TryTalkTo(self->spriteWork, i)) {
                        return;
                    }
                    PB3_RUN(self, script);
                    return;
                }
                if (Entity_GetPos(self)->map == 9) {
                    switch (Entity_GetPos(self)->dir) {
                    case 0:
                        m = self->map;
                        attr = Map_GetAttr(m, Player_PosToCell(self->x), Player_PosToCell(self->y - 0x1000));
                        break;
                    case 1:
                        m = self->map;
                        attr = Map_GetAttr(m, Player_PosToCell(self->x + 0x1000), Player_PosToCell(self->y));
                        break;
                    case 2:
                        m = self->map;
                        attr = Map_GetAttr(m, Player_PosToCell(self->x), Player_PosToCell(self->y + 0x1000));
                        break;
                    case 3:
                        m = self->map;
                        attr = Map_GetAttr(m, Player_PosToCell(self->x - 0x1000), Player_PosToCell(self->y));
                        break;
                    }
                    if ((attr & 0xf0) == 0x60) {
                        Player_ShowToolIcon(&self->itemIcon, &self->data->item18, self->x, self->y);
                        PB3_RUN(self, 0x365);
                        return;
                    }
                }
                if (Mine_GetId() == 2 && Mine_GetFloor() == 0xff) {
                    switch (dir) {
                    case 0:
                        tx = self->x;
                        x = self->y - 0x1000;
                        break;
                    case 1:
                        tx = self->x + 0x1000;
                        x = self->y;
                        break;
                    case 2:
                        tx = self->x;
                        x = self->y + 0x1000;
                        break;
                    case 3:
                        tx = self->x - 0x1000;
                        x = self->y;
                        break;
                    }
                    m = self->map;
                    if ((Map_GetAttr(m, Player_PosToCell(tx), Player_PosToCell(x)) & 0xf0) == 0x40) {
                        int area = MapArea_GetId(tx, x, Entity_GetPos(self)->map);
                        if (area == 0x220) {
                            PB3_RUN(self, area);
                        }
                        Player_SetAnim(self, dir, 0, 0);
                        return;
                    }
                }
                Player_ShowToolIcon(&self->itemIcon, &self->data->item18, self->x, self->y);
                break;
            }
            case 29: {
                int id;
                if (anim == 0x1c) {
                    Player_SetAnim(self, dir, 1, 0);
                    break;
                }
                id = FarmAnimal_ListGetFacingId(self->unk1EC);
                if (id == -1 && self->unk336) {
                    id = FarmAnimal_ListGetIdAt(self->unk1EC, PB3_TGT(self)->tx, PB3_TGT(self)->ty, PB3_TGT(self)->map);
                    *(int *)((u8 *)self->unk1EC + 0x20) = id;
                }
                if (id != -1) {
                    Player_SetAction(self, 4);
                    Player_SetAnim(self, dir, 0x4a, 0);
                    PB3_RUN(self, 0x1af);
                    PB3_USE_ITEM(self)
                } else {
                    PB3_RUN(self, 0x1ac);
                }
                break;
            }
            case 30: {
                int id;
                if (anim == 0x1c) {
                    Player_SetAnim(self, dir, 1, 0);
                    break;
                }
                id = FarmAnimal_ListGetFacingId(self->unk1EC);
                if (id == -1 && self->unk336) {
                    id = FarmAnimal_ListGetIdAt(self->unk1EC, PB3_TGT(self)->tx, PB3_TGT(self)->ty, PB3_TGT(self)->map);
                    *(int *)((u8 *)self->unk1EC + 0x20) = id;
                }
                if (id != -1) {
                    Player_SetAction(self, 4);
                    Player_SetAnim(self, dir, 0x4a, 0);
                    PB3_RUN(self, 0x228);
                    PB3_USE_ITEM(self)
                } else {
                    PB3_RUN(self, 0x1ac);
                }
                break;
            }
            case 9: {
                int id = FarmAnimal_ListGetFacingId(self->unk1EC);
                if (id == -1 && self->unk336) {
                    id = FarmAnimal_ListGetIdAt(self->unk1EC, PB3_TGT(self)->tx, PB3_TGT(self)->ty, PB3_TGT(self)->map);
                    *(int *)((u8 *)self->unk1EC + 0x20) = id;
                }
                if (id != -1) {
                    Player_SetAction(self, 4);
                    FarmAnimal_ListHoldStill(self->unk1EC, id);
                    Player_SetAnim(self, dir, 0x49, 0);
                    PB3_RUN(self, 0x1ab);
                    PB3_USE_ITEM(self)
                } else {
                    PB3_RUN(self, 0x1ac);
                }
                break;
            }
            case 0xc7:
            case 0xc8:
            case 0xc9:
            case 0xca:
            case 0xcb:
            case 0xcc:
            case 0xcd:
            case 0xce:
            case 0xcf:
            case 0xd0:
            case 0xd1:
            case 0xd2:
            case 0xd3:
            case 0xd4:
            case 0xd5:
            case 0xd6:
            case 0xd7:
            case 0xd8:
            case 0xd9:
            case 0xda:
            case 0xdb:
            case 0xdc:
            case 0xdd:
            case 0xde:
            case 0xdf:
            case 0xe0:
            case 0xe1:
            case 0xe2:
                Player_SetAnim(self, dir, 0x30, 0);
                if (self->unk336) {
                    switch (g_GameData->entityPos[0].dir) {
                    case 0:
                        PB3_TGT(self)->y--;
                        break;
                    case 2:
                        PB3_TGT(self)->y++;
                        break;
                    case 1:
                        PB3_TGT(self)->x++;
                        break;
                    case 3:
                        PB3_TGT(self)->x--;
                        break;
                    }
                }
                break;
            }
            PB3_TGT(self)->level = self->unk656;
            PB3_TGT(self)->dir = Entity_GetPos(self)->dir;
            if (!self->unk336) {
                PB3_TGT(self)->x = self->x >> 12;
                PB3_TGT(self)->x2 = self->x >> 12;
                PB3_TGT(self)->y = self->y >> 12;
                PB3_TGT(self)->y2 = self->y >> 12;
                PB3_TGT(self)->map = Entity_GetPos(self)->map;
            }
            ToolUse_Start(self->toolState, self->data->item18.id);
            self->unk657 = 0;
            PU_Post(self->sm, 0xb);
            if (EventFlag_Is26ESet()) {
                Horse_HitByTool(self->unk200);
            }
            Pet35_HitByTool(self->unk200 + 0xac);
            Pet36_HitByTool(self->unk200 + 0x188);
            FarmAnimal_ListToolUsed(self->unk1EC, self->scene);
            Prowler_HitByTool(*(void **)self->unk1F0);
            MineCreatureList_ToolHit(self->mineCreatures);
        }
        break;
    case 17:
        dir = Player_EntityPosDir(Entity_GetPosConst(FieldScene_GetEntity(self->scene, 0x34)));
        Player_SetAction(self, 0x12);
        Player_SetAnim(self, dir, 0x13, 0);
        self->unk18 = 0;
        self->loadedAnim = 0x4c;
        Entity_SetFineX(self, FieldScene_GetEntity(self->scene, 0x34)->x);
        Entity_SetFineY(self, FieldScene_GetEntity(self->scene, 0x34)->y);
        FarmAnimal_ListSetPlayerRiding(self->unk1EC, 1);
        break;
    case 18:
        if (self->data->accessorySet == 1) {
            Player_ShowAccessoryPanel(self);
            Player_ApplyAccessory(self);
            self->data->accessorySet = 0;
        } else if (self->data->item18Set == 1) {
            if (self->data->item18.id == -1) {
                self->itemIcon.item = NULL;
            } else {
                Player_LoadToolPalette(self);
                self->data->item18Set = 0;
            }
            self->data->item18Set = 0;
        } else if (self->data->heldSet == 1) {
            self->held.icon.flags &= ~1;
            self->data->heldSet = 0;
        } else if ((g_KeysPressed & 1) && !self->unk33D) {
            int map = Entity_GetPos(self)->map;
            int tx;
            int ty;
            BOOL ok;
            u8 attr;
            u8 attr2;
            MapTile tile;
            FarmAnimal_ListSetPlayerRiding(self->unk1EC, 0);
            switch (Entity_GetPos(self)->dir) {
            case 0:
                tx = (self->x + 0xc00) >> 12;
                ty = self->y >> 12;
                break;
            case 1:
                tx = self->x >> 12;
                ty = (self->y + 0xc00) >> 12;
                break;
            case 2:
                tx = (self->x - 0xc00) >> 12;
                ty = self->y >> 12;
                break;
            case 3:
                tx = self->x >> 12;
                ty = (self->y - 0x1400) >> 12;
                break;
            }
            tile = Field_ReadTile(map, tx, ty);
            if (tile.raw == -1 || tile.a.kind == 0x14 || tile.lo.type == 0) {
                ok = TRUE;
            } else {
                ok = FALSE;
            }
            switch (Entity_GetPos(self)->dir) {
            case 0:
                attr = PA_ATTR(self->x + 0xe00, self->y);
                break;
            case 1:
                attr = PA_ATTR(self->x, self->y + 0xe00);
                break;
            case 2:
                attr = PA_ATTR(self->x - 0xef0, self->y);
                break;
            case 3:
                attr = PA_ATTR(self->x, self->y - 0x1600);
                break;
            }
            if (attr & 3) {
                ok = FALSE;
            }
            switch (attr & 0xf0) {
            case 0x10:
            case 0x60:
            case 0x70:
            case 0x80:
            case 0x90:
                ok = FALSE;
                break;
            }
            if (Entity_GetPos(self)->dir == 3) {
                attr2 = PA_ATTR(self->x, self->y - 0xc00);
            }
            if (attr2 & 3) {
                ok = FALSE;
            }
            if ((attr2 & 0xf0) == 0x10) {
                ok = FALSE;
            }
            if (self->map->id == 0x37 && self->x >= 0xe700) {
                ok = FALSE;
            }
            if (!ok) {
                Entity_GetPos(self)->dir = 1;
                Entity_SetDir(FieldScene_GetEntity(self->scene, 0x34), 1);
                self->flags31D[0] = 1;
            }
            Player_SetAnim(self, dir, 0xd, 0);
            Player_SetAction(self, 0x13);
        } else if ((g_KeysHeld & 2) && !self->unk33D) {
            Player_UpdateRun(self, 0x12);
            dir = Entity_GetPos(self)->dir;
            self->unk65A = 1;
        } else {
            Player_UpdateWalk(self, 0x14);
            dir = Entity_GetPos(self)->dir;
        }
        break;
    case 20:
        dir = (u8)((u8)(dir + 3) & 3);
        if (self->data->held.id != -1) {
            Player_LoadItemPalette(self, self->data->held.id, self->data->held.variant);
            Player_HoldItem(&self->held, &self->data->held, self->x, self->y);
            self->held.icon.flags &= ~1;
            Player_SetAnim(self, dir, 0x23, 0);
            Player_SetAction(self, 1);
        } else {
            Player_SetAnim(self, dir, 0, 0);
            Player_SetAction(self, 0);
        }
        self->unk18 = 0;
        self->unk1C = 2;
        Player_LoadToolAnims(self);
        break;
    case 5:
        if (self->data->item18.id == 4) {
            if (ToolUse_Update(self->toolState, self->map)) {
                if (self->unk24[0x13]) {
                    break;
                }
                if (self->data->item18.id == 4 && self->animSet == 0x26) {
                    Player_SetAnim(self, dir, 0x27, 0);
                    break;
                }
                Player_OnToolUse(self);
                if (self->unk646 == 4) {
                    PA_NEXT_ACTION();
                    self->prevAction = 5;
                    break;
                }
                if (self->data->held.id != -1) {
                    Player_HoldItem(&self->held, &self->data->held, PA_TOOL(self)->x + 0x800, PA_TOOL(self)->y + 0x800);
                    PU_Post(self->sm, 0xb);
                    Player_SetAnim(self, dir, 0x20, 0);
                    Player_SetAction(self, 0xc);
                    Player_SetNextAction(self, 1);
                    break;
                }
                PA_TOOL_DONE_REST();
            } else if (!self->unk24[0x13]) {
                self->unk24[0x10] = 0;
                SpriteAnim_LoadFrame((MapSpriteAnim *)&self->cellAnim);
            }
        } else {
            if (self->unk24[0x13]) {
                break;
            }
            if (ToolUse_Update(self->toolState, !self->unk336 ? self->map : NULL)) {
                Sound_StopSeq(0, 5);
                Player_OnToolUse(self);
                if (self->unk646 == 4) {
                    PA_NEXT_ACTION();
                    self->prevAction = 5;
                    break;
                }
                if (self->data->held.id != -1) {
                    Player_HoldItem(&self->held, &self->data->held, PA_TOOL(self)->x + 0x800, PA_TOOL(self)->y + 0x800);
                    PU_Post(self->sm, 0xb);
                    Player_SetAnim(self, dir, 0x20, 0);
                    Player_SetAction(self, 0xc);
                    Player_SetNextAction(self, 1);
                    break;
                }
                PA_TOOL_DONE_REST();
            }
        }
        break;
    case 6:
        if (self->data->item18.id == 4) {
            if (ToolUse_Update(self->toolState, self->map)) {
                if (self->unk24[0x13]) {
                    break;
                }
                if (self->data->item18.id == 4 && self->animSet == 0x26) {
                    Player_SetAnim(self, dir, 0x27, 0);
                    break;
                }
                Player_OnToolUse(self);
                self->pending334 = 1;
                self->pending331 = 1;
                if (self->unk646 == 4) {
                    PA_NEXT_ACTION();
                    self->prevAction = 6;
                    break;
                }
                if (self->data->held.id != -1) {
                    Player_HoldItem(&self->held, &self->data->held, PA_TOOL(self)->x + 0x800, PA_TOOL(self)->y + 0x800);
                    if (self->data->held.id != 0x1b && self->data->held.id != 0x31 && self->data->held.id != 0x32 &&
                        self->data->held.id != 0x33) {
                        PU_Post(self->sm, 0xb);
                    }
                    Player_SetAnim(self, dir, 0x20, 0);
                    Player_SetAction(self, 0xc);
                    Player_SetNextAction(self, 1);
                    break;
                }
                PA_TOOL_DONE_REST();
            } else if (!self->unk24[0x13]) {
                self->unk24[0x10] = 0;
                SpriteAnim_LoadFrame((MapSpriteAnim *)&self->cellAnim);
            }
        } else {
            if (self->unk24[0x13]) {
                break;
            }
            if (ToolUse_Update(self->toolState, self->map)) {
                Sound_StopSeq(0, 5);
                Player_OnToolUse(self);
                self->pending334 = 1;
                self->pending331 = 1;
                if (self->unk646 == 4) {
                    PA_NEXT_ACTION();
                    self->prevAction = 6;
                    break;
                }
                if (self->data->held.id != -1) {
                    Player_HoldItem(&self->held, &self->data->held, PA_TOOL(self)->x + 0x800, PA_TOOL(self)->y + 0x800);
                    if (self->data->held.id != 0x1b && self->data->held.id != 0x31 && self->data->held.id != 0x32 &&
                        self->data->held.id != 0x33) {
                        PU_Post(self->sm, 0xb);
                    }
                    Player_SetAnim(self, dir, 0x20, 0);
                    Player_SetAction(self, 0xc);
                    Player_SetNextAction(self, 1);
                    break;
                }
                PA_TOOL_DONE_REST();
            }
        }
        break;
    case 7:
        if (self->unk24[0x13]) {
            break;
        }
        self->unk200[0xa0] = 0;
        Player_OnToolUse(self);
        if (self->unk646 == 4) {
            PA_NEXT_ACTION();
            self->prevAction = 7;
        } else if (self->data->item18.id == 6) {
            Player_SetAnim(self, dir, 0x20, 0);
            Player_SetAction(self, 0xc);
            Player_SetNextAction(self, 1);
            self->data->held.id = 0x2e;
            self->data->held.variant = g_GameData->animals[self->animalId - 0x37].productVariant;
            self->data->held.unk3 = Tool6Level_Get() + 1;
            switch (Entity_GetPos(self)->dir) {
            case 0:
                Player_HoldItem(&self->held, &self->data->held, self->x, self->y - 0xc00);
                break;
            case 2:
                Player_HoldItem(&self->held, &self->data->held, self->x, self->y + 0x800);
                break;
            case 1:
                Player_HoldItem(&self->held, &self->data->held, self->x + 0x800, self->y);
                break;
            case 3:
                Player_HoldItem(&self->held, &self->data->held, self->x - 0x800, self->y);
                break;
            }
            PU_Post(self->sm, 0xb);
        } else if (self->data->item18.id == 7) {
            Player_SetAnim(self, dir, 0x20, 0);
            Player_SetAction(self, 0xc);
            Player_SetNextAction(self, 1);
            self->data->held.id = 0x16f;
            self->data->held.variant = g_GameData->animals[self->animalId - 0x37].productVariant;
            if (Tool7Level_Get() + 1 >= 0x63) {
                self->data->held.unk3 = 0x63;
            } else {
                self->data->held.unk3 = Tool7Level_Get() + 1;
            }
            switch (Entity_GetPos(self)->dir) {
            case 0:
                Player_HoldItem(&self->held, &self->data->held, self->x, self->y - 0xc00);
                break;
            case 2:
                Player_HoldItem(&self->held, &self->data->held, self->x, self->y + 0x800);
                break;
            case 1:
                Player_HoldItem(&self->held, &self->data->held, self->x + 0x800, self->y);
                break;
            case 3:
                Player_HoldItem(&self->held, &self->data->held, self->x - 0x800, self->y);
                break;
            }
            PU_Post(self->sm, 0xb);
        } else {
            Player_SetAnim(self, dir, 0, 0);
            Player_SetAction(self, 0);
        }
        break;
    case 8:
        if (!Fishing_UpdateCast(&self->fishing)) {
            break;
        }
        self->pending330 = 1;
        if (Fishing_DetectArea(&self->fishing) == 0 && PU_MAP(self) == 1) {
            if (!GetEventFlag(0x8c)) {
                Fishing_Resolve(&self->fishing);
                Player_SetAnim(self, dir, 0xa, 0);
                Player_SetAction(self, 4);
                ScriptMgr_RunScript(&self->scene->runner, 0x8c, 0, 0, 0, 0, 0, 0, 0);
            } else {
                PA_FISH_BITE();
            }
        } else if (Fishing_DetectArea(&self->fishing) == 8) {
            if (!GetEventFlag(0x8b)) {
                Fishing_Resolve(&self->fishing);
                Player_SetAnim(self, dir, 0xa, 0);
                Player_SetAction(self, 4);
                ScriptMgr_RunScript(&self->scene->runner, 0x8b, 0, 0, 0, 0, 0, 0, 0);
            } else {
                PA_FISH_BITE();
            }
        } else if (Fishing_DetectArea(&self->fishing) != 10) {
            PA_FISH_BITE();
        } else {
            Fishing_Resolve(&self->fishing);
            Player_SetAnim(self, dir, 0xa, 0);
            Player_SetAction(self, 4);
        }
        Player_OnToolUse(self);
        if (self->unk646 == 4) {
            Fishing_Resolve(&self->fishing);
        }
        break;
    case 9:
        if (Fade_IsActive(0)) {
            break;
        }
        if (!self->unk6AC[0]) {
            break;
        }
        self->unk6AC[0] = 0;
        if (self->unk646 == 4) {
            if (PA_6B4(self) == 4) {
                PA_6B4(self) = 3;
            }
            StateArg sa;
            sa.unk0 = 0;
            StateMachine_ChangeState(self->sm, PA_6B4(self), &sa, 0);
            Player_SetAction(self, 4);
        } else {
            int k;
            switch (self->map->id) {
            case 0:
                k = 0x2d;
                break;
            case 1:
                k = 0x13;
                break;
            case 2:
                k = 0x18;
                break;
            case 3:
                k = 0x15;
                break;
            case 4:
                k = 0x34;
                break;
            case 5:
                k = 0x28;
                break;
            case 6:
                k = 0xd;
                break;
            case 7:
                k = 0xe;
                break;
            case 8:
                k = 0x12;
                break;
            case 9:
                k = 0x14;
                break;
            default:
                k = 0x13;
                break;
            }
            StateArg sa2;
            sa2.unk0 = 1;
            PA_SetArg10(&sa2, k);
            StateMachine_ChangeState(self->sm, 0x2b, &sa2, 0);
            Player_SetAction(self, 0xa);
        }
        Fade_Start(1, 1, 0);
        break;
    case 10:
        if (self->data->heldSet == 1) {
            PB_FISH_HELD();
        } else if (self->data->item18Set == 1 || self->data->accessorySet == 1) {
            if (!(self->data->accessory.id == 0x12f && self->data->held.id == 1)) {
                Fishing_Resolve(&self->fishing);
                Player_SetAnim(self, dir, 10, 0);
                self->vfunc18();
                if (self->unk337[2]) {
                    Player_SetAction(self, 4);
                }
            }
            Player_ShowAccessoryPanel(self);
            Player_ApplyAccessory(self);
            self->data->item18Set = 0;
            self->data->accessorySet = 0;
        } else {
            if (Fade_IsActive(0)) {
                break;
            }
            Fishing_TickBiteTimer(&self->fishing);
            if (Fishing_CheckBite(&self->fishing)) {
                Player_SetAnim(self, dir, 9, 0);
                Player_SetAction(self, 0xb);
                self->vfunc14(2, -1);
                Sound_PlaySeq(0x65, 2);
                break;
            }
            if (!(g_KeysPressed & 0x800) || self->unk33D) {
                break;
            }
            Fishing_Resolve(&self->fishing);
            Player_SetAnim(self, dir, 10, 0);
            if (self->unk337[2]) {
                Player_SetAction(self, 4);
                self->unk337[2] = 0;
            } else {
                Player_SetAction(self, 9);
                self->unk646 = 4;
                Fade_Start(6, 1, 0);
                self->unk6AC[0] = 1;
            }
        }
        break;
    case 11:
        if (self->data->heldSet == 1) {
            PB_FISH_HELD();
        } else if (self->data->item18Set == 1 || self->data->accessorySet == 1) {
            if (!(self->data->accessory.id == 0x12f && self->data->held.id == 1)) {
                Fishing_Resolve(&self->fishing);
                Player_SetAnim(self, dir, 10, 0);
                if (self->unk337[2]) {
                    Player_SetAction(self, 4);
                    self->vfunc18();
                }
            }
            Player_ShowAccessoryPanel(self);
            Player_ApplyAccessory(self);
            self->data->item18Set = 0;
            self->data->accessorySet = 0;
        } else if (!Fishing_UpdateBite(&self->fishing)) {
            Player_SetAnim(self, dir, 0xb, 0);
            Player_SetAction(self, 0xa);
            self->vfunc18();
        } else if ((g_KeysPressed & 0x800) && !self->unk33D) {
            u8 r = Fishing_Resolve(&self->fishing);
            if (r != 0) {
                if ((u8)(r + 0xff) <= 3) {
                    self->data->held.id = Fishing_GetCatchItem(&self->fishing);
                    self->data->held.variant = 0;
                    self->data->held.unk3 = 1;
                    Player_HoldItem(&self->held, &self->data->held, self->fishing.x, self->fishing.y);
                    self->held.icon.flags &= ~1;
                    self->loadedAnim = 0x20;
                    Player_SetNextAction(self, 0xe);
                    PU_Post(self->sm, 0xb);
                    self->unk326[3] = 1;
                } else {
                    PB_FISH_END();
                    self->vfunc18();
                    break;
                }
            } else {
                PB_FISH_END();
                self->vfunc18();
                break;
            }
            Player_SetAnim(self, dir, 10, 0);
            Player_SetAction(self, 4);
            self->vfunc18();
        }
        break;
    case 12:
        PB_LANDED();
        {
            s16 id = self->data->held.id;
            if (id == 0x1b || (u16)(s16)(id - 0x31) <= 2) {
                int money = 0;
                switch (id) {
                case 0x1b:
                    money = Rand_Range(1, 10);
                    break;
                case 0x31:
                    money = Rand_Range(5, 20);
                    break;
                case 0x32:
                    money = Rand_Range(15, 30);
                    break;
                case 0x33:
                    money = Rand_Range(25, 50);
                    break;
                }
                AddMoney(money);
                Player_SetAnim(self, dir, 0x1d, 0);
                self->loadedAnim = 0;
                Player_SetAction(self, 4);
                Player_SetNextAction(self, 0);
                PlayerData *d = self->data;
                d->held.id = s_EmptyItem.id;
                d->held.variant = s_EmptyItem.variant;
                d->held.unk3 = s_EmptyItem.unk3;
                self->held.item = NULL;
                self->held.icon.flags &= ~1;
                Player_LoadToolPalette(self);
                PU_Post(self->sm, 0xb);
            }
        }
        break;
    case 13:
        PB_LANDED();
        Player_ApplyLitterPenalty(self);
        if (self->script365Due) {
            self->script365Due = 0;
            ScriptMgr_RunScript(&self->scene->runner, 0x365, 0, 0, 0, 0, 0, 0, 0);
        }
        break;
    case 14:
        if (!self->held.bob.unk1 && !self->carry.bob.unk1) {
            break;
        }
        Player_SetAnim(self, dir, 0x23, 0);
        Player_SetAction(self, 1);
        self->held.bob.unk1 = 0;
        self->carry.bob.unk1 = 0;
        if (!self->flags31D[0xc]) {
            break;
        }
        self->flags31D[0xc] = 0;
        {
            int q;
            s16 m;
            int dm;
            s16 cm;
            u32 count;
            int rank;
            int fish;
            int f;
            fish = Fishing_GetFish(&self->fishing);
            if (fish == 0x3b) {
                break;
            }
            q = Fishing_GetSize(&self->fishing) / 100;
            m = q;
            dm = (s16)((Fishing_GetSize(&self->fishing) - (s16)q * 100) / 10);
            cm = Fishing_GetSize(&self->fishing) - (s16)q * 100 - dm * 10;
            count = FishRecord_GetCount(fish);
            rank = -1;
            if (count >= 10000 && (f = fish + 0xe05, !GameFlag_Test(f))) {
                GameFlag_Set(f);
                rank = 0;
            }
            if (count >= 100000 && (f = fish + 0xe3f, !GameFlag_Test(f)) && rank == -1) {
                GameFlag_Set(f);
                rank = 1;
            }
            if (count >= 1000000 && (f = fish + 0xe79, !GameFlag_Test(f)) && rank == -1) {
                GameFlag_Set(f);
                rank = 2;
            }
            if (count >= 10000000 && (f = fish + 0xeb3, !GameFlag_Test(f)) && rank == -1) {
                GameFlag_Set(f);
                rank = 3;
            }
            if (count >= 100000000 && (f = fish + 0xeed, !GameFlag_Test(f)) && rank == -1) {
                GameFlag_Set(f);
                rank = 4;
            }
            if (count >= 1000000000 && (f = fish + 0xf27, !GameFlag_Test(f)) && rank == -1) {
                GameFlag_Set(f);
                rank = 5;
            }
            if (self->flags31D[0x1c]) {
                ScriptMgr_RunScript(&self->scene->runner, 0x44b, fish, m, dm, cm, self->fishing.unk10, rank, 0);
                self->flags31D[0x1c] = 0;
                break;
            }
            if (self->unk6B4 == 4) {
                self->unk6B4 = 3;
            }
            ScriptMgr_RunScript(&self->scene->runner, 0x448, fish, m, dm, cm, self->fishing.unk10, rank, self->unk6B4);
        }
        break;
    case 15:
        if (self->unk24[0x13]) {
            break;
        }
        {
            IArray<Item> *items = &g_GameData->items0B3C;
            GameData *gd;
            GameFlag_Clear(0x798);
            for (u32 i = 0; i < ((GameDataFBC *)(gd = g_GameData)->unkFBC)->count; i++) {
                if (Shipment_ShipItem(&gd->shipment, &items->At(i), 0, self->scene, 0)) {
                    GameFlag_Set(0x798);
                }
                tid = (*(Item *)&s_EmptyItem).id;
                tvar = (*(Item *)&s_EmptyItem).variant;
                tu3 = (*(Item *)&s_EmptyItem).unk3;
                { Item &p = items->At(i); p.id = tid; p.variant = tvar; p.unk3 = tu3; }
            }
        }
        GameFlag_Clear(0x798);
        Player_EmptyBasket(&self->unk108.sprite);
        switch (self->map->id) {
        case 1:
            Map_AddAnim(self->map, 9);
            break;
        case 0x35:
            Map_AddAnim(self->map, 3);
            break;
        case 0x36:
            Map_AddAnim(self->map, 3);
            break;
        case 0x37:
            Map_AddAnim(self->map, 3);
            break;
        case 0x41:
            Map_AddAnim(self->map, 3);
            break;
        case 0x42:
            Map_AddAnim(self->map, 3);
            break;
        case 0x43:
            Map_AddAnim(self->map, 3);
            break;
        case 0x44:
            Map_AddAnim(self->map, 3);
            break;
        case 0x45:
            Map_AddAnim(self->map, 3);
            break;
        case 0x46:
            Map_AddAnim(self->map, 3);
            break;
        case 0x47:
            Map_AddAnim(self->map, 3);
            break;
        }
        Sound_PlaySeq(0xa9, 2);
        PU_Post(self->sm, 0x14);
        PU_Post(self->sm, 0xb);
        self->held.icon.flags |= 1;
        PU_NEXT_ACTION(self, dir, Player_SetAction(self, 0);)
        break;
    case 4:
        if (self->animSet == 6) {
            self->anim6Frames++;
            if (self->anim6Frames < 0x14) {
                break;
            }
        }
        if (self->unk24[0x13]) {
            break;
        }
        self->unk200[0xa0] = 0;
        if (self->prevAction == 5) {
            if (self->data->held.id != -1) {
                Player_HoldItem(&self->held, &self->data->held, PU_CAN(self)->x + 0x800, PU_CAN(self)->y + 0x800);
                PU_Post(self->sm, 0xb);
                Player_SetAnim(self, dir, 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
            } else {
                PU_NEXT_ACTION(self, dir, Player_SetAction(self, 0);)
            }
            self->prevAction = 0x22;
            break;
        }
        if (self->prevAction == 6) {
            if (self->data->held.id != -1) {
                Player_HoldItem(&self->held, &self->data->held, PU_CAN(self)->x + 0x800, PU_CAN(self)->y + 0x800);
                int id = self->data->held.id;
                if (id != 0x1b && id != 0x31 && id != 0x32 && id != 0x33) {
                    PU_Post(self->sm, 0xb);
                }
                Player_SetAnim(self, dir, 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
            } else {
                PU_NEXT_ACTION(self, dir, Player_SetAction(self, 0);)
            }
            self->prevAction = 0x22;
            break;
        }
        if (self->prevAction == 7) {
            if (self->data->item18.id == 6) {
                self->data->held.id = 0x2e;
                self->data->held.variant = g_GameData->animals[self->animalId - 0x37].productVariant;
                self->data->held.unk3 = Tool6Level_Get() + 1;
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    Player_HoldItem(&self->held, &self->data->held, self->x, self->y - 0xc00);
                    break;
                case 2:
                    Player_HoldItem(&self->held, &self->data->held, self->x, self->y + 0x800);
                    break;
                case 1:
                    Player_HoldItem(&self->held, &self->data->held, self->x + 0x800, self->y);
                    break;
                case 3:
                    Player_HoldItem(&self->held, &self->data->held, self->x - 0x800, self->y);
                    break;
                }
            } else if (self->data->item18.id == 7) {
                self->data->held.id = 0x16f;
                self->data->held.variant = g_GameData->animals[self->animalId - 0x37].productVariant;
                if (Tool7Level_Get() + 1 >= 99) {
                    self->data->held.unk3 = 99;
                } else {
                    self->data->held.unk3 = Tool7Level_Get() + 1;
                }
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    Player_HoldItem(&self->held, &self->data->held, self->x, self->y - 0xc00);
                    break;
                case 2:
                    Player_HoldItem(&self->held, &self->data->held, self->x, self->y + 0x800);
                    break;
                case 1:
                    Player_HoldItem(&self->held, &self->data->held, self->x + 0x800, self->y);
                    break;
                case 3:
                    Player_HoldItem(&self->held, &self->data->held, self->x - 0x800, self->y);
                    break;
                }
            }
            self->animalId = -1;
            if (self->data->held.id != -1) {
                PU_Post(self->sm, 0xb);
                Player_SetAnim(self, dir, 0x20, 0);
                Player_SetAction(self, 0xc);
                Player_SetNextAction(self, 1);
            } else {
                PU_NEXT_ACTION(self, dir, Player_SetAction(self, 0);)
            }
            self->prevAction = 0x22;
            break;
        }
        if (self->animSet == 0x31) {
            self->pending333 = 1;
            PU_Post(self->sm, 0xf);
            Player_AddStaminaByKind(self, 0);
        } else if ((u32)(self->animSet - 0x2d) <= 2) {
            Player_OnToolUse(self);
        } else if (self->animSet == 7 && self->data->held.id != -1) {
            Player_LoadToolPalette(self);
            Player_LoadItemPalette(self, self->data->held.id, self->data->held.variant);
        }
        Player_CheckStaminaLevel(self);
        Player_CheckFatigueLevel(self);
        PU_NEXT_ACTION(self, dir,
            if (self->data->held.id != -1) {
                Player_SetAction(self, 1);
                Player_SetAnim(self, dir, 0x23, 0);
            } else {
                Player_SetAction(self, 0);
            })
        break;
    case 27:
        Player_SetAction(self, 0);
        break;
    case 21:
        if ((g_KeysPressed & 1) && !self->unk33D) {
            if (Entity_GetPos(self)->map == 6) {
                GameCounter16_Add(2, 1);
                if ((u32)self->unk68C >= 0x5dc) {
                    GameCounter16_Add(1, 1);
                }
                ScriptMgr_RunScript(&self->scene->runner, 0x454, 0, 0, 0, 0, 0, 0, 0);
            } else if (Entity_GetPos(self)->map == 9) {
                if ((u32)self->unk68C >= 0x5dc) {
                    GameCounter16_Add(0, 1);
                }
                ScriptMgr_RunScript(&self->scene->runner, 0x455, 0, 0, 0, 0, 0, 0, 0);
            }
            self->pending332 = 1;
            self->action = 0;
            Player_LoadToolPalette(self);
            break;
        }
        if ((u32)self->unk68C % 25 == 0) {
            if (Entity_GetPos(self)->map == 6) {
                Fatigue_AddByKind(9);
            } else if (Entity_GetPos(self)->map == 9) {
                Stamina_AddByKind(3);
            }
        }
        self->unk68C++;
        if (self->unk688 == 0 && (u32)self->unk68C > 0x78) {
            Player_SetAnim(self, dir, 0x16, 0);
            self->unk688 = 1;
        }
        break;
    case 22:
        if ((u32)self->unk6B8 <= 200) {
            self->unk6B8++;
            break;
        }
        ScriptMgr_RunScript(&self->scene->runner, 0x20a, 0, 0, 0, 0, 0, 0, 0);
        Player_SetAction(self, 0);
        self->unk6B8 = 0;
        break;
    case 23:
        if ((u32)self->unk6B8 <= 200) {
            self->unk6B8++;
            break;
        }
        ScriptMgr_RunScript(&self->scene->runner, 0x20a, 0, 0, 0, 0, 0, 0, 0);
        Player_SetAction(self, 1);
        self->unk6B8 = 0;
        break;
    case 24:
        if ((u32)self->unk6B8 <= 75) {
            self->unk6B8++;
            break;
        }
        ScriptMgr_RunScript(&self->scene->runner, 0x21d, 0, 0, 0, 0, 0, 0, 0);
        Player_SetAction(self, 0);
        self->unk6B8 = 0;
        break;
    case 25:
        if ((u32)self->unk6B8 <= 75) {
            self->unk6B8++;
            break;
        }
        ScriptMgr_RunScript(&self->scene->runner, 0x21d, 0, 0, 0, 0, 0, 0, 0);
        Player_SetAction(self, 1);
        self->unk6B8 = 0;
        break;
    case 32:
        {
            PlayerData *d = self->data;
            if (d->accessorySet == 1) {
                Player_ShowAccessoryPanel(self);
                Player_ApplyAccessory(self);
                self->data->accessorySet = 0;
            } else if (d->item18Set == 1) {
                if (d->item18.id == -1) {
                    self->itemIcon.item = NULL;
                } else {
                    Player_LoadToolPalette(self);
                    self->data->item18Set = 0;
                    Player_LoadToolAnims(self);
                }
                self->data->item18Set = 0;
            } else if (d->heldSet == 1) {
                self->held.icon.flags &= ~1;
                self->data->heldSet = 0;
            } else if (g_KeysPressed != 0) {
                self->idleFrames = 0;
                Player_SetAnim(self, dir, 0x19, 0);
                Player_SetAction(self, 4);
                if (self->data->held.id != -1) {
                    Player_LoadItemPalette(self, self->data->held.id, self->data->held.variant);
                    Player_HoldItem(&self->held, &self->data->held, self->x, self->y);
                    self->held.icon.flags &= ~1;
                    self->unk646 = 1;
                }
                Player_LoadToolAnims(self);
            }
        }
        break;
    }
    if (self->animSet == 0) {
        self->idleFrames++;
        if (self->idleFrames > 900) {
            Player_SetAnim(self, dir, 0x29, 0);
            self->loadedAnim = 0x18;
            Player_SetAction(self, 4);
            Player_SetNextAction(self, 0x20);
        }
    } else {
        self->idleFrames = 0;
    }
}

// 0x02106b50
void PlayerArg10_Copy(PlayerArg10 *dst, const PlayerArg10 *src) {
    dst->unk0 = src->unk0;
    dst->unk2 = src->unk2;
    dst->unk4 = src->unk4;
    dst->unk6 = src->unk6;
    dst->unk8 = src->unk8;
    dst->unk9 = src->unk9;
    dst->unkA = src->unkA;
    dst->unkB = src->unkB;
    dst->unkC = src->unkC;
}

// 0x02106b9c
Unk7420 *GameData_GetSub7420(GameData *gd) {
    return &gd->sub7420;
}

// 0x02106ba8
GameData *Player_GetGameData(void) {
    return g_GameData;
}

// 0x02106bb8
void Player_InitStateMsg(StateMsg *msg, int type) {
    msg->vtable = vtbl_StateMsg;
    msg->type = type;
}

// 0x02106bcc
int Player_PosToCell(int x) {
    return x >> 11;
}

// 0x02106bd4
int Player_EntityPosDir(EntityPos *pos) {
    return pos->dir;
}

// 0x02106bdc
int Player_EntityPosMap(EntityPos *pos) {
    return pos->map;
}

// 0x02106be4
void VtPureVirtualBase_SetVtable(void **obj) {
    *obj = vtbl_PureVirtualBase;
}

// 0x02106bf4
const u8 *IArrayU8_Front(const IArray<u8> *buf) {
    return &buf->At(0);
}

// 0x02106c0c
void Player_OnNewDay(Player *self, void *scene) {
    Player_ApplyAccessory(self);
    ((u8 *)self->scene)[0xc8b] = 0;
    self->vfunc18();
    Sound_StopSeq(0, 5);
    if (Sound_GetBgm() == 0x21) {
        Sound_StopStream(0);
    } else {
        Sound_StopSeq(0, 0);
    }
    Sound_RestoreHeapState();
    PlGd8E40 *g = PL_Gd8E40();
    if (g->unkC == 1) {
        g->unkC = 0;
    }
    self->unk335 = 0;
    int dir = Entity_GetPos(self)->dir;
    PlayerData *d = self->data;
    if (d->held.id != -1) {
        Player_HoldItem(&self->held.item, &d->held, self->x, self->y);
        self->held.icon.flags &= ~1;
        Player_SetAnim(self, dir, 0x23, 0);
        Player_SetAction(self, 1);
    }
    self->prevAction = 0x22;
    self->unk646 = 0x22;
    self->loadedAnim = 0x4c;
    CharaGfx_FreeAll();
    CharaGfx_Load(0x28);
    CharaGfx_Load(0x46);
    if (Entity_GetPos(self)->map == 0x38) {
        Map_Load(self->map, 0x38, 1);
    } else {
        Map_Load(self->map, 0x30, 1);
    }
    Player_SyncEntityMap(self);
    Fishing_Init(&self->fishing, self->map);
    if (self->data->held.id != -1) {
        if (Player_GetHoldState(self) == 1) {
            if (self->data->unk18 != 0x35 && self->data->unk18 != 0x36) {
                FarmAnimal_ListReturnToFarm(self->unk1EC, self->data->unk18);
                self->data->unk18 = -1;
                self->data->held = s_EmptyItem;
                self->carry.bob.unk1 = 1;
                Entity_SetHeight(self->carry.entity, 0);
                Player_SetAction(self, 0);
                Player_SetAnim(self, Entity_GetPos(self)->dir, 0, 0);
                StateMachine_Post(self->sm, 0xb);
            }
        } else if (Player_GetHoldState(self) == 0) {
            if (self->held.item->id == 0x40) {
                self->held.item->id = 0x3f;
            }
            Player_LoadItemPalette(self, self->held.item->id, self->held.item->variant);
            self->held.icon.flags |= 1;
            Player_SetAction(self, 1);
            Player_SetAnim(self, Entity_GetPos(self)->dir, 0x23, 0);
        }
        StateMachine_Post(self->sm, 0xb);
    } else {
        Player_SetAction(self, 0);
        Player_SetAnim(self, Entity_GetPos(self)->dir, 0, 0);
    }
    if (Building_GetHouseLevel() == 2) {
        Entity_SetFineX(self, 0x6200);
    } else {
        Entity_SetFineX(self, 0x2f00);
    }
    Entity_SetFineY(self, 0x4c00);
    self->unk18 = 0;
    self->unk1D = 2;
    self->flags31D[1] = 0;
    self->flags31D[2] = 0;
    self->flags31D[3] = 0;
    self->flags31D[4] = 0;
    self->flags31D[5] = 0;
    GameClockObj clock;
    s8 hour = GameClockObj()->GetTime() / 1500 % 24;
    if (self->data->fatigue >= 50) {
        DateObj date;
        _ZN4DateC1Eiiiii(&date, clock->GetYear(), clock->GetSeason(), clock->GetDay(), 8, 0);
        _ZN8TimeBase3SetERKS_(&clock, _ZNK8TimeBasegeERKS_(&clock, &date) ? _ZN8TimeBase7AddDaysEi(&date, 1) : &date);
    }
    s8 now = GameClockObj()->GetTime() / 1500 % 24;
    while (hour != now) {
        Stamina_AddByKind(2);
        Fatigue_AddByKind(0xb);
        hour++;
    }
    if (*(s32 *)&g_GameData->unkFBC[4] != -1) {
        Player_PutBasketAt(&self->unk108.sprite, 0x17900, 0x22800, 1);
    }
    g = PL_Gd8E40();
    if (g->unk4 != 0) {
        g->unk5 = 0;
    } else {
        Item item;
        PL_CopyItem(&item, &s_Player_OnNewDay_0[61]);
        if (Inventory_CountItem(&item) && self->data->held.id != 0x187) {
            g_GameData->unk8E40[5] = 0;
        } else {
            g_GameData->unk8E40[5]++;
            g = PL_Gd8E40();
            if (g->unk5 > 5) {
                g->unk10 = -1;
                *(s32 *)&g_GameData->unk8E40[0x14] = -1;
                g_GameData->unk8E40[5] = 0;
                *(u16 *)&g_GameData->unk8E40[6] = 0;
            }
        }
    }
    g_GameData->unk8E40[4] = 0;
    Sound_LoadWaveArc(FieldScene_GetBgm(scene));
    Sound_PlaySeq(FieldScene_GetBgm(scene), 0);
    RucksackViewObj view;
    RucksackView_Construct(&view);
    u32 i = 0;
    if (PL_InView(&view, i)) {
        do {
            if (view.items->At(i).id == 0x40) {
                view.items->At(i).id = 0x3f;
            }
            i++;
        } while (PL_InView(&view, i));
    }
    StateMachine_Post(self->sm, 0xb);
    _ZN18ScopedRucksackViewD1Ev(&view);
}

// 0x021072e4
void Player_SetAnim(Player *self, int dir, int anim, int flag) {
    if (anim != self->animSet) {
        Entity_SetAnimSet(self, anim);
        if (anim == 0x24 || anim == 0x22) {
            Player_ResetHeldSprite(self);
        }
    }
    if (dir != Entity_GetPos(self)->dir) {
        Entity_SetDir(self, dir);
        if (anim == 0x24 || anim == 0x22) {
            Player_ResetHeldSprite(self);
        }
    }
    if (flag != self->unk654) {
        Entity_SetAnimKeepFrame(self, flag);
        self->unk654 = flag;
    }
    Player_LoadAnimPalette(self, anim);
}

/* Id of the field state machine's current state (StateMachine::buf holds the state). */
inline int PL_StateId(Player *self) {
    const IArray<u8> *buf = &self->sm->buf;
    return ((const State *)&buf->At(0))->id;
}

#define PL_STEP(dir, x, y, s) \
    switch (dir) { \
    case 0: \
        y -= (s); \
        break; \
    case 1: \
        x += (s); \
        break; \
    case 2: \
        y += (s); \
        break; \
    case 3: \
        x -= (s); \
        break; \
    }

// 0x02107408
void Player_UpdateAction(Player *self, int dir, int anim) {
    s32 x = self->x;
    s32 y = self->y;
    int s1;
    int s2;
    int s3;
    self->lastKeys = 0;
    self->lastKeys = g_KeysPressed | g_KeysHeld;
    BOOL t = GameClockObj()->GetTime() / 1500 % 24 == 5 ? TRUE : FALSE;
    if (t) {
        t = GameClockObj()->GetTime() / 25 % 60 == 59 ? TRUE : FALSE;
    }
    if (t) {
        self->unk335 = 1;
    }
    if (self->map->id != Entity_GetPos(self)->map) {
        return;
    }
    if (self->unk335 && ((u8 *)self->scene)[0xc8b] != 1) {
        GameClockObj()->AddMinutes(1);
        ((u8 *)self->scene)[0xc8b] = 1;
        return;
    }
    if (self->action == 0x1e) {
        if (Fade_IsActive(1)) {
            return;
        }
        if (self->unk32C[0]) {
            Entity_SetFineY(self, y - 0x1000);
            self->unk32C[0] = 0;
        }
        return;
    } else if (self->action == 0x1d) {
        if (Fade_IsActive(1)) {
            return;
        }
        if (self->data->held.id != -1) {
            Player_SetAction(self, 1);
            return;
        }
        Player_SetAction(self, 0);
        return;
    } else if (self->action == 0x1f) {
        switch (dir) {
        case 0:
            y += s_Player_UpdateAction_0[0x3c - self->unk325] << 8;
            break;
        case 1:
            x -= s_Player_UpdateAction_0[0x3c - self->unk325] << 8;
            break;
        case 2:
            y -= s_Player_UpdateAction_0[0x3c - self->unk325] << 8;
            break;
        case 3:
            x += s_Player_UpdateAction_0[0x3c - self->unk325] << 8;
            break;
        }
        self->unk18 += self->zVelocity;
        self->zVelocity -= 0x10;
    }
    if (anim == 0x1b) {
        self->unk688 = 0;
        self->unk68C = 0;
    }
    if (self->data->accessory.id == 0x129) {
        if (self->data->accessory.variant == 1) {
            s1 = 0x180;
            s2 = 0x300;
            s3 = 0x480;
        } else if (self->data->accessory.variant == 0) {
            s1 = 0x80;
            s2 = 0x100;
            s3 = 0x180;
        }
    } else {
        s1 = 0x100;
        s2 = 0x200;
        s3 = 0x300;
    }
    switch (anim) {
    case 0:
        self->drawLayer = 3;
        break;
    case 1:
    case 0x1c:
    case 0x24:
        if (*(u16 *)&self->lastKeys) {
            if (self->unk31D_0[5]) {
                self->unk31D_0[5] = 0;
            }
            self->drawLayer = 3;
            if (!ScriptRunner_IsRunning(&self->scene->runner)) {
                PL_STEP(dir, x, y, s1);
                g_PlayerSpeed.prev = g_PlayerSpeed.cur;
                g_PlayerSpeed.cur = s1;
            }
        }
        break;
    case 2:
    case 0x22:
        if (*(u16 *)&self->lastKeys) {
            if (self->unk31D_0[5]) {
                self->unk31D_0[5] = 0;
            }
            self->drawLayer = 3;
            if (!ScriptRunner_IsRunning(&self->scene->runner)) {
                PL_STEP(dir, x, y, s2);
                g_PlayerSpeed.prev = g_PlayerSpeed.cur;
                g_PlayerSpeed.cur = s2;
            }
        }
        break;
    case 0x17:
        if ((PL_StateId(self) == 0x3b || PL_StateId(self) == 0x3e || PL_StateId(self) == 0x3f) &&
            ScriptRunner_IsRunning(&self->scene->runner)) {
            Player_SetAnim(self, Entity_GetPos(self)->dir, 0, 0);
        } else if (!self->unk31D_0[5]) {
            if (self->unk24[0x10]) {
                self->drawLayer = 2;
                PL_STEP(dir, x, y, 0x200);
            }
        } else if (self->unk24[0x10]) {
            self->unk1D = 0;
            self->held.icon.flags &= ~1;
            if (self->data->unk18 != -1) {
                if (self->data->unk18 == 0x35) {
                    UiPos_SetShown(&FieldScene_GetEntity(self->scene, 0x35)->x, 0);
                }
                if (self->data->unk18 == 0x36) {
                    UiPos_SetShown(&FieldScene_GetEntity(self->scene, 0x36)->x, 0);
                }
            }
            PL_STEP(dir, x, y, 0xa0);
            if (y < 0x5200) {
                y += 0x80;
            } else if (y > 0x5200) {
                y -= 0x80;
            }
            Entity_SetFineY(self, y);
            Entity_SetFineX(self, x);
        }
        break;
    case 0x21:
        if ((PL_StateId(self) == 0x3b || PL_StateId(self) == 0x3e || PL_StateId(self) == 0x3f) &&
            ScriptRunner_IsRunning(&self->scene->runner)) {
            Player_SetAnim(self, Entity_GetPos(self)->dir, 0x23, 0);
        } else if (!self->unk24[0x10]) {
            if (Player_GetHoldState(self) == 0) {
                self->held.speed = 0x200;
            } else if (Player_GetHoldState(self) == 1) {
                self->carry.throwZSpeed = 0x200;
            }
        } else {
            self->drawLayer = 2;
            PL_STEP(dir, x, y, 0x200);
            if (Player_GetHoldState(self) == 0) {
                self->held.icon.height += self->held.speed;
                self->held.speed -= 0x40;
            } else if (Player_GetHoldState(self) == 1) {
                Entity_SetHeight(self->carry.entity, self->carry.entity->unk18 + self->carry.throwZSpeed);
                self->carry.throwZSpeed -= 0x40;
            }
        }
        break;
    case 0x25:
        if (!Player_MountHorse(self)) {
            return;
        }
        break;
    case 0x14:
        self->drawLayer = 3;
        if (!ScriptRunner_IsRunning(&self->scene->runner)) {
            PL_STEP(dir, x, y, s1);
            g_PlayerSpeed.prev = g_PlayerSpeed.cur;
            g_PlayerSpeed.cur = s1;
        }
        break;
    case 0x12:
        self->drawLayer = 3;
        if (!ScriptRunner_IsRunning(&self->scene->runner)) {
            PL_STEP(dir, x, y, s3);
            g_PlayerSpeed.prev = g_PlayerSpeed.cur;
            g_PlayerSpeed.cur = s3;
        }
        break;
    case 0x11:
        if ((PL_StateId(self) == 0x3b || PL_StateId(self) == 0x3e || PL_StateId(self) == 0x3f) &&
            ScriptRunner_IsRunning(&self->scene->runner)) {
            Player_SetAnim(self, Entity_GetPos(self)->dir, 0x13, 0);
        } else {
            self->drawLayer = 2;
            PL_STEP(dir, x, y, 0x300);
        }
        break;
    case 0xd:
        if (!Player_DismountHorse(self)) {
            return;
        }
        break;
    case 0x20:
        switch (Player_GetHoldState(self)) {
        case 0:
            if (!Player_LiftHeldItem(self)) {
                return;
            }
            break;
        case 1:
            if (!Player_LiftCarriedEntity(self)) {
                return;
            }
            break;
        }
        break;
    case 0x2b:
        switch (Player_GetHoldState(self)) {
        case 0:
            if (!Player_ThrowHeldItem(self)) {
                return;
            }
            break;
        case 1:
            if (!Player_ThrowCarriedEntity(self)) {
                return;
            }
            break;
        }
        break;
    /* Do-nothing cases: they shape the compare tree. One value of 0x13..0x2a without code is needed
       for the ROM's 0x12..0x2b jump table (any one of them gives the same code; 0x13 is a guess). */
    case 0x13:
    case 0x3f:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
        break;
    }
    if (x != self->x || y != self->y) {
        int px = x >> 8;
        int py = y >> 8;
        if (self->action == 0x1f) {
            dir = (Entity_GetPos(self)->dir + 2) % 4;
        }
        switch (dir) {
        case 0:
            py -= 8;
            break;
        case 1:
            px += 7;
            break;
        case 2:
            py += 6;
            break;
        case 3:
            px -= 7;
            break;
        }
        int tx = px >> 3;
        int ty = py >> 3;
        u8 attr;
        if (self->unk32C[0]) {
            attr = Map_GetAttr(self->map, x >> 11, (y - 0x1000) >> 11);
        } else {
            attr = Map_GetAttr(self->map, x >> 11, y >> 11);
        }
        switch (attr & 0xf0) {
        case 0x10:
            if (anim != 0x25) {
                int map = self->map->id;
                int index;
                if (self->unk32C[0]) {
                    self->warp = (int)Warp_Find(map, x, y - 0x1000, &index);
                    if (self->action == 1) {
                        Player_SetAnim(self, Entity_GetPos(self)->dir, 0x23, 0);
                    } else {
                        Player_SetAnim(self, Entity_GetPos(self)->dir, 0, 0);
                    }
                } else {
                    self->warp = (int)Warp_Find(map, x, y, &index);
                    Entity_SetFineX(self, x);
                    Entity_SetFineY(self, y);
                }
                if (((MapWarp *)self->warp)->map == 0x3a) {
                    Mine_SetId(index - 1);
                    Mine_SetFloor(0);
                }
                self->warpMap = ((MapWarp *)self->warp)->map;
                g_GameData->unk5238[3] = index;
                Player_RunArrivalEvent(self, map, (MapWarp *)self->warp);
                return;
            }
            break;
        case 0xf0:
            if (!self->unk326[2]) {
                if (self->action != 0x1f) {
                    if (self->action == 1) {
                        Player_SetAnim(self, dir, 0x23, 0);
                    } else {
                        Player_SetAnim(self, dir, 0, 0);
                    }
                    self->warp = 0;
                    g_GameData->unk5238[3] = 0xff;
                    ScriptMgr_RunScript(&self->scene->runner, 0x44e, 0, 0, 0, 0, 0, 0, 0);
                }
                self->unk326[2] = 1;
            }
            break;
        case 0xd0: {
            if (self->action == 1) {
                self->unk325 = 0;
                Player_SetAnim(self, dir, 0x23, 0);
            } else if (self->action == 0x1f) {
                if (self->data->held.id != -1) {
                    Player_LoadItemPalette(self, self->data->held.id, self->data->held.variant);
                    Player_HoldItem(&self->held, &self->data->held, self->x, self->y);
                    self->held.icon.flags |= 1;
                    StateMachine_Post(self->sm, 0xb);
                    self->action = 1;
                    Player_SetAnim(self, dir, 0x23, 0);
                } else {
                    Player_SetAnim(self, dir, 0, 0);
                    self->action = 0;
                }
                self->unk325 = 0;
            }
            int floor = Mine_GetFloor();
            int amount;
            switch (Mine_GetId()) {
            case 0:
                floor += 1;
                amount = 1;
                break;
            case 1:
                amount = Rand_Range(1, 10);
                floor += amount;
                if (floor > 0xff) {
                    floor = 0xff;
                }
                break;
            case 2:
                amount = Rand_Range(1, 100);
                floor += amount;
                if (floor > 999) {
                    floor = 999;
                }
                break;
            case 3:
                amount = Rand_Range(1, 300);
                floor += amount;
                if (floor > 0xffff) {
                    floor = 0xffff;
                }
                break;
            }
            self->warpMap = Mine_EnterFloor(floor);
            MineGrid_DrawFieldTile(tx >> 1, ty >> 1);
            self->warp = 0;
            g_GameData->unk5238[3] = 0xff;
            ScriptMgr_RunScript(&self->scene->runner, 0x44f, 0, 0, 0, 0, 0, 0, 0);
            Sound_PlaySeq(0xc6, 2);
            if (self->data->stamina) {
                Stamina_Add(-amount);
            } else {
                Fatigue_Add(amount);
            }
            self->unk18 = 0;
            self->zVelocity = 0;
            break;
        }
        case 0xe0:
            if (!self->unk326[2]) {
                if (self->action != 0x1f) {
                    if (self->action == 1) {
                        Player_SetAnim(self, dir, 0x23, 0);
                    } else {
                        Player_SetAnim(self, dir, 0, 0);
                    }
                    self->warp = 0;
                    g_GameData->unk5238[3] = 0xff;
                    ScriptMgr_RunScript(&self->scene->runner, 0x44d, 0, 0, 0, 0, 0, 0, 0);
                }
                self->unk326[2] = 1;
            }
            break;
        case 0xc0:
            if (self->unk32C[0] && self->data->held.id == -1) {
                if (Entity_GetPos(self)->map == 6) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x452, 0, 0, 0, 0, 0, 0, 0);
                    self->action = 0x15;
                    self->unk32C[0] = 0;
                } else if (Entity_GetPos(self)->map == 9) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x453, 0, 0, 0, 0, 0, 0, 0);
                    self->action = 0x15;
                    self->unk32C[0] = 0;
                }
                Player_LoadItemPalette(self, 1, 0);
            }
            break;
        default:
            if (!self->unk32C[0]) {
                self->unk326[2] = 0;
            }
            break;
        }
        if (Map_GetAttr(self->map, self->x >> 11, self->y >> 11) == 4) {
            if ((u8)(self->action + 0xf0) <= 4) {
                self->unk1C = 1;
                self->spriteFlags |= 2;
                if (FieldScene_GetEntity(self->scene, 0x34)->GetMap() == self->GetMap()) {
                    Entity_SetObjPriority(FieldScene_GetEntity(self->scene, 0x34), 1);
                    Entity_SetSpriteFlags(FieldScene_GetEntity(self->scene, 0x34), 2);
                }
            }
        } else {
            /* declared here, assigned below: the ROM's three stack copies; below the warp index's slot */
            MapTile tile;
            int map = Entity_GetPos(self)->map;
            self->unk1C = 2;
            if (anim == 0x17 || (u8)(self->action + 0xf0) <= 4) {
                tile = Field_ReadTile(map, x >> 12, y >> 12);
                if (tile.raw != -1) {
                    self->unk1C = 1;
                }
            }
            self->spriteFlags &= ~2;
            if (FieldScene_GetEntity(self->scene, 0x34)->GetMap() == self->GetMap()) {
                Entity_SetObjPriority(FieldScene_GetEntity(self->scene, 0x34), 2);
                Entity_ClearSpriteFlags(FieldScene_GetEntity(self->scene, 0x34), 2);
            }
        }
        if (ScriptRunner_IsRunning(&self->scene->runner)) {
            goto set;
        }
        BOOL snap = FALSE;
        BOOL slide = TRUE;
        if ((Map_GetAttr(self->map, tx, ty) & 1) && !(Map_GetAttr(self->map, tx, ty) & 2) &&
            (Entity_GetPos(self)->map < 0x39 || Entity_GetPos(self)->map >= 0x41)) {
            if (anim == 2 || anim == 0x22 || anim == 0x12) {
                int ax = self->x >> 8;
                int ay = self->y >> 8;
                switch (dir) {
                case 0:
                    ay -= 0x1a;
                    break;
                case 1:
                    ax += 0x1a;
                    break;
                case 2:
                    ay += 0x1a;
                    break;
                case 3:
                    ax -= 0x1a;
                    break;
                }
                if (ax << 8 <= 0 || ax << 8 >= self->map->width << 11 || ay << 8 <= 0 ||
                    ay << 8 >= self->map->height << 11) {
                    x = self->x;
                    y = self->y;
                } else {
                    if (!(Map_GetAttr(self->map, ax >> 3, ay >> 3) & 3)) {
                        if (self->action == 0x12) {
                            Player_SetAnim(self, dir, 0x11, 0);
                            self->loadedAnim = 0x12;
                            Entity_SetAnimSet(FieldScene_GetEntity(self->scene, 0x34), 6);
                            Player_SetNextAction(self, 0x12);
                            Sound_PlaySeq(0xa4, 3);
                        } else if (self->action == 1) {
                            Player_SetAnim(self, dir, 0x21, 0);
                            Sound_PlaySeq(0xa4, 3);
                            Player_SetNextAction(self, 1);
                        } else {
                            Player_SetAnim(self, dir, 0x17, 0);
                            Sound_PlaySeq(0xa4, 3);
                            Player_SetNextAction(self, 0);
                        }
                        Player_SetAction(self, 4);
                    } else {
                        x = self->x;
                        y = self->y;
                    }
                }
            } else {
                if (anim == 0x11 || anim == 0x21 || anim == 0x17) {
                    slide = FALSE;
                } else {
                    slide = TRUE;
                }
            }
        }
        Map_GetAttr(self->map, tx, ty);
        if ((Map_GetAttr(self->map, tx, ty) & 3) && slide) {
            snap = TRUE;
            if ((Map_GetAttr(self->map, tx, ty) & 0xf0) != 0x30) {
                switch (dir) {
                case 0:
                case 2:
                    if (!(Map_GetAttr(self->map, tx + 1, ty) & 3)) {
                        x += g_PlayerSpeed.cur;
                    } else if (!(Map_GetAttr(self->map, tx - 1, ty) & 3)) {
                        x -= g_PlayerSpeed.cur;
                    }
                    break;
                case 1:
                case 3:
                    if (!(Map_GetAttr(self->map, tx, ty + 1) & 3)) {
                        y += g_PlayerSpeed.cur;
                    } else if (!(Map_GetAttr(self->map, tx, ty - 1) & 3)) {
                        y -= g_PlayerSpeed.cur;
                    }
                    break;
                }
            }
        } else if (slide) {
            switch (dir) {
            case 0:
            case 2: {
                int c = (px - 7) >> 3;
                if ((u8)(Map_GetAttr(self->map, c, ty) & 3)) {
                    x += g_PlayerSpeed.cur;
                    if (x > ((c + 1) * 8 + 7) << 8) {
                        x = ((c + 1) * 8 + 7) << 8;
                    }
                }
                c = (px + 7) >> 3;
                if ((u8)(Map_GetAttr(self->map, c, ty) & 3)) {
                    x -= g_PlayerSpeed.cur;
                    if (x < (c * 8 - 8) << 8) {
                        x = (c * 8 - 8) << 8;
                    }
                }
                break;
            }
            case 1:
            case 3: {
                int c = (py - 8) >> 3;
                if ((u8)(Map_GetAttr(self->map, tx, c) & 3)) {
                    y += g_PlayerSpeed.cur;
                    if (y > ((c + 1) * 8 + 8) << 8) {
                        y = ((c + 1) * 8 + 8) << 8;
                    }
                }
                c = (py + 6) >> 3;
                if ((u8)(Map_GetAttr(self->map, tx, c) & 3)) {
                    y -= g_PlayerSpeed.cur;
                    if (y < (c * 8 - 7) << 8) {
                        y = (c * 8 - 7) << 8;
                    }
                }
                break;
            }
            }
        }
        if (snap) {
            switch (dir) {
            case 0:
                y = ((ty + 1) * 8 + 8) << 8;
                break;
            case 1:
                x = (tx * 8 - 8) << 8;
                break;
            case 2:
                y = (ty * 8 - 7) << 8;
                break;
            case 3:
                x = ((tx + 1) * 8 + 7) << 8;
                break;
            }
        }
        if (Player_IsBlockedByEntity(self, x, y) && self->animSet != 0x11) {
            x = self->x;
            y = self->y;
        }
    }
set:
    Entity_SetFineX(self, x);
    Entity_SetFineY(self, y);
    if (self->action == 1 || anim == 0x21 || self->action == 0x1f) {
        Player_MoveHeldTo(self, x, y);
    }
    if (self->action != 0x1f) {
        return;
    }
    if (self->unk18 >= 0) {
        return;
    }
    self->unk18 = 0;
    /* The thrown item has landed: money items (0x1b, 0x31..0x33) are converted, others are held again. */
    int id = self->data->held.id;
    if (id != -1) {
        if (id == 0x1b || (u16)(s16)(id - 0x31) <= 2) {
            int money = 0;
            switch (id) {
            case 0x1b:
                money = Rand_Range(1, 10);
                break;
            case 0x31:
                money = Rand_Range(5, 0x14);
                break;
            case 0x32:
                money = Rand_Range(0xf, 0x1e);
                break;
            case 0x33:
                money = Rand_Range(0x19, 0x32);
                break;
            }
            AddMoney(money);
            Player_SetAnim(self, dir, 0x1d, 0);
            self->loadedAnim = 0;
            Player_SetAction(self, 4);
            Player_SetNextAction(self, 0);
            self->data->held = s_EmptyItem;
            self->held.item = NULL;
            self->held.icon.flags &= ~1;
            Player_LoadToolPalette(self);
            StateMachine_Post(self->sm, 0xb);
            return;
        }
        Player_LoadItemPalette(self, id, self->data->held.variant);
        Player_HoldItem(&self->held, &self->data->held, self->x, self->y);
        self->held.icon.flags |= 1;
        StateMachine_Post(self->sm, 0xb);
        self->action = 1;
        return;
    }
    self->action = 0;
}

// 0x02108e30
void Player_Draw(Player *self, MapObj *map) {
    Entity_Draw(self, map, (u16)self->GetPixelY(), self->drawLayer);
    PlayerData *d = self->data;
    if (d->item18.id != -1 && !d->item18Set) {
        if (map->id == self->GetMap()) {
            SpriteMgr_Add(g_SpriteMgr, 2, OAM_PRIO(&self->itemIcon.icon), &self->itemIcon.icon, 1);
        }
    }
    if (self->held.item != NULL && self->held.item->id != -1 && !self->data->heldSet) {
        if (map->id == self->GetMap() && self->data->unk18 == -1) {
            SpriteMgr_Add(g_SpriteMgr, 2, OAM_PRIO(&self->held.icon), &self->held.icon, 1);
        }
    }
    if (map->id == *(s32 *)&g_GameData->unkFBC[4]) {
        if (self->data->held.id != 0x188 || self->action == 0xf) {
            self->unk108.sprite.visFlags |= 1;
            SpriteMgr_Add(g_SpriteMgr, self->unk108.spriteLayer, (u16)((self->unk108.sprite.y + self->unk108.sprite.height) >> 8),
                          &self->unk108.sprite, 0);
        }
    }
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY(self->unk40), self->drawLayer);
    SpriteMgr_Add(g_SpriteMgr, 3, SPRITE_PRIO(&self->held.sprite), &self->held.sprite, 0);
    if (map->id == *(int *)self->fishing.unk4) {
        Fishing_Draw(&self->fishing);
    }
    if (map->id == *(s32 *)g_GameData->unk8E40) {
        Player340_Draw(&self->unk340.sprite);
    }
    if (map->id == self->GetMap()) {
        Player_DrawEffects(self->sprites370);
    }
}

// 0x021090d4
void Player_CenterCamera(Player *self) {
    Map_CenterOn(self->map, self->x, self->y);
}

// 0x021090f0
u8 Player_SetAction(Player *self, u8 action) {
    u8 old = self->action;
    self->action = action;
    return old;
}

// 0x02109100
u8 Player_SetNextAction(Player *self, int v) {
    self->unk646 = v;
    return self->unk646;
}

// 0x0210910c
u8 Player_SetPrevAction(Player *self, int v) {
    self->prevAction = v;
    return self->prevAction;
}

// 0x02109118
void Player_SetPixelPos(Player *self, int x, int y) {
    Entity_SetPixelX(self, x);
    Entity_SetPixelY(self, y);
}

// 0x02109138
void Player_AddStaminaByKind(Player *self, u8 a) {
    PlayerData *d = self->data;
    if (d->stamina == 0 && d->accessory.id != 0x130 && d->accessory.id != 0x132) {
        Player_AddFatigueByKind(self, 7);
    } else {
        Stamina_AddByKind(a);
    }
    Player_CheckStaminaLevel(self);
}

// 0x02109188
void Player_CheckStaminaLevel(Player *self) {
    PlayerData *d = self->data;
    u8 st = d->stamina;
    if (st == 0) {
        if (self->lastStamina != 0) {
            Player_LoadAnim14(self, 0x3f);
        }
    } else {
        u8 max = d->maxStamina;
        if (max / 20 >= st) {
            if (self->lastStamina > max / 20) {
                Player_LoadAnim14(self, 0x40);
            }
        } else if (max / 5 >= st) {
            if (self->lastStamina > max / 5) {
                Player_LoadAnim14(self, 0x41);
            }
        } else if (max / 2 >= st) {
            if (self->lastStamina > max / 2) {
                Player_LoadAnim14(self, 0x42);
            }
        }
    }
    self->lastStamina = self->data->stamina;
}

// 0x02109278
void Player_AddFatigueByKind(Player *self, int a) {
    Fatigue_AddByKind(a);
    Player_CheckFatigueLevel(self);
}

// 0x02109294
void Player_CheckFatigueLevel(Player *self) {
    PlayerData *d = self->data;
    u8 f = d->fatigue;
    u8 max = d->maxFatigue;
    if (max == f) {
        if (!GameFlag_Test(0x796)) {
            GameFlag_Set(0x796);
            Money_PayPendingIncome();
        }
        ScriptMgr_RunScript(&self->scene->runner, 0x270, 0, 0, 0, 0, 0, 0, 0);
    } else if (max / 5 * 4 <= f) {
        if (self->lastFatigue < max / 5 * 4) {
            Player_LoadAnim2C(self, 0x44);
            self->vfunc14(7, 0x12c);
            Sound_SetTrackPitch(0, -0x20);
        }
    } else if (max / 2 <= f) {
        if (self->lastFatigue < max / 2) {
            Player_LoadAnim2C(self, 0x45);
        }
    }
    self->lastFatigue = self->data->fatigue;
}

// 0x021093ac
BOOL Player_OnToolUse(Player *self) {
    BOOL flag = GameFlag_Test(0x76b);
    self->lastStamina = self->data->stamina;
    self->lastFatigue = self->data->fatigue;
    self->pending32B = flag ? 1 : 0;
    int tool = self->data->item18.id;
    if (tool <= 5) {
        ToolExp_Add(tool, (flag + 1) * 100);
        Stamina_UseTool(self->data->item18.id, self->data->item18.variant == 6 ? 1 : 0, self->unk656);
        if (self->data->item18.variant == 6) {
            Player_AddFatigueByKind(self, 8);
        }
        if (self->unk336) {
            Player_AddFatigueByKind(self, 0xc);
            self->unk336 = 0;
        }
    } else {
        if (tool == 6) {
            ToolExp_Add(self->data->item18.id, GameFlag_Test(0x76b) * 100 + 100);
            u16 v = ToolExp_Get(6);
            if (v == s_ToolExp_Set_0 && Tool6Level_Get() < s_Player_OnToolUse_1) {
                Tool6Level_Add(1);
                ToolExp_Set(6, 0);
            }
        }
        if (self->data->item18.id == 7) {
            ToolExp_Add(7, GameFlag_Test(0x76b) * 100 + 100);
            u16 v = ToolExp_Get(7);
            if (v == s_ToolExp_Set_0 && Tool7Level_Get() < s_Player_OnToolUse_0) {
                Tool7Level_Add(1);
                ToolExp_Set(7, 0);
            }
        }
        Stamina_UseTool(self->data->item18.id, 0, 0);
        switch (self->data->item18.id) {
        case 0xc7:
        case 0xc8:
        case 0xc9:
        case 0xca:
        case 0xcb:
        case 0xcc:
        case 0xcd:
        case 0xce:
        case 0xcf:
        case 0xd0:
        case 0xd1:
        case 0xd2:
        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7:
        case 0xd8:
        case 0xd9:
        case 0xda:
        case 0xdb:
        case 0xdc:
        case 0xdd:
        case 0xde:
        case 0xdf:
        case 0xe0:
        case 0xe1:
        case 0xe2:
        {
            GameData *gd = g_GameData;
            if (gd->item18.unk3 > 1) {
                gd->item18.unk3--;
            } else {
                gd->item18 = s_EmptyItem;
            }
            StateMachine_Post(self->sm, 0xb);
            break;
        }
        }
    }
    GameFlag_Clear(0x76b);
    Player_AddStaminaByKind(self, 6);
    if (Weather_GetToday() >= 1 && PL_IsOutside(self)) {
        Player_AddFatigueByKind(self, 0);
    }
    if (PL_Hour() >= 22) {
        Player_AddFatigueByKind(self, 1);
    }
    if (PL_Hour() < 6) {
        Player_AddFatigueByKind(self, 2);
    }
    self->pending32E = 1;
    self->pending32F = 1;
    return flag ? TRUE : FALSE;
}

// 0x02109774
BOOL Player_IsBlockedByEntity(Player *self, s32 x, s32 y) {
    for (u16 id = 1; id < 0xc3; id++) {
        u32 w;
        u32 h;
        s32 ex;
        s32 ey;
        int map;
        if (id >= 0x53 && id < 0xb3) {
            continue;
        }
        if (FieldScene_GetEntity(self->scene, id) == NULL) {
            continue;
        }
        if (!UiPos_IsShown((MapSprite *)&FieldScene_GetEntity(self->scene, id)->x)) {
            continue;
        }
        if (FieldScene_GetEntity(self->scene, id)->IsPosFlag0()) {
            continue;
        }
        if (id == g_GameData->unk24) {
            continue;
        }
        Entity *e = FieldScene_GetEntity(self->scene, id);
        if (e->hasOwnPos) {
            map = e->ownMap;
        } else {
            EntityPos *p = Entity_GetPosConst(e);
            map = p->map;
        }
        if (map != Entity_GetPos(self)->map) {
            continue;
        }
        if (id == 0x35 || id == 0x36) {
            continue;
        }
        if (id == 0x34) {
            if (!EventFlag_Is26ESet() || self->action == 0x12 || self->animSet == 0x11) {
                continue;
            }
        }
        ex = FieldScene_GetEntity(self->scene, id)->x;
        ey = FieldScene_GetEntity(self->scene, id)->y;
        if (id < 0x34) {
            w = 0x10;
            h = 6;
        } else if (id == 0x34) {
            w = 0x10;
            h = 4;
        } else if (id < 0x37) {
            w = 0xc;
            h = 4;
        } else if (id < 0x53) {
            w = 0xe;
            h = 8;
        } else if (id < 0xaf) {
            w = 0xe;
            h = 6;
        } else if (id < 0xb3) {
            w = 0xe;
            h = 8;
        } else if (id < 0xc3) {
            w = 0xe;
            h = 4;
        }
        if (x - 0x800 > (s32)(ex + (w >> 1) * 0x100)) {
            continue;
        }
        if (x + 0x800 < (s32)(ex - (w >> 1) * 0x100)) {
            continue;
        }
        if (y - 0x800 > (s32)(ey + h * 0x100)) {
            continue;
        }
        if (y + 0x800 < (s32)(ey - h * 0x100)) {
            continue;
        }
        if (id == 0x34 && self->unk65A == 0) {
            Horse_Bump(self->unk200);
        }
        if (id >= 0x37 && id <= 0x52 && self->unk65A == 0) {
            if (!FarmAnimal_ListBumpLivestock(self->unk1EC, id)) {
                continue;
            }
        }
        return self->unk65A == 0 ? TRUE : FALSE;
    }
    s32 fx = GameData_FBC()->x;
    s32 fy = GameData_FBC()->y;
    if (self->unk108.sprite.visFlags & 1) {
        if (x - 0x800 <= fx + 0x600 && x + 0x800 >= fx - 0x600 && y - 0x400 <= fy + 0x300 &&
            y + 0x800 >= fy - 0x600) {
            return self->unk65A == 0 ? TRUE : FALSE;
        }
    }
    self->unk65A = 0;
    return FALSE;
}

// 0x02109a5c
BOOL Player_IsFacingEntity(Player *self, int which) {
    if (self->map->id != FieldScene_GetEntity(self->scene, which)->GetMap()) {
        return FALSE;
    }
    if (which == 0x34 && !EventFlag_Is26ESet()) {
        return FALSE;
    }
    int dx = (self->x >> 8) - (FieldScene_GetEntity(self->scene, which)->x >> 8);
    int dy = (self->y >> 8) - (FieldScene_GetEntity(self->scene, which)->y >> 8);
    if (dx <= 22 && dx >= -22 && dy <= 16 && dy >= -16) {
        if (dx <= 0 && Entity_GetPos(self)->dir == 1 && dy <= 12 && dy >= -12) {
            return TRUE;
        }
        if (dx >= 0 && Entity_GetPos(self)->dir == 3 && dy <= 12 && dy >= -12) {
            return TRUE;
        }
        if (dy <= 0 && Entity_GetPos(self)->dir == 2) {
            return TRUE;
        }
        if (dy >= 0 && Entity_GetPos(self)->dir == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x02109bc4
int Player_FindTalkTarget(Player *self) {
    int dx;
    int dy;
    int bestDy = 0x10;
    int best = -1;
    int bestDx = 0x12;
    for (int id = 1; id < 0xaf; id++) {
        if (id >= 0x34 && id < 0x53) {
            continue;
        }
        if (FieldScene_GetEntity(self->scene, id) == NULL) {
            continue;
        }
        if (!UiPos_IsShown((MapSprite *)&FieldScene_GetEntity(self->scene, id)->x)) {
            continue;
        }
        int map = FieldScene_GetEntity(self->scene, id)->GetMap();
        if (map != self->GetMap()) {
            continue;
        }
        dx = (self->x >> 8) - (FieldScene_GetEntity(self->scene, id)->x >> 8);
        dy = (self->y >> 8) - (FieldScene_GetEntity(self->scene, id)->y >> 8);
        int adx = dx < 0 ? -dx : dx;
        int ady = dy < 0 ? -dy : dy;
        if (dx <= 18 && dx >= -18 && dy <= 16 && dy >= -16) {
            if (dx <= 0 && Entity_GetPos(self)->dir == 1 && dy <= 12 && dy >= -12) {
                if (bestDx + bestDy > adx + ady) {
                    best = id;
                    bestDx = adx;
                    bestDy = ady;
                }
            }
            if (dx >= 0 && Entity_GetPos(self)->dir == 3 && dy <= 12 && dy >= -12) {
                if (bestDx + bestDy > adx + ady) {
                    best = id;
                    bestDx = adx;
                    bestDy = ady;
                }
            }
            if (dy <= 0 && Entity_GetPos(self)->dir == 2) {
                if (bestDx + bestDy > adx + ady) {
                    best = id;
                    bestDx = adx;
                    bestDy = ady;
                }
            }
            if (dy >= 0 && Entity_GetPos(self)->dir == 0) {
                if (bestDx + bestDy > adx + ady) {
                    best = id;
                    bestDx = adx;
                    bestDy = ady;
                }
            }
        }
    }
    return best;
}

// 0x02109e10
BOOL Player_IsEntityNearTile(Player *self, int which, int x, int y, int map) {
    if (map != FieldScene_GetEntity(self->scene, which)->GetMap()) {
        return FALSE;
    }
    int dx = x - (FieldScene_GetEntity(self->scene, which)->x >> 12);
    int dy = y - (FieldScene_GetEntity(self->scene, which)->y >> 12);
    if (dx <= 1 && dx >= -1 && dy <= 1 && dy >= -1) {
        return TRUE;
    }
    return FALSE;
}

// 0x02109eac
int Player_GetHorseSide(Player *self) {
    if (self->map->id != FieldScene_GetEntity(self->scene, 0x34)->GetMap()) {
        return 0;
    }
    int dx = (self->x >> 8) - (FieldScene_GetEntity(self->scene, 0x34)->x >> 8);
    int dy = (self->y >> 8) - (FieldScene_GetEntity(self->scene, 0x34)->y >> 8);
    if (dx <= 24 && dx >= -24 && dy <= 14 && dy >= -14) {
        if (dx <= 0 && Entity_GetPos(self)->dir == 1) {
            return dy <= 0 ? 1 : 2;
        }
        if (dx >= 0 && Entity_GetPos(self)->dir == 3) {
            return dy <= 0 ? 2 : 1;
        }
        if (dy <= 0 && Entity_GetPos(self)->dir == 2) {
            return dx <= 0 ? 2 : 1;
        }
        if (dy >= 0 && Entity_GetPos(self)->dir == 0) {
            return dx <= 0 ? 1 : 2;
        }
    }
    return 0;
}

// 0x0210a004
BOOL Player_MountHorse(Player *self) {
    /* Function-local statics (.bss+0x1A/+0x1B): unlike a global, mwcc's scheduler does not alias
       them with the self-> stores, so 0x180 is materialised before the `count = 0` store ([PD]).
       `unused` is the unreferenced byte at +0x1B (an unused local static is still emitted). */
    static u8 count;
    static u8 unused;
    s32 ny;
    s32 tx = FieldScene_GetEntity(self->scene, 0x34)->x;
    s32 ty = FieldScene_GetEntity(self->scene, 0x34)->y;
    s32 x = self->x;
    s32 y = self->y;
    ny = y;
    int dx = x - tx;
    int dy = y - ty;
    if (!PL_Anim(self)->frame) {
        count = 0;
        self->zVelocity = 0x180;
        return FALSE;
    }
    s32 nx = x - dx / 12;
    if (dx > 0) {
        if (x <= tx - 0x200) {
            nx = tx - 0x200;
        }
    } else {
        if (x >= tx - 0x200) {
            nx = tx - 0x200;
        }
    }
    ny -= dy / 12;
    if (dy > 0) {
        if (y < ty) {
            ny = ty;
        }
    } else {
        if (y > ty) {
            ny = ty;
        }
    }
    self->unk18 += self->zVelocity;
    self->zVelocity -= 0x1c;
    if (self->zVelocity < 0 && self->unk18 < 0xa00) {
        self->unk18 = 0xa00;
        Entity_SetFineX(self, tx);
        Entity_SetFineY(self, ty);
        int dir = Entity_GetPosConst(FieldScene_GetEntity(self->scene, 0x34))->dir;
        Player_SetAction(self, 0x12);
        Player_SetAnim(self, dir, 0x13, 0);
        self->unk18 = 0;
        self->loadedAnim = 0x4c;
        Entity_SetFineX(self, FieldScene_GetEntity(self->scene, 0x34)->x);
        Entity_SetFineY(self, FieldScene_GetEntity(self->scene, 0x34)->y);
        FarmAnimal_ListSetPlayerRiding(self->unk1EC, 1);
        return TRUE;
    }
    count++;
    Entity_SetFineX(self, nx);
    Entity_SetFineY(self, ny);
    return FALSE;
}

/* Range test of the dismount: a statement-expression macro with the limit in its own local (an
   inline returning BOOL materialises the result). */
#define NEAR(v, c) ({ s32 lim_ = (c); s32 lo_ = lim_ - 0x700; if ((v) < lo_) lo_ = 0; lo_ != 0 && (v) <= lim_ + 0x700; })

// 0x0210a1d0
BOOL Player_DismountHorse(Player *self) {
    static u8 count;
    u8 dir;
    s32 x = self->x;
    s32 y = self->y;
    MapSpriteAnim *anim = PL_Anim(self);
    if (anim->frame == 0 && anim->timer == anim->duration) {
        self->unk18 = 0xa00;
        count = 0;
        self->zVelocity = 0xa0;
        return FALSE;
    }
    switch (Entity_GetPos(self)->dir) {
    case 0:
        if (self->unk66C == 3 && NEAR(x, self->unk664)) break;
        x += 0xc0;
        break;
    case 1:
        if (self->flags31D[0] != 0) break;
        if (self->unk66C == 0 && NEAR(y, self->unk668)) break;
        y += 0x80;
        break;
    case 2:
        if (self->unk66C == 1 && NEAR(x, self->unk664)) break;
        x -= 0xc0;
        break;
    case 3:
        if (self->unk66C == 2 && NEAR(y, self->unk668)) break;
        y -= 0x80;
        break;
    }
    self->unk18 += self->zVelocity;
    self->zVelocity -= 0x1c;
    if (self->unk18 < 0) {
        self->unk18 = 0;
        self->unk65A = 1;
        u8 d = dir + 3;
        if (self->flags31D[0] != 1) {
            Entity_SetFineX(self, x);
            Entity_SetFineY(self, y);
            Entity *e = (Entity *)self->unk200;
            if (Pet_GainDailyAffection(e->id, ((void **)e)[0x1d])) {
                e->vfunc14(1, 0x3c);
            }
            PlayerData *data = self->data;
            d &= 3;
            if (data->held.id != -1) {
                Player_LoadItemPalette(self, data->held.id, data->held.variant);
                Player_HoldItem(&self->held.item, &self->data->held, self->x, self->y);
                self->held.icon.flags &= ~1;
                Player_SetAnim(self, d, 0x23, 0);
                Player_SetAction(self, 1);
            } else {
                Player_SetAnim(self, d, 0, 0);
                Player_SetAction(self, 0);
            }
            self->unk18 = 0;
            self->unk1C = 2;
            Player_LoadToolAnims(self);
            return TRUE;
        }
        self->flags31D[0] = 0;
        return FALSE;
    }
    count++;
    Entity_SetFineX(self, x);
    Entity_SetFineY(self, y);
    return FALSE;
}

// 0x0210a4a4
void Player_UpdateWalk(Player *self, int anim) {
    static u8 step;
    if ((g_KeysPressed & 0x40) && !self->unk33D) {
        Player_SetAnim(self, 0, anim, 0);
        step = 0x18;
    }
    if ((g_KeysPressed & 0x10) && !self->unk33D) {
        Player_SetAnim(self, 1, anim, 0);
        step = 0x18;
    }
    if ((g_KeysPressed & 0x80) && !self->unk33D) {
        Player_SetAnim(self, 2, anim, 0);
        step = 0x18;
    }
    if ((g_KeysPressed & 0x20) && !self->unk33D) {
        Player_SetAnim(self, 3, anim, 0);
        step = 0x18;
    }
    if (!(g_KeysHeld & 0xf0) && !(g_TouchFlags & 0x10)) {
        if (self->action == 0) {
            Player_SetAnim(self, Entity_GetPos(self)->dir, 0, 0);
        }
        if (self->action == 1) {
            Player_SetAnim(self, Entity_GetPos(self)->dir, 0x23, 0);
        }
        if (self->action == 0x12) {
            Player_SetAnim(self, Entity_GetPos(self)->dir, 0x13, 0);
        }
        return;
    }
    switch (Entity_GetPos(self)->dir) {
    case 0:
        if (!(g_KeysHeld & 0x40) && !self->unk33D) {
            if ((g_KeysHeld & 0x10) && !self->unk33D) {
                Player_SetAnim(self, 1, anim, 0);
            }
            if ((g_KeysHeld & 0x80) && !self->unk33D) {
                Player_SetAnim(self, 2, anim, 0);
            }
            if ((g_KeysHeld & 0x20) && !self->unk33D) {
                Player_SetAnim(self, 3, anim, 0);
            }
        } else if ((g_KeysHeld & 0x40) && !self->unk33D) {
            Player_SetAnim(self, 0, anim, 0);
        }
        break;
    case 1:
        if (!(g_KeysHeld & 0x10) && !self->unk33D) {
            if ((g_KeysHeld & 0x40) && !self->unk33D) {
                Player_SetAnim(self, 0, anim, 0);
            }
            if ((g_KeysHeld & 0x80) && !self->unk33D) {
                Player_SetAnim(self, 2, anim, 0);
            }
            if ((g_KeysHeld & 0x20) && !self->unk33D) {
                Player_SetAnim(self, 3, anim, 0);
            }
        } else if ((g_KeysHeld & 0x10) && !self->unk33D) {
            Player_SetAnim(self, 1, anim, 0);
        }
        break;
    case 2:
        if (!(g_KeysHeld & 0x80) && !self->unk33D) {
            if ((g_KeysHeld & 0x40) && !self->unk33D) {
                Player_SetAnim(self, 0, anim, 0);
            }
            if ((g_KeysHeld & 0x10) && !self->unk33D) {
                Player_SetAnim(self, 1, anim, 0);
            }
            if ((g_KeysHeld & 0x20) && !self->unk33D) {
                Player_SetAnim(self, 3, anim, 0);
            }
        } else if ((g_KeysHeld & 0x80) && !self->unk33D) {
            Player_SetAnim(self, 2, anim, 0);
        }
        break;
    case 3:
        if (!(g_KeysHeld & 0x20) && !self->unk33D) {
            if ((g_KeysHeld & 0x40) && !self->unk33D) {
                Player_SetAnim(self, 0, anim, 0);
            }
            if ((g_KeysHeld & 0x10) && !self->unk33D) {
                Player_SetAnim(self, 1, anim, 0);
            }
            if ((g_KeysHeld & 0x80) && !self->unk33D) {
                Player_SetAnim(self, 2, anim, 0);
            }
        } else if ((g_KeysHeld & 0x20) && !self->unk33D) {
            Player_SetAnim(self, 3, anim, 0);
        }
        break;
    }
    u8 t = ++step;
    if (t == 0x18) {
        Sound_PlaySeq(0xaa, 3);
        if (PL_Snow(self)) {
            Player_SpawnEffect(self->sprites370, Entity_GetPos(self)->dir, self->x, self->y, 0);
        } else if ((Map_GetAttr(self->map, self->x >> 11, self->y >> 11) & 8) && self->map->id != 1) {
            Player_SpawnEffect(self->sprites370, Entity_GetPos(self)->dir, self->x, self->y, 1);
        }
        if (self->animSet == 1 || self->animSet == 0x24 || self->animSet == 0x14) {
            Player_CheckStepMilestone(self);
        }
    } else if (t == 0x30) {
        Sound_PlaySeq(0xaa, 3);
        if (PL_Snow(self)) {
            Player_SpawnEffect(self->sprites370, Entity_GetPos(self)->dir, self->x, self->y, 1);
        } else if ((Map_GetAttr(self->map, self->x >> 11, self->y >> 11) & 8) && self->map->id != 1) {
            Player_SpawnEffect(self->sprites370, Entity_GetPos(self)->dir, self->x, self->y, 1);
        }
        if (self->animSet == 1 || self->animSet == 0x24 || self->animSet == 0x14) {
            Player_CheckStepMilestone(self);
        }
        step = 0;
    }
    int a = self->animSet;
    int dir = Entity_GetPos(self)->dir;
    Player_SetAnim(self, dir, a, 0);
}

// 0x0210ac3c
void Player_UpdateRun(Player *self, int anim) {
    static u8 step;
    if ((g_KeysPressed & 0x40) && !self->unk33D) {
        Player_SetAnim(self, 0, anim, 0);
        step = 0x10;
    }
    if ((g_KeysPressed & 0x10) && !self->unk33D) {
        Player_SetAnim(self, 1, anim, 0);
        step = 0x10;
    }
    if ((g_KeysPressed & 0x80) && !self->unk33D) {
        Player_SetAnim(self, 2, anim, 0);
        step = 0x10;
    }
    if ((g_KeysPressed & 0x20) && !self->unk33D) {
        Player_SetAnim(self, 3, anim, 0);
        step = 0x10;
    }
    if (!(g_KeysHeld & 0xf0) && !(g_TouchFlags & 0x10)) {
        Player_SetAnim(self, Entity_GetPos(self)->dir, anim, 0);
    } else {
        switch (Entity_GetPos(self)->dir) {
        case 0:
            if (!(g_KeysHeld & 0x40) && !self->unk33D) {
                if ((g_KeysHeld & 0x10) && !self->unk33D) {
                    Player_SetAnim(self, 1, anim, 0);
                }
                if ((g_KeysHeld & 0x80) && !self->unk33D) {
                    Player_SetAnim(self, 2, anim, 0);
                }
                if ((g_KeysHeld & 0x20) && !self->unk33D) {
                    Player_SetAnim(self, 3, anim, 0);
                }
            } else if ((g_KeysHeld & 0x40) && !self->unk33D) {
                Player_SetAnim(self, 0, anim, 0);
            }
            break;
        case 1:
            if (!(g_KeysHeld & 0x10) && !self->unk33D) {
                if ((g_KeysHeld & 0x40) && !self->unk33D) {
                    Player_SetAnim(self, 0, anim, 0);
                }
                if ((g_KeysHeld & 0x80) && !self->unk33D) {
                    Player_SetAnim(self, 2, anim, 0);
                }
                if ((g_KeysHeld & 0x20) && !self->unk33D) {
                    Player_SetAnim(self, 3, anim, 0);
                }
            } else if ((g_KeysHeld & 0x10) && !self->unk33D) {
                Player_SetAnim(self, 1, anim, 0);
            }
            break;
        case 2:
            if (!(g_KeysHeld & 0x80) && !self->unk33D) {
                if ((g_KeysHeld & 0x40) && !self->unk33D) {
                    Player_SetAnim(self, 0, anim, 0);
                }
                if ((g_KeysHeld & 0x10) && !self->unk33D) {
                    Player_SetAnim(self, 1, anim, 0);
                }
                if ((g_KeysHeld & 0x20) && !self->unk33D) {
                    Player_SetAnim(self, 3, anim, 0);
                }
            } else if ((g_KeysHeld & 0x80) && !self->unk33D) {
                Player_SetAnim(self, 2, anim, 0);
            }
            break;
        case 3:
            if (!(g_KeysHeld & 0x20) && !self->unk33D) {
                if ((g_KeysHeld & 0x40) && !self->unk33D) {
                    Player_SetAnim(self, 0, anim, 0);
                }
                if ((g_KeysHeld & 0x10) && !self->unk33D) {
                    Player_SetAnim(self, 1, anim, 0);
                }
                if ((g_KeysHeld & 0x80) && !self->unk33D) {
                    Player_SetAnim(self, 2, anim, 0);
                }
            } else if ((g_KeysHeld & 0x20) && !self->unk33D) {
                Player_SetAnim(self, 3, anim, 0);
            }
            break;
        }
        int a = self->animSet;
        int dir = Entity_GetPos(self)->dir;
        Player_SetAnim(self, dir, a, 0);
    }
    u8 t = ++step;
    if (t == 0x10) {
        Sound_PlaySeq(0xaa, 3);
        if (PL_Snow(self)) {
            Player_SpawnEffect(self->sprites370, Entity_GetPos(self)->dir, self->x, self->y, 0);
        } else if ((Map_GetAttr(self->map, self->x >> 11, self->y >> 11) & 8) && self->map->id != 1) {
            Player_SpawnEffect(self->sprites370, Entity_GetPos(self)->dir, self->x, self->y, 1);
        }
        if (self->animSet == 2 || self->animSet == 0x22 || self->animSet == 0x12) {
            Player_CheckStepMilestone(self);
        }
    } else if (t == 0x20) {
        Sound_PlaySeq(0xaa, 3);
        if (PL_Snow(self)) {
            Player_SpawnEffect(self->sprites370, Entity_GetPos(self)->dir, self->x, self->y, 1);
        } else if ((Map_GetAttr(self->map, self->x >> 11, self->y >> 11) & 8) && self->map->id != 1) {
            Player_SpawnEffect(self->sprites370, Entity_GetPos(self)->dir, self->x, self->y, 1);
        }
        if (self->animSet == 2 || self->animSet == 0x22 || self->animSet == 0x12) {
            Player_CheckStepMilestone(self);
        }
        step = 0;
    }
}

// 0x0210b37c
void Player_LoadToolPalette(Player *self) {
    PlayerData *d = self->data;
    if (d->item18.id == -1) {
        return;
    }
    Player_LoadItemPalette(self, d->item18.id, d->item18.variant);
}

// 0x0210b3a0
void Player_LoadAnimItemPalette(Player *self) {
    switch (self->animSet) {
    case 3:
    case 4:
    case 0x37:
        Player_LoadItemPalette(self, 0, g_GameData->item18.variant);
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 0x38:
        Player_LoadItemPalette(self, 1, g_GameData->item18.variant);
        break;
    case 14:
    case 15:
    case 0x39:
        Player_LoadItemPalette(self, 2, g_GameData->item18.variant);
        break;
    case 16:
    case 0x3a:
        Player_LoadItemPalette(self, 3, g_GameData->item18.variant);
        break;
    case 0x26:
    case 0x27:
    case 0x3b:
        Player_LoadItemPalette(self, 4, g_GameData->item18.variant);
        break;
    case 0x2a:
    case 0x3c:
        Player_LoadItemPalette(self, 8, g_GameData->item18.variant);
        break;
    case 0x2c:
        Player_LoadItemPalette(self, 10, g_GameData->item18.variant);
        break;
    case 0x2d:
        Player_LoadItemPalette(self, 12, g_GameData->item18.variant);
        break;
    case 0x2e:
        Player_LoadItemPalette(self, 6, g_GameData->item18.variant);
        break;
    case 0x2f:
        Player_LoadItemPalette(self, 7, g_GameData->item18.variant);
        break;
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x3d:
        Player_LoadItemPalette(self, 5, g_GameData->item18.variant);
        break;
    case 0x49:
        Player_LoadItemPalette(self, 9, g_GameData->item18.variant);
        break;
    case 0x4a:
        Player_LoadItemPalette(self, 0x1d, g_GameData->item18.variant);
        break;
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0xd:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x28:
    case 0x29:
    case 0x2b:
    case 0x30:
    case 0x35:
    case 0x36:
    case 0x3e:
    case 0x3f:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
        break;
    }
}

// 0x0210b61c
BOOL Player_PickUpFrontTileItem(Player *self) {
    int kind = Entity_GetPos(self)->map;
    int x, y;
    PickUpPos pt;
    switch (Entity_GetPos(self)->dir) {
    case 0:
        x = self->x >> 12;
        y = (self->y - 0x1000) >> 12;
        break;
    case 1:
        x = (self->x + 0x1000) >> 12;
        y = self->y >> 12;
        break;
    case 2:
        x = self->x >> 12;
        y = (self->y + 0x1000) >> 12;
        break;
    case 3:
        x = (self->x - 0x1000) >> 12;
        y = self->y >> 12;
        break;
    }
    if (kind == 0x35) {
        int fy = y << 12;
        int fx = x << 12;
        int id = MapArea_FindIndex35(fx, fy);
        if (id != -1 && Maker_TakeProduct(id, &pt)) {
            self->data->held.id = pt.x;
            self->data->held.variant = pt.y;
            self->data->held.unk3 = 1;
            Player_HoldItem(&self->held.item,&self->data->held, fx + 0x800, fy + 0x800);
            StateMachine_Post(self->sm, 0xb);
            return TRUE;
        }
    } else if (Field_PickUp(kind, x, y, &pt)) {
        self->data->held.id = pt.x;
        self->data->held.variant = pt.y;
        self->data->held.unk3 = 1;
        Player_HoldItem(&self->held.item,&self->data->held, (x << 12) + 0x800, (y << 12) + 0x800);
        StateMachine_Post(self->sm, 0xb);
        return TRUE;
    }
    return FALSE;
}

// 0x0210b7e8
BOOL Player_PickUpTileItem(Player *self, int a0, int x, int y) {
    PickUpPos pt;
    if (!Field_PickUp(a0, x, y, &pt)) {
        return FALSE;
    }
    self->data->held.id = pt.x;
    self->data->held.variant = pt.y;
    self->data->held.unk3 = 1;
    Player_HoldItem(&self->held.item,&self->data->held, (x << 12) + 0x800, (y << 12) + 0x800);
    StateMachine_Post(self->sm, 0xb);
    return TRUE;
}

// 0x0210b890
BOOL Player_IsFacingMapMarker(Player *self) {
    Map *map = self->map;
    if (!map->marker.visible) {
        return FALSE;
    }
    int dx = (self->x >> 8) - (map->marker.x >> 8);
    int dy = (self->y >> 8) - (map->marker.y >> 8);
    if (dx <= 24 && dx >= -24 && dy <= 24 && dy >= -24) {
        if (dx <= 0 && Entity_GetPos(self)->dir == 1 && dy <= 12 && dy >= -12) {
            return TRUE;
        }
        if (dx >= 0 && Entity_GetPos(self)->dir == 3 && dy <= 12 && dy >= -12) {
            return TRUE;
        }
        if (dy <= 0 && Entity_GetPos(self)->dir == 2) {
            return TRUE;
        }
        if (dy >= 0 && Entity_GetPos(self)->dir == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0210b99c
BOOL Player_CanThrowHeldItem(Player *self) {
    int map = Entity_GetPos(self)->map;
    self->unk638 = 0;
    self->unk639 = 0;
    self->troughSlot = -1;
    self->unk63B = 0;
    self->unk63C = -1;
    self->unk634 = 0;
    int tx, ty;
    MapTile tile;
    switch (Entity_GetPos(self)->dir) {
    case 0:
        tx = self->x >> 12;
        ty = (self->y - 0x1000) >> 12;
        break;
    case 1:
        tx = (self->x + 0x1000) >> 12;
        ty = self->y >> 12;
        break;
    case 2:
        tx = self->x >> 12;
        ty = (self->y + 0x1000) >> 12;
        break;
    case 3:
        tx = (self->x - 0x1000) >> 12;
        ty = self->y >> 12;
        break;
    }
    tile = Field_ReadTile(map, tx, ty);
    u8 attr;
    switch (Entity_GetPos(self)->dir) {
    case 0:
        attr = Map_GetAttr(self->map, self->x >> 11, (self->y - 0x1000) >> 11);
        break;
    case 1:
        attr = Map_GetAttr(self->map, (self->x + 0x1400) >> 11, self->y >> 11);
        break;
    case 2:
        attr = Map_GetAttr(self->map, self->x >> 11, (self->y + 0x1000) >> 11);
        break;
    case 3:
        attr = Map_GetAttr(self->map, (self->x - 0x1400) >> 11, self->y >> 11);
        break;
    }
    switch (Entity_GetPos(self)->dir) {
    case 0:
        if (self->y - 0x2000 <= 0) {
            return FALSE;
        }
        break;
    case 1:
        if (self->x + 0x2000 >= self->map->width << 11) {
            return FALSE;
        }
        break;
    case 2:
        if (self->data->held.id == 0x187 && self->y + 0x3000 >= self->map->height << 11) {
            return FALSE;
        }
        if (self->y + 0x2000 >= self->map->height << 11) {
            return FALSE;
        }
        break;
    case 3:
        if (self->x - 0x2000 <= 0) {
            return FALSE;
        }
        break;
    }
    switch (attr & 0xf0) {
    case 0x60:
        self->unk634 = 1;
        if (Entity_GetPos(self)->map == 4 && self->data->held.id == 0x13f) {
            GameFlag_Set(0x794);
        }
    case 0x70:
    case 0x80:
    case 0x90: {
        self->unk639 = 1;
        if (self->data->held.id == 0x188) {
            return FALSE;
        }
        int id = self->data->unk18;
        if (id == 0x35) {
            return FALSE;
        }
        if (id == 0x36) {
            return FALSE;
        }
        if (id >= 0x37 && id < 0x53 && g_GameData->animals[id - 0x37].kind != 4) {
            return FALSE;
        }
        return TRUE;
    }
    }
    if ((u32)(self->map->id - 0x41) <= 6 && self->data->unk18 == -1) {
        s32 px, py;
        switch (Entity_GetPos(self)->dir) {
        case 0:
            px = self->x;
            py = self->y - 0x1000;
            break;
        case 1:
            px = self->x + 0x1000;
            py = self->y;
            break;
        case 2:
            px = self->x;
            py = self->y + 0x1000;
            break;
        case 3:
            px = self->x - 0x1000;
            py = self->y;
            break;
        }
        if ((Map_GetAttr(self->map, px >> 11, py >> 11) & 0xf0) == 0x40) {
            self->troughSlot = Barn_GetTroughSlotAt(map, self->held.item->id, px, py);
            if (self->troughSlot != -1) {
                return TRUE;
            }
        }
    }
    if (attr & 3) {
        if (tile.raw != -1) {
            u32 kind = tile.a.kind;
            if (kind != 3 && kind != 4 && kind != 5) {
                self->unk323 = 1;
                return TRUE;
            }
        }
        return FALSE;
    }
    if (self->data->held.id == 0x188) {
        if (tile.raw == -1 || tile.lo.type == 0) {
            return TRUE;
        }
        return FALSE;
    }
    if (self->data->unk18 != -1) {
        if (tile.raw == -1 || tile.a.kind == 0x14 || tile.lo.type == 0) {
            return Player_IsBasketInFront(&self->unk108.sprite, Entity_GetPos(self)->dir, self->x, self->y) == 0;
        }
        return FALSE;
    }
    if (self->data->held.id == 0x187) {
        if (tile.raw == -1 || tile.a.kind == 0x14 || tile.lo.type == 0) {
            return Player_IsBasketInFront(&self->unk108.sprite, Entity_GetPos(self)->dir, self->x, self->y) == 0;
        }
        return FALSE;
    }
    if (Player_IsBasketInFront(&self->unk108.sprite, Entity_GetPos(self)->dir, self->x, self->y)) {
        if (Player_BasketHasRoom(&self->unk108.sprite)) {
            if (self->scene->runner.context == 0) {
                self->unk638 = 1;
                return TRUE;
            }
            self->unk638 = 0;
            return FALSE;
        }
        StateMachine_Post(self->sm, 8, (u32)s_Player_CanThrowHeldItem_0[g_GameData->language - 1], 2, 1, 1);
        return FALSE;
    }
    if ((u32)(self->map->id - 0x41) <= 6) {
        s32 px, py;
        switch (Entity_GetPos(self)->dir) {
        case 0:
            px = self->x;
            py = self->y - 0x1000;
            break;
        case 1:
            px = self->x + 0x1000;
            py = self->y;
            break;
        case 2:
            px = self->x;
            py = self->y + 0x1000;
            break;
        case 3:
            px = self->x - 0x1000;
            py = self->y;
            break;
        }
        if ((Map_GetAttr(self->map, px >> 11, py >> 11) & 0xf0) == 0x40) {
            self->troughSlot = MapArea_FindIndex(px, py, Entity_GetPos(self)->map);
        }
    }
    if (tile.raw == -1) {
        self->unk323 = 1;
        return TRUE;
    }
    return tile.lo.type == 0;
}

// 0x0210c148
BOOL Player_ResolveThrowTarget(Player *self) {
    PlayerData *d;
    int map = Entity_GetPos(self)->map;
    int x, y;
    if (ScriptRunner_IsRunning(&self->scene->runner)) {
        return FALSE;
    }
    switch (Entity_GetPos(self)->dir) {
    case 0:
        x = self->x >> 12;
        y = (self->y - 0x1000) >> 12;
        break;
    case 1:
        x = (self->x + 0x1000) >> 12;
        y = self->y >> 12;
        break;
    case 2:
        x = self->x >> 12;
        y = (self->y + 0x1000) >> 12;
        break;
    case 3:
        x = (self->x - 0x1000) >> 12;
        y = self->y >> 12;
        break;
    }
    d = self->data;
    if (d->held.id == 0x188) {
        self->unk65A = 1;
    } else if (self->unk63C != -1) {
        self->litterPenaltyDue = 0;
        Maker_Place(self->unk63C);
    } else if (self->unk638) {
        Player_BasketAddItem(&self->unk108.sprite, &d->held);
        Player_StartBasketBounce(&self->unk108.sprite);
        self->litterPenaltyDue = 0;
        GameFlag_Set(0x797);
    } else if (self->unk639) {
        Sound_PlaySeq(0xa8, 3);
        self->held.sprite.x = self->held.icon.x;
        self->held.sprite.y = self->held.icon.y;
        self->held.sprite.visFlags |= 1;
        SpriteAnim_Play(&self->held.sprite.anim, 0, 0);
        if (map == 9 && self->unk634) {
            self->litterPenaltyDue = 0;
            self->script365Due = 1;
            GameVar_Set(0x8c, Item_GetGiftReaction(&self->data->held, 0x2d));
            self->unk634 = 0;
        }
    } else if (Field_PutDownItem(map, x, y, d->held.id)) {
        self->litterPenaltyDue = 0;
    }
    return TRUE;
}

// 0x0210c320
void Player_SyncEntityPos(Player *self) {
    Entity_SetFineX(self, self->x);
    Entity_SetFineY(self, self->y);
}

// 0x0210c340
void Player_SyncEntityMap(Player *self) {
    Entity_GetPos(self)->map = self->map->id;
}

// 0x0210c35c
void Player_RefreshHeldAtPos(Player *self) {
    if ((u32)(self->animSet - 0x22) > 2) {
        return;
    }
    int v = self->data->unk18;
    if (v == 0x35) {
        Player_PlaceCarriedAt(&self->carry, self->x, self->y);
        return;
    }
    if (v == 0x36) {
        Player_PlaceCarriedAt(&self->carry, self->x, self->y);
        return;
    }
    if (v >= 0x37 && v < 0x53) {
        return;
    }
    if ((u16)(s16)(self->held.item->id - 0x3f) <= 1) {
        if (PL_IsOutside(self)) {
            self->held.item->id = 0x40;
            Player_HoldItem(&self->held.item, self->held.item, self->x, self->y - self->held.icon.height);
            return;
        }
        self->held.item->id = 0x3f;
        Player_HoldItem(&self->held.item, self->held.item, self->x, self->y - self->held.icon.height);
        return;
    }
    Player_ShowHeldItemAt(&self->held.item, self->x, self->y);
}

// 0x0210c4b0
void Player_ApplyItemChanges(Player *self) {
    if (self->data->item18Set == 1) {
        if (self->data->item18.id != -1) {
            int dir = Entity_GetPos(self)->dir;
            Player_SetAnim(self, dir, 6, 0);
            Player_SetAction(self, 4);
            Player_SetNextAction(self, 0);
            Player_LoadToolPalette(self);
            Player_ShowToolIcon(&self->itemIcon, &self->data->item18, self->x, self->y);
            self->data->item18Set = 0;
            Player_LoadToolAnims(self);
        } else {
            self->itemIcon.item = NULL;
        }
        self->data->item18Set = 0;
    }
    if (self->data->heldSet == 1) {
        if (self->data->held.id != -1) {
            int dir = Entity_GetPos(self)->dir;
            Player_SetAnim(self, dir, 0x1f, 0);
            Player_SetAction(self, 4);
            Player_SetNextAction(self, 1);
            Player_HoldItem(&self->held.item, &self->data->held, self->x, self->y);
            self->held.icon.flags &= ~1;
        }
        self->data->heldSet = 0;
    }
    if (self->data->accessorySet == 1) {
        Player_ShowAccessoryPanel(self);
        Player_ApplyAccessory(self);
        self->data->accessorySet = 0;
    }
    self->unk664 = self->x;
    self->unk668 = self->y;
    self->unk66C = Entity_GetPos(self)->dir;
    CharaGfx_FreeLoaded();
    switch (Entity_GetPos(self)->map) {
    case 0x30:
    case 0x38:
        CharaGfx_Load(0x28);
        CharaGfx_Load(0x46);
        break;
    case 6:
    case 9:
        CharaGfx_Load(0x1b);
        CharaGfx_Load(0x15);
        CharaGfx_Load(0x16);
        break;
    }
    if (self->unk646 == 0x12) {
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x11);
        CharaGfx_Stream(0x12);
        CharaGfx_Stream(0x14);
        CharaGfx_Stream(0xd);
        CharaGfx_Stream(0x13);
    } else {
        Player_LoadToolAnims(self);
    }
    if ((u32)(self->animSet - 0x22) <= 2) {
        int k = self->data->unk18;
        if (k == 0x35) {
            Player_PlaceCarriedAt(&self->carry, self->x, self->y);
        } else if (k == 0x36) {
            Player_PlaceCarriedAt(&self->carry, self->x, self->y);
        } else if (k < 0x37 || k >= 0x53) {
            if ((u16)(s16)(self->held.item->id - 0x3f) <= 1) {
                if (PL_IsOutside(self)) {
                    self->held.item->id = 0x40;
                    Player_HoldItem(&self->held.item, self->held.item, self->x, self->y - self->held.icon.height);
                } else {
                    self->held.item->id = 0x3f;
                    Player_HoldItem(&self->held.item, self->held.item, self->x, self->y - self->held.icon.height);
                }
            } else {
                Player_ShowHeldItemAt(&self->held.item, self->x, self->y);
            }
        }
    }
    if (self->data->held.id == 0x188) {
        PL_FBC()->map = Entity_GetPos(self)->map;
    } else if (PL_FBC()->map == Entity_GetPos(self)->map) {
        GameData *gd = g_GameData;
        int m = ((PL_UnkFBC *)gd->unkFBC)->map;
        if (m > 0x39 && m < 0x41) {
            if (((PL_UnkFBC *)gd->unkFBC)->unk8 == Mine_GetId() && PL_FBC()->unkA == Mine_GetFloor()) {
                self->unk108.sprite.visFlags |= 1;
            }
        } else {
            self->unk108.sprite.visFlags |= 1;
        }
    }
    if (self->animSet == 0x24 || self->animSet == 0x22) {
        int dir = Entity_GetPos(self)->dir;
        Player_SetAnim(self, dir, 0x23, 0);
    } else if (self->animSet == 0x12 || self->animSet == 0x14) {
        int dir = Entity_GetPos(self)->dir;
        Player_SetAnim(self, dir, 0x13, 0);
    }
    RucksackViewObj view;
    RucksackView_Construct(&view);
    if (PL_IsOutside(self)) {
        for (u32 i = 0; PL_RucksackIndexValid(&view, i); i++) {
            if (view.items->At(i).id == 0x3f) {
                view.items->At(i).id = 0x40;
            }
        }
        StateMachine_Post(self->sm, 0xb);
    } else {
        for (u32 i = 0; PL_RucksackIndexValid(&view, i); i++) {
            if (view.items->At(i).id == 0x40) {
                view.items->At(i).id = 0x3f;
            }
        }
        StateMachine_Post(self->sm, 0xb);
    }
    _ZN18ScopedRucksackViewD1Ev(&view);
}

// 0x0210caf8
BOOL Player_TryPickUp(Player *self, int map, int x, int y) {
    if (Player_IsBasketInReach(&self->unk108.sprite, x << 12, y << 12, 4, map)) {
        int dir = Entity_GetPosConst(self)->dir;
        Player_SetAnim(self, dir, 0x20, 0);
        Player_SetAction(self, 0xc);
        Player_SetNextAction(self, 1);
        Player_PickUpBasket(&self->unk108.sprite, &self->data->held, &self->held.item);
        self->data->held.id = 0x188;
        self->data->held.variant = 1;
        self->data->held.unk3 = 1;
        StateMachine_Post(self->sm, 0xb);
        return TRUE;
    }
    if (Player340_IsInReach(&self->unk340.sprite, x << 12, y << 12, 4, map)) {
        int dir = Entity_GetPosConst(self)->dir;
        Player_SetAnim(self, dir, 0x20, 0);
        Player_SetAction(self, 0xc);
        Player_SetNextAction(self, 1);
        self->data->held.id = 0x187;
        self->data->held.variant = 0;
        self->data->held.unk3 = 1;
        u8 *p = g_GameData->unk8E40;
        Player_HoldItem(&self->held.item, &self->data->held, *(s32 *)(p + 0x10), *(s32 *)(p + 0x14));
        *(s32 *)&g_GameData->unk8E40[0x10] = -1;
        *(s32 *)&g_GameData->unk8E40[0x14] = -1;
        g_GameData->unk8E40[4] = 1;
        *(s16 *)&g_GameData->unk8E40[6] = 0;
        self->unk340.sprite.visFlags &= ~1;
        ((u8 *)self->unk200)[0x186] = 1;
        StateMachine_Post(self->sm, 0xb);
        return TRUE;
    }
    if (Player_IsEntityNearTile(self, 0x35, x, y, map)) {
        int dir = Entity_GetPosConst(self)->dir;
        Player_SetAnim(self, dir, 0x20, 0);
        Player_SetAction(self, 0xc);
        Player_SetNextAction(self, 1);
        Player_StartCarry(&self->carry, 0x35);
        self->data->unk18 = 0x35;
        self->data->held.id = 0x191;
        self->data->held.variant = 1;
        self->data->held.unk3 = 1;
        StateMachine_Post(self->sm, 0xb);
        return TRUE;
    }
    if (Player_IsEntityNearTile(self, 0x36, x, y, map)) {
        int dir = Entity_GetPosConst(self)->dir;
        Player_SetAnim(self, dir, 0x20, 0);
        Player_SetAction(self, 0xc);
        Player_SetNextAction(self, 1);
        Player_StartCarry(&self->carry, 0x36);
        self->data->unk18 = 0x36;
        self->data->held.id = 0x190;
        self->data->held.variant = 1;
        self->data->held.unk3 = 1;
        StateMachine_Post(self->sm, 0xb);
        return TRUE;
    }
    if (FarmAnimal_ListPickUpEgg(self->unk1EC, &self->data->held, &self->held.icon.x, &self->held.icon.y)) {
        int dir = Entity_GetPosConst(self)->dir;
        Player_SetAnim(self, dir, 0x20, 0);
        Player_SetAction(self, 0xc);
        Player_SetNextAction(self, 1);
        Player_HoldItem(&self->held.item, &self->data->held, self->held.icon.x, self->held.icon.y);
        return TRUE;
    }
    if (!Player_PickUpTileItem(self, map, x, y)) {
        return FALSE;
    }
    int dir = Entity_GetPosConst(self)->dir;
    Player_SetAnim(self, dir, 0x20, 0);
    Player_SetAction(self, 0xc);
    Player_SetNextAction(self, 1);
    return TRUE;
}

// 0x0210cf28
BOOL Player_LiftHeldItem(Player *self) {
    /* .bss+0x1F..+0x2B. As local statics `frames` stays in r4 across the divisions (a global is
       reloaded after each call) [PD]; the `flags31D[0xC]` (0x329) test needs the != 0 arm first. */
    static s8 high;
    static s32 startX;
    static s32 startY;
    static int frames;
    if (!self->held.bob.unk0) {
        self->held.bob.unk0 = 1;
        high = 0;
        if (self->flags31D[0xC]) {
            self->held.icon.flags |= 1;
            self->held.speed = 0x480;
            frames = 0x18;
        } else {
            self->held.speed = 0x280;
            frames = 0x12;
        }
        startX = self->held.icon.x;
        startY = self->held.icon.y;
        if (!ScriptRunner_IsRunning(&self->scene->runner)) {
            Sound_PlaySeq(0xa5, 3);
        }
        return FALSE;
    }
    if (startX > self->x) {
        self->held.icon.x -= (startX - self->x) / frames;
        if (self->held.icon.x <= self->x) {
            self->held.icon.x = self->x;
        }
    } else {
        self->held.icon.x += (self->x - startX) / frames;
        if (self->held.icon.x >= self->x) {
            self->held.icon.x = self->x;
        }
    }
    if (startY > self->y) {
        self->held.icon.y -= (startY - self->y) / frames;
        if (self->held.icon.y <= self->y) {
            self->held.icon.y = self->y;
        }
    } else {
        self->held.icon.y += (self->y - startY) / frames;
        if (self->held.icon.y >= self->y) {
            self->held.icon.y = self->y;
        }
    }
    self->held.icon.height += self->held.speed;
    if (self->flags31D[0xC]) {
        self->held.speed -= 0x50;
    } else {
        self->held.speed -= 0x20;
    }
    if (self->flags31D[0xC]) {
        if (!high) {
            if (self->held.icon.height > 0x1400) {
                high = 1;
            }
        } else if (self->held.icon.height < 0x1400) {
            self->held.speed = 0;
            self->held.icon.height = 0x1400;
            self->held.bob.unk0 = 0;
            self->held.bob.unk1 = 1;
            return TRUE;
        }
    } else if (self->held.icon.height > 0x1400) {
        self->held.speed = 0;
        self->held.icon.height = 0x1400;
        self->held.bob.unk0 = 0;
        self->held.bob.unk1 = 1;
        self->flags31D[0xC] = 0;
        return TRUE;
    }
    return FALSE;
}

// 0x0210d140
BOOL Player_LiftCarriedEntity(Player *self) {
    static s32 startX;
    static s32 startY;
    if (!self->carry.bob.unk0) {
        self->carry.bob.unk0 = 1;
        self->carry.throwZSpeed = 0x280;
        Entity *e = self->carry.entity;
        startX = e->x;
        startY = e->y;
        Sound_PlaySeq(0xa5, 3);
        return FALSE;
    }
    Entity *e = self->carry.entity;
    s32 nx = e->x;
    s32 ny = e->y;
    int h = e->unk18;
    if (startX > self->x) {
        nx -= (startX - self->x) / 18;
        if (nx <= self->x) {
            nx = self->x;
        }
    } else {
        nx += (self->x - startX) / 18;
        if (nx >= self->x) {
            nx = self->x;
        }
    }
    if (startY > self->y) {
        ny -= (startY - self->y) / 18;
        if (ny <= self->y) {
            ny = self->y;
        }
    } else {
        ny += (self->y - startY) / 18;
        if (ny >= self->y) {
            ny = self->y;
        }
    }
    h += self->carry.throwZSpeed;
    self->carry.throwZSpeed -= 0x20;
    if (h > 0x1400) {
        self->carry.throwZSpeed = 0;
        self->carry.bob.unk0 = 0;
        self->carry.bob.unk1 = 1;
        Entity_SetFineX(self->carry.entity, nx);
        Entity_SetFineY(self->carry.entity, ny);
        Entity_SetHeight(self->carry.entity, 0x1400);
        return TRUE;
    }
    Entity_SetFineX(self->carry.entity, nx);
    Entity_SetFineY(self->carry.entity, ny);
    Entity_SetHeight(self->carry.entity, h);
    return FALSE;
}

// 0x0210d2cc
void Player_MoveHeldTo(Player *self, s32 x, s32 y) {
    switch (Player_GetHoldState(self)) {
    case -1:
        return;
    case 0:
        self->held.icon.priority = 2;
        self->held.icon.x = x;
        if (self->held.item == NULL) {
            return;
        }
        if (self->held.item->id == 0x189) {
            self->held.icon.y = y + 0x400;
        } else {
            self->held.icon.y = y;
        }
        if (self->animSet == 0x24 || self->animSet == 0x22) {
            Player_BobHeldItem(&self->held.item, self->animSet);
            return;
        }
        self->held.bob.timerA = 0;
        self->held.bob.dirA = -1;
        self->held.bob.timerB = 0;
        self->held.bob.dirB = -1;
        if (self->animSet != 0x21) {
            self->held.icon.height = 0x1400;
        }
        break;
    case 1:
        self->carry.entity->ownMap = self->GetMap();
        /* volatile id through the inline: index/base registers of the ROM (idioms/addressing.md) */
        int m = PL_EntityPos(*(volatile int *)&self->data->unk18)->map;
        if (m != self->GetMap()) {
            g_GameData->entityPos[self->data->unk18].map = self->GetMap();
        }
        Entity_SetObjPriority(self->carry.entity, 2);
        Entity_SetFineX(self->carry.entity, x);
        Entity_SetFineY(self->carry.entity, y);
        if (self->animSet == 0x24 || self->animSet == 0x22) {
            Player_BobCarried(&self->carry, self->animSet);
            return;
        }
        self->carry.bob.timerA = 0;
        self->carry.bob.dirA = -1;
        self->carry.bob.timerB = 0;
        self->carry.bob.dirB = -1;
        if (self->animSet != 0x21) {
            Entity_SetHeight(self->carry.entity, 0x1400);
        }
        break;
    }
}

// 0x0210d488
s8 Player_GetHoldState(Player *self) {
    PlayerData *d = self->data;
    if (d->unk18 != -1) {
        return 1;
    }
    return d->held.id == -1 ? (s8)-1 : (s8)0;
}

/* The farm building records (GameData+0x6170), index = map id - 0x41. */
static inline FarmBuildingRec *PL_Buildings() {
    return (FarmBuildingRec *)g_GameData->farmBuildings;
}

/* Record of building `map` (a pointer assigned twice stays unfolded, idioms/addressing.md [AD]). */
static inline FarmBuildingRec *PL_Building(int map) {
    FarmBuildingRec *b = PL_Buildings();
    map -= 0x41;
    b += map;
    return b;
}

/* View of GameData::sub5E64 with a byte accessor. Read through a reference-returning inline
   member in every test of an if/else chain, mwcc keeps the block address (`add #0x264; add
   #0x5c00; ldrb [#0x2f]`); a value read once, a non-reference member or any cast/pointer/local
   index form folds it into `add #0x5000; ldrb [#0xe93]`. */
struct PL_Pets {
    Unk5E64Rec recs[3];
    u8 &B17(int i) { return recs[i].unk17; }
};

// 0x0210d4c0
BOOL Player_ThrowHeldItem(Player *self) {
    static u8 blink;
    static s32 startX;
    static s32 startY;
    static int tileX;
    static int tileY;
    static s32 targetX;
    static s32 targetY;
    if (!self->held.bob.unk0) {
        self->litterPenaltyDue = 0;
        self->held.bob.unk0 = 1;
        blink = 8;
        self->held.icon.height = 0x1400;
        self->held.speed = 0xa0;
        startX = self->held.icon.x;
        startY = self->held.icon.y;
        if (self->unk638) {
            targetX = self->unk108.sprite.x;
            targetY = self->unk108.sprite.y;
            self->unk65C = 0;
            self->unk660 = 1;
            self->unk33D = 1;
        } else if (self->troughSlot != -1) {
            switch (self->troughSlot) {
            case 0:
                if (PL_Building(self->map->id)->type == 1) {
                    targetX = 0xa000;
                    targetY = 0x5400;
                } else if (PL_Building(self->map->id)->type == 2) {
                    targetX = 0x2800;
                    targetY = 0x5400;
                }
                break;
            case 1:
                if (PL_Building(self->map->id)->type == 1) {
                    targetX = 0x12000;
                    targetY = 0x5400;
                } else if (PL_Building(self->map->id)->type == 2) {
                    targetX = 0x4800;
                    targetY = 0x5400;
                }
                break;
            case 2:
                if (PL_Building(self->map->id)->type == 1) {
                    targetX = 0xa000;
                    targetY = 0xa400;
                } else if (PL_Building(self->map->id)->type == 2) {
                    targetX = 0xc800;
                    targetY = 0x5400;
                }
                break;
            case 3:
                if (PL_Building(self->map->id)->type == 1) {
                    targetX = 0x12000;
                    targetY = 0xa400;
                } else if (PL_Building(self->map->id)->type == 2) {
                    targetX = 0xe800;
                    targetY = 0x5400;
                }
                break;
            case 4:
                targetX = 0x2000;
                targetY = 0x4c00;
                break;
            }
        } else {
            if ((self->held.item != NULL && self->held.item->id == 0x189)
                || (self->held.item != NULL && self->unk323 == 1)
                || (self->held.item != NULL && self->held.item->id <= 0x188)) {
                targetX = self->held.icon.x;
                targetY = self->held.icon.y;
                if (self->held.item->id == 0x187 && !self->unk63B) {
                    switch (Entity_GetPos(self)->dir) {
                    case 0:
                        targetY -= 0x3000;
                        break;
                    case 1:
                        targetX += 0x3000;
                        break;
                    case 2:
                        targetY += 0x3000;
                        break;
                    case 3:
                        targetX -= 0x3000;
                        break;
                    }
                } else {
                    switch (Entity_GetPos(self)->dir) {
                    case 0:
                        targetY -= 0x1000;
                        break;
                    case 1:
                        targetX += 0x1000;
                        break;
                    case 2:
                        targetY += 0x1000;
                        break;
                    case 3:
                        targetX -= 0x1000;
                        break;
                    }
                }
            } else if (self->GetMap() == 0x35 && self->unk63C != -1) {
                switch (self->unk63C) {
                case 0:
                    targetX = 0x4800;
                    targetY = 0x4800;
                    break;
                case 1:
                    targetX = 0x8000;
                    targetY = 0x4800;
                    break;
                case 2:
                    targetX = 0xb800;
                    targetY = 0x4800;
                    break;
                case 3:
                    targetX = 0x4800;
                    targetY = 0x7800;
                    break;
                case 4:
                    targetX = 0x8000;
                    targetY = 0x7800;
                    break;
                case 5:
                    targetX = 0xb800;
                    targetY = 0x7800;
                    break;
                }
            } else {
                tileX = self->held.icon.x >> 12;
                tileY = self->held.icon.y >> 12;
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    tileY--;
                    break;
                case 1:
                    tileX++;
                    break;
                case 2:
                    tileY++;
                    break;
                case 3:
                    tileX--;
                    break;
                }
                targetX = (tileX << 12) + 0x800;
                targetY = (tileY << 12) + 0x800;
            }
        }
        Sound_PlaySeq(0xa7, 3);
        return FALSE;
    }
    s32 x = self->held.icon.x;
    s32 y = self->held.icon.y;
    if (self->held.icon.height > 0) {
        if (startX > targetX) {
            x += (targetX - startX) / 18;
        } else {
            x -= (startX - targetX) / 18;
        }
        if (startY > targetY) {
            y += (targetY - startY) / 18;
        } else {
            y -= (startY - targetY) / 18;
        }
    }
    if (Map_GetAttr(self->map, x >> 11, y >> 11) & 2) {
        x = self->held.icon.x;
        y = self->held.icon.y;
        targetX = x;
        targetY = y;
    }
    self->held.icon.x = x;
    self->held.icon.y = y;
    self->held.icon.height += self->held.speed;
    self->held.speed -= 0x30;
    if (self->held.icon.height < 0) {
        self->held.icon.height = 0;
        if ((self->held.item != NULL && self->held.item->id == 0x189)
            || (self->held.item != NULL && self->unk323 == 1)
            || (self->held.item != NULL && self->held.item->id < 0x188)) {
            if (self->held.item != NULL && self->held.item->id != 0x187
                && self->held.item != NULL && self->held.item->id != 0x188) {
                if (self->troughSlot == -1 && !self->unk63B) {
                    self->held.icon.x = targetX;
                    self->held.icon.y = targetY;
                    if (!(blink & 3)) {
                        self->held.icon.flags |= 1;
                    } else {
                        self->held.icon.flags &= ~1;
                    }
                    if (--blink == 0) {
                        self->litterPenaltyDue = 1;
                    }
                } else {
                    blink = 0;
                }
            } else {
                blink = 0;
            }
        } else {
            blink = 0;
        }
        if (blink == 0) {
            s16 id = self->held.item->id;
            self->held.bob.unk0 = 0;
            self->held.bob.unk1 = 1;
            if (self->data->held.id == 0x188) {
                self->litterPenaltyDue = 0;
                Player_PutBasketAt(&self->unk108.sprite, targetX, targetY, self->GetMap());
            } else if (self->data->held.id == 0x187) {
                self->litterPenaltyDue = 0;
                if (Player340_PutDown(&self->unk340, self->scene, self->map, targetX, targetY)) {
                    int r = 0x10;
                    if (((PL_Pets *)&g_GameData->sub5E64)->B17(1) < 0x34) {
                        r = 0x30;
                    } else if (((PL_Pets *)&g_GameData->sub5E64)->B17(1) < 0x68) {
                        r = 0x60;
                    } else if (((PL_Pets *)&g_GameData->sub5E64)->B17(1) < 0x9c) {
                        r = 0xa0;
                    } else if (((PL_Pets *)&g_GameData->sub5E64)->B17(1) < 0xd0) {
                        r = 0xf0;
                    } else if (((PL_Pets *)&g_GameData->sub5E64)->B17(1) < 0x100) {
                        r = 0x1e0;
                    }
                    if ((FieldScene_GetEntity(self->scene, 0x35)->x >> 8) + r >= (targetX >> 8)
                        && (FieldScene_GetEntity(self->scene, 0x35)->x >> 8) - r <= (targetX >> 8)
                        && (FieldScene_GetEntity(self->scene, 0x35)->y >> 8) + r >= (targetY >> 8)
                        && (FieldScene_GetEntity(self->scene, 0x35)->y >> 8) - r <= (targetY >> 8)) {
                        int m = self->GetMap();
                        if (m == g_GameData->entityPos[0x35].map) {
                            Pet35 *pet = &((Pets *)self->unk200)->b;
                            *(s32 *)&pet->unkA8[0] = targetX;
                            *(s32 *)&pet->unkA8[4] = targetY;
                            *(s16 *)&pet->unkBC[0x1C] = 1;
                        }
                    }
                } else {
                    Sound_PlaySeq(0xa8, 3);
                    self->held.sprite.x = targetX;
                    self->held.sprite.y = targetY;
                    self->held.sprite.visFlags |= 1;
                    SpriteAnim_Play(&self->held.sprite.anim, 0, 0);
                    if (self->GetMap() == 9 && self->unk634) {
                        self->litterPenaltyDue = 0;
                        self->script365Due = 1;
                        GameVar_Set(0x8c, Item_GetGiftReaction(&self->data->held, 0x2d));
                        self->unk634 = 0;
                        GameData_8E40()->state = 0;
                    }
                }
            } else if (!self->unk63B) {
                Player_ResolveThrowTarget(self);
            }
            if (ScriptRunner_IsRunning(&self->scene->runner)) {
                switch (Map_GetAttr(self->map, targetX >> 11, targetY >> 11) & 0xf0) {
                case 0x60:
                case 0x70:
                case 0x80:
                case 0x90:
                    Sound_PlaySeq(0xa8, 3);
                    self->held.sprite.x = targetX;
                    self->held.sprite.y = targetY;
                    self->held.sprite.visFlags |= 1;
                    SpriteAnim_Play(&self->held.sprite.anim, 0, 0);
                    break;
                }
            }
            if (self->unk63B) {
                if (self->unk63D) {
                    GameFlag_Set(0x795);
                    Sound_PlaySeq(0xa9, 2);
                }
                Shipment_ShipItem(&g_GameData->shipment, self->held.item, 0, self->scene, 0);
                StateMachine_Post(self->sm, 0x14);
                StateMachine_Post(self->sm, 0xb);
                switch (self->map->id) {
                case 1:
                    Map_AddAnim(self->map, 9);
                    break;
                case 0x35:
                    Map_AddAnim(self->map, 3);
                    break;
                case 0x36:
                    Map_AddAnim(self->map, 3);
                    break;
                case 0x37:
                    Map_AddAnim(self->map, 3);
                    break;
                case 0x41:
                    Map_AddAnim(self->map, 3);
                    break;
                case 0x42:
                    Map_AddAnim(self->map, 3);
                    break;
                case 0x43:
                    Map_AddAnim(self->map, 3);
                    break;
                case 0x44:
                    Map_AddAnim(self->map, 3);
                    break;
                case 0x45:
                    Map_AddAnim(self->map, 3);
                    break;
                case 0x46:
                    Map_AddAnim(self->map, 3);
                    break;
                case 0x47:
                    Map_AddAnim(self->map, 3);
                    break;
                }
                if (self->held.item->id == 0x187) {
                    GameData_8E40()->x = -1;
                    GameData_8E40()->y = -1;
                    self->unk340.sprite.x = GameData_8E40()->x;
                    self->unk340.sprite.y = GameData_8E40()->y;
                    GameData_8E40()->map = g_GameData->entityPos[0].map;
                    if (GameData_8E40()->map > 0x39 && GameData_8E40()->map < 0x41) {
                        GameData_8E40()->mineId = Mine_GetId();
                        GameData_8E40()->mineFloor = Mine_GetFloor();
                    }
                    self->unk340.sprite.visFlags &= ~1;
                    self->unk340.sprite.shadow = 0;
                    self->held.icon.flags &= ~1;
                    GameData_8E40()->state = 4;
                }
                self->data->held = s_EmptyItem;
                self->held.item = NULL;
                Player_LoadToolPalette(self);
            } else if (self->unk638) {
                self->data->held = s_EmptyItem;
                self->held.item = NULL;
                Player_LoadToolPalette(self);
            } else {
                PlayerData *d = self->data;
                if (d->held.unk3 > 1) {
                    d->held.unk3--;
                    Player_SetNextAction(self, 1);
                    self->loadedAnim = 0x23;
                    Player_HoldItem(&self->held, &self->data->held, self->x, self->y);
                    self->held.icon.height = 0x1400;
                    self->held.bob.unk0 = 0;
                    self->held.bob.unk1 = 1;
                    if (self->unk6C0 == 1) {
                        Player_FinishThrow(self);
                    }
                } else {
                    d->held = s_EmptyItem;
                    self->held.item = NULL;
                    if (self->unk6C0 == 1) {
                        Player_FinishThrow(self);
                    }
                    Player_LoadToolPalette(self);
                }
            }
            self->unk323 = 0;
            StateMachine_Post(self->sm, 0xb);
            int m = self->map->id;
            if ((u32)(m - 0x41) <= 6) {
                if (id == 0xf || id == 0x1c) {
                    Barn_SetTroughFilled(m, self->troughSlot);
                }
                Barn_DrawInterior(self->map);
            }
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0210e368
BOOL Player_ThrowCarriedEntity(Player *self) {
    static u8 count;
    static s32 startX;
    static s32 startY;
    static s32 targetX;
    static s32 targetY;
    int h;
    s32 x = self->carry.entity->x;
    s32 y = self->carry.entity->y;
    h = self->carry.entity->unk18;
    if (!self->carry.bob.unk0) {
        self->carry.bob.unk0 = 1;
        count = 8;
        self->carry.throwZSpeed = 0xa0;
        startX = x;
        startY = y;
        targetX = x;
        targetY = y;
        switch (Entity_GetPos(self)->dir) {
        case 0:
            targetY -= 0x1000;
            break;
        case 1:
            targetX += 0x1000;
            break;
        case 2:
            targetY += 0x1000;
            break;
        case 3:
            targetX -= 0x1000;
            break;
        }
        Sound_PlaySeq(0xa7, 3);
        Entity_SetFineX(self->carry.entity, x);
        Entity_SetFineY(self->carry.entity, y);
        Entity_SetHeight(self->carry.entity, 0x1400);
        return FALSE;
    }
    if (h > 0) {
        if (startX > targetX) {
            x += (targetX - startX) / 18;
        } else {
            x -= (startX - targetX) / 18;
        }
        if (startY > targetY) {
            y += (targetY - startY) / 18;
        } else {
            y -= (startY - targetY) / 18;
        }
    }
    int v = self->carry.throwZSpeed;
    self->carry.throwZSpeed = v - 0x30;
    h += v;
    if (h < 0) {
        self->carry.bob.unk0 = 0;
        self->carry.bob.unk1 = 1;
        self->data->held = s_EmptyItem;
        int k = self->data->unk18;
        if (k == 0x35) {
            Entity_SetAnimSet(FieldScene_GetEntity(self->scene, 0x35), 0);
            Pets *o = (Pets *)self->unk200;
            if (PL_NotifyEntity(&o->b, *(void **)o->b.unk74)) {
                GameVar_Add(0xb4, 1);
                int n = GameVar_Get(0xb4);
                n += GameVar_Get(0xb6);
                if (n >= 50 && !GetEventFlag(0x6d)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x6d, 0, 0, 0, 0, 0, 0, 0);
                } else if (n >= 350 && !GetEventFlag(0x6e)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x6e, 0, 0, 0, 0, 0, 0, 0);
                } else if (n >= 900 && !GetEventFlag(0x6f)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x6f, 0, 0, 0, 0, 0, 0, 0);
                }
            }
        } else if (k == 0x36) {
            Entity_SetAnimSet(FieldScene_GetEntity(self->scene, 0x36), 3);
            Pets *o = (Pets *)self->unk200;
            if (PL_NotifyEntity(&o->c, *(void **)o->c.unk74)) {
                GameVar_Add(0xb4, 1);
                int n = GameVar_Get(0xb4);
                n += GameVar_Get(0xb6);
                if (n >= 50 && !GetEventFlag(0x6d)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x6d, 0, 0, 0, 0, 0, 0, 0);
                } else if (n >= 350 && !GetEventFlag(0x6e)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x6e, 0, 0, 0, 0, 0, 0, 0);
                } else if (n >= 900 && !GetEventFlag(0x6f)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x6f, 0, 0, 0, 0, 0, 0, 0);
                }
            }
        } else {
            FarmAnimal_ListDropCarried(self->unk1EC, self->scene);
        }
        self->data->unk18 = -1;
        self->unk323 = 0;
        StateMachine_Post(self->sm, 0xb);
        Entity_SetFineX(self->carry.entity, x);
        Entity_SetFineY(self->carry.entity, y);
        Entity_SetHeight(self->carry.entity, 0);
        self->unk6C0 = 0;
        return TRUE;
    }
    Entity_SetFineX(self->carry.entity, x);
    Entity_SetFineY(self->carry.entity, y);
    Entity_SetHeight(self->carry.entity, h);
    return FALSE;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Player_Destroy(void);
void Player_Delete(void);
void Player_Update(void);
void Player_Animate(void);
void Player_Draw(void);
void MovingEntity_ShowIcon(void);
void MovingEntity_HideIcon(void);
void StateMsg_Dtor(void *msg);
void StateMsg_DeletingDtor(void);
void ItemArray30_Dtor(void);
void ItemArray30_DeletingDtor(void);
void _ZN5ArrayI4ItemLi30EE5BeginEv(void);
void _ZNK5ArrayI4ItemLi30EE5BeginEv(void);
void _ZN5ArrayI4ItemLi30EE3EndEv(void);
void _ZNK5ArrayI4ItemLi30EE3EndEv(void);
void _ZNK5ArrayI4ItemLi30EE4SizeEv(void);
void _ZN5ArrayI4ItemLi30EE2AtEi(void);
void _ZNK5ArrayI4ItemLi30EE2AtEi(void);
void _ZNK5ArrayI4ItemLi30EE6OffsetEv(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void ArrayItem30_Dtor(void);
void ArrayItem30_DeletingDtor(void);
void Vt0218a038_Dtor(void);
void Vt0218a038_DeletingDtor(void);
extern char s_Txt_Player_ThrowCarriedEntity_0[];
extern char s_Txt_Player_ThrowCarriedEntity_1[];
extern char s_Txt_Player_ThrowCarriedEntity_2[];
extern char s_Txt_Player_ThrowCarriedEntity_3[];
extern char s_Txt_Player_ThrowCarriedEntity_4[];
#pragma explicit_zero_data on
// entries 0..60 are not items (their bytes form a menu template block); [61] is item 391 (counted in
// Player_OnNewDay). player_0210e8b4.cpp reads a template {0, 0, 1} at byte 0xFE, across [63] and data_021576b8.
extern const Item s_Player_OnNewDay_0[] = {
    {   0,  0, 0 },
    {   3,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   2,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   4,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   6,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   5,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   4,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   3,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   2,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    {   0,  0, 0 },
    { 391,  0, 1 },
    {  -1, 99, 0 },
    {  99,  0, 0 },
};
extern const u32 data_021576b8[] = {
    0x00000100,
};
PlSpeed g_PlayerSpeed = {
    { 0, 0, 255, 255, 2, 0, 0, 0, 51, 0, 0, 0, 0, 0, 0, 0, 82, 0, 0, 0, 83, 0, 0, 0, 55, 0, 0, 0, 83, 0, 0, 0, 166, 0, 0, 0, 1, 0, 0, 0, 174, 0, 0, 0, 4, 0, 0, 0, 64, 0, 64, 0 },
    256,
    256,
};
const char *s_Player_CanThrowHeldItem_0[] = {
    s_Txt_Player_ThrowCarriedEntity_0, s_Txt_Player_ThrowCarriedEntity_1,
    s_Txt_Player_ThrowCarriedEntity_2, s_Txt_Player_ThrowCarriedEntity_3,
    s_Txt_Player_ThrowCarriedEntity_4,                              NULL,
                                 NULL,
};
void *vtbl_Player[] = {
    (void *)Player_Destroy, (void *)Player_Delete, (void *)Player_Update,
    (void *)Player_Animate, (void *)Player_Draw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, NULL, NULL,
    (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor, NULL,
    NULL, (void *)ItemArray30_Dtor, (void *)ItemArray30_DeletingDtor,
    (void *)_ZN5ArrayI4ItemLi30EE5BeginEv, (void *)_ZNK5ArrayI4ItemLi30EE5BeginEv, (void *)_ZN5ArrayI4ItemLi30EE3EndEv,
    (void *)_ZNK5ArrayI4ItemLi30EE3EndEv, (void *)_ZNK5ArrayI4ItemLi30EE4SizeEv, (void *)_ZN5ArrayI4ItemLi30EE2AtEi,
    (void *)_ZNK5ArrayI4ItemLi30EE2AtEi, (void *)_ZNK5ArrayI4ItemLi30EE6OffsetEv, NULL,
    NULL, (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev,
    NULL, NULL, NULL,
    NULL, (void *)ArrayItem30_Dtor, (void *)ArrayItem30_DeletingDtor,
    (void *)_ZN5ArrayI4ItemLi30EE5BeginEv, (void *)_ZNK5ArrayI4ItemLi30EE5BeginEv, (void *)_ZN5ArrayI4ItemLi30EE3EndEv,
    (void *)_ZNK5ArrayI4ItemLi30EE3EndEv, (void *)_ZNK5ArrayI4ItemLi30EE4SizeEv, (void *)_ZN5ArrayI4ItemLi30EE2AtEi,
    (void *)_ZNK5ArrayI4ItemLi30EE2AtEi, (void *)_ZNK5ArrayI4ItemLi30EE6OffsetEv, NULL,
    NULL, (void *)Vt0218a038_Dtor, (void *)Vt0218a038_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL,
};
char s_Txt_Player_ThrowCarriedEntity_0[] = "Your basket is full.\x05";
char s_Txt_Player_ThrowCarriedEntity_1[] = "Ton panier est plein.\x05";
char s_Txt_Player_ThrowCarriedEntity_2[] = "Dein Korb ist voll!\x05";
char s_Txt_Player_ThrowCarriedEntity_3[] = "Il tuo cesto \xc1 pieno.\x05";
char s_Txt_Player_ThrowCarriedEntity_4[] = "Tu canasta est\xbd llena.\x05";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
