// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND stream.
// mwcc 1.2 defers C functions to the end of the file and emits them in reverse order, so the functions
// below are listed in reverse address order.
#include "nitro/nitro.h"
#include "nitro/OS_system.h"
#include "nitro/SND_command.h"
#include "nitro/SND_interface.h"
#include "nitro/SND_util.h"
#include "nitro/SPI_pm.h"
#include "nnsys/snd.h"

#define CHANNEL_NUM 16
#define BLOCK_SIZE 32

typedef struct StrmChInfo {
    void *bufferAddr;
    int volume;
} StrmChInfo;

extern BOOL data_022be028;               // initialized
extern NNSFndList data_022be02c;         // stream list
extern void *data_022be038[CHANNEL_NUM]; // callback buffer pointers
extern StrmChInfo data_022be078[CHANNEL_NUM];

static void ForceStopStrm(NNSSndStrm *stream);
static void ShutdownStrm(NNSSndStrm *stream);
static void AlarmCallback(void *arg);
static void StrmCallback(NNSSndStrm *stream, NNSSndStrmCallbackStatus status);
static void BeginSleep(void *arg);
static void EndSleep(void *arg);

// 0x02132868
void NNS_SndStrmInit(NNSSndStrm *stream) {
    if (!data_022be028) {
        NNS_FndInitList(&data_022be02c, 0);
        data_022be028 = TRUE;
    }
    PM_SetSleepCallback(&stream->preSleepInfo, BeginSleep, stream);
    PM_SetSleepCallback(&stream->postSleepInfo, EndSleep, stream);
    stream->chBitMask = 0;
    stream->chNum = 0;
    stream->active = FALSE;
    stream->started = FALSE;
}

// 0x02132808
BOOL NNS_SndStrmAllocChannel(NNSSndStrm *stream, int chNum, const u8 chNoList[]) {
    u32 chBitMask = 0;
    int i;

    for (i = 0; i < chNum; i++) {
        stream->chNoList[i] = chNoList[i];
        chBitMask |= 1 << chNoList[i];
    }
    if (!NNS_SndLockChannel(chBitMask)) {
        return FALSE;
    }
    stream->chNum = chNum;
    stream->chBitMask = chBitMask;
    return TRUE;
}

// 0x021327e0
void NNS_SndStrmFreeChannel(NNSSndStrm *stream) {
    if (stream->chBitMask == 0) {
        return;
    }
    NNS_SndUnlockChannel(stream->chBitMask);
    stream->chBitMask = 0;
    stream->chNum = 0;
}

// 0x02132618
BOOL NNS_SndStrmSetup(NNSSndStrm *stream, NNSSndStrmFormat format, void *buffer, u32 bufSize, int timer,
                      int interval, NNSSndStrmCallback callback, void *arg) {
    int i;
    u32 alarmPeriod;

    if (stream->active) {
        NNS_SndStrmStop(stream);
    }

    bufSize /= stream->chNum * (interval * BLOCK_SIZE);
    stream->bufSize = bufSize * interval * BLOCK_SIZE;
    {
        u32 samples = stream->bufSize;
        if (format == NNS_SND_STRM_FORMAT_PCM16) {
            samples >>= 1;
        }
        alarmPeriod = timer * samples / interval;
    }

    stream->alarmNo = NNS_SndAllocAlarm();
    if (stream->alarmNo < 0) {
        return FALSE;
    }

    for (i = 0; i < stream->chNum; i++) {
        int chNo = stream->chNoList[i];
        data_022be078[chNo].bufferAddr = (u8 *)buffer + stream->bufSize * i;
        data_022be078[chNo].volume = 0;
        SND_SetupChannelPcm(chNo, format, data_022be078[chNo].bufferAddr, 1, 0, stream->bufSize / 4, 127, 0,
                            timer * BLOCK_SIZE, 64);
    }

    SND_SetupAlarm(stream->alarmNo, alarmPeriod, alarmPeriod, AlarmCallback, stream);
    NNS_FndAppendListObject(&data_022be02c, stream);

    stream->format = format;
    stream->bufPage = interval;
    stream->callback = callback;
    stream->arg = arg;
    stream->curBufPage = 0;
    stream->volume = 0;
    stream->active = TRUE;

    {
        OSIntrMode enabled = OS_DisableInterrupts();
        stream->bufPage = 1;
        StrmCallback(stream, NNS_SND_STRM_CALLBACK_SETUP);
        stream->bufPage = interval;
        OS_RestoreInterrupts(enabled);
    }
    return TRUE;
}

