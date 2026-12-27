// Harvest Sprites working on the farm: the helper manager (SpriteWorkMgr) and the helper sprite
// entities (SpriteWorker), see game/SpriteWork.h.

#include "game/SpriteWork.h"
#include "game/GameClock.h"
#include "game/AnimalRef.h"
#include "game/data_table.h"

u32 AddMedals(int amount);

extern "C" {

extern GameData *g_GameData;
extern int g_SpriteWork_WorkerJobWater_0;

/* SpriteWorkMgr */
void SpriteWork_SkipNextNewDay(SpriteWorkMgr *self);
void SpriteWork_LoadGfx(SpriteWorkMgr *self, void *scene, int arg);
void SpriteWork_NewDay(SpriteWorkMgr *self, int arg);
void SpriteWork_RestartJobOnMap(SpriteWorkMgr *self);
void SpriteWork_Animate(SpriteWorkMgr *self, int arg);
void SpriteWork_DoRestOfDayWork(SpriteWorkMgr *self, int arg);
void SpriteWork_DoMissedWork(SpriteWorkMgr *self, int arg);
void SpriteWork_DoWorkHours(SpriteWorkMgr *self, int n, int arg);
void SpriteWork_SwapInts(int *a, int *b);
BOOL SpriteWork_JobNextMap(SpriteWorkMgr *self);
void SpriteWork_AdvanceWhenDone(SpriteWorkMgr *self);
void SpriteWork_Draw(SpriteWorkMgr *self, MapObj *map);
BOOL SpriteWork_TryTalkTo(SpriteWorkMgr *self, int id);
void SpriteWork_Pause(SpriteWorkMgr *self);
void SpriteWork_Resume(SpriteWorkMgr *self, void *scene);
int SpriteWork_CanRestoreStamina(SpriteWorkMgr *self);
int SpriteWork_CountRescued(SpriteWorkMgr *self);

/* SpriteWorker */
void SpriteWork_WorkerLoadGfx(SpriteWorker *self, void *scene, int arg);
void SpriteWork_WorkerMoveToMap(SpriteWorker *self, int arg, int map, s8 *slot);
void SpriteWork_WorkerNewDay(SpriteWorker *self);
void SpriteWork_WorkerStartJob(SpriteWorker *self, int map, s8 *slot);
void SpriteWork_WorkerSetWorkSpot(SpriteWorker *self, s16 map, int slot);
BOOL SpriteWork_WorkerFacePlayer(SpriteWorker *self);
void SpriteWork_WorkerSetPhase(SpriteWorker *self, int arg);
void SpriteWork_WorkerUpdateLevel(SpriteWorker *self);
BOOL SpriteWork_WorkerDoInstantTask(SpriteWorker *self, int arg);
BOOL SpriteWork_WorkerIsDone(SpriteWorker *self);
int SpriteWork_WorkerGetPhase(SpriteWorker *self);
void SpriteWork_WorkerResetSearch(SpriteWorker *self);
void SpriteWork_WorkerWalkAtHome(SpriteWorker *self);
void SpriteWork_WorkerWork(SpriteWorker *self, void *scene);

/* scene (src/field_scene_02117154.cpp ...) */
Entity *FieldScene_GetEntity(void *scene, int which);
BOOL Map_IsIndoors(int map);
void SpriteWork_Update(SpriteWorkMgr *self, void *scene);
int SpriteWork_RestoreStamina(SpriteWorkMgr *self);
int SpriteWork_GetStaminaLevel(SpriteWorkMgr *self);
s16 SpriteWork_SumTeamExperience(SpriteWorkMgr *self, int team, int dbl);
s16 SpriteWork_AvgTeamFriendship(SpriteWorkMgr *self, int team);
void SpriteWork_SendIdleHome(SpriteWorkMgr *self);
void SpriteWork_WorkerGoHome(SpriteWorker *self, int arg, s8 *lim);
void SpriteWork_RescueSprite(SpriteWorkMgr *self, int id);
BOOL SpriteWork_CanCancelHire(SpriteWorkMgr *self);
BOOL SpriteWork_IsHired(SpriteWorkMgr *self);
int SpriteWork_CancelHire(SpriteWorkMgr *self);
BOOL SpriteWork_HasQueuedHire(SpriteWorkMgr *self);
void SpriteWork_ResetShown(SpriteWorkMgr *self);
s16 SpriteWork_HireTeam(SpriteWorkMgr *self, int team, int days, int hire);
s16 SpriteWork_GetTeamPrice(SpriteWorkMgr *self, int team);
u8 SpriteWork_GetTeamMask(SpriteWorkMgr *self);

/* from the helper conversions */
SpriteWorker *SpriteWork_WorkerInit(SpriteWorker *self, int id);
SpriteWorker *SpriteWork_WorkerDestroy(SpriteWorker *self);
SpriteWorker *SpriteWork_WorkerDelete(SpriteWorker *self);
void SpriteWork_WorkerReset(SpriteWorker *self);
BOOL UiPos_IsShown(s32 *pos);
void SpriteWork_WorkerUpdate(SpriteWorker *self);
void SpriteWork_WorkerResolveCollision(SpriteWorker *self, MapObj *map, int *px, int *py);
void SpriteWork_WorkerGainExperience(SpriteWorker *self);
void SpriteWork_WorkerTickWorkTime(SpriteWorker *self);
void SpriteWork_WorkerIdle(SpriteWorker *self);
void SpriteWork_WorkerDraw(SpriteWorker *self, MapObj *map);
MapObj *SpriteWork_WorkerGetShownMap(SpriteWorker *self, void *scene);
BOOL SpriteWork_WorkerArrive(SpriteWorker *self);
BOOL SpriteWork_WorkerChangeMap(SpriteWorker *self, void *scene);
BOOL SpriteWork_WorkerLeaveAtNight(SpriteWorker *self);
void SpriteWork_WorkerAnimate(SpriteWorker *self, void *scene);
BOOL SpriteWork_WorkerEnterMap(SpriteWorker *self, void *scene);
void SpriteWork_WorkerWorkOffscreen(SpriteWorker *self, void *scene);
/* Per-frame work of the teams 0..6: (self, map object from SpriteWork_WorkerGetShownMap, scene) */
void SpriteWork_WorkerJobProducts(SpriteWorker *self, MapObj *m, void *scene);
void SpriteWork_WorkerJobDebris(SpriteWorker *self, MapObj *m, void *scene);
void SpriteWork_WorkerJobAnimalCare(SpriteWorker *self, MapObj *m, void *scene);
void SpriteWork_WorkerJobHarvest(SpriteWorker *self, MapObj *m, void *scene);
void SpriteWork_WorkerJobFish(SpriteWorker *self, MapObj *m, void *scene);
void SpriteWork_WorkerJobStaminaIdle(SpriteWorker *self, MapObj *m, void *scene);
void SpriteWork_WorkerJobWater(SpriteWorker *self, MapObj *m, void *scene);
/* Per-team catch-up when a map is entered (src/sprite_jobs_020ddeb8.cpp): (self, scene) */
void SpriteWork_WorkerOffscreenProducts(SpriteWorker *self, void *scene);
void SpriteWork_WorkerOffscreenDebris(SpriteWorker *self, void *scene);
void SpriteWork_WorkerOffscreenAnimalCare(SpriteWorker *self, void *scene);
void SpriteWork_WorkerOffscreenHarvest(SpriteWorker *self, void *scene);
void SpriteWork_WorkerOffscreenFish(SpriteWorker *self, void *scene);
void SpriteWork_WorkerOffscreenStaminaIdle(SpriteWorker *self, void *scene);
void SpriteWork_WorkerOffscreenWater(SpriteWorker *self, void *scene);
/* Work steps of the teams (src/sprite_jobs_020ddeb8.cpp): (self, n, arg, flag) */
BOOL SpriteWork_WorkerInstantProducts(SpriteWorker *self, int n, int arg, int flag);
BOOL SpriteWork_WorkerInstantDebris(SpriteWorker *self, int n, int arg, int flag);
BOOL SpriteWork_WorkerInstantAnimalCare(SpriteWorker *self, int n, int arg, int flag);
BOOL SpriteWork_WorkerInstantHarvest(SpriteWorker *self, int n, int arg, int flag);
BOOL SpriteWork_WorkerInstantFish(SpriteWorker *self, int n, int arg, int flag);
BOOL SpriteWork_WorkerInstantStaminaIdle(SpriteWorker *self, int n, int arg, int flag);
BOOL SpriteWork_WorkerInstantWater(SpriteWorker *self, int n, int arg, int flag);
void SpriteWork_WorkerReloadGfx(SpriteWorker *self, void *scene);
u8 Map_GetAttrNoBlock3x(MapObj *map, u32 x, u32 y);
int Field_FindDebris(int map, int *tx, int *ty, int *cursor);
int Field_ClearDebris(int map, int tx, int ty, u8 *flag);
int Field_ClearDebrisNear(int map, int x, int y, int *dir, u8 *flag);
BOOL Field_HarvestNear(int map, s32 x, s32 y, int *dir, FoundItem *out);
BOOL Field_HarvestTile(int map, int tx, int ty, FoundItem *out);
int Field_FindHarvestable(int map, int *tx, int *ty, int *index);
BOOL FishSpot_Update(void *obj, int percent, s16 *item);
int Shipment_ShipItem(UnkFD0 *bin, ShipItem item, int a, void *scene, int b);
void Map_ChooseStepDirNoBlock3x(void *m, s32 x, s32 y, s32 tx, s32 ty, u8 *dir, int a, int b, int c);
void Building_SetStock(int store, s16 value);
int Building_GetStock(int store);
void FarmAnimal_ListResetSearch(void *p);
int MapSprite_GetBaseY(void *p);
long labs(long x);
void _ZdlPv(void *p);
void SpriteGfx_ReuseCharacter(int id, void *obj, int flag);
MapObj *FieldScene_GetMap(void *scene, int which);
int Rand_UpTo(int n);
BOOL Rand_Chance(u32 percent);
void FishSpot_SetArea(void *obj, int value);
void FishSpot_UpdateRodLevel(void *obj);
void FishSpot_ResetTimer(void *obj);
void Entity_DtorBase(Entity *self);
void Entity_SetPixelPos(Entity *self, int x, int y);
void Entity_SetFinePos(Entity *self, s32 x, s32 y);
void Entity_LoadCharGfx(Entity *self, int arg);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSet(Entity *self, int a);
void Entity_SetAnimSetDir(Entity *self, int a, int dir);
void Entity_SetObjPriority(Entity *self, int value);
void Entity_SetPosFlags(Entity *self, int flags);
void Entity_Animate(Entity *self, int a);
void Entity_Draw(Entity *self, MapObj *map, int a, int b);

int Weather_GetToday(void);
void SpriteWork_WorkerRescue(SpriteWorker *self);
void SpriteWork_WorkerJoinJob(SpriteWorker *self, int map, s8 *slot);
void UiPos_SetShown(void *pos, int visible);
void SpriteWork_WorkerCheerPlayer(SpriteWorker *self);
int GameVar_Add(int id, int delta);
int Stamina_GetMax(void);
int Stamina_Get(void);
void Stamina_Set(int value);

/* Entity (src/entity_020ea030.cpp) */
void Entity_Init(Entity *self, int id);
EntityPos *Entity_GetPos(Entity *self);
void Entity_SetPixelX(Entity *self, int x);
void Entity_SetPixelY(Entity *self, int y);
void Entity_SetFineX(Entity *self, int x);
void Entity_SetFineY(Entity *self, int y);
void Entity_SetMap(Entity *self, int arg);

extern const u8 s_SpriteWork_IdleChances[];
extern const s8 s_Txt_SpriteWork_WorkerGainExperience_0[];
extern char s_SpriteWork_AnimalCare1[];
extern char s_SpriteWork_AnimalCare2[];
extern const s8 s_SpriteWork_ExperienceChance_Team3[];
extern const s8 s_SpriteWork_ExperienceChance_Team1[];
extern const s8 s_SpriteWork_ExperienceChance_Team2[];
extern const s8 s_SpriteWork_ExperienceChance_Team5[];
extern const u8 s_SpriteWork_TiredChance[];
extern char s_SpriteWork_MilkSize[];
extern char s_SpriteWork_AnimalCare3Best[];
extern const u8 s_SpriteWork_WalkSpeed[];
extern char s_SpriteWork_MilkSizeBest[];
extern char s_SpriteWork_AnimalCare1Best[];
extern const s8 s_SpriteWork_ExperienceChance_Team4[];
extern const s8 s_SpriteWork_ExperienceChance_Team6[];
extern char s_SpriteWork_AnimalCare3[];
extern const u8 s_SpriteWork_DebrisItemsBest[];
extern const u8 s_SpriteWork_FishChance[];
extern const u8 s_SpriteWork_DebrisItems[];
extern const u8 s_SpriteWork_WalkSteps[];
extern char s_SpriteWork_AnimalCare2Best[];
extern char s_SpriteWork_WoolPlacesBest[];
extern char s_SpriteWork_WoolPlaces[];
extern const u8 s_SpriteWork_PauseFrames[];
extern const u8 s_SpriteWork_IdleAnims[];
extern const s8 s_SpriteFishWater_Forest[];
extern const s8 s_SpriteFishWater_MountainPath[];
extern const s8 s_SpriteFishWater_Village[];
extern const s8 s_SpriteFishWater_BeachRoad[];
extern const s8 s_SpriteFishWater_Lake[];
extern const s8 s_SpriteFishWater_VestaFarm[];
extern const s8 s_SpriteFishWater_Beach[];
extern const s16 s_SpriteTeamPrice_3[10];
extern const s16 s_SpriteTeamPrice_0[10];
extern const s16 s_SpriteTeamPrice_1[10];
extern const s16 s_SpriteTeamPrice_2[10];
extern const s16 s_SpriteTeamPrice_4[10];
extern const s16 s_SpriteTeamPrice_5[10];
extern const s16 s_SpriteTeamPrice_6[10];
extern const s16 s_SpriteWorkSpots_Farm[];
extern const s16 s_SpriteWorkSpots_Village[];
extern const s16 s_SpriteWorkSpots_BeachRoad[];
extern const s16 s_SpriteWorkSpots_Lake[];
extern const s16 s_SpriteWorkSpots_MountainPath[];
extern const s16 s_SpriteWorkSpots_Forest[];
extern const s16 s_SpriteWorkSpots_VillaFront[];
extern const s16 s_SpriteWorkSpots_Beach[];
extern const s16 s_SpriteWorkSpots_VestaFarm[];
extern const s16 s_SpriteFishSpots_Forest[];
extern const s16 s_SpriteFishSpots_MountainPath[];
extern const s16 s_SpriteFishSpots_Village[];
extern const s16 s_SpriteFishSpots_BeachRoad[];
extern const s16 s_SpriteFishSpots_Lake[];
extern const s16 s_SpriteFishSpots_VestaFarm[];
extern const s16 s_SpriteFishSpots_Beach[];
extern const u16 s_SpriteWork_InstantAmount[7][5];
extern const u16 s_SpriteWork_WorkFrames[7][5];
extern const u16 s_SpriteWork_RestFrames[7][5];
extern const u16 s_SpriteWork_OffscreenFrames[7][5];
extern const SpriteSpot s_SpriteWork_HomeSpots[];
extern const u8 data_021554a4[];
extern const SpriteSpot s_SpriteWork_HomeSpots2[];
extern const u16 s_SpriteWork_WorkerRescue_0;
extern char data_0218b28c[];
void _ZNK8TimeBase16GetFestivalTodayEv(void);


void Barn_DrawInterior(MapObj *map);
void Barn_GetInsidePos(int map, s32 *x, s32 *y);
void Barn_GetDoorPos(int map, s32 *x, s32 *y);
s16 Barn_FindEmptyTrough(s16 id, int *x, int *y, int *slot);
BOOL Barn_FillTrough(s16 id, s16 slot, u8 *dir);
void _Z9AddMedalsi(void);
s16 FarmAnimal_ListFindNeedingCare(void *list, int cur, int *kind);
BOOL FarmAnimal_ListGiveCare(void *list, int idx, int kind);
s16 FarmAnimal_ListFindHarvest(void *list, int prev, s16 *arg);
BOOL FarmAnimal_ListHarvest(void *list, void *scene, int id, int a, s8 *size, s8 *variant);
void _s32_div_f(void);

// 0x020d7904
void SpriteWork_SkipNextNewDay(SpriteWorkMgr *self) {
    self->unk15D = 1;
}


// 0x020d7910
void SpriteWork_LoadGfx(SpriteWorkMgr *self, void *scene, int arg) {
    for (int i = 0; i < 84; i++) {
        SpriteWork_WorkerLoadGfx(self->workers[i], scene, arg);
    }
}

/* A Date copied from a clock (vptr vtbl_Date, kept on the stack for GetFestivalToday). */
struct SW_DateBase {
    void *vtable;
    ~SW_DateBase() {}
};
struct SW_Date : SW_DateBase {
    u32 time;
    SW_Date(GameClockObj &clock) {
        vtable = vtbl_Date;
        time = clock->GetTime();
    }
};

// 0x020d7944
void SpriteWork_NewDay(SpriteWorkMgr *self, int arg) {
    if (self->unk15D) {
        self->unk15D = 0;
        return;
    }
    BOOL found = FALSE;
    self->job->unk0 = 0;
    self->job->unk16 = 4500;
    if (self->job->active) {
        SpriteJob *job = self->job;
        if (job->days != 0) {
            s16 first = job->team * 12 + 0x53;
            for (u16 id = first; id < (s16)(first + 12); id++) {
                SpriteRec *rec = SpriteRecOf(id);
                if (rec->rescued && rec->bit2) {
                    found = TRUE;
                    break;
                }
            }
            if (!found) {
                AddMedals(job->medals);
            }
            self->job->days--;
        }
        SpriteJob *job2 = self->job;
        if (job2->days == 0) {
            job2->team = -1;
            self->job->unk4 = 0;
            self->job->maps[0] = -1;
            self->job->maps[1] = -1;
            self->job->maps[2] = -1;
            self->job->maps[3] = -1;
            self->job->maps[4] = -1;
            self->job->maps[5] = -1;
            self->job->maps[6] = -1;
            SpriteJob *job3 = self->job;
            if (job3->nextTeam != -1) {
                job3->team = job3->nextTeam;
                self->job->days = self->job->nextDays;
                self->job->maps[0] = self->job->nextMaps[0];
                self->job->maps[1] = self->job->nextMaps[1];
                self->job->maps[2] = self->job->nextMaps[2];
                self->job->maps[3] = self->job->nextMaps[3];
                self->job->maps[4] = self->job->nextMaps[4];
                self->job->maps[5] = self->job->nextMaps[5];
                self->job->maps[6] = self->job->nextMaps[6];
                self->job->nextTeam = -1;
                self->job->nextDays = 0;
                self->job->nextMaps[0] = -1;
                self->job->nextMaps[1] = -1;
                self->job->nextMaps[2] = -1;
                self->job->nextMaps[3] = -1;
                self->job->nextMaps[4] = -1;
                self->job->nextMaps[5] = -1;
                self->job->nextMaps[6] = -1;
            }
        }
    }
    for (u16 i = 0; i < 84; i++) {
        SpriteWork_WorkerNewDay(self->workers[i]);
    }
    GameClockObj clock;
    SW_Date date(clock);
    int weather = Weather_GetToday();
    self->job->active = 0;
    g_SpriteWork_WorkerJobWater_0 = 0;
    BOOL ok = TRUE;
    if (weather == 3 || weather == 4) {
        ok = FALSE;
    }
    if (((TimeBase *)&date)->GetFestivalToday() != -1) {
        ok = FALSE;
    }
    if (self->job->team == -1) {
        ok = FALSE;
    }
    if (ok) {
        self->job->active = 1;
        self->job->unk4 = 0;
        SpriteJob *job = self->job;
        int map = job->maps[0];
        s16 first = job->team * 12;
        s8 end = first + 12;
        u16 i = first;
        job->slotCounter = 0;
        for (; i < end; i++) {
            SpriteWork_WorkerStartJob(self->workers[i], map, &self->job->slotCounter);
        }
    }
    SpriteWork_SendIdleHome(self);
    SpriteWork_DoMissedWork(self, arg);
}


// 0x020d7c98
/* The volatile read creates the unk4 load at its own statement, before the team load (regalloc.md [RA]). */
void SpriteWork_RestartJobOnMap(SpriteWorkMgr *self) {
    SpriteJob *job = self->job;
    int u = *(volatile s8 *)&job->unk4;
    int i = (s16)(job->team * 12);
    s8 end = i + 12;
    s8 map = job->maps[u];
    switch (map) {
    case -1:
    case 0:
        return;
    }
    for (; i < end; i++) {
        SpriteWork_WorkerStartJob(self->workers[i], map, &self->job->slotCounter);
    }
}


// 0x020d7d08
void SpriteWork_Animate(SpriteWorkMgr *self, int arg) {
    if (self->unk15C) {
        return;
    }
    SpriteWork_AdvanceWhenDone(self);
    for (int i = 0; i < 84; i++) {
        self->workers[i]->vfunc0C((void *)arg);
    }
}

// 0x020d7d4c
void SpriteWork_DoRestOfDayWork(SpriteWorkMgr *self, int arg) {
    SpriteJob *job = self->job;
    if (!job->active || job->team == -1) {
        return;
    }
    GameClockObj clock;
    int hour = clock->GetTime() / 1500 % 24;
    if (hour < 6) {
        return;
    }
    if (hour >= 21) {
        return;
    }
    SpriteWork_DoWorkHours(self, 21 - hour, arg);
    switch (self->job->team) {
    case 0:
        StateMachine_Post(self->sm, 0x14);
        return;
    case 1:
        StateMachine_Post(self->sm, 0x12);
        return;
    case 2:
        StateMachine_Post(self->sm, 0x11);
        return;
    case 3:
        StateMachine_Post(self->sm, 0x14);
        return;
    case 4:
        StateMachine_Post(self->sm, 0x15);
        return;
    case 5:
    case 6:
        return;
    }
}


// 0x020d7ed4
void SpriteWork_DoMissedWork(SpriteWorkMgr *self, int arg) {
    SpriteJob *job = self->job;
    if (!job->active || job->team == -1) {
        return;
    }
    GameClockObj clock;
    int hour = clock->GetTime() / 1500 % 24;
    if (hour == 6) {
        return;
    }
    SpriteWork_DoWorkHours(self, hour - 6, arg);
    switch (self->job->team) {
    case 0:
        StateMachine_Post(self->sm, 0x14);
        return;
    case 1:
        StateMachine_Post(self->sm, 0x12);
        return;
    case 2:
        StateMachine_Post(self->sm, 0x11);
        return;
    case 3:
        StateMachine_Post(self->sm, 0x14);
        return;
    case 4:
        StateMachine_Post(self->sm, 0x15);
        return;
    case 5:
    case 6:
        return;
    }
}

// 0x020d8050
void SpriteWork_DoWorkHours(SpriteWorkMgr *self, int n, int arg) {
    int team = self->job->team;
    if (team == 5) {
        return;
    }
    int ids[12];
    int vals[12];
    int i;
    int j;
    /* written out 12 times (mwcc does not unroll): the id chain `id = ids[k] + 1` and the u32
       record index keep the ROM's `add #1` chain and the unfolded `add #0x53; sub #0x53` */
    int id = team * 12;
#define SW8_E(k) ids[k] = id; vals[k] = SpriteRecOf((u32)(ids[k] + 0x53))->value2; id = ids[k] + 1;
    SW8_E(0) SW8_E(1) SW8_E(2) SW8_E(3) SW8_E(4) SW8_E(5)
    SW8_E(6) SW8_E(7) SW8_E(8) SW8_E(9) SW8_E(10) SW8_E(11)
#undef SW8_E
    for (i = 0; i < 12; i++) {
        for (j = i + 1; j < 12; j++) {
            if (vals[i] < vals[j]) {
                SpriteWork_SwapInts(&vals[i], &vals[j]);
                SpriteWork_SwapInts(&ids[i], &ids[j]);
            }
        }
    }
    for (; n != 0; n--) {
        for (j = 0; j < 12; j++) {
            if (SpriteWork_WorkerDoInstantTask(self->workers[ids[j]], arg) && self->job->team != 4) {
                if (!SpriteWork_JobNextMap(self)) {
                    return;
                }
            }
        }
    }
}


// 0x020d82dc
void SpriteWork_SwapInts(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// 0x020d82f0
BOOL SpriteWork_JobNextMap(SpriteWorkMgr *self) {
    s8 n = 0;
    SpriteJob *job = self->job;
    int team = job->team;
    if (team == 0 || team == 2) {
        int base = team * 12;
        int id = base + 0x53;
        int end = id + 12;
        for (; id < end; id++) {
            if (SpriteRecOf(id)->rescued == 1) {
                n++;
            }
        }
        if (n > 6) {
            for (int k = 12; k > 0; k--) {
                Entity_SetMap(self->workers[base], 1);
                SpriteWork_WorkerSetPhase(self->workers[base], 1);
                base++;
            }
        }
        return TRUE;
    }
    job->unk4++;
    job = self->job;
    if (job->unk4 == 7) {
        job->unk4 = 6;
        return n;
    }
    if (job->maps[job->unk4] == -1) {
        job->unk4 = job->unk4 - 1;
        return n;
    }
    g_SpriteWork_WorkerJobWater_0 = 0;
    self->job->slotCounter = 0;
    job = self->job;
    int map;  /* declared before i, assigned after it: gives the unk4 load the lower register */
    int i = job->team * 12;
    map = job->maps[job->unk4];
    job->workMap = map;
    for (int k = 12; k > 0; k--) {
        SpriteWork_WorkerMoveToMap(self->workers[i], 1, map, &self->job->slotCounter);
        i++;
    }
    return TRUE;
}

// 0x020d845c
/* Tail: `int map;` declared before i and assigned after it (as in 0x020d82f0), `res` an int written
   `(s8)(res + 1)`, one shared s16/u16 counter pair for the two n > 6 loops [XN]. Head: no named `base`
   (team * 12 spelled out twice: a CSE temp), and the `id` loop reuses the head loop's counter `k` - its
   second lifetime becomes a split-lifetime temp, created after the team*12 CSE temp (regalloc.md [RA]). */
void SpriteWork_AdvanceWhenDone(SpriteWorkMgr *self) {
    SpriteJob *job = self->job;
    if (!job->active || job->team == -1) {
        return;
    }
    u16 k;
    if (job->team != -1) {
        s16 i;
        for (i = job->team * 12, k = 12; k > 0; k--) {
            if (!SpriteWork_WorkerIsDone(self->workers[i])) {
                return;
            }
            i++;
        }
    }
    s8 n = 0;
    int res = 0;
    if (self->job->team == 0 || self->job->team == 2) {
        s16 first = self->job->team * 12 + 0x53;
        for (k = first; k < (s16)(first + 12); k++) {
            if (SpriteRecOf(k)->rescued == 1) {
                n++;
            }
        }
        if (n > 6) {
            s16 i2;
            u16 k2;
            for (i2 = self->job->team * 12, k2 = 12; k2 > 0; k2--) {
                if (SpriteWork_WorkerGetPhase(self->workers[i2]) != -1) {
                    res = SpriteWork_WorkerGetPhase(self->workers[i2]);
                }
                i2++;
            }
            res = (s8)(res + 1);
            if (res == 2) {
                res = 0;
            }
            for (i2 = self->job->team * 12, k2 = 12; k2 > 0; k2--) {
                SpriteWork_WorkerSetPhase(self->workers[i2], res);
                i2++;
            }
            return;
        }
    }
    self->job->unk16--;
    SpriteJob *job3 = self->job;
    if (job3->unk16 == 0) {
        if (job3->unk4 == 0) {
            s16 i4;
            u16 k4;
            for (i4 = job3->team * 12, k4 = 12; k4 > 0; k4--) {
                SpriteWork_WorkerResetSearch(self->workers[i4]);
                i4++;
            }
            self->job->unk16 = 4500;
            return;
        }
        job3->unk4 = 0;
    } else {
        job3->unk4++;
        SpriteJob *job4 = self->job;
        if (job4->unk4 == 7) {
            job4->unk4 = 6;
            return;
        }
        if (job4->maps[job4->unk4] == -1) {
            job4->unk4 = job4->unk4 - 1;
            return;
        }
    }
    g_SpriteWork_WorkerJobWater_0 = 0;
    self->job->unk16 = 4500;
    self->job->slotCounter = 0;
    SpriteJob *job5 = self->job;
    int map;
    s16 i5;
    u16 k5;
    i5 = job5->team * 12;
    job5->workMap = map = job5->maps[job5->unk4];
    for (k5 = 12; k5 > 0; k5--) {
        SpriteWork_WorkerMoveToMap(self->workers[i5], 0, map, &self->job->slotCounter);
        i5++;
    }
}


/* A game clock accessor that is never used (the ROM keeps its vptr store). */
struct DeadClock {
    void *vtable;
    DeadClock() : vtable(vtbl_ClockVar) {}
    ~DeadClock() {}
};

static inline BOOL SW_IsOutside(void *scene) {
    return Map_IsIndoors(FieldScene_GetEntity(scene, 0)->GetMap()) ? FALSE : TRUE;
}

// 0x020d8744
void SpriteWork_Update(SpriteWorkMgr *self, void *scene) {
    DeadClock clock;
    if (SW_IsOutside(scene) && self->job->unk0 != 0) {
        self->job->unk0--;
    }
    SpriteJob *job = self->job;
    if (job->team != -1 && job->active == 1) {
        s16 first = job->team * 12;
        u16 i;
        if (job->count < 40) {
            for (i = 0; i < 84; i++) {
                if (i == first) {
                    i += 11;
                    if (i >= 84) {
                        break;
                    }
                    continue;
                }
                self->workers[i]->vfunc08(scene);
            }
        } else {
            for (i = 0; i < 84; i++) {
                if (i == first) {
                    i += 11;
                    if (i >= 84) {
                        break;
                    }
                    continue;
                }
                SpriteWork_WorkerWalkAtHome(self->workers[i]);
            }
        }
        u16 k;
        for (k = 12; k > 0; k--) {
            SpriteWork_WorkerWork(self->workers[first], scene);
            first++;
        }
        return;
    }
    if (job->count < 40) {
        for (u16 i = 0; i < 84; i++) {
            self->workers[i]->vfunc08(scene);
        }
    } else {
        for (u16 i = 0; i < 84; i++) {
            SpriteWork_WorkerWalkAtHome(self->workers[i]);
        }
    }
}


// 0x020d88fc
void SpriteWork_Draw(SpriteWorkMgr *self, MapObj *map) {
    if (self->unk15C) {
        return;
    }
    for (int i = 0; i < 84; i++) {
        self->workers[i]->vfunc10(map);
    }
}


// 0x020d893c
BOOL SpriteWork_TryTalkTo(SpriteWorkMgr *self, int id) {
    if (self->unk15C) {
        return FALSE;
    }
    if (self->job->team == -1) {
        return FALSE;
    }
    return SpriteWork_WorkerFacePlayer(self->workers[id - 0x53]);
}


// 0x020d8978
void SpriteWork_Pause(SpriteWorkMgr *self) {
    self->unk15C = 1;
}


// 0x020d8984
void SpriteWork_Resume(SpriteWorkMgr *self, void *scene) {
    self->unk15C = 0;
    for (int i = 0; i < 84; i++) {
        self->workers[i]->onMainMap = 0;
        self->workers[i]->onSubMap = 0;
    }
    SpriteWork_LoadGfx(self, scene, 1);
}

// 0x020d89bc
int SpriteWork_RestoreStamina(SpriteWorkMgr *self) {
    self->job->unk0 = 750;
    GameVar_Add(0xbf, 1);
    int v = SpriteWork_SumTeamExperience(self, 5, 1);
    int pct = 0;
    int lv = 0;
    if (v <= 331) {
        pct = 10;
    } else if (v <= 663) {
        pct = 20;
        lv = 1;
    } else if (v <= 995) {
        pct = 30;
        lv = 2;
    } else if (v <= 1327) {
        pct = 40;
        lv = 3;
    } else if (v <= 1659) {
        pct = 50;
        lv = 4;
    } else if (v <= 1991) {
        pct = 60;
        lv = 5;
    } else if (v <= 2323) {
        pct = 70;
        lv = 6;
    } else if (v <= 2655) {
        pct = 80;
        lv = 7;
    } else if (v <= 2987) {
        pct = 90;
        lv = 8;
    } else if (v <= 3315) {
        pct = 100;
        lv = 9;
    }
    s16 max = Stamina_GetMax();
    s16 cur = Stamina_Get() + max * pct / 100;
    if (cur > max) {
        cur = max;
    }
    Stamina_Set(cur);
    GameData *gd = g_GameData;
    s16 f = gd->unkF - pct;
    if (f > 100) {
        f = 100;
    }
    if (f < 0) {
        f = 0;
    }
    gd->unkF = f;
    s16 i;
    s8 k;
    for (i = 60, k = 12; k > 0; k--) {
        SpriteWork_WorkerCheerPlayer(self->workers[i]);
        i++;
    }
    return lv;
}


// 0x020d8b6c
int SpriteWork_CanRestoreStamina(SpriteWorkMgr *self) {
    SpriteJob *job = self->job;
    if (job->team != 5) {
        return FALSE;
    }
    return job->unk0 == 0;
}


// 0x020d8b94
int SpriteWork_CountRescued(SpriteWorkMgr *self) {
    s8 n = 0;
    for (int id = 0x53; id < 0xa7; id++) {
        if (SpriteRecOf(id)->rescued == 1) {
            n++;
        }
    }
    self->job->count = n;
    return self->job->count;
}


// 0x020d8bfc
int SpriteWork_GetStaminaLevel(SpriteWorkMgr *self) {
    int v = SpriteWork_SumTeamExperience(self, 5, 1);
    int lv = 0;
    if (v <= 331) {
    } else if (v <= 663) {
        lv = 1;
    } else if (v <= 995) {
        lv = 2;
    } else if (v <= 1327) {
        lv = 3;
    } else if (v <= 1659) {
        lv = 4;
    } else if (v <= 1991) {
        lv = 5;
    } else if (v <= 2323) {
        lv = 6;
    } else if (v <= 2655) {
        lv = 7;
    } else if (v <= 2987) {
        lv = 8;
    } else if (v <= 3315) {
        lv = 9;
    }
    return lv;
}


// 0x020d8cbc
s16 SpriteWork_SumTeamExperience(SpriteWorkMgr *self, int team, int dbl) {
    s16 sum = 0;
    s16 id = 0;
    switch (team) {
    case 0:
        id = 0x53;
        break;
    case 1:
        id = 0x5f;
        break;
    case 2:
        id = 0x6b;
        break;
    case 3:
        id = 0x77;
        break;
    case 4:
        id = 0x83;
        break;
    case 5:
        id = 0x8f;
        break;
    case 6:
        id = 0x9b;
        break;
    }
    for (s16 i = id; i < (s16)(id + 12); i++) {
        SpriteRec *rec = SpriteRecOf(i);
        if (rec->rescued == 1) {
            sum += rec->value3;
            if (dbl) {
                if (i == 0x53 || i == 0x5f || i == 0x6b || i == 0x77 || i == 0x83 || i == 0x8f || i == 0x9b) {
                    sum += sum;
                }
            }
        }
    }
    return sum;
}

// 0x020d8dc4
s16 SpriteWork_AvgTeamFriendship(SpriteWorkMgr *self, int team) {
    s16 sum = 0;
    s16 id = 0;
    s8 n = 0;
    switch (team) {
    case 0:
        id = 0x53;
        break;
    case 1:
        id = 0x5f;
        break;
    case 2:
        id = 0x6b;
        break;
    case 3:
        id = 0x77;
        break;
    case 4:
        id = 0x83;
        break;
    case 5:
        id = 0x8f;
        break;
    case 6:
        id = 0x9b;
        break;
    }
    s16 end = id + 12;
    for (; id < end; id++) {
        SpriteRec *rec = SpriteRecOf(id);
        if (rec->rescued == 1) {
            sum += rec->value2;
            n++;
        }
    }
    if (n == 0) {
        return 0;
    }
    return sum / n;
}



static inline void SW_All(SpriteWorkMgr *self, int arg, s8 *lim) {
    for (s8 i = 0; i < 84; i++) {
        SpriteWork_WorkerGoHome(self->workers[i], arg, lim);
    }
}
static inline void SW_AllBut(SpriteWorkMgr *self, s16 first, int arg, s8 *lim) {
    for (s8 i = 0; i < 84; i++) {
        if (i == first) {
            i += 11;
            if (i < 84) {
                continue;
            }
            break;
        }
        SpriteWork_WorkerGoHome(self->workers[i], arg, lim);
    }
}
// 0x020d8ec8
void SpriteWork_SendIdleHome(SpriteWorkMgr *self) {
    s8 lim = self->job->count < 40 ? 0x27 : 0x53;
    if (self->job->team == -1 || self->job->active == 0) {
        if (lim == 0x27) {
            SW_All(self, 0, &lim);
        } else {
            SW_All(self, 1, &lim);
        }
        return;
    }
    s16 first = self->job->team * 12;
    if (lim == 0x27) {
        SW_AllBut(self, first, 0, &lim);
    } else {
        SW_AllBut(self, first, 1, &lim);
    }
}

// 0x020d9044
void SpriteWork_RescueSprite(SpriteWorkMgr *self, int id) {
    self->job->count++;
    SpriteWork_WorkerRescue(self->workers[id - 0x53]);
    GameClockObj clock;
    u32 hour = clock->GetTime() / 1500 % 24;
    SpriteJob *job = self->job;
    if (job->team == SpriteRecOf(id)->team && job->active == 1 && hour > 5 && hour < 21) {
        SpriteWork_WorkerJoinJob(self->workers[id - 0x53], job->maps[job->unk4], &job->slotCounter);
    } else {
        SpriteWork_SendIdleHome(self);
    }
}

/* Daily price (medals) of hiring a team: by the team's total value3, minus a discount by the
   average value2. */
static inline s16 SW_TeamPrice(SpriteWorkMgr *self, int team) {
    int v = SpriteWork_SumTeamExperience(self, team, 0);
    s16 price = 0;
    int lv = 0;
    if (v <= 300) {
    } else if (v <= 600) {
        lv = 1;
    } else if (v <= 900) {
        lv = 2;
    } else if (v <= 1200) {
        lv = 3;
    } else if (v <= 1500) {
        lv = 4;
    } else if (v <= 1800) {
        lv = 5;
    } else if (v <= 2100) {
        lv = 6;
    } else if (v <= 2400) {
        lv = 7;
    } else if (v <= 2700) {
        lv = 8;
    } else if (v <= 3060) {
        lv = 9;
    }
    if (team == 0) {
        price = s_SpriteTeamPrice_0[lv];
    }
    if (team == 1) {
        price = s_SpriteTeamPrice_1[lv];
    }
    if (team == 2) {
        price = s_SpriteTeamPrice_2[lv];
    }
    if (team == 3) {
        price = s_SpriteTeamPrice_3[lv];
    }
    if (team == 4) {
        price = s_SpriteTeamPrice_4[lv];
    }
    if (team == 5) {
        price = s_SpriteTeamPrice_5[lv];
    }
    if (team == 6) {
        price = s_SpriteTeamPrice_6[lv];
    }
    int avg = SpriteWork_AvgTeamFriendship(self, team);
    s16 disc;
    if (avg <= 100) {
        disc = 0;
    } else if (avg <= 200) {
        disc = 30;
    } else {
        disc = 60;
    }
    if (disc != 0) {
        price -= price * disc / 100;
    }
    return price;
}

// 0x020d9128
s16 SpriteWork_HireTeam(SpriteWorkMgr *self, int team, int days, int hire) {
    s16 price = SW_TeamPrice(self, team);
    AddMedals(-(price * days));
    if (hire) {
        self->job->team = team;
        self->job->days = days;
        self->job->unk4 = 0;
        self->job->medals = price;
        if (team == 0 || team == 2) {
            self->job->maps[0] = 1;
            self->job->maps[1] = -1;
        }
    } else {
        self->job->nextTeam = team;
        self->job->nextDays = days;
        self->job->nextMedals = price;
        if (team == 0 || team == 2) {
            self->job->nextMaps[0] = 1;
            self->job->nextMaps[1] = -1;
        }
    }
    return price;
}

// 0x020d9354
BOOL SpriteWork_CanCancelHire(SpriteWorkMgr *self) {
    return self->job->days != 1;
}


// 0x020d936c
BOOL SpriteWork_IsHired(SpriteWorkMgr *self) {
    return self->job->days != 0;
}


// 0x020d9384
int SpriteWork_CancelHire(SpriteWorkMgr *self) {
    SpriteJob *job = self->job;
    s16 refund = (job->days - 1) * job->medals;
    if (job->days == 1) {
        refund = 0;
    }
    job->days = 1;
    AddMedals(refund);
    return refund;
}


// 0x020d93c4
BOOL SpriteWork_HasQueuedHire(SpriteWorkMgr *self) {
    return self->job->nextTeam != -1;
}

/* Bit t set when team t has a rescued sprite. */
#define SW_TEAM_BIT(t, bit)                                          \
    for (s16 id = 0x53 + (t) * 12; id < 0x53 + (t) * 12 + 12; id++) { \
        SpriteRec *rec = SpriteRecOf(id);                            \
        if (rec->rescued && rec->team == (t)) {                      \
            mask += (bit);                                           \
            break;                                                   \
        }                                                            \
    }

// 0x020d93e0
u8 SpriteWork_GetTeamMask(SpriteWorkMgr *self) {
    u8 mask = 0;
    SW_TEAM_BIT(0, 1)
    SW_TEAM_BIT(1, 2)
    SW_TEAM_BIT(2, 4)
    SW_TEAM_BIT(3, 8)
    SW_TEAM_BIT(4, 0x10)
    SW_TEAM_BIT(5, 0x20)
    SW_TEAM_BIT(6, 0x40)
    return mask;
}

// 0x020d9644
s16 SpriteWork_GetTeamPrice(SpriteWorkMgr *self, int team) {
    return SW_TeamPrice(self, team);
}

// 0x020d97d0
void SpriteWork_ResetShown(SpriteWorkMgr *self) {
    for (int i = 0; i < 84; i++) {
        SpriteWorker *w = self->workers[i];
        w->onSubMap = 0;
        UiPos_SetShown(&w->x, w->onMainMap);
    }
}

// 0x020d9804
SpriteWorker *SpriteWork_WorkerInit(SpriteWorker *self, int id) {
    Entity_Init(self, id);
    *(void **)self = data_0218b28c;
    return self;
}


// 0x020d9824
SpriteWorker *SpriteWork_WorkerDestroy(SpriteWorker *self) {  // SpriteWorker::~SpriteWorker()
    Entity_DtorBase(self);
    return self;
}


// 0x020d9838
SpriteWorker *SpriteWork_WorkerDelete(SpriteWorker *self) {  // SpriteWorker::~SpriteWorker() (deleting)
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}


// 0x020d9854
void SpriteWork_WorkerReset(SpriteWorker *self) {
    self->stepCounter = 0;
    self->actionTimer = 0;
    self->targetIndex = 0;
    self->targetIndexValid = 0;
    self->unk60 = -1;
    self->unk62 = -1;
    self->onMainMap = 0;
    self->onSubMap = 0;
    self->unk4C = 0;
    self->unk4E = 0;
    self->unk4F = 1;
    SpriteWork_WorkerUpdateLevel(self);
}


// 0x020d9898
void SpriteWork_WorkerRescue(SpriteWorker *self) {
    self->stepCounter = 0;
    self->actionTimer = 0;
    self->targetIndex = 0;
    self->targetIndexValid = 0;
    self->unk60 = -1;
    self->unk62 = -1;
    self->unk4C = 0;
    self->unk4E = 0;
    self->unk4F = 1;
    self->level = 0;
    self->unk1D = 1;
    Entity_SetObjPriority(self, 3);
    Entity_SetAnimSetDir(self, 0, 2);
    Entity_GetPos(self);
    Entity_SetPosFlags(self, (u8)s_SpriteWork_WorkerRescue_0);
    SpriteRec *rec = SpriteRecOf(self->id);
    rec->rescued = 1;
    rec->bit1 = 0;
    rec->bit2 = 0;
    rec->bit3 = 0;
    rec->count5 = 0;
    rec->bit7 = 0;
    rec->value2 = 0;
    rec->value3 = 0;
    rec->unk4 = 0;
    rec->unk6 = 0;
    rec->workState = 0;
    rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
}


// 0x020d99c0
void SpriteWork_WorkerJoinJob(SpriteWorker *self, int map, s8 *slot) {
    SpriteRec *rec = SpriteRecOf(*(volatile int *)&self->id);
    rec->workState = 5;
    Entity_SetMap(self, map);
    SpriteWork_WorkerSetWorkSpot(self, self->GetMap(), *slot);
    Entity_SetPixelX(self, self->GetPixelX());
    Entity_SetPixelY(self, self->GetPixelY());
    if (rec->team == 4) {
        FishSpot_UpdateRodLevel(self->unk40);
        FishSpot_SetArea(self->unk40, rec->unkB);
        FishSpot_ResetTimer(self->unk40);
    }
    *slot += 2;
}



// 0x020d9ab4
void SpriteWork_WorkerLoadGfx(SpriteWorker *self, void *scene, int arg) {
    SpriteRec *rec = SpriteRecOf(self->id);
    if (!rec->rescued) {
        return;
    }
    BOOL entered = FALSE;
    MapObj *m = FieldScene_GetMapConst(scene, arg);
    int mapId = m ? m->id : -1;
    if (arg) {
        self->onMainMap = 0;
        if (mapId == self->GetMap()) {
            self->onMainMap = 1;
            if (!self->onSubMap) {
                entered = TRUE;
            } else {
                SpriteGfx_ReuseCharacter(self->id, &self->cellAnim, 1);
            }
        }
    } else {
        self->onSubMap = 0;
        if (mapId == self->GetMap()) {
            self->onSubMap = 1;
            if (!self->onMainMap) {
                entered = TRUE;
            } else {
                SpriteGfx_ReuseCharacter(self->id, &self->cellAnim, 0);
            }
        }
    }
    if (self->onMainMap || self->onSubMap) {
        UiPos_SetShown(&self->x, 1);
    } else {
        UiPos_SetShown(&self->x, 0);
        return;
    }
    int dir = Entity_GetPosConst(self)->dir;
    if (entered) {
        Entity_LoadCharGfx(self, arg);
        int x = self->GetPixelX();
        int y = self->GetPixelY();
        Entity_SetPixelPos(self, x, y);
        Entity_SetDir(self, 5);
        Entity_SetObjPriority(self, 3);
        self->unk1D = 1;
    }
    if (!self->onMainMap && self->onSubMap == 1) {
        DeadClock clock;
        if (Map_IsIndoors(FieldScene_GetEntity(scene, 0)->GetMap())) {
            Entity_SetAnimSetDir(self, Rand_UpTo(1) ? 5 : 7, dir);
        } else {
            Entity_SetAnimSetDir(self, 0, dir);
        }
    } else {
        Entity_SetAnimSetDir(self, 0, dir);
    }
    if (g_GameData->entityPos[self->id].map == 0x2d) {
        return;
    }
    if (rec->workState == 0) {
        self->unk1D = 0;
        UiPos_SetShown(&self->x, 0);
    }
    if (rec->workState == 0xb) {
        self->unk1D = 0;
        UiPos_SetShown(&self->x, 0);
    }
    if (UiPos_IsShown(&self->x) != 1) {
        return;
    }
    SpriteRec *rec2 = SpriteRecOf(self->id);
    if (rec2 != rec) {
        return;
    }
    if (rec->workState == 0xc) {
        Entity_SetAnimSet(self, 0);
        Entity_SetDir(self, 2);
        self->unk1D = 1;
        self->actionTimer = 0x3c;
        self->stepCounter = 0x10;
        rec2->workState = 5;
        return;
    }
    if (rec->workState >= 0x10) {
        Entity_SetMap(self, ((SpriteJob *)g_GameData->unk5A34)->workMap);
        Entity_SetAnimSet(self, 0);
        self->unk1D = 0;
        UiPos_SetShown(&self->x, 0);
        rec2->workState = 0x12;
    }
}


// 0x020d9e2c
BOOL UiPos_IsShown(s32 *pos) {
    return (((u8 *)pos)[0xe] & 1) ? TRUE : FALSE;
}


// 0x020d9e40
void SpriteWork_WorkerMoveToMap(SpriteWorker *self, int arg, int map, s8 *slot) {
    SpriteRec *rec = SpriteRecOf(self->id);
    if (rec->rescued && rec->workState != 10) {
        self->unk4C = 0;
        self->unk4F = 0;
        self->targetIndex = 0;
        self->targetIndexValid = 0;
        s8 s = *slot;
        SpriteWork_WorkerSetWorkSpot(self, map, s);
        *slot = s + 2;
        rec->workState = 0x10;
        if (arg) {
            Entity_SetMap(self, map);
        }
    }
}


// 0x020d9ee4
void SpriteWork_WorkerNewDay(SpriteWorker *self) {
    self->onMainMap = self->onSubMap = 0;
    SpriteRec *rec = SpriteRecOf(self->id);
    if (!rec->rescued) {
        return;
    }
    self->targetIndex = 0;
    self->targetIndexValid = 0;
    self->unk4C = 0;
    self->unk4E = 0;
    rec->bit2 = 0;
    if (!rec->bit3 && !rec->bit4) {
        if (rec->count5 != 2) {
            rec->count5++;
        }
    } else {
        rec->count5 = 0;
    }
    rec->bit3 = 0;
    rec->bit4 = 0;
    if (rec->count5 == 2) {
        if (Rand_Chance(10) && rec->value2 != 0) {
            rec->value2--;
        }
    }
    SpriteWork_WorkerUpdateLevel(self);
    if (rec->team == 0 || rec->team == 2) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
    }
    rec->unk6 = s_SpriteWork_WorkFrames[rec->team][self->level];
    rec->bit7 = 0;
}


// 0x020da050
void SpriteWork_WorkerStartJob(SpriteWorker *self, int map, s8 *slot) {
    SpriteRec *rec = SpriteRecOf(self->id);
    if (!rec->rescued) {
        return;
    }
    rec->workState = 0;
    Entity_SetMap(self, map);
    SpriteWork_WorkerSetWorkSpot(self, self->GetMap(), *slot);
    Entity_SetPixelX(self, self->GetPixelX());
    Entity_SetPixelY(self, self->GetPixelY());
    if (rec->team == 4) {
        FishSpot_UpdateRodLevel(self->unk40);
        if (rec->unkB >= 9) {
            FishSpot_SetArea(self->unk40, (s16)(rec->unkB / 10));
        } else {
            FishSpot_SetArea(self->unk40, rec->unkB);
        }
        FishSpot_ResetTimer(self->unk40);
    }
    *slot += 2;
}


// 0x020da188
void SpriteWork_WorkerGoHome(SpriteWorker *self, int which, s8 *slot) {
    SpriteRec *rec = SpriteRecOf(self->id);
    if (!rec->rescued) {
        return;
    }
    s8 i = *slot;
    s16 dir;
    u8 x;
    u8 y;
    if (which) {
        x = s_SpriteWork_HomeSpots2[i].x;
        y = s_SpriteWork_HomeSpots2[i].y;
        dir = s_SpriteWork_HomeSpots2[i].dir;
    } else {
        x = s_SpriteWork_HomeSpots[i].x;
        y = s_SpriteWork_HomeSpots[i].y;
        dir = s_SpriteWork_HomeSpots[i].dir;
    }
    Entity_SetPixelPos(self, x, y);
    Entity_SetDir(self, dir);
    Entity_SetMap(self, 0x2d);
    rec->workState = *slot;
    self->actionTimer = 0;
    self->stepCounter = 0;
    *slot -= 1;
}


// 0x020da25c
void SpriteWork_WorkerSetWorkSpot(SpriteWorker *self, s16 map, int slot) {
    SpriteRec *rec = SpriteRecOf(self->id);
    s16 x;
    s16 y;
    s8 v = 0;
    if (rec->team == 4) {
        switch (map) {
        case 2:
            x = s_SpriteFishSpots_Village[slot];
            y = s_SpriteFishSpots_Village[slot + 1];
            v = s_SpriteFishWater_Village[slot >> 1];
            break;
        case 3:
            x = s_SpriteFishSpots_BeachRoad[slot];
            y = s_SpriteFishSpots_BeachRoad[slot + 1];
            v = s_SpriteFishWater_BeachRoad[slot >> 1];
            break;
        case 6:
            x = s_SpriteFishSpots_Lake[slot];
            y = s_SpriteFishSpots_Lake[slot + 1];
            v = s_SpriteFishWater_Lake[slot >> 1];
            break;
        case 7:
            x = s_SpriteFishSpots_MountainPath[slot];
            y = s_SpriteFishSpots_MountainPath[slot + 1];
            v = s_SpriteFishWater_MountainPath[slot >> 1];
            break;
        case 9:
            x = s_SpriteFishSpots_Forest[slot];
            y = s_SpriteFishSpots_Forest[slot + 1];
            v = s_SpriteFishWater_Forest[slot >> 1];
            break;
        case 8:
            x = s_SpriteFishSpots_VestaFarm[slot];
            y = s_SpriteFishSpots_VestaFarm[slot + 1];
            v = s_SpriteFishWater_VestaFarm[slot >> 1];
            break;
        case 4:
            x = s_SpriteFishSpots_Beach[slot];
            y = s_SpriteFishSpots_Beach[slot + 1];
            v = s_SpriteFishWater_Beach[slot >> 1];
            break;
        }
    } else {
        switch (map) {
        case 1:
            x = s_SpriteWorkSpots_Farm[slot];
            y = s_SpriteWorkSpots_Farm[slot + 1];
            break;
        case 2:
            x = s_SpriteWorkSpots_Village[slot];
            y = s_SpriteWorkSpots_Village[slot + 1];
            break;
        case 3:
            x = s_SpriteWorkSpots_BeachRoad[slot];
            y = s_SpriteWorkSpots_BeachRoad[slot + 1];
            break;
        case 6:
            x = s_SpriteWorkSpots_Lake[slot];
            y = s_SpriteWorkSpots_Lake[slot + 1];
            break;
        case 7:
            x = s_SpriteWorkSpots_MountainPath[slot];
            y = s_SpriteWorkSpots_MountainPath[slot + 1];
            break;
        case 9:
            x = s_SpriteWorkSpots_Forest[slot];
            y = s_SpriteWorkSpots_Forest[slot + 1];
            break;
        case 0:
            x = s_SpriteWorkSpots_VillaFront[slot];
            y = s_SpriteWorkSpots_VillaFront[slot + 1];
            break;
        case 4:
            x = s_SpriteWorkSpots_Beach[slot];
            y = s_SpriteWorkSpots_Beach[slot + 1];
            break;
        case 8:
            x = s_SpriteWorkSpots_VestaFarm[slot];
            y = s_SpriteWorkSpots_VestaFarm[slot + 1];
            break;
        }
    }
    EntityPos *pos = Entity_GetPos(self);
    pos->x = x;
    pos->y = y;
    rec->unkB = v;
    self->targetIndex = 0;
    self->targetIndexValid = 0;
}


// 0x020da590
void SpriteWork_WorkerUpdate(SpriteWorker *self) {
    if (g_GameData->entityPos[0].map != 0x2d) {
        return;
    }
    SpriteRec *rec = SpriteRecOf(self->id);
    if (!rec->rescued) {
        return;
    }
    if (self->actionTimer == 0) {
        self->actionTimer = 1;
        self->stepCounter = 0;
        Entity_SetPixelPos(self, s_SpriteWork_HomeSpots[rec->workState].x, s_SpriteWork_HomeSpots[rec->workState].y);
        Entity_SetDir(self, s_SpriteWork_HomeSpots[rec->workState].dir);
        Entity_SetAnimSet(self, 1);
        rec->workState++;
        if (rec->workState == 40) {
            rec->workState = 0;
        }
    }
    if (self->stepCounter < 0x10) {
        switch (Entity_GetPosConst(self)->dir) {
        case 0:
            Entity_SetFineY(self, self->y - 0x100);
            break;
        case 1:
            Entity_SetFineX(self, self->x + 0x100);
            break;
        case 2:
            Entity_SetFineY(self, self->y + 0x100);
            break;
        case 3:
            Entity_SetFineX(self, self->x - 0x100);
            break;
        }
        self->stepCounter++;
    } else {
        self->actionTimer--;
    }
}


// 0x020da700
void SpriteWork_WorkerWalkAtHome(SpriteWorker *self) {
    if (g_GameData->entityPos[0].map != 0x2d) {
        return;
    }
    SpriteRec *rec = SpriteRecOf(self->id);
    if (!rec->rescued) {
        return;
    }
    if (self->actionTimer == 0) {
        self->actionTimer = 1;
        self->stepCounter = 0;
        if (rec->workState < 47) {
            Entity_SetPixelPos(self, s_SpriteWork_HomeSpots2[rec->workState].x, s_SpriteWork_HomeSpots2[rec->workState].y);
            Entity_SetDir(self, s_SpriteWork_HomeSpots2[rec->workState].dir);
        } else {
            /* s_SpriteWork_HomeSpots2[47], addressed from the .rodata start s_SpriteTeamPrice_3 (+0x638) */
            Entity_SetPixelPos(self, ((const SpriteSpot *)((const char *)s_SpriteTeamPrice_3 + 0x638))[47].x,
                          ((const SpriteSpot *)((const char *)s_SpriteTeamPrice_3 + 0x638))[47].y);
            Entity_SetDir(self, 5);
        }
        Entity_SetAnimSet(self, 1);
        rec->workState++;
        if (rec->workState == 84) {
            rec->workState = 0;
        }
    }
    if (self->stepCounter < 0x10) {
        switch (Entity_GetPosConst(self)->dir) {
        case 0:
            Entity_SetFineY(self, self->y - 0x100);
            break;
        case 1:
            Entity_SetFineX(self, self->x + 0x100);
            break;
        case 2:
            Entity_SetFineY(self, self->y + 0x100);
            break;
        case 3:
            Entity_SetFineX(self, self->x - 0x100);
            break;
        }
        self->stepCounter++;
    } else {
        self->actionTimer--;
    }
}

/*
 * Puts a found item into the shipping bin as Item {id, variant, 1}. mwcc copies the constant
 * half of such an initializer from the TU's .rodata (0x021555A0 = data_021554a4 + 0xfc, {0, 1}),
 * written out here.
 */
static inline void SW_ShipFound(void *scene, const FoundItem &got) {
    Item item;
    *(u16 *)&item.variant = *(const u16 *)(data_021554a4 + 0xfc);
    item.id = got.id;
    item.variant = got.variant;
    Shipment_ShipItem(&g_GameData->shipment, item, 0, scene, 1);
}

// 0x020da89c
void SpriteWork_WorkerWork(SpriteWorker *self, void *scene) {
    SpriteRec *rec = SpriteRecOf(self->id);
    if (!rec->rescued || rec->workState == 10) {
        return;
    }
    DeadClock clock;
    if (Map_IsIndoors(FieldScene_GetEntity(scene, 0)->GetMap())) {
        int map = self->GetMap();
        if (map != FieldScene_GetEntity(scene, 0)->GetMap()) {
            return;
        }
    }
    BOOL shown = FALSE;
    int map = self->GetMap();
    int id1 = SW_MapId(scene, 1);
    int id0 = SW_MapId(scene, 0);
    if (map == id1) {
        shown = TRUE;
    }
    if (map == id0) {
        shown = TRUE;
    }
    if (!shown) {
        SpriteWork_WorkerWorkOffscreen(self, scene);
        return;
    }
    MapObj *m = SpriteWork_WorkerGetShownMap(self, scene);
    if (SpriteWork_WorkerArrive(self)) {
        return;
    }
    if (SpriteWork_WorkerLeaveAtNight(self)) {
        return;
    }
    if (SpriteWork_WorkerEnterMap(self, scene)) {
        return;
    }
    if (SpriteWork_WorkerChangeMap(self, scene) || rec->workState != 5) {
        return;
    }
    switch (rec->team) {
    case 0:
        SpriteWork_WorkerJobProducts(self, m, scene);
        return;
    case 1:
        SpriteWork_WorkerJobDebris(self, m, scene);
        return;
    case 2:
        SpriteWork_WorkerJobAnimalCare(self, m, scene);
        return;
    case 3:
        SpriteWork_WorkerJobHarvest(self, m, scene);
        return;
    case 4:
        SpriteWork_WorkerJobFish(self, m, scene);
        return;
    case 5:
        SpriteWork_WorkerJobStaminaIdle(self, m, scene);
        return;
    case 6:
        SpriteWork_WorkerJobWater(self, m, scene);
        return;
    }
}

/* Hour / minute of the game clock: inline calls (plain expressions allocate the registers of
   0x020daaf4 differently). */
static inline int SW_Hour(GameClockObj &t) {
    return t->GetTime() / 1500 % 24;
}
static inline int SW_Minute(GameClockObj &t) {
    return t->GetTime() / 25 % 60;
}

// 0x020daaf4
void SpriteWork_WorkerWorkOffscreen(SpriteWorker *self, void *scene) {
    SpriteRec *rec = SpriteRecOf(self->id);
    if (!rec->rescued) {
        return;
    }
    GameClockObj clock;
    int hour = SW_Hour(clock);
    int minute = SW_Minute(clock);
    if (rec->workState < 5) {
        rec->workState = 5;
    }
    if (hour == 21 && minute == 1) {
        rec->workState = 10;
    }
    if (rec->workState == 0x10 || rec->workState == 0x11 || rec->workState == 0x12) {
        rec->workState = 0xb;
        Entity_SetMap(self, ((SpriteJob *)g_GameData->unk5A34)->workMap);
        Entity_SetPixelX(self, self->GetPixelX());
        Entity_SetPixelY(self, self->GetPixelY());
    } else if (rec->workState == 0xb || rec->workState == 0xc) {
        rec->workState = 5;
    }
    if (rec->workState != 5) {
        return;
    }
    switch (rec->team) {
    case 0:
        SpriteWork_WorkerOffscreenProducts(self, scene);
        return;
    case 1:
        SpriteWork_WorkerOffscreenDebris(self, scene);
        return;
    case 2:
        SpriteWork_WorkerOffscreenAnimalCare(self, scene);
        return;
    case 3:
        SpriteWork_WorkerOffscreenHarvest(self, scene);
        return;
    case 4:
        SpriteWork_WorkerOffscreenFish(self, scene);
        return;
    case 5:
        SpriteWork_WorkerOffscreenStaminaIdle(self, scene);
        return;
    case 6:
        SpriteWork_WorkerOffscreenWater(self, scene);
        return;
    }
}


// 0x020dad20
BOOL SpriteWork_WorkerDoInstantTask(SpriteWorker *self, int arg) {
    SpriteRec *recs = (SpriteRec *)g_GameData->spriteRecs;
    int i = self->id - 0x53;
    if (!recs[i].rescued) {
        return FALSE;
    }
    int job = recs[i].team;
    u16 n = s_SpriteWork_InstantAmount[job][self->level];
    switch (job) {
    case 0:
        return SpriteWork_WorkerInstantProducts(self, n, arg, 1);
    case 1:
        return SpriteWork_WorkerInstantDebris(self, n, arg, 1);
    case 2:
        return SpriteWork_WorkerInstantAnimalCare(self, n, arg, 1);
    case 3:
        return SpriteWork_WorkerInstantHarvest(self, n, arg, 1);
    case 4:
        return SpriteWork_WorkerInstantFish(self, n, arg, 1);
    case 5:
        return SpriteWork_WorkerInstantStaminaIdle(self, n, arg, 1);
    case 6:
        return SpriteWork_WorkerInstantWater(self, n, arg, 1);
    }
    return FALSE;
}


// 0x020dae08
BOOL SpriteWork_WorkerArrive(SpriteWorker *self) {
    SpriteRec *rec = SpriteRecOf(self->id);
    if (rec->workState > 4) {
        return FALSE;
    }
    if (rec->workState == 0) {
        rec->workState = 1;
        return TRUE;
    }
    if (rec->workState == 1) {
        UiPos_SetShown(&self->x, 1);
        Entity_SetAnimSetDir(self, 4, 2);
        rec->workState = 2;
        return TRUE;
    }
    if (rec->workState == 2) {
        if (self->unk24[0x13] == 0) {
            Entity_SetAnimSet(self, 0);
            Entity_SetDir(self, 2);
            self->unk1D = 1;
            self->actionTimer = 0x3c;
            self->stepCounter = 0x10;
            rec->workState = 5;
        }
        return TRUE;
    }
    return FALSE;
}


// 0x020daee0
BOOL SpriteWork_WorkerLeaveAtNight(SpriteWorker *self) {
    SpriteRec *rec = SpriteRecOf(self->id);
    if (rec->workState == 5) {
        GameClockObj clock;
        if (clock->GetTime() / 1500 % 24 == 21) {
            rec->workState = 6;
            return TRUE;
        }
    } else if (rec->workState == 6) {
        Entity_SetAnimSetDir(self, 3, 2);
        rec->workState = 7;
        return TRUE;
    } else if (rec->workState == 7) {
        if (self->unk24[0x13] == 0) {
            self->unk1D = 0;
            Entity_SetAnimSet(self, 4);
            rec->workState = 8;
        }
        return TRUE;
    } else if (rec->workState == 8) {
        if (self->unk24[0x13] == 0) {
            rec->workState = 0xa;
            UiPos_SetShown(&self->x, 0);
        }
        return TRUE;
    }
    return FALSE;
}


// 0x020db01c
BOOL SpriteWork_WorkerEnterMap(SpriteWorker *self, void *scene) {
    SpriteRec *rec = SpriteRecOf(self->id);
    if (rec->workState == 0xb) {
        int map = self->GetMap();
        if (map == SW_MapId(scene, 1)) {
            if (self->onSubMap) {
                SpriteGfx_ReuseCharacter(self->id, &self->cellAnim, 1);
            } else {
                Entity_LoadCharGfx(self, 1);
            }
            self->onMainMap = 1;
        } else if (map == SW_MapId(scene, 0)) {
            if (self->onMainMap) {
                SpriteGfx_ReuseCharacter(self->id, &self->cellAnim, 0);
            } else {
                Entity_LoadCharGfx(self, 0);
            }
            self->onSubMap = 1;
        }
        UiPos_SetShown(&self->x, 1);
        Entity_SetObjPriority(self, 3);
        Entity_SetAnimSet(self, 0);
        Entity_SetAnimSet(self, 4);
        Entity_SetDir(self, 2);
        self->unk1D = 0;
        rec->workState = 0xc;
        return TRUE;
    }
    if (rec->workState == 0xc) {
        if (self->unk24[0x13] == 0) {
            Entity_SetAnimSet(self, 0);
            Entity_SetDir(self, 2);
            self->unk1D = 1;
            self->actionTimer = 0x3c;
            self->stepCounter = 0x10;
            rec->workState = 5;
        }
        return TRUE;
    }
    return FALSE;
}


// 0x020db1c8
BOOL SpriteWork_WorkerChangeMap(SpriteWorker *self, void *scene) {
    SpriteRec *rec = SpriteRecOf(SpriteWorker_VId(self));
    if (rec->workState == 0x10) {
        Entity_SetAnimSetDir(self, 3, 2);
        rec->workState = 0x11;
        return TRUE;
    }
    if (rec->workState == 0x11) {
        if (self->unk24[0x13] == 0) {
            self->unk1D = 0;
            Entity_SetAnimSet(self, 4);
            rec->workState = 0x12;
        }
        return TRUE;
    }
    if (rec->workState == 0x12) {
        if (self->unk24[0x13] == 0) {
            rec->workState = 0xb;
            Entity_SetMap(self, ((SpriteJob *)g_GameData->unk5A34)->workMap);
            SpriteWork_WorkerReloadGfx(self, scene);
            Entity_SetPixelX(self, self->GetPixelX());
            Entity_SetPixelY(self, self->GetPixelY());
            UiPos_SetShown(&self->x, 0);
        }
        return TRUE;
    }
    return FALSE;
}


// 0x020db2f8
void SpriteWork_WorkerAnimate(SpriteWorker *self, void *scene) {
    SpriteRec *rec = SpriteRecOf(self->id);
    if (!rec->rescued) {
        return;
    }
    BOOL shown = FALSE;
    if (self->GetMap() == SW_MapId(scene, 1)) {
        shown = TRUE;
    }
    if (self->GetMap() == SW_MapId(scene, 0)) {
        shown = TRUE;
    }
    UiPos_SetShown(&self->x, shown);
    if (!shown) {
        return;
    }
    if (self->GetMap() != 0x2d) {
        if (rec->workState <= 1) {
            UiPos_SetShown(&self->x, 0);
            return;
        }
        if (rec->workState == 0xa) {
            UiPos_SetShown(&self->x, 0);
            return;
        }
        if (rec->workState == 0xb) {
            UiPos_SetShown(&self->x, 0);
            return;
        }
    }
    Entity_Animate(self, 0);
}


// 0x020db448
void SpriteWork_WorkerDraw(SpriteWorker *self, MapObj *map) {
    if (!SpriteRecOf(self->id)->rescued) {
        return;
    }
    Entity_Draw(self, map, MapSprite_GetBaseY(&self->x), 3);
}


// 0x020db4a4
void SpriteWork_WorkerResolveCollision(SpriteWorker *self, MapObj *map, int *px, int *py) {
    if (*px == self->x && *py == self->y) {
        return;
    }
    int x = *px >> 8;
    int y = *py >> 8;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        y -= 8;
        break;
    case 1:
        x += 7;
        break;
    case 2:
        y += 6;
        break;
    case 3:
        x -= 7;
        break;
    }
    u32 tx = x >> 3;
    u32 ty = y >> 3;
    int t;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
    case 2:
        t = (x - 7) >> 3;
        if ((u8)(Map_GetAttrNoBlock3x(map, t, ty) & 3)) {
            *px += 0x100;
            if (*px > ((t + 1) * 8 + 7) << 8) {
                *px = ((t + 1) * 8 + 7) << 8;
            }
        }
        t = (x + 7) >> 3;
        if ((u8)(Map_GetAttrNoBlock3x(map, t, ty) & 3)) {
            *px -= 0x100;
            if (*px < (t * 8 - 8) << 8) {
                *px = (t * 8 - 8) << 8;
            }
        }
        break;
    case 1:
    case 3:
        t = (y - 8) >> 3;
        if ((u8)(Map_GetAttrNoBlock3x(map, tx, t) & 3)) {
            *py += 0x100;
            if (*py > ((t + 1) * 8 + 8) << 8) {
                *py = ((t + 1) * 8 + 8) << 8;
            }
        }
        t = (y + 6) >> 3;
        if ((u8)(Map_GetAttrNoBlock3x(map, tx, t) & 3)) {
            *py -= 0x100;
            if (*py < (t * 8 - 7) << 8) {
                *py = (t * 8 - 7) << 8;
            }
        }
        break;
    }
    u8 a = Map_GetAttrNoBlock3x(map, tx, ty);
    if (!(a & 3) && (a & 0xf0) != 0x60 && (a & 0xf0) != 0x10) {
        return;
    }
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        *py = ((ty + 1) * 8 + 8) << 8;
        return;
    case 1:
        *px = (tx * 8 - 8) << 8;
        return;
    case 2:
        *py = (ty * 8 - 7) << 8;
        return;
    case 3:
        *px = ((tx + 1) * 8 + 7) << 8;
        return;
    }
}


