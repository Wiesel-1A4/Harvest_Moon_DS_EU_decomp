// mwcc: 2.0/base -lang c99
// TPData/TPCalibrateParam based on pret/pokediamond's decompilation (tp.h)
#include "nitro/types.h"
#include "nitro/registers.h"
#include "nitro/OS_system.h"
#include "nitro/OS_terminate_proc.h"
#include "nitro/PXI_init.h"
#include "nitro/PXI_fifo.h"

#define TP_RAW_DATA_ADDR      0x027fffaa  // HW_TOUCHPANEL_BUF
#define TP_USER_INFO_ADDR     0x027ffc80  // HW_NVRAM_USER_INFO

#define SPI_PXI_START_BIT     0x02000000
#define SPI_PXI_END_BIT       0x01000000
#define SPI_PXI_INDEX_SHIFT   16

typedef enum
{
    TP_REQUEST_COMMAND_SAMPLING = 0,
    TP_REQUEST_COMMAND_AUTO_ON = 1,
    TP_REQUEST_COMMAND_AUTO_OFF = 2,
    TP_REQUEST_COMMAND_SET_STABILITY = 3,
    TP_REQUEST_COMMAND_AUTO_SAMPLING = 0x10
} TPRequestCommand;

typedef enum
{
    TP_RESULT_SUCCESS = 0,
    TP_RESULT_INVALID_PARAMETER,
    TP_RESULT_ILLEGAL_STATUS,
    TP_RESULT_EXCLUSIVE,
    TP_RESULT_PXI_BUSY
} TPRequestResult;

typedef struct
{
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData;

typedef struct
{
    s16 x0;
    s16 y0;
    s16 xDotSize;
    s16 yDotSize;
} TPCalibrateParam;

typedef struct
{
    s32 x0;
    s32 xDotSize;
    s32 xDotSizeInv;
    s32 y0;
    s32 yDotSize;
    s32 yDotSizeInv;
} TPiCalibrateParam;

typedef void (*TPRecvCallback)(TPRequestCommand command, u8 result, u16 index);

typedef struct
{
    TPRecvCallback callback;      // 0x00
    TPData buf;                   // 0x04
    u16 index;                    // 0x0c
    u16 frequence;                // 0x0e
    TPData *samplingBufs;         // 0x10
    u16 bufSize;                  // 0x14
    TPiCalibrateParam calibrate;  // 0x18
    u16 calibrate_flg;            // 0x30
    vu16 state;                   // 0x32
    vu16 err_flg;                 // 0x34
    vu16 command_flg;             // 0x36
} TPStatus;

typedef union
{
    struct
    {
        u32 x:12;
        u32 y:12;
        u32 touch:1;
        u32 validity:2;
        u32 dummy:5;
    } e;
    u32 raw;
    u16 halfs[2];
} SPITpData;

extern u16 data_022c1070;  // initialized
extern TPStatus tpState;

static inline void CP_SetDiv32_32(u32 numer, u32 denom)
{
    reg_CP_DIVCNT = 0;
    *(REGType32 *)REG_DIV_NUMER_ADDR = numer;
    *(REGType64 *)0x4000298 = denom;
}

static inline void CP_WaitDiv(void)
{
    while (reg_CP_DIVCNT & 0x8000) {}
}

static inline s32 CP_GetDivResult32(void)
{
    return (s32)reg_CP_DIV_RESULT_L;
}

BOOL TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1,
                           u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2);

static inline void TPi_SetTPData(TPData *p, SPITpData *src)
{
    p->x = (u16)src->e.x;
    p->y = (u16)src->e.y;
    p->touch = (u8)src->e.touch;
    p->validity = (u8)src->e.validity;
}

