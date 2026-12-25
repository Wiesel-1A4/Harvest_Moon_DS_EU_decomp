#ifndef GAME_FARMANIMAL_H
#define GAME_FARMANIMAL_H

#include "types.h"
#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/map.h"

/*
 * Farm animals on the map (src/unk/unk_020c32bc.cpp): entities 0x37..0x52, one 0xCC-byte object
 * per GameData::animals record (AnimalRec), built by FarmAnimal_ListConstruct(list, kind, id) on the record's
 * kind:
 *   kind 0: empty class vtbl_FarmAnimalNone (base slots only, D1 FarmAnimalNone_Dtor, D0 FarmAnimalNone_DeletingDtor)
 *   kind 1: vtbl_FarmAnimalCow (ctor FarmAnimal_CowInit)   kind 2: vtbl_FarmAnimalSheep (ctor FarmAnimal_SheepInit)
 *   kind 3: vtbl_FarmAnimalChicken (ctor FarmAnimal_ChickenInit)   kind 4: vtbl_FarmAnimalDuck (ctor FarmAnimal_DuckInit)
 * Base class FarmAnimal (vtable vtbl_FarmAnimal, D1 FarmAnimal_Destroy, D0 FarmAnimal_DeletingDtor) on MovingEntity
 * (constructor MovingEntity_Init). Virtual slots are named by their vtable offset; the comments name
 * the base implementation (most are empty) and the list function that calls the slot.
 * The virtual functions are only declared here: code never lets the compiler construct these.
 */
class FarmAnimal : public MovingEntity {
public:
    virtual void vfunc1C();                       /* reset (after construction); base FarmAnimal_BaseResetRecord */
    virtual void vfunc20(MapObj *map, int a, void *scene); /* base FarmAnimal_BaseLoadGfx; list FarmAnimal_ListLoadGfx */
    virtual void vfunc24(void *arg);              /* base FarmAnimal_BaseNewDay; list FarmAnimal_ListNewDay */
    virtual void vfunc28(int a);                  /* base FarmAnimal_BasePet; list FarmAnimal_ListPet */
    virtual void vfunc2C(int a);                  /* base FarmAnimal_BaseDrop; list FarmAnimal_ListDropCarried */
    virtual void vfunc30();                       /* base FarmAnimal_BaseReturnToFarm; list FarmAnimal_ListReturnToFarm */
    virtual void vfunc34(int a);                  /* base FarmAnimal_BaseSkipNight; list FarmAnimal_ListSkipNight */
    virtual void vfunc38();                       /* base FarmAnimal_BaseHoldStill; list FarmAnimal_ListHoldStill */
    virtual BOOL vfunc3C();                       /* base FarmAnimal_BaseCanMilk (FALSE) */
    virtual BOOL vfunc40();                       /* base FarmAnimal_BaseCanShear (FALSE) */
    virtual BOOL vfunc44();                       /* base FarmAnimal_BaseCanBrush (FALSE) */
    virtual BOOL vfunc48();                       /* base FarmAnimal_BaseCanPickUp (FALSE) */
    virtual void vfunc4C();                       /* base FarmAnimal_BaseMakePregnant; list FarmAnimal_ListMakePregnant */
    virtual void vfunc50(int a);                  /* base FarmAnimal_BaseCure; list FarmAnimal_ListCure */
    virtual void vfunc54();                       /* base FarmAnimal_BaseMilk; list FarmAnimal_ListMilk */
    virtual void vfunc58();                       /* base FarmAnimal_BaseNop58 */
    virtual void vfunc5C(void *scene);            /* base FarmAnimal_BaseBrush; list FarmAnimal_ListBrush */
    virtual void vfunc60();                       /* base FarmAnimal_BaseSetCare1; list FarmAnimal_ListSetCare1 */
    virtual void vfunc64();                       /* base FarmAnimal_BaseBump; list FarmAnimal_ListBumpLivestock */
    virtual void vfunc68(int a);                  /* base FarmAnimal_BaseHearBell; list FarmAnimal_ListHearBell */
    virtual void vfunc6C(int a, int b, int c, int d); /* base FarmAnimal_BaseHearBellAt; list FarmAnimal_ListHearBellAt */
    virtual void vfunc70(int a);                  /* base FarmAnimal_BaseHitByTool; list FarmAnimal_ListToolUsed */
    virtual void vfunc74(int a);                  /* base FarmAnimal_BaseAttacked; list FarmAnimal_ListAttack */
    virtual void vfunc78(int a, int b);           /* base FarmAnimal_BaseSendTo; list FarmAnimal_ListSendSelected */
    virtual void vfunc7C();                       /* base FarmAnimal_BaseSelect; list FarmAnimal_ListSelectAt */
    virtual void vfunc80();                       /* base FarmAnimal_BaseSetGrowth */
    virtual u32 vfunc84();                        /* base FarmAnimal_BaseGetFlag82 (0); list FarmAnimal_ListUpdateFlag82 */
    virtual void vfunc88(int a);                  /* base FarmAnimal_BaseSetFlag82; list FarmAnimal_ListUpdateFlag82 */
    virtual void vfunc8C(int a);                  /* base FarmAnimal_BaseSetPlayerRiding; list FarmAnimal_ListSetPlayerRiding */
    virtual void vfunc90(int a);                  /* base FarmAnimal_BaseShearPatch; list FarmAnimal_ListShear */
    virtual void vfunc94(int a, int b, int c);    /* base FarmAnimal_BaseHarvest; list FarmAnimal_ListHarvestOne */

