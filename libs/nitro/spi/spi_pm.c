// mwcc: 2.0/base -lang c99
#include "nitro/nitro.h"
#include "nitro/registers.h"
#include "nitro/OS_system.h"
#include "nitro/OS_interrupt.h"
#include "nitro/OS_mutex.h"
#include "nitro/OS_terminate_proc.h"
#include "nitro/PXI_init.h"
#include "nitro/PXI_fifo.h"
#include "nitro/CTRDG_common.h"
#include "nitro/SPI_pm.h"

void GX_DispOff(void);
void GX_DispOn(void);

#define PM_RESULT_SUCCESS     0
#define PM_RESULT_BUSY        1
#define PM_RESULT_ERROR       2
#define PM_INVALID_COMMAND    0xffff

#define SPI_PXI_START_BIT     0x02000000
#define SPI_PXI_END_BIT       0x01000000
#define SPI_PXI_INDEX_SHIFT   16

#define PM_VBLANK_COUNT_ADDR  0x027ffc3c  // HW_VBLANK_COUNT_BUF
#define PM_BOOT_TYPE_ADDR     0x027ffc40  // HW_WM_BOOT_BUF

typedef void (*PMCallback)(u32 result, void *arg);

typedef struct
{
    BOOL lock;            // 0x00
    PMCallback callback;  // 0x04
    void *callbackArg;    // 0x08
    u32 *data;            // 0x0c
} PMiWork;

typedef struct
{
    u16 flag;             // 0x00
    u16 *buffer;          // 0x04
} PMiRegisterBuffer;

typedef struct
{
    u16 initialized;                          // 0x00 (data_022c10ac)
    PMSleepCallbackInfo *preSleepCallbackList;  // 0x04 (data_022c10b0)
    PMSleepCallbackInfo *postSleepCallbackList; // 0x08 (data_022c10b4)
} PMiStatic;

extern PMiStatic data_022c10ac;
extern u32 PMi_LCDCount;
extern OSMutex PMi_Mutex;
extern vu32 data_022c10d4;
extern vu32 data_022c10d8;
extern PMiRegisterBuffer PMi_RegisterBuffer[5];
extern PMiWork PMi_Work;

static inline u32 PMi_GetVBlankCount(void)
{
    return *(vu32 *)PM_VBLANK_COUNT_ADDR;
}

static void PMi_CommonCallback(PXIFifoTag tag, u32 data, BOOL err);
static void PMi_SendPxiData(u32 data);
BOOL PMi_SetLCDPower(u32 sw, u32 led, BOOL skip, BOOL isSync);
u32 PM_GetLCDPower(void);
static void PMi_ExecuteList(PMSleepCallbackInfo *info);

// 0x0213dc54
static BOOL PMi_Lock(void)
{
    OSIntrMode enabled = OS_DisableInterrupts();

    if (PMi_Work.lock)
    {
        (void)OS_RestoreInterrupts(enabled);
        return FALSE;
    }
    PMi_Work.lock = TRUE;
    (void)OS_RestoreInterrupts(enabled);
    return TRUE;
}

// 0x0213dc90
static void PMi_WaitBusy(void)
{
    volatile BOOL *p = &PMi_Work.lock;
    while (*p)
    {
    }
}

// 0x0213dca8
static void PMi_DummyCallback(u32 result, void *arg)
{
    *(u32 *)arg = result;
}

// 0x0213dcb0
static void PMi_CallCallbackAndUnlock(u32 result)
{
    PMCallback callback = PMi_Work.callback;
    void *arg = PMi_Work.callbackArg;

    if (PMi_Work.lock)
    {
        PMi_Work.lock = FALSE;
    }
    if (callback)
    {
        PMi_Work.callback = NULL;
        callback(result, arg);
    }
}

// 0x0213dcec
void PM_Init(void)
{
    s32 i;

    if (data_022c10ac.initialized)
    {
        return;
    }
    data_022c10ac.initialized = TRUE;

    PMi_Work.lock = FALSE;
    PMi_Work.callback = NULL;

    PXI_Init();

    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_PM, PXI_PROC_ARM7))
    {
    }

    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_PM, PMi_CommonCallback);

    for (i = 0; i < 5; i++)
    {
        PMi_RegisterBuffer[i].flag = 0;
    }

    OS_InitMutex(&PMi_Mutex);

    PMi_LCDCount = PMi_GetVBlankCount();
}

