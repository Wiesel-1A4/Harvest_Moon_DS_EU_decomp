// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND sndarc_stream: streams (STRM) from the sound archive, decoded/copied into NNSSndStrm buffers by
// a worker thread.
// mwcc 1.2 emits the functions of a file in reverse order, so they are defined here in reverse address order.
#include "nitro/nitro.h"
#include "nitro/MI_memory.h"
#include "nitro/OS_cache.h"
#include "nitro/OS_mutex.h"
#include "nitro/OS_system.h"
#include "nitro/OS_thread.h"
#include "nitro/SND_util.h"
#include "nnsys/snd.h"

#define STRM_PLAYER_NUM 4
#define STRM_CHANNEL_MAX 6
#define COMMAND_BUFFER_NUM 8
#define THREAD_STACK_SIZE 0x400
#define STRM_BUFFER_SIZE_PER_CH 0x800

#define STRM_FORMAT_PCM8 0
#define STRM_FORMAT_PCM16 1
#define STRM_FORMAT_ADPCM 2

// STRM file header + HEAD block, read from the start of the file
typedef struct StrmHeader {
    struct SNDBinaryFileHeader fileHeader;    // 0x00
    struct SNDBinaryBlockHeader blockHeader;  // 0x10
    u8 format;                                // 0x18
    u8 loopFlag;                              // 0x19
    u8 numChannels;                           // 0x1a
    u8 padding;                               // 0x1b
    u16 sampleRate;                           // 0x1c
    u16 timer;                                // 0x1e
    u32 loopStart;                            // 0x20
    u32 loopEnd;                              // 0x24
    u32 dataOffset;                           // 0x28
    u32 numBlocks;                            // 0x2c
    u32 blockSize;                            // 0x30
    u32 blockSamples;                         // 0x34
    u32 lastBlockSize;                        // 0x38
    u32 lastBlockSamples;                     // 0x3c
} StrmHeader;

typedef struct AdpcmContext {
    s16 sample;
    u8 index;
    u8 padding;
} AdpcmContext;

typedef struct NNSSndArcStrmPlayer NNSSndArcStrmPlayer;

typedef BOOL (*StrmOpenFunc)(NNSSndArcStrmPlayer *player, u32 fileId);
typedef void (*StrmCloseFunc)(NNSSndArcStrmPlayer *player);
typedef s32 (*StrmReadFunc)(NNSSndArcStrmPlayer *player, void *buffer, s32 size, s32 offset);
typedef void (*StrmCancelFunc)(NNSSndArcStrmPlayer *player);

struct NNSSndArcStrmPlayer {
    NNSSndStrm stream;                          // 0x000
    FSFile file;                                // 0x05c
    u32 base;                                   // 0x0a4 file offset or memory address of the STRM file
    StrmHeader header;                          // 0x0a8
    NNSSndFader fader;                          // 0x0e8
    AdpcmContext adpcm[STRM_CHANNEL_MAX];       // 0x0f8
    BOOL active : 1;                            // 0x110
    BOOL started : 1;
    BOOL startReq : 1;
    BOOL fadeStop : 1;
    BOOL adpcmSkip : 1;
    BOOL dataEnd : 1;
    BOOL silence : 1;
    volatile int endWait;                       // 0x114
    BOOL prepared;                              // 0x118
    int commandCount;                           // 0x11c
    int chRefCount;                             // 0x120
    u8 chNum;                                   // 0x124
    u8 padding;                                 // 0x125
    u8 chNoList[STRM_CHANNEL_MAX];              // 0x126
    void *buffer;                               // 0x12c
    u32 bufSize;                                // 0x130
    NNSSndArcStrmDataCallback dataCallback;     // 0x134
    void *dataCallbackArg;                      // 0x138
    NNSSndArcStrmCallback callback;             // 0x13c
    void *callbackArg;                          // 0x140
    int strmNo;                                 // 0x144
    int playerNo;                               // 0x148
    NNSSndStrmHandle *handle;                   // 0x14c
    int prio;                                   // 0x150
    int volume;                                 // 0x154
    int curVolume;                              // 0x158
    u32 curSample;                              // 0x15c
    StrmOpenFunc open;                          // 0x160
    StrmCloseFunc close;                        // 0x164
    StrmReadFunc read;                          // 0x168
    StrmCancelFunc cancel;                      // 0x16c
};

typedef struct StrmCommand {
    NNSFndLink link;                            // 0x00
    NNSSndArcStrmPlayer *player;                // 0x08
    NNSSndStrmCallbackStatus status;            // 0x0c
    int numChannels;                            // 0x10
    void *buffer[STRM_CHANNEL_MAX];             // 0x14
    u32 len;                                    // 0x2c
} StrmCommand;

