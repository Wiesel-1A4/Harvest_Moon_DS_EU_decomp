#ifndef GAME_HUMAN_NPC_H
#define GAME_HUMAN_NPC_H

#include "types.h"
#include "game/GameData.h"
#include "game/map_id.h"

/*
 * Human NPC schedules (docs/systems/npcs.md); the data is in src/npc_schedule/, one file per villager.
 *
 *   s_NpcSchedules[entity] -> ScheduleVariant[]   which route on which kind of day
 *                               -> RouteEntry[]   the stops of a day: time, map
 *                                    -> NpcMoves -> NpcMoveStep[]   where the villager walks at a stop
 */

/* Directions of EntityPos::dir. */
enum Direction {
    DIR_UP = 0,
    DIR_RIGHT = 1,
    DIR_DOWN = 2,
    DIR_LEFT = 3,
    DIR_KEEP = 4      /* NpcMoveStep only: the direction the villager came in; down at the first step */
};

/* One step of a stop: walk to (x, y), then stay there. */
struct NpcMoveStep {
    s16 x;            /* 0x0: pixels; -0x80, -0x80: the building site (Gotz); -1, -1: at the pond (Leia) */
    s16 y;            /* 0x2 */
    s8 dir;           /* 0x4: Direction to look in when there */
    u8 anim;          /* 0x5: animation set (0 stand, 3 Leia in the water) */
    s16 wait;         /* 0x6: how long to stay, in units of 60 updates; -1: walk on */
};

/* The steps of a stop; walked again from the start until the next stop is due. */
struct NpcMoves {
    const NpcMoveStep *steps;  /* 0x0 */
    s32 count;                 /* 0x4 */
};

/* One stop of a route (12 bytes); hour and minute -1: right after the previous stop. */
struct RouteEntry {
    s16 hour;               /* 0x0 */
    s16 minute;             /* 0x2 */
    s32 map;                /* 0x4: MapId, MAP_NONE = away */
    const NpcMoves *moves;  /* 0x8 */
};

/* ScheduleVariant::day (HumanNpc_SelectSchedule). */
enum ScheduleDay {
    SCHED_DAY_ANY = 0,
    SCHED_DAY_SUNDAY = 1,
    SCHED_DAY_MONDAY = 2,
    SCHED_DAY_TUESDAY = 3,
    SCHED_DAY_WEDNESDAY = 4,
    SCHED_DAY_THURSDAY = 5,
    SCHED_DAY_FRIDAY = 6,
    SCHED_DAY_SATURDAY = 7,
    SCHED_DAY_FESTIVAL_OR_STORM = 8,
    /* the player's wife is ill in bed (game variable 0x56) */
    SCHED_DAY_CELIA_ILL = 9,
    SCHED_DAY_MUFFY_ILL = 10,
    SCHED_DAY_NAMI_ILL = 11,
    SCHED_DAY_LUMINA_ILL = 12,
    SCHED_DAY_FLORA_ILL = 13,
    SCHED_DAY_KEIRA_ILL = 14,
    SCHED_DAY_KAI_SUMMER = 15,      /* Kai is only in the valley in summer */
    SCHED_DAY_UNUSED_16 = 16,       /* never selected */
    SCHED_DAY_CARPENTER = 17        /* Gotz at work: WorkOrder_SelectCarpenterRoute takes the row by order */
};

/* ScheduleVariant::weather. */
enum ScheduleWeather {
    SCHED_WEATHER_ANY = -1,
    SCHED_WEATHER_DRY = 0,
    SCHED_WEATHER_WET = 1           /* rain or snow */
};

/* ScheduleVariant::special: what has happened in the story. */
enum ScheduleSpecial {
    SCHED_NORMAL = -1,
    SCHED_VAN_MARKET_DAY = 2,       /* the 3rd, 8th, 13th, 18th, 23rd and 28th */
    SCHED_VAN_OTHER_DAY = 3,
    SCHED_CHILD_BORN = 4,           /* Galen and Nina, once the player has a child */
    SCHED_PLAYERS_WIFE = 5,
    /* the villager has married the other one of the pair (event flags 0x37A..0x38E) */
    SCHED_CARTER_WITH_FLORA = 6,
    SCHED_GRIFFIN_WITH_MUFFY = 7,
    SCHED_GUSTAFA_WITH_NAMI = 8,
    SCHED_MARLIN_WITH_CELIA = 9,
    SCHED_ROCK_WITH_LUMINA = 10,
    SCHED_FLORA_WITH_CARTER = 11,
    SCHED_LUMINA_WITH_ROCK = 12,
    SCHED_MUFFY_WITH_GRIFFIN = 13,
    SCHED_NAMI_WITH_GUSTAFA = 14,
    SCHED_CELIA_WITH_MARLIN = 15,
    SCHED_MUKUMUKU_WINTER = 16
};

