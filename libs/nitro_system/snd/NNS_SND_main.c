// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND main. mwcc 1.2 emits functions in reverse source order.
#include "nitro/nitro.h"
#include "nitro/SND_main.h"
#include "nitro/SND_command.h"
#include "nitro/SND_interface.h"
#include "nitro/SPI_pm.h"
#include "nnsys/snd.h"

extern s8 data_022bd720;
extern int data_022bd724;
extern BOOL data_022bd728;                   // initialized
extern PMSleepCallbackInfo data_022bd72c;    // pre-sleep callback
extern PMSleepCallbackInfo data_022bd738;    // post-sleep callback

static void BeginSleep(void *arg);
static void EndSleep(void *arg);

// 0x0213187c
void NNS_SndInit(void) {
    if (data_022bd728) {
        return;
    }
    data_022bd728 = TRUE;

    SND_Init();

    PM_SetSleepCallback(&data_022bd72c, BeginSleep, NULL);
    PM_SetSleepCallback(&data_022bd738, EndSleep, NULL);
    PM_PrependPreSleepCallback(&data_022bd72c);
    PM_AppendPostSleepCallback(&data_022bd738);

    NNSi_SndInitResourceMgr();
    NNSi_SndCaptureInit();
    NNSi_SndPlayerInit();

    data_022bd720 = -1;
    data_022bd724 = 1;
}

// 0x0213184c
void NNS_SndMain(void) {
    while (SND_RecvCommandReply(0) != NULL) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}

// 0x02131840
void NNS_SndSetMasterVolume(int volume) {
    SND_SetMasterVolume(volume);
}

// 0x02131808
static void BeginSleep(void *arg) {
    u32 tag;
#pragma unused(arg)

    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}

// 0x021317fc
static void EndSleep(void *arg) {
#pragma unused(arg)
    NNSi_SndCaptureEndSleep();
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
s8 data_022bd720;
BOOL data_022bd728;
int data_022bd724;
PMSleepCallbackInfo data_022bd738;
PMSleepCallbackInfo data_022bd72c;
