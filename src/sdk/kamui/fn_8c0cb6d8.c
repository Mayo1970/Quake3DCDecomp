/* Kamui2 render queue (0xbb6d8..0xbd030).
   The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */
#define get_imask() _builtin_get_imask()
#define set_imask(m) _builtin_set_imask(m)
#define prefetch(p) _builtin_prefetch(p)

#define TCNT0 (*(volatile unsigned long *)0xffd8000c)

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
    unsigned long a;
    unsigned long b;
    unsigned long c;
} KmTri;

typedef struct {
    KmTri count;
    KmTri used;
    KmTri pend;
    KmTri lock;
    KmQue slot[8];
    unsigned long x0;
    unsigned long x4[2];
    KmSurf *xc[4];
    unsigned long x1c[4];
    KmQue *cur;
    unsigned long x30;
    KmQue *x34;
    KmQue *x38;
    unsigned long x3c;
    unsigned long x40;
    KmQue *x44;
    long x48;
    unsigned long x4c;
    unsigned long x50;
    unsigned long x54;
    unsigned long x58;
    unsigned long x5c;
    unsigned long x60;
    unsigned long x64;
} KmRes;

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
    unsigned long x8[2];
    float x10;
    KmRegs x14;
    unsigned long x78;
} KmReg;

typedef struct {
    unsigned long *x0;
    char pad04[0x08 - 0x04];
    struct {
        char pad00[0x0c];
        unsigned long xc;
        unsigned long x10;
    } *x8;
    KmListBuf **xc;
    char pad10[0x18 - 0x10];
    struct {
        char pad00[0x0c];
        unsigned long xc;
    } *x18;
} KmList;

typedef void (*KmFunc)(void);

void _builtin_prefetch(void *p);

/* 32 zero bytes at the start of section DSG32; invented name. */
extern unsigned long kmy_zero_block[8];
extern KmGlobal g_8c527644;
extern volatile KmRes g_8c527fb8;
extern KmReg g_8c52b360;
extern volatile KmRes *volatile g_8c10f960;

int fn_8c0ca1c4(int n);
int kmWaitVBlank(void);
int kmyMoveParameterBoundary(unsigned long h, int a, unsigned long b);
int fn_8c0dc19c(void);
int fn_8c0cb578(unsigned long a, unsigned long b);
int fn_8c0c870a(unsigned long a);
int fn_8c0c7e80(int n, KmFunc f, void *arg);
int kmySetDMAErrorCallback(int n, KmFunc f);
int kmyResetRenderer(void);
int fn_8c0c83f4(unsigned long a);
int kmySetRenderBpp(unsigned long h, unsigned long a);
int fn_8c0db30c(void *a);
int kmyGetNativeBufferStatus(unsigned long h, unsigned long *a);
int fn_8c0db49c(unsigned long h);
int kmyQueryFinishDMA(unsigned long a);
int fn_8c0da238(unsigned long h);
unsigned long kmyGetDMAHANDLE(int a);
int fn_8c0db448(unsigned long d, unsigned long h, unsigned long a, unsigned long n, unsigned long b, unsigned long m);
int fn_8c0db2d8(unsigned long d, KmFunc f);
int fn_8c0db308(unsigned long d, unsigned long a);
unsigned long fn_8c0db00e(unsigned long d);
int fn_8c0db7cc(void);
void fn_8c0caf52(void);
int fn_8c0da9dc(KmRegs *a);
int kmySetDitherMode(unsigned long h, unsigned long a);
int kmySetPixelClippingX(unsigned long h, unsigned long a, unsigned long b);
int kmySetPixelClippingY(unsigned long h, unsigned long a, unsigned long b);
int fn_8c0db40c(unsigned long h, KmFunc f);
void fn_8c0c80ca(unsigned long h);
int fn_8c0c7e28(int a);
int fn_8c0dc058(unsigned long a, unsigned long h);
unsigned long fn_8c0db090(void);
int kmySetFlickerFilterMode(unsigned long h, unsigned long a);
int fn_8c0db538(unsigned long h, KmSurf *s);
int fn_8c0ca394(unsigned long h, unsigned long a);
int fn_8c0db60c(unsigned long h, unsigned long a, unsigned long b);
int fn_8c0c875a(KmSurf *a, KmSurf *b);

