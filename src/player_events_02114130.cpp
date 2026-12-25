// Player entity event checks (the player is the field entity at scene+0x5C4): story/event
// triggers that start event scripts (PlayerEvent_CheckPending and its helpers), and the daily letter
// check Letter_CheckDaily with its condition helpers (collections, farm buildings, sprites).
// Letter flags: GameFlag 0x364 + id = new letter (Letter_Deliver), 0x4DB + id = received
// (Letter_Receive; the letter list state clears the "new" flag when it receives a letter).

#include "types.h"
#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/ScriptVM.h"
#include "game/StateMachine.h"
#include "game/map.h"
#include "game/AnimalRef.h"
#include "game/GameClock.h"
#include "game/Player.h"
#include "game/data_table.h"

/* Entity status accessor built on the stack by SpriteRef_Init (see game/ListMenu.h SpriteRef). */
class SpriteRefData {
public:
    virtual ~SpriteRefData();
    virtual int vfunc08();
    virtual int vfunc0C();
    virtual int vfunc10();  /* slot 4: value 0..255 */
    virtual int vfunc14();
    virtual int vfunc18();
    virtual int vfunc1C();
    virtual int vfunc20();

    int id;  /* 0x4 */
};

struct SpriteRefObj {
    void *vtable;      /* 0x0 */
    void *dataVtable;  /* 0x4 */
    int id;            /* 0x8 */

    SpriteRefData *Data() { return (SpriteRefData *)&dataVtable; }
};

/* s_LetterNpcEvents: per letter id 0x6D..0x75 the villager and the game variable (Letter_Receive). */
struct EventNpc {
    u16 npc;   /* 0x0 */
    u16 var;   /* 0x2: game variable set to 1 by Letter_Receive */
};

struct NpcRefVar;

/*
 * The data after s_LetterCandidates: that list has 14 entries (the marriage candidates, EntityId), the
 * last 8 of which lie here; then the three materials of letters 0x5C..0x5E (100 of each).
 */
struct LetterItems {
    u16 candidates6[8];  /* s_LetterCandidates[6..13] */
    Item materials[3];
};

extern "C" {

extern const u16 s_LetterCandidates[];  /* the 14 marriage candidates */
extern const Item s_LetterMaterials[];  /* LetterItems: [4..6] are the materials */
extern const u16 s_LetterShipItems_12C[];
extern const u16 s_LetterShipGroups_136[];
extern const u16 s_LetterShipItems_150[];
extern const EventNpc s_LetterNpcEvents[];
extern const u8 s_LetterAnniversaryYears[];
extern char vtbl_StateMsg[];
extern char vtbl_DayStamp[];
extern char vtbl_ClockVar[];
extern GameData *g_GameData;
void CardList_CountCollected(int category, int *count, int *total);
u32 _Z17Shipment_GetCounti(int i);
bool _Z19Shipment_IsRecordediii(int category, int item, int base);
u8 _Z18Entity_GetBirthdayi(int entity);
BOOL _Z14Recipe_IsKnownj(u32 recipe);
BOOL _Z22Recipe_KnowsAtLeast134v(void);
SpriteRefObj *SpriteRef_Init(SpriteRefObj *self, int id);
SpriteRefObj *SpriteRef_Destroy(SpriteRefObj *self);
BOOL _Z12GetEventFlagj(u32 id);
int GameVar_Get(int id);
void GameVar_Set(int id, int value);
int PlayerTitle_GetLevel(void);
BOOL Child_Exists(void);
u32 FishRecord_GetTotalCaught(void);
int Building_GetHouseLevel(void);
int Building_Count12To14(void);
BOOL Barn_FindFreeSlot(int *out);
BOOL Building_CoopsFull(void);
BOOL Building_BarnsFull(void);
BOOL Item_IsCursed(const Item *item);
bool Stats_GetFlag(int index);
u32 Stats_GetCounter(int index);
NpcRefVar *_ZN6NpcRefC1Ei(NpcRefVar *self, int id);
int _ZN6NpcRef13GetFriendshipEv(NpcRefVar *self);
int _ZN6NpcRef12GetAffectionEv(NpcRefVar *self);
u16 Spouse_GetDate(void);
u32 _Z8GetMoneyv(void);
u32 Inventory_CountItem(Item *item);
int _Z18Pedometer_GetStepsv(void);
BOOL GameFlag_Test(int bit);
void GameFlag_Set(int bit);
u8 GameCounter_Get(int i);
void GameCounter_Set(int i, u8 value);
u16 GameCounter16_Get(int i);
EntityPos *Entity_GetPos(Entity *self);
void Player_SetAnim(Entity *self, int dir, int a, int b);
void Player_SetAction(Entity *self, int a);
void Player_ApplyLitterPenalty(Player *self);
BOOL PlayerEvent_CheckCounterEvents(Player *self, int kind);
BOOL PlayerEvent_CheckToolLevelEvents(Player *self);
BOOL PlayerEvent_CheckCounter10(Player *self);
BOOL PlayerEvent_CheckFishingEvents(Player *self);
BOOL PlayerEvent_CheckAllWonderfuls(Player *self);
BOOL Letter_AreNineFlagsClear(void);
BOOL Shipment_IsItemComplete(int item);
BOOL Shipment_AreItemsComplete(int base);
BOOL Shipment_IsEveryItemRecorded(void);
BOOL Shipment_IsEverythingRecorded(void);
BOOL Building_AreAllBuilt(void);
BOOL Building_AreAllInState(int state);
BOOL PlayerEvent_HasBarnAndCoop(void);
BOOL HSprite_IsTeamExperienceMax(int base);
void Letter_Deliver(int id);
int Letter_Receive(int id);
MapObj *FieldScene_GetMap(void *scene, int which);
int HSprite_CountAllFound(void *scene);
void ItemIcon_LoadSmall(int id, int variant, int tile, int slot, u8 mainScreen);
void ItemIcon_LoadPalette(int id, int variant, int slot, BOOL mainScreen);
void SpritePal_LoadPreset(int index, int slot, BOOL mainScreen);
void SpritePal_LoadCharaPreset(int id, BOOL mainScreen);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);

