// Farm animals on the map (entities 0x37..0x52, game/FarmAnimal.h) and their list.
#include "game/FarmAnimal.h"
#include "game/FarmAnimalK12.h"
#include "game/FarmAnimalK34.h"
#include "game/StateMachine.h"
#include "game/AnimalRef.h"
#include "game/SpriteWork.h"
#include "game/MapWarp.h"
#include "game/data_table.h"

void Entity_SetBirthDate(int entity, u32 days);
BOOL GetEventFlag(u32 id);

/*
 * Game clock accessor and day stamp temporaries that keep their stack slots and vptr stores (a
 * user-declared empty destructor, cpp_classes.md), as in the birthday of a new animal (0x020C9574).
 */
struct FaClock {
    void *vtable;

    FaClock() : vtable(vtbl_ClockVar) {}
    ~FaClock() {}
    TimeBase *operator->() { return (TimeBase *)this; }
};

/*
 * Record of entity `id` as (gd + 0x5EAC) + (id - 0x37) * 0x18 with the field offset unfolded and
 * the base in the lower register: the base pointer assigned twice and the index reassigned
 * (`id -= 0x37`) - called once per field, the calls are CSE'd (batch LO, addressing.md).
 */
inline AnimalRec *FaRecAt(int id) {
    AnimalRec *rec = g_GameData->animals;
    id -= 0x37;
    rec += id;
    return rec;
}


struct FaDayStamp {
    void *vtable;
    u16 days;

    FaDayStamp(int year, int season, int day) : vtable(vtbl_DayStamp), days(year * 120 + season * 30 + day) {}
    ~FaDayStamp() {}
};

extern "C" {

extern char s_Cow_GrownMoveMin[];
extern char s_Cow_GrownMoveMore[];
extern char s_Cow_CalfMoveMin[];
extern char s_Cow_CalfMoveMore[];
extern char s_Sheep_GrownMoveMin[];
extern char s_Sheep_GrownMoveMore[];
extern char s_Sheep_LambMoveMin[];
extern char s_Sheep_LambMoveMore[];
extern char s_Chicken_GrownMoveMin[];
extern char s_Chicken_GrownMoveMore[];
extern char s_Chicken_ChickMoveMin[];
extern char s_Chicken_ChickMoveMore[];
extern char s_Duck_GrownMoveMin[];
extern char s_Duck_GrownMoveMore[];
extern char s_Duck_DucklingMoveMin[];
extern char s_Duck_DucklingMoveMore[];
extern char s_Cow_GrownMoveOdds[];
extern char s_Cow_CalfMoveOdds[];
extern char s_Cow_FallsIllChance[];
extern char s_Cow_DiesIllChance[];
extern char s_Sheep_GrownMoveOdds[];
extern char s_Sheep_LambMoveOdds[];
extern char s_Sheep_FallsIllChance[];
extern char s_Sheep_DiesIllChance[];
extern char s_Chicken_GrownMoveOdds[];
extern char s_Chicken_ChickMoveOdds[];
extern char s_Chicken_FallsIllChance[];
extern char s_Chicken_DiesIllChance[];
extern char s_Duck_GrownMoveOdds[];
extern char s_Duck_DucklingMoveOdds[];
extern char s_Duck_FallsIllChance[];
extern char s_Duck_DiesIllChance[];
extern void *const s_HeadSignCells[];
extern char vtbl_StateMsg[];
extern char vtbl_DayStamp[];
extern char vtbl_ClockVar[];
extern char s_FarmAnimal_0[];
extern char vtbl_FarmAnimalNone[];
extern char vtbl_FarmAnimalDuck[];
extern char vtbl_FarmAnimalChicken[];
extern char vtbl_FarmAnimalSheep[];
extern char vtbl_FarmAnimalCow[];
extern char vtbl_FarmAnimalList[];
extern char vtbl_FarmAnimal[];
extern GameData *g_GameData;
extern char g_KeysHeld[];
extern char g_KeysPressed[];
extern char g_FarmAnimal_1[];
extern int g_SpriteWork_WorkerJobWater_0;
extern char g_SpriteGfxCache[];
extern char g_SpriteMgr[];
extern char g_ObjCharSlotsMain[];
extern char g_ObjCharSlotsSub[];
void UiPos_SetShown(MapSprite *sprite, int show);
void UiPos_SetVisible(void *pos, int show);
void _Z19Entity_SetBirthDateij(void);  /* asm name of Entity_SetBirthDate(int, u32) */
void _Z12GetEventFlagj(void);  /* asm name of GetEventFlag(u32) */
int GameVar_Get(int id);
int GameVar_Add(int id, int delta);
int Barn_CountBusy(int type);
int Barn_FindByAnimal(int id);
void Barn_ReleaseAnimal(int animal, int *out);
int Building_Count(int x);
s16 *Player_GetTool(void);
int Player_GetCarriedEntity(void);
BOOL Field_GrazeGrass(fx32 px, fx32 py);
BOOL Map_IsIndoors(int map);
int Weather_GetToday(void);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
int Rand_UpTo(int n);
BOOL Rand_Chance(u32 percent);
int Sound_PlaySeq(int se, int a1);
void Map_ChooseStepDir(MapObj *map, s32 x, s32 y, s32 tx, s32 ty, u8 *dir, int a, int b, int c);
void Map_ChooseStepDirOtherAxis(MapObj *map, s32 x, s32 y, s32 tx, s32 ty, u8 *dir, int a, int b, int c);
void FarmAnimal_ListLoadGfx(FarmAnimalList *self, MapObj *map, int a, void *scene);
int FarmAnimal_ListFindFacing(FarmAnimalList *self);
int FarmAnimal_ListFindEggFacing(FarmAnimalList *self);
int FarmAnimal_ListFindAt(FarmAnimalList *self, s32 x, s32 y, int map);
void FarmAnimal_ListUpdateFlag82(FarmAnimalList *self);
void FarmAnimal_ListHarvestOne(FarmAnimalList *self, int id, int a, int b, int c);
int FarmAnimal_GetCareNeeded(int id);
int FarmAnimal_GetHarvestMap(AnimalRec *rec, int map);
int FarmAnimal_ListFindFreeId(FarmAnimalList *self);
int FarmAnimal_ListCountHoused(FarmAnimalList *self, int type);
void FarmAnimal_ListConstruct(FarmAnimalList *self, int kind, int id);
void FarmAnimal_ListDestruct(FarmAnimalList *self, int id);
void FarmAnimal_ListBuildAll(FarmAnimalList *self);
void FarmAnimal_ListDestroyAll(FarmAnimalList *self);
FarmAnimal *FarmAnimal_ListAt(FarmAnimalList *self, int i);
FarmAnimal *FarmAnimal_ListGet(FarmAnimalList *self, int i);
MapObj *FarmAnimal_GetShownMap(Entity *self, void *scene);
void FarmAnimal_PushAwayFromPlayer(FarmAnimal *self, void *scene);
FarmAnimalK1 *FarmAnimal_CowInit(FarmAnimalK1 *self, int id);
int MapSprite_GetBaseY(MapSprite *sprite);
void FarmAnimal_CowTickOutdoors(FarmAnimalK1 *self, void *scene);
void FarmAnimal_CowResolveCollision(FarmAnimalK1 *self, s32 *px, s32 *py, void *scene);
FarmAnimalAnim FarmAnimal_CowGetAnim(FarmAnimalK1 *self);
FarmAnimalK2 *FarmAnimal_SheepInit(FarmAnimalK2 *self, int id);
void FarmAnimal_SheepTickOutdoors(FarmAnimalK2 *self, void *scene);
void FarmAnimal_SheepResetState(FarmAnimalK2 *self);
void FarmAnimal_SheepResolveCollision(FarmAnimalK2 *self, s32 *px, s32 *py, void *scene);
FarmAnimalAnim FarmAnimal_SheepGetAnim(FarmAnimalK2 *self);
FarmAnimalK3 *FarmAnimal_ChickenInit(FarmAnimalK3 *self, int id);
void FarmAnimal_ChickenTickOutdoors(FarmAnimalK3 *self, void *scene);
int FarmAnimalIcon_GetBaseY(FarmAnimalIcon *icon);
void FarmAnimal_ChickenResolveCollision(FarmAnimalK3 *self, s32 *px, s32 *py, void *scene);
FarmAnimalK4 *FarmAnimal_DuckInit(FarmAnimalK4 *self, int id);
void FarmAnimal_DuckTickOutdoors(FarmAnimalK4 *self, void *scene);
void FarmAnimal_DuckResolveCollision(FarmAnimalK4 *self, s32 *px, s32 *py, void *scene);
void SpriteWork_WorkerReset(SpriteWorker *self);
void Entity_DtorBase(Entity *self);
void Entity_SetFineX(Entity *self, s32 x);
void Entity_SetFineY(Entity *self, s32 y);
void Entity_SetMap(Entity *self, int map);
void Entity_SetPixelPos(Entity *self, int x, int y);
void Entity_SetPixelPosMap(Entity *self, int x, int y, int map);
void Entity_SetFinePos(Entity *self, s32 x, s32 y);
void Entity_SetFinePosMap(Entity *self, s32 x, s32 y, int map);
void Entity_LoadAnimalGfx(Entity *self, int a, int b);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSet(Entity *self, int set);
void Entity_SetAnimSetDir(Entity *self, int set, int dir);
void Entity_SetObjPriority(Entity *self, int value);
void Entity_ClearPosFlags(Entity *self, int flags);
void Entity_SetHeight(Entity *self, int value);
BOOL Entity_Animate(Entity *self, int force);
void Entity_Draw(Entity *self, MapObj *map, int prio, int layer);
MovingEntity *MovingEntity_Init(MovingEntity *self, int id);
void MovingEntity_DrawIcon(MovingEntity *self, MapObj *map, int prio, int layer);
void MovingEntity_UpdateIcon(MovingEntity *self);
void Warp_GetArrivalPos(MapWarp *self, s32 *x, s32 *y);
MapWarp *Warp_Find(int map, s32 x, s32 y, int *outIndex);
u8 Map_GetAttr(MapObj *map, int x, int y);
u8 Map_GetAttrNoBlock3x(MapObj *map, int x, int y);
MapObj *FieldScene_GetMap(void *scene, int which);
MapObj *FieldScene_GetMapConst(void *scene, int which);
Entity *FieldScene_GetEntity(void *scene, int which);
void ObjCharSlots_FreeOne(void *mgr, u16 slot);
void SpriteGfx_Release(void *mgr, int a, int id, int b);
void SpriteMgr_Add(void *mgr, int layer, int prio, MapSprite *sprite, int flag);
void SpriteAnim_Play(MapSpriteAnim *anim, int index, int a2);
void SpriteAnim_TickOnce(MapSpriteAnim *anim);
void SpriteAnim_InitFromData(void *data, MapSpriteAnim *anim);
void SpriteGfx_ReuseAnimal(int id, MapSpriteAnim *anim, BOOL mainScreen);
void SpriteAnim_InitAnimalOnScreens(int id, MapSpriteAnim *anim, BOOL mainScreen, BOOL subScreen);
void IconOam_Load(int index, void *obj);
int EggItem_GetSpriteIndex(int id);
void ScriptMgr_RunScript(void *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
long labs(long x);

}  // extern "C"
/*
 * Head of the TU's .data and .bss (defined before the first function, so they are emitted ahead of
 * the function-local statics of FarmAnimal_ListFindAt): .data = the TU marker words (const-ref
 * temporaries of the original, unreferenced). The hit-box statics of FarmAnimal_ListFindFacing
 * (.data +0x18..+0x24, guards .bss +0x00..+0x0C) and FarmAnimal_ListFindEggFacing (+0x28..+0x34,
 * guards +0x10..+0x1C) are function-local statics emitted at those functions.
 */
namespace dp_head { extern "C" {
u32 s_FarmAnimal_0[] = {
    0xffff0000, 0x00000002, 0x00000052, 0x00000037, 0x00000000, 0x00000004,
};
} }

/* Hit-box half size of a function-local static: a call makes the initialiser dynamic (guard word in
   .bss, bit 0 = initialised; the value goes to .data under `#pragma explicit_zero_data on`). */
static inline s32 FaHalfSize(s32 v) { return v; }
extern "C" {

/*
 * Step direction towards (tx, ty) around blocked tiles (0 up, 1 right, 2 down, 3 left): the main
 * axis first, never straight back against *dir unless nothing else is free; a tile is free when
 * `attr & a` is clear and its upper nibble is neither b nor c. Three variants (main axis, the other
 * axis first, Map_GetAttrNoBlock3x). Each check is spelled out with `attr`/`t` statements - an inline
 * returning BOOL materialises it (generated from the asm by a decision-tree converter, [FP]).
 */
// 0x020c32bc
void Map_ChooseStepDir(MapObj *map, s32 x, s32 y, s32 tx, s32 ty, u8 *dir, int a, int b, int c) {
    int dx = (tx - x) >> 8;
    int dy = (ty - y) >> 8;
    u8 attr;
    u8 t;
    long ax = labs(dx);
    long ay = labs(dy);
    if (ax > ay) {
        if (dx > 0) {
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 3) {
                    *dir = 1;
                    return;
                }
                if (dy > 0) {
                    attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                    attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 0;
                        return;
                    }
                } else {
                    attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 0;
                        return;
                    }
                    attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                }
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                *dir = 1;
                return;
            }
            if (dy > 0) {
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 0) {
                        *dir = 2;
                        return;
                    }
                    attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 0;
                        return;
                    }
                    attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 2) {
                        *dir = 0;
                        return;
                    }
                    attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                    attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    *dir = 0;
                    return;
                }
            } else {
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 2) {
                        *dir = 0;
                        return;
                    }
                    attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                    attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 0) {
                        *dir = 2;
                        return;
                    }
                    attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 0;
                        return;
                    }
                    attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    *dir = 2;
                    return;
                }
            }
            *dir = 3;
            return;
        }
        attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 1) {
                *dir = 3;
                return;
            }
            if (dy > 0) {
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
            } else {
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
            }
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 1;
                return;
            }
            *dir = 3;
            return;
        }
        if (dy > 0) {
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 0) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 2;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 2) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 0;
                return;
            }
        } else {
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 2) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 0;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 0) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 2;
                return;
            }
        }
        *dir = 1;
        return;
    }
    if (dy > 0) {
        attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 0) {
                *dir = 2;
                return;
            }
            if (dx > 0) {
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
            } else {
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
            }
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 0;
                return;
            }
            *dir = 2;
            return;
        }
        if (dx > 0) {
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 3) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 1;
                return;
            }
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 1) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 3;
                return;
            }
        } else {
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 1) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 3;
                return;
            }
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 3) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 1;
            }
        }
        *dir = 0;
        return;
    }
    attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
    t = attr & 0xf0;
    if (!(attr & a) && t != b && t != c) {
        if (*dir != 2) {
            *dir = 0;
            return;
        }
        if (dx > 0) {
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 1;
                return;
            }
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
        } else {
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 1;
                return;
            }
        }
        attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            *dir = 2;
            return;
        }
        *dir = 0;
        return;
    }
    if (dx > 0) {
        attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 3) {
                *dir = 1;
                return;
            }
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            *dir = 1;
            return;
        }
        attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 1) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            *dir = 3;
            return;
        }
    } else {
        attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 1) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            *dir = 3;
            return;
        }
        attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 3) {
                *dir = 1;
                return;
            }
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            *dir = 1;
            return;
        }
    }
    *dir = 2;
    return;
}

// 0x020c473c
void Map_ChooseStepDirOtherAxis(MapObj *map, s32 x, s32 y, s32 tx, s32 ty, u8 *dir, int a, int b, int c) {
    int dx = (tx - x) >> 8;
    int dy = (ty - y) >> 8;
    u8 attr;
    u8 t;
    long ax = labs(dx);
    long ay = labs(dy);
    if (ay > ax) {
        if (dy > 0) {
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 2) {
                    *dir = 0;
                    return;
                }
                if (dx > 0) {
                    attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 1;
                        return;
                    }
                } else {
                    attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 1;
                        return;
                    }
                    attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                }
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
                *dir = 0;
                return;
            }
            if (dx > 0) {
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 1) {
                        *dir = 3;
                        return;
                    }
                    attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 1;
                        return;
                    }
                    attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 3) {
                        *dir = 1;
                        return;
                    }
                    attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                    *dir = 1;
                    return;
                }
            } else {
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 3) {
                        *dir = 1;
                        return;
                    }
                    attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 1) {
                        *dir = 3;
                        return;
                    }
                    attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                    *dir = 3;
                    return;
                }
            }
            *dir = 2;
            return;
        }
        attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 0) {
                *dir = 2;
                return;
            }
            if (dx > 0) {
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
            } else {
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
            }
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 0;
                return;
            }
            *dir = 2;
            return;
        }
        if (dx > 0) {
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 1) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 3;
                return;
            }
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 3) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 1;
                return;
            }
        } else {
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 3) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 1;
                return;
            }
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 1) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 3;
                return;
            }
        }
        *dir = 0;
        return;
    }
    if (dx > 0) {
        attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 1) {
                *dir = 3;
                return;
            }
            if (dy > 0) {
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
            } else {
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
            }
            attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 1;
                return;
            }
            *dir = 3;
            return;
        }
        if (dy > 0) {
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 2) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 0;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 0) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 2;
                return;
            }
        } else {
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 0) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 2;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 2) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 0;
                return;
            }
        }
        *dir = 1;
        return;
    }
    attr = Map_GetAttr(map, (x + 0x800) >> 11, y >> 11);
    t = attr & 0xf0;
    if (!(attr & a) && t != b && t != c) {
        if (*dir != 3) {
            *dir = 1;
            return;
        }
        if (dy > 0) {
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 0;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
        } else {
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 0;
                return;
            }
        }
        attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            *dir = 3;
            return;
        }
        *dir = 1;
        return;
    }
    if (dy > 0) {
        attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 2) {
                *dir = 0;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            *dir = 0;
            return;
        }
        attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 0) {
                *dir = 2;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 0;
                return;
            }
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            *dir = 2;
            return;
        }
    } else {
        attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 0) {
                *dir = 2;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 0;
                return;
            }
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            *dir = 2;
            return;
        }
        attr = Map_GetAttr(map, x >> 11, (y - 0x900) >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 2) {
                *dir = 0;
                return;
            }
            attr = Map_GetAttr(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            attr = Map_GetAttr(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            *dir = 0;
            return;
        }
    }
    *dir = 3;
    return;
}

// 0x020c5bc4
void Map_ChooseStepDirNoBlock3x(MapObj *map, s32 x, s32 y, s32 tx, s32 ty, u8 *dir, int a, int b, int c) {
    int dx = (tx - x) >> 8;
    int dy = (ty - y) >> 8;
    u8 attr;
    u8 t;
    long ax = labs(dx);
    long ay = labs(dy);
    if (ax > ay) {
        if (dx > 0) {
            attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 3) {
                    *dir = 1;
                    return;
                }
                if (dy > 0) {
                    attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                    attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 0;
                        return;
                    }
                } else {
                    attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 0;
                        return;
                    }
                    attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                }
                attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                *dir = 1;
                return;
            }
            if (dy > 0) {
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 0) {
                        *dir = 2;
                        return;
                    }
                    attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 0;
                        return;
                    }
                    attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 2) {
                        *dir = 0;
                        return;
                    }
                    attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                    attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    *dir = 0;
                    return;
                }
            } else {
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 2) {
                        *dir = 0;
                        return;
                    }
                    attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 2;
                        return;
                    }
                    attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    if (*dir != 0) {
                        *dir = 2;
                        return;
                    }
                    attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 0;
                        return;
                    }
                    attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
                    t = attr & 0xf0;
                    if (!(attr & a) && t != b && t != c) {
                        *dir = 3;
                        return;
                    }
                    *dir = 2;
                    return;
                }
            }
            *dir = 3;
            return;
        }
        attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 1) {
                *dir = 3;
                return;
            }
            if (dy > 0) {
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
            } else {
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
            }
            attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 1;
                return;
            }
            *dir = 3;
            return;
        }
        if (dy > 0) {
            attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 0) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 2;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 2) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 0;
                return;
            }
        } else {
            attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 2) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 0;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 0) {
                    *dir = 2;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                *dir = 2;
                return;
            }
        }
        *dir = 1;
        return;
    }
    if (dy > 0) {
        attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 0) {
                *dir = 2;
                return;
            }
            if (dx > 0) {
                attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
            } else {
                attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
            }
            attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 0;
                return;
            }
            *dir = 2;
            return;
        }
        if (dx > 0) {
            attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 3) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 1;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 1) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 3;
                return;
            }
        } else {
            attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 1) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 3;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                if (*dir != 3) {
                    *dir = 1;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 3;
                    return;
                }
                attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
                t = attr & 0xf0;
                if (!(attr & a) && t != b && t != c) {
                    *dir = 0;
                    return;
                }
                *dir = 1;
                return;
            }
        }
        *dir = 0;
        return;
    }
    attr = Map_GetAttrNoBlock3x(map, x >> 11, (y - 0x900) >> 11);
    t = attr & 0xf0;
    if (!(attr & a) && t != b && t != c) {
        if (*dir != 2) {
            *dir = 0;
            return;
        }
        if (dx > 0) {
            attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 1;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
        } else {
            attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 1;
                return;
            }
        }
        attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            *dir = 2;
            return;
        }
        *dir = 0;
        return;
    }
    if (dx > 0) {
        attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 3) {
                *dir = 1;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            *dir = 1;
            return;
        }
        attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 1) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            *dir = 3;
            return;
        }
    } else {
        attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 1) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            *dir = 3;
            return;
        }
        attr = Map_GetAttrNoBlock3x(map, (x + 0x800) >> 11, y >> 11);
        t = attr & 0xf0;
        if (!(attr & a) && t != b && t != c) {
            if (*dir != 3) {
                *dir = 1;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, (x - 0x800) >> 11, y >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 3;
                return;
            }
            attr = Map_GetAttrNoBlock3x(map, x >> 11, (y + 0x700) >> 11);
            t = attr & 0xf0;
            if (!(attr & a) && t != b && t != c) {
                *dir = 2;
                return;
            }
            *dir = 1;
            return;
        }
    }
    *dir = 2;
    return;
}

// 0x020c704c
FarmAnimalList *FarmAnimal_ListInit(FarmAnimalList *self) {
    self->vtable = vtbl_FarmAnimalList;
    self->animals = (FarmAnimalAny *)_Znam(0x1650);
    self->paused = 0;
    self->unkC = 0;
    self->searchPos = 0;
    self->searchMap = 1;
    self->targetEntity = -1;
    self->unk1C = 0;
    self->unk20 = -1;
    return self;
}


// 0x020c70a0
FarmAnimalList *FarmAnimal_ListDestroy(FarmAnimalList *self) {
    self->vtable = vtbl_FarmAnimalList;
    FarmAnimal_ListDestroyAll(self);
    _ZdaPv(self->animals);
    return self;
}


// 0x020c70c8
FarmAnimalList *FarmAnimal_ListDelete(FarmAnimalList *self) {
    self->vtable = vtbl_FarmAnimalList;
    FarmAnimal_ListDestroyAll(self);
    _ZdaPv(self->animals);
    _ZdlPv(self);
    return self;
}


// 0x020c70f8
void FarmAnimal_ListLoad(FarmAnimalList *self) {
    self->paused = 0;
    FarmAnimal_ListBuildAll(self);
}


// 0x020c710c
void FarmAnimal_ListUnload(FarmAnimalList *self) {
    FarmAnimal_ListDestroyAll(self);
}


// 0x020c7118
void FarmAnimal_ListUpdate(FarmAnimalList *self, void *scene) {
    FarmAnimal_ListUpdateFlag82(self);
    for (int i = 0; i < 28; i++) {
        FarmAnimal_ListGet(self, i)->vfunc08(scene);
    }
}


// 0x020c7158
void FarmAnimal_BaseUpdate(Entity *self, void *scene) {
}


// 0x020c715c
void FarmAnimal_ListAnimate(FarmAnimalList *self, void *scene) {
    if (self->paused) {
        return;
    }
    for (int i = 0; i < 28; i++) {
        FarmAnimal_ListGet(self, i)->vfunc0C(scene);
    }
}


// 0x020c71a4
void FarmAnimal_BaseAnimate(MovingEntity *self, void *scene) {
    Entity_Animate(self, 0);
    MovingEntity_UpdateIcon(self);
}


// 0x020c71c0
void FarmAnimal_ListDraw(FarmAnimalList *self, MapObj *map) {
    if (self->paused) {
        return;
    }
    for (int i = 0; i < 28; i++) {
        FarmAnimal_ListGet(self, i)->vfunc10(map);
    }
}


// 0x020c7208
void FarmAnimal_BaseDraw(Entity *self, MapObj *map) {
}


// 0x020c720c
void FarmAnimal_ListNewDay(FarmAnimalList *self, void *arg) {
    if (self->unk1C == 0) {
        for (int i = 0; i < 28; i++) {
            FarmAnimal_ListGet(self, i)->vfunc24(arg);
        }
    } else {
        self->unk1C = 0;
    }
    self->unkC = 0;
    self->searchPos = 0;
    self->searchMap = 1;
    self->targetEntity = -1;
    self->unk20 = -1;
}


// 0x020c7280
void FarmAnimal_BaseNewDay(FarmAnimal *self, void *arg) {
}


// 0x020c7284
void FarmAnimal_ListReturnToFarm(FarmAnimalList *self, int id) {
    FarmAnimal_ListGet(self, id - 0x37)->vfunc30();
}


// 0x020c72a0
void FarmAnimal_BaseReturnToFarm(FarmAnimal *self) {
}


// 0x020c72a4
void FarmAnimal_ListLoadGfx(FarmAnimalList *self, MapObj *map, int a, void *scene) {
    for (int i = 0; i < 28; i++) {
        FarmAnimal_ListGet(self, i)->vfunc20(map, a, scene);
    }
}


// 0x020c72f0
void FarmAnimal_BaseLoadGfx(FarmAnimal *self, MapObj *map, int a, void *scene) {
}


// 0x020c72f4
void FarmAnimal_ListResetShown(FarmAnimalList *self) {
    for (int i = 0; i < 28; i++) {
        FarmAnimal *a = FarmAnimal_ListGet(self, i);
        a->onSubMap = 0;
        UiPos_SetShown((MapSprite *)&a->x, a->onMainMap);
    }
}


/* FarmAnimal_ListFindFacing / FarmAnimal_ListFindEggFacing: run-time initialised function-local
   statics as in FarmAnimal_ListFindAt. FindFacing: the record id is a volatile named local in a
   nested if - without it the id load is created after the g_GameData load and pass 1 (in its
   register-pressure mode: 13 values live into the block) keeps that order. EggFacing: `hh_` is
   declared between `bottom` and `top` (its register follows the declaration order). */

#pragma explicit_zero_data on
// 0x020c7330
int FarmAnimal_ListFindFacing(FarmAnimalList *self) {
    s16 y;
    s16 x;
    int dir;
    int i;
    FarmAnimalAny *a;
    EntityPos *p = &g_GameData->entityPos[0];
    y = p->y;
    dir = p->dir;
    x = p->x;
    int map = p->map;
    static s32 hw = FaHalfSize(0x1100);
    static s32 hh = FaHalfSize(0x900);
    static s32 w = FaHalfSize(0x700);
    static s32 h = FaHalfSize(0x800);
    a = self->animals;
    s32 right = (x << 8) + w;
    s32 left = (x << 8) - w;
    s32 bottom = (y << 8) + h;
    s32 hw_ = hw;
    s32 hh_ = hh;
    s32 top = (y << 8) - h;
    for (i = 0; i < 28; i++, a++) {
        if (a->kind != 0 && map == a->GetMap()) {
            int id = *(volatile int *)&a->id;
            if (!FA_REC(id).unkB_1) {
            s32 ax = a->x;
            s32 ay = a->y;
            if (ax - hw_ <= right && ax + hw_ >= left && ay - hh_ <= bottom && ay + hh_ >= top) {
                s32 dx = (x << 8) - ax;
                s32 dy = (y << 8) - ay;
                if ((dx < 0 && dir == 1) || (dx >= 0 && dir == 3) || (dy < 0 && dir == 2) ||
                    (dy >= 0 && dir == 0)) {
                    return i;
                }
            }
            }
        }
    }
    return -1;
}
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
// 0x020c7544
int FarmAnimal_ListFindEggFacing(FarmAnimalList *self) {
    s16 y;
    s16 x;
    int dir;
    int i;
    FarmAnimalAny *a;
    EntityPos *p = &g_GameData->entityPos[0];
    x = p->x;
    y = p->y;
    dir = p->dir;
    int map = p->map;
    static s32 hw = FaHalfSize(0x1100);
    static s32 hh = FaHalfSize(0x900);
    static s32 w = FaHalfSize(0x800);
    static s32 h = FaHalfSize(0x800);
    a = self->animals;
    AnimalRec *recs = g_GameData->animals;
    s32 w_ = w;
    s32 h_ = h;
    s32 hw_ = hw;
    s32 right = (x << 8) + w_;
    s32 left = (x << 8) - w_;
    s32 bottom = (y << 8) + h_;
    s32 hh_ = hh;
    s32 top = (y << 8) - h_;
    for (i = 0; i < 28; i++, a++) {
        AnimalRec *rec = &recs[a->id - 0x37];
        if ((u32)(rec->kind - 3) <= 1 && rec->b.values[0] == map && rec->b.flag0) {
            s32 ax = rec->b.values[1] << 8;
            s32 ay = rec->b.values[2] << 8;
            if (ax - hw_ <= right && ax + hw_ >= left && ay - hh_ <= bottom && ay + hh_ >= top) {
                s32 dx = (x << 8) - ax;
                s32 dy = (y << 8) - ay;
                if ((dx < 0 && dir == 1) || (dx >= 0 && dir == 3) || (dy < 0 && dir == 2) ||
                    (dy >= 0 && dir == 0)) {
                    return i;
                }
            }
        }
    }
    return -1;
}
#pragma explicit_zero_data reset

/* The hit box statics are run-time initialised function-local statics: the guard in .bss, the value
   in .data (explicit_zero_data puts the zero image of a dynamically initialised static there). */
#pragma explicit_zero_data on
// 0x020c774c
int FarmAnimal_ListFindAt(FarmAnimalList *self, s32 x, s32 y, int map) {
    static s32 w = FaHalfSize(0x700);
    static s32 h = FaHalfSize(0x800);
    int i;
    FarmAnimalAny *a;
    a = self->animals;
    s32 right = x + w;
    s32 left = x - w;
    s32 bottom = y + h;
    s32 top = y - h;
    for (i = 0; i < 28; i++, a++) {
        if (a->kind != 0 && map == a->GetMap() && !FA_REC(a->id).unkB_1) {
            s32 ax = a->x;
            s32 ay = a->y;
            if (ax - 0x800 <= right && ax + 0x800 >= left && ay - 0x1000 <= bottom && ay + 0x800 >= top) {
                return i;
            }
        }
    }
    return -1;
}
#pragma explicit_zero_data reset

