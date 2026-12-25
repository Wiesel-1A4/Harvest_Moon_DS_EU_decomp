#include "game/GameClock.h"

extern "C" {

extern u8 s_GiftReactions[];             // tbl_GiftReactions: u8[290][138], [row * 138 + col]
int Marriage_GetCandidateIndex(int entity);         // Bachelorette_Index (-1 if not a bachelorette)
BOOL Child_Exists(void);              // Kate/Hugh grown up (any of event flags 0x253..0x25B)
int Child_GetStage(void);               // child growth stage 0..2

}  // extern "C"

/* Gift table row of an item (also the shipping/collection order); -1 if it can't be given. */
// 0x020ab220
int Item_ToGiftRow(int item, int) {
    switch (item) {
    case 0xe3:  // Turnip
        return 0;
    case 0xe4:  // Potato
        return 1;
    case 0xe5:  // Cucumber
        return 2;
    case 0xe6:  // Strawberry
        return 3;
    case 0xe7:  // Cabbage
        return 4;
    case 0xe8:  // Tomato
        return 5;
    case 0xe9:  // Corn
        return 6;
    case 0xea:  // Onion
        return 7;
    case 0xeb:  // Pumpkin
        return 8;
    case 0xec:  // Pineapple
        return 9;
    case 0xed:  // Eggplant
        return 10;
    case 0xee:  // Carrot
        return 11;
    case 0xef:  // Yam
        return 12;
    case 0xf0:  // Spinach
        return 13;
    case 0xf1:  // Bell Pepper
        return 14;
    case 0xf7:  // Peach
        return 15;
    case 0xf8:  // Banana
        return 16;
    case 0xf9:  // Orange
        return 17;
    case 0xfa:  // Apple
        return 18;
    case 0xfb:  // Grape
        return 19;
    case 0x172:  // Chicken Egg S
        return 20;
    case 0x173:  // Chicken Egg M
        return 21;
    case 0x174:  // Chicken Egg L
        return 22;
    case 0x176:  // Duck Egg S
        return 23;
    case 0x177:  // Duck Egg M
        return 24;
    case 0x178:  // Duck Egg L
        return 25;
    case 0x175:  // Spa-Boiled Egg
        return 26;
    case 0x16c:  // Mayonnaise S
        return 27;
    case 0x16d:  // Mayonnaise M
        return 28;
    case 0x16e:  // Mayonnaise L
        return 29;
    case 0x16f:  // Milk S
        return 30;
    case 0x170:  // Milk M
        return 31;
    case 0x171:  // Milk L
        return 32;
    case 0x166:  // Cheese S
        return 33;
    case 0x167:  // Cheese M
        return 34;
    case 0x168:  // Cheese L
        return 35;
    case 0x169:  // Yogurt S
        return 36;
    case 0x16a:  // Yogurt M
        return 37;
    case 0x16b:  // Yogurt L
        return 38;
    case 0x10f:  // Bamboo Shoot
        return 39;
    case 0x110:  // Wild Grape
        return 40;
    case 0xfc:  // Shiitake S
        return 41;
    case 0xfd:  // Shiitake M
        return 42;
    case 0xfe:  // Shiitake L
        return 43;
    case 0x102:  // Toadstool S
        return 44;
    case 0x103:  // Toadstool M
        return 45;
    case 0x104:  // Toadstool L
        return 46;
    case 0xff:  // Matsutake S
        return 47;
    case 0x100:  // Matsutake M
        return 48;
    case 0x101:  // Matsutake L
        return 49;
    case 0x107:  // Blue Grass
        return 50;
    case 0x108:  // Green Grass
        return 51;
    case 0x10b:  // Red Grass
        return 52;
    case 0x105:  // Yellow Grass
        return 53;
    case 0x106:  // Orange Grass
        return 54;
    case 0x10a:  // Purple Grass
        return 55;
    case 0x109:  // Indigo Grass
        return 56;
    case 0x10d:  // Black Grass
        return 57;
    case 0x10c:  // White Grass
        return 58;
    case 0x14d:  // Bodigizer
        return 59;
    case 0x15f:  // Bodigizer XL
        return 60;
    case 0x14c:  // Turbojolt
        return 61;
    case 0x15e:  // Turbojolt XL
        return 62;
    case 0x161:  // Wine
        return 63;
    case 0x150:  // Grape Juice
        return 64;
    case 0xb5:  // Rice Ball
        return 65;
    case 0x5c:  // Bread
        return 66;
    case 0x180:  // Oil
        return 67;
    case 0x17e:  // Flour
        return 68;
    case 0x17c:  // Curry Powder
        return 69;
    case 0x17d:  // Dumpling Mix
        return 70;
    case 0x17b:  // Chocolate
        return 71;
    case 0x181:  // Relax Tea Leaves
        return 72;
    case 0x179:  // Buckwheat Flour
        return 73;
    case 0x160:  // Wild Grape Wine
        return 74;
    case 0xb9:  // Salad
        return 75;
    case 0xab:  // Curry Rice
        return 76;
    case 0x7e:  // Stew
        return 77;
    case 0xa1:  // Stir Fry
        return 78;
    case 0xac:  // Fried Rice
        return 79;
    case 0xaf:  // Savory Pancake
        return 80;
    case 0xba:  // Sandwich
        return 81;
    case 0x14e:  // Fruit Juice
        return 82;
    case 0x157:  // Vegetable Juice
        return 83;
    case 0x152:  // Mix Juice
        return 84;
    case 0x14f:  // Fruit Latte
        return 85;
    case 0x158:  // Vegetable Latte
        return 86;
    case 0x153:  // Mix Latte
        return 87;
    case 0x155:  // Strawberry Milk
        return 88;
    case 0x164:  // Strawberry Jam
        return 89;
    case 0x156:  // Tomato Juice
        return 90;
    case 0x9d:  // Pickled Turnip
        return 91;
    case 0x72:  // French Fries
        return 92;
    case 0x9e:  // Pickled Cucumber
        return 93;
    case 0x17f:  // Ketchup
        return 94;
    case 0x73:  // Popcorn
        return 95;
    case 0x7d:  // Corn Flakes
        return 96;
    case 0x71:  // Baked Corn
        return 97;
    case 0x154:  // Pineapple Juice
        return 98;
    case 0x79:  // Pumpkin Pudding
        return 99;
    case 0x7f:  // Pumpkin Stew
        return 100;
    case 0x9b:  // Happy Eggplant
        return 101;
    case 0x6b:  // Sweet Potatoes
        return 102;
    case 0x6a:  // Baked Yam
        return 103;
    case 0x81:  // Boiled Spinach
        return 104;
    case 0xb2:  // Scrambled Eggs
        return 105;
    case 0xb0:  // Omelet
        return 106;
    case 0xb1:  // Omelet Rice
        return 107;
    case 0x99:  // Boiled Egg
        return 108;
    case 0x149:  // Hot Milk
        return 109;
    case 0x17a:  // Butter
        return 110;
    case 0x65:  // Cheese Cake
        return 111;
    case 0x7c:  // Cheese Fondue
        return 112;
    case 0x63:  // Apple Pie
        return 113;
    case 0x162:  // Apple Jam
        return 114;
    case 0x70:  // Apple Souffle
        return 115;
    case 0x85:  // Mushroom Rice
        return 116;
    case 0x86:  // Bamboo Rice
        return 117;
    case 0x84:  // Matsutake Rice
        return 118;
    case 0xa0:  // Sushi
        return 119;
    case 0x62:  // Jam Bun
        return 120;
    case 0x5d:  // Dinner Roll
        return 121;
    case 0x61:  // Raisin Bread
        return 122;
    case 0x163:  // Grape Jam
        return 123;
    case 0x5e:  // Curry Bread
        return 124;
    case 0x9f:  // Sashimi
        return 125;
    case 0x9c:  // Grilled Fish
        return 126;
    case 0x90:  // Chirashi Sushi
        return 127;
    case 0xb4:  // Pizza
        return 128;
    case 0x8a:  // Noodles
        return 129;
    case 0x8b:  // Curry Noodles
        return 130;
    case 0x8c:  // Tempura Noodles
        return 131;
    case 0x91:  // Fried Thick Noodles
        return 132;
    case 0x8f:  // Buckwheat Noodles
        return 133;
    case 0x8d:  // Tempura B. Noodles
        return 134;
    case 0x92:  // Fried Noodles
        return 135;
    case 0x87:  // Buckwheat Chips
        return 136;
    case 0x6d:  // Cookies
        return 137;
    case 0x6c:  // Chocolate Cookies
        return 138;
    case 0x8e:  // Tempura
        return 139;
    case 0x77:  // Ice Cream
        return 140;
    case 0x64:  // Cake
        return 141;
    case 0x66:  // Chocolate Cake
        return 142;
    case 0x14b:  // Relax Tea
        return 143;
    case 0x5f:  // Toast
        return 144;
    case 0x60:  // French Toast
        return 145;
    case 0x78:  // Pudding
        return 146;
    case 0x80:  // Mountain Stew
        return 147;
    case 0x6e:  // Moon Dumplings
        return 148;
    case 0xb7:  // Rice Cake
        return 149;
    case 0xb8:  // Roasted Rice Cake
        return 150;
    case 0x10e:  // Elli Leaves
        return 151;
    case 0x98:  // Failed Dish
        return 152;
    case 0x148:  // Failed Dish
        return 153;
    case 0x7b:  // Failed Dish
        return 154;
    case 0x68:  // Failed Dish
        return 155;
    case 0x5b:  // Failed Dish
        return 156;
    case 0x7a:  // Failed Dish
        return 157;
    case 0x13f:  // Fish S
        return 158;
    case 0x140:  // Fish M
        return 159;
    case 0x141:  // Fish L
        return 160;
    case 0xb6:  // Toasted Rice Ball
        return 161;
    case 0x83:  // Tempura Rice
        return 162;
    case 0x82:  // Egg Over Rice
        return 163;
    case 0x89:  // Rice Soup
        return 164;
    case 0x67:  // Pancake
        return 165;
    case 0x9a:  // Fish Sticks
        return 166;
    case 0x69:  // Candied Potato
        return 167;
    case 0xae:  // Croquette(s)
        return 168;
    case 0x56:  // Steamed Bun
        return 169;
    case 0x52:  // Cheese Steamed Bun
        return 170;
    case 0x59:  // Shaomai
        return 171;
    case 0x51:  // Steamed Egg
        return 172;
    case 0x54:  // Curry Bun
        return 173;
    case 0x55:  // Sponge Cake
        return 174;
    case 0x57:  // Steamed Cake
        return 175;
    case 0x6f:  // Green Dumplings
        return 176;
    case 0x53:  // Bamboo Dumplings
        return 177;
    case 0xa4:  // Blue Curry
        return 178;
    case 0xa5:  // Green Curry
        return 179;
    case 0xa8:  // Red Curry
        return 180;
    case 0xa3:  // Orange Curry
        return 181;
    case 0xa7:  // Purple Curry
        return 182;
    case 0xa6:  // Indigo Curry
        return 183;
    case 0xaa:  // Black Curry
        return 184;
    case 0xa9:  // White Curry
        return 185;
    case 0xa2:  // Yellow Curry
        return 186;
    case 0xbb:  // Pot Sticker
        return 187;
    case 0x58:  // Steamed Dumplings
        return 188;
    case 0x93:  // Dumplings
        return 189;
    case 0x15a:  // Peach Juice
        return 190;
    case 0x15b:  // Banana Juice
        return 191;
    case 0x15c:  // Orange Juice
        return 192;
    case 0x15d:  // Apple Juice
        return 193;
    case 0x97:  // Risotto
        return 194;
    case 0x94:  // Doria
        return 195;
    case 0x95:  // Gratin
        return 196;
    case 0xbc:  // Dry Curry
        return 197;
    case 0x96:  // Porridge
        return 198;
    case 0x74:  // Doughnut
        return 199;
    case 0xc1:  // Fruit Sandwich
        return 200;
    case 0x14a:  // Hot Chocolate
        return 201;
    case 0xc0:  // Fish Stew
        return 202;
    case 0x165:  // Marmalade
        return 203;
    case 0x75:  // Buckwheat Ball
        return 204;
    case 0x5a:  // Chinese Bun
        return 205;
    case 0xbd:  // Rainbow Curry
        return 206;
    case 0xbe:  // Ultimate Curry
        return 207;
    case 0xbf:  // Finest Curry
        return 208;
    case 0xf2:  // Moondrop Flower
        return 209;
    case 0xf4:  // Pinkcat Flower
        return 210;
    case 0xf5:  // Blue Magic Red Flower
        return 211;
    case 0xf6:  // Red Magic Red Flower
        return 212;
    case 0xf3:  // Toyflower
        return 213;
    case 0x2e:  // Wool S
        return 214;
    case 0x2f:  // Wool M
        return 215;
    case 0x30:  // Wool L
        return 216;
    case 0x2b:  // Yarn S
        return 217;
    case 0x2c:  // Yarn M
        return 218;
    case 0x2d:  // Yarn L
        return 219;
    case 0x16:  // Junk Ore
        return 220;
    case 0x34:  // Copper
        return 221;
    case 0x35:  // Silver
        return 222;
    case 0x36:  // Gold
        return 223;
    case 0x39:  // Mystrile
        return 224;
    case 0x3a:  // Orichalc
        return 225;
    case 0x3d:  // Adamantite
        return 226;
    case 0x3e:  // Moon Stone
        return 227;
    case 0x186:  // Sand Rose
        return 228;
    case 0x47:  // Pink Diamond
        return 229;
    case 0x3f:  // Alexandrite
    case 0x40:  // Alexandrite
        return 230;
    case 0x3c:  // Mythic Stone
        return 231;
    case 0x45:  // Diamond
        return 232;
    case 0x42:  // Emerald
        return 233;
    case 0x43:  // Ruby
        return 234;
    case 0x44:  // Topaz
        return 235;
    case 0x46:  // Peridot
        return 236;
    case 0x38:  // Fluorite
        return 237;
    case 0x37:  // Agate
        return 238;
    case 0x41:  // Amethyst
        return 239;
    case 0x182:  // The Spring Sun
        return 240;
    case 0x183:  // The Summer Sun
        return 241;
    case 0x184:  // The Fall Sun
        return 242;
    case 0x185:  // The Winter Sun
        return 243;
    case 0x48:  // Bracelet
        return 244;
    case 0x4d:  // Choker
        return 245;
    case 0x4b:  // Earrings
        return 246;
    case 0x49:  // Brooch
        return 247;
    case 0x189:  // Weed
        return 248;
    case 0x18b:  // Stone
        return 249;
    case 0x18a:  // Branch
        return 250;
    case 0x19:  // Lithograph
        return 251;
    case 0x14:  // Bottle
        return 252;
    case 0x187:  // Ball
        return 253;
    case 0x3b:  // Pirate Treasure
        return 254;
    case 0x17:  // Fossil of Fish
        return 255;
    case 0x15:  // Empty Can
        return 256;
    case 0x13:  // Boot
        return 257;
    case 0x11:  // Fish Bones
        return 258;
    case 0x4e:  // Perfume
        return 259;
    case 0x1a:  // Witch Princess's Gift
        return 260;
    case 0x18:  // Title Bonus
        return 261;
    case 0x4a:  // Dress
        return 262;
    case 0x4c:  // Facial Pack
        return 263;
    case 0x4f:  // Skin Lotion
        return 264;
    case 0x50:  // Sun Block
        return 265;
    case 0x18d:  // Lumber
        return 266;
    case 0x18e:  // Material Stone
        return 267;
    case 0x18f:  // Gold Lumber
        return 268;
    case 0xf:  // Fodder
        return 269;
    case 0x1c:  // Bird Feed
        return 270;
    case 0x10:  // H. Goddess's Gift
        return 271;
    case 0x1f:  // 10,000G Ticket
        return 272;
    case 0x20:  // 1,000,000G Ticket
        return 273;
    case 0x24:  // Blue Wonderful
        return 274;
    case 0x25:  // Green Wonderful
        return 275;
    case 0x28:  // Red Wonderful
        return 276;
    case 0x22:  // Yellow Wonderful
        return 277;
    case 0x23:  // Orange Wonderful
        return 278;
    case 0x27:  // Purple Wonderful
        return 279;
    case 0x26:  // Indigo Wonderful
        return 280;
    case 0x2a:  // Black Wonderful
        return 281;
    case 0x29:  // White Wonderful
        return 282;
    case 0x188:  // Basket
        return 283;
    case 0x191:  // &
        return 284;
    case 0x190:  // '
        return 285;
    case 0x192:
        return 286;
    case 0x193:
        return 287;
    case 0x194:
        return 288;
    case 0x195:
        return 289;
    }
    return -1;
}

