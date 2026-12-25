#include "game/GameClock.h"
#include "game/UiScreen.h"

extern "C" {

int ValleyNews_GetPlayerPlace(ValleyNewsChannel *self, int a, int b, int c);
void TextSlot_SetDate(int a0, int season, int day);
int GameVar_Get(int id);
const char *_Z14Entity_GetNamei(int id);
extern const u8 s_ValleyNews_PickNews_0[];

/* Contest result: texts for the three winners (game variables v1..v3 hold entity ids). */
static inline void ShowWinners(ValleyNewsChannel *self, int text2, int v1, int v2, int v3, int animal1,
                               int animal23, int other) {
    self->text1 = 2;
    self->text2 = text2;
    int first = GameVar_Get(v1);
    int second = GameVar_Get(v2);
    int third = GameVar_Get(v3);
    TextSlot_Set(0, _Z14Entity_GetNamei(first));
    TextSlot_Set(1, _Z14Entity_GetNamei(second));
    TextSlot_Set(2, _Z14Entity_GetNamei(third));
    switch (ValleyNews_GetPlayerPlace(self, first, second, third)) {
    case 1:
        self->text3 = animal1;
        return;
    case 2:
    case 3:
        self->text3 = animal23;
        return;
    default:
        self->text3 = other;
        return;
    }
}

// 0x0204f798
void ValleyNews_PickNews(ValleyNewsChannel *self) {
    GameClockObj clock1;
    u32 season = clock1->GetTime() / 1080000 % 4;
    GameClockObj clock2;
    int day = clock2->GetDay() + 1;
    GameClockObj clock3;
    int hour = clock3->GetTime() / 1500 % 24;
    TextSlot_SetDate(3, season, day);
    self->text1 = 0;
    self->text2 = s_ValleyNews_PickNews_0[season * 30 + day];
    self->text3 = 0x41;
    if (season == 3 && day == 30) {
        self->text1 = 1;
        return;
    }
    if (hour < 18) {
        return;
    }
    if (season == 0 && day == 14) {
        self->text1 = 2;
        self->text2 = 0x2b;
        return;
    }
    if (season == 0 && day == 18) {
        ShowWinners(self, 0x2c, 0xaf, 0xb0, 0xb1, 0x2f, 0x2e, 0x2d);
        return;
    }
    if (season == 0 && day == 22) {
        self->text1 = 2;
        self->text2 = 0x30;
        int winner = GameVar_Get(0xb3);
        TextSlot_Set(0, _Z14Entity_GetNamei(winner));
        if (GameVar_Get(0x98) == -1) {
            self->text3 = 0x33;
        } else if (winner == 0) {
            self->text3 = 0x31;
        } else {
            self->text3 = 0x32;
        }
        return;
    }
    if (season == 1 && day == 7) {
        ShowWinners(self, 0x34, 0xab, 0xac, 0xad, 0x37, 0x36, 0x35);
        return;
    }
    if (season == 1 && day == 20) {
        ShowWinners(self, 0x38, 0xa3, 0xa4, 0xa5, 0x3b, 0x3a, 0x39);
        return;
    }
    if (season == 2 && day == 21) {
        ShowWinners(self, 0x3c, 0xa7, 0xa8, 0xa9, 0x3f, 0x3e, 0x3d);
    }
}

// 0x0204fd10
void ValleyNews_ShowText(ValleyNewsChannel *self, int index) {
    StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->text1E78, index), 1, 1, 0);
}

// 0x0204fd90
int ValleyNews_GetPlayerPlace(ValleyNewsChannel *self, int a, int b, int c) {
    if (a >= 0x37 && a < 0x53) {
        return 1;
    }
    if (b >= 0x37 && b < 0x53) {
        return 2;
    }
    if (c >= 0x37 && c < 0x53) {
        return 3;
    }
    return 4;
}

}  // extern "C"

/* .rodata of the TU, defined after the functions (an initialiser seen before a use is folded). */
extern "C" const u8 s_ValleyNews_PickNews_0[] = {
    0, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    4, 5, 6, 4, 4, 7, 8, 9, 9, 0xa, 0xb, 0xc,
    0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xd, 0xe, 0xf, 0xf, 0xf, 0xf,
    0x10, 0x11, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12,
    0x12, 0x13, 0x14, 0x15, 0x15, 0x16, 0x17, 0x18, 0x18, 0x18, 0x18, 0x18,
    0x19, 0x1a, 0x1a, 0x1a, 0x1a, 0x1a, 0x1a, 0x1a, 0x1b, 0x1c, 0x1d, 0x1d,
    0x1d, 0x1d, 0x1d, 0x1d, 0x1d, 0x1d, 0x1d, 0x1d, 0x1e, 0x1f, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x21, 0x22, 0x22, 0x22, 0x22, 0x22,
    0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x23, 0x24, 0x22, 0x22, 0x22,
    0x22, 0x22, 0x22, 0x22, 0x22, 0x25, 0x26, 0x27, 0x28, 0x28, 0x28, 0x29,
    0x2a,
};