// 0x020c787c
void FarmAnimal_ListClearFlag82(FarmAnimalList *self) {
    FarmAnimalAny *a = self->animals;
    for (int i = 0; i < 28; i++, a++) {
        a->vfunc88(0);
    }
    self->unkC = 0;
}


// 0x020c78c0
void FarmAnimal_BaseSetFlag82(FarmAnimal *self, int a) {
}


// 0x020c78c4
void FarmAnimal_ListPet(FarmAnimalList *self, int a, int i) {
    FarmAnimal_ListGet(self, i)->vfunc28(a);
}


// 0x020c78e8
void FarmAnimal_BasePet(FarmAnimal *self, int a) {
}


// 0x020c78ec
BOOL FarmAnimal_ListPickUpEgg(FarmAnimalList *self, Item *item, s32 *x, s32 *y) {
    int i = FarmAnimal_ListFindEggFacing(self);
    if (i == -1) {
        return FALSE;
    }
    AnimalObj obj;
    AnimalRef_Init(&obj, FarmAnimal_ListGet(self, i)->id);
    Item it = Item(obj.Data()->vfunc54(-1));
    *item = it;
    *x = obj.Data()->vfunc60() << 8;
    *y = obj.Data()->vfunc64() << 8;
    obj.Data()->vfunc68(0);
    AnimalRef_Destroy(&obj);
    return TRUE;
}

// 0x020c79dc
void FarmAnimal_ListHoldStill(FarmAnimalList *self, int id) {
    FarmAnimal_ListGet(self, id - 0x37)->vfunc38();
}


// 0x020c79f8
void FarmAnimal_BaseHoldStill(FarmAnimal *self) {
}


// 0x020c79fc
BOOL FarmAnimal_ListCanMilkFacing(FarmAnimalList *self, int *id) {
    int i = FarmAnimal_ListFindFacing(self);
    if (i == -1) {
        return FALSE;
    }
    if (self->animals[i].vfunc3C()) {
        *id = i + 0x37;
        return TRUE;
    }
    return FALSE;
}


// 0x020c7a54
BOOL FarmAnimal_BaseCanMilk(FarmAnimal *self) {
    return FALSE;
}


// 0x020c7a5c
BOOL FarmAnimal_ListCanMilkAt(FarmAnimalList *self, int *id, int x, int y, int map) {
    int i = FarmAnimal_ListFindAt(self, x << 8, y << 8, map);
    if (i == -1) {
        return FALSE;
    }
    if (self->animals[i].vfunc3C()) {
        *id = i + 0x37;
        return TRUE;
    }
    return FALSE;
}


// 0x020c7ac0
BOOL FarmAnimal_ListCanShearFacing(FarmAnimalList *self, int *id) {
    int i = FarmAnimal_ListFindFacing(self);
    if (i == -1) {
        return FALSE;
    }
    if (self->animals[i].vfunc40()) {
        *id = i + 0x37;
        return TRUE;
    }
    return FALSE;
}


// 0x020c7b18
BOOL FarmAnimal_BaseCanShear(FarmAnimal *self) {
    return FALSE;
}


// 0x020c7b20
BOOL FarmAnimal_ListCanShearAt(FarmAnimalList *self, int *id, int x, int y, int map) {
    int i = FarmAnimal_ListFindAt(self, x << 8, y << 8, map);
    if (i == -1) {
        return FALSE;
    }
    if (self->animals[i].vfunc40()) {
        *id = i + 0x37;
        return TRUE;
    }
    return FALSE;
}


// 0x020c7b84
BOOL FarmAnimal_ListCanBrushFacing(FarmAnimalList *self, int *id) {
    int i = FarmAnimal_ListFindFacing(self);
    if (i == -1) {
        return FALSE;
    }
    if (self->animals[i].vfunc44()) {
        *id = i + 0x37;
        return TRUE;
    }
    return FALSE;
}


// 0x020c7bdc
BOOL FarmAnimal_BaseCanBrush(FarmAnimal *self) {
    return FALSE;
}


// 0x020c7be4
BOOL FarmAnimal_ListCanBrushAt(FarmAnimalList *self, int *id, int x, int y, int map) {
    int i = FarmAnimal_ListFindAt(self, x << 8, y << 8, map);
    if (i == -1) {
        return FALSE;
    }
    if (self->animals[i].vfunc44()) {
        *id = i + 0x37;
        return TRUE;
    }
    return FALSE;
}


// 0x020c7c48
BOOL FarmAnimal_ListCanPickUpFacing(FarmAnimalList *self, int *id) {
    int i = FarmAnimal_ListFindFacing(self);
    if (i == -1) {
        return FALSE;
    }
    if (self->animals[i].vfunc48()) {
        *id = i + 0x37;
        return TRUE;
    }
    return FALSE;
}


// 0x020c7ca0
BOOL FarmAnimal_BaseCanPickUp(FarmAnimal *self) {
    return FALSE;
}


// 0x020c7ca8
void FarmAnimal_ListMakePregnant(FarmAnimalList *self, int id) {
    self->animals[id - 0x37].vfunc4C();
}


// 0x020c7ccc
void FarmAnimal_BaseMakePregnant(FarmAnimal *self) {
}


// 0x020c7cd0
void FarmAnimal_ListCure(FarmAnimalList *self, int a, int id) {
    self->animals[id - 0x37].vfunc50(a);
}


// 0x020c7cf4
void FarmAnimal_BaseCure(FarmAnimal *self, int a) {
}


// 0x020c7cf8
void FarmAnimal_ListMilk(FarmAnimalList *self, int id) {
    self->animals[id - 0x37].vfunc54();
}


// 0x020c7d1c
void FarmAnimal_BaseMilk(FarmAnimal *self) {
}


// 0x020c7d20
void FarmAnimal_BaseNop58(FarmAnimal *self) {
}


// 0x020c7d24
void FarmAnimal_ListBrush(FarmAnimalList *self, void *scene, int id) {
    self->animals[id - 0x37].vfunc5C(scene);
}


// 0x020c7d48
void FarmAnimal_BaseBrush(FarmAnimal *self, void *scene) {
}


// 0x020c7d4c
void FarmAnimal_ListSetCare1(FarmAnimalList *self, int id) {
    self->animals[id - 0x37].vfunc60();
}


// 0x020c7d70
void FarmAnimal_BaseSetCare1(FarmAnimal *self) {
}


// 0x020c7d74
int FarmAnimal_ListGetFacingId(FarmAnimalList *self) {
    int i = FarmAnimal_ListFindFacing(self);
    return i != -1 ? i + 0x37 : -1;
}


// 0x020c7d90
int FarmAnimal_ListGetIdAt(FarmAnimalList *self, int x, int y, int map) {
    int i = FarmAnimal_ListFindAt(self, x << 8, y << 8, map);
    return i != -1 ? i + 0x37 : -1;
}


// 0x020c7db4
BOOL FarmAnimal_ListFindBirthDue(FarmAnimalList *self, u8 *kind) {
    for (int i = 0; i < 28; i++) {
        u32 id = i + 0x37;
        AnimalRec *rec = &g_GameData->animals[id - 0x37];
        if (rec->a.flag2 && (u32)(rec->kind - 1) <= 1 && rec->a.value == 21) {
            *kind = rec->kind;
            return TRUE;
        }
    }
    return FALSE;
}


// 0x020c7e34
BOOL FarmAnimal_ListHasBirthDue(FarmAnimalList *self) {
    for (int i = 0; i < 28; i++) {
        int id = FarmAnimal_ListGet(self, i)->id;
        AnimalRec *rec = &g_GameData->animals[id - 0x37];
        if (rec->a.flag2 && (u32)(rec->kind - 1) <= 1 && rec->a.value == 21) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020c7ec0
int FarmAnimal_ListGiveBirth(FarmAnimalList *self, int *out) {
    for (int i = 0; i < 28; i++) {
        u32 id = i + 0x37;
        AnimalRec *rec = &g_GameData->animals[id - 0x37];
        if (rec->a.flag2 && (u32)(rec->kind - 1) <= 1 && rec->a.value == 21) {
            rec->unk4_0 = 0;
            rec->a.value = 0;
            rec->a.flag2 = 0;
            Barn_ReleaseAnimal(id, out);
            return id;
        }
    }
    return -1;
}


// 0x020c7f68
BOOL FarmAnimal_ListHasDead(FarmAnimalList *self) {
    for (int i = 0; i < 28; i++) {
        int id = FarmAnimal_ListGet(self, i)->id;
        AnimalRec *rec = &g_GameData->animals[id - 0x37];
        if (rec->kind != 0 && (u32)(rec->unk0_8 - 3) <= 2) {
            return TRUE;
        }
    }
    return FALSE;
}


// 0x020c7fe0
BOOL FarmAnimal_ListBumpLivestock(FarmAnimalList *self, int id) {
    FarmAnimal *a = FarmAnimal_ListGet(self, id - 0x37);
    GameData *gd = g_GameData;
    u32 kind = gd->animals[a->id - 0x37].kind;
    if (kind == 3 || kind == 4 || kind == 0) {
        return FALSE;
    }
    EntityPos *pos = &gd->entityPos[id];
    if (pos->map != gd->entityPos[0].map) {
        return FALSE;
    }
    self->animals[id - 0x37].vfunc64();
    return TRUE;
}


// 0x020c8078
void FarmAnimal_BaseBump(FarmAnimal *self) {
}


// 0x020c807c
void FarmAnimal_ListHearBell(FarmAnimalList *self, int a) {
    for (int i = 0; i < 28; i++) {
        FarmAnimal_ListGet(self, i)->vfunc68(a);
    }
}


// 0x020c80b8
void FarmAnimal_BaseHearBell(FarmAnimal *self, int a) {
}


// 0x020c80bc
void FarmAnimal_ListHearBellAt(FarmAnimalList *self, int a, int b, int c, int d) {
    for (int i = 0; i < 28; i++) {
        FarmAnimal_ListGet(self, i)->vfunc6C(a, b, c, d);
    }
}


// 0x020c8110
void FarmAnimal_BaseHearBellAt(FarmAnimal *self, int a, int b, int c, int d) {
}


/* The ROM's `add ptr; cmp id` latch: increments duplicated in a `continue` path, merged after RA
   (scheduling.md [NE]). */
// 0x020c8114
void FarmAnimal_ListToolUsed(FarmAnimalList *self, int a) {
    s16 w = *Player_GetTool();
    if (w != 0 && w != 2 && w != 3 && w != 4 && w != 8) {
        return;
    }
    FarmAnimalAny *an = self->animals;
    u16 id = 0x37;
    int map = g_GameData->entityPos[0].map;
    while (id <= 0x52) {
        if (map != g_GameData->entityPos[id].map) {
            id++;
            an++;
            continue;
        }
        an->vfunc70(a);
        id++;
        an++;
    }
}

// 0x020c81a4
void FarmAnimal_BaseHitByTool(FarmAnimal *self, int a) {
}


// 0x020c81a8
void FarmAnimal_ListAttack(FarmAnimalList *self, int a, int id) {
    self->animals[id - 0x37].vfunc74(a);
}


// 0x020c81cc
void FarmAnimal_BaseAttacked(FarmAnimal *self, int a) {
}


// 0x020c81d0
void FarmAnimal_ListUpdateFlag82(FarmAnimalList *self) {
    u32 max = 0;
    u8 i;
    FarmAnimalAny *p;
    for (i = 0, p = self->animals; i < 28; i++, p++) {
        if (max < p->vfunc84()) {
            max = p->vfunc84();
        }
    }
    FarmAnimalAny *q;
    u8 j;
    for (j = 0, q = self->animals; j < 28; j++, q++) {
        if (max == 1) {
            q->vfunc88(1);
        } else {
            q->vfunc88(0);
        }
    }
    self->unkC = max == 1;
}


// 0x020c8288
u32 FarmAnimal_BaseGetFlag82(FarmAnimal *self) {
    return 0;
}


// 0x020c8290
void FarmAnimal_ListSetPlayerRiding(FarmAnimalList *self, int a) {
    FarmAnimalAny *p = self->animals;
    u8 n = 28;
    do {
        p->vfunc8C(a);
        p++;
    } while (--n != 0);
}


// 0x020c82c8
void FarmAnimal_BaseSetPlayerRiding(FarmAnimal *self, int a) {
}


// 0x020c82cc
void FarmAnimal_ListDropCarried(FarmAnimalList *self, int a) {
    FarmAnimal_ListGet(self, Player_GetCarriedEntity() - 0x37)->vfunc2C(a);
}


// 0x020c8300
void FarmAnimal_BaseDrop(FarmAnimal *self, int a) {
}


// 0x020c8304
BOOL FarmAnimal_ListHasAttackTarget(FarmAnimalList *self) {
    int cur = Player_GetCarriedEntity();
    for (int i = 0; i < 28; i++) {
        int id = i + 0x37;
        AnimalRec *rec = &g_GameData->animals[id - 0x37];
        if (cur != id && rec->kind != 0 && rec->unk0_21 >= 100 && rec->unk0_8 == 0 && !rec->unkB_1) {
            if (FarmAnimal_ListAt(self, i)->GetMap() == 1) {
                return TRUE;
            }
        }
    }
    return FALSE;
}


// 0x020c83c4
void FarmAnimal_ListUpsetOnFarm(FarmAnimalList *self, u8 *scene) {
    int cur = Player_GetCarriedEntity();
    for (int i = 0; i < 28; i++) {
        int id = i + 0x37;
        AnimalRec *rec = &g_GameData->animals[id - 0x37];
        if (cur != id && rec->kind != 0 && rec->unk0_21 >= 100 && rec->unk0_8 == 0) {
            if (FarmAnimal_ListGet(self, i)->GetMap() == 1 && !rec->unkB_1 && !Rand_Chance(0x4b)) {
                rec->unk0_8 = 1;
                StateMachine_Post((StateMachine *)(scene + 0x3680), 0x11);
            }
        }
    }
}


// 0x020c84c8
int FarmAnimal_ListFindAttackTarget(FarmAnimalList *self, int id) {
    if (id != -1) {
        AnimalRec *rec = &g_GameData->animals[id - 0x37];
        if (id != Player_GetCarriedEntity() && rec->kind != 0 && rec->unk0_8 == 0 && !rec->unkB_1) {
            if (FarmAnimal_ListAt(self, id - 0x37)->GetMap() == 1) {
                return id;
            }
        }
    }
    for (int i = 0; i < 28; i++) {
        int id2 = i + 0x37;
        AnimalRec *rec = &g_GameData->animals[id2 - 0x37];
        if (id2 != Player_GetCarriedEntity() && rec->kind != 0 && rec->unk0_8 == 0 && !rec->unkB_1) {
            if (FarmAnimal_ListAt(self, i)->GetMap() == 1) {
                return id2;
            }
        }
    }
    return -1;
}


// 0x020c8608
void FarmAnimal_ListFeedOneOnMap(FarmAnimalList *self, int map) {
    for (int i = 0; i < 28; i++) {
        FarmAnimal *a = FarmAnimal_ListGet(self, i);
        if (map == a->GetMap()) {
            AnimalRec *rec = &g_GameData->animals[a->id - 0x37];
            if (!rec->unk0_31) {
                rec->unk0_31 = 1;
                return;
            }
        }
    }
}


// 0x020c8698
void FarmAnimal_ListFeedOneOnMapExcept(FarmAnimalList *self, int map, int id) {
    int skip = id - 0x37;
    for (int i = 0; i < 28; i++) {
        if (skip != i) {
            FarmAnimal *a = FarmAnimal_ListGet(self, i);
            if (map == a->GetMap()) {
                AnimalRec *rec = &g_GameData->animals[a->id - 0x37];
                if (!rec->unk0_31) {
                    rec->unk0_31 = 1;
                    return;
                }
            }
        }
    }
}


// 0x020c8734
void FarmAnimal_ListCureAllSick(FarmAnimalList *self) {
    for (int i = 0; i < 28; i++) {
        int id = FarmAnimal_ListGet(self, i)->id;
        AnimalRec *rec = &g_GameData->animals[id - 0x37];
        if (rec->unk0_8 == 2) {
            rec->unk0_8 = 0;
            rec->unk4_6 = 0;
        }
    }
}


// 0x020c87ac
void FarmAnimal_ListShear(FarmAnimalList *self, int id, int a) {
    FarmAnimal_ListGet(self, id - 0x37)->vfunc90(a);
}


// 0x020c87d0
void FarmAnimal_BaseShearPatch(FarmAnimal *self, int a) {
}


// 0x020c87d4
void FarmAnimal_ListHarvestOne(FarmAnimalList *self, int id, int a, int b, int c) {
    FarmAnimal_ListGet(self, id - 0x37)->vfunc94(a, b, c);
}


// 0x020c8804
void FarmAnimal_BaseHarvest(FarmAnimal *self, int a, int b, int c) {
}


// 0x020c8808
int FarmAnimal_GetCareNeeded(int id) {
    if (id == Player_GetCarriedEntity()) {
        return 0;
    }
    AnimalRec *rec = &g_GameData->animals[id - 0x37];
    u32 kind = rec->kind;
    if (kind == 0) {
        return 0;
    }
    if (!rec->unk6_0) {
        return 1;
    }
    if ((u32)(kind - 1) <= 1 && !rec->a.flag1) {
        return 2;
    }
    if (!rec->unk6_1) {
        return 3;
    }
    return 0;
}


// 0x020c88a4
int FarmAnimal_ListFindNeedingCare(FarmAnimalList *self, int id, int *out) {
    *out = 0;
    if (id != -1) {
        int r = FarmAnimal_GetCareNeeded(id);
        if (r != 0) {
            *out = r;
            return id;
        }
    }
    for (;;) {
        for (int i = self->searchPos; i < 28; i++) {
            if (self->searchMap == FarmAnimal_ListGet(self, i)->GetMap()) {
                int r = FarmAnimal_GetCareNeeded(i + 0x37);
                if (r != 0) {
                    self->searchPos = i + 1;
                    *out = r;
                    return i + 0x37;
                }
            }
        }
        switch (self->searchMap) {
        case 1:
            self->searchMap = 0x41;
            break;
        case 0x41:
            self->searchMap = 0x42;
            break;
        case 0x42:
            self->searchMap = 0x43;
            break;
        case 0x43:
            self->searchMap = 0x44;
            break;
        case 0x44:
            self->searchMap = 0x45;
            break;
        case 0x45:
            self->searchMap = 0x46;
            break;
        case 0x46:
            self->searchMap = 0x47;
            break;
        case 0x47:
            self->searchMap = 0x37;
            break;
        case 0x37:
            self->searchMap = -1;
            break;
        default:
            self->searchMap = -1;
            break;
        }
        if (self->searchMap == -1) {
            break;
        }
        self->searchPos = 0;
    }
    self->searchPos = 28;
    return -1;
}


// 0x020c8a4c
BOOL FarmAnimal_ListGiveCare(FarmAnimalList *self, int id, int what) {
    if (id == -1) {
        return FALSE;
    }
    if (id == Player_GetCarriedEntity()) {
        return FALSE;
    }
    AnimalRec *rec = &g_GameData->animals[id - 0x37];
    if (rec->kind == 0) {
        return FALSE;
    }
    if (what == 1) {
        if (!rec->unk6_0) {
            rec->unk6_0 = 1;
            return TRUE;
        }
    } else if (what == 2) {
        if (!rec->a.flag1) {
            rec->a.flag1 = 1;
            return TRUE;
        }
    } else if (what == 3) {
        if (!rec->unk6_1) {
            rec->unk6_1 = 1;
            return TRUE;
        }
    }
    return FALSE;
}


// 0x020c8b34
int FarmAnimal_GetHarvestMap(AnimalRec *rec, int map) {
    switch (rec->kind) {
    case 1:
        if (rec->growthDays >= 21 && rec->unk0_8 == 0 && !rec->a.flag2 && !rec->a.k1.flag2) {
            return map;
        }
        break;
    case 2:
        if (rec->growthDays >= 14 && rec->unk0_8 != 2 && !rec->a.flag2 && rec->a.k2.mask != 0x3f) {
            return map;
        }
        break;
    case 3:
    case 4:
        if (rec->b.flag0) {
            return rec->b.values[0];
        }
        break;
    }
    return -1;
}


// 0x020c8c0c
int FarmAnimal_ListFindHarvest(FarmAnimalList *self, int id, s16 *out) {
    if (id != -1) {
        int r = FarmAnimal_GetHarvestMap(&g_GameData->animals[id - 0x37], FarmAnimal_ListGet(self, id - 0x37)->GetMap());
        if (r != -1) {
            *out = r;
            return id;
        }
    }
    for (;;) {
        for (int i = self->searchPos; i < 28; i++) {
            FarmAnimal *a = FarmAnimal_ListGet(self, i);
            if (self->searchMap == a->GetMap()) {
                int r = FarmAnimal_GetHarvestMap(&g_GameData->animals[a->id - 0x37], a->GetMap());
                if (r != -1) {
                    self->searchPos = i + 1;
                    *out = r;
                    return i + 0x37;
                }
            }
        }
        switch (self->searchMap) {
        case 1:
            self->searchMap = 0x41;
            break;
        case 0x41:
            self->searchMap = 0x42;
            break;
        case 0x42:
            self->searchMap = 0x43;
            break;
        case 0x43:
            self->searchMap = 0x44;
            break;
        case 0x44:
            self->searchMap = 0x45;
            break;
        case 0x45:
            self->searchMap = 0x46;
            break;
        case 0x46:
            self->searchMap = 0x47;
            break;
        case 0x47:
            self->searchMap = 0x37;
            break;
        case 0x37:
            self->searchMap = -1;
            break;
        default:
            self->searchMap = -1;
            break;
        }
        if (self->searchMap == -1) {
            break;
        }
        self->searchPos = 0;
    }
    self->searchPos = 28;
    return -1;
}


// 0x020c8e2c
void FarmAnimal_ListResetSearch(FarmAnimalList *self) {
    self->searchMap = 1;
    self->searchPos = 0;
}


// 0x020c8e40
BOOL FarmAnimal_ListHarvest(FarmAnimalList *self, int a, int id, int b, int c, u8 *variant) {
    if (id != -1) {
        AnimalRec *rec = &g_GameData->animals[id - 0x37];
        *variant = rec->productVariant;
        switch (rec->kind) {
        case 1:
            if (rec->growthDays >= 21 && rec->unk0_8 == 0 && !rec->a.flag2 && !rec->a.k1.flag2) {
                rec->a.k1.flag2 = 1;
                return TRUE;
            }
            break;
        case 2:
            if (rec->unk0_8 != 2 && rec->growthDays >= 14 && !rec->a.flag2 && rec->a.k2.mask != 0x3f) {
                FarmAnimal_ListHarvestOne(self, id, b, c, a);
                return TRUE;
            }
            break;
        case 3:
        case 4:
            if (rec->b.flag0) {
                rec->b.flag0 = 0;
                return TRUE;
            }
            break;
        }
    }
    return FALSE;
}


// 0x020c8f9c
void FarmAnimal_ListPushAwayFromPlayer(FarmAnimalList *self, void *scene) {
    for (int i = 0; i < 28; i++) {
        FarmAnimal_PushAwayFromPlayer(FarmAnimal_ListGet(self, i), scene);
    }
}


// 0x020c8fd0
void FarmAnimal_ListMoveOutOfArea(FarmAnimalList *self, int x0, int y0, int x1, int y1) {
    int ymax;
    int i;
    FarmAnimalAny *an = self->animals;
    ymax = *(volatile int *)&y1;
    for (i = 0; i < 28; i++, an++) {
        AnimalRec *rec = &FA_REC(an->id);
        if (rec->kind == 0) {
            continue;
        }
        if ((u32)(rec->kind - 3) <= 1 && rec->b.values[0] == 1 && rec->b.flag0) {
            int ex = rec->b.values[1] >> 4;
            int ey = rec->b.values[2] >> 4;
            if (x0 <= ex && x1 >= ex && y0 <= ey && ymax >= ey) {
                rec->b.values[1] = 0x21c;
                rec->b.values[2] = 0x226;
            }
        }
        if (an->GetMap() == 1) {
            int tx = an->GetPixelX();
            int ty = an->GetPixelY();
            if (x0 <= tx >> 4 && x1 >= tx >> 4 && y0 <= ty >> 4 && ymax >= ty >> 4) {
                Entity_SetPixelPos(an, 0x21c, 0x226);
            }
        }
    }
}

// 0x020c912c
BOOL FarmAnimal_ListSelectAt(FarmAnimalList *self, int x, int y) {
    int i;
    FarmAnimalAny *a = self->animals;
    int cur = Player_GetCarriedEntity();
    AnimalRec *rec;
    int xr = x + 8;
    int xl = x - 8;
    int yb = y + 16;
    int yt = y - 8;
    for (i = 0; i < 28; i++, a++) {
        int id = i + 0x37;
        rec = &g_GameData->animals[id - 0x37];
        if (a->GetMap() == 1) {
            s16 tx = a->GetPixelX();
            s16 ty = a->GetPixelY();
            switch (rec->kind) {
            case 1:
            case 2:
                if (!rec->a.flag2 && xr >= tx && xl <= tx && yb >= ty && yt <= ty) {
                    self->targetEntity = id;
                    FarmAnimal_ListGet(self, i)->vfunc7C();
                    return FALSE;
                }
                break;
            case 3:
            case 4:
                if (cur != id && xr >= tx && xl <= tx && yb >= ty && yt <= ty) {
                    self->targetEntity = id;
                    FarmAnimal_ListGet(self, i)->vfunc7C();
                    return FALSE;
                }
                break;
            }
        }
    }
    return TRUE;
}


// 0x020c92f8
void FarmAnimal_BaseSelect(FarmAnimal *self) {
}


// 0x020c92fc
void FarmAnimal_ListSendSelected(FarmAnimalList *self, int a, int b) {
    if (self->targetEntity == -1) {
        return;
    }
    FarmAnimal_ListGet(self, self->targetEntity - 0x37)->vfunc78(a, b);
}


// 0x020c9338
void FarmAnimal_BaseSendTo(FarmAnimal *self, int a, int b) {
}


// 0x020c933c
void FarmAnimal_ListClearSelection(FarmAnimalList *self) {
    self->targetEntity = -1;
}


// 0x020c9348
void FarmAnimal_ListSkipNight(FarmAnimalList *self, int a) {
    for (int i = 0; i < 28; i++) {
        FarmAnimal_ListGet(self, i)->vfunc34(a);
    }
}


// 0x020c9384
void FarmAnimal_BaseSkipNight(FarmAnimal *self, int a) {
}


// 0x020c9388
void FarmAnimal_ListSkipNextNewDay(FarmAnimalList *self) {
    self->unk1C = 1;
}


// 0x020c9394
void FarmAnimal_ListPause(FarmAnimalList *self) {
    self->paused = 1;
    for (int i = 0; i < 28; i++) {
        FarmAnimal *a = FarmAnimal_ListGet(self, i);
        if (a->kind != 0) {
            a->vfunc18();
        }
    }
}


// 0x020c93dc
void FarmAnimal_ListResume(FarmAnimalList *self, void *scene) {
    self->paused = 0;
    for (int i = 0; i < 28; i++) {
        FarmAnimal *a = FarmAnimal_ListGet(self, i);
        a->onMainMap = a->onSubMap = 0;
    }
    FarmAnimal_ListLoadGfx(self, FieldScene_GetMap(scene, 1), 1, scene);
}


// 0x020c943c
BOOL FarmAnimal_ListFindBarnPlace(FarmAnimalList *self, int *id) {
    if (FarmAnimal_ListFindFreeId(self) == -1) {
        return FALSE;
    }
    s8 cap = Building_Count(1) << 2;
    s16 n = FarmAnimal_ListCountHoused(self, 1);
    s16 total = Barn_CountBusy(1) + n;
    if (cap >= (s16)(total + 1)) {
        *id = FarmAnimal_ListFindFreeId(self);
        return TRUE;
    }
    *id = -1;
    return FALSE;
}


// 0x020c94c0
BOOL FarmAnimal_ListFindCoopPlace(FarmAnimalList *self, int *id) {
    if (FarmAnimal_ListFindFreeId(self) == -1) {
        return FALSE;
    }
    s8 cap = Building_Count(2) << 2;
    s16 n = FarmAnimal_ListCountHoused(self, 2);
    s16 total = Barn_CountBusy(2) + n;
    if (cap >= (s16)(total + 1)) {
        *id = FarmAnimal_ListFindFreeId(self);
        return TRUE;
    }
    *id = -1;
    return FALSE;
}


// 0x020c9544
int FarmAnimal_ListFindFreeId(FarmAnimalList *self) {
    FarmAnimalAny *a = self->animals;
    for (int i = 0; i < 28; i++, a++) {
        if (a->kind == 0) {
            return i + 0x37;
        }
    }
    return -1;
}


// 0x020c9574
int FarmAnimal_ListAddBorn(FarmAnimalList *self, void *scene, u8 map, int kind, int variant, int k1) {
    int id = FarmAnimal_ListFindFreeId(self);
    if (id != -1) {
        FarmAnimal_ListDestruct(self, id);
        FarmAnimal_ListConstruct(self, kind, id);
    }
    FarmAnimal_ListGet(self, id - 0x37)->vfunc1C();
    Entity_SetBirthDate(id, FaDayStamp(FaClock()->GetYear(), FaClock()->GetSeason(),
                                 FaClock()->GetDay()).days);
    AnimalObj obj;
    AnimalRef_Init(&obj, id);
    g_GameData->entityPos[id].map = map;
    Entity_SetPixelPos(FieldScene_GetEntity(scene, id), 0x20, 0x72);
    obj.Data()->vfunc100(0);
    obj.Data()->vfunc28(200);
    obj.Data()->vfunc6C(variant);
    if (kind == 1) {
        obj.Data()->vfunc7C(k1);
    }
    obj.Data()->vfuncF4(0);
    AnimalRef_Destroy(&obj);
    return id;
}

// 0x020c974c
void FarmAnimal_BaseResetRecord(FarmAnimal *self) {
}


/* The early return is an else arm: the code after the if starts a new pass-1 block (scheduling.md [NE]). */
// 0x020c9750
int FarmAnimal_ListBuy(FarmAnimalList *self, int kind, int k1) {
    int id = FarmAnimal_ListFindFreeId(self);
    if (id != -1) {
        FarmAnimal_ListDestruct(self, id);
        FarmAnimal_ListConstruct(self, kind, id);
    } else {
        return -1;
    }
    self->animals[id - 0x37].vfunc1C();
    Entity_SetBirthDate(id, FaDayStamp(FaClock()->GetYear(), FaClock()->GetSeason(),
                                 FaClock()->GetDay()).days);
    int i = id - 0x37;
    AnimalRec *rec = &g_GameData->animals[i];
    if (rec->kind == 1 || rec->kind == 2) {
        rec->growthDays = 14;
    } else {
        rec->growthDays = 7;
    }
    if (rec->kind == 1) {
        rec->a.k1.unk0 = (u8)k1;
    }
    rec->unkB_0 = 1;
    rec->unk6_2 = 0;
    Entity_SetPixelPosMap(FarmAnimal_ListGet(self, i), 0x290, 0x218, 1);
    return id;
}

// 0x020c9928
void FarmAnimal_ListRemove(FarmAnimalList *self, int id) {
    FA_REC(id).kind = 0;
    FarmAnimal_ListDestruct(self, id);
    FarmAnimal_ListConstruct(self, 0, id);
    int i = id - 0x37;
    AnimalRec *rec = &g_GameData->animals[i];
    rec->kind = 0;
    rec->growthDays = 0;
    rec->unk0_8 = 0;
    rec->unk0_11 = 0;
    rec->unk0_21 = 0;
    rec->unk0_31 = 0;
    rec->unk6_0 = 0;
    rec->unk6_1 = 0;
    rec->unk6_2 = 0;
    rec->birthDay = 0;
    rec->unk4_0 = 0;
    rec->unk4_3 = 0;
    rec->unk4_6 = 0;
    rec->productVariant = 0;
    rec->listStats[0] = 0;
    rec->listStats[1] = 0;
    rec->listStats[2] = 0;
    rec->listStats[3] = 0;
    rec->unkB_1 = 0;
    rec->unkE = 0;
    ((u32 *)&rec->a)[0] = 0;
    ((u32 *)&rec->a)[1] = 0;
}


// 0x020c9a3c
int FarmAnimal_ListCountHoused(FarmAnimalList *self, int type) {
    int n = 0;
    FarmAnimalAny *a = self->animals;
    for (int i = 0; i < 28; i++, a++) {
        switch (a->kind) {
        case 1:
        case 2:
            if ((u32)type <= 1) {
                n++;
            }
            break;
        case 3:
        case 4:
            if (type == 0 || type == 2) {
                n++;
            }
            break;
        }
    }
    return n;
}


// 0x020c9a9c
void FarmAnimal_ListConstruct(FarmAnimalList *self, int kind, int id) {
    FarmAnimalAny *p = &self->animals[id - 0x37];
    switch (kind) {
    case 1:
        if (p != NULL) {
            FarmAnimal_CowInit((FarmAnimalK1 *)p, id);
        }
        break;
    case 2:
        if (p != NULL) {
            FarmAnimal_SheepInit((FarmAnimalK2 *)p, id);
        }
        break;
    case 3:
        if (p != NULL) {
            FarmAnimal_ChickenInit((FarmAnimalK3 *)p, id);
        }
        break;
    case 4:
        if (p != NULL) {
            FarmAnimal_DuckInit((FarmAnimalK4 *)p, id);
        }
        break;
    case 0:
    default:
        if (p != NULL) {
            MovingEntity_Init(p, id);
            *(void **)p = vtbl_FarmAnimal;
            p->kind = 0;
            *(void **)p = vtbl_FarmAnimalNone;
        }
        break;
    }
}

// 0x020c9b68
void FarmAnimal_ListDestruct(FarmAnimalList *self, int id) {
    self->animals[id - 0x37].~FarmAnimalAny();
}


// 0x020c9b8c
FarmAnimal *FarmAnimal_Destroy(FarmAnimal *self) {
    Entity_DtorBase(self);
    return self;
}


// 0x020c9ba0
void FarmAnimal_ListBuildAll(FarmAnimalList *self) {
    for (int id = 0x37; id < 0x53; id++) {
        FarmAnimal_ListConstruct(self, FA_REC(id).kind, id);
    }
}


// 0x020c9bf0
void FarmAnimal_ListDestroyAll(FarmAnimalList *self) {
    for (int id = 0x37; id < 0x53; id++) {
        FarmAnimal_ListDestruct(self, id);
    }
}


// 0x020c9c18
FarmAnimal *FarmAnimal_ListAt(FarmAnimalList *self, int i) {
    return &self->animals[i];
}


// 0x020c9c28
FarmAnimal *FarmAnimal_ListGet(FarmAnimalList *self, int i) {
    return &self->animals[i];
}


// 0x020c9c38
MapObj *FarmAnimal_GetShownMap(Entity *self, void *scene) {
    int map = self->GetMap();
    MapObj *m = FieldScene_GetMapConst(scene, 1);
    if (map == (m != NULL ? m->id : -1)) {
        return FieldScene_GetMap(scene, 1);
    }
    m = FieldScene_GetMapConst(scene, 0);
    if (map != (m != NULL ? m->id : -1)) {
        return NULL;
    }
    return FieldScene_GetMap(scene, 0);
}

// 0x020c9cb8
void FarmAnimal_PushAwayFromPlayer(FarmAnimal *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int kind = AnimalRef_GetKind(&obj);
    AnimalRef_Destroy(&obj);
    if ((u32)(kind - 1) > 1) {
        return;
    }
    EntityPos *pos = g_GameData->entityPos;
    int map;
    if (self->hasOwnPos) {
        map = self->ownMap;
    } else {
        const EntityPos *p = Entity_GetPosConst(self);
        map = p->map;
    }
    if (map != pos->map) {
        return;
    }
    int px = FieldScene_GetEntity(scene, 0)->x >> 8;
    int py = FieldScene_GetEntity(scene, 0)->y >> 8;
    int tx = self->GetPixelX();
    int ty = self->GetPixelY();
    if (tx - 7 > px + 8) {
        return;
    }
    if (tx + 7 < px - 8) {
        return;
    }
    if (ty - 8 > py + 8) {
        return;
    }
    if (ty + 8 < py - 8) {
        return;
    }
    if (map == 1) {
        Entity_SetPixelPos(self, px + (px > tx ? -17 : 17), py + 8);
    } else {
        Entity_SetPixelPos(self, tx, py - 16);
    }
}

// 0x020c9e34
FarmAnimalK1 *FarmAnimal_CowInit(FarmAnimalK1 *self, int id) {
    MovingEntity_Init(self, id);
    *(void **)self = vtbl_FarmAnimal;
    self->kind = 1;
    *(void **)self = vtbl_FarmAnimalCow;
    self->state = 0;
    self->timer = 0;
    self->unk76 = 0;
    self->unk77 = 0;
    self->unk78 = 0;
    self->unk79 = 0;
    self->unk7B = 0;
    self->unk7C = 0;
    self->unk7E = 0;
    self->unk80 = 0;
    self->unk81 = 0;
    self->unk82 = 0;
    self->unk83 = 0;
    Entity_SetAnimSetDir(self, 0, 2);
    Entity_ClearPosFlags(self, 1);
    Entity_SetObjPriority(self, 3);
    self->unk4C = 1;
    Entity_SetPixelPosMap(self, self->GetPixelX(), self->GetPixelY(), self->GetMap());
    return self;
}


// 0x020c9f38
void FarmAnimal_CowResetRecord(FarmAnimalK1 *self) {
    AnimalRec *rec = &g_GameData->animals[self->id - 0x37];
    rec->kind = 1;
    rec->growthDays = 0;
    rec->unk0_8 = 0;
    rec->unk0_11 = 0;
    rec->unk0_21 = 0;
    rec->unk0_31 = 0;
    rec->unk6_0 = 0;
    rec->unk6_1 = 0;
    rec->unk6_2 = 0;
    rec->birthDay = 0;
    rec->unk4_0 = 0;
    rec->unk4_3 = 0;
    rec->unk4_6 = 0;
    rec->productVariant = 0;
    rec->listStats[0] = 0;
    rec->listStats[1] = 0;
    rec->listStats[2] = 0;
    rec->listStats[3] = 0;
    rec->unkB_1 = 0;
    rec->unkE = 0;
    AnimalRecK12 *t = (AnimalRecK12 *)&rec->a;
    t->flag0 = 0;
    t->flag1 = 0;
    t->flag2 = 0;
    t->value = 0;
    t->k1.unk0 = 0;
    t->k1.flag2 = 0;
}


// 0x020ca050
void FarmAnimal_CowUpdate(FarmAnimalK1 *self, void *scene) {
    int hour;
    u8 r;
    u8 i;
    s32 x;
    s32 y;
    AnimalRec *rec = &FA_REC(self->id);
    if (rec->unkB_1) {
        return;
    }
    FaClock clock;
    if (Map_IsIndoors(FieldScene_GetEntity(scene, 0)->GetMap()) ? FALSE : TRUE) {
        FarmAnimal_CowTickOutdoors(self, scene);
    }
    MapObj *map = FarmAnimal_GetShownMap(self, scene);
    if (map == NULL) {
        return;
    }
    hour = GameClockObj()->GetTime() / 1500 % 24;
    x = self->x;
    y = self->y;
    u8 d = Entity_GetPosConst(self)->dir;
    s32 px = FieldScene_GetEntity(scene, 0)->x;
    s32 py = FieldScene_GetEntity(scene, 0)->y;
    s8 pdir = Entity_GetPosConst(FieldScene_GetEntity(scene, 0))->dir;
    if (self->unk82 == 1 && self->unk78 == 0) {
        switch (pdir) {
        case 0:
            if (y == py - 0x1100 && px - 0x800 <= x + 0x700 && px + 0x800 >= x - 0x700) {
                rec->unk4_0 = 3;
                self->unk78 = 1;
                self->unk76 = 0;
            }
            break;
        case 2:
            if (y == py + 0x1100 && px - 0x800 <= x + 0x700 && px + 0x800 >= x - 0x700) {
                rec->unk4_0 = 3;
                self->unk78 = 1;
                self->unk76 = 2;
            }
            break;
        case 1:
            if (x == px + 0x1000 && py - 0x800 <= y + 0x800 && py + 0x800 >= y - 0x800) {
                rec->unk4_0 = 3;
                self->unk78 = 1;
                self->unk76 = 1;
            }
            break;
        case 3:
            if (x == px - 0x1000 && py - 0x800 <= y + 0x800 && py + 0x800 >= y - 0x800) {
                rec->unk4_0 = 3;
                self->unk78 = 1;
                self->unk76 = 3;
            }
            break;
        }
    }
    switch (rec->unk4_0) {
    case 0: {
        if (self->timer == 0) {
            r = Rand_UpTo(99);
            int b;
            int k;
            u8 off = rec->unk0_8 == 2 ? 6 : 0;
            if (hour >= 6 && hour <= 20) {
                b = 0;
                Entity_SetDir(self, Rand_UpTo(3));
            } else {
                b = 12;
            }
            i = b + off;
            if (r < ((u8 *)s_Cow_GrownMoveOdds)[i]) {
                k = 0;
            } else if (r < ((u8 *)s_Cow_GrownMoveOdds)[i + 1]) {
                k = 1;
            } else if (r < ((u8 *)s_Cow_GrownMoveOdds)[i + 2]) {
                k = 1;
            } else if (r < ((u8 *)s_Cow_GrownMoveOdds)[i + 3]) {
                k = 2;
            } else if (r < ((u8 *)s_Cow_GrownMoveOdds)[i + 4]) {
                k = 3;
            } else if (r < ((u8 *)s_Cow_GrownMoveOdds)[i + 5]) {
                k = 4;
                if (hour < 6 || hour > 20) {
                    self->vfunc14(8, 100);
                }
            }
            Entity_SetAnimSet(self, k);
            self->timer = ((u16 *)s_Cow_GrownMoveMin)[i + k] + Rand_UpTo(((u16 *)s_Cow_GrownMoveMore)[i + k]);
            self->state = 0;
        }
        if (self->state < 0x20) {
            if (self->animSet == 1) {
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                    y -= 0x100;
                    break;
                case 1:
                    x += 0x100;
                    break;
                case 2:
                    y += 0x100;
                    break;
                case 3:
                    x -= 0x100;
                    break;
                }
            }
            FarmAnimal_CowResolveCollision(self, &x, &y, scene);
            self->state++;
        } else {
            self->timer--;
        }
        break;
    }
    case 1:
        if (self->timer == 0) {
            self->timer = 1;
            self->state = 0;
            Entity_SetAnimSet(self, 1);
            if (!self->unk7B) {
                Map_ChooseStepDirOtherAxis(map, x, y, px, py, &d, 0xb, 0x60, 0x10);
            } else {
                EntityPos *e = g_GameData->entityPos;
                EntityPos *p = e + 0xaf;
                Map_ChooseStepDirOtherAxis(map, x, y, p->x << 8, p->y << 8, &d, 0xb, 0x60, 0x10);
            }
            Entity_SetDir(self, d);
        }
        if (self->state < 0x10) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= 0x100;
                break;
            case 1:
                x += 0x100;
                break;
            case 2:
                y += 0x100;
                break;
            case 3:
                x -= 0x100;
                break;
            }
            FarmAnimal_CowResolveCollision(self, &x, &y, scene);
            self->state++;
        } else {
            self->timer--;
        }
        if (self->unk7E) {
            self->unk7E--;
        } else {
            self->timer = 0;
            self->state = 0;
            rec->unk4_0 = 0;
        }
        break;
    case 2:
        if (self->timer == 0) {
            if (self->unk88 == 0) {
                if (x - 0x800 <= px + 0x800 && x + 0x800 >= px - 0x800 && y - 0x800 <= py + 0x900 && y + 0x800 >= py - 0x900) {
                    self->unk7C = 0;
                }
                Map_ChooseStepDir(map, x, y, px, py, &d, 0xb, 0x60, 0x10);
            } else {
                s32 tx = self->unk84 << 8;
                s32 ty = self->unk86 << 8;
                if (x - 0x1000 <= tx && x + 0x1000 >= tx && y - 0x1000 <= ty && y + 0x1000 >= ty) {
                    self->unk7C = 0;
                }
                Map_ChooseStepDir(FarmAnimal_GetShownMap(self, scene), x, y, tx, ty, &d, 0xb, 0x10, 0xff);
            }
            self->timer = 1;
            self->state = 0;
            Entity_SetAnimSet(self, 1);
            Entity_SetDir(self, d);
        }
        if (self->state < 0x10) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= 0x100;
                break;
            case 1:
                x += 0x100;
                break;
            case 2:
                y += 0x100;
                break;
            case 3:
                x -= 0x100;
                break;
            }
            FarmAnimal_CowResolveCollision(self, &x, &y, scene);
            self->state++;
        } else {
            self->timer--;
        }
        if (self->unk7C) {
            self->unk7C--;
        } else {
            self->timer = 0;
            self->state = 0;
            rec->unk4_0 = 0;
        }
        break;
    case 3:
        self->vfunc18();
        if (!(*(u16 *)g_KeysHeld & 0xf0)) {
            self->unk78 = 0;
        } else if (*(u16 *)g_KeysPressed & 0x2fff) {
            self->unk78 = 0;
        }
        switch (g_GameData->entityPos[0].dir) {
        case 0:
            if (py - 0x1300 > y) {
                if (self->unk76 == 0) {
                    y += 0x100;
                }
                self->unk78 = 0;
            }
            break;
        case 2:
            if (py + 0x1300 < y) {
                if (self->unk76 == 2) {
                    y -= 0x100;
                }
                self->unk78 = 0;
            }
            break;
        case 1:
            if (px + 0x1200 < x) {
                if (self->unk76 == 1) {
                    x -= 0x100;
                }
                self->unk78 = 0;
            }
            break;
        case 3:
            if (px - 0x1200 > x) {
                if (self->unk76 == 3) {
                    x += 0x100;
                }
                self->unk78 = 0;
            }
            break;
        }
        if (self->unk78 == 1) {
            if (self->unk79 == 0) {
                self->unk79 = 1;
                self->timer = 0x3c;
                self->state = 0;
                Entity_SetDir(self, pdir);
                Entity_SetAnimSet(self, 1);
            }
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= 0x100;
                break;
            case 1:
                x += 0x100;
                break;
            case 2:
                y += 0x100;
                break;
            case 3:
                x -= 0x100;
                break;
            }
            FarmAnimal_CowResolveCollision(self, &x, &y, scene);
        } else {
            self->unk82 = 2;
            self->unk77 = 0;
            self->unk78 = 0;
            self->unk79 = 0;
            self->timer = 0x1e;
            self->state = 0;
            Entity_SetAnimSet(self, 0);
            rec->unk4_0 = 0;
        }
        break;
    case 4:
        if (self->timer == 0) {
            u8 r = Rand_UpTo(99);
            int b;
            int k;
            if (hour >= 6 && hour <= 20) {
                b = 0;
                Entity_SetDir(self, Rand_UpTo(3));
            } else {
                b = 8;
            }
            u8 i = b + (rec->unk0_8 == 2 ? 4 : 0);
            if (r < ((u8 *)s_Cow_CalfMoveOdds)[i]) {
                k = 0;
            } else if (r < ((u8 *)s_Cow_CalfMoveOdds)[i + 1]) {
                k = 1;
            } else if (r < ((u8 *)s_Cow_CalfMoveOdds)[i + 2]) {
                k = 2;
            } else if (r < ((u8 *)s_Cow_CalfMoveOdds)[i + 3]) {
                k = 3;
            }
            Entity_SetAnimSet(self, k);
            self->timer = ((u16 *)s_Cow_CalfMoveMin)[i + k] + Rand_UpTo(((u16 *)s_Cow_CalfMoveMore)[i + k]);
            self->state = 0;
        } else {
            self->timer--;
        }
        break;
    }
    if (x - 0x800 <= px + 0x700 && x + 0x800 >= px - 0x700 && y - 0x800 <= py + 0x800 && y + 0x800 >= py - 0x800) {
        return;
    }
    Entity_SetFinePos(self, x, y);
}

