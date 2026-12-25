// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_vramExclusive.h"
#include "nitro/OS_system.h"

extern u32 OSi_vramExclusive;
extern u16 OSi_vramLockId[9];

static u32 OsCountZeroBits(register u32 bitmap);

// 0x021399c4
void OSi_InitVramExclusive(void)
{
    OSi_vramExclusive = 0x0000;

    for (s32 i = 0; i < 9; i++)
    {
        OSi_vramLockId[i] = 0;
    }
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
u32 OSi_vramExclusive;
u16 OSi_vramLockId[9];
