typedef struct NGbuf {
    struct NGbuf *next;
    struct NGbuf *prev;
    int pad[3];
    int id;
} NGbuf;

typedef struct NGifnet {
    char pad[140];
    NGbuf bufq;
} NGifnet;

extern int ngOSIntrCtl(int level);

void ngIfBufAttach(NGifnet *netp, NGbuf *buf)
{
    int s;
    s = ngOSIntrCtl(0x1001);
    buf->next = netp->bufq.next;
    buf->prev = &netp->bufq;
    netp->bufq.next->prev = buf;
    netp->bufq.next = buf;
    ngOSIntrCtl(s);
}

NGbuf *ngIfBufDetach(NGifnet *netp, int id)
{
    NGbuf *buf;
    int s;
    s = ngOSIntrCtl(0x1001);
    buf = netp->bufq.prev;
    for (;;) {
        if (buf == &netp->bufq) {
            ngOSIntrCtl(s);
            return 0;
        }
        if (buf->id == id) {
            buf->prev->next = buf->next;
            buf->next->prev = buf->prev;
            buf->next = buf;
            buf->prev = buf;
            ngOSIntrCtl(s);
            return buf;
        }
        buf = buf->prev;
    }
}
