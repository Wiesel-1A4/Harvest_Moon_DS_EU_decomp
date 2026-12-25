// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_valarm.h"
#include "nitro/OS_interrupt.h"

struct OSiVAlarmQueue
{
    OSVAlarm *head;
    OSVAlarm *tail;
};
extern struct OSiVAlarmQueue OSi_VAlarmQueue;

extern u16 OSi_UseVAlarm;

extern s32 OSi_VFrameCount;
extern s32 OSi_PreviousVCount;

// 0x021397c4
void OS_InitVAlarm(void)
{
    if (!OSi_UseVAlarm)
    {
        OSi_UseVAlarm = TRUE;

        OSi_VAlarmQueue.head = NULL;
        OSi_VAlarmQueue.tail = NULL;

        (void)OS_DisableIrqMask(OS_IE_V_COUNT);

        OSi_VFrameCount = 0;
        OSi_PreviousVCount = 0;
    }
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
struct OSiVAlarmQueue OSi_VAlarmQueue;
s32 OSi_VFrameCount;
s32 OSi_PreviousVCount;
u16 OSi_UseVAlarm;
