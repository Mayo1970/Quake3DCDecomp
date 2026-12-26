/* Kamui2 texture format encoding and size calculation (0xbdb54..0xbe14c). */
#define get_imask() _builtin_get_imask()
#define set_imask(m) _builtin_set_imask(m)
#define prefetch(p) _builtin_prefetch(p)

#define TCNT0 (*(volatile unsigned long *)0xffd8000c)
#define QACR0 (*(volatile unsigned long *)0xff000038)
#define QACR1 (*(volatile unsigned long *)0xff00003c)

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
    unsigned long x1cc[25];
};

typedef struct {
    unsigned long count[3];
    unsigned long used[3];
    unsigned long pend[3];
    unsigned long lock[3];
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
    unsigned long x170[8][8][5];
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

typedef struct {
    unsigned long x0;
    unsigned long x4;
    unsigned long x8[2];
    float x10;
    unsigned long x14[25];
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
    unsigned long (**xc)[5];
    char pad10[0x18 - 0x10];
    struct {
        char pad00[0x0c];
        unsigned long xc;
    } *x18;
} KmList;

typedef void (*KmFunc)(void);

extern KmGlobal g_8c527644;
extern volatile KmRes g_8c527fb8;
extern volatile KmReg g_8c52b360;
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
int fn_8c0da8f8(unsigned long a);
int fn_8c0da238(unsigned long h);
unsigned long kmyGetDMAHANDLE(int a);
int fn_8c0db448(unsigned long d, unsigned long h, unsigned long a, unsigned long n, unsigned long b, unsigned long m);
void fn_8c0db2d8(unsigned long d, KmFunc f);
void fn_8c0db308(unsigned long d, unsigned long a);
unsigned long fn_8c0db00e(unsigned long d);
int fn_8c0db7cc(void);
void fn_8c0caf52(void);
int fn_8c0da9dc(unsigned long *a);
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
int fn_8c0cbe5c(void *volatile a);
int fn_8c0cc222(void *a);
void fn_8c0cca44(unsigned long *p);
KmQue *fn_8c0cb9ac(void);
KmQue *fn_8c0cb9d8(void);
KmQue *fn_8c0cb922(void);


typedef struct {
    unsigned long x0;
    unsigned long x4;
    unsigned long x8;
    unsigned long xc;
    unsigned long x10;
    unsigned long x14;
    unsigned long x18;
} KmTex;

int fn_8c0cdb54(int n)
{
    int r;

    r = 1;
    while (r < n) {
        r <<= 1;
    }
    return r;
}

void fn_8c0cdf2a(KmTex *t);

int fn_8c0cdb64(KmTex *t, unsigned long w, unsigned long h, unsigned long type)
{
    int ret;
    unsigned long bits;
    unsigned long fmt;
    unsigned long col;

    ret = 0;
    bits = 0;
    fmt = type & 0xff00;
    col = type & 0xff;
    if (fmt == 0x1000 || fmt == 0x1100) {
        t->x0 = 3;
    } else {
        t->x0 = 2;
    }
    if (fmt == 0x500 || fmt == 0x600 || fmt == 0x3000 || fmt == 0x3100) {
        t->x4 = 1;
        t->x8 = 0x28000000;
    } else if (fmt == 0x700 || fmt == 0x800 || fmt == 0x4000 || fmt == 0x4100) {
        t->x4 = 1;
        t->x8 = 0x30000000;
    } else {
        t->x4 = 1;
        switch (col) {
        case 0:
            t->x8 = 0;
            break;
        case 1:
            t->x8 = 0x8000000;
            break;
        case 2:
            t->x8 = 0x10000000;
            break;
        case 3:
            t->x8 = 0x18000000;
            break;
        case 4:
            t->x8 = 0x20000000;
            break;
        default:
            ret = 4;
            break;
        }
    }
    t->xc = w;
    t->x10 = h;
    if (fmt == 0xb00) {
        w = fn_8c0cdb54(w);
        h = fn_8c0cdb54(h);
    }
    switch (w) {
    case 8:
        break;
    case 16:
        bits = 8;
        break;
    case 32:
        bits = 16;
        break;
    case 64:
        bits = 24;
        break;
    case 128:
        bits = 32;
        break;
    case 256:
        bits = 40;
        break;
    case 512:
        bits = 48;
        break;
    case 1024:
        bits = 56;
        break;
    default:
        ret = 4;
        break;
    }
    switch (h) {
    case 8:
        break;
    case 16:
        bits |= 1;
        break;
    case 32:
        bits |= 2;
        break;
    case 64:
        bits |= 3;
        break;
    case 128:
        bits |= 4;
        break;
    case 256:
        bits |= 5;
        break;
    case 512:
        bits |= 6;
        break;
    case 1024:
        bits |= 7;
        break;
    default:
        ret = 4;
        break;
    }
    if (fmt != 0x900 && fmt != 0xb00 && fmt != 0xd00 && fmt != 0x500 && fmt != 0x700 && w != h) {
        ret = 4;
    }
    t->x18 = 0;
    if (fmt == 0xf00 || fmt == 0x200 || fmt == 0x1200 || fmt == 0x400 || fmt == 0x1100 ||
        fmt == 0x600 || fmt == 0x800 || fmt == 0x3100 || fmt == 0x4100) {
        t->x18 |= 0x80000000;
    }
    if (fmt == 0x1200) {
        t->x18 |= 0x100;
    }
    if (fmt == 0xb00 || fmt == 0x900) {
        t->x18 |= 0x4000000;
    }
    if (fmt == 0x300 || fmt == 0x400 || fmt == 0x1000 || fmt == 0x1100 || fmt == 0x3000 ||
        fmt == 0x3100 || fmt == 0x4000 || fmt == 0x4100) {
        t->x18 |= 0x40000000;
    }
    if (fmt == 0xb00) {
        t->x18 |= 0x2000000;
    }
    if (fmt == 0x500 || fmt == 0x600 || fmt == 0x700 || fmt == 0x800) {
        t->x18 |= 0x8000;
    }
    t->x18 |= bits;
    fn_8c0cdf2a(t);
    return ret;
}

int fn_8c0cde4a(int w, int h)
{
    if (w >= h) {
        w = h;
    }
    switch (w) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 8:
        return 3;
    case 16:
        return 4;
    case 32:
        return 5;
    case 64:
        return 6;
    case 128:
        return 7;
    case 256:
        return 8;
    case 512:
        return 9;
    case 1024:
        return 10;
    }
    return 3;
}