// 0x020cacb4
void FarmAnimal_CowAnimate(FarmAnimalK1 *self, void *scene) {
    s32 dy;
    AnimalRec *rec = &FA_REC(self->id);
    if (rec->unkB_1) {
        return;
    }
    MapObj *map = FarmAnimal_GetShownMap(self, scene);
    if (map == NULL) {
        return;
    }
    Entity_Animate(self, 0);
    MovingEntity_UpdateIcon(self);
    if (rec->unk4_0 != 3) {
        return;
    }
    u8 attr;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        dy = -0x1400;
        attr = Map_GetAttr(map, self->x >> 11, (self->y + dy) >> 11);
        break;
    case 2:
        dy = 0x800;
        attr = Map_GetAttr(map, self->x >> 11, (self->y + dy) >> 11);
        break;
    default:
        return;
    }
    if ((attr & 0xf0) != 0x10) {
        return;
    }
    s32 y = self->y;
    s32 x = self->x;
    MapWarp *w = Warp_Find(self->GetMap(), x, dy + y, NULL);
    if (w == NULL) {
        return;
    }
    int m = w->map;
    if (m != 1 && (m < 0x41 || m > 0x47)) {
        return;
    }
    if (m != 1 && ((FarmBuildingRec *)g_GameData->farmBuildings)[m - 0x41].type != 1) {
        return;
    }
    s32 nx = self->x;
    s32 ny = self->y;
    Warp_GetArrivalPos(w, &nx, &ny);
    if (m != 1) {
        ny -= 0x2000;
    } else {
        ny += 0x800;
    }
    Entity_SetFinePosMap(self, nx, ny, m);
    self->unk82 = 2;
    rec->unkE = 0;
    FarmAnimalAnim anim = FarmAnimal_CowGetAnim(self);
    if (self->onMainMap) {
        SpriteGfx_Release(g_SpriteGfxCache, 2, anim.anim, 1);
        ObjCharSlots_FreeOne(g_ObjCharSlotsMain, ((MapSpriteAnim *)&self->cellAnim)->tile);
        self->onMainMap = 0;
    }
    if (self->onSubMap) {
        SpriteGfx_Release(g_SpriteGfxCache, 2, anim.anim, 0);
        ObjCharSlots_FreeOne(g_ObjCharSlotsSub, ((MapSpriteAnim *)&self->cellAnim)->tile);
        self->onSubMap = 0;
    }
    MapObj *cur = FieldScene_GetMap(scene, 0);
    if (cur && cur->id == m) {
        Entity_LoadAnimalGfx(self, anim.anim, 0);
        Entity_SetDir(self, 2);
        Entity_SetAnimSet(self, 0);
        self->onSubMap = 1;
    }
    UiPos_SetShown((MapSprite *)&self->x, self->onSubMap);
}

// 0x020cafa0
void FarmAnimal_CowDraw(FarmAnimalK1 *self, MapObj *map) {
    if (FA_REC(self->id).unkB_1) {
        return;
    }
    Entity_Draw(self, map, MapSprite_GetBaseY((MapSprite *)&self->x), 3);
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY((MapSprite *)self->unk40), 3);
}


// 0x020cb018
int MapSprite_GetBaseY(MapSprite *sprite) {
    return (u16)((sprite->y + sprite->height) >> 8);
}


// 0x020cb030
void FarmAnimal_CowTickOutdoors(FarmAnimalK1 *self, void *scene) {
    if (self->GetMap() != 1) {
        return;
    }
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc84((u16)(obj.Data()->vfunc80() + 1));
    u32 t = obj.Data()->vfunc80();
    if (t % 4500 == 0 && Weather_GetToday()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (obj.Data()->vfunc10() == 0) {
            obj.Data()->vfunc70(1);
        }
    }
    if (t == 6000 && Field_GrazeGrass(self->x, self->y)) {
        obj.Data()->vfunc74(1);
    }
    if (t == 7500 && !Weather_GetToday()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (obj.Data()->vfunc10() == 1 && Rand_Chance(30)) {
            obj.Data()->vfunc70(0);
        }
    }
    AnimalRef_Destroy(&obj);
}


// 0x020cb25c
void FarmAnimal_CowNewDay(FarmAnimalK1 *self, void *scene) {
    self->onSubMap = 0;
    self->onMainMap = 0;
    self->unk82 = 0;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfunc84(0);
    obj.Data()->vfunc78(FALSE);
    obj.Data()->vfunc94(FALSE);
    obj.Data()->vfunc9C(FALSE);
    obj.Data()->vfuncA4(FALSE);
    int age = obj.Data()->vfuncA8();
    int p = 0;
    if (age > 0x2d0) {
        p = 0x5a;
    } else if (age > 0x294) {
        p = 0x1e;
    } else if (age > 0x258) {
        p = 5;
    }
    if (Rand_Chance(p)) {
        obj.Data()->vfunc70(4);
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc10() == 5) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfuncAC(obj.Data()->vfuncA8() + 1);
    obj.Data()->vfuncA8();
    if (!obj.Data()->vfunc88()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 2);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    }
    obj.Data()->vfunc8C(FALSE);
    if (obj.Data()->vfunc44()) {
        obj.Data()->vfuncB0();
        if (obj.Data()->vfunc10() == 1 && Rand_Chance(50)) {
            obj.Data()->vfunc70(0);
            obj.Data()->vfuncB8(0);
        }
        obj.Data()->vfunc74(FALSE);
    } else if (obj.Data()->vfunc10() == 0 && Rand_Chance(50)) {
        obj.Data()->vfunc70(1);
        obj.Data()->vfuncB8(obj.Data()->vfuncB4() + 1);
        obj.Data()->vfuncB4();
    }
    if (obj.Data()->vfunc14()) {
        Entity_SetPixelPos(self, 0x20, 0x7c);
        Entity_SetMap(self, Barn_FindByAnimal(self->id));
        if (obj.Data()->vfunc10() != 2) {
            obj.Data()->vfuncC8(obj.Data()->vfuncC4() + 1);
            obj.Data()->vfuncC4();
        }
    }
    if (obj.Data()->vfunc10() == 0) {
        obj.Data()->vfuncB8(0);
        obj.Data()->vfuncC0(0);
    } else if (obj.Data()->vfunc10() == 1) {
        if (Rand_Chance(((u8 *)s_Cow_FallsIllChance)[obj.Data()->vfuncB4()])) {
            obj.Data()->vfunc70(2);
            obj.Data()->vfuncB8(0);
        }
        obj.Data()->vfuncB8(obj.Data()->vfuncB4() + 1);
        obj.Data()->vfuncB4();
    } else if (obj.Data()->vfunc10() == 2) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 4);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (Rand_Chance(((u8 *)s_Cow_DiesIllChance)[obj.Data()->vfuncBC()])) {
            obj.Data()->vfunc70(3);
            obj.Data()->vfuncC0(0);
        }
        obj.Data()->vfuncC0(obj.Data()->vfuncBC() + 1);
        obj.Data()->vfuncBC();
    }
    MapObj *map = FieldScene_GetMap(scene, 0);
    if (map) {
        self->vfunc20(map, 0, scene);
    }
    AnimalRef_Destroy(&obj);
}

// 0x020cb7f0
void FarmAnimal_CowLoadGfx(FarmAnimalK1 *self, MapObj *map, int mainScreen) {
    AnimalObj obj2;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int r = obj.Data()->vfunc104();
    AnimalRef_Destroy(&obj);
    if (r) {
        return;
    }
    FarmAnimalAnim anim = FarmAnimal_CowGetAnim(self);
    if (map->id == self->GetMap()) {
        if (mainScreen) {
            if (!self->onSubMap) {
                Entity_LoadAnimalGfx(self, anim.anim, mainScreen);
            } else {
                SpriteGfx_ReuseAnimal(anim.anim, (MapSpriteAnim *)&self->cellAnim, mainScreen);
            }
            self->onMainMap = 1;
        } else {
            if (!self->onMainMap) {
                Entity_LoadAnimalGfx(self, anim.anim, mainScreen);
            } else {
                SpriteGfx_ReuseAnimal(anim.anim, (MapSpriteAnim *)&self->cellAnim, mainScreen);
            }
            self->onSubMap = 1;
        }
        Entity_SetDir(self, Entity_GetPosConst(self)->dir);
        self->unk1D = anim.prio;
        Entity_SetAnimSet(self, 0);
    } else {
        if (mainScreen) {
            self->onMainMap = 0;
        } else {
            self->onSubMap = 0;
        }
    }
    UiPos_SetShown((MapSprite *)&self->x, self->onMainMap || self->onSubMap);
    self->vfunc18();
    self->state = 0;
    self->timer = 0;
    self->unk76 = 0;
    self->unk77 = 0;
    self->unk78 = 0;
    self->unk79 = 0;
    self->unk7B = 0;
    self->unk7C = 0;
    self->unk7E = 0;
    self->unk80 = 0;
    self->unk81 = 0;
    AnimalRef_Init(&obj2, self->id);
    obj2.Data()->vfuncD0(obj2.Data()->vfunc14() ? 4 : 0);
    AnimalRef_Destroy(&obj2);
}

// 0x020cb9e4
void FarmAnimal_CowResolveCollision(FarmAnimalK1 *self, s32 *px, s32 *py, void *scene) {
    MapObj *map = FarmAnimal_GetShownMap(self, scene);
    if (map == NULL) {
        return;
    }
    if (*px == self->x && *py == self->y) {
        return;
    }
    int x = *px >> 8;
    int y = *py >> 8;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        y -= 8;
        break;
    case 1:
        x += 7;
        break;
    case 2:
        y += 6;
        break;
    case 3:
        x -= 7;
        break;
    }
    int tx = x >> 3;
    int ty = y >> 3;
    int t;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
    case 2:
        t = (x - 7) >> 3;
        if ((u8)(Map_GetAttr(map, t, ty) & 0xb)) {
            *px += 0x100;
            if (*px > (((t + 1) << 3) + 7) << 8) {
                *px = (((t + 1) << 3) + 7) << 8;
            }
        }
        t = (x + 7) >> 3;
        if ((u8)(Map_GetAttr(map, t, ty) & 0xb)) {
            *px -= 0x100;
            if (*px < ((t << 3) - 8) << 8) {
                *px = ((t << 3) - 8) << 8;
            }
        }
        break;
    case 1:
    case 3:
        t = (y - 8) >> 3;
        if ((u8)(Map_GetAttr(map, tx, t) & 0xb)) {
            *py += 0x100;
            if (*py > (((t + 1) << 3) + 8) << 8) {
                *py = (((t + 1) << 3) + 8) << 8;
            }
        }
        t = (y + 6) >> 3;
        if ((u8)(Map_GetAttr(map, tx, t) & 0xb)) {
            *py -= 0x100;
            if (*py < ((t << 3) - 7) << 8) {
                *py = ((t << 3) - 7) << 8;
            }
        }
        break;
    }
    int a = Map_GetAttr(map, tx, ty);
    if (!(a & 0xb)) {
        a &= 0xf0;
        if (a != 0x60 && a != 0x10) {
            return;
        }
    }
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        *py = (((ty + 1) << 3) + 8) << 8;
        break;
    case 1:
        *px = ((tx << 3) - 8) << 8;
        break;
    case 2:
        *py = ((ty << 3) - 7) << 8;
        break;
    case 3:
        *px = (((tx + 1) << 3) + 7) << 8;
        break;
    }
}

// 0x020cbc64
void FarmAnimal_CowPet(FarmAnimalK1 *self, void *scene) {
    Entity_SetDir(self, (g_GameData->entityPos[0].dir + 2) & 3);
    Entity_SetAnimSet(self, 0);
    self->timer = 0x3c;
    self->state = 0;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (!obj.Data()->vfunc88()) {
        if (obj.Data()->vfunc10() == 0) {
            self->vfunc14(1, 0x3c);
        } else if (obj.Data()->vfunc10() == 1) {
            self->vfunc14(6, 0x3c);
        } else if (obj.Data()->vfunc10() == 2) {
            self->vfunc14(7, 0x3c);
        }
        obj.Data()->vfunc8C(TRUE);
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        GameVar_Add(0xb4, 1);
        int total = GameVar_Get(0xb4) + GameVar_Get(0xb6);
        if (total >= 50 && !GetEventFlag(0x6d)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6d, 0, 0, 0, 0, 0, 0, 0);
            AnimalRef_Destroy(&obj);
            return;
        }
        if (total >= 350 && !GetEventFlag(0x6e)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6e, 0, 0, 0, 0, 0, 0, 0);
            AnimalRef_Destroy(&obj);
            return;
        }
        if (total >= 900 && !GetEventFlag(0x6f)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6f, 0, 0, 0, 0, 0, 0, 0);
            AnimalRef_Destroy(&obj);
            return;
        }
    } else if (obj.Data()->vfunc10() == 2) {
        self->vfunc14(7, 0x3c);
    }
    ScriptMgr_RunScript((u8 *)scene + 8, 0x1aa, 0, 0, 0, 0, 0, 0, 0);
    Sound_PlaySeq(0xac, 2);
    AnimalRef_Destroy(&obj);
}

