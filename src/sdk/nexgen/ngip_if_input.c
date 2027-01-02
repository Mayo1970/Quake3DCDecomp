/* NexGen (0xcc720): interface input, puts a packet on the input queue or drops it to the free queue. */
typedef struct NGifnet {
    int pad0[24];
    unsigned long if_ibytes;
    unsigned long pad1;
    unsigned long if_imcasts;
    unsigned long if_ipackets;
    unsigned long if_iqdrops;
} NGifnet;

typedef struct NGbuf {
    struct NGbuf *buf_prev;
    struct NGbuf *buf_next;
    int pad0;
    NGifnet *buf_ifnetp;
    unsigned long buf_flags;
    int pad1;
    int buf_datalen;
} NGbuf;

typedef struct NGbufq {
    NGbuf *qu_head;
    NGbuf *qu_tail;
    int qu_nelts;
    int qu_maxelts;
} NGbufq;

extern NGbufq ngBuf_freeq;
extern NGbufq ngBuf_inputq;
int ngOSIntrCtl(int);
#define NG_ENQUEUE(q, m) \
    (m)->buf_next = 0; \
    (m)->buf_prev = (q).qu_tail; \
    if ((q).qu_tail) { \
        (q).qu_tail->buf_next = (m); \
        (q).qu_tail = (m); \
    } else { \
        (q).qu_head = (m); \
        (q).qu_tail = (m); \
    } \
    (q).qu_nelts++

void ngIfGenInput(NGifnet *netp, NGbuf *bufp, int arg)
{
    int s;
    (void)arg;
    bufp->buf_ifnetp = netp;
    s = ngOSIntrCtl(0x1001);
    if (ngBuf_inputq.qu_nelts >= ngBuf_inputq.qu_maxelts) {
        NG_ENQUEUE(ngBuf_freeq, bufp);
        netp->if_iqdrops++;
        ngOSIntrCtl(s);
    } else {
        NG_ENQUEUE(ngBuf_inputq, bufp);
        netp->if_ipackets++;
        netp->if_ibytes += bufp->buf_datalen;
        ngOSIntrCtl(s);
        if (bufp->buf_flags & 0x60) {
            netp->if_imcasts++;
        }
    }
}
