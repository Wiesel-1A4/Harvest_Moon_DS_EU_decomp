#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/cons_msg.h"

/* Name-related text helpers, cons_msg group 0 block 10 strings, and TimeBase/Date arithmetic. */

extern "C" {

extern const s8 data_021545d0[];
extern const s8 data_021545e4[];
extern const s8 data_021545f8[];
extern const s8 data_0215460c[];
extern const int data_0218a3a0;  /* 0x52 */
extern const int data_0218a3a4;  /* 0x37 */
BOOL InRange_IntE(const int *v, const int *lo, const int *hi);

/* Farm animal accessor (12 bytes): {vptr, per-type object {vptr, entity}} (0x0209E764). */
struct AnimalObj;
void AnimalRef_Init(AnimalObj *self, int entity);  /* constructor */
void AnimalRef_Destroy(AnimalObj *self);              /* destructor */
int AnimalRef_GetKind(AnimalObj *self);               /* animal type */

const char *AnimalText_CowVariant(int x);
const char *AnimalText_SheepVariant(int x);
const char *AnimalText_BirdVariant(int x);

}  // extern "C"

typedef int (*AnimalVFunc)(void *self);

struct AnimalObj {
    void *vtable;     /* 0x0 */
    void *subVtable;  /* 0x4: per-type object */
    int entity;       /* 0x8 */

    AnimalObj(int entity) { AnimalRef_Init(this, entity); }
    ~AnimalObj() { AnimalRef_Destroy(this); }
    /* virtual slot 60 (+0xF0) of the per-type object */
    int SubFunc60() {
        void **sub = &subVtable;
        return ((AnimalVFunc *)*sub)[60](sub);
    }
};

extern "C" {

// 0x020badb8
const char *AnimalText_CowVariant(int x) {
    return "";
}

// 0x020badc4
const char *AnimalText_SheepVariant(int x) {
    return "";
}

// 0x020badd0
const char *AnimalText_BirdVariant(int x) {
    return "";
}

// 0x020baddc
const char *AnimalText_GetVariant(int entity) {
    int e = entity;
    if (InRange_IntE(&e, &data_0218a3a4, &data_0218a3a0)) {
        AnimalObj animal(entity);
        switch (AnimalRef_GetKind(&animal)) {
        case 1:
            return AnimalText_CowVariant(animal.SubFunc60());
        case 2:
            return AnimalText_SheepVariant(animal.SubFunc60());
        case 3:
        case 4:
            return AnimalText_BirdVariant(animal.SubFunc60());
        }
    } else {
        int i = (entity - 0xC3) % 20;
        switch ((entity - 0xC3) / 20 + 1) {
        case 1:
            return AnimalText_CowVariant(data_021545d0[i]);
        case 2:
            return AnimalText_SheepVariant(data_021545e4[i]);
        case 3:
            return AnimalText_BirdVariant(data_021545f8[i]);
        case 4:
            return AnimalText_BirdVariant(data_0215460c[i]);
        }
    }
    return "";
}

// 0x020baf90
const char *ConsMsg_GetBlock0A(int index) {
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xA);
    return ConsMsg_Get(&msg, index);
}

}  // extern "C"

// 0x020bafe4
u32 MakeTime(int year, int season, int day, int hour, int minute) {
    return year * 4320000 + season * 1080000 + day * 36000 + hour * 1500 + minute * 25;
}

// 0x020bb024
TimeBase &TimeBase::AddMinutes(int n) {
    SetTime(GetTime() + n * 25);
    return *this;
}

// 0x020bb060
TimeBase &TimeBase::AddDays(int n) {
    SetTime(GetTime() + n * 36000);
    return *this;
}

// 0x020bb0a0
TimeBase &TimeBase::AddYears(int n) {
    SetTime(GetTime() + n * 4320000);
    return *this;
}

// 0x020bb0e0
bool TimeBase::operator==(const TimeBase &other) const {
    return GetTime() == other.GetTime();
}

// 0x020bb118
bool TimeBase::operator!=(const TimeBase &other) const {
    return !(*this == other);
}

// 0x020bb130
bool TimeBase::operator>(const TimeBase &other) const {
    return GetTime() > other.GetTime();
}

// 0x020bb168
bool TimeBase::operator<=(const TimeBase &other) const {
    return !(*this > other);
}

// 0x020bb180
bool TimeBase::operator<(const TimeBase &other) const {
    if (*this != other && *this <= other) {
        return true;
    }
    return false;
}

// 0x020bb1b8
bool TimeBase::operator>=(const TimeBase &other) const {
    return !(*this < other);
}

// 0x020bb1d0
Date::Date(int year, int season, int day, int hour, int minute) {
    time = MakeTime(year, season, day, hour, minute);
}

// 0x020bb214
Date &Date::operator=(const TimeBase &other) {
    time = other.GetTime();
    return *this;
}

/* Defined after their user (keeps the source order). */
extern "C" const s8 data_021545d0[] = {26, 24, 17, 1, 25, 30, 23, 2, 18, 21, 27, 3, 20, 19, 28, 4, 31, 22, 29, 5};
extern "C" const s8 data_021545e4[] = {31, 19, 22, 1, 28, 21, 25, 2, 18, 27, 30, 3, 24, 26, 20, 4, 23, 17, 29, 5};
extern "C" const s8 data_021545f8[] = {24, 18, 30, 1, 19, 22, 20, 2, 21, 27, 29, 3, 28, 25, 26, 4, 17, 23, 31, 5};
extern "C" const s8 data_0215460c[] = {22, 18, 17, 1, 19, 24, 26, 2, 25, 20, 23, 3, 31, 21, 29, 4, 27, 30, 28, 5};