int fn_8c0ccf6c(int a);
int fn_8c0cbd70(void);
int fn_8c0cbcae(void);
void fn_8c0cb6d8(void);
void fn_8c0cb724(void);
int fn_8c0cbe5c(void *a);
int fn_8c0cc222(void *a);
void fn_8c0cca44(unsigned long *p);
KmQue *fn_8c0cb9ac(void);
KmQue *fn_8c0cb9d8(void);
KmQue *fn_8c0cb922(void);

#pragma inline(fn_8c0cba04, fn_8c0cba8e, fn_8c0cbaa6, fn_8c0cbb22, fn_8c0cbb50, fn_8c0cbb7e)

void fn_8c0cb6d8(void)
{
    KmGlobal *g;
    KmQue *q;

    if ((q = fn_8c0cb9ac()) != 0) {
        do {
            if (q->state == 3) {
                kmyMoveParameterBoundary(q->handle, 0, 0x2000);
                break;
            }
            q = q->next;
        } while (q != 0);
    }
    g = &g_8c527644;
    g->x834++;
    g->x95c = 3;
    fn_8c0ca1c4(8);
}

void fn_8c0cb724(void)
{
    KmGlobal *g;
    KmQue *q;

    if ((q = fn_8c0cb9ac()) != 0) {
        do {
            if (q->state == 3) {
                kmyMoveParameterBoundary(q->handle, 1, 0x8000);
                break;
            }
            q = q->next;
        } while (q != 0);
    }
    g = &g_8c527644;
    g->x838++;
    g->x95c = 3;
    fn_8c0ca1c4(8);
}

int fn_8c0cb770(void)
{
    unsigned long i;

    if (g_8c527fb8.x64 != 0) {
        kmWaitVBlank();
        g_8c527fb8.x64 = 0;
    }
    for (i = 0; i < 8; i++) {
        if (g_8c527fb8.slot[i].used != 0) {
            return 0xeeee;
        }
    }
    return 0;
}

void fn_8c0cb7d8(void)
{
    unsigned long i;

    if (g_8c10f960 == 0) {
        g_8c10f960 = &g_8c527fb8;
        for (i = 0; i < 2; i++) {
            g_8c527644.x7d8[i] = 0;
        }
        for (i = 0; i < 4; i++) {
            g_8c527644.x7e0[i] = 0;
        }
    } else {
        fn_8c0dc19c();
        for (i = 0; i < 2; i++) {
            if (g_8c527644.x7d8[i] != 0) {
                fn_8c0cb578(g_8c527644.x7d4, g_8c527644.x7d8[i]);
            }
        }
        for (i = 0; i < 4; i++) {
            g_8c527fb8.x1c[i] = -1;
            if (g_8c527644.x7e0[i] != 0) {
                fn_8c0c870a(g_8c527644.x7e0[i]);
            }
        }
    }
    g_8c527fb8.x30 = 0;
    g_8c527fb8.x3c = 0;
    g_8c527fb8.x40 = -1;
    g_8c527fb8.used.a = 0;
    g_8c527fb8.used.b = 0;
    g_8c527fb8.used.c = 0;
    g_8c527fb8.pend.a = 0;
    g_8c527fb8.pend.b = 0;
    g_8c527fb8.pend.c = 0;
    g_8c527fb8.lock.a = 0;
    g_8c527fb8.lock.b = 0;
    g_8c527fb8.lock.c = 0;
    g_8c527fb8.x50 = 0;
    g_8c527fb8.x54 = 0;
    g_8c527fb8.x5c = 0;
    for (i = 0; i < 8; i++) {
        g_8c527fb8.slot[i].used = 0;
        g_8c527fb8.slot[i].prev = 0;
        g_8c527fb8.slot[i].next = 0;
    }
    g_8c527fb8.x34 = 0;
    g_8c527fb8.x38 = 0;
    g_8c527fb8.x60 = 0;
    fn_8c0c7e80(20, (KmFunc)fn_8c0cbd70, 0);
    fn_8c0c7e80(29, (KmFunc)fn_8c0cbcae, 0);
    if (0.0f) { i = 0; }
    if (0.0f) { i = 0; }
    kmySetDMAErrorCallback(0, fn_8c0cb6d8);
    kmySetDMAErrorCallback(1, fn_8c0cb724);
}

KmQue *fn_8c0cb922(void)
{
    unsigned long i;

    for (i = 0; i < 8; i++) {
        if (g_8c527fb8.slot[i].used == 0) {
            return (KmQue *)&g_8c527fb8.slot[i];
        }
    }
    return 0;
}