/* ScheduleVariant::flag. */
enum ScheduleFlag {
    SCHED_FLAG_ANY = -1,
    SCHED_FLAG_MINERAL_TOWN = 0     /* only while the guests from Mineral Town are here (game variable 100) */
};

/*
 * Schedule variant (12 bytes); a table ends with route == NULL. The variant is used when all
 * four condition bytes match (HumanNpc_SelectSchedule).
 */
struct ScheduleVariant {
    const RouteEntry *route;  /* 0x0 */
    s8 day;                   /* 0x4: ScheduleDay */
    s8 weather;               /* 0x5: ScheduleWeather */
    s8 special;               /* 0x6: ScheduleSpecial */
    s8 flag;                  /* 0x7: ScheduleFlag */
    u32 nRoute;               /* 0x8: number of stops */
};

/* Schedule state of a human NPC: NpcRec+0x08..0x28 (HumanNpc::schedule points here). */
struct NpcSchedule {
    const ScheduleVariant *table;  /* 0x00: schedule-variant table */
    u16 variant;             /* 0x04: selected variant */
    u8 unk6[2];              /* 0x06 */
    const RouteEntry *route;       /* 0x08: route of the selected variant */
    u8 unkC[2];              /* 0x0C */
    u8 routePos;             /* 0x0E: current stop */
    u8 routeLen;             /* 0x0F: number of stops */
    u8 unk10[4];             /* 0x10 */
    u16 unk14;               /* 0x14 */
    u8 unk16[0xA];           /* 0x16 */
};

/*
 * Map entity base class (0x40 bytes, src/entity_020ea030.cpp: constructor Entity_Init, vtable
 * data_0218b5b8 = {D1 Entity_Dtor, D0 Entity_Delete, FarmAnimal_BaseUpdate, vfunc0C Entity_AnimateDefault
 * (animate: Entity_Animate(self, 0)), vfunc10 Entity_DrawDefault (draw on `map`), Entity_NopShowIcon,
 * Entity_HideIcon}; the destructor of the derived classes calls Entity_DtorBase, which is empty).
 * The virtual functions are only declared: code here never lets the compiler construct these.
 * The sprite at 0x10 has the MapSprite layout (map.h): position 0x10/0x14, flags 0x1C..0x1F,
 * cell animation (MapSpriteAnim) at 0x20.
 */
class Entity;
struct MapObj;
extern "C" EntityPos *Entity_GetPosConst(Entity *self);  /* &GameData::entityPos[id] */

class Entity {
public:
    virtual ~Entity();
    virtual void vfunc08(void *scene);  /* update (behaviour) */
    virtual void vfunc0C(void *scene);  /* animate */
    virtual void vfunc10(MapObj *map);  /* draw */
    virtual void vfunc14(int a, int b);
    virtual void vfunc18();

    int id;        /* 0x04: entity id */
    u8 onMainMap;  /* 0x08: on the map shown on the main screen (CheckOnMap with which = 1) */
    u8 onSubMap;   /* 0x09: on the map shown on the sub screen (which = 0) */
    u8 hasOwnPos;       /* 0x0A: when set, x/y/unkC are the position (else GameData::entityPos) */
    u8 unkB;
    int ownMap;      /* 0x0C: map while unkA is set */
    s32 x;         /* 0x10: sprite: position (EntityPos::x << 8) */
    s32 y;         /* 0x14 */
    int unk18;     /* 0x18 */
    u8 unk1C;      /* 0x1C */
    u8 unk1D;      /* 0x1D */
    u8 spriteFlags;      /* 0x1E: flags (Entity_SetSpriteFlags / Entity_ClearSpriteFlags); 1 at construction */
    u8 unk1F;      /* 0x1F */
    int cellAnim;     /* 0x20: cell animation (MapSpriteAnim, see Anim()); 0 = no graphics */
    u8 unk24[0x18];
    int animSet;     /* 0x3C: animation set (anim = animSet << 2 | direction) */

