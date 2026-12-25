#ifndef GAME_SPRITEWORK_H
#define GAME_SPRITEWORK_H

#include "types.h"
#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/StateMachine.h"
#include "game/SpriteStatus.h"

/*
 * Harvest Sprites working on the farm (src/sprite_work_020d6bd8.cpp, src/sprite_work_020d7904.cpp).
 * The 84 helper sprites (entity ids 0x53..0xA6) form 7 teams of 12 (team t = ids 0x53 + t * 12 ..);
 * the helper screens (SpriteHelpers.h) hire a team for some days and pick the maps to work on.
 */

/* Record of a helper sprite: SpriteRec (game/SpriteStatus.h). */

/*
 * Work spot (4 bytes): entries of the tables s_SpriteWork_HomeSpots / s_SpriteWork_HomeSpots2 (dsd splits them at
 * +2/+3: data_0215543e/f, data_021554de/f), indexed by the work slot (SpriteWork_WorkerGoHome).
 */
struct SpriteSpot {
    s16 dir;          /* 0x0: facing direction (Entity_SetDir) */
    u8 x;             /* 0x2: tile x (Entity_SetTilePos) */
    u8 y;             /* 0x3: tile y */
};

/*
 * Item passed by value to Shipment_ShipItem (put into the shipping bin at GameData+0xFD0): the
 * layout of Item, but not a POD (the constructor zeroes it through a pointer, the copy
 * constructor copies two halfwords), so callers build a hidden copy and pass its address.
 */
struct ShipItem {
    s16 id;           /* 0x0 */
    s8 variant;       /* 0x2 */
    s8 count;         /* 0x3: Shipment_ShipItem multiplies the price by it */

    ShipItem() {
        u16 *p = (u16 *)this;
        p[0] = 0;
        p[1] = 0;
    }
    ShipItem(const ShipItem &o) {
        ((u16 *)this)[0] = ((const u16 *)&o)[0];
        ((u16 *)this)[1] = ((const u16 *)&o)[1];
    }
    ShipItem(const Item &o) {
        ((u16 *)this)[0] = ((const u16 *)&o)[0];
        ((u16 *)this)[1] = ((const u16 *)&o)[1];
    }
};

/* Item found on the field by Field_HarvestTile / Field_HarvestNear (4 bytes). */
struct FoundItem {
    s16 id;           /* 0x0 */
    u16 variant;      /* 0x2: only the low byte is used (copied to Item::variant) */
};

/* The current hire at GameData+0x5A34 (0x20 bytes). */
struct SpriteJob {
    s16 unk0;         /* 0x00 */
    s8 team;          /* 0x02: hired team, -1 = none */
    s8 days;          /* 0x03: days left */
    s8 unk4;          /* 0x04 */
    s8 maps[7];       /* 0x05: picked maps (-1 = none) */
    s8 nextTeam;      /* 0x0C: queued hire (-1 = none) */
    s8 nextDays;      /* 0x0D */
    s8 nextMaps[7];   /* 0x0E */
    s8 count;         /* 0x15: number of rescued helper sprites */
    s16 unk16;        /* 0x16: 4500 */
    s16 medals;       /* 0x18: medals per day (refunded for days the team could not work) */
    s16 nextMedals;   /* 0x1A: medals per day of the queued hire */
    s8 slotCounter;         /* 0x1C: work slot counter (advanced by 2 per sprite) */
    s8 active;        /* 0x1D */
    s8 workMap;         /* 0x1E: map being worked on */
    u8 unk1F;         /* 0x1F */
};

/*
 * A helper sprite on the map (entities 0x53..0xA6, 0x78 bytes, an Entity; static objects
 * g_SpriteWorkers.. built by SpriteWork_Init with the constructor SpriteWork_WorkerInit; record SpriteRec at
 * GameData+0x5A54 + (id - 0x53) * 0xC), vtable data_0218b28c = {D1 SpriteWork_WorkerDestroy, D0
 * SpriteWork_WorkerDelete, vfunc08 SpriteWork_WorkerUpdate, vfunc0C SpriteWork_WorkerAnimate, vfunc10 SpriteWork_WorkerDraw,
 * Entity_NopShowIcon, Entity_HideIcon}. Behaviour code in src/sprite_work_020d7904.cpp and
 * src/sprite_jobs_020ddeb8.cpp.
 */