KmQue *fn_8c0cb9ac(void)
{
    unsigned long i;

    for (i = 0; i < 8; i++) {
        if (g_8c527fb8.slot[i].used == 1 && g_8c527fb8.slot[i].prev == 0) {
            return (KmQue *)&g_8c527fb8.slot[i];
        }
    }
    return 0;
}

KmQue *fn_8c0cb9d8(void)
{
    unsigned long i;

    for (i = 0; i < 8; i++) {
        if (g_8c527fb8.slot[i].used == 1 && g_8c527fb8.slot[i].next == 0) {
            return (KmQue *)&g_8c527fb8.slot[i];
        }
    }
    return 0;
}

unsigned long fn_8c0cba04(unsigned long n)
{
    unsigned long p;

    p = g_8c527fb8.pend.a;
    if (p != 0) {
        g_8c527fb8.pend.a = 0;
        g_8c527fb8.lock.a = 1;
        g_8c527fb8.used.a &= ~p;
        g_8c527fb8.lock.a = 0;
    }
    return (g_8c527fb8.used.a >> n) & 1;
}

unsigned long fn_8c0cba32(unsigned long n)
{
    unsigned long p;

    p = g_8c527fb8.pend.b;
    if (p != 0) {
        g_8c527fb8.pend.b = 0;
        g_8c527fb8.lock.b = 1;
        g_8c527fb8.used.b &= ~p;
        g_8c527fb8.lock.b = 0;
    }
    return (g_8c527fb8.used.b >> n) & 1;
}

unsigned long fn_8c0cba60(unsigned long n)
{
    unsigned long p;

    p = g_8c527fb8.pend.c;
    if (p != 0) {
        g_8c527fb8.pend.c = 0;
        g_8c527fb8.lock.c = 1;
        g_8c527fb8.used.c &= ~p;
        g_8c527fb8.lock.c = 0;
    }
    return (g_8c527fb8.used.c >> n) & 1;
}

void fn_8c0cba8e(unsigned long n)
{
    g_8c527fb8.lock.a = 1;
    g_8c527fb8.used.a |= 1 << n;
    g_8c527fb8.lock.a = 0;
}

void fn_8c0cbaa6(unsigned long n)
{
    g_8c527fb8.lock.c = 1;
    g_8c527fb8.used.c |= 1 << n;
    g_8c527fb8.lock.c = 0;
}

void fn_8c0cbaf4(unsigned long n)
{
    g_8c527fb8.lock.b = 1;
    g_8c527fb8.used.b |= 1 << n;
    g_8c527fb8.lock.b = 0;
    if (g_8c527fb8.x64 != 0) {
        g_8c527fb8.x60 = (g_8c527fb8.x60 + 1) & 1;
    }
}

void fn_8c0cbb22(unsigned long n)
{
    if (n < g_8c527fb8.count.a) {
        if (g_8c527fb8.lock.a != 0) {
            g_8c527fb8.pend.a |= 1 << n;
        } else {
            g_8c527fb8.used.a &= ~(1 << n);
        }
    }
}

void fn_8c0cbb50(unsigned long n)
{
    if (n < g_8c527fb8.count.b) {
        if (g_8c527fb8.lock.b != 0) {
            g_8c527fb8.pend.b |= 1 << n;
        } else {
            g_8c527fb8.used.b &= ~(1 << n);
        }
    }
}

void fn_8c0cbb7e(unsigned long n)
{
    if (n < g_8c527fb8.count.c) {
        if (g_8c527fb8.lock.c != 0) {
            g_8c527fb8.pend.c |= 1 << n;
        } else {
            g_8c527fb8.used.c &= ~(1 << n);
        }
    }
}

int fn_8c0cbbac(void)
{
    unsigned long p;
    unsigned long i;

    p = g_8c527fb8.pend.b;
    if (p != 0) {
        g_8c527fb8.pend.b = 0;
        g_8c527fb8.lock.b = 1;
        g_8c527fb8.used.b &= ~p;
        g_8c527fb8.lock.b = 0;
    }
    if (g_8c527fb8.x64 != 0) {
        if ((g_8c527fb8.used.b & (1 << g_8c527fb8.x60)) == 0) {
            return g_8c527fb8.x60;
        }
    } else {
    for (i = 0; i < g_8c527fb8.count.b; i++) {
        if ((g_8c527fb8.used.b & (1 << i)) == 0) {
            return i;
        }
    }
    }
    return -1;
}

