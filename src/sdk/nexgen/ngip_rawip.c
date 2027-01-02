/* NexGen raw IP: init, input and user requests. */
#ifdef __GNUC__
/* Host build only: allows the char bit-fields SHC lays out as one byte */
#define BF_EXT __extension__
#else
#define BF_EXT
#endif

typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    struct NGbuf *chain;
    int buf_ifnetp;
    unsigned int flags;
    unsigned char *data;
    int len;
    struct NGiov *iov;
    int iovcnt;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGqueue;

typedef struct NGiov {
    unsigned char *base;
    int len;
} NGiov;

typedef struct NGrawcb {
    struct NGrawcb *prev;
    struct NGrawcb *next;
    int f8;
    unsigned int options;
    unsigned int state;
    int f20[12];
    int cc;
    int hiwat;
    int so_rcv_lowat;
    int so_rcv_timeo;
    NGqueue rcvq;
    int qmax;
    int so_snd_cc;
    int so_snd_hiwat;
    int so_snd_lowat;
    int f112[2];
    int proto;
    unsigned long faddr;
    unsigned long laddr;
    unsigned char f132[5];
    unsigned char ttl;
    unsigned char tos;
} NGrawcb;

typedef struct {
    BF_EXT unsigned char v : 4;
    BF_EXT unsigned char hl : 4;
    unsigned char tos;
    unsigned short len;
    unsigned short id;
    unsigned short off;
    unsigned char ttl;
    unsigned char p;
    unsigned short sum;
    unsigned long src;
    unsigned long dst;
} NGip;

typedef struct NGifnet {
    struct NGifnet *next;
    int f4[3];
    unsigned long addr;
} NGifnet;

typedef struct {
    short family;
    unsigned short port;
    unsigned long addr;
} NGsin;

extern NGrawcb ngRawip_Sockq;
typedef void (*NGfn)(void);

typedef struct {
    void *pr_next;
    char *name;
    int type;
    int protocol;
    int id;
    NGfn init;
    NGfn cntl;
    NGfn timer;
    NGfn input;
    NGfn ctloutput;
    NGfn ctlinput;
    NGfn usrreq;
} NGprotosw;
extern NGprotosw *ngIpProtoTable[3];
extern NGprotosw ngProto_RAWIP;
extern NGqueue ngBuf_freeq;
extern int ngBufDataMax;
extern int ngBufDataOffset;
extern NGifnet *ngIfList;
extern unsigned short ngIpId;
extern int ngOSIntrCtl(int);
extern void ngIovCpy(unsigned char *, NGiov *, int, int, int);
extern unsigned short ngBSwap16(unsigned short);
extern int ngIpOutput(NGbuf *, int);

#define ENQUEUE(q, b) { \
    (b)->next = 0; \
    (b)->prev = (q).tail; \
    if ((q).tail) { \
        (q).tail->next = (b); \
        (q).tail = (b); \
    } else { \
        (q).head = (b); \
        (q).tail = (b); \
    } \
    (q).count++; \
}
#define DEQUEUE(q, b) { \
    (b) = (q).head; \
    if (b) { \
        (q).head = (b)->next; \
        if ((q).head) \
            (q).head->prev = 0; \
        else \
            (q).tail = 0; \
        (b)->prev = 0; \
        (b)->next = 0; \
        (q).count--; \
    } \
}
#define FREE(b) { \
    int s; \
    s = ngOSIntrCtl(0x1001); \
    ENQUEUE(ngBuf_freeq, b) \
    ngOSIntrCtl(s); \
}

void NG_RawipInit(void)
{
    ngRawip_Sockq.next = ngRawip_Sockq.prev = &ngRawip_Sockq;
    ngIpProtoTable[0] = &ngProto_RAWIP;
}

void NG_RawipInput(NGbuf *m)
{
    NGip *ip;
    NGrawcb *last;
    NGrawcb *inp;
    NGbuf *next;

    ip = (NGip *)m->data;
    last = 0;
    for (inp = ngRawip_Sockq.next; inp != &ngRawip_Sockq; inp = inp->next) {
        if ((inp->proto != ip->p && inp->proto) || (inp->laddr != ip->dst && inp->laddr)
            || (inp->faddr != ip->src && inp->faddr))
            continue;
        last = inp;
        if (inp->proto)
            break;
    }
    if (last && last->cc + m->len <= last->hiwat && last->rcvq.count < last->qmax) {
        last->cc += m->len;
        ENQUEUE(last->rcvq, m)
        return;
    }
    if (m->flags & 0x2000) {
        while (m) {
            next = m->chain;
            FREE(m)
            m = next;
        }
        return;
    }
    FREE(m)
}

