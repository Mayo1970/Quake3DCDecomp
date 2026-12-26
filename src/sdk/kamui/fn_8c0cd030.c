/* Kamui2 pass setup and native buffers (0xbd030..0xbdb54).
   The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */

typedef struct {
    unsigned long x0;
    unsigned long x4;
    unsigned long x8;
    unsigned long xc;
} KmRect;

typedef struct {
    char pad00[0x0c];
    unsigned long xc;
    unsigned long x10;
    char pad14[0x18 - 0x14];
    unsigned long x18;
    unsigned long x1c;
} KmSurf;

typedef struct {
    unsigned long x0[6];
    float x18;
    unsigned long x1c[18];
} KmRegs;

typedef struct KmQue KmQue;

struct KmQue {
    unsigned long used;
    unsigned long x4;
    unsigned long x8;
    KmQue *prev;
    KmQue *next;
    unsigned long state;
    unsigned long x18;
    unsigned long res0;
    unsigned long res1;
    unsigned long res2;
    unsigned long x28;
    unsigned long x2c;
    unsigned long x30;
    unsigned long x34;
    unsigned long x38;
    unsigned long handle;
    KmSurf *x40;
    unsigned long x44[8][5];
    unsigned long xe4[8][5];
    unsigned long x184[8];
    unsigned long x1a4;
    unsigned long x1a8;
    unsigned long x1ac;
    unsigned long x1b0;
    KmRect x1b4;
    unsigned long x1c4;
    unsigned long x1c8;
    KmRegs x1cc;
};

typedef struct {
    unsigned long w[5];
} KmListPtr;

typedef struct {
    KmListPtr r[8];
} KmListBuf;

typedef struct {
    char pad000[0x0c];
    unsigned long xc;
    char pad010[0x14 - 0x10];
    unsigned long x14;
    unsigned long x18;
    char pad01c[0x20 - 0x1c];
    unsigned long x20;
    char pad024[0x28 - 0x24];
    unsigned long x28;
    unsigned long x2c;
    unsigned long x30;
    unsigned long x34;
    unsigned long x38;
    unsigned long x3c;
    unsigned long x40;
    unsigned long x44;
    unsigned long x48;
    unsigned long x4c;
    char pad050[0x70 - 0x50];
    unsigned long x70;
    char pad074[0xb0 - 0x74];
    unsigned long xb0[8][5];
    unsigned long x150[8];
    KmListBuf x170[8];
    unsigned long x670[8][5];
    unsigned long x710[8];
    unsigned long x730[8][5];
    unsigned long x7d0;
    unsigned long x7d4;
    unsigned long x7d8[2];
    unsigned long x7e0[4];
    char pad7f0[0x7f4 - 0x7f0];
    unsigned long x7f4;
    unsigned long x7f8;
    unsigned long x7fc;
    unsigned long x800;
    unsigned long x804;
    unsigned long x808;
    unsigned long x80c;
    unsigned long x810;
    unsigned long x814;
    unsigned long x818;
    unsigned long x81c;
    unsigned long x820;
    unsigned long x824;
    KmRect *x828;
    unsigned long x82c;
    unsigned long x830;
    unsigned long x834;
    unsigned long x838;
    unsigned long x83c;
    char pad840[0x854 - 0x840];
    unsigned long x854[8][5];
    unsigned long x8f4[8];
    unsigned long x914[8];
    unsigned long x934;
    unsigned long x938;
    unsigned long x93c;
    unsigned long x940;
    char pad944[0x954 - 0x944];
    unsigned long x954;
    char pad958[0x95c - 0x958];
    unsigned long x95c;
} KmGlobal;

typedef struct {
    unsigned long x0;
    unsigned long x4;
    unsigned long x8;
    unsigned long xc;
    unsigned long x10;
    unsigned long x14;
    unsigned long x18;
    unsigned long x1c;
} KmFbSurf;

typedef struct {
    void *x0;
    void *x4;
    void *x8;
    void *xc;
    void *x10;
    unsigned long x14;
    void *x18;
} KmDesc;

typedef struct {
    unsigned long x0;
    unsigned long x4;
    unsigned long x8;
    unsigned long xc;
    float f[5];
    char pad24[0x38 - 0x24];
} KmPass;

typedef struct {
    unsigned long x0;
    unsigned long x4;
    KmFbSurf **surf;
    unsigned long xc;
    unsigned long x10;
    unsigned long x14;
    unsigned long x18;
    unsigned long x1c;
    unsigned long x20;
    KmDesc *desc;
    unsigned long x28;
    unsigned long x2c;
    unsigned long x30;
    unsigned long x34;
    KmPass pass[8];
} KmFb;

