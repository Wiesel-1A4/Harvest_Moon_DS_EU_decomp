#include "game/GameData.h"

u32 AddMoney(int amount);

#include "game/GameData.h"
#include "game/Containers.h"
#include "game/npc.h"

struct ScriptRunner;
/* Scene passed to the shipment bookkeeping: script runner at +8, busy flag at +0x368. */
struct ShipScene {
    u8 pad0[8];
    u8 runner[0x360];      /* 0x008 */
    int unk368;            /* 0x368 */
};
/* s_ShipIds: shipped-item ids for the 300 / 100000 milestones, -1 terminated (0x98 bytes). */
struct ShipIdList {
    int v[38];
};

u32 Shipment_GetCount(int item);
void Shipment_Record(int type, int item, int variant, unsigned int num);
BOOL GetEventFlag(unsigned int id);
int Item_GetSellPrice(int item);

extern "C" {

extern const ShipIdList s_ShipIds_Script;
extern GameData *g_GameData;
int Shipment_GetItemId(int i);
int Item_GetFlagB(int item);
void _Z8AddMoneyi(void);
BOOL GameFlag_Test(int flag);
void GameFlag_Set(int flag);
void GameFlag_Clear(int flag);
void ScriptMgr_RunScript(void *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);

// 0x020b7fa0
int Shipment_ShipItemScript(UnkFD0 *bin, Item *item, int type, ShipScene *scene, u8 quiet) {
    u32 count;
    int id = item->id;
    int variant = item->variant;
    u8 num = item->unk3;
    count = 0;
    int ret;
    int i;
    int flag;
    Shipment_Record(type, id, variant, item->unk3);
    if (type == 0) {
        u32 add;
        if (id >= 0x166 && id <= 0x178) {
            add = num * ((variant + 1) * Item_GetSellPrice(id));
        } else if (id >= 0x2b && id <= 0x30) {
            add = num * ((variant + 1) * Item_GetSellPrice(id));
        } else {
            add = num * ((variant + 1) * (variant + 1) * Item_GetSellPrice(id));
        }
        bin->pendingIncome += add;
        if (bin->pendingIncome > 1000000000) {
            bin->pendingIncome = 1000000000;
        }
    } else if (type == 1) {
        u32 value = 0;
        if (Item_GetFlagB(id) == 0) {
            if (id == 0x1f) {
                value = 10000;
            } else if (id == 0x20) {
                value = 1000000;
            } else {
                int price = Item_GetSellPrice(id) + Item_GetSellPrice(id) / 2;
                if (id >= 0x166 && id <= 0x178) {
                    value = num * (price * (variant + 1));
                } else if (id >= 0x2b && id <= 0x30) {
                    value = num * (price * (variant + 1));
                } else {
                    value = num * (price * ((variant + 1) * (variant + 1)));
                }
            }
        } else if (Item_GetFlagB(id) == 1) {
            value = 1;
        } else if (Item_GetFlagB(id) == 2) {
            value = 0x32;
        }
        bin->pendingIncome += value;
        if (bin->pendingIncome > 1000000000) {
            bin->pendingIncome = 1000000000;
        }
    }
    u32 total = 0;
    for (i = 0; i < 0x112; i++) {
        total += Shipment_GetCount(i);
    }
    if (!(ret = GameFlag_Test(0x754))) {
        if (total >= 100) {
            GameFlag_Set(0x754);
            NpcRef ref(2);
            ret = ref.AddAffection(2500);
        }
    } else if (!(ret = GameFlag_Test(0x755))) {
        if (total >= 500) {
            GameFlag_Set(0x755);
            NpcRef ref(2);
            ret = ref.AddAffection(2500);
        }
    } else if (!(ret = GameFlag_Test(0x756))) {
        if (total >= 1000) {
            GameFlag_Set(0x756);
            NpcRef ref(2);
            ret = ref.AddAffection(2500);
        }
    } else if (!(ret = GameFlag_Test(0x757))) {
        if (total >= 3000) {
            GameFlag_Set(0x757);
            NpcRef ref(2);
            ret = ref.AddAffection(2500);
        }
    } else if (!(ret = GameFlag_Test(0x758))) {
        if (total >= 5000) {
            GameFlag_Set(0x758);
            NpcRef ref(2);
            ret = ref.AddAffection(2500);
        }
    }
    if (quiet) {
        return ret;
    }
    if (GameFlag_Test(0x798)) {
        return 0;
    }
    if (scene->unk368 != 0) {
        return 0;
    }
    for (i = 0; i < 0x112; i++) {
        if (id == Shipment_GetItemId(i)) {
            count = Shipment_GetCount(i);
        }
    }
    if (count >= 10000 && !GameFlag_Test(flag = i + 0x799)) {
        GameFlag_Set(flag);
        ScriptMgr_RunScript(&scene->runner, 0x31a, id, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (count >= 100000 && !GameFlag_Test(flag = i + 0x8ab)) {
        GameFlag_Set(flag);
        ScriptMgr_RunScript(&scene->runner, 0x31b, id, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (count >= 1000000 && !GameFlag_Test(flag = i + 0x9bd)) {
        GameFlag_Set(flag);
        ScriptMgr_RunScript(&scene->runner, 0x31c, id, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (count >= 10000000 && !GameFlag_Test(flag = i + 0xacf)) {
        GameFlag_Set(flag);
        ScriptMgr_RunScript(&scene->runner, 0x31d, id, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (count >= 100000000 && !GameFlag_Test(flag = i + 0xbe1)) {
        GameFlag_Set(flag);
        ScriptMgr_RunScript(&scene->runner, 0x31e, id, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (count >= 1000000000 && !GameFlag_Test(flag = i + 0xcf3)) {
        GameFlag_Set(flag);
        ScriptMgr_RunScript(&scene->runner, 0x31f, id, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    BOOL all = TRUE;
    for (i = 0; i < 0x112; i++) {
        if (Shipment_GetCount(i) == 0) {
            all = FALSE;
            break;
        }
    }
    if (!GetEventFlag(800) && all) {
        ScriptMgr_RunScript(&scene->runner, 800, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (GameFlag_Test(0x795)) {
        GameFlag_Clear(0x795);
        if (!GetEventFlag(0x52)) {
            ScriptMgr_RunScript(&scene->runner, 0x52, 0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
    }
    total = 0;
    for (i = 0; i < 0x112; i++) {
        total += Shipment_GetCount(i);
    }
    if (id == 0xe7 && !GetEventFlag(0x53)) {
        ScriptMgr_RunScript(&scene->runner, 0x53, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (id == 0xec && !GetEventFlag(0x54)) {
        ScriptMgr_RunScript(&scene->runner, 0x54, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (id == 0xf1 && !GetEventFlag(0x55)) {
        ScriptMgr_RunScript(&scene->runner, 0x55, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (total >= 1000 && !GetEventFlag(0x4c)) {
        ScriptMgr_RunScript(&scene->runner, 0x4c, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (total >= 5000 && !GetEventFlag(0x4d)) {
        ScriptMgr_RunScript(&scene->runner, 0x4d, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (total >= 10000 && !GetEventFlag(0x4e)) {
        ScriptMgr_RunScript(&scene->runner, 0x4e, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (total >= 30000 && !GetEventFlag(0x4f)) {
        ScriptMgr_RunScript(&scene->runner, 0x4f, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    if (total >= 50000 && !GetEventFlag(0x50)) {
        ScriptMgr_RunScript(&scene->runner, 0x50, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    total = 0;
    if (id == 0x16f || id == 0x170 || id == 0x171 || id == 0x172 || id == 0x173 || id == 0x174 || id == 0x176 ||
        id == 0x177 || id == 0x178 || (u32)(id - 0x2e) <= 2) {
        total += Shipment_GetCount(0x19);
        total += Shipment_GetCount(0x1a);
        total += Shipment_GetCount(0x1b);
        total += Shipment_GetCount(0x1c);
        total += Shipment_GetCount(0x1d);
        total += Shipment_GetCount(0x1e);
        total += Shipment_GetCount(0x22);
        total += Shipment_GetCount(0x23);
        total += Shipment_GetCount(0x24);
        total += Shipment_GetCount(0x34);
        total += Shipment_GetCount(0x35);
        total += Shipment_GetCount(0x36);
        if (total >= 300 && !GetEventFlag(0x78)) {
            ScriptMgr_RunScript(&scene->runner, 0x78, 0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
        if (total >= 500 && !GetEventFlag(0x79)) {
            ScriptMgr_RunScript(&scene->runner, 0x79, 0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
        if (total >= 1000 && !GetEventFlag(0x7a)) {
            ScriptMgr_RunScript(&scene->runner, 0x7a, 0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
    }
    ShipIdList ids = s_ShipIds_Script;
    for (i = 0;; i++) {
        int crop = ids.v[i];
        if (crop == -1) {
            break;
        }
        if (Shipment_GetCount(crop) >= 300 && !GetEventFlag(0xb0)) {
            ScriptMgr_RunScript(&scene->runner, 0xb0, 0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
        if (Shipment_GetCount(crop) >= 100000 && !GetEventFlag(0xb5)) {
            ScriptMgr_RunScript(&scene->runner, 0xb5, 0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}

/* Pays out GameData::shipment.unk4 (times shipment.unk8, capped at 1e9) and resets both. */
// 0x020b8bd0
void Money_PayPendingIncome() {
    GameData *gd = g_GameData;
    if (gd->shipment.incomeMultiplier != 0) {
        u32 v = gd->shipment.pendingIncome * gd->shipment.incomeMultiplier;
        gd->shipment.pendingIncome = v;
        if (v > MONEY_MAX) {
            gd->shipment.pendingIncome = MONEY_MAX;
        }
    }
    AddMoney(gd->shipment.pendingIncome);
    gd->shipment.pendingIncome = 0;
    gd->shipment.incomeMultiplier = 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const ShipIdList s_ShipIds_Script = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 34, 35, 36, 15, 16, 17, 18, 19, 52, 53, 54, -1 },
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
