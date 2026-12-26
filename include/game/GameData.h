#ifndef GAME_GAMEDATA_H
#define GAME_GAMEDATA_H

#include "types.h"
#include "game/Containers.h"
#include "game/SpriteStatus.h"

class SaveStream;

/* Offset checks: a negative array size fails to compile if a field moves. */
#define GD_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

/*
 * Player-given names (GameData+0x15F4): slot = Entity_GetNameSlot(entity) (0x020BA5CC):
 * 0 entity 0x113, 1 player, 2 entity 0x114, 3 child, 4 entity 0x34, 5..34 entities 0x35..0x52.
 */
struct EntityNames {
    char names[38][16];      /* 0x000: NUL-terminated, at most 15 chars */
    char texts[4][32];       /* 0x260: at most 31 chars (TextSlot_Get) */
};

/* GameData+0x0FD0 (0xC bytes) */
struct UnkFD0 {
    u32 unk0;                /* 0x0 (+0xFD0) */
    u32 pendingIncome;                /* 0x4 (+0xFD4): money paid out by Money_PayPendingIncome (x unk8, max 1e9) */
    u8 incomeMultiplier;                 /* 0x8 (+0xFD8): multiplier */
    u8 unk9[3];              /* 0x9 */
};

/* Per-NPC relationship record, entity 1..0x33 at GameData::npc[entity - 1] (0x28 bytes). */
struct NpcRec {
    u8 friendship;           /* 0x00: 0..255 */
    u8 flag0 : 1;            /* 0x01 bit 0: talked to today (HumanNpc_DailyUpdate clears it) */
    u8 flag1 : 1;            /* 0x01 bit 1: given something today (cleared there too) */
    u8 flag2 : 1;            /* 0x01 bit 2: the player has met the villager (never cleared) */
    u8 counter : 5;          /* 0x01 bits 3-7: days without a talk or gift */
    u16 dailyFlag : 1;       /* 0x02 bit 0: cleared for all NPCs by Npc_ClearAllDailyFlags */
    u16 value2 : 6;          /* 0x02 bits 1-6 */
    u16 childVariant : 3;          /* 0x02 bits 7-9 (child record: Child_SetVariant) */
    u16 unk2_10 : 6;         /* 0x02 bits 10-15 */
    u16 affection;           /* 0x04: love points 0..65535 (bachelorettes) */
    u16 date;                /* 0x06: day count (child: birth day, spouse: Spouse_GetDate) */
    void *scheduleTable;     /* 0x08: current schedule-variant table */
    u16 scheduleVariant;     /* 0x0C */
    u8 routePos;             /* 0x0E */
    u8 routeLen;             /* 0x0F */
    u8 unk10[0x18];          /* 0x10 */
};

/*
 * Farm animal record, entity 0x37..0x52 at GameData::animals[entity - 0x37] (0x18 bytes).
 * Read and written through the per-kind accessor classes of src/animal_0209e580.cpp.
 */
