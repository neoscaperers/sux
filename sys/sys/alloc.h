#ifndef _ALLOC_H
#define _ALLOC_H

/*
 * allocate page of memory
 * returns -1 on failure
 */
long palloc(void);

/* free page of memory */
void pfree(long addr);

#endif /*_ALLOC_H*/