typedef struct StrmThreadData {
    OSThread thread;                            // 0x000
    u8 stack[THREAD_STACK_SIZE];                // 0x0c0
    OSThreadQueue threadQueue;                  // 0x4c0
    OSMutex mutex;                              // 0x4c8
    NNSFndList commandList;                     // 0x4e0
} StrmThreadData;

// data of this file (still in the original data; a later data pass moves them here)
extern BOOL sStrmInitialized;
extern StrmThreadData *sPrepareThread;   // optional second thread for the SETUP commands
extern u8 *sAdpcmBuffer;                 // file data of one ADPCM block channel
extern NNSFndList sFreeCommandList;
extern OSMutex sAdpcmBufferMutex;
extern StrmCommand sCommandBuffer[COMMAND_BUFFER_NUM];
extern u8 sAdpcmBufferDefault[0x200];
extern StrmThreadData sStrmThread;
extern NNSSndArcStrmPlayer sStrmPlayer[STRM_PLAYER_NUM];
extern const s8 sAdpcmIndexTable[16];
extern const s16 sAdpcmStepTable[89];

void _u32_div_f(void);
static void StrmThread(void *arg);
static void CancelMemoryStream(NNSSndArcStrmPlayer *player);
static s32 ReadMemoryStream(NNSSndArcStrmPlayer *player, void *buffer, s32 size, s32 offset);
static void CloseMemoryStream(NNSSndArcStrmPlayer *player);
static BOOL OpenMemoryStream(NNSSndArcStrmPlayer *player, u32 fileId);
static void CancelFileStream(NNSSndArcStrmPlayer *player);
static s32 ReadFileStream(NNSSndArcStrmPlayer *player, void *buffer, s32 size, s32 offset);
static void CloseFileStream(NNSSndArcStrmPlayer *player);
static BOOL OpenFileStream(NNSSndArcStrmPlayer *player, u32 fileId);
static void SetupStreamFunction(NNSSndArcStrmPlayer *player, u32 fileId);
static void MakeWaveData(StrmCommand *cmd);
static void OnDataEnd(NNSSndArcStrmPlayer *player);
static void StrmCallback(NNSSndStrmCallbackStatus status, int numChannels, void *buffer[], u32 len,
                         NNSSndStrmFormat format, void *arg);
static void DisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
static void FreeCommandBuffer(StrmCommand *cmd);
static StrmCommand *AllocCommandBuffer(void);
static StrmCommand *ReadCommandBuffer(NNSFndList *list);
static void RemoveCommandByPlayer(NNSFndList *list, NNSSndArcStrmPlayer *player);
static void CreateThread(StrmThreadData *thread, u32 prio);
static void FreeChannel(NNSSndArcStrmPlayer *player);
static BOOL AllocChannel(NNSSndArcStrmPlayer *player, int chNum, const u8 chNoList[]);
static void ShutdownPlayer(NNSSndArcStrmPlayer *player);
static void ForceStopStrm(NNSSndArcStrmPlayer *player);
static void StopStrm(NNSSndArcStrmPlayer *player, int fadeFrame);
static BOOL PrepareStrm(NNSSndStrmHandle *handle, const NNSSndArcStrmInfo *info, int playerNo, int prio, int strmNo,
                        u32 offset, NNSSndArcStrmDataCallback dataCallback, void *dataCallbackArg,
                        NNSSndArcStrmCallback callback, void *callbackArg);
static void FreePlayer(NNSSndArcStrmPlayer *player);
static NNSSndArcStrmPlayer *AllocPlayer(NNSSndStrmHandle *handle, int playerNo, int prio);

static inline s16 DecodeAdpcm(AdpcmContext *ctx, int nibble) {
    int step;
    int sample;
    int index;
    int diff;

    index = ctx->index;
    sample = ctx->sample;
    step = sAdpcmStepTable[index];
    diff = step >> 3;

    if (nibble & 4) {
        diff += step;
    }
    if (nibble & 2) {
        diff += step >> 1;
    }
    if (nibble & 1) {
        diff += step >> 2;
    }
    if (nibble & 8) {
        sample -= diff;
        if (sample < -0x8000) {
            sample = -0x8000;
        }
    } else {
        sample += diff;
        if (sample > 0x7fff) {
            sample = 0x7fff;
        }
    }
    index += sAdpcmIndexTable[nibble];
    if (index < 0) {
        index = 0;
    } else if (index > 88) {
        index = 88;
    }
    ctx->sample = (s16)sample;
    ctx->index = (u8)index;
    return (s16)sample;
}

