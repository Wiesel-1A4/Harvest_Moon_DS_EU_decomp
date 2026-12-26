#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/UiScreen.h"

BOOL GetEventFlag(u32 id);

extern "C" {

extern const ScheduleVariant s_Schedule_Barney[];
extern const ScheduleVariant s_Schedule_ChildStage2[];
extern const ScheduleVariant s_Schedule_ChildStage1[];
extern const ScheduleVariant s_Schedule_ChildStage0[];
extern const ScheduleVariant s_Schedule_HughWithChild[];
extern const ScheduleVariant s_Schedule_KateWithChild[];
extern const ScheduleVariant s_Schedule_Mimi[];
extern char vtbl_HumanNpc[];
extern const ScheduleVariant *s_NpcSchedules[];
extern GameData *g_GameData;
extern u32 g_HumanNpcsConstructed;
void HumanNpc_Dtor(void);
extern HumanNpc g_HumanNpcs[];
extern char s_DtorNode_HumanNpcs_39[];
extern char s_DtorNode_HumanNpcs_29[];
extern char s_DtorNode_HumanNpcs_41[];
extern char s_DtorNode_HumanNpcs_40[];
extern char s_DtorNode_HumanNpcs_25[];
extern char s_DtorNode_HumanNpcs_23[];
extern char s_DtorNode_HumanNpcs_47[];
extern char s_DtorNode_HumanNpcs_42[];
extern char s_DtorNode_HumanNpcs_33[];
extern char s_DtorNode_HumanNpcs_43[];
extern char s_DtorNode_HumanNpcs_48[];
extern char s_DtorNode_HumanNpcs_32[];
extern char s_DtorNode_HumanNpcs_31[];
extern char s_DtorNode_HumanNpcs_30[];
extern char s_DtorNode_HumanNpcs_5[];
extern char s_DtorNode_HumanNpcs_28[];
extern char s_DtorNode_HumanNpcs_27[];
extern char s_DtorNode_HumanNpcs_26[];
extern char s_DtorNode_HumanNpcs_34[];
extern char s_DtorNode_HumanNpcs_50[];
extern char s_DtorNode_HumanNpcs_38[];
extern char s_DtorNode_HumanNpcs_22[];
extern char s_DtorNode_HumanNpcs_35[];
extern char s_DtorNode_HumanNpcs_44[];
extern char s_DtorNode_HumanNpcs_18[];
extern char s_DtorNode_HumanNpcs_19[];
extern char s_DtorNode_HumanNpcs_17[];
extern char s_DtorNode_HumanNpcs_16[];
extern char s_DtorNode_HumanNpcs_15[];
extern char s_DtorNode_HumanNpcs_14[];
extern char s_DtorNode_HumanNpcs_13[];
extern char s_DtorNode_HumanNpcs_12[];
extern char s_DtorNode_HumanNpcs_11[];
extern char s_DtorNode_HumanNpcs_10[];
extern char s_DtorNode_HumanNpcs_9[];
extern char s_DtorNode_HumanNpcs_8[];
extern char s_DtorNode_HumanNpcs_7[];
extern char s_DtorNode_HumanNpcs_6[];
extern char s_DtorNode_HumanNpcs_36[];
extern char s_DtorNode_HumanNpcs_4[];
extern char s_DtorNode_HumanNpcs_3[];
extern char s_DtorNode_HumanNpcs_2[];
extern char s_DtorNode_HumanNpcs_1[];
extern char s_DtorNode_HumanNpcs_0[];
extern char s_DtorNode_HumanNpcs_20[];
extern char s_DtorNode_HumanNpcs_37[];
extern char s_DtorNode_HumanNpcs_45[];
extern char s_DtorNode_HumanNpcs_49[];
extern char s_DtorNode_HumanNpcs_24[];
extern char s_DtorNode_HumanNpcs_46[];
extern char s_DtorNode_HumanNpcs_51[];
extern char s_DtorNode_HumanNpcs_21[];
int Child_GetAffection(void);
void MovingEntity_Init(MovingEntity *self, int id);
void HumanNpcList_CheckOnMap(HumanNpcList *self, MapObj *map, int which);
void HumanNpcList_SetState(HumanNpcList *self, int state);
void HumanNpcList_SetFlag71_4All(HumanNpcList *self, int value);
void HumanNpc_RefreshScheduleTable(HumanNpc *self);
HumanNpc *HumanNpc_Construct(HumanNpc *self, int id);
void HumanNpc_Setup(HumanNpc *self, HumanNpcScene *scene);
void HumanNpc_DailyUpdate(HumanNpc *self);
void HumanNpc_SelectSchedule(HumanNpc *self);
void HumanNpc_CheckOnMap(HumanNpc *self, MapObj *map, int which);
void HumanNpc_Update(HumanNpc *self, int arg);
void HumanNpc_PlaceOnRoute(HumanNpc *self, int arg);
void HumanNpc_PlaceOnRouteNewDay(HumanNpc *self, int arg);
void HumanNpc_RestoreOnReload(HumanNpc *self);
void HumanNpc_SetState(HumanNpc *self, int state);
void HumanNpc_SetFlag71_4(HumanNpc *self, int value);
void HumanNpc_Halt(HumanNpc *self);
void HumanNpc_ReactToPlayer(HumanNpc *self);
MapObj *FieldScene_GetMap(void *scene, int which);
void OS_Terminate(void);
void *__register_global_object(void *obj, void *dtor, void *node);

// 0x020f2954
void HumanNpcList_Init(HumanNpcList *self, HumanNpcScene *scene) {
    if (!(g_HumanNpcsConstructed & 1)) {
        HumanNpc_Construct(&g_HumanNpcs[0], 1);
        __register_global_object(&g_HumanNpcs[0], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_0);
        HumanNpc_Construct(&g_HumanNpcs[1], 1);
        __register_global_object(&g_HumanNpcs[1], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_1);
        HumanNpc_Construct(&g_HumanNpcs[2], 2);
        __register_global_object(&g_HumanNpcs[2], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_2);
        HumanNpc_Construct(&g_HumanNpcs[3], 3);
        __register_global_object(&g_HumanNpcs[3], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_3);
        HumanNpc_Construct(&g_HumanNpcs[4], 4);
        __register_global_object(&g_HumanNpcs[4], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_4);
        HumanNpc_Construct(&g_HumanNpcs[5], 5);
        __register_global_object(&g_HumanNpcs[5], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_5);
        HumanNpc_Construct(&g_HumanNpcs[6], 6);
        __register_global_object(&g_HumanNpcs[6], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_6);
        HumanNpc_Construct(&g_HumanNpcs[7], 7);
        __register_global_object(&g_HumanNpcs[7], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_7);
        HumanNpc_Construct(&g_HumanNpcs[8], 8);
        __register_global_object(&g_HumanNpcs[8], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_8);
        HumanNpc_Construct(&g_HumanNpcs[9], 9);
        __register_global_object(&g_HumanNpcs[9], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_9);
        HumanNpc_Construct(&g_HumanNpcs[10], 10);
        __register_global_object(&g_HumanNpcs[10], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_10);
        HumanNpc_Construct(&g_HumanNpcs[11], 11);
        __register_global_object(&g_HumanNpcs[11], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_11);
        HumanNpc_Construct(&g_HumanNpcs[12], 12);
        __register_global_object(&g_HumanNpcs[12], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_12);
        HumanNpc_Construct(&g_HumanNpcs[13], 13);
        __register_global_object(&g_HumanNpcs[13], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_13);
        HumanNpc_Construct(&g_HumanNpcs[14], 14);
        __register_global_object(&g_HumanNpcs[14], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_14);
        HumanNpc_Construct(&g_HumanNpcs[15], 15);
        __register_global_object(&g_HumanNpcs[15], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_15);
        HumanNpc_Construct(&g_HumanNpcs[16], 16);
        __register_global_object(&g_HumanNpcs[16], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_16);
        HumanNpc_Construct(&g_HumanNpcs[17], 17);
        __register_global_object(&g_HumanNpcs[17], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_17);
        HumanNpc_Construct(&g_HumanNpcs[18], 18);
        __register_global_object(&g_HumanNpcs[18], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_18);
        HumanNpc_Construct(&g_HumanNpcs[19], 19);
        __register_global_object(&g_HumanNpcs[19], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_19);
        HumanNpc_Construct(&g_HumanNpcs[20], 20);
        __register_global_object(&g_HumanNpcs[20], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_20);
        HumanNpc_Construct(&g_HumanNpcs[21], 21);
        __register_global_object(&g_HumanNpcs[21], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_21);
        HumanNpc_Construct(&g_HumanNpcs[22], 22);
        __register_global_object(&g_HumanNpcs[22], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_22);
        HumanNpc_Construct(&g_HumanNpcs[23], 23);
        __register_global_object(&g_HumanNpcs[23], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_23);
        HumanNpc_Construct(&g_HumanNpcs[24], 24);
        __register_global_object(&g_HumanNpcs[24], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_24);
        HumanNpc_Construct(&g_HumanNpcs[25], 25);
        __register_global_object(&g_HumanNpcs[25], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_25);
        HumanNpc_Construct(&g_HumanNpcs[26], 26);
        __register_global_object(&g_HumanNpcs[26], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_26);
        HumanNpc_Construct(&g_HumanNpcs[27], 27);
        __register_global_object(&g_HumanNpcs[27], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_27);
        HumanNpc_Construct(&g_HumanNpcs[28], 28);
        __register_global_object(&g_HumanNpcs[28], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_28);
        HumanNpc_Construct(&g_HumanNpcs[29], 29);
        __register_global_object(&g_HumanNpcs[29], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_29);
        HumanNpc_Construct(&g_HumanNpcs[30], 30);
        __register_global_object(&g_HumanNpcs[30], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_30);
        HumanNpc_Construct(&g_HumanNpcs[31], 31);
        __register_global_object(&g_HumanNpcs[31], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_31);
        HumanNpc_Construct(&g_HumanNpcs[32], 32);
        __register_global_object(&g_HumanNpcs[32], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_32);
        HumanNpc_Construct(&g_HumanNpcs[33], 33);
        __register_global_object(&g_HumanNpcs[33], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_33);
        HumanNpc_Construct(&g_HumanNpcs[34], 34);
        __register_global_object(&g_HumanNpcs[34], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_34);
        HumanNpc_Construct(&g_HumanNpcs[35], 35);
        __register_global_object(&g_HumanNpcs[35], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_35);
        HumanNpc_Construct(&g_HumanNpcs[36], 36);
        __register_global_object(&g_HumanNpcs[36], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_36);
        HumanNpc_Construct(&g_HumanNpcs[37], 37);
        __register_global_object(&g_HumanNpcs[37], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_37);
        HumanNpc_Construct(&g_HumanNpcs[38], 38);
        __register_global_object(&g_HumanNpcs[38], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_38);
        HumanNpc_Construct(&g_HumanNpcs[39], 39);
        __register_global_object(&g_HumanNpcs[39], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_39);
        HumanNpc_Construct(&g_HumanNpcs[40], 40);
        __register_global_object(&g_HumanNpcs[40], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_40);
        HumanNpc_Construct(&g_HumanNpcs[41], 41);
        __register_global_object(&g_HumanNpcs[41], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_41);
        HumanNpc_Construct(&g_HumanNpcs[42], 42);
        __register_global_object(&g_HumanNpcs[42], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_42);
        HumanNpc_Construct(&g_HumanNpcs[43], 43);
        __register_global_object(&g_HumanNpcs[43], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_43);
        HumanNpc_Construct(&g_HumanNpcs[44], 44);
        __register_global_object(&g_HumanNpcs[44], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_44);
        HumanNpc_Construct(&g_HumanNpcs[45], 45);
        __register_global_object(&g_HumanNpcs[45], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_45);
        HumanNpc_Construct(&g_HumanNpcs[46], 46);
        __register_global_object(&g_HumanNpcs[46], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_46);
        HumanNpc_Construct(&g_HumanNpcs[47], 47);
        __register_global_object(&g_HumanNpcs[47], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_47);
        HumanNpc_Construct(&g_HumanNpcs[48], 48);
        __register_global_object(&g_HumanNpcs[48], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_48);
        HumanNpc_Construct(&g_HumanNpcs[49], 49);
        __register_global_object(&g_HumanNpcs[49], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_49);
        HumanNpc_Construct(&g_HumanNpcs[50], 50);
        __register_global_object(&g_HumanNpcs[50], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_50);
        HumanNpc_Construct(&g_HumanNpcs[51], 51);
        __register_global_object(&g_HumanNpcs[51], (void *)HumanNpc_Dtor, s_DtorNode_HumanNpcs_51);
        g_HumanNpcsConstructed |= 1;
    }
    for (u16 i = 0; i < 0x34; i++) {
        if ((self->npc[i] = &g_HumanNpcs[i]) == NULL) {
            OS_Terminate();
            break;
        } else {
            HumanNpc_Setup(self->npc[i], scene);
        }
    }
    self->scene = scene;
}

// 0x020f3170
void HumanNpcList_DailyUpdate(HumanNpcList *self) {
    for (u16 i = 1; i < 0x34; i++) {
        HumanNpc_DailyUpdate(self->npc[i]);
    }
}

// 0x020f319c
void HumanNpcList_SelectSchedules(HumanNpcList *self) {
    for (u16 i = 1; i < 0x34; i++) {
        HumanNpc_SelectSchedule(self->npc[i]);
    }
}

// 0x020f31c8
void HumanNpcList_CheckOnMap(HumanNpcList *self, MapObj *map, int which) {
    for (u16 i = 1; i < 0x34; i++) {
        HumanNpc_CheckOnMap(self->npc[i], map, which);
    }
}

// 0x020f3204
void HumanNpcList_ResetShown(HumanNpcList *self) {
    for (int i = 1; i < 0x34; i++) {
        HumanNpc *npc = self->npc[i];
        npc->onSubMap = 0;
        if (npc->state != 6) {
            UiPos_SetShown((UiPos *)&npc->x, npc->onMainMap);
        }
    }
}

// 0x020f3244
void HumanNpcList_Update(HumanNpcList *self, int arg) {
    for (u16 i = 1; i < 0x34; i++) {
        if (self->scene->unk38FA == 0) {
            if (self->scene->unk38FC != 0) {
                HumanNpc_Update(self->npc[i], arg);
            }
        } else {
            for (int j = 0; j < self->scene->unk38FA; j++) {
                HumanNpc_Update(self->npc[i], arg);
            }
        }
    }
}

// 0x020f32cc
void HumanNpcList_Animate(HumanNpcList *self, void *scene) {
    for (u16 i = 1; i < 0x34; i++) {
        self->npc[i]->vfunc0C(scene);
    }
}

// 0x020f3308
void HumanNpcList_Draw(HumanNpcList *self, MapObj *map) {
    for (u16 i = 1; i < 0x34; i++) {
        self->npc[i]->vfunc10(map);
    }
}

// 0x020f3344
void HumanNpcList_PlaceAll(HumanNpcList *self, int arg) {
    for (u16 i = 1; i < 0x34; i++) {
        HumanNpc_PlaceOnRoute(self->npc[i], arg);
    }
}

// 0x020f3378
void HumanNpcList_PlaceAllNewDay(HumanNpcList *self, int arg) {
    for (u16 i = 1; i < 0x34; i++) {
        HumanNpc_PlaceOnRouteNewDay(self->npc[i], arg);
    }
}

// 0x020f33ac
void HumanNpcList_RestoreAll(HumanNpcList *self) {
    for (u16 i = 1; i < 0x34; i++) {
        HumanNpc_RestoreOnReload(self->npc[i]);
    }
}

// 0x020f33d8
void HumanNpcList_SetState(HumanNpcList *self, int state) {
    for (u16 i = 1; i < 0x34; i++) {
        HumanNpc_SetState(self->npc[i], state);
    }
}

// 0x020f340c
void HumanNpcList_SetFlag71_4All(HumanNpcList *self, int value) {
    for (u16 i = 1; i < 0x34; i++) {
        HumanNpc_SetFlag71_4(self->npc[i], value);
    }
}

// 0x020f3440
void HumanNpcList_SetFlag71_4(HumanNpcList *self, int value, int id) {
    HumanNpc_SetFlag71_4(self->npc[id], value);
}

// 0x020f3450
void HumanNpcList_HaltNpc(HumanNpcList *self, int id) {
    HumanNpc_Halt(self->npc[id]);
}

// 0x020f3460
void HumanNpcList_HideAll(HumanNpcList *self) {
    HumanNpcList_SetState(self, 6);
}

// 0x020f3470
void HumanNpcList_Reset(HumanNpcList *self, void *scene) {
    HumanNpcList_SetState(self, 1);
    HumanNpcList_SetFlag71_4All(self, 0);
    for (int i = 1; i < 0x34; i++) {
        HumanNpc *npc = self->npc[i];
        npc->ownMap = 0;
        npc->cellAnim = 0;
        npc->onMainMap = 0;
        npc->onSubMap = 0;
        UiPos_SetShown((UiPos *)&npc->x, 0);
    }
    HumanNpcList_CheckOnMap(self, FieldScene_GetMap(scene, 1), 1);
}

// 0x020f34e4
void HumanNpcList_ReactToPlayer(HumanNpcList *self, int id) {
    HumanNpc_ReactToPlayer(self->npc[id]);
}

// 0x020f34f4
void HumanNpcList_RefreshScheduleTables(HumanNpcList *self) {
    for (u16 i = 1; i < 0x34; i++) {
        HumanNpc_RefreshScheduleTable(self->npc[i]);
    }
}

// 0x020f3520
void HumanNpc_RefreshScheduleTable(HumanNpc *self) {
    if (self->schedule->table == NULL) {
        return;
    }
    self->schedule->table = s_NpcSchedules[self->id];
    if (GetEventFlag(0x253) || GetEventFlag(0x254) || GetEventFlag(0x255) || GetEventFlag(0x256) ||
        GetEventFlag(0x257) || GetEventFlag(0x25b) || GetEventFlag(0x25a) || GetEventFlag(0x259) ||
        GetEventFlag(0x258)) {
        if (self->id == 1) {
            if (Child_GetAffection() >= 0 && Child_GetAffection() <= 0xf0) {
                self->schedule->table = s_Schedule_ChildStage0;
            } else if (Child_GetAffection() > 0xf0 && Child_GetAffection() <= 0x1e0) {
                self->schedule->table = s_Schedule_ChildStage1;
            } else {
                self->schedule->table = s_Schedule_ChildStage2;
            }
        }
        if (self->id == 0xb) {
            self->schedule->table = s_Schedule_KateWithChild;
        }
        if (self->id == 0xc) {
            self->schedule->table = s_Schedule_HughWithChild;
        }
        if (self->id == 0x21) {
            self->schedule->table = s_Schedule_Barney;
        }
        if (self->id == 0x22) {
            self->schedule->table = s_Schedule_Mimi;
        }
    }
    NpcSchedule *s = self->schedule;
    if (s->route != NULL && s->table != NULL) {
        s->route = s->table[s->variant].route;
    }
}

// 0x020f36fc
HumanNpc *HumanNpc_Construct(HumanNpc *self, int id) {
    MovingEntity_Init(self, id);
    *(void **)self = vtbl_HumanNpc;
    self->schedule = HumanNpc_GetSchedule(&g_GameData->npc[self->id - 1]);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
u32 g_HumanNpcsConstructed[1];
u32 s_DtorNode_HumanNpcs_39[3];
u32 s_DtorNode_HumanNpcs_29[3];
u32 s_DtorNode_HumanNpcs_41[3];
u32 s_DtorNode_HumanNpcs_40[3];
u32 s_DtorNode_HumanNpcs_25[3];
u32 s_DtorNode_HumanNpcs_23[3];
u32 s_DtorNode_HumanNpcs_47[3];
u32 s_DtorNode_HumanNpcs_42[3];
u32 s_DtorNode_HumanNpcs_33[3];
u32 s_DtorNode_HumanNpcs_43[3];
u32 s_DtorNode_HumanNpcs_48[3];
u32 s_DtorNode_HumanNpcs_32[3];
u32 s_DtorNode_HumanNpcs_31[3];
u32 s_DtorNode_HumanNpcs_30[3];
u32 s_DtorNode_HumanNpcs_5[3];
u32 s_DtorNode_HumanNpcs_28[3];
u32 s_DtorNode_HumanNpcs_27[3];
u32 s_DtorNode_HumanNpcs_26[3];
u32 s_DtorNode_HumanNpcs_34[3];
u32 s_DtorNode_HumanNpcs_50[3];
u32 s_DtorNode_HumanNpcs_38[3];
u32 s_DtorNode_HumanNpcs_22[3];
u32 s_DtorNode_HumanNpcs_35[3];
u32 s_DtorNode_HumanNpcs_44[3];
u32 s_DtorNode_HumanNpcs_18[3];
u32 s_DtorNode_HumanNpcs_19[3];
u32 s_DtorNode_HumanNpcs_17[3];
u32 s_DtorNode_HumanNpcs_16[3];
u32 s_DtorNode_HumanNpcs_15[3];
u32 s_DtorNode_HumanNpcs_14[3];
u32 s_DtorNode_HumanNpcs_13[3];
u32 s_DtorNode_HumanNpcs_12[3];
u32 s_DtorNode_HumanNpcs_11[3];
u32 s_DtorNode_HumanNpcs_10[3];
u32 s_DtorNode_HumanNpcs_9[3];
u32 s_DtorNode_HumanNpcs_8[3];
u32 s_DtorNode_HumanNpcs_7[3];
u32 s_DtorNode_HumanNpcs_6[3];
u32 s_DtorNode_HumanNpcs_36[3];
u32 s_DtorNode_HumanNpcs_4[3];
u32 s_DtorNode_HumanNpcs_3[3];
u32 s_DtorNode_HumanNpcs_2[3];
u32 s_DtorNode_HumanNpcs_1[3];
u32 s_DtorNode_HumanNpcs_0[3];
u32 s_DtorNode_HumanNpcs_20[3];
u32 s_DtorNode_HumanNpcs_37[3];
u32 s_DtorNode_HumanNpcs_45[3];
u32 s_DtorNode_HumanNpcs_49[3];
u32 s_DtorNode_HumanNpcs_24[3];
u32 s_DtorNode_HumanNpcs_46[3];
u32 s_DtorNode_HumanNpcs_51[3];
u32 s_DtorNode_HumanNpcs_21[3];
u32 g_HumanNpcs[34];
u32 data_022ba56c[34];
u32 data_022ba5f4[34];
u32 data_022ba67c[34];
u32 data_022ba704[34];
u32 data_022ba78c[34];
u32 data_022ba814[34];
u32 data_022ba89c[34];
u32 data_022ba924[34];
u32 data_022ba9ac[34];
u32 data_022baa34[34];
u32 data_022baabc[34];
u32 data_022bab44[34];
u32 data_022babcc[34];
u32 data_022bac54[34];
u32 data_022bacdc[34];
u32 data_022bad64[34];
u32 data_022badec[34];
u32 data_022bae74[34];
u32 data_022baefc[34];
u32 data_022baf84[34];
u32 data_022bb00c[34];
u32 data_022bb094[34];
u32 data_022bb11c[34];
u32 data_022bb1a4[34];
u32 data_022bb22c[34];
u32 data_022bb2b4[34];
u32 data_022bb33c[34];
u32 data_022bb3c4[34];
u32 data_022bb44c[34];
u32 data_022bb4d4[34];
u32 data_022bb55c[34];
u32 data_022bb5e4[34];
u32 data_022bb66c[34];
u32 data_022bb6f4[34];
u32 data_022bb77c[34];
u32 data_022bb804[34];
u32 data_022bb88c[34];
u32 data_022bb914[34];
u32 data_022bb99c[34];
u32 data_022bba24[34];
u32 data_022bbaac[34];
u32 data_022bbb34[34];
u32 data_022bbbbc[34];
u32 data_022bbc44[34];
u32 data_022bbccc[34];
u32 data_022bbd54[34];
u32 data_022bbddc[34];
u32 data_022bbe64[34];
u32 data_022bbeec[34];
u32 data_022bbf74[34];
u32 data_022bbffc[34];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
