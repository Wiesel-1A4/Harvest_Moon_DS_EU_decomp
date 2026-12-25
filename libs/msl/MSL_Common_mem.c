// mwcc: 2.0/base
// Based on zeldaret/st libs/c/src/mem.c

typedef unsigned int size_t;

void __fill_mem(void *dst, int val, unsigned int n);

// 0x02140b80
void *memcpy(void *dst, const void *src, size_t n) {
    const char *p = (const char *) src;
    char *q = (char *) dst;

    for (n++; --n;) {
        *q++ = *p++;
    }

    return dst;
}

// 0x02140ba0
void *memmove(void *dst, const void *src, size_t n) {
    const char *p;
    char *q;

    if ((unsigned int) src >= (unsigned int) dst) {
        for (p = (const char *) src, q = (char *) dst, n++; --n;) {
            *q++ = *p++;
        }
    } else {
        for (p = (const char *) src + n, q = (char *) dst + n, n++; --n;) {
            *--q = *--p;
        }
    }

    return dst;
}

// 0x02140bec
void *memset(void *dst, int val, size_t n) {
    __fill_mem(dst, val, n);
    return dst;
}

// 0x02140c00
void *memchr(const void *src, int val, size_t n) {
    const unsigned char *p;
    unsigned int v = (val & 0xff);

    for (p = (const unsigned char *) src, n++; --n;) {
        if (*p++ == v) {
            return (void *) (p - 1);
        }
    }

    return 0;
}