// 0x02135aa8
void NNS_SndArcStrmInit(u32 threadPrio, NNSSndHeapHandle heap) {
    NNSSndArcStrmPlayer *player;
    int i;

    if (sStrmInitialized) {
        NNS_SndArcStrmSetupPlayer(heap);
        return;
    }
    sStrmInitialized = TRUE;

    NNS_FndInitList(&sFreeCommandList, 0);
    for (i = 0; i < COMMAND_BUFFER_NUM; i++) {
        NNS_FndAppendListObject(&sFreeCommandList, &sCommandBuffer[i]);
    }
    OS_InitMutex(&sAdpcmBufferMutex);
    sAdpcmBuffer = sAdpcmBufferDefault;

    for (i = 0; i < STRM_PLAYER_NUM; i++) {
        player = &sStrmPlayer[i];
        player->active = FALSE;
        FS_InitFile(&player->file);
        NNS_SndStrmInit(&player->stream);
        player->playerNo = i;
        player->chNum = 0;
        player->buffer = NULL;
        player->bufSize = 0;
        player->chRefCount = 0;
    }
    NNS_SndArcStrmSetupPlayer(heap);
    CreateThread(&sStrmThread, threadPrio);
}

// 0x021359d4
BOOL NNS_SndArcStrmSetupPlayer(NNSSndHeapHandle heap) {
    NNSSndArcStrmPlayer *player;
    const NNSSndArcStrmPlayerInfo *info;
    int i;
    int j;

    for (i = 0; i < STRM_PLAYER_NUM; i++) {
        player = &sStrmPlayer[i];
        info = NNS_SndArcGetStrmPlayerInfo(i);
        if (info == NULL) {
            continue;
        }
        player->chNum = info->numChannels;
        for (j = 0; j < info->numChannels; j++) {
            player->chNoList[j] = info->chNoList[j];
        }
        if (heap != NULL) {
            u32 size = player->chNum * STRM_BUFFER_SIZE_PER_CH;
            void *buffer = NNS_SndHeapAlloc(heap, size, DisposeCallback, (u32)player, 0);
            if (buffer == NULL) {
                return FALSE;
            }
            ForceStopStrm(player);
            player->buffer = buffer;
            player->bufSize = size;
        }
    }
    return TRUE;
}

// 0x02135974
BOOL NNS_SndArcStrmPrepare(NNSSndStrmHandle *handle, int strmNo, u32 offset) {
    const NNSSndArcStrmInfo *info = NNS_SndArcGetStrmInfo(strmNo);
    if (info == NULL) {
        return FALSE;
    }
    return PrepareStrm(handle, info, info->playerNo, info->playerPrio, strmNo, offset, NULL, NULL, NULL, NULL);
}

// 0x0213595c
void NNS_SndArcStrmStartPrepared(NNSSndStrmHandle *handle) {
    if (handle->player != NULL) {
        handle->player->startReq = TRUE;
    }
}

// 0x02135934
BOOL NNS_SndArcStrmStart(NNSSndStrmHandle *handle, int strmNo, u32 offset) {
    if (!NNS_SndArcStrmPrepare(handle, strmNo, offset)) {
        return FALSE;
    }
    NNS_SndArcStrmStartPrepared(handle);
    return TRUE;
}

// 0x02135910
void NNS_SndArcStrmStop(NNSSndStrmHandle *handle, int fadeFrame) {
    if (handle->player == NULL) {
        return;
    }
    StopStrm(handle->player, fadeFrame);
}

// 0x021358d0
void NNS_SndArcStrmMoveVolume(NNSSndStrmHandle *handle, int targetVolume, int frames) {
    if (handle->player == NULL) {
        return;
    }
    if (handle->player->fadeStop) {
        return;
    }
    NNSi_SndFaderSet(&handle->player->fader, targetVolume << 8, frames);
}

// 0x021358c4
void NNS_SndStrmHandleInit(NNSSndStrmHandle *handle) {
    handle->player = NULL;
}

// 0x021358ac
void NNS_SndStrmHandleRelease(NNSSndStrmHandle *handle) {
    if (handle->player != NULL) {
        handle->player->handle = NULL;
        handle->player = NULL;
    }
}

// 0x02135798
void NNSi_SndArcStrmMain(void) {
    NNSSndArcStrmPlayer *player;
    int i;

    for (i = 0; i < STRM_PLAYER_NUM; i++) {
        player = &sStrmPlayer[i];
        if (!player->active) {
            continue;
        }
        if (player->endWait == 0) {
            ForceStopStrm(player);
            continue;
        }
        if (player->startReq && player->prepared) {
            NNS_SndStrmStart(&player->stream);
            player->started = TRUE;
            player->startReq = FALSE;
        }
        if (!player->started) {
            continue;
        }
        NNSi_SndFaderUpdate(&player->fader);
        {
            int dbVol = SNDi_DecibelTable[player->volume];
            int fadeVol = SNDi_DecibelTable[NNSi_SndFaderGet(&player->fader) >> 8];
            int volume = fadeVol + dbVol;
            if (volume != player->curVolume) {
                NNS_SndStrmSetVolume(&player->stream, volume);
                player->curVolume = volume;
            }
        }
        if (player->fadeStop && NNSi_SndFaderIsFinished(&player->fader)) {
            ForceStopStrm(player);
        }
    }
}