class SpriteWorker : public Entity {
public:
    u8 unk40[8];      /* 0x40: second sprite (FishSpot_UpdateRodLevel / FishSpot_SetArea / FishSpot_ResetTimer;
                         FishSpot_Update / FishSpot_Roll) */
    u8 unk48[4];      /* 0x48 */
    u8 unk4C;         /* 0x4C */
    u8 unk4D;         /* 0x4D */
    s8 unk4E;         /* 0x4E */
    s8 unk4F;         /* 0x4F */
    s8 level;         /* 0x50: level (column of the 10-byte tables; row of s_SpriteWork_WalkSpeed / s_SpriteWork_FishChance / ...) */
    u8 unk51;         /* 0x51 */
    s16 stepCounter;        /* 0x52: step counter (moves 0x10 steps) */
    s16 actionTimer;        /* 0x54: timer (frames until the next action) */
    u8 unk56[2];      /* 0x56 */
    s32 targetX;        /* 0x58: work target x (tile << 12, SpriteWork_WorkerJobHarvest) */
    s32 targetY;        /* 0x5C: work target y */
    s16 unk60;        /* 0x60: -1 at reset */
    s16 unk62;        /* 0x62: -1 at reset */
    int targetFound;        /* 0x64: target found (Field_FindHarvestable) */
    int targetIndex;        /* 0x68: target index for Field_FindHarvestable (from the global g_SpriteWork_WorkerJobWater_0) */
    int targetIndexValid;        /* 0x6C: unk68 valid */
    void *farmAnimals;      /* 0x70: scene + 0x35C8 */
    StateMachine *sm; /* 0x74: scene + 0x3680 */
};

/* Owner of the helper sprites (scene + 0x3314, 0x160 bytes; constructor SpriteWork_Init). */
struct SpriteWorkMgr {
    SpriteWorker *workers[84];  /* 0x000: entity 0x53 + i */
    SpriteJob *job;             /* 0x150: &GameData::unk5A34 */
    void *unk154;               /* 0x154: scene + 0x35C8 */
    StateMachine *sm;           /* 0x158: scene + 0x3680 */
    u8 unk15C;                  /* 0x15C */
    u8 unk15D;                  /* 0x15D */
    u8 unk15E[2];               /* 0x15E */
};

extern "C" GameData *g_GameData;

/* Record of helper sprite `id` (0x53..0xA6). */
inline SpriteRec *SpriteRecOf(int id) {
    return &((SpriteRec *)g_GameData->spriteRecs)[id - 0x53];
}

/*
 * Entity id of a worker read through a volatile access: where the ROM loads the id before the
 * GameData pointer (`ldr rX, [self, #4]` right after the literal load), a plain read lets mwcc
 * allocate the registers the other way round (batch T idiom).
 */
inline int SpriteWorker_VId(SpriteWorker *self) {
    return *(volatile int *)&self->id;
}

extern "C" MapObj *FieldScene_GetMapConst(void *scene, int which);

/* Id of the map object `which` of the scene (1 = current map), -1 if there is none. */
inline int SW_MapId(void *scene, int which) {
    MapObj *m = FieldScene_GetMapConst(scene, which);
    return m ? m->id : -1;
}

#define SW_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
typedef char __check_SpriteSpot_size[(sizeof(SpriteSpot) == 4) ? 1 : -1];
typedef char __check_ShipItem_size[(sizeof(ShipItem) == 4) ? 1 : -1];
typedef char __check_FoundItem_size[(sizeof(FoundItem) == 4) ? 1 : -1];
SW_ASSERT_OFFSET(SpriteJob, count, 0x15);
SW_ASSERT_OFFSET(SpriteJob, medals, 0x18);
SW_ASSERT_OFFSET(SpriteJob, active, 0x1D);
typedef char __check_SpriteJob_size[(sizeof(SpriteJob) == 0x20) ? 1 : -1];
SW_ASSERT_OFFSET(SpriteWorker, unk4C, 0x4C);
SW_ASSERT_OFFSET(SpriteWorker, targetX, 0x58);
SW_ASSERT_OFFSET(SpriteWorker, unk60, 0x60);
SW_ASSERT_OFFSET(SpriteWorker, targetFound, 0x64);
SW_ASSERT_OFFSET(SpriteWorker, sm, 0x74);
typedef char __check_SpriteWorker_size[(sizeof(SpriteWorker) == 0x78) ? 1 : -1];
SW_ASSERT_OFFSET(SpriteWorkMgr, job, 0x150);
SW_ASSERT_OFFSET(SpriteWorkMgr, unk15D, 0x15D);
typedef char __check_SpriteWorkMgr_size[(sizeof(SpriteWorkMgr) == 0x160) ? 1 : -1];

#endif
