/* Kamui2 (0xa7f3c): starts a pass and writes a header to each used vertex list through the store queue. */
typedef struct {
    unsigned long w[5];
} KmRec;

typedef struct {
    KmRec r[8];
} KmSet;

typedef struct {
    char pad00[0x40];
    unsigned long VertexBank;
    char pad44[0xb0 - 0x44];
    KmRec current_ptr[8];
    char pad150[0x170 - 0x150];
    KmSet list_base[2];
    char pad2b0[0x7d8 - 0x2b0];
    unsigned long handle;
} KmGlobal;

typedef struct {
    char pad00[0x10];
    unsigned long index;
    char pad14[0x18 - 0x14];
    unsigned long flags;
} KmPass;

typedef struct {
    KmRec *rec;
    unsigned long global;
    KmPass *pass;
} KmScene;

extern KmGlobal kmiExtension;

int kmQueryFinishLastTextureDMA(void);
int kmyEnableASyncCopy(int on);
int kmiFLWCTRLStartPass(KmScene *s);
int kmyGetPassInfo(unsigned long a, unsigned long index, unsigned long *info);
int kmySeparatePassInfo(unsigned long info, unsigned long *l0, unsigned long *l1, unsigned long *l2,
                         unsigned long *l3, unsigned long *l4);
void _builtin_prefetch(void *p);

int kmBeginPass(KmScene *s)
{
    unsigned long n;
    unsigned long i;
    unsigned long info;
    int ret;
    unsigned long list[5];

    n = s->pass->index;
    s->rec = &kmiExtension.current_ptr[n];
    if (s->pass->flags & 4) {
        while (kmQueryFinishLastTextureDMA() != 0) {
        }
        kmyEnableASyncCopy(0);
    }
    for (i = 0; i < 5; i++) {
        ((unsigned long *)&kmiExtension.current_ptr[n])[i] = kmiExtension.list_base[kmiExtension.VertexBank].r[n].w[i];
    }
    ret = kmiFLWCTRLStartPass(s);
    kmyGetPassInfo(kmiExtension.handle, s->pass->index, &info);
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
