// Scripted movement list of the field scene: up to 10 entries that move a map's scroll position
// or an entity's position (pixels) towards a target (Mover_Step steps them).

#include "types.h"
#include "game/human_npc.h"
#include "game/map.h"
#include "game/ClockHud.h"
#include "game/Mover.h"

/* One movement (0x20 bytes). */
struct MoveEntry {
    int type;      /* 0x00: 0 free, 1 map scroll, 2 entity */
    int which;     /* 0x04: map (FieldScene_GetMapConst / FieldScene_GetMap) or entity id (FieldScene_GetEntityConst) */
    Mover mover;   /* 0x08 */
};

struct MoveList {
    int unk0;              /* 0x000 */
    MoveEntry entries[10]; /* 0x004 */
};

typedef char __check_MoveEntry_size[(sizeof(MoveEntry) == 0x20) ? 1 : -1];

extern "C" {

BOOL Mover_Step(Mover *mover);
EntityPos *Entity_GetPosConst(Entity *self);
void Entity_SetPixelPos(Entity *self, int x, int y);
void Map_CenterOn(Map *map, s32 x, s32 y);
Map *FieldScene_GetMap(void *scene, int which);
Map *FieldScene_GetMapConst(void *scene, int which);
Entity *FieldScene_GetEntity(void *scene, int which);
Entity *FieldScene_GetEntityConst(void *scene, int id);
MoveEntry *FsMoveList_FindFree(MoveList *self);
BOOL FsMoveEntry_IsMapScroll(MoveEntry *e, int flag);
BOOL FsMoveEntry_IsEntityMove(MoveEntry *e, int id);
void ClockHud_Init(int a);

// 0x02120d74
void FsMoveList_Reset(MoveList *self) {
    for (int i = 0; i < 10; i++) {
        self->entries[i].type = 0;
        self->entries[i].which = 0;
    }
}

// 0x02120d98
void FsMoveList_ScrollMap(MoveList *self, void *scene, int which, s32 tx, s32 ty, s32 speed) {
    Map *map = FieldScene_GetMapConst(scene, which);
    MoveEntry *e = FsMoveList_FindFree(self);
    if (e != 0 && map != 0) {
        e->type = 1;
        e->which = which;
        e->mover.Set(tx, ty, map->scrollX + 0x8000, map->scrollY + 0x6000, speed);
    }
}

// 0x02120e04
void FsMoveList_MoveEntityX(MoveList *self, void *scene, int id, int tx, s32 speed) {
    Entity *ent = FieldScene_GetEntityConst(scene, id);
    MoveEntry *e = FsMoveList_FindFree(self);
    if (e != 0 && ent != 0) {
        e->type = 2;
        e->which = id;
        e->mover.Set(tx, ent->GetPixelY(), ent->GetPixelX(), ent->GetPixelY(), speed);
    }
}

// 0x02120ebc
void FsMoveList_MoveEntityY(MoveList *self, void *scene, int id, int ty, s32 speed) {
    Entity *ent = FieldScene_GetEntityConst(scene, id);
    MoveEntry *e = FsMoveList_FindFree(self);
    if (e != 0 && ent != 0) {
        e->type = 2;
        e->which = id;
        e->mover.Set(ent->GetPixelX(), ty, ent->GetPixelX(), ent->GetPixelY(), speed);
    }
}

// 0x02120f74
void FsMoveList_Update(MoveList *self, void *scene) {
    int i;
    BOOL done;
    MoveEntry *e;
    for (i = 0, e = self->entries; i < 10; i++, e++) {
        if (e->type != 0) {
            done = Mover_Step(&e->mover);
            switch (e->type) {
            case 1: {
                Map *map = FieldScene_GetMap(scene, e->which == 1 ? 1 : 0);
                if (map != 0) {
                    Map_CenterOn(map, e->mover.x, e->mover.y);
                }
                break;
            }
            case 2: {
                Entity *ent = FieldScene_GetEntity(scene, e->which);
                if (ent != 0) {
                    Entity_SetPixelPos(ent, e->mover.x, e->mover.y);
                }
                break;
            }
            }
            if (done) {
                e->type = 0;
                e->which = 0;
            }
        }
    }
}

}  // extern "C"

static inline MoveEntry *FindMapMove(MoveList *self, int flag) {
    for (int i = 0; i < 10; i++) {
        if (FsMoveEntry_IsMapScroll(&self->entries[i], flag)) {
            return &self->entries[i];
        }
    }
    return 0;
}

static inline MoveEntry *FindEntityMove(MoveList *self, int id) {
    for (int i = 0; i < 10; i++) {
        if (FsMoveEntry_IsEntityMove(&self->entries[i], id)) {
            return &self->entries[i];
        }
    }
    return 0;
}

extern "C" {

// 0x02121030
bool FsMoveList_IsMapIdle(MoveList *self, int flag) {
    BOOL idle = FindMapMove(self, flag) == 0;
    return idle;
}

// 0x02121090
bool FsMoveList_IsEntityIdle(MoveList *self, int id) {
    BOOL idle = FindEntityMove(self, id) == 0;
    return idle;
}

// 0x021210f0
MoveEntry *FsMoveList_FindFree(MoveList *self) {
    for (int i = 0; i < 10; i++) {
        if (self->entries[i].type == 0) {
            return &self->entries[i];
        }
    }
    return 0;
}

// 0x02121120
BOOL FsMoveEntry_IsMapScroll(MoveEntry *e, int flag) {
    if (e->type == 1 && e->which == 1 && flag) {
        return TRUE;
    }
    return FALSE;
}

// 0x02121148
BOOL FsMoveEntry_IsEntityMove(MoveEntry *e, int id) {
    return e->type == 2 && e->which == id;
}

// 0x02121164
void ClockHud_ResetMode(void) {
    g_ClockHud.mode = 4;
    g_ClockHud.prevMode = 4;
    g_ClockHud.flags = 1;
    g_ClockHud.unk8 = 0;
    g_ClockHud.slide = 0;
    g_ClockHud.window = 0;
    ClockHud_Init(0);
}

}  // extern "C"
