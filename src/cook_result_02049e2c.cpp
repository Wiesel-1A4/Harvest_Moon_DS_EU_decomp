#include "game/GameData.h"

/* The fields of the cooking result state (state 0x7F, CookResultState in cook_result_020488f0.cpp) used here. */
struct CookResultState {
    u8 unk0[0x9A28];
    int recipe;                 /* 0x9A28 */
    char name[0x20];            /* 0x9A2C */
    int valueA;                 /* 0x9A4C: compared with the dish's first value */
    int valueB;                 /* 0x9A50: compared with the second */
};

extern "C" {

extern const char data_021806b0[];
extern const char data_021806cc[];
extern const char data_021806dc[];
extern const char data_021806f4[];
extern const char data_02180710[];
extern const char data_02180720[];
extern const char data_02180738[];
extern const char data_0218074c[];
extern const char data_02180758[];
extern const char data_0218076c[];
extern const char data_02180780[];
extern const char data_02180798[];
extern const char data_021807ac[];
extern const char data_021807c0[];
extern const char data_021807d0[];
extern const char data_021807e8[];
extern const char data_021807fc[];
extern const char data_02180814[];
extern const char data_02180828[];
extern const char data_0218083c[];
extern const char data_02180848[];
extern const char data_0218085c[];
extern const char data_02180874[];
extern const char data_02180884[];
extern const char data_0218089c[];
extern const char data_021808b0[];
extern const char data_021808bc[];
extern const char data_021808d0[];
extern const char data_021808e0[];
extern const char data_021808f4[];
extern const char data_02180908[];
extern const char data_0218091c[];
extern const char data_0218092c[];
extern const char data_02180940[];
extern const char data_02180954[];
extern const char data_02180968[];
extern const char data_02180978[];
extern const char data_0218098c[];
extern const char data_0218099c[];
extern const char data_021809b0[];
extern const char data_021809c4[];
extern const char data_021809d4[];
extern const char data_021809e4[];
extern const char data_021809f4[];
extern const char data_02180a04[];
extern const char data_02180a14[];
extern const char data_02180a30[];
extern const char data_02180a44[];
extern const char data_02180a54[];
extern const char data_02180a60[];
extern const char data_02180a78[];
extern const char data_02180a8c[];
extern const char data_02180aa8[];
extern const char data_02180ac0[];
extern const char data_02180ad8[];
extern const char data_02180ae8[];
extern const char data_02180b08[];
extern const char data_02180b24[];
extern const char data_02180b44[];
extern const char data_02180b5c[];
extern const char data_02180b74[];
extern const char data_02180b84[];
extern const char data_02180ba4[];
extern const char data_02180bc0[];
extern const char data_02180bd8[];
extern const char data_02180bec[];
extern const char data_02180c08[];
extern const char data_02180c20[];
extern const char data_02180c3c[];
extern const char data_02180c50[];
extern const char data_02180c6c[];
extern const char data_02180c84[];
extern const char data_02180c98[];
extern const char data_02180ca8[];
extern const char data_02180cc4[];
extern const char data_02180cd8[];
extern const char data_02180cf0[];
extern const char data_02180d04[];
extern const char data_02180d20[];
extern const char data_02180d38[];
extern const char data_02180d50[];
extern const char data_02180d64[];
extern const char data_02180d80[];
extern const char data_02180d94[];
extern const char data_02180dac[];
extern const char data_02180db8[];
extern const char data_02180dd4[];
extern const char data_02180de8[];
extern const char data_02180e0c[];
extern const char data_02180e24[];
extern const char data_02180e3c[];
extern const char data_02180e4c[];
extern const char data_02180e70[];
extern const char data_02180e88[];
extern const char data_02180ea4[];
extern const char data_02180eb8[];
extern const char data_02180ed0[];
extern const char data_02180edc[];
extern const char data_02180ef8[];
extern const char data_02180f0c[];
extern const char data_02180f24[];
extern const char data_02180f34[];
extern const char data_02180f50[];
extern const char data_02180f64[];
extern const char data_02180f80[];
extern const char data_02180f94[];
extern const char data_02180fb0[];
extern const char data_02180fc4[];
extern const char data_02180fdc[];
extern const char data_02180fec[];
extern const char data_02181008[];
extern const char data_0218101c[];
extern const char data_02181038[];
extern const char data_0218104c[];
extern const char data_02181068[];
extern const char data_0218107c[];
extern const char data_02181094[];
extern const char data_021810a4[];
extern const char data_021810b8[];
extern const char data_021810c8[];
extern const char data_021810dc[];
extern const char data_021810ec[];
extern const char data_02181104[];
extern const char data_02181114[];
extern const char data_0218112c[];
extern const char data_0218113c[];
extern const char data_02181150[];
extern const char data_02181160[];
extern const char data_02181178[];
extern const char data_0218118c[];
extern const char data_021811a4[];
extern const char data_021811b8[];
extern const char data_021811d0[];
extern const char data_021811e0[];
extern const char data_021811f8[];
extern GameData *g_GameData;
void _Z20Recipe_GetDishValuesiPjS_(void);
}  // extern "C"
void Recipe_GetDishValues(int recipe, u32 *a, u32 *b);
extern "C" {

// 0x02049e2c
void CookResult_GetCompareTexts(CookResultState *self, const char **text1, const char **text2) {
    int k;
    u32 a, b;
    Recipe_GetDishValues(self->recipe, &a, &b);
    int d = self->valueA - a;
    u8 lang = g_GameData->language;
    if (lang == 2) {
        if (d <= -11) {
            *text1 = data_021806b0;
            k = 0;
        } else if (d <= -6) {
            *text1 = data_021806cc;
            k = 1;
        } else if (d <= -2) {
            *text1 = data_021806dc;
            k = 2;
        } else if (d <= -1) {
            *text1 = data_021806f4;
            k = 3;
        } else if (d <= 0) {
            *text1 = data_02180710;
            k = 4;
        } else if (d <= 1) {
            *text1 = data_02180720;
            k = 5;
        } else if (d <= 5) {
            *text1 = data_02180738;
            k = 6;
        } else if (d <= 10) {
            *text1 = data_0218074c;
            k = 7;
        } else {
            *text1 = data_02180758;
            k = 8;
        }
    } else if (lang == 3) {
        if (d <= -11) {
            *text1 = data_0218076c;
            k = 0;
        } else if (d <= -6) {
            *text1 = data_02180780;
            k = 1;
        } else if (d <= -2) {
            *text1 = data_02180798;
            k = 2;
        } else if (d <= -1) {
            *text1 = data_021807ac;
            k = 3;
        } else if (d <= 0) {
            *text1 = data_021807c0;
            k = 4;
        } else if (d <= 1) {
            *text1 = data_021807d0;
            k = 5;
        } else if (d <= 5) {
            *text1 = data_021807e8;
            k = 6;
        } else if (d <= 10) {
            *text1 = data_021807fc;
            k = 7;
        } else {
            *text1 = data_02180814;
            k = 8;
        }
    } else if (lang == 4) {
        if (d <= -11) {
            *text1 = data_02180828;
            k = 0;
        } else if (d <= -6) {
            *text1 = data_0218083c;
            k = 1;
        } else if (d <= -2) {
            *text1 = data_02180848;
            k = 2;
        } else if (d <= -1) {
            *text1 = data_0218085c;
            k = 3;
        } else if (d <= 0) {
            *text1 = data_02180874;
            k = 4;
        } else if (d <= 1) {
            *text1 = data_02180884;
            k = 5;
        } else if (d <= 5) {
            *text1 = data_0218089c;
            k = 6;
        } else if (d <= 10) {
            *text1 = data_021808b0;
            k = 7;
        } else {
            *text1 = data_021808bc;
            k = 8;
        }
    } else if (lang == 5) {
        if (d <= -11) {
            *text1 = data_021808d0;
            k = 0;
        } else if (d <= -6) {
            *text1 = data_021808e0;
            k = 1;
        } else if (d <= -2) {
            *text1 = data_021808f4;
            k = 2;
        } else if (d <= -1) {
            *text1 = data_02180908;
            k = 3;
        } else if (d <= 0) {
            *text1 = data_0218091c;
            k = 4;
        } else if (d <= 1) {
            *text1 = data_0218092c;
            k = 5;
        } else if (d <= 5) {
            *text1 = data_02180940;
            k = 6;
        } else if (d <= 10) {
            *text1 = data_02180954;
            k = 7;
        } else {
            *text1 = data_02180968;
            k = 8;
        }
    } else if (lang == 1) {
        if (d <= -11) {
            *text1 = data_02180978;
            k = 0;
        } else if (d <= -6) {
            *text1 = data_0218098c;
            k = 1;
        } else if (d <= -2) {
            *text1 = data_0218099c;
            k = 2;
        } else if (d <= -1) {
            *text1 = data_021809b0;
            k = 3;
        } else if (d <= 0) {
            *text1 = data_021809c4;
            k = 4;
        } else if (d <= 1) {
            *text1 = data_021809d4;
            k = 5;
        } else if (d <= 5) {
            *text1 = data_021809e4;
            k = 6;
        } else if (d <= 10) {
            *text1 = data_021809f4;
            k = 7;
        } else {
            *text1 = data_02180a04;
            k = 8;
        }
    }
    d = self->valueB - b;
    lang = g_GameData->language;
    if (lang == 2) {
        if (d <= -11) {
            if (k == 0) {
                *text2 = data_02180a14;
            } else {
                *text2 = data_02180a30;
            }
        } else if (d <= -6) {
            if (k == 1) {
                *text2 = data_02180a44;
            } else {
                *text2 = data_02180a54;
            }
        } else if (d <= -2) {
            if (k == 2) {
                *text2 = data_02180a60;
            } else {
                *text2 = data_02180a78;
            }
        } else if (d <= -1) {
            if (k == 3) {
                *text2 = data_02180a8c;
            } else {
                *text2 = data_02180aa8;
            }
        } else if (d <= 0) {
            if (k == 4) {
                *text2 = data_02180ac0;
            } else {
                *text2 = data_02180ad8;
            }
        } else if (d <= 1) {
            if (k == 5) {
                *text2 = data_02180ae8;
            } else {
                *text2 = data_02180b08;
            }
        } else if (d <= 5) {
            if (k == 6) {
                *text2 = data_02180b24;
            } else {
                *text2 = data_02180b44;
            }
        } else if (d <= 10) {
            if (k == 7) {
                *text2 = data_02180b5c;
            } else {
                *text2 = data_02180b74;
            }
        } else {
            if (k == 8) {
                *text2 = data_02180b84;
            } else {
                *text2 = data_02180ba4;
            }
        }
    } else if (lang == 3) {
        if (d <= -11) {
            if (k == 0) {
                *text2 = data_02180bc0;
            } else {
                *text2 = data_02180bd8;
            }
        } else if (d <= -6) {
            if (k == 1) {
                *text2 = data_02180bec;
            } else {
                *text2 = data_02180c08;
            }
        } else if (d <= -2) {
            if (k == 2) {
                *text2 = data_02180c20;
            } else {
                *text2 = data_02180c3c;
            }
        } else if (d <= -1) {
            if (k == 3) {
                *text2 = data_02180c50;
            } else {
                *text2 = data_02180c6c;
            }
        } else if (d <= 0) {
            if (k == 4) {
                *text2 = data_02180c84;
            } else {
                *text2 = data_02180c98;
            }
        } else if (d <= 1) {
            if (k == 5) {
                *text2 = data_02180ca8;
            } else {
                *text2 = data_02180cc4;
            }
        } else if (d <= 5) {
            if (k == 6) {
                *text2 = data_02180cd8;
            } else {
                *text2 = data_02180cf0;
            }
        } else if (d <= 10) {
            if (k == 7) {
                *text2 = data_02180d04;
            } else {
                *text2 = data_02180d20;
            }
        } else {
            if (k == 8) {
                *text2 = data_02180d38;
            } else {
                *text2 = data_02180d50;
            }
        }
    } else if (lang == 4) {
        if (d <= -11) {
            if (k == 0) {
                *text2 = data_02180d64;
            } else {
                *text2 = data_02180d80;
            }
        } else if (d <= -6) {
            if (k == 1) {
                *text2 = data_02180d94;
            } else {
                *text2 = data_02180dac;
            }
        } else if (d <= -2) {
            if (k == 2) {
                *text2 = data_02180db8;
            } else {
                *text2 = data_02180dd4;
            }
        } else if (d <= -1) {
            if (k == 3) {
                *text2 = data_02180de8;
            } else {
                *text2 = data_02180e0c;
            }
        } else if (d <= 0) {
            if (k == 4) {
                *text2 = data_02180e24;
            } else {
                *text2 = data_02180e3c;
            }
        } else if (d <= 1) {
            if (k == 5) {
                *text2 = data_02180e4c;
            } else {
                *text2 = data_02180e70;
            }
        } else if (d <= 5) {
            if (k == 6) {
                *text2 = data_02180e88;
            } else {
                *text2 = data_02180ea4;
            }
        } else if (d <= 10) {
            if (k == 7) {
                *text2 = data_02180eb8;
            } else {
                *text2 = data_02180ed0;
            }
        } else {
            if (k == 8) {
                *text2 = data_02180edc;
            } else {
                *text2 = data_02180ef8;
            }
        }
    } else if (lang == 5) {
        if (d <= -11) {
            if (k == 0) {
                *text2 = data_02180f0c;
            } else {
                *text2 = data_02180f24;
            }
        } else if (d <= -6) {
            if (k == 1) {
                *text2 = data_02180f34;
            } else {
                *text2 = data_02180f50;
            }
        } else if (d <= -2) {
            if (k == 2) {
                *text2 = data_02180f64;
            } else {
                *text2 = data_02180f80;
            }
        } else if (d <= -1) {
            if (k == 3) {
                *text2 = data_02180f94;
            } else {
                *text2 = data_02180fb0;
            }
        } else if (d <= 0) {
            if (k == 4) {
                *text2 = data_02180fc4;
            } else {
                *text2 = data_02180fdc;
            }
        } else if (d <= 1) {
            if (k == 5) {
                *text2 = data_02180fec;
            } else {
                *text2 = data_02181008;
            }
        } else if (d <= 5) {
            if (k == 6) {
                *text2 = data_0218101c;
            } else {
                *text2 = data_02181038;
            }
        } else if (d <= 10) {
            if (k == 7) {
                *text2 = data_0218104c;
            } else {
                *text2 = data_02181068;
            }
        } else {
            if (k == 8) {
                *text2 = data_0218107c;
            } else {
                *text2 = data_02181094;
            }
        }
    } else if (lang == 1) {
        if (d <= -11) {
            if (k == 0) {
                *text2 = data_021810a4;
            } else {
                *text2 = data_021810b8;
            }
        } else if (d <= -6) {
            if (k == 1) {
                *text2 = data_021810c8;
            } else {
                *text2 = data_021810dc;
            }
        } else if (d <= -2) {
            if (k == 2) {
                *text2 = data_021810ec;
            } else {
                *text2 = data_02181104;
            }
        } else if (d <= -1) {
            if (k == 3) {
                *text2 = data_02181114;
            } else {
                *text2 = data_0218112c;
            }
        } else if (d <= 0) {
            if (k == 4) {
                *text2 = data_0218113c;
            } else {
                *text2 = data_02181150;
            }
        } else if (d <= 1) {
            if (k == 5) {
                *text2 = data_02181160;
            } else {
                *text2 = data_02181178;
            }
        } else if (d <= 5) {
            if (k == 6) {
                *text2 = data_0218118c;
            } else {
                *text2 = data_021811a4;
            }
        } else if (d <= 10) {
            if (k == 7) {
                *text2 = data_021811b8;
            } else {
                *text2 = data_021811d0;
            }
        } else {
            if (k == 8) {
                *text2 = data_021811e0;
            } else {
                *text2 = data_021811f8;
            }
        }
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
char data_021806b0[] = "SR : Beaucoup moins bien";
char data_021806cc[] = "SR : Moins bien";
char data_021806dc[] = "SR : Un peu moins bien";
char data_021806f4[] = "SR : L\xc2g\xc1rement moins bien";
char data_02180710[] = "SR : Identique";
char data_02180720[] = "SR : L\xc2g\xc1rement mieux";
char data_02180738[] = "SR : Un peu mieux";
char data_0218074c[] = "SR : Mieux";
char data_02180758[] = "SR : Beaucoup mieux";
char data_0218076c[] = "A: stark gesunken";
char data_02180780[] = "A: ziemlich gesunken";
char data_02180798[] = "A: leicht gesunken";
char data_021807ac[] = "A: minimal gesunken";
char data_021807c0[] = "A: unver\xbfndert";
char data_021807d0[] = "A: minimal gestiegen";
char data_021807e8[] = "A: leicht gestiegen";
char data_021807fc[] = "A: ziemlich gestiegen";
char data_02180814[] = "A: stark gestiegen";
char data_02180828[] = "RR: molto peggio";
char data_0218083c[] = "RR: peggio";
char data_02180848[] = "RR: un po' peggio";
char data_0218085c[] = "RR: leggermente peggio";
char data_02180874[] = "RR: invariato";
char data_02180884[] = "RR: leggermente meglio";
char data_0218089c[] = "RR: un po' meglio";
char data_021808b0[] = "RR: meglio";
char data_021808bc[] = "RR: molto meglio";
char data_021808d0[] = "RR: muy baja";
char data_021808e0[] = "RR: bastante baja";
char data_021808f4[] = "RR: un tanto baja";
char data_02180908[] = "RR: un poco baja";
char data_0218091c[] = "RR: sin cambios";
char data_0218092c[] = "RR: un poco alta";
char data_02180940[] = "RR: un tanto alta";
char data_02180954[] = "RR: bastante alta";
char data_02180968[] = "RR: muy alta";
char data_02180978[] = "SR: Greatly Down";
char data_0218098c[] = "SR: Fairly Down";
char data_0218099c[] = "SR: Somewhat Down";
char data_021809b0[] = "SR: Slightly Down";
char data_021809c4[] = "SR: No Change";
char data_021809d4[] = "SR: Slightly Up";
char data_021809e4[] = "SR: Somewhat Up";
char data_021809f4[] = "SR: Fairly Up";
char data_02180a04[] = "SR: Greatly Up";
char data_02180a14[] = "FR : Aussi beaucoup mieux";
char data_02180a30[] = "FR : Beaucoup mieux";
char data_02180a44[] = "FR : Bien mieux";
char data_02180a54[] = "FR : Mieux";
char data_02180a60[] = "FR : Aussi un peu mieux";
char data_02180a78[] = "FR : Un peu mieux";
char data_02180a8c[] = "FR : Aussi l\xc2g\xc1rement mieux";
char data_02180aa8[] = "FR : L\xc2g\xc1rement mieux";
char data_02180ac0[] = "FR : Aussi identique";
char data_02180ad8[] = "FR : Identique";
char data_02180ae8[] = "FR : Aussi l\xc2g\xc1rement ms bien";
char data_02180b08[] = "FR : L\xc2g\xc1rement moins bien";
char data_02180b24[] = "FR : Aussi un peu moins bien";
char data_02180b44[] = "FR : Un peu moins bien";
char data_02180b5c[] = "FR : Aussi moins bien";
char data_02180b74[] = "FR : Moins bien";
char data_02180b84[] = "FR : Aussi beaucoup moins bien";
char data_02180ba4[] = "FR : Beaucoup moins bien";
char data_02180bc0[] = "M: auch stark gestiegen";
char data_02180bd8[] = "M: stark gestiegen";
char data_02180bec[] = "M: auch ziemlich gestiegen";
char data_02180c08[] = "M: ziemlich gestiegen";
char data_02180c20[] = "M: auch leicht gestiegen";
char data_02180c3c[] = "M: leicht gestiegen";
char data_02180c50[] = "M: auch minimal gestiegen";
char data_02180c6c[] = "M: minimal gestiegen";
char data_02180c84[] = "M: auch unver\xbfndert";
char data_02180c98[] = "M: unver\xbfndert";
char data_02180ca8[] = "M: auch minimal gesunken";
char data_02180cc4[] = "M: minimal gesunken";
char data_02180cd8[] = "M: auch leicht gesunken";
char data_02180cf0[] = "M: leicht gesunken";
char data_02180d04[] = "M: auch ziemlich gesunken";
char data_02180d20[] = "M: ziemlich gesunken";
char data_02180d38[] = "M: auch stark gesunken";
char data_02180d50[] = "M: stark gesunken";
char data_02180d64[] = "RS: anche qui molto meglio";
char data_02180d80[] = "RS: molto meglio";
char data_02180d94[] = "RS: anche qui meglio";
char data_02180dac[] = "RS: meglio";
char data_02180db8[] = "RS: anche qui un po' meglio";
char data_02180dd4[] = "RS: un po' meglio";
char data_02180de8[] = "RS: anche qui leggermente\nmeglio";
char data_02180e0c[] = "RS: leggermente meglio";
char data_02180e24[] = "RS: anche qui invariato";
char data_02180e3c[] = "RS: invariato";
char data_02180e4c[] = "RS: anche qui leggermente\npeggio";
char data_02180e70[] = "RS: leggermente peggio";
char data_02180e88[] = "RS: anche qui un po' peggio";
char data_02180ea4[] = "RS: un po' peggio";
char data_02180eb8[] = "RS: anche qui peggio";
char data_02180ed0[] = "RS: peggio";
char data_02180edc[] = "RS: anche qui molto peggio";
char data_02180ef8[] = "RS: molto peggio";
char data_02180f0c[] = "RF: tambi\xc2n muy alta";
char data_02180f24[] = "RF: muy alta";
char data_02180f34[] = "RF: tambi\xc2n bastante alta";
char data_02180f50[] = "RF: bastante alta";
char data_02180f64[] = "RF: tambi\xc2n un tanto alta";
char data_02180f80[] = "RF: un tanto alta";
char data_02180f94[] = "RF: tambi\xc2n un poco alta";
char data_02180fb0[] = "RF: un poco alta";
char data_02180fc4[] = "RF: tambi\xc2n sin cambios";
char data_02180fdc[] = "RF: sin cambios";
char data_02180fec[] = "RF: tambi\xc2n un poco baja";
char data_02181008[] = "RF: un poco baja";
char data_0218101c[] = "RF: tambi\xc2n un tanto baja";
char data_02181038[] = "RF: un tanto baja";
char data_0218104c[] = "RF: tambi\xc2n bastante baja";
char data_02181068[] = "RF: bastante baja";
char data_0218107c[] = "RF: tambi\xc2n muy baja";
char data_02181094[] = "RF: muy baja";
char data_021810a4[] = "FR: Also Greatly Up";
char data_021810b8[] = "FR: Greatly Up";
char data_021810c8[] = "FR: Also Fairly Up";
char data_021810dc[] = "FR: Fairly Up";
char data_021810ec[] = "FR: Also Somewhat Up";
char data_02181104[] = "FR: Somewhat Up";
char data_02181114[] = "FR: Also Slightly Up";
char data_0218112c[] = "FR: Slightly Up";
char data_0218113c[] = "FR: Also No Change";
char data_02181150[] = "FR: No Change";
char data_02181160[] = "FR: Also Slightly Down";
char data_02181178[] = "FR: Slightly Down";
char data_0218118c[] = "FR: Also somewhat Down";
char data_021811a4[] = "FR: Somewhat Down";
char data_021811b8[] = "FR: Also Fairly Down";
char data_021811d0[] = "FR: Fairly Down";
char data_021811e0[] = "FR: Also Greatly Down";
char data_021811f8[] = "FR: Greatly Down";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
