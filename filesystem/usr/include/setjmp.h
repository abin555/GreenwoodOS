#ifndef _SETJUMP_H
#define _SETJUMP_H

/* ebx, esi, edi, ebp, esp, eip */
typedef unsigned long jmp_buf[6];

int setjmp(jmp_buf);
__attribute__((noreturn)) void longjmp(jmp_buf, int);

/* C requires setjmp to be a macro */
#define setjmp setjmp


#endif