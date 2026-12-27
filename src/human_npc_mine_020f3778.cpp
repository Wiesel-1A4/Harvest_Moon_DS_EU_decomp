#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/GameClock.h"
#include "game/inventory.h"

/*
 * Human NPCs: daily relationship update, schedule selection and movement along the routes.
 */

#include "game/npc.h"
#include "game/MapWarp.h"
#include "game/data_table.h"

inline const NpcMoves *HumanNpc_Moves(NpcSchedule *s) {
    return s->route[s->routePos].moves;
}
inline const NpcMoveStep *HumanNpc_Step(HumanNpc *self) {
    NpcSchedule *s = self->schedule;
    return &HumanNpc_Moves(s)->steps[s->unkC[0]];
}

/* Current movement step of a human NPC (a macro: as an inline its route address in a condition
   comes out as smulbb + register offset instead of the ROM's mla). */
#define HUMANNPC_STEP(self)     (&(self)->schedule->route[(self)->schedule->routePos].moves->steps[(self)->schedule->unkC[0]])
/* Field scene and player fields read by HumanNpc_Update (layouts unknown). */
struct HNUScene {
    u8 pad[0x368];
    int unk368;          /* 0x368 */
};
struct HNUPlayer {
    u8 pad[0x645];
    u8 action;           /* 0x645: 0x16..0x19 let NPCs move while the player is indoors */
};
/* NpcSchedule+0x10 is an s16 stop timer (updates, NpcMoveStep::wait * 60). */
#define SCHED_TIMER(s) (*(s16 *)&(s)->unk10[0])
/* Game clock accessor constructed and never used (only its vptr store remains). */
struct DeadClock5658 {
    void *vtable;
    DeadClock5658() : vtable(vtbl_ClockVar) {}
    ~DeadClock5658() {}
};
extern "C" {

extern const char s_FourDirections[];
extern u16 s_MineCell1004Items[];
extern GridSize s_GridSizeByMap[];
extern MineFloorDef s_ExcavationSiteDef;
extern MineFloorDef s_MineFloorDefs[];
extern const u8 s_MineCellKindStarts[];
extern const ScheduleVariant s_Schedule_Barney[];
extern const ScheduleVariant s_Schedule_ChildStage2[];
extern const ScheduleVariant s_Schedule_ChildStage1[];
extern const ScheduleVariant s_Schedule_ChildStage0[];
extern const ScheduleVariant s_Schedule_HughWithChild[];
extern const ScheduleVariant s_Schedule_KateWithChild[];
extern const ScheduleVariant s_Schedule_Mimi[];

extern MineGridTables s_MineGridTables;
extern const ScheduleVariant *s_NpcSchedules[];
extern GameData *g_GameData;
extern char g_MapIcons[];
extern MineGrid g_MineGrid;
extern char g_SpriteGfxCache[];
void UiPos_SetShown(void *p, int flag);
void _ZN18ScopedRucksackViewD1Ev(RucksackViewObj *self);
BOOL ItemView54_HasRoom(RucksackViewObj *view, const Item *item, int count);
void _ZNK8TimeBase16GetFestivalTodayEv(void);
BOOL _Z12GetEventFlagj(u32 id);
int GameVar_Get(int id);
int Marriage_GetSpouse(void);
bool Stats_GetFlag(int index);
void Stats_SetItemFlag(int id);
void Stats_IncBuriedItemsDug(void);
void Stats_IncMineCellItems(void);
void _ZN6NpcRefC1Ei(void);
void _ZN6NpcRef13AddFriendshipEi(void);
void _ZN6NpcRef14ClearDailyFlagEv(void);
int Child_GetAffection(void);
void Money_PayPendingIncome(void);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
BOOL Inventory_CountItem(Item *item);
BOOL Map_IsIndoors(int map);
BOOL GameFlag_Test(int flag);
void GameFlag_Set(int flag);
int Weather_GetToday(void);
int Rand_UpTo(int max);
int Rand_Range(int min, int max);
BOOL Rand_Chance(u32 percent);
void MapIcons_Spawn(void *a, int id, int b, float x, float y);
BOOL WorkOrder_IsPending(void);
void WorkOrder_Start(void);
BOOL WorkOrder_SelectCarpenterRoute(NpcSchedule *s);
void WorkOrder_RunTalkScript(void *a);
BOOL WorkOrder_PlaceCarpenter(HumanNpc *npc);
BOOL WorkOrder_PlaceCarpenterOnSite(HumanNpc *npc);
BOOL UiPos_IsShown(s32 *pos);
EntityPos *Entity_GetPosConst(Entity *self);
EntityPos *Entity_GetPos(Entity *self);
void Entity_Detach(Entity *self);
void Entity_Attach(Entity *self);
void Entity_SetPixelX(Entity *self, int x);
void Entity_SetPixelY(Entity *self, int y);
void Entity_SetFineX(Entity *self, s32 x);
void Entity_SetFineY(Entity *self, s32 y);
void Entity_LoadCharGfx(Entity *self, int which);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSet(Entity *self, int set);
void Entity_SetAnimSetDir(Entity *self, int a, int dir);
void Entity_SetPosFlags(Entity *self, int a);
void Entity_ClearPosFlags(Entity *self, int a);
MapObj *Entity_FindMap(Entity *self, void *scene);
Entity *Entity_MatchMap(Entity *self, int id, int flag);
MapWarp *Warp_Find(int map, s32 x, s32 y, int *outIndex);
void Warp_SetMineEntryIndex(int n);
int Map_GetAttr(MapObj *map, int x, int y);
void Map_SetAttrRect(Entity *obj, int x, int y, int w, int h, u8 a, u8 b);
void Map_PutPatch(Entity *self, int x, int y, int patch);
void Map_ApplyPatchSet(Entity *self, u16 index);
void Map_SetDoor(Entity *e, int a, int b);
void Map_DrawFieldTile(Entity *e, int x, int y, int a);
void HumanNpc_PlaceOnRoute(HumanNpc *self, int mapId);
BOOL HumanNpc_IsBlockedByPlayer(HumanNpc *self);
BOOL HumanNpc_IsBlockedByNpc(HumanNpc *self);
void Entity_SetDoorOnShownMaps(Entity *self, int id, int a, int b);
BOOL HumanNpc_IsNextStopDue(HumanNpc *self, int hour, int minute);
void Mine_DrawCells(Entity *map);
u8 *Mine_GetCell(int id, int x, int y);
void Mine_ClearCell(int x, int y);
void Mine_GenerateFloor(int id);
u8 Mine_GetId(void);
u16 Mine_GetFloor(void);
void Mine_ClearFloorFlags(void);
int Mine_GetFloorType(int kind, u32 value);
int Mine_MapCellKindA(int kind, u32 value);
int Mine_GetSeasonIndex(void);
int Mine_MapCellKindB(int kind, u32 value);
void MineGrid_EraseTopPatch(void);
void MineGrid_PutBottomPatch(void);
MapObj *FieldScene_GetMap(void *scene, int which);
HNUPlayer *FieldScene_GetPlayer(void *scene);
Entity *FieldScene_GetEntity(void *scene, int which);
BOOL SpriteGfx_Release(void *self, int kind, int id, BOOL mainScreen);
void SpriteAnim_InitCharacter(int id, int *p, int which);
void SpriteGfx_ReuseCharacter(int id, int *p, int which);
void MIi_CpuClear16(u16 value, void *dest, u32 size);
void MIi_CpuClear32(u32 value, void *dest, u32 size);
void _fflt(void);

// 0x020f3778
void HumanNpc_Setup(HumanNpc *self, void *arg) {
    self->scene = arg;
    self->state = 1;
    self->unk71_0 = 0;
    self->unk74 = 0;
    self->unk75 = 0;
    self->unk7E = 0;
    self->unk78 = 0x55;
    self->onSubMap = 0;
    self->onMainMap = 0;
    self->schedule->table = s_NpcSchedules[self->id];
    if (self->schedule->table != NULL) {
        self->schedule->routeLen = self->schedule->table->nRoute;
        self->schedule->routePos = 0;
    }
}

// 0x020f37ec
void HumanNpc_DailyUpdate(HumanNpc *self) {
    int aff;
    int aff1;
    NpcRec *rec;
    self->onSubMap = 0;
    self->onMainMap = 0;
    rec = &g_GameData->npc[self->id - 1];
    NpcRef ref(self->id);
    aff = rec->affection;
    aff1 = aff;
    if (rec->flag0) {
        ref.AddFriendship(1);
        if (Marriage_GetSpouse() == -1 && self->id != 1) {
            aff += 200;
        }
    }
    if (rec->flag0 || rec->flag1) {
        rec->counter = 0;
    } else {
        if (rec->counter != 0) {
            int id = self->id;
            if (id != Marriage_GetSpouse()) {
                if (id == 1 || id == 0x21 || id == 0x22) {
                    if (_Z12GetEventFlagj(0x253) || _Z12GetEventFlagj(0x254) || _Z12GetEventFlagj(0x255) ||
                        _Z12GetEventFlagj(0x256) || _Z12GetEventFlagj(0x257) || _Z12GetEventFlagj(0x25b) ||
                        _Z12GetEventFlagj(0x25a) || _Z12GetEventFlagj(0x259) || _Z12GetEventFlagj(0x258)) {
                        if (Rand_Chance(10)) {
                            ref.AddFriendship(-1);
                            if (self->id != 1) {
                                aff -= 200;
                            }
                        }
                    }
                } else if (id == 0x23 || id == 0x24 || id == 0x25 || id == 0x26 || id == 0x27 || id == 0x28 ||
                           id == 0x29 || id == 0x2a || id == 0x2b || id == 0x2c || id == 1 || id == 0x21 ||
                           id == 0x22 || id == 0x2d) {
                    if (GameVar_Get(100) && Rand_Chance(10)) {
                        ref.AddFriendship(-1);
                        if (self->id != 1) {
                            aff -= 200;
                        }
                    }
                } else {
                    if (Rand_Chance(10)) {
                        ref.AddFriendship(-1);
                        if (self->id != 1) {
                            aff -= 200;
                        }
                    }
                }
            }
        }
        rec->counter++;
    }
    rec->flag0 = 0;
    rec->flag1 = 0;
    if (Marriage_GetSpouse() != -1) {
        if (self->id == Marriage_GetSpouse()) {
            if (rec->counter > 4 && Rand_Chance(10)) {
                aff -= 1000;
            }
            switch (Marriage_GetSpouse()) {
            case 2:
                if (_Z12GetEventFlagj(0x24a)) {
                    rec->value2++;
                }
                break;
            case 3:
                if (_Z12GetEventFlagj(0x24b)) {
                    rec->value2++;
                }
                break;
            case 4:
                if (_Z12GetEventFlagj(0x24c)) {
                    rec->value2++;
                }
                break;
            case 7:
                if (_Z12GetEventFlagj(0x24d)) {
                    rec->value2++;
                }
                break;
            case 0xe:
                if (_Z12GetEventFlagj(0x24e)) {
                    rec->value2++;
                }
                break;
            case 0x2d:
                if (_Z12GetEventFlagj(0x24f)) {
                    rec->value2++;
                }
                break;
            case 0x33:
                if (_Z12GetEventFlagj(0x250)) {
                    rec->value2++;
                }
                break;
            case 0x32:
                if (_Z12GetEventFlagj(0x251)) {
                    rec->value2++;
                }
                break;
            case 0x31:
                if (_Z12GetEventFlagj(0x252)) {
                    rec->value2++;
                }
                break;
            }
        } else {
            aff -= 100;
        }
        if (self->id == 1) {
            if (_Z12GetEventFlagj(0x253) || _Z12GetEventFlagj(0x254) || _Z12GetEventFlagj(0x255) ||
                _Z12GetEventFlagj(0x256) || _Z12GetEventFlagj(0x257) || _Z12GetEventFlagj(0x25b) ||
                _Z12GetEventFlagj(0x25a) || _Z12GetEventFlagj(0x259) || _Z12GetEventFlagj(0x258)) {
                aff1++;
                if (aff1 < 0) {
                    aff1 = 0;
                }
                if (aff1 > 0x200) {
                    aff1 = 0x200;
                }
            }
        }
    }
    if (aff < 0) {
        aff = 0;
    }
    if (aff > 0xffff) {
        aff = 0xffff;
    }
    if (self->id == 1) {
        rec->affection = aff1;
    } else {
        rec->affection = aff;
    }
    if (self->id == 0x2f) {
        WorkOrder_Start();
    }
}

// 0x020f3e60
void HumanNpc_SelectSchedule(HumanNpc *self) {
    /* Picks today's ScheduleVariant: day kind (0 any, 1..7 weekday, 8 storm / festival, 9.. special
       days), weather (-1 any, 0 sunny, 1 rain / snow), special (5 spouse, ...) and flag (game var 100)
       must all match; the last match wins, but a match on a specific day ends the search at once
       unless the table also has "any day" variants and the matched flag is -1. */
    u8 i;
    u8 j;
    int day;
    int special;
    int id;
    u8 sel;
    u8 found;
    int weather;
    s8 flag;
    const ScheduleVariant *chosen;
    u8 hasAny;
    const ScheduleVariant *v;
    found = FALSE;
    day = -1;
    weather = -1;
    special = -1;
    flag = -1;

    if (self->id == 0x2f && WorkOrder_SelectCarpenterRoute(self->schedule)) {
        return;
    }
    id = self->id;
    if ((id == 0x23 || id == 0x24 || id == 0x25 || id == 0x26 || id == 0x27 || id == 0x29 || id == 0x2a ||
         id == 0x2b || id == 0x2c) && GameVar_Get(100) == 0) {
        self->schedule->route = NULL;
        return;
    }
    if (_Z12GetEventFlagj(0x253) || _Z12GetEventFlagj(0x254) || _Z12GetEventFlagj(0x255) ||
        _Z12GetEventFlagj(0x256) || _Z12GetEventFlagj(0x257) || _Z12GetEventFlagj(0x25b) ||
        _Z12GetEventFlagj(0x25a) || _Z12GetEventFlagj(0x259) || _Z12GetEventFlagj(0x258)) {
        if (self->id == 1) {
            if (Child_GetAffection() >= 0 && Child_GetAffection() <= 0xf0) {
                self->schedule->table = s_Schedule_ChildStage0;
            } else if (Child_GetAffection() > 0xf0 && Child_GetAffection() <= 0x1e0) {
                self->schedule->table = s_Schedule_ChildStage1;
            } else {
                self->schedule->table = s_Schedule_ChildStage2;
            }
            self->schedule->routeLen = self->schedule->table->nRoute;
            self->schedule->routePos = 0;
        }
        if (self->id == 0xb) {
            self->schedule->table = s_Schedule_KateWithChild;
            self->schedule->routeLen = self->schedule->table->nRoute;
            self->schedule->routePos = 0;
        }
        if (self->id == 0xc) {
            self->schedule->table = s_Schedule_HughWithChild;
            self->schedule->routeLen = self->schedule->table->nRoute;
            self->schedule->routePos = 0;
        }
        if (self->id == 0x21) {
            self->schedule->table = s_Schedule_Barney;
            self->schedule->routeLen = self->schedule->table->nRoute;
            self->schedule->routePos = 0;
        }
        if (self->id == 0x22) {
            self->schedule->table = s_Schedule_Mimi;
            self->schedule->routeLen = self->schedule->table->nRoute;
            self->schedule->routePos = 0;
        }
    }
    v = self->schedule->table;
    if (v == NULL) {
        self->schedule->route = NULL;
        return;
    }
    hasAny = FALSE;
    for (j = 0; v[j].route != NULL; j++) {
        if (v[j].day == 0) {
            hasAny = TRUE;
        }
    }
    i = 0;
    sel = 0;
    for (; (v = self->schedule->table)[i].route != NULL; i++) {
        if (v[i].day == 0) {
            day = 0;
        } else if (Weather_GetToday() == 3 || Weather_GetToday() == 4) {
            day = 8;
        } else {
            GameClockObj clock;
            int f = clock->GetFestivalToday();
            if (f >= 0 && f <= 0xd && f != 1) {
                day = 8;
            } else {
                switch (GameClockObj()->GetTime() / 36000 % 7) {
                case 0: day = 1; break;
                case 1: day = 2; break;
                case 2: day = 3; break;
                case 3: day = 4; break;
                case 4: day = 5; break;
                case 5: day = 6; break;
                case 6: day = 7; break;
                }
                if (self->id == 0x28) {
                    if (GameClockObj()->GetSeason() == 1) {
                        day = 0xf;
                    } else {
                        day = -1;
                    }
                }
            }
            id = self->id;
            if (id == 2) {
                if (GameVar_Get(0x56)) day = 9;
            } else if (id == 3) {
                if (GameVar_Get(0x56)) day = 0xa;
            } else if (id == 4) {
                if (GameVar_Get(0x56)) day = 0xb;
            } else if (id == 7) {
                if (GameVar_Get(0x56)) day = 0xc;
            } else if (id == 0xe) {
                if (GameVar_Get(0x56)) day = 0xd;
            } else if (id == 0x32) {
                if (GameVar_Get(0x56)) day = 0xe;
            }
        }
        if (self->id == 0x31 && self->id != Marriage_GetSpouse()) {
            if (!_Z12GetEventFlagj(0x11c)) {
                if (day != 0 && day != 8) {
                    break;
                }
            } else if (_Z12GetEventFlagj(0x11c) == 1) {
                if (GameVar_Get(0x63)) {
                    break;
                }
                if (day != 3) {
                    continue;
                }
            }
        }
        if (self->schedule->table[i].weather == -1) {
            weather = -1;
        } else {
            switch (Weather_GetToday()) {
            case 0: weather = 0; break;
            case 1: weather = 1; break;
            case 2: weather = 1; break;
            }
        }
        if (_Z12GetEventFlagj(0x253) || _Z12GetEventFlagj(0x254) || _Z12GetEventFlagj(0x255) ||
            _Z12GetEventFlagj(0x256) || _Z12GetEventFlagj(0x257) || _Z12GetEventFlagj(0x25b) ||
            _Z12GetEventFlagj(0x25a) || _Z12GetEventFlagj(0x259) || _Z12GetEventFlagj(0x258)) {
            if ((u32)(self->id - 0x14) <= 1) {
                special = 4;
            }
        }
        id = self->id;
        if (id == Marriage_GetSpouse()) {
            special = 5;
        }
        if (id == 2) {
            if (_Z12GetEventFlagj(0x389)) special = 0xf;
        } else if (id == 3) {
            if (_Z12GetEventFlagj(0x38e)) special = 0xd;
        } else if (id == 4) {
            if (_Z12GetEventFlagj(0x37a)) special = 0xe;
        } else if (id == 7) {
            if (_Z12GetEventFlagj(0x37f)) special = 0xc;
        } else if (id == 0xe) {
            if (_Z12GetEventFlagj(0x384)) special = 0xb;
        } else if (id == 0x10) {
            if (_Z12GetEventFlagj(0x389)) special = 9;
        } else if (id == 0x19) {
            if (_Z12GetEventFlagj(0x38e)) special = 7;
        } else if (id == 0x18) {
            if (_Z12GetEventFlagj(0x37a)) special = 8;
        } else if (id == 0x12) {
            if (_Z12GetEventFlagj(0x37f)) special = 0xa;
        } else if (id == 0xd) {
            if (_Z12GetEventFlagj(0x384)) special = 6;
        }
        if (self->id == 0x1a && day == 0) {
            GameClockObj clock2;
            special = clock2->GetFestivalToday();
            if (Weather_GetToday() == 3 || Weather_GetToday() == 4) {
                special = 3;
            } else if (special >= 0 && special <= 0xd && special != 1) {
                special = 3;
            } else {
                BOOL t = GameClockObj()->GetDay() == 2 ? TRUE : FALSE;
                if (!t) t = GameClockObj()->GetDay() == 7 ? TRUE : FALSE;
                if (!t) t = GameClockObj()->GetDay() == 12 ? TRUE : FALSE;
                if (!t) t = GameClockObj()->GetDay() == 17 ? TRUE : FALSE;
                if (!t) t = GameClockObj()->GetDay() == 22 ? TRUE : FALSE;
                if (!t) t = GameClockObj()->GetDay() == 27 ? TRUE : FALSE;
                if (t) {
                    special = 2;
                } else {
                    special = 3;
                }
            }
        }
        if (self->id == 0x1f) {
            if (GameClockObj()->GetSeason() == 3) {
                special = 0x10;
            } else {
                special = -1;
            }
        }
        if (self->schedule->table[i].flag == -1) {
            flag = -1;
        } else if (GameVar_Get(100)) {
            flag = 0;
        }
        v = &self->schedule->table[i];
        if (day == v->day && weather == v->weather && special == v->special && flag == v->flag) {
            chosen = v;
            sel = i;
            found = TRUE;
            if (day != 0 && (!hasAny || !flag)) {
                break;
            }
        }
    }
    if (!found) {
        self->schedule->route = NULL;
        return;
    }
    self->schedule->route = chosen->route;
    self->schedule->variant = sel;
    self->schedule->routePos = 0;
    self->schedule->routeLen = chosen->nRoute;
    self->schedule->unkC[0] = 0;
    self->schedule->unkC[1] = HumanNpc_Moves(self->schedule)->count;
}

// 0x020f49f0
void HumanNpc_CheckOnMap(HumanNpc *self, MapObj *map, int which) {
    if (self->state == 6) {
        return;
    }
    if (which != 0) {
        self->onMainMap = 0;
        if (map->id == Entity_GetPos(self)->map) {
            self->onMainMap = 1;
            if (self->id == 0x32 && Entity_GetPos(self)->map != 0x30 && Mine_GetId() != 2 &&
                Mine_GetFloor() != 0xff) {
                self->onMainMap = 0;
            }
            if (self->onSubMap != 0) {
                SpriteGfx_ReuseCharacter(self->id, &self->cellAnim, 1);
            } else {
                SpriteAnim_InitCharacter(self->id, &self->cellAnim, 1);
                Entity_SetAnimSetDir(self, self->animSet, Entity_GetPos(self)->dir);
                self->unk1C = 3;
                self->unk1D = 2;
            }
        }
        if (g_GameData->entityPos[0].map == 1 && self->id == 0x2f) {
            if (WorkOrder_IsPending()) {
                WorkOrder_RunTalkScript(self->scene);
            } else {
                WorkOrder_PlaceCarpenterOnSite(self);
            }
        }
    } else {
        self->onSubMap = 0;
        if (map->id == Entity_GetPos(self)->map) {
            self->onSubMap = 1;
            if (self->onMainMap != 0) {
                SpriteGfx_ReuseCharacter(self->id, &self->cellAnim, 0);
            } else {
                SpriteAnim_InitCharacter(self->id, &self->cellAnim, 0);
                Entity_SetAnimSetDir(self, self->animSet, Entity_GetPos(self)->dir);
                self->unk1C = 3;
                self->unk1D = 2;
            }
        }
    }
    if (self->id == 0x31 && self->animSet == 3) {
        self->unk1D = 0;
    }
    UiPos_SetShown(&self->x, self->onMainMap != 0 || self->onSubMap != 0);
}

/* Map_IsIndoors with an unused clock accessor (only its vptr store stays; depth-1 stack local). */
inline BOOL HumanNpc_MapIsIndoors(int map) {
    DeadClock5658 clock;
    return Map_IsIndoors(map);
}
inline BOOL HumanNpc_IsOnIndoorMap(HumanNpc *self) {
    DeadClock5658 clock;
    return Map_IsIndoors(self->GetMap());
}
/* GameData view with an inline member for the farm building records (keeps base + n * 4 unfolded). */
struct GD61EC5658 {
    u8 pad[0x61EC];
    Unk61ECRec recs[13];
    Unk61ECRec *Rec(int n) { return &recs[n]; }
};
inline Unk61ECRec *Building5658(int n) {
    return ((GD61EC5658 *)g_GameData)->Rec(n);
}
// 0x020f4bac
BOOL HumanNpc_Update(HumanNpc *self, void *scene) {
    MapObj *map;
    int hour;
    int minute;
    const NpcMoveStep *step;
    s32 x = self->x;
    s32 y = self->y;
    if (self->schedule->route == NULL) {
        return FALSE;
    }
    map = Entity_FindMap(self, scene);
    if (map == NULL) {
        map = FieldScene_GetMap(scene, 1);
    }
    if (self->id == 0x2e) {
        if (!GameFlag_Test(0x796) && x == 0x26200 && y == 0x20800) {
            Money_PayPendingIncome();
            GameFlag_Set(0x796);
        }
        if (Entity_GetPos(self)->map == 0x40) {
            self->onMainMap = 1;
            return FALSE;
        }
    }
    if (self->id == 0x2f && ((HNUScene *)scene)->unk368 == 0 && WorkOrder_PlaceCarpenterOnSite(self)) {
        return FALSE;
    }
    if (self->id == 0x31 && self->animSet == 3) {
        self->unk1D = 0;
    }
    if (self->state == 7) {
        if (((HNUScene *)self->scene)->unk368 == 0) {
            self->state = 1;
        }
        return FALSE;
    }
    if (self->state == 6) {
        if (self->ownMap != map->id) {
            Entity_SetAnimSetDir(self, 0, Entity_GetPos(self)->dir);
            self->unk1D = 0;
            UiPos_SetShown(&self->x, 0);
        }
        return FALSE;
    }
    if (self->state == 1) {
        hour = GameClockObj()->GetTime() / 1500 % 24;
        minute = GameClockObj()->GetTime() / 25 % 60;
        step = HUMANNPC_STEP(self);
        if (map->id != Entity_GetPos(self)->map && HumanNpc_MapIsIndoors(g_GameData->entityPos[0].map) &&
            FieldScene_GetPlayer(scene)->action != 0x16 && FieldScene_GetPlayer(scene)->action != 0x17 &&
            FieldScene_GetPlayer(scene)->action != 0x19 && FieldScene_GetPlayer(scene)->action != 0x18) {
            return FALSE;
        }
        if (self->unk74 != 0) {
            self->unk74--;
            return FALSE;
        }
        if (map->id == Entity_GetPos(self)->map) {
            if (self->unk78 != 0x55 && Entity_GetPos(self)->dir == 2) {
                Entity_SetDoorOnShownMaps(self, (int)scene, self->unk78, 0);
                self->unk78 = 0x55;
            }
            if (self->unk78 == 0x55) {
                if (Entity_GetPos(self)->dir == 0 && (Map_GetAttr(map, self->x >> 11, self->y >> 11) & 0xf0) == 0x20) {
                    Entity_SetAnimSetDir(self, 0, Entity_GetPos(self)->dir);
                    MapWarp *w = Warp_Find(map->id, self->x, self->y - 0x1000, NULL);
                    self->unk78 = w != NULL ? w->unk6 : 0x55;
                    self->unk74 = 0xf;
                    self->unk75 = 0;
                }
            } else if (self->unk75 == 0) {
                Entity_SetDoorOnShownMaps(self, (int)scene, self->unk78, 1);
                self->unk74 = 0x28;
                self->unk75 = 1;
            }
        }
        if (x == step->x << 8 && y == step->y << 8) {
            if (self->onMainMap != 0 || self->onSubMap != 0) {
                Entity_SetAnimSetDir(self, step->anim, step->dir);
                if (step->anim == 3) {
                    self->unk1D = 0;
                }
            }
            SCHED_TIMER(self->schedule)++;
            NpcSchedule *s = self->schedule;
            if (SCHED_TIMER(s) > step->wait * 60) {
                if (s->unkC[1] == 1) {
                    if (HumanNpc_IsNextStopDue(self, hour, minute)) {
                        NpcSchedule *t = self->schedule;
                        if (t->routePos < t->routeLen - 1) {
                            t->routePos = t->routePos + 1;
                            HumanNpc_PlaceOnRoute(self, (int)scene);
                            SCHED_TIMER(self->schedule) = 0;
                            return FALSE;
                        }
                    }
                } else if (s->unkC[0] < s->unkC[1] - 1) {
                    if (s->unkC[0] == 0) {
                        if (HumanNpc_IsOnIndoorMap(self)) {
                            if (map->id != Entity_GetPos(self)->map) {
                                NpcSchedule *u = self->schedule;
                                if (u->route[u->routePos + 1].hour != -1 && u->route[u->routePos + 1].minute != -1 &&
                                    HumanNpc_IsNextStopDue(self, hour, minute)) {
                                    NpcSchedule *t = self->schedule;
                                    if (t->routePos < t->routeLen - 1) {
                                        t->routePos = t->routePos + 1;
                                        HumanNpc_PlaceOnRoute(self, (int)scene);
                                        SCHED_TIMER(self->schedule) = 0;
                                        return FALSE;
                                    }
                                }
                            }
                        } else {
                            NpcSchedule *u = self->schedule;
                            if (u->route[u->routePos + 1].hour != -1 && u->route[u->routePos + 1].minute != -1 &&
                                HumanNpc_IsNextStopDue(self, hour, minute)) {
                                NpcSchedule *t = self->schedule;
                                if (t->routePos < t->routeLen - 1) {
                                    t->routePos = t->routePos + 1;
                                    HumanNpc_PlaceOnRoute(self, (int)scene);
                                    SCHED_TIMER(self->schedule) = 0;
                                    return FALSE;
                                }
                            }
                        }
                    }
                    self->schedule->unkC[0]++;
                } else {
                    int n = s->routePos + 1;
                    if (s->route[n].hour == -1 && s->route[n].minute == -1) {
                        if (s->routePos < s->routeLen - 1) {
                            s->routePos = n;
                            HumanNpc_PlaceOnRoute(self, (int)scene);
                        }
                    } else {
                        BOOL ok = FALSE;
                        if (HumanNpc_IsOnIndoorMap(self) && map->id != Entity_GetPos(self)->map) {
                            ok = TRUE;
                        }
                        if (ok) {
                            if (HumanNpc_IsNextStopDue(self, hour, minute)) {
                                NpcSchedule *t = self->schedule;
                                if (t->routePos < t->routeLen - 1) {
                                    t->routePos = t->routePos + 1;
                                    HumanNpc_PlaceOnRoute(self, (int)scene);
                                }
                            } else {
                                self->schedule->unkC[0] = 0;
                            }
                        } else {
                            self->schedule->unkC[0] = 0;
                        }
                    }
                }
                SCHED_TIMER(self->schedule) = 0;
            }
        } else {
            SCHED_TIMER(self->schedule) = 0;
            int tx = step->x << 8;
            if (x != tx) {
                if (x > tx + 0x100) {
                    x -= 0x100;
                    if (self->onMainMap != 0 || self->onSubMap != 0) {
                        Entity_SetAnimSetDir(self, 1, 3);
                    }
                } else if (x < tx - 0x100) {
                    x += 0x100;
                    if (self->onMainMap != 0 || self->onSubMap != 0) {
                        Entity_SetAnimSetDir(self, 1, 1);
                    }
                } else {
                    x = tx;
                }
            }
            int ty = step->y << 8;
            if (y != ty) {
                if (y > ty + 0x100) {
                    y -= 0x100;
                    if (self->onMainMap != 0 || self->onSubMap != 0) {
                        Entity_SetAnimSetDir(self, 1, 0);
                    }
                } else if (y < ty - 0x100) {
                    y += 0x100;
                    if (self->onMainMap != 0 || self->onSubMap != 0) {
                        Entity_SetAnimSetDir(self, 1, 2);
                    }
                } else {
                    y = ty;
                }
            }
            if ((u16)self->unk7E != 0) {
                Entity_SetAnimSetDir(self, 0, Entity_GetPos(self)->dir);
                self->schedule->unk14++;
                NpcSchedule *v = self->schedule;
                if (v->unk14 > 0x2ee) {
                    v->unk14 = 0;
                    self->unk7E = 0;
                    Entity_SetPosFlags(self, 1);
                }
                if (self->schedule->unk14 - (u16)self->unk72 > 300) {
                    self->unk7E = 0;
                }
            } else if (!HumanNpc_IsBlockedByPlayer(self)) {
                if (!HumanNpc_IsBlockedByNpc(self)) {
                    Entity_SetFineX(self, x);
                    Entity_SetFineY(self, y);
                } else {
                    self->schedule->unk14++;
                    NpcSchedule *v = self->schedule;
                    if (v->unk14 > 0x2ee) {
                        v->unk14 = 0;
                        Entity_SetPosFlags(self, 1);
                    }
                }
            } else {
                self->schedule->unk14++;
                NpcSchedule *v = self->schedule;
                if (v->unk14 > 0x2ee) {
                    v->unk14 = 0;
                    Entity_SetPosFlags(self, 1);
                }
            }
        }
    }
    if (self->id == 0x31) {
        if (HUMANNPC_STEP(self)->x == -1 && HUMANNPC_STEP(self)->y == -1 && Building5658(12)->flag) {
            Entity_SetPixelX(self, ((Building5658(12)->pos.x + 1) << 4) + 0xc);
            Entity_SetPixelY(self, ((Building5658(12)->pos.y + 4) << 4) - 8);
            Entity_SetAnimSetDir(self, 3, Entity_GetPos(self)->dir);
            self->unk1D = 0;
        }
    }
    return TRUE;
}

// 0x020f5658
void HumanNpc_PlaceOnRoute(HumanNpc *self, int mapId) {
    if (self->id == 0x2f && WorkOrder_PlaceCarpenter(self)) {
        return;
    }
    NpcSchedule *s = self->schedule;
    if (s->route == NULL) {
        Entity_GetPos(self)->map = -1;
        return;
    }
    if (s->routePos >= s->routeLen) {
        s->routePos = s->routeLen - 1;
        return;
    }
    if (self->unk78 != 0x55) {
        Entity_SetDoorOnShownMaps(self, mapId, self->unk78, 0);
    }
    self->unk78 = 0x55;
    NpcSchedule *s2 = self->schedule;
    Entity_GetPos(self)->map = s2->route[s2->routePos].map;
    self->schedule->unkC[0] = 0;
    NpcSchedule *s3 = self->schedule;
    s3->unkC[1] = HumanNpc_Moves(s3)->count;
    Entity_SetPixelX(self, HumanNpc_Step(self)->x);
    Entity_SetPixelY(self, HumanNpc_Step(self)->y);
    if (self->id == 0x31) {
        if (HUMANNPC_STEP(self)->x == -1 && HUMANNPC_STEP(self)->y == -1 && Building5658(12)->flag) {
            Entity_SetPixelX(self, (Building5658(12)->pos.x + 1) << 4);
            Entity_SetPixelY(self, (Building5658(12)->pos.y + 2) << 4);
        }
    }
    int dir = HumanNpc_Step(self)->dir;
    if (dir == 4) {
        Entity_SetDir(self, 2);
    } else {
        Entity_SetDir(self, dir);
    }
    Entity_SetAnimSet(self, HumanNpc_Step(self)->anim);
    Entity *e1 = Entity_MatchMap(self, mapId, 1);
    Entity *e0 = Entity_MatchMap(self, mapId, 0);
    if (e1 != NULL) {
        Entity_LoadCharGfx(self, 1);
        Entity_SetAnimSetDir(self, self->animSet, Entity_GetPos(self)->dir);
        self->unk1C = 3;
        self->unk1D = 2;
        self->onMainMap = 1;
    } else {
        SpriteGfx_Release(g_SpriteGfxCache, 1, self->id, 1);
        self->onMainMap = 0;
    }
    if (e0 != NULL) {
        if (self->onMainMap != 0) {
            SpriteGfx_ReuseCharacter(self->id, &self->cellAnim, 0);
        } else {
            Entity_LoadCharGfx(self, 0);
            Entity_SetAnimSetDir(self, self->animSet, Entity_GetPos(self)->dir);
            self->unk1C = 3;
            self->unk1D = 2;
        }
        self->onSubMap = 1;
    } else {
        SpriteGfx_Release(g_SpriteGfxCache, 1, self->id, 0);
        self->onSubMap = 0;
    }
    UiPos_SetShown(&self->x, self->onMainMap != 0 || self->onSubMap != 0);
    self->schedule->unk14 = 0;
    DeadClock5658 clock;
    if (Map_IsIndoors(Entity_GetPos(self)->map)) {
        Entity_ClearPosFlags(self, 1);
    }
    if (e1 != NULL || e0 != NULL) {
        s32 py = self->y;
        s32 px = self->x;
        MapWarp *w = Warp_Find(self->GetMap(), px, py - 0x1000, NULL);
        if (w != NULL) {
            Entity_SetDoorOnShownMaps(self, mapId, w->unk6, 1);
            self->unk78 = w->unk6;
            self->unk74 = 0x1e;
        }
    }
    NpcRef ref(self->id);
    ref.ClearDailyFlag();
}

/* Indoor test with an unused clock accessor (its vptr store stays); depth-1 stack local. */
inline BOOL HumanNpc_IsIndoors(HumanNpc *self) {
    DeadClock5658 clock;
    return Map_IsIndoors(Entity_GetPos(self)->map);
}
inline void HumanNpc_ClearDailyFlag(int id) {
    NpcRef ref(id);
    ref.ClearDailyFlag();
}
// 0x020f5aa4
void HumanNpc_PlaceOnRouteNewDay(HumanNpc *self, int mapId) {
    int hour = GameClockObj()->GetTime() / 1500 % 24;
    int minute = GameClockObj()->GetTime() / 25 % 60;
    if (self->id == 0x2f && WorkOrder_PlaceCarpenter(self)) {
        return;
    }
    NpcSchedule *s = self->schedule;
    if (s->route == NULL) {
        Entity_GetPos(self)->map = -1;
        return;
    }
    if (s->routePos >= s->routeLen) {
        s->routePos = s->routeLen - 1;
        return;
    }
    if (self->unk78 != 0x55) {
        Entity_SetDoorOnShownMaps(self, mapId, self->unk78, 0);
    }
    self->unk78 = 0x55;
    self->schedule->routePos = 0;
    NpcSchedule *sc;
    for (sc = self->schedule; sc->routePos < sc->routeLen; sc = self->schedule) {
        int i = sc->routePos;
        const RouteEntry *route = sc->route;
        if (hour >= route[i].hour && minute >= route[i].minute) {
            Entity_GetPos(self)->map = route[i].map;
            sc = self->schedule;
            break;
        }
        sc->routePos++;
    }
    sc->unkC[0] = 0;
    NpcSchedule *s3 = self->schedule;
    s3->unkC[1] = HumanNpc_Moves(s3)->count;
    Entity_SetPixelX(self, HumanNpc_Step(self)->x);
    Entity_SetPixelY(self, HumanNpc_Step(self)->y);
    if (self->id == 0x31) {
        if (HUMANNPC_STEP(self)->x == -1 && HUMANNPC_STEP(self)->y == -1 && Building5658(12)->flag) {
            Entity_SetPixelX(self, (Building5658(12)->pos.x + 1) << 4);
            Entity_SetPixelY(self, (Building5658(12)->pos.y + 2) << 4);
        }
    }
    int dir = HumanNpc_Step(self)->dir;
    if (dir == 4) {
        Entity_SetDir(self, 2);
    } else {
        Entity_SetDir(self, dir);
    }
    Entity_SetAnimSet(self, HumanNpc_Step(self)->anim);
    Entity *e1 = Entity_MatchMap(self, mapId, 1);
    Entity *e0 = Entity_MatchMap(self, mapId, 0);
    if (e1 != NULL) {
        Entity_LoadCharGfx(self, 1);
        Entity_SetAnimSetDir(self, self->animSet, Entity_GetPos(self)->dir);
        self->unk1C = 3;
        self->unk1D = 2;
        self->onMainMap = 1;
    } else {
        SpriteGfx_Release(g_SpriteGfxCache, 1, self->id, 1);
        self->onMainMap = 0;
    }
    if (e0 != NULL) {
        self->onSubMap = 1;
        if (self->onMainMap != 0) {
            SpriteGfx_ReuseCharacter(self->id, &self->cellAnim, 0);
        } else {
            Entity_LoadCharGfx(self, 0);
            Entity_SetAnimSetDir(self, self->animSet, Entity_GetPos(self)->dir);
            self->unk1C = 3;
            self->unk1D = 2;
        }
    } else {
        SpriteGfx_Release(g_SpriteGfxCache, 1, self->id, 0);
        self->onSubMap = 0;
    }
    UiPos_SetShown(&self->x, self->onMainMap != 0 || self->onSubMap != 0);
    self->schedule->unk14 = 0;
    if (HumanNpc_IsIndoors(self)) {
        Entity_ClearPosFlags(self, 1);
    }
    if (self->onMainMap != 0 || self->onSubMap != 0) {
        s32 py = self->y;
        s32 px = self->x;
        MapWarp *w = Warp_Find(self->GetMap(), px, py - 0x1000, NULL);
        if (w != NULL) {
            Entity_SetDoorOnShownMaps(self, mapId, w->unk6, 1);
            self->unk78 = w->unk6;
            self->unk74 = 0x1e;
        }
    }
    HumanNpc_ClearDailyFlag(self->id);
}

// 0x020f5fe0
void HumanNpc_RestoreOnReload(HumanNpc *self) {
    self->onMainMap = 0;
    self->onSubMap = 0;
    NpcSchedule *s = self->schedule;
    if (s->route == NULL) {
        Entity_GetPos(self)->map = -1;
        UiPos_SetShown(&self->x, self->onMainMap);
        return;
    }
    if (s->routePos >= s->routeLen) {
        s->routePos = s->routeLen - 1;
        UiPos_SetShown(&self->x, self->onMainMap);
        return;
    }
    EntityPos *player = &g_GameData->entityPos[0];
    EntityPos *pos = Entity_GetPos(self);
    if (pos->map == player->map) {
        SpriteAnim_InitCharacter(self->id, &self->cellAnim, 1);
        Entity_SetAnimSetDir(self, self->animSet, Entity_GetPos(self)->dir);
        self->unk1C = 3;
        self->unk1D = 2;
        self->onMainMap = 1;
    }
    UiPos_SetShown(&self->x, self->onMainMap);
    Entity_SetPixelX(self, self->GetPixelX());
    Entity_SetPixelY(self, self->GetPixelY());
}

// 0x020f6110
void HumanNpc_SetState(HumanNpc *self, int state) {
    self->state = state;
    if (self->state == 6) {
        Entity_Detach(self);
        Entity_ClearPosFlags(self, 1);
        Entity_SetAnimSetDir(self, 0, Entity_GetPos(self)->dir);
        self->unk1D = 0;
        UiPos_SetShown(&self->x, 0);
    } else if (self->state == 1) {
        self->unk1C = 3;
        Entity_Attach(self);
    }
}

// 0x020f617c
void HumanNpc_SetFlag71_4(HumanNpc *self, int value) {
    self->unk71_4 = (u8)value;
}

// 0x020f6198
void HumanNpc_Halt(HumanNpc *self) {
    self->state = 7;
    Entity_SetAnimSetDir(self, 0, Entity_GetPos(self)->dir);
}

// 0x020f61c0
BOOL HumanNpc_IsBlockedByPlayer(HumanNpc *self) {
    s32 reach[4] = {0, 0, 0, 0};
    if (FieldScene_GetEntity(self->scene, 0)->animSet == 2) {
        self->unk71_0 = 1;
        return FALSE;
    }
    Entity_ClearPosFlags(self, 2);
    self->unk7C = 0;
    if (self->IsPosFlag0()) {
        return FALSE;
    }
    switch (Entity_GetPos(self)->dir) {
    case 0:
        reach[0] = 0x100;
        break;
    case 2:
        reach[1] = 0x100;
        break;
    case 1:
        reach[2] = 0x100;
        break;
    case 3:
        reach[3] = 0x100;
        break;
    }
    if (FieldScene_GetEntity(self->scene, 0)->GetMap() != Entity_GetPos(self)->map) {
        return FALSE;
    }
    s32 px = FieldScene_GetEntity(self->scene, 0)->x;
    s32 py = FieldScene_GetEntity(self->scene, 0)->y;
    if (px - 0x800 > reach[2] + (self->x + 0x800) || px + 0x800 < self->x - 0x800 - reach[3] ||
        py - 0x800 > reach[1] + (self->y + 0x600) || py + 0x800 < self->y - 0x600 - reach[0]) {
        self->unk71_0 = 0;
        return FALSE;
    }
    if (self->unk71_0 != 0) {
        return FALSE;
    }
    Entity_SetAnimSetDir(self, 0, Entity_GetPos(self)->dir);
    Entity_SetPosFlags(self, 2);
    return TRUE;
}

// 0x020f63cc
BOOL HumanNpc_IsBlockedByNpc(HumanNpc *self) {
    s32 d[2] = {0, 0};
    switch (Entity_GetPos(self)->dir) {
    case 0:
        d[1] = -0xa00;
        break;
    case 1:
        d[0] = 0xa00;
        break;
    case 2:
        d[1] = 0xa00;
        break;
    case 3:
        d[0] = -0xa00;
        break;
    }
    s32 x = d[0] + self->x;
    s32 y = d[1] + self->y;
    for (u16 i = 1; i < 0x34; i++) {
        if (i == self->id) {
            continue;
        }
        if (FieldScene_GetEntity(self->scene, i)->GetMap() != Entity_GetPos(self)->map) {
            continue;
        }
        int odir = Entity_GetPosConst(FieldScene_GetEntity(self->scene, i))->dir;
        if (odir == (Entity_GetPos(self)->dir + 2) % 4) {
            continue;
        }
        if (FieldScene_GetEntity(self->scene, i)->animSet == 0 && !FieldScene_GetEntity(self->scene, i)->IsPosFlag1()) {
            continue;
        }
        if (self->IsPosFlag0() && FieldScene_GetEntity(self->scene, i)->IsPosFlag1() == TRUE) {
            continue;
        }
        s32 ox = FieldScene_GetEntity(self->scene, i)->x;
        s32 oy = FieldScene_GetEntity(self->scene, i)->y;
        if (ox - 0x800 <= x && ox + 0x800 >= x && oy - 0x600 <= y && oy + 0x600 >= y) {
            Entity_SetAnimSetDir(self, 0, Entity_GetPos(self)->dir);
            Entity_SetPosFlags(self, 2);
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020f660c
void Entity_SetDoorOnShownMaps(Entity *self, int id, int a, int b) {
    Entity *e1 = Entity_MatchMap(self, id, 1);
    Entity *e0 = Entity_MatchMap(self, id, 0);
    if (e1 != NULL) {
        Map_SetDoor(e1, a, b);
    }
    if (e0 != NULL) {
        Map_SetDoor(e0, a, b);
    }
}

// 0x020f6674
void HumanNpc_ReactToPlayer(HumanNpc *self) {
    if (self->IsPosFlag0()) {
        return;
    }
    if (!UiPos_IsShown(&self->x)) {
        return;
    }
    self->unk7E = 1;
    self->unk72 = self->schedule->unk14;
    self->vfunc14(2, 0x3c);
    Entity_SetAnimSetDir(self, 0, Entity_GetPos(self)->dir);
}

// 0x020f66f0
BOOL HumanNpc_IsNextStopDue(HumanNpc *self, int hour, int minute) {
    if (hour > self->schedule->route[self->schedule->routePos + 1].hour) {
        return TRUE;
    }
    if (hour == self->schedule->route[self->schedule->routePos + 1].hour &&
        minute >= self->schedule->route[self->schedule->routePos + 1].minute) {
        return TRUE;
    }
    return FALSE;
}

// 0x020f673c
void Mine_Reset(void) {
    MIi_CpuClear16(0, &g_GameData->sub5234, sizeof(g_GameData->sub5234));
    MIi_CpuClear32(0, g_GameData->mineCells, sizeof(g_GameData->mineCells));
    g_MineGrid.obj = NULL;
    g_MineGrid.width = 0;
    g_MineGrid.height = 0;
}

namespace view6798 {
extern "C" const MineGrid g_MineGrid;
struct DirOffset {
    s8 dx;
    s8 dy;
};
extern "C" const DirOffset s_FourDirections[];
}  // namespace view6798
namespace vs0c {
struct GS {
    u8 width;
    s8 count;
    u8 height;
    u8 unk3;
    Entity *obj;
    u8 pad[4];
};
extern "C" GS g_MineGrid;
}
namespace vs10 {
struct GS {
    u8 width;
    s8 count;
    u8 height;
    u8 unk3;
    Entity *obj;
    u8 pad[8];
};
extern "C" GS g_MineGrid;
}
namespace vs14 {
struct GS {
    u8 width;
    s8 count;
    u8 height;
    u8 unk3;
    Entity *obj;
    u8 pad[12];
};
extern "C" GS g_MineGrid;
}
namespace vs18 {
struct GS {
    u8 width;
    s8 count;
    u8 height;
    u8 unk3;
    Entity *obj;
    u8 pad[16];
};
extern "C" GS g_MineGrid;
}
namespace vs20 {
struct GS {
    u8 width;
    s8 count;
    u8 height;
    u8 unk3;
    Entity *obj;
    u8 pad[24];
};
extern "C" GS g_MineGrid;
}
namespace vs40 {
struct GS {
    u8 width;
    s8 count;
    u8 height;
    u8 unk3;
    Entity *obj;
    u8 pad[56];
};
extern "C" GS g_MineGrid;
}
namespace view6798b {
extern "C" u8 g_MineGrid[];
}
namespace view6798c {
struct G4 {
    u8 width;
    s8 count;
    u8 height;
    u8 unk3;
};
extern "C" G4 g_MineGrid;
}
namespace view6798e {
extern "C" void Map_SetAttrRect(Entity *obj, int x, int y, int w, int h, ...);
}
namespace view6798f {
extern "C" void Map_SetAttrRect(Entity *obj, int x, int y, int w, int h, int a, int b);
}
namespace view6798g {
extern "C" void Map_SetAttrRect(Entity *obj, u16 x, u16 y, u16 w, u16 h, u8 a, u8 b);
}
namespace view6798d {
extern "C" GameData *volatile g_GameData;
}

inline void SetGrid6798(Entity *map) {
    g_MineGrid.obj = map;
    int idx = map->id - 0x39;
    g_MineGrid.width = s_GridSizeByMap[idx].width;
    g_MineGrid.height = s_GridSizeByMap[idx].height;
}

inline void SetGridP6798(MineGrid *g, Entity *map) {
    g->obj = map;
    int idx = map->id - 0x39;
    g->width = s_GridSizeByMap[idx].width;
    g->height = s_GridSizeByMap[idx].height;
}

inline void SetGridQ6798(MineGrid *g, int idx) {
    g->width = s_GridSizeByMap[idx].width;
    g->height = s_GridSizeByMap[idx].height;
}

inline void FillO6798(Entity *obj, int x, int y, int w, int h) {
    Map_SetAttrRect(obj, x, y, w, h, 0x42, 0xf2);
}

inline void FillX6798(int x, int y, int w, int h, u8 a, u8 b) {
    Map_SetAttrRect(g_MineGrid.obj, x, y, w, h, a, b);
}

inline void Fill6798(int x, int y, int w, int h) {
    Map_SetAttrRect(g_MineGrid.obj, x, y, w, h, 0x42, 0xf2);
}

/* Views used by 0x020f6798. */
namespace view6798t {
extern "C" const GridSize s_GridSizeByMap[];
extern "C" char g_GameData[2];
}
inline GameData *GD6798() {
    return *(GameData **)view6798t::g_GameData;
}
inline void Fill6798b(int x, int y, int w, int h) {
    view6798f::Map_SetAttrRect(vs10::g_MineGrid.obj, x, y, w, h, 0x42, 0xf2);
}
/* 20 dead doubles (4 pcodes each at instruction selection, deleted before scheduling): move mwcc's
 * 100-pcode block split right after the first Map_SetAttrRect call, so pass 2 schedules the two
 * calls' argument setups as separate blocks (scheduling.md [GY], [FX]). No code. */
static inline void Mine_SplitBlock(void) {
    double d0 = 0.0, d1 = 0.0, d2 = 0.0, d3 = 0.0, d4 = 0.0, d5 = 0.0, d6 = 0.0, d7 = 0.0, d8 = 0.0,
           d9 = 0.0, d10 = 0.0, d11 = 0.0, d12 = 0.0, d13 = 0.0, d14 = 0.0, d15 = 0.0, d16 = 0.0,
           d17 = 0.0, d18 = 0.0, d19 = 0.0;
}
// 0x020f6798
void MineGrid_Setup(Entity *map) {
    /* The grid-size stores come out as in the ROM: table through a const view, g_GameData through
       a 2-byte char view (its load stays behind the strb stores), g_MineGrid through vs10. The
       two Map_SetAttrRect(obj, ...) calls of map 0x40 need the dead-double block split between
       them (Mine_SplitBlock), or pass 2 puts str [sp, #8] before ldr =g_MineGrid. */
    vs10::g_MineGrid.obj = map;
    int idx = map->id - 0x39;
    vs10::g_MineGrid.width = view6798t::s_GridSizeByMap[idx].width;
    vs10::g_MineGrid.height = view6798t::s_GridSizeByMap[idx].height;
    int m = GD6798()->unk5238[0];
    Unk5234 *p = &GD6798()->sub5234;
    int dir;
    int x;
    int y;
    int tx;
    int ty;
    u8 *cell;
    if (m == 0x39) {
        if (Stats_GetFlag(0x4c)) {
            Map_ApplyPatchSet(map, 0x17);
        }
        if (Stats_GetFlag(0x4d)) {
            Map_ApplyPatchSet(map, 0x18);
        }
        if (Stats_GetFlag(0x4e)) {
            Map_ApplyPatchSet(map, 0x19);
        }
        if (Stats_GetFlag(0x4f)) {
            Map_ApplyPatchSet(map, 0x1a);
        }
    } else if (m == 0x3a) {
        Warp_SetMineEntryIndex(Mine_GetId());
        p->flag1 = 0;
    } else if (m == 0x40) {
        if (Mine_GetId() != 2) {
            return;
        }
        if (Mine_GetFloor() != 0xff) {
            return;
        }
        Map_PutPatch(vs10::g_MineGrid.obj, 0xc, 0xb, 0x1007);
        if (p->flag1) {
            MineGrid_PutBottomPatch();
        }
        Fill6798b(0xe, 0xb, 4, 7);
        Mine_SplitBlock();
        Fill6798b(0xc, 0xb, 2, 2);
        return;
    } else if (m == 0x3b) {
        if (p->flag2) {
            MineGrid_EraseTopPatch();
        }
    }
    MineFloorDef *tbl;
    if (m == 0x39) {
        tbl = &s_ExcavationSiteDef;
    } else {
        tbl = &s_MineFloorDefs[Mine_GetId()];
    }
    s_MineGridTables.rockItems = tbl->rockItems;
    s_MineGridTables.buriedItems = tbl->buriedItems;
    if (!p->flag3) {
        p->flag3 = 1;
        Mine_GenerateFloor(map->id);
        if (m >= 0x3b) {
            x = GD6798()->entityPos[0].x >> 4;
            y = GD6798()->entityPos[0].y >> 4;
            dir = GD6798()->entityPos[0].dir;
            Mine_ClearCell(x, y);
            do {
                tx = x + view6798::s_FourDirections[dir].dx;
                ty = y + view6798::s_FourDirections[dir].dy;
                cell = Mine_GetCell(map->id, tx, ty);
                dir = (dir + 1) & 3;
            } while (cell == NULL);
            *cell = 0xe;
            Map_SetAttrRect(map, tx * 2, ty * 2, 2, 2, 0xe0, 0xf0);
        }
        if (m == 0x3b) {
            for (y = 4; y <= 5; y++) {
                for (x = 7; x <= 8; x++) {
                    u8 *c = Mine_GetCell(0x3b, x, y);
                    u8 v = *c;
                    if (s_MineGridTables.buriedItems[(v & 0xf) - 1] == 0x1000) {
                        *c = v & 0xf0;
                    }
                }
            }
        }
    }
    Mine_DrawCells(map);
}

// 0x020f6adc
void Mine_DrawCells(Entity *map) {
    int y = map->id;
    int w = s_GridSizeByMap[y - 0x39].width + 1;
    int h = s_GridSizeByMap[y - 0x39].height + 4;
    u8 *p;
    int x;
    int t;
    p = g_GameData->mineCells;
    if (y == 0x39) {
        p += 0x366;
    }
    for (y = 4; y < h; y++) {
        for (x = 1; x < w; x++, p++) {
            u8 v = *p;
            int kind = v & 0xf;
            t = 0xffff;
            if (v >> 4 != 0) {
                t = 0xb000;
            } else if (kind < 0xc) {
                if (s_MineGridTables.buriedItems[kind - 1] == 0x1000) {
                    Map_SetAttrRect(g_MineGrid.obj, x * 2, y * 2, 2, 2, 0xd0, 0xf0);
                }
            } else {
                t = kind + 0xff5;
                if (kind >= 0xd) {
                    Map_SetAttrRect(g_MineGrid.obj, x * 2, y * 2, 2, 2, ((kind - 0xd) << 4) + 0xd0, 0xf0);
                }
            }
            if (t != 0xffff) {
                Map_DrawFieldTile(map, x, y, t);
            }
        }
    }
}

// 0x020f6c6c
u8 *Mine_GetCell(int id, int x, int y) {
    if ((u32)(x - 1) >= g_MineGrid.width || (u32)(y - 4) >= g_MineGrid.height) {
        return NULL;
    }
    u8 *p = &g_GameData->mineCells[g_MineGrid.width * (y - 4) + (x - 1)];
    if (id == 0x39) {
        p += 0x366;
    }
    return p;
}

// 0x020f6cc4
/*
 * Tile cell (map id, x, y) of Mine_GetCell: returns the item its kind gives (default template
 * s_FourDirections + 8; id -1 when the rucksack has no room) and rewrites the cell kind.
 * The 0x1004 item's zero is kept in a local (`u16 z = hi = 0`): the plain
 * chained `item.variant = hi = 0` stores variant before id, separate stores schedule the view address
 * into the load slot (idioms/scheduling.md [NM]).
 */
Item Mine_TakeCellItem(int id, int x, int y) {
    Item result = *(const Item *)(s_FourDirections + 8);
    u8 *p = Mine_GetCell(id, x, y);
    if (p == NULL) {
        return result;
    }
    int kind = *p & 0xf;
    int crop = *p >> 4;
    if (crop != 0 || kind >= 0xc) {
        return result;
    }
    int t;
    if (kind == 0) {
        t = 0xc;
    } else {
        int k = s_MineGridTables.buriedItems[kind - 1];
        t = 0xc;
        if (k < 0x1000) {
            result.id = k;
        } else if (k == 0x1003) {
            result.id = Rand_Range(0, 5);
            ((u16 *)&result)[1] = 6;
            Item item;
            item.id = result.id;
            item.variant = 6;
            item.unk3 = 1;
            RucksackViewObj view;
            RucksackView_Construct(&view);
            if (!ItemView54_HasRoom(&view, &item, item.unk3)) {
                result.id = -1;
            } else {
                switch (result.id) {
                case 0:
                    if (GameFlag_Test(0x770)) {
                        result.id = -1;
                    } else {
                        GameFlag_Set(0x770);
                    }
                    break;
                case 1:
                    if (GameFlag_Test(0x782)) {
                        result.id = -1;
                    } else {
                        GameFlag_Set(0x782);
                    }
                    break;
                case 2:
                    if (GameFlag_Test(0x78e)) {
                        result.id = -1;
                    } else {
                        GameFlag_Set(0x78e);
                    }
                    break;
                case 3:
                    if (GameFlag_Test(0x77c)) {
                        result.id = -1;
                    } else {
                        GameFlag_Set(0x77c);
                    }
                    break;
                case 4:
                    if (GameFlag_Test(0x776)) {
                        result.id = -1;
                    } else {
                        GameFlag_Set(0x776);
                    }
                    break;
                case 5:
                    if (GameFlag_Test(0x788)) {
                        result.id = -1;
                    } else {
                        GameFlag_Set(0x788);
                    }
                    break;
                }
            }
            _ZN18ScopedRucksackViewD1Ev(&view);
        } else if (k == 0x1004) {
            result.id = s_MineCell1004Items[Rand_UpTo(9)];
            Item item;
            u16 z = ((u16 *)&result)[1] = 0;
            item.id = result.id;
            item.variant = z;
            item.unk3 = 1;
            RucksackViewObj view;
            RucksackView_Construct(&view);
            if (!ItemView54_HasRoom(&view, &item, item.unk3)) {
                result.id = -1;
            }
            _ZN18ScopedRucksackViewD1Ev(&view);
        } else {
            t = k - 0x1003 + 0x10;
            if (t == 0xf) {
                if (g_GameData->sub5234.flag0) {
                    t = 0xc;
                } else {
                    g_GameData->sub5234.flag0 = 1;
                }
            }
            if (t >= 0xd) {
                Map_SetAttrRect(g_MineGrid.obj, x * 2, y * 2, 2, 2, ((t - 0xd) << 4) + 0xd0, 0xf0);
            }
        }
    }
    *p = t + (crop << 4);
    Map_DrawFieldTile(g_MineGrid.obj, x, y, t + 0xff5);
    Stats_SetItemFlag(result.id);
    Stats_IncMineCellItems();
    return result;
}
// VAR-END

// 0x020f7030
Item Mine_DigBuriedItem(int id, int x, int y) {
    Item result = *(const Item *)(s_FourDirections + 0x20);
    u8 *p = Mine_GetCell(id, x, y);
    if (p == NULL) {
        return result;
    }
    int kind = *p & 0xf;
    int crop = *p >> 4;
    if (crop == 0) {
        return result;
    }
    MapIcons_Spawn(g_MapIcons, id, 0, (x << 12) + 0x800, (y << 12) + 0x1000);
    GameFlag_Set(0x76b);
    if (crop != 1) {
        result.id = s_MineGridTables.rockItems[crop - 2];
        Item item;
        item.id = result.id;
        item.variant = 0;
        item.unk3 = 1;
        if (result.id >= 0x22 && result.id < 0x2b && Inventory_CountItem(&item)) {
            result.id = -1;
        }
        if (result.id == 0x3c) {
            result.id = -1;
            if (GameFlag_Test(0x6c1) && GameFlag_Test(0x6c4) && GameFlag_Test(0x6c6) &&
                GameFlag_Test(0x6c3) && GameFlag_Test(0x6c2) && GameFlag_Test(0x6c5) &&
                !Inventory_CountItem(&item)) {
                result.id = 0x3c;
            }
        }
    }
    *p = kind;
    Map_DrawFieldTile(g_MineGrid.obj, x, y, 0x7500);
    if (s_MineGridTables.buriedItems[kind - 1] == 0x1000) {
        Map_SetAttrRect(g_MineGrid.obj, x * 2, y * 2, 2, 2, 0xd0, 0xf0);
    }
    Stats_SetItemFlag(result.id);
    Stats_IncBuriedItemsDug();
    return result;
}

// 0x020f7268
void Mine_ClearCell(int x, int y) {
    u8 *p = Mine_GetCell(g_MineGrid.obj->id, x, y);
    if (p == NULL) {
        return;
    }
    u8 v = *p;
    int kind = v & 0xf;
    int hi = v >> 4;
    if (s_MineGridTables.buriedItems[kind - 1] == 0x1000) {
        kind = 0;
    }
    *p = kind;
    if (hi != 0) {
        Map_DrawFieldTile(g_MineGrid.obj, x, y, 0x7500);
    }
}

inline u8 *Grid0f72ec(int id) {
    u8 *p = g_GameData->mineCells;
    if (id == 0x39) {
        p += 0x366;
    }
    return p;
}

inline int RandIdx0f72ec(int size) {
    return Rand_UpTo(size - 1);
}

inline void Put0f72ec(u8 *grid, int size, u8 v) {
    grid[Rand_UpTo(size - 1)] = v;
}

// 0x020f72ec
void Mine_GenerateFloor(int id) {
    u32 size = g_MineGrid.width * g_MineGrid.height;
    int b;
    MineFloorDef *tbl;
    u8 *grid;
    int cnt;
    int i;
    int n;
    int j;
    int m;
    int A;
    int B;
    u8 *p;
    if (id == 0x39) {
        A = 0;
        b = Mine_GetSeasonIndex();
        B = A;
        tbl = &s_ExcavationSiteDef;
    } else {
        int kind = Mine_GetId();
        B = Mine_GetFloor();
        A = Mine_GetFloorType(kind, B);
        b = Mine_MapCellKindA(kind, B);
        B = Mine_MapCellKindB(kind, B);
        tbl = &s_MineFloorDefs[kind];
    }
    grid = g_GameData->mineCells;
    u32 len = 0x366;
    if (id == 0x39) {
        grid += 0x366;
        len = 0x62;
    }
    MIi_CpuClear16(0, grid, len);
    p = &tbl->floors[A * 3];
    cnt = Rand_Range(p[1], p[2]);
    int k = tbl->numRockItems * 2;
    p = tbl->rockCounts + k * B;
    for (i = 0; i < tbl->numRockItems; i++) {
        if (cnt <= 0) {
            goto second;
        }
        n = Rand_Range(p[0], p[1]);
        p += 2;
        while (n != 0) {
            grid[Rand_UpTo(size - 1)] = (i + 2) << 4;
            n--;
            cnt--;
        }
    }
    while (cnt > 0) {
        grid[Rand_UpTo(size - 1)] = 0x10;
        cnt--;
    }
second:
    int k2 = tbl->numBuriedItems * 2;
    p = tbl->buriedCounts + k2 * b;
    for (j = 0; j < tbl->numBuriedItems; j++) {
        m = Rand_Range(p[0], p[1]);
        p += 2;
        for (; m != 0; m--) {
            u8 *s = &grid[Rand_UpTo(size - 1)];
            u8 *r = s;
            while (*r & 0xf) {
                r++;
                if (r >= grid + size) {
                    r = grid;
                }
                if (r == s) {
                    return;
                }
            }
            *r += j + 1;
        }
    }
}

// 0x020f7534
u8 Mine_GetId(void) {
    return g_GameData->sub5234.mineId;
}

// 0x020f754c
u16 Mine_GetFloor(void) {
    return g_GameData->sub5234.mineFloor;
}

// 0x020f7564
void Mine_SetId(u8 value) {
    g_GameData->sub5234.mineId = value;
}

// 0x020f757c
void Mine_SetFloor(u16 value) {
    g_GameData->sub5234.mineFloor = value;
}

// 0x020f7594
u8 Mine_EnterFloor(u16 value) {
    g_GameData->sub5234.mineFloor = value;
    Mine_ClearFloorFlags();
    int level = Mine_GetFloorType(Mine_GetId(), value);
    return s_MineFloorDefs[Mine_GetId()].floors[level * 3];
}

// 0x020f75e8
void Mine_ClearFloorFlags(void) {
    Unk5234 *p = &g_GameData->sub5234;
    p->flag3 = 0;
    p->flag0 = 0;
    p->flag2 = 0;
}

// 0x020f761c
int Mine_GetFloorType(int kind, u32 value) {
    switch (kind) {
    case 0:
        if (value == 0) {
            kind = 0;
        } else {
            kind = 1;
        }
        break;
    case 1:
        if (value == 0) {
            kind = 0;
        } else if (value == 0xff) {
            kind = 1;
        } else if (value % 10 == 0) {
            kind = 2;
        } else if (value % 3 == 0) {
            kind = 3;
        } else {
            kind = 4;
        }
        break;
    case 2:
        if (value == 0) {
            kind = 0;
        } else if (value <= 0xfe) {
            kind = 1;
        } else if (value == 0xff) {
            kind = 2;
        } else if (value <= 0x3e6) {
            kind = 3;
        } else {
            kind = 4;
        }
        break;
    case 3:
        if (value == 0) {
            kind = 0;
        } else if (value == 0xffff) {
            kind = 1;
        } else if (value % 100 == 0) {
            kind = 2;
        } else if (value % 20 == 0) {
            kind = 3;
        } else if (value % 20 == 10) {
            kind = 4;
        } else {
            kind = 5;
        }
        break;
    }
    return kind;
}

// 0x020f7758
int Mine_MapCellKindA(int kind, u32 value) {
    switch (kind) {
    case 0:
        if (value == 0) {
            kind = 0;
        } else if (value <= 5) {
            kind = 1;
        } else if (value <= 9) {
            kind = 2;
        } else {
            kind = 3;
        }
        break;
    case 1:
        if (value == 0) {
            kind = 0;
        } else if (value == 0xff) {
            kind = 1;
        } else if (value % 50 == 0) {
            kind = 2;
        } else if (value % 10 == 0) {
            kind = 3;
        } else if (value % 3 == 0) {
            kind = 4;
        } else if (value <= 10) {
            kind = 5;
        } else if (value <= 100) {
            kind = 6;
        } else if (value <= 200) {
            kind = 7;
        } else {
            kind = 8;
        }
        break;
    case 2:
        if (value == 0) {
            return 0;
        }
        if (value % 50 == 0) {
            return 1;
        }
        for (u32 i = 0; i < 0x12; i++) {
            if (value == s_MineCellKindStarts[i]) {
                return 2;
            }
        }
        if (value <= 0xfe) {
            return 3;
        }
        if (value == 0xff) {
            return 4;
        }
        for (u32 i = 0; i < 0x12; i++) {
            if (value == s_MineCellKindStarts[i] + 300 || value == s_MineCellKindStarts[i] + 700) {
                return 5;
            }
        }
        if (value <= 0x3e6) {
            kind = 6;
        } else {
            kind = 7;
        }
        break;
    case 3:
        if (value == 0) {
            kind = 0;
        } else if (value % 100 == 0) {
            kind = 1;
        } else if (value % 50 == 0) {
            kind = 2;
        } else if (value % 10 == 0) {
            kind = 3;
        } else if (value <= 100) {
            kind = 4;
        } else if (value <= 300) {
            kind = 5;
        } else if (value <= 600) {
            kind = 6;
        } else if (value <= 1000) {
            kind = 7;
        } else if (value <= 1500) {
            kind = 8;
        } else if (value <= 2000) {
            kind = 9;
        } else if (value <= 5000) {
            kind = 10;
        } else if (value <= 0xfffe) {
            kind = 11;
        } else {
            kind = 12;
        }
        break;
    }
    return kind;
}

// 0x020f79e0
int Mine_GetSeasonIndex(void) {
    GameClockObj clock;
    int year = clock->GetYear();
    if (year < 4) {
        return clock->GetSeason();
    }
    return year < 5 ? 4 : 5;
}

// 0x020f7a4c
int Mine_MapCellKindB(int kind, u32 value) {
    switch (kind) {
    case 0:
        kind = value;
        break;
    case 1:
        if (value == 0) {
            kind = 0;
        } else if (value <= 100) {
            u32 tens = value / 10;
            u32 digit = value % 10;
            if (digit == 3) {
                kind = 2;
            } else if (digit == 5) {
                kind = 3;
            } else if (digit == 0) {
                kind = 0;
            } else {
                kind = 5;
            }
            kind += tens * 4;
        } else if (value <= 200) {
            if (value % 10 == 0) {
                kind = 0x2a;
            } else if (value % 3 == 0) {
                kind = 0x2b;
            } else {
                kind = 0x2c;
            }
        } else if (value == 0xff) {
            kind = 1;
        } else if (value % 10 == 0) {
            kind = 0x2d;
        } else if (value % 3 == 0) {
            kind = 0x2e;
        } else {
            kind = 0x2f;
        }
        break;
    case 2:
        if (value == 0) {
            kind = 0;
        } else if (value <= 0xfe) {
            kind = value % 10;
            if (kind == 0) {
                kind = 10;
            }
        } else if (value == 0xff) {
            kind = 0xb;
        } else if (value <= 0x3e6) {
            u32 digit = value % 10;
            if (digit == 0) {
                digit = 10;
            }
            kind = digit + 0xb;
        } else {
            kind = 0x16;
        }
        break;
    case 3:
        if (value == 0) {
            kind = 0;
        } else if (value == 0xffff) {
            kind = 1;
        } else {
            u32 rest = value % 100;
            if (rest == 10) {
                kind = 2;
            } else if (rest == 20) {
                kind = 3;
            } else if (rest == 30) {
                kind = 4;
            } else if (rest == 40) {
                kind = 5;
            } else if (rest == 50) {
                kind = 6;
            } else if (rest == 60) {
                kind = 7;
            } else if (rest == 70) {
                kind = 8;
            } else if (rest == 80) {
                kind = 9;
            } else if (rest == 90) {
                kind = 0xa;
            } else {
                kind = 0xb;
            }
        }
        break;
    }
    return kind;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
extern const u32 s_ExcavationSite_Floors[];
extern const U8Table<20> s_ExcavationSite_BuriedItems;
extern const U8Table3<6, 10, 2> s_ExcavationSite_BuriedCounts;
extern const U8Table2<2, 3> s_Mine1_Floors;
extern const U8Table<8> s_Mine1_BuriedItems;
extern const U8Table3<4, 4, 2> s_Mine1_BuriedCounts;
extern const u16 s_Mine1_RockItems[];
extern const U8Table3<11, 5, 2> s_Mine1_RockCounts;
extern const U8Table2<5, 3> s_Mine2_Floors;
extern const u16 s_Mine2_BuriedItems[];
extern const U8Table3<9, 5, 2> s_Mine2_BuriedCounts;
extern const u16 s_Mine2_RockItems[];
extern const U8Table3<48, 13, 2> s_Mine2_RockCounts;
extern const U8Table2<5, 3> s_Mine3_Floors;
extern const u16 s_Mine3_BuriedItems[];
extern const U8Table3<8, 7, 2> s_Mine3_BuriedCounts;
extern const u16 s_Mine3_RockItems[];
extern const U8Table3<23, 12, 2> s_Mine3_RockCounts;
extern const U8Table2<6, 3> s_Mine4_Floors;
extern const u16 s_Mine4_BuriedItems[];
extern const U8Table3<13, 8, 2> s_Mine4_BuriedCounts;
extern const u16 s_Mine4_RockItems[];
extern const U8Table3<12, 10, 2> s_Mine4_RockCounts;
#pragma explicit_zero_data on
extern const U8Table<12> s_FourDirections = { {
      0,   1, 255,   0,   0, 255,   1,   0, 255, 255,   0,   0,
} };
/* the items a find of kind 0x1004 picks from */
extern const u16 s_MineCell1004Items[] = {
    0x130, 0x131, 0x132, 0x133, 0x129, 0x136, 0x134, 0x135, 0x137, 0x138,
};
/* { -1, 0, 0 }: no item */
extern const u32 s_MineNoItem[] = {
    0x0000ffff,
};
/* width, height of the grid of maps 0x39..0x3F */
extern const GridSize s_GridSizeByMap[] = {
    { 14,  7 },
    { 14,  7 },
    { 14,  7 },
    { 14,  7 },
    { 14, 14 },
    { 29, 14 },
    { 29, 30 },
    {  0,  0 },
};
/* map, min, max number of rocks */
extern const u32 s_ExcavationSite_Floors[] = {
    0x00000039,
};
extern const U8Table<20> s_ExcavationSite_BuriedItems = { {
    0x48, 0x00, 0x4D, 0x00, 0x4B, 0x00, 0x49, 0x00, 0x4A, 0x00, 0x4C, 0x00, 0x4F, 0x00, 0x50, 0x00,
    0x4E, 0x00, 0x1B, 0x00,
} };
extern const U8Table3<6, 10, 2> s_ExcavationSite_BuriedCounts = { {
    { { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 2 }, { 0, 0 }, { 10, 15 } },
    { { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 0 }, { 0, 0 }, { 1, 2 }, { 0, 0 }, { 0, 0 }, { 10, 15 } },
    { { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 0 }, { 1, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 10, 15 } },
    { { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 1, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 10, 15 } },
    { { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 2, 3 }, { 2, 3 }, { 2, 3 }, { 2, 3 }, { 0, 0 }, { 20, 30 } },
    { { 1, 3 }, { 1, 3 }, { 1, 3 }, { 1, 3 }, { 2, 3 }, { 2, 3 }, { 2, 3 }, { 2, 3 }, { 0, 1 }, { 30, 40 } },
} };
extern const MineFloorDef s_ExcavationSiteDef = {
    (u8 *)s_ExcavationSite_Floors,
    NULL,
    (u8 *)&s_ExcavationSite_BuriedCounts,
    NULL,
    (u16 *)&s_ExcavationSite_BuriedItems,
    0,
    10,
    { 0, 0 },
};
/* The four mines: floors { map, min, max number of rocks }, counts { min, max } per find (see MineFloorDef). */
extern const U8Table2<2, 3> s_Mine1_Floors = { {
    { 58, 10, 20 },
    { 60, 20, 35 },
} };
extern const U8Table<8> s_Mine1_BuriedItems = { {
    0x02, 0x10, 0x00, 0x10, 0x1B, 0x00, 0x0D, 0x01,
} };
extern const U8Table3<4, 4, 2> s_Mine1_BuriedCounts = { {
    { { 20, 25 }, { 1, 5 }, { 20, 30 }, { 3, 5 } },
    { { 20, 25 }, { 1, 4 }, { 20, 30 }, { 4, 6 } },
    { { 10, 12 }, { 1, 3 }, { 30, 40 }, { 6, 9 } },
    { { 0, 0 },   { 0, 0 }, { 30, 40 }, { 45, 50 } },
} };
extern const u16 s_Mine1_RockItems[] = {
    0x16, 0x34, 0x35, 0x36, 0x39,
};
extern const U8Table3<11, 5, 2> s_Mine1_RockCounts = { {
    { { 10, 12 }, { 7, 10 }, { 2, 5 },  { 0, 0 },   { 0, 0 } },
    { { 8, 10 },  { 7, 10 }, { 2, 5 },  { 0, 0 },   { 0, 0 } },
    { { 4, 5 },   { 7, 10 }, { 2, 5 },  { 0, 0 },   { 0, 0 } },
    { { 4, 5 },   { 5, 6 },  { 7, 10 }, { 1, 2 },   { 0, 0 } },
    { { 4, 6 },   { 5, 6 },  { 7, 10 }, { 2, 5 },   { 0, 0 } },
    { { 6, 6 },   { 4, 5 },  { 7, 10 }, { 2, 5 },   { 0, 0 } },
    { { 4, 5 },   { 4, 5 },  { 5, 6 },  { 7, 10 },  { 1, 2 } },
    { { 4, 5 },   { 3, 4 },  { 3, 4 },  { 7, 10 },  { 1, 2 } },
    { { 3, 4 },   { 3, 4 },  { 3, 4 },  { 7, 10 },  { 2, 5 } },
    { { 3, 4 },   { 1, 2 },  { 1, 2 },  { 20, 25 }, { 10, 12 } },
    { { 2, 4 },   { 1, 2 },  { 0, 1 },  { 10, 15 }, { 10, 12 } },
} };
extern const U8Table2<5, 3> s_Mine2_Floors = { {
    { 58,  8, 10 },
    { 59, 15, 20 },
    { 62, 38, 40 },
    { 61, 18, 20 },
    { 60, 12, 15 },
} };
extern const u16 s_Mine2_BuriedItems[] = {
    0x1002, 0x1000, 0x001B, 0x010D, 0x0019,
};
extern const U8Table3<9, 5, 2> s_Mine2_BuriedCounts = { {
    { { 20, 25 }, { 1, 5 }, { 20, 30 }, { 3, 5 },   { 0, 0 } },
    { { 0, 0 },   { 0, 0 }, { 30, 40 }, { 2, 5 },   { 0, 0 } },
    { { 20, 25 }, { 1, 1 }, { 0, 0 },   { 0, 0 },   { 1, 1 } },
    { { 10, 15 }, { 1, 2 }, { 80, 99 }, { 20, 30 }, { 0, 0 } },
    { { 10, 12 }, { 1, 2 }, { 20, 30 }, { 40, 50 }, { 0, 0 } },
    { { 20, 25 }, { 1, 4 }, { 20, 30 }, { 4, 6 },   { 0, 0 } },
    { { 10, 12 }, { 1, 3 }, { 30, 40 }, { 6, 9 },   { 0, 0 } },
    { { 10, 12 }, { 1, 2 }, { 30, 40 }, { 2, 5 },   { 0, 0 } },
    { { 10, 12 }, { 1, 2 }, { 30, 40 }, { 2, 5 },   { 0, 0 } },
} };
extern const u16 s_Mine2_RockItems[] = {
    0x016, 0x047, 0x03F, 0x03E, 0x186, 0x045, 0x042, 0x043, 0x044, 0x046, 0x038, 0x037, 0x041,
};
extern const U8Table3<48, 13, 2> s_Mine2_RockCounts = { {
    { { 5, 8 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 2 }, { 8, 10 } },
    { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 8, 10 } },
    { { 12, 18 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 15, 20 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 3, 5 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 2 }, { 8, 10 }, { 0, 2 } },
    { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 8, 10 }, { 0, 1 } },
    { { 12, 18 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 15, 20 }, { 0, 1 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 3, 5 }, { 0, 1 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 2 }, { 8, 10 }, { 0, 2 }, { 0, 2 } },
    { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 8, 10 }, { 0, 1 }, { 0, 1 } },
    { { 12, 18 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 15, 20 }, { 0, 1 }, { 0, 1 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 3, 5 }, { 0, 1 }, { 0, 1 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 2 }, { 8, 10 }, { 0, 2 }, { 0, 2 }, { 0, 2 } },
    { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 8, 10 }, { 0, 1 }, { 0, 1 }, { 0, 1 } },
    { { 12, 18 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 15, 20 }, { 0, 1 }, { 0, 1 }, { 0, 1 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 3, 5 }, { 0, 1 }, { 0, 1 }, { 0, 1 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 2 }, { 8, 10 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 0 } },
    { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 8, 10 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 } },
    { { 12, 18 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 15, 20 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 3, 5 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 2 }, { 8, 10 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 0 }, { 0, 0 } },
    { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 8, 10 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 } },
    { { 12, 18 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 15, 20 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 3, 5 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 2 }, { 0, 0 }, { 8, 10 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 0 }, { 8, 10 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 12, 18 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 0 }, { 15, 20 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 0 }, { 3, 5 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 2 }, { 8, 10 }, { 0, 0 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 8, 10 }, { 0, 0 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 12, 18 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 15, 20 }, { 0, 0 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 3, 5 }, { 0, 0 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 8, 10 }, { 0, 2 }, { 0, 0 }, { 0, 2 }, { 0, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 8, 10 }, { 0, 1 }, { 0, 0 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 12, 18 }, { 0, 0 }, { 0, 0 }, { 15, 20 }, { 0, 1 }, { 0, 0 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 3, 5 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 2 }, { 0, 2 }, { 8, 10 }, { 0, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 }, { 8, 10 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 12, 18 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 }, { 15, 20 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 3, 5 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 }, { 3, 5 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 32, 35 }, { 0, 0 }, { 0, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 10, 16 }, { 1, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 5, 8 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 5, 10 }, { 0, 0 }, { 1, 4 }, { 0, 0 }, { 0, 0 }, { 25, 30 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 10, 16 }, { 0, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 3, 5 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 5, 8 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
} };
extern const U8Table2<5, 3> s_Mine3_Floors = { {
    { 58,  95, 100 },
    { 60,  30,  50 },
    { 59,  80,  85 },
    { 61, 100, 150 },
    { 62,  12,  15 },
} };
extern const u16 s_Mine3_BuriedItems[] = {
    0x1002, 0x1000, 0x001B, 0x010D, 0x1003, 0x1004, 0x0019,
};
extern const U8Table3<8, 7, 2> s_Mine3_BuriedCounts = { {
    { { 20, 25 }, { 1, 2 }, { 20, 30 }, { 3, 5 },   { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 20, 25 }, { 1, 1 }, { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 1, 1 } },
    { { 10, 13 }, { 1, 2 }, { 20, 30 }, { 3, 5 },   { 0, 1 }, { 0, 0 }, { 0, 0 } },
    { { 10, 15 }, { 1, 2 }, { 20, 30 }, { 2, 4 },   { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 10, 15 }, { 1, 2 }, { 20, 30 }, { 30, 40 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 10, 13 }, { 1, 2 }, { 20, 30 }, { 3, 5 },   { 0, 0 }, { 0, 1 }, { 0, 0 } },
    { { 7, 9 },   { 0, 1 }, { 20, 30 }, { 2, 4 },   { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 },   { 0, 0 }, { 20, 30 }, { 30, 40 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
} };
extern const u16 s_Mine3_RockItems[] = {
    0x016, 0x034, 0x035, 0x036, 0x039, 0x182, 0x183, 0x184, 0x185, 0x03C, 0x03D, 0x03A,
};
extern const U8Table3<23, 12, 2> s_Mine3_RockCounts = { {
    { { 90, 95 }, { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 8, 10 },  { 10, 15 }, { 0, 1 },   { 0, 0 },   { 0, 0 },   { 1, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 8, 10 },  { 0, 0 },   { 10, 15 }, { 0, 1 },   { 0, 0 },   { 0, 0 }, { 1, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 8, 10 },  { 0, 0 },   { 0, 0 },   { 10, 15 }, { 0, 1 },   { 0, 0 }, { 0, 0 }, { 1, 3 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 8, 10 },  { 0, 1 },   { 0, 0 },   { 0, 0 },   { 10, 15 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 3 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 8, 10 },  { 10, 15 }, { 0, 1 },   { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 8, 10 },  { 0, 0 },   { 10, 15 }, { 0, 1 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 8, 10 },  { 0, 0 },   { 0, 0 },   { 10, 15 }, { 0, 1 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 8, 10 },  { 0, 1 },   { 0, 0 },   { 0, 0 },   { 10, 15 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 2 }, { 0, 1 }, { 0, 1 } },
    { { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 3 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 10, 15 }, { 0, 1 },   { 0, 0 },   { 0, 0 },   { 5, 9 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 0, 0 },   { 10, 15 }, { 0, 1 },   { 0, 0 },   { 0, 0 }, { 5, 9 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 0, 0 },   { 0, 0 },   { 10, 15 }, { 0, 1 },   { 0, 0 }, { 0, 0 }, { 5, 9 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 0, 1 },   { 0, 0 },   { 0, 0 },   { 10, 15 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 5, 9 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 50, 80 }, { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 4 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 10, 15 }, { 0, 1 },   { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 0, 0 },   { 10, 15 }, { 0, 1 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 0, 0 },   { 0, 0 },   { 10, 15 }, { 0, 1 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 0, 1 },   { 0, 0 },   { 0, 0 },   { 10, 15 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 20, 30 }, { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 0, 1 } },
    { { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 2, 5 }, { 0, 1 }, { 0, 1 } },
} };
extern const U8Table2<6, 3> s_Mine4_Floors = { {
    { 58,   0,   0 },
    { 59, 100, 100 },
    { 59,   1,   1 },
    { 63,   1,   1 },
    { 63, 244, 244 },
    { 61,  10,  15 },
} };
extern const u16 s_Mine4_BuriedItems[] = {
    0x1002, 0x1000, 0x001B, 0x0031, 0x0032, 0x0033, 0x010D, 0x0019,
};
extern const U8Table3<13, 8, 2> s_Mine4_BuriedCounts = { {
    { { 20, 25 }, { 1, 2 }, { 20, 30 }, { 3, 5 },   { 0, 0 },   { 0, 0 },     { 0, 1 }, { 0, 0 } },
    { { 1, 1 },   { 1, 1 }, { 20, 25 }, { 20, 25 }, { 20, 25 }, { 20, 25 },   { 1, 2 }, { 0, 0 } },
    { { 50, 55 }, { 1, 1 }, { 0, 0 },   { 0, 0 },   { 0, 0 },   { 1, 1 },     { 0, 0 }, { 1, 1 } },
    { { 20, 25 }, { 0, 0 }, { 0, 0 },   { 0, 0 },   { 0, 0 },   { 1, 1 },     { 0, 0 }, { 0, 0 } },
    { { 20, 25 }, { 1, 3 }, { 25, 50 }, { 5, 7 },   { 0, 1 },   { 0, 0 },     { 3, 5 }, { 0, 0 } },
    { { 20, 25 }, { 1, 3 }, { 15, 30 }, { 15, 30 }, { 3, 5 },   { 0, 0 },     { 3, 5 }, { 0, 0 } },
    { { 20, 25 }, { 1, 3 }, { 10, 20 }, { 25, 50 }, { 5, 7 },   { 0, 1 },     { 3, 5 }, { 0, 0 } },
    { { 20, 25 }, { 1, 3 }, { 5, 7 },   { 10, 20 }, { 25, 50 }, { 5, 7 },     { 3, 5 }, { 0, 0 } },
    { { 20, 25 }, { 1, 3 }, { 1, 3 },   { 5, 7 },   { 10, 20 }, { 25, 50 },   { 3, 5 }, { 0, 0 } },
    { { 20, 25 }, { 1, 3 }, { 1, 3 },   { 1, 3 },   { 5, 7 },   { 30, 60 },   { 3, 5 }, { 0, 0 } },
    { { 20, 25 }, { 1, 3 }, { 0, 1 },   { 0, 1 },   { 1, 3 },   { 35, 65 },   { 3, 5 }, { 0, 0 } },
    { { 20, 25 }, { 1, 3 }, { 0, 1 },   { 0, 1 },   { 0, 1 },   { 37, 70 },   { 3, 5 }, { 0, 0 } },
    { { 0, 0 },   { 0, 0 }, { 0, 0 },   { 0, 0 },   { 0, 0 },   { 105, 105 }, { 0, 0 }, { 0, 0 } },
} };
extern const u16 s_Mine4_RockItems[] = {
    0x16, 0x24, 0x25, 0x28, 0x22, 0x23, 0x27, 0x26, 0x2A, 0x29,
};
extern const U8Table3<12, 10, 2> s_Mine4_RockCounts = { {
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 } },
    { { 0, 0 }, { 1, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 1, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 1 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 1 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 1 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
} };
extern const MineFloorDef s_MineFloorDefs[] = {
    { (u8 *)&s_Mine1_Floors, (u8 *)&s_Mine1_RockCounts, (u8 *)&s_Mine1_BuriedCounts, (u16 *)s_Mine1_RockItems, (u16 *)&s_Mine1_BuriedItems,  5, 4, { 0, 0 } },
    { (u8 *)&s_Mine2_Floors, (u8 *)&s_Mine2_RockCounts, (u8 *)&s_Mine2_BuriedCounts, (u16 *)s_Mine2_RockItems, (u16 *)s_Mine2_BuriedItems, 13, 5, { 0, 0 } },
    { (u8 *)&s_Mine3_Floors, (u8 *)&s_Mine3_RockCounts, (u8 *)&s_Mine3_BuriedCounts, (u16 *)s_Mine3_RockItems, (u16 *)s_Mine3_BuriedItems, 12, 7, { 0, 0 } },
    { (u8 *)&s_Mine4_Floors, (u8 *)&s_Mine4_RockCounts, (u8 *)&s_Mine4_BuriedCounts, (u16 *)s_Mine4_RockItems, (u16 *)s_Mine4_BuriedItems, 10, 8, { 0, 0 } },
};
/* Mine_MapCellKindA */
extern const CharTable<20> s_MineCellKindStarts = { "\x18#04DGWcjv|\x87\x8e\x99\xa2\xb2\xb9\xc5\0" };
void *s_MineGridTables[] = {
    (void *)0xffff0000, NULL, NULL,
    NULL, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL,
};
u32 g_MineGrid[2];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
