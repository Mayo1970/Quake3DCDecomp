/* Ring stream write (0xaba38): copies up to req->want bytes into the ring buffer with interrupts masked. */
typedef unsigned long Uint32;
typedef unsigned short Uint16;

typedef struct {
    char pad00[0x0c];
    Uint32 state;
    char pad10[0x6c - 0x10];
    volatile Uint32 flags;
    unsigned char *wbase;
    Uint32 wsize;
    volatile Uint32 wcount;
    Uint32 pad7c;
    volatile Uint32 wr;
    char pad84[0xa0 - 0x84];
    volatile Uint32 wtotal;
} RingStream;

typedef struct {
    RingStream *s;
    char pad04[0x20 - 0x04];
    Uint32 put;
    Uint32 room;
} RingState;

typedef struct {
    unsigned char *src;
    Uint32 want;
} RingReq;

extern RingState g_8c526ed0;

void *memcpy(void *s1, const void *s2, unsigned long n);

Uint32 *fn_8c0bba38(RingReq *req)
{
    Uint16 old;
    Uint32 first;
    Uint32 room;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    room = g_8c526ed0.s->wsize - g_8c526ed0.s->wcount;
    if (req->want > room) {
        g_8c526ed0.put = room;
    } else {
        g_8c526ed0.put = req->want;
    }
    if (g_8c526ed0.put) {
        g_8c526ed0.s->wtotal += g_8c526ed0.put;
        if (g_8c526ed0.s->wr + g_8c526ed0.put > g_8c526ed0.s->wsize) {
            first = g_8c526ed0.s->wsize - g_8c526ed0.s->wr;
            memcpy(g_8c526ed0.s->wbase + g_8c526ed0.s->wr, req->src, first);
            g_8c526ed0.s->wr = g_8c526ed0.put - first;
            memcpy(g_8c526ed0.s->wbase, req->src + first, g_8c526ed0.s->wr);
        } else {
            memcpy(g_8c526ed0.s->wbase + g_8c526ed0.s->wr, req->src, g_8c526ed0.put);
            g_8c526ed0.s->wr += g_8c526ed0.put;
            if (g_8c526ed0.s->wr == g_8c526ed0.s->wsize) {
                g_8c526ed0.s->wr = 0;
            }
        }
        g_8c526ed0.s->wcount += g_8c526ed0.put;
        g_8c526ed0.s->flags |= 2;
    }
    g_8c526ed0.room = g_8c526ed0.s->wsize - g_8c526ed0.s->wcount;
    _builtin_set_imask(old);
    return &g_8c526ed0.put;
}
