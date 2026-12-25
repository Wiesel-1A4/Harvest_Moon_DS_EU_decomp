// Calendar: festivals.

#include "game/GameClock.h"

extern "C" {

extern FestivalRec s_TimeBase_GetFestivalToday_0[];

}  // extern "C"

/*
 * Unreferenced .data words {0, 13, 0x33, 1} at the start of the TU: const-ref temporaries of an
 * unused static function (code dropped by mwcc, docs/idioms/globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(0x33);
    TuRef(13);
    TuRef(0);
    TuRef(1);
}

// 0x02099070
BOOL InRange(const int &v, const int &lo, const int &hi) {
    return lo <= v && v <= hi;
}

// 0x02099090
int TimeBase::GetFestivalToday() const {
    u32 day = GetDay();
    u32 season = GetSeason();
    u8 doy = season * 30 + day;
    for (int i = 0; i < NUM_FESTIVALS; i++) {
        FestivalRec *rec = &s_TimeBase_GetFestivalToday_0[i];
        if (rec->dayOfYear == doy) {
            return i;
        }
    }
    return -1;
}

// 0x0209912c
u8 IsGatheringFestival(int festival) {
    if (!InRange(festival, 0, 0xd)) {
        return 0;
    }
    return s_TimeBase_GetFestivalToday_0[festival].isGathering;
}

/* tbl_Festivals (defined in a namespace view: the code uses the non-const declaration). */
namespace festival_def {
extern "C" const FestivalRec s_TimeBase_GetFestivalToday_0[NUM_FESTIVALS] = {
    {0, 1, 0},
    {13, 0, 0},
    {17, 1, 0},
    {21, 1, 0},
    {30, 1, 0},
    {36, 1, 0},
    {49, 1, 0},
    {53, 1, 0},
    {68, 1, 0},
    {80, 1, 0},
    {89, 0, 0},
    {103, 0, 0},
    {113, 1, 0},
    {119, 1, 0},
};
}
