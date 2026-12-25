#ifndef GAME_UNK0212286C_H
#define GAME_UNK0212286C_H

#include "types.h"
#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/map.h"

/*
 * Entities 0xB0..0xB2 (src/unk/unk_0212286c.cpp): up to three creatures of kind 0x15..0x26
 * (GameData::wildAnimals[id - 0xB0].kind) that WildAnimalList_Spawn spawns at random on the maps 0..9
 * depending on the hour and the season (chances s_WildAnimalSpawnChances), each with its own sprite.
 *
 * Base class WildAnimalBase (0x54 bytes, vtable vtbl_WildAnimalBase = {D1 WildAnimalBase_Dtor, D0 WildAnimalBase_DeletingDtor,
 * FarmAnimal_BaseUpdate, Entity_AnimateDefault, Entity_DrawDefault, Entity_NopShowIcon, Entity_HideIcon, 3 pure virtual}),
 * built by WildAnimalList_Construct as one of:
 *   WildAnimal (unk40 = 0, vtable vtbl_WildAnimal = {D1 WildAnimal_Dtor, D0 WildAnimal_DeletingDtor,
 *       Update WildAnimal_Update, WildAnimal_Animate, Entity_DrawDefault, Entity_NopShowIcon, Entity_HideIcon,
 *       Reset WildAnimal_Reset, WildAnimal_LoadGfx, WildAnimal_Place}): an active creature;
 *   WildAnimalNone (unk40 = 1, vtable vtbl_WildAnimalNone: only empty functions): an unused slot.
 * The constructors/destructors are written as free functions with explicit vptr stores.
 */

/* Saved state of an entity: Unk614CRec (GameData::wildAnimals[id - 0xB0], game/GameData.h). */
typedef char __check_Unk614CRec_size[(sizeof(Unk614CRec) == 0xC) ? 1 : -1];

class WildAnimalBase : public Entity {
public:
    virtual void Reset();                         /* 0x1C */
    virtual void vfunc20(void *scene, int which); /* 0x20 */
    virtual void vfunc24(void *scene);            /* 0x24 */

    u8 unk40[8];       /* 0x40: [0] 1 = unused slot (WildAnimalNone); [4..7] (0x44): entity id */
    Unk614CRec *rec;   /* 0x48: &GameData::wildAnimals[id - 0xB0] */
    u16 unk4C;         /* 0x4C */
    u16 timer;         /* 0x4E: timer */
    u16 soundTimer;         /* 0x50: sound timer (300) */
    u16 unk52;         /* 0x52 */

    /* Entity+0x10 is a MapSprite: its animation state at 0x20. */
    MapSpriteAnim *Anim() { return (MapSpriteAnim *)&cellAnim; }
};

#define UNK0218C7F8_ASSERT_OFFSET(field, off) \
    typedef char __check_Unk0218c7f8_##field[((unsigned long)&((WildAnimalBase *)0)->field == (off)) ? 1 : -1]
UNK0218C7F8_ASSERT_OFFSET(rec, 0x48);
UNK0218C7F8_ASSERT_OFFSET(unk52, 0x52);
typedef char __check_Unk0218c7f8_size[(sizeof(WildAnimalBase) == 0x54) ? 1 : -1];

/* Owner of the entities 0xB0..0xB2 (8 bytes at scene+0x35EC, constructor WildAnimalList_Init). */
struct WildAnimalList {
    WildAnimalBase *objs;  /* 0x0: 3 entities (0xFC bytes from _Znam) */
    u8 frozen;            /* 0x4: set: no updates (WildAnimalList_Animate, WildAnimalList_Draw) */
};

/*
 * OBJ character slot bitmap (the global g_ObjCharSlotsMain, set up by ObjCharSlots_Init(.., 0x138, ..)):
 * 128 slots of 8 units, bit set = used. ObjCharSlots_GetKindSize gives the size of a sprite kind,
 * ObjCharSlots_Alloc allocates (returns the slot << 3), ObjCharSlots_FreeOne / ObjCharSlots_FreeKind free.
 */
struct ObjCharSlotBitmap {
    u32 bits[4];   /* 0x00 */
    u16 start;     /* 0x10: first free slot after a reset */
    u16 end;       /* 0x12: last one */
    u16 unk14;     /* 0x14: 0x7F */
};

#endif
