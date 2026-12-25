#include "game/npc.h"

extern "C" {

extern const int s_SetFriendshipMax;  // SetFriendship max (255)
extern const int s_SetFriendshipMin;  // SetFriendship min (0)
extern const int s_AddFriendshipMax;  // AddFriendship max (255)
extern const int s_AddFriendshipMin;  // AddFriendship min (0)
extern const int s_SetAffectionMax;  // SetAffection max (65535)
extern const int s_SetAffectionMin;  // SetAffection min (0)
extern const int s_AddAffectionMax;  // AddAffection max (65535)
extern const int s_AddAffectionMin;  // AddAffection min (0)
extern GameData *g_GameData;
const int *MinRef_Int(const int *a, const int *b);  // min
const int *MaxRef_Int(const int *a, const int *b);  // max

}  // extern "C"

// 0x020af8fc
void NpcRef::SetFriendship(int value) {
    NpcRec *rec = &g_GameData->npc[id - 1];
    rec->friendship = *MaxRef_Int(&s_SetFriendshipMin, MinRef_Int(&s_SetFriendshipMax, &value));
}

// 0x020af95c
u8 NpcRef::AddFriendship(int amount) {
    GameData *gd = g_GameData;
    NpcRec *rec = &gd->npc[id - 1];
    int v;
    if (gd->accessory == 0x133) {
        switch (gd->accessoryVariant) {
        case 0:
            amount = -amount;
            break;
        case 1:
            amount += amount / 5;
            break;
        case 2:
            amount += amount / 2;
            break;
        case 3:
            amount *= 2;
            break;
        }
    }
    v = rec->friendship + amount;
    rec->friendship = *MaxRef_Int(&s_AddFriendshipMin, MinRef_Int(&s_AddFriendshipMax, &v));
    return GetFriendship();
}

// 0x020afa38
static inline bool IsBachelorette_Group1(int entity) {
    bool r = false;
    u32 i = entity - 2;
    if (i <= 12 && (0x1027 & (1 << i))) {
        r = true;
    }
    return r;
}

static inline bool IsBachelorette_Group2(int entity) {
    bool r = false;
    u32 i = entity - 0x23;
    if (i <= 16 && (0x1C41F & (1 << i))) {
        r = true;
    }
    return r;
}

bool IsBachelorette(int entity) {
    bool r = true;
    if (!IsBachelorette_Group1(entity) && !IsBachelorette_Group2(entity)) {
        r = false;
    }
    return r;
}

// 0x020afa98
void NpcRef::SetAffection(int value) {
    if (!IsBachelorette(id)) {
        return;
    }
    NpcRec *rec = &g_GameData->npc[id - 1];
    rec->affection = *MaxRef_Int(&s_SetAffectionMin, MinRef_Int(&s_SetAffectionMax, &value));
}

// 0x020afb14
int NpcRef::AddAffection(int amount) {
    if (!IsBachelorette(id)) {
        return -1;
    }
    NpcRec *rec = &g_GameData->npc[id - 1];
    int v = rec->affection + amount;
    rec->affection = *MaxRef_Int(&s_AddAffectionMin, MinRef_Int(&s_AddAffectionMax, &v));
    return GetAffection();
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void DayStamp_Dtor(void);
void DayStamp_DeletingDtor(void);
#pragma explicit_zero_data on
u32 data_0218a1c8[] = {
    0xffff0000, 0x00000033, 0x00000001, 0x00000000,
};
// clamp limits of friendship and affection
int s_SetFriendshipMax = 255;
int s_SetFriendshipMin = 0;
int s_AddFriendshipMax = 255;
int s_AddFriendshipMin = 0;
int s_SetAffectionMax = 65535;
int s_SetAffectionMin = 0;
int s_AddAffectionMax = 65535;
int s_AddAffectionMin = 0;
// vtable copy (DayStamp), not referenced
u8 *data_0218a1f8[] = {
                           NULL,                        NULL,         (u8 *)DayStamp_Dtor,
    (u8 *)DayStamp_DeletingDtor,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
