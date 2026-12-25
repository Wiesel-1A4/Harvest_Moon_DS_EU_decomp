// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND capture. mwcc 1.2 emits functions in reverse source order.
#include "nitro/nitro.h"
#include "nitro/OS_message.h"
#include "nitro/OS_cache.h"
#include "nitro/MI_memory.h"
#include "nitro/SND_command.h"
#include "nitro/SND_interface.h"
#include "nnsys/snd.h"

typedef struct CaptureInfo {
    BOOL active;           // 0x00
    int type;              // 0x04
    u32 unk08;             // 0x08
    void *buffer[2];       // 0x0c
    u32 bufSize;           // 0x14
    u32 unk18;             // 0x18
    u32 unk1c;             // 0x1c
    u32 lockChBitMask;     // 0x20
    u32 chBitMask;         // 0x24
    u32 capBitMask;        // 0x28
    int alarmNo;           // 0x2c
    u32 unk30[3];          // 0x30
    NNSSndFader fader;     // 0x3c
    BOOL stopOnFadeEnd;    // 0x4c
    int volume;            // 0x50
} CaptureInfo;

extern u32 data_022be0f8;
extern OSMessageQueue data_022be0fc;
extern CaptureInfo data_022be11c;

// 0x02132b4c
void NNSi_SndCaptureInit(void) {
    CaptureInfo *info = &data_022be11c;
    data_022be0f8 = 0;
    info->active = FALSE;
}

// 0x02132ab0
void NNSi_SndCaptureMain(void) {
    CaptureInfo *info = &data_022be11c;
    NNSSndFader *fader;
    int volume;

    if (!info->active) {
        return;
    }
    if (info->type != 0) {
        return;
    }
    fader = &info->fader;
    NNSi_SndFaderUpdate(fader);
    if (info->stopOnFadeEnd && NNSi_SndFaderIsFinished(fader)) {
        NNSi_SndCaptureStop();
        return;
    }
    volume = NNSi_SndFaderGet(fader) >> 8;
    if (volume != info->volume) {
        SND_SetChannelVolume(info->chBitMask, volume, 0);
        info->volume = volume;
    }
}

// 0x021329bc
void NNSi_SndCaptureStop(void) {
    CaptureInfo *info = &data_022be11c;
    BOOL useAlarm;

    if (!info->active) {
        return;
    }
    useAlarm = info->alarmNo >= 0;
    SND_StopTimer(info->chBitMask, info->capBitMask, useAlarm ? 1 << info->alarmNo : 0, 0);
    if (useAlarm) {
        u32 tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
        while (OS_ReceiveMessage(&data_022be0fc, NULL, 0)) {
        }
    }
    if (info->capBitMask != 0) {
        NNS_SndUnlockCapture(info->capBitMask);
    }
    if (info->lockChBitMask != 0) {
        NNS_SndUnlockChannel(info->lockChBitMask);
    }
    if (useAlarm) {
        NNS_SndFreeAlarm(info->alarmNo);
    }
    if (info->type == 1) {
        SND_SetOutputSelector(0, 0, 0, 0);
    }
    info->active = FALSE;
}

// 0x02132964
void NNSi_SndCaptureBeginSleep(void) {
    CaptureInfo *info = &data_022be11c;
    if (!info->active) {
        return;
    }
    SND_StopTimer(info->chBitMask, info->capBitMask,
                  info->alarmNo >= 0 ? 1 << info->alarmNo : 0, 0);
    {
        u32 tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
    }
}

// 0x021328e8
void NNSi_SndCaptureEndSleep(void) {
    CaptureInfo *info = &data_022be11c;
    if (!info->active) {
        return;
    }
    info->unk1c = 0;
    MI_CpuClear32(info->buffer[0], info->bufSize);
    MI_CpuClear32(info->buffer[1], info->bufSize);
    DC_FlushRange(info->buffer[0], info->bufSize);
    DC_FlushRange(info->buffer[1], info->bufSize);
    SND_StartTimer(info->chBitMask, info->capBitMask,
                   info->alarmNo >= 0 ? 1 << info->alarmNo : 0, 0);
}

/* .bss of the TU, in address order [DP2]. */
u32 data_022be0f8;
OSMessageQueue data_022be0fc;
CaptureInfo data_022be11c;
