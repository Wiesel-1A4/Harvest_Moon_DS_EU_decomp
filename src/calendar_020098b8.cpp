#include "game/CalendarState.h"
#include "game/data_table.h"

const char *Entity_GetName(int entity);

/* Virtual slots of the calendar's touch button (sprite + touch area at +0x30). */
class CalendarButtonV {
public:
    virtual ~CalendarButtonV();
    virtual void Draw();    /* slot 2 (0x08) */
    virtual void Update();  /* slot 3 (0x0C) */
};

extern "C" {

extern const FestivalDay s_FestivalDays[];
extern char vtbl_StateMsg[];
extern char s_Txt_CalendarState_Update_0[];
extern u8 g_TouchFlags;
extern u16 g_KeysPressed;
extern u16 g_TouchY;
extern u16 g_TouchX;
extern char g_SpriteMgr[];
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void CalendarState_ShowDayText(CalendarState *self, int day);
int CalendarState_GetDayMark(CalendarState *self, int day);
int State_GetReturnState(int);
int MenuState_Update(void *self, int arg);
void MenuState_Draw(void *self);
void MenuState_Load(void *self);
void MenuState_PostVBlank(void *self, int);
void TextSlot_SetDate(int a0, int season, int day);
void TextSlot_Set(int a0, const char *text);
void Fade_Start(int a0, int a1, int a2);
int Fade_IsActive(int);
void Sound_PlaySeq(int se, int a1);
void SpriteMgr_Add(void *, int, int, void *, int);

static inline void DrawSprite(ButtonSpriteRaw *obj) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, obj->sprite, 0);
}

/* CalendarState vfunc08: B / button closes, a touch on a day cell shows it. */
// 0x020098b8
int CalendarState_Update(CalendarState *self, int arg) {
    if (Fade_IsActive(0) != 0) {
        return 0;
    }
    ((CalendarButtonV *)&self->button)->Update();
    if (*(int *)&self->unk2400[0xC] == 1 || (g_KeysPressed & 2)) {
        Sound_PlaySeq(0x6d, 2);
        self->done = 1;
        Fade_Start(6, 1, 0);
        return 1;
    }
    if (g_TouchFlags & 8) {
        if (self->unk23B4) {
            self->unk23B4 = 0;
            StateMachine_PostText(self->owner, s_Txt_CalendarState_Update_0, 2, 1, 1);
            return 1;
        }
        u32 col = ((g_TouchX >> 3) - 4) >> 2;
        if (col < 7) {
            u32 row = (u32)((g_TouchY - 0x34) >> 3) / 3;
            if (row < 6) {
                int day = col + row * 7 - self->firstWeekday;
                if (day >= 0 && day < 30) {
                    CalendarState_ShowDayText(self, day + 1);
                    return 1;
                }
            }
        }
    }
    return MenuState_Update(self, arg);
}

/* CalendarState vfunc0C: draws the sprites. */
/* CalendarState vfunc0C: draws the sprites. */
// 0x02009a78
void CalendarState_Draw(CalendarState *self) {
    MenuState_Draw(self);
    DrawSprite(&self->cursor);
    DrawSprite(&self->cursor2);
    for (int i = 0; i < self->markCount; i++) {
        DrawSprite(&self->marks[i]);
    }
    for (int i = 0; i < 9; i++) {
        DrawSprite(&self->labels[i]);
    }
    for (int i = 0; i < 21; i++) {
        DrawSprite(&self->days[i].a);
        DrawSprite(&self->days[i].b);
    }
    DrawSprite(&self->button);
}

/* CalendarState vfunc14 */
// 0x02009bd8
void CalendarState_Load(CalendarState *self) {
    MenuState_Load(self);
}

/* CalendarState vfunc18: closes when done, else the base update. */
// 0x02009be4
void CalendarState_PostVBlank(CalendarState *self, int arg) {
    if (Fade_IsActive(0) != 0) {
        return;
    }
    if (self->done) {
        int next = State_GetReturnState(self->owner->prevState);
        StateArg sa;
        sa.unk0 = 0;
        StateMachine_ChangeState(self->owner, next, &sa, 0);
        return;
    }
    MenuState_PostVBlank(self, arg);
}

/* CalendarState vfunc1C (empty) */
// 0x02009c58
void CalendarState_OnNewDay(CalendarState *self) {
}

/* Shows the text of `day`: the date, the marked entity's name (birthday mark), the day's message. */
// 0x02009c5c
void CalendarState_ShowDayText(CalendarState *self, int day) {
    TextSlot_SetDate(0, self->season, day);
    if (self->mark1.shown && self->mark1.season == self->season && self->mark1.day == day) {
        TextSlot_Set(1, Entity_GetName(*(int *)self->mark1.unkC));
    }
    StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->msg, CalendarState_GetDayMark(self, day)), 0, 0, 0);
    self->unk23B4 = 1;
}
// 0x02009d4c
int CalendarState_GetDayMark(CalendarState *self, int day) {
    u16 season = self->season;
    for (int i = 0; i < 14; i++) {
        if (season == s_FestivalDays[i].season && day == s_FestivalDays[i].day) {
            return i;
        }
    }
    if (self->mark1.shown && self->mark1.season == season && self->mark1.day == day) {
        return 14;
    }
    if (self->mark2.shown && self->mark2.season == season && self->mark2.day == day) {
        return 15;
    }
    return 16;
}

/* Puts a sprite on the cell of `day` (7 columns of 32 px from x 32, rows of 24 px from y 48). */
// 0x02009de8
void CalendarState_PlaceOnDay(CalendarState *self, SpritePos *spr, int day) {
    int n = self->firstWeekday + day - 1;
    spr->x = ((n % 7) * 32 + 32) << 8;
    spr->y = ((n / 7) * 24 + 48) << 8;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
U8Table<4> s_Txt_CalendarState_Update_0 = { {
    0, 0, 0, 0,
} };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
