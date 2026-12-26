#include "game/GameClock.h"
#include "game/CalendarState.h"

static inline bool IsNoDate(DateObj &d) {
    return d->GetTime() == 0xFFFFFFFF;
}

extern "C" {

extern s16 s_WeddingCandidates[];
void Marriage_GetWeddingDate(DateObj *out, int npc);
void _ZdlPv(void *p);

/*
 * First of the nine characters in s_WeddingCandidates that has a pending date (Marriage_GetWeddingDate):
 * returns its season, day of the season (1-based) and character id.
 */
// 0x02009e54
BOOL Marriage_FindPendingWedding(int *season, int *day, int *npc) {
    for (u32 i = 0; i < 9; i++) {
        int id = s_WeddingCandidates[i];
        DateObj date;
        Marriage_GetWeddingDate(&date, id);
        if (!IsNoDate(date)) {
            *season = date->GetSeason();
            *day = date->GetDay() + 1;
            *npc = id;
            return TRUE;
        }
    }
    return FALSE;
}

/* Date D1 (empty) */
// 0x02009f58
void *Date_EmptyDtor(void *self) {
    return self;
}

/* D1 of the class with vtable vtbl_PureVirtualBase (empty) */
// 0x02009f5c
void *_ZN2vt15PureVirtualBaseD1Ev(void *self) {
    return self;
}

/* D0 of the class with vtable vtbl_PureVirtualBase */
// 0x02009f60
void *_ZN2vt15PureVirtualBaseD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

/* DayStamp D0 */
// 0x02009f74
void *DayStamp_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const s16 s_WeddingCandidates[] = {
     2,  3,  4,  7, 14, 45, 51, 50, 49,
};
/* The 14 festival days of the calendar {season, day}. */
extern const FestivalDay s_FestivalDays[] = {
    { 0,  1 },
    { 0, 14 },
    { 0, 18 },
    { 0, 22 },
    { 1,  1 },
    { 1,  7 },
    { 1, 20 },
    { 1, 24 },
    { 2,  9 },
    { 2, 21 },
    { 2, 30 },
    { 3, 14 },
    { 3, 24 },
    { 3, 30 },
};
/* Not referenced by name. */
extern const u16 data_02148532[] = {
     255,    2,  202,    3,  208,    4,  215,    7,  221,   14,  261,   45,  268,   51,  279,   50,
     285,   49,  266,  203,  209,  216,  223,  262,  269,  280,  286,  108,  109,  110,  111,  112,
     118,  119,  120,  121, 1536, 1281, 6146, 7424, 4099, 2048, 7427, 7681, 6659,    0,    0,    3,
       0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