// 0x020cbf64
void FarmAnimal_CowSkipNight(FarmAnimalK1 *self, void *scene) {
    AnimalObj obj;
    AnimalObj tmp;
    AnimalRef_Init(&tmp, self->id);
    int r = tmp.Data()->vfunc104();
    AnimalRef_Destroy(&tmp);
    if (r) {
        return;
    }
    if (self->GetMap() != 1) {
        return;
    }
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc84((u16)obj.Data()->vfunc80());
    int n = (u32)obj.Data()->vfunc80() / 1500;
    s8 hour = GameClockObj()->GetTime() / 1500 % 24;
    do {
        n++;
        if (n % 3 == 0 && Weather_GetToday()) {
            obj.Data()->vfunc28(obj.Data()->vfunc24() - 1);
            obj.Data()->vfunc24();
            StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
            if (obj.Data()->vfunc10() == 0) {
                obj.Data()->vfunc70(1);
            }
        }
        if (n == 4 && Field_GrazeGrass(self->x, self->y)) {
            obj.Data()->vfunc74(1);
        }
        if (n == 5 && !Weather_GetToday()) {
            obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
            obj.Data()->vfunc24();
            StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
            if (obj.Data()->vfunc10() == 1 && Rand_Chance(30)) {
                obj.Data()->vfunc70(0);
            }
        }
        hour++;
        if (hour == 24) {
            hour = 0;
        }
    } while (hour != 6);
    AnimalRef_Destroy(&obj);
}

// 0x020cc21c
void FarmAnimal_CowHoldStill(FarmAnimalK1 *self) {
    Entity_SetAnimSet(self, 0);
    self->state = 0;
    self->timer = 0x78;
}


// 0x020cc240
BOOL FarmAnimal_CowCanMilk(FarmAnimalK1 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc0C()) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    if (obj.Data()->vfunc10()) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    if (obj.Data()->vfunc14()) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    if (obj.Data()->vfunc90()) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    Entity_SetAnimSet(self, 0);
    self->state = 0;
    self->timer = 0x78;
    AnimalRef_Destroy(&obj);
    return TRUE;
}


// 0x020cc338
BOOL FarmAnimal_CowCanShear(FarmAnimalK1 *self) {
    return FALSE;
}


// 0x020cc340
BOOL FarmAnimal_CowCanBrush(FarmAnimalK1 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc10() == 2) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    if (obj.Data()->vfuncA0()) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    Entity_SetAnimSet(self, 0);
    self->state = 0;
    self->timer = 0x78;
    AnimalRef_Destroy(&obj);
    return TRUE;
}


// 0x020cc3e0
BOOL FarmAnimal_CowCanPickUp(FarmAnimalK1 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc10() == 2) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    if (obj.Data()->vfunc40()) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    Entity_SetAnimSet(self, 0);
    self->state = 0;
    self->timer = 0x78;
    AnimalRef_Destroy(&obj);
    return TRUE;
}


// 0x020cc480
void FarmAnimal_CowMakePregnant(FarmAnimalK1 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfuncD0(4);
    obj.Data()->vfunc18(1);
    obj.Data()->vfuncC8(0);
    FarmAnimalAnim a = FarmAnimal_CowGetAnim(self);
    Entity_LoadAnimalGfx(self, a.anim, 1);
    self->unk1D = a.prio;
    AnimalRef_Destroy(&obj);
}


// 0x020cc520
void FarmAnimal_CowCure(FarmAnimalK1 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc70(0);
    obj.Data()->vfuncB8(0);
    obj.Data()->vfuncC0(0);
    StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    AnimalRef_Destroy(&obj);
}


// 0x020cc5a4
void FarmAnimal_CowMilk(FarmAnimalK1 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc94(1);
    AnimalRef_Destroy(&obj);
}


// 0x020cc5dc
void FarmAnimal_CowNop58(FarmAnimalK1 *self) {
}


// 0x020cc5e0
void FarmAnimal_CowBrush(FarmAnimalK1 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfuncA4(1);
    obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
    obj.Data()->vfunc24();
    StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    if (Rand_Chance(30) && obj.Data()->vfunc10() == 1) {
        obj.Data()->vfunc70(0);
    }
    AnimalRef_Destroy(&obj);
}


// 0x020cc6b0
void FarmAnimal_CowSetCare1(FarmAnimalK1 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc78(1);
    AnimalRef_Destroy(&obj);
}


// 0x020cc6e8
void FarmAnimal_CowBump(FarmAnimalK1 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    EntityPos *player = &g_GameData->entityPos[0];
    if (obj.Data()->vfunc14()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (self->unk83 == 1) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if ((*(u16 *)g_KeysPressed & 2) || (*(u16 *)g_KeysHeld & 2)) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (self->unk82 == 1) {
        self->unk77 = 5;
    }
    if (self->unk78 == 1) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (self->unk77 >= 5) {
        self->unk82 = 1;
        self->unk78 = 1;
        self->unk76 = player->dir;
        obj.Data()->vfuncD0(3);
    } else {
        s32 px = player->x;
        s32 py = player->y;
        int dir = player->dir;
        s32 x = self->x;
        s32 y = self->y;
        px <<= 8;
        py <<= 8;
        switch (dir) {
        case 0:
            if (py - 0x1300 <= y && px - 0x800 <= x + 0x700 && px + 0x800 >= x - 0x700) {
                self->unk77++;
            }
            break;
        case 2:
            if (py + 0x1300 >= y && px - 0x800 <= x + 0x700 && px + 0x800 >= x - 0x700) {
                self->unk77++;
            }
            break;
        case 1:
            if (px + 0x1200 >= x && py - 0x800 <= y + 0x800 && py + 0x800 >= y - 0x800) {
                self->unk77++;
            }
            break;
        case 3:
            if (px - 0x1200 <= x && py - 0x800 <= y + 0x800 && py + 0x800 >= y - 0x800) {
                self->unk77++;
            }
            break;
        }
        if (self->unk77 != 0) {
            Entity_SetAnimSet(self, 0);
        }
    }
    AnimalRef_Destroy(&obj);
}


// 0x020cc940
void FarmAnimal_CowHearBell(FarmAnimalK1 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc14()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc10() != 0) {
        if (obj.Data()->vfunc10() == 1) {
            if (Rand_Chance(30)) {
                AnimalRef_Destroy(&obj);
                return;
            }
        } else if (obj.Data()->vfunc10() == 2) {
            if (Rand_Chance(70)) {
                AnimalRef_Destroy(&obj);
                return;
            }
        } else {
            AnimalRef_Destroy(&obj);
            return;
        }
    }
    EntityPos *pl = g_GameData->entityPos;
    if (pl->map != self->GetMap()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    int tx = pl->x;
    int ty = pl->y;
    int x = self->GetPixelX();
    int y = self->GetPixelY();
    int r;
    if (obj.Data()->vfunc24() > 800) {
        r = 0x1e8;
    } else if (obj.Data()->vfunc24() > 600) {
        r = 0xf8;
    } else if (obj.Data()->vfunc24() > 400) {
        r = 0xa8;
    } else if (obj.Data()->vfunc24() > 200) {
        r = 0x68;
    } else {
        r = 0x38;
    }
    if (!(x - r <= tx && x + r >= tx && y - r <= ty && y + r >= ty)) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfuncCC() != 2) {
        self->vfunc14(2, 0x3c);
    }
    obj.Data()->vfuncD0(2);
    self->unk88 = 0;
    self->timer = 0;
    self->unk7C = Rand_UpTo(300) + (obj.Data()->vfunc24() > 800 ? 1500 : obj.Data()->vfunc24() > 600 ? 1200 : obj.Data()->vfunc24() > 400 ? 900 : obj.Data()->vfunc24() > 200 ? 600 : 300);
    if (!obj.Data()->vfunc98()) {
        obj.Data()->vfunc9C(TRUE);
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    }
    AnimalRef_Destroy(&obj);
}

// 0x020cccf0
void FarmAnimal_CowHearBellAt(FarmAnimalK1 *self, void *scene, int tx, int ty, int map) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc14()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc10() != 0) {
        if (obj.Data()->vfunc10() == 1) {
            if (Rand_Chance(30)) {
                AnimalRef_Destroy(&obj);
                return;
            }
        } else if (obj.Data()->vfunc10() == 2) {
            if (Rand_Chance(70)) {
                AnimalRef_Destroy(&obj);
                return;
            }
        } else {
            AnimalRef_Destroy(&obj);
            return;
        }
    }
    if (map != self->GetMap()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    int x = self->GetPixelX();
    int y = self->GetPixelY();
    int r;
    if (obj.Data()->vfunc24() > 800) {
        r = 0x1e8;
    } else if (obj.Data()->vfunc24() > 600) {
        r = 0xf8;
    } else if (obj.Data()->vfunc24() > 400) {
        r = 0xa8;
    } else if (obj.Data()->vfunc24() > 200) {
        r = 0x68;
    } else {
        r = 0x38;
    }
    if (!(x - r <= tx && x + r >= tx && y - r <= ty && y + r >= ty)) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfuncCC() != 2) {
        self->vfunc14(2, 0x3c);
    }
    obj.Data()->vfuncD0(2);
    self->unk84 = tx;
    self->unk86 = ty;
    self->unk88 = 1;
    self->timer = 0;
    self->unk7C = Rand_UpTo(300) + (obj.Data()->vfunc24() > 800 ? 1500 : obj.Data()->vfunc24() > 600 ? 1200 : obj.Data()->vfunc24() > 400 ? 900 : obj.Data()->vfunc24() > 200 ? 600 : 300);
    if (!obj.Data()->vfunc98()) {
        obj.Data()->vfunc9C(TRUE);
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    }
    AnimalRef_Destroy(&obj);
}

// 0x020cd098
void FarmAnimal_CowHitByTool(FarmAnimalK1 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    EntityPos *pl = g_GameData->entityPos;
    int px = pl->x;
    int py = pl->y;
    int tx = self->GetPixelX();
    int ty = self->GetPixelY();
    switch (pl->dir) {
    case 0:
        if (!(px - 8 <= tx && px + 8 >= tx && py - 0x18 <= ty && py >= ty)) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 1:
        if (!(px <= tx && px + 0x18 >= tx && py + 8 >= ty && py - 8 <= ty)) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 2:
        if (!(px - 8 <= tx && px + 8 >= tx && py <= ty && py + 0x18 >= ty)) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 3:
        if (!(px - 0x18 <= tx && px >= tx && py + 8 >= ty && py - 8 <= ty)) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    }
    if (!obj.Data()->vfunc14()) {
        obj.Data()->vfuncD0(1);
    }
    if (obj.Data()->vfunc10() == 0) {
        obj.Data()->vfunc70(1);
    }
    obj.Data()->vfunc28(obj.Data()->vfunc24() - 0x28);
    obj.Data()->vfunc24();
    StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    self->vfunc14(0, 0x3c);
    Entity_SetAnimSet(self, 0);
    Sound_PlaySeq(0xad, 2);
    self->timer = 0x3c;
    self->state = 0x10;
    self->unk7B = 0;
    self->unk7E = 600;
    AnimalRef_Destroy(&obj);
}

// 0x020cd354
void FarmAnimal_CowAttacked(FarmAnimalK1 *self) {
    AnimalRec *rec = &g_GameData->animals[self->id - 0x37];
    rec->unk4_0 = 1;
    if (rec->unk0_8 == 0) {
        rec->unk0_8 = 1;
    }
    self->vfunc14(0, 0x3c);
    Entity_SetAnimSet(self, 0);
    self->timer = 0x3c;
    self->state = 0x10;
    self->unk7B = 1;
    self->unk7E = 600;
}


// 0x020cd3f4
void FarmAnimal_CowSendTo(FarmAnimalK1 *self, int a, int b) {
    AnimalObj obj;
    int t;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfuncD0(2);
    self->timer = 0;
    if (obj.Data()->vfunc24() > 800) {
        t = 1500;
    } else if (obj.Data()->vfunc24() > 600) {
        t = 1200;
    } else if (obj.Data()->vfunc24() > 400) {
        t = 900;
    } else if (obj.Data()->vfunc24() > 200) {
        t = 600;
    } else {
        t = 300;
    }
    int r = Rand_UpTo(300);
    self->unk7C = r + t;
    self->unk84 = a;
    self->unk86 = b;
    self->unk88 = 1;
    AnimalRef_Destroy(&obj);
}


// 0x020cd4fc
void FarmAnimal_CowSelect(FarmAnimalK1 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int r = obj.Data()->vfunc104();
    AnimalRef_Destroy(&obj);
    if (r != 0) {
        return;
    }
    self->vfunc14(2, 0x3c);
    Entity_SetAnimSet(self, 0);
    self->timer = 0x3c;
    self->state = 0x10;
}


// 0x020cd578
FarmAnimalAnim FarmAnimal_CowGetAnim(FarmAnimalK1 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int a = 1;
    int p = 2;
    switch (obj.Data()->vfunc0C()) {
    case 0:
        a = 2;
        p = 3;
        break;
    case 2:
        a = 0;
        p = 1;
        break;
    case 3:
        a = 3;
        p = 3;
        break;
    }
    FarmAnimalAnim r;
    r.anim = a + (obj.Data()->vfunc48() << 2);
    r.prio = p;
    AnimalRef_Destroy(&obj);
    return r;
}

// 0x020cd610
FarmAnimalK2 *FarmAnimal_SheepInit(FarmAnimalK2 *self, int id) {
    MovingEntity_Init(self, id);
    *(void **)self = vtbl_FarmAnimal;
    self->kind = 2;
    *(void **)self = vtbl_FarmAnimalSheep;
    self->state = 0;
    self->timer = 0;
    self->unk76 = 0;
    self->unk77 = 0;
    self->unk78 = 0;
    self->unk79 = 0;
    self->unk7B = 0;
    self->unk7C = 0;
    self->unk7E = 0;
    self->unk80 = 0;
    self->unk81 = 0;
    self->unk82 = 0;
    self->unk83 = 0;
    Entity_SetAnimSetDir(self, 0, 2);
    Entity_ClearPosFlags(self, 1);
    Entity_SetObjPriority(self, 3);
    self->unk4C = 1;
    Entity_SetPixelPosMap(self, self->GetPixelX(), self->GetPixelY(), self->GetMap());
    return self;
}


// 0x020cd710
void FarmAnimal_SheepResetRecord(FarmAnimalK2 *self) {
    AnimalRec *rec = &g_GameData->animals[self->id - 0x37];
    rec->kind = 2;
    rec->growthDays = 0;
    rec->unk0_8 = 0;
    rec->unk0_11 = 0;
    rec->unk0_21 = 0;
    rec->unk0_31 = 0;
    rec->unk6_0 = 0;
    rec->unk6_1 = 0;
    rec->unk6_2 = 0;
    rec->birthDay = 0;
    rec->unk4_0 = 0;
    rec->unk4_3 = 0;
    rec->unk4_6 = 0;
    rec->productVariant = 0;
    rec->listStats[0] = 0;
    rec->listStats[1] = 0;
    rec->listStats[2] = 0;
    rec->listStats[3] = 0;
    rec->unkB_1 = 0;
    rec->unkE = 0;
    AnimalRecK12 *t = (AnimalRecK12 *)&rec->a;
    t->flag0 = 0;
    t->flag1 = 0;
    t->flag2 = 0;
    t->value = 0;
    t->k2.mask = 0;
    t->counters[0].lo = 0;
    t->counters[0].hi = 0;
    t->counters[1].lo = 0;
    t->counters[1].hi = 0;
    t->counters[2].lo = 0;
    t->counters[2].hi = 0;
}

/* K2 update [NE]: case 0's `u8 i` declared at function scope between rec and px (numbered between them,
   keeps px/py's degree up: regalloc.md [NE]); `s8 pdir` for the case-3 reload schedule. */
// 0x020cd85c
void FarmAnimal_SheepUpdate(FarmAnimalK2 *self, void *scene) {
    int hour;
    s32 x;
    s32 y;
    AnimalRec *rec = &FA_REC(self->id);
    u8 i;
    if (rec->unkB_1) {
        return;
    }
    FaClock clock;
    if (Map_IsIndoors(FieldScene_GetEntity(scene, 0)->GetMap()) ? FALSE : TRUE) {
        FarmAnimal_SheepTickOutdoors(self, scene);
    }
    if (FarmAnimal_GetShownMap(self, scene) == NULL) {
        return;
    }
    hour = GameClockObj()->GetTime() / 1500 % 24;
    x = self->x;
    y = self->y;
    u8 d = Entity_GetPosConst(self)->dir;
    s32 px = FieldScene_GetEntity(scene, 0)->x;
    s32 py = FieldScene_GetEntity(scene, 0)->y;
    s8 pdir = Entity_GetPosConst(FieldScene_GetEntity(scene, 0))->dir;
    if (self->unk82 == 1 && self->unk78 == 0) {
        switch (pdir) {
        case 0:
            if (y == py - 0x1100 && px - 0x800 <= x + 0x700 && px + 0x800 >= x - 0x700) {
                rec->unk4_0 = 3;
                self->unk78 = 1;
                self->unk76 = 0;
            }
            break;
        case 2:
            if (y == py + 0x1100 && px - 0x800 <= x + 0x700 && px + 0x800 >= x - 0x700) {
                rec->unk4_0 = 3;
                self->unk78 = 1;
                self->unk76 = 2;
            }
            break;
        case 1:
            if (x == px + 0x1000 && py - 0x800 <= y + 0x800 && py + 0x800 >= y - 0x800) {
                rec->unk4_0 = 3;
                self->unk78 = 1;
                self->unk76 = 1;
            }
            break;
        case 3:
            if (x == px - 0x1000 && py - 0x800 <= y + 0x800 && py + 0x800 >= y - 0x800) {
                rec->unk4_0 = 3;
                self->unk78 = 1;
                self->unk76 = 3;
            }
            break;
        }
    }
    switch (rec->unk4_0) {
    case 0: {
        if (self->timer == 0) {
            u8 r = Rand_UpTo(99);
            int b;
            int k;
            if (hour >= 6 && hour <= 20) {
                b = 0;
                Entity_SetDir(self, Rand_UpTo(3));
            } else {
                b = 12;
            }
            i = b + (rec->unk0_8 == 2 ? 6 : 0);
            if (r < ((u8 *)s_Sheep_GrownMoveOdds)[i]) {
                k = 0;
            } else if (r < ((u8 *)s_Sheep_GrownMoveOdds)[i + 1]) {
                k = 1;
            } else if (r < ((u8 *)s_Sheep_GrownMoveOdds)[i + 2]) {
                k = 1;
            } else if (r < ((u8 *)s_Sheep_GrownMoveOdds)[i + 3]) {
                k = 2;
            } else if (r < ((u8 *)s_Sheep_GrownMoveOdds)[i + 4]) {
                k = 3;
            } else if (r < ((u8 *)s_Sheep_GrownMoveOdds)[i + 5]) {
                k = 4;
                if (hour < 6 || hour > 20) {
                    self->vfunc14(8, 100);
                }
            }
            Entity_SetAnimSet(self, k);
            self->timer = ((u16 *)s_Sheep_GrownMoveMin)[i + k] + Rand_UpTo(((u16 *)s_Sheep_GrownMoveMore)[i + k]);
            self->state = 0;
        }
        if (self->state < 0x20) {
            if (self->animSet == 1) {
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                    y -= 0x100;
                    break;
                case 1:
                    x += 0x100;
                    break;
                case 2:
                    y += 0x100;
                    break;
                case 3:
                    x -= 0x100;
                    break;
                }
            }
            FarmAnimal_SheepResolveCollision(self, &x, &y, scene);
            self->state++;
        } else {
            self->timer--;
        }
        break;
    }
    case 1:
        if (self->timer == 0) {
            self->timer = 1;
            self->state = 0;
            Entity_SetAnimSet(self, 1);
            if (!self->unk7B) {
                Map_ChooseStepDirOtherAxis(FarmAnimal_GetShownMap(self, scene), x, y, px, py, &d, 0xb, 0x60, 0x10);
            } else {
                EntityPos *e = g_GameData->entityPos;
                EntityPos *p = e + 0xaf;
                Map_ChooseStepDirOtherAxis(FarmAnimal_GetShownMap(self, scene), x, y, p->x << 8, p->y << 8, &d, 0xb, 0x60, 0x10);
            }
            Entity_SetDir(self, d);
        }
        if (self->state < 0x10) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= 0x100;
                break;
            case 1:
                x += 0x100;
                break;
            case 2:
                y += 0x100;
                break;
            case 3:
                x -= 0x100;
                break;
            }
            FarmAnimal_SheepResolveCollision(self, &x, &y, scene);
            self->state++;
        } else {
            self->timer--;
        }
        if (self->unk7E) {
            self->unk7E--;
        } else {
            self->timer = 0;
            self->state = 0;
            rec->unk4_0 = 0;
        }
        break;
    case 2:
        if (self->timer == 0) {
            if (self->unk88 == 0) {
                if (x - 0x800 <= px + 0x800 && x + 0x800 >= px - 0x800 && y - 0x800 <= py + 0x900 && y + 0x800 >= py - 0x900) {
                    self->unk7C = 0;
                }
                Map_ChooseStepDir(FarmAnimal_GetShownMap(self, scene), x, y, px, py, &d, 0xb, 0x60, 0x10);
            } else {
                s32 tx = self->unk84 << 8;
                s32 ty = self->unk86 << 8;
                if (x - 0x1000 <= tx && x + 0x1000 >= tx && y - 0x1000 <= ty && y + 0x1000 >= ty) {
                    self->unk7C = 0;
                }
                Map_ChooseStepDir(FarmAnimal_GetShownMap(self, scene), x, y, tx, ty, &d, 0xb, 0x10, 0xff);
            }
            self->timer = 1;
            self->state = 0;
            Entity_SetAnimSet(self, 1);
            Entity_SetDir(self, d);
        }
        if (self->state < 0x10) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= 0x100;
                break;
            case 1:
                x += 0x100;
                break;
            case 2:
                y += 0x100;
                break;
            case 3:
                x -= 0x100;
                break;
            }
            FarmAnimal_SheepResolveCollision(self, &x, &y, scene);
            self->state++;
        } else {
            self->timer--;
        }
        if (self->unk7C) {
            self->unk7C--;
        } else {
            self->timer = 0;
            self->state = 0;
            rec->unk4_0 = 0;
        }
        break;
    case 3:
        self->vfunc18();
        if (!(*(u16 *)g_KeysHeld & 0xf0)) {
            self->unk78 = 0;
        } else if (*(u16 *)g_KeysPressed & 0x2fff) {
            self->unk78 = 0;
        }
        switch (g_GameData->entityPos[0].dir) {
        case 0:
            if (py - 0x1300 > y) {
                if (self->unk76 == 0) {
                    y += 0x100;
                }
                self->unk78 = 0;
            }
            break;
        case 2:
            if (py + 0x1300 < y) {
                if (self->unk76 == 2) {
                    y -= 0x100;
                }
                self->unk78 = 0;
            }
            break;
        case 1:
            if (px + 0x1200 < x) {
                if (self->unk76 == 1) {
                    x -= 0x100;
                }
                self->unk78 = 0;
            }
            break;
        case 3:
            if (px - 0x1200 > x) {
                if (self->unk76 == 3) {
                    x += 0x100;
                }
                self->unk78 = 0;
            }
            break;
        }
        if (self->unk78 == 1) {
            if (self->unk79 == 0) {
                self->unk79 = 1;
                self->timer = 0x3c;
                self->state = 0;
                Entity_SetDir(self, pdir);
                Entity_SetAnimSet(self, 1);
            }
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= 0x100;
                break;
            case 1:
                x += 0x100;
                break;
            case 2:
                y += 0x100;
                break;
            case 3:
                x -= 0x100;
                break;
            }
            FarmAnimal_SheepResolveCollision(self, &x, &y, scene);
        } else {
            self->unk82 = 2;
            self->unk77 = 0;
            self->unk78 = 0;
            self->unk79 = 0;
            self->timer = 0x1e;
            self->state = 0;
            Entity_SetAnimSet(self, 0);
            rec->unk4_0 = 0;
        }
        break;
    case 4:
        if (self->timer == 0) {
            u8 r = Rand_UpTo(99);
            int b;
            int k;
            if (hour >= 6 && hour <= 20) {
                b = 0;
                Entity_SetDir(self, Rand_UpTo(3));
            } else {
                b = 8;
            }
            u8 i = b + (rec->unk0_8 == 2 ? 4 : 0);
            if (r < ((u8 *)s_Sheep_LambMoveOdds)[i]) {
                k = 0;
            } else if (r < ((u8 *)s_Sheep_LambMoveOdds)[i + 1]) {
                k = 1;
            } else if (r < ((u8 *)s_Sheep_LambMoveOdds)[i + 2]) {
                k = 2;
            } else if (r < ((u8 *)s_Sheep_LambMoveOdds)[i + 3]) {
                k = 3;
            }
            Entity_SetAnimSet(self, k);
            self->timer = ((u16 *)s_Sheep_LambMoveMin)[i + k] + Rand_UpTo(((u16 *)s_Sheep_LambMoveMore)[i + k]);
            self->state = 0;
        }
        if (self->state < 0x20) {
            self->state++;
        } else {
            self->timer--;
        }
        break;
    }
    if (x - 0x800 <= px + 0x700 && x + 0x800 >= px - 0x700 && y - 0x800 <= py + 0x800 && y + 0x800 >= py - 0x800) {
        return;
    }
    Entity_SetFinePos(self, x, y);
}

// 0x020ce4ec
void FarmAnimal_SheepAnimate(FarmAnimalK2 *self, void *scene) {
    s32 dy;
    AnimalRec *rec = &FA_REC(self->id);
    if (rec->unkB_1) {
        return;
    }
    MapObj *map = FarmAnimal_GetShownMap(self, scene);
    if (map == NULL) {
        return;
    }
    Entity_Animate(self, 0);
    MovingEntity_UpdateIcon(self);
    if (rec->unk4_0 != 3) {
        return;
    }
    u8 attr;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        dy = -0x1400;
        attr = Map_GetAttr(map, self->x >> 11, (self->y + dy) >> 11);
        break;
    case 2:
        dy = 0x800;
        attr = Map_GetAttr(map, self->x >> 11, (self->y + dy) >> 11);
        break;
    default:
        return;
    }
    if ((attr & 0xf0) != 0x10) {
        return;
    }
    s32 y = self->y;
    s32 x = self->x;
    MapWarp *w = Warp_Find(self->GetMap(), x, dy + y, NULL);
    if (w == NULL) {
        return;
    }
    int m = w->map;
    if (m != 1 && (m < 0x41 || m > 0x47)) {
        return;
    }
    if (m != 1 && ((FarmBuildingRec *)g_GameData->farmBuildings)[m - 0x41].type != 1) {
        return;
    }
    s32 nx = self->x;
    s32 ny = self->y;
    Warp_GetArrivalPos(w, &nx, &ny);
    if (m != 1) {
        ny -= 0x2000;
    } else {
        ny += 0x800;
    }
    Entity_SetFinePosMap(self, nx, ny, m);
    self->unk82 = 2;
    rec->unkE = 0;
    FarmAnimalAnim anim = FarmAnimal_SheepGetAnim(self);
    if (self->onMainMap) {
        SpriteGfx_Release(g_SpriteGfxCache, 2, anim.anim, 1);
        ObjCharSlots_FreeOne(g_ObjCharSlotsMain, ((MapSpriteAnim *)&self->cellAnim)->tile);
        self->onMainMap = 0;
    }
    if (self->onSubMap) {
        SpriteGfx_Release(g_SpriteGfxCache, 2, anim.anim, 0);
        ObjCharSlots_FreeOne(g_ObjCharSlotsSub, ((MapSpriteAnim *)&self->cellAnim)->tile);
        self->onSubMap = 0;
    }
    MapObj *cur = FieldScene_GetMap(scene, 0);
    if (cur && cur->id == m) {
        Entity_LoadAnimalGfx(self, anim.anim, 0);
        Entity_SetDir(self, 2);
        Entity_SetAnimSet(self, 0);
        self->onSubMap = 1;
    }
    UiPos_SetShown((MapSprite *)&self->x, self->onSubMap);
}

// 0x020ce7d8
void FarmAnimal_SheepDraw(FarmAnimalK2 *self, MapObj *map) {
    if (FA_REC(self->id).unkB_1) {
        return;
    }
    Entity_Draw(self, map, MapSprite_GetBaseY((MapSprite *)&self->x), 3);
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY((MapSprite *)self->unk40), 3);
}


// 0x020ce850
void FarmAnimal_SheepTickOutdoors(FarmAnimalK2 *self, void *scene) {
    if (self->GetMap() != 1) {
        return;
    }
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc84((u16)(obj.Data()->vfunc80() + 1));
    u32 t = obj.Data()->vfunc80();
    if (t % 4500 == 0 && Weather_GetToday()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (obj.Data()->vfunc10() == 0) {
            obj.Data()->vfunc70(1);
        }
    }
    if (t == 6000 && Field_GrazeGrass(self->x, self->y)) {
        obj.Data()->vfunc74(1);
    }
    if (t == 7500 && !Weather_GetToday()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (obj.Data()->vfunc10() == 1 && Rand_Chance(30)) {
            obj.Data()->vfunc70(0);
        }
    }
    AnimalRef_Destroy(&obj);
}


