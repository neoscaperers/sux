#include <sys/autoconf.h>

#if CONFIG_QEMUCONS == 1
#include <sys/cons.h>
#include <machine/machdef.h>
#include <machine/io.h>

static int console_lock = 0;

static int cons_probe(struct consdev* dev) {
    return 0;
}

static void cons_init(struct consdev* dev) {

}

static void cons_lock(struct consdev* dev) {
    while (console_lock) {
        wait();
    }

    console_lock = 1;
}

static void cons_unlock(struct consdev* dev) {
    console_lock = 0;
}

static int cons_getc(struct consdev* dev) {
    return 0;
}

static void cons_putc(struct consdev* dev, int c) {
    outb(0xe9, c);
}

struct consdev consoledev = {
    cons_probe,
    cons_init,
    cons_lock,
    cons_unlock,
    cons_getc,
    cons_putc,
    "debugcondev"
};
#else
void empty_workaround(void) {}
#endif /*CONFIG_QEMUCONS*/