void fn_8c0cbc48(void)
{
    unsigned long i;

    if (g_8c527fb8.x30 != 0) {
        g_8c527fb8.x58--;
        if (g_8c527fb8.x58 == 0) {
            g_8c527644.x830++;
            fn_8c0cbd70();
            kmyResetRenderer();
            if (g_8c527644.x82c != 1) {
                for (i = 0; i < 2; i++) {
                    fn_8c0c83f4(g_8c527644.x7d8[i]);
                }
            }
            g_8c527fb8.x58 = g_8c527644.x82c;
        }
    }
}

int fn_8c0cbcae(void)
{
    if (g_8c527fb8.x3c != 0) {
        g_8c527fb8.x48--;
        if (g_8c527fb8.x48 < 0) {
            g_8c527fb8.x44->state = 8;
            fn_8c0cbb7e(g_8c527fb8.x44->res2);
            g_8c527fb8.x44->res2 = -1;
            g_8c527fb8.x3c = 0;
        }
    }
    fn_8c0cbc48();
    fn_8c0ccf6c(1);
    fn_8c0ca1c4(1);
    g_8c527644.x940++;
    return 0;
}

int fn_8c0cbd70(void)
{
    if (g_8c527fb8.x30 == 0) {
        return 0;
    }
    g_8c527644.x914[g_8c527644.x938++] -= TCNT0;
    g_8c527644.x938 &= 7;
    g_8c527fb8.x30 = 0;
    g_8c527fb8.x34->state = 6;
    if (g_8c527fb8.x34->x8 == 0) {
        kmySetRenderBpp(g_8c527fb8.x34->handle, g_8c527644.x18);
    }
    if (g_8c527fb8.x64 == 0) {
        fn_8c0cbb50(g_8c527fb8.x34->res1);
        g_8c527fb8.x34->res1 = -1;
    }
    g_8c527fb8.x38 = g_8c527fb8.x34;
    fn_8c0ccf6c(0);
    fn_8c0ca1c4(0);
    return 0;
}

int fn_8c0cbe5c(void *a)
{
    KmQue *q;
    int n;

    if ((q = fn_8c0cb9ac()) != 0) {
        n = fn_8c0db30c(a);
        g_8c527644.x8f4[n] = g_8c527644.x934 - TCNT0;
        kmyGetNativeBufferStatus(q->handle, &g_8c527644.x83c);
        do {
            if (q->state == 3) {
                fn_8c0cbb22(q->res0);
                q->res0 = -1;
                q->state = 4;
                break;
            }
            q = q->next;
        } while (q != 0);
        fn_8c0ccf6c(0);
        fn_8c0ca1c4(5);
    }
    return 0;
}

int fn_8c0cbef2(KmList *a, unsigned long b)
{
    register KmQue *q;
    register KmQue *p;
    unsigned long n;
    int imask;
    if (g_8c527fb8.count.c == 4 && g_8c527644.x28 != 0) {
        g_8c527fb8.x64 = 1;
    } else {
        g_8c527fb8.x64 = 0;
    }
    while ((q = fn_8c0cb922()) == 0) {
        fn_8c0ca1c4(7);
    }
    n = a->x8->xc;
    q->res0 = -1;
    q->res1 = -1;
    q->res2 = -1;
    g_8c527fb8.x0 = b;
    if (b == 0) {
        while (fn_8c0cba04(n) != 0) {
            fn_8c0ca1c4(7);
        }
        fn_8c0cba8e(n);
        q->state = 1;
        q->res0 = n;
        if (g_8c527644.x82c == 1) {
        }
    } else {
        if (g_8c527644.x82c == 1 && g_8c527644.x954 != 0) {
        }
        while (fn_8c0cba04(n) != 0) {
            fn_8c0ca1c4(7);
        }
        fn_8c0cba8e(n);
        q->res0 = n;
        while ((n = fn_8c0cbbac()) == (unsigned long)-1) {
            fn_8c0ca1c4(7);
        }
        fn_8c0cbaf4(n);
        q->res1 = n;
        q->handle = g_8c527fb8.x4[n];
        q->state = 3;
        fn_8c0db49c(q->handle);
    }
    imask = get_imask();
    set_imask(15);
    if ((p = fn_8c0cb9d8()) != 0) {
        p->next = q;
        q->prev = p;
        q->next = 0;
    } else {
        q->prev = 0;
        q->next = 0;
    }
    q->x4 = 0x7fffffff & g_8c527fb8.x5c;
    q->used = 1;
    set_imask(imask);
    g_8c527fb8.x5c++;
    g_8c527fb8.cur = q;
    return 0;
}