typedef void (*KmFunc)(void);

extern KmGlobal g_8c527644;

int fn_8c0c870a(unsigned long a);
int fn_8c0c83f4(unsigned long a);
int fn_8c0db40c(unsigned long h, KmFunc f);
int fn_8c0ca394(unsigned long h, unsigned long a);

int kmyAllocateNativeCommandBuffer(unsigned long n, unsigned long *a, unsigned long *b);
int fn_8c0cb4dc(unsigned long h, unsigned long *out, unsigned long buf, unsigned long n, unsigned long m);
int fn_8c0db40c(unsigned long h, KmFunc f);
void kmiHolizontalStripBufferArray(void *p);
void fn_8c0dc228(void *p);
int kmyGetDisplayRegionSize(unsigned long a, unsigned long *w, unsigned long *h, unsigned long b);
int kmySetPassDepth(unsigned long h, unsigned long w, unsigned long hh, unsigned long n);
int kmyGeneratePassInfo(unsigned long *info, unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);
void fn_8c0da324(unsigned long *info);
void fn_8c0da304(unsigned long *info);
void fn_8c0da314(unsigned long *info);
void fn_8c0da2f4(unsigned long *info);
int fn_8c0db710(unsigned long *info, unsigned long n);
int fn_8c0db3a4(unsigned long h, unsigned long n, unsigned long info);
int fn_8c0c83f4(unsigned long h);
void fn_8c0da700(unsigned long h);
int fn_8c0ca394(unsigned long h, unsigned long a);

int fn_8c0cd030(KmFb *c)
{
    unsigned long i;
    unsigned long j;
    unsigned long k;
    int r;
    unsigned long info;
    unsigned long w;
    unsigned long h;
    unsigned long ncb[2];
    unsigned long mode[5];
    for (i = 0; i < 2; i++) {
        g_8c527644.x7d8[i] = 0;
    }
    r = kmyAllocateNativeCommandBuffer(g_8c527644.x800 >> 1, &ncb[0], &ncb[1]);
    if (r != 0) {
        return r;
    }
    for (i = 0; i < 2; i++) {
        fn_8c0cb4dc(g_8c527644.x7d4, &g_8c527644.x7d8[i], ncb[i], g_8c527644.x800 >> 1, g_8c527644.x14);
        if (!(c->x4 & 2)) {
            fn_8c0db40c(g_8c527644.x7d8[i], (KmFunc)fn_8c0dc228);
        } else {
            fn_8c0db40c(g_8c527644.x7d8[i], (KmFunc)kmiHolizontalStripBufferArray);
        }
        kmyGetDisplayRegionSize(g_8c527644.xc, &w, &h, g_8c527644.x14);
        kmySetPassDepth(g_8c527644.x7d8[i], w, h, c->x34);
        for (j = 0; j < c->x34; j++) {
            for (k = 0; k < 5; k++) {
                if (c->pass[j].f[k] == 0.0f) {
                    if ((c->x4 & 0x10) && c->pass[j].xc == k) {
                        mode[k] = 3;
                    } else {
                        mode[k] = 0;
                    }
                } else {
                    switch (k) {
                    case 0:
                    case 4:
                    case 2:
                        if (c->pass[j].f[k] > 50.0f) {
                            mode[k] = 3;
                        } else {
                            mode[k] = 2;
                        }
                        break;
                    default:
                        mode[k] = 1;
                        break;
                    }
                }
            }
            kmyGeneratePassInfo(&info, mode[0], mode[1], mode[2], mode[3], mode[4]);
            if (j != 0) {
                fn_8c0da304(&info);
            } else {
                fn_8c0da324(&info);
            }
            if (c->pass[j].x0 & 1) {
                fn_8c0da314(&info);
            } else {
                fn_8c0da2f4(&info);
            }
            if (c->pass[j].x0 & 0x80) {
                if (c->pass[j].x0 & 0x10) {
                    if (mode[3] != 0) {
                        fn_8c0db710(&info, 1);
                    }
                } else if ((c->pass[j].x0 & 0x20) && mode[1] != 0) {
                    fn_8c0db710(&info, 3);
                }
                if ((c->pass[j].x0 & 0x40) && mode[4] != 0) {
                    fn_8c0db710(&info, 4);
                }
            }
            fn_8c0db3a4(g_8c527644.x7d8[i], j, info);
        }
        fn_8c0c83f4(g_8c527644.x7d8[i]);
        fn_8c0da700(g_8c527644.x7d8[i]);
    }
    if (g_8c527644.x2c != 0) {
        for (i = 0; i < 2; i++) {
            fn_8c0ca394(g_8c527644.x7d8[i], 0);
        }
    }
    return 0;
}

