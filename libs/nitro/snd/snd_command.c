// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/SND_alarm.h"
#include "nitro/SND_command.h"
#include "nitro/SND_work.h"
#include "nitro/OS_emulator.h"
#include "nitro/OS_system.h"
#include "nitro/OS_cache.h"
#include "nitro/PXI_fifo.h"

#define SND_CMD_WAIT_QUEUE_COUNT 8

extern struct SNDCommand sCommandArray[SND_CMD_COUNT];
extern struct SNDSharedWork sSharedWork;
extern struct SNDCommand *sWaitingCommandListQueue[SND_CMD_WAIT_QUEUE_COUNT + 1];
extern struct SNDCommand * sReserveList;
extern struct SNDCommand * sReserveListEnd;
extern struct SNDCommand * sFreeListEnd;
extern s32 sWaitingCommandListQueueRead;
extern s32 sWaitingCommandListQueueWrite;
extern s32 sWaitingCommandListCount;
extern u32 sCurrentTag;
extern u32 sFinishedTag;
extern struct SNDCommand * sFreeList;

static void InitPXI(void);
static void RequestCommandProc(void);
static struct SNDCommand *AllocCommand(void);
static BOOL IsCommandAvailable(void);

// SND_CommandInit's loop is neither strength-reduced nor rotated without its entry jump: the
// function matches only at optimization level 2 (the rest of the file is -O4).
#pragma optimization_level 2
// 0x0213a75c
void SND_CommandInit(void) {
    InitPXI();
    sFreeList = sCommandArray;
    for (int i = 0; i < SND_CMD_COUNT - 1; i++) {
        sCommandArray[i].llNext = &sCommandArray[i+1];
    }
    sCommandArray[SND_CMD_COUNT - 1].llNext = NULL;
    sFreeListEnd = &sCommandArray[SND_CMD_COUNT - 1];
    sReserveList = NULL;
    sReserveListEnd = NULL;
    sWaitingCommandListCount = 0;
    sWaitingCommandListQueueRead = 0;
    sWaitingCommandListQueueWrite = 0;
    sCurrentTag = 1;
    sFinishedTag = 0;
    SNDi_SharedWork = &sSharedWork;
    SNDi_InitSharedWork(SNDi_SharedWork);

    struct SNDCommand *cmd = SND_AllocCommand(SND_CMD_FLAG_BLOCK);
    if (cmd == NULL)
        return;

    cmd->id = SND_CMD_SET_SHARED_WORK;
    cmd->arg[0] = (u32)SNDi_SharedWork;
    SND_PushCommand(cmd);
    (void)SND_FlushCommand(SND_CMD_FLAG_BLOCK);
}
#pragma optimization_level reset

// 0x0213a86c
const struct SNDCommand *SND_RecvCommandReply(u32 flags) {
    OSIntrMode oldirq = OS_DisableInterrupts();

    if (flags & SND_CMD_FLAG_BLOCK) {
        u32 tag = SNDi_GetFinishedCommandTag();
        while (sFinishedTag == tag) {
            (void)OS_RestoreInterrupts(oldirq);
            OS_SpinWait(100);
            oldirq = OS_DisableInterrupts();
            tag = SNDi_GetFinishedCommandTag();
        }
    } else {
        u32 tag = SNDi_GetFinishedCommandTag();
        if (sFinishedTag == tag) {
            (void)OS_RestoreInterrupts(oldirq);
            return NULL;
        }
    }

    struct SNDCommand *queueRead = sWaitingCommandListQueue[sWaitingCommandListQueueRead];

    if (++sWaitingCommandListQueueRead > SND_CMD_WAIT_QUEUE_COUNT)
        sWaitingCommandListQueueRead = 0;

    struct SNDCommand *cur = queueRead;
    while (cur->llNext != NULL)
        cur = cur->llNext;

    if (sFreeListEnd != NULL) {
        sFreeListEnd->llNext = queueRead;
    } else {
        sFreeList = queueRead;
    }

    sFreeListEnd = cur;
    sWaitingCommandListCount--;
    sFinishedTag++;

    (void)OS_RestoreInterrupts(oldirq);
    return queueRead;
}

// 0x0213a994
struct SNDCommand *SND_AllocCommand(u32 flags) {
    struct SNDCommand *cmd;
    if (!IsCommandAvailable())
        return NULL;