/* NpcRef (game/npc.h) built on the stack. */
struct NpcRefVar {
    int id;

    NpcRefVar(int npc) { _ZN6NpcRefC1Ei(this, npc); }
    int GetFriendship() { return _ZN6NpcRef13GetFriendshipEv(this); }
    int GetAffection() { return _ZN6NpcRef12GetAffectionEv(this); }
};

/* Farm animal accessor (game/AnimalRef.h) with its constructor and destructor. */
struct AnimalVar : AnimalObj {
    AnimalVar(int id) { AnimalRef_Init(this, id); }
    ~AnimalVar() { AnimalRef_Destroy(this); }
    int GetKind() { return AnimalRef_GetKind(this); }
};

/* Day stamp {vptr vtbl_DayStamp, u16 day count} (game/GameClock.h). */
struct DayStampVar {
    void *vtable;
    u16 days;

    DayStampVar(u16 d) : vtable(vtbl_DayStamp), days(d) {}
    ~DayStampVar() {}
    u32 Day() const { return (u32)days % 30; }
    u32 Season() const { return (u32)days % 120 / 30; }
};

static inline int NpcAffection(int npc) {
    NpcRefVar ref(npc);
    return ref.GetAffection();
}

static inline int NpcFriendship(int npc) {
    NpcRefVar ref(npc);
    return ref.GetFriendship();
}

static inline void CopyItem(Item *dst, const Item *src) {
    ((u16 *)dst)[1] = ((const u16 *)src)[1];
    ((u16 *)dst)[0] = ((const u16 *)src)[0];
}

/* Barn/coop records (GameData+0x6170, ids 0x41..0x47) and building records (GameData+0x61EC, ids 3..15). */
static inline FarmBuildingRec *Buildings() {
    return (FarmBuildingRec *)g_GameData->farmBuildings;
}
static inline Unk61ECRec *BuildingRecs() {
    return g_GameData->unk61EC;
}

