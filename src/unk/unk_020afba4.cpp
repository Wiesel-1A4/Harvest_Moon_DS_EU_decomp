#include "game/npc.h"
#include "game/GameClock.h"

extern "C" {

extern GameData *g_GameData;
void _Z18MoneyLog_AddIncomeij(int day, int amount);   // log income
void _Z19MoneyLog_AddExpenseij(int day, int amount);   // log expense
BOOL _Z12GetEventFlagj(int flag);
int Marriage_GetSpouse(void);
void GameFlag_Set(int flag);
u32 Rand_Range(u32 min, u32 max);
int abs(int x);

}  // extern "C"

// 0x020afba4
void NpcRef::SetFlags(int, int b) {
    int i = *(volatile int *)&id;
    NpcRec *rec = &g_GameData->npc[i - 1];
    if (b != 0) {
        rec->flag1 = 1;
    } else {
        rec->flag0 = 1;
        rec->dailyFlag = 1;
    }
    rec->flag2 = 1;
}

// 0x020afc08
void NpcRef::SetFlag2(int value) {
    int i = *(volatile int *)&id;
    NpcRec *rec = &g_GameData->npc[i - 1];
    rec->flag2 = (u8)value;
}

// 0x020afc48
void NpcRef::ClearDailyFlag() {
    int i = *(volatile int *)&id;
    NpcRec *rec = &g_GameData->npc[i - 1];
    rec->dailyFlag = 0;
}

extern "C" {

// 0x020afc7c
void Npc_ClearAllDailyFlags(void) {
    for (int i = 1; i < 0x34; i++) {
        NpcRec *rec = &g_GameData->npc[i - 1];
        rec->dailyFlag = 0;
    }
}

// 0x020afcc0
int Marriage_GetSpouseValue2(void) {
    int spouse = Marriage_GetSpouse();
    if (spouse == -1) {
        return -1;
    }
    return g_GameData->npc[spouse - 1].value2;
}

// 0x020afd04
u16 Child_GetAffection(void) {
    return g_GameData->npc[0].affection;
}

/* DayStamp temporary without the vtable (its vptr store is dead; only the stack slot remains). */
struct DayStampTmp {
    void *vtable;
    u16 days;

    DayStampTmp(int year, int season, int day) : days(year * 120 + season * 30 + day) {}
    ~DayStampTmp() {}
};

extern "C" {

// 0x020afd1c
void Npc_SetDate(int id, int year, int season, int day) {
    g_GameData->npc[id - 1].date = DayStampTmp(year, season, day).days;
}

}  // extern "C"

// 0x020afd60
u16 Spouse_GetDate(void) {
    int spouse = Marriage_GetSpouse();
    if (spouse == -1) {
        return 0xFFFF;
    }
    return g_GameData->npc[spouse - 1].date;
}

extern "C" {

// 0x020afd9c
void Child_SetBirthDate(int year, int season, int day) {
    g_GameData->npc[0].date = DayStampTmp(year, season, day).days;
}

}  // extern "C"

// 0x020afdd0
u16 Child_GetBirthDate(void) {
    return g_GameData->npc[0].date;
}

// 0x020afde8
void Child_SetVariant(int x) {
    NpcRec *rec = &g_GameData->npc[0];
    switch (x) {
    case 2:
        rec->childVariant = 2;
        break;
    case 3:
        rec->childVariant = 0;
        break;
    case 4:
        rec->childVariant = 1;
        break;
    case 7:
        rec->childVariant = 3;
        break;
    case 14:
        rec->childVariant = 4;
        break;
    default:
        rec->childVariant = (s8)Rand_Range(0, 4);
        break;
    }
}

// 0x020afed4
u16 Child_GetVariant(void) {
    return g_GameData->npc[0].childVariant;
}

// 0x020afef4
int Child_GetStage(void) {
    u16 v = g_GameData->npc[0].affection;
    if (v < 240) {
        return 0;
    }
    if (v < 480) {
        return 1;
    }
    return 2;
}

// 0x020aff24
BOOL Npc_ShowsAffectionHearts(int entity) {
    switch (entity) {
    case 2:
        return !_Z12GetEventFlagj(0x389);
    case 3:
        return !_Z12GetEventFlagj(0x38E);
    case 4:
        return !_Z12GetEventFlagj(0x37A);
    case 7:
        return !_Z12GetEventFlagj(0x37F);
    case 14:
        return !_Z12GetEventFlagj(0x384);
    case 0x2D:
        return TRUE;
    case 0x31:
        return TRUE;
    case 0x32:
        return TRUE;
    case 0x33:
        return TRUE;
    }
    return FALSE;
}

// 0x020b0048
void Player_GetBirthday(u8 *out) {
    *out = g_GameData->playerBirthday;
}

// 0x020b0060
u8 Stamina_GetMax(void) {
    return g_GameData->maxStamina;
}

// 0x020b0074
u8 Stamina_Get(void) {
    return g_GameData->stamina;
}

// 0x020b0088
void Stamina_Set(u8 value) {
    g_GameData->stamina = value;
}

// 0x020b009c
u8 Player_GetUnk29(void) {
    return g_GameData->unk29;
}

// 0x020b00b0
u8 Player_GetUnkF(void) {
    return g_GameData->unkF;
}

}  // extern "C"