int NG_RawipUsrreq(NGrawcb *so, int req, NGbuf *m, int arg, NGsin *nam)
{
    int error;
    NGifnet *ifp;
    NGbuf *n;
    int i;
    int total;
    int hl;
    NGip *ip;
    NGiov tmp[8];
    error = 0;
    switch (req) {
    case 2:
        so->prev = ngRawip_Sockq.prev;
        so->next = &ngRawip_Sockq;
        ngRawip_Sockq.prev->next = so;
        ngRawip_Sockq.prev = so;
        so->proto = arg;
        so->rcvq.head = 0;
        so->rcvq.tail = 0;
        so->rcvq.count = 0;
        so->qmax = 4;
        so->hiwat = (so->qmax << 2) * ngBufDataMax;
        so->so_rcv_lowat = 1;
        so->so_snd_hiwat = ngBufDataMax * 4;
        so->so_snd_lowat = 1024;
        break;
    case 5:
        so->next->prev = so->prev;
        so->prev->next = so->next;
        so->prev = so;
        so->next = so;
        break;
    case 14:
        so->state |= 8;
        break;
    case 3:
        for (ifp = ngIfList; ifp; ifp = ifp->next) {
            if (ifp->addr == nam->addr)
                break;
        }
        if (ifp == 0) {
            error = -4;
            break;
        }
        so->laddr = nam->addr;
        break;
    case 4:
        if (so->state & 32) {
            error = -28;
            break;
        }
        so->faddr = nam->addr;
        so->state |= 32;
        break;
    case 6:
        if (!(so->state & 32)) {
            error = -50;
            break;
        }
        so->faddr = 0;
        so->laddr = 0;
        so->state = ~32;
        break;
    case 10:
    case 11:
        if (so->faddr == 0 && nam == 0) {
            error = -50;
            if (req == 11) {
                FREE(m)
            }
            break;
        }
        if (req == 11) {
            n = m;
            total = n->len;
        } else {
            total = 0;
            for (i = 0; i < arg; i++)
                total += ((NGiov *)m)[i].len;
            {
                int s;
                s = ngOSIntrCtl(0x1001);
                DEQUEUE(ngBuf_freeq, n)
                ngOSIntrCtl(s);
            }
            if (n) {
                n->flags = 0;
                n->buf_ifnetp = 0;
                n->chain = 0;
            }
            if (n == 0) {
                error = -39;
                break;
            }
            if (so->options & 0x1000) {
                n->data = (unsigned char *)n + ngBufDataOffset;
                n->len = 20;
                ngIovCpy(n->data, (NGiov *)m, arg, 0, 20);
                hl = ((NGip *)n->data)->hl << 2;
                if ((unsigned long)hl > sizeof(NGip))
                    ngIovCpy(n->data + 20, (NGiov *)m, arg, 20, hl - 20);
                n->len = hl;
                n->iovcnt = 0;
                n->iov = &tmp[0];
                for (i = 0; i < arg; i++) {
                    if (hl < ((NGiov *)m)[i].len) {
                        tmp[n->iovcnt].len = ((NGiov *)m)[i].len - hl;
                        tmp[n->iovcnt].base = ((NGiov *)m)[i].base + hl;
                        n->iovcnt++;
                        hl = 0;
                    } else {
                        hl -= ((NGiov *)m)[i].len;
                    }
                    if (n->iovcnt >= 8)
                        break;
                }
            } else {
                n->data = (unsigned char *)n + ngBufDataOffset + 20;
                n->len = 0;
                n->iov = (NGiov *)m;
                n->iovcnt = arg;
            }
            n->flags |= 0x1000;
        }
        if (so->options & 0x1000) {
            ip = (NGip *)n->data;
            if (ip->id == 0) {
                ip->id = ngIpId++;
                ip->id = ngBSwap16(ip->id);
            }
            n->flags |= 16;
        } else {
            n->data -= 20;
            n->len += 20;
            ip = (NGip *)n->data;
            ip->tos = so->tos;
            ip->ttl = so->ttl;
            ip->p = so->proto;
            ip->hl = 5;
            ip->len = total + 20;
            ip->off = 0;
            ip->src = so->laddr;
            if (so->faddr == 0)
                ip->dst = nam->addr;
            else
                ip->dst = so->faddr;
            n->flags &= ~16;
        }
        error = ngIpOutput(n, 0);
        if (error == 0)
            error = total;
        break;
    case 12:
        m->data = (unsigned char *)m + ngBufDataOffset;
        m->len = ngBufDataMax;
        if (!(so->options & 0x1000)) {
            m->data += 20;
            m->len -= 20;
        }
        break;
    case 1:
    case 7:
    case 8:
    case 9:
    case 13:
    default:
        error = -56;
    }
    return error;
}

NGprotosw ngProto_RAWIP = {
    0, "RAWIP", 3, 3, 2,
    (NGfn)NG_RawipInit, 0, 0, (NGfn)NG_RawipInput, 0, 0, (NGfn)NG_RawipUsrreq
};
