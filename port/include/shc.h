/* SHC's intrinsics for sh-elf GCC, included before every C unit; the float ones are in port_math.h.
   They are functions, not macros, because many units declare the ones they use. */
#ifndef PORT_SHC_H
#define PORT_SHC_H

#define PORT_INLINE static inline __attribute__((always_inline, unused))

/* GCC's va_list is a char * only with -mrenesas; the units pass their lists on as char *. */
#define PORT_VA_START(ap, last) \
    do { __builtin_va_list port_list; __builtin_va_start(port_list, last); (ap) = (char *)port_list; } while (0)

PORT_INLINE int _builtin_get_cr(void)
{
    int sr;
    __asm__ __volatile__("stc sr,%0" : "=r"(sr));
    return sr;
}

/* "memory" keeps loads and stores on their side of an interrupt mask change. */
PORT_INLINE void _builtin_set_cr(int sr)
{
    __asm__ __volatile__("ldc %0,sr" : : "r"(sr) : "memory", "t");
}

PORT_INLINE int _builtin_get_imask(void)
{
    return (_builtin_get_cr() >> 4) & 15;
}

PORT_INLINE void _builtin_set_imask(int mask)
{
    _builtin_set_cr((_builtin_get_cr() & ~0xf0) | ((mask & 15) << 4));
}

PORT_INLINE void *_builtin_get_vbr(void)
{
    void *vbr;
    __asm__ __volatile__("stc vbr,%0" : "=r"(vbr));
    return vbr;
}

PORT_INLINE int _builtin_get_fpscr(void)
{
    int fpscr;
    __asm__ __volatile__("sts fpscr,%0" : "=r"(fpscr));
    return fpscr;
}

PORT_INLINE void _builtin_set_fpscr(int fpscr)
{
    __asm__ __volatile__("lds %0,fpscr" : : "r"(fpscr) : "memory");
}

/* 1 when the byte was 0; TAS.B sets its bit 7 either way. */
PORT_INLINE int _builtin_tas(volatile void *lock)
{
    int was_clear;
    __asm__ __volatile__("tas.b @%1\n\tmovt %0" : "=r"(was_clear) : "r"(lock) : "memory", "t");
    return was_clear;
}

/* A prefetch in the store queue area sends the queue, so it must stay after the stores that fill it. */
PORT_INLINE void _builtin_prefetch(void *address)
{
    __asm__ __volatile__("pref @%0" : : "r"(address) : "memory");
}

PORT_INLINE char *_builtin_strcpy(char *to, const char *from)
{
    return __builtin_strcpy(to, from);
}

PORT_INLINE int _builtin_strcmp(const char *a, const char *b)
{
    return __builtin_strcmp(a, b);
}

#endif
