#ifndef SDKID_STDIO_H
#define SDKID_STDIO_H
#include <stddef.h>
#include <stdarg.h>
typedef struct _FILE FILE;
int sprintf(char *, const char *, ...);
int snprintf(char *, size_t, const char *, ...);
int vsnprintf(char *, size_t, const char *, va_list);
int vsprintf(char *, const char *, va_list);
#endif
