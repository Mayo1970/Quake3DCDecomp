/* Kamui2 (0xb7e80): fills interrupt slot n with a handler and its argument, with interrupts masked. */
#define get_imask() _builtin_get_imask()
#define set_imask(m) _builtin_set_imask(m)

typedef struct {
    int (*f)(void);
    unsigned long x4;
    int n;
    void *arg;
} KmSlot;

typedef struct {
    unsigned long x0;
    unsigned long held;
    unsigned long imask;
    char padc[0x30 - 0xc];
    KmSlot slot[32];
} KmIntState;

extern KmIntState kmyInterruptExtension;


int kmyConnectInterrupt(int n, int (*f)(void), void *arg)
{
    KmIntState *s = &kmyInterruptExtension;
    int old;

    old = get_imask();
    set_imask(15);
    s->slot[n].f = f;
    s->slot[n].arg = arg;
    s->slot[n].x4 = 0;
    s->slot[n].n = n;
    set_imask(old);
    return 0;
}
