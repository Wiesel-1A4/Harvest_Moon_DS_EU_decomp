#ifndef GAME_CLOCKHUD_H
#define GAME_CLOCKHUD_H

#include "types.h"

/*
 * Field clock display (src/clock_hud_0212119c.cpp, src/clock_hud_02121874.cpp): season, day, weekday
 * and time drawn as BG tiles into the screen at 0x06003500 (rows from 0x0600356A / 0x060035AA),
 * slid in/out with window 0 and BG3 offsets. State g_ClockHud (0xC bytes).
 */
struct ClockHud {
    u8 mode;       /* 0x0: 0, 1, 2 (per-frame handlers ClockHud_DrawSteps / ClockHud_DrawStamina / ClockHud_UpdateFriendPanel), 4 */
    u8 prevMode;   /* 0x1 */
    u8 flags;      /* 0x2: bit 0 shown, bit 1 BG3 slide (bit 2 direction), bit 3 window slide (bit 4 direction), bit 5 */
    u8 slide;      /* 0x3: BG3 slide step (0..10, s_ClockHud_ApplyScroll_0) */
    u8 window;     /* 0x4: window slide step (0..8, s_ClockHud_ApplyScroll_1) */
    u8 pad5[3];
    u32 unk8;      /* 0x8 */
};

typedef char __check_ClockHud_size[(sizeof(ClockHud) == 0xC) ? 1 : -1];

extern "C" ClockHud g_ClockHud;

/* BG tile rows of the display. */
#define CLOCKHUD_DATE ((u16 *)0x0600356A)
#define CLOCKHUD_TIME ((u16 *)0x060035AA)

#define REG_DISPCNT_HUD (*(volatile u32 *)0x04000000)

#endif
