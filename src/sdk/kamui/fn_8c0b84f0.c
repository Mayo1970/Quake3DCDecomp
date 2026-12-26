/* Kamui2 (0xa84f0): moves the render state from 1 to 2 and calls fn_8c0cc558(2, ...). */
typedef struct {
    unsigned long mode;
    const char *copyright;
    const char *version;
    char pad0c[0x10 - 0xc];
    unsigned long x10;
    char pad14[0x30 - 0x14];
    unsigned long x30;
    char pad34[0x40 - 0x34];
    unsigned long x40;
    char pad44[0x4c - 0x44];
    unsigned long x4c;
    char pad50[0x958 - 0x50];
    unsigned long x958;
} KmGlobal;

extern KmGlobal g_8c527644;

long fn_8c0cc558(long a, long b, unsigned long c, long d);

long fn_8c0b84f0(long mode)
{
    long r;
    long b;

    if ((g_8c527644.x4c & 3) == 1) {
        g_8c527644.x4c &= ~3;
        g_8c527644.x4c |= 2;
        if (mode == 1) {
            g_8c527644.x958 = 1;
            b = 0;
        } else {
            g_8c527644.x958 = 0;
            b = 1;
        }
        r = fn_8c0cc558(2, b, g_8c527644.x10, 0);
        g_8c527644.x40 += 1;
        g_8c527644.x40 = g_8c527644.x40 % g_8c527644.x30;
    } else {
        r = -1;
    }
    return r;
}
