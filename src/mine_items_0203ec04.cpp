#include "game/RecordPage.h"

/* Names of special entries (0x13 per language). */
struct MineItemName {
    int id;            /* 0x0 */
    const char *name;  /* 0x4 */
};

extern "C" {

extern const MineItemName s_MineItemNames_FR[];
extern const MineItemName s_MineItemNames_DE[];
extern const MineItemName s_MineItemNames_IT[];
extern const MineItemName s_MineItemNames_ES[];
extern const MineItemName s_MineItemNames_EN[];
extern GameData *g_GameData;
int MineItemsMenu_GetEntrySprite(TextListMenu *self, int id, int *extra);
const char *Item_GetNameStr(const Item *item);

/* Name of entry `id`: from the language's table, otherwise the name of its item. */
// 0x0203ec04
const char *MineItemsMenu_GetEntryName(TextListMenu *self, int id) {
    if (g_GameData->language == 2) {
        for (u32 i = 0; i < 0x13; i++) {
            if (id == s_MineItemNames_FR[i].id) {
                return s_MineItemNames_FR[i].name;
            }
        }
    } else if (g_GameData->language == 3) {
        for (u32 i = 0; i < 0x13; i++) {
            if (id == s_MineItemNames_DE[i].id) {
                return s_MineItemNames_DE[i].name;
            }
        }
    } else if (g_GameData->language == 4) {
        for (u32 i = 0; i < 0x13; i++) {
            if (id == s_MineItemNames_IT[i].id) {
                return s_MineItemNames_IT[i].name;
            }
        }
    } else if (g_GameData->language == 5) {
        for (u32 i = 0; i < 0x13; i++) {
            if (id == s_MineItemNames_ES[i].id) {
                return s_MineItemNames_ES[i].name;
            }
        }
    } else if (g_GameData->language == 1) {
        for (u32 i = 0; i < 0x13; i++) {
            if (id == s_MineItemNames_EN[i].id) {
                return s_MineItemNames_EN[i].name;
            }
        }
    }
    Item item;
    item.id = MineItemsMenu_GetEntrySprite(self, id, NULL);
    return Item_GetNameStr(&item);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
extern char s_Txt_MineItemNames_A_0_1[];
extern char s_Txt_MineItemNames_A_1_1[];
extern char s_Txt_MineItemNames_A_2_1[];
extern char s_Txt_MineItemNames_A_3_1[];
extern char s_Txt_MineItemNames_A_4_1[];
extern char s_Txt_MineItemNames_A_5_1[];
extern char s_Txt_MineItemNames_A_6_1[];
extern char s_Txt_MineItemNames_A_7_1[];
extern char s_Txt_MineItemNames_A_8_1[];
extern char s_Txt_MineItemNames_A_9_1[];
extern char s_Txt_MineItemNames_A_10_1[];
extern char s_Txt_MineItemNames_A_11_1[];
extern char s_Txt_MineItemNames_A_12_1[];
extern char s_Txt_MineItemNames_A_13_1[];
extern char s_Txt_MineItemNames_A_14_1[];
extern char s_Txt_MineItemNames_A_15_1[];
extern char s_Txt_MineItemNames_A_16_1[];
extern char s_Txt_MineItemNames_A_17_1[];
extern char s_Txt_MineItemNames_A_18_1[];
extern char s_Txt_MineItemNames_B_0_1[];
extern char s_Txt_MineItemNames_B_1_1[];
extern char s_Txt_MineItemNames_B_2_1[];
extern char s_Txt_MineItemNames_B_3_1[];
extern char s_Txt_MineItemNames_B_4_1[];
extern char s_Txt_MineItemNames_B_5_1[];
extern char s_Txt_MineItemNames_B_6_1[];
extern char s_Txt_MineItemNames_B_7_1[];
extern char s_Txt_MineItemNames_B_8_1[];
extern char s_Txt_MineItemNames_B_9_1[];
extern char s_Txt_MineItemNames_B_10_1[];
extern char s_Txt_MineItemNames_B_11_1[];
extern char s_Txt_MineItemNames_B_12_1[];
extern char s_Txt_MineItemNames_B_13_1[];
extern char s_Txt_MineItemNames_B_14_1[];
extern char s_Txt_MineItemNames_B_15_1[];
extern char s_Txt_MineItemNames_B_16_1[];
extern char s_Txt_MineItemNames_B_17_1[];
extern char s_Txt_MineItemNames_B_18_1[];
extern char s_Txt_MineItemNames_C_0_1[];
extern char s_Txt_MineItemNames_C_1_1[];
extern char s_Txt_MineItemNames_C_2_1[];
extern char s_Txt_MineItemNames_C_3_1[];
extern char s_Txt_MineItemNames_C_4_1[];
extern char s_Txt_MineItemNames_C_5_1[];
extern char s_Txt_MineItemNames_C_6_1[];
extern char s_Txt_MineItemNames_C_7_1[];
extern char s_Txt_MineItemNames_C_8_1[];
extern char s_Txt_MineItemNames_C_9_1[];
extern char s_Txt_MineItemNames_C_10_1[];
extern char s_Txt_MineItemNames_C_11_1[];
extern char s_Txt_MineItemNames_C_12_1[];
extern char s_Txt_MineItemNames_C_13_1[];
extern char s_Txt_MineItemNames_C_14_1[];
extern char s_Txt_MineItemNames_C_15_1[];
extern char s_Txt_MineItemNames_C_16_1[];
extern char s_Txt_MineItemNames_C_17_1[];
extern char s_Txt_MineItemNames_C_18_1[];
extern char s_Txt_MineItemNames_D_0_1[];
extern char s_Txt_MineItemNames_D_1_1[];
extern char s_Txt_MineItemNames_D_2_1[];
extern char s_Txt_MineItemNames_D_3_1[];
extern char s_Txt_MineItemNames_D_4_1[];
extern char s_Txt_MineItemNames_D_5_1[];
extern char s_Txt_MineItemNames_D_6_1[];
extern char s_Txt_MineItemNames_D_7_1[];
extern char s_Txt_MineItemNames_D_8_1[];
extern char s_Txt_MineItemNames_D_9_1[];
extern char s_Txt_MineItemNames_D_10_1[];
extern char s_Txt_MineItemNames_D_11_1[];
extern char s_Txt_MineItemNames_D_12_1[];
extern char s_Txt_MineItemNames_D_13_1[];
extern char s_Txt_MineItemNames_D_14_1[];
extern char s_Txt_MineItemNames_D_15_1[];
extern char s_Txt_MineItemNames_D_16_1[];
extern char s_Txt_MineItemNames_D_17_1[];
extern char s_Txt_MineItemNames_D_18_1[];
extern char s_Txt_MineItemNames_E_0_1[];
extern char s_Txt_MineItemNames_E_1_1[];
extern char s_Txt_MineItemNames_E_2_1[];
extern char s_Txt_MineItemNames_E_3_1[];
extern char s_Txt_MineItemNames_E_4_1[];
extern char s_Txt_MineItemNames_E_5_1[];
extern char s_Txt_MineItemNames_E_6_1[];
extern char s_Txt_MineItemNames_E_7_1[];
extern char s_Txt_MineItemNames_E_8_1[];
extern char s_Txt_MineItemNames_E_9_1[];
extern char s_Txt_MineItemNames_E_10_1[];
extern char s_Txt_MineItemNames_E_11_1[];
extern char s_Txt_MineItemNames_E_12_1[];
extern char s_Txt_MineItemNames_E_13_1[];
extern char s_Txt_MineItemNames_E_14_1[];
extern char s_Txt_MineItemNames_E_15_1[];
extern char s_Txt_MineItemNames_E_16_1[];
extern char s_Txt_MineItemNames_E_17_1[];
extern char s_Txt_MineItemNames_E_18_1[];
#pragma explicit_zero_data on
/* Short names of the mine finds for the list, by language: {list entry id, name}; 19 per language. */
extern const MineItemName s_MineItemNames_FR[] = {
    { 0x02, s_Txt_MineItemNames_A_0_1 },
    { 0x03, s_Txt_MineItemNames_A_1_1 },
    { 0x09, s_Txt_MineItemNames_A_2_1 },
    { 0x16, s_Txt_MineItemNames_A_3_1 },
    { 0x17, s_Txt_MineItemNames_A_4_1 },
    { 0x18, s_Txt_MineItemNames_A_5_1 },
    { 0x19, s_Txt_MineItemNames_A_6_1 },
    { 0x1A, s_Txt_MineItemNames_A_7_1 },
    { 0x1B, s_Txt_MineItemNames_A_8_1 },
    { 0x1C, s_Txt_MineItemNames_A_9_1 },
    { 0x1D, s_Txt_MineItemNames_A_10_1 },
    { 0x1E, s_Txt_MineItemNames_A_11_1 },
    { 0x1F, s_Txt_MineItemNames_A_12_1 },
    { 0x20, s_Txt_MineItemNames_A_13_1 },
    { 0x21, s_Txt_MineItemNames_A_14_1 },
    { 0x22, s_Txt_MineItemNames_A_15_1 },
    { 0x23, s_Txt_MineItemNames_A_16_1 },
    { 0x24, s_Txt_MineItemNames_A_17_1 },
    { 0x25, s_Txt_MineItemNames_A_18_1 },
};
extern const MineItemName s_MineItemNames_DE[] = {
    { 0x02, s_Txt_MineItemNames_B_0_1 },
    { 0x03, s_Txt_MineItemNames_B_1_1 },
    { 0x09, s_Txt_MineItemNames_B_2_1 },
    { 0x16, s_Txt_MineItemNames_B_3_1 },
    { 0x17, s_Txt_MineItemNames_B_4_1 },
    { 0x18, s_Txt_MineItemNames_B_5_1 },
    { 0x19, s_Txt_MineItemNames_B_6_1 },
    { 0x1A, s_Txt_MineItemNames_B_7_1 },
    { 0x1B, s_Txt_MineItemNames_B_8_1 },
    { 0x1C, s_Txt_MineItemNames_B_9_1 },
    { 0x1D, s_Txt_MineItemNames_B_10_1 },
    { 0x1E, s_Txt_MineItemNames_B_11_1 },
    { 0x1F, s_Txt_MineItemNames_B_12_1 },
    { 0x20, s_Txt_MineItemNames_B_13_1 },
    { 0x21, s_Txt_MineItemNames_B_14_1 },
    { 0x22, s_Txt_MineItemNames_B_15_1 },
    { 0x23, s_Txt_MineItemNames_B_16_1 },
    { 0x24, s_Txt_MineItemNames_B_17_1 },
    { 0x25, s_Txt_MineItemNames_B_18_1 },
};
extern const MineItemName s_MineItemNames_IT[] = {
    { 0x02, s_Txt_MineItemNames_C_0_1 },
    { 0x03, s_Txt_MineItemNames_C_1_1 },
    { 0x09, s_Txt_MineItemNames_C_2_1 },
    { 0x16, s_Txt_MineItemNames_C_3_1 },
    { 0x17, s_Txt_MineItemNames_C_4_1 },
    { 0x18, s_Txt_MineItemNames_C_5_1 },
    { 0x19, s_Txt_MineItemNames_C_6_1 },
    { 0x1A, s_Txt_MineItemNames_C_7_1 },
    { 0x1B, s_Txt_MineItemNames_C_8_1 },
    { 0x1C, s_Txt_MineItemNames_C_9_1 },
    { 0x1D, s_Txt_MineItemNames_C_10_1 },
    { 0x1E, s_Txt_MineItemNames_C_11_1 },
    { 0x1F, s_Txt_MineItemNames_C_12_1 },
    { 0x20, s_Txt_MineItemNames_C_13_1 },
    { 0x21, s_Txt_MineItemNames_C_14_1 },
    { 0x22, s_Txt_MineItemNames_C_15_1 },
    { 0x23, s_Txt_MineItemNames_C_16_1 },
    { 0x24, s_Txt_MineItemNames_C_17_1 },
    { 0x25, s_Txt_MineItemNames_C_18_1 },
};
extern const MineItemName s_MineItemNames_ES[] = {
    { 0x02, s_Txt_MineItemNames_D_0_1 },
    { 0x03, s_Txt_MineItemNames_D_1_1 },
    { 0x09, s_Txt_MineItemNames_D_2_1 },
    { 0x16, s_Txt_MineItemNames_D_3_1 },
    { 0x17, s_Txt_MineItemNames_D_4_1 },
    { 0x18, s_Txt_MineItemNames_D_5_1 },
    { 0x19, s_Txt_MineItemNames_D_6_1 },
    { 0x1A, s_Txt_MineItemNames_D_7_1 },
    { 0x1B, s_Txt_MineItemNames_D_8_1 },
    { 0x1C, s_Txt_MineItemNames_D_9_1 },
    { 0x1D, s_Txt_MineItemNames_D_10_1 },
    { 0x1E, s_Txt_MineItemNames_D_11_1 },
    { 0x1F, s_Txt_MineItemNames_D_12_1 },
    { 0x20, s_Txt_MineItemNames_D_13_1 },
    { 0x21, s_Txt_MineItemNames_D_14_1 },
    { 0x22, s_Txt_MineItemNames_D_15_1 },
    { 0x23, s_Txt_MineItemNames_D_16_1 },
    { 0x24, s_Txt_MineItemNames_D_17_1 },
    { 0x25, s_Txt_MineItemNames_D_18_1 },
};
extern const MineItemName s_MineItemNames_EN[] = {
    { 0x02, s_Txt_MineItemNames_E_0_1 },
    { 0x03, s_Txt_MineItemNames_E_1_1 },
    { 0x09, s_Txt_MineItemNames_E_2_1 },
    { 0x16, s_Txt_MineItemNames_E_3_1 },
    { 0x17, s_Txt_MineItemNames_E_4_1 },
    { 0x18, s_Txt_MineItemNames_E_5_1 },
    { 0x19, s_Txt_MineItemNames_E_6_1 },
    { 0x1A, s_Txt_MineItemNames_E_7_1 },
    { 0x1B, s_Txt_MineItemNames_E_8_1 },
    { 0x1C, s_Txt_MineItemNames_E_9_1 },
    { 0x1D, s_Txt_MineItemNames_E_10_1 },
    { 0x1E, s_Txt_MineItemNames_E_11_1 },
    { 0x1F, s_Txt_MineItemNames_E_12_1 },
    { 0x20, s_Txt_MineItemNames_E_13_1 },
    { 0x21, s_Txt_MineItemNames_E_14_1 },
    { 0x22, s_Txt_MineItemNames_E_15_1 },
    { 0x23, s_Txt_MineItemNames_E_16_1 },
    { 0x24, s_Txt_MineItemNames_E_17_1 },
    { 0x25, s_Txt_MineItemNames_E_18_1 },
};
extern const u32 data_0214be84[] = {
     0,  4,  0,  0,  0,  0,  0,  0,  3,  0,  0,  0,  0,  0,  0,  2,
     0,  0,  0,  0,  0,  5,  0,  0,  0,  0,  0,  0,  0,  4,  0,  0,
     0,  0,  0,  0,  0,  3,  0,  0,  0,  0,  0,  0,  0,  6,  0,  0,
     0,  0,  0,  0,  0,  2,  0,  0,  0,  0,  0,  0,  0, 76, 77, 78,
    79,
};
char s_Txt_MineItemNames_A_0_1[] = "Pi\xc1" "ce";
char s_Txt_MineItemNames_A_1_1[] = "Herbe noire";
char s_Txt_MineItemNames_A_2_1[] = "Lithographie";
char s_Txt_MineItemNames_A_3_1[] = "Houe damn\xc2" "e";
char s_Txt_MineItemNames_A_4_1[] = "Faucille damn\xc2" "e";
char s_Txt_MineItemNames_A_5_1[] = "Hache damn\xc2" "e";
char s_Txt_MineItemNames_A_6_1[] = "Masse damn\xc2" "e";
char s_Txt_MineItemNames_A_7_1[] = "Arrosoir damn\xc2";
char s_Txt_MineItemNames_A_8_1[] = "Canne \xbc p\xc3" "che damn\xc2" "e";
char s_Txt_MineItemNames_A_9_1[] = "Bcles d'oreille D\xc2" "esse";
char s_Txt_MineItemNames_A_10_1[] = "Boucles d'oreille Kappa";
char s_Txt_MineItemNames_A_11_1[] = "Bcles d'or. Princesse";
char s_Txt_MineItemNames_A_12_1[] = "Pendentif d'amiti\xc2";
char s_Txt_MineItemNames_A_13_1[] = "Chaussures lentes";
char s_Txt_MineItemNames_A_14_1[] = "Bague temporelle";
char s_Txt_MineItemNames_A_15_1[] = "Pendentif D\xc2" "esse r\xc2" "c.";
char s_Txt_MineItemNames_A_16_1[] = "Pendentif Kappa";
char s_Txt_MineItemNames_A_17_1[] = "Chapeau D\xc2" "esse r\xc2" "c.";
char s_Txt_MineItemNames_A_18_1[] = "Chapeau Kappa";
char s_Txt_MineItemNames_B_0_1[] = "M\xd0nze";
char s_Txt_MineItemNames_B_1_1[] = "Schwarzes Gras";
char s_Txt_MineItemNames_B_2_1[] = "Steindruck";
char s_Txt_MineItemNames_B_3_1[] = "Verfluchte Hacke";
char s_Txt_MineItemNames_B_4_1[] = "Verfluchte Sichel";
char s_Txt_MineItemNames_B_5_1[] = "Verfluchte Axt";
char s_Txt_MineItemNames_B_6_1[] = "Verfluchter Hammer";
char s_Txt_MineItemNames_B_7_1[] = "Verfluchte Gie\xbbkanne";
char s_Txt_MineItemNames_B_8_1[] = "Verfluchte Angelrute";
char s_Txt_MineItemNames_B_9_1[] = "Ohrringe d. Ernteg\xcctt.";
char s_Txt_MineItemNames_B_10_1[] = "Kappa-Ohrringe";
char s_Txt_MineItemNames_B_11_1[] = "Ohrringe d. Hexenprin.";
char s_Txt_MineItemNames_B_12_1[] = "Freundschaftsanh\xbfnger";
char s_Txt_MineItemNames_B_13_1[] = "Langsame Schuhe";
char s_Txt_MineItemNames_B_14_1[] = "Zeitring";
char s_Txt_MineItemNames_B_15_1[] = "Anh\xbfnger d. Ernteg\xcctt.";
char s_Txt_MineItemNames_B_16_1[] = "Kappa-Anh\xbfnger";
char s_Txt_MineItemNames_B_17_1[] = "Hut der Ernteg\xccttin";
char s_Txt_MineItemNames_B_18_1[] = "Kappa-Hut";
char s_Txt_MineItemNames_C_0_1[] = "Moneta";
char s_Txt_MineItemNames_C_1_1[] = "Erba nera";
char s_Txt_MineItemNames_C_2_1[] = "Litografia";
char s_Txt_MineItemNames_C_3_1[] = "Zappa maledetta";
char s_Txt_MineItemNames_C_4_1[] = "Falce maledetta";
char s_Txt_MineItemNames_C_5_1[] = "Ascia maledetta";
char s_Txt_MineItemNames_C_6_1[] = "Martello maledetto";
char s_Txt_MineItemNames_C_7_1[] = "Annaffiatoio maledet.";
char s_Txt_MineItemNames_C_8_1[] = "Canna da pesca maled.";
char s_Txt_MineItemNames_C_9_1[] = "Orecchini Dea racc.";
char s_Txt_MineItemNames_C_10_1[] = "Orecchini di Kappa";
char s_Txt_MineItemNames_C_11_1[] = "Orecchini Streghetta";
char s_Txt_MineItemNames_C_12_1[] = "Ciondolo amicizia";
char s_Txt_MineItemNames_C_13_1[] = "Scarpe lente";
char s_Txt_MineItemNames_C_14_1[] = "Anello del tempo";
char s_Txt_MineItemNames_C_15_1[] = "Ciondolo Dea racc.";
char s_Txt_MineItemNames_C_16_1[] = "Ciondolo di Kappa";
char s_Txt_MineItemNames_C_17_1[] = "Cappello Dea racc.";
char s_Txt_MineItemNames_C_18_1[] = "Cappello di Kappa";
char s_Txt_MineItemNames_D_0_1[] = "Moneda";
char s_Txt_MineItemNames_D_1_1[] = "Hierba negra";
char s_Txt_MineItemNames_D_2_1[] = "Litograf\xc5" "a";
char s_Txt_MineItemNames_D_3_1[] = "Azad\xcan maldito";
char s_Txt_MineItemNames_D_4_1[] = "Hoz maldita";
char s_Txt_MineItemNames_D_5_1[] = "Hacha maldita";
char s_Txt_MineItemNames_D_6_1[] = "Martillo maldito";
char s_Txt_MineItemNames_D_7_1[] = "Regadera maldita";
char s_Txt_MineItemNames_D_8_1[] = "Ca\xc8" "a pescar maldita";
char s_Txt_MineItemNames_D_9_1[] = "Pendientes D. Cs.";
char s_Txt_MineItemNames_D_10_1[] = "Pendientes Kappa";
char s_Txt_MineItemNames_D_11_1[] = "Pendientes P. Bruja";
char s_Txt_MineItemNames_D_12_1[] = "Colgante amistad";
char s_Txt_MineItemNames_D_13_1[] = "Zapatos lentos";
char s_Txt_MineItemNames_D_14_1[] = "Anillo del tiempo";
char s_Txt_MineItemNames_D_15_1[] = "Colgante D. Cs.";
char s_Txt_MineItemNames_D_16_1[] = "Colgante de Kappa";
char s_Txt_MineItemNames_D_17_1[] = "Sombrero D. Cs.";
char s_Txt_MineItemNames_D_18_1[] = "Sombrero de Kappa";
char s_Txt_MineItemNames_E_0_1[] = "Coin";
char s_Txt_MineItemNames_E_1_1[] = "Black Grass";
char s_Txt_MineItemNames_E_2_1[] = "Lithograph";
char s_Txt_MineItemNames_E_3_1[] = "Cursed Hoe";
char s_Txt_MineItemNames_E_4_1[] = "Cursed Sickle";
char s_Txt_MineItemNames_E_5_1[] = "Cursed Axe";
char s_Txt_MineItemNames_E_6_1[] = "Cursed Hammer";
char s_Txt_MineItemNames_E_7_1[] = "Cursed Watering Can";
char s_Txt_MineItemNames_E_8_1[] = "Cursed Fishing";
char s_Txt_MineItemNames_E_9_1[] = "H. Goddess Earrings";
char s_Txt_MineItemNames_E_10_1[] = "Kappa Earrings";
char s_Txt_MineItemNames_E_11_1[] = "Witch P Earrings";
char s_Txt_MineItemNames_E_12_1[] = "Friendship Pendant";
char s_Txt_MineItemNames_E_13_1[] = "Slow Shoes";
char s_Txt_MineItemNames_E_14_1[] = "Time Ring";
char s_Txt_MineItemNames_E_15_1[] = "H. Goddess Pendant";
char s_Txt_MineItemNames_E_16_1[] = "Kappa Pendant";
char s_Txt_MineItemNames_E_17_1[] = "Harvest Goddess Hat";
char s_Txt_MineItemNames_E_18_1[] = "Kappa Hat";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