int fn_8c0cd326(KmFb *c)
{
    unsigned long base;
    KmDesc *d;
    float f[5];
    unsigned long k;
    float *p;
    unsigned long i;
    unsigned long addr;
    unsigned long len;
    unsigned long j;
    unsigned long size;
    d = c->desc;
    g_8c527644.x48 = c->x34;
    base = c->x2c;
    size = c->x30;
    base = (base + 31) & ~31;
    size = size - (base & 31);
    if (c->x4 & 0x10) {
        g_8c527644.x30 = d->x14 = 1;
    } else {
        g_8c527644.x30 = d->x14 = c->x28;
        size = (size / c->x28) & ~31;
    }
    for (i = 0; i < g_8c527644.x30; i++) {
        g_8c527644.x150[i] = (unsigned long)g_8c527644.x170[i].r[0].w;
        for (j = 0; j < c->x34; j = j + 1) {
            for (k = 0; k < 5; k++) {
                g_8c527644.x170[i].r[j].w[k] = 0;
            }
        }
    }
    if (c->x4 & 0x40) {
        g_8c527644.x7d0 = 1;
        for (j = 0; j < c->x34; j++) {
            g_8c527644.x710[j] = c->pass[j].xc;
            for (k = 0; k < 5; k++) {
                f[k] = 0.0f;
            }
            for (k = 0; k < 5; k++) {
                if (c->x4 & 0x10) {
                    if (c->pass[j].xc != k) {
                        f[k] = c->pass[j].f[k];
                    }
                } else {
                    f[k] = c->pass[j].f[k];
                }
            }
            addr = c->pass[j].x4;
            len = c->pass[j].x8;
            if (!(c->x4 & 0x10)) {
                len = len / c->x28;
            }
            len &= ~31;
            for (k = 0; k < 5; k++) {
                g_8c527644.x730[j][k] = (unsigned long)(f[k] * (float)len / 100.0f) & ~31;
            }
            for (i = 0; i < g_8c527644.x30; i++) {
                for (k = 0; k < 5; k++) {
                    if ((c->x4 & 0x10) && k == c->pass[j].xc) {
                        g_8c527644.x170[i].r[j].w[k] = 0x10000000;
                    } else {
                        g_8c527644.x170[i].r[j].w[k] = addr;
                        addr += g_8c527644.x730[j][k];
                    }
                }
            }
            for (k = 0; k < 5; k++) {
                g_8c527644.xb0[j][k] = g_8c527644.x170[0].r[j].w[k];
            }
        }
    } else {
        g_8c527644.x7d0 = 0;
        for (k = 0; k < 5; k++) {
            f[k] = 0.0f;
        }
        for (j = 0; j < c->x34; j++) {
            g_8c527644.x710[j] = c->pass[j].xc;
            for (k = 0; k < 5; k++) {
                if (c->x4 & 0x10) {
                    if (c->pass[j].xc != k) {
                        f[k] += c->pass[j].f[k];
                    }
                } else {
                    f[k] += c->pass[j].f[k];
                }
            }
        }
        for (p = f; p < &f[5]; p++) {
            *p /= (float)c->x34;
        }
        if (0.0f) { g_8c527644.x710[j] = 1; }
        for (i = 0; i < g_8c527644.x30; i++) {
            for (k = 0; k < 5; k++) {
                if ((c->x4 & 0x10) && c->pass[0].xc == k) {
                    if (0) { size += size; }
                    if (0.0f) { g_8c527644.xb0[0][k] = base; }
                    g_8c527644.x170[i].r[0].w[k] = 0x10000000;
                    g_8c527644.x170[i].r[1].w[k] = base;
                    g_8c527644.x670[i][k] = base;
                    len = (unsigned long)(f[k] * (float)size / 100.0f) & ~31;
                    g_8c527644.x730[0][k] = len;
                    base += len;
                } else {
                    g_8c527644.x170[i].r[0].w[k] = base;
                    g_8c527644.x670[i][k] = base;
                    len = (unsigned long)(f[k] * (float)size / 100.0f) & ~31;
                    g_8c527644.x730[0][k] = len;
                    base += len;
                }
            }
        }
        for (k = 0; k < 5; k++) {
            g_8c527644.xb0[0][k] = g_8c527644.x170[0].r[0].w[k];
        }
    }
    return 0;
}

