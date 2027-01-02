/* Kamui2 DMA scheduler (0xcadcc): start one transfer, start the next queued ones, and release a hold on the queue. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD result;
    KMDWORD flags;
    KMDWORD kind;
    KMDWORD size;
    KMDWORD src;
    KMDWORD dst;
    KMDWORD pad24[3];
    KMDWORD start;
    KMDWORD state;
    KMDWORD pad44;
    KMDWORD arg;
    KMDWORD arg2;
    KMDWORD pad56;
    KMDWORD arg3;
} KmyDMAHandle;

typedef struct {
    KMDWORD size;
    KMDWORD serial;
    KMDWORD busy;
    KMDWORD imask;
    KMDWORD pad16[2];
    KmyDMAHandle *pvr;
    KmyDMAHandle *ch2;
    KmyDMAHandle *cur[3];
    short pad44;
    short i0;
    short n0;
    short pad50;
    short i1;
    short n1;
    short pad56;
    short i2;
    short n2;
    short pad62;
    KmyDMAHandle q0[32];
    KmyDMAHandle q1[32];
    KmyDMAHandle q2[32];
} KmyDMAQueue;

extern KmyDMAQueue kmyDMAGlobal;

int kmiWriteRegister(KMDWORD off, KMDWORD val);
int kmySetupTA(void *h);
KMDWORD kmyContinueTA(void *h);

#define REG(a) (*(volatile KMDWORD *)(a))

void kmiLaunchQ(KmyDMAHandle *d)
{
    switch (d->kind) {
    case 0:
        goto ch2;
    case 4:
        if (d->flags & 8) {
            goto ch2;
        }
        REG(0xa05f7c80) = 0x6702007f;
        REG(0xa05f7c00) = d->dst;
        REG(0xa05f7c04) = d->src;
        REG(0xa05f7c08) = d->size;
        REG(0xa05f7c0c) = d->arg3;
        REG(0xa05f7c10) = 0;
        REG(0xa05f7c14) = 1;
        REG(0xa05f7c18) = 1;
        break;
    case 1:
        kmySetupTA((void *)d->arg);
        goto ch2;
    case 2:
        kmyContinueTA((void *)d->arg);
        goto ch2;
        break;
    case 3:
        kmiWriteRegister(8, 1);
        kmiWriteRegister(8, 0);
        kmiWriteRegister(0x14c, d->arg2);
        kmiWriteRegister(0x148, d->arg);
    ch2:
        REG(0xffa0002c);
        REG(0xffa0002c) = 0;
        REG(0xffa00020) = d->src;
        REG(0xffa00028) = d->size >> 5;
        REG(0xffa0002c) = 0x12c1;
        REG(0xffa00040) = 0x8201;
        REG(0xa05f6800) = d->dst;
        REG(0xa05f6804) = d->size;
        REG(0xa05f6808) = 1;
        break;
    case 5:
    case 7:
    case 6:
        REG(0xa05f7c80) = 0x6702007f;
        REG(0xa05f7c00) = d->dst;
        REG(0xa05f7c04) = d->src;
        REG(0xa05f7c08) = d->size;
        REG(0xa05f7c0c) = d->arg;
        REG(0xa05f7c10) = 0;
        REG(0xa05f7c14) = 1;
        REG(0xa05f7c18) = 1;
        break;
    }
    d->start = REG(0xffd8000c);
    d->state = 3;
}

int kmiStartupDMA(void)
{
    KmyDMAQueue *q;
    KmyDMAHandle *d;
    q = &kmyDMAGlobal;
    if (q->busy) {
        return 0x102;
    }
    if (q->n0 > 0 && q->cur[0] == 0) {
        d = &q->q0[q->i0];
        if (d->flags & 8) {
            if (q->ch2 == 0) {
                q->ch2 = d;
            } else {
                d = 0;
            }
        } else {
            if (q->pvr != 0) {
                d = 0;
            } else {
                q->pvr = d;
            }
        }
        if (d) {
            q->cur[0] = d;
            kmiLaunchQ(d);
        }
    } else if (q->n1 > 0 && q->cur[1] == 0) {
        d = &q->q1[q->i1];
        if (d->flags & 8) {
            if (q->ch2 == 0) {
                q->ch2 = d;
            } else {
                d = 0;
            }
        } else {
            if (q->pvr != 0) {
                d = 0;
            } else {
                q->pvr = d;
            }
        }
        if (d) {
            q->cur[1] = d;
            kmiLaunchQ(d);
        }
    }
    if (q->n2 > 0 && q->cur[2] == 0) {
        d = &q->q2[q->i2];
        if (d->flags & 8) {
            if (q->ch2 == 0) {
                q->ch2 = d;
            } else {
                d = 0;
            }
        } else {
            if (q->pvr != 0) {
                d = 0;
            } else {
                q->pvr = d;
            }
        }
        if (d) {
            q->cur[2] = d;
            kmiLaunchQ(d);
        }
    }
    return 0;
}

KMDWORD kmyRequestDMA(KmyDMAHandle *d)
{
    KmyDMAQueue *q;
    KMDWORD r;
    r = d->result;
    d->state = 2;
    q = &kmyDMAGlobal;
    q->busy--;
    kmiStartupDMA();
    if (q->busy == 0) {
        _builtin_set_imask(q->imask);
    }
    return r;
}
