// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/types.h"
#include "nitro/RTC_api.h"
#include "nitro/RTC_convert.h"

extern s32 sDayOfYear[12];  // (.data; not used by the functions present in this binary)

static inline BOOL RTCi_IsLeapYear(u32 year)
{
    return !((year & 0x03));
}

// 0x0213ed80
RTCWeek RTC_GetDayOfWeek(RTCDate * date)
{
    int cent;
    int year = (int)(2000 + date->year);
    int month = (int)date->month;
    int day = (int)date->day;

    month -= 2;
    if (month < 1)
    {
        month += 12;
        --year;
    }
    cent = year / 100;
    year %= 100;
    return (RTCWeek)(((26 * month - 2) / 10 + day + year + year / 4 + cent / 4 + 5 * cent) % 7);
}
