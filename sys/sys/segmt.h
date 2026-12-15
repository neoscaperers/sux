#ifndef _SEGMT_H
#define _SEGMT_H

#define STYPE_NULL  0
#define STYPE_CODE  1
#define STYPE_DATA  2

#define SFLAG_NULL_SWAPPED  1
#define SFLAG_NULL_CODE     2
#define SFLAG_NULL_DATA     4
#define SFLAG_CODE_SHARED   1
#define SFLAG_DATA_READONLY 1
#define SFLAG_DATA_STACK    2
#define SFLAG_COW           64
#define SFLAG_COWZERO       128

struct segment {
    long base;
    short length;
    short type;
    short flags;
    short indx;
    long swapindx;
};

#endif /*_SEGMT_H*/