    int kind;  /* 0x70: AnimalRec::kind at construction (0 = no animal) */
};

/* An element of the animal array (0xCC bytes): the derived classes fill 0x74..0xCC. */
class FarmAnimalAny : public FarmAnimal {
public:
    u8 body[0xCC - 0x74];
};

/*
 * The 28 animal objects of the field scene (scene + 0x35C8; constructor FarmAnimal_ListInit, vtable
 * vtbl_FarmAnimalList = {D1 FarmAnimal_ListDestroy, D0 FarmAnimal_ListDelete}).
 */
struct FarmAnimalList {
    void *vtable;             /* 0x00 */
    FarmAnimalAny *animals;   /* 0x04: heap block of 28 objects (0x1650 bytes) */
    u8 paused;                /* 0x08: skips vfunc0C / vfunc10 */
    u8 unk9[3];
    int unkC;                 /* 0x0C */
    int searchPos;                /* 0x10: search position (FarmAnimal_ListFindNeedingCare / FarmAnimal_ListFindHarvest) */
    int searchMap;                /* 0x14: map searched (1, 0x41..0x47, 0x37; -1 = done) */
    int targetEntity;                /* 0x18: entity id or -1 */
    int unk1C;                /* 0x1C */
    int unk20;                /* 0x20: -1 at construction */
};

/*
 * The .data section of src/unk/unk_020c32bc.cpp (s_FarmAnimal_0): +0x18..+0x3C hold ten function-
 * local statics initialised at run time (half sizes of the hit boxes of FarmAnimal_ListFindFacing / 0x020c7544
 * / 0x020c774c), each with a guard word in the .bss g_FarmAnimal_1[10] (bit 0 = initialised).
 * Written out by hand until the data pass (FA_STATIC_INIT).
 */
struct FarmAnimalStatics {
    u8 unk0[0x18];
    s32 v[10];  /* 0x18 */
};

#define FA_STATIC_INIT(k, value)                \
    if (!(g_FarmAnimal_1[k] & 1)) {              \
        s_FarmAnimal_0.v[k] = (value);           \
        g_FarmAnimal_1[k] |= 1;                  \
    }

/* The animal record of an entity id 0x37..0x52. */
#define FA_REC(id) (g_GameData->animals[(id) - 0x37])

#define FA_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

FA_ASSERT_OFFSET(FarmAnimal, kind, 0x70);
typedef char __check_FarmAnimal_size[(sizeof(FarmAnimal) == 0x74) ? 1 : -1];
typedef char __check_FarmAnimalAny_size[(sizeof(FarmAnimalAny) == 0xCC) ? 1 : -1];
FA_ASSERT_OFFSET(FarmAnimalList, unk20, 0x20);

#endif
