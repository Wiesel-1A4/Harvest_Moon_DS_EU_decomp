// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation (OS_IsRunOnEmulator); the console type
// detection differs in SDK 3.0 and was written from the binary.
#include "nitro/OS_emulator.h"
#include "nitro/OS_spinLock.h"
#include "nitro/OS_system.h"
#include "nitro/mmap.h"

#define OSi_CONSOLE_ENSATA      0x10000000
#define OSi_CONSOLE_ISDEBUGGER  0x20000000
#define OSi_CONSOLE_ISEMULATOR  0x40000000
#define OSi_CONSOLE_NITRO       0x80000000
#define OSi_CONSOLE_DEV_CTRDG   0x01000000
#define OSi_CONSOLE_DEV_CARD    0x02000000

#define OSi_CHECK_DEBUGGER_BUF1 (HW_MAIN_MEM + 0x007ff814)
#define OSi_CHECK_DEBUGGER_BUF2 (HW_MAIN_MEM + 0x007ffc14)
#define OSi_MMEMCHECKER_SUB     (HW_MAIN_MEM + 0x007ffffa)

#define OSi_MAINP_LOCKED_FLAG   0x40

// u32 OSi_ConsoleTypeCache = 0xffffffff; (.data, dsd: data_021bf4bc)
extern u32 data_021bf4bc;
#define OSi_ConsoleTypeCache data_021bf4bc

static u32 OSi_GetDeviceType(void);
static BOOL OSi_IsRunOnDebugger(void);

// 0x02138c34
BOOL OS_IsRunOnEmulator(void)
{
    return FALSE;
}

// 0x02138c3c
u32 OS_GetConsoleType(void)
{
    if (OSi_ConsoleTypeCache == 0xffffffff)
    {
        u32 type = OSi_GetDeviceType();

        if (OS_IsRunOnEmulator())
        {
            type |= OSi_CONSOLE_ENSATA;
        }
        else if (OSi_IsRunOnDebugger())
        {
            type |= OSi_CONSOLE_ISEMULATOR;
        }
        else if (type & OSi_CONSOLE_DEV_CTRDG)
        {
            type |= OSi_CONSOLE_ISDEBUGGER;
        }
        else
        {
            type |= OSi_CONSOLE_NITRO;
        }
        OSi_ConsoleTypeCache = type | *(u16 *)OSi_MMEMCHECKER_SUB;
    }
    return OSi_ConsoleTypeCache;
}

// 0x02138cb0
static u32 OSi_GetDeviceType(void)
{
    BOOL done = FALSE;
    u16 lockId = (u16)OS_GetLockID();
    s32 lockResult;
    OSIntrMode enabled;
    u32 type = 0;

    do
    {
        lockResult = -1;
        enabled = OS_DisableInterrupts();

        if ((OS_ReadOwnerOfLockWord((OSLockWord *)HW_CTRDG_LOCK_BUF) & OSi_MAINP_LOCKED_FLAG)
            || (lockResult = OS_TryLockCartridge(lockId)) == 0)
        {
            if (*(u32 *)HW_CTRDG_ROM == 0x544e494e && *(u32 *)(HW_CTRDG_ROM + 4) == 0x4f444e45)
            {
                type = OSi_CONSOLE_DEV_CTRDG;
            }
            else
            {
                type = OSi_CONSOLE_DEV_CARD;
            }
            if (lockResult == 0)
            {
                (void)OS_UnlockCartridge(lockId);
                done = TRUE;
            }
        }
        (void)OS_RestoreInterrupts(enabled);
    } while (!done);

    return type;
}

// 0x02138d5c
static BOOL OSi_IsRunOnDebugger(void)
{
    u16 *buf = (*(u16 *)HW_CHECK_DEBUGGER_SW == 0) ? (u16 *)OSi_CHECK_DEBUGGER_BUF1
                                                    : (u16 *)OSi_CHECK_DEBUGGER_BUF2;
    return (*buf == 1) ? TRUE : FALSE;
}

/* .data of the TU [DP2]. */
u32 data_021bf4bc = 0xffffffff;  /* OSi_ConsoleTypeCache: not read yet */
