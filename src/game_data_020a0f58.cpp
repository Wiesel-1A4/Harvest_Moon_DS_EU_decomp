#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/MinMax.h"
#include "game/SaveStream.h"
#include "game/inventory.h"
#include "game/data_table.h"

/* New-game defaults (s_NewGameData, .rodata of this file). */
struct HPair {
    u16 a, b;
};
struct BPair {
    u8 a, b;
};
struct NewGameHeader {       /* copied to GameData+0x0C..0x2C */
    u8 unkC, unkD, unkE, unkF;
    u32 money;
    u32 medals;
    HPair item18;
    HPair item1C;
    HPair accessory;
    u32 unk24;
    u8 b28;
    u8 b29;
    BPair b2A;
};
struct NewGameData {
    NewGameHeader header;    /* 0x00 */
    Item rucksack[8];        /* 0x20: starting rucksack slots 0..7 */
    S16Pos pos7818[9];       /* 0x40: GameData+0x7818 */
};
/* GameData+0x5E44 */
struct Unk5E44 {
    u32 flag0 : 1;
    u32 rest : 31;
};

extern "C" {

extern const u8 s_FishSizeMax;
extern const u32 s_FishCountMax;
extern const u8 s_FishGiantSizes[];
extern const NewGameData s_NewGameData;
extern const char s_BuildingSize[];
extern const Item s_EmptyItem;
extern char vtbl_Date[];
extern char vtbl_BitRef[];
extern const int s_GameVarU32Of_C0_Max;
extern const int s_GameVarU32Of_C0_Min;
extern const int s_GameVarU8_Max;
extern const int s_GameVarU8_Min;
extern const int s_GameVarS16_Max;
extern const int s_GameVarS16_Min;
extern const int s_GameVarU32_Max;
extern const int s_GameVarU32_Min;
extern GameVarDefaults s_GameVarDefaults;
extern char vtbl_GameData[];
extern char vtbl_ItemArray256[];
extern char vtbl_ItemArray30[];
extern char vtbl_ItemArray162[];
extern char vtbl_BitArray45[];
extern char vtbl_BitArray7[];
extern char vtbl_ArrayS16x44[];
extern char vtbl_ArrayU32x4[];
extern char vtbl_ArrayU8x48[];
extern char vtbl_BitArray104[];
extern char vtbl_BitArray1296[];
extern char vtbl_BitArray3040[];
extern char vtbl_BitArray19782[];
extern char vtbl_ItemArray54[];
extern char vtbl_BitArray140[];
extern char vtbl_BitArray80[];
extern char vtbl_BitArray23[];
extern char vtbl_ArrayItemx256[];
extern char vtbl_ArrayItem30[];
extern char data_02189fc8[];
extern char data_02189ff8[];
extern char data_0218a008[];
extern GameData *g_GameData;
void Containers_EmptyDtor(void *self);
void Base_EmptyDtor(void *self);
void _ZN6BitRefC1EP8BitArrayj(BitRef *ref, IBitArray *array, u32 index);
int _Z18Entity_GetBirthdayi(int npc);
void Recipe_ResetAll(void);
int PlayerTitle_LevelOf(int value);
void _Z14GameVar86_Rollv(void);
BOOL _Z12GetEventFlagj(int flag);
int _Z15GameVar_GetTypei(int id);
int _Z16GameVar_GetIndexi(int id);
int GameVar_Get(int id);
void GameVar_OnChanged(int id, int oldValue, int newValue);
int GameVar_Add(int id, int delta);
int GameVar_Clamp(int id, int value);
void GameVar_Set(int id, int value);
int Marriage_GetSpouse(void);
int FishRecord_BestIndex(int id);
int FishRecord_CountIndex(int id);
int FishRecord_FlagIndex(int id);
int FishRecord_AreaBitIndex(int id);
BOOL FishRecord_GetCount(int id);
void BitArray45_Dtor(void *self);
void *BitArray45_Construct(void *self);
void GameData_InitNewGame(GameData *self);
void IArrayItem_DtorBody(void *self);
void IArrayS16_DtorBody(void *self);
void ArrayItemx54_Construct(void *self);
void ArrayItemx162_Construct(void *self);
void ArrayItem30_Construct(void *self);
void ArrayItemx256_Construct(void *self);
void *GameDataBase_Destroy(void *self);
void GameDataBase_Init(void *self);
void Building_SetStock(int id, int value);
void Barn_ClearAll(void);
void PlowArea_InitTiles(void);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
ItemViewObj *ToolBoxView_Construct(ItemViewObj *self);
void *EntityName_GetFishName(int id);
void _Z8MakeTimeiiiii(void);
void _ZN8TimeBase3SetEj(void);
void _Z17Rucksack_SetLeveli(void);
DateObj *_ZN8TimeBase7AddDaysEi(DateObj *self, int days);
DateObj *_ZN4DateaSERK8TimeBase(DateObj *self, void *other);
void GameFlags_Init(void);
void Weather_InitNewGame(void);
void _ZdlPv(void *p);
void Maker_Reset(void);
void Mine_Reset(void);
void DC_FlushRange(const void *addr, u32 size);
void MIi_CpuClear16(u16 value, void *dest, u32 size);
void MIi_CpuClear32(u32 value, void *dest, u32 size);
void MI_CpuFill8(void *dest, u32 value, u32 size);
void memset(void *dest, int c, u32 n);
void __cxa_vec_ctor(void *array, u32 count, u32 size, void *(*ctor)(void *), void (*dtor)(void *));
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void (*dtor)(void *));
void GameVars_OnNewDay(void);
int PlayerTitle_GetLevel(void);
int GameVar86_Get(void);
int Marriage_GetCandidateIndex(int id);
BOOL EventFlag_Is26ESet(void);
BOOL Child_Exists(void);
void Marriage_GetWeddingDate(DateObj *out, int npc);
void FishRecord_Add(int id, int value, int slot);
int FishRecord_GetBestSize(int id);
int FishRecord_CountAreaKinds(int slot);
void *FishRecord_GetName(int id);
int FishRecord_GetTotalCaught(void);
GameData *GameData_Init(GameData *self);
void BitArray140_Dtor(void *self);
void BitArray23_Dtor(void *self);
void BitArray7_Dtor(void *self);
void BitArray80_Dtor(void *self);
void *ArrayS16x44_Dtor(void *self);
void *ArrayU32x4_Dtor(void *self);
void *ArrayU8x48_Dtor(void *self);
void BitArray104_Dtor(void *self);
void BitArray1296_Dtor(void *self);
void BitArray3040_Dtor(void *self);
void BitArray19782_Dtor(void *self);
void *ItemArray256_Dtor(void *self);
void *ItemArray30_Dtor(void *self);
void *ItemArray162_Dtor(void *self);
void *ItemArray54_Dtor(void *self);
void *GameData_Destroy(GameData *self);
void *GameData_Delete(GameData *self);
void *ItemArray256_DeletingDtor(void *self);
void *ItemArray30_DeletingDtor(void *self);
void *ItemArray162_DeletingDtor(void *self);
void *BitArray45_DeletingDtor(void *self);
void *BitArray7_DeletingDtor(void *self);
void *ArrayS16x44_DeletingDtor(void *self);
void *ArrayU32x4_DeletingDtor(void *self);
void *ArrayU8x48_DeletingDtor(void *self);
void *BitArray104_DeletingDtor(void *self);
void *BitArray1296_DeletingDtor(void *self);
void *BitArray3040_DeletingDtor(void *self);
void *BitArray19782_DeletingDtor(void *self);
void *ItemArray54_DeletingDtor(void *self);
void *BitArray140_DeletingDtor(void *self);
void *BitArray80_DeletingDtor(void *self);
void *BitArray23_DeletingDtor(void *self);
void *IArrayS16_DeletingDtor(void *self);
void IArrayS16_Dtor(void *self);
void IArrayItem_Dtor(void *self);
void *IArrayItem_DeletingDtor(void *self);
void ArrayItemx256_Dtor(void *self);
void *ArrayItemx256_DeletingDtor(void *self);
void ArrayItem30_Dtor(void *self);
void *ArrayItem30_DeletingDtor(void *self);

}  // extern "C"

/* Fills an item container with the empty item (inline constructor body of ItemArray<N>). */
static inline void FillItems(IArray<Item> *items) {
    int n = items->Size();
    Item *p = items->Begin();
    for (; n != 0; n--) {
        *p = s_EmptyItem;
        p++;
    }
}

template <class T> static inline void Fill(IArray<T> *a, const T &value) {
    int n = a->Size();
    T *p = a->Begin();
    for (; n != 0; n--) {
        *p++ = value;
    }
}

/* Inline constructors of the ItemArray<N> members (base constructor out of line). */
static inline void Construct(ItemArray<54> *a) {
    ItemArray<54> *p = a;
    ArrayItemx54_Construct(p);
    *(void **)p = vtbl_ItemArray54;
    FillItems(p);
}
static inline void Construct(ItemArray<162> *a) {
    ItemArray<162> *p = a;
    ArrayItemx162_Construct(p);
    *(void **)p = vtbl_ItemArray162;
    FillItems(p);
}
static inline void Construct(ItemArray<30> *a) {
    ItemArray<30> *p = a;
    ArrayItem30_Construct(p);
    *(void **)p = vtbl_ItemArray30;
    FillItems(p);
}
static inline void Construct(ItemArray<256> *a) {
    ItemArray<256> *p = a;
    ArrayItemx256_Construct(p);
    *(void **)p = vtbl_ItemArray256;
    FillItems(p);
}

// 0x020a0f58
int GameVar_Get(int id) {
    const GameVars *vars = &g_GameData->vars;
    int idx = _Z16GameVar_GetIndexi(id);
    switch (_Z15GameVar_GetTypei(id)) {
    case 0:
        return vars->bits.Get(idx);
    case 1:
        return vars->u8s.At(idx);
    case 2:
        return vars->s16s.At(idx);
    case 3:
        return vars->u32s.At(idx);
    default:
        return -1;
    }
}

// 0x020a1028
template <> const u32 &Array<u32, 4>::At(int i) const { return m[i]; }

// 0x020a1034
template <> const s16 &Array<s16, 44>::At(int i) const { return m[i]; }

// 0x020a1040
template <> const u8 &Array<u8, 48>::At(int i) const { return m[i]; }

// 0x020a104c
void GameVar_OnChanged(int id, int oldValue, int newValue) {
    if (id != 0xC0) {
        return;
    }
    if (PlayerTitle_LevelOf(oldValue) == PlayerTitle_LevelOf(newValue)) {
        return;
    }
    _Z14GameVar86_Rollv();
}

// 0x020a1080
int GameVar_Add(int id, int delta) {
    int oldValue = GameVar_Get(id);
    GameVar_Set(id, oldValue + delta);
    int newValue = GameVar_Get(id);
    GameVar_OnChanged(id, oldValue, newValue);
    return newValue;
}

// 0x020a10c4
int GameVar_Clamp(int id, int value) {
    if (id == 0xC0) {
        value = Max(s_GameVarU32Of_C0_Min, Min(value, s_GameVarU32Of_C0_Max));
    } else {
        switch (_Z15GameVar_GetTypei(id)) {
        case 1:
            value = Max(s_GameVarU8_Min, Min(value, s_GameVarU8_Max));
            break;
        case 2:
            value = Max(s_GameVarS16_Min, Min(value, s_GameVarS16_Max));
            break;
        case 3:
            value = Max(s_GameVarU32_Min, Min(value, s_GameVarU32_Max));
            break;
        }
    }
    return value;
}

// 0x020a11b0
template <> const int &Min<int>(const int &a, const int &b) { return (a < b) ? a : b; }

