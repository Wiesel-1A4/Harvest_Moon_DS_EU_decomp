#include "game/Player.h"
#include "game/npc.h"

/* Inner polymorphic object of the SpriteRef accessor (slot 2 get, slot 3 set). */
class SpriteData02113590 {
public:
    virtual ~SpriteData02113590();
    virtual int Get();       /* slot 2 (0x08) */
    virtual int Set(int v);  /* slot 3 (0x0C) */

    int id;  /* 0x4 */
};

struct SpriteRef02113590 {
    void *vtable;      /* 0x0: vtbl_SpriteRef */
    void *dataVtable;  /* 0x4 */
    int id;            /* 0x8 */

    /* (u8 *)this + 4, not &dataVtable: keeps `this` in a register (add r0, r7, #4) */
    SpriteData02113590 *Data() { return (SpriteData02113590 *)((u8 *)this + 4); }
};

/* Player helpers: putting down a carried pet, the friendship penalty for a thrown item that did not
   land on a valid target (litter; Player_ApplyLitterPenalty), step events. */

extern "C" {

extern Item s_EmptyItem;  /* the empty item */
SpriteRef02113590 *SpriteRef_Init(SpriteRef02113590 *self, int id);
SpriteRef02113590 *SpriteRef_Destroy(SpriteRef02113590 *self);
int GameVar_Get(int id);
u32 _Z18Pedometer_GetStepsv(void);
u32 GameCounter32_Get(int i);
void GameCounter32_Add(int i, int n);
EntityPos *Entity_GetPos(Entity *self);
void Entity_SetMap(Entity *self, int map);
void Entity_SetPixelPos(Entity *self, int x, int y);
void Player_SetAnim(Player *self, int dir, int anim, int a3);
void Player_SetAction(Player *self, int state);
void Player_SetNextAction(Player *self, int value);
Entity *FieldScene_GetEntity(PlayerScene *scene, int id);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
}

BOOL GetEventFlag(u32 id);