// 0x020db718
BOOL SpriteWork_WorkerFacePlayer(SpriteWorker *self) {
    if (self->GetMap() != 0x2d && SpriteRecOf(self->id)->workState != 5) {
        return FALSE;
    }
    Entity_SetAnimSetDir(self, 0, (g_GameData->entityPos[0].dir + 2) & 3);
    self->stepCounter = 0x10;
    self->actionTimer = 0x3c;
    return TRUE;
}


// 0x020db7ac
MapObj *SpriteWork_WorkerGetShownMap(SpriteWorker *self, void *scene) {
    int map = self->GetMap();
    if (map == SW_MapId(scene, 1)) {
        return FieldScene_GetMap(scene, 1);
    }
    if (map != SW_MapId(scene, 0)) {
        return NULL;
    }
    return FieldScene_GetMap(scene, 0);
}


// 0x020db82c
void SpriteWork_WorkerSetPhase(SpriteWorker *self, int arg) {
    self->unk4E = arg;
    self->unk4C = 0;
    if (arg == 1) {
        Entity_GetPos(self)->map = 1;
    }
}


// 0x020db854
int SpriteWork_WorkerGetPhase(SpriteWorker *self) {
    return !SpriteRecOf(SpriteWorker_VId(self))->rescued ? -1 : self->unk4E;
}