    cmd = AllocCommand();
    if (cmd != NULL)
        return cmd;

    if ((flags & SND_CMD_FLAG_BLOCK) == 0)
        return NULL;

    if (SND_CountWaitingCommand() > 0) {
        while (SND_RecvCommandReply(SND_CMD_FLAG_NOBLOCK) != NULL) { }

        cmd = AllocCommand();
        if (cmd != NULL)
            return cmd;
    } else {
        (void)SND_FlushCommand(SND_CMD_FLAG_BLOCK);
    }

    RequestCommandProc();
    
    do {
        (void)SND_RecvCommandReply(SND_CMD_FLAG_BLOCK);
        cmd = AllocCommand();
    } while (cmd == NULL);
    return cmd;
}

// 0x0213aa1c
void SND_PushCommand(struct SNDCommand *cmd) {
    OSIntrMode oldirq = OS_DisableInterrupts();

    struct SNDCommand *newend = cmd;
    if (sReserveListEnd == NULL) {
        sReserveList = cmd;
        sReserveListEnd = cmd;
    } else {
        sReserveListEnd->llNext = cmd;
        sReserveListEnd = cmd;
    }

    cmd->llNext = NULL;

    (void)OS_RestoreInterrupts(oldirq);
}

// Like SND_CommandInit, only matches at optimization level 2 (the retry loop keeps its entry jump
// instead of being rotated with a copy of the PXI_SendWordByFifo test).
#pragma optimization_level 2
// 0x0213aa64
BOOL SND_FlushCommand(u32 flags) {
    OSIntrMode oldirq = OS_DisableInterrupts();

    if (sReserveList == NULL) {
        (void)OS_RestoreInterrupts(oldirq);
        return TRUE;
    }

    if (sWaitingCommandListCount >= SND_CMD_WAIT_QUEUE_COUNT) {
        if ((flags & SND_CMD_FLAG_BLOCK) == 0) {
            (void)OS_RestoreInterrupts(oldirq);
            return FALSE;
        }

        do {
            (void)SND_RecvCommandReply(SND_CMD_FLAG_BLOCK);
        } while (sWaitingCommandListCount >= SND_CMD_WAIT_QUEUE_COUNT);
    }

    DC_FlushRange(sCommandArray, sizeof(sCommandArray));

    s32 result = PXI_SendWordByFifo(7, (u32)sReserveList, 0);
    if (result < 0) {
        if ((flags & SND_CMD_FLAG_BLOCK) == 0) {
            (void)OS_RestoreInterrupts(oldirq);
            return FALSE;
        }

        while (PXI_SendWordByFifo(7, (u32)sReserveList, 0) < 0) {
            (void)OS_RestoreInterrupts(oldirq);
            OS_SpinWait(100);
            oldirq = OS_DisableInterrupts();
        }
    }

    if ((flags & SND_CMD_FLAG_IMMEDIATE) != 0) {
        RequestCommandProc();
    }

    sWaitingCommandListQueue[sWaitingCommandListQueueWrite] = sReserveList;

    if (++sWaitingCommandListQueueWrite > SND_CMD_WAIT_QUEUE_COUNT) {
        sWaitingCommandListQueueWrite = 0;
    }

    sReserveList = NULL;
    sReserveListEnd = NULL;
    sWaitingCommandListCount++;
    sCurrentTag++;

    (void)OS_RestoreInterrupts(oldirq);
    return TRUE;
}
#pragma optimization_level reset

// 0x0213abe8
void SND_WaitForCommandProc(u32 tag) {
    if (SND_IsFinishedCommandTag(tag))
        return;

    while (SND_RecvCommandReply(SND_CMD_FLAG_NOBLOCK) != NULL) { }

    if (SND_IsFinishedCommandTag(tag))
        return;

    RequestCommandProc();

    if (SND_IsFinishedCommandTag(tag))
        return;

    do {
        (void)SND_RecvCommandReply(SND_CMD_FLAG_BLOCK);
    } while (SND_IsFinishedCommandTag(tag) == 0);
}

