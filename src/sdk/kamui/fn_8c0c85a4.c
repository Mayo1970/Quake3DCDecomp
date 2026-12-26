/* Kamui2 (0xb85a4): sets or clears bit 16 of the word at byte offset 0x24 in a native handle's registers. */
typedef struct {
    unsigned long x0[9];
    unsigned long x24;
} KmPassRegs;

typedef struct {
    char pad0[0x88];
    KmPassRegs *regs;
} KmPass;

int kmyiCheckNativeHandle(KmPass *p);

int fn_8c0c85a4(KmPass *p, int on)
{
    KmPassRegs *r;

    if (kmyiCheckNativeHandle(p) == 0) {
        return 0xeeee;
    }
    r = p->regs;
    if (on) {
        r->x24 |= 0x10000;
    } else {
        r->x24 &= 0xfffeffff;
    }
    return 0;
}
