/* Kamui2 (0xa8568): applies the system configuration. The dead blocks set SHC's register choice for the call
   addresses. */
typedef struct {
    char pad00[0x14];
    unsigned long size;
    char pad18[0x1c - 0x18];
    unsigned long addr;
} KmSurf;

typedef struct {
    unsigned long size;
    unsigned long flags;
    KmSurf **surfs;
    unsigned long nsurfs;
    unsigned long x10;
    unsigned long x14;
    int x18;
    unsigned long x1c;
    unsigned long x20;
    unsigned long x24;
    unsigned long x28;
} KmConfig;

typedef struct {
    unsigned long w[5];
} KmSlot;

typedef struct {
    char pad00[0x28];
    unsigned long x28;
    unsigned long x2c;
    char pad30[0x48 - 0x30];
    unsigned long x48;
    char pad4c[0x7d8 - 0x4c];
    unsigned long x7d8[2];
    unsigned long x7e0[5];
    unsigned long x7f4;
    unsigned long x7f8;
    char pad7fc[0x82c - 0x7fc];
    unsigned long x82c;
    unsigned long x830;
    unsigned long x834;
    unsigned long x838;
    char pad83c[0x854 - 0x83c];
    KmSlot x854[8];
    char pad8f4[0x93c - 0x8f4];
    unsigned long x93c;
    char pad940[0x960 - 0x940];
    unsigned long x960;
} KmGlobal;

typedef struct {
    unsigned long x00;
    unsigned long x04;
    unsigned long x08;
    char pad0c[0x11b4 - 0x0c];
    unsigned long x11b4[2];
    unsigned long x11bc[16];
    unsigned long x11fc;
} KmQueue;

extern KmGlobal g_8c527644;
extern volatile KmQueue g_8c527fb8;

int fn_8c0cdb1c(KmConfig *c);
int fn_8c0c918c(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);
int kmyEnableASyncCopy(int on);
int fn_8c0ca34c(int on, unsigned long n);
void fn_8c0cb7d8(void);
int fn_8c0cd882(KmConfig *c);
int fn_8c0cd030(KmConfig *c);
int fn_8c0cd930(KmConfig *c);
int fn_8c0cd326(KmConfig *c);
int fn_8c0cda0e(KmConfig *c);
int fn_8c0cda5a(KmConfig *c);
int fn_8c0cd844(void);
void kmyZeroMemory(unsigned long dst, unsigned long n);
int fn_8c0c875a(unsigned long a, unsigned long b);

int fn_8c0b8568(KmConfig *c)
{
    unsigned long i;
    unsigned long j;

    fn_8c0cdb1c(c);
    if (c->flags & 0x100) {
        g_8c527644.x960 = 1;
    } else {
        g_8c527644.x960 = 0;
    }
    fn_8c0c918c(g_8c527644.x7f8, c->x18, c->x20, c->x1c, c->x20 + (unsigned long)c->x18 * 24 / 4 * 4);
    if (c->flags & 0x100000) {
        kmyEnableASyncCopy(1);
    } else {
        kmyEnableASyncCopy(0);
    }
    if (c->flags & 2) {
        g_8c527644.x2c = 1;
        fn_8c0ca34c(1, c->x10);
    } else {
        g_8c527644.x2c = 0;
        fn_8c0ca34c(0, 0);
    }
    fn_8c0cb7d8();
    fn_8c0cd882(c);
    if (0.0f) {
        j = 0;
    }
    fn_8c0cd030(c);
    if (0.0f) {
        j = 0;
    }
    fn_8c0cd930(c);
    if (0.0f) {
        j = 0;
    }
    fn_8c0cd326(c);
    if (0.0f) {
        j = 0;
    }
    fn_8c0cda0e(c);
    if (0.0f) {
        j = 0;
    }
    fn_8c0cda5a(c);
    if (0.0f) {
        j = 0;
    }
    fn_8c0cd844();
    for (i = 0; i < 2; i++) {
        g_8c527fb8.x11b4[i] = g_8c527644.x7d8[i];
    }
    for (i = 0; i < c->nsurfs; i++) {
        g_8c527fb8.x11bc[i] = g_8c527644.x7e0[i];
        if (c->flags & 1) {
            kmyZeroMemory(c->surfs[i]->addr + 0xa5000000, c->surfs[i]->size);
        }
    }
    g_8c527644.x82c = 30;
    g_8c527644.x7f4 = 0;
    g_8c527fb8.x00 = c->x28;
    g_8c527fb8.x04 = 2;
    g_8c527fb8.x08 = c->nsurfs;
    g_8c527fb8.x11fc = g_8c527644.x48;
    g_8c527644.x830 = 0;
    g_8c527644.x834 = 0;
    g_8c527644.x838 = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 5; j++) {
            g_8c527644.x854[i].w[j] = 0;
        }
    }
    if (g_8c527644.x2c != 0 || g_8c527644.x28 != 0) {
        fn_8c0c875a(g_8c527fb8.x11bc[0], g_8c527fb8.x11bc[1]);
    }
    g_8c527644.x93c = 1;
    return 0;
}