// 0x0213dd9c
static void PMi_CommonCallback(PXIFifoTag tag, u32 data, BOOL err)
{
    u16 command;
    u16 result;

    if (err)
    {
        PMi_CallCallbackAndUnlock(PM_RESULT_ERROR);
        return;
    }

    command = (u16)((data & 0x7f00) >> 8);
    result = (u16)(data & 0xff);

    if (command >= 0x70 && command <= 0x73)
    {
        u32 index = (u32)(command - 0x70);
        u16 value = (u8)result;
        if (PMi_RegisterBuffer[index].buffer)
        {
            *PMi_RegisterBuffer[index].buffer = value;
        }
        PMi_RegisterBuffer[index].flag = 1;
        result = PM_RESULT_SUCCESS;
    }
    else if (command == 0x60)
    {
        data_022c10d8 = 1;
    }
    else if (command == 0x62)
    {
        data_022c10d4 = 1;
    }
    else if (command == 0x67)
    {
        if (PMi_Work.data)
        {
            *PMi_Work.data = result;
        }
        result = PM_RESULT_SUCCESS;
    }

    PMi_CallCallbackAndUnlock(result);
}

// 0x0213de6c
static u32 PMi_SendSleepStart(u16 trigger, u16 keyIntrData)
{
    if (!PMi_Lock())
    {
        return PM_RESULT_BUSY;
    }

    data_022c10d8 = 0;
    PMi_SendPxiData(SPI_PXI_START_BIT | SPI_PXI_END_BIT | (0x60 << 8));
    while (data_022c10d8 == 0)
    {
    }
    data_022c10d8 = 0;
    data_022c10d4 = 0;

    (void)PMi_SetLCDPower(0, 2, FALSE, FALSE);

    PMi_SendPxiData(SPI_PXI_START_BIT | (0x61 << 8) | (trigger & 0xff));
    PMi_SendPxiData(SPI_PXI_END_BIT | (1 << SPI_PXI_INDEX_SHIFT) | (keyIntrData & 0xffff));

    return PM_RESULT_SUCCESS;
}

// 0x0213df08
u32 PM_SendUtilityCommandAsync(u32 number, PMCallback callback, void *arg)
{
    if (!PMi_Lock())
    {
        return PM_RESULT_BUSY;
    }

    PMi_Work.callback = callback;
    PMi_Work.callbackArg = arg;

    PMi_SendPxiData(SPI_PXI_START_BIT | (0x63 << 8) | ((number >> 16) & 0xff));
    PMi_SendPxiData(SPI_PXI_END_BIT | (1 << SPI_PXI_INDEX_SHIFT) | (u16)number);

    return PM_RESULT_SUCCESS;
}

// 0x0213df68
u32 PMi_ReadRegisterAsync(u32 registerAddr, u16 *buffer, PMCallback callback, void *arg)
{
    if (!PMi_Lock())
    {
        return PM_RESULT_BUSY;
    }

    PMi_Work.callback = callback;
    PMi_Work.callbackArg = arg;

    PMi_RegisterBuffer[registerAddr].flag = 0;
    PMi_RegisterBuffer[registerAddr].buffer = buffer;

    PMi_SendPxiData(SPI_PXI_START_BIT | SPI_PXI_END_BIT | (0x65 << 8) | (registerAddr & 0xff));

    return PM_RESULT_SUCCESS;
}

// 0x0213dfd4
u32 PMi_ReadRegister(u32 registerAddr, u16 *buffer)
{
    u32 commandResult;
    u32 sendResult = PMi_ReadRegisterAsync(registerAddr, buffer, PMi_DummyCallback, &commandResult);

    if (sendResult != PM_RESULT_SUCCESS)
    {
        return sendResult;
    }
    PMi_WaitBusy();
    return commandResult;
}

// 0x0213dffc
u32 PMi_SetLEDAsync(u32 status, PMCallback callback, void *arg)
{
    u32 command;

    switch (status)
    {
    case 1:
        command = 1;
        break;
    case 3:
        command = 2;
        break;
    case 2:
        command = 3;
        break;
    default:
        command = 0;
        break;
    }

    if (command == 0)
    {
        return PM_INVALID_COMMAND;
    }
    return PM_SendUtilityCommandAsync(command, callback, arg);
}

// 0x0213e050
u32 PMi_SetLED(u32 status)
{
    u32 commandResult;
    u32 sendResult = PMi_SetLEDAsync(status, PMi_DummyCallback, &commandResult);

    if (sendResult != PM_RESULT_SUCCESS)
    {
        return sendResult;
    }
    PMi_WaitBusy();
    return commandResult;
}

