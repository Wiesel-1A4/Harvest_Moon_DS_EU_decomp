#ifndef GAME_CALENDARSTATE_H
#define GAME_CALENDARSTATE_H

#include "game/TalkState.h"
#include "game/cons_msg.h"

/* Sprite part with a fixed-point (24.8) position (as UiButtonBaseView in map_area_view_02004070.cpp). */
struct SpritePos {
    void *vtable;  /* 0x0 */
    int x;         /* 0x4 */
    int y;         /* 0x8 */
};

/* Festival day: season and day of the season (table s_FestivalDays, 14 entries). */
struct FestivalDay {
    u8 season;
    u8 day;
};

/* Day marker shown on the calendar (birthday / date event). */
struct CalendarMark {
    u8 shown;     /* 0x0 */
    u8 pad1[3];
    int season;   /* 0x4 */
    int day;      /* 0x8 */
    u8 unkC[4];   /* 0xC */
};

/* One day cell: two sprites. */
struct CalendarCell {
    ButtonSpriteRaw a;  /* 0x00 */
    ButtonSpriteRaw b;  /* 0x30 */
};

/*
 * State 0x6C: the calendar (constructor CalendarState_Construct, vtable vtbl_CalendarState = {D1 CalendarState_Dtor,
 * D0 CalendarState_DeletingDtor, CalendarState_Update, CalendarState_Draw, State default, CalendarState_Load, CalendarState_PostVBlank,
 * CalendarState_OnNewDay, State defaults, MenuState_OnMessage}); derived from the menu-like state base of
 * MenuState_Construct (D1 body MenuState_DtorBody). A 7-column grid of day cells; festivals
 * (s_FestivalDays) and two extra marks. Only used fields are named.
 */
struct CalendarState {
    void *vtable;                /* 0x0000 */
    int id;                      /* 0x0004 */
    StateMachine *owner;         /* 0x0008 */
    u8 unkC[0x23A8];             /* 0x000C */
    u8 unk23B4;                  /* 0x23B4 */
    u8 done;                     /* 0x23B5 */
    u16 firstWeekday;            /* 0x23B6: column of day 1 */
    u16 season;                  /* 0x23B8 */
    u16 markCount;               /* 0x23BA: used entries of marks[] */
    ConsMsgObj msg;              /* 0x23BC */
    ConsObj cells23C4;       /* 0x23C4 */
    ButtonSpriteRaw button;          /* 0x23D0 */
    u8 unk2400[0x10];            /* 0x2400 */
    ConsObj cells2410;       /* 0x2410 */
    ButtonSpriteRaw labels[9];       /* 0x241C */
    CalendarCell days[21];       /* 0x25CC */
    ConsObj cells2DAC;       /* 0x2DAC */
    ButtonSpriteRaw marks[4];        /* 0x2DB8 */
    ButtonSpriteRaw cursor;          /* 0x2E78 */
    ButtonSpriteRaw cursor2;         /* 0x2EA8 */
    HeapArray<u8> buf;           /* 0x2ED8 */
    u8 unk2EE4[0x24];            /* 0x2EE4 */
    CalendarMark mark1;          /* 0x2F08 */
    CalendarMark mark2;          /* 0x2F18 */
};

#define CS_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
CS_ASSERT_OFFSET(CalendarState, done, 0x23B5);
CS_ASSERT_OFFSET(CalendarState, msg, 0x23BC);
CS_ASSERT_OFFSET(CalendarState, button, 0x23D0);
CS_ASSERT_OFFSET(CalendarState, labels, 0x241C);
CS_ASSERT_OFFSET(CalendarState, days, 0x25CC);
CS_ASSERT_OFFSET(CalendarState, cells2DAC, 0x2DAC);
CS_ASSERT_OFFSET(CalendarState, cursor, 0x2E78);
CS_ASSERT_OFFSET(CalendarState, buf, 0x2ED8);
CS_ASSERT_OFFSET(CalendarState, mark1, 0x2F08);
CS_ASSERT_OFFSET(CalendarState, mark2, 0x2F18);

#endif
