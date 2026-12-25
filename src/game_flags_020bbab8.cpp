#include "game/GameData.h"

/* GameData+0x75B0 (Unk75B0): flag bits, counters and small records; their reset functions. */

/*
 * The counter helpers were inline member functions of the GameData+0x75B0 class in the original
 * (`this` is not folded into the GameData offset); written as a derived helper class here.
 */
struct Unk75B0Ops : Unk75B0 {
    void AddCounter(int i, int n) {
        int v = n + counters[i];
        if (v > 0xFF) {
            v = 0xFF;
        }
        counters[i] = v;
    }
    u8 DecCounter(int i) {
        u8 v = counters[i];
        if (v != 0) {
            v--;
        }
        counters[i] = v;
        return v;
    }
};


extern "C" {

extern GameData *g_GameData;
void ShoppingChannel_DailyUpdate();
void SpriteInfoChannel_DailyUpdate();
void FarmKingChannel_DailyUpdate();
void DramaChannel_DailyUpdate();
int Building_GetOwnedBit(int id);
int Building_Count12To14();
void Field_RollWaterSpots(int x);
void PlayerEvent_InitLetters();
void MIi_CpuClear32(u32 value, void *dest, u32 size);

BOOL GameFlag_Test(int bit);
void GameFlag_Set(int bit);
void GameFlag_Clear(int bit);
void GameCounter_Set(int i, u8 value);
int GameCounter_Add(int i, int amount);
int GameFlagRec_Index(int id);
void GameFlags_ResetFields();

// 0x020bbab8
void GameFlags_Init() {
    MIi_CpuClear32(0, &g_GameData->sub75B0, sizeof(Unk75B0));
    GameFlags_ResetFields();
    GameCounter_Set(0, 0x18);
    SpriteInfoChannel_DailyUpdate();
    Field_RollWaterSpots(0x14);
    GameFlag_Set(0x33B);
    GameFlag_Set(0x33C);
    GameFlag_Set(0x34E);
    GameFlag_Set(0x350);
    for (int i = 0x17; i < 0x23; i++) {
        GameFlag_Set(i + 0x33B);
    }
    PlayerEvent_InitLetters();
}

// 0x020bbb44
void GameFlags_OnNewDay() {
    GameFlags_ResetFields();
    for (int i = 0; i < 10; i++) {
        GameFlag_Clear(i);
    }
    ShoppingChannel_DailyUpdate();
    SpriteInfoChannel_DailyUpdate();
    FarmKingChannel_DailyUpdate();
    DramaChannel_DailyUpdate();
    GameFlag_Clear(10);
    if (GameFlag_Test(0x6E0)) {
        GameCounter_Add(0x23, 1);
    }
    if (GameFlag_Test(0x727)) {
        GameCounter_Add(0x24, 1);
    }
    if (GameFlag_Test(0x729)) {
        GameCounter_Add(0x25, 1);
    }
    if (GameFlag_Test(0x72B)) {
        GameCounter_Add(0x26, 1);
    }
    if (GameFlag_Test(0x72D)) {
        GameCounter_Add(0x27, 1);
    }
    if (GameFlag_Test(0x701)) {
        GameCounter_Add(0x28, 1);
    }
    if (GameFlag_Test(0x703)) {
        GameCounter_Add(0x29, 1);
    }
    if (GameFlag_Test(0x705)) {
        GameCounter_Add(0x2A, 1);
    }
    GameFlag_Clear(0x769);
    GameFlag_Clear(0x763);
    GameFlag_Clear(0x793);
    GameFlag_Clear(0x796);
    GameFlag_Clear(0x794);
}

// 0x020bbcb8
void GameFlags_UpdateConditionFlags() {
    for (int i = 0; i < 0x29; i++) {
        int bit = i + 0x33B;
        if (!GameFlag_Test(bit)) {
            BOOL done = FALSE;
            switch (i) {
            case 2:
                done = Building_GetOwnedBit(0);
                break;
            case 3:
                done = Building_GetOwnedBit(1);
                break;
            case 4:
                done = Building_GetOwnedBit(8);
            case 5:
                done = Building_GetOwnedBit(7);
                break;
            case 6:
                done = Building_GetOwnedBit(3);
                break;
            case 7:
                done = Building_GetOwnedBit(9);
                break;
            case 8:
                for (int j = 0; j < 0x19; j++) {
                    if (GameFlag_Test(j + 0x2E)) {
                        done = TRUE;
                        break;
                    }
                }
                break;
            case 9:
                if (g_GameData->unk61EC[7].flag) {
                    done = TRUE;
                }
                break;
            case 10:
                if (g_GameData->unk61EC[8].flag) {
                    done = TRUE;
                }
                break;
            case 11:
                if (g_GameData->unk61EC[12].flag) {
                    done = TRUE;
                }
                break;
            case 12:
            case 13:
                if (g_GameData->unk61EC[5].flag) {
                    done = TRUE;
                }
                break;
            case 14: {
                Unk61ECRec *recs = g_GameData->unk61EC;
                if (recs[1].flag || recs[2].flag || recs[3].flag) {
                    done = TRUE;
                }
                break;
            }
            case 15:
                if (g_GameData->unk61EC[4].flag) {
                    done = TRUE;
                }
                break;
            case 16:
                if (g_GameData->unk61EC[0].flag) {
                    done = TRUE;
                }
                break;
            case 17:
                if (Building_Count12To14() > 0) {
                    done = TRUE;
                }
                break;
            }
            if (done) {
                GameFlag_Set(bit);
            }
        }
    }
}

// 0x020bbee4
BOOL GameFlag_Test(int bit) {
    return (g_GameData->sub75B0.flags[bit >> 5] & (1 << (bit & 0x1F))) != 0;
}

// 0x020bbf14
void GameFlag_Set(int bit) {
    u32 *flags = g_GameData->sub75B0.flags;
    flags[bit >> 5] |= 1 << (bit & 0x1F);
}

// 0x020bbf44
void GameFlag_Clear(int bit) {
    u32 *flags = g_GameData->sub75B0.flags;
    flags[bit >> 5] &= ~(1 << (bit & 0x1F));
}

// 0x020bbf78
u8 GameCounter_Get(int i) {
    return g_GameData->sub75B0.counters[i];
}

// 0x020bbf94
void GameCounter_Set(int i, u8 value) {
    g_GameData->sub75B0.counters[i] = value;
}

// 0x020bbfb0
int GameCounter_Add(int i, int amount) {
    ((Unk75B0Ops *)&g_GameData->sub75B0)->AddCounter(i, amount);
    return amount;
}

// 0x020bbfe4
u8 GameCounter_Decrement(int i) {
    return ((Unk75B0Ops *)&g_GameData->sub75B0)->DecCounter(i);
}

// 0x020bc018
u16 GameCounter16_Get(int i) {
    return g_GameData->sub75B0.counters16[i];
}

// 0x020bc034
void GameCounter16_Add(int i, int amount) {
    Unk75B0 *p = &g_GameData->sub75B0;
    int v = amount + p->counters16[i];
    if (v > 0xFFFF) {
        v = 0xFFFF;
    }
    p->counters16[i] = v;
}

// 0x020bc078
u32 GameCounter32_Get(int i) {
    return g_GameData->sub75B0.counters32[i];
}

// 0x020bc094
void GameCounter32_Add(int i, int amount) {
    u32 *c = (u32 *)&g_GameData->sub75B0;
    c += i;
    c[0x22C / 4] = amount + (int)c[0x22C / 4];
}

// 0x020bc0bc
Unk75B0Rec *GameFlagRec_Get(int id) {
    Unk75B0 *p = &g_GameData->sub75B0;
    return &p->recs[GameFlagRec_Index(id)];
}

// 0x020bc0e8
void GameFlagRec_Set(int id, u16 unk2, u16 unk4, u8 unk0, int unk1) {
    Unk75B0 *p = &g_GameData->sub75B0;
    Unk75B0Rec *rec = &p->recs[GameFlagRec_Index(id)];
    rec->unk0 = unk0;
    rec->unk1 = unk1;
    rec->unk2 = unk2;
    rec->unk4 = unk4;
}

// 0x020bc138
int GameFlagRec_Index(int id) {
    switch (id) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    case 6:
        return 3;
    case 7:
        return 4;
    case 9:
        return 5;
    }
}