// 0x020cea7c
void FarmAnimal_SheepNewDay(FarmAnimalK2 *self, void *scene) {
    self->onSubMap = 0;
    self->onMainMap = 0;
    self->unk82 = 0;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfunc84(0);
    obj.Data()->vfunc78(FALSE);
    obj.Data()->vfunc9C(FALSE);
    obj.Data()->vfuncA4(FALSE);
    int age = obj.Data()->vfuncA8();
    int p = 0;
    if (age > 0x258) {
        p = 0x5a;
    } else if (age > 0x21c) {
        p = 0x1e;
    } else if (age > 0x1e0) {
        p = 5;
    }
    if (Rand_Chance(p)) {
        obj.Data()->vfunc70(4);
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc10() == 5) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfuncAC(obj.Data()->vfuncA8() + 1);
    obj.Data()->vfuncA8();
    obj.Data()->vfuncD4();
    if (!obj.Data()->vfunc88()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 2);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    }
    obj.Data()->vfunc8C(FALSE);
    if (obj.Data()->vfunc44()) {
        obj.Data()->vfuncB0();
        if (obj.Data()->vfunc10() == 1 && Rand_Chance(60)) {
            obj.Data()->vfunc70(0);
            obj.Data()->vfuncB8(0);
        }
        obj.Data()->vfunc74(FALSE);
    } else if (obj.Data()->vfunc10() == 0 && Rand_Chance(60)) {
        obj.Data()->vfunc70(1);
        obj.Data()->vfuncB8(0);
    }
    if (obj.Data()->vfunc14()) {
        Entity_SetPixelPos(self, 0x20, 0x7c);
        Entity_SetMap(self, Barn_FindByAnimal(self->id));
        if (obj.Data()->vfunc10() != 2) {
            obj.Data()->vfuncC8(obj.Data()->vfuncC4() + 1);
            obj.Data()->vfuncC4();
        }
    }
    if (obj.Data()->vfunc10() == 0) {
        obj.Data()->vfuncB8(0);
        obj.Data()->vfuncC0(0);
    } else if (obj.Data()->vfunc10() == 1) {
        if (Rand_Chance(((u8 *)s_Sheep_FallsIllChance)[obj.Data()->vfuncB4()])) {
            obj.Data()->vfunc70(2);
            obj.Data()->vfuncB8(0);
        }
        obj.Data()->vfuncB8(obj.Data()->vfuncB4() + 1);
        obj.Data()->vfuncB4();
    } else if (obj.Data()->vfunc10() == 2) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 4);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (Rand_Chance(((u8 *)s_Sheep_DiesIllChance)[obj.Data()->vfuncBC()])) {
            obj.Data()->vfunc70(3);
            obj.Data()->vfuncC0(0);
        }
        obj.Data()->vfuncC0(obj.Data()->vfuncBC() + 1);
        obj.Data()->vfuncBC();
    }
    MapObj *map = FieldScene_GetMap(scene, 0);
    if (map) {
        self->vfunc20(map, 0, scene);
    }
    AnimalRef_Destroy(&obj);
}

// 0x020cefe8
void FarmAnimal_SheepResetState(FarmAnimalK2 *self) {
    self->vfunc18();
    self->state = 0;
    self->timer = 0;
    self->unk76 = 0;
    self->unk77 = 0;
    self->unk78 = 0;
    self->unk79 = 0;
    self->unk7B = 0;
    self->unk7C = 0;
    self->unk7E = 0;
    self->unk80 = 0;
    self->unk81 = 0;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfuncD0(obj.Data()->vfunc14() ? 4 : 0);
    AnimalRef_Destroy(&obj);
}


// 0x020cf078
void FarmAnimal_SheepLoadGfx(FarmAnimalK2 *self, MapObj *map, int mainScreen) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int r = obj.Data()->vfunc104();
    AnimalRef_Destroy(&obj);
    if (r) {
        return;
    }
    FarmAnimalAnim anim = FarmAnimal_SheepGetAnim(self);
    if (map->id == self->GetMap()) {
        if (mainScreen) {
            if (!self->onSubMap) {
                Entity_LoadAnimalGfx(self, anim.anim, mainScreen);
            } else {
                SpriteGfx_ReuseAnimal(anim.anim, (MapSpriteAnim *)&self->cellAnim, mainScreen);
            }
            self->onMainMap = 1;
        } else {
            if (!self->onMainMap) {
                Entity_LoadAnimalGfx(self, anim.anim, mainScreen);
            } else {
                SpriteGfx_ReuseAnimal(anim.anim, (MapSpriteAnim *)&self->cellAnim, mainScreen);
            }
            self->onSubMap = 1;
        }
        Entity_SetDir(self, Entity_GetPosConst(self)->dir);
        self->unk1D = anim.prio;
        Entity_SetAnimSet(self, 0);
    } else {
        if (mainScreen) {
            self->onMainMap = 0;
        } else {
            self->onSubMap = 0;
        }
    }
    UiPos_SetShown((MapSprite *)&self->x, self->onMainMap || self->onSubMap);
    FarmAnimal_SheepResetState(self);
}

// 0x020cf1f4
void FarmAnimal_SheepResolveCollision(FarmAnimalK2 *self, s32 *px, s32 *py, void *scene) {
    MapObj *map = FarmAnimal_GetShownMap(self, scene);
    if (map == NULL) {
        return;
    }
    if (*px == self->x && *py == self->y) {
        return;
    }
    int x = *px >> 8;
    int y = *py >> 8;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        y -= 8;
        break;
    case 1:
        x += 7;
        break;
    case 2:
        y += 6;
        break;
    case 3:
        x -= 7;
        break;
    }
    int tx = x >> 3;
    int ty = y >> 3;
    int t;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
    case 2:
        t = (x - 7) >> 3;
        if ((u8)(Map_GetAttr(map, t, ty) & 0xb)) {
            *px += 0x100;
            if (*px > (((t + 1) << 3) + 7) << 8) {
                *px = (((t + 1) << 3) + 7) << 8;
            }
        }
        t = (x + 7) >> 3;
        if ((u8)(Map_GetAttr(map, t, ty) & 0xb)) {
            *px -= 0x100;
            if (*px < ((t << 3) - 8) << 8) {
                *px = ((t << 3) - 8) << 8;
            }
        }
        break;
    case 1:
    case 3:
        t = (y - 8) >> 3;
        if ((u8)(Map_GetAttr(map, tx, t) & 0xb)) {
            *py += 0x100;
            if (*py > (((t + 1) << 3) + 8) << 8) {
                *py = (((t + 1) << 3) + 8) << 8;
            }
        }
        t = (y + 6) >> 3;
        if ((u8)(Map_GetAttr(map, tx, t) & 0xb)) {
            *py -= 0x100;
            if (*py < ((t << 3) - 7) << 8) {
                *py = ((t << 3) - 7) << 8;
            }
        }
        break;
    }
    int a = Map_GetAttr(map, tx, ty);
    if (!(a & 0xb)) {
        a &= 0xf0;
        if (a != 0x60 && a != 0x10) {
            return;
        }
    }
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        *py = (((ty + 1) << 3) + 8) << 8;
        break;
    case 1:
        *px = ((tx << 3) - 8) << 8;
        break;
    case 2:
        *py = ((ty << 3) - 7) << 8;
        break;
    case 3:
        *px = (((tx + 1) << 3) + 7) << 8;
        break;
    }
}

// 0x020cf474
void FarmAnimal_SheepPet(FarmAnimalK2 *self, void *scene) {
    Entity_SetDir(self, (g_GameData->entityPos[0].dir + 2) & 3);
    Entity_SetAnimSet(self, 0);
    self->timer = 0x3c;
    self->state = 0;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (!obj.Data()->vfunc88()) {
        if (obj.Data()->vfunc10() == 0) {
            self->vfunc14(1, 0x3c);
        } else if (obj.Data()->vfunc10() == 1) {
            self->vfunc14(6, 0x3c);
        } else if (obj.Data()->vfunc10() == 2) {
            self->vfunc14(7, 0x3c);
        }
        obj.Data()->vfunc8C(TRUE);
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        GameVar_Add(0xb4, 1);
        int total = GameVar_Get(0xb4) + GameVar_Get(0xb6);
        if (total >= 50 && !GetEventFlag(0x6d)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6d, 0, 0, 0, 0, 0, 0, 0);
            AnimalRef_Destroy(&obj);
            return;
        }
        if (total >= 350 && !GetEventFlag(0x6e)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6e, 0, 0, 0, 0, 0, 0, 0);
            AnimalRef_Destroy(&obj);
            return;
        }
        if (total >= 900 && !GetEventFlag(0x6f)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6f, 0, 0, 0, 0, 0, 0, 0);
            AnimalRef_Destroy(&obj);
            return;
        }
    } else if (obj.Data()->vfunc10() == 2) {
        self->vfunc14(7, 0x3c);
    }
    ScriptMgr_RunScript((u8 *)scene + 8, 0x1aa, 0, 0, 0, 0, 0, 0, 0);
    Sound_PlaySeq(0xae, 2);
    AnimalRef_Destroy(&obj);
}

// 0x020cf774
void FarmAnimal_SheepSkipNight(FarmAnimalK2 *self, void *scene) {
    if (self->GetMap() != 1) {
        return;
    }
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc84((u16)obj.Data()->vfunc80());
    int n = (u32)obj.Data()->vfunc80() / 1500;
    s8 hour = GameClockObj()->GetTime() / 1500 % 24;
    do {
        n++;
        if (n % 3 == 0 && Weather_GetToday()) {
            obj.Data()->vfunc28(obj.Data()->vfunc24() - 1);
            obj.Data()->vfunc24();
            StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
            if (obj.Data()->vfunc10() == 0) {
                obj.Data()->vfunc70(1);
            }
        }
        if (n == 4 && Field_GrazeGrass(self->x, self->y)) {
            obj.Data()->vfunc74(1);
        }
        if (n == 5 && !Weather_GetToday()) {
            obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
            obj.Data()->vfunc24();
            StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
            if (obj.Data()->vfunc10() == 1 && Rand_Chance(30)) {
                obj.Data()->vfunc70(0);
            }
        }
        hour++;
        if (hour == 24) {
            hour = 0;
        }
    } while (hour != 6);
    AnimalRef_Destroy(&obj);
}

// 0x020cf9f4
void FarmAnimal_SheepHoldStill(FarmAnimalK2 *self) {
    Entity_SetAnimSet(self, 0);
    self->state = 0;
    self->timer = 0x78;
}


// 0x020cfa18
BOOL FarmAnimal_SheepCanMilk(FarmAnimalK2 *self) {
    return FALSE;
}


// 0x020cfa20
BOOL FarmAnimal_SheepCanShear(FarmAnimalK2 *self) {
    AnimalRec *rec = &g_GameData->animals[self->id - 0x37];
    if (rec->unk0_8 == 2) {
        return FALSE;
    }
    if (rec->growthDays < 14) {
        return FALSE;
    }
    if (rec->a.flag2) {
        return FALSE;
    }
    if (rec->a.k2.mask == 0x3f) {
        return FALSE;
    }
    Entity_SetAnimSet(self, 0);
    self->state = 0;
    self->timer = 0x78;
    return TRUE;
}


// 0x020cfac8
BOOL FarmAnimal_SheepCanBrush(FarmAnimalK2 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc10() == 2) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    if (obj.Data()->vfuncA0()) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    Entity_SetAnimSet(self, 0);
    self->state = 0;
    self->timer = 0x78;
    AnimalRef_Destroy(&obj);
    return TRUE;
}


// 0x020cfb68
BOOL FarmAnimal_SheepCanPickUp(FarmAnimalK2 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc10() == 2) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    if (obj.Data()->vfunc40()) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    Entity_SetAnimSet(self, 0);
    self->state = 0;
    self->timer = 0x78;
    AnimalRef_Destroy(&obj);
    return TRUE;
}


// 0x020cfc08
void FarmAnimal_SheepMakePregnant(FarmAnimalK2 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfuncD0(4);
    obj.Data()->vfunc18(1);
    obj.Data()->vfuncC8(0);
    Entity_LoadAnimalGfx(self, 0x10, 1);
    self->unk1D = 3;
    AnimalRef_Destroy(&obj);
}


// 0x020cfc84
void FarmAnimal_SheepCure(FarmAnimalK2 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc70(0);
    obj.Data()->vfuncB8(0);
    obj.Data()->vfuncC0(0);
    StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    AnimalRef_Destroy(&obj);
}


// 0x020cfd08
void FarmAnimal_SheepMilk(FarmAnimalK2 *self) {
}


// 0x020cfd0c
void FarmAnimal_SheepNop58(FarmAnimalK2 *self) {
}


// 0x020cfd10
void FarmAnimal_SheepBrush(FarmAnimalK2 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfuncA4(1);
    obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
    obj.Data()->vfunc24();
    StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    if (Rand_Chance(30) && obj.Data()->vfunc10() == 1) {
        obj.Data()->vfunc70(0);
    }
    AnimalRef_Destroy(&obj);
}


// 0x020cfde0
void FarmAnimal_SheepSetCare1(FarmAnimalK2 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc78(1);
    AnimalRef_Destroy(&obj);
}


// 0x020cfe18
void FarmAnimal_SheepBump(FarmAnimalK2 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    EntityPos *player = &g_GameData->entityPos[0];
    if (obj.Data()->vfunc14()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (self->unk83 == 1) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if ((*(u16 *)g_KeysPressed & 2) || (*(u16 *)g_KeysHeld & 2)) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (self->unk82 == 1) {
        self->unk77 = 5;
    }
    if (self->unk78 == 1) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (self->unk77 >= 5) {
        self->unk82 = 1;
        self->unk78 = 1;
        self->unk76 = player->dir;
        obj.Data()->vfuncD0(3);
    } else {
        s32 px = player->x;
        s32 py = player->y;
        int dir = player->dir;
        s32 x = self->x;
        s32 y = self->y;
        px <<= 8;
        py <<= 8;
        switch (dir) {
        case 0:
            if (py - 0x1300 <= y && px - 0x800 <= x + 0x700 && px + 0x800 >= x - 0x700) {
                self->unk77++;
            }
            break;
        case 2:
            if (py + 0x1300 >= y && px - 0x800 <= x + 0x700 && px + 0x800 >= x - 0x700) {
                self->unk77++;
            }
            break;
        case 1:
            if (px + 0x1200 >= x && py - 0x800 <= y + 0x800 && py + 0x800 >= y - 0x800) {
                self->unk77++;
            }
            break;
        case 3:
            if (px - 0x1200 <= x && py - 0x800 <= y + 0x800 && py + 0x800 >= y - 0x800) {
                self->unk77++;
            }
            break;
        }
        if (self->unk77 != 0) {
            Entity_SetAnimSet(self, 0);
        }
    }
    AnimalRef_Destroy(&obj);
}

// 0x020d0070
void FarmAnimal_SheepHearBell(FarmAnimalK2 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc14()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc10() != 0) {
        if (obj.Data()->vfunc10() == 1) {
            if (Rand_Chance(30)) {
                AnimalRef_Destroy(&obj);
                return;
            }
        } else if (obj.Data()->vfunc10() == 2) {
            if (Rand_Chance(70)) {
                AnimalRef_Destroy(&obj);
                return;
            }
        } else {
            AnimalRef_Destroy(&obj);
            return;
        }
    }
    EntityPos *pl = g_GameData->entityPos;
    if (pl->map != self->GetMap()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    int tx = pl->x;
    int ty = pl->y;
    int x = self->GetPixelX();
    int y = self->GetPixelY();
    int r;
    if (obj.Data()->vfunc24() > 800) {
        r = 0x1e8;
    } else if (obj.Data()->vfunc24() > 600) {
        r = 0xf8;
    } else if (obj.Data()->vfunc24() > 400) {
        r = 0xa8;
    } else if (obj.Data()->vfunc24() > 200) {
        r = 0x68;
    } else {
        r = 0x38;
    }
    if (!(x - r <= tx && x + r >= tx && y - r <= ty && y + r >= ty)) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfuncCC() != 2) {
        self->vfunc14(2, 0x3c);
    }
    obj.Data()->vfuncD0(2);
    self->unk88 = 0;
    self->timer = 0;
    self->unk7C = Rand_UpTo(300) + (obj.Data()->vfunc24() > 800 ? 1500 : obj.Data()->vfunc24() > 600 ? 1200 : obj.Data()->vfunc24() > 400 ? 900 : obj.Data()->vfunc24() > 200 ? 600 : 300);
    if (!obj.Data()->vfunc98()) {
        obj.Data()->vfunc9C(TRUE);
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    }
    AnimalRef_Destroy(&obj);
}

// 0x020d0420
void FarmAnimal_SheepHearBellAt(FarmAnimalK2 *self, void *scene, int tx, int ty, int map) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc14()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc10() != 0) {
        if (obj.Data()->vfunc10() == 1) {
            if (Rand_Chance(30)) {
                AnimalRef_Destroy(&obj);
                return;
            }
        } else if (obj.Data()->vfunc10() == 2) {
            if (Rand_Chance(70)) {
                AnimalRef_Destroy(&obj);
                return;
            }
        } else {
            AnimalRef_Destroy(&obj);
            return;
        }
    }
    if (map != self->GetMap()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    int x = self->GetPixelX();
    int y = self->GetPixelY();
    int r;
    if (obj.Data()->vfunc24() > 800) {
        r = 0x1e8;
    } else if (obj.Data()->vfunc24() > 600) {
        r = 0xf8;
    } else if (obj.Data()->vfunc24() > 400) {
        r = 0xa8;
    } else if (obj.Data()->vfunc24() > 200) {
        r = 0x68;
    } else {
        r = 0x38;
    }
    if (!(x - r <= tx && x + r >= tx && y - r <= ty && y + r >= ty)) {
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfuncCC() != 2) {
        self->vfunc14(2, 0x3c);
    }
    obj.Data()->vfuncD0(2);
    self->unk84 = tx;
    self->unk86 = ty;
    self->unk88 = 1;
    self->timer = 0;
    self->unk7C = Rand_UpTo(300) + (obj.Data()->vfunc24() > 800 ? 1500 : obj.Data()->vfunc24() > 600 ? 1200 : obj.Data()->vfunc24() > 400 ? 900 : obj.Data()->vfunc24() > 200 ? 600 : 300);
    if (!obj.Data()->vfunc98()) {
        obj.Data()->vfunc9C(TRUE);
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    }
    AnimalRef_Destroy(&obj);
}

// 0x020d07c8
void FarmAnimal_SheepHitByTool(FarmAnimalK2 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    EntityPos *pl = g_GameData->entityPos;
    int px = pl->x;
    int py = pl->y;
    int tx = self->GetPixelX();
    int ty = self->GetPixelY();
    switch (pl->dir) {
    case 0:
        if (!(px - 8 <= tx && px + 8 >= tx && py - 0x18 <= ty && py >= ty)) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 1:
        if (!(px <= tx && px + 0x18 >= tx && py + 8 >= ty && py - 8 <= ty)) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 2:
        if (!(px - 8 <= tx && px + 8 >= tx && py <= ty && py + 0x18 >= ty)) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 3:
        if (!(px - 0x18 <= tx && px >= tx && py + 8 >= ty && py - 8 <= ty)) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    }
    if (!obj.Data()->vfunc14()) {
        obj.Data()->vfuncD0(1);
    }
    if (obj.Data()->vfunc10() == 0) {
        obj.Data()->vfunc70(1);
    }
    obj.Data()->vfunc28(obj.Data()->vfunc24() - 0x28);
    obj.Data()->vfunc24();
    StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    self->vfunc14(0, 0x3c);
    Entity_SetAnimSet(self, 0);
    Sound_PlaySeq(0xaf, 2);
    self->timer = 0x3c;
    self->state = 0x10;
    self->unk7B = 0;
    self->unk7E = 600;
    AnimalRef_Destroy(&obj);
}

// 0x020d0a84
void FarmAnimal_SheepAttacked(FarmAnimalK2 *self) {
    AnimalRec *rec = &g_GameData->animals[self->id - 0x37];
    rec->unk4_0 = 1;
    if (rec->unk0_8 == 0) {
        rec->unk0_8 = 1;
    }
    self->vfunc14(0, 0x3c);
    Entity_SetAnimSet(self, 0);
    self->timer = 0x3c;
    self->state = 0x10;
    self->unk7B = 1;
    self->unk7E = 600;
}


// 0x020d0b24
void FarmAnimal_SheepShearPatch(FarmAnimalK2 *self) {
    AnimalRec *rec = &FA_REC(self->id);
    while (TRUE) {
        if (!(rec->a.k2.mask & 1)) {
            rec->a.k2.mask += 1;
            rec->a.counters[0].lo = 0;
            break;
        }
        if (!(rec->a.k2.mask & 2)) {
            rec->a.k2.mask += 2;
            rec->a.counters[0].hi = 0;
            break;
        }
        if (!(rec->a.k2.mask & 4)) {
            rec->a.k2.mask += 4;
            rec->a.counters[1].lo = 0;
            break;
        }
        if (!(rec->a.k2.mask & 8)) {
            rec->a.k2.mask += 8;
            rec->a.counters[1].hi = 0;
            break;
        }
        if (!(rec->a.k2.mask & 0x10)) {
            rec->a.k2.mask += 0x10;
            rec->a.counters[2].lo = 0;
            break;
        }
        if (!(rec->a.k2.mask & 0x20)) {
            rec->a.k2.mask += 0x20;
            rec->a.counters[2].hi = 0;
            break;
        }
    }
    FarmAnimalAnim anim = FarmAnimal_SheepGetAnim(self);
    SpriteAnim_InitAnimalOnScreens(anim.anim, (MapSpriteAnim *)&self->cellAnim, self->onMainMap, self->onSubMap);
    FarmAnimal_SheepResetState(self);
}

// 0x020d0d24
void FarmAnimal_SheepHarvest(FarmAnimalK2 *self, int a, s8 *count) {
    AnimalRec *rec = &FA_REC(self->id);
    do {
        if (!(rec->a.k2.mask & 1)) {
            rec->a.k2.mask += 1;
            rec->a.counters[0].lo = 0;
            if (--*count == 0) {
                break;
            }
        }
        if (!(rec->a.k2.mask & 2)) {
            rec->a.k2.mask += 2;
            rec->a.counters[0].hi = 0;
            if (--*count == 0) {
                break;
            }
        }
        if (!(rec->a.k2.mask & 4)) {
            rec->a.k2.mask += 4;
            rec->a.counters[1].lo = 0;
            if (--*count == 0) {
                break;
            }
        }
        if (!(rec->a.k2.mask & 8)) {
            rec->a.k2.mask += 8;
            rec->a.counters[1].hi = 0;
            if (--*count == 0) {
                break;
            }
        }
        if (!(rec->a.k2.mask & 0x10)) {
            rec->a.k2.mask += 0x10;
            rec->a.counters[2].lo = 0;
            if (--*count == 0) {
                break;
            }
        }
        if (!(rec->a.k2.mask & 0x20)) {
            rec->a.k2.mask += 0x20;
            rec->a.counters[2].hi = 0;
            --*count;
        }
    } while (0);
    FarmAnimalAnim anim = FarmAnimal_SheepGetAnim(self);
    SpriteAnim_InitAnimalOnScreens(anim.anim, (MapSpriteAnim *)&self->cellAnim, self->onMainMap, self->onSubMap);
    FarmAnimal_SheepResetState(self);
}

// 0x020d0f70
void FarmAnimal_SheepSendTo(FarmAnimalK2 *self, int a, int b) {
    AnimalObj obj;
    int t;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfuncD0(2);
    self->timer = 0;
    if (obj.Data()->vfunc24() > 800) {
        t = 1500;
    } else if (obj.Data()->vfunc24() > 600) {
        t = 1200;
    } else if (obj.Data()->vfunc24() > 400) {
        t = 900;
    } else if (obj.Data()->vfunc24() > 200) {
        t = 600;
    } else {
        t = 300;
    }
    int r = Rand_UpTo(300);
    self->unk7C = r + t;
    self->unk84 = a;
    self->unk86 = b;
    self->unk88 = 1;
    AnimalRef_Destroy(&obj);
}


// 0x020d1078
void FarmAnimal_SheepSelect(FarmAnimalK2 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int r = obj.Data()->vfunc104();
    AnimalRef_Destroy(&obj);
    if (r != 0) {
        return;
    }
    self->vfunc14(2, 0x3c);
    Entity_SetAnimSet(self, 0);
    self->timer = 0x3c;
    self->state = 0x10;
}

// 0x020d10f4
FarmAnimalAnim FarmAnimal_SheepGetAnim(FarmAnimalK2 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int p = 2;
    int a = 0;
    if (obj.Data()->vfunc14()) {
        a = 4;
    } else if (!obj.Data()->vfunc0C()) {
        if (obj.Data()->vfunc34()) {
            a = 1;
        } else if (obj.Data()->vfunc38()) {
            a = 3;
        } else {
            a = 2;
        }
        p = 3;
    }
    FarmAnimalAnim r;
    r.anim = a + 0xc;
    r.prio = p;
    AnimalRef_Destroy(&obj);
    return r;
}

// 0x020d11a8
FarmAnimalK3 *FarmAnimal_ChickenInit(FarmAnimalK3 *self, int id) {
    MovingEntity_Init(self, id);
    *(void **)self = vtbl_FarmAnimal;
    self->kind = 3;
    *(void **)self = vtbl_FarmAnimalChicken;
    self->walkStep = 0;
    self->waitFrames = 0;
    self->unk76 = 0;
    self->unk77 = 0;
    self->unk78 = 0;
    self->unk79 = 0;
    self->unk7B = 0;
    self->unk7C = 0;
    self->unk7E = 0;
    self->unk80 = 0;
    self->unk81 = 0;
    self->unk82 = 0;
    self->unk83 = 0;
    self->unk84 = 0;
    self->unk86 = 0;
    self->icon.unk8 = 0;
    self->icon.unkC = 0;
    self->icon.unkD = 0;
    self->icon.unkE = 1;
    Entity_SetAnimSetDir(self, 0, 2);
    Entity_ClearPosFlags(self, 1);
    Entity_SetObjPriority(self, 3);
    self->unk4C = 1;
    Entity_SetPixelPosMap(self, self->GetPixelX(), self->GetPixelY(), self->GetMap());
    return self;
}

// 0x020d12c8
void FarmAnimal_ChickenResetRecord(FarmAnimalK3 *self) {
    AnimalRec *rec = &FA_REC(self->id);
    rec->kind = 3;
    rec->growthDays = 0;
    rec->unk0_8 = 0;
    rec->unk0_11 = 0;
    rec->unk0_21 = 0;
    rec->unk0_31 = 0;
    rec->unk6_0 = 0;
    rec->unk6_1 = 0;
    rec->unk6_2 = 0;
    rec->birthDay = 0;
    rec->unk4_0 = 0;
    rec->unk4_3 = 0;
    rec->unk4_6 = 0;
    rec->productVariant = 0;
    rec->listStats[0] = 0;
    rec->listStats[1] = 0;
    rec->listStats[2] = 0;
    rec->listStats[3] = 0;
    rec->unkB_1 = 0;
    rec->unkE = 0;
    rec->b.flag0 = 0;
    rec->b.flag1 = 0;
    rec->b.flag2 = 0;
    rec->b.values[0] = 0;
    rec->b.values[1] = 0;
    rec->b.values[2] = 0;
}

// 0x020d13d4
void FarmAnimal_ChickenUpdate(FarmAnimalK3 *self, void *scene) {
    int hour;
    s32 x;
    s32 y;
    AnimalRec *rec = &FA_REC(self->id);
    EntityPos *pos;
    if (rec->unkB_1) {
        return;
    }
    FaClock clock;
    if (Map_IsIndoors(FieldScene_GetEntity(scene, 0)->GetMap()) ? FALSE : TRUE) {
        FarmAnimal_ChickenTickOutdoors(self, scene);
    }
    if (self->id == Player_GetCarriedEntity()) {
        return;
    }
    MapObj *map = FarmAnimal_GetShownMap(self, scene);
    if (map == NULL) {
        return;
    }
    x = self->x;
    y = self->y;
    pos = g_GameData->entityPos;
    u8 d = Entity_GetPosConst(self)->dir;
    s32 px = pos->x << 8;
    s32 py = pos->y << 8;
    int k;
    hour = GameClockObj()->GetTime() / 1500 % 24;
    if ((y >> 8) >= 0x23a && (x >> 8) >= 0x230 && (x >> 8) <= 0x29e) {
        y -= 0x100;
        Entity_SetFinePos(self, x, y);
        Entity_SetDir(self, 0);
        Entity_SetAnimSet(self, 1);
        return;
    }
    switch (rec->unk4_0) {
    case 0: {
        if (self->waitFrames == 0) {
            u8 r = Rand_UpTo(99);
            if (rec->growthDays > 6) {
                int b = (hour >= 6 && hour <= 20) ? 0 : 10;
                u8 i = b + (rec->unk0_8 == 2 ? 5 : 0);
                if (r < ((u8 *)s_Chicken_GrownMoveOdds)[i]) {
                    k = 0;
                } else if (r < ((u8 *)s_Chicken_GrownMoveOdds)[i + 1]) {
                    k = 1;
                } else if (r < ((u8 *)s_Chicken_GrownMoveOdds)[i + 2]) {
                    k = 1;
                } else if (r < ((u8 *)s_Chicken_GrownMoveOdds)[i + 3]) {
                    k = 2;
                } else if (r < ((u8 *)s_Chicken_GrownMoveOdds)[i + 4]) {
                    k = 4;
                }
                self->waitFrames = ((u16 *)s_Chicken_GrownMoveMin)[i + k] + Rand_UpTo(((u16 *)s_Chicken_GrownMoveMore)[i + k]);
            } else {
                int b = (hour >= 6 && hour <= 20) ? 0 : 6;
                u8 i = b + (rec->unk0_8 == 2 ? 3 : 0);
                if (r < ((u8 *)s_Chicken_ChickMoveOdds)[i]) {
                    k = 0;
                } else if (r < ((u8 *)s_Chicken_ChickMoveOdds)[i + 1]) {
                    k = 1;
                } else if (r < ((u8 *)s_Chicken_ChickMoveOdds)[i + 2]) {
                    k = 2;
                }
                self->waitFrames = ((u16 *)s_Chicken_ChickMoveMin)[i + k] + Rand_UpTo(((u16 *)s_Chicken_ChickMoveMore)[i + k]);
            }
            Entity_SetDir(self, Rand_UpTo(3));
            Entity_SetAnimSet(self, k);
            self->walkStep = 0;
        }
        if (self->walkStep < 0x10) {
            if (self->animSet == 1) {
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                    y -= 0x100;
                    break;
                case 1:
                    x += 0x100;
                    break;
                case 2:
                    y += 0x100;
                    break;
                case 3:
                    x -= 0x100;
                    break;
                }
            }
            FarmAnimal_ChickenResolveCollision(self, &x, &y, scene);
            self->walkStep++;
        } else {
            self->waitFrames--;
        }
        break;
    }
    case 2:
        if (self->waitFrames == 0) {
            s32 tx = self->unk84 << 8;
            s32 ty = self->unk86 << 8;
            if (x - 0x1000 <= tx && x + 0x1000 >= tx && y - 0x1000 <= ty && y + 0x1000 >= ty) {
                self->unk7C = 0;
            }
            self->waitFrames = 1;
            self->walkStep = 0;
            Entity_SetAnimSet(self, 1);
            Map_ChooseStepDir(FarmAnimal_GetShownMap(self, scene), x, y, tx, ty, &d, 0xb, 0x10, 0x60);
            Entity_SetDir(self, d);
        }
        if (self->walkStep < 0x10) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= 0x100;
                break;
            case 1:
                x += 0x100;
                break;
            case 2:
                y += 0x100;
                break;
            case 3:
                x -= 0x100;
                break;
            }
            FarmAnimal_ChickenResolveCollision(self, &x, &y, scene);
            self->walkStep++;
        } else {
            self->waitFrames--;
        }
        if (self->unk7C) {
            self->unk7C--;
        } else {
            self->waitFrames = 0;
            self->walkStep = 0;
            rec->unk4_0 = 0;
        }
        break;
    case 1:
        if (self->waitFrames == 0) {
            self->waitFrames = 1;
            self->walkStep = 0;
            Entity_SetAnimSet(self, 1);
            if (!self->unk7B) {
                Map_ChooseStepDirOtherAxis(map, x, y, px, py, &d, 0xb, 0x10, 0x60);
            } else {
                EntityPos *e = g_GameData->entityPos;
                EntityPos *p = e + 0xaf;
                Map_ChooseStepDirOtherAxis(map, x, y, p->x << 8, p->y << 8, &d, 0xb, 0x10, 0x60);
            }
            Entity_SetDir(self, d);
        }
        if (self->walkStep < 0x10) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= 0x100;
                break;
            case 1:
                x += 0x100;
                break;
            case 2:
                y += 0x100;
                break;
            case 3:
                x -= 0x100;
                break;
            }
            FarmAnimal_ChickenResolveCollision(self, &x, &y, scene);
            self->walkStep++;
        } else {
            self->waitFrames--;
        }
        if (self->unk7E) {
            self->unk7E--;
        } else {
            self->waitFrames = 0;
            self->walkStep = 0;
            rec->unk4_0 = 0;
        }
        break;
    }
    Entity_SetFinePos(self, x, y);
}