    /* Position in pixels and map: from the object while hasOwnPos is set, else from GameData::entityPos. */
    int GetPixelX() { return hasOwnPos ? x >> 8 : Entity_GetPosConst(this)->x; }
    int GetPixelY() { return hasOwnPos ? y >> 8 : Entity_GetPosConst(this)->y; }
    int GetMap() { return hasOwnPos ? ownMap : Entity_GetPosConst(this)->map; }
    BOOL IsPosFlag0() { return (Entity_GetPosConst(this)->flags & 1) ? TRUE : FALSE; }
    BOOL IsPosFlag1() { return (Entity_GetPosConst(this)->flags & 2) ? TRUE : FALSE; }
};

/* Moving entity (constructor MovingEntity_Init, vtable data_0218b594 = {D1 MovingEntity_Dtor, D0
   MovingEntity_Delete, FarmAnimal_BaseUpdate, FarmAnimal_BaseAnimate, MineCreature_DrawBase, vfunc14 MovingEntity_ShowIcon, vfunc18
   MovingEntity_HideIcon}); the second sprite at 0x40 (MapSprite layout) is an icon shown above it for
   unk6C frames (MovingEntity_ShowIcon / MovingEntity_UpdateIcon). */
class MovingEntity : public Entity {
public:
    u8 unk40[8];   /* 0x40: second sprite: position */
    int unk48;     /* 0x48 */
    u8 unk4C;      /* 0x4C */
    u8 unk4D;      /* 0x4D */
    u8 unk4E;      /* 0x4E */
    u8 unk4F;      /* 0x4F */
    int unk50;     /* 0x50 */
    u8 unk54[0x18];
    int unk6C;     /* 0x6C */
};

/*
 * Human NPC (0x88 bytes, entity ids 1..0x33; constructor HumanNpc_Construct, vtable vtbl_HumanNpc =
 * {D1 HumanNpc_Dtor, D0 HumanNpc_DeletingDtor, FarmAnimal_BaseUpdate, FarmAnimal_BaseAnimate, MineCreature_DrawBase,
 * MovingEntity_ShowIcon, MovingEntity_HideIcon}). One static instance per id (HumanNpcList_Init).
 */
class HumanNpc : public MovingEntity {
public:
    u8 state;            /* 0x70: 1, 6, 7 ... (HumanNpc_SetState) */
    u8 unk71_0 : 4;      /* 0x71 bits 0-3 */
    u8 unk71_4 : 4;      /* 0x71 bits 4-7 (HumanNpc_SetFlag71_4) */
    u16 unk72;           /* 0x72 */
    u8 unk74;            /* 0x74 */
    u8 unk75;            /* 0x75 */
    u8 unk76[2];
    int unk78;           /* 0x78 */
    u16 unk7C;           /* 0x7C */
    s16 unk7E;           /* 0x7E */
    void *scene;         /* 0x80: the field scene (HumanNpc_Setup; passed to FieldScene_GetEntity) */
    NpcSchedule *schedule;  /* 0x84: &GameData::npc[id - 1] + 8 */
};

/*
 * g_MineGrid (8 bytes): grid of GameData::mineCells (width x height bytes, rows from y = 4,
 * columns from x = 1; Mine_GetCell), count of the entries of g_MineGrid_PickFreeTile_0, and an entity.
 */
struct MineGrid {
    u8 width;      /* 0x0 */
    s8 count;      /* 0x1: entries used in g_MineGrid_PickFreeTile_0 */
    u8 height;     /* 0x2 */
    u8 unk3;
    Entity *obj;   /* 0x4 */
};

/*
 * The three entities 0x34, 0x35, 0x36 of Pets (src/pet_020f7e20.cpp): the player's pets
 * (the affection 0..1000 in GameData::sub5E64 is what the pet list shows; 0x34 follows the player's
 * riding animations 0x12..0x14, so probably the horse; 0x35/0x36 can be carried, GameData::unk24).
 * Only the fields used there are named.
 */
