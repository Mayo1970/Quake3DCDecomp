/* Kamui2 kmyEnableInterrupt (0xb85fc): restores the saved interrupt mask level into SR unless interrupts are held. */
typedef struct {
    unsigned long x0;
    unsigned long held;
    unsigned long imask;
} KmIntState;

extern KmIntState kmyInterruptExtension;


int kmyEnableInterrupt(void)
{
    int r = 0xeeee;
    KmIntState *s = &kmyInterruptExtension;

    if (s->held == 0) {
        r = 0;
        _builtin_set_cr(((s->imask & 15) << 4) | (_builtin_get_cr() & 0xffffff0f));
    }
    return r;
}