int fn_8c0cc0e2(KmList *a)
{
    KmQue *q;
    unsigned long t;

    if (g_8c527fb8.x0 == 0) {
        return 0;
    }
    q = g_8c527fb8.cur;
    t = a->x8->x10;
    while (kmyQueryFinishDMA(g_8c527fb8.x54) != 0x101) {
        fn_8c0ca1c4(7);
    }
    if (t == 0) {
        fn_8c0db49c(q->handle);
    } else {
        fn_8c0da238(q->handle);
    }
}

int fn_8c0cc152(KmList *a, KmQue *q, unsigned long i, unsigned long j)
{
    unsigned long lo;
    unsigned long hi;
    unsigned long k;

    (void)a;
    if (g_8c527644.x7d0 != 0) {
        lo = g_8c527644.x730[i][j];
        hi = q->xe4[i][j];
    } else {
        lo = 0;
        for (k = 0; k < i; k++) {
            lo += q->xe4[k][j];
        }
        hi = q->xe4[i][j] + lo;
        lo = g_8c527644.x730[0][j] - lo;
    }
    if (hi > g_8c527644.x854[i][j]) {
        g_8c527644.x854[i][j] = hi;
    }
    if (lo < q->xe4[i][j]) {
        g_8c527644.x95c = 2;
        fn_8c0ca1c4(8);
    }
    return 0;
}

int fn_8c0cc222(void *a)
{
    int n;

    n = fn_8c0db30c(a);
    g_8c527644.x8f4[n] = g_8c527644.x934 - TCNT0;
    g_8c527644.x934 = TCNT0;
    return 0;
}

int fn_8c0cc24c(KmList *a)
{
    register unsigned long k;
    unsigned long *p;
    unsigned long first;
    register KmQue *q;
    unsigned long j;
    struct { char pad00[0x0c]; unsigned long xc; unsigned long x10; } *s;
    unsigned long cnt;
    unsigned long d;
    unsigned long last;
    unsigned long r;
    first = a->x18->xc;
    s = (void *)a->x8;
    r = s->x10;
    if (0) { d = s->x10; }
    q = g_8c527fb8.cur;
    q->x184[r] = 0;
    if (g_8c527fb8.x0 == 0) {
        k = 0;
    } else {
        k = first;
        g_8c527644.x934 = TCNT0;
        for (j = k, last = k, cnt = 5; cnt != 0; cnt--) {
            if (q->x184[g_8c527644.x44] & (1 << j)) {
                last = j;
            }
            j = (j + 1) % 5;
        }
    }
    for (cnt = 5; cnt > 0; cnt--) {
        q->xe4[r][k] = a->x0[k] - (q->x44[r][k] = a->xc[a->x8->xc]->r[r].w[k]);
        if (g_8c527fb8.x0 == 0 || k != first) {
            fn_8c0cc152(a, q, r, k);
        }
        if (q->xe4[r][k] != 0) {
            if (g_8c527fb8.x0 == 0) {
                p = (unsigned long *)((a->x0[k] & 0x3ffffff) | 0xe0000000);
                *(unsigned long *)0xff000038 = *(unsigned long *)0xff00003c = (*(unsigned long **)a)[k] >> 24;
                *p = 0;
                prefetch(p);
                a->x0[k] += 32;
                q->xe4[r][k] += 32;
                q->x184[r] |= 1 << k;
            } else {
                if (k != first) {
                    p = (unsigned long *)((a->x0[k] & 0x3ffffff) | 0xe0000000);
                    *(unsigned long *)0xff000038 = *(unsigned long *)0xff00003c = (*(unsigned long **)a)[k] >> 24;
                    *p = 0;
                    prefetch(p);
                    q->xe4[r][k] += 32;
                    q->x184[r] |= 1 << k;
                } else {
                    q->x184[r] |= 1 << k;
                    q->x44[r][k] = (unsigned long)kmy_zero_block;
                    q->xe4[r][k] = 32;
                }
                a->x0[k] += 32;
                if (r != g_8c527fb8.x4c - 1) {
                    while ((d = kmyGetDMAHANDLE(0)) == 0) {
                        fn_8c0ca1c4(7);
                    }
                    fn_8c0db448(d, q->handle, q->x44[r][k], q->xe4[r][k], 0, 1 << k);
                    if (last == k) {
                        fn_8c0db2d8(d, (KmFunc)fn_8c0cc222);
                        fn_8c0db308(d, r);
                    }
                    g_8c527fb8.x54 = fn_8c0db00e(d);
                }
            }
        }
        k++;
        if (k >= 5) {
            k = 0;
        }
    }
    return 0;
}

