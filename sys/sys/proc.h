#ifndef _PROC_H
#define _PROC_H

#include <machine/farptr.h>

struct syscall_args {
    int code;
    register_t args[8];
};

struct proc {
    FARPTR(struct proc, p_forw);
    FARPTR(struct proc, p_back);
    
    int p_flag;
    char p_stat
    int p_pid;
    FARPTR(struct proc, p_pptr);
    
};

#endif /*_PROC_H*/