// mwcc: 2.0/base
// Based on zeldaret/st libs/c/src/math/s_fabs.c

/* @(#)s_fabs.c 1.3 95/01/18 */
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

#define __HI(x) (((int *) &x)[1])
#define __LO(x) (((int *) &x)[0])

/*
 * fabs(x) returns the absolute value of x.
 */

// 0x021431ec
double fabs(double x) {
    __HI(x) &= 0x7FFFFFFF;
    return x;
}
