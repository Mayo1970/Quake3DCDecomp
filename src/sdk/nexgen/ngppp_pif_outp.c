/* NexGen (0xc33dc): PPP output, with optional VJ header compression. */
typedef unsigned long size_t;
extern void *memcpy(void *d, const void *s, size_t n);

typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int chain;
    int buf_ifnetp;
    int flags;
    unsigned char *data;
    int len;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct NGpppif {
    int pad0[3];
    int flags;
    char pad16[44];
    NGbufq sendq;
    int maxq;
    char pad76[12];
    void (*start)(struct NGpppif *pif);
    char pad92[44];
    int drops;
    char pad140[260];
    int pif_ipcp_opt;
    int pad404;
    char vj[4];
} NGpppif;

extern NGbufq ngBuf_freeq;
extern int ngOSIntrCtl(int level);
extern unsigned short ngPppVJCompressTcp(NGbuf *bufp, void *vj);
extern unsigned short ngBSwap16(unsigned short x);

#define NG_BUF_FREE(b) \
    s = ngOSIntrCtl(0x1001); \
    if ((b)->flags & 0x100) { \
        (b)->flags &= ~0x200; \
    } else { \
        (b)->next = 0; \
        (b)->prev = ngBuf_freeq.tail; \
        if (ngBuf_freeq.tail) { \
            ngBuf_freeq.tail->next = (b); \
            ngBuf_freeq.tail = (b); \
        } else { \
            ngBuf_freeq.head = (b); \
            ngBuf_freeq.tail = (b); \
        } \
        ngBuf_freeq.count++; \
    } \
    ngOSIntrCtl(s)

int ngPppifOutput(NGpppif *pif, NGbuf *bufp)
{
    unsigned short proto;
    unsigned char *p;
    int s;
    proto = 0x2100;
    if (!(pif->flags & 0x40)) {
        NG_BUF_FREE(bufp);
        return -35;
    }
    if (!(bufp->flags & 0x10)) {
        if ((p = bufp->data, p[9]) == 6 && (pif->pif_ipcp_opt & 4)) {
            proto = ngPppVJCompressTcp(bufp, pif->vj);
            proto = ngBSwap16(proto);
        }
        bufp->data -= 2;
        bufp->len += 2;
        memcpy(bufp->data, &proto, 2);
    }
    s = ngOSIntrCtl(0x1001);
    if (pif->sendq.count >= pif->maxq) {
        pif->drops++;
        ngOSIntrCtl(s);
        NG_BUF_FREE(bufp);
        return -39;
    } else {
        bufp->next = 0;
        bufp->prev = pif->sendq.tail;
        if (pif->sendq.tail) {
            pif->sendq.tail->next = bufp;
            pif->sendq.tail = bufp;
        } else {
            pif->sendq.head = bufp;
            pif->sendq.tail = bufp;
        }
        pif->sendq.count++;
        ngOSIntrCtl(s);
        pif->start(pif);
        return 0;
    }
}
