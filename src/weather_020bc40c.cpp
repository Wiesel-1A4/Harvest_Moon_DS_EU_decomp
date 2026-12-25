// Weather: today's / tomorrow's weather (GameData::weatherToday / weatherTomorrow), the daily draw
// and the new-game / day-rollover updates.

#include "game/GameData.h"
#include "game/GameClock.h"

/* Per-season weather draw (s_Weather_Draw_0, 4 x 16 bytes). */
struct WeatherRule {
    u8 fairChance;   /* 0x0: r < fairChance + bonus (after the storm test) -> fair */
    u8 stormChance;  /* 0x1: r < stormChance -> storm */
    s32 fair;        /* 0x4 */
    s32 bad;         /* 0x8 */
    s32 storm;       /* 0xC */
};

/* A Date kept on the stack (vptr vtbl_Date = _ZTV4Date + 8). */
struct WDateBase {
    void *vtable;
    ~WDateBase() {}
};
struct WDate : WDateBase {
    u32 time;

    WDate(const TimeBase &t) {
        vtable = vtbl_Date;
        time = t.GetTime();
    }
    WDate(const WDate &o) {
        vtable = vtbl_Date;
        time = o.time;
    }
    TimeBase *operator->() { return (TimeBase *)this; }
    TimeBase &AddDays(int n) { return ((TimeBase *)this)->AddDays(n); }
};

/* Day stamp kept on the stack (vtable vtbl_DayStamp). */
struct WDayStamp {
    void *vtable;
    u16 days;

    WDayStamp(u16 d) : vtable(vtbl_DayStamp), days(d) {}
    ~WDayStamp() {}
};

/* Day stamp temporary (vptr store dropped). */
struct WDayStampTmp {
    void *vtable;
    u16 days;

    WDayStampTmp(int year, int season, int day) : days(year * 120 + season * 30 + day) {}
    ~WDayStampTmp() {}
};

static inline bool WIsNoDate(DateObj &d) {
    return d->GetTime() == 0xFFFFFFFF;
}

extern "C" {

extern WeatherRule s_Weather_Draw_0[4];
extern char vtbl_DayStamp[];
extern char vtbl_Date[];
extern char vtbl_ClockVar[];
extern GameData *g_GameData;
void Marriage_GetWeddingDate(DateObj *out, int npc);
u16 Spouse_GetDate(void);
int Weather_Draw(int season, int bonus);
int Weather_GetFairBonus(void);
int Weather_GetTomorrow(void);
void Weather_SetToday(int weather);
void Weather_SetTomorrow(int weather);
BOOL Weather_IsFairDay(const TimeBase *date);
int Rand_UpTo(int n);

/* Draws a weather for the season; bonus (Weather_GetFairBonus) widens the fair-weather range. */
// 0x020bc40c
int Weather_Draw(int season, int bonus) {
    WeatherRule *rule = &s_Weather_Draw_0[season];
    int storm = rule->stormChance;
    int fair = rule->fairChance + bonus;
    int r = Rand_UpTo(0xff);
    if (r < storm) {
        return rule->storm;
    }
    if (r < fair) {
        return rule->fair;
    }
    return rule->bad;
}

/* (affection of entity 0x2D (Harvest Goddess) - affection of entity 0x33 (Witch Princess)) / 1000. */
// 0x020bc44c
int Weather_GetFairBonus(void) {
    NpcRec *npc = g_GameData->npc;
    return (npc[0x2d - 1].affection - npc[0x33 - 1].affection) / 1000;
}

// 0x020bc488
int Weather_GetToday(void) {
    return g_GameData->weatherToday;
}

// 0x020bc49c
int Weather_GetTomorrow(void) {
    return g_GameData->weatherTomorrow;
}

// 0x020bc4b0
void Weather_SetToday(int weather) {
    g_GameData->weatherToday = weather;
}

// 0x020bc4c4
void Weather_SetTomorrow(int weather) {
    g_GameData->weatherTomorrow = weather;
}

/* New game: both days fair. */
// 0x020bc4d8
void Weather_InitNewGame(void) {
    GameClockObj clock;
    WDate today(*clock.operator->());
    WDate tomorrow(WDate(today).AddDays(1));
    Weather_GetFairBonus();
    Weather_SetToday(0);
    Weather_SetTomorrow(0);
}

}  // extern "C"

#define WEATHER_DATE_TEST(id)                                \
    {                                                        \
        DateObj d;                                           \
        Marriage_GetWeddingDate(&d, id);                               \
        if (!WIsNoDate(d) && *d.operator->() >= *date) {     \
            return TRUE;                                     \
        }                                                    \
    }

extern "C" {

/* TRUE if the day forces fair weather: a gathering festival, the day stored as the spouse date (an exact
   day count incl. the year, not a yearly anniversary) or any day up to a pending wedding date
   (Marriage_GetWeddingDate) of one of the 9 marriage candidates. */
// 0x020bc560
BOOL Weather_IsFairDay(const TimeBase *date) {
    if (IsGatheringFestival(date->GetFestivalToday())) {
        return TRUE;
    }
    WDayStamp anniversary(Spouse_GetDate());
    if (anniversary.days == WDayStampTmp(date->GetYear(), date->GetSeason(), date->GetDay()).days) {
        return TRUE;
    }
    WEATHER_DATE_TEST(2)
    WEATHER_DATE_TEST(3)
    WEATHER_DATE_TEST(4)
    WEATHER_DATE_TEST(7)
    WEATHER_DATE_TEST(0xe)
    WEATHER_DATE_TEST(0x2d)
    WEATHER_DATE_TEST(0x33)
    WEATHER_DATE_TEST(0x32)
    WEATHER_DATE_TEST(0x31)
    return FALSE;
}

/* Day rollover: tomorrow's weather becomes today's, a new one is drawn for tomorrow. */
// 0x020bc91c
void Weather_AdvanceDay(void) {
    GameClockObj clock;
    WDate tomorrow(WDate(*clock.operator->()).AddDays(1));
    Weather_SetToday(Weather_GetTomorrow());
    int weather;
    if (Weather_IsFairDay(tomorrow.operator->())) {
        weather = 0;
    } else {
        weather = Weather_Draw(tomorrow->GetSeason(), Weather_GetFairBonus());
    }
    Weather_SetTomorrow(weather);
}

}  // extern "C"

/* Per-season weather draw; defined in a namespace view (the code uses a non-const declaration). */
namespace weather_def {
extern "C" const WeatherRule s_Weather_Draw_0[4] = {
    {0xb4, 0x00, 0, 1, 3},
    {0xe6, 0x0d, 0, 1, 3},
    {0xce, 0x00, 0, 1, 3},
    {0x80, 0x1a, 0, 2, 4},
};
}