// 0x020d1b64
void FarmAnimal_ChickenAnimate(FarmAnimalK3 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int r = obj.Data()->vfunc104();
    AnimalRef_Destroy(&obj);
    if (r != 0) {
        return;
    }
    if (FarmAnimal_GetShownMap(self, scene) == NULL) {
        return;
    }
    Entity_Animate(self, 0);
    MovingEntity_UpdateIcon(self);
    int cur = Player_GetCarriedEntity();
    if (self->id != cur) {
        return;
    }
    Entity_SetAnimSet(self, FA_REC(self->id).growthDays > 6 ? 4 : 0);
    Entity_SetDir(self, Entity_GetPosConst(FieldScene_GetEntity(scene, 0))->dir);
}


// 0x020d1c48
void FarmAnimal_ChickenTickOutdoors(FarmAnimalK3 *self, void *scene) {
    if (self->GetMap() != 1) {
        return;
    }
    int cur = Player_GetCarriedEntity();
    if (self->id == cur) {
        return;
    }
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc84((u16)(obj.Data()->vfunc80() + 1));
    u32 t = obj.Data()->vfunc80();
    if (t % 4500 == 0 && Weather_GetToday()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (obj.Data()->vfunc10() == 0) {
            obj.Data()->vfunc70(1);
        }
    }
    if (t == 6000) {
        obj.Data()->vfunc74(TRUE);
    }
    if (t == 7500 && !Weather_GetToday()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (obj.Data()->vfunc10() == 1 && Rand_Chance(30)) {
            obj.Data()->vfunc70(0);
        }
    }
    AnimalRef_Destroy(&obj);
}

// 0x020d1e70
void FarmAnimal_ChickenDraw(FarmAnimalK3 *self, MapObj *map) {
    if (map->id == FaRecAt(self->id)->b.values[0] && FaRecAt(self->id)->b.flag0) {
        SpriteMgr_Add(g_SpriteMgr, 3, FarmAnimalIcon_GetBaseY(&self->icon), (MapSprite *)&self->icon, 1);
    }
    if (FA_REC(self->id).unkB_1) {
        return;
    }
    Entity_Draw(self, map, MapSprite_GetBaseY((MapSprite *)&self->x), 3);
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY((MapSprite *)self->unk40), 3);
}

// 0x020d1f50
int FarmAnimalIcon_GetBaseY(FarmAnimalIcon *icon) {
    return (u16)((icon->y + icon->unk8) >> 8);
}


// 0x020d1f68
/* K3 (chicken) new-day update. */
void FarmAnimal_ChickenNewDay(FarmAnimalK3 *self, void *scene) {
    AnimalObj obj;
    self->onSubMap = 0;
    self->onMainMap = 0;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfunc84(0);
    obj.Data()->vfunc78(FALSE);
    int age = obj.Data()->vfuncA8();
    int p = 0;
    if (age > 0x1e0) {
        p = 0x5a;
    } else if (age > 0x1a4) {
        p = 0x1e;
    } else if (age > 0x168) {
        p = 5;
    }
    if (Rand_Chance(p)) {
        obj.Data()->vfunc70(4);
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc10() == 5) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfuncAC(obj.Data()->vfuncA8() + 1);
    obj.Data()->vfuncA8();
    if (!obj.Data()->vfunc88()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 2);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    }
    obj.Data()->vfunc8C(FALSE);
    if (obj.Data()->vfunc44()) {
        obj.Data()->vfuncB0();
        if (obj.Data()->vfunc10() == 1 && Rand_Chance(70)) {
            obj.Data()->vfunc70(0);
            obj.Data()->vfuncB8(0);
        }
        obj.Data()->vfunc74(FALSE);
    } else if (obj.Data()->vfunc10() == 0 && Rand_Chance(70)) {
        obj.Data()->vfunc70(1);
        obj.Data()->vfuncB8(0);
    }
    obj.Data()->vfuncE0(FALSE);
    obj.Data()->vfunc68(FALSE);
    if (obj.Data()->vfunc10() == 0) {
        obj.Data()->vfuncB8(0);
        obj.Data()->vfuncC0(0);
        if (obj.Data()->vfuncE8()) {
            obj.Data()->vfuncE0(TRUE);
            obj.Data()->vfunc68(TRUE);
            /* Not GetPixelY(): a ternary's result temp is created after the optimizer, i.e. after the
               || flag temps; the two-statement arm keeps ty a named variable (regalloc.md [RA]). */
            int ty;
            if (self->hasOwnPos) {
                ty = self->y;
                ty >>= 8;
            } else {
                ty = Entity_GetPosConst(self)->y;
            }
            BOOL ok = self->GetPixelX() < 0xa8 || self->GetPixelX() > 0xdf || self->GetPixelY() < 0x1f9 || self->GetPixelY() < 0x234;
            obj.Data()->vfuncEC(self->GetMap(), ok ? self->GetPixelX() : 0xdf, ty);
        }
    } else if (obj.Data()->vfunc10() == 1) {
        if (Rand_Chance(((u8 *)s_Chicken_FallsIllChance)[obj.Data()->vfuncB4()])) {
            obj.Data()->vfunc70(2);
            obj.Data()->vfuncB8(0);
        }
        obj.Data()->vfuncB8(obj.Data()->vfuncB4() + 1);
        obj.Data()->vfuncB4();
    } else if (obj.Data()->vfunc10() == 2) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 4);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (Rand_Chance(((u8 *)s_Chicken_DiesIllChance)[obj.Data()->vfuncBC()])) {
            obj.Data()->vfunc70(3);
            obj.Data()->vfuncC0(0);
        }
        obj.Data()->vfuncC0(obj.Data()->vfuncBC() + 1);
        obj.Data()->vfuncBC();
    }
    MapObj *map = FieldScene_GetMap(scene, 0);
    if (map) {
        self->vfunc20(map, 0, scene);
    }
    AnimalRef_Destroy(&obj);
}


// 0x020d25bc
void FarmAnimal_ChickenLoadGfx(FarmAnimalK3 *self, MapObj *unused, int mainScreen, void *scene) {
    AnimalObj obj2;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int r = obj.Data()->vfunc104();
    AnimalRef_Destroy(&obj);
    if (r) {
        return;
    }
    AnimalRef_Init(&obj2, self->id);
    MapObj *m = FieldScene_GetMapConst(scene, mainScreen);
    int mapId = m ? m->id : -1;
    int prio = 1;
    BOOL again = FALSE;
    int anim;
    if (obj2.Data()->vfunc0C() == 0) {
        anim = 1;
        prio = 2;
    } else {
        anim = 0;
    }
    if (mainScreen && Player_GetCarriedEntity() == self->id) {
        Entity_SetMap(self, mapId);
        Entity_SetFineX(self, FieldScene_GetEntity(scene, 0)->x);
        Entity_SetFineY(self, FieldScene_GetEntity(scene, 0)->y);
        Entity_SetHeight(self, 0x1400);
        self->onMainMap = 0;
        if (self->onSubMap) {
            SpriteGfx_Release(g_SpriteGfxCache, 2, anim + 0x11, 0);
            ObjCharSlots_FreeOne(g_ObjCharSlotsSub, ((MapSpriteAnim *)&self->cellAnim)->tile);
            self->onSubMap = 0;
        }
        mainScreen = 0;
        again = TRUE;
    }
    for (;;) {
        MapObj *m2 = FieldScene_GetMapConst(scene, mainScreen);
        mapId = m2 ? m2->id : -1;
        if (mapId == self->GetMap()) {
            if (mainScreen) {
                if (!self->onSubMap) {
                    Entity_LoadAnimalGfx(self, anim + 0x11, mainScreen);
                } else {
                    SpriteGfx_ReuseAnimal(anim + 0x11, (MapSpriteAnim *)&self->cellAnim, mainScreen);
                }
                self->onMainMap = 1;
            } else {
                if (!self->onMainMap) {
                    Entity_LoadAnimalGfx(self, anim + 0x11, mainScreen);
                } else {
                    SpriteGfx_ReuseAnimal(anim + 0x11, (MapSpriteAnim *)&self->cellAnim, mainScreen);
                }
                self->onSubMap = 1;
            }
            Entity_SetDir(self, Entity_GetPosConst(self)->dir);
            self->unk1D = prio;
            Entity_SetAnimSet(self, 0);
        } else {
            if (mainScreen) {
                self->onMainMap = 0;
            } else {
                self->onSubMap = 0;
            }
        }
        UiPos_SetShown((MapSprite *)&self->x, self->onMainMap || self->onSubMap);
        self->vfunc18();
        if (!again) {
            break;
        }
        mainScreen = 1;
        again = FALSE;
    }
    self->walkStep = 0;
    self->waitFrames = 0;
    self->unk76 = 0;
    self->unk77 = 0;
    self->unk78 = 0;
    self->unk79 = 0;
    self->unk7B = 0;
    self->unk7C = 0;
    self->unk7E = 0;
    self->unk80 = 0;
    self->unk81 = 0;
    obj2.Data()->vfuncD0(0);
    if (obj2.Data()->vfunc3C() && mapId == obj2.Data()->vfunc5C()) {
        Item it = Item(obj2.Data()->vfunc54(-1));
        IconOam_Load(EggItem_GetSpriteIndex(it.id), &self->icon);
        UiPos_SetVisible(&self->icon, 1);
        self->icon.x = obj2.Data()->vfunc60() << 8;
        self->icon.y = obj2.Data()->vfunc64() << 8;
        self->icon.unkC = 3;
    } else {
        UiPos_SetVisible(&self->icon, 0);
    }
    AnimalRef_Destroy(&obj2);
}

// 0x020d2944
void FarmAnimal_ChickenResolveCollision(FarmAnimalK3 *self, s32 *px, s32 *py, void *scene) {
    MapObj *map = FarmAnimal_GetShownMap(self, scene);
    if (map == NULL) {
        return;
    }
    if (*px == self->x && *py == self->y) {
        return;
    }
    int x = *px >> 8;
    int y = *py >> 8;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        y -= 8;
        break;
    case 1:
        x += 7;
        break;
    case 2:
        y += 6;
        break;
    case 3:
        x -= 7;
        break;
    }
    int tx = x >> 3;
    int ty = y >> 3;
    int t;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
    case 2:
        t = (x - 7) >> 3;
        if ((u8)(Map_GetAttr(map, t, ty) & 0xb)) {
            *px += 0x100;
            if (*px > ((t + 1) * 8 + 7) << 8) {
                *px = ((t + 1) * 8 + 7) << 8;
            }
        }
        t = (x + 7) >> 3;
        if ((u8)(Map_GetAttr(map, t, ty) & 0xb)) {
            *px -= 0x100;
            if (*px < (t * 8 - 8) << 8) {
                *px = (t * 8 - 8) << 8;
            }
        }
        break;
    case 1:
    case 3:
        t = (y - 8) >> 3;
        if ((u8)(Map_GetAttr(map, tx, t) & 0xb)) {
            *py += 0x100;
            if (*py > ((t + 1) * 8 + 8) << 8) {
                *py = ((t + 1) * 8 + 8) << 8;
            }
        }
        t = (y + 6) >> 3;
        if ((u8)(Map_GetAttr(map, tx, t) & 0xb)) {
            *py -= 0x100;
            if (*py < (t * 8 - 7) << 8) {
                *py = (t * 8 - 7) << 8;
            }
        }
        break;
    }
    u8 attr = Map_GetAttr(map, tx, ty);
    if (!(attr & 0xb)) {
        int k = attr & 0xf0;
        if (k != 0x60 && k != 0x10) {
            return;
        }
    }
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        *py = ((ty + 1) * 8 + 8) << 8;
        return;
    case 1:
        *px = (tx * 8 - 8) << 8;
        return;
    case 2:
        *py = (ty * 8 - 7) << 8;
        return;
    case 3:
        *px = ((tx + 1) * 8 + 7) << 8;
        return;
    }
}


// 0x020d2bc4
void FarmAnimal_ChickenPet(FarmAnimalK3 *self, int a) {
}


// 0x020d2bc8
void FarmAnimal_ChickenSkipNight(FarmAnimalK3 *self, void *scene) {
    if (self->GetMap() != 1) {
        return;
    }
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc84((u16)obj.Data()->vfunc80());
    int h = (u32)obj.Data()->vfunc80() / 1500;
    s8 hour = GameClockObj()->GetTime() / 1500 % 24;
    do {
        h++;
        if (h % 3 == 0 && Weather_GetToday()) {
            obj.Data()->vfunc28(obj.Data()->vfunc24() - 1);
            obj.Data()->vfunc24();
            StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
            if (obj.Data()->vfunc10() == 0) {
                obj.Data()->vfunc70(1);
            }
        }
        if (h == 4) {
            obj.Data()->vfunc74(TRUE);
        }
        if (h == 5 && !Weather_GetToday()) {
            obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
            obj.Data()->vfunc24();
            StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
            if (obj.Data()->vfunc10() == 1 && Rand_Chance(30)) {
                obj.Data()->vfunc70(0);
            }
        }
        hour++;
        if (hour == 24) {
            hour = 0;
        }
    } while (hour != 6);
    AnimalRef_Destroy(&obj);
}

// 0x020d2e34
void FarmAnimal_ChickenHoldStill(FarmAnimalK3 *self) {
    Entity_SetAnimSet(self, 0);
    self->walkStep = 0;
    self->waitFrames = 0x78;
}


// 0x020d2e58
BOOL FarmAnimal_ChickenCanMilk(FarmAnimalK3 *self) {
    return FALSE;
}


// 0x020d2e60
BOOL FarmAnimal_ChickenCanShear(FarmAnimalK3 *self) {
    return FALSE;
}


// 0x020d2e68
BOOL FarmAnimal_ChickenCanBrush(FarmAnimalK3 *self) {
    return FALSE;
}


// 0x020d2e70
BOOL FarmAnimal_ChickenCanPickUp(FarmAnimalK3 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc10() == 2) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    if (obj.Data()->vfunc40()) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    Entity_SetAnimSet(self, 0);
    self->walkStep = 0;
    self->waitFrames = 0x78;
    AnimalRef_Destroy(&obj);
    return TRUE;
}


// 0x020d2f10
void FarmAnimal_ChickenMakePregnant(FarmAnimalK3 *self) {
}


// 0x020d2f14
void FarmAnimal_ChickenCure(FarmAnimalK3 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc70(0);
    obj.Data()->vfuncB8(0);
    obj.Data()->vfuncC0(0);
    StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    AnimalRef_Destroy(&obj);
}


// 0x020d2f98
void FarmAnimal_ChickenMilk(FarmAnimalK3 *self) {
}


// 0x020d2f9c
void FarmAnimal_ChickenNop58(FarmAnimalK3 *self) {
}


// 0x020d2fa0
void FarmAnimal_ChickenBrush(FarmAnimalK3 *self, void *scene) {
}


// 0x020d2fa4
void FarmAnimal_ChickenSetCare1(FarmAnimalK3 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc78(TRUE);
    AnimalRef_Destroy(&obj);
}


// 0x020d2fdc
void FarmAnimal_ChickenDrop(FarmAnimalK3 *self, void *scene) {
    self->walkStep = 0;
    self->waitFrames = 0;
    self->unk76 = 0;
    self->unk77 = 0;
    self->unk78 = 0;
    self->unk79 = 0;
    self->unk7B = 0;
    self->unk7C = 0;
    self->unk7E = 0;
    self->unk80 = 0;
    self->unk81 = 0;
    self->waitFrames = 0x3c;
    self->walkStep = 0x10;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfuncD0(0);
    obj.Data()->vfunc84(0);
    Sound_PlaySeq(obj.Data()->vfunc0C() == 0 ? 0xb1 : 0xb0, 2);
    Entity_SetObjPriority(self, 3);
    s32 x = self->x;
    s32 y = self->y;
    s8 n;
    for (s16 i = 0; i < 8; i++) {
        n = 0;
        if (Map_GetAttr(FarmAnimal_GetShownMap(self, scene), (x - 0x700) >> 11, (y - 0x400) >> 11) & 0xb) {
            x += 0x100;
            y += 0x100;
            n++;
        }
        if (Map_GetAttr(FarmAnimal_GetShownMap(self, scene), (x - 0x700) >> 11, (y + 0x400) >> 11) & 0xb) {
            x += 0x100;
            y -= 0x100;
            n++;
        }
        if (Map_GetAttr(FarmAnimal_GetShownMap(self, scene), (x + 0x700) >> 11, (y - 0x400) >> 11) & 0xb) {
            x -= 0x100;
            y += 0x100;
            n++;
        }
        if (Map_GetAttr(FarmAnimal_GetShownMap(self, scene), (x + 0x700) >> 11, (y + 0x400) >> 11) & 0xb) {
            x -= 0x100;
            y -= 0x100;
            n++;
        }
        if (n == 4) {
            x = FieldScene_GetEntity(scene, 0)->x;
            y = FieldScene_GetEntity(scene, 0)->y;
            break;
        }
    }
    Entity_SetFinePos(self, x, y);
    if (!obj.Data()->vfunc88()) {
        if (obj.Data()->vfunc10() == 0) {
            self->vfunc14(1, 0x3c);
        } else if (obj.Data()->vfunc10() == 1) {
            self->vfunc14(6, 0x3c);
        } else if (obj.Data()->vfunc10() == 2) {
            self->vfunc14(7, 0x3c);
        }
        obj.Data()->vfunc8C(TRUE);
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        GameVar_Add(0xb4, 1);
        int total = GameVar_Get(0xb4) + GameVar_Get(0xb6);
        if (total >= 50 && !GetEventFlag(0x6d)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6d, 0, 0, 0, 0, 0, 0, 0);
        } else if (total >= 350 && !GetEventFlag(0x6e)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6e, 0, 0, 0, 0, 0, 0, 0);
        } else if (total >= 900 && !GetEventFlag(0x6f)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6f, 0, 0, 0, 0, 0, 0, 0);
        }
    } else if (obj.Data()->vfunc10() == 2) {
        self->vfunc14(7, 0x3c);
    }
    AnimalRef_Destroy(&obj);
}

// 0x020d342c
void FarmAnimal_ChickenReturnToFarm(FarmAnimalK3 *self) {
    Entity_SetMap(self, 1);
    Entity_SetPixelPos(self, 0x290, 0x218);
}


// 0x020d3450
void FarmAnimal_ChickenHitByTool(FarmAnimalK3 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    EntityPos *pos = &g_GameData->entityPos[0];
    int px = pos->x;
    int py = pos->y;
    int tx = self->GetPixelX();
    int ty = self->GetPixelY();
    switch (pos->dir) {
    case 0:
        if (px - 8 > tx || px + 8 < tx || py - 0x18 > ty || py < ty) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 1:
        if (px > tx || px + 0x18 < tx || py + 8 < ty || py - 8 > ty) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 2:
        if (px - 8 > tx || px + 8 < tx || py > ty || py + 0x18 < ty) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 3:
        if (px - 0x18 > tx || px < tx || py + 8 < ty || py - 8 > ty) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    }
    obj.Data()->vfuncD0(1);
    if (obj.Data()->vfunc10() == 0) {
        obj.Data()->vfunc70(1);
    }
    obj.Data()->vfunc28(obj.Data()->vfunc24() - 40);
    obj.Data()->vfunc24();
    StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    if (obj.Data()->vfunc0C() == 0) {
        Entity_SetAnimSet(self, 3);
        Sound_PlaySeq(0xb2, 2);
    } else {
        Entity_SetAnimSet(self, 0);
        Sound_PlaySeq(0xb0, 2);
    }
    self->vfunc14(2, 0x3c);
    self->waitFrames = 0x3c;
    self->walkStep = 0x10;
    self->unk7B = 0;
    self->unk7E = 600;
    AnimalRef_Destroy(&obj);
}


// 0x020d3724
void FarmAnimal_ChickenAttacked(FarmAnimalK3 *self, int a) {
    AnimalRec *rec = &FA_REC(self->id);
    self->unk7E = 600;
    rec->unk4_0 = 1;
    if (rec->unk0_8 == 0) {
        rec->unk0_8 = 1;
    }
    Entity_SetAnimSet(self, 0);
    self->vfunc14(0, 0x3c);
    self->waitFrames = 0x3c;
    self->walkStep = 0x10;
    self->unk7B = 1;
    self->unk7E = 600;
}


// 0x020d37cc
void FarmAnimal_ChickenSendTo(FarmAnimalK3 *self, int x, int y) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfuncD0(2);
    self->waitFrames = 0;
    self->unk84 = x;
    self->unk86 = y;
    int t;
    if (obj.Data()->vfunc24() > 800) {
        t = 1500;
    } else if (obj.Data()->vfunc24() > 600) {
        t = 1200;
    } else if (obj.Data()->vfunc24() > 400) {
        t = 900;
    } else if (obj.Data()->vfunc24() > 200) {
        t = 600;
    } else {
        t = 300;
    }
    int r = Rand_UpTo(300);
    self->unk7C = r + t;
    AnimalRef_Destroy(&obj);
}


// 0x020d38cc
void FarmAnimal_ChickenSelect(FarmAnimalK3 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int r = obj.Data()->vfunc104();
    AnimalRef_Destroy(&obj);
    if (r != 0) {
        return;
    }
    self->vfunc14(2, 0x3c);
    Entity_SetAnimSet(self, 0);
    self->waitFrames = 0x3c;
    self->walkStep = 0x10;
}


// 0x020d3948
FarmAnimalK4 *FarmAnimal_DuckInit(FarmAnimalK4 *self, int id) {
    MovingEntity_Init(self, id);
    *(void **)self = vtbl_FarmAnimal;
    self->kind = 4;
    *(void **)self = vtbl_FarmAnimalDuck;
    self->walkStep = 0;
    self->waitFrames = 0;
    self->unk76 = 0;
    self->unk77 = 0;
    self->unk78 = 0;
    self->unk79 = 0;
    self->unk7B = 0;
    self->unk7C = 0;
    self->unk7E = 0;
    self->unk80 = 0;
    self->unk81 = 0;
    self->unk82 = 0;
    self->unk83 = 0;
    self->unk84 = 0;
    self->unk86 = 0;
    self->sprite.height = 0;
    self->sprite.objPriority = 0;
    self->sprite.shadow = 0;
    self->sprite.visFlags = 1;
    self->sprite.unkF = 0;
    self->sprite.anim.cells = NULL;
    self->icon.unk8 = 0;
    self->icon.unkC = 0;
    self->icon.unkD = 0;
    self->icon.unkE = 1;
    Entity_SetAnimSetDir(self, 0, 2);
    Entity_ClearPosFlags(self, 1);
    Entity_SetObjPriority(self, 3);
    self->unk4C = 1;
    Entity_SetPixelPosMap(self, self->GetPixelX(), self->GetPixelY(), self->GetMap());
    return self;
}

// 0x020d3a80
void FarmAnimal_DuckResetRecord(FarmAnimalK4 *self) {
    AnimalRec *rec = &FA_REC(self->id);
    rec->kind = 4;
    rec->growthDays = 0;
    rec->unk0_8 = 0;
    rec->unk0_11 = 0;
    rec->unk0_21 = 0;
    rec->unk0_31 = 0;
    rec->unk6_0 = 0;
    rec->unk6_1 = 0;
    rec->unk6_2 = 0;
    rec->birthDay = 0;
    rec->unk4_0 = 0;
    rec->unk4_3 = 0;
    rec->unk4_6 = 0;
    rec->productVariant = 0;
    rec->listStats[0] = 0;
    rec->listStats[1] = 0;
    rec->listStats[2] = 0;
    rec->listStats[3] = 0;
    rec->unkB_1 = 0;
    rec->unkE = 0;
    rec->b.flag0 = 0;
    rec->b.flag1 = 0;
    rec->b.flag2 = 0;
    rec->b.values[0] = 0;
    rec->b.values[1] = 0;
    rec->b.values[2] = 0;
}

// 0x020d3b8c
void FarmAnimal_DuckUpdate(FarmAnimalK4 *self, void *scene) {
    int hour;
    s32 x;
    s32 y;
    AnimalRec *rec = &FA_REC(self->id);
    EntityPos *pos;
    if (rec->unkB_1) {
        return;
    }
    FaClock clock;
    if (Map_IsIndoors(FieldScene_GetEntity(scene, 0)->GetMap()) ? FALSE : TRUE) {
        FarmAnimal_DuckTickOutdoors(self, scene);
    }
    if (self->id == Player_GetCarriedEntity()) {
        return;
    }
    MapObj *map = FarmAnimal_GetShownMap(self, scene);
    if (map == NULL) {
        return;
    }
    x = self->x;
    y = self->y;
    pos = g_GameData->entityPos;
    u8 d = Entity_GetPosConst(self)->dir;
    s32 px = pos->x << 8;
    s32 py = pos->y << 8;
    int k;
    hour = GameClockObj()->GetTime() / 1500 % 24;
    int a = Map_GetAttr(FarmAnimal_GetShownMap(self, scene), x >> 11, y >> 11) & 0xf0;
    if (a == 0x60 || a == 0x70) {
        self->unk83 = 1;
    }
    if (self->unk83 == 1) {
        if (self->unk80 == 1) {
            Entity_SetHeight(self, -0x400);
        }
        if (self->unk80 == 0x14) {
            Entity_SetHeight(self, -0x500);
        }
        if (self->unk80 == 0x28) {
            self->unk80 = 0;
        }
        self->unk80++;
    } else {
        self->unk80 = 0;
        Entity_SetHeight(self, 0);
        if (self->unk81 == 1) {
            self->unk81 = 0;
            Entity_SetAnimSet(self, 1);
        }
    }
    if ((y >> 8) >= 0x23a && (x >> 8) >= 0x230 && (x >> 8) <= 0x29e) {
        y -= 0x100;
        Entity_SetFinePos(self, x, y);
        Entity_SetDir(self, 0);
        Entity_SetAnimSet(self, 1);
        return;
    }
    switch (rec->unk4_0) {
    case 0: {
        if (self->waitFrames == 0) {
            u8 r = Rand_UpTo(99);
            if (rec->growthDays > 6) {
                int b = (hour >= 6 && hour <= 20) ? 0 : 12;
                u8 i = b + (rec->unk0_8 == 2 ? 6 : 0);
                if (r < ((u8 *)s_Duck_GrownMoveOdds)[i]) {
                    k = 0;
                } else if (r < ((u8 *)s_Duck_GrownMoveOdds)[i + 1]) {
                    k = 1;
                } else if (r < ((u8 *)s_Duck_GrownMoveOdds)[i + 2]) {
                    k = 1;
                } else if (r < ((u8 *)s_Duck_GrownMoveOdds)[i + 3]) {
                    k = 4;
                } else if (r < ((u8 *)s_Duck_GrownMoveOdds)[i + 4]) {
                    k = 2;
                } else if (r < ((u8 *)s_Duck_GrownMoveOdds)[i + 5]) {
                    k = 4;
                }
                self->waitFrames = ((u16 *)s_Duck_GrownMoveMin)[i + k] + Rand_UpTo(((u16 *)s_Duck_GrownMoveMore)[i + k]);
            } else {
                int b = (hour >= 6 && hour <= 20) ? 0 : 8;
                u8 i = b + (rec->unk0_8 == 2 ? 4 : 0);
                if (r < ((u8 *)s_Duck_DucklingMoveOdds)[i]) {
                    k = 0;
                } else if (r < ((u8 *)s_Duck_DucklingMoveOdds)[i + 1]) {
                    k = 1;
                } else if (r < ((u8 *)s_Duck_DucklingMoveOdds)[i + 2]) {
                    k = 1;
                } else if (r < ((u8 *)s_Duck_DucklingMoveOdds)[i + 3]) {
                    k = 2;
                }
                self->waitFrames = ((u16 *)s_Duck_DucklingMoveMin)[i + k] + Rand_UpTo(((u16 *)s_Duck_DucklingMoveMore)[i + k]);
            }
            Entity_SetDir(self, Rand_UpTo(3));
            Entity_SetAnimSet(self, k);
            self->walkStep = 0;
        }
        if (self->walkStep < 0x10) {
            if (self->unk83 == 1) {
                if (rec->growthDays > 6) {
                    Entity_SetAnimSet(self, 4);
                    if (self->animSet == 4) {
                        switch (Entity_GetPosConst(self)->dir) {
                        case 0:
                            y -= 0x100;
                            break;
                        case 1:
                            x += 0x100;
                            break;
                        case 2:
                            y += 0x100;
                            break;
                        case 3:
                            x -= 0x100;
                            break;
                        }
                        self->unk81 = 1;
                    }
                } else {
                    Entity_SetAnimSet(self, 2);
                    if (self->animSet == 2) {
                        switch (Entity_GetPosConst(self)->dir) {
                        case 0:
                            y -= 0x100;
                            break;
                        case 1:
                            x += 0x100;
                            break;
                        case 2:
                            y += 0x100;
                            break;
                        case 3:
                            x -= 0x100;
                            break;
                        }
                        self->unk81 = 1;
                    }
                }
            } else if (self->animSet == 1) {
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                    y -= 0x100;
                    break;
                case 1:
                    x += 0x100;
                    break;
                case 2:
                    y += 0x100;
                    break;
                case 3:
                    x -= 0x100;
                    break;
                }
            }
            FarmAnimal_DuckResolveCollision(self, &x, &y, scene);
            self->walkStep++;
        } else {
            self->waitFrames--;
        }
        break;
    }
    case 2:
        if (self->waitFrames == 0) {
            s32 tx = self->unk84 << 8;
            s32 ty = self->unk86 << 8;
            if (x - 0x1000 <= tx && x + 0x1000 >= tx && y - 0x1000 <= ty && y + 0x1000 >= ty) {
                self->unk7C = 0;
            }
            self->waitFrames = 1;
            self->walkStep = 0;
            Entity_SetAnimSet(self, 1);
            Map_ChooseStepDir(FarmAnimal_GetShownMap(self, scene), x, y, tx, ty, &d, 0xb, 0x10, 0xff);
            Entity_SetDir(self, d);
        }
        if (self->walkStep < 0x10) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= 0x100;
                break;
            case 1:
                x += 0x100;
                break;
            case 2:
                y += 0x100;
                break;
            case 3:
                x -= 0x100;
                break;
            }
            FarmAnimal_DuckResolveCollision(self, &x, &y, scene);
            self->walkStep++;
        } else {
            self->waitFrames--;
        }
        if (self->unk7C) {
            self->unk7C--;
        } else {
            self->waitFrames = 0;
            self->walkStep = 0;
            rec->unk4_0 = 0;
        }
        break;
    case 1:
        if (self->waitFrames == 0) {
            self->waitFrames = 1;
            self->walkStep = 0;
            Entity_SetAnimSet(self, 1);
            if (!self->unk7B) {
                Map_ChooseStepDirOtherAxis(map, x, y, px, py, &d, 0xb, 0x10, 0xff);
            } else {
                EntityPos *e = g_GameData->entityPos;
                EntityPos *p = e + 0xaf;
                Map_ChooseStepDirOtherAxis(map, x, y, p->x << 8, p->y << 8, &d, 0xb, 0x10, 0xff);
            }
            Entity_SetDir(self, d);
        }
        if (self->walkStep < 0x10) {
            if (self->unk83 == 1) {
                if (rec->growthDays > 6) {
                    Entity_SetAnimSet(self, 4);
                    if (self->animSet == 4) {
                        switch (Entity_GetPosConst(self)->dir) {
                        case 0:
                            y -= 0x100;
                            break;
                        case 1:
                            x += 0x100;
                            break;
                        case 2:
                            y += 0x100;
                            break;
                        case 3:
                            x -= 0x100;
                            break;
                        }
                        self->unk81 = 1;
                    }
                } else {
                    Entity_SetAnimSet(self, 2);
                    if (self->animSet == 2) {
                        switch (Entity_GetPosConst(self)->dir) {
                        case 0:
                            y -= 0x100;
                            break;
                        case 1:
                            x += 0x100;
                            break;
                        case 2:
                            y += 0x100;
                            break;
                        case 3:
                            x -= 0x100;
                            break;
                        }
                        self->unk81 = 1;
                    }
                }
            } else if (self->animSet == 1) {
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                    y -= 0x100;
                    break;
                case 1:
                    x += 0x100;
                    break;
                case 2:
                    y += 0x100;
                    break;
                case 3:
                    x -= 0x100;
                    break;
                }
            }
            FarmAnimal_DuckResolveCollision(self, &x, &y, scene);
            self->walkStep++;
        } else {
            self->waitFrames--;
        }
        if (self->unk7E) {
            self->unk7E--;
        } else {
            self->waitFrames = 0;
            self->walkStep = 0;
            rec->unk4_0 = 0;
        }
        break;
    }
    Entity_SetFinePos(self, x, y);
}

