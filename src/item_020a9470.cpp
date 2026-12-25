#include "game/item.h"
#include "game/StateMachine.h"
#include "game/npc.h"
#include "game/ItemMsgArchive.h"

/*
 * Item names: item id + variant -> entry of the item message archive (itemmsg<lang>.bin), the
 * name placeholders some entries need (level, counters, the farm name), and small item-table
 * accessors.
 */

extern "C" char vtbl_HeapArrayChar[];  /* HeapArray<char> vtable */
extern "C" void *_Znam(u32 size);
extern "C" void _ZdaPv(void *p);
extern "C" void IArrayChar_DtorBody(void *self);

/* Polymorphic base part of the local HeapArray (keeps its address in a register). */
struct MsgArgBufBase {
    void *vtable;  /* 0x0 */
    ~MsgArgBufBase() {}
};

/* Local HeapArray<char> (vtable vtbl_HeapArrayChar) with its inline constructor; Destroy() = dtor. */
struct MsgArgBuf : MsgArgBufBase {
    int count;   /* 0x4 */
    char *data;  /* 0x8 */

    HeapArray<char> *Arr() { return (HeapArray<char> *)this; }
    MsgArgBuf(int n) {
        vtable = vtbl_HeapArrayChar;
        count = n;
        data = NULL;
        data = (char *)_Znam(n);
    }
    void Destroy() {
        vtable = vtbl_HeapArrayChar;
        if (!Arr()->Offset()) {
            _ZdaPv(data);
            count = 0;
        }
        IArrayChar_DtorBody(this);
    }
};

int Dish_GetRecordedStamina(int item);  /* stamina of a dish (recipe table) */
int Dish_GetRecordedFatigue(int item);  /* fatigue of a dish (recipe table) */

extern "C" {

extern const ItemData s_ItemTable[];
extern ItemMsgArchive *g_ItemMsgArchive;  /* item message archive */
void Num_ToDec(IArray<char> *buf, int value);
u32 Player_GetCarriedEntity(void);
u32 Basket_CountItems(void);
const char *EntityName_Get(int slot);
void TextSlot_Set(int slot, const char *text);
void TextSlot_Reset(int slot);
u8 Pedometer_GetUnk2(void);
u8 Pedometer_GetUnk3(void);
int sprintf(char *buf, const char *fmt, ...);
void Item_SetMsgArgs(int msg, int variant);

}  // extern "C"

