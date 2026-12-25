/*
 * The script VM's stack helpers for the natives and ScriptRunner::CallNative, the natives every
 * ScriptRunner knows (wait, goto_script, context/arguments, random numbers, text slots, music and
 * sound, fades, event flags, the clock, items, villager / animal records, game variables; native ids
 * and their script-side names: docs/systems/scripts-events.md). The field scene's dispatcher
 * (_ZN2vt10FieldScene10CallNativeEi, src/script_native_game.cpp) handles the scene natives and forwards the rest here.
 *
 * mwcc notes: stack objects are laid out per category - 12-byte named objects (number buffers,
 * views, accessor objects), the other named locals, then the temporaries (clock accessors,
 * initialised items, storage views, NpcRef / Date results), then the locals of inline functions
 * (the entity range tests' id copies) - each group in source order.
 */

#include "game/ScriptVM.h"
#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/StateMachine.h"
#include "game/item.h"
#include "game/inventory.h"
#include "game/npc.h"
#include "game/AnimalRef.h"

bool GetEventFlag(u32 id);
void SetEventFlag(u32 id, bool value);
u32 GetMoney();
u32 GetMedals();
bool Collection_HasFlag(u32 index);
void Collection_SetFlag(u32 index);

/* Entity status accessor built by SpriteRef_Init (entity ids 0x53..0xAE), see ListMenu.h SpriteRef. */
class ScriptSpriteData {
public:
    virtual ~ScriptSpriteData();
    virtual int GetValue();          /* slot 2 (0x08): friendship-like value */
    virtual void SetValue(int v);    /* slot 3 (0x0C) */
    virtual int vfunc10();
    virtual int vfunc14();
    virtual int vfunc18();
    virtual int vfunc1C();
    virtual int GetFlag2();          /* slot 8 (0x20) */
    virtual int GetFlag0();          /* slot 9 (0x24) */
    virtual int GetFlag1();          /* slot 10 (0x28) */

    int id;  /* 0x4 */
};

struct ScriptSpriteRef {
    void *vtable;      /* 0x0 */
    void *dataVtable;  /* 0x4 */
    int id;            /* 0x8 */

    ScriptSpriteData *Data() { return (ScriptSpriteData *)&dataVtable; }
};

/* .rodata of this TU (s_ScriptRunner_CallNative_0..0x0216F77C); +0xF4: templates of the natives' Item initializers. */
struct ScriptRodata {
    u8 unk0[0xf4];
    Item tmpl7D;  /* 0x0F4: {-, -, 1} */
    Item tmpl7E;  /* 0x0F8: {-, -, 1} */
    Item tmpl7F;  /* 0x0FC: {-, -, 1} */
    Item tmpl80;  /* 0x100: {-, -, 1} */
    Item tmpl81;  /* 0x104: {-, -, 99} */
    Item tmpl82;  /* 0x108: {-, -, 1} */
};

/* Fill bytes of the number text buffers (s_ScriptRunner_CallNative_1 + 0x48 / 0x49). */
struct ScriptData0218ca10 {
    u8 unk0[0x48];
    u8 fillNum;   /* 0x48 */
    u8 fillNum2;  /* 0x49 */
};

/*
 * Item temporary copy-constructed from one of the templates above and filled in: what mwcc makes of
 * an aggregate initializer {id, variant, const} (block copy of the constant template, then the
 * variable fields; the dead low-halfword copy is dropped).
 */
struct CopyItem : Item {
    CopyItem(const Item &tmpl, int itemId, int itemVariant) : Item(tmpl) {
        id = itemId;
        variant = itemVariant;
    }
};

struct VarItem : Item {
    VarItem(int itemId, int itemVariant, int n) {
        id = itemId;
        variant = itemVariant;
        unk3 = n;
    }
};

extern "C" {
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
ItemViewObj *FridgeView_Construct(ItemViewObj *self);
ItemViewObj *ToolBoxView_Construct(ItemViewObj *self);
ItemViewObj *ShelfView_Construct(ItemViewObj *self);
ItemViewObj *BeautyBoxView_Construct(ItemViewObj *self);
void _ZN18ScopedRucksackViewD1Ev(RucksackViewObj *view);
void _ZN17ScopedStorageViewD1Ev(ItemViewObj *view);
}

/* Item container views as temporaries. */
struct RucksackView : RucksackViewObj {
    RucksackView() { RucksackView_Construct(this); }
    ~RucksackView() { _ZN18ScopedRucksackViewD1Ev(this); }
};
struct StorageView0 : ItemViewObj {
    StorageView0() { FridgeView_Construct(this); }
    ~StorageView0() { _ZN17ScopedStorageViewD1Ev(this); }
};
struct StorageView1 : ItemViewObj {
    StorageView1() { ToolBoxView_Construct(this); }
    ~StorageView1() { _ZN17ScopedStorageViewD1Ev(this); }
};
struct StorageView2 : ItemViewObj {
    StorageView2() { ShelfView_Construct(this); }
    ~StorageView2() { _ZN17ScopedStorageViewD1Ev(this); }
};
struct StorageView3 : ItemViewObj {
    StorageView3() { BeautyBoxView_Construct(this); }
    ~StorageView3() { _ZN17ScopedStorageViewD1Ev(this); }
};

/* Local HeapArray<char> (vtable vtbl_HeapArrayChar) with its inline constructor; Destroy() = dtor. */
struct ScriptNumBufBase {
    void *vtable;  /* 0x0 */
    ~ScriptNumBufBase() {}
};

extern "C" char vtbl_HeapArrayChar[];
extern "C" void *_Znam(u32 size);
extern "C" void _ZdaPv(void *p);
extern "C" void IArrayChar_DtorBody(void *self);

struct ScriptNumBuf : ScriptNumBufBase {
    int count;   /* 0x4 */
    char *data;  /* 0x8 */

    HeapArray<char> *Arr() { return (HeapArray<char> *)this; }
    ScriptNumBuf(int n) {
        vtable = vtbl_HeapArrayChar;
        count = n;
        data = NULL;
        data = (char *)_Znam(n);
    }
    void Destroy() {
        vtable = vtbl_HeapArrayChar;
        if (!Arr()->Offset()) {
            _ZdaPv(data);
            count = 0;
        }
        IArrayChar_DtorBody(this);
    }
};

