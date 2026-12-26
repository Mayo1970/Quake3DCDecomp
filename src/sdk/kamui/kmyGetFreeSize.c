/* Kamui2 kmyGetFreeSize (0xb8fe8): totals the sizes of free frame buffer blocks and VQ slots; largest covers
   blocks only. */
typedef struct KmFBBlock {
    unsigned long x0;
    unsigned long x4;
    struct KmFBBlock *next;
    unsigned long xc;
    unsigned long size;
} KmFBBlock;

typedef struct KmVQPage {
    unsigned short kind;
    unsigned short x2;
    struct KmVQPage *next;
    unsigned long x8;
    unsigned long slot[16];
} KmVQPage;

typedef struct {
    char pad0[0x2c];
    KmFBBlock *free0;
    char pad30[0x3c - 0x30];
    KmFBBlock *free1;
    char pad40[0x44 - 0x40];
    KmVQPage *vq;
} KmFB;

extern KmFB kmytex_TW;

int kmyGetFreeSize(unsigned long *total, unsigned long *largest)
{
    KmFBBlock *b;
    KmVQPage *v;
    unsigned long sum0;
    unsigned long sum1;
    unsigned long max0;
    unsigned long max1;
    unsigned long vq;
    unsigned long n;
    unsigned long size;
    unsigned long i;

    sum0 = sum1 = 0;
    max0 = max1 = 0;
    vq = 0;

    b = kmytex_TW.free0;
    if (b != 0) {
        do {
            if (b->size > max0) {
                max0 = b->size;
            }
            sum0 += b->size;
            b = b->next;
        } while (b != 0);
    }
    b = kmytex_TW.free1;
    if (b != 0) {
        do {
            if (b->size > max1) {
                max1 = b->size;
            }
            sum1 += b->size;
            b = b->next;
        } while (b != 0);
    }
    v = kmytex_TW.vq;
    if (v != 0) {
        do {
            switch (v->kind & 0xf000) {
            case 0x1000:
                size = 0x90;
                n = 16;
                break;
            case 0x2000:
                size = 0xa0;
                n = 16;
                break;
            case 0x3000:
                size = 0xc0;
                n = 16;
                break;
            case 0x4000:
                size = 0xe0;
                n = 16;
                break;
            case 0x5000:
                size = 0x200;
                n = 8;
                break;
            case 0x6000:
                size = 0x360;
                n = 4;
                break;
            case 0x7000:
                size = 0x800;
                n = 2;
                break;
            case 0x8000:
                size = 0xd60;
                n = 1;
                break;
            default:
                size = 0;
                n = 0;
                break;
            }
            for (i = 0; i < n; i++) {
                if (v->slot[i] == 0) {
                    vq += size;
                }
            }
            v = v->next;
        } while (v != 0);
    }

    *total = sum0 + sum1 + vq;
    *largest = (max0 < max1) ? max1 : max0;
    return 0;
}
