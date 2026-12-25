// Farm animals: the per-kind accessor classes for GameData::animals (entity ids 0x37..0x52),
// and two inventory/recipe queries.

#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/inventory.h"
#include "game/PlacementNew.h"
#include "game/AnimalRef.h"

/* The accessor classes (AnimalData, AnimalObj): see game/AnimalRef.h. */

/* The record of an accessor (keeps the `mla` address form of the getters). */
#define REC(self) (g_GameData->animals[(self)->id - 0x37])

extern "C" GameData *g_GameData;

/*
 * The record of an accessor as a pointer: the setters read the id first (the ROM keeps that load
 * ahead of the address computation, which a plain read does not reproduce).
 */
static inline AnimalRec *RecOf(AnimalData *self) {
    int id = *(volatile int *)&self->id;
    return &g_GameData->animals[id - 0x37];
}

BOOL Recipe_IsKnown(u32 recipe);
int Recipe_CountForUtensil(int category);

extern "C" {

extern const Item s_ProductItemTemplates[];
extern const Item s_EmptyItem;
extern char vtbl_DayStamp[];
extern char vtbl_AnimalRef[];
extern char vtbl_AnimalDuck[];
extern char vtbl_AnimalChicken[];
extern char vtbl_AnimalSheep[];
extern char vtbl_AnimalCow[];
extern char vtbl_AnimalNone[];
extern char vtbl_AnimalData[];
extern GameData *g_GameData;
void _ZN18ScopedRucksackViewD1Ev(void *view);
int Recipe_GetCategoryStart(int category);
void _ZN17ScopedStorageViewD1Ev(void *view);
AnimalObj *AnimalRef_Init(AnimalObj *self, int id);
AnimalObj *AnimalRef_Destroy(AnimalObj *self);
int AnimalRef_GetKind(AnimalObj *self);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
ItemViewObj *FridgeView_Construct(ItemViewObj *self);
void Inventory_AddItem(const Item *item, int count);
void _ZdlPv(void *p);

/* TRUE if the rucksack index i is in use (the view is built for the check). */
static inline BOOL RucksackHasIndex(u32 i) {
    RucksackViewObj view;
    RucksackView_Construct(&view);
    BOOL res = i < view.View()->Size();
    _ZN18ScopedRucksackViewD1Ev(&view);
    return res;
}

// 0x0209e580
/* TRUE if the rucksack or storage 0 holds an item with the same id and variant. */
BOOL Inventory_HasInRucksackOrFridge(const Item *item) {
    u32 i;
    for (i = 0; RucksackHasIndex(i); i++) {
        RucksackViewObj view;
        RucksackView_Construct(&view);
        Item it = view.items->At(i);
        _ZN18ScopedRucksackViewD1Ev(&view);
        if (item->id == it.id && item->variant == it.variant) {
            return TRUE;
        }
    }
    for (i = 0; i < 162; i++) {
        Item it;
        ItemViewObj view;
        FridgeView_Construct(&view);
        Item &src = view.items->At(i);
        ((u16 *)&it)[0] = ((u16 *)&src)[0];
        ((u16 *)&it)[1] = ((u16 *)&src)[1];
        _ZN17ScopedStorageViewD1Ev(&view);
        if (item->id == it.id && item->variant == it.variant) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0209e6dc
/* TRUE if any recipe of the category is known (Recipe_IsKnown). */
BOOL Recipe_IsCategoryKnown(int category) {
    int start = Recipe_GetCategoryStart(category);
    int end = start + Recipe_CountForUtensil(category);
    for (int i = start; i < end; i++) {
        if (Recipe_IsKnown(i)) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0209e728
void Cooking_RemoveIngredients(const Item *items, int count) {
    for (int i = 0; i < count; i++) {
        Inventory_AddItem(&items[i], -1);
    }
}

/* The inline constructors of the accessor classes (base vptr, id, then the class's vptr). */
struct AnimalDataObj {
    void *vtable;
    int id;

    AnimalDataObj(int id, void *vt) {
        vtable = vtbl_AnimalData;
        this->id = id;
        vtable = vt;
    }
};

// 0x0209e764
/* Builds the accessor of animal `id` (entity 0x37..0x52); the class depends on the kind. */
AnimalObj *AnimalRef_Init(AnimalObj *self, int id) {
    self->vtable = vtbl_AnimalRef;
    switch (g_GameData->animals[id - 0x37].kind) {
    case 1:
        new (&self->dataVtable) AnimalDataObj(id, vtbl_AnimalCow);
        break;
    case 2:
        new (&self->dataVtable) AnimalDataObj(id, vtbl_AnimalSheep);
        break;
    case 3:
        new (&self->dataVtable) AnimalDataObj(id, vtbl_AnimalChicken);
        break;
    case 4:
        new (&self->dataVtable) AnimalDataObj(id, vtbl_AnimalDuck);
        break;
    case 0:
    default:
        new (&self->dataVtable) AnimalDataObj(id, vtbl_AnimalNone);
        break;
    }
    return self;
}

// 0x0209e870
AnimalObj *AnimalRef_Destroy(AnimalObj *self) {
    self->vtable = vtbl_AnimalRef;
    self->Data()->~AnimalData();
    return self;
}

// 0x0209e89c
AnimalObj *AnimalRef_Delete(AnimalObj *self) {
    self->vtable = vtbl_AnimalRef;
    self->Data()->~AnimalData();
    _ZdlPv(self);
    return self;
}

// 0x0209e8d0
void AnimalData_Dtor(AnimalData *self) {
}

// 0x0209e8d4
/* Kind of the animal (0 = no animal, 1..4). */
int AnimalRef_GetKind(AnimalObj *self) {
    return g_GameData->animals[self->id - 0x37].kind;
}

// 0x0209e904
int Animal_CowGetStage(AnimalData *self) {
    u32 age = REC(self).growthDays;
    if (age >= 21) {
        return self->vfunc14() ? 3 : 0;
    }
    return age >= 14 ? 1 : 2;
}

// 0x0209e968
int Animal_SheepGetStage(AnimalData *self) {
    u32 age = REC(self).growthDays;
    if (age >= 14) {
        return self->vfunc14() ? 3 : 0;
    }
    return 2;
}

// 0x0209e9c4
int Animal_BirdGetStage(AnimalData *self) {
    return REC(self).growthDays >= 7 ? 0 : 2;
}

// 0x0209ea00
void Animal_IncGrowthDays(AnimalData *self) {
    AnimalRec &rec = REC(self);
    if (rec.growthDays < 31) {
        rec.growthDays++;
    }
}

// 0x0209ea50
int Animal_GetCondition(AnimalData *self) {
    return REC(self).unk0_8;
}

// 0x0209ea80
void Animal_SetCondition(AnimalData *self, int v) {
    REC(self).unk0_8 = v;
}

// 0x0209eabc
int Animal_GetDaysLived(AnimalData *self) {
    return REC(self).unk0_11;
}

// 0x0209eaec
void Animal_SetDaysLived(AnimalData *self, int v) {
    if (v < 0) {
        v = 0;
    }
    if ((u32)v > 1000) {
        v = 1000;
    }
    REC(self).unk0_11 = v;
}

// 0x0209eb44
int Animal_GetAffection(AnimalData *self) {
    return REC(self).unk0_21;
}

// 0x0209eb74
void Animal_SetAffection(AnimalData *self, int v) {
    if (v < 0) {
        v = 0;
    }
    if ((u32)v > 1000) {
        v = 1000;
    }
    REC(self).unk0_21 = v;
}

// 0x0209ebcc
BOOL Animal_IsPregnant(AnimalData *self) {
    return REC(self).a.flag2 != 0;
}

// 0x0209ec04
void Animal_SetPregnant(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->a.flag2 = b;
}

// 0x0209ec44
DayStampObj Animal_GetBirthday(AnimalData *self) {
    return DayStampObj(REC(self).birthDay);
}

/* DayStamp temporary without the vtable (its vptr store is dead; only the stack slot remains). */
struct DayStampTmp {
    void *vtable;
    u16 days;

    DayStampTmp(int year, int season, int day) : days(year * 120 + season * 30 + day) {}
    ~DayStampTmp() {}
};

// 0x0209ec7c
void Animal_SetBirthday(AnimalData *self, int year, int season, int day) {
    REC(self).birthDay = DayStampTmp(year, season, day).days;
}

// 0x0209ecc4
int Animal_CowGetK1Bits(AnimalData *self) {
    return REC(self).a.k1.unk0;
}

// 0x0209ecf4
void Animal_CowSetK1Bits(AnimalData *self, int v) {
    AnimalRec *rec = RecOf(self);
    rec->a.k1.unk0 = v;
}

// 0x0209ed34
BOOL Animal_SheepIsUnshorn(AnimalData *self) {
    return REC(self).a.k2.mask == 0;
}

// 0x0209ed6c
BOOL Animal_SheepIsFullyShorn(AnimalData *self) {
    return REC(self).a.k2.mask == 0x3F;
}

/* One bit of k2.mask with its 3-bit counter: after 8 days the bit is cleared. */
#define COUNT_DOWN(bit, field)                          \
    if (rec->a.k2.mask & (bit)) {                       \
        if (field == 7) {                               \
            rec->a.k2.mask = (u8)(rec->a.k2.mask - (bit)); \
            field = 0;                                  \
        } else {                                        \
            field = (u8)(field + 1);                    \
        }                                               \
    }

// 0x0209eda8
void Animal_SheepRegrowWool(AnimalData *self) {
    AnimalRec *rec = RecOf(self);
    COUNT_DOWN(1, rec->a.counters[0].lo)
    COUNT_DOWN(2, rec->a.counters[0].hi)
    COUNT_DOWN(4, rec->a.counters[1].lo)
    COUNT_DOWN(8, rec->a.counters[1].hi)
    COUNT_DOWN(0x10, rec->a.counters[2].lo)
    COUNT_DOWN(0x20, rec->a.counters[2].hi)
}

// 0x0209f040
BOOL Animal_HasLaidEgg(AnimalData *self) {
    return REC(self).b.flag0 != 0;
}

// 0x0209f078
void Animal_SetLaidEgg(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->b.flag0 = (u16)b;
}

// 0x0209f0bc
int Animal_GetEggMap(AnimalData *self) {
    if (!self->vfunc3C()) {
        return -1;
    }
    return REC(self).b.values[0];
}

// 0x0209f104
int Animal_GetEggX(AnimalData *self) {
    if (!self->vfunc3C()) {
        return -1;
    }
    return REC(self).b.values[1];
}

// 0x0209f14c
int Animal_GetEggY(AnimalData *self) {
    if (!self->vfunc3C()) {
        return -1;
    }
    return REC(self).b.values[2];
}

// 0x0209f194
BOOL Animal_BirdGetFlag2(AnimalData *self) {
    return REC(self).b.flag2 != 0;
}

// 0x0209f1cc
BOOL Animal_BirdGetFlag1(AnimalData *self) {
    return REC(self).b.flag1 != 0;
}

// 0x0209f204
void Animal_BirdSetFlag2(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->b.flag2 = (u16)b;
}

// 0x0209f248
void Animal_BirdSetFlag1(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->b.flag1 = (u16)b;
}

// 0x0209f28c
BOOL Animal_BirdCanLay(AnimalData *self) {
    return REC(self).growthDays >= 10;
}

// 0x0209f2c8
void Animal_SetEggPos(AnimalData *self, int a, int b, int c) {
    AnimalRec *rec = RecOf(self);
    rec->b.values[0] = a;
    rec->b.values[1] = b;
    rec->b.values[2] = c;
}

// 0x0209f300
int Animal_GetListStat(AnimalData *self, int i) {
    AnimalRec *rec = RecOf(self);
    switch (i) {
    case 0:
        return rec->listStats[0];
    case 1:
        return rec->listStats[1];
    case 2:
        return rec->listStats[2];
    case 3:
        return rec->listStats[3];
    }
    return 0;
}

// 0x0209f368
void Animal_SetListStat(AnimalData *self, int i, int v) {
    AnimalRec *rec = RecOf(self);
    if (v < 0) {
        v = 0;
    }
    if (v > 0xFF) {
        v = 0xFF;
    }
    switch (i) {
    case 0:
        rec->listStats[0] = v;
        break;
    case 1:
        rec->listStats[1] = v;
        break;
    case 2:
        rec->listStats[2] = v;
        break;
    case 3:
        rec->listStats[3] = v;
        break;
    }
}

// 0x0209f3d8
int Animal_GetProductVariant(AnimalData *self) {
    return REC(self).productVariant;
}

// 0x0209f408
void Animal_SetProductVariant(AnimalData *self, int v) {
    AnimalRec *rec = RecOf(self);
    rec->productVariant = (u16)v;
}

/* Copies a table Item high halfword first, as the ROM does. */
static inline void CopyItem(Item *dst, const Item *src) {
    ((u16 *)dst)[1] = ((const u16 *)src)[1];
    ((u16 *)dst)[0] = ((const u16 *)src)[0];
}

// 0x0209f44c
Item Animal_CowGetMilk(AnimalData *self, int v) {
    AnimalRec *rec = RecOf(self);
    if (v == -1) {
        Item item;
        CopyItem(&item, &s_ProductItemTemplates[61]);
        item.variant = rec->productVariant;
        return item;
    }
    if (v >= 12000) {
        Item item;
        CopyItem(&item, &s_ProductItemTemplates[62]);
        item.variant = rec->productVariant;
        return item;
    }
    if (v >= 7000) {
        Item item;
        CopyItem(&item, &s_ProductItemTemplates[63]);
        item.variant = rec->productVariant;
        return item;
    }
    if (v >= 4000) {
        Item item;
        CopyItem(&item, &s_ProductItemTemplates[64]);
        item.variant = rec->productVariant;
        return item;
    }
    return s_EmptyItem;
}

// 0x0209f598
Item Animal_SheepGetWool(AnimalData *self, int v) {
    AnimalRec *rec = RecOf(self);
    if (v == -1) {
        Item item;
        CopyItem(&item, &s_ProductItemTemplates[65]);
        item.variant = rec->productVariant;
        return item;
    }
    if (v >= 5) {
        Item item;
        CopyItem(&item, &s_ProductItemTemplates[66]);
        item.variant = rec->productVariant;
        return item;
    }
    if (v >= 3) {
        Item item;
        CopyItem(&item, &s_ProductItemTemplates[67]);
        item.variant = rec->productVariant;
        return item;
    }
    if (v >= 1) {
        Item item;
        CopyItem(&item, &s_ProductItemTemplates[68]);
        item.variant = rec->productVariant;
        return item;
    }
    return s_EmptyItem;
}

// 0x0209f6d4
Item Animal_ChickenGetEgg(AnimalData *self, int v) {
    AnimalRec *rec = &REC(self);
    Item item = s_ProductItemTemplates[69];
    u32 x = rec->unk0_21;
    s16 id;
    if (x >= 800) {
        id = 0x174;
    } else if (x >= 400) {
        id = 0x173;
    } else {
        id = 0x172;
    }
    item.id = id;
    item.variant = rec->productVariant;
    return item;
}

// 0x0209f774
Item Animal_DuckGetEgg(AnimalData *self, int v) {
    AnimalRec *rec = &REC(self);
    Item item = s_ProductItemTemplates[70];
    u32 x = rec->unk0_21;
    s16 id;
    if (x >= 800) {
        id = 0x178;
    } else if (x >= 400) {
        id = 0x177;
    } else {
        id = 0x176;
    }
    item.id = id;
    item.variant = rec->productVariant;
    return item;
}

// 0x0209f814
int Animal_GetOutdoorTime(AnimalData *self) {
    return REC(self).unkE;
}

// 0x0209f83c
void Animal_SetOutdoorTime(AnimalData *self, int v) {
    REC(self).unkE = v;
}

// 0x0209f864
BOOL Animal_IsFed(AnimalData *self) {
    return REC(self).unk0_31 != 0;
}

// 0x0209f898
void Animal_SetFed(AnimalData *self, BOOL b) {
    REC(self).unk0_31 = b;
}

// 0x0209f8d0
BOOL Animal_GetCare1(AnimalData *self) {
    return REC(self).unk6_0 != 0;
}

// 0x0209f908
void Animal_SetCare1(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->unk6_0 = b;
}

// 0x0209f948
BOOL Animal_IsPetted(AnimalData *self) {
    return REC(self).unk6_1 != 0;
}

// 0x0209f980
void Animal_SetPetted(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->unk6_1 = b;
}

// 0x0209f9c0
BOOL Animal_CowIsMilked(AnimalData *self) {
    return REC(self).a.k1.flag2 != 0;
}

// 0x0209f9f8
void Animal_CowSetMilked(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->a.k1.flag2 = b;
}

// 0x0209fa38
BOOL Animal_IsCallBonusUsed(AnimalData *self) {
    return REC(self).a.flag0 != 0;
}

// 0x0209fa70
void Animal_SetCallBonusUsed(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->a.flag0 = b;
}

// 0x0209fab0
BOOL Animal_IsBrushed(AnimalData *self) {
    return REC(self).a.flag1 != 0;
}

// 0x0209fae8
void Animal_SetBrushed(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->a.flag1 = b;
}

// 0x0209fb28
int Animal_GetUnhappyDays(AnimalData *self) {
    return REC(self).unk4_3;
}

// 0x0209fb58
void Animal_SetUnhappyDays(AnimalData *self, int v) {
    if (v < 0) {
        v = 0;
    }
    if (v > 6) {
        v = 6;
    }
    AnimalRec *rec = RecOf(self);
    rec->unk4_3 = v;
}

// 0x0209fbac
int Animal_GetSickDays(AnimalData *self) {
    return REC(self).unk4_6;
}

// 0x0209fbdc
void Animal_SetSickDays(AnimalData *self, int v) {
    if (v < 0) {
        v = 0;
    }
    if (v > 4) {
        v = 4;
    }
    AnimalRec *rec = RecOf(self);
    rec->unk4_6 = v;
}

// 0x0209fc30
int Animal_GetPregnancyDays(AnimalData *self) {
    return REC(self).a.value;
}

// 0x0209fc60
void Animal_SetPregnancyDays(AnimalData *self, int v) {
    if (v < 0) {
        v = 0;
    }
    if (v > 21) {
        v = 21;
    }
    AnimalRec *rec = RecOf(self);
    rec->a.value = v;
}

// 0x0209fcb0
int Animal_GetMode(AnimalData *self) {
    return REC(self).unk4_0;
}

// 0x0209fce0
void Animal_SetMode(AnimalData *self, int v) {
    AnimalRec *rec = RecOf(self);
    rec->unk4_0 = (u16)v;
}

// 0x0209fd24
int Animal_GetUnk6_2(AnimalData *self) {
    return REC(self).unk6_2;
}

// 0x0209fd54
void Animal_SetUnk6_2(AnimalData *self, int v) {
    AnimalRec *rec = RecOf(self);
    rec->unk6_2 = (u8)v;
}

// 0x0209fd94
void Animal_LeaveMap(AnimalData *self, int map) {
    GameData *gd = g_GameData;
    if (map != gd->entityPos[self->id].map) {
        return;
    }
    AnimalRec *rec = &gd->animals[self->id - 0x37];
    u32 state = rec->unk0_8;
    if (state - 3 <= 1) {
        return;
    }
    if (rec->unkB_1) {
        EntityPos *pos = &gd->entityPos[self->id];
        pos->x = 0x290;
        pos->y = 0x218;
        pos->map = 1;
    } else {
        rec->unk0_8 = 5;
    }
}

// 0x0209fe30
int Animal_GetUnkB0(AnimalData *self) {
    return REC(self).unkB_0;
}

// 0x0209fe60
void Animal_SetUnkB0(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->unkB_0 = b;
}

// 0x0209fea0
int Animal_IsAway(AnimalData *self) {
    return REC(self).unkB_1;
}

// 0x0209fed0
void Animal_SetAway(AnimalData *self, BOOL b) {
    AnimalRec *rec = RecOf(self);
    rec->unkB_1 = b;
}

// 0x0209ff10
/* Number of animals of a kind (5 = any) with the given vfunc0C / vfunc10 values (-1 = any). */
int Animal_Count(int kind, int a, int b) {
    int count = 0;
    for (int id = 0x37; id < 0x53; id++) {
        AnimalObj obj;
        AnimalRef_Init(&obj, id);
        BOOL kindOk = TRUE;
        if (kind != AnimalRef_GetKind(&obj) && kind != 5) {
            kindOk = FALSE;
        }
        BOOL aOk = TRUE;
        if (a != -1 && a != obj.Data()->vfunc0C()) {
            aOk = FALSE;
        }
        BOOL bOk = TRUE;
        if (b != -1 && b != obj.Data()->vfunc10()) {
            bOk = FALSE;
        }
        if (kindOk && aOk && bOk) {
            count++;
        }
        AnimalRef_Destroy(&obj);
    }
    return count;
}

// 0x0209ffd8
/* First animal id >= start matching like Animal_Count, -1 if none. */
int Animal_FindNext(int kind, int a, int b, int start) {
    for (int id = start; id < 0x53; id++) {
        AnimalObj obj;
        AnimalRef_Init(&obj, id);
        if (AnimalRef_GetKind(&obj) == 0) {
            AnimalRef_Destroy(&obj);
            continue;
        }
        BOOL kindOk = TRUE;
        if (kind != AnimalRef_GetKind(&obj) && kind != 5) {
            kindOk = FALSE;
        }
        BOOL aOk = TRUE;
        if (a != obj.Data()->vfunc0C() && a != -1) {
            aOk = FALSE;
        }
        BOOL bOk = TRUE;
        if (b != obj.Data()->vfunc10() && b != -1) {
            bOk = FALSE;
        }
        if (kindOk && aOk && bOk) {
            AnimalRef_Destroy(&obj);
            return id;
        }
        AnimalRef_Destroy(&obj);
    }
    return -1;
}

// 0x020a00cc
AnimalData *AnimalDuck_DeletingDtor(AnimalData *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a00e0
void AnimalDuck_Dtor(AnimalData *self) {
}

// 0x020a00e4
AnimalData *AnimalChicken_DeletingDtor(AnimalData *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a00f8
void AnimalChicken_Dtor(AnimalData *self) {
}

// 0x020a00fc
AnimalData *AnimalPoultry_DeletingDtor(AnimalData *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a0110
void AnimalPoultry_Dtor(AnimalData *self) {
}

// 0x020a0114
AnimalData *AnimalSheep_DeletingDtor(AnimalData *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a0128
void AnimalSheep_Dtor(AnimalData *self) {
}

// 0x020a012c
AnimalData *AnimalCow_DeletingDtor(AnimalData *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a0140
void AnimalCow_Dtor(AnimalData *self) {
}

// 0x020a0144
AnimalData *AnimalLivestock_DeletingDtor(AnimalData *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a0158
void AnimalLivestock_Dtor(AnimalData *self) {
}

// 0x020a015c
AnimalData *AnimalCommon_DeletingDtor(AnimalData *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a0170
void AnimalCommon_Dtor(AnimalData *self) {
}

// 0x020a0174
AnimalData *AnimalNone_DeletingDtor(AnimalData *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a0188
void AnimalNone_Dtor(AnimalData *self) {
}

// 0x020a018c
AnimalData *AnimalData_DeletingDtor(AnimalData *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a01a0
int AnimalNone_IsEmpty(AnimalData *self) {
    return 1;
}

// 0x020a01a8
int AnimalNone_GetStage(AnimalData *self) {
    return -1;
}

// 0x020a01b0
int AnimalNone_GetCondition(AnimalData *self) {
    return -1;
}

// 0x020a01b8
DayStampObj AnimalNone_GetBirthday(AnimalData *self) {
    return DayStampObj(0xFFFF);
}

// 0x020a01d4
int AnimalNone_GetAffection(AnimalData *self) {
    return 0;
}

// 0x020a01dc
int AnimalNone_GetListStat(AnimalData *self) {
    return 0;
}

// 0x020a01e4
int AnimalNone_GetOutdoorTime(AnimalData *self) {
    return 0;
}

// 0x020a01ec
int AnimalNone_GetDaysLived(AnimalData *self) {
    return 0;
}

// 0x020a01f4
int AnimalNone_GetUnhappyDays(AnimalData *self) {
    return 0;
}

// 0x020a01fc
int AnimalNone_GetSickDays(AnimalData *self) {
    return 0;
}

// 0x020a0204
int AnimalNone_GetMode(AnimalData *self) {
    return 0;
}

// 0x020a020c
int AnimalNone_GetUnk6_2(AnimalData *self) {
    return 0;
}

// 0x020a0214
int AnimalNone_GetUnkB0(AnimalData *self) {
    return 0;
}

// 0x020a021c
int AnimalNone_IsAway(AnimalData *self) {
    return 0;
}

// 0x020a0224
void AnimalNone_SetBirthday(AnimalData *self) {
}

// 0x020a0228
int AnimalNone_GetCare1(AnimalData *self) {
    return 0;
}

// 0x020a0230
void AnimalNone_SetListStat(AnimalData *self) {
}

// 0x020a0234
void AnimalNone_SetProductVariant(AnimalData *self) {
}

// 0x020a0238
void AnimalNone_SetCondition(AnimalData *self) {
}

// 0x020a023c
void AnimalNone_SetFed(AnimalData *self) {
}

// 0x020a0240
void AnimalNone_SetCare1(AnimalData *self) {
}

// 0x020a0244
void AnimalNone_SetOutdoorTime(AnimalData *self) {
}

// 0x020a0248
int AnimalNone_IsPetted(AnimalData *self) {
    return 0;
}

// 0x020a0250
void AnimalNone_SetPetted(AnimalData *self) {
}

// 0x020a0254
void AnimalNone_SetDaysLived(AnimalData *self) {
}

// 0x020a0258
void AnimalNone_IncGrowthDays(AnimalData *self) {
}

// 0x020a025c
void AnimalNone_SetUnhappyDays(AnimalData *self) {
}

// 0x020a0260
void AnimalNone_SetSickDays(AnimalData *self) {
}

// 0x020a0264
void AnimalNone_SetMode(AnimalData *self) {
}

// 0x020a0268
void AnimalNone_SetUnk6_2(AnimalData *self) {
}

// 0x020a026c
void AnimalNone_LeaveMap(AnimalData *self) {
}

// 0x020a0270
void AnimalNone_SetUnkB0(AnimalData *self) {
}

// 0x020a0274
void AnimalNone_SetAway(AnimalData *self) {
}

// 0x020a0278
int AnimalLivestock_IsLivestock(AnimalData *self) {
    return 1;
}

// 0x020a0280
int AnimalCommon_IsPoultry(AnimalData *self) {
    return 0;
}

// 0x020a0288
int AnimalCommon_HasLaidEgg(AnimalData *self) {
    return 0;
}

// 0x020a0290
int AnimalCommon_GetEggMap(AnimalData *self) {
    return -1;
}

// 0x020a0298
int AnimalCommon_GetEggX(AnimalData *self) {
    return -1;
}

// 0x020a02a0
int AnimalCommon_GetEggY(AnimalData *self) {
    return -1;
}

// 0x020a02a8
void AnimalCommon_SetLaidEgg(AnimalData *self) {
}

// 0x020a02ac
int AnimalCommon_BirdGetFlag2(AnimalData *self) {
    return 0;
}

// 0x020a02b4
int AnimalCommon_BirdGetFlag1(AnimalData *self) {
    return 0;
}

// 0x020a02bc
void AnimalCommon_BirdSetFlag2(AnimalData *self) {
}

// 0x020a02c0
void AnimalCommon_BirdSetFlag1(AnimalData *self) {
}

// 0x020a02c4
int AnimalCommon_BirdCanLay(AnimalData *self) {
    return 0;
}

// 0x020a02cc
void AnimalCommon_SetEggPos(AnimalData *self) {
}

// 0x020a02d0
Item Animal_NoProduct(AnimalData *self, int v) {
    return s_EmptyItem;
}

// 0x020a02e8
int AnimalPoultry_IsPoultry(AnimalData *self) {
    return 1;
}

// 0x020a02f0
int Animal_IsEmpty(AnimalData *self) {
    return 0;
}

// 0x020a02f8
void AnimalCommon_SetPregnant(AnimalData *self) {
}

// 0x020a02fc
int AnimalCommon_IsLivestock(AnimalData *self) {
    return 0;
}

// 0x020a0304
int AnimalCommon_CowGetK1Bits(AnimalData *self) {
    return -1;
}

// 0x020a030c
void AnimalCommon_CowSetK1Bits(AnimalData *self) {
}

// 0x020a0310
int AnimalCommon_CowIsMilked(AnimalData *self) {
    return 0;
}

// 0x020a0318
void AnimalCommon_CowSetMilked(AnimalData *self) {
}

// 0x020a031c
int AnimalCommon_IsCallBonusUsed(AnimalData *self) {
    return 0;
}

// 0x020a0324
void AnimalCommon_SetCallBonusUsed(AnimalData *self) {
}

// 0x020a0328
int AnimalCommon_IsBrushed(AnimalData *self) {
    return 0;
}

// 0x020a0330
void AnimalCommon_SetBrushed(AnimalData *self) {
}

// 0x020a0334
int AnimalCommon_GetPregnancyDays(AnimalData *self) {
    return 0;
}

// 0x020a033c
void AnimalCommon_SetPregnancyDays(AnimalData *self) {
}

// 0x020a0340
void AnimalCommon_SheepRegrowWool(AnimalData *self) {
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void AnimalRef_Destroy(void);
void AnimalRef_Delete(void);
void AnimalDuck_Dtor(void);
void AnimalDuck_DeletingDtor(void);
void Animal_IsEmpty(void);
void Animal_BirdGetStage(void);
void Animal_GetCondition(void);
void AnimalCommon_IsPregnant(void);
void AnimalCommon_SetPregnant(void);
void Animal_GetBirthday(void);
void Animal_SetBirthday(void);
void Animal_GetAffection(void);
void Animal_SetAffection(void);
void AnimalCommon_IsLivestock(void);
void AnimalPoultry_IsPoultry(void);
void AnimalCommon_SheepIsUnshorn(void);
void AnimalCommon_SheepIsFullyShorn(void);
void Animal_HasLaidEgg(void);
void Animal_GetCare1(void);
void Animal_IsFed(void);
void AnimalCommon_CowGetK1Bits(void);
void Animal_GetListStat(void);
void Animal_SetListStat(void);
void Animal_DuckGetEgg(void);
void Animal_GetProductVariant(void);
void Animal_GetEggMap(void);
void Animal_GetEggX(void);
void Animal_GetEggY(void);
void Animal_SetLaidEgg(void);
void Animal_SetProductVariant(void);
void Animal_SetCondition(void);
void Animal_SetFed(void);
void Animal_SetCare1(void);
void AnimalCommon_CowSetK1Bits(void);
void Animal_GetOutdoorTime(void);
void Animal_SetOutdoorTime(void);
void Animal_IsPetted(void);
void Animal_SetPetted(void);
void AnimalCommon_CowIsMilked(void);
void AnimalCommon_CowSetMilked(void);
void AnimalCommon_IsCallBonusUsed(void);
void AnimalCommon_SetCallBonusUsed(void);
void AnimalCommon_IsBrushed(void);
void AnimalCommon_SetBrushed(void);
void Animal_GetDaysLived(void);
void Animal_SetDaysLived(void);
void Animal_IncGrowthDays(void);
void Animal_GetUnhappyDays(void);
void Animal_SetUnhappyDays(void);
void Animal_GetSickDays(void);
void Animal_SetSickDays(void);
void AnimalCommon_GetPregnancyDays(void);
void AnimalCommon_SetPregnancyDays(void);
void Animal_GetMode(void);
void Animal_SetMode(void);
void AnimalCommon_SheepRegrowWool(void);
void Animal_BirdGetFlag2(void);
void Animal_BirdGetFlag1(void);
void Animal_BirdSetFlag2(void);
void Animal_BirdSetFlag1(void);
void Animal_BirdCanLay(void);
void Animal_SetEggPos(void);
void Animal_GetUnk6_2(void);
void Animal_SetUnk6_2(void);
void Animal_LeaveMap(void);
void Animal_GetUnkB0(void);
void Animal_SetUnkB0(void);
void Animal_IsAway(void);
void Animal_SetAway(void);
void AnimalChicken_Dtor(void);
void AnimalChicken_DeletingDtor(void);
void Animal_ChickenGetEgg(void);
void AnimalPoultry_Dtor(void);
void AnimalPoultry_DeletingDtor(void);
void Animal_NoProduct(void);
void AnimalSheep_Dtor(void);
void AnimalSheep_DeletingDtor(void);
void Animal_SheepGetStage(void);
void Animal_IsPregnant(void);
void Animal_SetPregnant(void);
void AnimalLivestock_IsLivestock(void);
void AnimalCommon_IsPoultry(void);
void Animal_SheepIsUnshorn(void);
void Animal_SheepIsFullyShorn(void);
void AnimalCommon_HasLaidEgg(void);
void Animal_SheepGetWool(void);
void AnimalCommon_GetEggMap(void);
void AnimalCommon_GetEggX(void);
void AnimalCommon_GetEggY(void);
void AnimalCommon_SetLaidEgg(void);
void Animal_IsCallBonusUsed(void);
void Animal_SetCallBonusUsed(void);
void Animal_IsBrushed(void);
void Animal_SetBrushed(void);
void Animal_GetPregnancyDays(void);
void Animal_SetPregnancyDays(void);
void Animal_SheepRegrowWool(void);
void AnimalCommon_BirdGetFlag2(void);
void AnimalCommon_BirdGetFlag1(void);
void AnimalCommon_BirdSetFlag2(void);
void AnimalCommon_BirdSetFlag1(void);
void AnimalCommon_BirdCanLay(void);
void AnimalCommon_SetEggPos(void);
void AnimalCow_Dtor(void);
void AnimalCow_DeletingDtor(void);
void Animal_CowGetStage(void);
void Animal_CowGetK1Bits(void);
void Animal_CowGetMilk(void);
void Animal_CowSetK1Bits(void);
void Animal_CowIsMilked(void);
void Animal_CowSetMilked(void);
void AnimalLivestock_Dtor(void);
void AnimalLivestock_DeletingDtor(void);
void AnimalCommon_Dtor(void);
void AnimalCommon_DeletingDtor(void);
void AnimalNone_Dtor(void);
void AnimalNone_DeletingDtor(void);
void AnimalNone_IsEmpty(void);
void AnimalNone_GetStage(void);
void AnimalNone_GetCondition(void);
void AnimalNone_GetBirthday(void);
void AnimalNone_SetBirthday(void);
void AnimalNone_GetAffection(void);
void AnimalNone_SetAffection(void);
void AnimalNone_GetCare1(void);
void AnimalNone_IsFed(void);
void AnimalNone_GetListStat(void);
void AnimalNone_SetListStat(void);
void AnimalNone_GetProductVariant(void);
void AnimalNone_SetProductVariant(void);
void AnimalNone_SetCondition(void);
void AnimalNone_SetFed(void);
void AnimalNone_SetCare1(void);
void AnimalNone_GetOutdoorTime(void);
void AnimalNone_SetOutdoorTime(void);
void AnimalNone_IsPetted(void);
void AnimalNone_SetPetted(void);
void AnimalNone_GetDaysLived(void);
void AnimalNone_SetDaysLived(void);
void AnimalNone_IncGrowthDays(void);
void AnimalNone_GetUnhappyDays(void);
void AnimalNone_SetUnhappyDays(void);
void AnimalNone_GetSickDays(void);
void AnimalNone_SetSickDays(void);
void AnimalNone_GetMode(void);
void AnimalNone_SetMode(void);
void AnimalNone_GetUnk6_2(void);
void AnimalNone_SetUnk6_2(void);
void AnimalNone_LeaveMap(void);
void AnimalNone_GetUnkB0(void);
void AnimalNone_SetUnkB0(void);
void AnimalNone_IsAway(void);
void AnimalNone_SetAway(void);
void AnimalData_Dtor(void);
void AnimalData_DeletingDtor(void);
void DayStamp_Dtor(void);
void DayStamp_DeletingDtor(void);
#pragma explicit_zero_data on
// entries 0..60 are not items (their bytes form a menu template block); the items start at 61
extern const Item s_ProductItemTemplates[] = {
    { 0x000, 0, 0 },
    { 0x004, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x003, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x002, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x006, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x005, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x002, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x004, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x003, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x16F, 0, 1 },
    { 0x171, 0, 1 },
    { 0x170, 0, 1 },
    { 0x16F, 0, 1 },
    { 0x02E, 0, 1 },
    { 0x030, 0, 1 },
    { 0x02F, 0, 1 },
    { 0x02E, 0, 1 },
    { 0x000, 0, 1 },
    { 0x000, 0, 1 },
};
u32 data_02189074[] = {
    0xffff0000, 0x00000002, 0x00000052, 0x00000037, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_AnimalRef[] = {
    (void *)AnimalRef_Destroy, (void *)AnimalRef_Delete, NULL,
    NULL,
};
void *vtbl_AnimalDuck[] = {
    (void *)AnimalDuck_Dtor, (void *)AnimalDuck_DeletingDtor, (void *)Animal_IsEmpty,
    (void *)Animal_BirdGetStage, (void *)Animal_GetCondition, (void *)AnimalCommon_IsPregnant,
    (void *)AnimalCommon_SetPregnant, (void *)Animal_GetBirthday, (void *)Animal_SetBirthday,
    (void *)Animal_GetAffection, (void *)Animal_SetAffection, (void *)AnimalCommon_IsLivestock,
    (void *)AnimalPoultry_IsPoultry, (void *)AnimalCommon_SheepIsUnshorn, (void *)AnimalCommon_SheepIsFullyShorn,
    (void *)Animal_HasLaidEgg, (void *)Animal_GetCare1, (void *)Animal_IsFed,
    (void *)AnimalCommon_CowGetK1Bits, (void *)Animal_GetListStat, (void *)Animal_SetListStat,
    (void *)Animal_DuckGetEgg, (void *)Animal_GetProductVariant, (void *)Animal_GetEggMap,
    (void *)Animal_GetEggX, (void *)Animal_GetEggY, (void *)Animal_SetLaidEgg,
    (void *)Animal_SetProductVariant, (void *)Animal_SetCondition, (void *)Animal_SetFed,
    (void *)Animal_SetCare1, (void *)AnimalCommon_CowSetK1Bits, (void *)Animal_GetOutdoorTime,
    (void *)Animal_SetOutdoorTime, (void *)Animal_IsPetted, (void *)Animal_SetPetted,
    (void *)AnimalCommon_CowIsMilked, (void *)AnimalCommon_CowSetMilked, (void *)AnimalCommon_IsCallBonusUsed,
    (void *)AnimalCommon_SetCallBonusUsed, (void *)AnimalCommon_IsBrushed, (void *)AnimalCommon_SetBrushed,
    (void *)Animal_GetDaysLived, (void *)Animal_SetDaysLived, (void *)Animal_IncGrowthDays,
    (void *)Animal_GetUnhappyDays, (void *)Animal_SetUnhappyDays, (void *)Animal_GetSickDays,
    (void *)Animal_SetSickDays, (void *)AnimalCommon_GetPregnancyDays, (void *)AnimalCommon_SetPregnancyDays,
    (void *)Animal_GetMode, (void *)Animal_SetMode, (void *)AnimalCommon_SheepRegrowWool,
    (void *)Animal_BirdGetFlag2, (void *)Animal_BirdGetFlag1, (void *)Animal_BirdSetFlag2,
    (void *)Animal_BirdSetFlag1, (void *)Animal_BirdCanLay, (void *)Animal_SetEggPos,
    (void *)Animal_GetUnk6_2, (void *)Animal_SetUnk6_2, (void *)Animal_LeaveMap,
    (void *)Animal_GetUnkB0, (void *)Animal_SetUnkB0, (void *)Animal_IsAway,
    (void *)Animal_SetAway, NULL, NULL,
};
void *vtbl_AnimalChicken[] = {
    (void *)AnimalChicken_Dtor, (void *)AnimalChicken_DeletingDtor, (void *)Animal_IsEmpty,
    (void *)Animal_BirdGetStage, (void *)Animal_GetCondition, (void *)AnimalCommon_IsPregnant,
    (void *)AnimalCommon_SetPregnant, (void *)Animal_GetBirthday, (void *)Animal_SetBirthday,
    (void *)Animal_GetAffection, (void *)Animal_SetAffection, (void *)AnimalCommon_IsLivestock,
    (void *)AnimalPoultry_IsPoultry, (void *)AnimalCommon_SheepIsUnshorn, (void *)AnimalCommon_SheepIsFullyShorn,
    (void *)Animal_HasLaidEgg, (void *)Animal_GetCare1, (void *)Animal_IsFed,
    (void *)AnimalCommon_CowGetK1Bits, (void *)Animal_GetListStat, (void *)Animal_SetListStat,
    (void *)Animal_ChickenGetEgg, (void *)Animal_GetProductVariant, (void *)Animal_GetEggMap,
    (void *)Animal_GetEggX, (void *)Animal_GetEggY, (void *)Animal_SetLaidEgg,
    (void *)Animal_SetProductVariant, (void *)Animal_SetCondition, (void *)Animal_SetFed,
    (void *)Animal_SetCare1, (void *)AnimalCommon_CowSetK1Bits, (void *)Animal_GetOutdoorTime,
    (void *)Animal_SetOutdoorTime, (void *)Animal_IsPetted, (void *)Animal_SetPetted,
    (void *)AnimalCommon_CowIsMilked, (void *)AnimalCommon_CowSetMilked, (void *)AnimalCommon_IsCallBonusUsed,
    (void *)AnimalCommon_SetCallBonusUsed, (void *)AnimalCommon_IsBrushed, (void *)AnimalCommon_SetBrushed,
    (void *)Animal_GetDaysLived, (void *)Animal_SetDaysLived, (void *)Animal_IncGrowthDays,
    (void *)Animal_GetUnhappyDays, (void *)Animal_SetUnhappyDays, (void *)Animal_GetSickDays,
    (void *)Animal_SetSickDays, (void *)AnimalCommon_GetPregnancyDays, (void *)AnimalCommon_SetPregnancyDays,
    (void *)Animal_GetMode, (void *)Animal_SetMode, (void *)AnimalCommon_SheepRegrowWool,
    (void *)Animal_BirdGetFlag2, (void *)Animal_BirdGetFlag1, (void *)Animal_BirdSetFlag2,
    (void *)Animal_BirdSetFlag1, (void *)Animal_BirdCanLay, (void *)Animal_SetEggPos,
    (void *)Animal_GetUnk6_2, (void *)Animal_SetUnk6_2, (void *)Animal_LeaveMap,
    (void *)Animal_GetUnkB0, (void *)Animal_SetUnkB0, (void *)Animal_IsAway,
    (void *)Animal_SetAway, NULL, NULL,
    (void *)AnimalPoultry_Dtor, (void *)AnimalPoultry_DeletingDtor, (void *)Animal_IsEmpty,
    (void *)Animal_BirdGetStage, (void *)Animal_GetCondition, (void *)AnimalCommon_IsPregnant,
    (void *)AnimalCommon_SetPregnant, (void *)Animal_GetBirthday, (void *)Animal_SetBirthday,
    (void *)Animal_GetAffection, (void *)Animal_SetAffection, (void *)AnimalCommon_IsLivestock,
    (void *)AnimalPoultry_IsPoultry, (void *)AnimalCommon_SheepIsUnshorn, (void *)AnimalCommon_SheepIsFullyShorn,
    (void *)Animal_HasLaidEgg, (void *)Animal_GetCare1, (void *)Animal_IsFed,
    (void *)AnimalCommon_CowGetK1Bits, (void *)Animal_GetListStat, (void *)Animal_SetListStat,
    (void *)Animal_NoProduct, (void *)Animal_GetProductVariant, (void *)Animal_GetEggMap,
    (void *)Animal_GetEggX, (void *)Animal_GetEggY, (void *)Animal_SetLaidEgg,
    (void *)Animal_SetProductVariant, (void *)Animal_SetCondition, (void *)Animal_SetFed,
    (void *)Animal_SetCare1, (void *)AnimalCommon_CowSetK1Bits, (void *)Animal_GetOutdoorTime,
    (void *)Animal_SetOutdoorTime, (void *)Animal_IsPetted, (void *)Animal_SetPetted,
    (void *)AnimalCommon_CowIsMilked, (void *)AnimalCommon_CowSetMilked, (void *)AnimalCommon_IsCallBonusUsed,
    (void *)AnimalCommon_SetCallBonusUsed, (void *)AnimalCommon_IsBrushed, (void *)AnimalCommon_SetBrushed,
    (void *)Animal_GetDaysLived, (void *)Animal_SetDaysLived, (void *)Animal_IncGrowthDays,
    (void *)Animal_GetUnhappyDays, (void *)Animal_SetUnhappyDays, (void *)Animal_GetSickDays,
    (void *)Animal_SetSickDays, (void *)AnimalCommon_GetPregnancyDays, (void *)AnimalCommon_SetPregnancyDays,
    (void *)Animal_GetMode, (void *)Animal_SetMode, (void *)AnimalCommon_SheepRegrowWool,
    (void *)Animal_BirdGetFlag2, (void *)Animal_BirdGetFlag1, (void *)Animal_BirdSetFlag2,
    (void *)Animal_BirdSetFlag1, (void *)Animal_BirdCanLay, (void *)Animal_SetEggPos,
    (void *)Animal_GetUnk6_2, (void *)Animal_SetUnk6_2, (void *)Animal_LeaveMap,
    (void *)Animal_GetUnkB0, (void *)Animal_SetUnkB0, (void *)Animal_IsAway,
    (void *)Animal_SetAway, NULL, NULL,
};
void *vtbl_AnimalSheep[] = {
    (void *)AnimalSheep_Dtor, (void *)AnimalSheep_DeletingDtor, (void *)Animal_IsEmpty,
    (void *)Animal_SheepGetStage, (void *)Animal_GetCondition, (void *)Animal_IsPregnant,
    (void *)Animal_SetPregnant, (void *)Animal_GetBirthday, (void *)Animal_SetBirthday,
    (void *)Animal_GetAffection, (void *)Animal_SetAffection, (void *)AnimalLivestock_IsLivestock,
    (void *)AnimalCommon_IsPoultry, (void *)Animal_SheepIsUnshorn, (void *)Animal_SheepIsFullyShorn,
    (void *)AnimalCommon_HasLaidEgg, (void *)Animal_GetCare1, (void *)Animal_IsFed,
    (void *)AnimalCommon_CowGetK1Bits, (void *)Animal_GetListStat, (void *)Animal_SetListStat,
    (void *)Animal_SheepGetWool, (void *)Animal_GetProductVariant, (void *)AnimalCommon_GetEggMap,
    (void *)AnimalCommon_GetEggX, (void *)AnimalCommon_GetEggY, (void *)AnimalCommon_SetLaidEgg,
    (void *)Animal_SetProductVariant, (void *)Animal_SetCondition, (void *)Animal_SetFed,
    (void *)Animal_SetCare1, (void *)AnimalCommon_CowSetK1Bits, (void *)Animal_GetOutdoorTime,
    (void *)Animal_SetOutdoorTime, (void *)Animal_IsPetted, (void *)Animal_SetPetted,
    (void *)AnimalCommon_CowIsMilked, (void *)AnimalCommon_CowSetMilked, (void *)Animal_IsCallBonusUsed,
    (void *)Animal_SetCallBonusUsed, (void *)Animal_IsBrushed, (void *)Animal_SetBrushed,
    (void *)Animal_GetDaysLived, (void *)Animal_SetDaysLived, (void *)Animal_IncGrowthDays,
    (void *)Animal_GetUnhappyDays, (void *)Animal_SetUnhappyDays, (void *)Animal_GetSickDays,
    (void *)Animal_SetSickDays, (void *)Animal_GetPregnancyDays, (void *)Animal_SetPregnancyDays,
    (void *)Animal_GetMode, (void *)Animal_SetMode, (void *)Animal_SheepRegrowWool,
    (void *)AnimalCommon_BirdGetFlag2, (void *)AnimalCommon_BirdGetFlag1, (void *)AnimalCommon_BirdSetFlag2,
    (void *)AnimalCommon_BirdSetFlag1, (void *)AnimalCommon_BirdCanLay, (void *)AnimalCommon_SetEggPos,
    (void *)Animal_GetUnk6_2, (void *)Animal_SetUnk6_2, (void *)Animal_LeaveMap,
    (void *)Animal_GetUnkB0, (void *)Animal_SetUnkB0, (void *)Animal_IsAway,
    (void *)Animal_SetAway, NULL, NULL,
};
void *vtbl_AnimalCow[] = {
    (void *)AnimalCow_Dtor, (void *)AnimalCow_DeletingDtor, (void *)Animal_IsEmpty,
    (void *)Animal_CowGetStage, (void *)Animal_GetCondition, (void *)Animal_IsPregnant,
    (void *)Animal_SetPregnant, (void *)Animal_GetBirthday, (void *)Animal_SetBirthday,
    (void *)Animal_GetAffection, (void *)Animal_SetAffection, (void *)AnimalLivestock_IsLivestock,
    (void *)AnimalCommon_IsPoultry, (void *)AnimalCommon_SheepIsUnshorn, (void *)AnimalCommon_SheepIsFullyShorn,
    (void *)AnimalCommon_HasLaidEgg, (void *)Animal_GetCare1, (void *)Animal_IsFed,
    (void *)Animal_CowGetK1Bits, (void *)Animal_GetListStat, (void *)Animal_SetListStat,
    (void *)Animal_CowGetMilk, (void *)Animal_GetProductVariant, (void *)AnimalCommon_GetEggMap,
    (void *)AnimalCommon_GetEggX, (void *)AnimalCommon_GetEggY, (void *)AnimalCommon_SetLaidEgg,
    (void *)Animal_SetProductVariant, (void *)Animal_SetCondition, (void *)Animal_SetFed,
    (void *)Animal_SetCare1, (void *)Animal_CowSetK1Bits, (void *)Animal_GetOutdoorTime,
    (void *)Animal_SetOutdoorTime, (void *)Animal_IsPetted, (void *)Animal_SetPetted,
    (void *)Animal_CowIsMilked, (void *)Animal_CowSetMilked, (void *)Animal_IsCallBonusUsed,
    (void *)Animal_SetCallBonusUsed, (void *)Animal_IsBrushed, (void *)Animal_SetBrushed,
    (void *)Animal_GetDaysLived, (void *)Animal_SetDaysLived, (void *)Animal_IncGrowthDays,
    (void *)Animal_GetUnhappyDays, (void *)Animal_SetUnhappyDays, (void *)Animal_GetSickDays,
    (void *)Animal_SetSickDays, (void *)Animal_GetPregnancyDays, (void *)Animal_SetPregnancyDays,
    (void *)Animal_GetMode, (void *)Animal_SetMode, (void *)AnimalCommon_SheepRegrowWool,
    (void *)AnimalCommon_BirdGetFlag2, (void *)AnimalCommon_BirdGetFlag1, (void *)AnimalCommon_BirdSetFlag2,
    (void *)AnimalCommon_BirdSetFlag1, (void *)AnimalCommon_BirdCanLay, (void *)AnimalCommon_SetEggPos,
    (void *)Animal_GetUnk6_2, (void *)Animal_SetUnk6_2, (void *)Animal_LeaveMap,
    (void *)Animal_GetUnkB0, (void *)Animal_SetUnkB0, (void *)Animal_IsAway,
    (void *)Animal_SetAway, NULL, NULL,
    (void *)AnimalLivestock_Dtor, (void *)AnimalLivestock_DeletingDtor, (void *)Animal_IsEmpty,
    NULL, (void *)Animal_GetCondition, (void *)Animal_IsPregnant,
    (void *)Animal_SetPregnant, (void *)Animal_GetBirthday, (void *)Animal_SetBirthday,
    (void *)Animal_GetAffection, (void *)Animal_SetAffection, (void *)AnimalLivestock_IsLivestock,
    (void *)AnimalCommon_IsPoultry, (void *)AnimalCommon_SheepIsUnshorn, (void *)AnimalCommon_SheepIsFullyShorn,
    (void *)AnimalCommon_HasLaidEgg, (void *)Animal_GetCare1, (void *)Animal_IsFed,
    (void *)AnimalCommon_CowGetK1Bits, (void *)Animal_GetListStat, (void *)Animal_SetListStat,
    (void *)Animal_NoProduct, (void *)Animal_GetProductVariant, (void *)AnimalCommon_GetEggMap,
    (void *)AnimalCommon_GetEggX, (void *)AnimalCommon_GetEggY, (void *)AnimalCommon_SetLaidEgg,
    (void *)Animal_SetProductVariant, (void *)Animal_SetCondition, (void *)Animal_SetFed,
    (void *)Animal_SetCare1, (void *)AnimalCommon_CowSetK1Bits, (void *)Animal_GetOutdoorTime,
    (void *)Animal_SetOutdoorTime, (void *)Animal_IsPetted, (void *)Animal_SetPetted,
    (void *)AnimalCommon_CowIsMilked, (void *)AnimalCommon_CowSetMilked, (void *)Animal_IsCallBonusUsed,
    (void *)Animal_SetCallBonusUsed, (void *)Animal_IsBrushed, (void *)Animal_SetBrushed,
    (void *)Animal_GetDaysLived, (void *)Animal_SetDaysLived, (void *)Animal_IncGrowthDays,
    (void *)Animal_GetUnhappyDays, (void *)Animal_SetUnhappyDays, (void *)Animal_GetSickDays,
    (void *)Animal_SetSickDays, (void *)Animal_GetPregnancyDays, (void *)Animal_SetPregnancyDays,
    (void *)Animal_GetMode, (void *)Animal_SetMode, (void *)AnimalCommon_SheepRegrowWool,
    (void *)AnimalCommon_BirdGetFlag2, (void *)AnimalCommon_BirdGetFlag1, (void *)AnimalCommon_BirdSetFlag2,
    (void *)AnimalCommon_BirdSetFlag1, (void *)AnimalCommon_BirdCanLay, (void *)AnimalCommon_SetEggPos,
    (void *)Animal_GetUnk6_2, (void *)Animal_SetUnk6_2, (void *)Animal_LeaveMap,
    (void *)Animal_GetUnkB0, (void *)Animal_SetUnkB0, (void *)Animal_IsAway,
    (void *)Animal_SetAway, NULL, NULL,
    (void *)AnimalCommon_Dtor, (void *)AnimalCommon_DeletingDtor, (void *)Animal_IsEmpty,
    NULL, (void *)Animal_GetCondition, (void *)AnimalCommon_IsPregnant,
    (void *)AnimalCommon_SetPregnant, (void *)Animal_GetBirthday, (void *)Animal_SetBirthday,
    (void *)Animal_GetAffection, (void *)Animal_SetAffection, (void *)AnimalCommon_IsLivestock,
    (void *)AnimalCommon_IsPoultry, (void *)AnimalCommon_SheepIsUnshorn, (void *)AnimalCommon_SheepIsFullyShorn,
    (void *)AnimalCommon_HasLaidEgg, (void *)Animal_GetCare1, (void *)Animal_IsFed,
    (void *)AnimalCommon_CowGetK1Bits, (void *)Animal_GetListStat, (void *)Animal_SetListStat,
    (void *)Animal_NoProduct, (void *)Animal_GetProductVariant, (void *)AnimalCommon_GetEggMap,
    (void *)AnimalCommon_GetEggX, (void *)AnimalCommon_GetEggY, (void *)AnimalCommon_SetLaidEgg,
    (void *)Animal_SetProductVariant, (void *)Animal_SetCondition, (void *)Animal_SetFed,
    (void *)Animal_SetCare1, (void *)AnimalCommon_CowSetK1Bits, (void *)Animal_GetOutdoorTime,
    (void *)Animal_SetOutdoorTime, (void *)Animal_IsPetted, (void *)Animal_SetPetted,
    (void *)AnimalCommon_CowIsMilked, (void *)AnimalCommon_CowSetMilked, (void *)AnimalCommon_IsCallBonusUsed,
    (void *)AnimalCommon_SetCallBonusUsed, (void *)AnimalCommon_IsBrushed, (void *)AnimalCommon_SetBrushed,
    (void *)Animal_GetDaysLived, (void *)Animal_SetDaysLived, (void *)Animal_IncGrowthDays,
    (void *)Animal_GetUnhappyDays, (void *)Animal_SetUnhappyDays, (void *)Animal_GetSickDays,
    (void *)Animal_SetSickDays, (void *)AnimalCommon_GetPregnancyDays, (void *)AnimalCommon_SetPregnancyDays,
    (void *)Animal_GetMode, (void *)Animal_SetMode, (void *)AnimalCommon_SheepRegrowWool,
    (void *)AnimalCommon_BirdGetFlag2, (void *)AnimalCommon_BirdGetFlag1, (void *)AnimalCommon_BirdSetFlag2,
    (void *)AnimalCommon_BirdSetFlag1, (void *)AnimalCommon_BirdCanLay, (void *)AnimalCommon_SetEggPos,
    (void *)Animal_GetUnk6_2, (void *)Animal_SetUnk6_2, (void *)Animal_LeaveMap,
    (void *)Animal_GetUnkB0, (void *)Animal_SetUnkB0, (void *)Animal_IsAway,
    (void *)Animal_SetAway, NULL, NULL,
};
void *vtbl_AnimalNone[] = {
    (void *)AnimalNone_Dtor, (void *)AnimalNone_DeletingDtor, (void *)AnimalNone_IsEmpty,
    (void *)AnimalNone_GetStage, (void *)AnimalNone_GetCondition, (void *)AnimalCommon_IsPregnant,
    (void *)AnimalCommon_SetPregnant, (void *)AnimalNone_GetBirthday, (void *)AnimalNone_SetBirthday,
    (void *)AnimalNone_GetAffection, (void *)AnimalNone_SetAffection, (void *)AnimalCommon_IsLivestock,
    (void *)AnimalCommon_IsPoultry, (void *)AnimalCommon_SheepIsUnshorn, (void *)AnimalCommon_SheepIsFullyShorn,
    (void *)AnimalCommon_HasLaidEgg, (void *)AnimalNone_GetCare1, (void *)AnimalNone_IsFed,
    (void *)AnimalCommon_CowGetK1Bits, (void *)AnimalNone_GetListStat, (void *)AnimalNone_SetListStat,
    (void *)Animal_NoProduct, (void *)AnimalNone_GetProductVariant, (void *)AnimalCommon_GetEggMap,
    (void *)AnimalCommon_GetEggX, (void *)AnimalCommon_GetEggY, (void *)AnimalCommon_SetLaidEgg,
    (void *)AnimalNone_SetProductVariant, (void *)AnimalNone_SetCondition, (void *)AnimalNone_SetFed,
    (void *)AnimalNone_SetCare1, (void *)AnimalCommon_CowSetK1Bits, (void *)AnimalNone_GetOutdoorTime,
    (void *)AnimalNone_SetOutdoorTime, (void *)AnimalNone_IsPetted, (void *)AnimalNone_SetPetted,
    (void *)AnimalCommon_CowIsMilked, (void *)AnimalCommon_CowSetMilked, (void *)AnimalCommon_IsCallBonusUsed,
    (void *)AnimalCommon_SetCallBonusUsed, (void *)AnimalCommon_IsBrushed, (void *)AnimalCommon_SetBrushed,
    (void *)AnimalNone_GetDaysLived, (void *)AnimalNone_SetDaysLived, (void *)AnimalNone_IncGrowthDays,
    (void *)AnimalNone_GetUnhappyDays, (void *)AnimalNone_SetUnhappyDays, (void *)AnimalNone_GetSickDays,
    (void *)AnimalNone_SetSickDays, (void *)AnimalCommon_GetPregnancyDays, (void *)AnimalCommon_SetPregnancyDays,
    (void *)AnimalNone_GetMode, (void *)AnimalNone_SetMode, (void *)AnimalCommon_SheepRegrowWool,
    (void *)AnimalCommon_BirdGetFlag2, (void *)AnimalCommon_BirdGetFlag1, (void *)AnimalCommon_BirdSetFlag2,
    (void *)AnimalCommon_BirdSetFlag1, (void *)AnimalCommon_BirdCanLay, (void *)AnimalCommon_SetEggPos,
    (void *)AnimalNone_GetUnk6_2, (void *)AnimalNone_SetUnk6_2, (void *)AnimalNone_LeaveMap,
    (void *)AnimalNone_GetUnkB0, (void *)AnimalNone_SetUnkB0, (void *)AnimalNone_IsAway,
    (void *)AnimalNone_SetAway, NULL, NULL,
};
void *vtbl_AnimalData[] = {
    (void *)AnimalData_Dtor, (void *)AnimalData_DeletingDtor, NULL,
    NULL, NULL, (void *)AnimalCommon_IsPregnant,
    (void *)AnimalCommon_SetPregnant, NULL, (void *)AnimalNone_SetBirthday,
    NULL, (void *)AnimalNone_SetAffection, (void *)AnimalCommon_IsLivestock,
    (void *)AnimalCommon_IsPoultry, (void *)AnimalCommon_SheepIsUnshorn, (void *)AnimalCommon_SheepIsFullyShorn,
    (void *)AnimalCommon_HasLaidEgg, (void *)AnimalNone_GetCare1, (void *)AnimalNone_IsFed,
    (void *)AnimalCommon_CowGetK1Bits, NULL, (void *)AnimalNone_SetListStat,
    (void *)Animal_NoProduct, (void *)AnimalNone_GetProductVariant, (void *)AnimalCommon_GetEggMap,
    (void *)AnimalCommon_GetEggX, (void *)AnimalCommon_GetEggY, (void *)AnimalCommon_SetLaidEgg,
    (void *)AnimalNone_SetProductVariant, (void *)AnimalNone_SetCondition, (void *)AnimalNone_SetFed,
    (void *)AnimalNone_SetCare1, (void *)AnimalCommon_CowSetK1Bits, NULL,
    (void *)AnimalNone_SetOutdoorTime, (void *)AnimalNone_IsPetted, (void *)AnimalNone_SetPetted,
    (void *)AnimalCommon_CowIsMilked, (void *)AnimalCommon_CowSetMilked, (void *)AnimalCommon_IsCallBonusUsed,
    (void *)AnimalCommon_SetCallBonusUsed, (void *)AnimalCommon_IsBrushed, (void *)AnimalCommon_SetBrushed,
    NULL, (void *)AnimalNone_SetDaysLived, (void *)AnimalNone_IncGrowthDays,
    NULL, (void *)AnimalNone_SetUnhappyDays, NULL,
    (void *)AnimalNone_SetSickDays, (void *)AnimalCommon_GetPregnancyDays, (void *)AnimalCommon_SetPregnancyDays,
    NULL, (void *)AnimalNone_SetMode, (void *)AnimalCommon_SheepRegrowWool,
    (void *)AnimalCommon_BirdGetFlag2, (void *)AnimalCommon_BirdGetFlag1, (void *)AnimalCommon_BirdSetFlag2,
    (void *)AnimalCommon_BirdSetFlag1, (void *)AnimalCommon_BirdCanLay, (void *)AnimalCommon_SetEggPos,
    NULL, (void *)AnimalNone_SetUnk6_2, (void *)AnimalNone_LeaveMap,
    NULL, (void *)AnimalNone_SetUnkB0, NULL,
    (void *)AnimalNone_SetAway, NULL, NULL,
    (void *)DayStamp_Dtor, (void *)DayStamp_DeletingDtor,
};
u32 g_GameData[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