/* Day stamp {vptr vtbl_DayStamp, u16 days} kept on the stack. */
struct ScriptDayStamp {
    void *vtable;
    u16 days;

    ScriptDayStamp(int year, int season, int day) : vtable(vtbl_DayStamp), days(year * 120 + season * 30 + day) {}
    ScriptDayStamp(u16 d) : vtable(vtbl_DayStamp), days(d) {}
    ~ScriptDayStamp() {}
};

extern "C" {

extern const ScriptRodata s_ScriptRunner_CallNative_0;
extern const Item s_EmptyItem;  /* empty item */
extern const ScriptData0218ca10 s_ScriptRunner_CallNative_1;
extern const int s_FarmAnimalIdLast;  /* 0x52: last farm animal */
extern const int s_VillagerIdLast;  /* 0x33: last villager */
extern const int s_StatusEntityIdFirst;  /* 0x53: first status entity */
extern const int s_VillagerIdFirst;  /* 1: first villager */
extern const int s_FarmAnimalIdFirst;  /* 0x37: first farm animal */
extern const int s_StatusEntityIdLast;  /* 0xAE: last status entity */
extern GameData *g_GameData;
BOOL ItemView54_HasRoom(const RucksackViewObj &view, const Item *item, int count);
int ItemView54_Add(const RucksackViewObj &view, const Item *item, int amount);
BOOL ItemView162_HasRoom(const ItemViewObj &view, const Item *item, int count);
int ItemView162_Add(const ItemViewObj &view, const Item *item, int amount);
int Num_DecimalBufSize(int n);
void Num_ToDec(IArray<char> *buf, int value);
void Num_ToDecWide(IArray<char> *buf, int value);
BOOL InRange_IntE(const int &v, const int &lo, const int &hi);
int GameVar_Get(int id);
void GameVar_Set(int id, int value);
DateObj Marriage_GetWeddingDate(int npc);
BOOL Building_GetOwnedBit(int index);
BOOL Item_Equals(const Item *a, const Item *b);
BOOL Script_ReturnTrue(const Item *item);
BOOL Item_IsFood(const Item *item);
int Item_GetGiftReaction(const Item *item, int entity);
int Marriage_GetSpouseValue2(void);
int Child_GetAffection(void);
void Npc_SetDate(int id, int year, int season, int day);
u16 Spouse_GetDate(void);
Item *Player_GetTool(void);
Item *Player_GetHeldItem(void);
Item *Player_GetAccessory(void);
BOOL Player_SetTool(const Item *item);
BOOL Player_SetHeldItem(const Item *item);
BOOL Player_SetAccessory(const Item *item);
BOOL Horse_IsRidden(void);
void TextSlot_Set(int slot, const char *text);
const char *ConsMsg_GetBlock0A(int index);
BOOL GameFlag_Test(int flag);
int Weather_GetToday(void);
int Weather_GetTomorrow(void);
void Fade_Start(s16 type, s16 screen, bool in);
BOOL Fade_IsActive(bool screen);
u32 Rand_Next32(void);
int Rand_Range(int a, int b);
BOOL Sound_LoadWaveArc(int bgm);
BOOL Sound_LoadGroup(int group);
int Sound_PlaySeq(int se, int player);
int Sound_StopSeq(int fadeFrames, int player);
void Sound_SaveHeapState(void);
void Sound_RestoreHeapState(void);
void Sound_LoadHeapState(int level);
BOOL Sound_PlayStream(int strm);
void Sound_StopStream(int fadeFrames);
int Sound_GetBgm(void);
int Letter_CountNew(void);
int Newspaper_CountNew(void);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
s32 ScriptVM_PopInt(ScriptVM *self);
const char *ScriptVM_PopString(ScriptVM *self);
void ScriptVM_Push(ScriptVM *self, s32 value);
void Rucksack_RemoveAll(const Item *item);
void Fridge_RemoveAll(const Item *item);
void ToolBox_RemoveAll(const Item *item);
void Shelf_RemoveAll(const Item *item);
void BeautyBox_RemoveAll(const Item *item);
int Rucksack_FindItem(const Item *item);
int ToolBox_FindItem(const Item *item);
int Fridge_FindItem(const Item *item);
int Shelf_FindItem(const Item *item);
int BeautyBox_FindItem(const Item *item);
void Rucksack_ClearSlot(int index);
void ToolBox_ClearSlot(int index);
void Fridge_ClearSlot(int index);
void Shelf_ClearSlot(int index);
void BeautyBox_ClearSlot(int index);
void *memset(void *dst, int c, u32 n);
ScriptSpriteRef *SpriteRef_Init(ScriptSpriteRef *self, int id);
ScriptSpriteRef *SpriteRef_Destroy(ScriptSpriteRef *self);

// 0x021280a0
const char *ScriptVM_PopString(ScriptVM *self) {
    u32 i = self->stack.Pop();
    if (i > self->numStrings) {
        return "Error";
    }
    return self->strData + self->strOffsets[i];
}

// 0x021280e0
void ScriptVM_Push(ScriptVM *self, s32 value) {
    self->stack.Push(value);
}

}  // extern "C"

/* Entity id classes (InRange_IntE = v in [lo, hi]). */
static inline BOOL IsVillager(int id) {
    return InRange_IntE(id, s_VillagerIdFirst, s_VillagerIdLast);
}
static inline BOOL IsStatusEntity(int id) {
    return InRange_IntE(id, s_StatusEntityIdFirst, s_StatusEntityIdLast);
}
static inline BOOL IsFarmAnimal(int id) {
    return InRange_IntE(id, s_FarmAnimalIdFirst, s_FarmAnimalIdLast);
}

/* Day of the year (season * 30 + day, 0-based). */
static inline u8 DayOfYear2(int season, int day) {
    return season * 30 + day;
}

