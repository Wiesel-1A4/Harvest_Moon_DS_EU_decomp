// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/SND_main.h"
#include "nitro/SND_command.h"
#include "nitro/SND_alarm.h"

#include "nitro/types.h"
#include "nitro/OS_mutex.h"

extern struct OSMutex sSndMutex;
extern s32 sSndInitialized;

// 0x0213a6fc
void SND_Init(void) {
    if (sSndInitialized)
        return;
    sSndInitialized = 1;
    OS_InitMutex(&sSndMutex);
    SND_CommandInit();
    SND_AlarmInit();
}

// 0x0213a734
void SNDi_LockMutex(void) {
    OS_LockMutex(&sSndMutex);
}

// 0x0213a748
void SNDi_UnlockMutex(void) {
    OS_UnlockMutex(&sSndMutex);
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
u32 s_unk022bf41c[1];
struct OSMutex sSndMutex;
s32 sSndInitialized;
