#ifndef GAME_UNK0218C670_H
#define GAME_UNK0218C670_H

#include "types.h"
#include "game/GameData.h"
#include "game/human_npc.h"

/*
 * GameData+0x61E8 (4 bytes): saved state of entity 0xAF (Prowler).
 */
struct Unk61E8 {
    s8 active;     /* 0x0: 0 = not on the map */
    s8 appeared;   /* 0x1: set when it appeared (at 20:00, Prowler_TryAppear) */
    s8 hp;         /* 0x2: 0x7F at reset; -0x14 per hit (Prowler_HitByTool), -5 (Prowler_HitByPet35) */
    s8 state;      /* 0x3: 0 enter, 1 wander, 2 hit, 3 flee, 4 leave */
};

/*
 * Entity 0xAF (0x80 bytes, constructor Prowler_Init, vtable data_0218c670 = {D1 Prowler_Dtor,
 * D0 Prowler_DeletingDtor, Update Prowler_Update, Prowler_Animate, Draw Prowler_Draw, MovingEntity_ShowIcon,
 * MovingEntity_HideIcon}): a creature that appears at 20:00 on the map of the player, walks around, can
 * be hit (hp) and flees. Only the fields used by the decompiled functions are named.
 */
class Prowler : public MovingEntity {
public:
    void *farmAnimals;       /* 0x70: passed to FarmAnimal_ListUpsetOnFarm / FarmAnimal_ListFindAttackTarget / FarmAnimal_ListHasAttackTarget / FarmAnimal_ListAttack */
    Unk61E8 *save;     /* 0x74: &GameData::unk61E8 */
    u8 unk78;          /* 0x78 */
    s8 stepCounter;          /* 0x79: step counter */
    s8 timer;          /* 0x7A: timer */
    u8 pad7B;
    s16 target;         /* 0x7C: target entity (index of GameData::entityPos), -1 = none */
    u16 unk7E;         /* 0x7E: timer */
};

extern "C" MapObj *FieldScene_GetMapConst(void *scene, int which);

/* Map id of the scene's map `which` (0/1), -1 if there is none. */
inline int SceneMapId(void *scene, int which) {
    MapObj *map = FieldScene_GetMapConst(scene, which);
    return map ? map->id : -1;
}

/* Collision attributes of the tile (x, y) of a map. */
extern "C" u32 Map_GetAttr(void *map, int x, int y);

/* The tile (x, y) blocks movement (attribute bits 0, 1, 3). */
inline u8 IsBlocked(void *map, int x, int y) {
    return Map_GetAttr(map, x, y) & 0xb;
}

#define UNK0218C670_ASSERT_OFFSET(field, off) \
    typedef char __check_Unk0218c670_##field[((unsigned long)&((Prowler *)0)->field == (off)) ? 1 : -1]
UNK0218C670_ASSERT_OFFSET(save, 0x74);
UNK0218C670_ASSERT_OFFSET(target, 0x7C);
typedef char __check_Unk0218c670_size[(sizeof(Prowler) == 0x80) ? 1 : -1];

#endif
