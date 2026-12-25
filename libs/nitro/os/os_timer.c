// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_timer.h"
#include "nitro/function_target.h"

extern u16 OSi_TimerReserved;

// 0x021396bc
void OSi_SetTimerReserved(s32 timerNum)
{
    OSi_TimerReserved |= (1 << timerNum);
}

/* .bss of the TU, in address order [DP2]. */
u16 OSi_TimerReserved;
