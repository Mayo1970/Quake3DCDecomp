/* Kamui2 kmyQueryFinishDMA (0xca8f8): looks for a DMA id in the three pending queues with interrupts masked. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD id;
    KMDWORD w[15];
} KmyDMAHandle;

typedef struct {
    KMDWORD pad0[11];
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

int kmyQueryFinishDMA(long id)
{
    KmyDMAQueue *q;
    short first;
    long i;
    int old;
    KMDWORD n;
    if (id < 0) {
        return 0x101;
    }
    old = _builtin_get_imask();
    _builtin_set_imask(15);
    q = &kmyDMAGlobal;
    first = q->i0;
    i = first;
    for (n = 0; n < (KMDWORD)q->n0; n++) {
        if (q->q0[i++].id == (KMDWORD)id) {
            goto found;
        } else {
            i &= 31;
        }
    }
    i = q->i1;
    for (n = 0; n < (KMDWORD)q->n1; n++) {
        if (q->q1[i++].id == (KMDWORD)id) {
            goto found;
        }
        i &= 31;
    }
    i = q->i2;
    for (n = 0; n < (KMDWORD)q->n2; n++) {
        if (q->q2[i++].id == (KMDWORD)id) {
found:
            _builtin_set_imask(old);
            return 0x100;
        }
        i &= 31;
    }
    _builtin_set_imask(old);
    return 0x101;
}
