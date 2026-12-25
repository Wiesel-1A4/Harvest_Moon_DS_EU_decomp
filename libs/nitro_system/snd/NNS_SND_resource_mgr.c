// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND resource manager. mwcc 1.2 emits functions in reverse source order.
#include "nnsys/snd.h"
#include "nitro/SND_interface.h"

#define SND_ALARM_NUM 8

extern u32 data_022bd744;  // locked capture bits
extern u32 data_022bd748;  // allocated alarm bits
extern u32 data_022bd74c;  // locked channel bits

// 0x021319f8
BOOL NNS_SndLockChannel(u32 chBitFlag) {
    if (chBitFlag == 0) {
        return TRUE;
    }
    if (chBitFlag & data_022bd74c) {
        return FALSE;
    }
    SND_LockChannel(chBitFlag, 0);
    data_022bd74c |= chBitFlag;
    return TRUE;
}

// 0x021319c8
void NNS_SndUnlockChannel(u32 chBitFlag) {
    if (chBitFlag == 0) {
        return;
    }
    SND_UnlockChannel(chBitFlag, 0);
    data_022bd74c &= ~chBitFlag;
}

// 0x021319ac
void NNS_SndUnlockCapture(u32 capBitFlag) {
    data_022bd744 &= ~capBitFlag;
}

// 0x02131968
int NNS_SndAllocAlarm(void) {
    int alarmNo;
    u32 bitMask = 1;

    for (alarmNo = 0; alarmNo < SND_ALARM_NUM; alarmNo++, bitMask <<= 1) {
        if ((data_022bd748 & bitMask) == 0) {
            data_022bd748 |= bitMask;
            return alarmNo;
        }
    }
    return -1;
}

// 0x02131948
void NNS_SndFreeAlarm(int alarmNo) {
    data_022bd748 &= ~(1 << alarmNo);
}

// 0x0213191c
void NNSi_SndInitResourceMgr(void) {
    data_022bd74c = 0;
    data_022bd744 = 0;
    data_022bd748 = 0;
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
u32 data_022bd74c;
u32 data_022bd744;
u32 data_022bd748;