struct AnimalRec {
    u32 kind : 3;            /* 0x00 bits 0-2: 0 = empty, 1..4 (selects the accessor class) */
    u32 growthDays : 5;          /* 0x00 bits 3-7: 0..31 (Animal_IncGrowthDays counts up) */
    u32 unk0_8 : 3;          /* 0x00 bits 8-10 */
    u32 unk0_11 : 10;        /* 0x00 bits 11-20: 0..1000 */
    u32 unk0_21 : 10;        /* 0x00 bits 21-30: 0..1000 (raised by the console game D, ConsoleGameD_UpdateResult) */
    u32 unk0_31 : 1;         /* 0x00 bit 31 */
    u16 unk4_0 : 3;          /* 0x04 bits 0-2 */
    u16 unk4_3 : 3;          /* 0x04 bits 3-5: 0..6 */
    u16 unk4_6 : 3;          /* 0x04 bits 6-8: 0..4 */
    u16 productVariant : 7;          /* 0x04 bits 9-15: variant of the product items (Animal_CowGetMilk) */
    u8 unk6_0 : 1;           /* 0x06 bit 0 */
    u8 unk6_1 : 1;           /* 0x06 bit 1 */
    u8 unk6_2 : 6;           /* 0x06 bits 2-7 */
    u8 listStats[4];              /* 0x07: 0..255 (Animal_GetListStat / Animal_SetListStat) */
    u8 unkB_0 : 1;           /* 0x0B bit 0 */
    u8 unkB_1 : 1;           /* 0x0B bit 1 */
    u8 unkB_2 : 6;
    u16 birthDay;            /* 0x0C: day count (Entity_GetBirthday) */
    u16 unkE;                /* 0x0E */
    union {
        struct {             /* kinds 1 and 2 */
            u8 flag0 : 1;    /* 0x10 bit 0 */
            u8 flag1 : 1;    /* 0x10 bit 1 */
            u8 flag2 : 1;    /* 0x10 bit 2 */
            u8 value : 5;    /* 0x10 bits 3-7: 0..21 */
            union {
                struct {     /* kind 1 */
                    u8 unk0 : 2;    /* 0x11 bits 0-1 */
                    u8 flag2 : 1;   /* 0x11 bit 2 */
                    u8 unk3 : 5;
                } k1;
                struct {     /* kind 2 */
                    u8 mask : 6;    /* 0x11 bits 0-5 (drawn by the console games, Console_ApplyColourMask) */
                    u8 unk6 : 2;
                } k2;
            };
            struct {         /* 0x12..0x14 (kind 2): a 3-bit counter per bit of k2.mask */
                u8 lo : 3;
                u8 hi : 3;
                u8 pad : 2;
            } counters[3];
            u8 unk15[3];
        } a;
        struct {             /* kinds 3 and 4 */
            u16 flag0 : 1;   /* 0x10 bit 0 */
            u16 flag1 : 1;   /* 0x10 bit 1 */
            u16 flag2 : 1;   /* 0x10 bit 2 */
            u16 unk0_3 : 13;
            s16 values[3];   /* 0x12 */
        } b;
    };
};

/* Money log entry (Unk6220::moneyLog); amounts are clamped to MONEY_MAX. */
struct MoneyLogEntry {
    u32 income;              /* 0x0 */
    u32 expense;             /* 0x4 */
};

#define MONEY_LOG_DAYS 30      /* moneyLog[0..29]: one entry per day of the current season */
#define MONEY_LOG_TOTAL 0x24   /* pseudo day index: sum of the 30 day entries */
#define MONEY_MAX 1000000000

/*
 * Script-visible game variables (GameData+0x72C0). A variable id is classified by
 * GameVar_GetType (0 = bit, 1 = u8, 2 = s16, 3 = u32, -1 = none) and mapped to an index by
 * GameVar_GetIndex; read with GameVar_Get, written with GameVar_Set.
 */
struct GameVars {
    BitArray<1296> flags;    /* 0x000 (GameData+0x72C0): event flags, GetEventFlag 0x020A0CEC */
    BitArray<104> bits;      /* 0x0A8 (+0x7368): bit variables */
    Array<u8, 48> u8s;       /* 0x0BC (+0x737C) */
    Array<u32, 4> u32s;      /* 0x0F0 (+0x73B0) */
    Array<s16, 44> s16s;     /* 0x104 (+0x73C4) */
};

/* Reset values of the GameVars arrays (s_GameVarDefaults; probably separate static constants). */
struct GameVarDefaults {
    u8 u8Default;            /* 0x0: 0 */
    u8 pad1;
    s16 s16Default;          /* 0x2: -1 */
    u32 unk4;                /* 0x4: 0x33 */
    u32 unk8;                /* 0x8: 1 */
    u32 u32Default;          /* 0xC: 0 */
};

/*
 * Per-id records at GameData+0x7488 (purpose unknown; ids 0..0x39 are mapped to the arrays by
 * FishRecord_BestIndex / FishRecord_CountIndex / FishRecord_FlagIndex / FishRecord_AreaBitIndex, updated by FishRecord_Add).
 */
struct GameRecords {
    u8 best[0x30];           /* 0x000 (+0x7488): maximum value seen, ids 0..0x2C */
    u32 count[0x33];         /* 0x030 (+0x74B8): counters capped at 1e9, ids 0..0x32 */
    BitArray<7> flags;       /* 0x0FC (+0x7584): ids 0x33..0x39 */
    BitArray<45> slotFlags[3]; /* 0x104 (+0x758C): ids 0..0x2C per slot */
};

/*
 * GameData+0x6220..0x72C0 (sub-object: the constructor addresses it through one base):
 * money log and its records (MoneyLog_SetDay), per-item counters, collection bits.
 */