// 0x020db88c
void SpriteWork_WorkerUpdateLevel(SpriteWorker *self) {
    u8 v = SpriteRecOf(self->id)->value3;
    if (v <= 50) {
        self->level = 0;
    } else if (v <= 100) {
        self->level = 1;
    } else if (v <= 150) {
        self->level = 2;
    } else if (v <= 200) {
        self->level = 3;
    } else {
        self->level = 4;
    }
}


// 0x020db8f8
void SpriteWork_WorkerCheerPlayer(SpriteWorker *self) {
    SpriteRec *recs = (SpriteRec *)g_GameData->spriteRecs;
    int i = self->id - 0x53;
    if (!recs[i].rescued) {
        return;
    }
    int dx = g_GameData->entityPos[0].x - self->GetPixelX();
    int dy = g_GameData->entityPos[0].y - self->GetPixelY();
    int dir;
    if (labs(dx) > labs(dy)) {
        dir = dx > 0 ? 1 : 3;
    } else {
        dir = dy > 0 ? 2 : 0;
    }
    Entity_SetDir(self, dir);
    recs[i].bit2 = 1;
    Entity_SetAnimSet(self, 3);
    self->actionTimer = 3;
    self->stepCounter = 0x10;
    SpriteWork_WorkerGainExperience(self);
}


