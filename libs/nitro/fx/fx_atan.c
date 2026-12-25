// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/types.h"
#include "nitro/fx.h"

extern const fx16 FX_AtanTable_[];  // .rodata, 129 entries

// 0x02135d48
u16 FX_Atan2(fx32 x, fx32 y){
    u32 positive, bias, denominator, numerator;
    if (x > 0)
    {
        if (y > 0)
        {
            if (y > x)
            {
                numerator = (u32)x;
                denominator = (u32)y;
                bias = 0;
                positive = TRUE;
            }
            else if (y < x)
            {
                numerator = (u32)y;
                denominator = (u32)x;
                bias = 0x4000;
                positive = FALSE;
            }
            else
            {
                return 0x2000;
            }
        }
        else if (y < 0)
        {
            y = -y;
            if (y < x)
            {
                numerator = (u32)y;
                denominator = (u32)x;
                bias = 0x4000;
                positive = TRUE;
            }
            else if (y > x)
            {
                numerator = (u32)x;
                denominator = (u32)y;
                bias = 0x8000;
                positive = FALSE;
            }
            else
            {
                return 0x6000;
            }
        }
        else
        {
            return 0x4000;
        }
    }
    else if (x < 0)
    {
        x = -x;
        if (y < 0)
        {
            y = -y;
            if (y > x)
            {
                numerator = (u32)x;
                denominator = (u32)y;
                bias = (u32)(-0x8000);
                positive = TRUE;
            }
            else if (y < x)
            {
                numerator = (u32)y;
                denominator = (u32)x;
                bias = (u32)(-0x4000);
                positive = FALSE;
            }
            else
            {
                return 0xA000;
            }
        }
        else if (y > 0)
        {
            if (y < x)
            {
                numerator = (u32)y;
                denominator = (u32)x;
                bias = (u32)(-0x4000);
                positive = TRUE;
            }
            else if (y > x)
            {
                numerator = (u32)x;
                denominator = (u32)y;
                bias = 0x0;
                positive = FALSE;
            }
            else
            {
                return 0xE000;
            }
        }
        else
        {
            return 0xC000;
        }
    }
    else
    {
        if (y >= 0)
            return 0x0;
        else
            return 0x8000;
    }
    if (denominator == 0x0)
        return 0x0;
    if (positive)
        return (u16)(bias + FX_AtanTable_[FX_Div((fx32)numerator, (fx32)denominator) >> 5]);
    else
        return (u16)(bias - FX_AtanTable_[FX_Div((fx32)numerator, (fx32)denominator) >> 5]);
}

/* .rodata of the TU, defined after the functions (an initialiser seen before a use is folded). */
const fx16 FX_AtanTable_[] = {
    0, 0x51, 0xa3, 0xf4, 0x146, 0x197, 0x1e9, 0x23a, 0x28b, 0x2dc, 0x32d, 0x37e,
    0x3cf, 0x420, 0x470, 0x4c1, 0x511, 0x561, 0x5b1, 0x601, 0x651, 0x6a0, 0x6ef, 0x73e,
    0x78d, 0x7dc, 0x82a, 0x878, 0x8c6, 0x914, 0x961, 0x9ae, 0x9fb, 0xa48, 0xa94, 0xae0,
    0xb2c, 0xb77, 0xbc2, 0xc0d, 0xc57, 0xca1, 0xceb, 0xd34, 0xd7d, 0xdc6, 0xe0f, 0xe56,
    0xe9e, 0xee5, 0xf2c, 0xf73, 0xfb9, 0xfff, 0x1044, 0x1089, 0x10ce, 0x1112, 0x1156, 0x1199,
    0x11dc, 0x121f, 0x1261, 0x12a3, 0x12e4, 0x1325, 0x1366, 0x13a6, 0x13e6, 0x1425, 0x1464, 0x14a2,
    0x14e0, 0x151e, 0x155b, 0x1598, 0x15d5, 0x1611, 0x164c, 0x1688, 0x16c2, 0x16fd, 0x1737, 0x1770,
    0x17aa, 0x17e2, 0x181b, 0x1853, 0x188a, 0x18c1, 0x18f8, 0x192e, 0x1964, 0x199a, 0x19cf, 0x1a04,
    0x1a38, 0x1a6c, 0x1a9f, 0x1ad3, 0x1b05, 0x1b38, 0x1b6a, 0x1b9c, 0x1bcd, 0x1bfe, 0x1c2e, 0x1c5e,
    0x1c8e, 0x1cbe, 0x1ced, 0x1d1b, 0x1d4a, 0x1d78, 0x1da5, 0x1dd3, 0x1dff, 0x1e2c, 0x1e58, 0x1e84,
    0x1eb0, 0x1edb, 0x1f06, 0x1f30, 0x1f5a, 0x1f84, 0x1fae, 0x1fd7, 0x2000,
};
