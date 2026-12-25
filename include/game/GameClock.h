#ifndef GAME_GAMECLOCK_H
#define GAME_GAMECLOCK_H

#include "types.h"

/*
 * Time values (t = 25 per minute, 1500 per hour, 36000 per day, 30 days per season).
 * Polymorphic interface; known implementations:
 *  - game clock accessor (no state, reads/writes GameData::time), vtable vtbl_ClockVar =
 *    {D1 _ZN5ClockD1Ev, D0 _ZN5ClockD0Ev, GetTime _ZNK5Clock7GetTimeEv, SetTime _ZN5Clock7SetTimeEj};
 *  - Date {vptr, u32 time}, vtable vtbl_Date = {D1 Date_EmptyDtor, D0 _ZN4DateD0Ev,
 *    GetTime _ZNK4Date7GetTimeEv, SetTime _ZN4Date7SetTimeEj}; see class Date below.
 * Code here cannot let the compiler construct these (that would need the vtable symbols), so
 * the *Obj structs hold the vptr and forward to the interface.
 */
class TimeBase {
public:
    virtual ~TimeBase() {}              /* inline and empty (D1 of Clock is an empty function) */
    virtual u32 GetTime() const;        /* slot 2 (0x08) */
    virtual void SetTime(u32 time);     /* slot 3 (0x0C) */

    int GetDay() const { return GetTime() / 36000 % 30; }        /* 0-based day of the season */
    int GetSeason() const { return GetTime() / 1080000 % 4; }
    int GetYear() const { return GetTime() / 4320000; }          /* 0-based */

    /* Index of today's festival in tbl_Festivals (s_TimeBase_GetFestivalToday_0), -1 if none (0x02099090). */
    int GetFestivalToday() const;

    TimeBase &AddMinutes(int n);         /* 0x020BB024 */
    TimeBase &AddDays(int n);            /* 0x020BB060 */
    TimeBase &AddYears(int n);           /* 0x020BB0A0 */
    bool operator==(const TimeBase &other) const;  /* 0x020BB0E0 */
    bool operator!=(const TimeBase &other) const;  /* 0x020BB118 */
    bool operator>(const TimeBase &other) const;   /* 0x020BB130 */
    bool operator<=(const TimeBase &other) const;  /* 0x020BB168 */
    bool operator<(const TimeBase &other) const;   /* 0x020BB180 */
    bool operator>=(const TimeBase &other) const;  /* 0x020BB1B8 */

    void Tick();                         /* time + 1 (WrapTime) (0x020BB270) */
    void Set(u32 time);                  /* SetTime(WrapTime(time)) (0x020BB2A4) */
    void Set(const TimeBase &other);     /* (0x020BB2CC) */
    /* Season, but before 6:00 on day 1 still the previous season (0x020BB32C). */
    int GetFarmSeason() const;
};

/* Times from year 262 on are moved back by 7 years (0x020BB300). */
u32 WrapTime(u32 time);

/* year * 4320000 + season * 1080000 + day * 36000 + hour * 1500 + minute * 25 (0x020BAFE4). */
u32 MakeTime(int year, int season, int day, int hour, int minute);

extern "C" char vtbl_ClockVar[];

class Clock : public TimeBase {
public:
    virtual u32 GetTime() const;     /* _ZNK5Clock7GetTimeEv (key function: vtable stays external) */
    virtual void SetTime(u32 time);  /* _ZN5Clock7SetTimeEj */
};
extern "C" char vtbl_Date[];

/* A stored time value (vtable _ZTV4Date = 0x021766C0, vtbl_Date at +8). */
class Date : public TimeBase {
public:
    Date(int year, int season, int day, int hour, int minute);  /* 0x020BB1D0 */
    Date &operator=(const TimeBase &other);                      /* 0x020BB214 */
    virtual u32 GetTime() const;     /* _ZNK4Date7GetTimeEv */
    virtual void SetTime(u32 time);  /* _ZN4Date7SetTimeEj */

    u32 time;  /* 0x4 */
};

/* Stack accessor object for the game clock. */
struct GameClockObj {
    void *vtable;

    GameClockObj() : vtable(vtbl_ClockVar) {}
    TimeBase *operator->() { return (TimeBase *)this; }
};

/* A stored time value. */
struct DateObj {
    void *vtable;
    u32 time;

    TimeBase *operator->() { return (TimeBase *)this; }
};

/*
 * Day stamp {vptr, u16 day count = day + season*30 + year*120}, vtable vtbl_DayStamp =
 * {D1 DayStamp_Dtor, D0 DayStamp_DeletingDtor}; returned by value by the money-record date getters
 * (_Z29MoneyLog_GetBestDayIncomeDatev...). Explicit vptr for the same reason as GameClockObj.
 */
extern "C" char vtbl_DayStamp[];

struct DayStampObj {
    void *vtable;
    u16 days;

    DayStampObj(u16 d) : vtable(vtbl_DayStamp), days(d) {}
    DayStampObj(int year, int season, int day) : vtable(vtbl_DayStamp), days(year * 120 + season * 30 + day) {}
};

/*
 * The same day stamp as a real class (for temporaries whose vptr store the compiler removes:
 * only real polymorphic temporaries keep their stack slot like the ROM does). Its vtable and
 * destructors are emitted as weak copies and dead-stripped while nothing references them.
 */
class DayStamp {
public:
    DayStamp(int year, int season, int day) : days(year * 120 + season * 30 + day) {}
    virtual ~DayStamp() {}

    u16 days;
};

/* Day count (day + season*30 + year*120) -> day of year (season*30 + day). */
inline u8 DayOfYear(u32 days) {
    return (days % 120) / 30 * 30 + days % 30;
}

/* tbl_Festivals s_TimeBase_GetFestivalToday_0: 14 records. */
struct FestivalRec {
    u8 dayOfYear;    /* season*30 + day (0-based) */
    u8 isGathering;  /* 1 = villagers gather (event festival), 0 = Thanksgiving / Pumpkin day */
    u16 unk2;
};

#define NUM_FESTIVALS 14

/* tbl_Festivals[festival].isGathering, 0 for an invalid index (0x0209912C). */
u8 IsGatheringFestival(int festival);

#endif
