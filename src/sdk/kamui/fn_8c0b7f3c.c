/* Kamui2 (0xa7f3c): starts a scene and writes a header to each used vertex list through the store queue. */
typedef struct {
    unsigned long w[5];
} KmRec;

typedef struct {
    KmRec r[8];
} KmSet;

typedef struct {
    char pad00[0x40];
    unsigned long x40;
    char pad44[0xb0 - 0x44];
    KmRec xb0[8];
    char pad150[0x170 - 0x150];
    KmSet x170[2];
    char pad2b0[0x7d8 - 0x2b0];
    unsigned long x7d8;
} KmGlobal;

typedef struct {
    char pad00[0x10];
    unsigned long index;
    char pad14[0x18 - 0x14];
    unsigned long flags;
} KmPass;

typedef struct {
    KmRec *rec;
    unsigned long x04;
    KmPass *pass;
} KmScene;

extern KmGlobal g_8c527644;

int fn_8c0cb5fc(void);
int kmyEnableASyncCopy(int on);
int fn_8c0cc0e2(KmScene *s);
int fn_8c0c912c(unsigned long a, unsigned long index, unsigned long *info);
int kmySeparatePassInfo(unsigned long info, unsigned long *l0, unsigned long *l1, unsigned long *l2,
                         unsigned long *l3, unsigned long *l4);
void _builtin_prefetch(void *p);

int fn_8c0b7f3c(KmScene *s)
{
    unsigned long n;
    unsigned long i;
    unsigned long info;
    int ret;
    unsigned long list[5];

    n = s->pass->index;
    s->rec = &g_8c527644.xb0[n];
    if (s->pass->flags & 4) {
        while (fn_8c0cb5fc() != 0) {
        }
        kmyEnableASyncCopy(0);
    }
    for (i = 0; i < 5; i++) {
        ((unsigned long *)&g_8c527644.xb0[n])[i] = g_8c527644.x170[g_8c527644.x40].r[n].w[i];
    }
    ret = fn_8c0cc0e2(s);
    fn_8c0c912c(g_8c527644.x7d8, s->pass->index, &info);
    kmySeparatePassInfo(info, &list[0], &list[1], &list[2], &list[3], &list[4]);
    for (i = 0; i < 5; i++) {
        if (list[i] != 0) {
            unsigned long *p;
            register unsigned long *sq;
            p = &s->rec->w[i];
            sq = (unsigned long *)(0xe0000000 | (0x3ffffff & *p));
            *(unsigned long *)0xff000038 = *(unsigned long *)0xff00003c = *p >> 24;
            *sq++ = (i << 24) | 0x808c0002;
            *sq++ = 0x80000000;
            *sq++ = 0x20800000;
            _builtin_prefetch(sq);
            *p += 32;
        }
    }
    return ret;
}
