// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/MI_wram.h"

#include "nitro/types.h"
#include "nitro/registers.h"

// 0x02139a14
void MI_SetWramBank(MIWram cnt)
{
    reg_GX_VRAMCNT_WRAM = (u8)cnt;
}
