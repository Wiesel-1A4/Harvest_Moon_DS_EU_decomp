/*
 * Entity status accessor (SpriteRef, game/ListMenu.h): a stack object {vptr vtbl_SpriteRef,
 * inner object {vptr, id}} built by SpriteRef_Init. Entity ids 0x53..0xA6 (HSprite_IsWorkerId) use
 * the 0xC-byte records at GameData+0x5A54 (vtable vtbl_HSpriteStatusA), the others (0xA7..0xAE)
 * the 4-byte records at GameData+0x5E44 (vtable vtbl_HSpriteStatusB); both derive from the
 * abstract base with vtable vtbl_HSpriteStatus.
 * Probably the Harvest Sprites: the sprite list (SpriteListMenu, src/unk/unk_02034f48.cpp)
 * shows the ids 0x53..0xAE whose slot 8 is set (92) plus the event flags 0xAD..0xB5 (9) = 101;
 * slot 2 is drawn as a bar (max 255), slot 4 (ids < 0xA7) as a second bar.
 */

#include "types.h"
#include "game/GameData.h"
#include "game/ListMenu.h"
#include "game/PlacementNew.h"

#include "game/SpriteStatus.h"

struct StatusBase;

extern "C" {

extern const int s_WorkerId_Min;  /* 0x53 */
extern const int s_WorkerId_Max;  /* 0xA6 */
extern char vtbl_SpriteRef[];
extern char vtbl_HSpriteStatusB[];
extern char vtbl_HSpriteStatusA[];
extern char vtbl_HSpriteStatus[];
extern GameData *g_GameData;
BOOL InRange_IntE(const int &v, const int &lo, const int &hi);
BOOL HSprite_IsWorkerId(int id);
StatusBase *HSpriteStatus_DtorBody(StatusBase *self);
void _ZdlPv(void *p);

}  // extern "C"

/*
 * Inner object of SpriteRef (stand-ins without real vtables, the virtual functions below are
 * extern "C" functions taking the object): abstract base (vtable vtbl_HSpriteStatus = {0, D0
 * HSpriteStatus_DeletingDtor, HSpriteStatus_DefaultGetFriendship, HSpriteStatus_DefaultSetFriendship, HSpriteStatus_DefaultGetExperience, HSpriteStatus_DefaultSetExperience, HSpriteStatus_DefaultSetRescuedFlags,
 * HSpriteStatus_DefaultSetRescued, HSpriteStatus_DefaultIsRescued, HSpriteStatus_DefaultGetBit3, HSpriteStatus_DefaultGetBit4, HSpriteStatus_DefaultGetFlag16}).
 */
struct StatusBase {
    void *vtable;  /* 0x0 */
    int id;        /* 0x4: entity id */

    StatusBase() { vtable = vtbl_HSpriteStatus; }
};

/* Entities 0x53..0xA6, vtable vtbl_HSpriteStatusA = {D1 HSpriteStatusA_Dtor, D0 HSpriteStatusA_DeletingDtor, GetValue2
   HSprite_GetFriendship, SetValue2 HSprite_SetFriendship, GetValue3 HSprite_GetExperience, SetValue3 HSprite_SetExperience,
   HSprite_SetRescuedFlags, HSprite_SetRescued, HSprite_IsRescued, HSprite_GetBit3, HSprite_GetBit4, HSpriteStatus_DefaultGetFlag16}. */
struct StatusA : StatusBase {
    StatusA(int id_) {
        vtable = vtbl_HSpriteStatusA;
        id = id_;
    }
};

/* Entities 0xA7..0xAE, vtable vtbl_HSpriteStatusB = {D1 HSpriteStatusB_Dtor, D0 HSpriteStatusB_DeletingDtor, GetValue
   HSprite_ExtraGetFriendship, SetValue HSprite_ExtraSetFriendship, HSpriteStatus_DefaultGetExperience, HSpriteStatus_DefaultSetExperience, HSprite_ExtraSetRescuedFlags,
   HSprite_ExtraSetRescued, HSprite_ExtraIsRescued, HSprite_ExtraGetFlag1, HSprite_ExtraGetFlag2, HSprite_ExtraGetFlag16}. */