class Horse : public MovingEntity {  /* entity 0x34, vtable vtbl_Horse = {D1 Horse_Dtor, D0 Horse_DeletingDtor, FarmAnimal_BaseUpdate, Horse_Animate, Horse_Draw, ...} */
public:
    void *scene;         /* 0x70 */
    u8 unk74[4];
    u16 unk78;           /* 0x78 */
    u16 unk7A;           /* 0x7A */
    int unk7C;           /* 0x7C: set with unk80 by Pets_SendSelectedTo */
    int unk80;           /* 0x80 */
    u16 unk84;           /* 0x84 */
    u16 unk86;           /* 0x86: timer, 300.. by unk6 of the GameData record (Pets_SendSelectedTo) */
    u8 unk88[0x10];
    u8 unk98;            /* 0x98 */
    u8 unk99;            /* 0x99 */
    u8 unk9A[2];
    u16 unk9C;           /* 0x9C */
    s16 unk9E;           /* 0x9E */
    u8 unkA0;            /* 0xA0 */
    u8 unkA1;
    u16 unkA2;           /* 0xA2 */
    u8 unkA4[2];
    s16 unkA6;           /* 0xA6 */
    s16 unkA8;           /* 0xA8 */
    u8 unkAA[2];
};

class Pet35 : public MovingEntity {  /* entity 0x35, vtable vtbl_Pet35 = {D1 Pet35_Dtor, D0 Pet35_DeletingDtor, FarmAnimal_BaseUpdate, Pet35_Animate, Pet35_Draw, ...} */
public:
    void *scene;         /* 0x70 */
    u8 unk74[4];
    int unk78;           /* 0x78: passed to Prowler_HitByPet35 */
    u16 unk7C;           /* 0x7C */
    u8 unk7E[2];
    int unk80;           /* 0x80: = Horse::unk7C */
    int unk84;           /* 0x84 */
    u16 unk88;           /* 0x88 */
    u16 unk8A;           /* 0x8A */
    u8 unk8C[0x10];
    u8 unk9C;            /* 0x9C */
    u8 unk9D;            /* 0x9D */
    u8 unk9E[2];
    u8 unkA0;            /* 0xA0 */
    u8 unkA1[3];
    u16 unkA4;           /* 0xA4 */
    u8 unkA6[2];
    u8 unkA8[8];         /* 0xA8: reset by PetIcon_Init */
    int unkB0;           /* 0xB0 */
    u8 unkB4;            /* 0xB4 */
    u8 unkB5;            /* 0xB5 */
    u8 unkB6;            /* 0xB6 */
    u8 unkB7;            /* 0xB7 */
    int unkB8;           /* 0xB8 */
    u8 unkBC[0x1C];
    u16 unkD8;           /* 0xD8 */
    u8 unkDA;            /* 0xDA */
    u8 unkDB;            /* 0xDB */
};

class Pet36 : public MovingEntity {  /* entity 0x36, vtable vtbl_Pet36 = {D1 Pet36_Dtor, D0 Pet36_DeletingDtor, FarmAnimal_BaseUpdate, Pet36_Animate, Pet36_Draw, ...} */
public:
    void *scene;         /* 0x70 */
    u8 unk74[4];
    u16 unk78;           /* 0x78 */
    u8 unk7A[2];
    int unk7C;           /* 0x7C: = Horse::unk7C */
    int unk80;           /* 0x80 */
    u16 unk84;           /* 0x84 */
    u16 unk86;           /* 0x86 */
    u8 unk88[0x10];
    u8 unk98;            /* 0x98 */
    u8 unk99;            /* 0x99 */
    u8 unk9A[4];
    u16 unk9E;           /* 0x9E */
    u8 unkA0[4];
};

/* Owner of the entities 0x34..0x36 (constructor Pets_Construct, destructor Pets_Dtor). */
struct Pets {
    Horse a;       /* 0x000 */
    Pet35 b;       /* 0x0AC */
    Pet36 c;       /* 0x188 */
    void *scene;         /* 0x22C */
    int unk230;          /* 0x230 */
    int petEntity;          /* 0x234: -1 at construction */
};

/* Grid size per map id 0x39.. (s_GridSizeByMap[id - 0x39], 8 entries). */
struct GridSize {
    u8 width;   /* 0x0 */
    u8 height;  /* 0x1 */
};

/* Map object returned by FieldScene_GetMap(scene, which) (which = 1: scene+0xC90). */
struct MapObj {
    void *vtable;  /* 0x0 */
    int id;        /* 0x4: map id (compared with EntityPos::map) */
};

