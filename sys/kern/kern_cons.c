#include <sys/cons.h>
#include <machine/machdef.h>
#include <sys/autoconf.h>
#include <sys/clock.h>
#include <sys/string.h>
#include <stdarg.h>

const char* digits = "0123456789abcdef";

static int on_newline = 1;

void putc(char c) {
    if (c == '\n')
        on_newline = 1;
    else
        on_newline = 0;
    consoledev.cn_putc(&consoledev, c);
}

void puts(const char* s) {
    while (*s) {
        putc(*s++);
    }
}

void itoa(unsigned long n, int pad, int base, char* buf, int bufsz, char padc) {
    char* bufptr = &buf[bufsz - 1];

    if (base > 16)
        base = 16;

    *bufptr = '\0';
    if (!n)
        *--bufptr = '0';

    while (n > 0) {
        *--bufptr = digits[n % base];
        n /= base;
    }

    while (bufptr > &buf[(bufsz - 1) - pad])
        *--bufptr = padc;

    puts(bufptr);
}

#ifndef CONFIG_NOTIMESTAMP
static void printtime(void) {
    char textbuf[16];
    long seconds;
    long rem;
    long ms;

    seconds = jiffies / HZ;
    rem = jiffies % HZ;
    ms = (rem * 1000000UL) / HZ;

    putc('[');
    itoa(seconds, 6, 10, textbuf, 15, ' ');
    putc('.');
    itoa(ms, 6, 10, textbuf, 15, '0');
    puts("] ");
}
#endif /*CONFIG_NOTIMESTAMP*/

#define BUFFERSZ    32

/*
 * write formatted string to console device
 * - supported format specifiers -
 * %i, %d - signed integer, decimal
 * %x - integer, hexadecimal
 * %o - integer, octal
 * %s - string
 * %c - character
 * %p - pointer, auto padding, hex or octal (depends on platform)
 * %l - long override (DISABLED - pdp-11 target is finnicky with passing longs in variadic arg functions)
 * %% - emit % character
 * - padding specifiers are supported up to 11 digits -
 */
void vprintf(const char* fmt, va_list args) {
    int ival, nrpad, chr0, chr1, infmt, islong, i;
    char strbuf[BUFFERSZ];
    long lval;
    char* str;

    consoledev.cn_lock(&consoledev);
#ifndef CONFIG_NOTIMESTAMP
    if (on_newline)
        printtime();
#endif /*CONFIG_NOTIMESTAMP*/
    for (i = 0; (chr0 = fmt[i]) != 0; i++) {
        infmt = 0;
        nrpad = 0;
        islong = 0;
loopswitch:
        str = (char*)0;
        lval = 0;
        ival = 0;
        chr1 = fmt[i + 1];
        
        if (chr0 == '%') {
            if (chr1 == '\0')
                break;
            infmt = 1;
            chr0 = fmt[++i];
            goto loopswitch;
        }

        if (infmt) {
            switch (chr0) {
            case '0': case '1': case '2': case '3':
            case '4': case '5': case '6': case '7':
            case '8': case '9':
                nrpad = nrpad * 10 + (chr0 - '0');
                chr0 = fmt[++i];
                goto loopswitch;
            case 'l':
                islong = 1;
                chr0 = fmt[++i];
                goto loopswitch;
            case 'i': case 'd':
                if (islong) {
                    lval = va_arg(args, long);
                    itoa(lval, nrpad, 10, strbuf, BUFFERSZ, '0');
                    islong = 0;
                } else {
                    ival = va_arg(args, int);
                    itoa(ival, nrpad, 10, strbuf, BUFFERSZ, '0');
                }
                break;
            case 'x':
                if (islong) {
                    lval = va_arg(args, long);
                    itoa(lval, nrpad, 16, strbuf, BUFFERSZ, '0');
                    islong = 0;
                } else {
                    ival = va_arg(args, int);
                    itoa(ival, nrpad, 16, strbuf, BUFFERSZ, '0');
                }
                break;
            case 'o':
                if (islong) {
                    lval = va_arg(args, long);
                    itoa(lval, nrpad, 8, strbuf, BUFFERSZ, '0');
                    islong = 0;
                } else {
                    ival = va_arg(args, int);
                    itoa(ival, nrpad, 8, strbuf, BUFFERSZ, '0');
                }
                break;
            case 'p':
                if (islong) {
                    lval = va_arg(args, long);
                    nrpad = LPTRPAD;
                    itoa(lval, nrpad, PTRBASE, strbuf, BUFFERSZ, '0');
                    islong = 0;
                } else {
                    ival = va_arg(args, int);
                    nrpad = PTRPAD;
                    itoa(ival, nrpad, PTRBASE, strbuf, BUFFERSZ, '0');
                }
                break;
            case 's':
                str = va_arg(args, char*);
                if (str == (char*)0)
                    str = "<null>";
                puts(str);
                break;
            case 'c':
                ival = va_arg(args, int);
                if (ival == '\n')
                    on_newline = 1;
                putc(ival);
                break;
            case '%':
                putc('%');
                break;
            default:
                putc(chr0);
            }
            /*nrpad = 0;
            infmt = 0;
            islong = 0;*/
        } else {
            putc(chr0);
        }
    }

    consoledev.cn_unlock(&consoledev);
}


void printf(const char *fmt,  ...) {
    va_list ap;
    
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
}