struct StatusB : StatusBase {
    StatusB(int id_) {
        vtable = vtbl_HSpriteStatusB;
        id = id_;
    }
};

/* The setters read the id like this (a plain read lets mwcc load the GameData pointer first and
   allocates the registers differently from the ROM). */
static inline int VId(StatusBase *s) {
    return *(volatile int *)&s->id;
}

static inline SpriteRec *RecA(int id) {
    return &((SpriteRec *)g_GameData->spriteRecs)[id - 0x53];
}

static inline StatusRecB *RecB(int id) {
    return &((StatusRecB *)g_GameData->staticEntityRecs)[id - 0xa7];
}

extern "C" {

/* Entity id 0x53..0xA6 (records at GameData+0x5A54). */
// 0x020a0344
BOOL HSprite_IsWorkerId(int id) {
    return InRange_IntE(id, s_WorkerId_Min, s_WorkerId_Max);
}

/* Constructor: the inner object's class depends on the id. */
// 0x020a0370
SpriteRef *SpriteRef_Init(SpriteRef *self, int id) {
    self->vtable = vtbl_SpriteRef;
    if (HSprite_IsWorkerId(id)) {
        new (&self->dataVtable) StatusA(id);
    } else {
        new (&self->dataVtable) StatusB(id);
    }
    return self;
}

/* Destructor (D1): destroys the inner object through its vtable. */
// 0x020a03e0
SpriteRef *SpriteRef_Destroy(SpriteRef *self) {
    self->vtable = vtbl_SpriteRef;
    self->Data()->~SpriteStatusData();
    return self;
}

/* Deleting destructor (D0). */
// 0x020a040c
SpriteRef *SpriteRef_Delete(SpriteRef *self) {
    self->vtable = vtbl_SpriteRef;
    self->Data()->~SpriteStatusData();
    _ZdlPv(self);
    return self;
}

/* StatusBase D0 (vtable slot 1). */
// 0x020a0440
StatusBase *HSpriteStatus_DeletingDtor(StatusBase *self) {
    _ZdlPv(self);
    return self;
}

/* StatusBase destructor body, called by the StatusA / StatusB destructors. */
// 0x020a0454
StatusBase *HSpriteStatus_DtorBody(StatusBase *self) {
    return self;
}

/* StatusA slot 2: value2 (0..255). */
// 0x020a0458
int HSprite_GetFriendship(StatusBase *self) {
    return RecA(self->id)->value2;
}

/* StatusA slot 3: sets value2, clamped to 0..255. */
// 0x020a0480
void HSprite_SetFriendship(StatusBase *self, int v) {
    SpriteRec *rec = RecA(VId(self));
    if (v < 0) {
        v = 0;
    }
    if (v > 0xff) {
        v = 0xff;
    }
    rec->value2 = v;
}

/* StatusA slot 4: value3 (0..255). */
// 0x020a04bc
int HSprite_GetExperience(StatusBase *self) {
    return RecA(self->id)->value3;
}

/* StatusA slot 5: sets value3, clamped to 0..255. */
// 0x020a04e4
void HSprite_SetExperience(StatusBase *self, int v) {
    SpriteRec *rec = RecA(VId(self));
    if (v < 0) {
        v = 0;
    }
    if (v > 0xff) {
        v = 0xff;
    }
    rec->value3 = v;
}

/* StatusA slot 8: rescued (the list shows the entity). */
// 0x020a0520
BOOL HSprite_IsRescued(StatusBase *self) {
    return RecA(self->id)->rescued ? TRUE : FALSE;
}

/* StatusA slot 7: sets rescued (and bit4). */
// 0x020a0558
void HSprite_SetRescued(StatusBase *self, BOOL flag4) {
    SpriteRec *rec = RecA(self->id);
    rec->rescued = 1;
    if (flag4) {
        rec->bit4 = 1;
    }
}

/* StatusA slot 6: sets rescued and bit3 (and bit4). */
// 0x020a05a0
void HSprite_SetRescuedFlags(StatusBase *self, BOOL flag4) {
    SpriteRec *rec = RecA(self->id);
    if (flag4) {
        rec->bit4 = 1;
    }
    rec->bit3 = 1;
    rec->rescued = 1;
}

/* StatusA slot 9: bit3. */
// 0x020a05ec
BOOL HSprite_GetBit3(StatusBase *self) {
    return RecA(self->id)->bit3 ? TRUE : FALSE;
}

/* StatusA slot 10: bit4. */
// 0x020a0624
BOOL HSprite_GetBit4(StatusBase *self) {
    return RecA(self->id)->bit4 ? TRUE : FALSE;
}

/* StatusB slot 2: value (0..255). */
// 0x020a065c
int HSprite_ExtraGetFriendship(StatusBase *self) {
    return RecB(self->id)->value;
}

/* StatusB slot 3: sets value, clamped to 0..255. */
// 0x020a0688
void HSprite_ExtraSetFriendship(StatusBase *self, int v) {
    StatusRecB *rec = RecB(VId(self));
    if (v < 0) {
        v = 0;
    }
    if (v > 0xff) {
        v = 0xff;
    }
    rec->value = v;
}

/* StatusB slot 8: flag0 (the list shows the entity). */
// 0x020a06cc
BOOL HSprite_ExtraIsRescued(StatusBase *self) {
    return RecB(self->id)->flag0 ? TRUE : FALSE;
}

/* StatusB slot 7: sets flag0 (the argument is ignored). */
// 0x020a0700
void HSprite_ExtraSetRescued(StatusBase *self, BOOL flag) {
    RecB(VId(self))->flag0 = 1;
}

/* StatusB slot 6: sets flag0, flag1 and flag16 (and flag2). */
// 0x020a0730
void HSprite_ExtraSetRescuedFlags(StatusBase *self, BOOL flag2) {
    StatusRecB *rec = RecB(VId(self));
    rec->flag0 = 1;
    rec->flag1 = 1;
    rec->flag16 = 1;
    if (flag2) {
        rec->flag2 = 1;
    }
}

/* StatusB slot 9: flag1. */
// 0x020a0774
BOOL HSprite_ExtraGetFlag1(StatusBase *self) {
    return RecB(self->id)->flag1 ? TRUE : FALSE;
}

/* StatusB slot 10: flag2. */
// 0x020a07a8
BOOL HSprite_ExtraGetFlag2(StatusBase *self) {
    return RecB(self->id)->flag2 ? TRUE : FALSE;
}

/* StatusB slot 11: flag16. */
// 0x020a07dc
BOOL HSprite_ExtraGetFlag16(StatusBase *self) {
    return RecB(self->id)->flag16 ? TRUE : FALSE;
}

/* Clears flag16 of the entities 0xA7..0xAE. Not referenced; r0 stays intact, so it returns its
   (unknown) first argument (a constructor or destructor?). */
// 0x020a0810
void *HSprite_ExtraClearFlag16All(void *self) {
    for (int id = 0xa7; id < 0xaf; id++) {
        RecB(id)->flag16 = 0;
    }
    return self;
}

/* Not referenced. */
// 0x020a084c
BOOL SpriteWork_IsJobTimerFull(void) {
    return *(s16 *)(g_GameData->unk5A34 + 0x16) == 4500;
}

/* StatusB D0. */
// 0x020a0878
StatusBase *HSpriteStatusB_DeletingDtor(StatusBase *self) {
    HSpriteStatus_DtorBody(self);
    _ZdlPv(self);
    return self;
}

/* StatusB D1. */
// 0x020a0894
StatusBase *HSpriteStatusB_Dtor(StatusBase *self) {
    HSpriteStatus_DtorBody(self);
    return self;
}

/* StatusA D0. */
// 0x020a08a8
StatusBase *HSpriteStatusA_DeletingDtor(StatusBase *self) {
    HSpriteStatus_DtorBody(self);
    _ZdlPv(self);
    return self;
}

/* StatusA D1. */
// 0x020a08c4
StatusBase *HSpriteStatusA_Dtor(StatusBase *self) {
    HSpriteStatus_DtorBody(self);
    return self;
}

/* Base slot 3. */
// 0x020a08d8
void HSpriteStatus_DefaultSetFriendship(StatusBase *self, int v) {
}

/* Base slot 6. */
// 0x020a08dc
void HSpriteStatus_DefaultSetRescuedFlags(StatusBase *self, BOOL flag) {
}

/* Base slot 7. */
// 0x020a08e0
void HSpriteStatus_DefaultSetRescued(StatusBase *self, BOOL flag) {
}

/* Base slot 9. */
// 0x020a08e4
BOOL HSpriteStatus_DefaultGetBit3(StatusBase *self) {
    return FALSE;
}

/* Base slot 10. */
// 0x020a08ec
BOOL HSpriteStatus_DefaultGetBit4(StatusBase *self) {
    return FALSE;
}

/* Base / StatusA slot 11. */
// 0x020a08f4
BOOL HSpriteStatus_DefaultGetFlag16(StatusBase *self) {
    return FALSE;
}

/* Base / StatusB slot 5. */
// 0x020a08fc
void HSpriteStatus_DefaultSetExperience(StatusBase *self, int v) {
}

/* Level 0..40 of a value (thresholds 100, 200, ... 1000000000); used for game variable 0xC0
   (GameVar_OnChanged, PlayerTitle_GetLevel). */
// 0x020a0900
int PlayerTitle_LevelOf(int value) {
    if (value < 100) {
        return 0;
    }
    if (value < 200) {
        return 1;
    }
    if (value < 300) {
        return 2;
    }
    if (value < 400) {
        return 3;
    }
    if (value < 500) {
        return 4;
    }
    if (value < 600) {
        return 5;
    }
    if (value < 700) {
        return 6;
    }
    if (value < 800) {
        return 7;
    }
    if (value < 900) {
        return 8;
    }
    if (value < 1000) {
        return 9;
    }
    if (value < 2000) {
        return 10;
    }
    if (value < 3000) {
        return 11;
    }
    if (value < 4000) {
        return 12;
    }
    if (value < 5000) {
        return 13;
    }
    if (value < 6000) {
        return 14;
    }
    if (value < 7000) {
        return 15;
    }
    if (value < 8000) {
        return 16;
    }
    if (value < 9000) {
        return 17;
    }
    if (value < 10000) {
        return 18;
    }
    if (value < 20000) {
        return 19;
    }
    if (value < 25000) {
        return 20;
    }
    if (value < 30000) {
        return 21;
    }
    if (value < 40000) {
        return 22;
    }
    if (value < 50000) {
        return 23;
    }
    if (value < 60000) {
        return 24;
    }
    if (value < 70000) {
        return 25;
    }
    if (value < 100000) {
        return 26;
    }
    if (value < 200000) {
        return 27;
    }
    if (value < 1000000) {
        return 28;
    }
    if (value < 50000000) {
        return 29;
    }
    if (value < 100000000) {
        return 30;
    }
    if (value < 150000000) {
        return 31;
    }
    if (value < 200000000) {
        return 32;
    }
    if (value < 250000000) {
        return 33;
    }
    if (value < 300000000) {
        return 34;
    }
    if (value < 350000000) {
        return 35;
    }
    if (value < 400000000) {
        return 36;
    }
    if (value < 450000000) {
        return 37;
    }
    if (value < 500000000) {
        return 38;
    }
    if (value < 1000000000) {
        return 39;
    }
    return 40;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void SpriteRef_Destroy(void);
void SpriteRef_Delete(void);
void HSpriteStatusB_Dtor(void);
void HSpriteStatusB_DeletingDtor(void);
void HSprite_ExtraGetFriendship(void);
void HSprite_ExtraSetFriendship(void);
void HSpriteStatus_DefaultGetExperience(void);
void HSpriteStatus_DefaultSetExperience(void);
void HSprite_ExtraSetRescuedFlags(void);
void HSprite_ExtraSetRescued(void);
void HSprite_ExtraIsRescued(void);
void HSprite_ExtraGetFlag1(void);
void HSprite_ExtraGetFlag2(void);
void HSprite_ExtraGetFlag16(void);
void HSpriteStatusA_Dtor(void);
void HSpriteStatusA_DeletingDtor(void);
void HSprite_GetFriendship(void);
void HSprite_SetFriendship(void);
void HSprite_GetExperience(void);
void HSprite_SetExperience(void);
void HSprite_SetRescuedFlags(void);
void HSprite_SetRescued(void);
void HSprite_IsRescued(void);
void HSprite_GetBit3(void);
void HSprite_GetBit4(void);
void HSpriteStatus_DefaultGetFlag16(void);
void HSpriteStatus_DeletingDtor(void);
void HSpriteStatus_DefaultGetFriendship(void);
void HSpriteStatus_DefaultSetFriendship(void);
void HSpriteStatus_DefaultSetRescuedFlags(void);
void HSpriteStatus_DefaultSetRescued(void);
void HSpriteStatus_DefaultIsRescued(void);
void HSpriteStatus_DefaultGetBit3(void);
void HSpriteStatus_DefaultGetBit4(void);
#pragma explicit_zero_data on
u32 data_02189a60[] = {
    0xffff0000, 0x000000ae, 0x00000000, 0x00000053,
};
u32 s_WorkerId_Min[] = {
    0x00000053,
};
u32 s_WorkerId_Max[] = {
    0x000000a6, 0x00000000, 0x00000000,
};
void *vtbl_SpriteRef[] = {
    (void *)SpriteRef_Destroy, (void *)SpriteRef_Delete, NULL,
    NULL,
};
void *vtbl_HSpriteStatusB[] = {
    (void *)HSpriteStatusB_Dtor, (void *)HSpriteStatusB_DeletingDtor, (void *)HSprite_ExtraGetFriendship,
    (void *)HSprite_ExtraSetFriendship, (void *)HSpriteStatus_DefaultGetExperience, (void *)HSpriteStatus_DefaultSetExperience,
    (void *)HSprite_ExtraSetRescuedFlags, (void *)HSprite_ExtraSetRescued, (void *)HSprite_ExtraIsRescued,
    (void *)HSprite_ExtraGetFlag1, (void *)HSprite_ExtraGetFlag2, (void *)HSprite_ExtraGetFlag16,
    NULL, NULL,
};
void *vtbl_HSpriteStatusA[] = {
    (void *)HSpriteStatusA_Dtor, (void *)HSpriteStatusA_DeletingDtor, (void *)HSprite_GetFriendship,
    (void *)HSprite_SetFriendship, (void *)HSprite_GetExperience, (void *)HSprite_SetExperience,
    (void *)HSprite_SetRescuedFlags, (void *)HSprite_SetRescued, (void *)HSprite_IsRescued,
    (void *)HSprite_GetBit3, (void *)HSprite_GetBit4, (void *)HSpriteStatus_DefaultGetFlag16,
    NULL, NULL,
};
void *vtbl_HSpriteStatus[] = {
    NULL, (void *)HSpriteStatus_DeletingDtor, (void *)HSpriteStatus_DefaultGetFriendship,
    (void *)HSpriteStatus_DefaultSetFriendship, (void *)HSpriteStatus_DefaultGetExperience, (void *)HSpriteStatus_DefaultSetExperience,
    (void *)HSpriteStatus_DefaultSetRescuedFlags, (void *)HSpriteStatus_DefaultSetRescued, (void *)HSpriteStatus_DefaultIsRescued,
    (void *)HSpriteStatus_DefaultGetBit3, (void *)HSpriteStatus_DefaultGetBit4, (void *)HSpriteStatus_DefaultGetFlag16,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