// 0x020dba0c
void SpriteWork_WorkerGainExperience(SpriteWorker *self) {
    SpriteRec *rec = SpriteRecOf(self->id);
    int chance = 0;
    int lv;
    if (rec->value2 <= 50) {
        lv = 0;
    } else if (rec->value2 <= 100) {
        lv = 1;
    } else if (rec->value2 <= 150) {
        lv = 2;
    } else if (rec->value2 <= 200) {
        lv = 3;
    } else {
        lv = 4;
    }
    switch (rec->team) {
    case 0:
        chance = s_Txt_SpriteWork_WorkerGainExperience_0[lv];
        break;
    case 1:
        chance = s_SpriteWork_ExperienceChance_Team1[lv];
        break;
    case 2:
        chance = s_SpriteWork_ExperienceChance_Team2[lv];
        break;
    case 3:
        chance = s_SpriteWork_ExperienceChance_Team3[lv];
        break;
    case 4:
        chance = s_SpriteWork_ExperienceChance_Team4[lv];
        break;
    case 5:
        chance = s_SpriteWork_ExperienceChance_Team5[lv];
        break;
    case 6:
        chance = s_SpriteWork_ExperienceChance_Team6[lv];
        break;
    }
    if (Rand_Chance(chance) && rec->value3 != 0xff) {
        rec->value3++;
        SpriteWork_WorkerUpdateLevel(self);
    }
}


