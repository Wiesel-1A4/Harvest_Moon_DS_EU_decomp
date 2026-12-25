#include "game/GameData.h"
#include "game/MinMax.h"

/* GameData+0x7420 bits 9-15 (0..99). */

extern "C" {

extern const u16 s_Tool6Level_Set_0;  /* 0 (constants defined at the end of the file) */
extern const u16 s_Player_OnToolUse_1;  /* 99 (also read by player_020fe49c.cpp) */
extern GameData *g_GameData;

int Tool6Level_Get();
void Tool6Level_Set(int value);

// 0x020bb540
int Tool6Level_Get() {
    return g_GameData->sub7420.bits0.tool6Level;
}

// 0x020bb560
int Tool6Level_Add(int amount) {
    Tool6Level_Set(amount + Tool6Level_Get());
    return Tool6Level_Get();
}

// 0x020bb57c
void Tool6Level_Set(int value) {
    u16 v = value;
    GameData *gd = g_GameData;
    gd->sub7420.bits0.tool6Level = Clamp<u16>(v, s_Tool6Level_Set_0, s_Player_OnToolUse_1);
}

}  // extern "C"

extern "C" const u16 s_Tool6Level_Set_0 = 0;
extern "C" const u16 s_Player_OnToolUse_1 = 99;
extern "C" const u16 data_02154628 = 0xff;  /* not referenced by any code */