int fn_8c0cc538(void)
{
    if (g_8c527fb8.x0 != 0 && fn_8c0cbbac() == -1) {
        return 0;
    }
    return 1;
}

unsigned long fn_8c0cc558(unsigned long a, unsigned long b, unsigned long c, KmSurf *s)
{
    unsigned long cnt;
    register KmQue *q;
    unsigned long r;
    unsigned long k;
    unsigned long last;
    unsigned long first;
    unsigned long i;
    unsigned long volatile d;
    q = g_8c527fb8.cur;
    if (g_8c527644.x954 != 0 && b != 0) {
        q->x38 = 1;
    } else {
        q->x38 = 0;
    }
    q->x30 = c;
    q->x8 = a;
    q->x1a4 = g_8c527644.x808;
    q->x1ac = g_8c527644.x810;
    q->x1a8 = g_8c527644.x80c;
    q->x1b0 = g_8c527644.x814;
    q->x1b4.x0 = g_8c527644.x818;
    q->x1b4.x8 = g_8c527644.x820;
    q->x1b4.x4 = g_8c527644.x81c;
    q->x1b4.xc = g_8c527644.x824;
    if ((q->x1c8 = g_8c52b360.x4 & 0x100) != 0) {
        g_8c52b360.x4 &= ~0x100;
        for (i = 0; i < 25; i++) {
            ((unsigned long *)&q->x1cc)[i] = ((unsigned long *)&g_8c52b360.x14)[i];
        }
    }
    if (a == 0) {
        q->x40 = s;
        b = 0;
    }
    q->x28 = g_8c527fb8.x50;
    if (b != 0) {
        q->x18 = 8;
        g_8c527fb8.x50++;
        if (g_8c527fb8.x50 >= g_8c527fb8.count.c) {
            g_8c527fb8.x50 = 0;
        }
        if (g_8c527fb8.x64 != 0) {
            g_8c527fb8.x50 &= 1;
        }
    } else {
        q->x18 = 6;
    }
    q->x2c = g_8c527644.x7f4;
    if (g_8c527fb8.x0 == 0) {
        q->state = 2;
    } else {
        first = g_8c527644.x710[g_8c527644.x48 - 1];
        for (cnt = 5, k = first; cnt != 0; cnt--) {
            if (q->x184[g_8c527644.x48 - 1] & (1 << k)) {
                last = k;
            }
            k = (k + 1) % 5;
        }
        for (cnt = 5, r = first; cnt != 0; cnt--) {
            if (q->x184[g_8c527fb8.x4c - 1] & (1 << r)) {
                while ((d = kmyGetDMAHANDLE(0)) == 0) {
                    fn_8c0ca1c4(7);
                }
                fn_8c0db448(d, q->handle, q->x44[g_8c527fb8.x4c - 1][r], q->xe4[g_8c527fb8.x4c - 1][r], 0, 1 << r);
                if (r == last) {
                    fn_8c0db2d8(d, (KmFunc)fn_8c0cbe5c);
                    fn_8c0db308(d, g_8c527fb8.x4c - 1);
                }
                g_8c527fb8.x54 = fn_8c0db00e(d);
            }
            r = (r + 1) % 5;
        }
    }
    fn_8c0ccf6c(0);
    return q->x4;
}

int fn_8c0cc7d0(KmQue *q)
{
    KmQue *prev;
    KmQue *next;

    if (q->state == q->x18) {
    if (q->res0 != (unsigned long)-1) {
        fn_8c0cbb22(q->res0);
    }
    if (q->res1 != (unsigned long)-1) {
        fn_8c0cbb50(q->res1);
    }
    if (q->res2 != (unsigned long)-1) {
        fn_8c0cbb7e(q->res2);
    }
    q->used = 0;
    prev = q->prev;
    next = q->next;
    if (prev != 0) {
        if (next != 0) {
            prev->next = next;
            next->prev = prev;
        } else {
            prev->next = 0;
        }
    } else if (next != 0) {
        next->prev = 0;
    }
    return 0;
    }
    return 1;
}

