#include "game/item.h"

/* Item classification by id (script natives 0x7E/0x7F, shops, cooking). */

extern "C" {

extern const int s_FoodIds_0_Min;
extern const int s_FoodIds_0_Max;
extern const int s_FoodIds_1_Min;
extern const int s_FoodIds_1_Max;
extern const int s_FoodIds_2_Min;
extern const int s_FoodIds_2_Max;
extern const int s_FoodIds_3_Min;
extern const int s_FoodIds_3_Max;
extern const int s_FoodIds_4_Min;
extern const int s_FoodIds_4_Max;
extern const ItemData s_ItemTable[];
int Item_GetKind(const Item *item);
BOOL InRangeInclusive(const int &v, const int &lo, const int &hi);

/* Item id in one of the ranges 81..194, 227..241, 247..273, 319..321, 328..385. */
// 0x020a8ce8
BOOL Item_IsFood(const Item *item) {
    return InRangeInclusive(item->id, s_FoodIds_0_Min, s_FoodIds_0_Max) ||
           InRangeInclusive(item->id, s_FoodIds_1_Min, s_FoodIds_1_Max) ||
           InRangeInclusive(item->id, s_FoodIds_2_Min, s_FoodIds_2_Max) ||
           InRangeInclusive(item->id, s_FoodIds_3_Min, s_FoodIds_3_Max) ||
           InRangeInclusive(item->id, s_FoodIds_4_Min, s_FoodIds_4_Max);
}

/* lo <= v <= hi */
// 0x020a8df0
BOOL InRangeInclusive(const int &v, const int &lo, const int &hi) {
    BOOL r = FALSE;
    if (lo <= v && v <= hi) {
        r = TRUE;
    }
    return r;
}

}  // extern "C"

/* The item is one of the 140 cooked dishes (the items of the recipe table s_RecipeTable). */
// 0x020a8e10
BOOL Item_IsDish(const Item *item) {
    switch (item->id) {
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x5a:
    case 0x5b:
    case 0x5d:
    case 0x5e:
    case 0x5f:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6a:
    case 0x6b:
    case 0x6c:
    case 0x6d:
    case 0x6e:
    case 0x6f:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7a:
    case 0x7b:
    case 0x7c:
    case 0x7d:
    case 0x7e:
    case 0x7f:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x89:
    case 0x8a:
    case 0x8b:
    case 0x8c:
    case 0x8d:
    case 0x8e:
    case 0x8f:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x94:
    case 0x95:
    case 0x96:
    case 0x97:
    case 0x98:
    case 0x99:
    case 0x9a:
    case 0x9b:
    case 0x9c:
    case 0x9d:
    case 0x9e:
    case 0x9f:
    case 0xa0:
    case 0xa1:
    case 0xa2:
    case 0xa3:
    case 0xa4:
    case 0xa5:
    case 0xa6:
    case 0xa7:
    case 0xa8:
    case 0xa9:
    case 0xaa:
    case 0xab:
    case 0xac:
    case 0xae:
    case 0xaf:
    case 0xb0:
    case 0xb1:
    case 0xb2:
    case 0xb4:
    case 0xb6:
    case 0xb8:
    case 0xb9:
    case 0xba:
    case 0xbb:
    case 0xbc:
    case 0xbd:
    case 0xbe:
    case 0xbf:
    case 0xc0:
    case 0xc1:
    case 0x10e:
    case 0x148:
    case 0x149:
    case 0x14a:
    case 0x14b:
    case 0x14c:
    case 0x14d:
    case 0x14e:
    case 0x14f:
    case 0x150:
    case 0x152:
    case 0x153:
    case 0x154:
    case 0x155:
    case 0x156:
    case 0x157:
    case 0x158:
    case 0x15a:
    case 0x15b:
    case 0x15c:
    case 0x15d:
    case 0x15e:
    case 0x15f:
    case 0x160:
    case 0x162:
    case 0x163:
    case 0x164:
    case 0x165:
    case 0x16c:
    case 0x16d:
    case 0x16e:
    case 0x17a:
    case 0x17f:
    case 0x181:
        return TRUE;
    }
    return FALSE;
}

extern "C" {

/* Stamina value of the item (tbl_Items), 0 for no item. */
// 0x020a92f8
int Item_GetStamina(const Item *item) {
    if (item->id == -1) {
        return 0;
    }
    return s_ItemTable[item->id].stamina;
}

/* Fatigue value of the item (tbl_Items), 0 for no item. */
// 0x020a9324
int Item_GetFatigue(const Item *item) {
    if (item->id == -1) {
        return 0;
    }
    return s_ItemTable[item->id].fatigue;
}

// 0x020a9350
int Item_GetStorageKind(const Item *item) {
    switch (item->id) {
    case 0x18d:
        return 4;
    case 0x18e:
        return 5;
    case 0x18f:
        return 6;
    case 0xf:
        return 7;
    case 0x1c:
        return 8;
    case 0x13f:
        return 0xb;
    case 0x140:
        return 0xa;
    case 0x141:
        return 9;
    }
    switch (Item_GetKind(item)) {
    case 0:
        return 1;
    case 2:
        return 3;
    case 1:
        return Item_IsFood(item) ? 0 : 2;
    }
    return -1;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void HeapArrayChar_Dtor(void);
void HeapArrayChar_DeletingDtor(void);
void HeapArrayChar_Begin(void);
void HeapArrayChar_BeginConst(void);
void HeapArrayChar_End(void);
void HeapArrayChar_EndConst(void);
void HeapArrayChar_Size(void);
void HeapArrayChar_At(void);
void HeapArrayChar_AtConst(void);
void HeapArrayChar_Offset(void);
void IArrayChar_Dtor(void);
void IArrayChar_DeletingDtor(void);
void ConsMsg_Dtor(void);
void ConsMsg_DeletingDtor(void);
#pragma explicit_zero_data on
u32 data_0218a0a0[] = {
    0xffff0000, 0x00000000, 0x00000063, 0x00000000,
};
// the item id ranges of Item_IsFood
int s_FoodIds_0_Min = 0x51;
int s_FoodIds_0_Max = 0xC2;
int s_FoodIds_1_Min = 0xE3;
int s_FoodIds_1_Max = 0xF1;
int s_FoodIds_2_Min = 0xF7;
int s_FoodIds_2_Max = 0x111;
int s_FoodIds_3_Min = 0x13F;
int s_FoodIds_3_Max = 0x141;
int s_FoodIds_4_Min = 0x148;
int s_FoodIds_4_Max = 0x181;
// vtable copies (HeapArray<char>, IArray<char>, ConsMsg), not referenced
u8 *data_0218a0d8[] = {
                                NULL,                             NULL,
            (u8 *)HeapArrayChar_Dtor, (u8 *)HeapArrayChar_DeletingDtor,
           (u8 *)HeapArrayChar_Begin,   (u8 *)HeapArrayChar_BeginConst,
             (u8 *)HeapArrayChar_End,     (u8 *)HeapArrayChar_EndConst,
            (u8 *)HeapArrayChar_Size,           (u8 *)HeapArrayChar_At,
         (u8 *)HeapArrayChar_AtConst,       (u8 *)HeapArrayChar_Offset,
                                NULL,                             NULL,
               (u8 *)IArrayChar_Dtor,    (u8 *)IArrayChar_DeletingDtor,
                                NULL,                             NULL,
                                NULL,                             NULL,
                                NULL,                             NULL,
                                NULL,                             NULL,
                                NULL,                             NULL,
                  (u8 *)ConsMsg_Dtor,       (u8 *)ConsMsg_DeletingDtor,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