// 0x021356fc
static NNSSndArcStrmPlayer *AllocPlayer(NNSSndStrmHandle *handle, int playerNo, int prio) {
    NNSSndArcStrmPlayer *player;

    if (handle->player != NULL) {
        NNS_SndStrmHandleRelease(handle);
    }
    player = &sStrmPlayer[playerNo];
    if (player->buffer == NULL) {
        return NULL;
    }
    if (player->active) {
        if (prio < player->prio) {
            return NULL;
        }
        ForceStopStrm(player);
    }
    player->prio = prio;
    player->active = TRUE;
    player->handle = handle;
    handle->player = player;
    return player;
}

// 0x021356c0
static void FreePlayer(NNSSndArcStrmPlayer *player) {
    if (player->handle != NULL) {
        player->handle->player = NULL;
        player->handle = NULL;
    }
    player->active = FALSE;
    player->startReq = FALSE;
    player->started = FALSE;
}

// 0x02135434
static BOOL PrepareStrm(NNSSndStrmHandle *handle, const NNSSndArcStrmInfo *info, int playerNo, int prio, int strmNo,
                        u32 offset, NNSSndArcStrmDataCallback dataCallback, void *dataCallbackArg,
                        NNSSndArcStrmCallback callback, void *callbackArg) {
    NNSSndArcStrmPlayer *player;
    NNSSndStrmFormat format;
    int chNum;

    player = AllocPlayer(handle, playerNo, prio);
    if (player == NULL) {
        return FALSE;
    }
    SetupStreamFunction(player, info->fileId);
    if (!player->open(player, info->fileId)) {
        FreePlayer(player);
        return FALSE;
    }

    player->curSample = player->header.sampleRate * offset / 1000;
    if (player->curSample != 0 && player->header.format == STRM_FORMAT_ADPCM) {
        player->adpcmSkip = TRUE;
    } else {
        player->adpcmSkip = FALSE;
    }
    player->endWait = 4;
    player->dataEnd = FALSE;
    player->started = FALSE;
    player->prepared = FALSE;
    player->startReq = FALSE;
    player->fadeStop = FALSE;
    player->commandCount = 0;
    player->dataCallback = dataCallback;
    player->dataCallbackArg = dataCallbackArg;
    player->callback = callback;
    player->callbackArg = callbackArg;
    player->strmNo = strmNo;
    player->curVolume = 0;
    player->volume = info->volume;
    NNSi_SndFaderInit(&player->fader);
    NNSi_SndFaderSet(&player->fader, 127 << 8, 1);

    switch (player->header.format) {
    case STRM_FORMAT_PCM8:
        format = NNS_SND_STRM_FORMAT_PCM8;
        break;
    case STRM_FORMAT_PCM16:
    case STRM_FORMAT_ADPCM:
        format = NNS_SND_STRM_FORMAT_PCM16;
        break;
    }

    chNum = player->header.numChannels;
    if (info->flags & 1) {
        chNum = 2;
    }
    if (chNum > player->chNum) {
        chNum = player->chNum;
    }
    player->silence = (chNum == 1);

    if (!AllocChannel(player, chNum, player->chNoList)) {
        player->close(player);
        FreePlayer(player);
        return FALSE;
    }
    if (!NNS_SndStrmSetup(&player->stream, format, player->buffer, player->bufSize * chNum / player->chNum,
                          player->header.timer, 4, StrmCallback, player)) {
        FreeChannel(player);
        player->close(player);
        FreePlayer(player);
        return FALSE;
    }
    if (chNum == 2) {
        NNS_SndStrmSetChannelPan(&player->stream, 0, 0);
        NNS_SndStrmSetChannelPan(&player->stream, 1, 127);
    }
    return TRUE;
}

// 0x021353dc
static void StopStrm(NNSSndArcStrmPlayer *player, int fadeFrame) {
    if (!player->started) {
        ForceStopStrm(player);
        return;
    }
    if (fadeFrame == 0) {
        ForceStopStrm(player);
        return;
    }
    NNSi_SndFaderSet(&player->fader, 0, fadeFrame);
    player->fadeStop = TRUE;
    player->prio = 0;
}