// 0x020dbb30
int SpriteWork_WorkerIsDone(SpriteWorker *self) {
    return !SpriteRecOf(self->id)->rescued ? 1 : self->unk4C;
}


// 0x020dbb68
void SpriteWork_WorkerResetSearch(SpriteWorker *self) {
    self->targetIndex = 0;
    self->targetIndexValid = 0;
}


// 0x020dbb78
void SpriteWork_WorkerTickWorkTime(SpriteWorker *self) {
    SpriteRec *rec = SpriteRecOf(self->id);
    BOOL expired = FALSE;
    if (!rec->bit7) {
        if (rec->unk6 == 0) {
            expired = TRUE;
        } else {
            rec->unk6--;
        }
    } else {
        if (rec->unk4 == 0) {
            expired = TRUE;
        } else {
            rec->unk4--;
        }
    }
    if (rec->team == 0) {
        GameClockObj clock;
        if (clock->GetTime() / 25 % 60 == 30) {
            self->unk4C = 0;
            FarmAnimal_ListResetSearch(self->farmAnimals);
        }
    }
    if (!expired) {
        return;
    }
    if (self->unk4C) {
        rec->bit7 = 1;
        rec->unk4 = s_SpriteWork_RestFrames[rec->team][self->level];
        return;
    }
    if (Rand_Chance(s_SpriteWork_TiredChance[self->level])) {
        rec->bit7 = 1;
        rec->unk4 = s_SpriteWork_RestFrames[rec->team][self->level];
    } else {
        rec->bit7 = 0;
        rec->unk6 = s_SpriteWork_WorkFrames[rec->team][self->level];
    }
}


