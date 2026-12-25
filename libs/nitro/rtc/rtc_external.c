// mwcc: 2.0/base -lang c99
#include "nitro/types.h"
#include "nitro/OS_system.h"
#include "nitro/PXI_fifo.h"
#include "nitro/PXI_init.h"
#include "nitro/RTC_api.h"
#include "nitro/RTC_convert.h"
#include "nitro/RTC_internal.h"
#include "nitro/mmap.h"
#include "nitro/systemWork.h"

#define RTC_LOCK_OFF 0
#define RTC_LOCK_ON 1

#define RTC_PXI_COMMAND_MASK 0x00007f00
#define RTC_PXI_COMMAND_SHIFT 8
#define RTC_PXI_RESULT_MASK 0x000000ff
#define RTC_PXI_RESULT_SHIFT 0

#define RTC_PXI_COMMAND_INTERRUPT 0x30

#define RTC_PXI_RESULT_SUCCESS 0
#define RTC_PXI_RESULT_INVALID_COMMAND 1
#define RTC_PXI_RESULT_ILLEGAL_STATUS 2
#define RTC_PXI_RESULT_BUSY 3
#define RTC_PXI_RESULT_FATAL_ERROR 4

#define RTC_INTERRUPT_MODE_NONE 0x0
#define RTC_INTERRUPT_MODE_ALARM 0x4

typedef enum RTCSequence
{
    RTC_SEQ_GET_DATE = 0,
    RTC_SEQ_GET_TIME,
    RTC_SEQ_GET_DATETIME,
    RTC_SEQ_SET_DATE,
    RTC_SEQ_SET_TIME,
    RTC_SEQ_SET_DATETIME,
    RTC_SEQ_GET_ALARM1_STATUS,
    RTC_SEQ_GET_ALARM2_STATUS,
    RTC_SEQ_GET_ALARM_PARAM,
    RTC_SEQ_SET_ALARM1_STATUS,
    RTC_SEQ_SET_ALARM2_STATUS,
    RTC_SEQ_SET_ALARM1_PARAM,
    RTC_SEQ_SET_ALARM2_PARAM,
    RTC_SEQ_SET_HOUR_FORMAT,
    RTC_SEQ_SET_REG_STATUS2,
    RTC_SEQ_SET_REG_ADJUST,
    RTC_SEQ_MAX
}
RTCSequence;

typedef struct RTCWork
{
    u32 lock;
    RTCCallback callback;
    void *buffer[2];
    void *callbackArg;
    u32 sequence;
    u32 index;
    RTCInterrupt interrupt;
    RTCResult commonResult;
}
RTCWork;

// Raw RTC registers mirrored by the ARM7 in the system work area
typedef struct RTCRawDate
{
    u32 year:8;
    u32 month:5;
    u32 dummy0:3;
    u32 day:6;
    u32 dummy1:2;
    u32 week:3;
    u32 dummy2:5;
}
RTCRawDate;

typedef struct RTCRawTime
{
    u32 hour:6;
    u32 afternoon:1;
    u32 dummy0:1;
    u32 minute:7;
    u32 dummy1:1;
    u32 second:7;
    u32 dummy2:9;
}
RTCRawTime;

typedef struct RTCRawStatus1
{
    u16 reset:1;
    u16 format:1;
    u16 dummy0:2;
    u16 intr1:1;
    u16 intr2:1;
    u16 bld:1;
    u16 poc:1;
    u16 dummy1:8;
}
RTCRawStatus1;

typedef struct RTCRawStatus2
{
    u16 intr_mode:4;
    u16 dummy0:2;
    u16 intr2_mode:1;
    u16 test:1;
    u16 dummy1:8;
}
RTCRawStatus2;

typedef struct RTCRawAlarm
{
    u32 week:3;
    u32 dummy0:3;
    u32 afternoon:1;
    u32 we:1;
    u32 hour:6;
    u32 dummy1:1;
    u32 he:1;
    u32 minute:7;
    u32 me:1;
    u32 dummy2:8;
}
RTCRawAlarm;

