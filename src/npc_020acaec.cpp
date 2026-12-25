#include "game/npc.h"

extern "C" {

extern GameData *g_GameData;
void _ZN6BitRefC1EP8BitArrayj(BitRef *ref, IBitArray *array, u32 index);  // constructs the BitRef
u8 _Z18Entity_GetBirthdayi(int entity);
u16 Mine_GetFloor(void);

/* Flag `index` of GameStats (gd+0x7440). */
// 0x020acaec
bool Stats_GetFlag(int index) {
    BitRef ref;
    _ZN6BitRefC1EP8BitArrayj(&ref, &g_GameData->stats.flags, index);
    bool value = ref;
    ref.Destroy();
    return value;
}

static inline void SetRecordFlag(u32 index) {
    BitRef ref;
    _ZN6BitRefC1EP8BitArrayj(&ref, &g_GameData->stats.flags, index);
    ref = true;
    ref.Destroy();
}

// 0x020acb70
void RecordFlag_SetByIndex(int which) {
    switch (which) {
    case 0:
        SetRecordFlag(0);
        break;
    case 1:
        SetRecordFlag(1);
        break;
    case 2:
        SetRecordFlag(0x4C);
        break;
    case 3:
        SetRecordFlag(0x4D);
        break;
    case 4:
        SetRecordFlag(0x4E);
        break;
    case 5:
        SetRecordFlag(0x4F);
        break;
    }
}

// 0x020acea4
void Stats_SetItemFlag(int id) {
    switch (id) {
    case 0x1b:
        SetRecordFlag(0x2);
        break;
    case 0x10d:
        SetRecordFlag(0x3);
        break;
    case 0x16:
        SetRecordFlag(0x4);
        break;
    case 0x34:
        SetRecordFlag(0x5);
        break;
    case 0x35:
        SetRecordFlag(0x6);
        break;
    case 0x36:
        SetRecordFlag(0x7);
        break;
    case 0x39:
        SetRecordFlag(0x8);
        break;
    case 0x19:
        SetRecordFlag(0x9);
        break;
    case 0x47:
        SetRecordFlag(0xa);
        break;
    case 0x3f:
        SetRecordFlag(0xb);
        break;
    case 0x3e:
        SetRecordFlag(0xc);
        break;
    case 0x186:
        SetRecordFlag(0xd);
        break;
    case 0x45:
        SetRecordFlag(0xe);
        break;
    case 0x42:
        SetRecordFlag(0xf);
        break;
    case 0x43:
        SetRecordFlag(0x10);
        break;
    case 0x44:
        SetRecordFlag(0x11);
        break;
    case 0x46:
        SetRecordFlag(0x12);
        break;
    case 0x38:
        SetRecordFlag(0x13);
        break;
    case 0x37:
        SetRecordFlag(0x14);
        break;
    case 0x41:
        SetRecordFlag(0x15);
        break;
    case 0x3:
        SetRecordFlag(0x16);
        break;
    case 0x4:
        SetRecordFlag(0x17);
        break;
    case 0x0:
        SetRecordFlag(0x18);
        break;
    case 0x2:
        SetRecordFlag(0x19);
        break;
    case 0x5:
        SetRecordFlag(0x1a);
        break;
    case 0x1:
        SetRecordFlag(0x1b);
        break;
    case 0x130:
        SetRecordFlag(0x1c);
        break;
    case 0x131:
        SetRecordFlag(0x1d);
        break;
    case 0x132:
        SetRecordFlag(0x1e);
        break;
    case 0x133:
        SetRecordFlag(0x1f);
        break;
    case 0x129:
        SetRecordFlag(0x20);
        break;
    case 0x136:
        SetRecordFlag(0x21);
        break;
    case 0x134:
        SetRecordFlag(0x22);
        break;
    case 0x135:
        SetRecordFlag(0x23);
        break;
    case 0x137:
        SetRecordFlag(0x24);
        break;
    case 0x138:
        SetRecordFlag(0x25);
        break;
    case 0x182:
        SetRecordFlag(0x26);
        break;
    case 0x183:
        SetRecordFlag(0x27);
        break;
    case 0x184:
        SetRecordFlag(0x28);
        break;
    case 0x185:
        SetRecordFlag(0x29);
        break;
    case 0x3c:
        SetRecordFlag(0x2a);
        break;
    case 0x3d:
        SetRecordFlag(0x2b);
        break;
    case 0x3a:
        SetRecordFlag(0x2c);
        break;
    case 0x31:
        SetRecordFlag(0x2d);
        break;
    case 0x32:
        SetRecordFlag(0x2e);
        break;
    case 0x33:
        SetRecordFlag(0x2f);
        break;
    case 0x24:
        SetRecordFlag(0x30);
        break;
    case 0x25:
        SetRecordFlag(0x31);
        break;
    case 0x28:
        SetRecordFlag(0x32);
        break;
    case 0x22:
        SetRecordFlag(0x33);
        break;
    case 0x23:
        SetRecordFlag(0x34);
        break;
    case 0x27:
        SetRecordFlag(0x35);
        break;
    case 0x26:
        SetRecordFlag(0x36);
        break;
    case 0x2a:
        SetRecordFlag(0x37);
        break;
    case 0x29:
        SetRecordFlag(0x38);
        break;
    case 0x48:
        SetRecordFlag(0x39);
        break;
    case 0x4d:
        SetRecordFlag(0x3a);
        break;
    case 0x4b:
        SetRecordFlag(0x3b);
        break;
    case 0x49:
        SetRecordFlag(0x3c);
        break;
    case 0x4a:
        SetRecordFlag(0x3d);
        break;
    case 0x4c:
        SetRecordFlag(0x3e);
        break;
    case 0x4f:
        SetRecordFlag(0x3f);
        break;
    case 0x50:
        SetRecordFlag(0x40);
        break;
    case 0x4e:
        SetRecordFlag(0x41);
        break;
    }
}

// 0x020af134
void RecordFlag_SetCreatureSeen(int id) {
    switch (id) {
    case 0x0:
        SetRecordFlag(0x42);
        break;
    case 0x1:
        SetRecordFlag(0x43);
        break;
    case 0x2:
        SetRecordFlag(0x44);
        break;
    case 0x3:
        SetRecordFlag(0x45);
        break;
    case 0x4:
        SetRecordFlag(0x46);
        break;
    case 0x5:
        SetRecordFlag(0x47);
        break;
    case 0x6:
        SetRecordFlag(0x48);
        break;
    case 0x7:
        SetRecordFlag(0x49);
        break;
    case 0x8:
        SetRecordFlag(0x4a);
        break;
    case 0x9:
        SetRecordFlag(0x4b);
        break;
    }
}

// 0x020af678
void Stats_IncCounter(int index) {
    GameStats *stats = &g_GameData->stats;
    if (stats->counters[index] < 1000000000) {
        stats->counters[index]++;
    }
}

// 0x020af6b8
void Stats_IncBuriedItemsDug(void) {
    GameStats *stats = &g_GameData->stats;
    if (stats->counters[10] < 1000000000) {
        stats->counters[10]++;
    }
}

// 0x020af6e8
void Stats_IncMineCellItems(void) {
    GameStats *stats = &g_GameData->stats;
    if (stats->counters[11] < 1000000000) {
        stats->counters[11]++;
    }
}

// 0x020af718
u32 Stats_GetCounter(int index) {
    return g_GameData->stats.counters[index];
}

// 0x020af734
void Stats_RecordMineFloor(int index) {
    GameStats *stats = &g_GameData->stats;
    if (Mine_GetFloor() > stats->maxima[index]) {
        stats = &g_GameData->stats;
        stats->maxima[index] = Mine_GetFloor();
    }
}

}  // extern "C"

// 0x020af784
NpcRef::NpcRef(int id) : id(id) {}

// 0x020af78c
u8 NpcRef::GetBirthday() {
    return _Z18Entity_GetBirthdayi(id);
}

// 0x020af79c
u8 NpcRef::GetFriendship() {
    return g_GameData->npc[id - 1].friendship;
}

// 0x020af7c4
int NpcRef::GetAffection() {
    return g_GameData->npc[id - 1].affection;
}

// 0x020af7ec
bool NpcRef::GetFlag0() {
    return g_GameData->npc[id - 1].flag0;
}

// 0x020af824
bool NpcRef::GetFlag1() {
    return g_GameData->npc[id - 1].flag1;
}

// 0x020af85c
bool NpcRef::GetFlag2() {
    return g_GameData->npc[id - 1].flag2;
}

// 0x020af894
u8 NpcRef::GetCounter() {
    return g_GameData->npc[id - 1].counter;
}

// 0x020af8c4
bool NpcRef::GetDailyFlag() {
    return g_GameData->npc[id - 1].dailyFlag;
}

extern "C" {

}  // extern "C"