// 0x020a11c4
template <> const int &Max<int>(const int &a, const int &b) { return (a > b) ? a : b; }

// 0x020a11d8
void GameVar_Set(int id, int value) {
    GameVars *vars = &g_GameData->vars;
    int idx = _Z16GameVar_GetIndexi(id);
    switch (_Z15GameVar_GetTypei(id)) {
    case 0: {
        BitRef ref;
        _ZN6BitRefC1EP8BitArrayj(&ref, &vars->bits, idx);
        ref = (value != 0);
        ref.Destroy();
        break;
    }
    case 1:
        vars->u8s.At(idx) = GameVar_Clamp(id, value);
        break;
    case 2:
        vars->s16s.At(idx) = GameVar_Clamp(id, value);
        break;
    case 3:
        vars->u32s.At(idx) = GameVar_Clamp(id, value);
        break;
    }
}

// 0x020a133c
template <> u32 &Array<u32, 4>::At(int i) { return m[i]; }

// 0x020a1348
template <> s16 &Array<s16, 44>::At(int i) { return m[i]; }

// 0x020a1354
template <> u8 &Array<u8, 48>::At(int i) { return m[i]; }

// 0x020a1360
void GameVars_OnNewDay(void) {
    GameClockObj clock;
    BOOL married = Marriage_GetSpouse() != -1;
    int day = clock->GetDay();
    if ((u8)(day + clock->GetSeason() * 30) == 0) {
        _Z14GameVar86_Rollv();
        if (married) {
            GameVar_Add(0x88, 1);
        }
    }
    if (married) {
        GameVar_Add(0x89, 1);
    }
}

// 0x020a1424
int PlayerTitle_GetLevel(void) {
    return PlayerTitle_LevelOf(GameVar_Get(0xC0));
}

// 0x020a1438
int GameVar86_Get(void) {
    return GameVar_Get(0x86);
}

// 0x020a1448
int Marriage_GetCandidateIndex(int id) {
    switch (id) {
    case 2:
        return 0;
    case 3:
        return 1;
    case 4:
        return 2;
    case 7:
        return 3;
    case 0xE:
        return 4;
    case 0x2D:
        return 5;
    case 0x31:
        return 6;
    case 0x32:
        return 7;
    case 0x33:
        return 8;
    case 0x23:
        return 9;
    case 0x24:
        return 10;
    case 0x25:
        return 11;
    case 0x26:
        return 12;
    case 0x27:
        return 13;
    default:
        return -1;
    }
}

// 0x020a156c
int Marriage_GetSpouse(void) {
    if (_Z12GetEventFlagj(0x10A)) {
        return 2;
    }
    if (_Z12GetEventFlagj(0xCB)) {
        return 3;
    }
    if (_Z12GetEventFlagj(0xD1)) {
        return 4;
    }
    if (_Z12GetEventFlagj(0xD8)) {
        return 7;
    }
    if (_Z12GetEventFlagj(0xDF)) {
        return 0xE;
    }
    if (_Z12GetEventFlagj(0x106)) {
        return 0x2D;
    }
    if (_Z12GetEventFlagj(0x10D)) {
        return 0x33;
    }
    if (_Z12GetEventFlagj(0x118)) {
        return 0x32;
    }
    if (_Z12GetEventFlagj(0x11E)) {
        return 0x31;
    }
    return -1;
}

// 0x020a1638
BOOL EventFlag_Is26ESet(void) {
    return _Z12GetEventFlagj(0x26E);
}

// 0x020a164c
BOOL Child_Exists(void) {
    if (_Z12GetEventFlagj(0x253) || _Z12GetEventFlagj(0x254) || _Z12GetEventFlagj(0x255) || _Z12GetEventFlagj(0x256) ||
        _Z12GetEventFlagj(0x257) || _Z12GetEventFlagj(0x258) || _Z12GetEventFlagj(0x259) || _Z12GetEventFlagj(0x25A) ||
        _Z12GetEventFlagj(0x25B)) {
        return TRUE;
    }
    return FALSE;
}

// 0x020a170c
/* Returns (by hidden pointer) the next free day for the spouse's ... event, or time -1. */
void Marriage_GetWeddingDate(DateObj *out, int npc) {
    out->vtable = vtbl_Date;
    out->time = -1;
    int v;
    switch (npc) {
    case 2:
        if (!_Z12GetEventFlagj(0xFF)) {
            return;
        }
        if (_Z12GetEventFlagj(0x10A)) {
            return;
        }
        v = GameVar_Get(0x6C);
        break;
    case 3:
        if (!_Z12GetEventFlagj(0xCA)) {
            return;
        }
        if (_Z12GetEventFlagj(0xCB)) {
            return;
        }
        v = GameVar_Get(0x6D);
        break;
    case 4:
        if (!_Z12GetEventFlagj(0xD0)) {
            return;
        }
        if (_Z12GetEventFlagj(0xD1)) {
            return;
        }
        v = GameVar_Get(0x6E);
        break;
    case 7:
        if (!_Z12GetEventFlagj(0xD7)) {
            return;
        }
        if (_Z12GetEventFlagj(0xD8)) {
            return;
        }
        v = GameVar_Get(0x6F);
        break;
    case 0xE:
        if (!_Z12GetEventFlagj(0xDD)) {
            return;
        }
        if (_Z12GetEventFlagj(0xDF)) {
            return;
        }
        v = GameVar_Get(0x70);
        break;
    case 0x2D:
        if (!_Z12GetEventFlagj(0x105)) {
            return;
        }
        if (_Z12GetEventFlagj(0x106)) {
            return;
        }
        v = GameVar_Get(0x76);
        break;
    case 0x33:
        if (!_Z12GetEventFlagj(0x10C)) {
            return;
        }
        if (_Z12GetEventFlagj(0x10D)) {
            return;
        }
        v = GameVar_Get(0x77);
        break;
    case 0x32:
        if (!_Z12GetEventFlagj(0x117)) {
            return;
        }
        if (_Z12GetEventFlagj(0x118)) {
            return;
        }
        v = GameVar_Get(0x78);
        break;
    case 0x31:
        if (!_Z12GetEventFlagj(0x11D)) {
            return;
        }
        if (_Z12GetEventFlagj(0x11E)) {
            return;
        }
        v = GameVar_Get(0x79);
        break;
    default:
        return;
    }
    GameClockObj clock;
    _ZN4DateaSERK8TimeBase(out, &clock);
    _ZN8TimeBase7AddDaysEi(out, 7 - v);
    for (;;) {
        if ((*out)->GetFestivalToday() != -1) {
            _ZN8TimeBase7AddDaysEi(out, 1);
            continue;
        }
        int day = (*out)->GetDay();
        u8 doy = day + (*out)->GetSeason() * 30;
        if (doy == 0x72) {
            _ZN8TimeBase7AddDaysEi(out, 1);
            continue;
        }
        if (doy == _Z18Entity_GetBirthdayi(npc)) {
            _ZN8TimeBase7AddDaysEi(out, 1);
            continue;
        }
        if (doy != _Z18Entity_GetBirthdayi(0)) {
            return;
        }
        _ZN8TimeBase7AddDaysEi(out, 1);
    }
}

// 0x020a1a6c
int FishRecord_BestIndex(int id) {
    switch (id) {
    case 0x0:
        return 0x0;
    case 0x1:
        return 0x1;
    case 0x2:
        return 0x2;
    case 0x3:
        return 0x3;
    case 0x4:
        return 0x4;
    case 0x5:
        return 0x5;
    case 0x6:
        return 0x6;
    case 0x7:
        return 0x7;
    case 0x8:
        return 0x8;
    case 0x9:
        return 0x9;
    case 0xA:
        return 0xA;
    case 0xB:
        return 0xB;
    case 0xC:
        return 0xC;
    case 0xD:
        return 0xD;
    case 0xE:
        return 0xE;
    case 0xF:
        return 0xF;
    case 0x10:
        return 0x10;
    case 0x11:
        return 0x11;
    case 0x12:
        return 0x12;
    case 0x13:
        return 0x13;
    case 0x14:
        return 0x14;
    case 0x15:
        return 0x15;
    case 0x16:
        return 0x16;
    case 0x17:
        return 0x17;
    case 0x18:
        return 0x18;
    case 0x19:
        return 0x19;
    case 0x1A:
        return 0x1A;
    case 0x1B:
        return 0x1B;
    case 0x1C:
        return 0x1C;
    case 0x1D:
        return 0x1D;
    case 0x1E:
        return 0x1E;
    case 0x1F:
        return 0x1F;
    case 0x20:
        return 0x20;
    case 0x21:
        return 0x21;
    case 0x22:
        return 0x22;
    case 0x23:
        return 0x23;
    case 0x24:
        return 0x24;
    case 0x25:
        return 0x25;
    case 0x26:
        return 0x26;
    case 0x27:
        return 0x27;
    case 0x28:
        return 0x28;
    case 0x29:
        return 0x29;
    case 0x2A:
        return 0x2A;
    case 0x2B:
        return 0x2B;
    case 0x2C:
        return 0x2C;
    default:
        return -1;
    }
}

// 0x020a1c9c
int FishRecord_CountIndex(int id) {
    switch (id) {
    case 0x31:
        return 0x31;
    case 0x32:
        return 0x32;
    case 0x2D:
        return 0x2D;
    case 0x30:
        return 0x30;
    case 0x2E:
        return 0x2E;
    case 0x2F:
        return 0x2F;
    case 0x0:
        return 0x0;
    case 0x1:
        return 0x1;
    case 0x2:
        return 0x2;
    case 0x3:
        return 0x3;
    case 0x4:
        return 0x4;
    case 0x5:
        return 0x5;
    case 0x6:
        return 0x6;
    case 0x7:
        return 0x7;
    case 0x8:
        return 0x8;
    case 0x9:
        return 0x9;
    case 0xA:
        return 0xA;
    case 0xB:
        return 0xB;
    case 0xC:
        return 0xC;
    case 0xD:
        return 0xD;
    case 0xE:
        return 0xE;
    case 0xF:
        return 0xF;
    case 0x10:
        return 0x10;
    case 0x11:
        return 0x11;
    case 0x12:
        return 0x12;
    case 0x13:
        return 0x13;
    case 0x14:
        return 0x14;
    case 0x15:
        return 0x15;
    case 0x16:
        return 0x16;
    case 0x17:
        return 0x17;
    case 0x18:
        return 0x18;
    case 0x19:
        return 0x19;
    case 0x1A:
        return 0x1A;
    case 0x1B:
        return 0x1B;
    case 0x1C:
        return 0x1C;
    case 0x1D:
        return 0x1D;
    case 0x1E:
        return 0x1E;
    case 0x1F:
        return 0x1F;
    case 0x20:
        return 0x20;
    case 0x21:
        return 0x21;
    case 0x22:
        return 0x22;
    case 0x23:
        return 0x23;
    case 0x24:
        return 0x24;
    case 0x25:
        return 0x25;
    case 0x26:
        return 0x26;
    case 0x27:
        return 0x27;
    case 0x28:
        return 0x28;
    case 0x29:
        return 0x29;
    case 0x2A:
        return 0x2A;
    case 0x2B:
        return 0x2B;
    case 0x2C:
        return 0x2C;
    default:
        return -1;
    }
}

// 0x020a1f14
int FishRecord_FlagIndex(int id) {
    switch (id) {
    case 0x33:
        return 0x0;
    case 0x34:
        return 0x1;
    case 0x35:
        return 0x2;
    case 0x36:
        return 0x3;
    case 0x37:
        return 0x4;
    case 0x38:
        return 0x5;
    case 0x39:
        return 0x6;
    default:
        return -1;
    }
}

