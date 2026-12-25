#include "game/GameData.h"
#include "game/GameClock.h"

/*
 * The game clock accessor (Clock: reads/writes GameData::time) and the TimeBase helpers.
 *
 * This file holds Clock's key function, so the original emitted Clock's vtable (_ZTV5Clock,
 * 0x0218AA28) and its implicit destructors here (D0 0x020BB3E4 was kept from here, D1 from an
 * earlier file). Until this file's data pass owns that vtable, the Clock methods are written as
 * extern "C" functions with the mangled names, so that the compiler emits no second vtable.
 */

extern "C" {

extern GameData *g_GameData;
void _ZdlPv(void *p);

// 0x020bb238
u32 _ZNK5Clock7GetTimeEv(const Clock *self) {  // Clock::GetTime() const
    return g_GameData->time;
}

// 0x020bb24c
void _ZN5Clock7SetTimeEj(Clock *self, u32 time) {  // Clock::SetTime(u32)
    g_GameData->time = time;
    self->GetTime();
}

}  // extern "C"

// 0x020bb270
void TimeBase::Tick() {
    SetTime(WrapTime(GetTime() + 1));
}

// 0x020bb2a4
void TimeBase::Set(u32 time) {
    SetTime(WrapTime(time));
}

// 0x020bb2cc
void TimeBase::Set(const TimeBase &other) {
    SetTime(WrapTime(other.GetTime()));
}

// 0x020bb300
u32 WrapTime(u32 time) {
    if (time > 4320000 * 261 - 1) {
        time -= 4320000 * 7;
    }
    return time;
}

extern "C" {

// 0x020bb31c
BOOL Map_IsIndoors(int x) {
    return x >= 10;
}

}  // extern "C"

// 0x020bb32c
int TimeBase::GetFarmSeason() const {
    u32 season = GetTime() / 1080000 % 4;
    if (GetTime() / 36000 % 30 == 0 && GetTime() / 1500 % 24 < 6) {
        season = (season + 3) % 4;
    }
    return season;
}

extern "C" {

// 0x020bb3e4
Clock *_ZN5ClockD0Ev(Clock *self) {  // Clock::~Clock() (deleting)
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
void _ZN5ClockD1Ev(void);
void _ZN5ClockD0Ev(void);
void _ZNK5Clock7GetTimeEv(void);
void _ZN5Clock7SetTimeEj(void);
void Date_EmptyDtor(void);
void _ZN4DateD0Ev(void);
void _ZNK4Date7GetTimeEv(void);
void _ZN4Date7SetTimeEj(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
#pragma explicit_zero_data on
u32 data_0218aa20[] = {
    0xffff0000, 0x00000000,
};
u32 _ZTV5Clock[] = {
    0x00000000, 0x00000000,
};
void *vtbl_ClockVar[] = {
    (void *)_ZN5ClockD1Ev, (void *)_ZN5ClockD0Ev, (void *)_ZNK5Clock7GetTimeEv,
    (void *)_ZN5Clock7SetTimeEj, NULL, NULL,
    (void *)Date_EmptyDtor, (void *)_ZN4DateD0Ev, (void *)_ZNK4Date7GetTimeEv,
    (void *)_ZN4Date7SetTimeEj, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