// 0x020bc19c
int GameFlags_GetField(int id) {
    int v = 0;
    switch (id) {
    case 0:
        v = g_GameData->sub75B0.bits254.f0;
        break;
    case 1:
        v = g_GameData->sub75B0.bits254.f1;
        break;
    case 3:
        v = g_GameData->sub75B0.bits254.f2;
        break;
    case 4:
        v = g_GameData->sub75B0.bits254.f3;
        break;
    case 5:
        v = g_GameData->sub75B0.bits254.f4;
        break;
    case 2:
    case 6:
    case 7:
    case 8:
    case 9:
        if (!GameFlag_Test(id)) {
            v = 1;
        }
        break;
    }
    return v;
}

// 0x020bc27c
void GameFlags_SetField(int id, int value) {
    switch (id) {
    case 0:
        g_GameData->sub75B0.bits254.f0 = (u16)value;
        break;
    case 1:
        g_GameData->sub75B0.bits254.f1 = (u16)value;
        break;
    case 3:
        g_GameData->sub75B0.bits254.f2 = (u16)value;
        break;
    case 4:
        g_GameData->sub75B0.bits254.f3 = (u16)value;
        break;
    case 5:
        g_GameData->sub75B0.bits254.f4 = (u16)value;
        break;
    case 2:
    case 6:
    case 7:
    case 8:
    case 9:
        if (value == 0) {
            GameFlag_Set(id);
        }
        break;
    }
}

// 0x020bc3a4
void GameFlags_ResetFields() {
    Unk75B0 *p = &g_GameData->sub75B0;
    p->bits254.f0 = 3;
    p->bits254.f1 = 3;
    p->bits254.f2 = 6;
    p->bits254.f3 = 6;
    p->bits254.f4 = 6;
}

}  // extern "C"
