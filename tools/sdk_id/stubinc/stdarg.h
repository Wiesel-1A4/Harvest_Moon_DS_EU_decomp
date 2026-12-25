#ifndef SDKID_STDARG_H
#define SDKID_STDARG_H
typedef char *va_list;
#define __va_size(t) ((sizeof(t) + 3) & ~3)
#define va_start(ap, parm) ((ap) = (char *)&(parm) + __va_size(parm))
#define va_arg(ap, t) (*(t *)(((ap) += __va_size(t)) - __va_size(t)))
#define va_end(ap) ((void)0)
#endif
