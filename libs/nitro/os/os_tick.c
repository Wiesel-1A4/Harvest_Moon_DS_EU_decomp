// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_tick.h"
#include "nitro/OS_interrupt.h"
#include "nitro/OS_timer.h"
#include "nitro/OS_system.h"

// static .bss of this file (dsd: data_022bf3c0; mwcc addresses statics relative to the section)
extern struct Dp_data_022bf3c0 {
    u16 OSi_UseTick;
    BOOL OSi_NeedResetTimer;
} data_022bf3c0;
#define OSi_UseTick         data_022bf3c0.OSi_UseTick
#define OSi_NeedResetTimer  data_022bf3c0.OSi_NeedResetTimer

extern vu64 OSi_TickCounter;

static void OSi_CountUpTick(void);

// 0x021396d8
void OS_InitTick(void)
{
    if (OSi_UseTick)
    {
        return;
    }
    OSi_UseTick = 1;
    OSi_SetTimerReserved(0);
    OSi_TickCounter = 0;
    reg_OS_TM0CNT_H = 0;
    reg_OS_TM0CNT_L = 0;
    reg_OS_TM0CNT_H = 0xc1;
    OS_SetIrqFunction(8, OSi_CountUpTick);
    (void)OS_EnableIrqMask(8);
    OSi_NeedResetTimer = FALSE;
}

// 0x02139754
static void OSi_CountUpTick(void)
{
    OSi_TickCounter++;

    if (OSi_NeedResetTimer)
    {
        OS_SetTimerControl(OS_TIMER_0, 0);
        OS_SetTimerCount(OS_TIMER_0, 0);
        OS_SetTimerControl(OS_TIMER_0, OSi_TICK_TIMERCONTROL);

        OSi_NeedResetTimer = FALSE;
    }

    OSi_EnterTimerCallback(OS_TIMER_0, (void (*)(void *))OSi_CountUpTick, 0);
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
vu64 OSi_TickCounter;
struct Dp_data_022bf3c0 data_022bf3c0;