struct Unk6220 {
    u16 bestDayIncomeDate;      /* 0x000 (+0x6220): day count of moneyLog[30].income; 1 at construction */
    u16 bestSeasonIncomeDate;   /* 0x002 (+0x6222): day count of moneyLog[31].income */
    u16 bestDayExpenseDate;     /* 0x004 (+0x6224): day count of moneyLog[30].expense */
    u16 bestSeasonExpenseDate;  /* 0x006 (+0x6226): day count of moneyLog[31].expense */
    MoneyLogEntry moneyLog[36]; /* 0x008 (+0x6228): [0..29] days of the season, [30] best day,
                                   [31] best season, [32..34] totals of the last three seasons */
    u32 counters[0x112];     /* 0x128 (+0x6348): per item (index Shipment_GetCounterIndex), capped at MONEY_MAX */
    BitArray<19782> bits;    /* 0x570 (+0x6790): shipped-item record bits, indexed by Shipment_GetRecordBit(category, item, base) */
    BitArray<3040> bits2;    /* 0xF20 (+0x7140) */
};

/* GameData+0x7420..0x7440 (saved as one range) */
struct Unk7420 {
    union {
        u16 unk0;            /* 0x00 (+0x7420) */
        struct {
            u16 rucksackLevel : 2; /* 0..2: rucksack size 18/36/54 (Rucksack_GetLevel) */
            u16 tool7Level : 7;  /* 0..99: Tool7Level_Get / Tool7Level_Add / Tool7Level_Set */
            u16 tool6Level : 7;  /* 0..99: Tool6Level_Get / Tool6Level_Add / Tool6Level_Set */
        } bits0;
    };
    u8 unk2;                 /* 0x02 (+0x7422) */
    u8 unk3;                 /* 0x03 (+0x7423) */
    u8 unk4;                 /* 0x04 (+0x7424) */
    u8 unk5[3];              /* 0x05 */
    union {
        u32 unk8;            /* 0x08 (+0x7428) */
        struct {             /* six 3-bit values 0..7 (ToolLevel_Get / ToolLevel_Set) */
            u32 f0 : 3;
            u32 f1 : 3;
            u32 f2 : 3;
            u32 f3 : 3;
            u32 f4 : 3;
            u32 f5 : 3;
        } bits8;
    };
    u32 pedometerSteps;      /* 0x0C (+0x742C): 0..1e9 (Pedometer_GetSteps / Pedometer_AddSteps) */
    u16 toolExp[8];            /* 0x10 (+0x7430): ToolExp_Get / ToolExp_Set */
};

/*
 * GameData+0x7440..0x7488: flags set per event/item id (RecordFlag_SetByIndex, Stats_SetItemFlag,
 * RecordFlag_SetCreatureSeen; read by Stats_GetFlag), statistics counters incremented and capped at 1e9
 * (Stats_IncCounter, Stats_IncBuriedItemsDug, Stats_IncMineCellItems), and maxima (Stats_RecordMineFloor).
 */
struct GameStats {
    BitArray<80> flags;      /* 0x00 (+0x7440) */
    u32 counters[12];        /* 0x10 (+0x7450): capped at 1,000,000,000 */
    u16 maxima[4];           /* 0x40 (+0x7480): maximum of Mine_GetFloor() seen */
};

/* Recipe book at GameData+0x7848. */
struct RecipeBook {
    BitArray<140> known;     /* 0x0000 (+0x7848): vtable vtbl_BitArray140 */
    Item ingredients[140][8]; /* 0x0018 (+0x7860): id -1 ends a list */
    u32 dishStats[140][2];     /* 0x1198 (+0x89E0): not saved */
};

/* GameData+0x61EC: 13 records whose bit 0 is tested by GameFlags_UpdateConditionFlags. */
struct Unk61ECRec {
    u16 flag : 1;            /* 0x0 bit 0 */
    u16 paletteVariant : 2;          /* 0x0 bits 1-2: palette variant of the maps 0x31..0x33 (Map_LoadGfx) */
    u16 unk0_3 : 1;
    u16 unk0_4 : 1;          /* 0x0 bit 4 (record 7: Map_DrawFarmBuilding) */
    u16 unk0_5 : 11;
    union {
        u16 unk2;            /* 0x2 */
        s16 unk2s;           /* 0x2: -1 = no position (Building_Place, Basement_GetSeasonStone) */
        struct {
            u8 x;            /* 0x2: building position in 16-pixel units (door: Map_SetDoor) */
            u8 y;            /* 0x3 */
        } pos;
    };
};