// 0x0213e078
u32 PM_SetBackLightAsync(PMLCDTarget target, PMBackLightSwitch sw, PMCallback callback, void *arg)
{
    u32 command = 0;

    if (target == PM_LCD_TOP)
    {
        if (sw == PM_BACKLIGHT_ON)
        {
            command = 6;
        }
        if (sw == PM_BACKLIGHT_OFF)
        {
            command = 7;
        }
    }
    else if (target == PM_LCD_BOTTOM)
    {
        if (sw == PM_BACKLIGHT_ON)
        {
            command = 4;
        }
        if (sw == PM_BACKLIGHT_OFF)
        {
            command = 5;
        }
    }
    else if (target == PM_LCD_ALL)
    {
        if (sw == PM_BACKLIGHT_ON)
        {
            command = 8;
        }
        if (sw == PM_BACKLIGHT_OFF)
        {
            command = 9;
        }
    }

    if (command == 0)
    {
        return PM_INVALID_COMMAND;
    }
    return PM_SendUtilityCommandAsync(command, callback, arg);
}

// 0x0213e0f4
u32 PM_SetBackLight(PMLCDTarget target, PMBackLightSwitch sw)
{
    u32 commandResult;
    u32 sendResult = PM_SetBackLightAsync(target, sw, PMi_DummyCallback, &commandResult);

    if (sendResult != PM_RESULT_SUCCESS)
    {
        return sendResult;
    }
    PMi_WaitBusy();
    return commandResult;
}

// 0x0213e11c
u32 PM_ForceToPowerOffAsync(PMCallback callback, void *arg)
{
    return PM_SendUtilityCommandAsync(0xe, callback, arg);
}

// 0x0213e134
u32 PM_ForceToPowerOff(void)
{
    u32 commandResult;
    u32 sendResult = PM_ForceToPowerOffAsync(PMi_DummyCallback, &commandResult);

    if (sendResult != PM_RESULT_SUCCESS)
    {
        return sendResult;
    }
    PMi_WaitBusy();
    return commandResult;
}

// 0x0213e15c
u32 PM_GetBackLight(PMBackLightSwitch *top, PMBackLightSwitch *bottom)
{
    u32 result;
    u16 status;

    result = PMi_ReadRegister(0, &status);
    if (result != PM_RESULT_SUCCESS)
    {
        return result;
    }

    if (top)
    {
        *top = (status & 8) ? PM_BACKLIGHT_ON : PM_BACKLIGHT_OFF;
    }
    if (bottom)
    {
        *bottom = (status & 4) ? PM_BACKLIGHT_ON : PM_BACKLIGHT_OFF;
    }
    return result;
}

// 0x0213e1b8
static void PMi_SendPxiData(u32 data)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, data, FALSE) != PXI_FIFO_SUCCESS)
    {
    }
}

// 0x0213e1e4
void PM_GoSleepMode(PMWakeUpTrigger trigger, PMLogic logic, u16 keyPattern)
{
    OSIntrMode enabled;
    OSIrqMask prepIntrMask;
    u32 lcdPower;
    PMBackLightSwitch top, bottom;
    vu32 vcount;
    BOOL powerOffFlag = FALSE;
    u32 dispMain, dispSub;
    u16 sleepTrigger;
    BOOL prepIrq;

    PMi_ExecuteList(data_022c10ac.preSleepCallbackList);

    prepIrq = OS_DisableIrq();
    enabled = OS_DisableInterrupts();
    prepIntrMask = OS_DisableIrqMask(0x3fffff);
    (void)OS_SetIrqMask(0x40000);
    (void)OS_RestoreInterrupts(enabled);
    (void)OS_EnableIrq();

    if (trigger & PM_TRIGGER_CARD)
    {
        if (*(u16 *)PM_BOOT_TYPE_ADDR == 2)
        {
            trigger &= ~PM_TRIGGER_CARD;
        }
    }
    if (trigger & PM_TRIGGER_CARTRIDGE)
    {
        if (!CTRDG_IsExisting())
        {
            trigger &= ~PM_TRIGGER_CARTRIDGE;
        }
    }

    dispMain = reg_GX_DISPCNT;
    dispSub = reg_GXS_DB_DISPCNT;

    lcdPower = PM_GetLCDPower();
    (void)PM_GetBackLight(&top, &bottom);
    (void)PM_SetBackLight(PM_LCD_ALL, PM_BACKLIGHT_OFF);

    vcount = PMi_GetVBlankCount();
    while (vcount == PMi_GetVBlankCount())
    {
    }
    vcount = PMi_GetVBlankCount();

    GX_DispOff();
    reg_GXS_DB_DISPCNT &= ~0x10000;

    while (vcount == PMi_GetVBlankCount())
    {
    }
    vcount = PMi_GetVBlankCount();
    while (vcount == PMi_GetVBlankCount())
    {
    }

    sleepTrigger = (u16)(trigger | (top << 5) | (bottom << 6));
    while (PMi_SendSleepStart(sleepTrigger, (u16)(logic | keyPattern)) != PM_RESULT_SUCCESS)
    {
    }

    OS_Halt();
    OS_SpinWait(0x00332340);

    if (trigger & PM_TRIGGER_CARD)
    {
        if (reg_OS_IF & 0x100000)
        {
            powerOffFlag = TRUE;
        }
    }

    if (!powerOffFlag)
    {
        if (lcdPower == 1)
        {
            (void)PMi_SetLCDPower(1, 1, TRUE, FALSE);
            GX_DispOn();
        }
        else
        {
            (void)PMi_SetLED(1);
        }

        reg_GX_DISPCNT = dispMain;
        reg_GXS_DB_DISPCNT = dispSub;
    }

    (void)OS_DisableInterrupts();
    (void)OS_SetIrqMask(prepIntrMask);
    (void)OS_RestoreInterrupts(enabled);
    (void)OS_RestoreIrq(prepIrq);

    if (powerOffFlag)
    {
        (void)PM_ForceToPowerOff();
    }

    PMi_ExecuteList(data_022c10ac.postSleepCallbackList);
}

