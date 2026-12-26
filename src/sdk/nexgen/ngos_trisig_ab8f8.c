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

extern RingState g_8c526ed0;

void *memcpy(void *s1, const void *s2, unsigned long n);

Uint32 *fn_8c0bb8f8(RingReq *req)
{
    Uint16 old;
    Uint32 first;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    if (req->want > g_8c526ed0.s->avail) {
        g_8c526ed0.got = g_8c526ed0.s->avail;
    } else {
        g_8c526ed0.got = req->want;
    }
    if (g_8c526ed0.got) {
        g_8c526ed0.s->total += g_8c526ed0.got;
        if (g_8c526ed0.s->rd + g_8c526ed0.got > g_8c526ed0.s->size) {
            first = g_8c526ed0.s->size - g_8c526ed0.s->rd;
            memcpy(req->dst, g_8c526ed0.s->base + g_8c526ed0.s->rd, first);
            g_8c526ed0.s->rd = g_8c526ed0.got - first;
            memcpy(req->dst + first, g_8c526ed0.s->base, g_8c526ed0.s->rd);
        } else {
            memcpy(req->dst, g_8c526ed0.s->base + g_8c526ed0.s->rd, g_8c526ed0.got);
            g_8c526ed0.s->rd += g_8c526ed0.got;
            if (g_8c526ed0.s->rd == g_8c526ed0.s->size) {
                g_8c526ed0.s->rd = 0;
            }
        }
        g_8c526ed0.s->avail -= g_8c526ed0.got;
        g_8c526ed0.s->flags |= 4;
    }
    if ((g_8c526ed0.left = g_8c526ed0.s->avail) == 0) {
        g_8c526ed0.s->state &= ~0x400;
    }
    _builtin_set_imask(old);
    return &g_8c526ed0.got;
}
