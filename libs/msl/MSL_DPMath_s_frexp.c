// mwcc: 2.0/base
// Based on zeldaret/st libs/c/src/math/s_frexp.c

/* @(#)s_frexp.c 1.4 95/01/18 */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunSoft, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

/*
 * for non-zero x
 *	x = frexp(arg,&exp);
 * return a double fp quantity x such that 0.5 <= |x| <1.0
 * and the corresponding binary exponent "exp". That is
 *	arg = x*2^exp.
 * If arg is inf, 0.0, or NaN, then frexp(arg,&exp) returns arg
 * with *exp=0.
 */

#define __HI(x) (((int *) &x)[1])
#define __LO(x) (((int *) &x)[0])

// 0x0214320c
double frexp(double x, int *eptr) {
    int hx, ix, lx;
    hx    = __HI(x);
    ix    = 0x7FFFFFFF & hx;
    lx    = __LO(x);
    *eptr = 0;
    if (ix >= 0x7FF00000 || ((ix | lx) == 0)) {
        return x; /* 0,inf,nan */
    }
    if (ix < 0x00100000) { /* subnormal */
        x *= 1.80143985094819840000e+16; /* two54: 0x43500000, 0x00000000 */
        hx    = __HI(x);
        ix    = hx & 0x7FFFFFFF;
        *eptr = -54;
    }
    *eptr += (ix >> 20) - 1022;
    hx      = (hx & 0x800FFFFF) | 0x3FE00000;
    __HI(x) = hx;
    return x;
}
