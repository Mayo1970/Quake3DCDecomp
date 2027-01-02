/* Kamui2 DMA interrupts (0xc9f28): the end of a DMA transfer, and the DMA error events.
   The dead if (0) block is inferred; the match needs it. */
typedef unsigned long KMDWORD;

typedef struct KmyDMAHandle {
    KMDWORD result;
    KMDWORD flags;
    KMDWORD kind;
    KMDWORD size;
    KMDWORD src;
    KMDWORD dst;
    void (*cb)(struct KmyDMAHandle *d);
    short mask;
    short done;
    KMDWORD type;
    KMDWORD start;
    KMDWORD state;
    KMDWORD pad44;
    KMDWORD count;
    KMDWORD src_step;
    KMDWORD dst_step;
    KMDWORD arg3;
} KmyDMAHandle;

typedef struct {
    KMDWORD size;
    KMDWORD serial;
    KMDWORD busy;
    KMDWORD imask;
    void (*error[2])(KmyDMAHandle *d);
    KmyDMAHandle *pvr;
    KmyDMAHandle *ch2;
    KmyDMAHandle *cur[3];
    short tail0;
    short i0;
    short n0;
    short tail1;
    short i1;
    short n1;
    short tail2;
    short i2;
    short n2;
    short pad62;
} KmyDMAQueue;

extern KmyDMAQueue kmyDMAGlobal;

void kmiGetITPCurrent(KMDWORD v);
int kmiStartupDMA(void);

#define REG(a) (*(volatile KMDWORD *)(a))

int kmiCallbackEndOf(KMDWORD *event)
{
    KmyDMAQueue *q;
    KmyDMAHandle *d;
    unsigned short m;
    unsigned short n;
    unsigned short t;
    short done;

    q = &kmyDMAGlobal;
    if (*event == 17) {
        d = q->pvr;
    } else {
        d = q->ch2;
    }
    if (d) {
        switch (*event) {
        case 17:
            d->done |= 0x4000;
            break;
        case 18:
            d->done |= 0x8000;
            break;
        case 19:
            d->done |= 0x100;
            break;
        case 25:
            d->done |= 1;
            kmiGetITPCurrent(d->count);
            break;
        case 24:
            d->done |= 2;
            kmiGetITPCurrent(d->count);
            break;
        case 23:
            d->done |= 4;
            kmiGetITPCurrent(d->count);
            break;
        case 22:
            d->done |= 8;
            kmiGetITPCurrent(d->count);
            break;
        case 21:
            d->done |= 16;
            kmiGetITPCurrent(d->count);
            break;
        }
        m = d->mask;
        done = d->done;
        n = done;
        t = m;
        t &= n;
        if (0) {
            t = m;
        }
        if ((unsigned short)t == (unsigned short)d->mask) {
            if (d->kind == 4 && d->count > 0) {
                if (d->flags & 8) {
                    d->count--;
                    d->src += d->src_step;
                    d->dst += d->dst_step;
                    d->done = 0;
                    REG(0xffa0002c);
                    REG(0xffa0002c) = 0;
                    REG(0xffa00020) = d->src;
                    REG(0xffa00028) = d->size >> 5;
                    REG(0xffa0002c) = 0x12c1;
                    REG(0xffa00040) = 0x8201;
                    REG(0xa05f6800) = d->dst;
                    REG(0xa05f6804) = d->size;
                    REG(0xa05f6808) = 1;
                } else {
                    d->count--;
                    d->src += d->src_step;
                    d->dst += d->dst_step;
                    d->done = 0;
                    REG(0xa05f7c80) = 0x6702007f;
                    REG(0xa05f7c00) = d->dst;
                    REG(0xa05f7c04) = d->src;
                    REG(0xa05f7c08) = d->size;
                    REG(0xa05f7c0c) = d->arg3;
                    REG(0xa05f7c10) = 0;
                    REG(0xa05f7c14) = 1;
                    REG(0xa05f7c18) = 1;
                }
            } else {
                switch (d->type) {
                case 0:
                    q->n0--;
                    q->i0++;
                    q->i0 &= 31;
                    q->cur[0] = 0;
                    break;
                case 1:
                    q->n1--;
                    q->i1++;
                    q->i1 &= 31;
                    q->cur[1] = 0;
                    break;
                case 2:
                    q->n2--;
                    q->i2++;
                    q->i2 &= 31;
                    q->cur[2] = 0;
                    break;
                }
                if (d->flags & 8) {
                    q->ch2 = 0;
                } else {
                    q->pvr = 0;
                }
                d->start = (d->start - REG(0xffd8000c)) * 128 / 100;
                d->state = 0;
                if (d->cb) {
                    d->cb(d);
                }
                kmiStartupDMA();
            }
        }
    }
    return 1;
}

int kmiCallbackError(KMDWORD *event)
{
    KmyDMAQueue *q;
    KmyDMAHandle *d;

    q = &kmyDMAGlobal;
    d = q->ch2;
    switch (*event) {
    case 27:
        {
        void (*f)(KmyDMAHandle *d) = q->error[0];
        if (f) {
            f(d);
        }
        }
        break;
    case 28:
        {
        void (*f)(KmyDMAHandle *d) = q->error[1];
        if (f) {
            f(d);
        }
        }
        break;
    }
    return 1;
}
