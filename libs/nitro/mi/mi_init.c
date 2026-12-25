// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/MI_init.h"
#include "nitro/types.h"
#include "nitro/MI_dma.h"
#include "nitro/MI_wram.h"

// 0x0213a32c
void MI_Init(void)
{
    MI_SetWramBank(MI_WRAM_ARM7_ALL);
    MI_StopDma(0);
}
