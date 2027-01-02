/* Ring stream read (0xab8f8): copies up to req->want bytes out of the ring buffer with interrupts masked. */
typedef unsigned long Uint32;
typedef unsigned short Uint16;

typedef struct {
    char pad00[0x0c];
    Uint32 state;
    char pad10[0x6c - 0x10];
    volatile Uint32 flags;
    char pad70[0x84 - 0x70];
    unsigned char *base;
    Uint32 size;
    volatile Uint32 avail;
    volatile Uint32 rd;
    char pad94[0xac - 0x94];
    volatile Uint32 total;
} RingStream;

typedef struct {
    RingStream *s;
    char pad04[0x18 - 0x04];
    Uint32 got;
    Uint32 left;
} RingState;

typedef struct {
    unsigned char *dst;
    Uint32 want;
} RingReq;

extern RingState trisigState;

void *memcpy(void *s1, const void *s2, unsigned long n);

Uint32 *Trisig_Read(RingReq *req)
{
    Uint16 old;
    Uint32 first;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    if (req->want > trisigState.s->avail) {
        trisigState.got = trisigState.s->avail;
    } else {
        trisigState.got = req->want;
    }
    if (trisigState.got) {
        trisigState.s->total += trisigState.got;
        if (trisigState.s->rd + trisigState.got > trisigState.s->size) {
            first = trisigState.s->size - trisigState.s->rd;
            memcpy(req->dst, trisigState.s->base + trisigState.s->rd, first);
            trisigState.s->rd = trisigState.got - first;
            memcpy(req->dst + first, trisigState.s->base, trisigState.s->rd);
        } else {
            memcpy(req->dst, trisigState.s->base + trisigState.s->rd, trisigState.got);
            trisigState.s->rd += trisigState.got;
            if (trisigState.s->rd == trisigState.s->size) {
                trisigState.s->rd = 0;
            }
        }
        trisigState.s->avail -= trisigState.got;
        trisigState.s->flags |= 4;
    }
    if ((trisigState.left = trisigState.s->avail) == 0) {
        trisigState.s->state &= ~0x400;
    }
    _builtin_set_imask(old);
    return &trisigState.got;
}