// 0x020dbd28
void SpriteWork_WorkerIdle(SpriteWorker *self) {
    int i;
    self->actionTimer = Rand_UpTo(0xb4) + 0x3c;
    Entity_SetDir(self, Rand_UpTo(3));
    switch ((u16)self->animSet) {
    case 0:
        i = 0;
        break;
    case 1:
        i = 1;
        break;
    case 5:
        i = 2;
        break;
    case 7:
        i = 3;
        break;
    default:
        Entity_SetAnimSet(self, 0);
        i = 0;
        break;
    }
    if (Rand_Chance(s_SpriteWork_IdleChances[i])) {
        Entity_SetAnimSet(self, s_SpriteWork_IdleAnims[Rand_UpTo(9)]);
    }
}

/* Ships `num` of item `id` (the Item is a depth-1 local below the by-value ShipItem copy). */
inline void SW_ShipItem3(GameData *gd, void *scene, int id, int variant, int num) {
    Item item;
    item.id = id;
    item.variant = variant;
    item.unk3 = num;
    Shipment_ShipItem(&gd->shipment, item, 0, scene, 1);
}
/* Position record of entity i through a twice-assigned pointer: keeps (gd + 0xFDC) + i * 8 unfolded. */
inline EntityPos *SW_PosOf(int i) {
    EntityPos *p = g_GameData->entityPos;
    p += i;
    return p;
}
// 0x020dbdf8
void SpriteWork_WorkerJobProducts(SpriteWorker *self, MapObj *m, void *scene) {
    if (self->unk4E != 0) {
        SpriteWork_WorkerJobHarvest(self, m, scene);
        return;
    }
    SpriteRec *rec = SpriteRecOf(SpriteWorker_VId(self));
    int x = self->x;
    int y = self->y;
    SpriteWork_WorkerTickWorkTime(self);
    if (self->actionTimer == 0) {
        self->actionTimer = s_SpriteWork_PauseFrames[self->level] + Rand_UpTo(30);
        self->stepCounter = 0;
        if (rec->bit7 == 1) {
            SpriteWork_WorkerIdle(self);
        } else {
            self->unk60 = FarmAnimal_ListFindHarvest(self->farmAnimals, self->unk60, &self->unk62);
            int a = self->unk60;
            if (a != -1) {
                if (self->unk62 == self->GetMap()) {
                    int i = self->unk60;
                    GameData *gd = g_GameData;
                    AnimalRec *ar = &gd->animals[i - 0x37];
                    switch (gd->animals[a - 0x37].kind) {
                    case 1:
                    case 2: {
                        EntityPos *pos = gd->entityPos;
                        EntityPos *e = pos;
                        e += i;
                        self->targetX = pos[i].x << 8;
                        self->targetY = e->y << 8;
                        break;
                    }
                    case 3:
                    case 4:
                        self->targetX = *(s16 *)((u8 *)ar + 0x14) << 8;
                        self->targetY = *(s16 *)((u8 *)ar + 0x16) << 8;
                        break;
                    }
                } else if (self->unk62 == 1) {
                    Barn_GetInsidePos(self->GetMap(), &self->targetX, &self->targetY);
                } else if (self->GetMap() != 1) {
                    Barn_GetInsidePos(self->GetMap(), &self->targetX, &self->targetY);
                } else {
                    Barn_GetDoorPos(self->unk62, &self->targetX, &self->targetY);
                }
                u8 dir = Entity_GetPosConst(self)->dir;
                Map_ChooseStepDirNoBlock3x(m, x, y, self->targetX, self->targetY, &dir, 3, 0x60, 0x10);
                Entity_SetAnimSetDir(self, 1, dir);
            } else {
                self->unk62 = Barn_FindEmptyTrough(self->unk62, &self->targetX, &self->targetY, &self->targetFound);
                if (self->unk62 != -1) {
                    if (self->unk62 != self->GetMap()) {
                        if (self->GetMap() == 1) {
                            Barn_GetDoorPos(self->unk62, &self->targetX, &self->targetY);
                        } else {
                            Barn_GetInsidePos(self->unk62, &self->targetX, &self->targetY);
                        }
                    }
                    u8 dir2 = Entity_GetPosConst(self)->dir;
                    Map_ChooseStepDirNoBlock3x(m, x, y, self->targetX, self->targetY, &dir2, 3, 0x60, 0x10);
                    Entity_SetAnimSetDir(self, 1, dir2);
                } else if (self->GetMap() == 1) {
                    self->actionTimer = Rand_UpTo(0xb4) + 0x3c;
                    Entity_SetAnimSet(self, s_SpriteWork_IdleAnims[Rand_UpTo(9)]);
                    Entity_SetDir(self, Rand_UpTo(3));
                    self->unk4C = 1;
                    rec->unk6 = 0;
                    rec->unk4 = 0;
                } else {
                    self->unk62 = 1;
                    Barn_GetInsidePos(self->GetMap(), &self->targetX, &self->targetY);
                    u8 dir3 = Entity_GetPosConst(self)->dir;
                    Map_ChooseStepDirNoBlock3x(m, x, y, self->targetX, self->targetY, &dir3, 3, 0x60, 0x10);
                    Entity_SetAnimSetDir(self, 1, dir3);
                }
            }
        }
    }
    int speed;
    int steps;
    if (rec->bit7) {
        speed = 0x100;
        steps = 0x10;
    } else {
        speed = s_SpriteWork_WalkSpeed[self->level] << 8;
        steps = s_SpriteWork_WalkSteps[self->level];
    }
    if (self->stepCounter < steps) {
        if (self->animSet == 1) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= speed;
                break;
            case 1:
                x += speed;
                break;
            case 2:
                y += speed;
                break;
            case 3:
                x -= speed;
                break;
            }
        }
        SpriteWork_WorkerResolveCollision(self, m, &x, &y);
        if (!rec->bit7) {
            if (self->unk60 != -1) {
                if (self->unk62 == self->GetMap()) {
                    if (x <= self->targetX + 0xc00 && x >= self->targetX - 0xc00 && y <= self->targetY + 0xc00 &&
                        y >= self->targetY - 0xc00) {
                        s8 size;
                        s8 variant;
                        int s0;
                        if (self->id == 0x53) {
                            s0 = ((const u8 *)s_SpriteWork_WoolPlacesBest)[self->level];
                        } else {
                            s0 = ((const u8 *)s_SpriteWork_WoolPlaces)[self->level];
                        }
                        size = s0;
                        int size0 = size;
                        if (FarmAnimal_ListHarvest(self->farmAnimals, scene, self->unk60, 1, &size, &variant)) {
                            int itemId;
                            int num;
                            GameData *gd = g_GameData;
                            AnimalRec *ar = &gd->animals[self->unk60 - 0x37];
                            switch (ar->kind) {
                            case 1: {
                                int lvl;
                                if (self->id == 0x53) {
                                    lvl = ((const u8 *)s_SpriteWork_MilkSizeBest)[self->level];
                                } else {
                                    lvl = ((const u8 *)s_SpriteWork_MilkSize)[self->level];
                                }
                                if (lvl == 1) {
                                    itemId = 0x16f;
                                } else if (lvl == 2) {
                                    itemId = 0x170;
                                } else if (lvl == 3) {
                                    itemId = 0x171;
                                }
                                num = 1;
                                break;
                            }
                            case 2:
                                if (size == 0) {
                                    if (size0 == 1) {
                                        itemId = 0x2e;
                                    } else if (size0 == 3) {
                                        itemId = 0x2f;
                                    } else if (size0 == 5) {
                                        itemId = 0x30;
                                    }
                                    num = 1;
                                } else {
                                    switch (size0) {
                                    case 5:
                                        if (size == 4) {
                                            itemId = 0x2e;
                                            num = 1;
                                        } else if (size == 3) {
                                            itemId = 0x2e;
                                            num = 2;
                                        } else if (size == 2) {
                                            itemId = 0x2f;
                                            num = 1;
                                        } else if (size == 1) {
                                            itemId = 0x2f;
                                            num = 2;
                                        }
                                        break;
                                    case 3:
                                        if (size == 2) {
                                            itemId = 0x2e;
                                            num = 1;
                                        } else if (size == 1) {
                                            itemId = 0x2e;
                                            num = 2;
                                        }
                                        break;
                                    }
                                }
                                break;
                            case 3:
                                int v = ar->unk0_21;
                                if (v >= 800) {
                                    itemId = 0x174;
                                } else if (v >= 400) {
                                    itemId = 0x173;
                                } else {
                                    itemId = 0x172;
                                }
                                num = 1;
                                break;
                            case 4:
                                int v4 = ar->unk0_21;
                                if (v4 >= 800) {
                                    itemId = 0x178;
                                } else if (v4 >= 400) {
                                    itemId = 0x177;
                                } else {
                                    itemId = 0x176;
                                }
                                num = 1;
                                break;
                            }
                            SW_ShipItem3(gd, scene, itemId, variant, num);
                            SpriteWork_WorkerGainExperience(self);
                            rec->bit2 = 1;
                            Entity_SetAnimSet(self, 3);
                            self->stepCounter = 0x10;
                            self->actionTimer = 0x3c;
                            x = self->x;
                            y = self->y;
                            StateMachine_Post(self->sm, 0x14);
                        }
                    }
                } else if (x <= self->targetX + 0xc00 && x >= self->targetX - 0xc00 && y <= self->targetY + 0x200 &&
                           y >= self->targetY - 0x200) {
                    if (self->GetMap() == 1) {
                        if (Entity_GetPosConst(self)->dir == 0) {
                            int i = *(volatile s16 *)&self->unk60;
                            Entity_SetMap(self, g_GameData->entityPos[i].map);
                            Barn_GetInsidePos(self->GetMap(), &x, &y);
                            Entity_SetFineY(self, self->y - 0x800);
                            SpriteWork_WorkerReloadGfx(self, scene);
                        }
                    } else {
                        Barn_GetDoorPos(self->GetMap(), &x, &y);
                        Entity_SetMap(self, 1);
                        SpriteWork_WorkerReloadGfx(self, scene);
                    }
                }
            } else {
                int t = self->unk62;
                if ((t != -1 && t >= 0x41 && t < 0x48) || (t == 1 && self->GetMap() != 1)) {
                    if (self->unk62 == self->GetMap()) {
                        if (x <= self->targetX + 0x800 && x >= self->targetX - 0x800 && y <= self->targetY + 0x800 &&
                            y >= self->targetY - 0x800) {
                            u8 fdir;
                            self->GetMap();
                            if (Barn_FillTrough((s16)self->GetMap(), (s16)self->targetFound, &fdir)) {
                                SpriteWork_WorkerGainExperience(self);
                                rec->bit2 = 1;
                                Entity_SetAnimSet(self, 3);
                                Entity_SetDir(self, (s8)fdir);
                                self->actionTimer = 0x3c;
                                self->stepCounter = 0x10;
                                Barn_DrawInterior(m);
                            }
                        }
                    } else if (x <= self->targetX + 0xc00 && x >= self->targetX - 0xc00 && y <= self->targetY + 0x200 &&
                               y >= self->targetY - 0x200) {
                        if (self->GetMap() == 1) {
                            if (Entity_GetPosConst(self)->dir == 0) {
                                Entity_SetMap(self, self->unk62);
                                Barn_GetInsidePos(self->GetMap(), &x, &y);
                                self->y -= 0x800;
                                SpriteWork_WorkerReloadGfx(self, scene);
                            }
                        } else {
                            Barn_GetDoorPos(self->GetMap(), &x, &y);
                            Entity_SetMap(self, 1);
                            SpriteWork_WorkerReloadGfx(self, scene);
                        }
                    }
                }
            }
        }
        self->stepCounter++;
    } else {
        self->actionTimer--;
    }
    Entity_SetFinePos(self, x, y);
}


