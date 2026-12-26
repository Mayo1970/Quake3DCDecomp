/* Kamui2 hardware init (0xbb018): PVR id and revision checks, video cable type, core register setup.
   The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */
typedef struct {
    char pad00[0x14];
    unsigned long x14;
    unsigned long x18;
} KmState;

typedef struct {
    unsigned long x0;
    unsigned long x4;
    KmState *state;
} KmOwner;

typedef struct {
    char pad00[0x0c];
    int (*init)(KmOwner *o);
} KmRegister;

typedef struct {
    char name[16];
    void (*term)(volatile void *a);
    int (*reg)(volatile void *a, volatile void *b, volatile void *c);
} KmDevice;

typedef struct {
    unsigned long rev;
    unsigned long cable;
    unsigned long pad08;
    unsigned long raw;
    unsigned long mode;
} KmHardware;

extern volatile KmDevice g_8c52ac48;
extern volatile char g_8c52ac60[];
extern volatile KmRegister g_8c52aa98;
extern volatile char g_8c52aab0[];
extern volatile KmRegister g_8c52ac6c;
extern volatile KmHardware g_8c52ac84;

int fn_8c0da8c0(volatile void *a, volatile void *b);
int fn_8c0d9e50(unsigned long off, unsigned long val);
unsigned long fn_8c0d9e5a(unsigned long off);
void *memset(void *p, int c, unsigned long n);
int fn_8c0ca51e(KmOwner *o);
int fn_8c0cb02a(KmOwner *o);

int fn_8c0cb018(KmOwner *o)
{
    KmState *s;

    s = o->state;
    if (s != 0) {
        s->x18 = 0;
        s->x14 = 0;
    }
    return 0;
}

int fn_8c0cb02a(KmOwner *o)
{
    KmState *s;

    s = o->state;
    if (s != 0) {
        s->x18 = 0;
        s->x14 = 0;
    }
    return 0;
}

int fn_8c0cb03c(void)
{
    fn_8c0da8c0(&g_8c52ac48, g_8c52ac60);
    g_8c52aa98.init = fn_8c0ca51e;
    (*g_8c52ac48.reg)(&g_8c52ac48, &g_8c52aa98, g_8c52aab0);
    g_8c52ac6c.init = fn_8c0cb02a;
    (*g_8c52ac48.reg)(&g_8c52ac48, &g_8c52ac6c, &g_8c52ac84);
    return 0;
}

int fn_8c0cb076(void)
{
    if (g_8c52ac48.term != 0) {
        (*g_8c52ac48.term)(&g_8c52ac48);
    }
    memset((void *)&g_8c52ac48, 0, 24);
    return 0;
}

int fn_8c0cb09a(void)
{
    volatile unsigned long *tmu;
    unsigned long start;
    volatile int ok;
    unsigned long v;

    tmu = (volatile unsigned long *)0xffd8000c;
    start = *tmu;
    ok = 1;
    while (start - *tmu < 0x3d09) {
        v = fn_8c0d9e5a(0x10c);
        if (v & 0x3ff) {
            ok = 0;
            break;
        }
    }
    if (!ok) {
        while (start - *tmu < 0x3d09) {
            v = fn_8c0d9e5a(0x10c);
            if ((v & 0x3ff) == 0) {
                break;
            }
        }
    }
    return 0;
}

int fn_8c0cb154(unsigned long mode)
{
    unsigned long hi;
    unsigned long rev;
    unsigned long sdram;
    unsigned long clk;
    unsigned long cable;
    unsigned long fb;
    unsigned long z;
    volatile unsigned long id;
    short n;

    clk = 0x0dd18957;
    hi = mode & 0xffff0000;
    sdram = 0;
    z = 0;
    if (0) { sdram += 1; }
    g_8c52ac84.mode = hi;
    id = fn_8c0d9e5a(0);
    rev = fn_8c0d9e5a(4);
    g_8c52ac84.rev = 5;
    if (id != 0x17fd11db || rev == 1) {
        g_8c52ac84.rev = 5;
    } else if (rev >= 17) {
        if (0.0f) { fb += 1; }
        if (0.0f) { g_8c52ac84.raw = g_8c52ac84.mode = n; }
        if (0.0f) { }
        g_8c52ac84.rev = 6;
        sdram = 0x800408;
        if (hi == 0) {
            clk = 0x15d1c951;
        } else {
            clk = 0x15d1c955;
        }
    }
    cable = *(unsigned long *)0xa05f689c;
    g_8c52ac84.raw = cable;
    switch (cable) {
    case 0:
        g_8c52ac84.cable = 0;
        fb = 0;
        break;
    case 1:
        g_8c52ac84.cable = 1;
        fb = 0;
        break;
    case 2:
        g_8c52ac84.cable = 3;
        fb = 0x101;
        break;
    case 4:
    case 5:
    case 6:
        g_8c52ac84.cable = 127;
        fb = 0x10101;
        break;
    case 8:
        g_8c52ac84.cable = 127;
        fb = 0x101;
        break;
    case 9:
        g_8c52ac84.cable = 111;
        fb = 0x101;
        break;
    default:
        g_8c52ac84.cable = 0xef;
        fb = 0x101;
        break;
    }
    fn_8c0d9e50(0xa8, clk);
    fn_8c0d9e50(0xa0, 0x20);
    fn_8c0d9e50(0x08, 0);
    fn_8c0d9e50(0xe4, 3);
    fn_8c0d9e50(0x48, 9);
    fn_8c0cb09a();
    fn_8c0d9e50(0x44, fn_8c0d9e5a(0x44) & 0x800000);
    fn_8c0d9e50(0x5c, 0);
    fn_8c0d9e50(0x68, 0x2800000);
    fn_8c0d9e50(0x6c, 0x1e00000);
    if (g_8c52ac84.rev == 6) {
        fn_8c0d9e50(0x110, 0x93f39);
        fn_8c0d9e50(0x98, sdram);
    } else {
        fn_8c0d9e50(0x110, 0x92039);
    }
    fn_8c0d9e50(0x4c, 0xa0);
    fn_8c0d9e50(0x74, 0);
    fn_8c0d9e50(0x78, 0x3f800000);
    fn_8c0d9e50(0x84, 0);
    fn_8c0d9e50(0x30, fb);
    fn_8c0d9e50(0xb0, 0x7f7f7f);
    fn_8c0d9e50(0xb4, 0x7f7f7f);
    fn_8c0d9e50(0xc0, 0);
    fn_8c0d9e50(0xbc, 0xffffffff);
    fn_8c0d9e50(0x80, 7);
    fn_8c0d9e50(0x88, 0x3727c5a0);
    fn_8c0d9e50(0x8c, 0x1203000);
    fn_8c0d9e50(0x74, 1);
    if (g_8c52ac84.rev != 6) {
        while (1) {
        }
    }
    if (g_8c52ac84.rev == 6) {
        fn_8c0d9e50(0x7c, 0x27df77);
    } else {
        fn_8c0d9e50(0x7c, 0x7df77);
    }
    return 0;
}

unsigned long fn_8c0cb33e(void)
{
    return g_8c52ac84.mode;
}

unsigned long fn_8c0cb344(void)
{
    return g_8c52ac84.rev;
}

unsigned long fn_8c0cb34a(void)
{
    return g_8c52ac84.raw;
}