// 0x02135340
static void ForceStopStrm(NNSSndArcStrmPlayer *player) {
    OS_LockMutex(&sStrmThread.mutex);
    if (sPrepareThread != NULL) {
        OS_LockMutex(&sPrepareThread->mutex);
    }
    if (player->started) {
        NNS_SndStrmStop(&player->stream);
    }
    if (player->active) {
        player->cancel(player);
    }
    ShutdownPlayer(player);
    OS_UnlockMutex(&sStrmThread.mutex);
    if (sPrepareThread != NULL) {
        OS_UnlockMutex(&sPrepareThread->mutex);
    }
}

// 0x021352dc
static void ShutdownPlayer(NNSSndArcStrmPlayer *player) {
    if (!player->active) {
        return;
    }
    FreeChannel(player);
    player->close(player);
    RemoveCommandByPlayer(&sStrmThread.commandList, player);
    if (sPrepareThread != NULL) {
        RemoveCommandByPlayer(&sPrepareThread->commandList, player);
    }
    FreePlayer(player);
}

// 0x021352a4
static BOOL AllocChannel(NNSSndArcStrmPlayer *player, int chNum, const u8 chNoList[]) {
    if (player->chRefCount == 0) {
        if (!NNS_SndStrmAllocChannel(&player->stream, chNum, chNoList)) {
            return FALSE;
        }
    }
    player->chRefCount++;
    return TRUE;
}

// 0x02135268
static void FreeChannel(NNSSndArcStrmPlayer *player) {
    if (player->chRefCount == 0) {
        return;
    }
    player->chRefCount--;
    if (player->chRefCount != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&player->stream);
}

// 0x02135200
static void CreateThread(StrmThreadData *thread, u32 prio) {
    OS_CreateThread(&thread->thread, StrmThread, thread, thread->stack + THREAD_STACK_SIZE, THREAD_STACK_SIZE, prio);
    NNS_FndInitList(&thread->commandList, 0);
    OS_InitMutex(&thread->mutex);
    OS_InitThreadQueue(&thread->threadQueue);
    OS_WakeupThreadDirect(&thread->thread);
}

// 0x02135190
static void RemoveCommandByPlayer(NNSFndList *list, NNSSndArcStrmPlayer *player) {
    OSIntrMode enabled = OS_DisableInterrupts();
    StrmCommand *cmd = NNS_FndGetNextListObject(list, NULL);
    StrmCommand *next;

    while (cmd != NULL) {
        next = NNS_FndGetNextListObject(list, cmd);
        if (cmd->player == player) {
            NNS_FndRemoveListObject(list, cmd);
            FreeCommandBuffer(cmd);
        }
        cmd = next;
    }
    OS_RestoreInterrupts(enabled);
}

// 0x02135140
static StrmCommand *ReadCommandBuffer(NNSFndList *list) {
    OSIntrMode enabled = OS_DisableInterrupts();
    StrmCommand *cmd = NNS_FndGetNextListObject(list, NULL);
    if (cmd != NULL) {
        NNS_FndRemoveListObject(list, cmd);
        cmd->player->commandCount--;
    }
    OS_RestoreInterrupts(enabled);
    return cmd;
}

// 0x021350f8
static StrmCommand *AllocCommandBuffer(void) {
    OSIntrMode enabled = OS_DisableInterrupts();
    StrmCommand *cmd = NNS_FndGetNextListObject(&sFreeCommandList, NULL);
    if (cmd != NULL) {
        NNS_FndRemoveListObject(&sFreeCommandList, cmd);
    }
    OS_RestoreInterrupts(enabled);
    return cmd;
}

// 0x021350c4
static void FreeCommandBuffer(StrmCommand *cmd) {
    OSIntrMode enabled = OS_DisableInterrupts();
    NNS_FndAppendListObject(&sFreeCommandList, cmd);
    OS_RestoreInterrupts(enabled);
}

// 0x02135024
static void DisposeCallback(void *mem, u32 size, u32 data1, u32 data2) {
#pragma unused(size, data2)
    NNSSndArcStrmPlayer *player = (NNSSndArcStrmPlayer *)data1;

    if (mem != player->buffer) {
        return;
    }
    OS_LockMutex(&sStrmThread.mutex);
    if (sPrepareThread != NULL) {
        OS_LockMutex(&sPrepareThread->mutex);
    }
    ForceStopStrm(player);
    player->buffer = NULL;
    player->bufSize = 0;
    player->chNum = 0;
    if (player->chRefCount > 0) {
        NNS_SndStrmFreeChannel(&player->stream);
        player->chRefCount = 0;
    }
    OS_UnlockMutex(&sStrmThread.mutex);
    if (sPrepareThread != NULL) {
        OS_UnlockMutex(&sPrepareThread->mutex);
    }
}