int fn_8c0cded8(KmTex *t)
{
    switch (t->xc) {
    case 8:
        if (t->x18 & 0x80000000) {
            return 2;
        }
        return 1;
    case 16:
        if (t->x18 & 0x80000000) {
            return 4;
        }
        return 3;
    case 32:
        if (t->x18 & 0x80000000) {
            return 6;
        }
        break;
    case 64:
        if (t->x18 & 0x80000000) {
            return 8;
        }
        return 7;
    }
    return 5;
}

unsigned long fn_8c0cdf6e(KmTex *t);
unsigned long fn_8c0cdfc0(KmTex *t);
unsigned long fn_8c0ce046(KmTex *t);
unsigned long fn_8c0ce0b2(KmTex *t);

void fn_8c0cdf2a(KmTex *t)
{
    unsigned long size;

    if ((t->x0 & 0xffff) == 3) {
        size = fn_8c0ce0b2(t);
    } else if (t->x18 & 0x40000000) {
        size = fn_8c0cdfc0(t);
    } else if (t->x18 & 0x8000) {
        size = fn_8c0ce046(t);
    } else {
        size = fn_8c0cdf6e(t);
    }
    t->x14 = size;
}

unsigned long fn_8c0cdf6e(KmTex *t)
{
    unsigned long w;
    unsigned long h;
    unsigned long size;
    unsigned long m;

    w = t->xc;
    h = t->x10;
    size = w * h;
    if (t->x18 & 0x80000000) {
        w >>= 1;
        h >>= 1;
        m = (w < h) ? w : h;
        while (m > 1) {
            size += w * h;
            w >>= 1;
            h >>= 1;
            m >>= 1;
        }
        if (w == h) {
            size += 4;
        } else {
            size += w * h;
        }
    }
    if (t->x4 == 1) {
        size <<= 1;
    } else {
        size <<= 2;
    }
    return size;
}