// 0x020dca04
void SpriteWork_WorkerJobDebris(SpriteWorker *self, MapObj *m, void *scene) {
    SpriteRec *rec = SpriteRecOf(SpriteWorker_VId(self));
    int x = self->x;
    int y = self->y;
    int tx;
    int ty;
    int dir2;
    u8 dir;
    u8 flag;
    SpriteWork_WorkerTickWorkTime(self);
    if (self->actionTimer == 0) {
        self->actionTimer = s_SpriteWork_PauseFrames[self->level] + Rand_UpTo(30);
        self->stepCounter = 0;
        if (rec->bit7 == 1) {
            SpriteWork_WorkerIdle(self);
        } else {
            if (self->targetIndexValid == 0) {
                self->targetIndex = g_SpriteWork_WorkerJobWater_0;
                self->targetFound = Field_FindDebris(self->GetMap(), &tx, &ty, &self->targetIndex);
                g_SpriteWork_WorkerJobWater_0 = self->targetIndex + 1;
                self->targetIndexValid = 1;
            } else {
                int prev = self->targetIndex;
                self->targetFound = Field_FindDebris(self->GetMap(), &tx, &ty, &self->targetIndex);
                if (prev != self->targetIndex) {
                    self->targetIndexValid = 0;
                    return;
                }
            }
            if (self->targetFound != 0) {
                if (self->animSet == 3) {
                    Entity_SetAnimSet(self, 0);
                    return;
                }
                Entity_SetAnimSet(self, 1);
                self->targetX = tx << 12;
                self->targetY = ty << 12;
                dir = Entity_GetPosConst(self)->dir;
                int off = self->targetFound == 1 ? 0x800 : 0x1000;
                Map_ChooseStepDirNoBlock3x(m, x, y, self->targetX + off, self->targetY + off, &dir, 3, 0x60, 0x10);
                Entity_SetDir(self, dir);
            } else {
                self->actionTimer = Rand_UpTo(0xb4) + 0x3c;
                Entity_SetAnimSet(self, s_SpriteWork_IdleAnims[Rand_UpTo(9)]);
                Entity_SetDir(self, Rand_UpTo(3));
                self->unk4C = 1;
                rec->unk6 = 0;
                rec->unk4 = 0;
            }
        }
    }
    int speed;
    int steps;
    if (rec->bit7) {
        speed = 0x100;
        steps = 0x10;
    } else {
        speed = s_SpriteWork_WalkSpeed[self->level] << 8;
        steps = s_SpriteWork_WalkSteps[self->level];
    }
    if (self->stepCounter < steps) {
        if (self->animSet == 1) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= speed;
                break;
            case 1:
                x += speed;
                break;
            case 2:
                y += speed;
                break;
            case 3:
                x -= speed;
                break;
            }
            SpriteWork_WorkerResolveCollision(self, m, &x, &y);
            if (!rec->bit7 && self->targetFound != 0) {
                int nearX;
                int far;
                int nearY;
                far = 0;
                nearX = 0;
                nearY = 0;
                if (self->targetFound == 1) {
                    far = 0x1800;
                    nearX = 0x800;
                    nearY = 0x700;
                } else if (self->targetFound == 4) {
                    far = 0x2800;
                    nearX = 0x800;
                    nearY = 0x700;
                }
                dir2 = Entity_GetPosConst(self)->dir;
                int n;
                if (x > self->targetX + far || x < self->targetX - nearX || y > self->targetY + far ||
                    y < self->targetY - nearY) {
                    n = (s16)Field_ClearDebrisNear(self->GetMap(), x, y, &dir2, &flag);
                } else {
                    int sy = self->targetY >> 12;
                    int sx = self->targetX >> 12;
                    n = (s16)Field_ClearDebris(self->GetMap(), sx, sy, &flag);
                }
                if (n != 0) {
                    if (self->id == 0x5f) {
                        n *= s_SpriteWork_DebrisItemsBest[self->level];
                    } else {
                        n *= s_SpriteWork_DebrisItems[self->level];
                    }
                    if (flag) {
                        Building_SetStock(0, Building_GetStock(0) + n);
                    } else {
                        Building_SetStock(1, Building_GetStock(1) + n);
                    }
                    SpriteWork_WorkerGainExperience(self);
                    rec->bit2 = 1;
                    Entity_SetAnimSet(self, 3);
                    Entity_SetDir(self, dir2);
                    self->stepCounter = 0x10;
                    self->actionTimer = 0x78;
                    StateMachine_Post(self->sm, 0x12);
                }
            }
        }
        self->stepCounter++;
    } else {
        self->actionTimer--;
    }
    Entity_SetFinePos(self, x, y);
}

// 0x020dcf58
void SpriteWork_WorkerJobAnimalCare(SpriteWorker *self, MapObj *m, void *scene) {
    if (self->unk4E != 0) {
        SpriteWork_WorkerJobWater(self, m, scene);
        return;
    }
    SpriteRec *rec = SpriteRecOf(SpriteWorker_VId(self));
    int x = self->x;
    int y = self->y;
    SpriteWork_WorkerTickWorkTime(self);
    if (self->actionTimer == 0) {
        self->actionTimer = s_SpriteWork_PauseFrames[self->level] + Rand_UpTo(30);
        self->stepCounter = 0;
        if (rec->bit7 == 1) {
            SpriteWork_WorkerIdle(self);
        } else {
            self->unk60 = FarmAnimal_ListFindNeedingCare(self->farmAnimals, self->unk60, &self->targetFound);
            int a = self->unk60;
            if (a != -1) {
                if (self->GetMap() == SW_PosOf(a)->map) {
                    self->unk62 = self->GetMap();
                    self->targetX = g_GameData->entityPos[a].x << 8;
                    self->targetY = g_GameData->entityPos[a].y << 8;
                } else {
                    self->unk62 = SW_PosOf(a)->map;
                    if (self->unk62 == 1) {
                        Barn_GetInsidePos(self->GetMap(), &self->targetX, &self->targetY);
                    } else if (self->GetMap() != 1) {
                        Barn_GetInsidePos(self->GetMap(), &self->targetX, &self->targetY);
                    } else {
                        Barn_GetDoorPos(self->unk62, &self->targetX, &self->targetY);
                    }
                }
                u8 dir = Entity_GetPosConst(self)->dir;
                Map_ChooseStepDirNoBlock3x(m, x, y, self->targetX, self->targetY, &dir, 3, 0x60, 0x10);
                Entity_SetDir(self, dir);
                Entity_SetAnimSet(self, 1);
            } else if (self->GetMap() == 1) {
                self->unk4C = 1;
                rec->unk6 = 0;
                rec->unk4 = 0;
                self->actionTimer = Rand_UpTo(0xb4) + 0x3c;
                Entity_SetAnimSet(self, s_SpriteWork_IdleAnims[Rand_UpTo(9)]);
                Entity_SetDir(self, Rand_UpTo(3));
            } else {
                self->unk62 = 1;
                self->unk60 = -1;
                Barn_GetInsidePos(self->GetMap(), &self->targetX, &self->targetY);
                u8 dir2 = Entity_GetPosConst(self)->dir;
                Map_ChooseStepDirNoBlock3x(m, x, y, self->targetX, self->targetY, &dir2, 3, 0x60, 0x10);
                Entity_SetDir(self, dir2);
                Entity_SetAnimSet(self, 1);
            }
        }
    }
    int speed;
    int steps;
    if (rec->bit7) {
        speed = 0x100;
        steps = 0x10;
    } else {
        speed = s_SpriteWork_WalkSpeed[self->level] << 8;
        steps = s_SpriteWork_WalkSteps[self->level];
    }
    if (self->stepCounter < steps) {
        if (self->animSet == 1) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= speed;
                break;
            case 1:
                x += speed;
                break;
            case 2:
                y += speed;
                break;
            case 3:
                x -= speed;
                break;
            }
        }
        SpriteWork_WorkerResolveCollision(self, m, &x, &y);
        if (!rec->bit7) {
            if (self->unk60 != -1) {
                int cur = self->GetMap();
                if (cur == g_GameData->entityPos[self->unk60].map) {
                    self->targetX = g_GameData->entityPos[self->unk60].x << 8;
                    int i = *(volatile s16 *)&self->unk60;
                    self->targetY = g_GameData->entityPos[i].y << 8;
                    if (x <= self->targetX + 0xc00 && x >= self->targetX - 0xc00 && y <= self->targetY + 0xc00 &&
                        y >= self->targetY - 0xc00 && FarmAnimal_ListGiveCare(self->farmAnimals, self->unk60, self->targetFound)) {
                        int amount = 0;
                        if (self->targetFound == 1) {
                            if (self->id == 0x6b) {
                                amount = ((const u8 *)s_SpriteWork_AnimalCare1Best)[self->level];
                            } else {
                                amount = ((const u8 *)s_SpriteWork_AnimalCare1)[self->level];
                            }
                        } else if (self->targetFound == 2) {
                            if (self->id == 0x6b) {
                                amount = ((const u8 *)s_SpriteWork_AnimalCare2Best)[self->level];
                            } else {
                                amount = ((const u8 *)s_SpriteWork_AnimalCare2)[self->level];
                            }
                            GameVar_Add(0xb6, 1);
                        } else if (self->targetFound == 3) {
                            if (self->id == 0x6b) {
                                amount = ((const u8 *)s_SpriteWork_AnimalCare3Best)[self->level];
                            } else {
                                amount = ((const u8 *)s_SpriteWork_AnimalCare3)[self->level];
                            }
                            GameVar_Add(0xb4, 1);
                        }
                        AnimalObj obj;
                        AnimalRef_Init(&obj, self->unk60);
                        obj.Data()->vfunc28(amount + obj.Data()->vfunc24());
                        obj.Data()->vfunc24();
                        AnimalRef_Destroy(&obj);
                        StateMachine_Post(self->sm, 0x11);
                        SpriteWork_WorkerGainExperience(self);
                        rec->bit2 = 1;
                        Entity_SetAnimSet(self, 3);
                        self->stepCounter = 0x10;
                        self->actionTimer = 0x3c;
                        x = self->x;
                        y = self->y;
                    }
                } else {
                    self->unk62 = g_GameData->entityPos[self->unk60].map;
                    if (self->unk62 == 1) {
                        Barn_GetInsidePos(self->GetMap(), &self->targetX, &self->targetY);
                    } else {
                        Barn_GetDoorPos(self->unk62, &self->targetX, &self->targetY);
                    }
                    if (x <= self->targetX + 0xc00 && x >= self->targetX - 0xc00 && y <= self->targetY + 0x200 &&
                        y >= self->targetY - 0x200) {
                        if (self->GetMap() == 1) {
                            if (Entity_GetPosConst(self)->dir == 0) {
                                int i = *(volatile s16 *)&self->unk60;
                                Entity_SetMap(self, g_GameData->entityPos[i].map);
                                Barn_GetInsidePos(self->GetMap(), &x, &y);
                                Entity_SetFineX(self, self->y - 0x800);
                                SpriteWork_WorkerReloadGfx(self, scene);
                            }
                        } else {
                            Barn_GetDoorPos(self->GetMap(), &x, &y);
                            Entity_SetMap(self, 1);
                            SpriteWork_WorkerReloadGfx(self, scene);
                        }
                    }
                }
            } else if (self->GetMap() != 1) {
                Barn_GetInsidePos(self->GetMap(), &self->targetX, &self->targetY);
                if (x <= self->targetX + 0xc00 && x >= self->targetX - 0xc00 && y <= self->targetY + 0x200 &&
                    y >= self->targetY - 0x200) {
                    Barn_GetDoorPos(self->GetMap(), &x, &y);
                    Entity_SetMap(self, 1);
                    SpriteWork_WorkerReloadGfx(self, scene);
                }
            }
        }
        self->stepCounter++;
    } else {
        self->actionTimer--;
    }
    Entity_SetFinePos(self, x, y);
}


// 0x020dd83c
void SpriteWork_WorkerJobHarvest(SpriteWorker *self, MapObj *arg, void *scene) {
    int id = self->id;
    s32 x = self->x;
    s32 y = self->y;
    SpriteRec *rec = SpriteRecOf(id);
    int tx;
    int ty;
    SpriteWork_WorkerTickWorkTime(self);
    if (self->actionTimer == 0) {
        self->actionTimer = s_SpriteWork_PauseFrames[self->level] + Rand_UpTo(30);
        self->stepCounter = 0;
        if (rec->bit7 == 1) {
            SpriteWork_WorkerIdle(self);
        } else {
            if (self->targetIndexValid == 0) {
                self->targetIndex = g_SpriteWork_WorkerJobWater_0;
                self->targetFound = Field_FindHarvestable(self->GetMap(), &tx, &ty, &self->targetIndex);
                g_SpriteWork_WorkerJobWater_0 = self->targetIndex + 1;
                self->targetIndexValid = 1;
            } else {
                int old = self->targetIndex;
                self->targetFound = Field_FindHarvestable(self->GetMap(), &tx, &ty, &self->targetIndex);
                if (old != self->targetIndex) {
                    self->targetIndexValid = 0;
                    return;
                }
            }
            if (self->targetFound) {
                if (self->animSet == 3) {
                    Entity_SetAnimSet(self, 0);
                    return;
                }
                Entity_SetAnimSet(self, 1);
                self->targetX = tx << 12;
                self->targetY = ty << 12;
                u8 d = Entity_GetPosConst(self)->dir;
                Map_ChooseStepDirNoBlock3x(arg, x, y, self->targetX + 0x800, self->targetY + 0x800, &d, 3, 0x60, 0x10);
                Entity_SetDir(self, d);
            } else {
                self->actionTimer = Rand_UpTo(180) + 60;
                Entity_SetAnimSet(self, s_SpriteWork_IdleAnims[Rand_UpTo(9)]);
                Entity_SetDir(self, Rand_UpTo(3));
                self->unk4C = 1;
                rec->unk6 = 0;
                rec->unk4 = 0;
            }
        }
    }
    int speed;
    int steps;
    if (rec->bit7) {
        speed = 0x100;
        steps = 0x10;
    } else {
        speed = s_SpriteWork_WalkSpeed[self->level] << 8;
        steps = s_SpriteWork_WalkSteps[self->level];
    }
    if (self->stepCounter < steps) {
        if (self->animSet == 1) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= speed;
                break;
            case 1:
                x += speed;
                break;
            case 2:
                y += speed;
                break;
            case 3:
                x -= speed;
                break;
            }
            SpriteWork_WorkerResolveCollision(self, arg, &x, &y);
            if (!rec->bit7 && self->targetFound) {
                int dir = Entity_GetPosConst(self)->dir;
                FoundItem got;
                BOOL found;
                if (x > self->targetX + 0x1800 || x < self->targetX - 0x800 || y > self->targetY + 0x1800 ||
                    y < self->targetY - 0x700) {
                    found = Field_HarvestNear(self->GetMap(), x, y, &dir, &got);
                } else {
                    int ty2 = self->targetY >> 12;
                    int tx2 = self->targetX >> 12;
                    found = Field_HarvestTile(self->GetMap(), tx2, ty2, &got);
                }
                if (found) {
                    SW_ShipFound(scene, got);
                    SpriteWork_WorkerGainExperience(self);
                    rec->bit2 = 1;
                    Entity_SetAnimSet(self, 3);
                    Entity_SetDir(self, dir);
                    self->stepCounter = 0x10;
                    self->actionTimer = 0x78;
                    StateMachine_Post(self->sm, 0x14);
                }
            }
        }
        self->stepCounter++;
    } else {
        self->actionTimer--;
    }
    Entity_SetFinePos(self, x, y);
}

/* Puts `id` into the shipping bin (helper sprite 0x83 ships two). */
static inline void SW_ShipItem(SpriteWorker *self, void *scene, const s16 &id) {
    ShipItem item;
    item.id = id;
    item.count = self->id == 0x83 ? 2 : 1;
    Shipment_ShipItem(&g_GameData->shipment, item, 0, scene, 1);
}