/* TRUE if any of the three categories has an entry for `item` (Shipment_IsRecorded). */
static inline BOOL AnyCollected(int item) {
    for (int i = 0; i <= 99; i++) {
        if (_Z19Shipment_IsRecordediii(0, item, i)) {
            return TRUE;
        }
        if (_Z19Shipment_IsRecordediii(1, item, i)) {
            return TRUE;
        }
        if (_Z19Shipment_IsRecordediii(2, item, i)) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x02114130
BOOL PlayerEvent_CheckCounterEvents(Player *self, int kind) {
    if (self->scene->runner.context != 0) {
        return FALSE;
    }
    if (kind == 0) {
        if (GameCounter_Get(0x12) >= 15 && !_Z12GetEventFlagj(0x58)) {
            ScriptMgr_RunScript(&self->scene->runner, 0x58, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        u16 n = GameCounter16_Get(5);
        if (n >= 100) {
            if (!_Z12GetEventFlagj(0x57)) {
                ScriptMgr_RunScript(&self->scene->runner, 0x57, 0, 0, 0, 0, 0, 0, 0);
                return TRUE;
            }
            if (n >= 250) {
                if (!_Z12GetEventFlagj(0x5d)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x5d, 0, 0, 0, 0, 0, 0, 0);
                    return TRUE;
                }
                if (n >= 500 && !_Z12GetEventFlagj(0x5c)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x5c, 0, 0, 0, 0, 0, 0, 0);
                    return TRUE;
                }
            }
        }
    } else if (kind == 2) {
        u8 m = GameCounter_Get(0x11);
        if (m >= 5) {
            if (!_Z12GetEventFlagj(0x5e)) {
                ScriptMgr_RunScript(&self->scene->runner, 0x5e, 0, 0, 0, 0, 0, 0, 0);
                return TRUE;
            }
            if (m >= 15 && !_Z12GetEventFlagj(0x5f)) {
                ScriptMgr_RunScript(&self->scene->runner, 0x5f, 0, 0, 0, 0, 0, 0, 0);
                return TRUE;
            }
        }
        u16 n = GameCounter16_Get(4);
        if (n >= 100) {
            if (!_Z12GetEventFlagj(0x5a)) {
                ScriptMgr_RunScript(&self->scene->runner, 0x5a, 0, 0, 0, 0, 0, 0, 0);
                return TRUE;
            }
            if (n >= 250) {
                if (!_Z12GetEventFlagj(0x5b)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x5b, 0, 0, 0, 0, 0, 0, 0);
                    return TRUE;
                }
                if (n >= 500 && !_Z12GetEventFlagj(0x59)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x59, 0, 0, 0, 0, 0, 0, 0);
                    return TRUE;
                }
            }
        }
    } else if (kind == 5) {
        if ((GameCounter_Get(0x14) & 0x80) && !_Z12GetEventFlagj(0x3b)) {
            ScriptMgr_RunScript(&self->scene->runner, 0x3b, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        if ((GameCounter_Get(0x17) & 0x80) && !_Z12GetEventFlagj(0x4a)) {
            ScriptMgr_RunScript(&self->scene->runner, 0x4a, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        if ((GameCounter_Get(0x1a) & 0x80) && !_Z12GetEventFlagj(0x4b)) {
            ScriptMgr_RunScript(&self->scene->runner, 0x4b, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        u16 n = GameCounter16_Get(3);
        if (n >= 1000) {
            if (!_Z12GetEventFlagj(0x42)) {
                ScriptMgr_RunScript(&self->scene->runner, 0x42, 0, 0, 0, 0, 0, 0, 0);
                return TRUE;
            }
            if (n >= 5000) {
                if (!_Z12GetEventFlagj(0x43)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x43, 0, 0, 0, 0, 0, 0, 0);
                    return TRUE;
                }
                if (n >= 10000) {
                    if (!_Z12GetEventFlagj(0x44)) {
                        ScriptMgr_RunScript(&self->scene->runner, 0x44, 0, 0, 0, 0, 0, 0, 0);
                        return TRUE;
                    }
                    if (n >= 30000) {
                        if (!_Z12GetEventFlagj(0x45)) {
                            ScriptMgr_RunScript(&self->scene->runner, 0x45, 0, 0, 0, 0, 0, 0, 0);
                            return TRUE;
                        }
                        if (n >= 50000 && !_Z12GetEventFlagj(0x46)) {
                            ScriptMgr_RunScript(&self->scene->runner, 0x46, 0, 0, 0, 0, 0, 0, 0);
                            return TRUE;
                        }
                    }
                }
            }
        }
    }
    return FALSE;
}

// 0x02114738
BOOL PlayerEvent_CheckToolLevelEvents(Player *self) {
    if (self->scene->runner.context != 0) {
        return FALSE;
    }
    s8 k = self->data->item18.variant;
    if (k == 4 || k == 5 || k == 7) {
        if (self->data->item18.id == 0 && !_Z12GetEventFlagj(0x60)) {
            ScriptMgr_RunScript(&self->scene->runner, 0x60, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        if (self->data->item18.id == 1 && !_Z12GetEventFlagj(0x8a)) {
            ScriptMgr_RunScript(&self->scene->runner, 0x8a, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        if (self->data->item18.id == 4 && !_Z12GetEventFlagj(0x3c)) {
            ScriptMgr_RunScript(&self->scene->runner, 0x3c, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        if (self->data->item18.id == 5 && !_Z12GetEventFlagj(0x9d)) {
            ScriptMgr_RunScript(&self->scene->runner, 0x9d, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
    }
    return FALSE;
}

// 0x021148dc
BOOL PlayerEvent_CheckCounter10(Player *self) {
    u8 n = GameCounter_Get(0x10) + 1;
    if (self->scene->runner.context != 0) {
        return FALSE;
    }
    if (n >= 10 && self->scene->runner.context == 0 && !_Z12GetEventFlagj(0x47)) {
        ScriptMgr_RunScript(&self->scene->runner, 0x47, 0, 0, 0, 0, 0, 0, 0);
        return TRUE;
    }
    GameCounter_Set(0x10, n);
    return FALSE;
}

// 0x02114980
BOOL PlayerEvent_CheckFishingEvents(Player *self) {
    u8 v = self->fishing.area;
    if (self->scene->runner.context != 0) {
        return FALSE;
    }
    if (Entity_GetPos(self)->map == 6 && v == 7 && !_Z12GetEventFlagj(0x41)) {
        ScriptMgr_RunScript(&self->scene->runner, 0x41, 0, 0, 0, 0, 0, 0, 0);
        return TRUE;
    }
    if (Entity_GetPos(self)->map == 9 && v == 7 && !_Z12GetEventFlagj(0x8d)) {
        ScriptMgr_RunScript(&self->scene->runner, 0x8d, 0, 0, 0, 0, 0, 0, 0);
        return TRUE;
    }
    return FALSE;
}

// 0x02114a70
BOOL PlayerEvent_CheckAllWonderfuls(Player *self) {
    if (self->scene->runner.context != 0) {
        return FALSE;
    }
    Item item;
    item.variant = 0;
    item.unk3 = 1;
    for (int id = 0x22; id <= 0x2a; id++) {
        item.id = id;
        if (!Inventory_CountItem(&item)) {
            return FALSE;
        }
    }
    Player_SetAction(self, 1);
    ScriptMgr_RunScript(&self->scene->runner, 0x369, 0, 0, 0, 0, 0, 0, 0);
    return TRUE;
}

// 0x02114b1c
BOOL PlayerEvent_CheckPending(Player *self) {
    if (self->scene->runner.context != 0) {
        return FALSE;
    }
    if (self->pending332) {
        self->pending332 = 0;
        if (Entity_GetPos(self)->map == 9) {
            u16 n = GameCounter16_Get(0);
            if (n >= 200) {
                if (!_Z12GetEventFlagj(0x6b)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x6b, 0, 0, 0, 0, 0, 0, 0);
                    return TRUE;
                }
                if (n >= 500 && !_Z12GetEventFlagj(0x6c)) {
                    ScriptMgr_RunScript(&self->scene->runner, 0x6c, 0, 0, 0, 0, 0, 0, 0);
                    return TRUE;
                }
            }
        }
        if (Entity_GetPos(self)->map == 6) {
            if (GameCounter16_Get(1) >= 200 && !_Z12GetEventFlagj(0x3e)) {
                ScriptMgr_RunScript(&self->scene->runner, 0x3e, 0, 0, 0, 0, 0, 0, 0);
                return TRUE;
            }
            if (GameCounter16_Get(2) >= 100 && !_Z12GetEventFlagj(0x282)) {
                ScriptMgr_RunScript(&self->scene->runner, 0x282, 0, 0, 0, 0, 0, 0, 0);
                return TRUE;
            }
        }
        return TRUE;
    }
    if (self->pending32E) {
        StateMachine_Post(self->sm, 0xf);
        self->pending32E = 0;
        if (PlayerEvent_CheckToolLevelEvents(self)) {
            return TRUE;
        }
    }
    if (self->pending331) {
        self->pending331 = 0;
        if (PlayerEvent_CheckAllWonderfuls(self)) {
            return TRUE;
        }
    }
    if (self->pending32F) {
        StateMachine_Post(self->sm, 0x12);
        self->pending32F = 0;
        if (self->pending32B) {
            self->pending32B = 0;
            if (PlayerEvent_CheckCounterEvents(self, self->data->item18.id)) {
                return TRUE;
            }
        }
    }
    if (self->pending330) {
        StateMachine_Post(self->sm, 0x15);
        self->pending330 = 0;
        if (PlayerEvent_CheckFishingEvents(self)) {
            return TRUE;
        }
    }
    if (self->pending333) {
        self->pending333 = 0;
        if (PlayerEvent_CheckCounter10(self)) {
            return TRUE;
        }
    }
    if (self->pending334) {
        StateMachine_Post(self->sm, 0xe);
        StateMachine_Post(self->sm, 0x16);
        self->pending334 = 0;
        for (int i = 0; i < 0x50; i++) {
            if (!Stats_GetFlag(i)) {
                return FALSE;
            }
        }
        if (!_Z12GetEventFlagj(0x33c)) {
            ScriptMgr_RunScript(&self->scene->runner, 0x33c, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
    }
    return FALSE;
}

// 0x02114ef4
void Player_LoadAnimPalette(Player *self, int id) {
    SpritePal_LoadCharaPreset(id, 1);
    if (FieldScene_GetMap(self->scene, 0) == NULL) {
        return;
    }
    SpritePal_LoadCharaPreset(id, 0);
}

// 0x02114f30
void Player_LoadItemPalette(Player *self, int id, int variant) {
    ItemIcon_LoadPalette(id, variant, 5, 1);
    if (FieldScene_GetMap(self->scene, 0) == NULL) {
        return;
    }
    ItemIcon_LoadPalette(id, variant, 5, 0);
}

// 0x02114f80
void Player_LoadItemGfx(Player *self, int id, int variant) {
    ItemIcon_LoadSmall(id, variant, 0x107, 5, 1);
    if (FieldScene_GetMap(self->scene, 0) == NULL) {
        return;
    }
    ItemIcon_LoadSmall(id, variant, 0x107, 5, 0);
}

// 0x02114ff0
void Player_LoadHeldItemGfxSub(Player *self) {
    SpritePal_LoadPreset(0, 4, 0);
    PlayerData *st = self->data;
    if (st->held.id == -1) {
        return;
    }
    ItemIcon_LoadSmall(st->held.id, st->held.variant, 0x107, 5, 0);
}

// 0x02115044
void PlayerEvent_Nop(void) {
}

// 0x02115048
void Player_FinishThrow(Player *self) {
    s8 dir = Entity_GetPos(self)->dir;
    Player_SetAnim(self, dir, 0, 0);
    self->unk200[0xa0] = 0;
    if (self->unk646 != 0x22) {
        Player_SetAction(self, self->unk646);
        if (self->loadedAnim != 0x4c) {
            Player_SetAnim(self, dir, self->loadedAnim, 0);
            self->loadedAnim = 0x4c;
        }
        self->unk646 = 0x22;
    } else {
        Player_SetAction(self, 0);
    }
    self->held.bob.unk1 = 0;
    self->carry.bob.unk1 = 0;
    Player_ApplyLitterPenalty(self);
    if (self->script365Due) {
        self->script365Due = 0;
        ScriptMgr_RunScript(&self->scene->runner, 0x365, 0, 0, 0, 0, 0, 0, 0);
    }
    self->unk6C0 = 0;
}

// 0x0211512c
void PlayerEvent_InitLetters(void) {
    Letter_Receive(0);
    Letter_Deliver(0x49);
    GameCounter_Set(0x1d, 0);
    GameCounter_Set(0x1e, 0);
    GameCounter_Set(0x1f, 0);
    GameCounter_Set(0x20, 0);
}

/*
 * Daily letter check (called by the field scene's update FieldScene_OnNewDay): every letter id
 * 0..0x176 that is neither new (flag 0x364 + id) nor received (flag 0x4DB + id) gets its
 * condition tested and is delivered with Letter_Deliver when it holds; then the date, villager
 * friendship/affection and counter based letters.
 */
// 0x02115174
void Letter_CheckDaily(void *scene) {
    /* The npc ids of the two villager loops: used uninitialised on the (impossible) switch
       default, so they are live from the start; declared first for the ROM's registers. */
    int npcF;
    int npcA;
    GameClockObj clock;
    u16 today = (clock->GetSeason() << 8) | (clock->GetDay() + 1);
    int id;
    int count;
    for (id = 0; id < 0x177; id++) {
        if (GameFlag_Test(id + 0x364)) {
            continue;
        }
        if (GameFlag_Test(id + 0x4db)) {
            continue;
        }
        int i;
        BOOL cond = FALSE;
        switch (id) {
        case 1:
            cond = _Z12GetEventFlagj(0x389);
            break;
        case 2:
            cond = _Z12GetEventFlagj(0x38e);
            break;
        case 3:
            cond = _Z12GetEventFlagj(0x37a);
            break;
        case 4:
            cond = _Z12GetEventFlagj(0x384);
            break;
        case 5:
            cond = _Z12GetEventFlagj(0x37f);
            break;
        case 6:
            cond = Child_Exists();
            break;
        case 7:
            cond = _Z12GetEventFlagj(0x107);
            break;
        case 0x2d:
        case 0x2e:
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x39:
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45: {
            DayStampVar stamp(Spouse_GetDate());
            if (stamp.days == 0xffff) {
                break;
            }
            int v = GameVar_Get(0x88);
            if (v > s_LetterAnniversaryYears[id - 0x2d]) {
                cond = TRUE;
            } else if (v == s_LetterAnniversaryYears[id - 0x2d]) {
                if (today >= (u16)((stamp.Season() << 8) | (stamp.Day() + 1))) {
                    cond = TRUE;
                }
            }
            break;
        }
        case 0x48:
            cond = _Z12GetEventFlagj(0x29e);
            break;
        case 0x4a:
            if (GameCounter_Get(0x23) >= 7) {
                cond = TRUE;
            }
            break;
        case 0x4b:
            for (u32 k = 0; k < 14; k++) {
                if (NpcAffection(s_LetterCandidates[k]) >= 50000) {
                    cond = TRUE;
                    break;
                }
            }
            break;
        case 0x4f:
            if (!GameFlag_Test(0x6ce)) {
                cond = today == 0x1e ? TRUE : cond;
            }
            break;
        case 0x50:
            if (!GameFlag_Test(0x6cf)) {
                for (i = 0x37; i < 0x53; i++) {
                    AnimalVar animal(i);
                    if (animal.GetKind() == 1 && !animal.Data()->vfunc0C()) {
                        cond = TRUE;
                        break;
                    }
                }
            }
            break;
        case 0x51:
            if (!GameFlag_Test(0x6d0)) {
                for (i = 0x37; i < 0x53; i++) {
                    AnimalVar animal(i);
                    if (animal.GetKind() == 2 && !animal.Data()->vfunc0C()) {
                        cond = TRUE;
                        break;
                    }
                }
            }
            break;
        case 0x52:
            if (!GameFlag_Test(0x6cd)) {
                for (i = 0x37; i < 0x53; i++) {
                    AnimalVar animal(i);
                    if (!animal.Data()->vfunc0C() && (animal.GetKind() == 1 || animal.GetKind() == 2)) {
                        cond = TRUE;
                        break;
                    }
                }
            }
            break;
        case 0x53:
            cond = _Z12GetEventFlagj(0x2a8);
            break;
        case 0x54:
            cond = _Z12GetEventFlagj(0x273);
            break;
        case 0x55:
        case 0x56:
        case 0x57:
            cond = _Z12GetEventFlagj(0x29d);
            break;
        case 0x58: {
            int n;
            if (Building_CoopsFull() && Barn_FindFreeSlot(&n)) {
                for (i = 0x37; i < 0x53; i++) {
                    AnimalVar animal(i);
                    if (animal.GetKind() == 3 || animal.GetKind() == 4) {
                        cond = TRUE;
                        break;
                    }
                }
            }
            break;
        }
        case 0x59: {
            int n;
            if (Building_BarnsFull() && Barn_FindFreeSlot(&n)) {
                for (i = 0x37; i < 0x53; i++) {
                    AnimalVar animal(i);
                    if (animal.GetKind() == 1 || animal.GetKind() == 2) {
                        cond = TRUE;
                        break;
                    }
                }
            }
            break;
        }
        case 0x5a:
            if (!g_GameData->unk61EC[0].flag) {
                for (i = 0x37; i < 0x53; i++) {
                    AnimalVar animal(i);
                    if (animal.GetKind() == 1 || animal.GetKind() == 2) {
                        cond = TRUE;
                        break;
                    }
                }
            }
            break;
        case 0x5b:
            cond = PlayerEvent_HasBarnAndCoop();
            break;
        case 0x5c:
            if (!g_GameData->unk61EC[1].flag) {
                Item item;
                CopyItem(&item, &s_LetterMaterials[4]);
                if (Inventory_CountItem(&item) >= 100) {
                    cond = TRUE;
                }
            }
            break;
        case 0x5d:
            if (!g_GameData->unk61EC[2].flag) {
                Item item;
                CopyItem(&item, &s_LetterMaterials[5]);
                if (Inventory_CountItem(&item) >= 100) {
                    cond = TRUE;
                }
            }
            break;
        case 0x5e:
            if (!g_GameData->unk61EC[3].flag) {
                Item item;
                CopyItem(&item, &s_LetterMaterials[6]);
                if (Inventory_CountItem(&item) >= 100) {
                    cond = TRUE;
                }
            }
            break;
        case 0x5f:
            if (GameVar_Get(0x62)) {
                cond = TRUE;
            }
            break;
        case 0x60:
            if (Item_IsCursed(&g_GameData->item18) || Item_IsCursed((Item *)&g_GameData->accessory)) {
                cond = TRUE;
            }
            break;
        case 0x64:
            cond = g_GameData->unk61EC[4].flag ? TRUE : FALSE;
            break;
        case 0x65:
            if (GameVar_Get(0x61)) {
                cond = TRUE;
            }
            break;
        case 0x67:
            cond = _Z12GetEventFlagj(0x8e);
            break;
        case 0x6b:
        case 0x6c:
            cond = GameFlag_Test(0x732);
            break;
        case 0x76:
            if (_Z8GetMoneyv() >= 900000000) {
                cond = TRUE;
            }
            break;
        case 0xf3:
        case 0xf4:
        case 0xf5:
        case 0xf6:
        case 0xf7:
        case 0xf8:
        case 0xf9:
        case 0xfa:
        case 0xfb:
        case 0xfc:
        case 0xfd:
        case 0xfe:
        case 0xff:
        case 0x100:
        case 0x101:
        case 0x102:
        case 0x103:
        case 0x104:
        case 0x105:
        case 0x106:
        case 0x107:
            if (PlayerTitle_GetLevel() + 0xdf >= id) {
                cond = TRUE;
            }
            break;
        case 0x108:
        case 0x109:
        case 0x10a:
        case 0x10b:
        case 0x10c:
        case 0x10d:
        case 0x10e: {
            int need = 1000;
            for (int k = 0x108; k < id; k++) {
                need *= 10;
            }
            cond = _Z18Pedometer_GetStepsv() >= need;
            break;
        }
        case 0x10f:
        case 0x110:
        case 0x111:
        case 0x112:
        case 0x113:
        case 0x114:
        case 0x115: {
            int need = 1000;
            for (int k = 0x10f; k < id; k++) {
                need *= 10;
            }
            cond = FishRecord_GetTotalCaught() >= need;
            break;
        }
        case 0x116:
            cond = _Z12GetEventFlagj(0x327);
            break;
        case 0x117:
            cond = _Z12GetEventFlagj(0x33c);
            break;
        case 0x118:
            cond = _Z12GetEventFlagj(0x328);
            break;
        case 0x119:
            cond = _Z12GetEventFlagj(0x329);
            break;
        case 0x11a:
            cond = _Z12GetEventFlagj(0x32a);
            break;
        case 0x11b:
            cond = _Z12GetEventFlagj(0x32b);
            break;
        case 0x11c:
            cond = TRUE;
            for (i = 0; i < 9; i++) {
                if (!Stats_GetCounter(i)) {
                    cond = FALSE;
                    break;
                }
            }
            break;
        case 0x11d:
        case 0x11e:
        case 0x11f:
        case 0x120:
        case 0x121:
        case 0x122:
        case 0x123:
        case 0x124:
        case 0x125:
        case 0x126:
        case 0x127:
        case 0x128:
        case 0x129:
        case 0x12a:
        case 0x12b:
            cond = Shipment_IsItemComplete(id - 0x3a);
            break;
        case 0x12c:
        case 0x12d:
        case 0x12e:
        case 0x12f:
        case 0x130:
            cond = Shipment_IsItemComplete(s_LetterShipItems_12C[id - 0x12c]);
            break;
        case 0x131:
        case 0x132:
        case 0x133:
        case 0x134:
        case 0x135:
            cond = Shipment_IsItemComplete(id - 0x3a);
            break;
        case 0x136:
        case 0x137:
        case 0x138:
        case 0x139:
        case 0x13a:
        case 0x13b:
        case 0x13c:
        case 0x13d:
        case 0x13e:
        case 0x13f:
        case 0x140:
            cond = Shipment_AreItemsComplete(s_LetterShipGroups_136[id - 0x136]);
            break;
        case 0x141:
        case 0x142:
        case 0x143:
        case 0x144:
        case 0x145:
        case 0x146:
        case 0x147:
        case 0x148:
        case 0x149:
        case 0x14a:
        case 0x14b:
        case 0x14c:
        case 0x14d:
        case 0x14e:
        case 0x14f:
            cond = Shipment_IsItemComplete(id - 0x30);
            break;
        case 0x150:
        case 0x151:
        case 0x152:
        case 0x153:
        case 0x154:
            cond = Shipment_IsItemComplete(s_LetterShipItems_150[id - 0x150]);
            break;
        case 0x155:
            cond = Shipment_IsEveryItemRecorded();
            break;
        case 0x156:
            cond = Shipment_IsEverythingRecorded();
            break;
        case 0x157:
        case 0x158:
        case 0x159:
        case 0x15a:
        case 0x15b:
        case 0x15c:
        case 0x15d: {
            int need = 1000;
            for (int k = 0x157; k < id; k++) {
                need *= 10;
            }
            for (i = 0; i < 0x112; i++) {
                if (_Z17Shipment_GetCounti(i) >= need) {
                    cond = TRUE;
                    break;
                }
            }
            break;
        }
        case 0x15e:
            cond = Building_AreAllBuilt();
            break;
        case 0x15f:
            cond = Building_AreAllInState(0);
            break;
        case 0x160:
            cond = Building_AreAllInState(1);
            break;
        case 0x161:
            cond = Building_AreAllInState(2);
            break;
        case 0x162:
            cond = Building_AreAllInState(3);
            break;
        case 0x163: {
            GameData *gd = g_GameData;
            if (gd->unk61EC[0].unk0_3 && gd->unk61EC[1].unk0_3 && gd->unk61EC[2].unk0_3 &&
                gd->unk61EC[3].unk0_3 && gd->unk61EC[4].unk0_3 && gd->unk61EC[5].unk0_3 &&
                gd->unk61EC[6].unk0_3 && gd->unk61EC[7].unk0_3 && gd->unk61EC[8].unk0_3 &&
                gd->unk61EC[9].unk0_3 && GameFlag_Test(0x790) && GameFlag_Test(0x791)) {
                cond = TRUE;
            }
            break;
        }
        case 0x164:
            if (_Z14Recipe_IsKnownj(0x31) && _Z14Recipe_IsKnownj(0xc) && _Z14Recipe_IsKnownj(0x27) &&
                _Z14Recipe_IsKnownj(0x71) && _Z14Recipe_IsKnownj(0x16) && _Z14Recipe_IsKnownj(0x32) &&
                _Z14Recipe_IsKnownj(0x33) && _Z14Recipe_IsKnownj(0x34) && _Z14Recipe_IsKnownj(0x36) &&
                _Z14Recipe_IsKnownj(0x37) && _Z14Recipe_IsKnownj(0x38) && _Z14Recipe_IsKnownj(0x39) &&
                _Z14Recipe_IsKnownj(0x3a) && _Z14Recipe_IsKnownj(0x35) && _Z14Recipe_IsKnownj(0x3b) &&
                _Z14Recipe_IsKnownj(0x3c) && _Z14Recipe_IsKnownj(0x3d)) {
                cond = TRUE;
            }
            break;
        case 0x165:
            cond = _Z22Recipe_KnowsAtLeast134v();
            break;
        case 0x166:
            CardList_CountCollected(0, &count, 0);
            if (count >= 0x260) {
                cond = TRUE;
            }
            break;
        case 0x167:
            CardList_CountCollected(1, &count, 0);
            if (count >= 0x260) {
                cond = TRUE;
            }
            break;
        case 0x168:
            CardList_CountCollected(2, &count, 0);
            if (count >= 0x260) {
                cond = TRUE;
            }
            break;
        case 0x169:
            CardList_CountCollected(3, &count, 0);
            if (count >= 0x260) {
                cond = TRUE;
            }
            break;
        case 0x16a:
            CardList_CountCollected(4, &count, 0);
            if (count >= 0x260) {
                cond = TRUE;
            }
            break;
        case 0x16b: {
            int c0;
            int c1;
            int c2;
            int c3;
            int c4;
            CardList_CountCollected(0, &c0, 0);
            CardList_CountCollected(1, &c1, 0);
            CardList_CountCollected(2, &c2, 0);
            CardList_CountCollected(3, &c3, 0);
            CardList_CountCollected(4, &c4, 0);
            if (c0 >= 0x260 && c1 >= 0x260 && c2 >= 0x260 && c3 >= 0x260 && c4 >= 0x260) {
                cond = TRUE;
            }
            break;
        }
        case 0x16c:
            cond = TRUE;
            for (i = 0; i < 0x2f4; i++) {
                if (!GameFlag_Test(i + 0x47)) {
                    cond = FALSE;
                    break;
                }
            }
            break;
        case 0x16d:
            cond = GameFlag_Test(0x792);
            break;
        case 0x16e:
            if (clock->GetTime() / 4320000 >= 255) {
                cond = TRUE;
            }
            break;
        case 0x16f:
            cond = HSprite_IsTeamExperienceMax(0x53);
            break;
        case 0x170:
            cond = HSprite_IsTeamExperienceMax(0x5f);
            break;
        case 0x171:
            cond = HSprite_IsTeamExperienceMax(0x6b);
            break;
        case 0x172:
            cond = HSprite_IsTeamExperienceMax(0x77);
            break;
        case 0x173:
            cond = HSprite_IsTeamExperienceMax(0x83);
            break;
        case 0x174:
            cond = HSprite_IsTeamExperienceMax(0x8f);
            break;
        case 0x175:
            cond = HSprite_IsTeamExperienceMax(0x9b);
            break;
        case 0x176:
            if (HSprite_CountAllFound(scene) == 0x65) {
                cond = TRUE;
            }
            break;
        }
        if (cond) {
            Letter_Deliver(id);
        }
    }

    if (_Z12GetEventFlagj(0x4f3) && !GameVar_Get(0x6b)) {
        Letter_Deliver(8);
    }
    if (today == 0x101) {
        Letter_Deliver(0x46);
    }
    if (today == 0x11e) {
        Letter_Deliver(0x47);
    }
    if (today == 0x1e) {
        Letter_Deliver(0x4c);
    }
    if (today == 0x11e) {
        Letter_Deliver(0x4d);
    }
    if (today == 0x31e) {
        Letter_Deliver(0x4e);
    }
    if (today == 0x1e) {
        Letter_Deliver(0x61);
    }
    if (today == 0x11e) {
        Letter_Deliver(0x62);
    }
    if (today == 0x31e) {
        Letter_Deliver(0x63);
    }
    if (!GameFlag_Test(0x652) && _Z12GetEventFlagj(0x2b0) && GameVar_Get(0x90)) {
        Letter_Deliver(0x66);
        GameFlag_Set(0x652);
    }
    if (!GameFlag_Test(0x653) && _Z12GetEventFlagj(0x2df)) {
        Letter_Deliver(0x66);
        GameFlag_Set(0x653);
    }

    if (today == 1) {
        for (id = 9; id < 0x1f; id++) {
            switch (id) {
            case 9:
                npcF = 2;
                if (_Z12GetEventFlagj(0x389) || _Z12GetEventFlagj(0x10a)) {
                    continue;
                }
                break;
            case 10:
                npcF = 2;
                if (!_Z12GetEventFlagj(0x389)) {
                    continue;
                }
                break;
            case 11:
                npcF = 0xf;
                break;
            case 12:
                npcF = 0x19;
                if (_Z12GetEventFlagj(0x38e)) {
                    continue;
                }
                break;
            case 13:
                npcF = 0x19;
                if (!_Z12GetEventFlagj(0x38e)) {
                    continue;
                }
                break;
            case 14:
                npcF = 0x1a;
                break;
            case 15:
                npcF = 0x11;
                break;
            case 16:
                npcF = 6;
                if (_Z12GetEventFlagj(0xd8)) {
                    continue;
                }
                break;
            case 17:
                npcF = 6;
                if (_Z12GetEventFlagj(0xd8)) {
                    continue;
                }
                break;
            case 18:
                npcF = 0xa;
                break;
            case 19:
                Letter_Deliver(id);
                continue;
            case 20:
                npcF = 0x27;
                break;
            case 21:
                npcF = 0x25;
                break;
            case 22:
                npcF = 0x24;
                break;
            case 23:
                npcF = 0x26;
                break;
            case 24:
                npcF = 0x23;
                break;
            case 25:
                npcF = 0x2b;
                break;
            case 26:
                npcF = 0x2a;
                break;
            case 27:
                npcF = 0x29;
                break;
            case 28:
                npcF = 0x2c;
                break;
            case 29:
                npcF = 0x28;
                break;
            case 30:
                Letter_Deliver(id);
                continue;
            }
            if (NpcFriendship(npcF) >= 100) {
                Letter_Deliver(id);
            }
        }
    }

    BOOL birthday = FALSE;
    u8 bday = _Z18Entity_GetBirthdayi(0);
    int day = clock->GetDay();
    int season = clock->GetSeason();
    u8 doy = season * 30 + day;
    if (doy == bday) {
        if (Letter_AreNineFlagsClear()) {
            birthday = TRUE;
        }
    }
    if (birthday) {
        for (id = 0x1f; id < 0x2d; id++) {
            switch (id) {
            case 0x1f:
                npcA = 2;
                break;
            case 0x20:
                npcA = 3;
                break;
            case 0x21:
                npcA = 4;
                break;
            case 0x22:
                npcA = 0xe;
                break;
            case 0x23:
                npcA = 7;
                break;
            case 0x24:
                npcA = 0x27;
                break;
            case 0x25:
                npcA = 0x25;
                break;
            case 0x26:
                npcA = 0x24;
                break;
            case 0x27:
                npcA = 0x26;
                break;
            case 0x28:
                npcA = 0x23;
                break;
            case 0x29:
                npcA = 0x32;
                break;
            case 0x2a:
                npcA = 0x31;
                break;
            case 0x2b:
                npcA = 0x2d;
                break;
            case 0x2c:
                npcA = 0x33;
                break;
            }
            if (NpcAffection(npcA) >= 40000) {
                Letter_Deliver(id);
            }
        }
    }

    if (today == 0x30e && Letter_AreNineFlagsClear()) {
        for (id = 0x6d; id < 0x76; id++) {
            if (NpcAffection(s_LetterNpcEvents[id - 0x6d].npc) >= 20000) {
                Letter_Deliver(id);
            }
        }
    }

    int v = GameCounter_Get(0x1d);
    if (v != 0) {
        Letter_Deliver(v < 0x11 ? 0x87 - v : 0xa6 - v);
        GameCounter_Set(0x1d, 0);
    }
    v = GameCounter_Get(0x1e);
    if (v != 0) {
        Letter_Deliver(v < 0x11 ? 0xa6 - v : 0xc5 - v);
        GameCounter_Set(0x1e, 0);
    }
    v = GameCounter_Get(0x1f);
    if (v != 0) {
        Letter_Deliver(v < 0x11 ? 0xc5 - v : 0xe4 - v);
        GameCounter_Set(0x1f, 0);
    }
    v = GameCounter_Get(0x20);
    if (v != 0) {
        Letter_Deliver(v < 0x11 ? 0xe4 - v : 0x103 - v);
        GameCounter_Set(0x20, 0);
    }
}

// 0x02116b3c
BOOL Letter_AreNineFlagsClear(void) {
    if (!_Z12GetEventFlagj(0x10a) && !_Z12GetEventFlagj(0xcb) && !_Z12GetEventFlagj(0xd1) &&
        !_Z12GetEventFlagj(0xd8) && !_Z12GetEventFlagj(0xdf) && !_Z12GetEventFlagj(0x106) &&
        !_Z12GetEventFlagj(0x10d) && !_Z12GetEventFlagj(0x118) && !_Z12GetEventFlagj(0x11e)) {
        return TRUE;
    }
    return FALSE;
}

// 0x02116bec
BOOL Shipment_IsItemComplete(int item) {
    for (int i = 0; i <= 99; i++) {
        if (!_Z19Shipment_IsRecordediii(0, item, i)) {
            return FALSE;
        }
        if (!_Z19Shipment_IsRecordediii(1, item, i)) {
            return FALSE;
        }
        if (!_Z19Shipment_IsRecordediii(2, item, i)) {
            return FALSE;
        }
    }
    return TRUE;
}

// 0x02116c6c
BOOL Shipment_AreItemsComplete(int base) {
    for (int i = 0; i < 3; i++) {
        if (!Shipment_IsItemComplete(base + i)) {
            return FALSE;
        }
    }
    return TRUE;
}

// 0x02116ca0
BOOL Shipment_IsEveryItemRecorded(void) {
    int i;
    int item;
    for (item = 0; item < 0x196; item++) {
        for (i = 0; i <= 99; i++) {
            if (_Z19Shipment_IsRecordediii(0, item, i) || _Z19Shipment_IsRecordediii(1, item, i) ||
                _Z19Shipment_IsRecordediii(2, item, i)) {
                goto next;
            }
        }
        return FALSE;
    next:;
    }
    return TRUE;
}

// 0x02116d34
BOOL Shipment_IsEverythingRecorded(void) {
    int i;
    int item;
    for (item = 0; item < 0x196; item++) {
        for (i = 0; i <= 99; i++) {
            if (!_Z19Shipment_IsRecordediii(0, item, i) && !_Z19Shipment_IsRecordediii(1, item, i) &&
                !_Z19Shipment_IsRecordediii(2, item, i)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// 0x02116dc4
BOOL Building_AreAllBuilt(void) {
    if (Building_GetHouseLevel() < 2) {
        return FALSE;
    }
    for (int id = 0x41; id < 0x48; id++) {
        if (Buildings()[(u32)(id - 0x41)].type == 0xff) {
            return FALSE;
        }
    }
    for (int id = 3; id < 0x10; id++) {
        if (!BuildingRecs()[id - 3].flag) {
            return FALSE;
        }
    }
    if (!BuildingRecs()[10 - 3].flag) {
        return FALSE;
    }
    if (!BuildingRecs()[11 - 3].flag) {
        return FALSE;
    }
    if (Building_Count12To14() < 2) {
        return FALSE;
    }
    return BuildingRecs()[15 - 3].flag ? TRUE : FALSE;
}

// 0x02116eac
BOOL Building_AreAllInState(int state) {
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        if (b->type == 0xff) {
            return FALSE;
        }
        if (b->state != state) {
            return FALSE;
        }
    }
    for (int id = 3; id < 0x10; id++) {
        if (id != 15) {
            Unk61ECRec *r = &BuildingRecs()[id - 3];
            if (!r->flag) {
                return FALSE;
            }
            if (r->paletteVariant != state) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// 0x02116f5c
BOOL PlayerEvent_HasBarnAndCoop(void) {
    int coops = 0;
    int barns = 0;
    for (int id = 0x41; id < 0x48; id++) {
        u8 type = Buildings()[(u32)(id - 0x41)].type;
        if (type == 2) {
            coops++;
        }
        if (type == 1) {
            barns++;
        }
    }
    return coops > 0 && barns > 0;
}

// 0x02116fb8
BOOL HSprite_IsTeamExperienceMax(int base) {
    for (int i = 0; i < 12; i++) {
        SpriteRefObj ref;
        SpriteRef_Init(&ref, base + i);
        int v = ref.Data()->vfunc10();
        SpriteRef_Destroy(&ref);
        if (v < 0xff) {
            return FALSE;
        }
    }
    return TRUE;
}

// 0x02117020
void Letter_Deliver(int id) {
    switch (id) {
    case 0x68:
    case 0x69:
    case 0x6a:
        if (GameFlag_Test(id + 0x4db)) {
            return;
        }
    }
    GameFlag_Set(id + 0x364);
}

// 0x02117058
int Letter_Receive(int id) {
    int result = 0;
    if (id >= 0x6d && id < 0x76) {
        GameVar_Set(s_LetterNpcEvents[id - 0x6d].var, 1);
        result |= 1;
    }
    GameFlag_Set(id + 0x4db);
    return result;
}

// 0x021170a8
int Letter_CountNew(void) {
    int n = 0;
    if (g_GameData->language != 0) {
        return 0;
    }
    for (int i = 0; i < 0x177; i++) {
        if (GameFlag_Test(i + 0x364)) {
            n++;
        }
    }
    return n;
}

// 0x02117100
int Newspaper_CountNew(void) {
    int n = 0;
    if (g_GameData->language != 0) {
        return 0;
    }
    for (int i = 0; i < 0x35; i++) {
        if (GameFlag_Test(i + 0x654)) {
            n++;
        }
    }
    return n;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
// EntityId of the marriage candidates; continues in s_LetterMaterials.candidates6
extern const u16 s_LetterCandidates[] = {
     2,  3,  4, 14,  7, 39,
};
extern const LetterItems s_LetterMaterials = {
    { 37, 36, 38, 35, 50, 49, 45, 51 },
    { { 0x18D, 0, 1 }, { 0x18E, 0, 1 }, { 0x18F, 0, 1 } },
};
// shipment conditions of letters 0x12C.., 0x136.. and 0x150..: item ids or groups
extern const u16 s_LetterShipItems_12C[] = {
    242, 244, 246, 245, 243,
};
extern const u16 s_LetterShipGroups_136[] = {
    252, 258, 255, 370, 374, 364, 367, 358, 361,  46,  43,
};
extern const u16 s_LetterShipItems_150[] = {
    288, 290, 292, 291, 289,
};
// letters 0x6D..0x75: { villager (EntityId), game variable }
extern const EventNpc s_LetterNpcEvents[] = {
    { 0x27, 25 },
    { 0x25, 22 },
    { 0x24, 24 },
    { 0x26, 26 },
    { 0x23, 23 },
    { 0x2D, 27 },
    { 0x33, 28 },
    { 0x32, 29 },
    { 0x31, 30 },
};
extern const u16 data_02157b42 = 0;
// by letter - 0x2D: years after the wedding day
extern const U8Table<28> s_LetterAnniversaryYears = { {
     1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 20,
    25, 30, 35, 40, 45, 50, 55, 60, 75,  0,  0,  0,
} };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