int fn_8c0da538(int n, int a, unsigned long *out);
unsigned long fn_8c0c87f2(unsigned long n);
int kmyAllocateFrameBuffer(unsigned long n, unsigned long *a, unsigned long *b);
int fn_8c0c870a(unsigned long a);
unsigned long fn_8c0c863e(unsigned long a);

int fn_8c0cd844(void)
{
    g_8c527644.x808 = 0;
    g_8c527644.x80c = 0;
    fn_8c0da538(7, 0, &g_8c527644.x810);
    fn_8c0da538(8, 0, &g_8c527644.x814);
    if (g_8c527644.x14 != 0) {
        g_8c527644.x814--;
    }
    return 0;
}

int fn_8c0cd882(KmFb *p)
{
    KmGlobal *g;
    unsigned long half;

    g = &g_8c527644;
    g->x7fc = p->x14;
    if (g->x7f8 == 0x1000000) {
        half = g->x7f8 >> 1;
        if (g->x7fc < half) {
            g->x7fc = half;
        }
    }
    g->x804 = fn_8c0c87f2(g->x18) * ((p->xc + 1) & ~1);
    if (g->x7fc + g->x804 >= g->x7f8) {
        g->x7fc = g->x7f8 - g->x804 - 0x40000;
    }
    g->x800 = g->x7f8 - g->x804 - g->x7fc;
    return 0;
}

int fn_8c0cd930(KmFb *p)
{
    KmGlobal *g;
    unsigned long size;
    unsigned long a;
    unsigned long b;

    g = &g_8c527644;
    size = fn_8c0c87f2(g->x18);
    kmyAllocateFrameBuffer(size, &a, &b);
    fn_8c0c870a(g->x7e0[0]);
    fn_8c0c870a(g->x7e0[1]);
    g->x7e0[0] = fn_8c0c863e(a);
    g->x7e0[1] = fn_8c0c863e(b);
    p->surf[0]->x1c = a;
    p->surf[0]->x14 = size;
    if (p->xc > 1) {
        p->surf[1]->x1c = b;
        p->surf[1]->x14 = size;
    }
    if ((p->x4 & 2) == 0 && p->xc > 2) {
        kmyAllocateFrameBuffer(size, &a, &b);
        fn_8c0c870a(g->x7e0[2]);
        fn_8c0c870a(g->x7e0[3]);
        g->x7e0[2] = fn_8c0c863e(a);
        g->x7e0[3] = fn_8c0c863e(b);
        p->surf[2]->x1c = a;
        p->surf[2]->x14 = size;
        if (p->xc > 3) {
            p->surf[3]->x1c = b;
            p->surf[3]->x14 = size;
        }
    }
    return 0;
}

int fn_8c0cda0e(KmFb *p)
{
    KmDesc *d;
    volatile unsigned long t;

    d = p->desc;
    g_8c527644.x40 = 0;
    g_8c527644.x3c = 0;
    g_8c527644.x38 = 0;
    g_8c527644.x44 = 0;
    g_8c527644.x34 = 0;
    g_8c527644.x4c = 0;
    d->x0 = g_8c527644.xb0;
    d->x10 = g_8c527644.xb0;
    t = (unsigned long)&g_8c527644.x70;
    d->x4 = (void *)(t & ~31);
    d->x8 = &g_8c527644.x34;
    d->xc = g_8c527644.x150;
    d->x18 = p->pass;
    return 0;
}

int fn_8c0cda5a(KmFb *p)
{
    unsigned long tab[6] = {1, 1, 1, 1, 2, 3};
    KmFbSurf *s;
    unsigned long n;
    unsigned long i;

    if (p->x4 & 2) {
        n = 2;
    } else {
        n = p->xc;
    }
    for (i = 0; i < n; i++) {
        s = p->surf[i];
        s->x0 = 1;
        s->x8 = g_8c527644.x18;
        s->x4 = tab[g_8c527644.x18];
        s->x18 = 0;
        if (g_8c527644.x2c != 0) {
            s->x18 |= 1;
        }
        fn_8c0da538(7, 0, &s->xc);
        fn_8c0da538(8, 0, &s->x10);
    }
    return 0;
}

int fn_8c0cdb1c(KmFb *p)
{
    if ((p->x4 & 2) || g_8c527644.x28 != 0) {
        if (p->xc != 2 || (p->x4 & 0x20)) {
            return 0xeeee;
        }
    }
    return 0;
}
