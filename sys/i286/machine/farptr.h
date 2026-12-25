#ifndef _FARPTR_H
#define _FARPTR_H

/*
 *  define a far pointer
 */
#define FARPTR(t, n) \
    __far t* n

/*
 *  extern far pointer
 */
#define EXTERNFAR(t, n) \
    extern __far t* n

/*
 * far pointer type as a function argument
 */
#define FARARG(t, n) \
    __far t* n \

/*
 *  ensure a far pointer is in memory
 *  since the i286 has explicit segment registers, we don't need to do this, and #NP faults can safely page in segments that were paged out
 */
#define BRINGFORTH(p)

/*
 *  return the base pointer value of the far pointer
 */
#define DEREF(p) \
    (p)

/*
 *  assigns a far pointer to another far pointer of the same type
 */
#define ASSIGN(f0, f1) \
    f0 = f1

#endif /*_FARPTR_H*/