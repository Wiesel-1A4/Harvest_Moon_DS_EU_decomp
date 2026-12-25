// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/types.h"
#include "nitro/MI_swap.h"


// 0x0213a12c
/*
 * Exchange 32 bits of data between register and memory.
 *
 * The SDK also defines an 8-bit version of this routine,
 * but it is not linked in pokediamond.
 */

asm u32 MI_SwapWord(register u32 setData, register vu32 * destp)
{
    swp setData, setData, [destp]
    bx lr
}
