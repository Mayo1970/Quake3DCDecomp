/* Kamui2 (0xba394): picks the vertical scale for a mode and stores it in the low 16 bits of the pass register
   word at offset 0x24. */
typedef struct {
    unsigned long x0[9];
    unsigned long scaler;
} KmPassRegs;

typedef struct {
    char pad0[0x88];
    KmPassRegs *regs;
} KmPass;

int kmyiCheckNativeHandle(KmPass *p);

int kmySetVirticalFilterMode(KmPass *p, long mode)
{
    KmPass *q;
    KmPassRegs *r;
    unsigned long v;

    if (kmyiCheckNativeHandle(p) == 0) {
        return 0xeeee;
    }
    q = p;
    r = q->regs;
    switch (mode) {
    case 0:
        v = 0x400;
        break;
    case 1:
        v = 0x401;
        break;
    case 2:
        goto mode4;
    case 4:
    mode4:
        v = 0x800;
        break;
    case 3:
        v = 0x472;
        break;
    case 10:
        v = 0x8e3;
        break;
    case 20:
        v = 0x3de;
        break;
    case 21:
        v = 0x3bf;
        break;
    case 22:
        v = 0x3a2;
        break;
    case 23:
        v = 0x387;
        break;
    case 24:
        v = 0x36d;
        break;
    case 30:
        v = 0x7bd;
        break;
    case 31:
        v = 0x780;
        break;
    case 32:
        v = 0x745;
        break;
    case 33:
        v = 0x70f;
        break;
    case 34:
        v = 0x6db;
        break;
    default:
        v = 0x400;
        break;
    }
    r->scaler &= 0xffff0000;
    r->scaler |= v;
    return 0;
}
