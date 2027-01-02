/* Kamui2 (0xca69c) */
typedef struct { unsigned long a; unsigned long b; } S;
extern S kmyInterruptExtension;
unsigned long kmyGetInterruptLevel(void)
{
    S *p = &kmyInterruptExtension;
    return p->b;
}