extern "C" {

// 0x02113418
void Player_ReleaseCarriedPet(Player *self) {
    if (self->data->held.id == 0x191) {
        self->data->unk18 = -1;
        Entity_SetPixelPos(FieldScene_GetEntity(self->scene, 0x35), 0x290, 0x218);
        Entity_SetMap(FieldScene_GetEntity(self->scene, 0x35), 1);
        g_GameData->sub5E64.recs[1].unkC = 0;
        self->data->held = s_EmptyItem;
        int dir = Entity_GetPos(self)->dir;
        Player_SetAnim(self, dir, 0, 0);
        Player_SetAction(self, 0);
        Player_SetNextAction(self, 0x22);
    } else if (self->data->held.id == 0x190) {
        self->data->unk18 = -1;
        Entity_SetPixelPos(FieldScene_GetEntity(self->scene, 0x36), 0x290, 0x218);
        Entity_SetMap(FieldScene_GetEntity(self->scene, 0x36), 1);
        g_GameData->sub5E64.recs[1].unkC = 0;
        self->data->held = s_EmptyItem;
        int dir = Entity_GetPos(self)->dir;
        Player_SetAnim(self, dir, 0, 0);
        Player_SetAction(self, 0);
        Player_SetNextAction(self, 0x22);
    }
    self->prevAction = self->action;
}

// 0x02113590
void Player_ApplyLitterPenalty(Player *self) {
    if (self->litterPenaltyDue == 0) {
        return;
    }
    self->litterPenaltyDue = 0;
    switch (Entity_GetPos(self)->map) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9: {
        for (u16 id = 1; id < 0x34; id++) {
            if ((id == 1 || (u16)(id + 0xffdf) <= 1) && !GetEventFlag(0x253) && !GetEventFlag(0x254) &&
                !GetEventFlag(0x255) && !GetEventFlag(0x256) && !GetEventFlag(0x257) &&
                !GetEventFlag(0x25b) && !GetEventFlag(0x25a) && !GetEventFlag(0x259) &&
                !GetEventFlag(0x258)) {
                continue;
            }
            if ((u16)(id + 0xffdd) <= 9 && !GameVar_Get(100)) {
                continue;
            }
            NpcRef(id).AddFriendship(-1);
            NpcRef(id).AddAffection(-200);
        }
        break;
    }
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        NpcRef(5).AddFriendship(-5);
        NpcRef(6).AddFriendship(-5);
        NpcRef(7).AddFriendship(-5);
        NpcRef(7).AddAffection(-500);
        break;
    case 16:
        NpcRef(0x33).AddFriendship(-5);
        NpcRef(0x33).AddAffection(-500);
        break;
    case 17:
    case 18:
        NpcRef(8).AddFriendship(-5);
        NpcRef(0xc).AddFriendship(-5);
        NpcRef(9).AddFriendship(-5);
        break;
    case 19:
    case 20:
        NpcRef(0xa).AddFriendship(-5);
        NpcRef(0xb).AddFriendship(-5);
        break;
    case 21:
        NpcRef(0x13).AddFriendship(-5);
        break;
    case 22:
    case 23:
    case 24:
        NpcRef(0x19).AddFriendship(-5);
        NpcRef(3).AddFriendship(-5);
        NpcRef(3).AddAffection(-500);
        break;
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
        NpcRef(0x11).AddFriendship(-5);
        NpcRef(0x12).AddFriendship(-5);
        NpcRef(4).AddFriendship(-5);
        NpcRef(4).AddAffection(-500);
        break;
    case 34:
        NpcRef(0x1b).AddFriendship(-5);
        NpcRef(0x1c).AddFriendship(-5);
        break;
    case 35:
        NpcRef(0x17).AddFriendship(-5);
        break;
    case 36:
    case 37:
        NpcRef(0x16).AddFriendship(-5);
        break;
    case 38:
        NpcRef(0x18).AddFriendship(-5);
        break;
    case 39:
    case 40:
    case 41:
        NpcRef(0x10).AddFriendship(-5);
        NpcRef(0xf).AddFriendship(-5);
        NpcRef(2).AddFriendship(-5);
        NpcRef(2).AddAffection(-500);
        break;
    case 42:
        NpcRef(0x14).AddFriendship(-5);
        break;
    case 43:
        NpcRef(0x21).AddFriendship(-5);
        NpcRef(0x22).AddFriendship(-5);
        break;
    case 44:
        NpcRef(0xd).AddFriendship(-5);
        NpcRef(0xe).AddFriendship(-5);
        NpcRef(0xe).AddAffection(-500);
        break;
    case 45:
    case 46: {
        SpriteRef02113590 ref;
        SpriteRef02113590 *p = &ref;
        int delta;
        for (u16 id = 0x53; id < 0xaf; id++) {
            SpriteRef_Init(p, id);
            if (g_GameData->accessory == 0x133) {
                switch (g_GameData->accessoryVariant) {
                case 0:
                    delta = 5;
                    break;
                case 1:
                    delta = -6;
                    break;
                case 2:
                    delta = -7;
                    break;
                case 3:
                    delta = -10;
                    break;
                }
            } else {
                delta = -5;
            }
            p->Data()->Set(delta + p->Data()->Get());
            p->Data()->Get();
            SpriteRef_Destroy(p);
        }
        break;
    }
    }
    if (self->scene->runner.context != 0) {
        return;
    }
    u32 steps;
    u32 m;
    int flag;
    flag = 0x344;
    GameCounter32_Add(0, 1);
    steps = GameCounter32_Get(0);
    for (m = 10; m < 1000000000; m *= 10, flag++) {
        if (steps >= m && !GetEventFlag(flag)) {
            ScriptMgr_RunScript(&self->scene->runner, flag, 0, 0, 0, 0, 0, 0, 0);
            return;
        }
    }
}

// 0x02113cd8
void Player_CheckStepMilestone(Player *self) {
    u32 steps = _Z18Pedometer_GetStepsv();
    int script = -1;
    if (self->scene->runner.context != 0) {
        return;
    }
    if (steps >= 1000000000) {
        script = 0x319;
    } else if (steps >= 100000000) {
        script = 0x318;
    } else if (steps >= 10000000) {
        script = 0x317;
    } else if (steps >= 1000000) {
        script = 0x316;
    } else if (steps >= 100000) {
        script = 0x315;
    } else if (steps >= 10000) {
        script = 0x314;
    }
    if (script == -1) {
        return;
    }
    if (GetEventFlag(script)) {
        return;
    }
    ScriptMgr_RunScript(&self->scene->runner, script, 0, 0, 0, 0, 0, 0, 0);
}

}  // extern "C"