// 0x020a1f80
int FishRecord_AreaBitIndex(int id) {
    switch (id) {
    case 0x0:
        return 0x0;
    case 0x1:
        return 0x1;
    case 0x2:
        return 0x2;
    case 0x3:
        return 0x3;
    case 0x4:
        return 0x4;
    case 0x5:
        return 0x5;
    case 0x6:
        return 0x6;
    case 0x7:
        return 0x7;
    case 0x8:
        return 0x8;
    case 0x9:
        return 0x9;
    case 0xA:
        return 0xA;
    case 0xB:
        return 0xB;
    case 0xC:
        return 0xC;
    case 0xD:
        return 0xD;
    case 0xE:
        return 0xE;
    case 0xF:
        return 0xF;
    case 0x10:
        return 0x10;
    case 0x11:
        return 0x11;
    case 0x12:
        return 0x12;
    case 0x13:
        return 0x13;
    case 0x14:
        return 0x14;
    case 0x15:
        return 0x15;
    case 0x16:
        return 0x16;
    case 0x17:
        return 0x17;
    case 0x18:
        return 0x18;
    case 0x19:
        return 0x19;
    case 0x1A:
        return 0x1A;
    case 0x1B:
        return 0x1B;
    case 0x1C:
        return 0x1C;
    case 0x1D:
        return 0x1D;
    case 0x1E:
        return 0x1E;
    case 0x1F:
        return 0x1F;
    case 0x20:
        return 0x20;
    case 0x21:
        return 0x21;
    case 0x22:
        return 0x22;
    case 0x23:
        return 0x23;
    case 0x24:
        return 0x24;
    case 0x25:
        return 0x25;
    case 0x26:
        return 0x26;
    case 0x27:
        return 0x27;
    case 0x28:
        return 0x28;
    case 0x29:
        return 0x29;
    case 0x2A:
        return 0x2A;
    case 0x2B:
        return 0x2B;
    case 0x2C:
        return 0x2C;
    default:
        return -1;
    }
}

// 0x020a21b0
void FishRecord_Add(int id, int value, int slot) {
    int best, count, flag;
    GameRecords *rec = &g_GameData->records;
    best = FishRecord_BestIndex(id);
    count = FishRecord_CountIndex(id);
    flag = FishRecord_FlagIndex(id);
    if (best != -1) {
        u8 v = value;
        rec->best[best] = Max(Min(v, s_FishSizeMax), rec->best[best]);
    }
    if (count != -1) {
        rec->count[count] = Min(rec->count[count] + 1, s_FishCountMax);
    }
    if (flag != -1) {
        BitRef ref;
        _ZN6BitRefC1EP8BitArrayj(&ref, &rec->flags, flag);
        ref = true;
        ref.Destroy();
    }
    if (slot != -1) {
        int bit = FishRecord_AreaBitIndex(id);
        if (bit != -1) {
            BitRef ref;
            _ZN6BitRefC1EP8BitArrayj(&ref, &rec->slotFlags[slot], bit);
            ref = true;
            ref.Destroy();
        }
    }
}

// 0x020a237c
template <> const u8 &Min<u8>(const u8 &a, const u8 &b) { return (a < b) ? a : b; }

// 0x020a2390
template <> const u8 &Max<u8>(const u8 &a, const u8 &b) { return (a > b) ? a : b; }

// 0x020a23a4
int FishRecord_GetBestSize(int id) {
    GameRecords *rec = &g_GameData->records;
    int best = FishRecord_BestIndex(id);
    if (best != -1) {
        return rec->best[best];
    }
    int flag = FishRecord_FlagIndex(id);
    if (flag != -1 && rec->flags.Get(flag)) {
        return s_FishGiantSizes[flag];
    }
    return 0;
}

// 0x020a2428
BOOL FishRecord_GetCount(int id) {
    GameRecords *rec = &g_GameData->records;
    int count = FishRecord_CountIndex(id);
    if (count != -1) {
        return rec->count[count];
    }
    int flag = FishRecord_FlagIndex(id);
    if (flag != -1) {
        return rec->flags.Get(flag);
    }
    return FALSE;
}

// 0x020a24a8
int FishRecord_CountAreaKinds(int slot) {
    int n = 0;
    if (slot != -1) {
        BitArray<45> *flags = g_GameData->records.slotFlags;
        for (int i = 0; i < 45; i++) {
            if (flags[slot].Get(i)) {
                n++;
            }
        }
    }
    return n;
}

// 0x020a2518
void *FishRecord_GetName(int id) {
    return EntityName_GetFishName(id);
}

// 0x020a2524
int FishRecord_GetTotalCaught(void) {
    int sum = 0;
    for (int i = 0; i < 0x3A; i++) {
        switch (i) {
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
            break;
        default:
            sum += FishRecord_GetCount(i);
            break;
        }
    }
    return sum;
}

// 0x020a257c
/* GameData constructor */
GameData *GameData_Init(GameData *self) {
    GameDataBase_Init(self);
    self->vtable = vtbl_GameData;

    Construct(&self->rucksack);
    MI_CpuFill8(self->unk108, 0, 4);

    Construct(&self->storage0);
    Construct(&self->storage1);
    Construct(&self->storage2);
    Construct(&self->storage3);
    Construct(&self->items0B3C);
    Construct(&self->items0BB8);

    Unk6220 *s6220 = &self->sub6220;
    *(void **)&s6220->bits = vtbl_BitArray19782;
    s6220->bits.Clear();
    *(void **)&s6220->bits2 = vtbl_BitArray3040;
    s6220->bits2.Clear();
    s6220->bestDayIncomeDate = 1;
    s6220->bestSeasonIncomeDate = 1;
    s6220->bestDayExpenseDate = 1;
    s6220->bestSeasonExpenseDate = 1;
    MI_CpuFill8(s6220->moneyLog, 0, sizeof(s6220->moneyLog));
    DC_FlushRange(s6220->moneyLog, sizeof(s6220->moneyLog));
    MI_CpuFill8(s6220->counters, 0, sizeof(s6220->counters));
    DC_FlushRange(s6220->counters, sizeof(s6220->counters));

    GameVars *vars = &self->vars;
    *(void **)&vars->flags = vtbl_BitArray1296;
    vars->flags.Clear();
    *(void **)&vars->bits = vtbl_BitArray104;
    vars->bits.Clear();
    *(void **)&vars->u8s = vtbl_ArrayU8x48;
    *(void **)&vars->u32s = vtbl_ArrayU32x4;
    *(void **)&vars->s16s = vtbl_ArrayS16x44;
    vars->flags.Clear();
    vars->bits.Clear();
    {
        int n = vars->u8s.Size();
        memset(vars->u8s.Begin(), s_GameVarDefaults.u8Default, n);
    }
    Fill(&vars->s16s, s_GameVarDefaults.s16Default);
    Fill(&vars->u32s, s_GameVarDefaults.u32Default);

    self->sub7420.unk0 = 0;
    self->sub7420.unk2 = 0;
    self->sub7420.unk3 = 0;
    self->sub7420.unk4 = 0;
    self->sub7420.unk8 = 0;
    self->sub7420.pedometerSteps = 0;
    MI_CpuFill8(self->sub7420.toolExp, 0, sizeof(self->sub7420.toolExp));
    DC_FlushRange(self->sub7420.toolExp, sizeof(self->sub7420.toolExp));

    GameStats *stats = &self->stats;
    *(void **)&stats->flags = vtbl_BitArray80;
    stats->flags.Clear();
    stats->flags.Clear();
    MIi_CpuClear32(0, stats->counters, sizeof(stats->counters));
    DC_FlushRange(stats->counters, sizeof(stats->counters));
    MIi_CpuClear16(0, stats->maxima, sizeof(stats->maxima));
    DC_FlushRange(stats->maxima, sizeof(stats->maxima));

    GameRecords *rec = &self->records;
    *(void **)&rec->flags = vtbl_BitArray7;
    rec->flags.Clear();
    __cxa_vec_ctor(rec->slotFlags, 3, sizeof(BitArray<45>), BitArray45_Construct, BitArray45_Dtor);
    rec->flags.Clear();
    MI_CpuFill8(rec->best, 0, sizeof(rec->best));
    DC_FlushRange(rec->best, sizeof(rec->best));
    MI_CpuFill8(rec->count, 0, sizeof(rec->count));
    DC_FlushRange(rec->count, sizeof(rec->count));

    Unk7808 *s7808 = &self->sub7808;
    *(void **)&s7808->bits = vtbl_BitArray23;
    s7808->bits.Clear();
    s7808->unk0 = 0;
    s7808->unk4 = 0;
    s7808->bits.Clear();

    BitArray<140> *b7848 = &self->recipes.known;
    *(void **)b7848 = vtbl_BitArray140;
    b7848->Clear();

    self->unk8E58 = -1;
    self->unk8E5C = -1;
    GameData_InitNewGame(self);
    return self;
}

// 0x020a2e5c
/* BitArray<140>: complete-object destructor */
void BitArray140_Dtor(void *self) {}

// 0x020a2e60
/* BitArray<23>: complete-object destructor */
void BitArray23_Dtor(void *self) {}

// 0x020a2e64
/* BitArray<7>: complete-object destructor */
void BitArray7_Dtor(void *self) {}

// 0x020a2e68
/* BitArray<80>: complete-object destructor */
void BitArray80_Dtor(void *self) {}

// 0x020a2e6c
/* Array<s16, 44>: complete-object destructor (calls the IArray base destructor) */
void *ArrayS16x44_Dtor(void *self) {
    IArrayS16_DtorBody(self);
    return self;
}

// 0x020a2e80
/* Array<u32, 4>: complete-object destructor (calls the IArray base destructor) */
void *ArrayU32x4_Dtor(void *self) {
    Containers_EmptyDtor(self);
    return self;
}

// 0x020a2e94
/* Array<u8, 48>: complete-object destructor (calls the IArray base destructor) */
void *ArrayU8x48_Dtor(void *self) {
    Base_EmptyDtor(self);
    return self;
}

// 0x020a2ea8
/* BitArray<104>: complete-object destructor */
void BitArray104_Dtor(void *self) {}

// 0x020a2eac
/* BitArray<1296>: complete-object destructor */
void BitArray1296_Dtor(void *self) {}

// 0x020a2eb0
/* BitArray<3040>: complete-object destructor */
void BitArray3040_Dtor(void *self) {}

// 0x020a2eb4
/* BitArray<19782>: complete-object destructor */
void BitArray19782_Dtor(void *self) {}

// 0x020a2eb8
/* ItemArray<256>: complete-object destructor (calls the IArray base destructor) */
void *ItemArray256_Dtor(void *self) {
    IArrayItem_DtorBody(self);
    return self;
}

// 0x020a2ecc
/* ItemArray<30>: complete-object destructor (calls the IArray base destructor) */
void *ItemArray30_Dtor(void *self) {
    IArrayItem_DtorBody(self);
    return self;
}

// 0x020a2ee0
/* ItemArray<162>: complete-object destructor (calls the IArray base destructor) */
void *ItemArray162_Dtor(void *self) {
    IArrayItem_DtorBody(self);
    return self;
}

// 0x020a2ef4
/* ItemArray<54>: complete-object destructor (calls the IArray base destructor) */
void *ItemArray54_Dtor(void *self) {
    IArrayItem_DtorBody(self);
    return self;
}

// 0x020a2f08
/* BitArray<45>: complete-object destructor */
void BitArray45_Dtor(void *self) {}

// 0x020a2f0c
/* BitArray<45>: constructor (out of line for __cxa_vec_ctor) */
void *BitArray45_Construct(void *p) {
    BitArray<45> *self = (BitArray<45> *)p;
    *(void **)self = vtbl_BitArray45;
    self->Clear();
    return self;
}