// 0x0213e410
BOOL PMi_SetLCDPower(u32 sw, u32 led, BOOL skip, BOOL isSync)
{
    switch (sw)
    {
    case 1:
        if (!skip && PMi_GetVBlankCount() - PMi_LCDCount <= 7)
        {
            return FALSE;
        }
        if (led)
        {
            if (isSync)
            {
                (void)PMi_SetLED(led);
            }
            else
            {
                (void)PMi_SetLEDAsync(led, NULL, NULL);
            }
        }
        reg_GX_POWCNT |= 1;
        break;
    case 0:
        reg_GX_POWCNT &= ~1;
        PMi_LCDCount = PMi_GetVBlankCount();
        if (led)
        {
            if (isSync)
            {
                (void)PMi_SetLED(led);
            }
            else
            {
                (void)PMi_SetLEDAsync(led, NULL, NULL);
            }
        }
        break;
    }
    return TRUE;
}

// 0x0213e4e4
u32 PM_GetLCDPower(void)
{
    return (reg_GX_POWCNT & 1) ? 1 : 0;
}

// 0x0213e500
static void PMi_PrependList(PMSleepCallbackInfo **list, PMSleepCallbackInfo *info)
{
    if (list == NULL)
    {
        return;
    }
    info->next = *list;
    *list = info;
}

// 0x0213e514
static void PMi_AppendList(PMSleepCallbackInfo **list, PMSleepCallbackInfo *info)
{
    PMSleepCallbackInfo *p;

    if (list == NULL)
    {
        return;
    }

    p = *list;
    if (p == NULL)
    {
        info->next = NULL;
        *list = info;
        return;
    }

    while (p->next)
    {
        p = p->next;
    }
    info->next = p->next;
    p->next = info;
}

// 0x0213e560
static void PMi_DeleteList(PMSleepCallbackInfo **list, PMSleepCallbackInfo *info)
{
    PMSleepCallbackInfo *p;
    PMSleepCallbackInfo *prev;

    if (list == NULL)
    {
        return;
    }

    p = *list;
    prev = p;
    while (p)
    {
        if (p == info)
        {
            if (p == prev)
            {
                *list = p->next;
            }
            else
            {
                prev->next = p->next;
            }
            return;
        }
        prev = p;
        p = p->next;
    }
}

// 0x0213e5a8
static void PMi_ExecuteList(PMSleepCallbackInfo *info)
{
    while (info)
    {
        info->callback(info->arg);
        info = info->next;
    }
}

// 0x0213e5d0
void PM_PrependPreSleepCallback(PMSleepCallbackInfo *info)
{
    PMi_PrependList(&data_022c10ac.preSleepCallbackList, info);
}

// 0x0213e5e8
void PM_AppendPostSleepCallback(PMSleepCallbackInfo *info)
{
    PMi_AppendList(&data_022c10ac.postSleepCallbackList, info);
}

// 0x0213e600
void PM_DeletePreSleepCallback(PMSleepCallbackInfo *info)
{
    PMi_DeleteList(&data_022c10ac.preSleepCallbackList, info);
}

// 0x0213e618
void PM_DeletePostSleepCallback(PMSleepCallbackInfo *info)
{
    PMi_DeleteList(&data_022c10ac.postSleepCallbackList, info);
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
u32 s_unk022c1114[1];
PMiWork PMi_Work;
PMiRegisterBuffer PMi_RegisterBuffer[5];
vu32 data_022c10d8;
vu32 data_022c10d4;
OSMutex PMi_Mutex;
u32 PMi_LCDCount;
PMiStatic data_022c10ac;
