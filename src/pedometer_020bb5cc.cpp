#include "game/GameData.h"
#include "game/MinMax.h"
#include "game/inventory.h"

/* Accessors of GameData+0x7420 (Unk7420: pedometer, ...) and ItemView<54>::HasItems. */

#define ITEM_PEDOMETER 0x126

extern "C" {

extern const u16 s_ToolLevel_Set_1;
extern const u16 s_ToolLevel_Set_0;
extern const u16 s_ToolExp_Set_0;  /* also read by player_020fe49c.cpp */
extern const u32 s_Pedometer_SetSteps_0;  /* step limit */
extern GameData *g_GameData;
extern u8 g_FsHooks;
void _ZN18ScopedRucksackViewD1Ev(RucksackViewObj *self);  /* destructor */
BOOL Item_Equals(const Item *a, const Item *b);  /* same id and variant */
void RucksackView_Construct(RucksackViewObj *self);  /* constructor */
u16 ToolExp_Get(int i);
void ToolExp_Set(int i, int value);

}  // extern "C"

template <> u32 Clamp<u32>(const u32 &v, const u32 &lo, const u32 &hi);
template <> BOOL ItemView<54>::HasItems(const Item &item, int count);

extern "C" {

// 0x020bb5cc
u8 Pedometer_GetUnk2() {
    return g_GameData->sub7420.unk2;
}

// 0x020bb5e4
u8 Pedometer_GetUnk3() {
    return g_GameData->sub7420.unk3;
}

}  // extern "C"

// 0x020bb5fc
u32 Pedometer_GetSteps() {
    return g_GameData->sub7420.pedometerSteps;
}

/* Counts steps only while the Pedometer is in the rucksack or equipped (and g_FsHooks == 0). */
// 0x020bb614
u32 Pedometer_AddSteps(int steps) {
    if (g_FsHooks == 0) {
        RucksackViewObj view;
        RucksackView_Construct(&view);
        Item item;
        item.id = ITEM_PEDOMETER;
        item.variant = 0;
        item.unk3 = 1;
        if (view.View()->HasItems(item, item.unk3) || g_GameData->accessory == ITEM_PEDOMETER) {
            Pedometer_SetSteps(Pedometer_GetSteps() + steps);
        }
        _ZN18ScopedRucksackViewD1Ev(&view);
    }
    return Pedometer_GetSteps();
}

// 0x020bb6a8
void Pedometer_SetSteps(u32 steps) {
    u32 v = steps;
    Unk7420 *p = &g_GameData->sub7420;
    p->pedometerSteps = Clamp<u32>(v, 0, s_Pedometer_SetSteps_0);
}

// 0x020bb6ec
template <> u32 Clamp<u32>(const u32 &v, const u32 &lo, const u32 &hi) {
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

extern "C" {

// 0x020bb710
u16 ToolExp_Get(int i) {
    return g_GameData->sub7420.toolExp[i];
}

// 0x020bb72c
u16 ToolExp_Add(int i, int amount) {
    ToolExp_Set(i, amount + ToolExp_Get(i));
    return ToolExp_Get(i);
}

// 0x020bb758
void ToolExp_Set(int i, int value) {
    if (value > 0xFFFF) {
        value = 0xFFFF;
    }
    u16 v = value;
    Unk7420 *p = &g_GameData->sub7420;
    p->toolExp[i] = Clamp<u16>(v, 0, s_ToolExp_Set_0);
}

// 0x020bb7ac
int ToolLevel_Get(int which) {
    switch (which) {
    case 0:
        return g_GameData->sub7420.bits8.f0;
    case 1:
        return g_GameData->sub7420.bits8.f1;
    case 2:
        return g_GameData->sub7420.bits8.f2;
    case 3:
        return g_GameData->sub7420.bits8.f3;
    case 4:
        return g_GameData->sub7420.bits8.f4;
    case 5:
        return g_GameData->sub7420.bits8.f5;
    }
}

// 0x020bb87c
void ToolLevel_Set(int which, int value) {
    switch (which) {
    case 0: {
        u16 v = value;
        Unk7420 *p = &g_GameData->sub7420;
        p->bits8.f0 = Clamp<u16>(v, s_ToolLevel_Set_0, s_ToolLevel_Set_1);
        break;
    }
    case 1: {
        u16 v = value;
        Unk7420 *p = &g_GameData->sub7420;
        p->bits8.f1 = Clamp<u16>(v, s_ToolLevel_Set_0, s_ToolLevel_Set_1);
        break;
    }
    case 2: {
        u16 v = value;
        Unk7420 *p = &g_GameData->sub7420;
        p->bits8.f2 = Clamp<u16>(v, s_ToolLevel_Set_0, s_ToolLevel_Set_1);
        break;
    }
    case 3: {
        u16 v = value;
        Unk7420 *p = &g_GameData->sub7420;
        p->bits8.f3 = Clamp<u16>(v, s_ToolLevel_Set_0, s_ToolLevel_Set_1);
        break;
    }
    case 4: {
        u16 v = value;
        Unk7420 *p = &g_GameData->sub7420;
        p->bits8.f4 = Clamp<u16>(v, s_ToolLevel_Set_0, s_ToolLevel_Set_1);
        break;
    }
    case 5: {
        u16 v = value;
        Unk7420 *p = &g_GameData->sub7420;
        p->bits8.f5 = Clamp<u16>(v, s_ToolLevel_Set_0, s_ToolLevel_Set_1);
        break;
    }
    }
}

}  // extern "C"

// 0x020bba34
template <> BOOL ItemView<54>::HasItems(const Item &item, int count) {
    for (u32 i = 0; i < Size(); i++) {
        Item *slot = &items->At(i);
        if (Item_Equals(slot, &item)) {
            count -= slot->unk3;
        }
        if (count <= 0) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Clamp bounds; defined after the functions, which keeps them in source order (data defined before the
 * first function is reordered). The lower bounds 0 of two setters are literals (temporaries in .data). */
extern "C" const u32 s_Pedometer_SetSteps_0 = 1000000000;  /* step limit */
extern "C" const u16 s_ToolExp_Set_0 = 0xFFFF;
extern "C" const u16 s_ToolLevel_Set_0 = 0;
extern "C" const u16 s_ToolLevel_Set_1 = 7;