// 0x020d4670
void FarmAnimal_DuckAnimate(FarmAnimalK4 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int r = obj.Data()->vfunc104();
    AnimalRef_Destroy(&obj);
    if (r != 0) {
        return;
    }
    if (FarmAnimal_GetShownMap(self, scene) == NULL) {
        return;
    }
    Entity_Animate(self, 0);
    MovingEntity_UpdateIcon(self);
    int cur = Player_GetCarriedEntity();
    if (self->id != cur) {
        return;
    }
    Entity_SetAnimSet(self, FA_REC(self->id).growthDays > 6 ? 4 : 2);
    Entity_SetDir(self, Entity_GetPosConst(FieldScene_GetEntity(scene, 0))->dir);
}


// 0x020d4754
void FarmAnimal_DuckTickOutdoors(FarmAnimalK4 *self, void *scene) {
    if (self->GetMap() != 1) {
        return;
    }
    int cur = Player_GetCarriedEntity();
    if (self->id == cur) {
        return;
    }
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc84((u16)(obj.Data()->vfunc80() + 1));
    u32 t = obj.Data()->vfunc80();
    if (t % 4500 == 0 && Weather_GetToday()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (obj.Data()->vfunc10() == 0) {
            obj.Data()->vfunc70(1);
        }
    }
    if (t == 6000) {
        obj.Data()->vfunc74(TRUE);
    }
    if (t == 7500 && !Weather_GetToday()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (obj.Data()->vfunc10() == 1 && Rand_Chance(30)) {
            obj.Data()->vfunc70(0);
        }
    }
    AnimalRef_Destroy(&obj);
}

// 0x020d497c
void FarmAnimal_DuckDraw(FarmAnimalK4 *self, MapObj *map) {
    if (map->id == FaRecAt(self->id)->b.values[0] && FaRecAt(self->id)->b.flag0) {
        SpriteMgr_Add(g_SpriteMgr, 3, FarmAnimalIcon_GetBaseY(&self->icon), (MapSprite *)&self->icon, 1);
    }
    if (FA_REC(self->id).unkB_1) {
        return;
    }
    if (self->unk83) {
        self->unk1D = 0;
        SpriteMgr_Add(g_SpriteMgr, 3, MapSprite_GetBaseY(&self->sprite), &self->sprite, 0);
        SpriteAnim_TickOnce(&self->sprite.anim);
        if (self->sprite.anim.timer == 0) {
            self->sprite.visFlags &= ~1;
        }
    } else {
        AnimalObj obj;
        AnimalRef_Init(&obj, self->id);
        self->unk1D = obj.Data()->vfunc0C() == 0 ? 2 : 1;
        AnimalRef_Destroy(&obj);
    }
    Entity_Draw(self, map, MapSprite_GetBaseY((MapSprite *)&self->x), 3);
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY((MapSprite *)self->unk40), 3);
}

// 0x020d4af4
void FarmAnimal_DuckNewDay(FarmAnimalK4 *self, void *scene) {
    self->onSubMap = 0;
    self->onMainMap = 0;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfunc84(0);
    obj.Data()->vfunc78(FALSE);
    int age = obj.Data()->vfuncA8();
    int p = 0;
    if (age > 0x1e0) {
        p = 0x5a;
    } else if (age > 0x1a4) {
        p = 0x1e;
    } else if (age > 0x168) {
        p = 5;
    }
    if (Rand_Chance(p)) {
        obj.Data()->vfunc70(4);
        AnimalRef_Destroy(&obj);
        return;
    }
    if (obj.Data()->vfunc10() == 5) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfuncAC(obj.Data()->vfuncA8() + 1);
    obj.Data()->vfuncA8();
    if (!obj.Data()->vfunc88()) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 2);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    }
    obj.Data()->vfunc8C(FALSE);
    if (obj.Data()->vfunc44()) {
        obj.Data()->vfuncB0();
        if (obj.Data()->vfunc10() == 1 && Rand_Chance(70)) {
            obj.Data()->vfunc70(0);
            obj.Data()->vfuncB8(0);
        }
        obj.Data()->vfunc74(FALSE);
    } else if (obj.Data()->vfunc10() == 0 && Rand_Chance(70)) {
        obj.Data()->vfunc70(1);
        obj.Data()->vfuncB8(0);
    }
    obj.Data()->vfuncE0(FALSE);
    obj.Data()->vfunc68(FALSE);
    if (obj.Data()->vfunc10() == 0) {
        obj.Data()->vfuncB8(0);
        obj.Data()->vfuncC0(0);
        if (obj.Data()->vfuncE8()) {
            if (!obj.Data()->vfuncDC()) {
                obj.Data()->vfuncE0(TRUE);
                obj.Data()->vfuncE4(TRUE);
                obj.Data()->vfunc68(TRUE);
                Unk61ECRec *b = g_GameData->unk61EC;
                if (b[12].flag) {
                    int px = b[12].pos.x * 16;
                    int py = b[12].pos.y * 16;
                    if (self->GetPixelX() > px && self->GetPixelX() < px + 0x30 && self->GetPixelY() > py && self->GetPixelY() < py + 0x40) {
                        obj.Data()->vfuncEC(self->GetMap(), px + 0x2c, self->GetPixelY());
                    } else if (self->GetPixelX() > 0xa8 && self->GetPixelX() < 0xdf && self->GetPixelY() > 0x1f9 && self->GetPixelY() < 0x234) {
                        obj.Data()->vfuncEC(self->GetMap(), 0xdf, self->GetPixelY());
                    } else {
                        obj.Data()->vfuncEC(self->GetMap(), self->GetPixelX(), self->GetPixelY());
                    }
                } else if (self->GetPixelX() > 0xa8 && self->GetPixelX() < 0xdf && self->GetPixelY() > 0x1f9 && self->GetPixelY() < 0x234) {
                    obj.Data()->vfuncEC(self->GetMap(), 0xdf, self->GetPixelY());
                } else {
                    obj.Data()->vfuncEC(self->GetMap(), self->GetPixelX(), self->GetPixelY());
                }
            } else {
                obj.Data()->vfuncE4(FALSE);
            }
        }
    } else if (obj.Data()->vfunc10() == 1) {
        if (Rand_Chance(((u8 *)s_Duck_FallsIllChance)[obj.Data()->vfuncB4()])) {
            obj.Data()->vfunc70(2);
            obj.Data()->vfuncB8(0);
        }
        obj.Data()->vfuncB8(obj.Data()->vfuncB4() + 1);
        obj.Data()->vfuncB4();
    } else if (obj.Data()->vfunc10() == 2) {
        obj.Data()->vfunc28(obj.Data()->vfunc24() - 4);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        if (Rand_Chance(((u8 *)s_Duck_DiesIllChance)[obj.Data()->vfuncBC()])) {
            obj.Data()->vfunc70(3);
            obj.Data()->vfuncC0(0);
        }
        obj.Data()->vfuncC0(obj.Data()->vfuncBC() + 1);
        obj.Data()->vfuncBC();
    }
    MapObj *map = FieldScene_GetMap(scene, 0);
    if (map) {
        self->vfunc20(map, 0, scene);
    }
    AnimalRef_Destroy(&obj);
}


/* K4 vfunc20 (twin of 0x020d25bc). The second def `prio = 1` stops constant propagation (and r11, r4, #0xff); the `!= 0` test with the stores in the else arm schedules the predicated strbeq before `moveq r6, r4` [XN]. */
// 0x020d545c
void FarmAnimal_DuckLoadGfx(FarmAnimalK4 *self, MapObj *unused, int mainScreen, void *scene) {
    AnimalObj obj2;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int r = obj.Data()->vfunc104();
    AnimalRef_Destroy(&obj);
    if (r) {
        return;
    }
    AnimalRef_Init(&obj2, self->id);
    MapObj *m = FieldScene_GetMapConst(scene, mainScreen);
    int mapId = m ? m->id : -1;
    BOOL again = FALSE;
    int anim = 0;
    int prio = 1;
    if (obj2.Data()->vfunc0C() != 0) {
        prio = 1;
    } else {
        self->unk1D = 2;
        anim = prio;
    }
    if (mainScreen && Player_GetCarriedEntity() == self->id) {
        Entity_SetMap(self, mapId);
        Entity_SetFineX(self, FieldScene_GetEntity(scene, 0)->x);
        Entity_SetFineY(self, FieldScene_GetEntity(scene, 0)->y);
        Entity_SetHeight(self, 0x1400);
        self->onMainMap = 0;
        if (self->onSubMap) {
            SpriteGfx_Release(g_SpriteGfxCache, 2, anim + 0x13, 0);
            ObjCharSlots_FreeOne(g_ObjCharSlotsSub, ((MapSpriteAnim *)&self->cellAnim)->tile);
            self->onSubMap = 0;
        }
        mainScreen = 0;
        again = TRUE;
    }

    for (;;) {
        MapObj *m2 = FieldScene_GetMapConst(scene, mainScreen);
        mapId = m2 ? m2->id : -1;
        if (mapId == self->GetMap()) {
            if (mainScreen) {
                if (!self->onSubMap) {
                    Entity_LoadAnimalGfx(self, anim + 0x13, mainScreen);
                } else {
                    SpriteGfx_ReuseAnimal(anim + 0x13, (MapSpriteAnim *)&self->cellAnim, mainScreen);
                }
                self->onMainMap = 1;
            } else {
                if (!self->onMainMap) {
                    Entity_LoadAnimalGfx(self, anim + 0x13, mainScreen);
                } else {
                    SpriteGfx_ReuseAnimal(anim + 0x13, (MapSpriteAnim *)&self->cellAnim, mainScreen);
                }
                self->onSubMap = 1;
            }
            Entity_SetDir(self, Entity_GetPosConst(self)->dir);
            Entity_SetAnimSet(self, 0);
            self->unk1D = prio;
            SpriteAnim_InitFromData(s_HeadSignCells[4], &self->sprite.anim);
            self->sprite.x = self->sprite.y = self->sprite.height = 0;
            SpriteAnim_Play(&self->sprite.anim, 0, 0);
            self->sprite.objPriority = 3;
            UiPos_SetShown(&self->sprite, 0);
        } else {
            if (mainScreen) {
                self->onMainMap = 0;
            } else {
                self->onSubMap = 0;
            }
        }
        UiPos_SetShown((MapSprite *)&self->x, self->onMainMap || self->onSubMap);
        self->vfunc18();
        if (!again) {
            break;
        }
        mainScreen = 1;
        again = FALSE;
    }
    self->walkStep = 0;
    self->waitFrames = 0;
    self->unk76 = 0;
    self->unk77 = 0;
    self->unk78 = 0;
    self->unk79 = 0;
    self->unk7B = 0;
    self->unk7C = 0;
    self->unk7E = 0;
    self->unk80 = 0;
    self->unk81 = 0;
    obj2.Data()->vfuncD0(0);
    if (obj2.Data()->vfunc3C() && mapId == obj2.Data()->vfunc5C()) {
        Item it = Item(obj2.Data()->vfunc54(-1));
        IconOam_Load(EggItem_GetSpriteIndex(it.id), &self->icon);
        UiPos_SetVisible(&self->icon, 1);
        self->icon.x = obj2.Data()->vfunc60() << 8;
        self->icon.y = obj2.Data()->vfunc64() << 8;
        self->icon.unkC = 3;
    } else {
        UiPos_SetVisible(&self->icon, 0);
    }
    AnimalRef_Destroy(&obj2);
}

// 0x020d583c
void FarmAnimal_DuckResolveCollision(FarmAnimalK4 *self, s32 *px, s32 *py, void *scene) {
    MapObj *map = FarmAnimal_GetShownMap(self, scene);
    if (map == NULL) {
        return;
    }
    if (*px == self->x && *py == self->y) {
        return;
    }
    int x = *px >> 8;
    int y = *py >> 8;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        y -= 8;
        break;
    case 1:
        x += 7;
        break;
    case 2:
        y += 6;
        break;
    case 3:
        x -= 7;
        break;
    }
    int tx = x >> 3;
    int ty = y >> 3;
    int t;
    int w = Map_GetAttr(map, tx, ty) & 0xf0;
    if (w == 0x60 || w == 0x70) {
        self->unk83 = 1;
        return;
    }
    self->unk83 = 0;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
    case 2:
        t = (x - 7) >> 3;
        if ((u8)(Map_GetAttr(map, t, ty) & 0xb)) {
            *px += 0x100;
            if (*px > ((t + 1) * 8 + 7) << 8) {
                *px = ((t + 1) * 8 + 7) << 8;
            }
        }
        t = (x + 7) >> 3;
        if ((u8)(Map_GetAttr(map, t, ty) & 0xb)) {
            *px -= 0x100;
            if (*px < (t * 8 - 8) << 8) {
                *px = (t * 8 - 8) << 8;
            }
        }
        break;
    case 1:
    case 3:
        t = (y - 8) >> 3;
        if ((u8)(Map_GetAttr(map, tx, t) & 0xb)) {
            *py += 0x100;
            if (*py > ((t + 1) * 8 + 8) << 8) {
                *py = ((t + 1) * 8 + 8) << 8;
            }
        }
        t = (y + 6) >> 3;
        if ((u8)(Map_GetAttr(map, tx, t) & 0xb)) {
            *py -= 0x100;
            if (*py < (t * 8 - 7) << 8) {
                *py = (t * 8 - 7) << 8;
            }
        }
        break;
    }
    u8 attr = Map_GetAttr(map, tx, ty);
    if (!(attr & 0xb)) {
        int k = attr & 0xf0;
        if (k != 0x10) {
            return;
        }
    }
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        *py = ((ty + 1) * 8 + 8) << 8;
        return;
    case 1:
        *px = (tx * 8 - 8) << 8;
        return;
    case 2:
        *py = (ty * 8 - 7) << 8;
        return;
    case 3:
        *px = ((tx + 1) * 8 + 7) << 8;
        return;
    }
}

// 0x020d5ae8
void FarmAnimal_DuckPet(FarmAnimalK4 *self, int a) {
}


// 0x020d5aec
void FarmAnimal_DuckSkipNight(FarmAnimalK4 *self, void *scene) {
    if (self->GetMap() != 1) {
        return;
    }
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc84((u16)obj.Data()->vfunc80());
    int h = (u32)obj.Data()->vfunc80() / 1500;
    s8 hour = GameClockObj()->GetTime() / 1500 % 24;
    do {
        h++;
        if (h % 3 == 0 && Weather_GetToday()) {
            obj.Data()->vfunc28(obj.Data()->vfunc24() - 1);
            obj.Data()->vfunc24();
            StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
            if (obj.Data()->vfunc10() == 0) {
                obj.Data()->vfunc70(1);
            }
        }
        if (h == 4) {
            obj.Data()->vfunc74(TRUE);
        }
        if (h == 5 && !Weather_GetToday()) {
            obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
            obj.Data()->vfunc24();
            StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
            if (obj.Data()->vfunc10() == 1 && Rand_Chance(30)) {
                obj.Data()->vfunc70(0);
            }
        }
        hour++;
        if (hour == 24) {
            hour = 0;
        }
    } while (hour != 6);
    AnimalRef_Destroy(&obj);
}

// 0x020d5d58
void FarmAnimal_DuckHoldStill(FarmAnimalK4 *self) {
    Entity_SetAnimSet(self, 0);
    self->walkStep = 0;
    self->waitFrames = 0x78;
}


// 0x020d5d7c
BOOL FarmAnimal_DuckCanMilk(FarmAnimalK4 *self) {
    return FALSE;
}


// 0x020d5d84
BOOL FarmAnimal_DuckCanShear(FarmAnimalK4 *self) {
    return FALSE;
}


// 0x020d5d8c
BOOL FarmAnimal_DuckCanBrush(FarmAnimalK4 *self) {
    return FALSE;
}


// 0x020d5d94
BOOL FarmAnimal_DuckCanPickUp(FarmAnimalK4 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc10() == 2) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    if (obj.Data()->vfunc40()) {
        AnimalRef_Destroy(&obj);
        return FALSE;
    }
    Entity_SetAnimSet(self, 0);
    self->walkStep = 0;
    self->waitFrames = 0x78;
    AnimalRef_Destroy(&obj);
    return TRUE;
}


// 0x020d5e34
void FarmAnimal_DuckMakePregnant(FarmAnimalK4 *self) {
}


// 0x020d5e38
void FarmAnimal_DuckCure(FarmAnimalK4 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc70(0);
    obj.Data()->vfuncB8(0);
    obj.Data()->vfuncC0(0);
    StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    AnimalRef_Destroy(&obj);
}


// 0x020d5ebc
void FarmAnimal_DuckMilk(FarmAnimalK4 *self) {
}


// 0x020d5ec0
void FarmAnimal_DuckNop58(FarmAnimalK4 *self) {
}


// 0x020d5ec4
void FarmAnimal_DuckBrush(FarmAnimalK4 *self, void *scene) {
}


// 0x020d5ec8
void FarmAnimal_DuckSetCare1(FarmAnimalK4 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfunc78(TRUE);
    AnimalRef_Destroy(&obj);
}


// 0x020d5f00
void FarmAnimal_DuckDrop(FarmAnimalK4 *self, void *scene) {
    self->walkStep = 0;
    self->waitFrames = 0;
    self->unk76 = 0;
    self->unk77 = 0;
    self->unk78 = 0;
    self->unk79 = 0;
    self->unk7B = 0;
    self->unk7C = 0;
    self->unk7E = 0;
    self->unk80 = 0;
    self->unk81 = 0;
    self->waitFrames = 0x3c;
    self->walkStep = 0x10;
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    obj.Data()->vfuncD0(0);
    obj.Data()->vfunc84(0);
    Sound_PlaySeq(obj.Data()->vfunc0C() == 0 ? 0xb3 : 0xb0, 2);
    Entity_SetObjPriority(self, 3);
    if (self->GetMap() == 1) {
        int a = Map_GetAttr(FarmAnimal_GetShownMap(self, scene), self->x >> 11, self->y >> 11) & 0xf0;
        if (a == 0x60 || a == 0x70) {
            Sound_PlaySeq(0xa8, 3);
            self->sprite.x = self->x;
            self->sprite.y = self->y;
            UiPos_SetShown(&self->sprite, 1);
            SpriteAnim_Play(&self->sprite.anim, 0, 0);
            self->sprite.objPriority = 3;
            self->unk83 = 1;
        } else {
            self->unk83 = 0;
        }
    }
    s32 x = self->x;
    s32 y = self->y;
    s8 n;
    for (s16 i = 0; i < 8; i++) {
        n = 0;
        if (Map_GetAttr(FarmAnimal_GetShownMap(self, scene), (x - 0x700) >> 11, (y - 0x400) >> 11) & 0xa) {
            x += 0x100;
            y += 0x100;
            n++;
        }
        if (Map_GetAttr(FarmAnimal_GetShownMap(self, scene), (x - 0x700) >> 11, (y + 0x400) >> 11) & 0xa) {
            x += 0x100;
            y -= 0x100;
            n++;
        }
        if (Map_GetAttr(FarmAnimal_GetShownMap(self, scene), (x + 0x700) >> 11, (y - 0x400) >> 11) & 0xa) {
            x -= 0x100;
            y += 0x100;
            n++;
        }
        if (Map_GetAttr(FarmAnimal_GetShownMap(self, scene), (x + 0x700) >> 11, (y + 0x400) >> 11) & 0xa) {
            x -= 0x100;
            y -= 0x100;
            n++;
        }
        if (n == 4) {
            x = FieldScene_GetEntity(scene, 0)->x;
            y = FieldScene_GetEntity(scene, 0)->y;
            break;
        }
    }
    Entity_SetFinePos(self, x, y);
    if (!obj.Data()->vfunc88()) {
        if (obj.Data()->vfunc10() == 0) {
            self->vfunc14(1, 0x3c);
        } else if (obj.Data()->vfunc10() == 1) {
            self->vfunc14(6, 0x3c);
        } else if (obj.Data()->vfunc10() == 2) {
            self->vfunc14(7, 0x3c);
        }
        obj.Data()->vfunc8C(TRUE);
        obj.Data()->vfunc28(obj.Data()->vfunc24() + 1);
        obj.Data()->vfunc24();
        StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
        GameVar_Add(0xb4, 1);
        int total = GameVar_Get(0xb4) + GameVar_Get(0xb6);
        if (total >= 50 && !GetEventFlag(0x6d)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6d, 0, 0, 0, 0, 0, 0, 0);
        } else if (total >= 350 && !GetEventFlag(0x6e)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6e, 0, 0, 0, 0, 0, 0, 0);
        } else if (total >= 900 && !GetEventFlag(0x6f)) {
            ScriptMgr_RunScript((u8 *)scene + 8, 0x6f, 0, 0, 0, 0, 0, 0, 0);
        }
    } else if (obj.Data()->vfunc10() == 2) {
        self->vfunc14(7, 0x3c);
    }
    AnimalRef_Destroy(&obj);
}

// 0x020d63f4
void FarmAnimal_DuckReturnToFarm(FarmAnimalK4 *self) {
    Entity_SetMap(self, 1);
    Entity_SetPixelPos(self, 0x290, 0x218);
}

// 0x020d6418
void FarmAnimal_DuckHitByTool(FarmAnimalK4 *self, void *scene) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    EntityPos *pos = &g_GameData->entityPos[0];
    int px = pos->x;
    int py = pos->y;
    int tx = self->GetPixelX();
    int ty = self->GetPixelY();
    switch (pos->dir) {
    case 0:
        if (px - 8 > tx || px + 8 < tx || py - 0x18 > ty || py < ty) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 1:
        if (px > tx || px + 0x18 < tx || py + 8 < ty || py - 8 > ty) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 2:
        if (px - 8 > tx || px + 8 < tx || py > ty || py + 0x18 < ty) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    case 3:
        if (px - 0x18 > tx || px < tx || py + 8 < ty || py - 8 > ty) {
            AnimalRef_Destroy(&obj);
            return;
        }
        break;
    }
    obj.Data()->vfuncD0(1);
    if (obj.Data()->vfunc10() == 0) {
        obj.Data()->vfunc70(1);
    }
    obj.Data()->vfunc28(obj.Data()->vfunc24() - 40);
    obj.Data()->vfunc24();
    StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
    if (obj.Data()->vfunc0C() == 0) {
        Entity_SetAnimSet(self, 3);
        Sound_PlaySeq(0xb4, 2);
    } else {
        Entity_SetAnimSet(self, 0);
        Sound_PlaySeq(0xb0, 2);
    }
    self->vfunc14(2, 0x3c);
    self->waitFrames = 0x3c;
    self->walkStep = 0x10;
    self->unk7B = 0;
    self->unk7E = 600;
    AnimalRef_Destroy(&obj);
}

// 0x020d66ec
void FarmAnimal_DuckAttacked(FarmAnimalK4 *self, int a) {
    AnimalRec *rec = &FA_REC(self->id);
    rec->unk4_0 = 1;
    if (rec->unk0_8 == 0) {
        rec->unk0_8 = 1;
    }
    Entity_SetAnimSet(self, 0);
    self->vfunc14(0, 0x3c);
    self->waitFrames = 0x3c;
    self->walkStep = 0x10;
    self->unk7B = 1;
    self->unk7E = 600;
}


// 0x020d678c
void FarmAnimal_DuckSendTo(FarmAnimalK4 *self, int x, int y) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    if (obj.Data()->vfunc104()) {
        AnimalRef_Destroy(&obj);
        return;
    }
    obj.Data()->vfuncD0(2);
    self->waitFrames = 0;
    self->unk84 = x;
    self->unk86 = y;
    int t;
    if (obj.Data()->vfunc24() > 800) {
        t = 1500;
    } else if (obj.Data()->vfunc24() > 600) {
        t = 1200;
    } else if (obj.Data()->vfunc24() > 400) {
        t = 900;
    } else if (obj.Data()->vfunc24() > 200) {
        t = 600;
    } else {
        t = 300;
    }
    int r = Rand_UpTo(300);
    self->unk7C = r + t;
    AnimalRef_Destroy(&obj);
}

// 0x020d688c
void FarmAnimal_DuckSelect(FarmAnimalK4 *self) {
    AnimalObj obj;
    AnimalRef_Init(&obj, self->id);
    int r = obj.Data()->vfunc104();
    AnimalRef_Destroy(&obj);
    if (r != 0) {
        return;
    }
    self->vfunc14(2, 0x3c);
    Entity_SetAnimSet(self, 0);
    self->waitFrames = 0x3c;
    self->walkStep = 0x10;
}

// 0x020d6908
FarmAnimal *FarmAnimalNone_DeletingDtor(FarmAnimal *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}


// 0x020d6924
FarmAnimal *FarmAnimalNone_Dtor(FarmAnimal *self) {
    Entity_DtorBase(self);
    return self;
}


// 0x020d6938
FarmAnimalK4 *FarmAnimal_DuckDeletingDtor(FarmAnimalK4 *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}


// 0x020d6954
FarmAnimalK4 *FarmAnimal_DuckDtor(FarmAnimalK4 *self) {
    Entity_DtorBase(self);
    return self;
}


// 0x020d6968
FarmAnimalK3 *FarmAnimal_ChickenDeletingDtor(FarmAnimalK3 *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}


// 0x020d6984
FarmAnimalK3 *FarmAnimal_ChickenDtor(FarmAnimalK3 *self) {
    Entity_DtorBase(self);
    return self;
}


// 0x020d6998
FarmAnimalK2 *FarmAnimal_SheepDeletingDtor(FarmAnimalK2 *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}


// 0x020d69b4
FarmAnimalK2 *FarmAnimal_SheepDtor(FarmAnimalK2 *self) {
    Entity_DtorBase(self);
    return self;
}


// 0x020d69c8
FarmAnimalK1 *FarmAnimal_CowDeletingDtor(FarmAnimalK1 *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}


// 0x020d69e4
FarmAnimalK1 *FarmAnimal_CowDtor(FarmAnimalK1 *self) {
    Entity_DtorBase(self);
    return self;
}


// 0x020d69f8
FarmAnimal *FarmAnimal_DeletingDtor(FarmAnimal *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}


// 0x020d6a14
void FarmAnimal_CowSetGrowth(FarmAnimalK1 *self, int age, u8 k) {
    FA_REC(self->id).growthDays = age;
    FaRecAt(*(volatile int *)&self->id)->a.k1.unk0 = k;
}

// 0x020d6a80
u8 FarmAnimal_CowGetFlag82(FarmAnimalK1 *self) {
    return self->unk82;
}


// 0x020d6a88
void FarmAnimal_CowSetFlag82(FarmAnimalK1 *self, int v) {
    self->unk82 = v;
}


// 0x020d6a90
void FarmAnimal_CowSetPlayerRiding(FarmAnimalK1 *self, int v) {
    self->unk83 = v;
}


// 0x020d6a98
void FarmAnimal_SheepSetGrowth(FarmAnimalK2 *self, int age) {
    FA_REC(self->id).growthDays = age;
}


// 0x020d6ad4
u8 FarmAnimal_SheepGetFlag82(FarmAnimalK2 *self) {
    return self->unk82;
}


// 0x020d6adc
void FarmAnimal_SheepSetFlag82(FarmAnimalK2 *self, int v) {
    self->unk82 = v;
}


// 0x020d6ae4
void FarmAnimal_SheepSetPlayerRiding(FarmAnimalK2 *self, int v) {
    self->unk83 = v;
}


