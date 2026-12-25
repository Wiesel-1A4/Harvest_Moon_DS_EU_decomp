// Stamina cost of using a tool (called by the player code, src/player_020fe49c.cpp).

#include "game/GameData.h"

extern "C" {

/* Stamina change per tool 0..5 and charge level 0..6 ([tool * 7 + level]), variant flag 0/1. */
extern const s8 s_Stamina_UseTool_0[][2];
extern GameData *g_GameData;
BOOL GameFlag_Test(int flag);
s16 Stamina_AccessoryDelta(s16 delta);

/*
 * Lowers the stamina (GameData::unkD, clamped to 0..unkE) for using tool `tool` with charge
 * level `level`; `variant` is 1 for the variant 6 tools. The `const` pointer puts it into r4.
 */
// 0x021226c8
void Stamina_UseTool(int tool, int variant, int level) {
    GameData *const gd = g_GameData;
    s16 delta = 0;
    s16 stamina = gd->stamina;
    if (tool <= 5) {
        delta = Stamina_AccessoryDelta(s_Stamina_UseTool_0[tool * 7 + level][variant]);
    } else if (tool >= 0xc7) {
        delta = Stamina_AccessoryDelta(delta - 2);
    } else {
        switch (tool) {
        case 6:
            delta = Stamina_AccessoryDelta(delta - 8);
            break;
        case 7:
            delta = Stamina_AccessoryDelta(delta - 4);
            break;
        case 8:
            delta = Stamina_AccessoryDelta(delta - 5);
            break;
        case 9:
            delta = GameFlag_Test(0x76b) ? Stamina_AccessoryDelta(-4) : 0;
            break;
        case 10:
            delta = Stamina_AccessoryDelta(delta - 4);
            break;
        case 12:
            delta = Stamina_AccessoryDelta(delta - 2);
            break;
        case 0x1d:
            delta = GameFlag_Test(0x76b) ? Stamina_AccessoryDelta(-4) : 0;
            break;
        case 0x1e:
            delta = GameFlag_Test(0x76b) ? Stamina_AccessoryDelta(-4) : 0;
            break;
        }
    }
    stamina += delta;
    if (gd->maxStamina < stamina) {
        stamina = gd->maxStamina;
    }
    if (stamina < 0) {
        stamina = 0;
    }
    gd->stamina = stamina;
}

}  // extern "C"

/* .rodata of the TU, defined after the functions (an initialiser seen before a use is folded). */
extern "C" const s8 s_Stamina_UseTool_0[][2] = {
    {-2, -10}, {-4, -20}, {-5, -25}, {-8, -40},
    {-10, -50}, {-20, -100}, {-10, 0}, {-2, -2},
    {-2, -2}, {-2, -2}, {-2, -2}, {-2, -2},
    {-2, -2}, {-2, -2}, {-2, -10}, {-4, -20},
    {-5, -25}, {-8, -40}, {-10, -50}, {-15, -100},
    {-20, 0}, {-2, -10}, {-3, -15}, {-4, -20},
    {-5, -25}, {-7, -35}, {-10, -100}, {-40, 0},
    {-2, -10}, {-3, -15}, {-5, -25}, {-7, -35},
    {-10, -50}, {-20, -100}, {-35, 0}, {-2, -10},
    {-4, -20}, {-6, -30}, {-8, -40}, {-10, -50},
    {-20, -100}, {-30, 0}, {0, 0}, {0, 0},
    {2, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {4, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {3, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {6, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {3, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {5, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {4, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {2, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
};
