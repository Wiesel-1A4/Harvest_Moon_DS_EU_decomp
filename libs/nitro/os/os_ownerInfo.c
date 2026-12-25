// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/OS_ownerInfo.h"

#include "nitro/types.h"
#include "nitro/systemWork.h"
#include "nitro/MI_memory.h"

// 0x0213994c
void OS_GetOwnerInfo(OSOwnerInfo* info)
{
    NVRAMConfig *src = (NVRAMConfig *)OS_GetSystemWork()->nvramUserInfo;
    info->language = (u8)src->ncd.option.language;
    info->favoriteColour = (u8)src->ncd.owner.favouriteColour;
    info->birthday.month = (u8)src->ncd.owner.birthday.month;
    info->birthday.day = (u8)src->ncd.owner.birthday.day;
    info->nickNameLength = (u16)src->ncd.owner.nickname.length;
    info->commentLength = (u16)src->ncd.owner.comment.length;
    MIi_CpuCopy16(src->ncd.owner.nickname.str, info->nickName, 10 * sizeof(u16));
    MIi_CpuCopy16(src->ncd.owner.comment.str, info->comment, 26 * sizeof(u16));
}
