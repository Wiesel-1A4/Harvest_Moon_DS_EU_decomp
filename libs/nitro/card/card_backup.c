// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation (adapted to the SDK 3.0 code in this binary)
#include "nitro/types.h"
#include "nitro/CARD_common.h"
#include "nitro/CARD_backup.h"
#include "nitro/CARD_request.h"
#include "nitro/CARD_spi.h"
#include "nitro/MI_memory.h"
#include "nitro/OS_cache.h"
#include "nitro/OS_system.h"
#include "nitro/OS_terminate_proc.h"
#include "nitro/OS_thread.h"
#include "nitro/misc.h"

extern CARDiCommon cardi_common;

// middleware string "[SDK+NINTENDO:BACKUP]" (tools/abs_symbols.py)
extern char _SDK_NintendoBackup[];

static void CARDi_RequestStreamCommandCore(CARDiCommon *p);

// 0x0213f184
void CARDi_IdentifyBackupCore(CARDBackupType type)
{
    CARDiCommandArg *const p = cardi_common.cmd;

    MI_CpuFill8(&p->spec, 0, sizeof(p->spec));
    p->type = type;
    if (type != CARD_BACKUP_TYPE_NOT_USE)
    {
        const u32 size = (u32)(1 << ((type >> CARD_BACKUP_TYPE_SIZEBIT_SHIFT) & CARD_BACKUP_TYPE_SIZEBIT_MASK));
        const s32 device = ((type >> CARD_BACKUP_TYPE_DEVICE_SHIFT) & CARD_BACKUP_TYPE_DEVICE_MASK);

        p->spec.total_size = size;
        p->spec.initial_status = 0xFF;
        if (device == CARD_BACKUP_TYPE_DEVICE_EEPROM)
        {
            switch (size)
            {
            default:
                goto invalid_type;
            case 0x000200:     // CARD_BACKUP_TYPE_EEPROM_4KBITS
                p->spec.page_size = 0x10;
                p->spec.addr_width = 1;
                p->spec.program_page = 5;
                p->spec.initial_status = 0xF0;
                break;
            case 0x002000:     // CARD_BACKUP_TYPE_EEPROM_64KBITS
                p->spec.page_size = 0x0020;
                p->spec.addr_width = 2;
                p->spec.program_page = 5;
                p->spec.initial_status = 0x00;
                break;
            case 0x010000:     // CARD_BACKUP_TYPE_EEPROM_512KBITS
                p->spec.page_size = 0x0080;
                p->spec.addr_width = 2;
                p->spec.program_page = 10;
                p->spec.initial_status = 0x00;
                break;
            }
            p->spec.sect_size = p->spec.page_size;
        }
        else if (device == CARD_BACKUP_TYPE_DEVICE_FLASH)
        {
            switch (size)
            {
            default:
                goto invalid_type;
            case 0x040000:     // CARD_BACKUP_TYPE_FLASH_2MBITS
                p->spec.write_page = 25;
                p->spec.write_page_total = 300;
                p->spec.erase_page = 300;
                p->spec.erase_sector = 5000;
                p->spec.erase_chip = 5000;
                break;
            case 0x080000:     // CARD_BACKUP_TYPE_FLASH_4MBITS
            case 0x100000:     // CARD_BACKUP_TYPE_FLASH_8MBITS
                p->spec.write_page = 25;
                p->spec.write_page_total = 300;
                p->spec.erase_page = 300;
                p->spec.erase_sector = 5000;
                break;
            }
            p->spec.sect_size = 0x010000;
            p->spec.page_size = 0x0100;
            p->spec.addr_width = 3;
            p->spec.program_page = 5;
        }
        else if (device == CARD_BACKUP_TYPE_DEVICE_FRAM)
        {
            switch (size)
            {
            default:
                goto invalid_type;
            case 0x002000:     // CARD_BACKUP_TYPE_FRAM_64KBITS
            case 0x008000:     // CARD_BACKUP_TYPE_FRAM_256KBITS
                break;
            }
            p->spec.page_size = size;
            p->spec.sect_size = size;
            p->spec.addr_width = 2;
            p->spec.initial_status = 0x00;
        }
        else
        {
          invalid_type:
            p->type = CARD_BACKUP_TYPE_NOT_USE;
            p->spec.total_size = 0;
            cardi_common.cmd->result = CARD_RESULT_UNSUPPORTED;
            return;
        }
    }
}

