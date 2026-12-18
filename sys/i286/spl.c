#include <machine/io.h>

#define IPL_NONE        0
#define IPL_SOFTCLOCK   1
#define IPL_BIO         2
#define IPL_NET         3
#define IPL_TTY         4
#define IPL_IMP         5
#define IPL_CLOCK       6
#define IPL_HIGH        7

int cpl = 0;
int ipending = 0;
int assigned = 1; /* clock interrupt always assigned */
int imask[8] = {0, 0, 0, 0, 0, 0, 0, -1};

int* imaskptr[16] = {
    &imask[IPL_CLOCK], &imask[IPL_NONE], &imask[IPL_NONE], &imask[IPL_NONE],
    &imask[IPL_NONE], &imask[IPL_NONE], &imask[IPL_NONE], &imask[IPL_NONE],
    &imask[IPL_NONE], &imask[IPL_NONE], &imask[IPL_NONE], &imask[IPL_NONE],
    &imask[IPL_NONE], &imask[IPL_NONE], &imask[IPL_NONE], &imask[IPL_NONE]
};

void assignmask(int level, int indx) {
    int i;
    imaskptr[indx] = &imask[level];
    assigned |= (1 << indx);
    for (i = level; i < 8; i++) {
        imask[i] |= (1 << indx);
    }
}

int splhigh(void) {
    int oldcpl = cpl;
    cpl |= imask[IPL_HIGH];
    return oldcpl;
}

int splclock(void) {
    int oldcpl = cpl;
    cpl |= imask[IPL_CLOCK];
    return oldcpl;
}

int splimp(void) {
    int oldcpl = cpl;
    cpl |= imask[IPL_BIO];
    return oldcpl;
}

int splbio(void) {
    int oldcpl = cpl;
    cpl |= imask[IPL_BIO];
    return oldcpl;
}

int spltty(void) {
    int oldcpl = cpl;
    cpl |= imask[IPL_TTY];
    return oldcpl;
}

int splnet(void) {
    int oldcpl = cpl;
    cpl |= imask[IPL_NET];
    return oldcpl;
}

int splsoftclock(void) {
    int oldcpl = cpl;
    cpl |= imask[IPL_SOFTCLOCK];
    return oldcpl;
}

int spl0(void) {
    int oldcpl = cpl;
    cpl |= ~assigned;
    return oldcpl;
}

extern void callisr(void* isr);
extern void* x86_irq_handlers[];

void splx(int spl) {
    int pending;
    int i;
    cpl = spl;
    if ((pending = ipending & ~cpl)) {
        for (i = 0; i < 16; i++) {
            if (pending & (1 << i)) {
                pending ^= (1 << i);
                unmaskirq(i);
                callisr(x86_irq_handlers[i]);
            }
        }
    }
}
