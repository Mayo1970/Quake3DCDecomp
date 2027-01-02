/* Kamui2 kmyGetDMAHANDLE (0xca40c): takes a DMA handle from one of three 32-entry rings, chosen by type, else
   0. On success nest stays raised and interrupts may stay masked. */
typedef unsigned long KMDWORD;

#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()

typedef struct {
    KMDWORD id;
    KMDWORD pad4[7];
    KMDWORD type;
    KMDWORD pad36;
    KMDWORD busy;
    KMDWORD pad44[5];
} KmyDMAHandle;

typedef struct {
    KMDWORD pad0;
    KMDWORD serial;
    KMDWORD nest;
    KMDWORD imask;
    KMDWORD pad16[7];
    short head0;
    short tail0;
    short count0;
    short head1;
    short tail1;
    short count1;
    short head2;
    short tail2;
    short count2;
    short pad62;
    KmyDMAHandle ring0[32];
    KmyDMAHandle ring1[32];
    KmyDMAHandle ring2[32];
} KmyDMAState;

extern KmyDMAState kmyDMAGlobal;

void kmyZeroMemory(void *p, KMDWORD size);

KmyDMAHandle *kmyGetDMAHANDLE(KMDWORD type)
{
    KmyDMAState *g;
    KmyDMAHandle *p;
    KMDWORD n;

    g = &kmyDMAGlobal;
    p = 0;
    if (g->nest == 0) {
        g->imask = get_imask();
        set_imask(15);
    }
    g->nest++;
    switch (type) {
    case 0:
        if (g->count0 < 32) {
            g->count0++;
            p = &g->ring0[g->head0++];
            g->head0 &= 31;
        } else {
            p = 0;
        }
        break;
    case 1:
        if (g->count1 < 32) {
            g->count1++;
            p = &g->ring1[g->head1++];
            g->head1 &= 31;
        } else {
            p = 0;
        }
        break;
    case 2:
        if (g->count2 < 32) {
            g->count2++;
            p = &g->ring2[g->head2++];
            g->head2 &= 31;
        } else {
            p = 0;
        }
        break;
    }
    if (p == 0) {
        g->nest--;
        if (g->nest == 0) {
            set_imask(g->imask);
        }
        return 0;
    }

    kmyZeroMemory(p, 64);
    /* Dead block: shifts SHC register choice in the tail to match the disc. */
    if (0) {
        n += n;
    }
    p->busy = 1;
    p->type = type;
    p->id = g->serial++;
    if (g->serial >= 0x80000000) {
        g->serial = 1;
    }


    return p;
}


