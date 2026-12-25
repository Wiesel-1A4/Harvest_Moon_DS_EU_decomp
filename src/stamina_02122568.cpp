// Player stamina (GameData::unkD, at most GameData::unkE) changes, and the stamina modifier of
// accessory 0x137.

#include "game/GameData.h"

extern "C" {

extern const s8 s_Stamina_AddByKind_0[] = {-2, 0x32, 7, 1, 1, -1, 0, 0};  /* stamina change per event kind */
extern GameData *g_GameData;
int Item_GetStaminaById(int item);
s16 Stamina_AccessoryDelta(s16 delta);

/* Changes the stamina by the amount of event kind `kind` (clamped to 0..unkE). */
// 0x02122568
void Stamina_AddByKind(int kind) {
    GameData *gd = g_GameData;
    s16 v = gd->stamina + Stamina_AccessoryDelta(s_Stamina_AddByKind_0[kind]);
    if (gd->maxStamina < v) {
        v = gd->maxStamina;
    }
    if (v < 0) {
        v = 0;
    }
    gd->stamina = v;
}

/* Changes the stamina by the value Item_GetStaminaById gives for an item (eating). */
// 0x021225b4
void Stamina_AddFood(int item) {
    GameData *gd = g_GameData;
    s16 v = gd->stamina + Stamina_AccessoryDelta(Item_GetStaminaById(item));
    if (gd->maxStamina < v) {
        v = gd->maxStamina;
    }
    if (v < 0) {
        v = 0;
    }
    gd->stamina = v;
}

/* Changes the stamina by `delta`. */
// 0x02122600
void Stamina_Add(s16 delta) {
    GameData *gd = g_GameData;
    s16 v = gd->stamina + Stamina_AccessoryDelta(delta);
    if (gd->maxStamina < v) {
        v = gd->maxStamina;
    }
    if (v < 0) {
        v = 0;
    }
    gd->stamina = v;
}

/* Losses (delta < 0) changed by the variant of accessory 0x137 when it is equipped. */
// 0x02122640
s16 Stamina_AccessoryDelta(s16 delta) {
    GameData *gd = g_GameData;
    if (gd->accessory != 0x137) {
        return delta;
    }
    if (delta >= 0) {
        return delta;
    }
    switch (gd->accessoryVariant) {
    case 0:
        return delta - 2;
    case 1:
        return delta + 1;
    case 2:
        return delta + 2;
    case 3:
        return delta / 2;
    }
    return delta;
}

}  // extern "C"
