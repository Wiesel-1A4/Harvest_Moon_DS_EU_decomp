#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/npc.h"
#include "game/data_table.h"

extern "C" {

extern const u8 s_CharBirthdays[];
extern char vtbl_DayStamp[];
extern char vtbl_BitRef[];
extern char vtbl_ClockVar[];
extern GameData *g_GameData;
void MoneyLog_SetDay(int, u32, u32);
void _ZN6BitRefC1EP8BitArrayj(BitRef *ref, IBitArray *array, u32 index);

void MIi_CpuClearFast(u32, void *, u32);

}  // extern "C"

/* DayStamp temporary without the vtable (its vptr store is dead; only the stack slot remains). */
struct DayStampTmp {
    void *vtable;
    u16 days;

    DayStampTmp(int year, int season, int day) : days(year * 120 + season * 30 + day) {}
    ~DayStampTmp() {}
};

// 0x0209917c
BOOL MoneyLog_HasEntryOver100000() {
    MoneyLogEntry *p = g_GameData->sub6220.moneyLog;
    MoneyLogEntry *end = p + 35;
    for (; p != end; p++) {
        if (p->income >= 100000 || p->expense >= 100000) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020991d0
void MoneyLog_GetSeasonTotal(MoneyLogEntry *total) {
    MoneyLogEntry *p = g_GameData->sub6220.moneyLog;
    MoneyLogEntry *end = p + MONEY_LOG_DAYS;
    total->income = 0;
    total->expense = 0;
    for (; p != end; p++) {
        u32 v = total->income + p->income;
        if (v > MONEY_MAX) {
            v = MONEY_MAX;
        }
        total->income = v;
        v = total->expense + p->expense;
        if (v > MONEY_MAX) {
            v = MONEY_MAX;
        }
        total->expense = v;
    }
}

// 0x02099248
u32 MoneyLog_GetSeasonIncome() {
    MoneyLogEntry total;
    MoneyLog_GetSeasonTotal(&total);
    return total.income;
}

// 0x02099264
u32 MoneyLog_GetSeasonExpense() {
    MoneyLogEntry total;
    MoneyLog_GetSeasonTotal(&total);
    return total.expense;
}

// 0x02099280
u32 MoneyLog_GetIncome(int day) {
    if (day == MONEY_LOG_TOTAL) {
        return MoneyLog_GetSeasonIncome();
    }
    return g_GameData->sub6220.moneyLog[day].income;
}

// 0x020992b0
u32 MoneyLog_GetExpense(int day) {
    if (day == MONEY_LOG_TOTAL) {
        return MoneyLog_GetSeasonExpense();
    }
    return g_GameData->sub6220.moneyLog[day].expense;
}

// 0x020992e0
u32 MoneyLog_AddIncome(int day, u32 amount) {
    u32 income = MoneyLog_GetIncome(day);
    MoneyLog_SetDay(day, amount + income, MoneyLog_GetExpense(day));
    return MoneyLog_GetIncome(day);
}

// 0x02099318
u32 MoneyLog_AddExpense(int day, u32 amount) {
    u32 income = MoneyLog_GetIncome(day);
    u32 expense = MoneyLog_GetExpense(day);
    MoneyLog_SetDay(day, income, amount + expense);
    return MoneyLog_GetExpense(day);
}

// 0x02099354
void MoneyLog_SetDay(int day, u32 income, u32 expense) {  // MoneyLog_Set
    MoneyLogEntry *e;
    Unk6220 *rec = &g_GameData->sub6220;
    e = &rec->moneyLog[day];
    if (income > MONEY_MAX) {
        income = MONEY_MAX;
    }
    e->income = income;
    if (expense > MONEY_MAX) {
        expense = MONEY_MAX;
    }
    e->expense = expense;
    Clock clock;
    if (rec->moneyLog[30].income < e->income) {
        u32 v = e->income;
        if (v > MONEY_MAX) {
            v = MONEY_MAX;
        }
        rec->moneyLog[30].income = v;
        rec->bestDayIncomeDate = DayStampTmp(clock.GetYear(), clock.GetSeason(), clock.GetDay()).days;
    }
    if (rec->moneyLog[30].expense < e->expense) {
        u32 v = e->expense;
        if (v > MONEY_MAX) {
            v = MONEY_MAX;
        }
        rec->moneyLog[30].expense = v;
        rec->bestDayExpenseDate = DayStampTmp(clock.GetYear(), clock.GetSeason(), clock.GetDay()).days;
    }
    MoneyLogEntry total;
    MoneyLog_GetSeasonTotal(&total);
    MoneyLogEntry *best = &g_GameData->sub6220.moneyLog[31];
    if (best->income < total.income) {
        u32 v = total.income;
        if (v > MONEY_MAX) {
            v = MONEY_MAX;
        }
        best->income = v;
        rec->bestSeasonIncomeDate = DayStampTmp(clock.GetYear(), clock.GetSeason(), clock.GetDay()).days;
    }
    if (best->expense < total.expense) {
        u32 v = total.expense;
        if (v > MONEY_MAX) {
            v = MONEY_MAX;
        }
        best->expense = v;
        rec->bestSeasonExpenseDate = DayStampTmp(clock.GetYear(), clock.GetSeason(), clock.GetDay()).days;
    }
}

// 0x0209967c
DayStampObj MoneyLog_GetBestDayIncomeDate() {
    return DayStampObj(g_GameData->sub6220.bestDayIncomeDate);
}

// 0x020996a4
DayStampObj MoneyLog_GetBestSeasonIncomeDate() {
    return DayStampObj(g_GameData->sub6220.bestSeasonIncomeDate);
}

// 0x020996cc
DayStampObj MoneyLog_GetBestDayExpenseDate() {
    return DayStampObj(g_GameData->sub6220.bestDayExpenseDate);
}

// 0x020996f4
DayStampObj MoneyLog_GetBestSeasonExpenseDate() {
    return DayStampObj(g_GameData->sub6220.bestSeasonExpenseDate);
}

// 0x0209971c
void MoneyLog_OnNewDay() {
    Clock clock;
    MoneyLogEntry *log = g_GameData->sub6220.moneyLog;
    if (clock.GetDay() == 0) {
        log[34] = log[33];
        log[33] = log[32];
        MoneyLog_GetSeasonTotal(&log[32]);
        MIi_CpuClearFast(0, log, sizeof(MoneyLogEntry) * MONEY_LOG_DAYS);
    }
}

// 0x020997c8
u32 Shipment_GetCount(int i) {
    return g_GameData->sub6220.counters[i];
}

void Shipment_SetCount(int i, u32 value);

// 0x020997e4
u32 Shipment_AddCount(int i, u32 amount) {
    Shipment_SetCount(i, amount + Shipment_GetCount(i));
    return Shipment_GetCount(i);
}

// 0x02099810
void Shipment_SetCount(int i, u32 value) {
    if (value > MONEY_MAX) {
        value = MONEY_MAX;
    }
    g_GameData->sub6220.counters[i] = value;
}

// 0x0209983c
int Shipment_GetRecordBit(int category, int item, int base) {
    switch (category) {
    case 0:
        switch (item) {
        case 0xE3:
            return base;
        case 0xE4:
            return base + 0x190;
        case 0xE5:
            return base + 0x320;
        case 0xE6:
            return base + 0x4B0;
        case 0xE7:
            return base + 0x640;
        case 0xE8:
            return base + 0x7D0;
        case 0xE9:
            return base + 0x960;
        case 0xEA:
            return base + 0xAF0;
        case 0xEB:
            return base + 0xC80;
        case 0xEC:
            return base + 0xE10;
        case 0xED:
            return base + 0xFA0;
        case 0xEE:
            return base + 0x1130;
        case 0xEF:
            return base + 0x12C0;
        case 0xF0:
            return base + 0x1450;
        case 0xF1:
            return base + 0x15E0;
        case 0xF2:
            return base + 0x1770;
        case 0xF4:
            return base + 0x1900;
        case 0xF5:
            return base + 0x1A90;
        case 0xF6:
            return base + 0x1C20;
        case 0xF3:
            return base + 0x1DB0;
        case 0x111:
            return base + 0x64;
        case 0x112:
            return base + 0x1F4;
        case 0x113:
            return base + 0x384;
        case 0x114:
            return base + 0x514;
        case 0x115:
            return base + 0x6A4;
        case 0x116:
            return base + 0x834;
        case 0x117:
            return base + 0x9C4;
        case 0x118:
            return base + 0xB54;
        case 0x119:
            return base + 0xCE4;
        case 0x11A:
            return base + 0xE74;
        case 0x11B:
            return base + 0x1004;
        case 0x11C:
            return base + 0x1194;
        case 0x11D:
            return base + 0x1324;
        case 0x11E:
            return base + 0x14B4;
        case 0x11F:
            return base + 0x1644;
        case 0x120:
            return base + 0x17D4;
        case 0x122:
            return base + 0x1964;
        case 0x123:
            return base + 0x1AF4;
        case 0x124:
            return base + 0x1C84;
        case 0x121:
            return base + 0x1E14;
        case 0xF7:
            return base + 0x1F40;
        case 0xF8:
            return base + 0x206C;
        case 0xF9:
            return base + 0x2198;
        case 0xFA:
            return base + 0x22C4;
        case 0xFB:
            return base + 0x23F0;
        case 0x172:
            return base + 0x251C;
        case 0x173:
            return base + 0x2648;
        case 0x174:
            return base + 0x2774;
        case 0x176:
            return base + 0x28A0;
        case 0x177:
            return base + 0x29CC;
        case 0x178:
            return base + 0x2AF8;
        case 0x16C:
            return base + 0x2C24;
        case 0x16D:
            return base + 0x2D50;
        case 0x16E:
            return base + 0x2E7C;
        case 0x16F:
            return base + 0x2FA8;
        case 0x170:
            return base + 0x30D4;
        case 0x171:
            return base + 0x3200;
        case 0x166:
            return base + 0x332C;
        case 0x167:
            return base + 0x3458;
        case 0x168:
            return base + 0x3584;
        case 0x169:
            return base + 0x36B0;
        case 0x16A:
            return base + 0x37DC;
        case 0x16B:
            return base + 0x3908;
        case 0xFC:
            return base + 0x3A34;
        case 0xFD:
            return base + 0x3B60;
        case 0xFE:
            return base + 0x3C8C;
        case 0x102:
            return base + 0x3DB8;
        case 0x103:
            return base + 0x3EE4;
        case 0x104:
            return base + 0x4010;
        case 0xFF:
            return base + 0x413C;
        case 0x100:
            return base + 0x4268;
        case 0x101:
            return base + 0x4394;
        case 0x2E:
            return base + 0x44C0;
        case 0x2F:
            return base + 0x45EC;
        case 0x30:
            return base + 0x4718;
        case 0x2B:
            return base + 0x4844;
        case 0x2C:
            return base + 0x4970;
        case 0x2D:
            return base + 0x4A9C;
        case 0x175:
            return 0x4BC8;
        case 0x10F:
            return 0x4BCB;
        case 0x110:
            return 0x4BCE;
        case 0x107:
            return 0x4BD1;
        case 0x108:
            return 0x4BD4;
        case 0x10B:
            return 0x4BD7;
        case 0x105:
            return 0x4BDA;
        case 0x106:
            return 0x4BDD;
        case 0x10A:
            return 0x4BE0;
        case 0x109:
            return 0x4BE3;
        case 0x10D:
            return 0x4BE6;
        case 0x10C:
            return 0x4BE9;
        case 0x14D:
            return 0x4BEC;
        case 0x15F:
            return 0x4BEF;
        case 0x14C:
            return 0x4BF2;
        case 0x15E:
            return 0x4BF5;
        case 0x161:
            return 0x4BF8;
        case 0x150:
            return 0x4BFB;
        case 0xB5:
            return 0x4BFE;
        case 0x5C:
            return 0x4C01;
        case 0x180:
            return 0x4C04;
        case 0x17E:
            return 0x4C07;
        case 0x17C:
            return 0x4C0A;
        case 0x17D:
            return 0x4C0D;
        case 0x17B:
            return 0x4C10;
        case 0x181:
            return 0x4C13;
        case 0x179:
            return 0x4C16;
        case 0xB7:
            return 0x4C19;
        case 0x13F:
            return 0x4C1C;
        case 0x140:
            return 0x4C1F;
        case 0x141:
            return 0x4C22;
        case 0x16:
            return 0x4C25;
        case 0x34:
            return 0x4C28;
        case 0x35:
            return 0x4C2B;
        case 0x36:
            return 0x4C2E;
        case 0x39:
            return 0x4C31;
        case 0x3A:
            return 0x4C34;
        case 0x3D:
            return 0x4C37;
        case 0x3E:
            return 0x4C3A;
        case 0x186:
            return 0x4C3D;
        case 0x47:
            return 0x4C40;
        case 0x3F:
        case 0x40:
            return 0x4C43;
        case 0x3C:
            return 0x4C46;
        case 0x45:
            return 0x4C49;
        case 0x42:
            return 0x4C4C;
        case 0x43:
            return 0x4C4F;
        case 0x44:
            return 0x4C52;
        case 0x46:
            return 0x4C55;
        case 0x38:
            return 0x4C58;
        case 0x37:
            return 0x4C5B;
        case 0x41:
            return 0x4C5E;
        case 0x182:
            return 0x4C61;
        case 0x183:
            return 0x4C64;
        case 0x184:
            return 0x4C67;
        case 0x185:
            return 0x4C6A;
        case 0x48:
            return 0x4C6D;
        case 0x4D:
            return 0x4C70;
        case 0x4B:
            return 0x4C73;
        case 0x49:
            return 0x4C76;
        case 0x189:
            return 0x4C79;
        case 0x18B:
            return 0x4C7C;
        case 0x18A:
            return 0x4C7F;
        case 0x19:
            return 0x4C82;
        case 0x14:
            return 0x4C85;
        case 0x187:
            return 0x4C88;
        case 0x3B:
            return 0x4C8B;
        case 0x17:
            return 0x4C8E;
        case 0x15:
            return 0x4C91;
        case 0x13:
            return 0x4C94;
        case 0x11:
            return 0x4C97;
        case 0x4E:
            return 0x4C9A;
        case 0x1A:
            return 0x4C9D;
        case 0x18:
            return 0x4CA0;
        case 0x4A:
            return 0x4CA3;
        case 0x4C:
            return 0x4CA6;
        case 0x4F:
            return 0x4CA9;
        case 0x50:
            return 0x4CAC;
        case 0x18D:
            return 0x4CAF;
        case 0x18E:
            return 0x4CB2;
        case 0x18F:
            return 0x4CB5;
        case 0xF:
            return 0x4CB8;
        case 0x1C:
            return 0x4CBB;
        case 0x1F:
            return 0x4CBE;
        case 0x20:
            return 0x4CC1;
        }
        break;
    case 1:
        switch (item) {
        case 0xE3:
            return base + 0xC8;
        case 0xE4:
            return base + 0x258;
        case 0xE5:
            return base + 0x3E8;
        case 0xE6:
            return base + 0x578;
        case 0xE7:
            return base + 0x708;
        case 0xE8:
            return base + 0x898;
        case 0xE9:
            return base + 0xA28;
        case 0xEA:
            return base + 0xBB8;
        case 0xEB:
            return base + 0xD48;
        case 0xEC:
            return base + 0xED8;
        case 0xED:
            return base + 0x1068;
        case 0xEE:
            return base + 0x11F8;
        case 0xEF:
            return base + 0x1388;
        case 0xF0:
            return base + 0x1518;
        case 0xF1:
            return base + 0x16A8;
        case 0xF2:
            return base + 0x1838;
        case 0xF4:
            return base + 0x19C8;
        case 0xF5:
            return base + 0x1B58;
        case 0xF6:
            return base + 0x1CE8;
        case 0xF3:
            return base + 0x1E78;
        case 0xF7:
            return base + 0x1FA4;
        case 0xF8:
            return base + 0x20D0;
        case 0xF9:
            return base + 0x21FC;
        case 0xFA:
            return base + 0x2328;
        case 0xFB:
            return base + 0x2454;
        case 0x172:
            return base + 0x2580;
        case 0x173:
            return base + 0x26AC;
        case 0x174:
            return base + 0x27D8;
        case 0x176:
            return base + 0x2904;
        case 0x177:
            return base + 0x2A30;
        case 0x178:
            return base + 0x2B5C;
        case 0x16C:
            return base + 0x2C88;
        case 0x16D:
            return base + 0x2DB4;
        case 0x16E:
            return base + 0x2EE0;
        case 0x16F:
            return base + 0x300C;
        case 0x170:
            return base + 0x3138;
        case 0x171:
            return base + 0x3264;
        case 0x166:
            return base + 0x3390;
        case 0x167:
            return base + 0x34BC;
        case 0x168:
            return base + 0x35E8;
        case 0x169:
            return base + 0x3714;
        case 0x16A:
            return base + 0x3840;
        case 0x16B:
            return base + 0x396C;
        case 0xFC:
            return base + 0x3A98;
        case 0xFD:
            return base + 0x3BC4;
        case 0xFE:
            return base + 0x3CF0;
        case 0x102:
            return base + 0x3E1C;
        case 0x103:
            return base + 0x3F48;
        case 0x104:
            return base + 0x4074;
        case 0xFF:
            return base + 0x41A0;
        case 0x100:
            return base + 0x42CC;
        case 0x101:
            return base + 0x43F8;
        case 0x2E:
            return base + 0x4524;
        case 0x2F:
            return base + 0x4650;
        case 0x30:
            return base + 0x477C;
        case 0x2B:
            return base + 0x48A8;
        case 0x2C:
            return base + 0x49D4;
        case 0x2D:
            return base + 0x4B00;
        case 0x175:
            return 0x4BC9;
        case 0x10F:
            return 0x4BCC;
        case 0x110:
            return 0x4BCF;
        case 0x107:
            return 0x4BD2;
        case 0x108:
            return 0x4BD5;
        case 0x10B:
            return 0x4BD8;
        case 0x105:
            return 0x4BDB;
        case 0x106:
            return 0x4BDE;
        case 0x10A:
            return 0x4BE1;
        case 0x109:
            return 0x4BE4;
        case 0x10D:
            return 0x4BE7;
        case 0x10C:
            return 0x4BEA;
        case 0x14D:
            return 0x4BED;
        case 0x15F:
            return 0x4BF0;
        case 0x14C:
            return 0x4BF3;
        case 0x15E:
            return 0x4BF6;
        case 0x161:
            return 0x4BF9;
        case 0x150:
            return 0x4BFC;
        case 0xB5:
            return 0x4BFF;
        case 0x5C:
            return 0x4C02;
        case 0x180:
            return 0x4C05;
        case 0x17E:
            return 0x4C08;
        case 0x17C:
            return 0x4C0B;
        case 0x17D:
            return 0x4C0E;
        case 0x17B:
            return 0x4C11;
        case 0x181:
            return 0x4C14;
        case 0x179:
            return 0x4C17;
        case 0xB7:
            return 0x4C1A;
        case 0x13F:
            return 0x4C1D;
        case 0x140:
            return 0x4C20;
        case 0x141:
            return 0x4C23;
        case 0x16:
            return 0x4C26;
        case 0x34:
            return 0x4C29;
        case 0x35:
            return 0x4C2C;
        case 0x36:
            return 0x4C2F;
        case 0x39:
            return 0x4C32;
        case 0x3A:
            return 0x4C35;
        case 0x3D:
            return 0x4C38;
        case 0x3E:
            return 0x4C3B;
        case 0x186:
            return 0x4C3E;
        case 0x47:
            return 0x4C41;
        case 0x3F:
        case 0x40:
            return 0x4C44;
        case 0x3C:
            return 0x4C47;
        case 0x45:
            return 0x4C4A;
        case 0x42:
            return 0x4C4D;
        case 0x43:
            return 0x4C50;
        case 0x44:
            return 0x4C53;
        case 0x46:
            return 0x4C56;
        case 0x38:
            return 0x4C59;
        case 0x37:
            return 0x4C5C;
        case 0x41:
            return 0x4C5F;
        case 0x182:
            return 0x4C62;
        case 0x183:
            return 0x4C65;
        case 0x184:
            return 0x4C68;
        case 0x185:
            return 0x4C6B;
        case 0x48:
            return 0x4C6E;
        case 0x4D:
            return 0x4C71;
        case 0x4B:
            return 0x4C74;
        case 0x49:
            return 0x4C77;
        case 0x189:
            return 0x4C7A;
        case 0x18B:
            return 0x4C7D;
        case 0x18A:
            return 0x4C80;
        case 0x19:
            return 0x4C83;
        case 0x14:
            return 0x4C86;
        case 0x187:
            return 0x4C89;
        case 0x3B:
            return 0x4C8C;
        case 0x17:
            return 0x4C8F;
        case 0x15:
            return 0x4C92;
        case 0x13:
            return 0x4C95;
        case 0x11:
            return 0x4C98;
        case 0x4E:
            return 0x4C9B;
        case 0x1A:
            return 0x4C9E;
        case 0x18:
            return 0x4CA1;
        case 0x4A:
            return 0x4CA4;
        case 0x4C:
            return 0x4CA7;
        case 0x4F:
            return 0x4CAA;
        case 0x50:
            return 0x4CAD;
        case 0x18D:
            return 0x4CB0;
        case 0x18E:
            return 0x4CB3;
        case 0x18F:
            return 0x4CB6;
        case 0xF:
            return 0x4CB9;
        case 0x1C:
            return 0x4CBC;
        case 0x1F:
            return 0x4CBF;
        case 0x20:
            return 0x4CC2;
        case 0xA1:
            return 0x4CC4;
        case 0xAC:
            return 0x4CC5;
        case 0xAF:
            return 0x4CC6;
        case 0x72:
            return 0x4CC7;
        case 0xAE:
            return 0x4CC8;
        case 0x73:
            return 0x4CC9;
        case 0x7D:
            return 0x4CCA;
        case 0x9B:
            return 0x4CCB;
        case 0xB2:
            return 0x4CCC;
        case 0xB0:
            return 0x4CCD;
        case 0xB1:
            return 0x4CCE;
        case 0x70:
            return 0x4CCF;
        case 0x5E:
            return 0x4CD0;
        case 0x60:
            return 0x4CD1;
        case 0x74:
            return 0x4CD2;
        case 0x9C:
            return 0x4CD3;
        case 0x91:
            return 0x4CD4;
        case 0x92:
            return 0x4CD5;
        case 0x8E:
            return 0x4CD6;
        case 0x67:
            return 0x4CD7;
        case 0xBB:
            return 0x4CD8;
        case 0x97:
            return 0x4CD9;
        case 0xBC:
            return 0x4CDA;
        case 0x149:
            return 0x4CDB;
        case 0x14A:
            return 0x4CDC;
        case 0x160:
            return 0x4CDD;
        case 0x7F:
            return 0x4CDE;
        case 0xC0:
            return 0x4CDF;
        case 0x81:
            return 0x4CE0;
        case 0x99:
            return 0x4CE1;
        case 0x69:
            return 0x4CE2;
        case 0x93:
            return 0x4CE3;
        case 0x164:
            return 0x4CE4;
        case 0x162:
            return 0x4CE5;
        case 0x163:
            return 0x4CE6;
        case 0x165:
            return 0x4CE7;
        case 0x7C:
            return 0x4CE8;
        case 0x8A:
            return 0x4CE9;
        case 0x8B:
            return 0x4CEA;
        case 0x8C:
            return 0x4CEB;
        case 0x8F:
            return 0x4CEC;
        case 0x8D:
            return 0x4CED;
        case 0x80:
            return 0x4CEE;
        case 0x89:
            return 0x4CEF;
        case 0x96:
            return 0x4CF0;
        case 0x83:
            return 0x4CF1;
        case 0x82:
            return 0x4CF2;
        case 0x7E:
            return 0x4CF3;
        case 0xAB:
            return 0x4CF4;
        case 0xA4:
            return 0x4CF5;
        case 0xA5:
            return 0x4CF6;
        case 0xA8:
            return 0x4CF7;
        case 0xA2:
            return 0x4CF8;
        case 0xA3:
            return 0x4CF9;
        case 0xA7:
            return 0x4CFA;
        case 0xA6:
            return 0x4CFB;
        case 0xAA:
            return 0x4CFC;
        case 0xA9:
            return 0x4CFD;
        case 0xBD:
            return 0x4CFE;
        case 0xBE:
            return 0x4CFF;
        case 0xBF:
            return 0x4D00;
        case 0x14B:
            return 0x4D01;
        case 0x71:
            return 0x4D02;
        case 0xB6:
            return 0x4D03;
        case 0xB8:
            return 0x4D04;
        case 0x6A:
            return 0x4D05;
        case 0x5F:
            return 0x4D06;
        case 0x62:
            return 0x4D07;
        case 0x5D:
            return 0x4D08;
        case 0xB4:
            return 0x4D09;
        case 0x94:
            return 0x4D0A;
        case 0x95:
            return 0x4D0B;
        case 0x75:
            return 0x4D0C;
        case 0x6B:
            return 0x4D0D;
        case 0x6D:
            return 0x4D0E;
        case 0x6C:
            return 0x4D0F;
        case 0x64:
            return 0x4D10;
        case 0x66:
            return 0x4D11;
        case 0x65:
            return 0x4D12;
        case 0x63:
            return 0x4D13;
        case 0x154:
            return 0x4D14;
        case 0x156:
            return 0x4D15;
        case 0x15A:
            return 0x4D16;
        case 0x15B:
            return 0x4D17;
        case 0x15C:
            return 0x4D18;
        case 0x15D:
            return 0x4D19;
        case 0x155:
            return 0x4D1A;
        case 0x14E:
            return 0x4D1B;
        case 0x14F:
            return 0x4D1C;
        case 0x157:
            return 0x4D1D;
        case 0x158:
            return 0x4D1E;
        case 0x152:
            return 0x4D1F;
        case 0x153:
            return 0x4D20;
        case 0x17F:
            return 0x4D20;
        case 0x17A:
            return 0x4D21;
        case 0x9A:
            return 0x4D22;
        case 0x6E:
            return 0x4D23;
        case 0x6F:
            return 0x4D24;
        case 0x53:
            return 0x4D25;
        case 0x56:
            return 0x4D26;
        case 0x52:
            return 0x4D27;
        case 0x59:
            return 0x4D28;
        case 0x51:
            return 0x4D29;
        case 0x5A:
            return 0x4D2A;
        case 0x54:
            return 0x4D2B;
        case 0x58:
            return 0x4D2C;
        case 0x55:
            return 0x4D2D;
        case 0x57:
            return 0x4D2E;
        case 0x78:
            return 0x4D2F;
        case 0x79:
            return 0x4D30;
        case 0xB9:
            return 0x4D31;
        case 0xBA:
            return 0x4D32;
        case 0xC1:
            return 0x4D33;
        case 0x9D:
            return 0x4D34;
        case 0x9E:
            return 0x4D35;
        case 0x86:
            return 0x4D36;
        case 0x84:
            return 0x4D37;
        case 0x85:
            return 0x4D38;
        case 0xA0:
            return 0x4D39;
        case 0x61:
            return 0x4D3A;
        case 0x9F:
            return 0x4D3B;
        case 0x90:
            return 0x4D3C;
        case 0x87:
            return 0x4D3D;
        case 0x77:
            return 0x4D3E;
        case 0x10E:
            return 0x4D3F;
        case 0x98:
            return 0x4D40;
        case 0x148:
            return 0x4D41;
        case 0x7B:
            return 0x4D42;
        case 0x68:
            return 0x4D43;
        case 0x5B:
            return 0x4D44;
        case 0x7A:
            return 0x4D45;
        }
        break;
    case 2:
        switch (item) {
        case 0xE3:
            return base + 0x12C;
        case 0xE4:
            return base + 0x2BC;
        case 0xE5:
            return base + 0x44C;
        case 0xE6:
            return base + 0x5DC;
        case 0xE7:
            return base + 0x76C;
        case 0xE8:
            return base + 0x8FC;
        case 0xE9:
            return base + 0xA8C;
        case 0xEA:
            return base + 0xC1C;
        case 0xEB:
            return base + 0xDAC;
        case 0xEC:
            return base + 0xF3C;
        case 0xED:
            return base + 0x10CC;
        case 0xEE:
            return base + 0x125C;
        case 0xEF:
            return base + 0x13EC;
        case 0xF0:
            return base + 0x157C;
        case 0xF1:
            return base + 0x170C;
        case 0xF2:
            return base + 0x189C;
        case 0xF4:
            return base + 0x1A2C;
        case 0xF5:
            return base + 0x1BBC;
        case 0xF6:
            return base + 0x1D4C;
        case 0xF3:
            return base + 0x1EDC;
        case 0xF7:
            return base + 0x2008;
        case 0xF8:
            return base + 0x2134;
        case 0xF9:
            return base + 0x2260;
        case 0xFA:
            return base + 0x238C;
        case 0xFB:
            return base + 0x24B8;
        case 0x172:
            return base + 0x25E4;
        case 0x173:
            return base + 0x2710;
        case 0x174:
            return base + 0x283C;
        case 0x176:
            return base + 0x2968;
        case 0x177:
            return base + 0x2A94;
        case 0x178:
            return base + 0x2BC0;
        case 0x16C:
            return base + 0x2CEC;
        case 0x16D:
            return base + 0x2E18;
        case 0x16E:
            return base + 0x2F44;
        case 0x16F:
            return base + 0x3070;
        case 0x170:
            return base + 0x319C;
        case 0x171:
            return base + 0x32C8;
        case 0x166:
            return base + 0x33F4;
        case 0x167:
            return base + 0x3520;
        case 0x168:
            return base + 0x364C;
        case 0x169:
            return base + 0x3778;
        case 0x16A:
            return base + 0x38A4;
        case 0x16B:
            return base + 0x39D0;
        case 0xFC:
            return base + 0x3AFC;
        case 0xFD:
            return base + 0x3C28;
        case 0xFE:
            return base + 0x3D54;
        case 0x102:
            return base + 0x3E80;
        case 0x103:
            return base + 0x3FAC;
        case 0x104:
            return base + 0x40D8;
        case 0xFF:
            return base + 0x4204;
        case 0x100:
            return base + 0x4330;
        case 0x101:
            return base + 0x445C;
        case 0x2E:
            return base + 0x4588;
        case 0x2F:
            return base + 0x46B4;
        case 0x30:
            return base + 0x47E0;
        case 0x2B:
            return base + 0x490C;
        case 0x2C:
            return base + 0x4A38;
        case 0x2D:
            return base + 0x4B64;
        case 0x175:
            return 0x4BCA;
        case 0x10F:
            return 0x4BCD;
        case 0x110:
            return 0x4BD0;
        case 0x107:
            return 0x4BD3;
        case 0x108:
            return 0x4BD6;
        case 0x10B:
            return 0x4BD9;
        case 0x105:
            return 0x4BDC;
        case 0x106:
            return 0x4BDF;
        case 0x10A:
            return 0x4BE2;
        case 0x109:
            return 0x4BE5;
        case 0x10D:
            return 0x4BE8;
        case 0x10C:
            return 0x4BEB;
        case 0x14D:
            return 0x4BEE;
        case 0x15F:
            return 0x4BF1;
        case 0x14C:
            return 0x4BF4;
        case 0x15E:
            return 0x4BF7;
        case 0x161:
            return 0x4BFA;
        case 0x150:
            return 0x4BFD;
        case 0xB5:
            return 0x4C00;
        case 0x5C:
            return 0x4C03;
        case 0x180:
            return 0x4C06;
        case 0x17E:
            return 0x4C09;
        case 0x17C:
            return 0x4C0C;
        case 0x17D:
            return 0x4C0F;
        case 0x17B:
            return 0x4C12;
        case 0x181:
            return 0x4C15;
        case 0x179:
            return 0x4C18;
        case 0xB7:
            return 0x4C1B;
        case 0x13F:
            return 0x4C1E;
        case 0x140:
            return 0x4C21;
        case 0x141:
            return 0x4C24;
        case 0x16:
            return 0x4C27;
        case 0x34:
            return 0x4C2A;
        case 0x35:
            return 0x4C2D;
        case 0x36:
            return 0x4C30;
        case 0x39:
            return 0x4C33;
        case 0x3A:
            return 0x4C36;
        case 0x3D:
            return 0x4C39;
        case 0x3E:
            return 0x4C3C;
        case 0x186:
            return 0x4C3F;
        case 0x47:
            return 0x4C42;
        case 0x3F:
        case 0x40:
            return 0x4C45;
        case 0x3C:
            return 0x4C48;
        case 0x45:
            return 0x4C4B;
        case 0x42:
            return 0x4C4E;
        case 0x43:
            return 0x4C51;
        case 0x44:
            return 0x4C54;
        case 0x46:
            return 0x4C57;
        case 0x38:
            return 0x4C5A;
        case 0x37:
            return 0x4C5D;
        case 0x41:
            return 0x4C60;
        case 0x182:
            return 0x4C63;
        case 0x183:
            return 0x4C66;
        case 0x184:
            return 0x4C69;
        case 0x185:
            return 0x4C6C;
        case 0x48:
            return 0x4C6F;
        case 0x4D:
            return 0x4C72;
        case 0x4B:
            return 0x4C75;
        case 0x49:
            return 0x4C78;
        case 0x189:
            return 0x4C7B;
        case 0x18B:
            return 0x4C7E;
        case 0x18A:
            return 0x4C81;
        case 0x19:
            return 0x4C84;
        case 0x14:
            return 0x4C87;
        case 0x187:
            return 0x4C8A;
        case 0x3B:
            return 0x4C8D;
        case 0x17:
            return 0x4C90;
        case 0x15:
            return 0x4C93;
        case 0x13:
            return 0x4C96;
        case 0x11:
            return 0x4C99;
        case 0x4E:
            return 0x4C9C;
        case 0x1A:
            return 0x4C9F;
        case 0x18:
            return 0x4CA2;
        case 0x4A:
            return 0x4CA5;
        case 0x4C:
            return 0x4CA8;
        case 0x4F:
            return 0x4CAB;
        case 0x50:
            return 0x4CAE;
        case 0x18D:
            return 0x4CB1;
        case 0x18E:
            return 0x4CB4;
        case 0x18F:
            return 0x4CB7;
        case 0xF:
            return 0x4CBA;
        case 0x1C:
            return 0x4CBD;
        case 0x1F:
            return 0x4CC0;
        case 0x20:
            return 0x4CC3;
        }
        break;
    }
    return -1;
}

// 0x0209c46c
int Shipment_GetCounterIndex(int item) {
    switch (item) {
    case 0xE3:
    case 0x111:
        return 0x0;
    case 0xE4:
    case 0x112:
        return 0x1;
    case 0xE5:
    case 0x113:
        return 0x2;
    case 0xE6:
    case 0x114:
        return 0x3;
    case 0xE7:
    case 0x115:
        return 0x4;
    case 0xE8:
    case 0x116:
        return 0x5;
    case 0xE9:
    case 0x117:
        return 0x6;
    case 0xEA:
    case 0x118:
        return 0x7;
    case 0xEB:
    case 0x119:
        return 0x8;
    case 0xEC:
    case 0x11A:
        return 0x9;
    case 0xED:
    case 0x11B:
        return 0xA;
    case 0xEE:
    case 0x11C:
        return 0xB;
    case 0xEF:
    case 0x11D:
        return 0xC;
    case 0xF0:
    case 0x11E:
        return 0xD;
    case 0xF1:
    case 0x11F:
        return 0xE;
    case 0xF2:
    case 0x120:
        return 0xF;
    case 0xF4:
    case 0x122:
        return 0x10;
    case 0xF5:
    case 0x123:
        return 0x11;
    case 0xF6:
    case 0x124:
        return 0x12;
    case 0xF3:
    case 0x121:
        return 0x13;
    case 0xF7:
        return 0x14;
    case 0xF8:
        return 0x15;
    case 0xF9:
        return 0x16;
    case 0xFA:
        return 0x17;
    case 0xFB:
        return 0x18;
    case 0x172:
        return 0x19;
    case 0x173:
        return 0x1A;
    case 0x174:
        return 0x1B;
    case 0x176:
        return 0x1C;
    case 0x177:
        return 0x1D;
    case 0x178:
        return 0x1E;
    case 0x16C:
        return 0x1F;
    case 0x16D:
        return 0x20;
    case 0x16E:
        return 0x21;
    case 0x16F:
        return 0x22;
    case 0x170:
        return 0x23;
    case 0x171:
        return 0x24;
    case 0x166:
        return 0x25;
    case 0x167:
        return 0x26;
    case 0x168:
        return 0x27;
    case 0x169:
        return 0x28;
    case 0x16A:
        return 0x29;
    case 0x16B:
        return 0x2A;
    case 0xFC:
        return 0x2B;
    case 0xFD:
        return 0x2C;
    case 0xFE:
        return 0x2D;
    case 0x102:
        return 0x2E;
    case 0x103:
        return 0x2F;
    case 0x104:
        return 0x30;
    case 0xFF:
        return 0x31;
    case 0x100:
        return 0x32;
    case 0x101:
        return 0x33;
    case 0x2E:
        return 0x34;
    case 0x2F:
        return 0x35;
    case 0x30:
        return 0x36;
    case 0x2B:
        return 0x37;
    case 0x2C:
        return 0x38;
    case 0x2D:
        return 0x39;
    case 0x175:
        return 0x3A;
    case 0x10F:
        return 0x3B;
    case 0x110:
        return 0x3C;
    case 0x107:
        return 0x3D;
    case 0x108:
        return 0x3E;
    case 0x10B:
        return 0x3F;
    case 0x105:
        return 0x40;
    case 0x106:
        return 0x41;
    case 0x10A:
        return 0x42;
    case 0x109:
        return 0x43;
    case 0x10D:
        return 0x44;
    case 0x10C:
        return 0x45;
    case 0x14D:
        return 0x46;
    case 0x15F:
        return 0x47;
    case 0x14C:
        return 0x48;
    case 0x15E:
        return 0x49;
    case 0x161:
        return 0x4A;
    case 0x150:
        return 0x4B;
    case 0xB5:
        return 0x4C;
    case 0x5C:
        return 0x4D;
    case 0x180:
        return 0x4E;
    case 0x17E:
        return 0x4F;
    case 0x17C:
        return 0x50;
    case 0x17D:
        return 0x51;
    case 0x17B:
        return 0x52;
    case 0x181:
        return 0x53;
    case 0x179:
        return 0x54;
    case 0xB7:
        return 0x55;
    case 0x13F:
        return 0x56;
    case 0x140:
        return 0x57;
    case 0x141:
        return 0x58;
    case 0x16:
        return 0x59;
    case 0x34:
        return 0x5A;
    case 0x35:
        return 0x5B;
    case 0x36:
        return 0x5C;
    case 0x39:
        return 0x5D;
    case 0x3A:
        return 0x5E;
    case 0x3D:
        return 0x5F;
    case 0x3E:
        return 0x60;
    case 0x186:
        return 0x61;
    case 0x47:
        return 0x62;
    case 0x3F:
    case 0x40:
        return 0x63;
    case 0x3C:
        return 0x64;
    case 0x45:
        return 0x65;
    case 0x42:
        return 0x66;
    case 0x43:
        return 0x67;
    case 0x44:
        return 0x68;
    case 0x46:
        return 0x69;
    case 0x38:
        return 0x6A;
    case 0x37:
        return 0x6B;
    case 0x41:
        return 0x6C;
    case 0x182:
        return 0x6D;
    case 0x183:
        return 0x6E;
    case 0x184:
        return 0x6F;
    case 0x185:
        return 0x70;
    case 0x48:
        return 0x71;
    case 0x4D:
        return 0x72;
    case 0x4B:
        return 0x73;
    case 0x49:
        return 0x74;
    case 0x189:
        return 0x75;
    case 0x18B:
        return 0x76;
    case 0x18A:
        return 0x77;
    case 0x19:
        return 0x78;
    case 0x14:
        return 0x79;
    case 0x187:
        return 0x7A;
    case 0x3B:
        return 0x7B;
    case 0x17:
        return 0x7C;
    case 0x15:
        return 0x7D;
    case 0x13:
        return 0x7E;
    case 0x11:
        return 0x7F;
    case 0x4E:
        return 0x80;
    case 0x1A:
        return 0x81;
    case 0x10:
        return 0x82;
    case 0x18:
        return 0x83;
    case 0x4A:
        return 0x84;
    case 0x4C:
        return 0x85;
    case 0x4F:
        return 0x86;
    case 0x50:
        return 0x87;
    case 0x18D:
        return 0x88;
    case 0x18E:
        return 0x89;
    case 0x18F:
        return 0x8A;
    case 0xF:
        return 0x8B;
    case 0x1C:
        return 0x8C;
    case 0x1F:
        return 0x8D;
    case 0x20:
        return 0x8E;
    case 0xA1:
        return 0x8F;
    case 0xAC:
        return 0x90;
    case 0xAF:
        return 0x91;
    case 0x72:
        return 0x92;
    case 0xAE:
        return 0x93;
    case 0x73:
        return 0x94;
    case 0x7D:
        return 0x95;
    case 0x9B:
        return 0x96;
    case 0xB2:
        return 0x97;
    case 0xB0:
        return 0x98;
    case 0xB1:
        return 0x99;
    case 0x70:
        return 0x9A;
    case 0x5E:
        return 0x9B;
    case 0x60:
        return 0x9C;
    case 0x74:
        return 0x9D;
    case 0x9C:
        return 0x9E;
    case 0x91:
        return 0x9F;
    case 0x92:
        return 0xA0;
    case 0x8E:
        return 0xA1;
    case 0x67:
        return 0xA2;
    case 0xBB:
        return 0xA3;
    case 0x97:
        return 0xA4;
    case 0xBC:
        return 0xA5;
    case 0x149:
        return 0xA6;
    case 0x14A:
        return 0xA7;
    case 0x160:
        return 0xA8;
    case 0x7F:
        return 0xA9;
    case 0xC0:
        return 0xAA;
    case 0x81:
        return 0xAB;
    case 0x99:
        return 0xAC;
    case 0x69:
        return 0xAD;
    case 0x93:
        return 0xAE;
    case 0x164:
        return 0xAF;
    case 0x162:
        return 0xB0;
    case 0x163:
        return 0xB1;
    case 0x165:
        return 0xB2;
    case 0x7C:
        return 0xB3;
    case 0x8A:
        return 0xB4;
    case 0x8B:
        return 0xB5;
    case 0x8C:
        return 0xB6;
    case 0x8F:
        return 0xB7;
    case 0x8D:
        return 0xB8;
    case 0x80:
        return 0xB9;
    case 0x89:
        return 0xBA;
    case 0x96:
        return 0xBB;
    case 0x83:
        return 0xBC;
    case 0x82:
        return 0xBD;
    case 0x7E:
        return 0xBE;
    case 0xAB:
        return 0xBF;
    case 0xA4:
        return 0xC0;
    case 0xA5:
        return 0xC1;
    case 0xA8:
        return 0xC2;
    case 0xA2:
        return 0xC3;
    case 0xA3:
        return 0xC4;
    case 0xA7:
        return 0xC5;
    case 0xA6:
        return 0xC6;
    case 0xAA:
        return 0xC7;
    case 0xA9:
        return 0xC8;
    case 0xBD:
        return 0xC9;
    case 0xBE:
        return 0xCA;
    case 0xBF:
        return 0xCB;
    case 0x14B:
        return 0xCC;
    case 0x71:
        return 0xCD;
    case 0xB6:
        return 0xCE;
    case 0xB8:
        return 0xCF;
    case 0x6A:
        return 0xD0;
    case 0x5F:
        return 0xD1;
    case 0x62:
        return 0xD2;
    case 0x5D:
        return 0xD3;
    case 0xB4:
        return 0xD4;
    case 0x94:
        return 0xD5;
    case 0x95:
        return 0xD6;
    case 0x75:
        return 0xD7;
    case 0x6B:
        return 0xD8;
    case 0x6D:
        return 0xD9;
    case 0x6C:
        return 0xDA;
    case 0x64:
        return 0xDB;
    case 0x66:
        return 0xDC;
    case 0x65:
        return 0xDD;
    case 0x63:
        return 0xDE;
    case 0x154:
        return 0xDF;
    case 0x156:
        return 0xE0;
    case 0x15A:
        return 0xE1;
    case 0x15B:
        return 0xE2;
    case 0x15C:
        return 0xE3;
    case 0x15D:
        return 0xE4;
    case 0x155:
        return 0xE5;
    case 0x14E:
        return 0xE6;
    case 0x14F:
        return 0xE7;
    case 0x157:
        return 0xE8;
    case 0x158:
        return 0xE9;
    case 0x152:
        return 0xEA;
    case 0x153:
        return 0xEB;
    case 0x17F:
        return 0xEC;
    case 0x17A:
        return 0xED;
    case 0x9A:
        return 0xEE;
    case 0x6E:
        return 0xEF;
    case 0x6F:
        return 0xF0;
    case 0x53:
        return 0xF1;
    case 0x56:
        return 0xF2;
    case 0x52:
        return 0xF3;
    case 0x59:
        return 0xF4;
    case 0x51:
        return 0xF5;
    case 0x5A:
        return 0xF6;
    case 0x54:
        return 0xF7;
    case 0x58:
        return 0xF8;
    case 0x55:
        return 0xF9;
    case 0x57:
        return 0xFA;
    case 0x78:
        return 0xFB;
    case 0x79:
        return 0xFC;
    case 0xB9:
        return 0xFD;
    case 0xBA:
        return 0xFE;
    case 0xC1:
        return 0xFF;
    case 0x9D:
        return 0x100;
    case 0x9E:
        return 0x101;
    case 0x86:
        return 0x102;
    case 0x84:
        return 0x103;
    case 0x85:
        return 0x104;
    case 0xA0:
        return 0x105;
    case 0x61:
        return 0x106;
    case 0x9F:
        return 0x107;
    case 0x90:
        return 0x108;
    case 0x87:
        return 0x109;
    case 0x77:
        return 0x10A;
    case 0x10E:
        return 0x10B;
    case 0x98:
        return 0x10C;
    case 0x148:
        return 0x10D;
    case 0x7B:
        return 0x10E;
    case 0x68:
        return 0x10F;
    case 0x5B:
        return 0x110;
    case 0x7A:
        return 0x111;
    }
    return -1;
}

// 0x0209d34c
bool Shipment_IsRecorded(int category, int item, int base) {
    int index = Shipment_GetRecordBit(category, item, base);
    if (index != -1) {
        BitRef ref;
        _ZN6BitRefC1EP8BitArrayj(&ref, &g_GameData->sub6220.bits, index);
        bool value = ref;
        ref.Destroy();
        return value;
    }
    return false;
}

// 0x0209d3ec
/* BitRef complete-object destructor (written out: BitRef is modelled with an explicit vptr). */
extern "C" BitRef *_ZN6BitRefD1Ev(BitRef *self) {
    self->Destroy();
    return self;
}

// 0x0209d448
extern "C" void _ZN6BitRefC1EP8BitArrayj(BitRef *ref, IBitArray *array, u32 index) {
    const IBitArray *a = array;
    u32 w = a->Data()[index >> 5];
    ref->vtable = vtbl_BitRef;
    ref->array = array;
    ref->index = index;
    ref->value = (w & (1 << (index & 31))) != 0;
}

// 0x0209d498
void Shipment_Record(int category, int item, int base, u32 amount) {
    int counter = Shipment_GetCounterIndex(item);
    if (counter == -1) {
        return;
    }
    Shipment_AddCount(counter, amount);
    int index = Shipment_GetRecordBit(category, item, base);
    if (index == -1) {
        return;
    }
    BitRef ref;
    _ZN6BitRefC1EP8BitArrayj(&ref, &g_GameData->sub6220.bits, index);
    ref = true;
    ref.Destroy();
}

// 0x0209d578
bool Collection_HasFlag(u32 index) {
    BitRef ref;
    _ZN6BitRefC1EP8BitArrayj(&ref, &g_GameData->sub6220.bits2, index);
    bool value = ref;
    ref.Destroy();
    return value;
}

// 0x0209d5fc
void Collection_SetFlag(u32 index) {
    BitRef ref;
    _ZN6BitRefC1EP8BitArrayj(&ref, &g_GameData->sub6220.bits2, index);
    ref = true;
    ref.Destroy();
}

// 0x0209d67c
/* BitRef deleting destructor. */
extern "C" BitRef *_ZN6BitRefD0Ev(BitRef *self) {
    self->Destroy();
    operator delete(self);
    return self;
}

// 0x0209d6e0
int Entity_ToCharIndex(int entity) {
    switch (entity) {
    case 0x2:
        return 0x0;
    case 0x3:
        return 0x1;
    case 0x4:
        return 0x2;
    case 0x5:
        return 0x3;
    case 0x6:
        return 0x4;
    case 0x7:
        return 0x5;
    case 0x8:
        return 0x6;
    case 0x9:
        return 0x7;
    case 0xA:
        return 0x8;
    case 0xB:
        return 0x9;
    case 0xC:
        return 0xa;
    case 0xD:
        return 0xb;
    case 0xE:
        return 0xc;
    case 0xF:
        return 0xd;
    case 0x10:
        return 0xe;
    case 0x11:
        return 0xf;
    case 0x12:
        return 0x10;
    case 0x13:
        return 0x11;
    case 0x14:
        return 0x12;
    case 0x15:
        return 0x13;
    case 0x16:
        return 0x14;
    case 0x17:
        return 0x15;
    case 0x18:
        return 0x16;
    case 0x19:
        return 0x17;
    case 0x1A:
        return 0x18;
    case 0x1B:
        return 0x19;
    case 0x1C:
        return 0x1a;
    case 0x1D:
        return 0x1b;
    case 0x1E:
        return 0x1c;
    case 0x1F:
        return 0x1d;
    case 0x20:
        return 0x1e;
    case 0x21:
        return 0x1f;
    case 0x22:
        return 0x20;
    case 0x23:
        return 0x21;
    case 0x24:
        return 0x22;
    case 0x25:
        return 0x23;
    case 0x26:
        return 0x24;
    case 0x27:
        return 0x25;
    case 0x28:
        return 0x26;
    case 0x29:
        return 0x27;
    case 0x2A:
        return 0x28;
    case 0x2B:
        return 0x29;
    case 0x2C:
        return 0x2a;
    case 0x2D:
        return 0x2b;
    case 0x2E:
        return 0x2c;
    case 0x2F:
        return 0x2d;
    case 0x30:
        return 0x2e;
    case 0x31:
        return 0x2f;
    case 0x32:
        return 0x30;
    case 0x33:
        return 0x31;
    case 0x53:
        return 0x32;
    case 0x54:
        return 0x33;
    case 0x55:
        return 0x34;
    case 0x56:
        return 0x35;
    case 0x57:
        return 0x36;
    case 0x58:
        return 0x37;
    case 0x59:
        return 0x38;
    case 0x5A:
        return 0x39;
    case 0x5B:
        return 0x3a;
    case 0x5C:
        return 0x3b;
    case 0x5D:
        return 0x3c;
    case 0x5E:
        return 0x3d;
    case 0x5F:
        return 0x3e;
    case 0x60:
        return 0x3f;
    case 0x61:
        return 0x40;
    case 0x62:
        return 0x41;
    case 0x63:
        return 0x42;
    case 0x64:
        return 0x43;
    case 0x65:
        return 0x44;
    case 0x66:
        return 0x45;
    case 0x67:
        return 0x46;
    case 0x68:
        return 0x47;
    case 0x69:
        return 0x48;
    case 0x6A:
        return 0x49;
    case 0x6B:
        return 0x4a;
    case 0x6C:
        return 0x4b;
    case 0x6D:
        return 0x4c;
    case 0x6E:
        return 0x4d;
    case 0x6F:
        return 0x4e;
    case 0x70:
        return 0x4f;
    case 0x71:
        return 0x50;
    case 0x72:
        return 0x51;
    case 0x73:
        return 0x52;
    case 0x74:
        return 0x53;
    case 0x75:
        return 0x54;
    case 0x76:
        return 0x55;
    case 0x77:
        return 0x56;
    case 0x78:
        return 0x57;
    case 0x79:
        return 0x58;
    case 0x7A:
        return 0x59;
    case 0x7B:
        return 0x5a;
    case 0x7C:
        return 0x5b;
    case 0x7D:
        return 0x5c;
    case 0x7E:
        return 0x5d;
    case 0x7F:
        return 0x5e;
    case 0x80:
        return 0x5f;
    case 0x81:
        return 0x60;
    case 0x82:
        return 0x61;
    case 0x83:
        return 0x62;
    case 0x84:
        return 0x63;
    case 0x85:
        return 0x64;
    case 0x86:
        return 0x65;
    case 0x87:
        return 0x66;
    case 0x88:
        return 0x67;
    case 0x89:
        return 0x68;
    case 0x8A:
        return 0x69;
    case 0x8B:
        return 0x6a;
    case 0x8C:
        return 0x6b;
    case 0x8D:
        return 0x6c;
    case 0x8E:
        return 0x6d;
    case 0x8F:
        return 0x6e;
    case 0x90:
        return 0x6f;
    case 0x91:
        return 0x70;
    case 0x92:
        return 0x71;
    case 0x93:
        return 0x72;
    case 0x94:
        return 0x73;
    case 0x95:
        return 0x74;
    case 0x96:
        return 0x75;
    case 0x97:
        return 0x76;
    case 0x98:
        return 0x77;
    case 0x99:
        return 0x78;
    case 0x9A:
        return 0x79;
    case 0x9B:
        return 0x7a;
    case 0x9C:
        return 0x7b;
    case 0x9D:
        return 0x7c;
    case 0x9E:
        return 0x7d;
    case 0x9F:
        return 0x7e;
    case 0xA0:
        return 0x7f;
    case 0xA1:
        return 0x80;
    case 0xA2:
        return 0x81;
    case 0xA3:
        return 0x82;
    case 0xA4:
        return 0x83;
    case 0xA5:
        return 0x84;
    case 0xA6:
        return 0x85;
    case 0xAE:
        return 0x86;
    }
    return -1;
}

// 0x0209dde8
u8 Entity_GetBirthday(int entity) {
    GameData *gd = g_GameData;
    switch (entity) {
    case 0:
        return gd->playerBirthday;
    case 1:
        return DayOfYear(gd->npc[entity - 1].date);
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
        return DayOfYear(gd->animals[entity - 0x37].birthDay);
    }
    int index = Entity_ToCharIndex(entity);
    if (index != -1) {
        return s_CharBirthdays[index];
    }
    return 0xFF;
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void DayStamp_Dtor(void);
void DayStamp_DeletingDtor(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void _ZN6BitRefD1Ev(void);
void _ZN6BitRefD0Ev(void);
#pragma explicit_zero_data on
extern const CharTable<136> s_CharBirthdays = { "\x05\"S\x01R\x1c" "E\x13\\,W\ni9\x17(\x08\x0b" "b\x1b:u\x02*<ddX/Z'!? .J\x0fm3#VN_\x07" "6=\0"
        ";sve3)\x19'\x0eK\x04/\\@BQl#6Ma\x02]=E4o\x1d\x16\x06Whm0d\x1a" "8\"<&b\x12" "7t\x1bS-\x08?Hj p\x17`Ic\x03" "2:T[kL\x13ZO\x0b" "9_CUufn\x1f\x0c\t\x10\x14%+>FXR^A" };
void *data_02188bb4[] = {
    (void *)0xffff0000, NULL, NULL,
    NULL, (void *)DayStamp_Dtor, (void *)DayStamp_DeletingDtor,
    NULL, NULL, (void *)_ZN2vt15PureVirtualBaseD1Ev,
    (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL, NULL,
    NULL, NULL,
};
void *vtbl_BitRef[] = {
    (void *)_ZN6BitRefD1Ev, (void *)_ZN6BitRefD0Ev,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
