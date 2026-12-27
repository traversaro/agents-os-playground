/* lzcc cannot take the address of longjmp ("missing function address target"), which png_jmpbuf() does. */
#ifndef LZCC_COMPAT_H
#define LZCC_COMPAT_H
#include <setjmp.h>
static inline void lzcc_longjmp(jmp_buf env, int val) { longjmp(env, val); }
#define longjmp lzcc_longjmp
#endif