// 0x02134ee4
static void StrmCallback(NNSSndStrmCallbackStatus status, int numChannels, void *buffer[], u32 len,
                         NNSSndStrmFormat format, void *arg) {
#pragma unused(format)
    NNSSndArcStrmPlayer *player = (NNSSndArcStrmPlayer *)arg;
    StrmCommand *cmd;
    StrmThreadData *thread;
    int i;

    if (player->commandCount >= 2) {
        for (cmd = NNS_FndGetNextListObject(&sStrmThread.commandList, NULL); cmd != NULL;
             cmd = NNS_FndGetNextListObject(&sStrmThread.commandList, cmd)) {
            if (cmd->player == player) {
                break;
            }
        }
        for (i = 0; i < cmd->numChannels; i++) {
            MI_CpuFill8(cmd->buffer[i], 0, cmd->len);
        }
        NNS_FndRemoveListObject(&sStrmThread.commandList, cmd);
        player->commandCount--;
        FreeCommandBuffer(cmd);
    }

    cmd = AllocCommandBuffer();
    cmd->player = player;
    cmd->status = status;
    cmd->numChannels = numChannels;
    for (i = 0; i < numChannels; i++) {
        cmd->buffer[i] = buffer[i];
    }
    cmd->len = len;

    thread = &sStrmThread;
    if (status == NNS_SND_STRM_CALLBACK_SETUP && sPrepareThread != NULL) {
        thread = sPrepareThread;
    }
    player->commandCount++;
    NNS_FndAppendListObject(&thread->commandList, cmd);
    OS_WakeupThread(&thread->threadQueue);
}

// 0x02134d9c
static void OnDataEnd(NNSSndArcStrmPlayer *player) {
    NNSSndArcStrmCallbackInfo info;
    NNSSndArcStrmCallbackParam param;
    const NNSSndArcStrmInfo *strmInfo;
    u8 format;
    u16 sampleRate;

    info.playerNo = player->playerNo;
    info.strmNo = player->strmNo;
    param.strmNo = player->strmNo;
    param.offset = 0;
    if (!player->callback(NNS_SND_ARC_STRM_CALLBACK_DATA_END, &info, &param, player->callbackArg)) {
        return;
    }
    strmInfo = NNS_SndArcGetStrmInfo(param.strmNo);
    if (strmInfo == NULL) {
        return;
    }
    format = player->header.format;
    sampleRate = player->header.sampleRate;
    player->close(player);
    SetupStreamFunction(player, strmInfo->fileId);
    if (!player->open(player, strmInfo->fileId)) {
        return;
    }
    if (sampleRate != player->header.sampleRate) {
        return;
    }
    if (format == STRM_FORMAT_PCM8 && player->header.format != STRM_FORMAT_PCM8) {
        return;
    }
    if (format != STRM_FORMAT_PCM8 && player->header.format == STRM_FORMAT_PCM8) {
        return;
    }
    player->strmNo = param.strmNo;
    player->curSample = player->header.sampleRate * param.offset / 1000;
    if (player->curSample != 0 && player->header.format == STRM_FORMAT_ADPCM) {
        player->adpcmSkip = TRUE;
    } else {
        player->adpcmSkip = FALSE;
    }
    player->dataEnd = FALSE;
}