// 0x0213f340
static void CARDi_RequestStreamCommandCore(CARDiCommon *p)
{
    const int req_type = p->req_type;
    const int req_mode = p->req_mode;
    const int retry_count = p->req_retry;
    u32 size = sizeof(p->backup_cache_page_buf);

    SDK_USING_MIDDLEWARE(_SDK_NintendoBackup);

    do
    {
        const u32 len = (size < p->len) ? size : p->len;
        p->cmd->len = len;

        if ((p->flag & CARD_STAT_CANCEL) != 0)
        {
            p->flag &= ~CARD_STAT_CANCEL;
            p->cmd->result = CARD_RESULT_CANCELED;
            break;
        }
        if (req_mode == CARD_REQUEST_MODE_RECV)
        {
            DC_InvalidateRange(p->backup_cache_page_buf, len);
            p->cmd->src = (u32)p->src;
            p->cmd->dest = (u32)p->backup_cache_page_buf;
        }
        else
        {
            MI_CpuCopy8((const void *)p->src, p->backup_cache_page_buf, len);
            DC_FlushRange(p->backup_cache_page_buf, len);
            DC_WaitWriteBufferEmpty();
            p->cmd->src = (u32)p->backup_cache_page_buf;
            p->cmd->dest = (u32)p->dst;
        }

        if (!CARDi_Request(p, req_type, retry_count))
        {
            break;
        }

        if (req_mode == CARD_REQUEST_MODE_SEND_VERIFY)
        {
            if (!CARDi_Request(p, CARD_REQ_VERIFY_BACKUP, 1))
            {
                break;
            }
        }
        else if (req_mode == CARD_REQUEST_MODE_RECV)
        {
            MI_CpuCopy8(p->backup_cache_page_buf, (void *)p->dst, len);
        }
        p->src += len;
        p->dst += len;
        p->len -= len;
    }
    while (p->len > 0);
    CARDi_EndTask(p, TRUE);
}

// 0x0213f4d8
BOOL CARDi_RequestStreamCommand(u32 src, u32 dst, u32 len, MIDmaCallback callback, void *arg, BOOL is_async,
                                CARDRequest req_type, int req_retry, CARDRequestMode req_mode)
{
    CARDiCommon *const p = &cardi_common;

    SDK_USING_MIDDLEWARE(_SDK_NintendoBackup);

    CARDi_WaitTask(p, callback, arg);
    p->src = src;
    p->dst = dst;
    p->len = len;
    p->req_type = req_type;
    p->req_retry = req_retry;
    p->req_mode = req_mode;
    if (is_async)
    {
        CARDi_SetTask(CARDi_RequestStreamCommandCore);
        return TRUE;
    }
    else
    {
        cardi_common.cur_th = OS_GetCurrentThread();
        CARDi_RequestStreamCommandCore(p);
        return (p->cmd->result == CARD_RESULT_SUCCESS);
    }
}

// 0x0213f5c0
CARDBackupType CARD_GetCurrentBackupType(void)
{
    return cardi_common.cmd->type;
}

// 0x0213f5d4
BOOL CARD_IdentifyBackup(CARDBackupType type)
{
    CARDiCommon *const p = &cardi_common;

    SDK_USING_MIDDLEWARE(_SDK_NintendoBackup);
    if (type == CARD_BACKUP_TYPE_NOT_USE)
    {
        OS_Terminate();
    }

    CARD_CheckEnabled();

    CARDi_WaitTask(p, NULL, NULL);
    CARDi_IdentifyBackupCore(type);
    cardi_common.cur_th = OS_GetCurrentThread();
    (void)CARDi_Request(p, CARD_REQ_IDENTIFY, 1);

    p->cmd->src = 0;
    p->cmd->dest = (u32)p->backup_cache_page_buf;
    p->cmd->len = 1;
    (void)CARDi_Request(p, CARD_REQ_READ_BACKUP, 1);
    CARDi_EndTask(p, TRUE);
    return (p->cmd->result == CARD_RESULT_SUCCESS);
}