/* s_MineGridTables (layout mostly unknown). */
struct MineGridTables {
    u8 unk0[4];
    u16 *rockItems; /* 0x4: item id of the rocks by high nibble - 2 (Mine_DigBuriedItem) */
    u8 unk8[4];
    u16 *buriedItems; /* 0xC: by low nibble - 1 (MineFloorDef::buriedItems) */
};

/*
 * What a mine floor is filled with: s_MineFloorDefs[4] by GameData::sub5234.mineId, s_ExcavationSiteDef for the
 * excavation site. High nibble of a grid cell: a rock (0 none, 1 empty, n + 2 with rockItems[n] in it); low nibble:
 * what is buried in the ground (0 nothing, n + 1 = buriedItems[n]).
 */
struct MineFloorDef {
    u8 *floors;          /* 0x00: {map, min, max number of rocks} by Mine_GetFloorType */
    u8 *rockCounts;      /* 0x04: {min, max} [Mine_MapCellKindB][numRockItems] */
    u8 *buriedCounts;    /* 0x08: {min, max} [Mine_MapCellKindA; the season at the excavation site][numBuriedItems] */
    u16 *rockItems;      /* 0x0C: item ids [numRockItems] */
    u16 *buriedItems;    /* 0x10: [numBuriedItems] item ids; 0x1000..0x1002: digging sets the map attribute 0xD0,
                            0xE0 or 0xF0 (0xF0 once per floor); 0x1003, 0x1004: picks a special find */
    u8 numRockItems;     /* 0x14 */
    u8 numBuriedItems;   /* 0x15 */
    u8 unk16[2];
};

/* Schedule state inside the NPC record (NpcRec+8). */
inline NpcSchedule *HumanNpc_GetSchedule(NpcRec *rec) { return (NpcSchedule *)&rec->scheduleTable; }

/* Field scene part read by HumanNpcList_Update (layout unknown). */
struct HumanNpcScene {
    u8 unk0[0x38FA];
    u16 unk38FA;   /* 0x38FA: number of update steps per frame? */
    u16 unk38FC;   /* 0x38FC */
};

/*
 * Table of the human NPC objects (src/human_npc_020f2954.cpp): npc[id] for id 1..0x33 (from
 * HumanNpcList_Init), and the field scene. The functions loop over all NPCs.
 */
struct HumanNpcList {
    HumanNpc *npc[0x34];     /* 0x00: [0] unused */
    HumanNpcScene *scene;    /* 0xD0 */
};

#define HN_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

HN_ASSERT_OFFSET(NpcSchedule, route, 0x08);
HN_ASSERT_OFFSET(NpcSchedule, routePos, 0x0E);
HN_ASSERT_OFFSET(NpcSchedule, unk14, 0x14);
typedef char __check_NpcSchedule_size[(sizeof(NpcSchedule) == 0x20) ? 1 : -1];
HN_ASSERT_OFFSET(Entity, animSet, 0x3C);
typedef char __check_Entity_size[(sizeof(Entity) == 0x40) ? 1 : -1];
HN_ASSERT_OFFSET(MovingEntity, unk48, 0x48);
HN_ASSERT_OFFSET(MovingEntity, unk6C, 0x6C);
typedef char __check_MovingEntity_size[(sizeof(MovingEntity) == 0x70) ? 1 : -1];
HN_ASSERT_OFFSET(HumanNpc, unk78, 0x78);
HN_ASSERT_OFFSET(HumanNpc, schedule, 0x84);
typedef char __check_HumanNpc_size[(sizeof(HumanNpc) == 0x88) ? 1 : -1];
typedef char __check_Unk0218c12c_size[(sizeof(Horse) == 0xAC) ? 1 : -1];
typedef char __check_Unk0218c108_size[(sizeof(Pet35) == 0xDC) ? 1 : -1];
typedef char __check_Unk0218c0e4_size[(sizeof(Pet36) == 0xA4) ? 1 : -1];
HN_ASSERT_OFFSET(Pet35, unkB0, 0xB0);
HN_ASSERT_OFFSET(Horse, unk99, 0x99);
HN_ASSERT_OFFSET(Horse, unk9C, 0x9C);
HN_ASSERT_OFFSET(Pet35, unk9D, 0x9D);
HN_ASSERT_OFFSET(Pet36, unk99, 0x99);
HN_ASSERT_OFFSET(Pet36, unk9E, 0x9E);
HN_ASSERT_OFFSET(Pets, scene, 0x22C);
HN_ASSERT_OFFSET(Pets, petEntity, 0x234);

#endif