int fn_8c0cc89a(KmQue *a)
{
    KmQue *q;
    unsigned long mode;
    unsigned long k;
    unsigned long i;
    unsigned long last[8];
    unsigned long n;
    unsigned long d;
    unsigned long first;
    long j;
    unsigned long r;
    if (0) { mode = 0; }
    if (0) { mode = 1; }
    q = a;
    n = fn_8c0cbbac();
    if (n == (unsigned long)-1) {
        return 0;
    }
    if (0) { last[0] = 1; last[1] = 0; }
    fn_8c0cbaf4(n);
    q->handle = g_8c527fb8.x4[n];
    q->res1 = n;
    q->state = 3;
    for (i = 0; i < g_8c527fb8.x4c; i++) {
        for (j = 4; j >= 0; j--) {
            if (q->x184[i] & (1 << j)) {
                last[i] = j;
                break;
            }
        }
    }
    g_8c527644.x934 = TCNT0;
    for (r = 0; r < g_8c527fb8.x4c; r++) {
        first = 1;
        for (k = 0; i = 5, k < i; k++) {
            if (q->x184[r] & (1 << k)) {
                if (first != 0) {
                    if (r == 0) {
                        mode = 1;
                    } else {
                        if (0.0f) { ((int (*)())mode)(d, r); }
                        first = 2;
                        mode = first;
                    }
                    first = 0;
                } else {
                    mode = 0;
                }
                if (0) { mode = (unsigned long)fn_8c0db2d8; }
                if (0) { q->x184[r] = 2; }
                if (0.0f) { j = 0; }
                d = kmyGetDMAHANDLE(0);
                if (0.0f) { j = 0; }
                fn_8c0db448(d, q->handle, q->x44[r][k], q->xe4[r][k], mode, 1 << k);
                if (k == last[r]) {
                    if (0.0f) { first = k; }
                    mode = (unsigned long)fn_8c0db2d8;
                    if (r == g_8c527fb8.x4c - 1) {
                        ((int (*)())mode)(d, (unsigned long)fn_8c0cbe5c);
                    } else {
                        ((int (*)())mode)(d, (unsigned long)fn_8c0cc222);
                    }
                    mode = (unsigned long)fn_8c0db308;
                    ((int (*)())mode)(d, r);
                }
                mode = (unsigned long)fn_8c0db00e;
                ((int (*)())mode)(d);
            }
        }
        if (0.0f) { j = 0; }
    }
    return 0;
}

void fn_8c0cca44(unsigned long *p)
{
    KmRect *r;
    unsigned long w;
    unsigned long h;

    r = g_8c527644.x828;
    w = r->x8 - r->x0 + 1;
    h = r->xc - r->x4 + 1;
    p[1] = p[0] / h + r->x0;
    p[2] = p[0] % h + g_8c527644.x828->x4;
    if (p[0] == w * h - 1) {
        p[6] = 1;
    }
}

int fn_8c0cca90(KmQue *q)
{
    int r;
    KmSurf *s;
    unsigned long i;
    unsigned long t;
    unsigned long w;

    r = 0xeeee;
    fn_8c0db7cc();
    fn_8c0caf52();
    if (q->x1c8 != 0) {
        g_8c52b360.x0 |= 1;
        g_8c52b360.x10 = q->x1cc.x18;
        fn_8c0da9dc(&q->x1cc);
        for (i = 0; i < 2; i++) {
            g_8c52b360.x8[i] |= 1;
        }
        g_8c52b360.x0 &= ~1;
    }
    if (q->x8 != 0) {
        if (g_8c527fb8.count.c != 1) {
            if (fn_8c0cba60(q->x28) != 0) {
                goto end;
            } else if (g_8c527fb8.x40 == q->x28) {
                goto end;
            }
        }
        if (g_8c527644.x82c == 1) {
            kmyResetRenderer();
        }
        q->x40 = g_8c527fb8.xc[q->x28];
        q->res2 = q->x28;
        if (g_8c527fb8.count.c != 1) {
            fn_8c0cbaa6(q->res2);
        }
        kmySetDitherMode(q->handle, q->x30);
        kmySetPixelClippingX(q->handle, q->x1a4, q->x1ac - 1);
        kmySetPixelClippingY(q->handle, q->x1a8, q->x1b0 - 1);
        if (q->x8 == 2 && g_8c527644.x2c == 0) {
            g_8c527644.x828 = &q->x1b4;
            fn_8c0db40c(q->handle, (KmFunc)fn_8c0cca44);
            fn_8c0c80ca(q->handle);
        }
        if (g_8c527644.x2c != 0 && g_8c527644.x93c != 0) {
            g_8c527644.x93c = 0;
            fn_8c0c7e28(0);
        }
        fn_8c0dc058(q->res1, q->handle);
        g_8c527644.x914[g_8c527644.x938] = TCNT0;
        if (g_8c527644.x28 != 0) {
            q->x34 = g_8c527fb8.x1c[q->x28] = fn_8c0db090();
            kmySetFlickerFilterMode(q->handle, q->x34);
        }
        fn_8c0db538(q->handle, q->x40);
        g_8c527fb8.x34 = q;
        g_8c527fb8.x30 = 1;
        q->state = 5;
        g_8c527fb8.x58 = g_8c527644.x82c;
        r = 0;
    } else {
        if (g_8c527644.x82c == 1) {
            kmyResetRenderer();
        }
        s = q->x40;
        kmySetDitherMode(q->handle, q->x30);
        w = s->xc - 1;
        t = s->x10 - 1;
        kmySetPixelClippingX(q->handle, 0, w);
        kmySetPixelClippingY(q->handle, 0, t);
        kmySetRenderBpp(q->handle, q->x1c4);
        fn_8c0dc058(q->res1, q->handle);
        fn_8c0ca394(q->handle, 0);
        g_8c527644.x914[g_8c527644.x938] = TCNT0;
        if (s->x18 & 0x2000000) {
            w = g_8c52b360.x78;
        } else {
            w = s->xc;
        }
        fn_8c0db60c(q->handle, s->x1c, w);
        fn_8c0ca394(q->handle, g_8c527644.x20);
        g_8c527fb8.x34 = q;
        g_8c527fb8.x30 = 1;
        q->state = 5;
        g_8c527fb8.x58 = g_8c527644.x82c + 10;
        r = 0;
    }
end:
    return r;
}

