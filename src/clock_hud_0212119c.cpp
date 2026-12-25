// Field clock display (game/ClockHud.h): per-frame update, slide effects, date and time rows.

#include "types.h"
#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/ClockHud.h"
#include "game/data_table.h"

extern "C" {

extern const u8 s_ClockHudSlideOffsets[];  /* BG3 slide offsets */
extern const u8 s_ClockHudWindowHeights[];  /* window heights */
extern GameData *g_GameData;
BOOL Map_IsIndoors(int map);
int Weather_GetToday(void);
void ClockHud_DrawDate(void);
void ClockHud_DrawTime(void);
void ClockHud_DrawSteps(void);
void ClockHud_DrawStamina(void);
void ClockHud_UpdateFriendPanel(void);
void ClockHud_PutTwoDigits(u16 *dst, int value, int pad);
void ClockHud_ClearPanel(void *screen);
void ClockHud_ShowPanel(int mode, int a);
void ClockHud_SetMode(void);
BOOL ScriptRunner_IsRunning(void *p);

// 0x0212119c
void ClockHud_Update(u8 *self) {
    u8 flags = g_ClockHud.flags;
    if (!(flags & 1)) {
        return;
    }
    if (flags & 8) {
        if (flags & 0x10) {
            if (++g_ClockHud.window >= 8) {
                g_ClockHud.flags = flags & ~8;
                REG_DISPCNT_HUD &= ~0xe000;
            }
        } else if (--g_ClockHud.window == 0) {
            g_ClockHud.flags = flags & ~0x28;
            ClockHud_ClearPanel((void *)0x06003500);
            REG_DISPCNT_HUD &= ~0xe000;
            g_ClockHud.mode = 4;
            if (g_ClockHud.prevMode != 4) {
                ClockHud_SetMode();
                g_ClockHud.prevMode = 4;
            }
        }
    }
    flags = g_ClockHud.flags;
    if (flags & 2) {
        if (flags & 4) {
            if (--g_ClockHud.slide == 0) {
                g_ClockHud.flags = flags & ~2;
            }
        } else if (++g_ClockHud.slide >= 10) {
            g_ClockHud.flags = flags & ~3;
        }
    }
    switch (g_ClockHud.mode) {
    case 0:
        ClockHud_DrawSteps();
        break;
    case 1:
        ClockHud_DrawStamina();
        break;
    case 2:
        if (!(g_ClockHud.flags & 0xa)) {
            ClockHud_UpdateFriendPanel();
            if (!ScriptRunner_IsRunning(self + 8)) {
                ClockHud_ShowPanel(4, 0);
            }
        }
        break;
    }
    ClockHud_DrawTime();
}

/* A game clock accessor that is constructed but not used (its vptr store stays). */
struct DeadClock {
    void *vtable;
    DeadClock() : vtable(vtbl_ClockVar) {}
    ~DeadClock() {}
};

/* Tiles of the display: AM (PM = +2) and the first digit, per language. */
static inline int AmPmTile() {
    return g_GameData->language ? 0x22 : 0x1b;
}
static inline int DigitTile() {
    return g_GameData->language ? 0x27 : 0x20;
}

/* The colon blinks every other minute outside (player map < 10). */
static inline BOOL Blink(int minute) {
    return !Map_IsIndoors(g_GameData->entityPos[0].map) && (minute & 1);
}

/* Window 0 rectangle (NitroSDK G2_SetWnd0Position). */
static inline void SetWnd0(int x1, int y1, int x2, int y2) {
    *(volatile u16 *)0x04000040 = (u16)(((x1 << 8) & 0xff00) | (x2 & 0xff));
    *(volatile u16 *)0x04000044 = (u16)(((y1 << 8) & 0xff00) | (y2 & 0xff));
}

// 0x0212130c
void ClockHud_ApplyScroll(void) {
    u8 flags = g_ClockHud.flags;
    if (flags & 2) {
        s16 v = -s_ClockHudSlideOffsets[g_ClockHud.slide];
        *(volatile u32 *)0x0400001C = (4 & 0x1ff) | (((v - 4) << 16) & 0x1ff0000);
    }
    if (!(flags & 8)) {
        return;
    }
    int h = s_ClockHudWindowHeights[g_ClockHud.window];
    int top = ((0x18 - h) >> 1) + 0xa8;
    int bottom = top + h;
    if (bottom >= 0xc0) {
        bottom = 0xc0;
    }
    SetWnd0(0, top, 0x68, bottom);
}

// 0x021213b8
void ClockHud_Refresh(void) {
    ClockHud_DrawDate();
}

// 0x021213c4
void ClockHud_DrawDate(void) {
    GameClockObj clock;
    u16 *date = CLOCKHUD_DATE;
    int season = clock->GetSeason() * 2 + 10;
    int day = clock->GetDay() + 1;
    date[0] = season;
    date[1] = season + 1;
    ClockHud_PutTwoDigits(date + 2, day, 0);
    date[4] = 0x12;
    date[5] = clock->GetTime() / 36000 % 7 * 2 + 0x14;
    date[6] = clock->GetTime() / 36000 % 7 * 2 + 0x15;
    date[7] = 0x13;
    date[0x21] = (g_GameData->language ? 0x22 : 0x1b) + 1;
    date[0x26] = g_GameData->language ? 0x27 : 0x20;
    int icon = (g_GameData->language ? 0x51 : 0x3d) + Weather_GetToday() * 4;
    date[9] = icon;
    date[10] = icon + 1;
    date[0x29] = icon + 2;
    date[0x2a] = icon + 3;
    ClockHud_DrawTime();
}

// 0x021215b4
void ClockHud_DrawTime(void) {
    GameClockObj clock;
    int hour = clock->GetTime() / 1500 % 24;
    int minute = clock->GetTime() / 25 % 60;
    int ampm = AmPmTile();
    if (hour >= 12) {
        ampm = AmPmTile() + 2;
        hour -= 12;
    }
    u16 *time = CLOCKHUD_TIME;
    time[0] = ampm;
    ClockHud_PutTwoDigits(time + 2, hour, 0);
    time[4] = g_GameData->language ? 0x25 : 0x1e;
    DeadClock clock2;
    if (Blink(minute)) {
        time[4] = 1;
    }
    time[5] = minute / 10 + DigitTile();
    if (hour != 0) {
        return;
    }
    int season = clock->GetSeason() * 2 + 10;
    int day = clock->GetDay() + 1;
    u16 *date = CLOCKHUD_DATE;
    date[0] = season;
    date[1] = season + 1;
    ClockHud_PutTwoDigits(date + 2, day, 0);
    date[5] = clock->GetTime() / 36000 % 7 * 2 + 0x14;
    date[6] = clock->GetTime() / 36000 % 7 * 2 + 0x15;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
struct PatchSetFlag {
    s8 patchSet;
    s8 recordFlag;
};
struct ItemTemplate {
    s16 id;
    s8 variant;
    s8 count;
};
extern "C" {
#pragma explicit_zero_data on
/* Read by src/script_native_game.cpp, not by this file: */
/* Script command 0xA9: a dish of the cooking contest gets rank i (0 best) when its value is above limit i;
   rows 0..5 by utensil (Recipe_GetUtensil), the last table for theme 7 (recipes 0x31..0x3D). */
extern const u8 s_CookContestLimits[][4] = {
    { 100, 70, 50, 30 },
    { 100, 80, 60, 40 },
    {  70, 50, 30, 20 },
};
extern const u8 s_CookContestLimits2[][4] = {  /* rows 3..5 */
    {  80, 60, 40, 20 },
    {  70, 50, 30, 20 },
    {  70, 50, 30, 20 },
};
/* Script command 0xB0: patch set to put on the map and record flag to set. */
extern const PatchSetFlag s_PatchSetFlags[] = {
    { 23, 2 }, { 24, 3 }, { 25, 4 }, { 26, 5 },
};
extern const ItemTemplate s_ScriptItemTemplate = { 0, 0, 1 };
extern const U8Table<4> s_CookContestLimitsTheme7 = { { 100, 80, 60, 40 } };
extern const U8Table<12> s_ClockHudSlideOffsets = { {
     0,  0,  1,  2,  3,  5,  9, 16, 24, 24,  0,  0,
} };
extern const U8Table<8> s_ClockHudWindowHeights = { {
     0,  0,  4,  8, 16, 20, 24, 24,
} };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