typedef struct RTCRawData
{
    union
    {
        struct
        {
            RTCRawDate date;
            RTCRawTime time;
        }
        t;
        struct
        {
            RTCRawStatus1 status1;
            RTCRawStatus2 status2;
            RTCRawAlarm alarm;
        }
        a;
    };
}
RTCRawData;

#define RTC_RAW_DATA ((RTCRawData *)(OS_GetSystemWork()->real_time_clock))

extern RTCWork rtcWork;
extern u16 rtcInitialized;

static void RtcCommonCallback(PXIFifoTag tag, u32 data, BOOL err);
static u32 RtcBCD2HEX(u32 bcd);
static void RtcGetResultCallback(RTCResult result, void *arg);
static void RtcWaitBusy(void);

// 0x0213e630
void RTC_Init(void)
{
    if (rtcInitialized)
    {
        return;
    }
    rtcInitialized = 1;

    rtcWork.lock = RTC_LOCK_OFF;
    rtcWork.callback = NULL;
    rtcWork.interrupt = NULL;
    rtcWork.buffer[0] = NULL;
    rtcWork.buffer[1] = NULL;

    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_RTC, PXI_PROC_ARM7))
    {
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_RTC, RtcCommonCallback);
}

// 0x0213e6a4
RTCResult RTC_GetTimeAsync(RTCTime *time, RTCCallback callback, void *arg)
{
    OSIntrMode enabled;

    enabled = OS_DisableInterrupts();
    if (rtcWork.lock != RTC_LOCK_OFF)
    {
        (void)OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    rtcWork.lock = RTC_LOCK_ON;
    (void)OS_RestoreInterrupts(enabled);

    rtcWork.sequence = RTC_SEQ_GET_TIME;
    rtcWork.index = 0;
    rtcWork.buffer[0] = (void *)time;
    rtcWork.callback = callback;
    rtcWork.callbackArg = arg;
    if (RTCi_ReadRawTimeAsync())
    {
        return RTC_RESULT_SUCCESS;
    }
    else
    {
        return RTC_RESULT_SEND_ERROR;
    }
}

// 0x0213e714
RTCResult RTC_GetTime(RTCTime *time)
{
    rtcWork.commonResult = RTC_GetTimeAsync(time, RtcGetResultCallback, NULL);
    if (rtcWork.commonResult == RTC_RESULT_SUCCESS)
    {
        RtcWaitBusy();
    }
    return rtcWork.commonResult;
}

// 0x0213e74c
static void RtcCommonCallback(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused(tag)
    u8 command;
    u8 result;
    RTCResult callback_result;

    if (err)
    {
        if (rtcWork.index)
        {
            rtcWork.index = 0;
        }
        if (rtcWork.lock != RTC_LOCK_OFF)
        {
            rtcWork.lock = RTC_LOCK_OFF;
        }
        if (rtcWork.callback)
        {
            RTCCallback cb = rtcWork.callback;

            rtcWork.callback = NULL;
            cb(RTC_RESULT_FATAL_ERROR, rtcWork.callbackArg);
        }
        return;
    }

    command = (u8)((data & RTC_PXI_COMMAND_MASK) >> RTC_PXI_COMMAND_SHIFT);
    result = (u8)((data & RTC_PXI_RESULT_MASK) >> RTC_PXI_RESULT_SHIFT);

    if (command == RTC_PXI_COMMAND_INTERRUPT)
    {
        if (rtcWork.interrupt)
        {
            rtcWork.interrupt();
        }
        return;
    }

    if (result == RTC_PXI_RESULT_SUCCESS)
    {
        callback_result = RTC_RESULT_SUCCESS;
        switch (rtcWork.sequence)
        {
        case RTC_SEQ_GET_DATE:
            {
                RTCDate *pDst = (RTCDate *)(rtcWork.buffer[0]);
                RTCRawDate *pSrc = &(RTC_RAW_DATA->t.date);

                pDst->year = RtcBCD2HEX(pSrc->year);
                pDst->month = RtcBCD2HEX(pSrc->month);
                pDst->day = RtcBCD2HEX(pSrc->day);
                pDst->week = RTC_GetDayOfWeek(pDst);
            }
            break;
        case RTC_SEQ_GET_TIME:
            {
                RTCTime *pDst = (RTCTime *)(rtcWork.buffer[0]);
                RTCRawTime *pSrc = &(RTC_RAW_DATA->t.time);

                pDst->hour = RtcBCD2HEX(pSrc->hour);
                pDst->minute = RtcBCD2HEX(pSrc->minute);
                pDst->second = RtcBCD2HEX(pSrc->second);
            }
            break;
        case RTC_SEQ_GET_DATETIME:
            {
                RTCDate *pDst = (RTCDate *)(rtcWork.buffer[0]);
                RTCRawDate *pSrc = &(RTC_RAW_DATA->t.date);

                pDst->year = RtcBCD2HEX(*(u32 *)pSrc & 0xff);  // (year; pSrc->year gives lsl/lsr)
                pDst->month = RtcBCD2HEX(pSrc->month);
                pDst->day = RtcBCD2HEX(pSrc->day);
                pDst->week = RTC_GetDayOfWeek(pDst);
            }
            {
                RTCTime *pDst = (RTCTime *)(rtcWork.buffer[1]);
                RTCRawTime *pSrc = &(RTC_RAW_DATA->t.time);

                pDst->hour = RtcBCD2HEX(pSrc->hour);
                pDst->minute = RtcBCD2HEX(pSrc->minute);
                pDst->second = RtcBCD2HEX(pSrc->second);
            }
            break;
        case RTC_SEQ_SET_DATE:
        case RTC_SEQ_SET_TIME:
        case RTC_SEQ_SET_DATETIME:
            break;
        case RTC_SEQ_GET_ALARM1_STATUS:
            {
                RTCAlarmStatus *pDst = (RTCAlarmStatus *)(rtcWork.buffer[0]);
                RTCRawStatus2 *pSrc = &(RTC_RAW_DATA->a.status2);

                switch (pSrc->intr_mode)
                {
                case RTC_INTERRUPT_MODE_ALARM:
                    *pDst = RTC_ALARM_STATUS_ON;
                    break;
                default:
                    *pDst = RTC_ALARM_STATUS_OFF;
                }
            }
            break;
        case RTC_SEQ_GET_ALARM2_STATUS:
            {
                RTCAlarmStatus *pDst = (RTCAlarmStatus *)(rtcWork.buffer[0]);
                RTCRawStatus2 *pSrc = &(RTC_RAW_DATA->a.status2);

                if (pSrc->intr2_mode)
                {
                    *pDst = RTC_ALARM_STATUS_ON;
                }
                else
                {
                    *pDst = RTC_ALARM_STATUS_OFF;
                }
            }
            break;
        case RTC_SEQ_GET_ALARM_PARAM:
            {
                RTCAlarmParam *pDst = (RTCAlarmParam *)(rtcWork.buffer[0]);
                RTCRawAlarm *pSrc = &(RTC_RAW_DATA->a.alarm);

                pDst->week = (RTCWeek)(pSrc->week);
                pDst->hour = RtcBCD2HEX(pSrc->hour);
                pDst->minute = RtcBCD2HEX(pSrc->minute);
                pDst->enable = RTC_ALARM_ENABLE_NONE;
                if (pSrc->we)
                {
                    pDst->enable += RTC_ALARM_ENABLE_WEEK;
                }
                if (pSrc->he)
                {
                    pDst->enable += RTC_ALARM_ENABLE_HOUR;
                }
                if (pSrc->me)
                {
                    pDst->enable += RTC_ALARM_ENABLE_MINUTE;
                }
            }
            break;
        case RTC_SEQ_SET_ALARM1_STATUS:
            if (rtcWork.index == 0)
            {
                RTCRawStatus2 *pDst = &(RTC_RAW_DATA->a.status2);

                if (*(RTCAlarmStatus *)(rtcWork.buffer[0]) == RTC_ALARM_STATUS_ON)
                {
                    if (pDst->intr_mode != RTC_INTERRUPT_MODE_ALARM)
                    {
                        rtcWork.index++;
                        pDst->intr_mode = RTC_INTERRUPT_MODE_ALARM;
                        if (!RTCi_WriteRawStatus2Async())
                        {
                            rtcWork.index = 0;
                            callback_result = RTC_RESULT_SEND_ERROR;
                        }
                    }
                }
                else
                {
                    if (pDst->intr_mode != RTC_INTERRUPT_MODE_NONE)
                    {
                        rtcWork.index++;
                        pDst->intr_mode = RTC_INTERRUPT_MODE_NONE;
                        if (!RTCi_WriteRawStatus2Async())
                        {
                            rtcWork.index = 0;
                            callback_result = RTC_RESULT_SEND_ERROR;
                        }
                    }
                }
            }
            else
            {
                rtcWork.index = 0;
            }
            break;
        case RTC_SEQ_SET_ALARM2_STATUS:
            if (rtcWork.index == 0)
            {
                RTCRawStatus2 *pDst = &(RTC_RAW_DATA->a.status2);

                if (*(RTCAlarmStatus *)(rtcWork.buffer[0]) == RTC_ALARM_STATUS_ON)
                {
                    if (!pDst->intr2_mode)
                    {
                        rtcWork.index++;
                        pDst->intr2_mode = 1;
                        if (!RTCi_WriteRawStatus2Async())
                        {
                            rtcWork.index = 0;
                            callback_result = RTC_RESULT_SEND_ERROR;
                        }
                    }
                }
                else
                {
                    if (pDst->intr2_mode)
                    {
                        rtcWork.index++;
                        pDst->intr2_mode = 0;
                        if (!RTCi_WriteRawStatus2Async())
                        {
                            rtcWork.index = 0;
                            callback_result = RTC_RESULT_SEND_ERROR;
                        }
                    }
                }
            }
            else
            {
                rtcWork.index = 0;
            }
            break;
        case RTC_SEQ_SET_ALARM1_PARAM:
        case RTC_SEQ_SET_ALARM2_PARAM:
        case RTC_SEQ_SET_HOUR_FORMAT:
        case RTC_SEQ_SET_REG_STATUS2:
        case RTC_SEQ_SET_REG_ADJUST:
            break;
        default:
            rtcWork.index = 0;
            callback_result = RTC_RESULT_INVALID_COMMAND;
        }
    }
    else
    {
        rtcWork.index = 0;
        switch (result)
        {
        case RTC_PXI_RESULT_INVALID_COMMAND:
            callback_result = RTC_RESULT_INVALID_COMMAND;
            break;
        case RTC_PXI_RESULT_ILLEGAL_STATUS:
            callback_result = RTC_RESULT_ILLEGAL_STATUS;
            break;
        case RTC_PXI_RESULT_BUSY:
            callback_result = RTC_RESULT_BUSY;
            break;
        case RTC_PXI_RESULT_FATAL_ERROR:
        default:
            callback_result = RTC_RESULT_FATAL_ERROR;
        }
    }

    if (rtcWork.index == 0)
    {
        if (rtcWork.lock != RTC_LOCK_OFF)
        {
            rtcWork.lock = RTC_LOCK_OFF;
        }
        if (rtcWork.callback)
        {
            RTCCallback cb = rtcWork.callback;

            rtcWork.callback = NULL;
            cb(callback_result, rtcWork.callbackArg);
        }
    }
}

// 0x0213ec9c
static u32 RtcBCD2HEX(u32 bcd)
{
    u32 hex = 0;
    s32 i;
    s32 w;

    for (i = 0; i < 8; i++)
    {
        if (((bcd >> (i * 4)) & 0x0000000f) >= 0x0a)
        {
            return 0;
        }
    }

    for (i = 0, w = 1; i < 8; i++, w *= 10)
    {
        hex += (((bcd >> (i * 4)) & 0x0000000f) * w);
    }
    return hex;
}

// 0x0213ed0c
static void RtcGetResultCallback(RTCResult result, void *arg)
{
#pragma unused(arg)
    rtcWork.commonResult = result;
}

// 0x0213ed1c
static asm void RtcWaitBusy(void)
{
    ldr r12, =rtcWork
@1:
    ldr r0, [r12, #0]
    cmp r0, #RTC_LOCK_ON
    beq @1
    bx lr
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
u16 rtcInitialized;
RTCWork rtcWork;