/* Entry of the item message archive for item id + variant (tool level, size ...), -1 if none. */
// 0x020a9470
int Item_ToMsgIndex(int id, int variant) {
    switch (id) {
    case 0:
        switch (variant) {
        case 0:
            return 2;
        case 1:
            return 8;
        case 2:
            return 0xe;
        case 3:
            return 0x14;
        case 4:
            return 0x1a;
        case 5:
            return 0x26;
        case 6:
            return 0x20;
        case 7:
            return 0x2c;
        }
        break;
    case 1:
        switch (variant) {
        case 0:
            return 5;
        case 1:
            return 0xb;
        case 2:
            return 0x11;
        case 3:
            return 0x17;
        case 4:
            return 0x1d;
        case 5:
            return 0x29;
        case 6:
            return 0x23;
        case 7:
            return 0x2f;
        }
        break;
    case 2:
        switch (variant) {
        case 0:
            return 3;
        case 1:
            return 9;
        case 2:
            return 0xf;
        case 3:
            return 0x15;
        case 4:
            return 0x1b;
        case 5:
            return 0x27;
        case 6:
            return 0x21;
        case 7:
            return 0x2d;
        }
        break;
    case 3:
        switch (variant) {
        case 0:
            return 1;
        case 1:
            return 7;
        case 2:
            return 0xd;
        case 3:
            return 0x13;
        case 4:
            return 0x19;
        case 5:
            return 0x25;
        case 6:
            return 0x1f;
        case 7:
            return 0x2b;
        }
        break;
    case 4:
        switch (variant) {
        case 0:
            return 0;
        case 1:
            return 6;
        case 2:
            return 0xc;
        case 3:
            return 0x12;
        case 4:
            return 0x18;
        case 5:
            return 0x24;
        case 6:
            return 0x1e;
        case 7:
            return 0x2a;
        }
        break;
    case 5:
        switch (variant) {
        case 0:
            return 4;
        case 1:
            return 0xa;
        case 2:
            return 0x10;
        case 3:
            return 0x16;
        case 4:
            return 0x1c;
        case 5:
            return 0x28;
        case 6:
            return 0x22;
        case 7:
            return 0x2e;
        }
        break;
    case 6:
        return 0x32;
    case 7:
        return 0x31;
    case 8:
        return 0x56;
    case 9:
        return 0x34;
    case 0xa:
        return 0x33;
    case 0xb:
        return 0x55;
    case 0xc:
        return 0x30;
    case 0xf:
        return 0x16a;
    case 0x10:
        return 0x16c;
    case 0x11:
        return 0x15e;
    case 0x12:
        return 0x15f;
    case 0x13:
        return 0x15d;
    case 0x14:
        return 0x158;
    case 0x15:
        return 0x15c;
    case 0x16:
        return 0x137;
    case 0x17:
        return 0x15b;
    case 0x18:
        return 0x162;
    case 0x19:
        return 0x157;
    case 0x1a:
        return 0x161;
    case 0x1b:
        return 0x1b7;
    case 0x1c:
        return 0x16b;
    case 0x1d:
        return 0x37;
    case 0x1e:
        return 0x38;
    case 0x1f:
        return 0x16d;
    case 0x20:
        return 0x16e;
    case 0xd:
        return 0x35;
    case 0xe:
        return 0x36;
    case 0x22:
        return 0x172;
    case 0x23:
        return 0x173;
    case 0x24:
        return 0x16f;
    case 0x25:
        return 0x170;
    case 0x26:
        return 0x175;
    case 0x27:
        return 0x174;
    case 0x28:
        return 0x171;
    case 0x29:
        return 0x177;
    case 0x2a:
        return 0x176;
    case 0x2b:
        return 0x134;
    case 0x2c:
        return 0x135;
    case 0x2d:
        return 0x136;
    case 0x2e:
        return 0x131;
    case 0x2f:
        return 0x132;
    case 0x30:
        return 0x133;
    case 0x31:
        return 0x1b8;
    case 0x32:
        return 0x1b9;
    case 0x33:
        return 0x1ba;
    case 0x34:
        return 0x138;
    case 0x35:
        return 0x139;
    case 0x36:
        return 0x13a;
    case 0x37:
        return 0x14a;
    case 0x38:
        return 0x149;
    case 0x39:
        return 0x13b;
    case 0x3a:
        return 0x13c;
    case 0x3b:
        return 0x15a;
    case 0x3c:
        return 0x143;
    case 0x3d:
        return 0x13d;
    case 0x3e:
        return 0x13e;
    case 0x3f:
        return 0x141;
    case 0x40:
        return 0x142;
    case 0x41:
        return 0x14b;
    case 0x42:
        return 0x145;
    case 0x43:
        return 0x146;
    case 0x44:
        return 0x147;
    case 0x45:
        return 0x144;
    case 0x46:
        return 0x148;
    case 0x47:
        return 0x140;
    case 0x48:
        return 0x150;
    case 0x49:
        return 0x153;
    case 0x4a:
        return 0x163;
    case 0x4b:
        return 0x152;
    case 0x4c:
        return 0x164;
    case 0x4d:
        return 0x151;
    case 0x4e:
        return 0x160;
    case 0x4f:
        return 0x165;
    case 0x50:
        return 0x166;
    case 0x51:
        return 0x106;
    case 0x52:
        return 0x104;
    case 0x53:
        return 0x10b;
    case 0x54:
        return 0x107;
    case 0x55:
        return 0x108;
    case 0x56:
        return 0x103;
    case 0x57:
        return 0x109;
    case 0x58:
        return 0x116;
    case 0x59:
        return 0x105;
    case 0x5a:
        return 0x128;
    case 0x5b:
        return 0xf6;
    case 0x5c:
        return 0x9a;
    case 0x5d:
        return 0xd1;
    case 0x5e:
        return 0xd4;
    case 0x5f:
        return 0xea;
    case 0x60:
        return 0xeb;
    case 0x61:
        return 0xd2;
    case 0x62:
        return 0xd0;
    case 0x63:
        return 0xc9;
    case 0x64:
        return 0xe7;
    case 0x65:
        return 0xc7;
    case 0x66:
        return 0xe8;
    case 0x67:
        return 0xff;
    case 0x68:
        return 0xf5;
    case 0x69:
        return 0x101;
    case 0x6a:
        return 0xbf;
    case 0x6b:
        return 0xbe;
    case 0x6c:
        return 0xe3;
    case 0x6d:
        return 0xe2;
    case 0x6e:
        return 0xee;
    case 0x6f:
        return 0x10a;
    case 0x70:
        return 0xcb;
    case 0x71:
        return 0xb9;
    case 0x72:
        return 0xb4;
    case 0x73:
        return 0xb7;
    case 0x74:
        return 0x122;
    case 0x75:
        return 0x127;
    case 0x76:
        return 0xe5;
    case 0x77:
        return 0xe6;
    case 0x78:
        return 0xec;
    case 0x79:
        return 0xbb;
    case 0x7a:
        return 0xf7;
    case 0x7b:
        return 0xf4;
    case 0x7c:
        return 0xc8;
    case 0x7d:
        return 0xb8;
    case 0x7e:
        return 0xa5;
    case 0x7f:
        return 0xbc;
    case 0x80:
        return 0xed;
    case 0x81:
        return 0xc0;
    case 0x82:
        return 0xfd;
    case 0x83:
        return 0xfc;
    case 0x84:
        return 0xce;
    case 0x85:
        return 0xcc;
    case 0x86:
        return 0xcd;
    case 0x87:
        return 0xe1;
    case 0x89:
        return 0xfe;
    case 0x8a:
        return 0xda;
    case 0x8b:
        return 0xdb;
    case 0x8c:
        return 0xdc;
    case 0x8d:
        return 0xdf;
    case 0x8e:
        return 0xe4;
    case 0x8f:
        return 0xde;
    case 0x90:
        return 0xd7;
    case 0x91:
        return 0xdd;
    case 0x92:
        return 0xe0;
    case 0x93:
        return 0x117;
    case 0x94:
        return 0x11e;
    case 0x95:
        return 0x11f;
    case 0x96:
        return 0x121;
    case 0x97:
        return 0x11d;
    case 0x98:
        return 0xf2;
    case 0x99:
        return 0xc4;
    case 0x9a:
        return 0x100;
    case 0x9b:
        return 0xbd;
    case 0x9c:
        return 0xd6;
    case 0x9d:
        return 0xb3;
    case 0x9e:
        return 0xb5;
    case 0x9f:
        return 0xd5;
    case 0xa0:
        return 0xcf;
    case 0xa1:
        return 0xa6;
    case 0xa2:
        return 0x114;
    case 0xa3:
        return 0x10f;
    case 0xa4:
        return 0x10c;
    case 0xa5:
        return 0x10d;
    case 0xa6:
        return 0x111;
    case 0xa7:
        return 0x110;
    case 0xa8:
        return 0x10e;
    case 0xa9:
        return 0x113;
    case 0xaa:
        return 0x112;
    case 0xab:
        return 0xa4;
    case 0xac:
        return 0xa7;
    case 0xae:
        return 0x102;
    case 0xaf:
        return 0xa8;
    case 0xb0:
        return 0xc2;
    case 0xb1:
        return 0xc3;
    case 0xb2:
        return 0xc1;
    case 0xb4:
        return 0xd9;
    case 0xb5:
        return 0x99;
    case 0xb6:
        return 0xfb;
    case 0xb7:
        return 0xef;
    case 0xb8:
        return 0xf0;
    case 0xb9:
        return 0xa3;
    case 0xba:
        return 0xa9;
    case 0xbb:
        return 0x115;
    case 0xbc:
        return 0x120;
    case 0xbd:
        return 0x129;
    case 0xbe:
        return 0x12a;
    case 0xbf:
        return 0x12b;
    case 0xc0:
        return 0x125;
    case 0xc1:
        return 0x123;
    case 0xc7:
        return 0x39;
    case 0xc8:
        return 0x3a;
    case 0xc9:
        return 0x3b;
    case 0xca:
        return 0x3c;
    case 0xcb:
        return 0x3d;
    case 0xcc:
        return 0x3e;
    case 0xcd:
        return 0x3f;
    case 0xce:
        return 0x40;
    case 0xcf:
        return 0x41;
    case 0xd0:
        return 0x42;
    case 0xd1:
        return 0x43;
    case 0xd2:
        return 0x44;
    case 0xd3:
        return 0x45;
    case 0xd4:
        return 0x46;
    case 0xd5:
        return 0x47;
    case 0xd6:
        return 0x49;
    case 0xd7:
        return 0x4c;
    case 0xd8:
        return 0x4a;
    case 0xd9:
        return 0x4b;
    case 0xda:
        return 0x48;
    case 0xdb:
        return 0x4d;
    case 0xdc:
        return 0x4e;
    case 0xdd:
        return 0x4f;
    case 0xde:
        return 0x50;
    case 0xdf:
        return 0x51;
    case 0xe0:
        return 0x52;
    case 0xe1:
        return 0x54;
    case 0xe2:
        return 0x53;
    case 0xe3:
        return 0x57;
    case 0xe4:
        return 0x58;
    case 0xe5:
        return 0x59;
    case 0xe6:
        return 0x5a;
    case 0xe7:
        return 0x5b;
    case 0xe8:
        return 0x5c;
    case 0xe9:
        return 0x5d;
    case 0xea:
        return 0x5e;
    case 0xeb:
        return 0x5f;
    case 0xec:
        return 0x60;
    case 0xed:
        return 0x61;
    case 0xee:
        return 0x62;
    case 0xef:
        return 0x63;
    case 0xf0:
        return 0x64;
    case 0xf1:
        return 0x65;
    case 0xf2:
        return 0x12c;
    case 0xf3:
        return 0x130;
    case 0xf4:
        return 0x12d;
    case 0xf5:
        return 0x12e;
    case 0xf6:
        return 0x12f;
    case 0xf7:
        return 0x66;
    case 0xf8:
        return 0x67;
    case 0xf9:
        return 0x68;
    case 0xfa:
        return 0x69;
    case 0xfb:
        return 0x6a;
    case 0xfc:
        return 0x80;
    case 0xfd:
        return 0x81;
    case 0xfe:
        return 0x82;
    case 0xff:
        return 0x86;
    case 0x100:
        return 0x87;
    case 0x101:
        return 0x88;
    case 0x102:
        return 0x83;
    case 0x103:
        return 0x84;
    case 0x104:
        return 0x85;
    case 0x105:
        return 0x8c;
    case 0x106:
        return 0x8d;
    case 0x107:
        return 0x89;
    case 0x108:
        return 0x8a;
    case 0x109:
        return 0x8f;
    case 0x10a:
        return 0x8e;
    case 0x10b:
        return 0x8b;
    case 0x10c:
        return 0x91;
    case 0x10d:
        return 0x90;
    case 0x10e:
        return 0xf1;
    case 0x10f:
        return 0x7e;
    case 0x110:
        return 0x7f;
    case 0x125:
        return 0x17f;
    case 0x126:
        return 0x180;
    case 0x127:
        return 0x181;
    case 0x128:
        return 0x190;
    case 0x12a:
        return 0x182;
    case 0x12b:
        return 0x183;
    case 0x12c:
        return 0x184;
    case 0x12d:
        return 0x185;
    case 0x12e:
        return 0x1a9;
    case 0x139:
        return 0x1b5;
    case 0x13a:
        return 0x1b6;
    case 0x13b:
        return 0x1b4;
    case 0x13c:
        return 0x1b2;
    case 0x13d:
        return 0x1b1;
    case 0x13e:
        return 0x1b3;
    case 0x13f:
        return 0xf8;
    case 0x140:
        return 0xf9;
    case 0x141:
        return 0xfa;
    case 0x148:
        return 0xf3;
    case 0x149:
        return 0xc5;
    case 0x14a:
        return 0x124;
    case 0x14b:
        return 0xe9;
    case 0x14c:
        return 0x94;
    case 0x14d:
        return 0x92;
    case 0x14e:
        return 0xaa;
    case 0x14f:
        return 0xad;
    case 0x150:
        return 0x97;
    case 0x151:
        return 0x98;
    case 0x152:
        return 0xac;
    case 0x153:
        return 0xaf;
    case 0x154:
        return 0xba;
    case 0x155:
        return 0xb0;
    case 0x156:
        return 0xb2;
    case 0x157:
        return 0xab;
    case 0x158:
        return 0xae;
    case 0x159:
        return 0x118;
    case 0x15a:
        return 0x119;
    case 0x15b:
        return 0x11a;
    case 0x15c:
        return 0x11b;
    case 0x15d:
        return 0x11c;
    case 0x15e:
        return 0x95;
    case 0x15f:
        return 0x93;
    case 0x160:
        return 0xa2;
    case 0x161:
        return 0x96;
    case 0x162:
        return 0xca;
    case 0x163:
        return 0xd3;
    case 0x164:
        return 0xb1;
    case 0x165:
        return 0x126;
    case 0x166:
        return 0x78;
    case 0x167:
        return 0x79;
    case 0x168:
        return 0x7a;
    case 0x169:
        return 0x7b;
    case 0x16a:
        return 0x7c;
    case 0x16b:
        return 0x7d;
    case 0x16c:
        return 0x72;
    case 0x16d:
        return 0x73;
    case 0x16e:
        return 0x74;
    case 0x16f:
        return 0x75;
    case 0x170:
        return 0x76;
    case 0x171:
        return 0x77;
    case 0x172:
        return 0x6b;
    case 0x173:
        return 0x6c;
    case 0x174:
        return 0x6d;
    case 0x175:
        return 0x71;
    case 0x176:
        return 0x6e;
    case 0x177:
        return 0x6f;
    case 0x178:
        return 0x70;
    case 0x179:
        return 0xa1;
    case 0x17a:
        return 0xc6;
    case 0x17b:
        return 0x9f;
    case 0x17c:
        return 0x9d;
    case 0x17d:
        return 0x9e;
    case 0x17e:
        return 0x9c;
    case 0x17f:
        return 0xb6;
    case 0x180:
        return 0x9b;
    case 0x181:
        return 0xa0;
    case 0x182:
        return 0x14c;
    case 0x183:
        return 0x14d;
    case 0x184:
        return 0x14e;
    case 0x185:
        return 0x14f;
    case 0x186:
        return 0x13f;
    case 0x187:
        return 0x159;
    case 0x188:
        return 0x1aa;
    case 0x189:
        return 0x154;
    case 0x18a:
        return 0x156;
    case 0x18b:
        return 0x155;
    case 0x18d:
        return 0x167;
    case 0x18e:
        return 0x168;
    case 0x18f:
        return 0x169;
    case 0x190:
        return 0x1ac;
    case 0x191:
        return 0x1ab;
    case 0x192:
        return 0x1ad;
    case 0x193:
        return 0x1ae;
    case 0x194:
        return 0x1af;
    case 0x195:
        return 0x1b0;
    case 0x129:
        switch (variant) {
        case 1:
            return 0x195;
        case 0:
            return 0x196;
        }
        break;
    case 0x136:
        switch (variant) {
        case 1:
            return 0x197;
        case 0:
            return 0x198;
        }
        break;
    case 0x132:
        switch (variant) {
        case 1:
            return 0x18e;
        case 0:
            return 0x18f;
        }
        break;
    case 0x130:
        switch (variant) {
        case 0:
            return 0x18c;
        case 1:
            return 0x186;
        case 2:
            return 0x187;
        case 3:
            return 0x188;
        }
        break;
    case 0x131:
        switch (variant) {
        case 0:
            return 0x18d;
        case 1:
            return 0x189;
        case 2:
            return 0x18a;
        case 3:
            return 0x18b;
        }
        break;
    case 0x133:
        switch (variant) {
        case 0:
            return 0x194;
        case 1:
            return 0x191;
        case 2:
            return 0x192;
        case 3:
            return 0x193;
        }
        break;
    case 0x134:
        switch (variant) {
        case 0:
            return 0x19c;
        case 1:
            return 0x199;
        case 2:
            return 0x19a;
        case 3:
            return 0x19b;
        }
        break;
    case 0x135:
        switch (variant) {
        case 0:
            return 0x1a0;
        case 1:
            return 0x19d;
        case 2:
            return 0x19e;
        case 3:
            return 0x19f;
        }
        break;
    case 0x137:
        switch (variant) {
        case 0:
            return 0x1a4;
        case 1:
            return 0x1a1;
        case 2:
            return 0x1a2;
        case 3:
            return 0x1a3;
        }
        break;
    case 0x138:
        switch (variant) {
        case 0:
            return 0x1a8;
        case 1:
            return 0x1a5;
        case 2:
            return 0x1a6;
        case 3:
            return 0x1a7;
        }
        break;
    case 0x12f:
        switch (variant) {
        case 0:
            return 0x178;
        case 1:
            return 0x179;
        case 2:
            return 0x17a;
        case 3:
            return 0x17b;
        case 4:
            return 0x17c;
        case 5:
            return 0x17d;
        case 6:
            return 0x17e;
        }
        break;
    }
    return -1;
}