// 0x02134510
static void MakeWaveData(StrmCommand *cmd) {
    NNSSndArcStrmPlayer *player = cmd->player;
    BOOL loop;
    u32 offset;
    u32 len;
    u32 blockSize;
    u32 pos;
    u32 readBase;
    u32 samples;
    u32 destSize;
    u32 readSize;
    u32 endPos;
    u32 readResult;
    int i;

    if (player->dataEnd) {
        if (player->endWait > 0) {
            player->endWait--;
        }
    }

    len = cmd->len;
    offset = 0;
    while (len != 0) {
        u32 blockNo;
        u32 blockSamples;
        u32 readOffset;

        if (player->dataEnd) {
            for (i = 0; i < cmd->numChannels; i++) {
                MI_CpuFill8((u8 *)cmd->buffer[i] + offset, 0, len);
            }
            break;
        }

        blockNo = player->curSample / player->header.blockSamples;
        if (blockNo < player->header.numBlocks - 1) {
            blockSize = player->header.blockSize;
            blockSamples = player->header.blockSamples;
        } else {
            blockSize = player->header.lastBlockSize;
            blockSamples = player->header.lastBlockSamples;
        }
        pos = player->curSample - blockNo * player->header.blockSamples;
        samples = len;
        if (player->header.format != STRM_FORMAT_PCM8) {
            samples = len >> 1;
        }
        if (player->adpcmSkip) {
            if (pos == 0) {
                player->adpcmSkip = FALSE;
            } else {
                samples = pos;
                pos = 0;
            }
        }

        loop = FALSE;
        if (pos + samples >= blockSamples) {
            samples = blockSamples - pos;
            if (blockNo >= player->header.numBlocks - 1) {
                if (player->header.loopFlag) {
                    loop = TRUE;
                } else {
                    player->dataEnd = TRUE;
                }
            }
        }

        readOffset = pos;
        destSize = samples;
        switch (player->header.format) {
        case STRM_FORMAT_PCM8:
            readSize = samples;
            break;
        case STRM_FORMAT_PCM16:
            readOffset <<= 1;
            readSize = destSize = samples << 1;
            break;
        case STRM_FORMAT_ADPCM:
            readSize = ((pos + samples + 1) >> 1) - (pos >> 1);
            if (pos == 0) {
                readSize += 4;
                readOffset >>= 1;
            } else {
                readOffset = (readOffset >> 1) + 4;
            }
            destSize <<= 1;
            break;
        }
        readBase = blockNo * player->header.blockSize * player->header.numChannels + readOffset;
        readBase += player->header.dataOffset;

        for (i = 0; i < cmd->numChannels; i++) {
            u8 *buffer = (u8 *)cmd->buffer[i] + offset;
            u8 *dst = buffer;

            if (i < player->header.numChannels) {
                if (player->header.format == STRM_FORMAT_ADPCM) {
                    OS_LockMutex(&sAdpcmBufferMutex);
                    buffer = sAdpcmBuffer;
                }
                readResult = (u32)player->read(player, buffer, (s32)readSize, (s32)(readBase + i * blockSize));
                if (readResult != readSize) {
                    destSize = 0;
                    samples = 0;
                    loop = FALSE;
                    player->dataEnd = TRUE;
                    if (player->header.format == STRM_FORMAT_ADPCM) {
                        OS_UnlockMutex(&sAdpcmBufferMutex);
                    }
                    break;
                }
                if (player->header.format == STRM_FORMAT_ADPCM) {
                    AdpcmContext *ctx = &player->adpcm[i];
                    const u8 *src = sAdpcmBuffer;
                    s16 *out = (s16 *)dst;
                    u32 n;

                    if (pos == 0) {
                        src += 4;
                        *ctx = *(const AdpcmContext *)sAdpcmBuffer;
                    }
                    n = pos;
                    endPos = pos + samples;
                    if (pos & 1) {
                        *out++ = DecodeAdpcm(ctx, (*src >> 4) & 0xf);
                        n++;
                        src++;
                    }
                    while (n < (endPos & ~1)) {
                        *out++ = DecodeAdpcm(ctx, *src & 0xf);
                        *out++ = DecodeAdpcm(ctx, (*src >> 4) & 0xf);
                        n += 2;
                        src++;
                    }
                    if (n < endPos) {
                        *out = DecodeAdpcm(ctx, *src & 0xf);
                    }
                    OS_UnlockMutex(&sAdpcmBufferMutex);
                }
            } else if (player->silence) {
                MI_CpuFill8(dst, 0, destSize);
            } else {
                MI_CpuCopy8((u8 *)cmd->buffer[0] + offset, dst, destSize);
            }
        }

        if (player->adpcmSkip) {
            player->adpcmSkip = FALSE;
        } else {
            if (loop) {
                player->curSample = player->header.loopStart;
            } else {
                player->curSample += samples;
            }
            offset += destSize;
            len -= destSize;
            if (player->dataEnd && player->callback != NULL) {
                OnDataEnd(player);
            }
        }
    }

    if (player->dataCallback != NULL) {
        player->dataCallback(cmd->status, cmd->numChannels, cmd->buffer, cmd->len,
                             player->header.format == STRM_FORMAT_PCM8 ? NNS_SND_STRM_FORMAT_PCM8
                                                                       : NNS_SND_STRM_FORMAT_PCM16,
                             player->dataCallbackArg);
    }
    for (i = 0; i < cmd->numChannels; i++) {
        DC_FlushRange(cmd->buffer[i], cmd->len);
    }
    if (cmd->status == NNS_SND_STRM_CALLBACK_SETUP) {
        player->prepared = TRUE;
    }
}

// 0x02134490
static void SetupStreamFunction(NNSSndArcStrmPlayer *player, u32 fileId) {
    if (NNS_SndArcGetFileAddress(fileId) == NULL) {
        player->open = OpenFileStream;
        player->close = CloseFileStream;
        player->read = ReadFileStream;
        player->cancel = CancelFileStream;
    } else {
        player->open = OpenMemoryStream;
        player->close = CloseMemoryStream;
        player->read = ReadMemoryStream;
        player->cancel = CancelMemoryStream;
    }
}