// 0x020d6aec
void FarmAnimal_ChickenBump(FarmAnimalK3 *self) {
}


// 0x020d6af0
void FarmAnimal_ChickenHearBell(FarmAnimalK3 *self, int a) {
}


// 0x020d6af4
void FarmAnimal_ChickenHearBellAt(FarmAnimalK3 *self, int a, int b, int c, int d) {
}


// 0x020d6af8
void FarmAnimal_ChickenSetGrowth(FarmAnimalK3 *self, int age) {
    FA_REC(self->id).growthDays = age;
}


// 0x020d6b34
u8 FarmAnimal_ChickenGetFlag82(FarmAnimalK3 *self) {
    return self->unk82;
}


// 0x020d6b3c
void FarmAnimal_ChickenSetFlag82(FarmAnimalK3 *self, int v) {
    self->unk82 = v;
}


// 0x020d6b44
void FarmAnimal_DuckBump(FarmAnimalK4 *self) {
}


// 0x020d6b48
void FarmAnimal_DuckHearBell(FarmAnimalK4 *self, int a) {
}


// 0x020d6b4c
void FarmAnimal_DuckHearBellAt(FarmAnimalK4 *self, int a, int b, int c, int d) {
}


// 0x020d6b50
void FarmAnimal_DuckSetGrowth(FarmAnimalK4 *self, int age) {
    FA_REC(self->id).growthDays = age;
}


// 0x020d6b8c
u8 FarmAnimal_DuckGetFlag82(FarmAnimalK4 *self) {
    return self->unk82;
}


// 0x020d6b94
void FarmAnimal_DuckSetFlag82(FarmAnimalK4 *self, int v) {
    self->unk82 = v;
}


// 0x020d6b9c
void FarmAnimal_BaseSetGrowth(FarmAnimal *self, int a, int b) {
}


// 0x020d6ba0
/* SpriteWorkMgr reset; belongs to the next TU (src/sprite_work_020d6bd8.cpp, see its comment). */
void SpriteWork_Reset(SpriteWorkMgr *self) {
    for (int i = 0; i < 84; i++) {
        SpriteWork_WorkerReset(self->workers[i]);
    }
    self->unk15C = 0;
    g_SpriteWork_WorkerJobWater_0 = 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void FarmAnimalNone_Dtor(void);
void FarmAnimalNone_DeletingDtor(void);
void FarmAnimal_BaseUpdate(void);
void FarmAnimal_BaseAnimate(void);
void FarmAnimal_BaseDraw(void);
void MovingEntity_ShowIcon(void);
void MovingEntity_HideIcon(void);
void FarmAnimal_BaseResetRecord(void);
void FarmAnimal_BaseLoadGfx(void);
void FarmAnimal_BaseNewDay(void);
void FarmAnimal_BasePet(void);
void FarmAnimal_BaseDrop(void);
void FarmAnimal_BaseReturnToFarm(void);
void FarmAnimal_BaseSkipNight(void);
void FarmAnimal_BaseHoldStill(void);
void FarmAnimal_BaseCanMilk(void);
void FarmAnimal_BaseCanShear(void);
void FarmAnimal_BaseCanBrush(void);
void FarmAnimal_BaseCanPickUp(void);
void FarmAnimal_BaseMakePregnant(void);
void FarmAnimal_BaseCure(void);
void FarmAnimal_BaseMilk(void);
void FarmAnimal_BaseNop58(void);
void FarmAnimal_BaseBrush(void);
void FarmAnimal_BaseSetCare1(void);
void FarmAnimal_BaseBump(void);
void FarmAnimal_BaseHearBell(void);
void FarmAnimal_BaseHearBellAt(void);
void FarmAnimal_BaseHitByTool(void);
void FarmAnimal_BaseAttacked(void);
void FarmAnimal_BaseSendTo(void);
void FarmAnimal_BaseSelect(void);
void FarmAnimal_BaseSetGrowth(void);
void FarmAnimal_BaseGetFlag82(void);
void FarmAnimal_BaseSetFlag82(void);
void FarmAnimal_BaseSetPlayerRiding(void);
void FarmAnimal_BaseShearPatch(void);
void FarmAnimal_BaseHarvest(void);
void FarmAnimal_DuckDtor(void);
void FarmAnimal_DuckDeletingDtor(void);
void FarmAnimal_DuckUpdate(void);
void FarmAnimal_DuckAnimate(void);
void FarmAnimal_DuckDraw(void);
void FarmAnimal_DuckResetRecord(void);
void FarmAnimal_DuckLoadGfx(void);
void FarmAnimal_DuckNewDay(void);
void FarmAnimal_DuckPet(void);
void FarmAnimal_DuckDrop(void);
void FarmAnimal_DuckReturnToFarm(void);
void FarmAnimal_DuckSkipNight(void);
void FarmAnimal_DuckHoldStill(void);
void FarmAnimal_DuckCanMilk(void);
void FarmAnimal_DuckCanShear(void);
void FarmAnimal_DuckCanBrush(void);
void FarmAnimal_DuckCanPickUp(void);
void FarmAnimal_DuckMakePregnant(void);
void FarmAnimal_DuckCure(void);
void FarmAnimal_DuckMilk(void);
void FarmAnimal_DuckNop58(void);
void FarmAnimal_DuckBrush(void);
void FarmAnimal_DuckSetCare1(void);
void FarmAnimal_DuckBump(void);
void FarmAnimal_DuckHearBell(void);
void FarmAnimal_DuckHearBellAt(void);
void FarmAnimal_DuckHitByTool(void);
void FarmAnimal_DuckAttacked(void);
void FarmAnimal_DuckSendTo(void);
void FarmAnimal_DuckSelect(void);
void FarmAnimal_DuckSetGrowth(void);
void FarmAnimal_DuckGetFlag82(void);
void FarmAnimal_DuckSetFlag82(void);
void FarmAnimal_ChickenDtor(void);
void FarmAnimal_ChickenDeletingDtor(void);
void FarmAnimal_ChickenUpdate(void);
void FarmAnimal_ChickenAnimate(void);
void FarmAnimal_ChickenDraw(void);
void FarmAnimal_ChickenResetRecord(void);
void FarmAnimal_ChickenLoadGfx(void);
void FarmAnimal_ChickenNewDay(void);
void FarmAnimal_ChickenPet(void);
void FarmAnimal_ChickenDrop(void);
void FarmAnimal_ChickenReturnToFarm(void);
void FarmAnimal_ChickenSkipNight(void);
void FarmAnimal_ChickenHoldStill(void);
void FarmAnimal_ChickenCanMilk(void);
void FarmAnimal_ChickenCanShear(void);
void FarmAnimal_ChickenCanBrush(void);
void FarmAnimal_ChickenCanPickUp(void);
void FarmAnimal_ChickenMakePregnant(void);
void FarmAnimal_ChickenCure(void);
void FarmAnimal_ChickenMilk(void);
void FarmAnimal_ChickenNop58(void);
void FarmAnimal_ChickenBrush(void);
void FarmAnimal_ChickenSetCare1(void);
void FarmAnimal_ChickenBump(void);
void FarmAnimal_ChickenHearBell(void);
void FarmAnimal_ChickenHearBellAt(void);
void FarmAnimal_ChickenHitByTool(void);
void FarmAnimal_ChickenAttacked(void);
void FarmAnimal_ChickenSendTo(void);
void FarmAnimal_ChickenSelect(void);
void FarmAnimal_ChickenSetGrowth(void);
void FarmAnimal_ChickenGetFlag82(void);
void FarmAnimal_ChickenSetFlag82(void);
void FarmAnimal_SheepDtor(void);
void FarmAnimal_SheepDeletingDtor(void);
void FarmAnimal_SheepUpdate(void);
void FarmAnimal_SheepAnimate(void);
void FarmAnimal_SheepDraw(void);
void FarmAnimal_SheepResetRecord(void);
void FarmAnimal_SheepLoadGfx(void);
void FarmAnimal_SheepNewDay(void);
void FarmAnimal_SheepPet(void);
void FarmAnimal_SheepSkipNight(void);
void FarmAnimal_SheepHoldStill(void);
void FarmAnimal_SheepCanMilk(void);
void FarmAnimal_SheepCanShear(void);
void FarmAnimal_SheepCanBrush(void);
void FarmAnimal_SheepCanPickUp(void);
void FarmAnimal_SheepMakePregnant(void);
void FarmAnimal_SheepCure(void);
void FarmAnimal_SheepMilk(void);
void FarmAnimal_SheepNop58(void);
void FarmAnimal_SheepBrush(void);
void FarmAnimal_SheepSetCare1(void);
void FarmAnimal_SheepBump(void);
void FarmAnimal_SheepHearBell(void);
void FarmAnimal_SheepHearBellAt(void);
void FarmAnimal_SheepHitByTool(void);
void FarmAnimal_SheepAttacked(void);
void FarmAnimal_SheepSendTo(void);
void FarmAnimal_SheepSelect(void);
void FarmAnimal_SheepSetGrowth(void);
void FarmAnimal_SheepGetFlag82(void);
void FarmAnimal_SheepSetFlag82(void);
void FarmAnimal_SheepSetPlayerRiding(void);
void FarmAnimal_SheepShearPatch(void);
void FarmAnimal_SheepHarvest(void);
void FarmAnimal_CowDtor(void);
void FarmAnimal_CowDeletingDtor(void);
void FarmAnimal_CowUpdate(void);
void FarmAnimal_CowAnimate(void);
void FarmAnimal_CowDraw(void);
void FarmAnimal_CowResetRecord(void);
void FarmAnimal_CowLoadGfx(void);
void FarmAnimal_CowNewDay(void);
void FarmAnimal_CowPet(void);
void FarmAnimal_CowSkipNight(void);
void FarmAnimal_CowHoldStill(void);
void FarmAnimal_CowCanMilk(void);
void FarmAnimal_CowCanShear(void);
void FarmAnimal_CowCanBrush(void);
void FarmAnimal_CowCanPickUp(void);
void FarmAnimal_CowMakePregnant(void);
void FarmAnimal_CowCure(void);
void FarmAnimal_CowMilk(void);
void FarmAnimal_CowNop58(void);
void FarmAnimal_CowBrush(void);
void FarmAnimal_CowSetCare1(void);
void FarmAnimal_CowBump(void);
void FarmAnimal_CowHearBell(void);
void FarmAnimal_CowHearBellAt(void);
void FarmAnimal_CowHitByTool(void);
void FarmAnimal_CowAttacked(void);
void FarmAnimal_CowSendTo(void);
void FarmAnimal_CowSelect(void);
void FarmAnimal_CowSetGrowth(void);
void FarmAnimal_CowGetFlag82(void);
void FarmAnimal_CowSetFlag82(void);
void FarmAnimal_CowSetPlayerRiding(void);
void FarmAnimal_ListDestroy(void);
void FarmAnimal_ListDelete(void);
void FarmAnimal_Destroy(void);
void FarmAnimal_DeletingDtor(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void DayStamp_Dtor(void);
void DayStamp_DeletingDtor(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
#pragma explicit_zero_data on
/*
 * Idle behaviour of the four animal kinds (*Update). Rows: day (6:00..20:59) healthy, day sick
 * (AnimalRec::unk0_8 == 2), night healthy, night sick. *MoveOdds: rising percent limits for a roll of
 * 0..99; the limit passed picks an animation set. *MoveMin / *MoveMore, indexed by that set: the
 * action lasts Min + Rand_UpTo(More) updates.
 */
extern const u16 s_Cow_GrownMoveMin[][6] = {
    { 60, 60, 60, 60,  60,  60 },
    { 60, 60, 60, 60, 180, 180 },
    {  0,  0,  0,  0, 120,  60 },
    {  0,  0,  0,  0, 120,  60 },
};
extern const u16 s_Cow_GrownMoveMore[][6] = {
    { 120, 120, 120, 120, 120,  60 },
    { 120,  60, 120, 120, 120, 120 },
    {   0,   0,   0,   0,  60,  60 },
    {   0,   0,   0,   0,  60,  60 },
};
extern const u16 s_Cow_CalfMoveMin[][4] = {
    { 180, 60, 180,  60 },
    {  60, 60, 180, 300 },
    {   0,  0,   0,  60 },
    {   0,  0,   0,  60 },
};
extern const u16 s_Cow_CalfMoveMore[][4] = {
    { 120, 60, 120,  60 },
    {  60, 60, 120, 180 },
    {   0,  0,   0,  60 },
    {   0,  0,   0,  60 },
};
extern const u16 s_Sheep_GrownMoveMin[][6] = {
    { 60, 60, 60, 60,  60,  60 },
    { 60, 60, 60, 60, 180, 180 },
    {  0,  0,  0,  0, 120,  60 },
    {  0,  0,  0,  0, 120,  60 },
};
extern const u16 s_Sheep_GrownMoveMore[][6] = {
    { 120, 120, 120, 120, 120,  60 },
    { 120,  60, 120, 120, 120, 120 },
    {   0,   0,   0,   0,  60,  60 },
    {   0,   0,   0,   0,  60,  60 },
};
extern const u16 s_Sheep_LambMoveMin[][4] = {
    { 180, 60, 180,  60 },
    {  60, 60, 180, 300 },
    {   0,  0,   0,  60 },
    {   0,  0,   0,  60 },
};
extern const u16 s_Sheep_LambMoveMore[][4] = {
    { 120, 60, 120,  60 },
    {  60, 60, 120, 180 },
    {   0,  0,   0,  60 },
    {   0,  0,   0,  60 },
};
extern const u16 s_Chicken_GrownMoveMin[][5] = {
    { 60, 60, 60, 60, 60 },
    { 60, 60, 60, 60, 60 },
    {  0,  0,  0,  0, 60 },
    {  0,  0,  0,  0, 60 },
};
extern const u16 s_Chicken_GrownMoveMore[][5] = {
    { 120, 120, 120, 120, 120 },
    { 120, 120, 120, 120, 240 },
    {   0,   0,   0,   0,  60 },
    {   0,   0,   0,   0,  60 },
};
extern const u16 s_Chicken_ChickMoveMin[][3] = {
    {  60, 60, 60 },
    {  60, 60, 60 },
    { 300, 60, 60 },
    { 300, 60, 60 },
};
extern const u16 s_Chicken_ChickMoveMore[][3] = {
    { 120, 120, 120 },
    { 120, 120, 120 },
    { 180, 120,  60 },
    { 180, 120,  60 },
};
extern const u16 s_Duck_GrownMoveMin[][6] = {
    { 60, 60, 60, 60, 60, 60 },
    { 60, 60, 60, 60, 60, 60 },
    {  0,  0,  0,  0, 60, 60 },
    {  0,  0,  0,  0, 60, 60 },
};
extern const u16 s_Duck_GrownMoveMore[][6] = {
    { 120, 120, 120, 120, 120, 120 },
    { 120, 120, 120, 120, 120, 240 },
    {   0,   0,   0,   0,  60,  60 },
    {   0,   0,   0,   0,  60,  60 },
};
extern const u16 s_Duck_DucklingMoveMin[][4] = {
    {  60, 60, 60, 60 },
    {  60, 60, 60, 60 },
    { 300, 60, 60, 60 },
    { 300, 60, 60, 60 },
};
extern const u16 s_Duck_DucklingMoveMore[][4] = {
    { 120, 120, 120, 60 },
    { 120, 120, 120, 60 },
    { 180, 120,  60, 60 },
    { 180, 120,  60, 60 },
};
// not referenced by any code
extern const u32 data_02154c98[] = {
    0x00000008, 0x00000007, 0x00000008, 0x00000008,
};
extern const u8 s_Cow_GrownMoveOdds[][6] = {
    { 10, 30, 55, 85, 95, 100 },
    { 10, 15, 15, 30, 60, 100 },
    {  0,  0,  0,  0,  0, 100 },
    {  0,  0,  0,  0,  0, 100 },
};
extern const u8 s_Cow_CalfMoveOdds[][4] = {
    { 40, 70, 80, 100 },
    { 10, 20, 50, 100 },
    {  0,  0,  0, 100 },
    {  0,  0,  0, 100 },
};
// *FallsIllChance: percent per day while unk0_8 == 1, by days so far (unk4_3, 0..6).
// *DiesIllChance: percent per day while unk0_8 == 2, by days so far (unk4_6, 0..4).
extern const U8Table<8> s_Cow_FallsIllChance = { {
      0,   5,  15,  20,  25,  50, 100,   0,
} };
extern const U8Table<8> s_Cow_DiesIllChance = { {
     0,  0,  5, 10, 45,  0,  0,  0,
} };
extern const u8 s_Sheep_GrownMoveOdds[][6] = {
    { 10, 30, 55, 85, 95, 100 },
    { 10, 15, 15, 30, 60, 100 },
    {  0,  0,  0,  0,  0, 100 },
    {  0,  0,  0,  0,  0, 100 },
};
extern const u8 s_Sheep_LambMoveOdds[][4] = {
    { 30, 60, 90, 100 },
    { 10, 20, 50, 100 },
    {  0,  0,  0, 100 },
    {  0,  0,  0, 100 },
};
extern const U8Table<8> s_Sheep_FallsIllChance = { {
      0,   5,  15,  20,  40,  50, 100,   0,
} };
extern const U8Table<8> s_Sheep_DiesIllChance = { {
     0,  0,  5, 30, 70,  0,  0,  0,
} };
extern const u8 s_Chicken_GrownMoveOdds[][5] = {
    { 10, 30, 60, 90, 100 },
    { 10, 20, 20, 50, 100 },
    {  0,  0,  0,  0, 100 },
    {  0,  0,  0,  0, 100 },
};
extern const u8 s_Chicken_ChickMoveOdds[][3] = {
    { 40,  65, 100 },
    { 70, 100, 100 },
    { 70, 100, 100 },
    { 80, 100, 100 },
};
extern const U8Table<8> s_Chicken_FallsIllChance = { {
      0,  10,  20,  50,  60, 100, 100,   0,
} };
extern const U8Table<8> s_Chicken_DiesIllChance = { {
     0,  5, 10, 30, 70,  0,  0,  0,
} };
extern const u8 s_Duck_GrownMoveOdds[][6] = {
    {  5, 25, 45, 65, 90, 100 },
    { 10, 20, 20, 20, 50, 100 },
    {  0,  0,  0,  0,  0, 100 },
    {  0,  0,  0,  0,  0, 100 },
};
extern const u8 s_Duck_DucklingMoveOdds[][4] = {
    { 40,  60,  80, 100 },
    { 70, 100, 100, 100 },
    { 70, 100, 100, 100 },
    { 80, 100, 100, 100 },
};
extern const U8Table<8> s_Duck_FallsIllChance = { {
      0,  10,  20,  50,  60, 100, 100,   0,
} };
extern const U8Table<8> s_Duck_DiesIllChance = { {
     0,  5, 10, 30, 70,  0,  0,  0,
} };
u32 data_0218ae64[] = {
    0x00000000, 0x00000000,
};
void *vtbl_FarmAnimalNone[] = {
    (void *)FarmAnimalNone_Dtor, (void *)FarmAnimalNone_DeletingDtor, (void *)FarmAnimal_BaseUpdate,
    (void *)FarmAnimal_BaseAnimate, (void *)FarmAnimal_BaseDraw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, (void *)FarmAnimal_BaseResetRecord, (void *)FarmAnimal_BaseLoadGfx,
    (void *)FarmAnimal_BaseNewDay, (void *)FarmAnimal_BasePet, (void *)FarmAnimal_BaseDrop,
    (void *)FarmAnimal_BaseReturnToFarm, (void *)FarmAnimal_BaseSkipNight, (void *)FarmAnimal_BaseHoldStill,
    (void *)FarmAnimal_BaseCanMilk, (void *)FarmAnimal_BaseCanShear, (void *)FarmAnimal_BaseCanBrush,
    (void *)FarmAnimal_BaseCanPickUp, (void *)FarmAnimal_BaseMakePregnant, (void *)FarmAnimal_BaseCure,
    (void *)FarmAnimal_BaseMilk, (void *)FarmAnimal_BaseNop58, (void *)FarmAnimal_BaseBrush,
    (void *)FarmAnimal_BaseSetCare1, (void *)FarmAnimal_BaseBump, (void *)FarmAnimal_BaseHearBell,
    (void *)FarmAnimal_BaseHearBellAt, (void *)FarmAnimal_BaseHitByTool, (void *)FarmAnimal_BaseAttacked,
    (void *)FarmAnimal_BaseSendTo, (void *)FarmAnimal_BaseSelect, (void *)FarmAnimal_BaseSetGrowth,
    (void *)FarmAnimal_BaseGetFlag82, (void *)FarmAnimal_BaseSetFlag82, (void *)FarmAnimal_BaseSetPlayerRiding,
    (void *)FarmAnimal_BaseShearPatch, (void *)FarmAnimal_BaseHarvest, NULL,
    NULL,
};
void *vtbl_FarmAnimalDuck[] = {
    (void *)FarmAnimal_DuckDtor, (void *)FarmAnimal_DuckDeletingDtor, (void *)FarmAnimal_DuckUpdate,
    (void *)FarmAnimal_DuckAnimate, (void *)FarmAnimal_DuckDraw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, (void *)FarmAnimal_DuckResetRecord, (void *)FarmAnimal_DuckLoadGfx,
    (void *)FarmAnimal_DuckNewDay, (void *)FarmAnimal_DuckPet, (void *)FarmAnimal_DuckDrop,
    (void *)FarmAnimal_DuckReturnToFarm, (void *)FarmAnimal_DuckSkipNight, (void *)FarmAnimal_DuckHoldStill,
    (void *)FarmAnimal_DuckCanMilk, (void *)FarmAnimal_DuckCanShear, (void *)FarmAnimal_DuckCanBrush,
    (void *)FarmAnimal_DuckCanPickUp, (void *)FarmAnimal_DuckMakePregnant, (void *)FarmAnimal_DuckCure,
    (void *)FarmAnimal_DuckMilk, (void *)FarmAnimal_DuckNop58, (void *)FarmAnimal_DuckBrush,
    (void *)FarmAnimal_DuckSetCare1, (void *)FarmAnimal_DuckBump, (void *)FarmAnimal_DuckHearBell,
    (void *)FarmAnimal_DuckHearBellAt, (void *)FarmAnimal_DuckHitByTool, (void *)FarmAnimal_DuckAttacked,
    (void *)FarmAnimal_DuckSendTo, (void *)FarmAnimal_DuckSelect, (void *)FarmAnimal_DuckSetGrowth,
    (void *)FarmAnimal_DuckGetFlag82, (void *)FarmAnimal_DuckSetFlag82, (void *)FarmAnimal_BaseSetPlayerRiding,
    (void *)FarmAnimal_BaseShearPatch, (void *)FarmAnimal_BaseHarvest, NULL,
    NULL,
};
void *vtbl_FarmAnimalChicken[] = {
    (void *)FarmAnimal_ChickenDtor, (void *)FarmAnimal_ChickenDeletingDtor, (void *)FarmAnimal_ChickenUpdate,
    (void *)FarmAnimal_ChickenAnimate, (void *)FarmAnimal_ChickenDraw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, (void *)FarmAnimal_ChickenResetRecord, (void *)FarmAnimal_ChickenLoadGfx,
    (void *)FarmAnimal_ChickenNewDay, (void *)FarmAnimal_ChickenPet, (void *)FarmAnimal_ChickenDrop,
    (void *)FarmAnimal_ChickenReturnToFarm, (void *)FarmAnimal_ChickenSkipNight, (void *)FarmAnimal_ChickenHoldStill,
    (void *)FarmAnimal_ChickenCanMilk, (void *)FarmAnimal_ChickenCanShear, (void *)FarmAnimal_ChickenCanBrush,
    (void *)FarmAnimal_ChickenCanPickUp, (void *)FarmAnimal_ChickenMakePregnant, (void *)FarmAnimal_ChickenCure,
    (void *)FarmAnimal_ChickenMilk, (void *)FarmAnimal_ChickenNop58, (void *)FarmAnimal_ChickenBrush,
    (void *)FarmAnimal_ChickenSetCare1, (void *)FarmAnimal_ChickenBump, (void *)FarmAnimal_ChickenHearBell,
    (void *)FarmAnimal_ChickenHearBellAt, (void *)FarmAnimal_ChickenHitByTool, (void *)FarmAnimal_ChickenAttacked,
    (void *)FarmAnimal_ChickenSendTo, (void *)FarmAnimal_ChickenSelect, (void *)FarmAnimal_ChickenSetGrowth,
    (void *)FarmAnimal_ChickenGetFlag82, (void *)FarmAnimal_ChickenSetFlag82, (void *)FarmAnimal_BaseSetPlayerRiding,
    (void *)FarmAnimal_BaseShearPatch, (void *)FarmAnimal_BaseHarvest, NULL,
    NULL,
};
void *vtbl_FarmAnimalSheep[] = {
    (void *)FarmAnimal_SheepDtor, (void *)FarmAnimal_SheepDeletingDtor, (void *)FarmAnimal_SheepUpdate,
    (void *)FarmAnimal_SheepAnimate, (void *)FarmAnimal_SheepDraw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, (void *)FarmAnimal_SheepResetRecord, (void *)FarmAnimal_SheepLoadGfx,
    (void *)FarmAnimal_SheepNewDay, (void *)FarmAnimal_SheepPet, (void *)FarmAnimal_BaseDrop,
    (void *)FarmAnimal_BaseReturnToFarm, (void *)FarmAnimal_SheepSkipNight, (void *)FarmAnimal_SheepHoldStill,
    (void *)FarmAnimal_SheepCanMilk, (void *)FarmAnimal_SheepCanShear, (void *)FarmAnimal_SheepCanBrush,
    (void *)FarmAnimal_SheepCanPickUp, (void *)FarmAnimal_SheepMakePregnant, (void *)FarmAnimal_SheepCure,
    (void *)FarmAnimal_SheepMilk, (void *)FarmAnimal_SheepNop58, (void *)FarmAnimal_SheepBrush,
    (void *)FarmAnimal_SheepSetCare1, (void *)FarmAnimal_SheepBump, (void *)FarmAnimal_SheepHearBell,
    (void *)FarmAnimal_SheepHearBellAt, (void *)FarmAnimal_SheepHitByTool, (void *)FarmAnimal_SheepAttacked,
    (void *)FarmAnimal_SheepSendTo, (void *)FarmAnimal_SheepSelect, (void *)FarmAnimal_SheepSetGrowth,
    (void *)FarmAnimal_SheepGetFlag82, (void *)FarmAnimal_SheepSetFlag82, (void *)FarmAnimal_SheepSetPlayerRiding,
    (void *)FarmAnimal_SheepShearPatch, (void *)FarmAnimal_SheepHarvest, NULL,
    NULL,
};
void *vtbl_FarmAnimalCow[] = {
    (void *)FarmAnimal_CowDtor, (void *)FarmAnimal_CowDeletingDtor, (void *)FarmAnimal_CowUpdate,
    (void *)FarmAnimal_CowAnimate, (void *)FarmAnimal_CowDraw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, (void *)FarmAnimal_CowResetRecord, (void *)FarmAnimal_CowLoadGfx,
    (void *)FarmAnimal_CowNewDay, (void *)FarmAnimal_CowPet, (void *)FarmAnimal_BaseDrop,
    (void *)FarmAnimal_BaseReturnToFarm, (void *)FarmAnimal_CowSkipNight, (void *)FarmAnimal_CowHoldStill,
    (void *)FarmAnimal_CowCanMilk, (void *)FarmAnimal_CowCanShear, (void *)FarmAnimal_CowCanBrush,
    (void *)FarmAnimal_CowCanPickUp, (void *)FarmAnimal_CowMakePregnant, (void *)FarmAnimal_CowCure,
    (void *)FarmAnimal_CowMilk, (void *)FarmAnimal_CowNop58, (void *)FarmAnimal_CowBrush,
    (void *)FarmAnimal_CowSetCare1, (void *)FarmAnimal_CowBump, (void *)FarmAnimal_CowHearBell,
    (void *)FarmAnimal_CowHearBellAt, (void *)FarmAnimal_CowHitByTool, (void *)FarmAnimal_CowAttacked,
    (void *)FarmAnimal_CowSendTo, (void *)FarmAnimal_CowSelect, (void *)FarmAnimal_CowSetGrowth,
    (void *)FarmAnimal_CowGetFlag82, (void *)FarmAnimal_CowSetFlag82, (void *)FarmAnimal_CowSetPlayerRiding,
    (void *)FarmAnimal_BaseShearPatch, (void *)FarmAnimal_BaseHarvest, NULL,
    NULL,
};
void *vtbl_FarmAnimalList[] = {
    (void *)FarmAnimal_ListDestroy, (void *)FarmAnimal_ListDelete, NULL,
    NULL,
};
void *vtbl_FarmAnimal[] = {
    (void *)FarmAnimal_Destroy, (void *)FarmAnimal_DeletingDtor, (void *)FarmAnimal_BaseUpdate,
    (void *)FarmAnimal_BaseAnimate, (void *)FarmAnimal_BaseDraw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, (void *)FarmAnimal_BaseResetRecord, (void *)FarmAnimal_BaseLoadGfx,
    (void *)FarmAnimal_BaseNewDay, (void *)FarmAnimal_BasePet, (void *)FarmAnimal_BaseDrop,
    (void *)FarmAnimal_BaseReturnToFarm, (void *)FarmAnimal_BaseSkipNight, (void *)FarmAnimal_BaseHoldStill,
    (void *)FarmAnimal_BaseCanMilk, (void *)FarmAnimal_BaseCanShear, (void *)FarmAnimal_BaseCanBrush,
    (void *)FarmAnimal_BaseCanPickUp, (void *)FarmAnimal_BaseMakePregnant, (void *)FarmAnimal_BaseCure,
    (void *)FarmAnimal_BaseMilk, (void *)FarmAnimal_BaseNop58, (void *)FarmAnimal_BaseBrush,
    (void *)FarmAnimal_BaseSetCare1, (void *)FarmAnimal_BaseBump, (void *)FarmAnimal_BaseHearBell,
    (void *)FarmAnimal_BaseHearBellAt, (void *)FarmAnimal_BaseHitByTool, (void *)FarmAnimal_BaseAttacked,
    (void *)FarmAnimal_BaseSendTo, (void *)FarmAnimal_BaseSelect, (void *)FarmAnimal_BaseSetGrowth,
    (void *)FarmAnimal_BaseGetFlag82, (void *)FarmAnimal_BaseSetFlag82, (void *)FarmAnimal_BaseSetPlayerRiding,
    (void *)FarmAnimal_BaseShearPatch, (void *)FarmAnimal_BaseHarvest, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)DayStamp_Dtor,
    (void *)DayStamp_DeletingDtor, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL,
};
u32 g_SpriteWork_WorkerJobWater_0[2];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
