// mwcc: 2.0/base
// Based on zeldaret/st libs/c/src/math_api.c

#define __HI(x) (((int *) &x)[1])
#define __LO(x) (((int *) &x)[0])

// 0x02143ea8
unsigned int __msl_generic_count_bits64(unsigned long long x) {
    x -= (x >> 1) & 0x5555555555555555ULL;
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
    x += x >> 8;
    x += x >> 16;
    x += x >> 32;
    return (unsigned int) x & 0xFF;
}

// 0x02143f3c
int __signbitd(double x) {
    return __HI(x) & 0x80000000;
}

// 0x02143f50
int __fpclassifyd(double x) {
    switch (__HI(x) & 0x7FF00000) {
        case 0x7FF00000:
            if ((__HI(x) & 0x000FFFFF) || (__LO(x) & 0xFFFFFFFF)) {
                return 1;
            } else {
                return 2;
            }
            break;
        case 0:
            if ((__HI(x) & 0x000FFFFF) || (__LO(x) & 0xFFFFFFFF)) {
                return 5;
            } else {
                return 3;
            }
            break;
    }

    return 4;
}
