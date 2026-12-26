#ifndef GAME_FIELDENTITY_H
#define GAME_FIELDENTITY_H

#include "types.h"
#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/map.h"
#include "game/SpriteStatus.h"

/*
 * Map entities derived from Entity / MovingEntity (game/human_npc.h) and their lists in the
 * field scene (src/static_entity_020e00e8.cpp, src/unk/unk_020e0d74.cpp).
 */

/* Sprite of an entity (MapSprite layout at Entity+0x10) and its cell animation. */
inline MapSprite *Entity_Sprite(Entity *self) { return (MapSprite *)&self->x; }
inline MapSpriteAnim *Entity_Anim(Entity *self) { return (MapSpriteAnim *)&self->cellAnim; }

/*
 * Entities 0xA7..0xAE (0x4C bytes): eight static objects (g_StaticEntities, built by
 * StaticEntityList_Init with StaticEntity_Init(self, kind)), vtable vtbl_StaticEntity = {D1 StaticEntity_Dtor,
 * D0 StaticEntity_Delete, vfunc08 StaticEntity_Update (0xAE steps back to its resting direction 3), vfunc0C StaticEntity_Animate,
 * vfunc10 StaticEntity_Draw, Entity_NopShowIcon, Entity_HideIcon}. Only present while StatusRecB::flag0
 * is set; 0xAD is never shown.
 */
class Entity0218b310 : public Entity {
public:
    int kind;           /* 0x40: entity id 0xA7..0xAE */
    StatusRecB *rec;    /* 0x44: GameData+0x5E44 + (kind - 0xA7) * 4 */
    s16 unk48;          /* 0x48 */
    s16 timer;          /* 0x4A: frames until the next turn (0xAE) or random animation set (others) */
};

/* Scene+0x3474: the eight entities 0xA7..0xAE (StaticEntityList_Init). */
struct StaticEntityList {
    Entity0218b310 *sprites[8];  /* 0x000 */
    u8 unk20[0x130];             /* 0x020 */
    u8 paused;                   /* 0x150: skips vfunc0C / vfunc10 (StaticEntityList_Pause / StaticEntityList_Resume) */
};

/* Entities 0x53..0xA6: SpriteWorker (game/SpriteWork.h). */

/* GameData+0x61A8: state of the entities 0xB3..0xC2 (4 bytes each). */
struct Unk61A8Rec {
    s8 creatureType;    /* 0x0: creature type 0..9 (vfunc20 / vfunc30) */
    s8 kind;    /* 0x1: 0 = none (empty class vtbl_MineCreatureNone) */
    s8 unk2;    /* 0x2: hit points? (lowered by tool hits in vfunc24; 0 = state 3) */
    u8 unk3;    /* 0x3 */
};

/*
 * Entities 0xB3..0xC2 (0x88 bytes; 16 objects in the heap block of MineCreatureList, shown on the
 * maps 0x3A..0x3F). MineCreatureList_Create(list, kind, id) builds them on the base vtable vtbl_MineCreatureBase
 * = {D1 MineCreatureBase_Dtor, D0 MineCreatureBase_Delete, FarmAnimal_BaseUpdate, FarmAnimal_BaseAnimate, vfunc10 MineCreature_DrawBase,
 * MovingEntity_ShowIcon, MovingEntity_HideIcon}; kind 0 gets the empty class vtbl_MineCreatureNone (slots
 * MineCreatureNone_Dtor, MineCreatureNone_DeletingDtor, MineCreatureNone_Update .. MineCreatureNone_GetState), the others vtbl_MineCreature =
 * {D1 MineCreature_Dtor, D0 MineCreature_Delete, vfunc08 MineCreature_Update, vfunc0C MineCreature_Animate, vfunc10
 * MineCreature_Draw, MovingEntity_ShowIcon, MovingEntity_HideIcon, vfunc1C MineCreature_Reset, vfunc20 MineCreature_ResetRandomPos,
 * vfunc24 MineCreature_HitByTool, vfunc28 MineCreature_GetState, vfunc2C MineCreature_Kill, vfunc30 MineCreature_ResetAtPos}.
 */
class Entity0218b3bc : public MovingEntity {
public:
    virtual void vfunc1C();  /* reset */
    virtual void vfunc20();
    virtual void vfunc24();
    virtual int vfunc28();   /* state (0x80) */
    virtual void vfunc2C();
    virtual void vfunc30();

    u8 unk70;          /* 0x70: 1 for kind 0 */
    int entityId;      /* 0x74 */
    Unk61A8Rec *rec;   /* 0x78: GameData+0x61A8 + (id - 0xB3) * 4 */
    s16 unk7C;         /* 0x7C */
    s16 unk7E;         /* 0x7E */
    s8 state;          /* 0x80 */
    s8 blinkFrames;          /* 0x81: frame counter of state 3 (blinking, gone at 35) */
    s16 unk82;         /* 0x82: 0x200 after a hit (vfunc24) */
    s16 unk84;         /* 0x84 */
    u8 unk86[2];
};

/* Scene+0x3674: the entities 0xB3..0xC2 (constructor MineCreatureList_Init, destructor MineCreatureList_Dtor). */
struct MineCreatureList {
    Entity0218b3bc *objs;   /* 0x0: heap block of 16 objects (0x880 bytes) */
    u8 paused;              /* 0x4: skips vfunc0C / vfunc10 */
};

#define FE_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

typedef char __check_Entity0218b310_size[(sizeof(Entity0218b310) == 0x4C) ? 1 : -1];
FE_ASSERT_OFFSET(StaticEntityList, paused, 0x150);
typedef char __check_Entity0218b3bc_size[(sizeof(Entity0218b3bc) == 0x88) ? 1 : -1];
FE_ASSERT_OFFSET(Entity0218b3bc, state, 0x80);
FE_ASSERT_OFFSET(Entity0218b3bc, unk84, 0x84);

#endif
