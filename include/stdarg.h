#ifndef STDARG_H
#define STDARG_H

/* Variable arguments as in the MSL ARM stdarg.h (arguments are 4-byte aligned on the stack). */
typedef char *va_list;

#define __va_rounded_size(type) ((sizeof(type) + 3U) & ~3U)
#define va_start(ap, parm) \
    ((ap) = (char *)(((unsigned long)&(parm) & ~3U) + __va_rounded_size(parm)))
#define va_arg(ap, type) (*(type *)(((ap) += __va_rounded_size(type)) - __va_rounded_size(type)))
#define va_end(ap) ((void)0)

#endif