// 0x021325c4
void NNS_SndStrmStart(NNSSndStrm *stream) {
    SND_StartTimer(stream->chBitMask, 0, 1 << stream->alarmNo, 0);
    if (!stream->started) {
        PM_PrependPreSleepCallback(&stream->preSleepInfo);
        PM_AppendPostSleepCallback(&stream->postSleepInfo);
        stream->started = TRUE;
    }
}

// 0x0213259c
void NNS_SndStrmStop(NNSSndStrm *stream) {
    if (!stream->active) {
        return;
    }
    ForceStopStrm(stream);
}

// 0x02132530
void NNS_SndStrmSetVolume(NNSSndStrm *stream, int volume) {
    int chNo;
    int i;

    stream->volume = volume;
    for (i = 0; i < stream->chNum; i++) {
        int vol;
        chNo = stream->chNoList[i];
        vol = SND_CalcChannelVolume(stream->volume + data_022be078[chNo].volume);
        SND_SetChannelVolume(1 << chNo, vol & 0xff, vol >> 8);
    }
}

// 0x021324f4
void NNS_SndStrmSetChannelPan(NNSSndStrm *stream, int chIndex, int pan) {
    if (chIndex > stream->chNum - 1) {
        return;
    }
    SND_SetChannelPan(1 << stream->chNoList[chIndex], pan);
}

// 0x02132478
static void ForceStopStrm(NNSSndStrm *stream) {
    if (stream->started) {
        SND_StopTimer(stream->chBitMask, 0, 1 << stream->alarmNo, 0);
        PM_DeletePreSleepCallback(&stream->preSleepInfo);
        PM_DeletePostSleepCallback(&stream->postSleepInfo);
        stream->started = FALSE;
        {
            u32 tag = SND_GetCurrentCommandTag();
            SND_FlushCommand(1);
            SND_WaitForCommandProc(tag);
        }
    }
    ShutdownStrm(stream);
}

// 0x02132448
static void ShutdownStrm(NNSSndStrm *stream) {
    NNS_SndFreeAlarm(stream->alarmNo);
    NNS_FndRemoveListObject(&data_022be02c, stream);
    stream->active = FALSE;
}

// 0x02132438
static void AlarmCallback(void *arg) {
    StrmCallback((NNSSndStrm *)arg, NNS_SND_STRM_CALLBACK_INTERVAL);
}

// 0x02132384
static void StrmCallback(NNSSndStrm *stream, NNSSndStrmCallbackStatus status) {
    u32 len = stream->bufSize / stream->bufPage;
    u32 offset = len * stream->curBufPage;
    int i;

    for (i = 0; i < stream->chNum; i++) {
        data_022be038[i] = (u8 *)data_022be078[stream->chNoList[i]].bufferAddr + offset;
    }
    stream->callback(status, stream->chNum, data_022be038, len, stream->format, stream->arg);

    stream->curBufPage++;
    if (stream->curBufPage >= stream->bufPage) {
        stream->curBufPage = 0;
    }
}

// 0x02132338
static void BeginSleep(void *arg) {
    NNSSndStrm *stream = (NNSSndStrm *)arg;

    if (!stream->started) {
        return;
    }
    SND_StopTimer(stream->chBitMask, 0, 1 << stream->alarmNo, 0);
    {
        u32 tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
    }
}

// 0x021322c8
static void EndSleep(void *arg) {
    NNSSndStrm *stream = (NNSSndStrm *)arg;

    if (!stream->started) {
        return;
    }
    while (stream->curBufPage != 0) {
        OSIntrMode enabled = OS_DisableInterrupts();
        StrmCallback(stream, NNS_SND_STRM_CALLBACK_INTERVAL);
        OS_RestoreInterrupts(enabled);
    }
    SND_StartTimer(stream->chBitMask, 0, 1 << stream->alarmNo, 0);
}

/* .bss of the TU, in address order [DP2]. */
BOOL data_022be028;
NNSFndList data_022be02c;
void *data_022be038[CHANNEL_NUM];
StrmChInfo data_022be078[CHANNEL_NUM];
