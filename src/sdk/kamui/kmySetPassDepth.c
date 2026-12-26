/* Kamui2 kmySetPassDepth (0xba284): sets the pass size and depth, recomputes the pass buffer bounds,
   then copies four words of g_8c52aab0 into the pass's regs. */
typedef struct {
    unsigned long x0;
    unsigned long x4;
    unsigned long x8;
    unsigned long xc;
    unsigned long x10;
    unsigned long x14;
    unsigned long x18;
    unsigned long x1c;
    unsigned long x20;
    unsigned long x24;
} KmPassBuf;

typedef struct {
    unsigned long x0;
    unsigned long x4;
    unsigned long x8;
    unsigned long xc;
    unsigned long x10;
    unsigned long x14;
    unsigned long x18;
} KmPassRegs;

typedef struct {
    unsigned long x0;
    unsigned long x4;
    unsigned long x8;
    unsigned long xc;
    unsigned long x10;
    unsigned long x14;
    KmPassBuf buf;
    unsigned long x40;
    char pad44[0x88 - 0x44];
    KmPassRegs *regs;
} KmPass;

typedef struct {
    unsigned long x0, x4, x8, xc, x10, x14, x18, x1c, x20, x24;
    char pad28[0x1d8 - 0x28];
    unsigned long x1d8;
} KmDev;

typedef struct {
    unsigned long size;
    unsigned long used;
} KmPool;

extern volatile KmDev g_8c52aab0;
extern volatile KmPool g_8c52ad68;

int kmyiCheckNativeHandle(KmPass *p);

int kmySetPassDepth(KmPass *p, unsigned long w, unsigned long h, unsigned long n)
{
    KmPass *q;
    KmPassBuf *b;
    KmPassRegs *r;
    volatile KmPool *pool;

    if (kmyiCheckNativeHandle(p) == 0) {
        return 0xeeee;
    }
    pool = &g_8c52ad68;
    q = p;
    b = &q->buf;
    r = q->regs;
    q->xc = n;
    q->x4 = w;
    q->x8 = h;
    q->buf.x20 = ((h - 1) << 16) | (w - 1);
    b->x8 = b->x0;
    b->xc = b->x0 + b->x4 - q->x4 * q->x8 * q->xc * 24;
    if (g_8c52aab0.x1d8 & 0x80) {
        b->xc -= 24;
    }
    b->x24 = b->xc - 256;
    r->x14 = g_8c52aab0.xc;
    r->x18 = g_8c52aab0.x10;
    r->x10 = g_8c52aab0.x1c;
    r->x4 = g_8c52aab0.x24;
    return 0;
}