/* Gift table column of an entity; -1 for entities without one. */
// 0x020ac16c
int Entity_ToGiftColumn(int entity) {
    switch (entity) {
    case 0x2:  // Celia
        return 0;
    case 0x3:  // Muffy
        return 1;
    case 0x4:  // Nami
        return 2;
    case 0x5:  // Romana
        return 3;
    case 0x6:  // Sebastian
        return 4;
    case 0x7:  // Lumina
        return 5;
    case 0x8:  // Wally
        return 6;
    case 0x9:  // Chris
        return 7;
    case 0xA:  // Grant
        return 8;
    case 0xB:  // Kate
        return Child_Exists() ? 10 : 9;
    case 0xC:  // Hugh
        return Child_Exists() ? 12 : 11;
    case 0xD:  // Carter
        return 13;
    case 0xE:  // Flora
        return 14;
    case 0xF:  // Vesta
        return 15;
    case 0x10:  // Marlin
        return 16;
    case 0x11:  // Ruby
        return 17;
    case 0x12:  // Rock
        return 18;
    case 0x13:  // Dr. Hardy
        return 19;
    case 0x14:  // Galen
        return 20;
    case 0x15:  // Nina
        return 21;
    case 0x16:  // Daryl
        return 22;
    case 0x17:  // Cody
        return 23;
    case 0x18:  // Gustafa
        return 24;
    case 0x19:  // Griffin
        return 25;
    case 0x1A:  // Van
        return 26;
    case 0x1B:  // Kassey
        return 27;
    case 0x1C:  // Patrick
        return 28;
    case 0x1D:  // Murrey
        return 29;
    case 0x1E:  // Takakura
        return 30;
    case 0x1F:  // Mukumuku
        return 31;
    case 0x21:  // Barney
        return 32;
    case 0x22:  // Mimi
        return 33;
    case 0x23:  // Popuri
        return 34;
    case 0x24:  // Ann
        return 35;
    case 0x25:  // Karen
        return 36;
    case 0x26:  // Elli
        return 37;
    case 0x27:  // Mary
        return 38;
    case 0x28:  // Kai
        return 39;
    case 0x29:  // Cliff
        return 40;
    case 0x2A:  // Rick
        return 41;
    case 0x2B:  // Dr. Trent
        return 42;
    case 0x2C:  // Gray
        return 43;
    case 0x2D:  // Harvest Goddess
        return 44;
    case 0x2E:  // Thomas
        return 45;
    case 0x2F:  // Gotz
        return 46;
    case 0x1:  // Child
        switch (Child_GetStage()) {
        case 1:
            return 48;
        case 2:
            return 49;
        }
        return 0x2F;
    case 0x31:  // Leia
        return 50;
    case 0x32:  // Keira
        return 51;
    case 0x33:  // Witch Princess
        return 52;
    case 0x9B:  // Cerulea
        return 53;
    case 0x9C:  // Chorori
        return 54;
    case 0x9D:  // Walter
        return 55;
    case 0x9E:  // Rainy
        return 56;
    case 0x9F:  // Joro
        return 57;
    case 0xA0:  // Patty
        return 58;
    case 0xA1:  // Misty
        return 59;
    case 0xA2:  // Roli
        return 60;
    case 0xA3:  // Maddie
        return 61;
    case 0xA4:  // Karaf
        return 62;
    case 0xA5:  // Eviran
        return 63;
    case 0xA6:  // Owen
        return 64;
    case 0x77:  // Forest
        return 65;
    case 0x78:  // Fraw
        return 66;
    case 0x79:  // Ridge
        return 67;
    case 0x7A:  // Ali
        return 68;
    case 0x7B:  // Cady
        return 69;
    case 0x7C:  // Paddy
        return 70;
    case 0x7D:  // Veggie
        return 71;
    case 0x7E:  // Kevin
        return 72;
    case 0x7F:  // Kamar
        return 73;
    case 0x80:  // Moor
        return 74;
    case 0x81:  // Vail
        return 75;
    case 0x82:  // Matthew
        return 76;
    case 0x5F:  // Oran
        return 77;
    case 0x60:  // Bran
        return 78;
    case 0x61:  // Pierre
        return 79;
    case 0x62:  // Rosh
        return 80;
    case 0x63:  // Tilus
        return 81;
    case 0x64:  // Stony
        return 82;
    case 0x65:  // Woody
        return 83;
    case 0x66:  // Decoy
        return 84;
    case 0x67:  // Alpen
        return 85;
    case 0x68:  // Rocky
        return 86;
    case 0x69:  // Valie
        return 87;
    case 0x6A:  // Fen
        return 88;
    case 0x8F:  // Violetto
        return 89;
    case 0x90:  // Nette
        return 90;
    case 0x91:  // Whitney
        return 91;
    case 0x92:  // Juna
        return 92;
    case 0x93:  // Sante
        return 93;
    case 0x94:  // Anime
        return 94;
    case 0x95:  // Powery
        return 95;
    case 0x96:  // Koto
        return 96;
    case 0x97:  // Spirity
        return 97;
    case 0x98:  // Souly
        return 98;
    case 0x99:  // Carey
        return 99;
    case 0x9A:  // Sacci
        return 100;
    case 0x6B:  // Canary
        return 101;
    case 0x6C:  // Kali
        return 102;
    case 0x6D:  // Johnny
        return 103;
    case 0x6E:  // Brushy
        return 104;
    case 0x6F:  // Mouton
        return 105;
    case 0x70:  // Boohoo
        return 106;
    case 0x71:  // Canal
        return 107;
    case 0x72:  // Meow
        return 108;
    case 0x73:  // Beta
        return 109;
    case 0x74:  // Aiylee
        return 110;
    case 0x75:  // Pompom
        return 111;
    case 0x76:  // Zoo
        return 112;
    case 0x53:  // Red Ribbon
        return 113;
    case 0x54:  // Wooly
        return 114;
    case 0x55:  // Laine
        return 115;
    case 0x56:  // Essa
        return 116;
    case 0x57:  // Betty
        return 117;
    case 0x58:  // Chamy
        return 118;
    case 0x59:  // Ole
        return 119;
    case 0x5A:  // Sue
        return 120;
    case 0x5B:  // Magic
        return 121;
    case 0x5C:  // Bali
        return 122;
    case 0x5D:  // Mick
        return 123;
    case 0x5E:  // Woohoo
        return 124;
    case 0x83:  // Blue
        return 125;
    case 0x84:  // Paige
        return 126;
    case 0x85:  // Fry
        return 127;
    case 0x86:  // Rod
        return 128;
    case 0x87:  // Gigi
        return 129;
    case 0x88:  // Pedro
        return 130;
    case 0x89:  // Tricky
        return 131;
    case 0x8A:  // Sammy
        return 132;
    case 0x8B:  // Fisher
        return 133;
    case 0x8C:  // Yacht
        return 134;
    case 0x8D:  // Riviera
        return 135;
    case 0x8E:  // Reese
        return 136;
    case 0xAE:  // Baby
        return 137;
    }
    return -1;
}

/* Reaction code: 0 favorite .. 6 worst, 7 can't be given, 0xA..0xE special (jewelry, cosmetics,
   Spring Thanksgiving cookies, Perfume, Blue Feather). */
// 0x020ac8b0
int GetGiftReaction(int entity, int item, int variant) {
    int row = Item_ToGiftRow(item, variant);
    int col = Entity_ToGiftColumn(entity);
    if (row != -1 && col != -1) {
        if (item == 0x0B) {
            return 0xE;
        }
        if (item == 0x4E) {
            return 0xC;
        }
        if (col < 0x35) {
            if (Marriage_GetCandidateIndex(entity) != -1) {
                GameClockObj clock;
                if (clock->GetFestivalToday() == 1 && (item == 0x6C || item == 0x6D)) {
                    return 0xD;
                }
            }
            if (item == 0x48 || item == 0x4D || item == 0x4B || item == 0x49) {
                return 0xA;
            }
            if (item == 0x4A || item == 0x4C || item == 0x4F || item == 0x50) {
                return 0xB;
            }
        }
        return s_GiftReactions[row * 138 + col];
    }
    return 7;
}