// 0x020ddd24
void SpriteWork_WorkerJobFish(SpriteWorker *self, MapObj *arg, void *scene) {
    if (self->actionTimer == 0) {
        if (self->animSet == 3) {
            Entity_SetAnimSet(self, 0);
        } else {
            Entity_SetAnimSet(self, Rand_UpTo(1) ? 0 : 5);
        }
        Entity_SetDir(self, Rand_UpTo(3));
        self->actionTimer = Rand_UpTo(0x78) + 0x78;
    }
    s16 got;
    if (FishSpot_Update(self->unk40, s_SpriteWork_FishChance[self->level], &got)) {
        SpriteWork_WorkerGainExperience(self);
        SpriteRecOf(self->id)->bit2 = 1;
        Entity_SetAnimSet(self, 3);
        self->actionTimer = 0x78;
        SW_ShipItem(self, scene, got);
        StateMachine_Post(self->sm, 0x14);
        StateMachine_Post(self->sm, 0x15);
    }
    self->actionTimer--;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void SpriteWork_WorkerDestroy(void);
void SpriteWork_WorkerDelete(void);
void SpriteWork_WorkerUpdate(void);
void SpriteWork_WorkerAnimate(void);
void SpriteWork_WorkerDraw(void);
void Entity_NopShowIcon(void);
void Entity_HideIcon(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void Date_EmptyDtor(void);
void _ZN4DateD0Ev(void);
void _ZNK4Date7GetTimeEv(void);
void _ZN4Date7SetTimeEj(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
#pragma explicit_zero_data on
extern const U8Table<4> s_SpriteWork_IdleChances = { {
    90, 80, 50, 80,
} };
extern const S8Table<8> s_Txt_SpriteWork_WorkerGainExperience_0 = { {
    50, 55, 60, 65, 70,  0,  0,  0,
} };
extern const U8Table<8> s_SpriteWork_AnimalCare1 = { {
    1, 1, 2, 2, 3, 0, 0, 0,
} };
extern const U8Table<8> s_SpriteWork_AnimalCare2 = { {
    1, 1, 2, 2, 3, 0, 0, 0,
} };
extern const S8Table<8> s_SpriteWork_ExperienceChance_Team3 = { {
    25, 30, 30, 35, 40,  0,  0,  0,
} };
extern const S8Table<8> s_SpriteWork_ExperienceChance_Team1 = { {
    30, 35, 35, 40, 40,  0,  0,  0,
} };
extern const S8Table<8> s_SpriteWork_ExperienceChance_Team2 = { {
    50, 55, 60, 65, 70,  0,  0,  0,
} };
extern const S8Table<8> s_SpriteWork_ExperienceChance_Team5 = { {
    30, 30, 35, 40, 70,  0,  0,  0,
} };
extern const U8Table<8> s_SpriteWork_TiredChance = { {
    30, 20, 15, 10,  5,  0,  0,  0,
} };
extern const U8Table<8> s_SpriteWork_MilkSize = { {
    1, 1, 2, 2, 3, 0, 0, 0,
} };
extern const U8Table<8> s_SpriteWork_AnimalCare3Best = { {
    2, 2, 3, 3, 4, 0, 0, 0,
} };
extern const U8Table<8> s_SpriteWork_WalkSpeed = { {
    1, 1, 2, 2, 3, 0, 0, 0,
} };
extern const U8Table<8> s_SpriteWork_MilkSizeBest = { {
    1, 2, 2, 3, 3, 0, 0, 0,
} };
extern const U8Table<8> s_SpriteWork_AnimalCare1Best = { {
    2, 2, 3, 3, 4, 0, 0, 0,
} };
extern const S8Table<8> s_SpriteWork_ExperienceChance_Team4 = { {
    25, 25, 30, 35, 40,  0,  0,  0,
} };
extern const S8Table<8> s_SpriteWork_ExperienceChance_Team6 = { {
    25, 30, 30, 35, 40,  0,  0,  0,
} };
extern const U8Table<8> s_SpriteWork_AnimalCare3 = { {
    1, 1, 2, 2, 3, 0, 0, 0,
} };
extern const U8Table<8> s_SpriteWork_DebrisItemsBest = { {
    2, 2, 3, 4, 5, 0, 0, 0,
} };
extern const CharTable<8> s_SpriteWork_FishChance = { "\x0f\x1e" "2<F\0\0" };
extern const U8Table<8> s_SpriteWork_DebrisItems = { {
    1, 1, 2, 2, 3, 0, 0, 0,
} };
extern const U8Table<8> s_SpriteWork_WalkSteps = { {
    16, 16,  8,  8,  5,  0,  0,  0,
} };
extern const U8Table<8> s_SpriteWork_AnimalCare2Best = { {
    2, 2, 3, 3, 4, 0, 0, 0,
} };
extern const U8Table<8> s_SpriteWork_WoolPlacesBest = { {
    1, 3, 3, 5, 5, 0, 0, 0,
} };
extern const U8Table<8> s_SpriteWork_WoolPlaces = { {
    1, 1, 3, 3, 5, 0, 0, 0,
} };
extern const CharTable<8> s_SpriteWork_PauseFrames = { "xZ<\x1e\0\0\0" };
extern const U8Table<12> s_SpriteWork_IdleAnims = { {
    0, 0, 1, 1, 1, 1, 1, 5, 5, 7, 0, 0,
} };
extern const S8Table<12> s_SpriteFishWater_Forest = { {
    2, 0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1,
} };
extern const S8Table<12> s_SpriteFishWater_MountainPath = { {
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
} };
extern const S8Table<12> s_SpriteFishWater_Village = { {
    1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2,
} };
extern const S8Table<12> s_SpriteFishWater_BeachRoad = { {
    2, 4, 2, 4, 2, 4, 2, 4, 2, 4, 2, 4,
} };
extern const S8Table<12> s_SpriteFishWater_Lake = { {
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
} };
extern const S8Table<12> s_SpriteFishWater_VestaFarm = { {
    1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2,
} };
extern const S8Table<12> s_SpriteFishWater_Beach = { {
    5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
} };
extern const s16 s_SpriteTeamPrice_3[] = {
     50,  75, 100, 125, 150, 175, 200, 225, 250, 275,
};
extern const s16 s_SpriteTeamPrice_0[] = {
     50,  75, 100, 125, 150, 175, 200, 225, 250, 275,
};
extern const s16 s_SpriteTeamPrice_1[] = {
     10,  30,  50,  70,  90, 100, 120, 140, 160, 180,
};
extern const s16 s_SpriteTeamPrice_2[] = {
     50,  75, 100, 125, 150, 175, 200, 225, 250, 275,
};
extern const s16 s_SpriteTeamPrice_4[] = {
     20,  40,  60,  80, 100, 130, 160, 200, 250, 300,
};
extern const s16 s_SpriteTeamPrice_5[] = {
     50,  75, 100, 125, 150, 175, 200, 225, 250, 275,
};
extern const s16 s_SpriteTeamPrice_6[] = {
     50,  75, 100, 125, 150, 175, 200, 225, 250, 275,
};
extern const MenuTemplates s_MenuTemplates_02154f30 = { { { 0, 2 }, { 0, 4 }, { 0, 3 } }, { { 6 }, { 5 }, { 4 }, { 3 }, { 2 } } };
extern const s16 s_SpriteWorkSpots_Farm[] = {
    232, 560, 248, 560, 264, 560, 280, 560, 232, 576, 248, 576, 264, 576, 280, 576,
    232, 592, 248, 592, 264, 592, 280, 592,
};
extern const s16 s_SpriteWorkSpots_Village[] = {
    348, 184, 348, 200, 364, 184, 364, 200, 380, 184, 380, 200, 396, 184, 396, 200,
    412, 184, 412, 200, 428, 184, 428, 200,
};
extern const s16 s_SpriteWorkSpots_BeachRoad[] = {
    182, 354, 182, 370, 198, 354, 198, 370, 214, 354, 214, 370, 230, 354, 230, 370,
    246, 354, 246, 370, 262, 354, 262, 370,
};
extern const s16 s_SpriteWorkSpots_Lake[] = {
    224, 168, 240, 168, 224, 184, 240, 184, 224, 200, 240, 200, 224, 216, 240, 216,
    224, 232, 240, 232, 224, 248, 240, 248,
};
extern const s16 s_SpriteWorkSpots_MountainPath[] = {
    256, 464, 256, 480, 272, 464, 272, 480, 288, 464, 288, 480, 304, 464, 304, 480,
    320, 464, 320, 480, 336, 464, 336, 480,
};
extern const s16 s_SpriteWorkSpots_Forest[] = {
    247, 350, 247, 334, 247, 318, 247, 302, 247, 288, 320, 348, 320, 332, 320, 316,
    256, 400, 272, 400, 288, 400, 304, 400,
};
extern const s16 s_SpriteWorkSpots_VillaFront[] = {
    192, 256, 320, 256, 192, 288, 320, 288, 176, 256, 336, 256, 176, 288, 336, 288,
    160, 248, 352, 248, 160, 280, 352, 280,
};
extern const s16 s_SpriteWorkSpots_Beach[] = {
    127, 180, 127, 196, 111, 180, 111, 196,  95, 180,  95, 196,  79, 180,  79, 196,
     63, 180,  63, 196,  47, 180,  47, 196,
};
extern const s16 s_SpriteWorkSpots_VestaFarm[] = {
    408, 320, 456, 320, 392, 320, 472, 320, 376, 320, 488, 320, 360, 320, 504, 320,
    344, 320, 520, 320, 328, 320, 536, 320,
};
extern const s16 s_SpriteFishSpots_Forest[] = {
    136, 168, 718, 176, 738, 334, 152, 174, 706, 192, 732, 350, 168, 180, 700, 208,
    726, 366, 184, 180, 700, 224, 724, 382,
};
extern const s16 s_SpriteFishSpots_MountainPath[] = {
    184, 280,  56, 368, 200, 276,  48, 384, 216, 272,  48, 400, 232, 268,  48, 416,
    248, 250,  52, 432, 254, 234,  50, 448,
};
extern const s16 s_SpriteFishSpots_Village[] = {
    1448,  128, 1470,  360, 1448,  144, 1470,  376, 1468,  160, 1470,  392, 1484,  224, 1481,  416,
    1478,  240, 1481,  432, 1478,  256, 1481,  448,
};
extern const s16 s_SpriteFishSpots_BeachRoad[] = {
    1480,  224,  796,  402, 1480,  240,  808,  460, 1480,  256,  819,  365, 1478,  272,  880,  460,
    1460,  368,  880,  360, 1452,  384,  896,  423,
};
extern const s16 s_SpriteFishSpots_Lake[] = {
     42, 136,  64, 204,  94, 356,  44, 152,  64, 222,  94, 372,  46, 168,  64, 238,
     96, 388,  50, 184,  74, 258,  96, 404,
};
extern const s16 s_SpriteFishSpots_VestaFarm[] = {
     56, 140,  80, 404,  48, 156,  72, 420,  48, 172,  64, 436,  56, 188,  64, 452,
     64, 204,  64, 468,  64, 220,  72, 484,
};
extern const s16 s_SpriteFishSpots_Beach[] = {
    200, 468, 304, 476, 416, 472, 216, 468, 320, 476, 432, 472, 232, 468, 336, 464,
    448, 460, 248, 468, 352, 464, 464, 460,
};
extern const u16 s_SpriteWork_InstantAmount[][5] = {
    { 1, 2, 3, 4,  5 },
    { 2, 5, 6, 7, 10 },
    { 1, 2, 3, 4,  5 },
    { 2, 5, 6, 8, 10 },
    { 2, 2, 3, 4,  5 },
    { 0, 0, 0, 0,  0 },
    { 2, 5, 6, 8, 10 },
};
extern const u16 s_SpriteWork_WorkFrames[][5] = {
    { 600, 600, 900, 1200, 1500 },
    { 600, 600, 900, 1200, 1500 },
    { 600, 600, 900, 1200, 1500 },
    { 600, 600, 900, 1200, 1500 },
    { 600, 600, 900, 1200, 1500 },
    { 600, 600, 900, 1200, 1500 },
    { 600, 600, 900, 1200, 1500 },
};
extern const u16 s_SpriteWork_RestFrames[][5] = {
    { 360, 300, 300, 240, 240 },
    { 360, 300, 240, 120, 120 },
    { 360, 300, 300, 240, 240 },
    { 360, 300, 180, 120,  60 },
    { 360, 300, 180, 120,  60 },
    { 360, 300, 180, 120,  60 },
    { 360, 300, 180, 120,  60 },
};
extern const u16 s_SpriteWork_OffscreenFrames[][5] = {
    { 1500, 1200, 900, 600, 300 },
    {  800,  500, 300, 200, 100 },
    { 1500, 1200, 900, 600, 300 },
    {  800,  500, 300, 200, 100 },
    {   10,   10,  10,  10,  10 },
    {   10,   10,  10,  10,  10 },
    {  800,  500, 300, 200, 100 },
};
extern const SpriteSpot s_SpriteWork_HomeSpots[] = {
    { 1, 192,  72 },
    { 1, 208,  72 },
    { 2, 224,  72 },
    { 3, 224,  88 },
    { 3, 208,  88 },
    { 2, 192,  88 },
    { 1, 192, 104 },
    { 1, 208, 104 },
    { 2, 224, 104 },
    { 2, 224, 120 },
    { 2, 224, 136 },
    { 2, 224, 152 },
    { 3, 224, 168 },
    { 0, 208, 168 },
    { 0, 208, 152 },
    { 0, 208, 136 },
    { 3, 208, 120 },
    { 2, 192, 120 },
    { 2, 192, 136 },
    { 3, 192, 152 },
    { 0, 176, 152 },
    { 0, 176, 136 },
    { 3, 176, 120 },
    { 2, 160, 120 },
    { 2, 160, 136 },
    { 2, 160, 152 },
};
extern const U8Table<56> data_021554a4 = { {
      3,   0, 160, 168,   0,   0, 144, 168,   0,   0, 144, 152,   0,   0, 144, 136,
      0,   0, 144, 120,   1,   0, 144, 104,   1,   0, 160, 104,   0,   0, 176, 104,
      3,   0, 176,  88,   3,   0, 160,  88,   0,   0, 144,  88,   1,   0, 144,  72,
      1,   0, 160,  72,   1,   0, 176,  72,
} };
extern const SpriteSpot s_SpriteWork_HomeSpots2[] = {
    { 2, 192,  24 },
    { 2, 192,  40 },
    { 2, 192,  56 },
    { 1, 192,  72 },
    { 1, 208,  72 },
    { 2, 224,  72 },
    { 3, 224,  88 },
    { 3, 208,  88 },
    { 2, 192,  88 },
    { 1, 192, 104 },
    { 1, 208, 104 },
    { 2, 224, 104 },
    { 2, 224, 120 },
    { 2, 224, 136 },
    { 2, 224, 152 },
    { 3, 224, 168 },
    { 0, 208, 168 },
    { 0, 208, 152 },
    { 0, 208, 136 },
    { 3, 208, 120 },
    { 2, 192, 120 },
    { 2, 192, 136 },
    { 3, 192, 152 },
    { 0, 176, 152 },
    { 0, 176, 136 },
    { 3, 176, 120 },
    { 2, 160, 120 },
    { 2, 160, 136 },
    { 2, 160, 152 },
    { 3, 160, 168 },
    { 0, 144, 168 },
    { 0, 144, 152 },
    { 0, 144, 136 },
    { 0, 144, 120 },
    { 1, 144, 104 },
    { 1, 160, 104 },
    { 0, 176, 104 },
    { 3, 176,  88 },
    { 3, 160,  88 },
    { 0, 144,  88 },
    { 1, 144,  72 },
    { 1, 160,  72 },
    { 0, 176,  72 },
    { 0, 176,  56 },
    { 0, 176,  40 },
    { 0, 176,  24 },
    { 1, 176,   8 },
    { 2, 192,   8 },
};
extern const u16 s_SpriteWork_WorkerRescue_0[] = {
      1,   0, 256,   0,
};
u32 data_0218b26c[] = {
    0xffff0000, 0x00000037, 0x00000004, 0x00000002, 0x00000052, 0x00000000, 0x00000000, 0x00000000,
};
void *data_0218b28c[] = {
    (void *)SpriteWork_WorkerDestroy, (void *)SpriteWork_WorkerDelete, (void *)SpriteWork_WorkerUpdate,
    (void *)SpriteWork_WorkerAnimate, (void *)SpriteWork_WorkerDraw, (void *)Entity_NopShowIcon,
    (void *)Entity_HideIcon, NULL, NULL,
    (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor, NULL,
    NULL, (void *)Date_EmptyDtor, (void *)_ZN4DateD0Ev,
    (void *)_ZNK4Date7GetTimeEv, (void *)_ZN4Date7SetTimeEj, NULL,
    NULL, (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev,
    NULL, NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