int fn_8c0ccda4(KmQue *q)
{
    KmGlobal *g;

    g_8c527fb8.x3c = 1;
    g_8c527fb8.x48 = q->x2c;
    g_8c527fb8.x44 = q;
    g_8c527fb8.x40 = q->x28;
    q->state = 7;
    g = &g_8c527644;
    if (g->x28 != 0) {
        fn_8c0c875a(q->x40, q->x40);
    } else if (g->x2c == 0) {
        fn_8c0c875a(q->x40, 0);
    }
    if (g->x93c != 0) {
        g->x93c = 0;
        fn_8c0c7e28(0);
    }
    return 0;
}

void fn_8c0cce10(int a, int b)
{
    long n;

    if (g_8c527fb8.x64 == 0) {
        return;
    }
    if (a == 0) {
        return;
    }
    if (b != 0) {
        if (g_8c527fb8.x38 == 0) {
            return;
        } else {
            fn_8c0cbb50(g_8c527fb8.x38->res1);
            g_8c527fb8.x38->res1 = -1;
        }
    } else {
        if (g_8c527fb8.x30 == 0) {
            if (g_8c527fb8.x34 != 0) {
                if (g_8c527fb8.x34->res2 != (unsigned long)-1) {
                    fn_8c0cbb7e(g_8c527fb8.x34->res2);
                    g_8c527fb8.x34->res2 = -1;
                }
                n = ((g_8c527fb8.x34->x28 + 1) & 1) + 2;
                fn_8c0cbb7e(n);
                g_8c527fb8.x40 = -1;
                g_8c527fb8.x34->x28 = n;
                g_8c527fb8.x3c = 0;
                fn_8c0cca90(g_8c527fb8.x34);
            }
        }
    }
}

int fn_8c0ccf6c(int a)
{
    KmQue *q;
    int done;
    int imask;

    if ((q = fn_8c0cb9ac()) != 0) {
        done = 0;
        imask = get_imask();
        set_imask(15);
        do {
            if (fn_8c0cc7d0(q) != 0) {
                if ((q->state & 1) == 0) {
                    switch (q->state) {
                    case 2:
                        fn_8c0cc89a(q);
                        break;
                    case 4:
                        if (q->x38 == 0 || a == 1) {
                            if (g_8c527fb8.x30 == 0 && fn_8c0cca90(q) == 0) {
                                done = 1;
                            }
                        }
                        break;
                    case 6:
                        if (g_8c527fb8.x3c == 0) {
                            if (a != 0) {
                                fn_8c0ccda4(q);
                            }
                        }
                        break;
                    }
                }
            }
            q = q->next;
        } while (q != 0);
        fn_8c0cce10(a, done);
        set_imask(imask);
    }
    return 0;
}