extern "C" {

/* Sets the name placeholders 0..2 that item message `msg` needs (level, counters, farm name). */
// 0x020aaad8
void Item_SetMsgArgs(int msg, int variant) {
    TextSlot_Reset(0);
    TextSlot_Reset(1);
    TextSlot_Reset(2);
    switch (msg) {
    case 0x39:
    case 0x3a:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x3f:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x49:
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x5a:
    case 0x5b:
    case 0x5c:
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
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7a:
    case 0x7b:
    case 0x7c:
    case 0x7d:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x12c:
    case 0x12d:
    case 0x12e:
    case 0x12f:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
    case 0x134:
    case 0x135:
    case 0x136:
        if (variant > 0) {
            MsgArgBuf buf(0x1e);
            sprintf(buf.data, "Lv %d", variant + 1);
            TextSlot_Set(0, buf.data);
            buf.Destroy();
        }
        break;
    case 0x1aa: {
        MsgArgBuf buf(0x1e);
        Num_ToDec(buf.Arr(), Basket_CountItems());
        TextSlot_Set(0, buf.data);
        buf.Destroy();
        break;
    }
    case 0x4:
    case 0xa:
    case 0x10:
    case 0x16:
    case 0x1c:
    {
        MsgArgBuf buf(0x1e);
        Num_ToDec(buf.Arr(), Pedometer_GetUnk2());
        TextSlot_Set(0, buf.data);
        buf.Destroy();
        break;
    }
    case 0x28:
    case 0x2e:
    {
        MsgArgBuf buf(0x1e);
        Num_ToDec(buf.Arr(), Pedometer_GetUnk3());
        TextSlot_Set(0, buf.data);
        buf.Destroy();
        break;
    }
    case 0x1ad:
    case 0x1ae:
    case 0x1af:
    case 0x1b0: {
        MsgArgBuf buf(0x1e);
        TextSlot_Set(0, EntityName_Get(Entity_GetNameSlot(Player_GetCarriedEntity())));
        buf.Destroy();
        break;
    }
    }
}

}  // extern "C"

/* Item name into buf (at most 0x5C bytes); FALSE for an item without a name. */
// 0x020ab0e0
BOOL Item_GetName(const Item *item, char *buf) {
    int msg = Item_ToMsgIndex(item->id, item->variant);
    if (msg == -1) {
        return FALSE;
    }
    g_ItemMsgArchive->GetText(msg, 0x5c, buf);
    Item_SetMsgArgs(msg, item->variant);
    return TRUE;
}

extern "C" {

/* Gift reaction of entity to the item (script native 0x80). */
// 0x020ab144
int Item_GetGiftReaction(const Item *item, int entity) {
    return GetGiftReaction(entity, item->id, item->variant);
}

// 0x020ab160
int Item_GetStaminaById(int item) {
    if (Dish_GetRecipe(item) != -1) {
        return Dish_GetRecordedStamina(item);
    }
    return s_ItemTable[item].stamina;
}

// 0x020ab19c
int Item_GetFatigueById(int item) {
    if (Dish_GetRecipe(item) != -1) {
        return Dish_GetRecordedFatigue(item);
    }
    return s_ItemTable[item].fatigue;
}

// 0x020ab1d8
int Item_GetKindById(int item) {
    return s_ItemTable[item].flagA;
}

}  // extern "C"
