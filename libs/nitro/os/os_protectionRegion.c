// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_protectionRegion.h"

// 0x021394b0
asm void OS_SetProtectionRegion1(u32 param)
{
    mcr p15, 0x0, r0, c6, c1, 0x0 //Protection Unit Data Region 1
    bx lr
}

// 0x021394b8
asm void OS_SetProtectionRegion2(u32 param)
{
    mcr p15, 0x0, r0, c6, c2, 0x0 //Protection Unit Data Region 2
    bx lr
}