// 0x0213d3bc
static void TPi_TpCallback(PXIFifoTag tag, u32 data, BOOL err)
{
    u16 result;
    u16 command;
    SPITpData temp;

    result = (u16)data;
    command = (u16)((result & 0x7f00) >> 8);

    if (err)
    {
        tpState.err_flg |= 1 << command;
        if (tpState.callback)
        {
            tpState.callback((TPRequestCommand)command, TP_RESULT_PXI_BUSY, 0);
        }
        return;
    }

    if (command == TP_REQUEST_COMMAND_AUTO_SAMPLING)
    {
        tpState.index++;
        if (tpState.index >= tpState.bufSize)
        {
            tpState.index = 0;
        }
        temp.halfs[0] = *(u16 *)TP_RAW_DATA_ADDR;
        temp.halfs[1] = *(u16 *)(TP_RAW_DATA_ADDR + 2);
        TPi_SetTPData(&tpState.samplingBufs[tpState.index], &temp);
        if (tpState.callback)
        {
            tpState.callback((TPRequestCommand)command, TP_RESULT_SUCCESS, (u8)tpState.index);
        }
        return;
    }

    if (!(data & SPI_PXI_END_BIT))
    {
        return;
    }

    {
        u32 res;
        switch ((u8)result)
        {
        case 0:
            switch (command)
            {
            case TP_REQUEST_COMMAND_SAMPLING:
                {
                    SPITpData temp2;
                    temp2.halfs[0] = *(u16 *)TP_RAW_DATA_ADDR;
                    temp2.halfs[1] = *(u16 *)(TP_RAW_DATA_ADDR + 2);
                    TPi_SetTPData(&tpState.buf, &temp2);
                }
                tpState.state = 0;
                break;
            case TP_REQUEST_COMMAND_AUTO_ON:
                tpState.state = 2;
                break;
            case TP_REQUEST_COMMAND_AUTO_OFF:
                tpState.state = 0;
                break;
            }
            tpState.command_flg &= ~(1 << command);
            if (tpState.callback)
            {
                tpState.callback((TPRequestCommand)command, TP_RESULT_SUCCESS, 0);
            }
            return;
        case 4:
            res = TP_RESULT_EXCLUSIVE;
            goto error;
        case 2:
            res = TP_RESULT_INVALID_PARAMETER;
            goto error;
        case 3:
            res = TP_RESULT_ILLEGAL_STATUS;
        error:
            tpState.err_flg |= 1 << command;
            tpState.command_flg &= ~(1 << command);
            if (tpState.callback)
            {
                tpState.callback((TPRequestCommand)command, (u8)res, 0);
            }
            return;
        case 1:
        default:
            OS_Terminate();
            return;
        }
    }
}

// 0x0213d63c
void TP_Init(void)
{
    if (data_022c1070)
    {
        return;
    }
    data_022c1070 = 1;

    PXI_Init();

    tpState.index = 0;
    tpState.callback = NULL;
    tpState.samplingBufs = NULL;
    tpState.state = 0;
    tpState.calibrate_flg = FALSE;
    tpState.command_flg = 0;
    tpState.err_flg = 0;

    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_TOUCHPANEL, PXI_PROC_ARM7))
    {
    }

    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_TOUCHPANEL, TPi_TpCallback);
}

// 0x0213d6b8
BOOL TP_GetUserInfo(TPCalibrateParam *calibrate)
{
    u8 *info = (u8 *)TP_USER_INFO_ADDR;
    u16 x1, y1, x2, y2, dx1, dy1, dx2, dy2;
    x1 = *(u16 *)(info + 0x58);
    y1 = *(u16 *)(info + 0x5a);
    dx1 = *(u8 *)(info + 0x5c);
    dy1 = *(u8 *)(info + 0x5d);
    x2 = *(u16 *)(info + 0x5e);
    y2 = *(u16 *)(info + 0x60);
    dx2 = *(u8 *)(info + 0x62);
    dy2 = *(u8 *)(info + 0x63);

    if (x1 == 0 && x2 == 0 && y1 == 0 && y2 == 0)
    {
        return FALSE;
    }

    if (TP_CalcCalibrateParam(calibrate, x1, y1, dx1, dy1, x2, y2, dx2, dy2))
    {
        return FALSE;
    }
    return TRUE;
}

// 0x0213d72c
void TP_SetCalibrateParam(const TPCalibrateParam *param)
{
    OSIntrMode enabled;

    if (param == NULL)
    {
        tpState.calibrate_flg = FALSE;
        return;
    }

    enabled = OS_DisableInterrupts();

    CP_SetDiv32_32(0x10000000, (u32)param->xDotSize);
    tpState.calibrate.x0 = param->x0;
    tpState.calibrate.xDotSize = param->xDotSize;
    CP_WaitDiv();
    tpState.calibrate.xDotSizeInv = CP_GetDivResult32();

    CP_SetDiv32_32(0x10000000, (u32)param->yDotSize);
    tpState.calibrate.y0 = param->y0;
    tpState.calibrate.yDotSize = param->yDotSize;
    CP_WaitDiv();
    tpState.calibrate.yDotSizeInv = CP_GetDivResult32();

    (void)OS_RestoreInterrupts(enabled);

    tpState.calibrate_flg = TRUE;
}

static inline BOOL TPi_AutoSamplingOn(u16 vcount, u8 frequence)
{
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_TOUCHPANEL,
                           SPI_PXI_START_BIT | (TP_REQUEST_COMMAND_AUTO_ON << 8) | frequence, FALSE) < 0)
    {
        return FALSE;
    }
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_TOUCHPANEL,
                           SPI_PXI_END_BIT | (1 << SPI_PXI_INDEX_SHIFT) | vcount, FALSE) < 0)
    {
        return FALSE;
    }
    return TRUE;
}

