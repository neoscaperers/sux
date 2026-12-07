#ifndef _IO_H
#define _IO_H

#define UNIBUS_WRITE_WORD(addr, word) \
    *((volatile short*)addr) = word

#define UNIBUS_WRITE_BYTE(addr, byte) \
    *((volatile char*)addr) = byte

#define UNIBUS_READ_WORD(addr) \
    (*(volatile short*)addr)

#define UNIBUS_READ_BYTE(addr) \
    (*(volatile char*)addr)

#define INSTALL_INTVEC(vector, handler, psw) \
    *((volatile short*)vector) = (short)handler; \
    *((volatile short*)(vector + 2)) = psw

#endif /*_IO_H*/