/* Six-byte record of Unk75B0 (GameFlagRec_Get / GameFlagRec_Set). */
struct Unk75B0Rec {
    u8 unk0;                 /* 0x0 */
    u8 unk1;                 /* 0x1 */
    u16 unk2;                /* 0x2 */
    u16 unk4;                /* 0x4 */
};

/* GameData+0x75B0..0x7808 (cleared by GameFlags_Init). */
struct Unk75B0 {
    u32 flags[0x7C];         /* 0x000 (+0x75B0): bit set, GameFlag_Test (test) / GameFlag_Set (set) / GameFlag_Clear (clear) */
    u8 counters[0x2C];       /* 0x1F0 (+0x77A0): GameCounter_Get / GameCounter_Set, +n capped at 255 (GameCounter_Add) */
    u16 counters16[8];           /* 0x21C (+0x77CC): GameCounter16_Get / GameCounter16_Add (capped at 0xFFFF) */
    u32 counters32[1];           /* 0x22C (+0x77DC): GameCounter32_Get / GameCounter32_Add */
    Unk75B0Rec recs[6];      /* 0x230 (+0x77E0): index GameFlagRec_Index(id) */
    union {
        u16 unk254;          /* 0x254 (+0x7804) */
        struct {             /* GameFlags_GetField / GameFlags_SetField; reset to 3,3,6,6,6 by GameFlags_ResetFields */
            u16 f0 : 3;
            u16 f1 : 3;
            u16 f2 : 3;
            u16 f3 : 3;
            u16 f4 : 3;
        } bits254;
    };
    u16 unk256;              /* 0x256 */
};

/* Two s16 coordinates (GameData::unk7818). */
struct S16Pos {
    s16 x;
    s16 y;
};

/* GameData+0x7808..0x7818 */
struct Unk7808 {
    u32 unk0;                /* 0x0 (+0x7808) */
    u32 unk4;                /* 0x4 (+0x780C) */
    BitArray<23> bits;       /* 0x8 (+0x7810) */
};

/* GameData+0x5E64: three records of 0x18 bytes. */
struct Unk5E64Rec {
    u8 unk0[6];              /* 0x00 */
    s16 unk6;                /* 0x06: shown with ListMenuBase_DrawBar (max 1000) by the pet list (PetListMenu_AddPet) */
    u8 unk8[4];              /* 0x08 */
    s16 unkC;                /* 0x0C: record 0 == 4 tested by Horse_IsRidden; 2/3 reset by Horse_Suspend */
    u8 unkE[9];              /* 0x0E */
    u8 unk17;                /* 0x17: record 1: shown as a bar (% 255) by the pet list (PetListMenu_BuildLines) */
};
typedef char __check_Unk5E64Rec_size[(sizeof(Unk5E64Rec) == 0x18) ? 1 : -1];

/* GameData+0x5E64 (the accessors keep the array base: Horse_Suspend). */
struct Unk5E64 {
    Unk5E64Rec recs[3];

    s16 &C(int i) { return recs[i].unkC; }
    s16 &Six(int i) { return recs[i].unk6; }
};

/* GameData+0x614C: state of the entities 0xB0..0xB2 (GameData::wildAnimals[id - 0xB0], src/unk/unk_0212286c.cpp). */
struct Unk614CRec {
    u8 active;               /* 0x0: slot used */
    u8 kind;                 /* 0x1: 0x15..0x26 */
    u8 state;                /* 0x2: behaviour (WildAnimal_Update) */
    u8 step;                 /* 0x3: counter of state 2 */
    s32 dx;                  /* 0x4: offsets of state 2 */
    s32 dz;                  /* 0x8 */
};

/* Position record of an entity (GameData::entityPos[id], Entity_GetPosConst / Entity_GetPos). */
struct EntityPos {
    s16 x;                   /* 0x0: pixels (<< 8 = 24.8 sprite position) */
    s16 y;                   /* 0x2 */
    s8 map;                  /* 0x4 */
    s8 dir;                  /* 0x5 */
    u16 flags;               /* 0x6: bit 0 tested by HumanNpc_ReactToPlayer */
};