/* The natives every ScriptRunner knows (0 = continue, 1 = yield; unknown ids return 0). */
// 0x02128100
int ScriptRunner::CallNative(int id) {
    switch (id) {
    case 2:
        waitFrames = ScriptVM_PopInt(this);
        waitCount = 0;
        break;
    case 3: {
        int index = ScriptVM_PopInt(this);
        ScriptMgr_RunScript(this, index, 0, 0, 0, 0, 0, 0, 0);
        break;
    }
    case 4: {
        int a0 = ScriptVM_PopInt(this);
        int index = ScriptVM_PopInt(this);
        ScriptMgr_RunScript(this, index, a0, 0, 0, 0, 0, 0, 0);
        break;
    }
    case 5: {
        int a1 = ScriptVM_PopInt(this);
        int a0 = ScriptVM_PopInt(this);
        int index = ScriptVM_PopInt(this);
        ScriptMgr_RunScript(this, index, a0, a1, 0, 0, 0, 0, 0);
        break;
    }
    case 6: {
        int a2 = ScriptVM_PopInt(this);
        int a1 = ScriptVM_PopInt(this);
        int a0 = ScriptVM_PopInt(this);
        int index = ScriptVM_PopInt(this);
        ScriptMgr_RunScript(this, index, a0, a1, a2, 0, 0, 0, 0);
        break;
    }
    case 7: {
        int a3 = ScriptVM_PopInt(this);
        int a2 = ScriptVM_PopInt(this);
        int a1 = ScriptVM_PopInt(this);
        int a0 = ScriptVM_PopInt(this);
        int index = ScriptVM_PopInt(this);
        ScriptMgr_RunScript(this, index, a0, a1, a2, a3, 0, 0, 0);
        break;
    }
    case 8: {
        int a4 = ScriptVM_PopInt(this);
        int a3 = ScriptVM_PopInt(this);
        int a2 = ScriptVM_PopInt(this);
        int a1 = ScriptVM_PopInt(this);
        int a0 = ScriptVM_PopInt(this);
        int index = ScriptVM_PopInt(this);
        ScriptMgr_RunScript(this, index, a0, a1, a2, a3, a4, 0, 0);
        break;
    }
    case 9: {
        int a5 = ScriptVM_PopInt(this);
        int a4 = ScriptVM_PopInt(this);
        int a3 = ScriptVM_PopInt(this);
        int a2 = ScriptVM_PopInt(this);
        int a1 = ScriptVM_PopInt(this);
        int a0 = ScriptVM_PopInt(this);
        int index = ScriptVM_PopInt(this);
        ScriptMgr_RunScript(this, index, a0, a1, a2, a3, a4, a5, 0);
        break;
    }
    case 0xa: {
        int a6 = ScriptVM_PopInt(this);
        int a5 = ScriptVM_PopInt(this);
        int a4 = ScriptVM_PopInt(this);
        int a3 = ScriptVM_PopInt(this);
        int a2 = ScriptVM_PopInt(this);
        int a1 = ScriptVM_PopInt(this);
        int a0 = ScriptVM_PopInt(this);
        int index = ScriptVM_PopInt(this);
        ScriptMgr_RunScript(this, index, a0, a1, a2, a3, a4, a5, a6);
        break;
    }
    case 0xb: {
        /* 1 if the event is the one the current context code stands for, 2 if its flag is set. */
        int r = 0;
        int ev = ScriptVM_PopInt(this);
        switch (ev) {
        case 0xd3:
            if (context == 0x1) {
                r = 1;
            }
            break;
        case 0x115:
            if (context == 0x2) {
                r = 1;
            }
            break;
        case 0xcc:
            if (context == 0x3) {
                r = 1;
            }
            break;
        case 0xcd:
            if (context == 0x4) {
                r = 1;
            }
            break;
        case 0xd2:
            if (context == 0x5) {
                r = 1;
            }
            break;
        case 0xd6:
            if (context == 0x6) {
                r = 1;
            }
            break;
        case 0xdc:
            if (context == 0x7) {
                r = 1;
            }
            break;
        case 0xe3:
            if (context == 0x8) {
                r = 1;
            }
            break;
        case 0xe7:
            if (context == 0x9) {
                r = 1;
            }
            break;
        case 0xe8:
            if (context == 0xa) {
                r = 1;
            }
            break;
        case 0xea:
            if (context == 0xb) {
                r = 1;
            }
            break;
        case 0xed:
            if (context == 0xc) {
                r = 1;
            }
            break;
        case 0xee:
            if (context == 0xd) {
                r = 1;
            }
            break;
        case 0xf3:
            if (context == 0xf) {
                r = 1;
            }
            break;
        case 0xfc:
            if (context == 0x10) {
                r = 1;
            }
            break;
        case 0x107:
            if (context == 0x11) {
                r = 1;
            }
            break;
        case 0x109:
            if (context == 0x12) {
                r = 1;
            }
            break;
        case 0x10b:
            if (context == 0x13) {
                r = 1;
            }
            break;
        case 0x10e:
            if (context == 0x14) {
                r = 1;
            }
            break;
        case 0x10f:
            if (context == 0x15) {
                r = 1;
            }
            break;
        case 0x110:
            if (context == 0x16) {
                r = 1;
            }
            break;
        case 0x111:
            if (context == 0x17) {
                r = 1;
            }
            break;
        case 0x112:
            if (context == 0x18) {
                r = 1;
            }
            break;
        case 0x113:
            if (context == 0x19) {
                r = 1;
            }
            break;
        case 0x114:
            if (context == 0x1a) {
                r = 1;
            }
            break;
        case 0x116:
            if (context == 0x1b) {
                r = 1;
            }
            break;
        case 0x119:
            if (context == 0x1c) {
                r = 1;
            }
            break;
        case 0x11b:
            if (context == 0x1d) {
                r = 1;
            }
            break;
        case 0x11c:
            if (context == 0x1e) {
                r = 1;
            }
            break;
        case 0x385:
            if (context == 0x1f) {
                r = 1;
            }
            break;
        case 0x387:
            if (context == 0x20) {
                r = 1;
            }
            break;
        case 0x38c:
            if (context == 0x22) {
                r = 1;
            }
            break;
        case 0x38d:
            if (context == 0x23) {
                r = 1;
            }
            break;
        case 0x229:
            if (context == 0x24) {
                r = 1;
            }
            break;
        case 0x22a:
            if (context == 0x25) {
                r = 1;
            }
            break;
        case 0x22b:
            if (context == 0x26) {
                r = 1;
            }
            break;
        case 0x22c:
            if (context == 0x27) {
                r = 1;
            }
            break;
        case 0x22d:
            if (context == 0x28) {
                r = 1;
            }
            break;
        case 0x22e:
            if (context == 0x29) {
                r = 1;
            }
            break;
        case 0x22f:
            if (context == 0x2a) {
                r = 1;
            }
            break;
        case 0x230:
            if (context == 0x2b) {
                r = 1;
            }
            break;
        case 0x231:
            if (context == 0x2c) {
                r = 1;
            }
            break;
        case 0x232:
            if (context == 0x2d) {
                r = 1;
            }
            break;
        case 0x233:
            if (context == 0x2e) {
                r = 1;
            }
            break;
        case 0x234:
            if (context == 0x2f) {
                r = 1;
            }
            break;
        case 0x235:
            if (context == 0x30) {
                r = 1;
            }
            break;
        case 0x236:
            if (context == 0x31) {
                r = 1;
            }
            break;
        case 0x237:
            if (context == 0x32) {
                r = 1;
            }
            break;
        case 0x238:
            if (context == 0x33) {
                r = 1;
            }
            break;
        case 0x239:
            if (context == 0x34) {
                r = 1;
            }
            break;
        case 0x23a:
            if (context == 0x35) {
                r = 1;
            }
            break;
        case 0x23b:
            if (context == 0x36) {
                r = 1;
            }
            break;
        case 0x23c:
            if (context == 0x37) {
                r = 1;
            }
            break;
        case 0x23d:
            if (context == 0x38) {
                r = 1;
            }
            break;
        case 0x23e:
            if (context == 0x39) {
                r = 1;
            }
            break;
        case 0x23f:
            if (context == 0x3a) {
                r = 1;
            }
            break;
        case 0x240:
            if (context == 0x3b) {
                r = 1;
            }
            break;
        case 0x241:
            if (context == 0x3c) {
                r = 1;
            }
            break;
        case 0x242:
            if (context == 0x3d) {
                r = 1;
            }
            break;
        case 0x243:
            if (context == 0x3e) {
                r = 1;
            }
            break;
        case 0x244:
            if (context == 0x3f) {
                r = 1;
            }
            break;
        case 0x245:
            if (context == 0x40) {
                r = 1;
            }
            break;
        case 0x246:
            if (context == 0x41) {
                r = 1;
            }
            break;
        case 0x247:
            if (context == 0x42) {
                r = 1;
            }
            break;
        case 0x248:
            if (context == 0x43) {
                r = 1;
            }
            break;
        case 0x249:
            if (context == 0x44) {
                r = 1;
            }
            break;
        case 0x25c:
            if (context == 0x45) {
                r = 1;
            }
            break;
        case 0x25d:
            if (context == 0x46) {
                r = 1;
            }
            break;
        case 0x25e:
            if (context == 0x47) {
                r = 1;
            }
            break;
        case 0x25f:
            if (context == 0x48) {
                r = 1;
            }
            break;
        case 0x260:
            if (context == 0x49) {
                r = 1;
            }
            break;
        case 0x261:
            if (context == 0x4a) {
                r = 1;
            }
            break;
        case 0x287:
            if (context == 0x4b) {
                r = 1;
            }
            break;
        case 0x2ad:
            if (context == 0x4c) {
                r = 1;
            }
            break;
        case 0x2ae:
            if (context == 0x4d) {
                r = 1;
            }
            break;
        case 0x2af:
            if (context == 0x4e) {
                r = 1;
            }
            break;
        case 0x2b0:
            if (context == 0x4f) {
                r = 1;
            }
            break;
        case 0x2b1:
            if (context == 0x50) {
                r = 1;
            }
            break;
        case 0x2b2:
            if (context == 0x51) {
                r = 1;
            }
            break;
        case 0x2b3:
            if (context == 0x52) {
                r = 1;
            }
            break;
        case 0x2b4:
            if (context == 0x53) {
                r = 1;
            }
            break;
        case 0x2b6:
            if (context == 0x54) {
                r = 1;
            }
            break;
        case 0x2b8:
            if (context == 0x55) {
                r = 1;
            }
            break;
        case 0x2ba:
            if (context == 0x56) {
                r = 1;
            }
            break;
        case 0x2bb:
            if (context == 0x57) {
                r = 1;
            }
            break;
        case 0x2bd:
            if (context == 0x58) {
                r = 1;
            }
            break;
        case 0x2be:
            if (context == 0x59) {
                r = 1;
            }
            break;
        case 0x2c0:
            if (context == 0x5a) {
                r = 1;
            }
            break;
        case 0x2c1:
            if (context == 0x5b) {
                r = 1;
            }
            break;
        case 0x2c3:
            if (context == 0x5c) {
                r = 1;
            }
            break;
        case 0x2c5:
            if (context == 0x5d) {
                r = 1;
            }
            break;
        case 0x2cd:
            if (context == 0x5e) {
                r = 1;
            }
            break;
        case 0x2ce:
            if (context == 0x5f) {
                r = 1;
            }
            break;
        case 0x2cf:
            if (context == 0x60) {
                r = 1;
            }
            break;
        case 0x2d1:
            if (context == 0x61) {
                r = 1;
            }
            break;
        case 0x2d4:
            if (context == 0x62) {
                r = 1;
            }
            break;
        case 0x2d5:
            if (context == 0x63) {
                r = 1;
            }
            break;
        case 0x2da:
            if (context == 0x64) {
                r = 1;
            }
            break;
        case 0x2db:
            if (context == 0x65) {
                r = 1;
            }
            break;
        case 0x2dc:
            if (context == 0x66) {
                r = 1;
            }
            break;
        case 0x2de:
            if (context == 0x67) {
                r = 1;
            }
            break;
        case 0x2df:
            if (context == 0x68) {
                r = 1;
            }
            break;
        case 0x2e0:
            if (context == 0x69) {
                r = 1;
            }
            break;
        case 0x2e1:
            if (context == 0x6a) {
                r = 1;
            }
            break;
        case 0x2e2:
            if (context == 0x6b) {
                r = 1;
            }
            break;
        case 0x2e3:
            if (context == 0x6c) {
                r = 1;
            }
            break;
        case 0x2e6:
            if (context == 0x6d) {
                r = 1;
            }
            break;
        case 0x2e7:
            if (context == 0x6e) {
                r = 1;
            }
            break;
        case 0x2f0:
            if (context == 0x6f) {
                r = 1;
            }
            break;
        case 0x2f2:
            if (context == 0x70) {
                r = 1;
            }
            break;
        case 0x2f6:
            if (context == 0x71) {
                r = 1;
            }
            break;
        case 0x2f8:
            if (context == 0x72) {
                r = 1;
            }
            break;
        case 0x2f9:
            if (context == 0x73) {
                r = 1;
            }
            break;
        case 0x2fa:
            if (context == 0x74) {
                r = 1;
            }
            break;
        case 0x2fe:
            if (context == 0x75) {
                r = 1;
            }
            break;
        case 0x2ff:
            if (context == 0x76) {
                r = 1;
            }
            break;
        case 0x308:
            if (context == 0x77) {
                r = 1;
            }
            break;
        case 0x311:
            if (context == 0x78) {
                r = 1;
            }
            break;
        case 0x4e1:
            if (context == 0x79) {
                r = 1;
            }
            break;
        case 0x4e5:
            if (context == 0x7a) {
                r = 1;
            }
            break;
        case 0x4e7:
            if (context == 0x7b) {
                r = 1;
            }
            break;
        case 0x4e8:
            if (context == 0x7c) {
                r = 1;
            }
            break;
        case 0x4ea:
            if (context == 0x7d) {
                r = 1;
            }
            break;
        case 0x4ed:
            if (context == 0x7e) {
                r = 1;
            }
            break;
        case 0x4f0:
            if (context == 0x7f) {
                r = 1;
            }
            break;
        case 0x4f1:
            if (context == 0x80) {
                r = 1;
            }
            break;
        case 0x4f3:
            if (context == 0x81) {
                r = 1;
            }
            break;
        case 0x4f6:
            if (context == 0x82) {
                r = 1;
            }
            break;
        case 0x4f7:
            if (context == 0x83) {
                r = 1;
            }
            break;
        case 0x4f8:
            if (context == 0x84) {
                r = 1;
            }
            break;
        case 0x4f9:
            if (context == 0x85) {
                r = 1;
            }
            break;
        case 0x4fb:
            if (context == 0x86) {
                r = 1;
            }
            break;
        case 0x4fc:
            if (context == 0x87) {
                r = 1;
            }
            break;
        case 0x4fd:
            if (context == 0x88) {
                r = 1;
            }
            break;
        case 0x4fe:
            if (context == 0x89) {
                r = 1;
            }
            break;
        case 0x4ff:
            if (context == 0x8a) {
                r = 1;
            }
            break;
        case 0x50d:
            if (context == 0x8b) {
                r = 1;
            }
            break;
        }
        if (r == 0 && GetEventFlag(ev)) {
            r = 2;
        }
        ScriptVM_Push(this, r);
        return 0;
    }
    case 0xc:
        ScriptVM_Push(this, context);
        return 0;
    case 0xd:
        context = ScriptVM_PopInt(this);
        return 0;
    case 0xe:
        ScriptVM_Push(this, args[ScriptVM_PopInt(this)]);
        return 0;
    case 0x10:
        ScriptVM_Push(this, Rand_Next32() & 0x7fffffff);
        return 0;
    case 0x11: {
        int b = ScriptVM_PopInt(this);
        int a = ScriptVM_PopInt(this);
        ScriptVM_Push(this, Rand_Range(b, a) & 0x7fffffff);
        return 0;
    }
    case 0x12:
        ScriptVM_Push(this, (ScriptVM_PopInt(this) + 2) & 3);
        return 0;
    case 0x3b: {
        const char *text = ScriptVM_PopString(this);
        TextSlot_Set(ScriptVM_PopInt(this), text);
        return 0;
    }
    case 0x3c: {
        int n = ScriptVM_PopInt(this);
        int slot = ScriptVM_PopInt(this);
        ScriptNumBuf buf(Num_DecimalBufSize(n) * 2 - 1);
        int size = buf.Arr()->Size();
        memset(buf.Arr()->Begin(), s_ScriptRunner_CallNative_1.fillNum, size);
        if (g_GameData->language == 0) {
            Num_ToDecWide(buf.Arr(), n);
        } else {
            Num_ToDec(buf.Arr(), n);
        }
        TextSlot_Set(slot, &buf.Arr()->At(0));
        buf.Destroy();
        return 0;
    }
    case 0x3d: {
        int n = ScriptVM_PopInt(this);
        int slot = ScriptVM_PopInt(this);
        ScriptNumBuf buf(Num_DecimalBufSize(n) * 2 - 1);
        int size = buf.Arr()->Size();
        memset(buf.Arr()->Begin(), s_ScriptRunner_CallNative_1.fillNum2, size);
        Num_ToDec(buf.Arr(), n);
        TextSlot_Set(slot, &buf.Arr()->At(0));
        buf.Destroy();
        return 0;
    }
    case 0x44: {
        /* map_param(map) */
        int map = ScriptVM_PopInt(this);
        int r = -1;
        switch (map) {
        case 0:
            r = 0x2d;
            break;
        case 1:
            r = 0x13;
            break;
        case 2:
            r = 0x18;
            break;
        case 3:
            r = 0x15;
            break;
        case 4:
            r = 0x34;
            break;
        case 5:
            r = 0x28;
            break;
        case 6:
            r = 0xd;
            break;
        case 7:
            r = 0xe;
            break;
        case 8:
            r = 0x12;
            break;
        case 9:
            r = 0x14;
            break;
        case 10:
            r = 0x7;
            break;
        case 11:
            r = 0x8;
            break;
        case 12:
            r = 0x9;
            break;
        case 13:
            r = 0xa;
            break;
        case 14:
            r = 0x6;
            break;
        case 15:
            r = 0xb;
            break;
        case 16:
            r = 0x38;
            break;
        case 17:
            r = 0x1b;
            break;
        case 18:
            r = 0x1c;
            break;
        case 19:
            r = 0x1d;
            break;
        case 20:
            r = 0x1e;
            break;
        case 21:
            r = 0x1f;
            break;
        case 22:
            r = 0x2;
            break;
        case 23:
            r = 0x3;
            break;
        case 24:
            r = 0x4;
            break;
        case 25:
            r = 0x26;
            break;
        case 26:
            r = 0x25;
            break;
        case 27:
            r = 0x27;
            break;
        case 28:
            r = 0x21;
            break;
        case 29:
            r = 0x22;
            break;
        case 30:
            r = 0x23;
            break;
        case 31:
            r = 0x24;
            break;
        case 32:
            r = 0x21;
            break;
        case 33:
            r = 0x22;
            break;
        case 34:
            r = 0x31;
            break;
        case 35:
            r = 0x1;
            break;
        case 36:
            r = 0x32;
            break;
        case 37:
            r = 0x33;
            break;
        case 38:
            r = 0x16;
            break;
        case 39:
            r = 0xf;
            break;
        case 40:
            r = 0x10;
            break;
        case 41:
            r = 0x11;
            break;
        case 42:
            r = 0x17;
            break;
        case 43:
            r = 0xc;
            break;
        case 44:
            r = 0x37;
            break;
        case 45:
            r = 0x29;
            break;
        case 46:
            r = 0x2b;
            break;
        case 47:
            r = 0x5;
            break;
        case 48:
            r = 0x30;
            break;
        case 49:
            r = 0x5;
            break;
        case 50:
            r = 0x5;
            break;
        case 51:
            r = 0x5;
            break;
        case 52:
            r = 0x35;
            break;
        case 53:
            r = 0x2f;
            break;
        case 54:
            r = 0x2e;
            break;
        case 55:
            r = 0x1a;
            break;
        case 56:
            r = 0x30;
            break;
        case 57:
            r = 0x5;
            break;
        case 58:
            r = 0x5;
            break;
        case 59:
            r = 0x5;
            break;
        case 60:
            r = 0x5;
            break;
        case 61:
            r = 0x5;
            break;
        case 62:
            r = 0x5;
            break;
        case 63:
            r = 0x5;
            break;
        case 64:
            r = 0x5;
            break;
        case 65:
            r = 0x0;
            break;
        case 66:
            r = 0x0;
            break;
        case 67:
            r = 0x0;
            break;
        case 68:
            r = 0x0;
            break;
        case 69:
            r = 0x0;
            break;
        case 70:
            r = 0x0;
            break;
        case 71:
            r = 0x0;
            break;
        }
        ScriptVM_Push(this, r);
        return 0;
    }
    case 0x54: {
        int bgm = ScriptVM_PopInt(this);
        if (bgm == 0x21) {
            Sound_PlayStream(0);
        } else if (bgm == 0x2c) {
            Sound_LoadHeapState(1);
            Sound_LoadGroup(0x2f);
            Sound_SaveHeapState();
            Sound_PlaySeq(bgm, 0);
        } else {
            Sound_LoadWaveArc(bgm);
            Sound_PlaySeq(bgm, 0);
        }
        return 1;
    }
    case 0x55: {
        int frames = ScriptVM_PopInt(this);
        int cur = Sound_GetBgm();
        if (cur == 0x21) {
            Sound_StopStream(frames);
        } else if (cur == 0x2c) {
            Sound_StopSeq(frames != 0, 0);
            Sound_LoadHeapState(1);
            Sound_LoadGroup(0);
            Sound_SaveHeapState();
        } else {
            Sound_StopSeq(frames != 0, 0);
            Sound_RestoreHeapState();
        }
        ScriptVM_Push(this, cur);
        return 0;
    }
    case 0x56:
        Sound_PlaySeq(ScriptVM_PopInt(this), 2);
        return 1;
    case 0x57:
        Sound_StopSeq(0, 2);
        return 1;
    case 0x59: {
        bool in = ScriptVM_PopInt(this);
        s16 screen = ScriptVM_PopInt(this);
        s16 type = ScriptVM_PopInt(this);
        Fade_Start(type, screen, in);
        return 0;
    }
    case 0x5a:
        ScriptVM_Push(this, Fade_IsActive(ScriptVM_PopInt(this)));
        return 1;
    case 0x5b:
        ScriptVM_Push(this, GetEventFlag(ScriptVM_PopInt(this)));
        return 0;
    case 0x5c: {
        bool value = ScriptVM_PopInt(this);
        SetEventFlag(ScriptVM_PopInt(this), value);
        return 0;
    }
    case 0x5d:
        ScriptVM_Push(this, Weather_GetToday());
        return 0;
    case 0x5e:
        ScriptVM_Push(this, Weather_GetTomorrow());
        return 0;
    case 0x5f:
        ScriptVM_Push(this, GameClockObj()->GetYear() + 1);
        return 0;
    case 0x60:
        ScriptVM_Push(this, GameClockObj()->GetSeason());
        return 0;
    case 0x61:
        ScriptVM_Push(this, GameClockObj()->GetDay() + 1);
        return 0;
    case 0x62:
        ScriptVM_Push(this, GameClockObj()->GetTime() / 1500 % 24);
        return 0;
    case 0x63:
        ScriptVM_Push(this, GameClockObj()->GetTime() / 25 % 60);
        return 0;
    case 0x64:
        ScriptVM_Push(this, GameClockObj()->GetTime() / 36000 % 7);
        return 0;
    case 0x65: {
        int minute = ScriptVM_PopInt(this);
        int hour = ScriptVM_PopInt(this);
        int day = ScriptVM_PopInt(this);
        int season = ScriptVM_PopInt(this);
        int year = ScriptVM_PopInt(this);
        GameClockObj()->Set(MakeTime(year - 1, season, day - 1, hour, minute));
        return 0;
    }
    case 0x66: {
        int minute = ScriptVM_PopInt(this);
        int hour = ScriptVM_PopInt(this);
        GameClockObj clock;
        Date date(clock->GetYear(), clock->GetSeason(), clock->GetDay(), hour, minute);
        clock->Set(*(TimeBase *)&clock >= date ? date.AddDays(1) : date);
        return 0;
    }
    case 0x7c:
        ScriptVM_Push(this, Horse_IsRidden());
        return 0;
    case 0x7d: {
        int variant = ScriptVM_PopInt(this);
        int itemId = ScriptVM_PopInt(this);
        ScriptVM_Push(this, Script_ReturnTrue(&(const Item &)CopyItem(s_ScriptRunner_CallNative_0.tmpl7D, itemId, variant)));
        return 0;
    }
    case 0x7e: {
        int variant = ScriptVM_PopInt(this);
        int itemId = ScriptVM_PopInt(this);
        ScriptVM_Push(this, Item_IsFood(&(const Item &)CopyItem(s_ScriptRunner_CallNative_0.tmpl7E, itemId, variant)));
        return 0;
    }
    case 0x7f: {
        int variant = ScriptVM_PopInt(this);
        int itemId = ScriptVM_PopInt(this);
        ScriptVM_Push(this, Item_IsDish(&(const Item &)CopyItem(s_ScriptRunner_CallNative_0.tmpl7F, itemId, variant)));
        return 0;
    }
    case 0x80: {
        int variant = ScriptVM_PopInt(this);
        int itemId = ScriptVM_PopInt(this);
        int entity = ScriptVM_PopInt(this);
        ScriptVM_Push(this, Item_GetGiftReaction(&(const Item &)CopyItem(s_ScriptRunner_CallNative_0.tmpl80, itemId, variant), entity));
        return 0;
    }
    case 0x81: {
        int variant = ScriptVM_PopInt(this);
        int itemId = ScriptVM_PopInt(this);
        Item item = CopyItem(s_ScriptRunner_CallNative_0.tmpl81, itemId, variant);
        Rucksack_RemoveAll(&item);
        Fridge_RemoveAll(&item);
        ToolBox_RemoveAll(&item);
        Shelf_RemoveAll(&item);
        BeautyBox_RemoveAll(&item);
        if (Item_Equals(Player_GetTool(), &item)) {
            Player_SetTool(&s_EmptyItem);
        }
        if (Item_Equals(Player_GetHeldItem(), &item)) {
            Player_SetHeldItem(&s_EmptyItem);
        }
        if (Item_Equals(Player_GetAccessory(), &item)) {
            Player_SetAccessory(&s_EmptyItem);
        }
        return 1;
    }
    case 0x82: {
        int variant = ScriptVM_PopInt(this);
        int itemId = ScriptVM_PopInt(this);
        int where = ScriptVM_PopInt(this);
        Item item = CopyItem(s_ScriptRunner_CallNative_0.tmpl82, itemId, variant);
        switch (where) {
        case 0:
            ScriptVM_Push(this, Rucksack_FindItem(&item));
            break;
        case 1:
            ScriptVM_Push(this, ToolBox_FindItem(&item));
            break;
        case 2:
            ScriptVM_Push(this, Fridge_FindItem(&item));
            break;
        case 3:
            ScriptVM_Push(this, Shelf_FindItem(&item));
            break;
        case 4:
            ScriptVM_Push(this, BeautyBox_FindItem(&item));
            break;
        default:
            ScriptVM_Push(this, -1);
            break;
        }
        return 1;
    }
    case 0x83: {
        int index = ScriptVM_PopInt(this);
        switch (ScriptVM_PopInt(this)) {
        case 0:
            Rucksack_ClearSlot(index);
            break;
        case 1:
            ToolBox_ClearSlot(index);
            break;
        case 2:
            Fridge_ClearSlot(index);
            break;
        case 3:
            Shelf_ClearSlot(index);
            break;
        case 4:
            BeautyBox_ClearSlot(index);
            break;
        }
        return 1;
    }
    case 0x84: {
        int count = ScriptVM_PopInt(this);
        int variant = ScriptVM_PopInt(this);
        int itemId = ScriptVM_PopInt(this);
        int where = ScriptVM_PopInt(this);
        Item item = VarItem(itemId, variant, count);
        switch (where) {
        case 0: {
            RucksackView view;
            ItemView54_Add(view, &item, item.unk3);
            break;
        }
        case 1:
            ItemView162_Add(StorageView1(), &item, item.unk3);
            break;
        case 2:
            ItemView162_Add(StorageView0(), &item, item.unk3);
            break;
        case 3:
            ItemView162_Add(StorageView2(), &item, item.unk3);
            break;
        case 4:
            ItemView162_Add(StorageView3(), &item, item.unk3);
            break;
        }
        return 1;
    }
    case 0x85: {
        ScriptVM_PopInt(this);
        int variant = ScriptVM_PopInt(this);
        int itemId = ScriptVM_PopInt(this);
        int where = ScriptVM_PopInt(this);
        Item item = VarItem(itemId, variant, itemId);
        switch (where) {
        case 0: {
            RucksackView view;
            ScriptVM_Push(this, ItemView54_HasRoom(view, &item, item.unk3));
            break;
        }
        case 1:
            ScriptVM_Push(this, ItemView162_HasRoom(StorageView1(), &item, item.unk3));
            break;
        case 2:
            ScriptVM_Push(this, ItemView162_HasRoom(StorageView0(), &item, item.unk3));
            break;
        case 3:
            ScriptVM_Push(this, ItemView162_HasRoom(StorageView2(), &item, item.unk3));
            break;
        case 4:
            ScriptVM_Push(this, ItemView162_HasRoom(StorageView3(), &item, item.unk3));
            break;
        default:
            ScriptVM_Push(this, 0);
            break;
        }
        return 1;
    }
    case 0x86: {
        int entity = ScriptVM_PopInt(this);
        GameClockObj clock;
        u8 birthday = Entity_GetBirthday(entity);
        u8 today = DayOfYear2(clock->GetSeason(), clock->GetDay());
        ScriptVM_Push(this, today == birthday);
        return 0;
    }
    case 0x87: {
        int entity = ScriptVM_PopInt(this);
        if (IsVillager(entity)) {
            ScriptVM_Push(this, NpcRef(entity).GetFriendship());
        } else if (IsStatusEntity(entity)) {
            ScriptSpriteRef ref;
            SpriteRef_Init(&ref, entity);
            ScriptVM_Push(this, ref.Data()->GetValue());
            SpriteRef_Destroy(&ref);
        } else {
            ScriptVM_Push(this, 0);
        }
        return 0;
    }
    case 0x88: {
        int delta = ScriptVM_PopInt(this);
        int entity = ScriptVM_PopInt(this);
        if (IsVillager(entity)) {
            NpcRef(entity).AddFriendship(delta);
        } else if (IsStatusEntity(entity)) {
            ScriptSpriteRef ref;
            SpriteRef_Init(&ref, entity);
            ScriptSpriteRef *p = &ref;
            int d;
            if (g_GameData->accessory == 0x133) {
                switch (g_GameData->accessoryVariant) {
                case 0:
                    d = -delta;
                    break;
                case 1:
                    d = delta + delta / 5;
                    break;
                case 2:
                    d = delta + delta / 2;
                    break;
                case 3:
                    d = delta * 2;
                    break;
                }
            } else {
                d = delta;
            }
            p->Data()->SetValue(d + p->Data()->GetValue());
            p->Data()->GetValue();
            SpriteRef_Destroy(&ref);
        }
        return 1;
    }
    case 0x89: {
        int value = ScriptVM_PopInt(this);
        int entity = ScriptVM_PopInt(this);
        if (IsVillager(entity)) {
            NpcRef(entity).SetFriendship(value);
        } else if (IsStatusEntity(entity)) {
            ScriptSpriteRef ref;
            SpriteRef_Init(&ref, entity);
            ref.Data()->SetValue(value);
            SpriteRef_Destroy(&ref);
        }
        return 1;
    }
    case 0x8a: {
        int entity = ScriptVM_PopInt(this);
        if (IsVillager(entity)) {
            ScriptVM_Push(this, NpcRef(entity).GetAffection());
        } else if (IsFarmAnimal(entity)) {
            AnimalObj ref;
            AnimalRef_Init(&ref, entity);
            ScriptVM_Push(this, ref.Data()->vfunc24());
            AnimalRef_Destroy(&ref);
        }
        return 0;
    }
    case 0x8d:
        ScriptVM_Push(this, NpcRef(ScriptVM_PopInt(this)).GetCounter());
        return 0;
    case 0x90:
        ScriptVM_Push(this, Marriage_GetSpouseValue2());
        return 0;
    case 0x91:
        ScriptVM_Push(this, Child_GetAffection());
        return 0;
    case 0x92: {
        int day = ScriptVM_PopInt(this) - 1;
        int season = ScriptVM_PopInt(this);
        int entity = ScriptVM_PopInt(this);
        GameClockObj clock;
        ScriptDayStamp today(clock->GetYear(), clock->GetSeason(), clock->GetDay());
        ScriptDayStamp date(clock->GetYear(), season, day);
        int year;
        if (today.days > date.days) {
            year = clock->GetYear() + 1;
        } else {
            year = clock->GetYear();
        }
        Npc_SetDate(entity, year, season, day);
        return 1;
    }
    case 0x93: {
        int entity = ScriptVM_PopInt(this);
        GameClockObj clock;
        ScriptVM_Push(this, *Marriage_GetWeddingDate(entity).operator->() == *clock.operator->());
        return 0;
    }
    case 0x94: {
        GameClockObj clock;
        ScriptDayStamp date(Spouse_GetDate());
        if (date.days != 0xffff) {
            u16 days = date.days;
            u8 today = DayOfYear2(clock->GetSeason(), clock->GetDay());
            ScriptVM_Push(this, today == DayOfYear(days));
        }
        return 0;
    }
    case 0x96: {
        int entity = ScriptVM_PopInt(this);
        if (IsVillager(entity)) {
            ScriptVM_Push(this, NpcRef(entity).GetFlag0());
        } else if (IsStatusEntity(entity)) {
            ScriptSpriteRef ref;
            SpriteRef_Init(&ref, entity);
            ScriptVM_Push(this, ref.Data()->GetFlag0());
            SpriteRef_Destroy(&ref);
        } else {
            ScriptVM_Push(this, 0);
        }
        return 0;
    }
    case 0x98: {
        int entity = ScriptVM_PopInt(this);
        if (IsVillager(entity)) {
            ScriptVM_Push(this, NpcRef(entity).GetFlag2());
        } else if (IsStatusEntity(entity)) {
            ScriptSpriteRef ref;
            SpriteRef_Init(&ref, entity);
            ScriptVM_Push(this, ref.Data()->GetFlag2());
            SpriteRef_Destroy(&ref);
        } else {
            ScriptVM_Push(this, 0);
        }
        return 0;
    }
    case 0x99: {
        int entity = ScriptVM_PopInt(this);
        if (IsVillager(entity)) {
            ScriptVM_Push(this, NpcRef(entity).GetFlag1());
        } else if (IsStatusEntity(entity)) {
            ScriptSpriteRef ref;
            SpriteRef_Init(&ref, entity);
            ScriptVM_Push(this, ref.Data()->GetFlag1());
            SpriteRef_Destroy(&ref);
        } else {
            ScriptVM_Push(this, 0);
        }
        return 0;
    }
    case 0xac:
        ScriptVM_Push(this, GameVar_Get(ScriptVM_PopInt(this)));
        return 0;
    case 0xad: {
        int value = ScriptVM_PopInt(this);
        GameVar_Set(ScriptVM_PopInt(this), value);
        return 0;
    }
    case 0xae: {
        int delta = ScriptVM_PopInt(this);
        int var = ScriptVM_PopInt(this);
        int value = GameVar_Get(var);
        GameVar_Set(var, value + delta);
        return 0;
    }
    case 0xa0:
        ScriptVM_Push(this, GetMoney());
        return 0;
    case 0xa3:
        ScriptVM_Push(this, GetMedals());
        return 0;
    case 0xa6: {
        int r;
        if (ScriptVM_PopInt(this) == 0) {
            r = Letter_CountNew();
        } else {
            r = Newspaper_CountNew();
        }
        ScriptVM_Push(this, r);
        return 1;
    }
    case 0xaa:
        ScriptVM_Push(this, Collection_HasFlag(ScriptVM_PopInt(this)));
        return 1;
    case 0xab:
        Collection_SetFlag(ScriptVM_PopInt(this));
        return 1;
    case 0xcb: {
        int r = 0;
        if (Building_GetOwnedBit(4)) {
            for (int i = 0; i < 0x2f4; i++) {
                if (GameFlag_Test(i + 0x47)) {
                    r = 1;
                    break;
                }
            }
        }
        ScriptVM_Push(this, r);
        return 0;
    }
    case 0xcc: {
        int r = 0;
        for (int i = 0; i < 0x35; i++) {
            if (GameFlag_Test(i + 0x689)) {
                r = 1;
                break;
            }
        }
        ScriptVM_Push(this, r);
        return 0;
    }
    case 0x12a: {
        int c = ScriptVM_PopInt(this);
        int b = ScriptVM_PopInt(this);
        int slot = ScriptVM_PopInt(this);
        TextSlot_Set(slot, ConsMsg_GetBlock0A(b));
        ScriptVM_Push(this, c * 0x260 + b);
        return 1;
    }
    case 0x132:
        ScriptVM_Push(this, g_GameData->unk61EC[ScriptVM_PopInt(this) - 3].flag ? 1 : 0);
        return 0;
    default:
        return 0;
    }
    return 1;
}