unsigned long fn_8c0cdfc0(KmTex *t)
{
    unsigned long w;
    unsigned long h;
    unsigned long size;
    unsigned long m;

    w = t->xc >> 1;
    h = t->x10 >> 1;
    size = w * h;
    if (t->x18 & 0x80000000) {
        w >>= 1;
        h >>= 1;
        m = (w < h) ? w : h;
        while (m > 1) {
            size += w * h;
            w >>= 1;
            h >>= 1;
            m >>= 1;
        }
        if (w == h) {
            size += 2;
        } else {
            size += w * h;
        }
        size += 10;
    } else if (t->xc == 8 && t->x10 == 8) {
        size += 16;
    }
    if (t->x8 == 0x30000000) {
        size >>= 1;
    } else if (t->x8 == 0x28000000) {
        size >>= 2;
    }
    size += 0x800;
    return size;
}

unsigned long fn_8c0ce046(KmTex *t)
{
    unsigned long w;
    unsigned long h;
    unsigned long size;
    unsigned long m;

    w = t->xc;
    h = t->x10;
    size = w * h;
    if (t->x18 & 0x80000000) {
        w >>= 1;
        h >>= 1;
        m = (w < h) ? w : h;
        while (m > 1) {
            size += w * h;
            w >>= 1;
            h >>= 1;
            m >>= 1;
        }
        if (w == h) {
            size += 1;
        } else {
            size += w * h;
        }
        if (t->x8 == 0x28000000) {
            size += 43;
        } else {
            size += 11;
        }
    }
    if (t->x8 == 0x28000000) {
        if (size == 1) {
            size = 1;
        } else {
            size >>= 1;
        }
    }
    return size;
}

const unsigned long kmtex_CodebookSize[7] = {0, 0, 0, 0x80, 0x80, 0x100, 0x400};
const unsigned long kmtex_CodebookSizeMM[7] = {0, 0, 0, 0x80, 0x80, 0x200, 0x800};
const unsigned long kmtex_MapSize2[11] = {
    0, 0, 0, 0xac, 0x2ac, 0xaac, 0x2aac, 0xaaac, 0x2aaac, 0xaaaac, 0x2aaaac
};
const unsigned long kmtex_VQsize[11] = {
    0, 1, 4, 0x10, 0x40, 0x100, 0x400, 0x1000, 0x4000, 0x10000, 0x40000
};
const unsigned long kmtex_VQMMsize[11] = {
    1, 2, 6, 0x16, 0x56, 0x156, 0x556, 0x1556, 0x5556, 0x15556, 0x55556
};

typedef struct {
    unsigned long w;
    unsigned long h;
} KmDim;

unsigned long fn_8c0ce0b2(KmTex *t)
{
    volatile KmDim dim;
    unsigned long w;
    unsigned long h;
    unsigned long size;
    unsigned long m;
    int lvl;

    w = t->xc;
    dim.w = w;
    w >>= 1;
    h = t->x10;
    dim.h = h;
    h = h >> 1;
    size = w * h;
    lvl = fn_8c0cde4a(dim.w, dim.h);
    if (t->x18 & 0x80000000) {
        w >>= 1;
        h >>= 1;
        m = (w < h) ? w : h;
        while (m > 1) {
            size += w * h;
            w >>= 1;
            h >>= 1;
            m >>= 1;
        }
        if (w == h) {
            size += 2;
        } else {
            size += w * h;
        }
        size += 10;
        size += kmtex_CodebookSizeMM[lvl];
    } else {
        size += kmtex_CodebookSize[lvl];
    }
    return size;
}