/* GameData+0x5234 (4 bytes, src/human_npc_mine_020f3778.cpp) */
struct Unk5234 {
    u8 flag0 : 1;            /* 0x0 bit 0 */
    u8 flag1 : 1;            /* 0x0 bit 1: set by MineGrid_PutBottomPatch */
    u8 flag2 : 1;            /* 0x0 bit 2: set by MineGrid_EraseTopPatch */
    u8 flag3 : 1;            /* 0x0 bit 3 */
    u8 unk0_4 : 4;
    u8 mineId;                 /* 0x1 (+0x5235): Mine_GetId / Mine_SetId */
    u16 mineFloor;                /* 0x2 (+0x5236): Mine_GetFloor / Mine_SetFloor */
};

/*
 * Global game state, 0x8E64 bytes, pointed to by g_GameData (g_GameData).
 * A C++ object (vtable 0x02189BF8; base class vtable 0x02189FF8 registers the instance in
 * g_GameData) with embedded container sub-objects. Constructed by GameData_Init,
 * new-game init GameData_InitNewGame, destructors GameData_Destroy/GameData_Delete, save/load stream
 * _ZN8GameData9SerializeEP10SaveStream. Overview: docs/systems/game-data.md.
 */
struct GameData {
    void *vtable;            /* 0x0000 */
    u32 time;                /* 0x0004: minute=(t/25)%60 hour=(t/1500)%24 day=(t/36000)%30 season=(t/1080000)%4 */
    s16 weatherToday;        /* 0x0008 */
    s16 weatherTomorrow;     /* 0x000A */
    u8 playerBirthday;       /* 0x000C: day of year */
    u8 stamina;                 /* 0x000D: stamina (Stamina_Add & co., src/stamina_02122568.cpp) */
    u8 maxStamina;                 /* 0x000E: maximum stamina */
    u8 unkF;                 /* 0x000F */
    u32 money;               /* 0x0010 */
    u32 medals;              /* 0x0014 */
    Item item18;             /* 0x0018: equipped tool (Player_GetTool / Player_SetTool; Stamina_UseTool(item18.id)) */
    Item item1C;             /* 0x001C: item carried in the hands, id -1 = none (Player_GetHeldItem / Player_SetHeldItem) */
    s16 accessory;           /* 0x0020: equipped item id (Item layout, see Player_GetAccessory) */
    s8 accessoryVariant;     /* 0x0022 */
    s8 accessoryUnk;         /* 0x0023 */
    u32 unk24;               /* 0x0024 */
    u8 item18Set : 1;        /* 0x0028 bit 0: set by Player_SetTool */
    u8 item1CSet : 1;        /* 0x0028 bit 1: set by Player_SetHeldItem */
    u8 accessorySet : 1;     /* 0x0028 bit 2: set by Player_SetAccessory */
    u8 unk28_3 : 5;          /* 0x0028 bits 3-7 */
    u8 unk29;                /* 0x0029 */
    u8 unk2A[2];             /* 0x002A */
    ItemArray<54> rucksack;  /* 0x002C */
    u8 unk108[4];            /* 0x0108 */
    ItemArray<162> storage0; /* 0x010C: fridge (FridgeView_Construct) */
    ItemArray<162> storage1; /* 0x0398: tool box (ToolBoxView_Construct; new game puts the starting tools here) */
    ItemArray<162> storage2; /* 0x0624: shelf (ShelfView_Construct) */
    ItemArray<162> storage3; /* 0x08B0: beauty box (BeautyBoxView_Construct) */
    ItemArray<30> items0B3C; /* 0x0B3C */
    ItemArray<256> items0BB8; /* 0x0BB8 */
    /* 0x0FBC..0x6220: ranges as saved by _ZN8GameData9SerializeEP10SaveStream (types mostly unknown) */
    u8 unkFBC[0x14];         /* 0x0FBC */
    UnkFD0 shipment;           /* 0x0FD0 */
    EntityPos entityPos[195]; /* 0x0FDC: entity positions (0 = player) */
    EntityNames names;       /* 0x15F4 */
    u16 stock[8];          /* 0x18D4: material counts? 0..999 (Building_SetStock / Building_GetStock / Building_AddStock) */
    u8 fieldTiles[0x3570];      /* 0x18E4: farm / field tiles? */
    u8 makers[0x18];        /* 0x4E54 */
    u8 mineCells[0x3C8];       /* 0x4E6C */
    Unk5234 sub5234;         /* 0x5234 (cleared with mineCells by Mine_Reset) */
    u8 unk5238[4];           /* 0x5238 */
    NpcRec npc[51];          /* 0x523C */
    u8 unk5A34[0x20];        /* 0x5A34 */
    SpriteRec spriteRecs[0x54]; /* 0x5A54: Harvest Sprite records (12 bytes each) */
    u8 staticEntityRecs[0x20];        /* 0x5E44 */
    Unk5E64 sub5E64;         /* 0x5E64: entities 0x34..0x36? (Horse_Suspend) */
    AnimalRec animals[28];   /* 0x5EAC: farm animals (entity 0x37..0x52) */
    Unk614CRec wildAnimals[3];   /* 0x614C: entities 0xB0..0xB2 (game/WildAnimalList.h) */
    u8 farmBuildings[0x38];        /* 0x6170 */
    u8 mineCreatureRecs[0x40];        /* 0x61A8: mine floor state? */
    u8 unk61E8[4];           /* 0x61E8 */
    Unk61ECRec unk61EC[13];  /* 0x61EC */
    Unk6220 sub6220;         /* 0x6220 */
    GameVars vars;           /* 0x72C0 */
    Unk7420 sub7420;         /* 0x7420 */
    GameStats stats;         /* 0x7440 */
    GameRecords records;     /* 0x7488 */
    Unk75B0 sub75B0;         /* 0x75B0 */
    Unk7808 sub7808;         /* 0x7808 */
    S16Pos unk7818[9];       /* 0x7818: positions? (index MapAreaView_MapIndex; new game: s_NewGameData) */
    u8 unk783C[0xC];         /* 0x783C */
    RecipeBook recipes;      /* 0x7848 */
    u8 unk8E40[0x18];        /* 0x8E40 */
    s32 unk8E58;             /* 0x8E58: -1 at construction */
    s32 unk8E5C;             /* 0x8E5C: -1 at construction */
    u8 language;             /* 0x8E60: 1=E 2=F 3=G 4=I 5=S */
    u8 unk8E61[3];           /* 0x8E61 */

