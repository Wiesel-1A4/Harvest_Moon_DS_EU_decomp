#include "game/GameData.h"

/* Date text templates (13 and 16 bytes, copied byte-wise). */
struct DateText13 {
    char c[13];
};
struct DateText16 {
    char c[16];
};

extern "C" {

extern const DateText13 s_TextSlot_SetDate_0;
extern const DateText16 s_TextSlot_SetDate_1;
extern const char *s_TextSlot_SetDate_2[5][4];  /* season names per language */
extern GameData *g_GameData;
void TextSlot_Set(int a0, const char *text);

#define VN_SEASON(season, i) (s_TextSlot_SetDate_2[g_GameData->language - 1][season][i])

/* Text slot `slot` = the date (day `day`, season `season`) in the current language. */
// 0x0204f33c
void TextSlot_SetDate(int slot, int season, int day) {
    // VAR
    
    DateText13 a = s_TextSlot_SetDate_0;
    DateText16 b = s_TextSlot_SetDate_1;
    if (g_GameData->language == 3) {
        int tens = day / 10;
        int ones = day % 10;
        if (tens > 0) {
            a.c[0] = tens + 0x8230;
            a.c[1] = ones + 0x8230;
            a.c[2] = '.';
            for (int i = 0; i < 8; i++) {
                a.c[4 + i] = VN_SEASON(season, i);
            }
        } else {
            a.c[0] = ones + 0x8230;
            a.c[1] = '.';
            for (int i = 0; i < 9; i++) {
                a.c[3 + i] = VN_SEASON(season, i);
            }
        }
    } else if (g_GameData->language == 5) {
        int tens = day / 10;
        int ones = day % 10;
        if (tens > 0) {
            b.c[0] = tens + 0x8230;
            b.c[1] = ones + 0x8230;
            b.c[3] = 'd';
            b.c[4] = 'e';
            for (int i = 0; i < 9; i++) {
                b.c[6 + i] = VN_SEASON(season, i);
            }
        } else {
            b.c[0] = ones + 0x8230;
            b.c[2] = 'd';
            b.c[3] = 'e';
            for (int i = 0; i < 10; i++) {
                b.c[5 + i] = VN_SEASON(season, i);
            }
        }
    } else if (g_GameData->language == 4) {
        int tens = day / 10;
        int ones = day % 10;
        if (tens > 0) {
            a.c[0] = tens + 0x8230;
            a.c[1] = ones + 0x8230;
            for (int i = 0; i < 9; i++) {
                a.c[3 + i] = VN_SEASON(season, i);
            }
        } else {
            a.c[0] = ones + 0x8230;
            for (int i = 0; i < 10; i++) {
                a.c[2 + i] = VN_SEASON(season, i);
            }
        }
    } else {
        int n = 0;
        if (s_TextSlot_SetDate_2[0][season + (g_GameData->language * 4 - 4)][0] != 0) {
            do {
                a.c[n] = VN_SEASON(season, n);
                n++;
            } while (VN_SEASON(season, n) != 0);
        }
        int tens = day / 10;
        day %= 10; /* ones: the remainder's destination is day itself (copy in the expansion) */
        if (tens > 0) {
            n++;
            a.c[n] = tens + 0x8230;
        }
        a.c[n + 1] = day + 0x8230;
        n += 2;
        for (; n < 12; n++) {
            a.c[n] = 0;
        }
    }
    if (g_GameData->language == 5) {
        TextSlot_Set(slot, b.c);
    } else {
        TextSlot_Set(slot, a.c);
    }
    // VAR-END
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
struct DpBytes13 { u8 b[13]; };  /* byte table outside a char-array section */
struct DpBytes19 { u8 b[19]; };  /* byte table outside a char-array section */
extern "C" {
#pragma explicit_zero_data on
extern const DpBytes13 s_TextSlot_SetDate_0 = {{
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00,
}};
extern const DpBytes19 s_TextSlot_SetDate_1 = {{
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00,
    0x00, 0x00, 0x00,
}};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
