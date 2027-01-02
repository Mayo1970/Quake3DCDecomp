typedef unsigned long size_t;
extern void *memcpy(void *d, const void *s, size_t n);

typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int chain;
    int buf_ifnetp;
    int flags;
    unsigned char *data;
    unsigned int len;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct NGifnet {
    int pad0[3];
    int flags;
    char pad16[44];
    NGbufq sendq;
    int maxq;
    char pad76[12];
    void (*start)(struct NGifnet *netp);
    char pad92[44];
    int drops;
    char pad140[24];
    unsigned char hwaddr[6];
} NGifnet;

typedef struct {
    unsigned char dst[6];
    unsigned char src[6];
    unsigned short type;
} NGether;

typedef struct {
    int flags;
    int pad;
    unsigned char hwaddr[8];
    int expire;
    int asked;
    NGbuf *hold;
} NGarpent;

extern NGbufq ngBuf_freeq;
unsigned char ngEtherAddrBcast[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
unsigned char ngEtherAddrZero[6] = {0, 0, 0, 0, 0, 0};
extern int ngArp_wait;
extern int ngArp_retry;
extern int ngOSIntrCtl(int level);
extern NGarpent *ngArpLookUp(unsigned long addr, int create);
extern void ngArpRequest(NGifnet *netp, unsigned long addr);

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

int ngEtherOutput(NGifnet *netp, NGbuf *bufp, unsigned long dst)
{
    NGether *eh;
    NGarpent *ae;
    int err;
    int s;
    if ((netp->flags & 0x41) != 0x41) {
        err = -35;
        goto drop;
    }
    if (!(bufp->flags & 0x10)) {
        eh = (NGether *)(bufp->data - 14);
        if (bufp->flags & 0x20) {
            memcpy(eh->dst, ngEtherAddrBcast, 6);
        } else if (bufp->flags & 0x40) {
            eh->dst[0] = 0x01;
            eh->dst[1] = 0x00;
            eh->dst[2] = 0x5e;
            eh->dst[3] = ((unsigned char *)&dst)[1] & 0x7f;
            eh->dst[4] = ((unsigned char *)&dst)[2];
            eh->dst[5] = ((unsigned char *)&dst)[3];
        } else {
            if ((ae = ngArpLookUp(dst, 1)) != 0) {
                if (ae->flags & 4) {
                    err = -21;
                    goto drop;
                }
                if (ae->flags & 2) {
                    if (ae->hold) {
                        NG_BUF_FREE(ae->hold);
                    }
                    ae->hold = bufp;
                    if (ae->asked <= 0) {
                        ae->expire = ngArp_wait;
                        ae->asked = ngArp_retry;
                        ngArpRequest(netp, dst);
                    }
                    return 0;
                }
                memcpy(eh->dst, ae->hwaddr, 6);
            } else {
                err = -39;
                goto drop;
            }
        }
        eh->type = 0x0008;
        bufp->data -= 14;
        bufp->len += 14;
    } else {
        eh = (NGether *)bufp->data;
    }
    memcpy(eh->src, netp->hwaddr, 6);
    if (bufp->len < 60) {
        bufp->len = 60;
    }
    s = ngOSIntrCtl(0x1001);
    if (netp->sendq.count >= netp->maxq) {
        netp->drops++;
        ngOSIntrCtl(s);
        NG_BUF_FREE(bufp);
        return -39;
    }
    bufp->next = 0;
    bufp->prev = netp->sendq.tail;
    if (netp->sendq.tail) {
        netp->sendq.tail->next = bufp;
        netp->sendq.tail = bufp;
    } else {
        netp->sendq.head = bufp;
        netp->sendq.tail = bufp;
    }
    netp->sendq.count++;
    ngOSIntrCtl(s);
    netp->start(netp);
    return 0;
drop:
    NG_BUF_FREE(bufp);
    return err;
}