// 0x0213441c
static BOOL OpenFileStream(NNSSndArcStrmPlayer *player, u32 fileId) {
    FSFileID id;

    if (NNS_SndArcReadFile(fileId, &player->header, sizeof(StrmHeader), 0) != sizeof(StrmHeader)) {
        return FALSE;
    }
    NNS_SndArcGetFileID(&id);
    if (!FS_OpenFileFast(&player->file, id)) {
        return FALSE;
    }
    player->base = NNS_SndArcGetFileOffset(fileId);
    return TRUE;
}

// 0x0213440c
static void CloseFileStream(NNSSndArcStrmPlayer *player) {
    FS_CloseFile(&player->file);
}

// 0x021343d4
static s32 ReadFileStream(NNSSndArcStrmPlayer *player, void *buffer, s32 size, s32 offset) {
    FS_SeekFile(&player->file, (s32)(player->base + offset), FS_SEEK_SET);
    return FS_ReadFile(&player->file, buffer, size);
}

// 0x021343c4
static void CancelFileStream(NNSSndArcStrmPlayer *player) {
    FS_CancelFile(&player->file);
}

// 0x02134398
static BOOL OpenMemoryStream(NNSSndArcStrmPlayer *player, u32 fileId) {
    player->base = (u32)NNS_SndArcGetFileAddress(fileId);
    MI_CpuCopy8((const void *)player->base, &player->header, sizeof(StrmHeader));
    return TRUE;
}

// 0x02134394
static void CloseMemoryStream(NNSSndArcStrmPlayer *player) {
#pragma unused(player)
}

// 0x02134378
static s32 ReadMemoryStream(NNSSndArcStrmPlayer *player, void *buffer, s32 size, s32 offset) {
    MI_CpuCopy8((const void *)(player->base + offset), buffer, (u32)size);
    return size;
}

// 0x02134374
static void CancelMemoryStream(NNSSndArcStrmPlayer *player) {
#pragma unused(player)
}

// 0x02134314
static void StrmThread(void *arg) {
    StrmThreadData *thread = (StrmThreadData *)arg;
    StrmCommand *cmd;

    while (TRUE) {
        OS_SleepThread(&thread->threadQueue);
        while (TRUE) {
            OS_LockMutex(&thread->mutex);
            cmd = ReadCommandBuffer(&thread->commandList);
            if (cmd == NULL) {
                OS_UnlockMutex(&thread->mutex);
                break;
            }
            MakeWaveData(cmd);
            FreeCommandBuffer(cmd);
            OS_UnlockMutex(&thread->mutex);
        }
    }
}

/* .rodata of the TU, defined after the functions (an initialiser seen before a use is folded). */
const s8 sAdpcmIndexTable[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1,
    2, 4, 6, 8,
};
const s16 sAdpcmStepTable[89] = {
    7, 8, 9, 0xa, 0xb, 0xc, 0xd, 0xe, 0x10, 0x11, 0x13, 0x15,
    0x17, 0x19, 0x1c, 0x1f, 0x22, 0x25, 0x29, 0x2d, 0x32, 0x37, 0x3c, 0x42,
    0x49, 0x50, 0x58, 0x61, 0x6b, 0x76, 0x82, 0x8f, 0x9d, 0xad, 0xbe, 0xd1,
    0xe6, 0xfd, 0x117, 0x133, 0x151, 0x173, 0x198, 0x1c1, 0x1ee, 0x220, 0x256, 0x292,
    0x2d4, 0x31c, 0x36c, 0x3c3, 0x424, 0x48e, 0x502, 0x583, 0x610, 0x6ab, 0x756, 0x812,
    0x8e0, 0x9c3, 0xabd, 0xbd0, 0xcff, 0xe4c, 0xfba, 0x114c, 0x1307, 0x14ee, 0x1706, 0x1954,
    0x1bdc, 0x1ea5, 0x21b6, 0x2515, 0x28ca, 0x2cdf, 0x315b, 0x364b, 0x3bb9, 0x41b2, 0x4844, 0x4f7e,
    0x5771, 0x602f, 0x69ce, 0x7462, 0x7fff,
};

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
StrmThreadData *sPrepareThread;
BOOL sStrmInitialized;
u8 *sAdpcmBuffer;
NNSFndList sFreeCommandList;
OSMutex sAdpcmBufferMutex;
StrmCommand sCommandBuffer[COMMAND_BUFFER_NUM];
u8 sAdpcmBufferDefault[0x200];
StrmThreadData sStrmThread;
NNSSndArcStrmPlayer sStrmPlayer[STRM_PLAYER_NUM];