// 0x020b00c4
u32 GetMoney(void) {
    return g_GameData->money;
}

// 0x020b00d8
u32 GetMedals(void) {
    return g_GameData->medals;
}

extern "C" {

}  // extern "C"

// 0x020b00ec
u32 AddMoney(int amount) {
    GameClockObj clock;
    u32 day = (clock->GetTime() / 36000) % 30;
    if (amount >= 0) {
        _Z18MoneyLog_AddIncomeij(day, amount);
    } else {
        _Z19MoneyLog_AddExpenseij(day, abs(amount));
    }
    GameData *gd = g_GameData;
    s32 money = gd->money + amount;
    if (money < 0) {
        money = 0;
    }
    gd->money = money;
    if (gd->money >= 1000000000) {
        gd->money = 1000000000;
        GameFlag_Set(0x792);
    }
    return gd->money;
}

extern "C" {

}  // extern "C"

// 0x020b01ac
u32 AddMedals(int amount) {
    GameData *gd = g_GameData;
    gd->medals += amount;
    if (gd->medals >= 1000000000) {
        gd->medals = 1000000000;
    }
    return gd->medals;
}

// 0x020b01dc
void SetMoney(u32 money) {
    GameData *gd = g_GameData;
    if (money >= 1000000000) {
        money = 1000000000;
        GameFlag_Set(0x792);
    }
    gd->money = money;
}

// 0x020b0218
void SetMedals(u32 medals) {
    GameData *gd = g_GameData;
    if (medals > 1000000000) {
        medals = 1000000000;
    }
    gd->medals = medals;
}

// 0x020b023c
void SetPlayerBirthday(int season, int day) {
    g_GameData->playerBirthday = season * 30 + day;
}

extern "C" {

// 0x020b0258
Item *Player_GetTool(void) {
    return &g_GameData->item18;
}

// 0x020b026c
Item *Player_GetHeldItem(void) {
    return &g_GameData->item1C;
}

// 0x020b0280
Item *Player_GetAccessory(void) {
    return (Item *)&g_GameData->accessory;
}

// 0x020b0294
u32 Player_GetCarriedEntity(void) {
    return g_GameData->unk24;
}

// 0x020b02a8
BOOL Player_SetTool(const Item *item) {
    GameData *gd = g_GameData;
    gd->item18.id = item->id;
    gd->item18.variant = item->variant;
    gd->item18.unk3 = item->unk3;
    gd->item18Set = 1;
    return TRUE;
}

// 0x020b02e4
BOOL Player_SetHeldItem(const Item *item) {
    GameData *gd = g_GameData;
    gd->item1C.id = item->id;
    gd->item1C.variant = item->variant;
    gd->item1C.unk3 = item->unk3;
    gd->item1CSet = 1;
    return TRUE;
}

// 0x020b031c
BOOL Player_SetAccessory(const Item *item) {
    GameData *gd = g_GameData;
    gd->accessory = item->id;
    gd->accessoryVariant = item->variant;
    gd->accessoryUnk = item->unk3;
    gd->accessorySet = 1;
    return TRUE;
}

// 0x020b0354
BOOL Horse_IsRidden(void) {
    return g_GameData->sub5E64.recs[0].unkC == 4;
}

}  // extern "C"
