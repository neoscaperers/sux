#include <sys/machdef.h>
#include "io.h"

struct ovldef iovls[MAXOVLS];
struct ovldef dovls[MAXOVLS];
int curiovl;
int curdovl;

void initovl(void) {
    int i;
    curiovl = 0;
    curdovl = 0;
    iovls[0].mode = OVLMODE_TEXT;
    iovls[0].ovllen = 4;
    iovls[0].nr = 0;
    dovls[0].mode = OVLMODE_DATA;
    dovls[0].ovllen = 4;
    dovls[0].nr = 0;
    for (i = 0; i < 4; i++) {
        iovls[0].pars[i] = UNIBUS_READ_WORD(KISAB + ((i + 2) * 2));
        iovls[0].pdrs[i] = UNIBUS_READ_WORD(KISDB + ((i + 2) * 2));
        dovls[0].pars[i] = UNIBUS_READ_WORD(KDSAB + ((i + 2) * 2));
        dovls[0].pdrs[i] = UNIBUS_READ_WORD(KDSDB + ((i + 2) * 2));
    }
}

void loadovl(struct ovldef* ovl) {
    int i;
    if (ovl->mode == OVLMODE_TEXT) {
        curiovl = ovl->nr;
        for (i = 0; i < ovl->ovllen; i++) {
            UNIBUS_WRITE_WORD(KISAB + ((i + 2) * 2), ovl->pars[i]);
            UNIBUS_WRITE_WORD(KISDB + ((i + 2) * 2), ovl->pdrs[i]);
        }
    } else {
        curdovl = ovl->nr;
        for (i = 0; i < ovl->ovllen; i++) {
            UNIBUS_WRITE_WORD(KDSAB + ((i + 2) * 2), ovl->pars[i]);
            UNIBUS_WRITE_WORD(KDSDB + ((i + 2) * 2), ovl->pdrs[i]);
        }
    }
}

/* functions to be called from assembly code */
void loadovld(int ovl) {
    int i;
    curdovl = ovl;
    
    for (i = 0; i < dovls[ovl].ovllen; i++) {
        UNIBUS_WRITE_WORD(KDSAB + ((i + 2) * 2), dovls[ovl].pars[i]);
        UNIBUS_WRITE_WORD(KDSDB + ((i + 2) * 2), dovls[ovl].pdrs[i]);        
    }
}

void loadovli(int ovl) {
    int i;
    curiovl = ovl;
    
    for (i = 0; i < iovls[ovl].ovllen; i++) {
        UNIBUS_WRITE_WORD(KISAB + ((i + 2) * 2), iovls[ovl].pars[i]);
        UNIBUS_WRITE_WORD(KISDB + ((i + 2) * 2), iovls[ovl].pdrs[i]);        
    }
}

