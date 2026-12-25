#include <sys/autoconf.h>

#if CONFIG_VIDEO_VGA == 1
#include <machine/device.h>
#include <machine/io.h>
#include <machine/spl.h>
#include <machine/machdef.h>
#include <sys/cons.h>
#include <sys/types.h>

#define NTXTBUFFER          (80*25)
#define COLOR_BRIGHT        8
#define COLOR_BLACK         0
#define COLOR_BLUE          1
#define COLOR_GREEN         2
#define COLOR_CYAN          3
#define COLOR_RED           4
#define COLOR_MAGENTA       5
#define COLOR_BROWN         6
#define COLOR_LIGHTGRAY     7
#define COLOR_DARKGRAY      (COLOR_BRIGHT | COLOR_BLACK)
#define COLOR_LIGHTBLUE     (COLOR_BRIGHT | COLOR_BLUE)
#define COLOR_LIGHTGREEN    (COLOR_BRIGHT | COLOR_GREEN)
#define COLOR_LIGHTCYAN     (COLOR_BRIGHT | COLOR_CYAN)
#define COLOR_LIGHTRED      (COLOR_BRIGHT | COLOR_RED)
#define COLOR_LIGHTMAGENTA  (COLOR_BRIGHT | COLOR_MAGENTA)
#define COLOR_YELLOW        (COLOR_BRIGHT | COLOR_BROWN)
#define COLOR_WHITE         (COLOR_BRIGHT | COLOR_LIGHTGRAY)
#define COLOR(bg, fg)       ((bg << 4) | (fg))
#define GLYPH(ch, cl)       (ch | ((cl) << 8))

static __far u16_t* cons;
static int console_lock = 0;
static int cursorx = 0;
static int cursory = 0;
static int cursori = 0;
static int tabspacing = 2;

static void writecrtc(int reg, char v) {
    outb(0x3d4, reg);
    outb(0x3d5, v);
}

static void movecursor(int indx) {
    writecrtc(0x0f, indx & 0xff);
    writecrtc(0x0e, indx >> 8);
}

static void putchar(int indx, char ch, char cl) {
    if (indx > NTXTBUFFER)
        return;
    cons[indx] = GLYPH(ch, cl);
}

static void textclear(void) {
    int i;
    for (i = 0; i < NTXTBUFFER; i++) {
        cons[i] = GLYPH(0, COLOR(COLOR_BLACK, COLOR_LIGHTGRAY));
    }
}

static void textscroll(void) {

}

static void dotab(void) {
    int nrspaces = tabspacing - (cursorx % tabspacing);
    cursori += nrspaces;
    cursorx = cursori % 80;
    cursory = cursori / 80;

    if (cursori >= NTXTBUFFER - 1) {
        cursori = NTXTBUFFER - 80;
        textscroll();
    }
}

static void inccursor(void) {
    if (cursori >= NTXTBUFFER - 1) {
        cursori = NTXTBUFFER - 80;
        textscroll();
    }

    cursori++;
    cursorx = cursori % 80;
    cursory = cursori / 80;
} 

static void newline(void) {
    cursori -= cursorx;
    cursori += 80;
    cursorx = cursori % 80;
    cursory = cursori / 80;
    if (cursori >= NTXTBUFFER - 1) {
        cursori = NTXTBUFFER - 80;
        textscroll();
    }
}

static int cons_probe(struct consdev* dev) {
    int sel;

    sel = newseg(0xB8000L, NTXTBUFFER * 2, GDT_WRITE | GDT_SYSTEM | GDT_PRESENT);
    if (sel == 0)
        return 1;
    cons = (__far void*)((long)(sel << 3) << 16);
    return 0;
}

static void cons_init(struct consdev* dev) {
    textclear();
    movecursor(0);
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
    if (c == '\n') {
        newline();
    } else if (c == '\t') {
        dotab();
    } else {
        putchar(cursori, c, COLOR(COLOR_BLACK, COLOR_LIGHTGRAY));
        inccursor();
    }
    movecursor(cursori);
}

struct consdev consoledev = {
    cons_probe,
    cons_init,
    cons_lock,
    cons_unlock,
    cons_getc,
    cons_putc,
    "vgacondev"
};

#endif