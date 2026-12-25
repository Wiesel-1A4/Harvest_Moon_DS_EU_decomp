// mwcc: 2.0/base
// Based on zeldaret/st libs/c/src/mbstring.c

typedef unsigned int size_t;
typedef unsigned short wchar_t;

typedef int (*__decode_mbyte)(wchar_t *, const char *, size_t);
typedef int (*__encode_mbyte)(char *, wchar_t);

struct _loc_ctype_cmpt {
    /* 0x00 */ __decode_mbyte decode_mb;
    /* 0x04 */ __encode_mbyte encode_wc;
};

struct __locale {
    /* 0x00 */ void *time_cmpt_ptr;
    /* 0x04 */ void *coll_cmpt_ptr;
    /* 0x08 */ struct _loc_ctype_cmpt *ctype_cmpt_ptr;
};

extern struct __locale data_021bf6c0; // _current_locale
int wctomb(char *s, wchar_t wchar);
char *strncpy(char *dest, const char *src, size_t n);


// 0x02140aa0
int __mbtowc_noconv(wchar_t *pwc, const char *s, size_t n) {
    if (s == 0) {
        return 0;
    }

    if (n == 0) {
        return -1;
    }

    if (pwc != 0) {
        *pwc = (unsigned char) *s;
    }

    if (*s == 0) {
        return 0;
    }

    return 1;
}

// 0x02140ad8
int __wctomb_noconv(char *s, wchar_t wchar) {
    if (s == 0) {
        return 0;
    }

    *s = wchar;
    return 1;
}

// 0x02140aec
int wctomb(char *s, wchar_t wchar) {
    return data_021bf6c0.ctype_cmpt_ptr->encode_wc(s, wchar);
}

// 0x02140b08
size_t wcstombs(char *s, const wchar_t *pwcs, size_t n) {
    int chars_written = 0;
    int result;
    char temp[3];
    wchar_t *source;

    if (!s || !pwcs) {
        return 0;
    }

    source = (wchar_t *) pwcs;
    while (chars_written <= n) {
        if (!*source) {
            *(s + chars_written) = '\0';
            break;
        } else {
            result = wctomb(temp, *source++);
            if ((chars_written + result) <= n) {
                strncpy(s + chars_written, temp, result);
                chars_written += result;
            } else {
                break;
            }
        }
    }

    return chars_written;
}

/* .data of the TU [DP2]: the MSL C locale (_loc_ctyp_C, _loc_coll_C, _loc_tim_C, char_coll_tableC,
   _current_locale), defined after the functions in address order. The strings are char arrays (one
   section each, at their position); _current_locale sits between two strings, so it gets a second
   .data section (created where it is defined, cpp_classes.md [T2]). */
struct _loc_coll_cmpt {
    int char_start_value;
    int char_coll_tab_size;
    short char_spec_accents;
    unsigned short *char_coll_table_ptr;
};

struct _loc_time_cmpt {
    char *am_pm;
    char *DateTime_Format;
    char *Twelve_hr_format;
    char *Date_Format;
    char *Time_Format;
    char *Day_Names;
    char *MonthNames;
    char *TimeZone;
};

#pragma explicit_zero_data on
char data_021bf5ac[] = "";
#pragma explicit_zero_data reset
char data_021bf5b0[] = "%T";
char data_021bf5b4[] = "AM|PM";
struct _loc_ctype_cmpt data_021bf5bc = {__mbtowc_noconv, __wctomb_noconv};
extern unsigned short data_021bf5f4[96];
struct _loc_coll_cmpt data_021bf5c4 = {0x20, 0x6e, 0, data_021bf5f4};
extern char data_021bf6d8[], data_021bf6cc[], data_021bf6b4[], data_021bf6e8[], data_021bf740[];
struct _loc_time_cmpt data_021bf5d4 = {data_021bf5b4, data_021bf6d8, data_021bf6cc, data_021bf6b4, data_021bf5b0, data_021bf6e8, data_021bf740, data_021bf5ac};
unsigned short data_021bf5f4[96] = {
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10,
    0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16,
    0x17, 0x2b, 0x2d, 0x2f, 0x31, 0x33, 0x35, 0x37, 0x39, 0x3b, 0x3d, 0x3f, 0x41, 0x43, 0x45, 0x47,
    0x49, 0x4b, 0x4d, 0x4f, 0x51, 0x53, 0x55, 0x57, 0x59, 0x5b, 0x5d, 0x18, 0x19, 0x1a, 0x1b, 0x1c,
    0x00, 0x2c, 0x2e, 0x30, 0x32, 0x34, 0x36, 0x38, 0x3a, 0x3c, 0x3e, 0x40, 0x42, 0x44, 0x46, 0x48,
    0x4a, 0x4c, 0x4e, 0x50, 0x52, 0x54, 0x56, 0x58, 0x5a, 0x5c, 0x5e, 0x1d, 0x1e, 0x1f, 0x20, 0x00,
};
char data_021bf6b4[] = "%m/%d/%y";
#pragma define_section mb_data2 ".data" ".bss" abs32 RW
__declspec(mb_data2) struct __locale data_021bf6c0 = {&data_021bf5d4, &data_021bf5c4, &data_021bf5bc};
char data_021bf6cc[] = "%I:%M:%S %p";
char data_021bf6d8[] = "%a %b %e %T %Y";
char data_021bf6e8[] = "Sun|Sunday|Mon|Monday|Tue|Tuesday|Wed|Wednesday|Thu|Thursday|Fri|Friday|Sat|Saturday";
char data_021bf740[] = "Jan|January|Feb|February|Mar|March|Apr|April|May|May|Jun|June|Jul|July|Aug|August|Sep|September|Oct|October|Nov|November|Dec|December";