// 0x0213ac54
u32 SND_GetCurrentCommandTag(void) {
    OSIntrMode oldirq = OS_DisableInterrupts();

    u32 retval;
    if (sReserveList == NULL)
        retval = sFinishedTag;
    else
        retval = sCurrentTag;

    (void)OS_RestoreInterrupts(oldirq);
    return retval;
}

// 0x0213ac8c
BOOL SND_IsFinishedCommandTag(u32 tag) {
    OSIntrMode oldirq = OS_DisableInterrupts();

    BOOL result;
    if (tag > sFinishedTag) {
        if (tag - sFinishedTag < 0x80000000)
            result = FALSE;
        else
            result = TRUE;
    } else {
        if (sFinishedTag - tag < 0x80000000)
            result = TRUE;
        else
            result = FALSE;
    }

    (void)OS_RestoreInterrupts(oldirq);
    return result;
}

// 0x0213acdc
s32 SND_CountFreeCommand(void) {
    OSIntrMode oldirq = OS_DisableInterrupts();
    
    s32 count = 0;
    for (struct SNDCommand *cmd = sFreeList; cmd != NULL; cmd = cmd->llNext)
        count++;

    (void)OS_RestoreInterrupts(oldirq);
    return count;
}

// 0x0213ad18
s32 SND_CountReservedCommand(void) {
    OSIntrMode oldirq = OS_DisableInterrupts();
    
    s32 count = 0;
    for (struct SNDCommand *cmd = sReserveList; cmd != NULL; cmd = cmd->llNext)
        count++;

    (void)OS_RestoreInterrupts(oldirq);
    return count;
}

// 0x0213ad54
s32 SND_CountWaitingCommand(void) {
    return SND_CMD_COUNT - SND_CountFreeCommand() - SND_CountReservedCommand();
}

// 0x0213ad70
static void PxiFifoCallback(PXIFifoTag tag, u32 data, BOOL) {
#pragma unused (tag)
    OSIntrMode oldirq = OS_DisableInterrupts();
    SNDi_CallAlarmHandler((s32)data);
    (void)OS_RestoreInterrupts(oldirq);
}

// 0x0213ad94
static void InitPXI(void) {
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_SOUND, PxiFifoCallback);

    if (!IsCommandAvailable())
        return;

    if (PXI_IsCallbackReady(PXI_FIFO_TAG_SOUND, PXI_PROC_ARM7))
        return;

    do {
        OS_SpinWait(100);
    } while (!PXI_IsCallbackReady(PXI_FIFO_TAG_SOUND, PXI_PROC_ARM7));
}

// 0x0213adf4
static void RequestCommandProc(void) {
    while (PXI_SendWordByFifo(7, 0, 0) < 0) { }
}

// 0x0213ae1c
static struct SNDCommand *AllocCommand(void) {
    OSIntrMode oldirq = OS_DisableInterrupts();
    if (sFreeList == NULL) {
        (void)OS_RestoreInterrupts(oldirq);
        return NULL;
    }

    struct SNDCommand *retval = sFreeList;

    sFreeList = sFreeList->llNext;
    if (sFreeList == NULL)
        sFreeListEnd = NULL;
    (void)OS_RestoreInterrupts(oldirq);
    return retval;
}

// 0x0213ae6c
static BOOL IsCommandAvailable(void) {
    if (!OS_IsRunOnEmulator())
        return TRUE;

    OSIntrMode oldirq = OS_DisableInterrupts();
    // TODO use proper register names here
    // is this some kind of debug or ensata register?
    *(vu32 *)0x4FFF200 = 0x10;
    u32 resp = *(vu32 *)0x4FFF200;
    (void)OS_RestoreInterrupts(oldirq);
    return resp != 0;
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
struct SNDCommand sCommandArray[SND_CMD_COUNT];
u32 s_unk022bf6e8[6];
struct SNDCommand * sFreeList;
struct SNDCommand * sFreeListEnd;
struct SNDCommand * sReserveList;
struct SNDCommand * sReserveListEnd;
struct SNDCommand *sWaitingCommandListQueue[SND_CMD_WAIT_QUEUE_COUNT + 1];
s32 sWaitingCommandListQueueRead;
s32 sWaitingCommandListQueueWrite;
s32 sWaitingCommandListCount;
u32 sCurrentTag;
u32 sFinishedTag;
struct SNDSharedWork sSharedWork;
