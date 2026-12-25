/* Minimal MSL-compatible stub (tools/sdk_id): enough to compile reference SDK sources. */
#ifndef SDKID_STDDEF_H
#define SDKID_STDDEF_H
typedef unsigned long size_t;
typedef long ptrdiff_t;
#ifndef __cplusplus
typedef unsigned short wchar_t;
#endif
#ifndef NULL
#define NULL 0
#endif
#define offsetof(type, field) ((size_t)&((type *)0)->field)
#endif