// 0x020a2f60
/* GameData: complete-object destructor */
void *GameData_Destroy(GameData *self) {
    __cxa_vec_cleanup(self->records.slotFlags, 3, sizeof(BitArray<45>), BitArray45_Dtor);
    IArrayS16_DtorBody(&self->vars.s16s);
    Containers_EmptyDtor(&self->vars.u32s);
    Base_EmptyDtor(&self->vars.u8s);
    IArrayItem_DtorBody(&self->items0BB8);
    IArrayItem_DtorBody(&self->items0B3C);
    IArrayItem_DtorBody(&self->storage3);
    IArrayItem_DtorBody(&self->storage2);
    IArrayItem_DtorBody(&self->storage1);
    IArrayItem_DtorBody(&self->storage0);
    IArrayItem_DtorBody(&self->rucksack);
    GameDataBase_Destroy(self);
    return self;
}

// 0x020a2ffc
/* GameData: deleting destructor */
void *GameData_Delete(GameData *self) {
    __cxa_vec_cleanup(self->records.slotFlags, 3, sizeof(BitArray<45>), BitArray45_Dtor);
    IArrayS16_DtorBody(&self->vars.s16s);
    Containers_EmptyDtor(&self->vars.u32s);
    Base_EmptyDtor(&self->vars.u8s);
    IArrayItem_DtorBody(&self->items0BB8);
    IArrayItem_DtorBody(&self->items0B3C);
    IArrayItem_DtorBody(&self->storage3);
    IArrayItem_DtorBody(&self->storage2);
    IArrayItem_DtorBody(&self->storage1);
    IArrayItem_DtorBody(&self->storage0);
    IArrayItem_DtorBody(&self->rucksack);
    GameDataBase_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * The ROM loads s_NewGameData from two literal-pool words: the header copy names the object, the
 * table reads probably the .rodata section start (static tables). The second word is written as an
 * offset from the next symbol (fmatch resolves it back to s_NewGameData).
 */
#define NG_TABLES ((const NewGameData *)(s_BuildingSize - sizeof(NewGameData)))

static inline void SetPair(S16Pos *dst, S16Pos p) { *dst = p; }

static inline void SetClockTime(int year, int season, int day, int hour, int minute) {
    GameClockObj()->Set(MakeTime(year, season, day, hour, minute));
}
static inline void ResetClock() { SetClockTime(0, 0, 1, 6, 0); }

// 0x020a30a0
/* GameData: new-game initialisation (called by the constructor and by the title scene). */
/* The two views are destroyed implicitly at the end of their block (inventory.h). */
void GameData_InitNewGame(GameData *self) {
    int i;
    NewGameHeader h = NG_TABLES->header;
    *(NewGameHeader *)&self->playerBirthday = h;

    FillItems(&self->rucksack);
    MI_CpuFill8(self->unk108, 0, 4);
    FillItems(&self->storage0);
    FillItems(&self->storage1);
    FillItems(&self->storage2);
    FillItems(&self->storage3);
    FillItems(&self->items0B3C);
    FillItems(&self->items0BB8);

    MI_CpuFill8(&self->shipment, 0, sizeof(self->shipment));
    DC_FlushRange(&self->shipment, sizeof(self->shipment));
    MI_CpuFill8(self->unkFBC, 0, sizeof(self->unkFBC));
    DC_FlushRange(self->unkFBC, sizeof(self->unkFBC));
    MI_CpuFill8(self->entityPos, 0, sizeof(self->entityPos));
    DC_FlushRange(self->entityPos, sizeof(self->entityPos));

    self->entityPos[0].x = 0x73;
    self->entityPos[0].y = 0x73;
    self->entityPos[52].x = 0x290;
    self->entityPos[52].y = 0x218;
    self->entityPos[52].map = 1;
    self->entityPos[53].x = 0x290;
    self->entityPos[53].y = 0x218;
    self->entityPos[53].map = 1;
    self->entityPos[54].x = 0x290;
    self->entityPos[54].y = 0x218;
    self->entityPos[54].map = 1;
    self->entityPos[175].x = 0x268;
    self->entityPos[175].y = 0x276;
    self->entityPos[55].x = 0x1cc;
    self->entityPos[55].y = 0x1e0;
    self->entityPos[56].x = 0x1cc;
    self->entityPos[56].y = 0x1e0;
    self->entityPos[57].x = 0x1cc;
    self->entityPos[57].y = 0x1e0;
    self->entityPos[58].x = 0x1cc;
    self->entityPos[58].y = 0x1e0;
    self->entityPos[59].x = 0x1cc;
    self->entityPos[59].y = 0x1e0;
    self->entityPos[60].x = 0x1cc;
    self->entityPos[60].y = 0x1e0;
    self->entityPos[61].x = 0x1cc;
    self->entityPos[61].y = 0x1e0;
    self->entityPos[62].x = 0x1cc;
    self->entityPos[62].y = 0x1e0;
    self->entityPos[63].x = 0x1cc;
    self->entityPos[63].y = 0x1e0;
    self->entityPos[64].x = 0x1cc;
    self->entityPos[64].y = 0x1e0;
    self->entityPos[65].x = 0x1cc;
    self->entityPos[65].y = 0x1e0;
    self->entityPos[66].x = 0x1cc;
    self->entityPos[66].y = 0x1e0;
    self->entityPos[67].x = 0x1cc;
    self->entityPos[67].y = 0x1e0;
    self->entityPos[68].x = 0x1cc;
    self->entityPos[68].y = 0x1e0;
    self->entityPos[69].x = 0x1cc;
    self->entityPos[69].y = 0x1e0;
    self->entityPos[70].x = 0x1cc;
    self->entityPos[70].y = 0x1e0;
    self->entityPos[71].x = 0x1cc;
    self->entityPos[71].y = 0x1e0;
    self->entityPos[72].x = 0x1cc;
    self->entityPos[72].y = 0x1e0;
    self->entityPos[73].x = 0x1cc;
    self->entityPos[73].y = 0x1e0;
    self->entityPos[74].x = 0x1cc;
    self->entityPos[74].y = 0x1e0;
    self->entityPos[75].x = 0x1cc;
    self->entityPos[75].y = 0x1e0;
    self->entityPos[76].x = 0x1cc;
    self->entityPos[76].y = 0x1e0;
    self->entityPos[77].x = 0x1cc;
    self->entityPos[77].y = 0x1e0;
    self->entityPos[78].x = 0x1cc;
    self->entityPos[78].y = 0x1e0;
    self->entityPos[79].x = 0x1cc;
    self->entityPos[79].y = 0x1e0;
    self->entityPos[80].x = 0x1cc;
    self->entityPos[80].y = 0x1e0;
    self->entityPos[81].x = 0x1cc;
    self->entityPos[81].y = 0x1e0;
    self->entityPos[82].x = 0x1cc;
    self->entityPos[82].y = 0x1e0;
    self->entityPos[55].map = 1;
    self->entityPos[56].map = 1;
    self->entityPos[57].map = 1;
    self->entityPos[58].map = 1;
    self->entityPos[59].map = 1;
    self->entityPos[60].map = 1;
    self->entityPos[61].map = 1;
    self->entityPos[62].map = 1;
    self->entityPos[63].map = 1;
    self->entityPos[64].map = 1;
    self->entityPos[65].map = 1;
    self->entityPos[66].map = 1;
    self->entityPos[67].map = 1;
    self->entityPos[68].map = 1;
    self->entityPos[69].map = 1;
    self->entityPos[70].map = 1;
    self->entityPos[71].map = 1;
    self->entityPos[72].map = 1;
    self->entityPos[73].map = 1;
    self->entityPos[74].map = 1;
    self->entityPos[75].map = 1;
    self->entityPos[76].map = 1;
    self->entityPos[77].map = 1;
    self->entityPos[78].map = 1;
    self->entityPos[79].map = 1;
    self->entityPos[80].map = 1;
    self->entityPos[81].map = 1;
    self->entityPos[82].map = 1;

    MI_CpuFill8(&self->names, 0, sizeof(self->names));
    DC_FlushRange(&self->names, sizeof(self->names));
    MI_CpuFill8(self->stock, 0, sizeof(self->stock));
    DC_FlushRange(self->stock, sizeof(self->stock));
    MI_CpuFill8(self->npc, 0, sizeof(self->npc));
    DC_FlushRange(self->npc, sizeof(self->npc));
    MI_CpuFill8(&self->sub5E64, 0, sizeof(self->sub5E64));
    DC_FlushRange(&self->sub5E64, sizeof(self->sub5E64));
    MI_CpuFill8(self->animals, 0, sizeof(self->animals));
    DC_FlushRange(self->animals, sizeof(self->animals));
    MI_CpuFill8(self->wildAnimals, 0, sizeof(self->wildAnimals));
    DC_FlushRange(self->wildAnimals, sizeof(self->wildAnimals));
    MI_CpuFill8(self->mineCreatureRecs, 0, sizeof(self->mineCreatureRecs));
    DC_FlushRange(self->mineCreatureRecs, sizeof(self->mineCreatureRecs));
    MI_CpuFill8(self->spriteRecs, 0, sizeof(self->spriteRecs));
    DC_FlushRange(self->spriteRecs, sizeof(self->spriteRecs));
    MI_CpuFill8(self->staticEntityRecs, 0, sizeof(self->staticEntityRecs));
    DC_FlushRange(self->staticEntityRecs, sizeof(self->staticEntityRecs));

    ResetClock();
    Weather_InitNewGame();
    Barn_ClearAll();
    PlowArea_InitTiles();
    Maker_Reset();
    Mine_Reset();
    self->unk5238[0] = 0xff;
    self->unk5238[1] = 0;
    self->unk5238[2] = 0xff;
    self->unk5238[3] = 0;
    Recipe_ResetAll();
    MIi_CpuClear32(0, self->unk61EC, sizeof(self->unk61EC));
    DC_FlushRange(self->unk61EC, sizeof(self->unk61EC));

    self->sub6220.bestDayIncomeDate = 1;
    self->sub6220.bestSeasonIncomeDate = 1;
    self->sub6220.bestDayExpenseDate = 1;
    self->sub6220.bestSeasonExpenseDate = 1;
    MI_CpuFill8(self->sub6220.moneyLog, 0, sizeof(self->sub6220.moneyLog));
    DC_FlushRange(self->sub6220.moneyLog, sizeof(self->sub6220.moneyLog));
    MI_CpuFill8(self->sub6220.counters, 0, sizeof(self->sub6220.counters));
    DC_FlushRange(self->sub6220.counters, sizeof(self->sub6220.counters));

    self->vars.flags.Clear();
    self->vars.bits.Clear();
    {
            int n = self->vars.u8s.Size();
            memset(self->vars.u8s.Begin(), s_GameVarDefaults.u8Default, n);
    }
    Fill(&self->vars.s16s, s_GameVarDefaults.s16Default);
    Fill(&self->vars.u32s, s_GameVarDefaults.u32Default);

    self->sub7420.unk0 = 0;
    self->sub7420.unk2 = 0;
    self->sub7420.unk3 = 0;
    self->sub7420.unk4 = 0;
    self->sub7420.unk8 = 0;
    self->sub7420.pedometerSteps = 0;
    MI_CpuFill8(self->sub7420.toolExp, 0, sizeof(self->sub7420.toolExp));
    DC_FlushRange(self->sub7420.toolExp, sizeof(self->sub7420.toolExp));

    self->stats.flags.Clear();
    MIi_CpuClear32(0, self->stats.counters, sizeof(self->stats.counters));
    DC_FlushRange(self->stats.counters, sizeof(self->stats.counters));
    MIi_CpuClear16(0, self->stats.maxima, sizeof(self->stats.maxima));
    DC_FlushRange(self->stats.maxima, sizeof(self->stats.maxima));

    self->records.flags.Clear();
    MI_CpuFill8(self->records.best, 0, sizeof(self->records.best));
    DC_FlushRange(self->records.best, sizeof(self->records.best));
    MI_CpuFill8(self->records.count, 0, sizeof(self->records.count));
    DC_FlushRange(self->records.count, sizeof(self->records.count));

    GameFlags_Init();
    self->sub7808.unk0 = 0;
    self->sub7808.unk4 = 0;
    self->sub7808.bits.Clear();

    GameVar_Set(0xbb, 0);
    GameVar_Set(0xbd, 0);
    GameVar_Set(0xbc, 0);
    GameVar_Set(0xba, 0);
    GameVar_Set(0x92, 0);
    GameVar_Set(0xb4, 0);
    GameVar_Set(0xb5, 0);
    GameVar_Set(0xb6, 0);
    GameVar_Set(0xb7, 0);
    GameVar_Set(0xb8, 0);
    GameVar_Set(0xb9, 0);
    GameVar_Set(0xbe, 0);
    GameVar_Set(0xbf, 0);

    {
        ScopedRucksackView rv;
        ScopedStorageView sv;
        RucksackView_Construct(&rv);
        ToolBoxView_Construct(&sv);
        Rucksack_SetLevel(0);
        rv.items->At(0) = Item(s_NewGameData.rucksack[0]);
        rv.items->At(1) = Item(s_NewGameData.rucksack[1]);
        rv.items->At(2) = Item(s_NewGameData.rucksack[2]);
        rv.items->At(3) = Item(s_NewGameData.rucksack[3]);
        rv.items->At(4) = Item(s_NewGameData.rucksack[4]);
        rv.items->At(5) = Item(s_NewGameData.rucksack[5]);
        rv.items->At(6) = Item(s_NewGameData.rucksack[6]);
        rv.items->At(7) = Item(s_NewGameData.rucksack[7]);
        Building_SetStock(0, 0);
        Building_SetStock(1, 0);
        Building_SetStock(2, 0);
        Building_SetStock(3, 0);
        Building_SetStock(4, 0);
    }

    self->unk5238[0] = 0x30;
    SetPair(&self->unk7818[0], s_NewGameData.pos7818[0]);
    SetPair(&self->unk7818[1], s_NewGameData.pos7818[1]);
    SetPair(&self->unk7818[2], s_NewGameData.pos7818[2]);
    SetPair(&self->unk7818[3], s_NewGameData.pos7818[3]);
    SetPair(&self->unk7818[4], s_NewGameData.pos7818[4]);
    SetPair(&self->unk7818[5], s_NewGameData.pos7818[5]);
    SetPair(&self->unk7818[6], s_NewGameData.pos7818[6]);
    SetPair(&self->unk7818[7], s_NewGameData.pos7818[7]);
    SetPair(&self->unk7818[8], s_NewGameData.pos7818[8]);
    ((s8 *)self->unk783C)[0] = -1;
    ((s8 *)self->unk783C)[1] = -1;
    ((s8 *)self->unk783C)[2] = 0;
    *(u32 *)&self->unkFBC[0xC] = 0x17900;
    *(u32 *)&self->unkFBC[0x10] = 0x22800;
    *(u32 *)&self->unkFBC[0x4] = -1;
    *(u32 *)&self->unk8E40[0x10] = -1;
    *(u32 *)&self->unk8E40[0x14] = -1;
    *(u32 *)&self->unk8E40[0xC] = 0;
    self->unk61E8[0] = 0;
    self->unk61E8[1] = 0;
    self->unk61E8[2] = 0x7f;
    self->unk61E8[3] = 0;

    for (i = 0; i < 0x33; i++) {
        self->npc[i].friendship = 0x32;
        self->npc[i].affection = 0;
    }
    for (i = 0; i < 0x54; i++) {
        if (i < 12) {
            self->spriteRecs[i].team = 0;
        } else if (i < 24) {
            self->spriteRecs[i].team = 1;
        } else if (i < 36) {
            self->spriteRecs[i].team = 2;
        } else if (i < 48) {
            self->spriteRecs[i].team = 3;
        } else if (i < 60) {
            self->spriteRecs[i].team = 4;
        } else if (i < 72) {
            self->spriteRecs[i].team = 5;
        } else {
            self->spriteRecs[i].team = 6;
        }
    }
    ((Unk5E44 *)self->staticEntityRecs)->flag0 = 1;
    *(u16 *)&self->unk5A34[0] = 0;
    ((s8 *)self->unk5A34)[2] = -1;
    ((s8 *)self->unk5A34)[3] = 0;
    ((s8 *)self->unk5A34)[4] = 0;
    ((s8 *)self->unk5A34)[5] = -1;
    ((s8 *)self->unk5A34)[6] = -1;
    ((s8 *)self->unk5A34)[7] = -1;
    ((s8 *)self->unk5A34)[8] = -1;
    ((s8 *)self->unk5A34)[9] = -1;
    ((s8 *)self->unk5A34)[10] = -1;
    ((s8 *)self->unk5A34)[11] = -1;
    ((s8 *)self->unk5A34)[12] = -1;
    ((s8 *)self->unk5A34)[13] = 0;
    ((s8 *)self->unk5A34)[14] = -1;
    ((s8 *)self->unk5A34)[15] = -1;
    ((s8 *)self->unk5A34)[16] = -1;
    ((s8 *)self->unk5A34)[17] = -1;
    ((s8 *)self->unk5A34)[18] = -1;
    ((s8 *)self->unk5A34)[19] = -1;
    ((s8 *)self->unk5A34)[20] = -1;
    ((s8 *)self->unk5A34)[21] = 0;
    *(u16 *)&self->unk5A34[22] = 0x1194;
    *(u16 *)&self->unk5A34[24] = 0;
    *(u16 *)&self->unk5A34[26] = 0;
    ((s8 *)self->unk5A34)[28] = 0;
    ((s8 *)self->unk5A34)[29] = 0;
    ((s8 *)self->unk5A34)[30] = -1;
}

template <class T> static inline void TransferArray(SaveStream *s, IArray<T> *a) {
    u32 size = a->Size() * sizeof(T);
    T *p = &a->At(0);
    s->Transfer(p, size);
}
static inline void TransferBits(SaveStream *s, IBitArray *a) {
    u32 size = a->WordCount() * sizeof(u32);
    s->Transfer(a->Data(), size);
}

// 0x020a4114
void GameData::Serialize(SaveStream *s) {
    s->Transfer(&time, sizeof(time));  /* 0x0004 */
    s->Transfer(&language, sizeof(language));  /* 0x8E60 */
    s->Transfer(&names, sizeof(names));  /* 0x15F4 */
    s->Transfer(&weatherToday, sizeof(weatherToday));  /* 0x0008 */
    s->Transfer(&weatherTomorrow, sizeof(weatherTomorrow));  /* 0x000A */
    s->Transfer(&playerBirthday, 0x20);  /* 0x000C */
    TransferArray(s, &rucksack);
    s->Transfer(unk108, sizeof(unk108));  /* 0x0108 */
    TransferArray(s, &storage0);
    TransferArray(s, &storage1);
    TransferArray(s, &storage2);
    TransferArray(s, &storage3);
    TransferArray(s, &items0B3C);
    TransferArray(s, &items0BB8);
    s->Transfer(unkFBC, sizeof(unkFBC));  /* 0x0FBC */
    s->Transfer(&shipment, sizeof(shipment));  /* 0x0FD0 */
    s->Transfer(unk8E40, sizeof(unk8E40));  /* 0x8E40 */
    s->Transfer(entityPos, sizeof(entityPos));  /* 0x0FDC */
    s->Transfer(stock, sizeof(stock));  /* 0x18D4 */
    s->Transfer(fieldTiles, sizeof(fieldTiles));  /* 0x18E4 */
    s->Transfer(makers, sizeof(makers));  /* 0x4E54 */
    s->Transfer(mineCells, sizeof(mineCells));  /* 0x4E6C */
    s->Transfer(&sub5234, sizeof(sub5234));  /* 0x5234 */
    s->Transfer(unk5238, sizeof(unk5238));  /* 0x5238 */
    s->Transfer(npc, sizeof(npc));  /* 0x523C */
    s->Transfer(unk5A34, sizeof(unk5A34));  /* 0x5A34 */
    s->Transfer(spriteRecs, sizeof(spriteRecs));  /* 0x5A54 */
    s->Transfer(staticEntityRecs, sizeof(staticEntityRecs));  /* 0x5E44 */
    s->Transfer(&sub5E64, sizeof(sub5E64));  /* 0x5E64 */
    s->Transfer(animals, sizeof(animals));  /* 0x5EAC */
    s->Transfer(wildAnimals, sizeof(wildAnimals));  /* 0x614C */
    s->Transfer(farmBuildings, sizeof(farmBuildings));  /* 0x6170 */
    s->Transfer(mineCreatureRecs, sizeof(mineCreatureRecs));  /* 0x61A8 */
    s->Transfer(unk61E8, sizeof(unk61E8));  /* 0x61E8 */
    s->Transfer(unk61EC, sizeof(unk61EC));   /* 0x61EC */
    s->Transfer(&sub6220.bestDayIncomeDate, sizeof(sub6220.bestDayIncomeDate));  /* 0x6220 */
    s->Transfer(&sub6220.bestSeasonIncomeDate, sizeof(sub6220.bestSeasonIncomeDate));  /* 0x6222 */
    s->Transfer(&sub6220.bestDayExpenseDate, sizeof(sub6220.bestDayExpenseDate));  /* 0x6224 */
    s->Transfer(&sub6220.bestSeasonExpenseDate, sizeof(sub6220.bestSeasonExpenseDate));  /* 0x6226 */
    s->Transfer(sub6220.moneyLog, sizeof(sub6220.moneyLog));  /* 0x6228 */
    s->Transfer(sub6220.counters, sizeof(sub6220.counters));  /* 0x6348 */
    TransferBits(s, &sub6220.bits);
    TransferBits(s, &sub6220.bits2);
    TransferBits(s, &vars.flags);
    TransferBits(s, &vars.bits);
    TransferArray(s, &vars.u8s);
    TransferArray(s, &vars.u32s);
    TransferArray(s, &vars.s16s);
    s->Transfer(&sub7420, sizeof(sub7420));  /* 0x7420 */
    TransferBits(s, &stats.flags);
    s->Transfer(stats.counters, sizeof(stats.counters));  /* 0x7450 */
    s->Transfer(stats.maxima, sizeof(stats.maxima));  /* 0x7480 */
    s->Transfer(records.best, sizeof(records.best));  /* 0x7488 */
    s->Transfer(records.count, sizeof(records.count));  /* 0x74B8 */
    TransferBits(s, &records.flags);
    TransferBits(s, &records.slotFlags[0]);
    TransferBits(s, &records.slotFlags[1]);
    TransferBits(s, &records.slotFlags[2]);
    s->Transfer(&sub75B0, sizeof(sub75B0));  /* 0x75B0 */
    s->Transfer(&sub7808.unk0, sizeof(sub7808.unk0));  /* 0x7808 */
    s->Transfer(&sub7808.unk4, sizeof(sub7808.unk4));  /* 0x780C */
    TransferBits(s, &sub7808.bits);
    s->Transfer(unk7818, sizeof(unk7818));  /* 0x7818 */
    s->Transfer(unk783C, sizeof(unk783C));  /* 0x783C */
    TransferBits(s, &recipes.known);
    for (int i = 0; i < 140; i++) {
        s->Transfer(recipes.ingredients[i], sizeof(recipes.ingredients[i]));
    }
    s->Transfer(&unk8E58, 8);  /* 0x8E58 */
}

// 0x020a4bdc
template <> u32 *BitArray<140>::Data() { return m; }

// 0x020a4be4
template <> u32 *BitArray<23>::Data() { return m; }

// 0x020a4bec
template <> u32 *BitArray<45>::Data() { return m; }

// 0x020a4bf4
template <> u32 *BitArray<7>::Data() { return m; }

// 0x020a4bfc
template <> u32 *BitArray<80>::Data() { return m; }

// 0x020a4c04
template <> u32 *BitArray<104>::Data() { return m; }

// 0x020a4c0c
template <> u32 *BitArray<1296>::Data() { return m; }

// 0x020a4c14
template <> u32 *BitArray<3040>::Data() { return m; }

// 0x020a4c1c
template <> u32 *BitArray<19782>::Data() { return m; }

// 0x020a4c24
/* ItemArray<256>: deleting destructor */
void *ItemArray256_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4c38
/* ItemArray<30>: deleting destructor */
void *ItemArray30_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4c4c
/* ItemArray<162>: deleting destructor */
void *ItemArray162_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4c60
/* BitArray<45>: deleting destructor */
void *BitArray45_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4c74
/* BitArray<7>: deleting destructor */
void *BitArray7_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4c88
/* Array<s16, 44>: deleting destructor */
void *ArrayS16x44_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4c9c
/* Array<u32, 4>: deleting destructor */
void *ArrayU32x4_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4cb0
/* Array<u8, 48>: deleting destructor */
void *ArrayU8x48_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4cc4
/* BitArray<104>: deleting destructor */
void *BitArray104_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4cd8
/* BitArray<1296>: deleting destructor */
void *BitArray1296_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4cec
/* BitArray<3040>: deleting destructor */
void *BitArray3040_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4d00
/* BitArray<19782>: deleting destructor */
void *BitArray19782_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4d14
/* ItemArray<54>: deleting destructor */
void *ItemArray54_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4d28
/* BitArray<140>: deleting destructor */
void *BitArray140_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4d3c
/* BitArray<80>: deleting destructor */
void *BitArray80_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4d50
/* BitArray<23>: deleting destructor */
void *BitArray23_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4d64
/* IArray<Item>: base-object destructor */
void IArrayItem_DtorBody(void *self) {}

// 0x020a4d68
/* IArray<s16>: base-object destructor */
void IArrayS16_DtorBody(void *self) {}

// 0x020a4d6c
/* IArray<s16>: deleting destructor */
void *IArrayS16_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a4d80
/* IArray<s16>: complete-object destructor */
void IArrayS16_Dtor(void *self) {}

// 0x020a4d84
template <> int Array<Item, 54>::Offset() const { return 0; }

// 0x020a4d8c
template <> const Item &Array<Item, 54>::At(int i) const { return m[i]; }

// 0x020a4d98
template <> int Array<Item, 54>::Size() const { return 54; }

// 0x020a4da0
template <> const Item *Array<Item, 54>::End() const { return m + 54; }

// 0x020a4da8
template <> Item *Array<Item, 54>::End() { return m + 54; }

// 0x020a4db0
template <> const Item *Array<Item, 54>::Begin() const { return m; }

// 0x020a4db8
template <> Item *Array<Item, 54>::Begin() { return m; }

// 0x020a4dc0
/* Array<Item, 54>: constructor */
void ArrayItemx54_Construct(void *self) {
    *(void **)self = data_0218a008;
}

// 0x020a4dd0
template <> int Array<u8, 48>::Offset() const { return 0; }

// 0x020a4dd8
template <> int Array<u8, 48>::Size() const { return 48; }

// 0x020a4de0
template <> u8 *Array<u8, 48>::End() { return m + 48; }

// 0x020a4de8
template <> int Array<u32, 4>::Offset() const { return 0; }

// 0x020a4df0
template <> int Array<u32, 4>::Size() const { return 4; }

// 0x020a4df8
template <> u32 *Array<u32, 4>::End() { return m + 4; }

// 0x020a4e00
template <> int Array<s16, 44>::Offset() const { return 0; }

// 0x020a4e08
template <> int Array<s16, 44>::Size() const { return 44; }

// 0x020a4e10
template <> s16 *Array<s16, 44>::End() { return m + 44; }

// 0x020a4e18
template <> int Array<Item, 162>::Offset() const { return 0; }

// 0x020a4e20
template <> const Item &Array<Item, 162>::At(int i) const { return m[i]; }

// 0x020a4e2c
template <> int Array<Item, 162>::Size() const { return 162; }

// 0x020a4e34
template <> const Item *Array<Item, 162>::End() const { return m + 162; }

// 0x020a4e3c
template <> Item *Array<Item, 162>::End() { return m + 162; }

// 0x020a4e44
template <> const Item *Array<Item, 162>::Begin() const { return m; }

// 0x020a4e4c
template <> Item *Array<Item, 162>::Begin() { return m; }

// 0x020a4e54
/* Array<Item, 162>: constructor */
void ArrayItemx162_Construct(void *self) {
    *(void **)self = data_02189fc8;
}

// 0x020a4e64
template <> int Array<Item, 30>::Offset() const { return 0; }

// 0x020a4e6c
template <> const Item &Array<Item, 30>::At(int i) const { return m[i]; }

// 0x020a4e78
template <> Item &Array<Item, 30>::At(int i) { return m[i]; }

// 0x020a4e84
template <> int Array<Item, 30>::Size() const { return 30; }

// 0x020a4e8c
template <> const Item *Array<Item, 30>::End() const { return m + 30; }

// 0x020a4e94
template <> Item *Array<Item, 30>::End() { return m + 30; }

// 0x020a4e9c
template <> const Item *Array<Item, 30>::Begin() const { return m; }

// 0x020a4ea4
template <> Item *Array<Item, 30>::Begin() { return m; }

// 0x020a4eac
/* Array<Item, 30>: constructor */
void ArrayItem30_Construct(void *self) {
    *(void **)self = vtbl_ArrayItem30;
}

// 0x020a4ebc
template <> int Array<Item, 256>::Offset() const { return 0; }

// 0x020a4ec4
template <> const Item &Array<Item, 256>::At(int i) const { return m[i]; }

// 0x020a4ed0
template <> Item &Array<Item, 256>::At(int i) { return m[i]; }

// 0x020a4edc
template <> int Array<Item, 256>::Size() const { return 256; }

// 0x020a4ee4
template <> const Item *Array<Item, 256>::End() const { return m + 256; }

// 0x020a4ef0
template <> Item *Array<Item, 256>::End() { return m + 256; }

// 0x020a4efc
template <> const Item *Array<Item, 256>::Begin() const { return m; }

// 0x020a4f04
template <> Item *Array<Item, 256>::Begin() { return m; }

// 0x020a4f0c
/* Array<Item, 256>: constructor */
void ArrayItemx256_Construct(void *self) {
    *(void **)self = vtbl_ArrayItemx256;
}

// 0x020a4f1c
template <> int BitArray<23>::WordCount() const { return 1; }

// 0x020a4f24
template <> const u32 *BitArray<23>::Data() const { return m; }

// 0x020a4f2c
template <> int BitArray<23>::Count() const { return 23; }

// 0x020a4f34
template <> int BitArray<23>::Offset() const { return 0; }

// 0x020a4f3c
template <> int BitArray<80>::WordCount() const { return 3; }

// 0x020a4f44
template <> const u32 *BitArray<80>::Data() const { return m; }

// 0x020a4f4c
template <> int BitArray<80>::Count() const { return 80; }

// 0x020a4f54
template <> int BitArray<80>::Offset() const { return 0; }

// 0x020a4f5c
template <> int BitArray<140>::WordCount() const { return 5; }

// 0x020a4f64
template <> const u32 *BitArray<140>::Data() const { return m; }

// 0x020a4f6c
template <> int BitArray<140>::Count() const { return 140; }

// 0x020a4f74
template <> int BitArray<140>::Offset() const { return 0; }

// 0x020a4f7c
template <> int BitArray<19782>::WordCount() const { return 619; }

// 0x020a4f88
template <> const u32 *BitArray<19782>::Data() const { return m; }

// 0x020a4f90
template <> int BitArray<19782>::Count() const { return 19782; }

// 0x020a4f9c
template <> int BitArray<19782>::Offset() const { return 0; }

// 0x020a4fa4
template <> int BitArray<3040>::WordCount() const { return 95; }

// 0x020a4fac
template <> const u32 *BitArray<3040>::Data() const { return m; }

// 0x020a4fb4
template <> int BitArray<3040>::Count() const { return 3040; }

// 0x020a4fbc
template <> int BitArray<3040>::Offset() const { return 0; }

// 0x020a4fc4
template <> int BitArray<1296>::WordCount() const { return 41; }

// 0x020a4fcc
template <> const u32 *BitArray<1296>::Data() const { return m; }

// 0x020a4fd4
template <> int BitArray<1296>::Count() const { return 1296; }

// 0x020a4fdc
template <> int BitArray<1296>::Offset() const { return 0; }

// 0x020a4fe4
template <> int BitArray<104>::WordCount() const { return 4; }

// 0x020a4fec
template <> const u32 *BitArray<104>::Data() const { return m; }

// 0x020a4ff4
template <> int BitArray<104>::Count() const { return 104; }

// 0x020a4ffc
template <> int BitArray<104>::Offset() const { return 0; }

// 0x020a5004
template <> int BitArray<45>::WordCount() const { return 2; }

// 0x020a500c
template <> const u32 *BitArray<45>::Data() const { return m; }

// 0x020a5014
template <> int BitArray<45>::Count() const { return 45; }

// 0x020a501c
template <> int BitArray<45>::Offset() const { return 0; }

// 0x020a5024
template <> int BitArray<7>::WordCount() const { return 1; }

// 0x020a502c
template <> const u32 *BitArray<7>::Data() const { return m; }

// 0x020a5034
template <> int BitArray<7>::Count() const { return 7; }

// 0x020a503c
template <> int BitArray<7>::Offset() const { return 0; }

// 0x020a5044
/* Singleton base of GameData: base-object destructor */
void *GameDataBase_Destroy(void *self) {
    g_GameData = 0;
    return self;
}

// 0x020a5058
/* Singleton base of GameData: constructor, registers the instance */
void GameDataBase_Init(void *self) {
    *(void **)self = data_02189ff8;
    g_GameData = (GameData *)self;
}

// 0x020a5074
/* IArray<Item>: complete-object destructor */
void IArrayItem_Dtor(void *self) {}

// 0x020a5078
/* IArray<Item>: deleting destructor */
void *IArrayItem_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a508c
template <> const u8 *Array<u8, 48>::End() const { return m + 48; }

// 0x020a5094
template <> const u8 *Array<u8, 48>::Begin() const { return m; }

// 0x020a509c
template <> u8 *Array<u8, 48>::Begin() { return m; }

// 0x020a50a4
template <> const u32 *Array<u32, 4>::End() const { return m + 4; }

// 0x020a50ac
template <> const u32 *Array<u32, 4>::Begin() const { return m; }

// 0x020a50b4
template <> u32 *Array<u32, 4>::Begin() { return m; }

// 0x020a50bc
template <> const s16 *Array<s16, 44>::End() const { return m + 44; }

// 0x020a50c4
template <> const s16 *Array<s16, 44>::Begin() const { return m; }

// 0x020a50cc
template <> s16 *Array<s16, 44>::Begin() { return m; }

// 0x020a50d4
/* Array<Item, 256>: complete-object destructor */
void ArrayItemx256_Dtor(void *self) {}

// 0x020a50d8
/* Array<Item, 256>: deleting destructor */
void *ArrayItemx256_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a50ec
/* Array<Item, 30>: complete-object destructor */
void ArrayItem30_Dtor(void *self) {}

// 0x020a50f0
/* Array<Item, 30>: deleting destructor */
void *ArrayItem30_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Date_EmptyDtor(void);
void _ZN4DateD0Ev(void);
void _ZNK4Date7GetTimeEv(void);
void _ZN4Date7SetTimeEj(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void _ZN6BitRefD1Ev(void);
void _ZN6BitRefD0Ev(void);
void GameData_Destroy(void);
void GameData_Delete(void);
void ItemArray256_Dtor(void);
void ItemArray256_DeletingDtor(void);
void _ZN5ArrayI4ItemLi256EE5BeginEv(void);
void _ZNK5ArrayI4ItemLi256EE5BeginEv(void);
void _ZN5ArrayI4ItemLi256EE3EndEv(void);
void _ZNK5ArrayI4ItemLi256EE3EndEv(void);
void _ZNK5ArrayI4ItemLi256EE4SizeEv(void);
void _ZN5ArrayI4ItemLi256EE2AtEi(void);
void _ZNK5ArrayI4ItemLi256EE2AtEi(void);
void _ZNK5ArrayI4ItemLi256EE6OffsetEv(void);
void ItemArray30_Dtor(void);
void ItemArray30_DeletingDtor(void);
void _ZN5ArrayI4ItemLi30EE5BeginEv(void);
void _ZNK5ArrayI4ItemLi30EE5BeginEv(void);
void _ZN5ArrayI4ItemLi30EE3EndEv(void);
void _ZNK5ArrayI4ItemLi30EE3EndEv(void);
void _ZNK5ArrayI4ItemLi30EE4SizeEv(void);
void _ZN5ArrayI4ItemLi30EE2AtEi(void);
void _ZNK5ArrayI4ItemLi30EE2AtEi(void);
void _ZNK5ArrayI4ItemLi30EE6OffsetEv(void);
void ItemArray162_Dtor(void);
void ItemArray162_DeletingDtor(void);
void _ZN5ArrayI4ItemLi162EE5BeginEv(void);
void _ZNK5ArrayI4ItemLi162EE5BeginEv(void);
void _ZN5ArrayI4ItemLi162EE3EndEv(void);
void _ZNK5ArrayI4ItemLi162EE3EndEv(void);
void _ZNK5ArrayI4ItemLi162EE4SizeEv(void);
void ItemArray162_At(void);
void _ZNK5ArrayI4ItemLi162EE2AtEi(void);
void _ZNK5ArrayI4ItemLi162EE6OffsetEv(void);
void BitArray45_Dtor(void);
void BitArray45_DeletingDtor(void);
void _ZNK8BitArrayILi45EE6OffsetEv(void);
void _ZNK8BitArrayILi45EE5CountEv(void);
void _ZNK8BitArrayILi45EE4DataEv(void);
void _ZN8BitArrayILi45EE4DataEv(void);
void _ZNK8BitArrayILi45EE9WordCountEv(void);
void BitArray7_Dtor(void);
void BitArray7_DeletingDtor(void);
void _ZNK8BitArrayILi7EE6OffsetEv(void);
void _ZNK8BitArrayILi7EE5CountEv(void);
void _ZNK8BitArrayILi7EE4DataEv(void);
void _ZN8BitArrayILi7EE4DataEv(void);
void _ZNK8BitArrayILi7EE9WordCountEv(void);
void ArrayS16x44_Dtor(void);
void ArrayS16x44_DeletingDtor(void);
void _ZN5ArrayIsLi44EE5BeginEv(void);
void _ZNK5ArrayIsLi44EE5BeginEv(void);
void _ZN5ArrayIsLi44EE3EndEv(void);
void _ZNK5ArrayIsLi44EE3EndEv(void);
void _ZNK5ArrayIsLi44EE4SizeEv(void);
void _ZN5ArrayIsLi44EE2AtEi(void);
void _ZNK5ArrayIsLi44EE2AtEi(void);
void _ZNK5ArrayIsLi44EE6OffsetEv(void);
void IArrayS16_Dtor(void);
void IArrayS16_DeletingDtor(void);
void ArrayU32x4_Dtor(void);
void ArrayU32x4_DeletingDtor(void);
void _ZN5ArrayIjLi4EE5BeginEv(void);
void _ZNK5ArrayIjLi4EE5BeginEv(void);
void _ZN5ArrayIjLi4EE3EndEv(void);
void _ZNK5ArrayIjLi4EE3EndEv(void);
void _ZNK5ArrayIjLi4EE4SizeEv(void);
void _ZN5ArrayIjLi4EE2AtEi(void);
void _ZNK5ArrayIjLi4EE2AtEi(void);
void _ZNK5ArrayIjLi4EE6OffsetEv(void);
void ArrayU8x48_Dtor(void);
void ArrayU8x48_DeletingDtor(void);
void _ZN5ArrayIhLi48EE5BeginEv(void);
void _ZNK5ArrayIhLi48EE5BeginEv(void);
void _ZN5ArrayIhLi48EE3EndEv(void);
void _ZNK5ArrayIhLi48EE3EndEv(void);
void _ZNK5ArrayIhLi48EE4SizeEv(void);
void _ZN5ArrayIhLi48EE2AtEi(void);
void _ZNK5ArrayIhLi48EE2AtEi(void);
void _ZNK5ArrayIhLi48EE6OffsetEv(void);
void BitArray104_Dtor(void);
void BitArray104_DeletingDtor(void);
void _ZNK8BitArrayILi104EE6OffsetEv(void);
void _ZNK8BitArrayILi104EE5CountEv(void);
void _ZNK8BitArrayILi104EE4DataEv(void);
void _ZN8BitArrayILi104EE4DataEv(void);
void _ZNK8BitArrayILi104EE9WordCountEv(void);
void BitArray1296_Dtor(void);
void BitArray1296_DeletingDtor(void);
void _ZNK8BitArrayILi1296EE6OffsetEv(void);
void _ZNK8BitArrayILi1296EE5CountEv(void);
void _ZNK8BitArrayILi1296EE4DataEv(void);
void _ZN8BitArrayILi1296EE4DataEv(void);
void _ZNK8BitArrayILi1296EE9WordCountEv(void);
void BitArray3040_Dtor(void);
void BitArray3040_DeletingDtor(void);
void _ZNK8BitArrayILi3040EE6OffsetEv(void);
void _ZNK8BitArrayILi3040EE5CountEv(void);
void _ZNK8BitArrayILi3040EE4DataEv(void);
void _ZN8BitArrayILi3040EE4DataEv(void);
void _ZNK8BitArrayILi3040EE9WordCountEv(void);
void BitArray19782_Dtor(void);
void BitArray19782_DeletingDtor(void);
void _ZNK8BitArrayILi19782EE6OffsetEv(void);
void _ZNK8BitArrayILi19782EE5CountEv(void);
void _ZNK8BitArrayILi19782EE4DataEv(void);
void _ZN8BitArrayILi19782EE4DataEv(void);
void _ZNK8BitArrayILi19782EE9WordCountEv(void);
void ItemArray54_Dtor(void);
void ItemArray54_DeletingDtor(void);
void _ZN5ArrayI4ItemLi54EE5BeginEv(void);
void _ZNK5ArrayI4ItemLi54EE5BeginEv(void);
void _ZN5ArrayI4ItemLi54EE3EndEv(void);
void _ZNK5ArrayI4ItemLi54EE3EndEv(void);
void _ZNK5ArrayI4ItemLi54EE4SizeEv(void);
void ItemArray54_At(void);
void _ZNK5ArrayI4ItemLi54EE2AtEi(void);
void _ZNK5ArrayI4ItemLi54EE6OffsetEv(void);
void BitArray140_Dtor(void);
void BitArray140_DeletingDtor(void);
void _ZNK8BitArrayILi140EE6OffsetEv(void);
void _ZNK8BitArrayILi140EE5CountEv(void);
void _ZNK8BitArrayILi140EE4DataEv(void);
void _ZN8BitArrayILi140EE4DataEv(void);
void _ZNK8BitArrayILi140EE9WordCountEv(void);
void BitArray80_Dtor(void);
void BitArray80_DeletingDtor(void);
void _ZNK8BitArrayILi80EE6OffsetEv(void);
void _ZNK8BitArrayILi80EE5CountEv(void);
void _ZNK8BitArrayILi80EE4DataEv(void);
void _ZN8BitArrayILi80EE4DataEv(void);
void _ZNK8BitArrayILi80EE9WordCountEv(void);
void Vt0217963c_Dtor(void);
void Vt0217963c_DeletingDtor(void);
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
void BitArray23_Dtor(void);
void BitArray23_DeletingDtor(void);
void _ZNK8BitArrayILi23EE6OffsetEv(void);
void _ZNK8BitArrayILi23EE5CountEv(void);
void _ZNK8BitArrayILi23EE4DataEv(void);
void _ZN8BitArrayILi23EE4DataEv(void);
void _ZNK8BitArrayILi23EE9WordCountEv(void);
void IArrayItem_Dtor(void);
void IArrayItem_DeletingDtor(void);
void ArrayItemx256_Dtor(void);
void ArrayItemx256_DeletingDtor(void);
void ArrayItem30_Dtor(void);
void ArrayItem30_DeletingDtor(void);
#pragma explicit_zero_data on
// not a text: the largest size FishRecord_Add stores
extern const U8Table<4> s_FishSizeMax = { {
    255,   0,   0,   0,
} };
// the catch counters stop here (999999999)
extern const u32 s_FishCountMax = 0x3B9ACA00;
// sizes of the catches 0x33..0x39 (GameRecords::flags), returned by FishRecord_GetBestSize
extern const U8Table<8> s_FishGiantSizes = { {
      0, 150, 100, 120,  80, 155,  50,   0,
} };
extern const NewGameData s_NewGameData = {
    { 0, 100, 100, 0, 500, 0, { 65535, 255 }, { 65535, 255 }, { 65535, 255 }, 0xFFFFFFFF, 0, 100, { 0, 0 } },
    { { 0x004, 0, 1 }, { 0x000, 0, 1 }, { 0x003, 0, 1 }, { 0x002, 0, 1 }, { 0x005, 0, 1 }, { 0x0C7, 0, 2 }, { 0x12F, 0, 1 }, { 0x126, 0, 1 } },
    { { 256, 192 }, { 404, 532 }, { 792, 264 }, { 1234, 188 }, { 292, 138 }, { 976, 246 }, { 538, 190 }, { 538, 270 }, { 266, 216 } },
};
// limits of GameVar_Clamp, per variable kind
int s_GameVarU32Of_C0_Max = 0x3B9ACA00;
int s_GameVarU32Of_C0_Min = 0;
int s_GameVarU8_Max = 255;
int s_GameVarU8_Min = 0;
int s_GameVarS16_Max = 32767;
int s_GameVarS16_Min = -32768;
int s_GameVarU32_Max = 0x7FFFFFFF;
int s_GameVarU32_Min = 0;
// copies of the Date, PureVirtualBase and BitRef vtables, not referenced
u8 *data_02189ba0[] = {
                                 NULL,                              NULL,
                 (u8 *)Date_EmptyDtor,                (u8 *)_ZN4DateD0Ev,
            (u8 *)_ZNK4Date7GetTimeEv,          (u8 *)_ZN4Date7SetTimeEj,
                                 NULL,                              NULL,
    (u8 *)_ZN2vt15PureVirtualBaseD1Ev, (u8 *)_ZN2vt15PureVirtualBaseD0Ev,
                                 NULL,                              NULL,
                                 NULL,                              NULL,
                 (u8 *)_ZN6BitRefD1Ev,              (u8 *)_ZN6BitRefD0Ev,
};
GameVarDefaults s_GameVarDefaults = { 0, 0, -1, 51, 1, 0 };
u32 data_02189bf0[] = {
    0, 0,
};
void *vtbl_GameData[] = {
    (void *)GameData_Destroy, (void *)GameData_Delete, NULL,
    NULL,
};
void *vtbl_ItemArray256[] = {
    (void *)ItemArray256_Dtor, (void *)ItemArray256_DeletingDtor, (void *)_ZN5ArrayI4ItemLi256EE5BeginEv,
    (void *)_ZNK5ArrayI4ItemLi256EE5BeginEv, (void *)_ZN5ArrayI4ItemLi256EE3EndEv, (void *)_ZNK5ArrayI4ItemLi256EE3EndEv,
    (void *)_ZNK5ArrayI4ItemLi256EE4SizeEv, (void *)_ZN5ArrayI4ItemLi256EE2AtEi, (void *)_ZNK5ArrayI4ItemLi256EE2AtEi,
    (void *)_ZNK5ArrayI4ItemLi256EE6OffsetEv, NULL, NULL,
};
void *vtbl_ItemArray30[] = {
    (void *)ItemArray30_Dtor, (void *)ItemArray30_DeletingDtor, (void *)_ZN5ArrayI4ItemLi30EE5BeginEv,
    (void *)_ZNK5ArrayI4ItemLi30EE5BeginEv, (void *)_ZN5ArrayI4ItemLi30EE3EndEv, (void *)_ZNK5ArrayI4ItemLi30EE3EndEv,
    (void *)_ZNK5ArrayI4ItemLi30EE4SizeEv, (void *)_ZN5ArrayI4ItemLi30EE2AtEi, (void *)_ZNK5ArrayI4ItemLi30EE2AtEi,
    (void *)_ZNK5ArrayI4ItemLi30EE6OffsetEv, NULL, NULL,
};
void *vtbl_ItemArray162[] = {
    (void *)ItemArray162_Dtor, (void *)ItemArray162_DeletingDtor, (void *)_ZN5ArrayI4ItemLi162EE5BeginEv,
    (void *)_ZNK5ArrayI4ItemLi162EE5BeginEv, (void *)_ZN5ArrayI4ItemLi162EE3EndEv, (void *)_ZNK5ArrayI4ItemLi162EE3EndEv,
    (void *)_ZNK5ArrayI4ItemLi162EE4SizeEv, (void *)ItemArray162_At, (void *)_ZNK5ArrayI4ItemLi162EE2AtEi,
    (void *)_ZNK5ArrayI4ItemLi162EE6OffsetEv, NULL, NULL,
};
void *vtbl_BitArray45[] = {
    (void *)BitArray45_Dtor, (void *)BitArray45_DeletingDtor, (void *)_ZNK8BitArrayILi45EE6OffsetEv,
    (void *)_ZNK8BitArrayILi45EE5CountEv, (void *)_ZNK8BitArrayILi45EE4DataEv, (void *)_ZN8BitArrayILi45EE4DataEv,
    (void *)_ZNK8BitArrayILi45EE9WordCountEv, NULL, NULL,
};
void *vtbl_BitArray7[] = {
    (void *)BitArray7_Dtor, (void *)BitArray7_DeletingDtor, (void *)_ZNK8BitArrayILi7EE6OffsetEv,
    (void *)_ZNK8BitArrayILi7EE5CountEv, (void *)_ZNK8BitArrayILi7EE4DataEv, (void *)_ZN8BitArrayILi7EE4DataEv,
    (void *)_ZNK8BitArrayILi7EE9WordCountEv, NULL, NULL,
};
void *vtbl_ArrayS16x44[] = {
    (void *)ArrayS16x44_Dtor, (void *)ArrayS16x44_DeletingDtor, (void *)_ZN5ArrayIsLi44EE5BeginEv,
    (void *)_ZNK5ArrayIsLi44EE5BeginEv, (void *)_ZN5ArrayIsLi44EE3EndEv, (void *)_ZNK5ArrayIsLi44EE3EndEv,
    (void *)_ZNK5ArrayIsLi44EE4SizeEv, (void *)_ZN5ArrayIsLi44EE2AtEi, (void *)_ZNK5ArrayIsLi44EE2AtEi,
    (void *)_ZNK5ArrayIsLi44EE6OffsetEv, NULL, NULL,
    (void *)IArrayS16_Dtor, (void *)IArrayS16_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
};
void *vtbl_ArrayU32x4[] = {
    (void *)ArrayU32x4_Dtor, (void *)ArrayU32x4_DeletingDtor, (void *)_ZN5ArrayIjLi4EE5BeginEv,
    (void *)_ZNK5ArrayIjLi4EE5BeginEv, (void *)_ZN5ArrayIjLi4EE3EndEv, (void *)_ZNK5ArrayIjLi4EE3EndEv,
    (void *)_ZNK5ArrayIjLi4EE4SizeEv, (void *)_ZN5ArrayIjLi4EE2AtEi, (void *)_ZNK5ArrayIjLi4EE2AtEi,
    (void *)_ZNK5ArrayIjLi4EE6OffsetEv, NULL, NULL,
};
void *vtbl_ArrayU8x48[] = {
    (void *)ArrayU8x48_Dtor, (void *)ArrayU8x48_DeletingDtor, (void *)_ZN5ArrayIhLi48EE5BeginEv,
    (void *)_ZNK5ArrayIhLi48EE5BeginEv, (void *)_ZN5ArrayIhLi48EE3EndEv, (void *)_ZNK5ArrayIhLi48EE3EndEv,
    (void *)_ZNK5ArrayIhLi48EE4SizeEv, (void *)_ZN5ArrayIhLi48EE2AtEi, (void *)_ZNK5ArrayIhLi48EE2AtEi,
    (void *)_ZNK5ArrayIhLi48EE6OffsetEv, NULL, NULL,
};
void *vtbl_BitArray104[] = {
    (void *)BitArray104_Dtor, (void *)BitArray104_DeletingDtor, (void *)_ZNK8BitArrayILi104EE6OffsetEv,
    (void *)_ZNK8BitArrayILi104EE5CountEv, (void *)_ZNK8BitArrayILi104EE4DataEv, (void *)_ZN8BitArrayILi104EE4DataEv,
    (void *)_ZNK8BitArrayILi104EE9WordCountEv, NULL, NULL,
};
void *vtbl_BitArray1296[] = {
    (void *)BitArray1296_Dtor, (void *)BitArray1296_DeletingDtor, (void *)_ZNK8BitArrayILi1296EE6OffsetEv,
    (void *)_ZNK8BitArrayILi1296EE5CountEv, (void *)_ZNK8BitArrayILi1296EE4DataEv, (void *)_ZN8BitArrayILi1296EE4DataEv,
    (void *)_ZNK8BitArrayILi1296EE9WordCountEv, NULL, NULL,
};
void *vtbl_BitArray3040[] = {
    (void *)BitArray3040_Dtor, (void *)BitArray3040_DeletingDtor, (void *)_ZNK8BitArrayILi3040EE6OffsetEv,
    (void *)_ZNK8BitArrayILi3040EE5CountEv, (void *)_ZNK8BitArrayILi3040EE4DataEv, (void *)_ZN8BitArrayILi3040EE4DataEv,
    (void *)_ZNK8BitArrayILi3040EE9WordCountEv, NULL, NULL,
};
void *vtbl_BitArray19782[] = {
    (void *)BitArray19782_Dtor, (void *)BitArray19782_DeletingDtor, (void *)_ZNK8BitArrayILi19782EE6OffsetEv,
    (void *)_ZNK8BitArrayILi19782EE5CountEv, (void *)_ZNK8BitArrayILi19782EE4DataEv, (void *)_ZN8BitArrayILi19782EE4DataEv,
    (void *)_ZNK8BitArrayILi19782EE9WordCountEv, NULL, NULL,
};
void *vtbl_ItemArray54[] = {
    (void *)ItemArray54_Dtor, (void *)ItemArray54_DeletingDtor, (void *)_ZN5ArrayI4ItemLi54EE5BeginEv,
    (void *)_ZNK5ArrayI4ItemLi54EE5BeginEv, (void *)_ZN5ArrayI4ItemLi54EE3EndEv, (void *)_ZNK5ArrayI4ItemLi54EE3EndEv,
    (void *)_ZNK5ArrayI4ItemLi54EE4SizeEv, (void *)ItemArray54_At, (void *)_ZNK5ArrayI4ItemLi54EE2AtEi,
    (void *)_ZNK5ArrayI4ItemLi54EE6OffsetEv, NULL, NULL,
};
void *vtbl_BitArray140[] = {
    (void *)BitArray140_Dtor, (void *)BitArray140_DeletingDtor, (void *)_ZNK8BitArrayILi140EE6OffsetEv,
    (void *)_ZNK8BitArrayILi140EE5CountEv, (void *)_ZNK8BitArrayILi140EE4DataEv, (void *)_ZN8BitArrayILi140EE4DataEv,
    (void *)_ZNK8BitArrayILi140EE9WordCountEv, NULL, NULL,
};
void *vtbl_BitArray80[] = {
    (void *)BitArray80_Dtor, (void *)BitArray80_DeletingDtor, (void *)_ZNK8BitArrayILi80EE6OffsetEv,
    (void *)_ZNK8BitArrayILi80EE5CountEv, (void *)_ZNK8BitArrayILi80EE4DataEv, (void *)_ZN8BitArrayILi80EE4DataEv,
    (void *)_ZNK8BitArrayILi80EE9WordCountEv, NULL, NULL,
    (void *)Vt0217963c_Dtor, (void *)Vt0217963c_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
};
void *vtbl_BitArray23[] = {
    (void *)BitArray23_Dtor, (void *)BitArray23_DeletingDtor, (void *)_ZNK8BitArrayILi23EE6OffsetEv,
    (void *)_ZNK8BitArrayILi23EE5CountEv, (void *)_ZNK8BitArrayILi23EE4DataEv, (void *)_ZN8BitArrayILi23EE4DataEv,
    (void *)_ZNK8BitArrayILi23EE9WordCountEv, NULL, NULL,
    (void *)IArrayItem_Dtor, (void *)IArrayItem_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL, NULL, NULL,
};
void *vtbl_ArrayItemx256[] = {
    (void *)ArrayItemx256_Dtor, (void *)ArrayItemx256_DeletingDtor, (void *)_ZN5ArrayI4ItemLi256EE5BeginEv,
    (void *)_ZNK5ArrayI4ItemLi256EE5BeginEv, (void *)_ZN5ArrayI4ItemLi256EE3EndEv, (void *)_ZNK5ArrayI4ItemLi256EE3EndEv,
    (void *)_ZNK5ArrayI4ItemLi256EE4SizeEv, (void *)_ZN5ArrayI4ItemLi256EE2AtEi, (void *)_ZNK5ArrayI4ItemLi256EE2AtEi,
    (void *)_ZNK5ArrayI4ItemLi256EE6OffsetEv, NULL, NULL,
};
void *vtbl_ArrayItem30[] = {
    (void *)ArrayItem30_Dtor, (void *)ArrayItem30_DeletingDtor, (void *)_ZN5ArrayI4ItemLi30EE5BeginEv,
    (void *)_ZNK5ArrayI4ItemLi30EE5BeginEv, (void *)_ZN5ArrayI4ItemLi30EE3EndEv, (void *)_ZNK5ArrayI4ItemLi30EE3EndEv,
    (void *)_ZNK5ArrayI4ItemLi30EE4SizeEv, (void *)_ZN5ArrayI4ItemLi30EE2AtEi, (void *)_ZNK5ArrayI4ItemLi30EE2AtEi,
    (void *)_ZNK5ArrayI4ItemLi30EE6OffsetEv,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
