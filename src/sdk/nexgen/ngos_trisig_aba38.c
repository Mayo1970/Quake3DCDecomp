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

extern RingState trisigState;

void *memcpy(void *s1, const void *s2, unsigned long n);

Uint32 *Trisig_Write(RingReq *req)
{
    Uint16 old;
    Uint32 first;
    Uint32 room;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    room = trisigState.s->wsize - trisigState.s->wcount;
    if (req->want > room) {
        trisigState.put = room;
    } else {
        trisigState.put = req->want;
    }
    if (trisigState.put) {
        trisigState.s->wtotal += trisigState.put;
        if (trisigState.s->wr + trisigState.put > trisigState.s->wsize) {
            first = trisigState.s->wsize - trisigState.s->wr;
            memcpy(trisigState.s->wbase + trisigState.s->wr, req->src, first);
            trisigState.s->wr = trisigState.put - first;
            memcpy(trisigState.s->wbase, req->src + first, trisigState.s->wr);
        } else {
            memcpy(trisigState.s->wbase + trisigState.s->wr, req->src, trisigState.put);
            trisigState.s->wr += trisigState.put;
            if (trisigState.s->wr == trisigState.s->wsize) {
                trisigState.s->wr = 0;
            }
        }
        trisigState.s->wcount += trisigState.put;
        trisigState.s->flags |= 2;
    }
    trisigState.room = trisigState.s->wsize - trisigState.s->wcount;
    _builtin_set_imask(old);
    return &trisigState.put;
}