    /* Saves or loads the game state (0x020A4114); the stream decides the direction. */
    void Serialize(SaveStream *s);
};

GD_ASSERT_OFFSET(GameData, money, 0x10);
GD_ASSERT_OFFSET(GameData, accessory, 0x20);
GD_ASSERT_OFFSET(GameData, unk24, 0x24);
GD_ASSERT_OFFSET(GameData, unk29, 0x29);
GD_ASSERT_OFFSET(GameData, rucksack, 0x2C);
GD_ASSERT_OFFSET(GameData, unk108, 0x108);
GD_ASSERT_OFFSET(GameData, storage0, 0x10C);
GD_ASSERT_OFFSET(GameData, storage3, 0x8B0);
GD_ASSERT_OFFSET(GameData, items0B3C, 0xB3C);
GD_ASSERT_OFFSET(GameData, items0BB8, 0xBB8);
GD_ASSERT_OFFSET(GameData, unkFBC, 0xFBC);
GD_ASSERT_OFFSET(GameData, shipment, 0xFD0);
GD_ASSERT_OFFSET(GameData, entityPos, 0xFDC);
GD_ASSERT_OFFSET(GameData, names, 0x15F4);
typedef char __check_EntityNames_size[(sizeof(EntityNames) == 0x2E0) ? 1 : -1];
GD_ASSERT_OFFSET(GameData, fieldTiles, 0x18E4);
GD_ASSERT_OFFSET(GameData, sub5234, 0x5234);
typedef char __check_Unk5234_size[(sizeof(Unk5234) == 4) ? 1 : -1];
typedef char __check_EntityPos_size[(sizeof(EntityPos) == 8) ? 1 : -1];
GD_ASSERT_OFFSET(GameData, npc, 0x523C);
GD_ASSERT_OFFSET(GameData, sub5E64, 0x5E64);
typedef char __check_Unk5E64Rec_size[(sizeof(Unk5E64Rec) == 0x18) ? 1 : -1];
GD_ASSERT_OFFSET(GameData, animals, 0x5EAC);
GD_ASSERT_OFFSET(GameData, wildAnimals, 0x614C);
GD_ASSERT_OFFSET(GameData, unk61EC, 0x61EC);
GD_ASSERT_OFFSET(GameData, sub6220, 0x6220);
GD_ASSERT_OFFSET(Unk6220, moneyLog, 0x8);
GD_ASSERT_OFFSET(Unk6220, counters, 0x128);
GD_ASSERT_OFFSET(Unk6220, bits, 0x570);
GD_ASSERT_OFFSET(Unk6220, bits2, 0xF20);
GD_ASSERT_OFFSET(GameData, vars, 0x72C0);
GD_ASSERT_OFFSET(GameData, sub7420, 0x7420);
GD_ASSERT_OFFSET(GameData, stats, 0x7440);
GD_ASSERT_OFFSET(GameStats, counters, 0x10);
GD_ASSERT_OFFSET(GameStats, maxima, 0x40);
GD_ASSERT_OFFSET(GameData, records, 0x7488);
GD_ASSERT_OFFSET(GameData, sub75B0, 0x75B0);
GD_ASSERT_OFFSET(Unk75B0, counters, 0x1F0);
GD_ASSERT_OFFSET(Unk75B0, recs, 0x230);
GD_ASSERT_OFFSET(Unk75B0, unk254, 0x254);
typedef char __check_Unk75B0_size[(sizeof(Unk75B0) == 0x258) ? 1 : -1];
GD_ASSERT_OFFSET(GameData, unk7818, 0x7818);
GD_ASSERT_OFFSET(GameData, spriteRecs, 0x5A54);
GD_ASSERT_OFFSET(GameData, unk783C, 0x783C);
GD_ASSERT_OFFSET(GameRecords, count, 0x30);
GD_ASSERT_OFFSET(GameRecords, flags, 0xFC);
GD_ASSERT_OFFSET(GameRecords, slotFlags, 0x104);
GD_ASSERT_OFFSET(GameData, sub7808, 0x7808);
GD_ASSERT_OFFSET(Unk7808, bits, 0x8);
GD_ASSERT_OFFSET(GameData, recipes, 0x7848);
GD_ASSERT_OFFSET(RecipeBook, ingredients, 0x18);
GD_ASSERT_OFFSET(RecipeBook, dishStats, 0x1198);
GD_ASSERT_OFFSET(GameData, unk8E40, 0x8E40);
GD_ASSERT_OFFSET(GameData, unk8E58, 0x8E58);
GD_ASSERT_OFFSET(GameData, language, 0x8E60);
GD_ASSERT_OFFSET(GameVars, bits, 0xA8);
GD_ASSERT_OFFSET(GameVars, u8s, 0xBC);
GD_ASSERT_OFFSET(GameVars, u32s, 0xF0);
GD_ASSERT_OFFSET(GameVars, s16s, 0x104);
typedef char __check_GameData_size[(sizeof(GameData) == 0x8E64) ? 1 : -1];
typedef char __check_GameVars_size[(sizeof(GameVars) == 0x160) ? 1 : -1];
GD_ASSERT_OFFSET(NpcRec, affection, 0x04);
GD_ASSERT_OFFSET(NpcRec, date, 0x06);
typedef char __check_AnimalRec_size[(sizeof(AnimalRec) == 0x18) ? 1 : -1];
GD_ASSERT_OFFSET(AnimalRec, listStats, 0x07);
GD_ASSERT_OFFSET(AnimalRec, birthDay, 0x0C);
typedef char __check_AnimalRec_counters[((unsigned long)&((AnimalRec *)0)->a.counters == 0x12) ? 1 : -1];
typedef char __check_AnimalRec_values[((unsigned long)&((AnimalRec *)0)->b.values == 0x12) ? 1 : -1];
typedef char __check_RecipeBook_size[(sizeof(RecipeBook) == 0x15F8) ? 1 : -1];
typedef char __check_NpcRec_size[(sizeof(NpcRec) == 0x28) ? 1 : -1];

void MoneyLog_GetSeasonTotal(MoneyLogEntry *total);
u32 MoneyLog_GetSeasonIncome();
u32 MoneyLog_GetSeasonExpense();
u32 MoneyLog_GetIncome(int day);   /* day of season, or MONEY_LOG_TOTAL */
u32 MoneyLog_GetExpense(int day);
u32 MoneyLog_AddIncome(int day, u32 amount);
u32 MoneyLog_AddExpense(int day, u32 amount);

int Rucksack_GetLevel();                /* 0x020BB3F8 */
void Rucksack_SetLevel(int level);      /* 0x020BB418: clamped to 0..2 */
u32 Pedometer_GetSteps();               /* 0x020BB5FC */
u32 Pedometer_AddSteps(int steps);      /* 0x020BB614: only while the Pedometer is carried/equipped */
void Pedometer_SetSteps(u32 steps);     /* 0x020BB6A8: clamped to 0..1e9 */

#endif