// 0x0213d80c
void TP_RequestAutoSamplingStartAsync(u16 vcount, u16 frequence, TPData samplingBufs[], u16 bufSize)
{
    u32 i;
    OSIntrMode enabled;

    tpState.samplingBufs = samplingBufs;
    tpState.index = 0;
    tpState.frequence = frequence;
    tpState.bufSize = bufSize;
    for (i = 0; i < bufSize; i++)
    {
        tpState.samplingBufs[i].touch = 0;
    }

    enabled = OS_DisableInterrupts();
    if (!(u8)TPi_AutoSamplingOn(vcount, (u8)frequence))
    {
        (void)OS_RestoreInterrupts(enabled);
        tpState.err_flg |= 1 << TP_REQUEST_COMMAND_AUTO_ON;
        if (tpState.callback)
        {
            tpState.callback(TP_REQUEST_COMMAND_AUTO_ON, TP_RESULT_PXI_BUSY, 0);
        }
        return;
    }
    tpState.command_flg |= 1 << TP_REQUEST_COMMAND_AUTO_ON;
    tpState.err_flg &= ~(1 << TP_REQUEST_COMMAND_AUTO_ON);
    (void)OS_RestoreInterrupts(enabled);
}

// 0x0213d90c
u16 TP_GetLatestIndexInAuto(void)
{
    return tpState.index;
}

// 0x0213d91c
BOOL TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1,
                           u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2)
{
    s32 rx_width, dx_width, ry_width, dy_width;
    s32 tmp32;
    OSIntrMode enabled;

    if (raw_x1 >= 0x1000 || raw_y1 >= 0x1000 || raw_x2 >= 0x1000 || raw_y2 >= 0x1000)
    {
        return TRUE;
    }
    if (dx1 >= 0x100 || dx2 >= 0x100 || dy1 >= 0xc0 || dy2 >= 0xc0)
    {
        return TRUE;
    }
    if (dx1 == dx2 || dy1 == dy2 || raw_x1 == raw_x2 || raw_y1 == raw_y2)
    {
        return TRUE;
    }

    enabled = OS_DisableInterrupts();

    rx_width = raw_x1 - raw_x2;
    dx_width = dx1 - dx2;
    CP_SetDiv32_32((u32)(rx_width << 8), (u32)dx_width);
    ry_width = raw_y1 - raw_y2;
    dy_width = dy1 - dy2;
    CP_WaitDiv();
    tmp32 = CP_GetDivResult32();
    CP_SetDiv32_32((u32)(ry_width << 8), (u32)dy_width);

    if (tmp32 >= 0x8000 || tmp32 < -0x8000)
    {
        (void)OS_RestoreInterrupts(enabled);
        return TRUE;
    }
    calibrate->xDotSize = (s16)tmp32;
    tmp32 = (s16)((((raw_x1 + raw_x2) << 8) - calibrate->xDotSize * (dx1 + dx2)) >> 7);
    if (tmp32 >= 0x8000 || tmp32 < -0x8000)
    {
        (void)OS_RestoreInterrupts(enabled);
        return TRUE;
    }
    calibrate->x0 = (s16)tmp32;

    CP_WaitDiv();
    tmp32 = CP_GetDivResult32();
    (void)OS_RestoreInterrupts(enabled);

    if (tmp32 >= 0x8000 || tmp32 < -0x8000)
    {
        return TRUE;
    }
    calibrate->yDotSize = (s16)tmp32;
    tmp32 = (s16)((((raw_y1 + raw_y2) << 8) - calibrate->yDotSize * (dy1 + dy2)) >> 7);
    if (tmp32 >= 0x8000 || tmp32 < -0x8000)
    {
        return TRUE;
    }
    calibrate->y0 = (s16)tmp32;

    return FALSE;
}

// 0x0213db08
void TP_GetCalibratedPoint(TPData *disp, const TPData *raw)
{
    TPiCalibrateParam *cal;

    if (!tpState.calibrate_flg)
    {
        *disp = *raw;
        return;
    }

    cal = &tpState.calibrate;

    disp->touch = raw->touch;
    disp->validity = raw->validity;

    if (raw->touch == 0)
    {
        disp->x = 0;
        disp->y = 0;
        return;
    }

    disp->x = (u16)((((s64)(raw->x << 2) - cal->x0) * cal->xDotSizeInv) >> 22);
    if ((s16)disp->x < 0)
    {
        disp->x = 0;
    }
    else if ((s16)disp->x > 255)
    {
        disp->x = 255;
    }

    disp->y = (u16)((((s64)(raw->y << 2) - cal->y0) * cal->yDotSizeInv) >> 22);
    if ((s16)disp->y < 0)
    {
        disp->y = 0;
    }
    else if ((s16)disp->y > 191)
    {
        disp->y = 191;
    }
}

// 0x0213dc28
void TP_WaitBusy(u32 command_flgs)
{
    while (tpState.command_flg & command_flgs)
    {
    }
}

// 0x0213dc40
u32 TP_CheckError(u32 command_flgs)
{
    return (u32)(tpState.err_flg & command_flgs);
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
TPStatus tpState;
u16 data_022c1070;
