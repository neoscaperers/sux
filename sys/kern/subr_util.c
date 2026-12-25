#include <machine/machdef.h>
#include <sys/cons.h>
#include <stdarg.h>

void panic(const char* fmt, ...) {
    va_list ap;
    
    va_start(ap, fmt);
    printf("panic: ");
    vprintf(fmt, ap);
    va_end(ap);

    splhigh();
    halt();
}